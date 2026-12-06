#include <tamtypes.h>
#include <kernel.h>
#include <dmaKit.h>
#include <gsKit.h>
#include <gs_gp.h>
#include <gif_tags.h>
#include <string.h>

#include <ultra64.h>

#include "sistema/sistema_ps2.h"
#include "graficos/sintetizador_gs.h"
#include "depuracion/medidor_rendimiento.h"

/* Paquetes del GS armados como cadena de DMA: etiquetas CNT con datos GIF y etiquetas REF que
 * apuntan a las texturas ya convertidas, para no copiarlas. Hay dos paquetes: mientras el GS
 * dibuja uno, el EE arma el siguiente. */

/* 1 MB de paquete y 512 KB de texturas por bufer: los dos tienen que caber por debajo de 16 MB
 * junto al resto de los datos del juego. Un cuadro que no cabe se envia en varios paquetes y una
 * textura que no cabe se copia dentro del paquete. */
#define QWORDS_PAQUETE      (64 * 1024)
#define BYTES_TEXTURAS      (512 * 1024)
#define MAX_NLOOP_GIF       0x7FF8
#define MAX_QWC_DMA         0xFFFF
#define DESPLAZAMIENTO_X    (2048 - GS_ANCHO / 2)
#define DESPLAZAMIENTO_Y    (2048 - GS_ALTO / 2)

#define ETIQUETA_DMA_CNT    (1ULL << 28)
#define ETIQUETA_DMA_REF    (3ULL << 28)
#define ETIQUETA_DMA_END    (7ULL << 28)

typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} Qword __attribute__((aligned(16)));

typedef struct {
    Qword datos[QWORDS_PAQUETE] __attribute__((aligned(64)));
    u8 texturas[BYTES_TEXTURAS] __attribute__((aligned(64)));
} BuferCuadro;

static BuferCuadro bufers[2];
static int bufer_actual;
static Qword *inicio;
static Qword *cursor;
static Qword *limite;
static Qword *etiqueta_cnt;       /* CNT abierto: su QWC se completa al cerrarlo */
static Qword *etiqueta_prim;      /* tanda de primitivas abierta */
static u32 vertices_tanda;
static u32 prim_tanda;
static u32 bytes_texturas_usados;
static int dma_en_curso;

static GSGLOBAL *gs;
static int buffer_dibujo;
static volatile int buffer_pantalla;
static volatile int volteo_pendiente = -1;
static volatile int buffer_en_gs = -1;          /* cuadro enviado cuyo FINISH aun no llego */
static volatile u32 buffers_terminados = 3;
static int envio_en_cuadro;
static volatile u32 ciclos_inicio_gs;
static volatile u32 ciclos_gs_cuadro;

#define IMR_SOLO_FINISH 0x7D00
static volatile int pantalla_negra = 1;
/* La pantalla de fallo reinicia el GS y dibuja con scr_printf: desde entonces el juego no le
 * envia nada y el retrazo no toca la salida de video (si no, al fallar durante una carga, con la
 * pantalla en negro, el retrazo apagaria la salida que arma init_scr). */
static volatile int pantalla_cedida;
static EstadoGs ultimo_estado;
static int estado_valido;

EstadisticasGs estadisticas_gs;

static inline u64 etiqueta_gif(u32 nloop, int eop, int pre, u32 prim, int flg, u32 nreg)
{
    return (u64) (nloop & 0x7FFF) | ((u64) (eop & 1) << 15) | ((u64) (pre & 1) << 46) | ((u64) (prim & 0x7FF) << 47) |
           ((u64) (flg & 3) << 58) | ((u64) (nreg & 0xF) << 60);
}

static void abrir_cnt(void)
{
    etiqueta_cnt = cursor++;
    etiqueta_cnt->d[0] = ETIQUETA_DMA_CNT;
    etiqueta_cnt->d[1] = 0;
}

static void cerrar_prims(void)
{
    if (etiqueta_prim != NULL) {
        etiqueta_prim->d[0] = (etiqueta_prim->d[0] & ~0x7FFFULL) | vertices_tanda;
        etiqueta_prim = NULL;
    }
}

static void cerrar_cnt(void)
{
    u32 qwc;

    cerrar_prims();
    qwc = (u32) (cursor - etiqueta_cnt - 1);
    etiqueta_cnt->d[0] = ETIQUETA_DMA_CNT | qwc;
}

static void esperar_dma(void)
{
    if (dma_en_curso) {
        u32 t0 = leer_ciclos_ee();
        u32 espera;

        dmaKit_wait(DMA_CHANNEL_GIF, 0);
        espera = leer_ciclos_ee() - t0;
        estadisticas_gs.ciclos_espera_dma += espera;
#ifdef GE_DEBUG
        medidor_sumar(MEDIDA_ESPERA_GS, espera);
#endif
        dma_en_curso = 0;
    }
}

/* Antes de arrancar un envio el anterior tiene que haber terminado; asi el otro bufer queda libre
 * para seguir armando mientras el GS dibuja. */
static void enviar_paquete(void)
{
    if (pantalla_cedida) {
        dma_en_curso = 0;
        return;
    }
    esperar_dma();
    cursor->d[0] = ETIQUETA_DMA_END;
    cursor->d[1] = 0;
    cursor++;
    estadisticas_gs.qwords_paquete += (u32) (cursor - inicio);
    if (!envio_en_cuadro) {
        ciclos_inicio_gs = leer_ciclos_ee();
        envio_en_cuadro = 1;
    }
    /* Las texturas referenciadas con REF estan fuera del paquete: se vacia toda la cache. */
    FlushCache(0);
    dmaKit_send_chain(DMA_CHANNEL_GIF, inicio, 0);
    dma_en_curso = 1;
}

static void preparar_paquete(int indice)
{
    bufer_actual = indice;
    inicio = bufers[indice].datos;
    cursor = inicio;
    limite = inicio + QWORDS_PAQUETE - 64;
    bytes_texturas_usados = 0;
    etiqueta_prim = NULL;
    abrir_cnt();
}

/* Si el paquete se llena a mitad de cuadro se envia lo armado y se sigue en el otro bufer. */
static void paquete_lleno(void)
{
    int siguiente = bufer_actual ^ 1;

    cerrar_cnt();
    enviar_paquete();
    preparar_paquete(siguiente);
    estado_valido = 0;
}

static inline void reservar(u32 qwords)
{
    if (cursor + qwords + 4 >= limite) {
        paquete_lleno();
    }
    if ((u32) (cursor - etiqueta_cnt) + qwords >= MAX_QWC_DMA) {
        cerrar_cnt();
        abrir_cnt();
    }
}

static inline void escribir_ad(u32 registro, u64 valor)
{
    cursor->d[0] = valor;
    cursor->d[1] = registro;
    cursor++;
}

static Qword *abrir_ad(u32 cantidad)
{
    Qword *etiqueta;

    cerrar_prims();
    reservar(cantidad + 1);
    etiqueta = cursor++;
    etiqueta->d[0] = etiqueta_gif(cantidad, 1, 0, 0, GIF_FLG_PACKED, 1);
    etiqueta->d[1] = GIF_REG_AD;
    return etiqueta;
}

/* Interrupcion del GS: solo FINISH esta sin enmascarar. Marca el cuadro terminado, mide cuanto
 * tardo el GS desde el primer envio y rearma el evento. */
static s32 manejador_gs(s32 causa)
{
    (void) causa;
    if (*GS_CSR & 2) {
        if (buffer_en_gs >= 0) {
            buffers_terminados |= 1u << buffer_en_gs;
            buffer_en_gs = -1;
            ciclos_gs_cuadro = leer_ciclos_ee() - ciclos_inicio_gs;
        }
        *GS_CSR = 2;
    }
    ExitHandler();
    return 0;
}

u32 gs_ciclos_ultimo_cuadro(void)
{
    return ciclos_gs_cuadro;
}

u64 gs_registro_frame(int buffer, u32 mascara)
{
    return GS_SET_FRAME(gs->ScreenBuffer[buffer] / 8192, GS_ANCHO / 64, gs->PSM, mascara);
}

u64 gs_registro_zbuf(int escribir)
{
    return GS_SET_ZBUF(gs->ZBuffer / 8192, gs->PSMZ, escribir ? 0 : 1);
}

u32 gs_vram_inicio_texturas(void)
{
    return ((gs->CurrentPointer + 8191) & ~8191u) / 256;
}

u32 gs_vram_fin_texturas(void)
{
    return (4u * 1024u * 1024u) / 256;
}

void gs_inicializar(void)
{
    gs = gsKit_init_global_custom(16 * 1024, 16 * 1024);
    gs->Mode = GS_MODE_NTSC;
    /* Entrelazado por campos: gsKit calcula MAGV = 480 / 448 - 1 = 0 y en modo FRAME le restaria 1,
     * con lo que DISPLAY recibiria MAGV = -1 extendido a 64 bits (ancho y alto de la pantalla a
     * unos). */
    gs->Interlace = GS_INTERLACED;
    gs->Field = GS_FIELD;
    gs->Width = GS_ANCHO;
    gs->Height = GS_ALTO;
    /* Color de 16 bits con tramado (como el RDP) y Z de 24 bits: deja ~1.8 MB para texturas. */
    gs->PSM = GS_PSM_CT16S;
    gs->PSMZ = GS_PSMZ_24;
    gs->DoubleBuffering = GS_SETTING_ON;
    gs->ZBuffering = GS_SETTING_ON;
    gs->Dithering = GS_SETTING_ON;
    gs->PrimAlphaEnable = GS_SETTING_OFF;

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);
    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    buffer_pantalla = 0;
    GS_SET_DISPFB2(gs->ScreenBuffer[0] / 8192, GS_ANCHO / 64, gs->PSM, 0, 0);
    *GS_CSR = 2;
    AddIntcHandler(INTC_GS, manejador_gs, 0);
    EnableIntc(INTC_GS);
    GsPutIMR(IMR_SOLO_FINISH);
    registrar("GS: %dx%d, buffers %x %x, Z %x, texturas desde %x", GS_ANCHO, GS_ALTO, (unsigned) gs->ScreenBuffer[0],
              (unsigned) gs->ScreenBuffer[1], (unsigned) gs->ZBuffer, (unsigned) gs_vram_inicio_texturas() * 256);
}

void gs_comenzar_cuadro(int buffer)
{
    Qword *e;

    preparar_paquete(bufer_actual ^ 1);
    buffer_dibujo = buffer & 1;
    estado_valido = 0;
    envio_en_cuadro = 0;
    memset(&estadisticas_gs, 0, sizeof(estadisticas_gs));

    e = abrir_ad(7);
    (void) e;
    escribir_ad(GS_REG_FRAME_1, gs_registro_frame(buffer_dibujo, 0));
    escribir_ad(GS_REG_ZBUF_1, gs_registro_zbuf(1));
    escribir_ad(GS_REG_XYOFFSET_1, GS_SET_XYOFFSET(DESPLAZAMIENTO_X << 4, DESPLAZAMIENTO_Y << 4));
    escribir_ad(GS_REG_PRMODECONT, 1);
    escribir_ad(GS_REG_COLCLAMP, GS_SET_COLCLAMP(1));
    escribir_ad(GS_REG_DTHE, GS_SET_DTHE(1));
    escribir_ad(GS_REG_TEXA, GS_SET_TEXA(0x00, 0, 0x80));
}

/* Con interrupciones desactivadas o desde el retrazo: anota el buffer cuyo FINISH ya llego. Si
 * la interrupcion del GS no lo vio antes, el tiempo del GS se cuenta hasta este momento. */
static void registrar_fin(void)
{
    if (buffer_en_gs >= 0 && (*GS_CSR & 2)) {
        buffers_terminados |= 1u << buffer_en_gs;
        buffer_en_gs = -1;
        ciclos_gs_cuadro = leer_ciclos_ee() - ciclos_inicio_gs;
    }
}

/* El bit FINISH del CSR indica cuando el GS termino todo lo anterior. Antes de borrarlo para este
 * cuadro tiene que haber llegado el del cuadro anterior. */
void gs_terminar_cuadro(void)
{
    abrir_ad(1);
    escribir_ad(GS_REG_FINISH, 0);
    cerrar_cnt();
#ifdef GE_DEBUG
    medidor_inicio(MEDIDA_ESPERA_GS);
#endif
    while (buffer_en_gs >= 0 && !pantalla_cedida) {
        DIntr();
        registrar_fin();
        EIntr();
    }
#ifdef GE_DEBUG
    medidor_fin(MEDIDA_ESPERA_GS);
#endif
    DIntr();
    buffers_terminados &= ~(1u << buffer_dibujo);
    *GS_CSR = 2;
    buffer_en_gs = buffer_dibujo;
    EIntr();
    enviar_paquete();
}

void gs_mostrar_buffer(int buffer)
{
    volteo_pendiente = buffer & 1;
}

int gs_buffer_en_pantalla(void)
{
    return buffer_pantalla;
}

int gs_volteo_pendiente(void)
{
    return volteo_pendiente >= 0;
}

void gs_pantalla_negra(int negra)
{
    pantalla_negra = negra;
}

void gs_ceder_pantalla(void)
{
    /* Puede llamarse desde el manejador de excepciones: nada de llamadas al kernel. */
    pantalla_cedida = 1;
    if (dma_en_curso) {
        dmaKit_wait(DMA_CHANNEL_GIF, 0);
        dma_en_curso = 0;
    }
}

void gs_desplazar_pantalla(int lineas)
{
    static int actual;

    if (lineas != actual) {
        gsKit_set_display_offset(gs, 0, lineas);
        actual = lineas;
    }
}

/* Interrupcion de VBLANK: cambia el buffer que se ve solo cuando el GS termino de dibujarlo. */
void gs_en_vblank(void)
{
    int pendiente = volteo_pendiente;

    if (pantalla_cedida) {
        return;
    }
    registrar_fin();
    if (pendiente >= 0 && (buffers_terminados & (1u << pendiente))) {
        GS_SET_DISPFB2(gs->ScreenBuffer[pendiente] / 8192, GS_ANCHO / 64, gs->PSM, 0, 0);
        buffer_pantalla = pendiente;
        volteo_pendiente = -1;
    }
    GS_SET_PMODE(0, pantalla_negra ? 0 : 1, 0, 0, 0, 0x80);
}

void gs_aplicar_estado(const EstadoGs *e)
{
    u32 cambios = 0;
    Qword *etiqueta;
    u64 frame;

    if (estado_valido && memcmp(e, &ultimo_estado, sizeof(*e)) == 0) {
        return;
    }
    etiqueta = abrir_ad(12);
    if (!estado_valido || e->tex0 != ultimo_estado.tex0) {
        escribir_ad(GS_REG_TEX0_1, e->tex0);
        cambios++;
    }
    if (!estado_valido || e->tex1 != ultimo_estado.tex1) {
        escribir_ad(GS_REG_TEX1_1, e->tex1);
        cambios++;
    }
    if (!estado_valido || e->clamp != ultimo_estado.clamp) {
        escribir_ad(GS_REG_CLAMP_1, e->clamp);
        cambios++;
    }
    if (!estado_valido || e->alpha != ultimo_estado.alpha) {
        escribir_ad(GS_REG_ALPHA_1, e->alpha);
        cambios++;
    }
    if (!estado_valido || e->test != ultimo_estado.test) {
        escribir_ad(GS_REG_TEST_1, e->test);
        cambios++;
    }
    if (!estado_valido || e->zbuf != ultimo_estado.zbuf) {
        escribir_ad(GS_REG_ZBUF_1, e->zbuf);
        cambios++;
    }
    if (!estado_valido || e->fogcol != ultimo_estado.fogcol) {
        escribir_ad(GS_REG_FOGCOL, e->fogcol);
        cambios++;
    }
    if (!estado_valido || e->scissor != ultimo_estado.scissor) {
        escribir_ad(GS_REG_SCISSOR_1, e->scissor);
        cambios++;
    }
    if (!estado_valido || e->texa != ultimo_estado.texa) {
        escribir_ad(GS_REG_TEXA, e->texa);
        cambios++;
    }
    if (!estado_valido || e->fba != ultimo_estado.fba) {
        escribir_ad(GS_REG_FBA_1, e->fba);
        cambios++;
    }
    if (!estado_valido || e->dither != ultimo_estado.dither) {
        escribir_ad(GS_REG_DTHE, e->dither);
        cambios++;
    }
    if (!estado_valido || e->mascara_color != ultimo_estado.mascara_color) {
        frame = gs_registro_frame(buffer_dibujo, e->mascara_color);
        escribir_ad(GS_REG_FRAME_1, frame);
        cambios++;
    }
    etiqueta->d[0] = etiqueta_gif(cambios, 1, 0, 0, GIF_FLG_PACKED, 1);
    ultimo_estado = *e;
    estado_valido = 1;
    estadisticas_gs.cambios_estado++;
}

static void abrir_tanda(u32 prim)
{
    cerrar_prims();
    reservar(1);
    etiqueta_prim = cursor++;
    /* Registros por vertice: ST, RGBAQ, XYZF2 (el Q se toma del ST). */
    etiqueta_prim->d[0] = etiqueta_gif(0, 1, 1, prim, GIF_FLG_PACKED, 3);
    etiqueta_prim->d[1] = (u64) GIF_REG_ST | ((u64) GIF_REG_RGBAQ << 4) | ((u64) GIF_REG_XYZF2 << 8);
    prim_tanda = prim;
    vertices_tanda = 0;
}

static inline void escribir_vertice(const VerticeGs *v)
{
    s32 x = (s32) ((v->x + (float) DESPLAZAMIENTO_X) * 16.0f);
    s32 y = (s32) ((v->y + (float) DESPLAZAMIENTO_Y) * 16.0f);

    if (x < 0) {
        x = 0;
    } else if (x > 0xFFFF) {
        x = 0xFFFF;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 0xFFFF) {
        y = 0xFFFF;
    }
    cursor[0].f[0] = v->s;
    cursor[0].f[1] = v->t;
    cursor[0].f[2] = v->q;
    cursor[0].w[3] = 0;
    cursor[1].w[0] = v->r;
    cursor[1].w[1] = v->g;
    cursor[1].w[2] = v->b;
    cursor[1].w[3] = v->a;
    cursor[2].w[0] = (u32) x;
    cursor[2].w[1] = (u32) y;
    cursor[2].w[2] = (v->z & 0xFFFFFF) << 4;
    cursor[2].w[3] = (u32) v->niebla << 4;
    cursor += 3;
}

void gs_triangulo(const VerticeGs *a, const VerticeGs *b, const VerticeGs *c)
{
    u32 prim = GIF_PRIM_TRIANGLE | ultimo_estado.prim;

    if (etiqueta_prim == NULL || prim_tanda != prim || vertices_tanda + 3 > MAX_NLOOP_GIF) {
        abrir_tanda(prim);
    }
    reservar(9);
    if (etiqueta_prim == NULL) {
        abrir_tanda(prim);
    }
    escribir_vertice(a);
    escribir_vertice(b);
    escribir_vertice(c);
    vertices_tanda += 3;
    estadisticas_gs.triangulos++;
}

void gs_sprite(const VerticeGs *a, const VerticeGs *b)
{
    u32 prim = GIF_PRIM_SPRITE | ultimo_estado.prim;

    if (etiqueta_prim == NULL || prim_tanda != prim || vertices_tanda + 2 > MAX_NLOOP_GIF) {
        abrir_tanda(prim);
    }
    reservar(6);
    if (etiqueta_prim == NULL) {
        abrir_tanda(prim);
    }
    escribir_vertice(a);
    escribir_vertice(b);
    vertices_tanda += 2;
    estadisticas_gs.sprites++;
}

u8 *gs_reservar_bufer_textura(u32 bytes)
{
    u8 *p;

    bytes = (bytes + 15) & ~15u;
    if (bytes_texturas_usados + bytes > BYTES_TEXTURAS) {
        return NULL;
    }
    p = bufers[bufer_actual].texturas + bytes_texturas_usados;
    bytes_texturas_usados += bytes;
    return p;
}

static int es_bufer_textura(const void *datos)
{
    const u8 *p = (const u8 *) datos;
    const u8 *base = bufers[bufer_actual].texturas;

    return p >= base && p < base + BYTES_TEXTURAS;
}

void gs_subir_imagen(u32 tbp, u32 tbw, u32 psm, u32 x, u32 y, u32 w, u32 h, const void *datos, u32 bytes)
{
    u32 qwords = (bytes + 15) / 16;
    const u8 *origen = (const u8 *) datos;

    abrir_ad(4);
    escribir_ad(GS_REG_BITBLTBUF, GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm));
    escribir_ad(GS_REG_TRXPOS, GS_SET_TRXPOS(0, 0, x, y, 0));
    escribir_ad(GS_REG_TRXREG, GS_SET_TRXREG(w, h));
    escribir_ad(GS_REG_TRXDIR, GS_SET_TRXDIR(0));
    while (qwords > 0) {
        u32 n = qwords > MAX_NLOOP_GIF ? MAX_NLOOP_GIF : qwords;

        reservar(2);
        cursor->d[0] = etiqueta_gif(n, 1, 0, 0, GIF_FLG_IMAGE, 0);
        cursor->d[1] = 0;
        cursor++;
        if (es_bufer_textura(origen) && ((u32) origen & 15) == 0) {
            /* Los datos ya viven en el bufer del cuadro: una etiqueta REF evita copiarlos. */
            cerrar_cnt();
            cursor->d[0] = ETIQUETA_DMA_REF | n | ((u64) ((u32) origen & 0x0FFFFFFF) << 32);
            cursor->d[1] = 0;
            cursor++;
            abrir_cnt();
        } else {
            reservar(n);
            memcpy(cursor, origen, n * 16);
            cursor += n;
        }
        origen += n * 16;
        qwords -= n;
    }
    abrir_ad(1);
    escribir_ad(GS_REG_TEXFLUSH, 0);
    /* Una CLUT nueva en la misma direccion solo se carga si se vuelve a escribir TEX0. */
    ultimo_estado.tex0 = ~0ULL;
    estadisticas_gs.subidas++;
    estadisticas_gs.bytes_subidos += bytes;
}

/* Z: un sprite que solo escribe Z (FBMSK con todos los bits del color enmascarados). */
void gs_limpiar_z(int x0, int y0, int x1, int y1)
{
    VerticeGs a;
    VerticeGs b;

    abrir_ad(5);
    escribir_ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    escribir_ad(GS_REG_ZBUF_1, gs_registro_zbuf(1));
    escribir_ad(GS_REG_FRAME_1, gs_registro_frame(buffer_dibujo, 0xFFFFFFFF));
    escribir_ad(GS_REG_SCISSOR_1, GS_SET_SCISSOR(0, GS_ANCHO - 1, 0, GS_ALTO - 1));
    escribir_ad(GS_REG_PRIM, GIF_PRIM_SPRITE);
    estado_valido = 0;
    memset(&a, 0, sizeof(a));
    memset(&b, 0, sizeof(b));
    a.x = (float) x0;
    a.y = (float) y0;
    b.x = (float) x1;
    b.y = (float) y1;
    a.z = b.z = 0;
    abrir_tanda(GIF_PRIM_SPRITE);
    reservar(6);
    escribir_vertice(&a);
    escribir_vertice(&b);
    vertices_tanda += 2;
}

void gs_rellenar(int x0, int y0, int x1, int y1, u8 r, u8 g, u8 b, u8 a)
{
    VerticeGs v0;
    VerticeGs v1;

    abrir_ad(4);
    escribir_ad(GS_REG_TEST_1, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    escribir_ad(GS_REG_ZBUF_1, gs_registro_zbuf(0));
    escribir_ad(GS_REG_FRAME_1, gs_registro_frame(buffer_dibujo, 0));
    escribir_ad(GS_REG_ALPHA_1, GS_SET_ALPHA(0, 1, 0, 1, 0));
    estado_valido = 0;
    memset(&v0, 0, sizeof(v0));
    v0.x = (float) x0;
    v0.y = (float) y0;
    v0.r = r;
    v0.g = g;
    v0.b = b;
    v0.a = a;
    v1 = v0;
    v1.x = (float) x1;
    v1.y = (float) y1;
    abrir_tanda(GIF_PRIM_SPRITE);
    reservar(6);
    escribir_vertice(&v0);
    escribir_vertice(&v1);
    vertices_tanda += 2;
}
