#include <string.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/memoria_texturas.h"
#if defined(GE_DEV) && defined(_EE)
#include "sistema/sistema_ps2.h"
#endif

#define PSM_CT32 PSM_TEX_CT32
#define PSM_CT16 PSM_TEX_CT16
#define PSM_T8   PSM_TEX_T8
#define PSM_T4   PSM_TEX_T4

#define TAMANIO_MAXIMO_LOG2 10
/* Las transferencias al GS van en palabras de 64 bits por fila y en qwords en total. */
#define ANCHO_MINIMO        8
#define ANCHO_MINIMO_T4     16
#define ALTO_MINIMO         2

/* Cargas pendientes. Cada carga (LOADBLOCK, LOADTILE, LOADTLUT) se anota con su firma: los
 * parametros que deciden lo que escribe y un hash de los bytes que lee de la RAM. Los bytes se
 * copian a la TMEM solo cuando hay que decodificar una textura nueva o al terminar la tarea. Una
 * textura que ocupa la zona de una sola carga que nadie piso despues ("intacta") se reconoce por
 * la firma de esa carga, sin leer la TMEM: es el caso normal de una textura que se vuelve a cargar
 * en cada cuadro. Si no, la clave sale del contenido de la TMEM. */
#define MAX_CARGAS 32

enum { CARGA_BLOQUE, CARGA_TILE, CARGA_TLUT };

typedef struct {
    u64 firma;
    Tile tile;              /* el tile y la imagen tal como estaban al cargar */
    ImagenTextura imagen;
    u32 p[4];               /* uls, ult, lrs, dxt o lrt */
    u16 inicio;             /* bytes de la TMEM [inicio, fin) que puede escribir */
    u16 fin;
    u8 tipo;
    u8 aplicada;
    u8 intacta;             /* escribe toda su zona y ninguna carga posterior la toco */
} Carga;

EstadoTmem estado_tmem;

static Carga cargas[MAX_CARGAS];
static u32 cantidad_cargas;

void tmem_reiniciar(void)
{
    memset(&estado_tmem, 0, sizeof(estado_tmem));
    cantidad_cargas = 0;
}

static inline u32 bytes_por_texel_x2(u32 tamanio)
{
    /* En medios bytes: 4b = 1, 8b = 2, 16b = 4, 32b = 8. */
    return 1u << tamanio;
}

/* --- Hash rapido para el EE (sin multiplicaciones de 64 bits) --------------------------------- */

typedef struct {
    u32 a;
    u32 b;
} Hash;

static inline void hash_iniciar(Hash *h, u32 semilla)
{
    h->a = 0x811C9DC5u ^ semilla;
    h->b = 0x9747B28Cu + semilla;
}

/* Las dos cadenas ven las dos palabras: un cambio en cualquier byte cambia los 64 bits. */
static inline void hash_palabras(Hash *h, u32 x, u32 y)
{
    h->a = (h->a ^ x) * 0x9E3779B1u;
    h->b = (h->b ^ y) * 0x85EBCA77u;
    h->a = (h->a ^ y) * 0xC2B2AE3Du;
    h->b = (h->b ^ x) * 0x27D4EB2Fu;
}

static inline u32 leer32(const u8 *p)
{
    u32 v;

    memcpy(&v, p, 4);
    return v;
}

/* Grupos de 16 bytes alineados: cuatro sumas de palabras y cuatro sumas de esas sumas (como
 * Fletcher). Cambiar cualquier byte cambia la primera suma de su carril; la segunda depende del
 * orden. Mucho mas barato que multiplicar por cada palabra. */
static void sumar_grupos_c(const u8 *p, u32 grupos, u32 *s1, u32 *s2)
{
    while (grupos-- > 0) {
        u32 k;

        for (k = 0; k < 4; k++) {
            s1[k] += leer32(p + k * 4);
        }
        for (k = 0; k < 4; k++) {
            s2[k] += s1[k];
        }
        p += 16;
    }
}

#ifdef _EE
/* Lo mismo con PADDW: 16 bytes por vuelta. El bucle tiene siete instrucciones con un NOP en el
 * hueco del salto: los de seis o menos sufren el error de bucles cortos del R5900 (en la consola
 * pueden ejecutarse una o dos veces nada mas; los emuladores no lo reproducen). */
static void sumar_grupos(const u8 *p, u32 grupos, u32 *s1, u32 *s2)
{
    s32 restantes = (s32) grupos;

    if (restantes <= 0) {
        return;
    }
    __asm__ __volatile__(
        ".set push\n"
        ".set noreorder\n"
        "lq      $9, 0(%2)\n"
        "lq      $10, 0(%3)\n"
        "1:\n"
        "lq      $8, 0(%0)\n"
        "addiu   %1, %1, -1\n"
        "paddw   $9, $9, $8\n"
        "addiu   %0, %0, 16\n"
        "paddw   $10, $10, $9\n"
        "bgtz    %1, 1b\n"
        "nop\n"
        "sq      $9, 0(%2)\n"
        "sq      $10, 0(%3)\n"
        ".set pop\n"
        : "+r"(p), "+r"(restantes)
        : "r"(s1), "r"(s2)
        : "$8", "$9", "$10", "memory");
}
#else
#define sumar_grupos sumar_grupos_c
#endif

static void hash_bytes(Hash *h, const u8 *p, u32 n)
{
    u32 s1[4] __attribute__((aligned(16))) = { 0, 0, 0, 0 };
    u32 s2[4] __attribute__((aligned(16))) = { 0, 0, 0, 0 };
    u32 grupos;

    hash_palabras(h, n, (u32) p & 15);
    while (n >= 8 && ((u32) p & 15) != 0) {
        hash_palabras(h, leer32(p), leer32(p + 4));
        p += 8;
        n -= 8;
    }
    grupos = n / 16;
    if (grupos > 0) {
        sumar_grupos(p, grupos, s1, s2);
        hash_palabras(h, s1[0], s1[1]);
        hash_palabras(h, s1[2], s1[3]);
        hash_palabras(h, s2[0], s2[1]);
        hash_palabras(h, s2[2], s2[3]);
        p += grupos * 16;
        n -= grupos * 16;
    }
    while (n >= 8) {
        hash_palabras(h, leer32(p), leer32(p + 4));
        p += 8;
        n -= 8;
    }
    if (n > 0) {
        u8 resto[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

        memcpy(resto, p, n);
        hash_palabras(h, leer32(resto) ^ n, leer32(resto + 4));
    }
}

/* Dentro de una tarea de graficos la RAM que leen las cargas no cambia (el juego no corre mientras
 * se interpreta la lista), y la misma textura se carga muchas veces por cuadro: el hash de cada
 * zona de la RAM se recuerda hasta que termina la tarea. */
#define MEMORIA_HASH 512

typedef struct {
    u32 origen;
    u32 bytes;
    u32 tarea;
    Hash h;
} HashRecordado;

static HashRecordado memoria_hash[MEMORIA_HASH];
static u32 tarea_actual = 1;

EstadisticasTmem estadisticas_tmem;

static void hash_zona(Hash *h, const u8 *p, u32 n)
{
    HashRecordado *m = &memoria_hash[(((u32) p >> 3) ^ ((u32) p >> 12) ^ (n << 3)) & (MEMORIA_HASH - 1)];

    if (m->tarea == tarea_actual && m->origen == (u32) p && m->bytes == n) {
        *h = m->h;
        estadisticas_tmem.hashes_recordados++;
        return;
    }
    hash_iniciar(h, 0x6A09E667u);
    hash_bytes(h, p, n);
    m->origen = (u32) p;
    m->bytes = n;
    m->tarea = tarea_actual;
    m->h = *h;
    estadisticas_tmem.bytes_hash += n;
}

static inline u64 hash_final(const Hash *h)
{
    u32 a = h->a ^ (h->b >> 15);
    u32 b = h->b ^ (h->a >> 13);

    a *= 0x2C1B3C6Du;
    b *= 0x297A2D39u;
    return ((u64) (a ^ (b >> 16)) << 32) | (b ^ (a >> 16));
}

/* --- Copias a la TMEM (lo que hace el RDP) ----------------------------------------------------- */

/* RGBA32 se reparte en las dos mitades de la TMEM: R y G abajo, B y A arriba. */
static inline void escribir_palabra_tmem(u32 direccion, const u8 *origen, int impar, int dividido)
{
    u8 palabra[8];
    int i;

    /* Caso comun: palabra alineada que no cruza el final de la TMEM, copiada entera. */
    if (!dividido && (direccion & 7) == 0) {
        u8 *destino = &estado_tmem.tmem[direccion & (BYTES_TMEM - 1)];

        if (impar) {
            memcpy(destino, origen + 4, 4);
            memcpy(destino + 4, origen, 4);
        } else {
            memcpy(destino, origen, 8);
        }
        return;
    }
    memcpy(palabra, origen, 8);
    if (impar) {
        u8 t[4];

        memcpy(t, palabra, 4);
        memcpy(palabra, palabra + 4, 4);
        memcpy(palabra + 4, t, 4);
    }
    if (!dividido) {
        for (i = 0; i < 8; i++) {
            estado_tmem.tmem[(direccion + i) & (BYTES_TMEM - 1)] = palabra[i];
        }
        return;
    }
    /* Cada palabra lleva 2 texeles RGBA: RG RG van a la mitad baja y BA BA a la alta. */
    {
        u32 d = (direccion >> 1) & 0x7FF;

        estado_tmem.tmem[d & 0x7FF] = palabra[0];
        estado_tmem.tmem[(d + 1) & 0x7FF] = palabra[1];
        estado_tmem.tmem[(d + 2) & 0x7FF] = palabra[4];
        estado_tmem.tmem[(d + 3) & 0x7FF] = palabra[5];
        estado_tmem.tmem[0x800 + (d & 0x7FF)] = palabra[2];
        estado_tmem.tmem[0x800 + ((d + 1) & 0x7FF)] = palabra[3];
        estado_tmem.tmem[0x800 + ((d + 2) & 0x7FF)] = palabra[6];
        estado_tmem.tmem[0x800 + ((d + 3) & 0x7FF)] = palabra[7];
    }
}

/* Lo que lee y escribe cada carga, calculado igual al anotarla y al copiarla. */
typedef struct {
    const u8 *origen;
    u32 destino;        /* byte de la TMEM */
    u32 palabras;       /* por fila */
    u32 filas;
    u32 bytes_fila;     /* bytes de la RAM por fila */
    u32 paso_destino;   /* bytes entre filas en la TMEM */
    int dividido;
    /* LOADTILE: con texeles de 4 bits y un ancho impar las filas no empiezan en bytes enteros, asi
     * que el origen de cada una se redondea por separado. */
    u32 x0;
    u32 y0;
    u32 ancho;
    u32 medio_bytes;
} Geometria;

static inline const u8 *origen_fila(const ImagenTextura *img, const Geometria *g, u32 y)
{
    return (const u8 *) (img->direccion + (((g->y0 + y) * g->ancho + g->x0) * g->medio_bytes) / 2);
}

static int geometria_bloque(const Tile *t, const ImagenTextura *img, const u32 *p, Geometria *g)
{
    u32 medio_bytes = bytes_por_texel_x2(img->tamanio);
    u32 texeles = (p[2] >= p[0]) ? p[2] - p[0] + 1 : 0;
    u32 bytes = ((texeles * medio_bytes) / 2 + 7) & ~7u;

    if (img->direccion == 0 || bytes == 0) {
        return 0;
    }
    g->origen = (const u8 *) (img->direccion + ((p[1] * img->ancho + p[0]) * medio_bytes) / 2);
    g->destino = (u32) t->tmem * 8;
    g->palabras = bytes / 8;
    g->filas = 1;
    g->bytes_fila = bytes;
    g->paso_destino = 0;
    g->dividido = img->tamanio == G_IM_SIZ_32b;
    return 1;
}

static int geometria_tile(const Tile *t, const ImagenTextura *img, const u32 *p, Geometria *g)
{
    u32 medio_bytes = bytes_por_texel_x2(img->tamanio);
    u32 x0 = p[0] >> 2;
    u32 y0 = p[1] >> 2;
    u32 x1 = p[2] >> 2;
    u32 y1 = p[3] >> 2;

    if (img->direccion == 0 || x1 < x0 || y1 < y0) {
        return 0;
    }
    g->bytes_fila = ((x1 - x0 + 1) * medio_bytes + 1) / 2;
    g->palabras = (g->bytes_fila + 7) / 8;
    g->filas = y1 - y0 + 1;
    g->x0 = x0;
    g->y0 = y0;
    g->ancho = img->ancho;
    g->medio_bytes = medio_bytes;
    g->origen = origen_fila(img, g, 0);
    g->destino = (u32) t->tmem * 8;
    g->paso_destino = (u32) t->linea * 8;
    g->dividido = img->tamanio == G_IM_SIZ_32b;
    return 1;
}

static void copiar_bloque(const Carga *c)
{
    Geometria g;
    u32 i;

    if (!geometria_bloque(&c->tile, &c->imagen, c->p, &g)) {
        return;
    }
    for (i = 0; i < g.palabras; i++) {
        int impar = (int) (((i * c->p[3]) >> 11) & 1);

        escribir_palabra_tmem(g.destino + i * 8, g.origen + i * 8, impar, g.dividido);
    }
}

static void copiar_tile(const Carga *c)
{
    Geometria g;
    u32 y;

    if (!geometria_tile(&c->tile, &c->imagen, c->p, &g)) {
        return;
    }
    for (y = 0; y < g.filas; y++) {
        const u8 *origen = origen_fila(&c->imagen, &g, y);
        u32 destino = g.destino + y * g.paso_destino;
        u8 fila[8];
        u32 p;

        for (p = 0; p < g.palabras; p++) {
            u32 resto = g.bytes_fila - p * 8;

            if (resto >= 8) {
                memcpy(fila, origen + p * 8, 8);
            } else {
                memset(fila, 0, 8);
                memcpy(fila, origen + p * 8, resto);
            }
            escribir_palabra_tmem(destino + p * 8, fila, (int) (y & 1), g.dividido);
        }
    }
}

/* La paleta ocupa la mitad alta: cada entrada de 16 bits se repite en una palabra entera. El
 * origen sale de (ult, uls) como en cualquier carga: las texturas de los modelos ponen la paleta
 * detras de los texeles con una imagen de un texel de ancho y reparten ese desplazamiento entre
 * uls y ult cuando no cabe en uls (texWriteLoadToTmemAddr), asi que ult no se puede ignorar. */
static const u8 *origen_tlut(const ImagenTextura *img, const u32 *p, u32 *entradas)
{
    *entradas = ((p[2] >> 2) >= (p[0] >> 2)) ? (p[2] >> 2) - (p[0] >> 2) + 1 : 0;
    return (const u8 *) (img->direccion + ((p[1] >> 2) * (u32) img->ancho + (p[0] >> 2)) * 2);
}

static void copiar_tlut(const Carga *c)
{
    u32 entradas;
    const u8 *origen = origen_tlut(&c->imagen, c->p, &entradas);
    u32 i;

    if (c->imagen.direccion == 0) {
        return;
    }
    for (i = 0; i < entradas; i++) {
        u32 d = ((u32) c->tile.tmem * 8 + i * 8) & (BYTES_TMEM - 1);
        u32 e = (u32) origen[i * 2] | ((u32) origen[i * 2 + 1] << 8);
        u32 doble = e | (e << 16);

        memcpy(&estado_tmem.tmem[d], &doble, 4);
        memcpy(&estado_tmem.tmem[d + 4], &doble, 4);
    }
}

static void aplicar(Carga *c)
{
    switch (c->tipo) {
        case CARGA_BLOQUE:
            copiar_bloque(c);
            break;
        case CARGA_TILE:
            copiar_tile(c);
            break;
        default:
            copiar_tlut(c);
            break;
    }
    c->aplicada = 1;
    estadisticas_tmem.copias++;
}

/* Copia a la TMEM todas las cargas pendientes, en orden. */
void tmem_materializar(void)
{
    u32 i;

    for (i = 0; i < cantidad_cargas; i++) {
        if (!cargas[i].aplicada) {
            aplicar(&cargas[i]);
        }
    }
}

static void quitar_carga(u32 i)
{
    memmove(&cargas[i], &cargas[i + 1], (cantidad_cargas - i - 1) * sizeof(Carga));
    cantidad_cargas--;
}

/* Hace sitio en la lista: lo pendiente pasa a la TMEM y se olvidan primero las cargas que ya no
 * sirven para reconocer texturas y despues las intactas mas antiguas. */
static void hacer_sitio(void)
{
    u32 i;

    estadisticas_tmem.desbordes++;
    tmem_materializar();
    for (i = 0; i < cantidad_cargas;) {
        if (!cargas[i].intacta) {
            quitar_carga(i);
        } else {
            i++;
        }
    }
    while (cantidad_cargas > MAX_CARGAS / 2) {
        quitar_carga(0);
    }
}

/* Anota la carga nueva (ya rellenada en cargas[cantidad_cargas]): las anteriores que toca dejan de
 * estar intactas y las que tapa por completo se olvidan. */
static void anotar_carga(int escribe_todo)
{
    Carga nueva = cargas[cantidad_cargas];
    u32 i;

    nueva.aplicada = 0;
    nueva.intacta = (u8) escribe_todo;
    for (i = 0; i < cantidad_cargas;) {
        Carga *c = &cargas[i];

        if (c->inicio < nueva.fin && nueva.inicio < c->fin) {
            if (escribe_todo && nueva.inicio <= c->inicio && c->fin <= nueva.fin) {
                quitar_carga(i);
                continue;
            }
            c->intacta = 0;
        }
        i++;
    }
    cargas[cantidad_cargas++] = nueva;
    estado_tmem.version_tmem++;
    estadisticas_tmem.cargas++;
}

static Carga *preparar_carga(int tipo, int tile, u32 a, u32 b, u32 c, u32 d)
{
    Carga *carga;

    if (cantidad_cargas >= MAX_CARGAS) {
        hacer_sitio();
    }
    carga = &cargas[cantidad_cargas];
    carga->tipo = (u8) tipo;
    carga->tile = estado_tmem.tiles[tile & 7];
    carga->imagen = estado_tmem.imagen;
    carga->p[0] = a;
    carga->p[1] = b;
    carga->p[2] = c;
    carga->p[3] = d;
    return carga;
}

void tmem_cargar_bloque(int tile, u32 uls, u32 ult, u32 lrs, u32 dxt)
{
    Carga *c = preparar_carga(CARGA_BLOQUE, tile, uls, ult, lrs, dxt);
    Geometria g;
    Hash contenido;
    Hash h;
    u32 fin;

    if (!geometria_bloque(&c->tile, &c->imagen, c->p, &g)) {
        return;
    }
    hash_zona(&contenido, g.origen, g.palabras * 8);
    hash_iniciar(&h, CARGA_BLOQUE);
    hash_palabras(&h, g.destino | (g.dividido << 16), g.palabras);
    /* El patron de palabras intercambiadas depende de dxt; con dxt 0 no hay ninguna. */
    hash_palabras(&h, dxt, 0);
    hash_palabras(&h, contenido.a, contenido.b);
    c->firma = hash_final(&h);
    fin = g.destino + g.palabras * 8;
    if (g.dividido || fin > BYTES_TMEM) {
        c->inicio = 0;
        c->fin = BYTES_TMEM;
        anotar_carga(0);
    } else {
        c->inicio = (u16) g.destino;
        c->fin = (u16) fin;
        anotar_carga(1);
    }
}

void tmem_cargar_tile(int tile, u32 uls, u32 ult, u32 lrs, u32 lrt)
{
    Carga *c = preparar_carga(CARGA_TILE, tile, uls, ult, lrs, lrt);
    Geometria g;
    Hash h;
    u32 fin;
    u32 y;

    if (!geometria_tile(&c->tile, &c->imagen, c->p, &g)) {
        return;
    }
    estadisticas_tmem.bytes_hash += g.filas * g.bytes_fila;
    hash_iniciar(&h, CARGA_TILE);
    hash_palabras(&h, g.destino | (g.dividido << 16), g.palabras | (g.paso_destino << 16));
    hash_palabras(&h, g.filas, g.bytes_fila);
    for (y = 0; y < g.filas; y++) {
        hash_bytes(&h, origen_fila(&c->imagen, &g, y), g.bytes_fila);
    }
    c->firma = hash_final(&h);
    fin = g.destino + (g.filas - 1) * g.paso_destino + g.palabras * 8;
    if (g.dividido || fin > BYTES_TMEM || g.paso_destino != g.palabras * 8) {
        /* Con huecos entre filas la carga no escribe toda su zona. */
        c->inicio = (g.dividido || fin > BYTES_TMEM) ? 0 : (u16) g.destino;
        c->fin = (g.dividido || fin > BYTES_TMEM) ? BYTES_TMEM : (u16) fin;
        anotar_carga(0);
    } else {
        c->inicio = (u16) g.destino;
        c->fin = (u16) fin;
        anotar_carga(1);
    }
}

void tmem_cargar_tlut(int tile, u32 uls, u32 ult, u32 lrs, u32 lrt)
{
    Carga *c = preparar_carga(CARGA_TLUT, tile, uls, ult, lrs, lrt);
    u32 entradas;
    const u8 *origen = origen_tlut(&c->imagen, c->p, &entradas);
    u32 destino = (u32) c->tile.tmem * 8;
    Hash contenido;
    Hash h;

    if (c->imagen.direccion == 0) {
        return;
    }
    hash_zona(&contenido, origen, entradas * 2);
    hash_iniciar(&h, CARGA_TLUT);
    hash_palabras(&h, destino, entradas);
    hash_palabras(&h, contenido.a, contenido.b);
    c->firma = hash_final(&h);
    if (destino + entradas * 8 > BYTES_TMEM) {
        c->inicio = 0;
        c->fin = BYTES_TMEM;
        anotar_carga(0);
    } else {
        c->inicio = (u16) destino;
        c->fin = (u16) (destino + entradas * 8);
        anotar_carga(1);
    }
}

void tmem_terminar_tarea(void)
{
    tmem_materializar();
    tarea_actual++;
}

void tmem_autoprueba(void)
{
#if defined(GE_DEV) && defined(_EE)
    static u8 datos[1024] __attribute__((aligned(16)));
    u32 semilla = 0x9E3779B9u;
    int fallos = 0;
    int prueba;
    u32 i;

    for (prueba = 0; prueba < 64; prueba++) {
        u32 a1[4] __attribute__((aligned(16))) = { 1, 2, 3, 4 };
        u32 a2[4] __attribute__((aligned(16))) = { 5, 6, 7, 8 };
        u32 b1[4] = { 1, 2, 3, 4 };
        u32 b2[4] = { 5, 6, 7, 8 };
        u32 grupos = 1 + (u32) prueba % 64;

        for (i = 0; i < sizeof(datos); i++) {
            semilla = semilla * 1103515245u + 12345u;
            datos[i] = (u8) (semilla >> 16);
        }
        sumar_grupos(datos, grupos, a1, a2);
        sumar_grupos_c(datos, grupos, b1, b2);
        if (memcmp(a1, b1, sizeof(a1)) != 0 || memcmp(a2, b2, sizeof(a2)) != 0) {
            fallos++;
        }
    }
    registrar("texturas: autoprueba MMI %s (%d de 64 distintas)", fallos ? "FALLO" : "bien", fallos);
#endif
}

/* --- Formato y clave de una textura ------------------------------------------------------------ */

static u32 log2_techo(u32 v)
{
    u32 r = 0;

    while ((1u << r) < v && r < TAMANIO_MAXIMO_LOG2) {
        r++;
    }
    return r;
}

static void dimension(u32 mascara, int espejo, u32 tamanio_tile, u32 minimo, u32 *log2, int *usa_espejo)
{
    u32 l;

    if (mascara != 0) {
        l = mascara + (espejo ? 1 : 0);
        *usa_espejo = espejo;
    } else {
        l = log2_techo(tamanio_tile);
        *usa_espejo = 0;
    }
    while ((1u << l) < minimo) {
        l++;
    }
    if (l > TAMANIO_MAXIMO_LOG2) {
        l = TAMANIO_MAXIMO_LOG2;
    }
    *log2 = l;
}

static void elegir_formato(const Tile *t, int tlut_ia16, int blanca, FormatoTexturaGs *f)
{
    u32 ancho_tile = texeles_tile(t->uls, t->lrs);
    u32 alto_tile = texeles_tile(t->ult, t->lrt);

    memset(f, 0, sizeof(*f));
    switch (t->formato) {
        case G_IM_FMT_RGBA:
            f->psm = (t->tamanio == G_IM_SIZ_32b) ? PSM_CT32 : PSM_CT16;
            break;
        case G_IM_FMT_CI:
            f->psm = (t->tamanio == G_IM_SIZ_4b) ? PSM_T4 : PSM_T8;
            f->clut = (t->tamanio == G_IM_SIZ_4b) ? 16 : 256;
            break;
        case G_IM_FMT_IA:
            if (t->tamanio == G_IM_SIZ_16b) {
                f->psm = PSM_CT32;
            } else {
                f->psm = (t->tamanio == G_IM_SIZ_4b) ? PSM_T4 : PSM_T8;
                f->clut = (t->tamanio == G_IM_SIZ_4b) ? 16 : 256;
                f->paleta_fija = 1;
                f->indice_paleta_fija = (t->tamanio == G_IM_SIZ_4b) ? PALETA_IA4 : PALETA_IA8;
            }
            break;
        default:
            f->psm = (t->tamanio == G_IM_SIZ_4b) ? PSM_T4 : PSM_T8;
            f->clut = (t->tamanio == G_IM_SIZ_4b) ? 16 : 256;
            f->paleta_fija = 1;
            f->indice_paleta_fija = (t->tamanio == G_IM_SIZ_4b) ? PALETA_I4 : PALETA_I8;
            break;
    }
    (void) tlut_ia16;
    if (blanca) {
        if (f->paleta_fija) {
            f->indice_paleta_fija += PALETA_DESPLAZAMIENTO_BLANCA;
        } else {
            f->psm = PSM_CT32;
            f->clut = 0;
        }
        f->blanca = 1;
    }
    dimension(t->masks, (t->cms & G_TX_MIRROR) != 0, ancho_tile, (f->psm == PSM_T4) ? ANCHO_MINIMO_T4 : ANCHO_MINIMO,
              &f->ancho_log2, &f->espejo_s);
    dimension(t->maskt, (t->cmt & G_TX_MIRROR) != 0, alto_tile, ALTO_MINIMO, &f->alto_log2, &f->espejo_t);
    f->ancho = 1u << f->ancho_log2;
    f->alto = 1u << f->alto_log2;
    f->ancho_bufer = (f->ancho + 63) / 64;
    if ((f->psm == PSM_T8 || f->psm == PSM_T4) && (f->ancho_bufer & 1)) {
        f->ancho_bufer++;
    }
}

static void hash_tile(Hash *h, const Tile *t, int tlut_ia16, int blanca)
{
    hash_palabras(h, ((u32) (blanca != 0) << 31) | ((u32) t->formato << 24) | ((u32) t->tamanio << 16) | t->linea,
                  ((u32) t->tmem << 16) | ((u32) t->paleta << 8) | (u32) tlut_ia16);
    hash_palabras(h, ((u32) t->cms << 24) | ((u32) t->cmt << 16) | ((u32) t->masks << 8) | t->maskt,
                  ((u32) t->shifts << 8) | t->shiftt);
    hash_palabras(h, ((u32) t->uls << 16) | t->ult, ((u32) t->lrs << 16) | t->lrt);
}

/* Mayor coordenada de texel que puede leer la decodificacion (ver coordenada()): con mascara y sin
 * sujetar, hasta el final de la mascara aunque el tile sea mas chico. */
static u32 coordenada_maxima(u32 mascara_log2, int sujeta, u32 tamanio_tile, u32 tamanio_textura)
{
    u32 maxima;

    if (mascara_log2 == 0) {
        return tamanio_tile - 1;
    }
    maxima = (1u << mascara_log2) - 1;
    if (sujeta && tamanio_tile - 1 < maxima) {
        maxima = tamanio_tile - 1;
    }
    if (!sujeta && tamanio_textura - 1 < maxima) {
        maxima = tamanio_textura - 1;
    }
    return maxima;
}

/* Zona de la TMEM [base, fin) que lee la decodificacion de los texeles (fin puede pasar del final
 * de la TMEM: la lectura da la vuelta). Las filas impares leen con las mitades de cada palabra
 * intercambiadas, asi que se cuentan palabras enteras. */
static void zona_texeles(const Tile *t, const FormatoTexturaGs *f, u32 *base, u32 *fin)
{
    u32 x = coordenada_maxima(t->masks, (t->cms & G_TX_CLAMP) != 0, texeles_tile(t->uls, t->lrs), f->ancho);
    u32 y = coordenada_maxima(t->maskt, (t->cmt & G_TX_CLAMP) != 0, texeles_tile(t->ult, t->lrt), f->alto);
    u32 bytes = ((x + 1) * bytes_por_texel_x2(t->tamanio) + 1) / 2;

    *base = (u32) t->tmem * 8;
    *fin = *base + y * (u32) t->linea * 8 + ((bytes + 7) & ~7u);
}

static const Carga *carga_intacta(u32 inicio, u32 fin)
{
    u32 i;

    for (i = cantidad_cargas; i-- > 0;) {
        const Carga *c = &cargas[i];

        if (c->intacta && c->inicio <= inicio && fin <= c->fin) {
            return c;
        }
    }
    return NULL;
}

#if defined(GE_DEV) && defined(_EE)
/* Primeras texturas que no se reconocen por firma, para ver por que. */
static void avisar_clave_lenta(const char *motivo, const Tile *t, u32 inicio, u32 fin)
{
    static int avisos;
    u32 i;

    if (avisos >= 16) {
        return;
    }
    avisos++;
    registrar("TMEM lenta (%s): fmt %u/%u linea %u tmem %u masks %u/%u cm %u/%u tam %u-%u x %u-%u zona %u-%u", motivo,
              t->formato, t->tamanio, t->linea, t->tmem, t->masks, t->maskt, t->cms, t->cmt, t->uls, t->lrs, t->ult,
              t->lrt, (unsigned) inicio, (unsigned) fin);
    for (i = 0; i < cantidad_cargas; i++) {
        registrar("TMEM   carga %u: tipo %u %u-%u intacta %u img %u/%u ancho %u p %u %u %u %u", (unsigned) i,
                  cargas[i].tipo, cargas[i].inicio, cargas[i].fin, cargas[i].intacta, cargas[i].imagen.formato,
                  cargas[i].imagen.tamanio, cargas[i].imagen.ancho, (unsigned) cargas[i].p[0], (unsigned) cargas[i].p[1],
                  (unsigned) cargas[i].p[2], (unsigned) cargas[i].p[3]);
    }
}
#define AVISAR_CLAVE_LENTA(m, t, i, f) avisar_clave_lenta(m, t, i, f)
#else
#define AVISAR_CLAVE_LENTA(m, t, i, f) ((void) 0)
#endif

/* Clave por las firmas de las cargas; 0 si la textura no sale de una sola carga intacta. */
static u64 clave_por_cargas(const Tile *t, int tlut_ia16, int blanca, FormatoTexturaGs *f)
{
    const Carga *texeles;
    u32 base;
    u32 fin;
    Hash h;

    if (t->tamanio == G_IM_SIZ_32b || (t->formato == G_IM_FMT_CI && t->tamanio > G_IM_SIZ_8b)) {
        AVISAR_CLAVE_LENTA("formato", t, 0, 0);
        return 0;
    }
    zona_texeles(t, f, &base, &fin);
    texeles = carga_intacta(base, fin);
    if (texeles == NULL) {
        AVISAR_CLAVE_LENTA("texeles", t, base, fin);
        return 0;
    }
    hash_iniciar(&h, 0x51ED270Bu);
    hash_tile(&h, t, tlut_ia16, blanca);
    hash_palabras(&h, (u32) (texeles->firma >> 32), (u32) texeles->firma);
    hash_palabras(&h, base - texeles->inicio, 0);
    f->paleta_cubierta = PALETA_COMPLETA;
    if (t->formato == G_IM_FMT_CI) {
        /* Las texturas solo cargan los colores que usan (una CI8 de 37 colores carga 37 entradas)
         * y sus texeles no pasan de ahi: la clave sale de la carga intacta que empieza la paleta,
         * que respalda las entradas que cubre. La cache comprueba al decodificar que los texeles
         * no pidan mas (si no, usa la clave por contenido). */
        u32 primera = (t->tamanio == G_IM_SIZ_4b) ? 256 + ((u32) t->paleta << 4) : 256;
        u32 entradas = (t->tamanio == G_IM_SIZ_4b) ? 16 : 256;
        const Carga *paleta = carga_intacta(primera * 8, primera * 8 + 8);
        u32 cubiertas;

        if (paleta == NULL) {
            AVISAR_CLAVE_LENTA("paleta", t, primera * 8, primera * 8 + 8);
            return 0;
        }
        cubiertas = (paleta->fin - primera * 8) / 8;
        f->paleta_cubierta = cubiertas < entradas ? cubiertas : entradas;
        hash_palabras(&h, (u32) (paleta->firma >> 32), (u32) paleta->firma);
        hash_palabras(&h, primera * 8 - paleta->inicio, f->paleta_cubierta);
    }
    return hash_final(&h) | 1;
}

/* Clave por el contenido de la TMEM. */
static u64 clave_por_contenido(const Tile *t, int tlut_ia16, int blanca, const FormatoTexturaGs *f)
{
    Hash h;

    tmem_materializar();
    hash_iniciar(&h, 0x2F7A1C93u);
    hash_tile(&h, t, tlut_ia16, blanca);
    if (t->formato == G_IM_FMT_CI && t->tamanio > G_IM_SIZ_8b) {
        /* Indices de 16 bits: la paleta se puede leer de cualquier parte (no pasa en el juego). */
        hash_bytes(&h, estado_tmem.tmem, BYTES_TMEM);
        return hash_final(&h) & ~(u64) 1;
    }
    if (t->tamanio == G_IM_SIZ_32b) {
        /* Cada texel ocupa 2 bytes en cada mitad de la TMEM (RG abajo, BA arriba). */
        u32 base;
        u32 fin;
        u32 d;

        zona_texeles(t, f, &base, &fin);
        for (d = base; d < fin; d += 8) {
            const u8 *p = &estado_tmem.tmem[d & 0x7F8];
            const u8 *q = &estado_tmem.tmem[0x800 + (d & 0x7F8)];

            hash_palabras(&h, leer32(p), leer32(p + 4));
            hash_palabras(&h, leer32(q), leer32(q + 4));
        }
    } else {
        u32 base;
        u32 fin;
        u32 d;

        zona_texeles(t, f, &base, &fin);
        for (d = base; d < fin; d += 8) {
            const u8 *p = &estado_tmem.tmem[d & (BYTES_TMEM - 8)];

            hash_palabras(&h, leer32(p), leer32(p + 4));
        }
    }
    if (t->formato == G_IM_FMT_CI) {
        /* Toda la paleta, tambien en la variante blanca (clut 0), que toma el alfa de ella. */
        u32 primera = (t->tamanio == G_IM_SIZ_4b) ? 256 + ((u32) t->paleta << 4) : 256;
        u32 entradas = (t->tamanio == G_IM_SIZ_4b) ? 16 : 256;
        u32 i;

        for (i = 0; i < entradas; i += 2) {
            u32 d0 = ((primera + i) * 8) & (BYTES_TMEM - 1);
            u32 d1 = ((primera + i + 1) * 8) & (BYTES_TMEM - 1);

            hash_palabras(&h, ((u32) estado_tmem.tmem[d0] << 8) | estado_tmem.tmem[d0 + 1],
                          ((u32) estado_tmem.tmem[d1] << 8) | estado_tmem.tmem[d1 + 1]);
        }
    }
    return hash_final(&h) & ~(u64) 1;
}

u64 tmem_clave_textura(int tile, int tlut_ia16, int blanca, FormatoTexturaGs *formato)
{
    const Tile *t = &estado_tmem.tiles[tile & 7];
    u64 clave;

    elegir_formato(t, tlut_ia16, blanca, formato);
    clave = clave_por_cargas(t, tlut_ia16, blanca, formato);
    if (clave != 0) {
        estadisticas_tmem.claves_rapidas++;
        return clave;
    }
    estadisticas_tmem.claves_lentas++;
    formato->paleta_cubierta = PALETA_COMPLETA;
    return clave_por_contenido(t, tlut_ia16, blanca, formato);
}

u64 tmem_clave_contenido(int tile, int tlut_ia16, int blanca, FormatoTexturaGs *formato)
{
    const Tile *t = &estado_tmem.tiles[tile & 7];

    elegir_formato(t, tlut_ia16, blanca, formato);
    formato->paleta_cubierta = PALETA_COMPLETA;
    estadisticas_tmem.claves_lentas++;
    return clave_por_contenido(t, tlut_ia16, blanca, formato);
}

u32 tmem_bytes_textura(const FormatoTexturaGs *f)
{
    switch (f->psm) {
        case PSM_CT32:
            return f->ancho * f->alto * 4;
        case PSM_CT16:
            return f->ancho * f->alto * 2;
        case PSM_T8:
            return f->ancho * f->alto;
        default:
            return (f->ancho * f->alto) / 2;
    }
}

/* --- Decodificacion ------------------------------------------------------------------------------ */

/* Coordenada del texel como la calcula el RDP: limite del tile si sujeta o no hay mascara,
 * espejo con el bit siguiente a la mascara y despues la mascara. */
static inline u32 coordenada(u32 c, u32 mascara_log2, int espejo, int sujeta, u32 tamanio_tile)
{
    if ((sujeta || mascara_log2 == 0) && c >= tamanio_tile) {
        c = tamanio_tile - 1;
    }
    if (mascara_log2 == 0) {
        return c;
    }
    if (espejo && ((c >> mascara_log2) & 1)) {
        c = ~c;
    }
    return c & ((1u << mascara_log2) - 1);
}

/* Lee un texel de la TMEM como lo haria el RDP con el tile dado. */
static inline u32 leer_crudo(const Tile *t, u32 x, u32 y)
{
    u32 base = (u32) t->tmem * 8 + y * (u32) t->linea * 8;
    u32 xor_fila = (y & 1) ? 4 : 0;

    switch (t->tamanio) {
        case G_IM_SIZ_4b: {
            u8 b = estado_tmem.tmem[((base + (x >> 1)) ^ xor_fila) & (BYTES_TMEM - 1)];

            return (x & 1) ? (b & 0xF) : (b >> 4);
        }
        case G_IM_SIZ_8b:
            return estado_tmem.tmem[((base + x) ^ xor_fila) & (BYTES_TMEM - 1)];
        case G_IM_SIZ_16b: {
            u32 d = ((base + x * 2) ^ xor_fila) & (BYTES_TMEM - 1);

            return ((u32) estado_tmem.tmem[d] << 8) | estado_tmem.tmem[(d + 1) & (BYTES_TMEM - 1)];
        }
        default: {
            u32 d = ((base + x * 2) ^ xor_fila) & 0x7FF;
            u32 rg = ((u32) estado_tmem.tmem[d] << 8) | estado_tmem.tmem[(d + 1) & 0x7FF];
            u32 ba = ((u32) estado_tmem.tmem[0x800 + d] << 8) | estado_tmem.tmem[0x800 + ((d + 1) & 0x7FF)];

            return (rg << 16) | ba;
        }
    }
}

/* Alfa del GS: 0x80 es opaco. */
static inline u32 rgba16_a_ct32(u32 c)
{
    u32 r = (c >> 11) & 0x1F;
    u32 g = (c >> 6) & 0x1F;
    u32 b = (c >> 1) & 0x1F;

    r = (r << 3) | (r >> 2);
    g = (g << 3) | (g >> 2);
    b = (b << 3) | (b >> 2);
    return r | (g << 8) | (b << 16) | ((c & 1) ? 0x80000000u : 0);
}

static inline u32 ia16_a_ct32(u32 c)
{
    u32 i = c >> 8;
    u32 a = c & 0xFF;

    return i | (i << 8) | (i << 16) | (((a + 1) >> 1) << 24);
}

static inline u16 rgba16_a_ct16(u32 c)
{
    u32 r = (c >> 11) & 0x1F;
    u32 g = (c >> 6) & 0x1F;
    u32 b = (c >> 1) & 0x1F;

    return (u16) (r | (g << 5) | (b << 10) | ((c & 1) << 15));
}

void tmem_generar_paleta_fija(int indice, u32 *paleta, u32 *entradas)
{
    u32 i;

    if (indice >= PALETA_I4_BLANCA) {
        tmem_generar_paleta_fija(indice - PALETA_DESPLAZAMIENTO_BLANCA, paleta, entradas);
        for (i = 0; i < *entradas; i++) {
            paleta[i] |= 0x00FFFFFFu;
        }
        return;
    }
    switch (indice) {
        case PALETA_I4:
            for (i = 0; i < 16; i++) {
                u32 v = i * 17;

                paleta[i] = v | (v << 8) | (v << 16) | (((v + 1) >> 1) << 24);
            }
            *entradas = 16;
            break;
        case PALETA_IA4:
            for (i = 0; i < 16; i++) {
                u32 v = ((i >> 1) * 255) / 7;

                paleta[i] = v | (v << 8) | (v << 16) | ((i & 1) ? 0x80000000u : 0);
            }
            *entradas = 16;
            break;
        case PALETA_I8:
            for (i = 0; i < 256; i++) {
                paleta[i] = i | (i << 8) | (i << 16) | (((i + 1) >> 1) << 24);
            }
            *entradas = 256;
            break;
        default:
            for (i = 0; i < 256; i++) {
                u32 v = (i >> 4) * 17;
                u32 a = (i & 0xF) * 17;

                paleta[i] = v | (v << 8) | (v << 16) | (((a + 1) >> 1) << 24);
            }
            *entradas = 256;
            break;
    }
}

/* Alfa del GS (0 a 0x80) de un texel crudo, para la variante blanca. */
static u32 alfa_texel(const Tile *t, int tlut_ia16, u32 c)
{
    switch (t->formato) {
        case G_IM_FMT_RGBA:
            if (t->tamanio == G_IM_SIZ_32b) {
                return ((c & 0xFF) + 1) >> 1;
            }
            return (c & 1) ? 0x80 : 0;
        case G_IM_FMT_IA:
            if (t->tamanio == G_IM_SIZ_16b) {
                return ((c & 0xFF) + 1) >> 1;
            }
            if (t->tamanio == G_IM_SIZ_8b) {
                return (((c & 0xF) * 17) + 1) >> 1;
            }
            return (c & 1) ? 0x80 : 0;
        case G_IM_FMT_CI: {
            u32 primera = (t->tamanio == G_IM_SIZ_4b) ? 256 + ((u32) t->paleta << 4) : 256;
            u32 d = ((primera + c) * 8) & (BYTES_TMEM - 1);
            u32 e = ((u32) estado_tmem.tmem[d] << 8) | estado_tmem.tmem[d + 1];

            if (tlut_ia16) {
                return ((e & 0xFF) + 1) >> 1;
            }
            return (e & 1) ? 0x80 : 0;
        }
        default:
            if (t->tamanio == G_IM_SIZ_4b) {
                return ((c * 17) + 1) >> 1;
            }
            return ((c & 0xFF) + 1) >> 1;
    }
}

u32 tmem_paleta_usada;

void tmem_decodificar(int tile, int tlut_ia16, const FormatoTexturaGs *f, u8 *texeles, u32 *paleta)
{
    const Tile *t = &estado_tmem.tiles[tile & 7];
    u32 ancho_tile = texeles_tile(t->uls, t->lrs);
    u32 alto_tile = texeles_tile(t->ult, t->lrt);
    int espejo_s = (t->cms & G_TX_MIRROR) != 0;
    int espejo_t = (t->cmt & G_TX_MIRROR) != 0;
    int sujeta_s = (t->cms & G_TX_CLAMP) != 0;
    int sujeta_t = (t->cmt & G_TX_CLAMP) != 0;
    u32 indice_maximo = 0;
    u32 x;
    u32 y;

    tmem_materializar();
    for (y = 0; y < f->alto; y++) {
        u32 ty = coordenada(y, t->maskt, espejo_t, sujeta_t, alto_tile);

        for (x = 0; x < f->ancho; x++) {
            u32 tx = coordenada(x, t->masks, espejo_s, sujeta_s, ancho_tile);
            u32 c;

            c = leer_crudo(t, tx, ty);
            if (c > indice_maximo) {
                indice_maximo = c;
            }
            switch (f->psm) {
                case PSM_CT32: {
                    u32 v;

                    if (f->blanca) {
                        v = 0x00FFFFFFu | (alfa_texel(t, tlut_ia16, c) << 24);
                    } else if (t->formato == G_IM_FMT_IA) {
                        v = ia16_a_ct32(c);
                    } else {
                        v = (c >> 24) | (((c >> 16) & 0xFF) << 8) | (((c >> 8) & 0xFF) << 16) | ((((c & 0xFF) + 1) >> 1) << 24);
                    }
                    memcpy(texeles + (y * f->ancho + x) * 4, &v, 4);
                    break;
                }
                case PSM_CT16: {
                    u16 v = rgba16_a_ct16(c);

                    memcpy(texeles + (y * f->ancho + x) * 2, &v, 2);
                    break;
                }
                case PSM_T8:
                    texeles[y * f->ancho + x] = (u8) c;
                    break;
                default: {
                    u8 *b = &texeles[(y * f->ancho + x) >> 1];

                    if (x & 1) {
                        *b = (u8) ((*b & 0x0F) | (c << 4));
                    } else {
                        *b = (u8) ((*b & 0xF0) | (c & 0xF));
                    }
                    break;
                }
            }
        }
    }
    tmem_paleta_usada = (t->formato == G_IM_FMT_CI) ? indice_maximo + 1 : 0;
    if (paleta != NULL && t->formato == G_IM_FMT_CI) {
        u32 primera = (t->tamanio == G_IM_SIZ_4b) ? 256 + ((u32) t->paleta << 4) : 256;
        u32 i;

        for (i = 0; i < f->clut; i++) {
            u32 d = ((primera + i) * 8) & (BYTES_TMEM - 1);
            u32 c = ((u32) estado_tmem.tmem[d] << 8) | estado_tmem.tmem[d + 1];

            paleta[i] = tlut_ia16 ? ia16_a_ct32(c) : rgba16_a_ct32(c);
        }
    }
}
