#include <tamtypes.h>
#include <string.h>
#include <gs_gp.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/sintetizador_gs.h"
#include "graficos/memoria_texturas.h"
#include "graficos/cache_texturas.h"
#include "sistema/sistema_ps2.h"
#include "depuracion/medidor_rendimiento.h"

#define MAX_ENTRADAS          2048
#define CUBETAS_HASH          4096
#define SIN_ENTRADA           0xFFFF
#define BLOQUES_PAGINA        32
#define BYTES_MAXIMOS_TEXTURA (256 * 1024)
#define BYTES_CLUT_256        1024

#define MODO_REPETIR          0
#define MODO_REGION_SUJETA    2

#define CPSM_CT32             0
#define CLD_CARGAR            1

typedef struct {
    u64 clave;
    u64 tex0;
    u64 clamp;
    u16 ancho;
    u16 alto;
    u16 tbp;
    u16 bloques;
    u16 siguiente;
    u16 vuelta;
    u16 paleta_usada;   /* CI: mayor indice de los texeles mas uno */
    u8 valida;
} EntradaTextura;

/* Ultima busqueda por tile: si la TMEM y el tile no cambiaron, la textura es la misma. */
typedef struct {
    u32 version_tmem;
    Tile tile;
    int tlut_ia16;
    u16 entrada;
    u64 clave;
} Recuerdo;

static EntradaTextura entradas[MAX_ENTRADAS];
static u16 cubetas[CUBETAS_HASH];
static u32 frente;            /* entrada mas antigua de la cola circular */
static u32 cantidad;
static u16 vuelta_actual;
static u32 vram_inicio;
static u32 vram_fin;
static u32 puntero;
static u32 cbp_paletas_fijas[PALETAS_FIJAS];
static Recuerdo recuerdos[8][2];
static u8 respaldo[BYTES_MAXIMOS_TEXTURA + BYTES_CLUT_256] __attribute__((aligned(64)));
static u32 paleta_temporal[256] __attribute__((aligned(16)));

EstadisticasTexturas estadisticas_texturas;

static inline u32 cubeta(u64 clave)
{
    return (u32) (clave ^ (clave >> 21) ^ (clave >> 43)) & (CUBETAS_HASH - 1);
}

static void quitar_de_hash(u32 indice)
{
    u16 *enlace = &cubetas[cubeta(entradas[indice].clave)];

    while (*enlace != SIN_ENTRADA) {
        if (*enlace == indice) {
            *enlace = entradas[indice].siguiente;
            return;
        }
        enlace = &entradas[*enlace].siguiente;
    }
}

static void expulsar_frente(void)
{
    EntradaTextura *e = &entradas[frente];

    if (e->valida) {
        quitar_de_hash(frente);
        e->valida = 0;
        estadisticas_texturas.bloques_ocupados -= e->bloques;
        estadisticas_texturas.expulsiones++;
    }
    frente = (frente + 1) % MAX_ENTRADAS;
    cantidad--;
}

static inline int es_vieja(const EntradaTextura *e)
{
    return e->vuelta != vuelta_actual;
}

/* Reserva bloques consecutivos en el anillo; lo que se pisa sale de la cache. Las texturas de
 * una pagina o mas empiezan en un limite de pagina. */
static u32 reservar_vram(u32 bloques)
{
    u32 p = puntero;

    if (bloques >= BLOQUES_PAGINA) {
        p = (p + BLOQUES_PAGINA - 1) & ~(BLOQUES_PAGINA - 1);
    }
    if (p + bloques > vram_fin) {
        while (cantidad > 0 && es_vieja(&entradas[frente])) {
            expulsar_frente();
        }
        vuelta_actual++;
        p = vram_inicio;
    }
    while (cantidad > 0 && es_vieja(&entradas[frente]) && entradas[frente].tbp < p + bloques) {
        expulsar_frente();
    }
    puntero = p + bloques;
    return p;
}

static u32 nueva_entrada(void)
{
    u32 indice;

    if (cantidad == MAX_ENTRADAS) {
        expulsar_frente();
    }
    indice = (frente + cantidad) % MAX_ENTRADAS;
    cantidad++;
    return indice;
}

/* Bloques que ocupa una imagen en la VRAM. Dentro de una pagina los bloques siguen un orden en Z:
 * en CT32 y T8 el primer bit es la columna, en CT16 y T4 la fila. */
static u32 bloques_imagen(u32 psm, u32 ancho, u32 alto, u32 tbw)
{
    u32 pagina_ancho;
    u32 pagina_alto;
    u32 bloque_ancho;
    u32 bloque_alto;
    int columna_primero;
    u32 bx;
    u32 by;
    u32 a;
    u32 b;

    switch (psm) {
        case PSM_TEX_CT32:
            pagina_ancho = 64, pagina_alto = 32, bloque_ancho = 8, bloque_alto = 8, columna_primero = 1;
            break;
        case PSM_TEX_CT16:
            pagina_ancho = 64, pagina_alto = 64, bloque_ancho = 16, bloque_alto = 8, columna_primero = 0;
            break;
        case PSM_TEX_T8:
            pagina_ancho = 128, pagina_alto = 64, bloque_ancho = 16, bloque_alto = 16, columna_primero = 1;
            break;
        default:
            pagina_ancho = 128, pagina_alto = 128, bloque_ancho = 32, bloque_alto = 16, columna_primero = 0;
            break;
    }
    if (ancho > pagina_ancho || alto > pagina_alto) {
        u32 paginas_fila = (tbw * 64 + pagina_ancho - 1) / pagina_ancho;
        u32 filas = (alto + pagina_alto - 1) / pagina_alto;

        return paginas_fila * filas * BLOQUES_PAGINA;
    }
    bx = (ancho + bloque_ancho - 1) / bloque_ancho - 1;
    by = (alto + bloque_alto - 1) / bloque_alto - 1;
    a = columna_primero ? bx : by;
    b = columna_primero ? by : bx;
    return ((a & 1) | ((b & 1) << 1) | ((a & 2) << 1) | ((b & 2) << 2) | ((a & 4) << 2)) + 1;
}

/* Las CLUT de 256 colores en modo CSM1 intercambian los bits 3 y 4 del indice. */
static void subir_paleta(u32 cbp, const u32 *paleta, u32 entradas_paleta, u8 *destino)
{
    u32 *salida = (u32 *) destino;
    u32 i;

    if (entradas_paleta == 16) {
        memcpy(salida, paleta, 16 * 4);
        gs_subir_imagen(cbp, 1, PSM_TEX_CT32, 0, 0, 8, 2, salida, 16 * 4);
        return;
    }
    for (i = 0; i < 256; i++) {
        u32 j = (i & 0xE7) | ((i & 0x08) << 1) | ((i & 0x10) >> 1);

        salida[j] = paleta[i];
    }
    gs_subir_imagen(cbp, 1, PSM_TEX_CT32, 0, 0, 16, 16, salida, BYTES_CLUT_256);
}

static void subir_paletas_fijas(void)
{
    u32 i;

    for (i = 0; i < PALETAS_FIJAS; i++) {
        u32 n;
        u8 *destino = gs_reservar_bufer_textura(BYTES_CLUT_256);

        tmem_generar_paleta_fija((int) i, paleta_temporal, &n);
        subir_paleta(cbp_paletas_fijas[i], paleta_temporal, n, destino != NULL ? destino : respaldo);
    }
}

void cache_texturas_vaciar(void)
{
    u32 i;

    for (i = 0; i < CUBETAS_HASH; i++) {
        cubetas[i] = SIN_ENTRADA;
    }
    memset(entradas, 0, sizeof(entradas));
    memset(recuerdos, 0xFF, sizeof(recuerdos));
    frente = 0;
    cantidad = 0;
    vuelta_actual = 0;
    puntero = vram_inicio;
    estadisticas_texturas.bloques_ocupados = 0;
}

/* Bloques fijos fuera del anillo (fuente del panel de depuracion). Se piden antes del primer
 * cuadro y empiezan en un limite de pagina. */
u32 cache_texturas_bloques_totales(void)
{
    return vram_fin - vram_inicio;
}

u32 cache_texturas_reservar_permanente(u32 bloques)
{
    u32 base = (vram_inicio + BLOQUES_PAGINA - 1) & ~(BLOQUES_PAGINA - 1);

    vram_inicio = base + ((bloques + BLOQUES_PAGINA - 1) & ~(BLOQUES_PAGINA - 1));
    cache_texturas_vaciar();
    return base;
}

/* Las paletas fijas de I e IA ocupan la primera pagina libre; el resto es el anillo. */
void cache_texturas_inicializar(void)
{
    u32 base = gs_vram_inicio_texturas();

    cbp_paletas_fijas[PALETA_I4] = base;
    cbp_paletas_fijas[PALETA_IA4] = base + 1;
    cbp_paletas_fijas[PALETA_I4_BLANCA] = base + 2;
    cbp_paletas_fijas[PALETA_IA4_BLANCA] = base + 3;
    cbp_paletas_fijas[PALETA_I8] = base + 4;
    cbp_paletas_fijas[PALETA_IA8] = base + 8;
    cbp_paletas_fijas[PALETA_I8_BLANCA] = base + 12;
    cbp_paletas_fijas[PALETA_IA8_BLANCA] = base + 16;
    vram_inicio = base + BLOQUES_PAGINA;
    vram_fin = gs_vram_fin_texturas();
    cache_texturas_vaciar();
    memset(&estadisticas_texturas, 0, sizeof(estadisticas_texturas));
    registrar("texturas: %u KB de VRAM", (unsigned) ((vram_fin - vram_inicio) * 256 / 1024));
}

/* Las paletas fijas se suben en el primer cuadro; el anillo nunca pisa su pagina. */
void cache_texturas_comenzar_cuadro(void)
{
    static int subidas;
    u32 ocupados = estadisticas_texturas.bloques_ocupados;

    memset(&estadisticas_texturas, 0, sizeof(estadisticas_texturas));
    estadisticas_texturas.bloques_ocupados = ocupados;
    estadisticas_texturas.entradas = cantidad;
    if (!subidas) {
        subir_paletas_fijas();
        subidas = 1;
    }
}

static u64 registro_clamp(const Tile *t, const FormatoTexturaGs *f)
{
    u32 ancho_tile = texeles_tile(t->uls, t->lrs);
    u32 alto_tile = texeles_tile(t->ult, t->lrt);
    u32 modo_s = MODO_REPETIR;
    u32 modo_t = MODO_REPETIR;
    u32 max_s = f->ancho - 1;
    u32 max_t = f->alto - 1;

    if ((t->masks == 0 || (t->cms & G_TX_CLAMP)) && ancho_tile < f->ancho) {
        modo_s = MODO_REGION_SUJETA;
        max_s = ancho_tile - 1;
    }
    if ((t->maskt == 0 || (t->cmt & G_TX_CLAMP)) && alto_tile < f->alto) {
        modo_t = MODO_REGION_SUJETA;
        max_t = alto_tile - 1;
    }
    return GS_SET_CLAMP(modo_s, modo_t, 0, max_s, 0, max_t);
}

static int buscar(u64 clave)
{
    u16 i = cubetas[cubeta(clave)];

    while (i != SIN_ENTRADA) {
        if (entradas[i].clave == clave && entradas[i].valida) {
            return i;
        }
        i = entradas[i].siguiente;
    }
    return -1;
}

static void copiar_salida(const EntradaTextura *e, TexturaGs *salida)
{
    salida->tex0 = e->tex0;
    salida->clamp = e->clamp;
    salida->ancho = e->ancho;
    salida->alto = e->alto;
}

static int crear_textura(int tile, int tlut_ia16, u64 clave, const FormatoTexturaGs *f)
{
    const Tile *t = &estado_tmem.tiles[tile & 7];
    u32 bytes = tmem_bytes_textura(f);
    u32 bloques_texeles = bloques_imagen(f->psm, f->ancho, f->alto, f->ancho_bufer);
    u32 bloques_clut = 0;
    u32 bloques;
    u32 tbp;
    u32 cbp = 0;
    u32 indice;
    u8 *datos;
    EntradaTextura *e;

    if (bytes > BYTES_MAXIMOS_TEXTURA) {
        estadisticas_texturas.rechazadas++;
        return -1;
    }
    if (f->clut != 0 && !f->paleta_fija) {
        bloques_clut = (f->clut == 16) ? 1 : 4;
    }
    bloques = bloques_texeles + bloques_clut;
    if (bloques > vram_fin - vram_inicio) {
        estadisticas_texturas.rechazadas++;
        return -1;
    }
    tbp = reservar_vram(bloques);
    if (bloques_clut != 0) {
        cbp = tbp + bloques_texeles;
    } else if (f->paleta_fija) {
        cbp = cbp_paletas_fijas[f->indice_paleta_fija];
    }

    datos = gs_reservar_bufer_textura(bytes + (bloques_clut ? BYTES_CLUT_256 : 0));
    if (datos == NULL) {
        datos = respaldo;
    }
    tmem_decodificar(tile, tlut_ia16, f, datos, bloques_clut ? paleta_temporal : NULL);
    gs_subir_imagen(tbp, f->ancho_bufer, f->psm, 0, 0, f->ancho, f->alto, datos, bytes);
    if (bloques_clut != 0) {
        subir_paleta(cbp, paleta_temporal, f->clut, datos + ((bytes + 15) & ~15u));
    }
    estadisticas_texturas.bytes_subidos += bytes;

    indice = nueva_entrada();
    e = &entradas[indice];
    e->clave = clave;
    e->tex0 = GS_SET_TEX0(tbp, f->ancho_bufer, f->psm, f->ancho_log2, f->alto_log2, 0, 0, cbp, CPSM_CT32, 0, 0,
                          f->clut ? CLD_CARGAR : 0);
    e->clamp = registro_clamp(t, f);
    e->ancho = (u16) f->ancho;
    e->alto = (u16) f->alto;
    e->tbp = (u16) tbp;
    e->bloques = (u16) bloques;
    e->vuelta = vuelta_actual;
    e->paleta_usada = (u16) tmem_paleta_usada;
    e->valida = 1;
    e->siguiente = cubetas[cubeta(clave)];
    cubetas[cubeta(clave)] = (u16) indice;
    estadisticas_texturas.bloques_ocupados += bloques;
    return (int) indice;
}

static inline int tiles_iguales(const Tile *a, const Tile *b)
{
    const u16 *x = (const u16 *) a;
    const u16 *y = (const u16 *) b;
    u32 i;

    for (i = 0; i < sizeof(Tile) / 2; i++) {
        if (x[i] != y[i]) {
            return 0;
        }
    }
    return 1;
}

int cache_texturas_obtener(int tile, int tlut_ia16, int blanca, TexturaGs *salida)
{
    const Tile *t = &estado_tmem.tiles[tile & 7];
    Recuerdo *r = &recuerdos[tile & 7][blanca != 0];
    FormatoTexturaGs formato;
    u64 clave;
    int indice;

    if (r->version_tmem == estado_tmem.version_tmem && r->tlut_ia16 == tlut_ia16 && r->entrada != SIN_ENTRADA &&
        tiles_iguales(&r->tile, t)) {
        const EntradaTextura *e = &entradas[r->entrada];

        if (e->valida && e->clave == r->clave) {
            copiar_salida(e, salida);
            estadisticas_texturas.aciertos++;
            return 1;
        }
    }

    MEDIR_INICIO(MEDIDA_TEXTURAS);
    clave = tmem_clave_textura(tile, tlut_ia16, blanca, &formato);
    indice = buscar(clave);
    /* Una CI cuyos texeles piden mas colores de los que respalda la clave por firmas se busca por
     * el contenido de la TMEM (con toda la paleta). */
    if (indice >= 0 && entradas[indice].paleta_usada > formato.paleta_cubierta) {
        clave = tmem_clave_contenido(tile, tlut_ia16, blanca, &formato);
        indice = buscar(clave);
    }
    if (indice >= 0) {
        estadisticas_texturas.aciertos++;
    } else {
        indice = crear_textura(tile, tlut_ia16, clave, &formato);
        estadisticas_texturas.fallos++;
        if (indice < 0) {
            MEDIR_FIN(MEDIDA_TEXTURAS);
            r->entrada = SIN_ENTRADA;
            return 0;
        }
        if (entradas[indice].paleta_usada > formato.paleta_cubierta) {
            u16 *cubeta_nueva;

            clave = tmem_clave_contenido(tile, tlut_ia16, blanca, &formato);
            quitar_de_hash((u32) indice);
            entradas[indice].clave = clave;
            cubeta_nueva = &cubetas[cubeta(clave)];
            entradas[indice].siguiente = *cubeta_nueva;
            *cubeta_nueva = (u16) indice;
        }
    }
    r->version_tmem = estado_tmem.version_tmem;
    r->tile = *t;
    r->tlut_ia16 = tlut_ia16;
    r->entrada = (u16) indice;
    r->clave = clave;
    MEDIR_FIN(MEDIDA_TEXTURAS);
    copiar_salida(&entradas[indice], salida);
    return 1;
}
