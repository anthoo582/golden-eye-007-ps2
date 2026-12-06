#include <tamtypes.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <gs_gp.h>
#include <libpad.h>

#include <ultra64.h>

#include "depuracion/medidor_rendimiento.h"
#include "graficos/sintetizador_gs.h"
#include "graficos/cache_texturas.h"
#include "graficos/memoria_texturas.h"
#include "graficos/estado_gbi.h"
#include "entrada/mandos.h"
#include "memoria/bancos_memoria.h"
#include "personajes/personajes.h"
#include "armas/explosiones.h"

#ifdef GE_DEBUG

/* Panel de rendimiento dibujado directamente con el GS al final de cada cuadro. La fuente es la
 * de 8x8 de libdebug (msx), subida una vez como textura T4 de 128x128 con una CLUT de dos
 * colores. */

#define COLUMNAS_FUENTE   16
#define LADO_FUENTE       128
#define ANCHO_LETRA       8
#define ALTO_LETRA        16
#define MARGEN            8
#define LINEAS_PANEL      8
#define COLUMNAS_PANEL    78
#define ZTST_SIEMPRE      1
#define ATST_MAYOR        6

extern unsigned char msx[];
extern unsigned char __start[];
extern const unsigned char _etext[];

static u32 tbp_fuente;
static u32 cbp_fuente;
static int fuente_subida;
static int visible;
static u16 botones_anteriores;
static u8 imagen_fuente[LADO_FUENTE * LADO_FUENTE / 2] __attribute__((aligned(16)));
static u32 clut_fuente[16] __attribute__((aligned(16)));
static char lineas[LINEAS_PANEL][COLUMNAS_PANEL + 1];

void panel_rendimiento_inicializar(void)
{
    int c;

    tbp_fuente = cache_texturas_reservar_permanente(64);
    cbp_fuente = tbp_fuente + 32;
    memset(imagen_fuente, 0, sizeof(imagen_fuente));
    for (c = 0; c < 256; c++) {
        int x0 = (c % COLUMNAS_FUENTE) * 8;
        int y0 = (c / COLUMNAS_FUENTE) * 8;
        int y;

        for (y = 0; y < 8; y++) {
            u8 fila = msx[c * 8 + y];
            int x;

            for (x = 0; x < 8; x++) {
                if (fila & (0x80 >> x)) {
                    int i = (y0 + y) * LADO_FUENTE + x0 + x;

                    imagen_fuente[i >> 1] |= (u8) ((i & 1) ? 0x10 : 0x01);
                }
            }
        }
    }
    memset(clut_fuente, 0, sizeof(clut_fuente));
    clut_fuente[1] = 0x80FFFFFFu;
}

static void estado_texto(EstadoGs *e)
{
    memset(e, 0, sizeof(*e));
    e->tex0 = GS_SET_TEX0(tbp_fuente, LADO_FUENTE / 64, PSM_TEX_T4, 7, 7, 1, 0, cbp_fuente, 0, 0, 0, 1);
    e->tex1 = GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    e->clamp = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    e->alpha = GS_SET_ALPHA(0, 1, 0, 1, 0);
    e->test = GS_SET_TEST(1, ATST_MAYOR, 0, 0, 0, 0, 1, ZTST_SIEMPRE);
    e->zbuf = gs_registro_zbuf(0);
    e->scissor = GS_SET_SCISSOR(0, GS_ANCHO - 1, 0, GS_ALTO - 1);
    e->texa = GS_SET_TEXA(0, 0, 0x80);
    e->prim = GS_PRIM_TME | GS_PRIM_ABE;
}

static void dibujar_fondo(int lineas_usadas)
{
    EstadoGs e;
    VerticeGs a;
    VerticeGs b;

    estado_texto(&e);
    e.prim = GS_PRIM_ABE;
    gs_aplicar_estado(&e);
    memset(&a, 0, sizeof(a));
    a.x = MARGEN - 4;
    a.y = MARGEN - 4;
    a.a = 0x60;
    a.q = 1.0f;
    b = a;
    b.x = MARGEN + COLUMNAS_PANEL * ANCHO_LETRA + 4;
    b.y = MARGEN + lineas_usadas * ALTO_LETRA + 4;
    gs_sprite(&a, &b);
}

static void dibujar_linea(int fila, const char *texto, u8 r, u8 g, u8 b)
{
    int columna;

    for (columna = 0; texto[columna] != '\0' && columna < COLUMNAS_PANEL; columna++) {
        u8 c = (u8) texto[columna];
        VerticeGs v0;
        VerticeGs v1;

        if (c == ' ') {
            continue;
        }
        memset(&v0, 0, sizeof(v0));
        v0.x = (float) (MARGEN + columna * ANCHO_LETRA);
        v0.y = (float) (MARGEN + fila * ALTO_LETRA);
        v0.s = (float) ((c % COLUMNAS_FUENTE) * 8) / LADO_FUENTE;
        v0.t = (float) ((c / COLUMNAS_FUENTE) * 8) / LADO_FUENTE;
        v0.q = 1.0f;
        v0.r = r;
        v0.g = g;
        v0.b = b;
        v0.a = 0x80;
        v1 = v0;
        v1.x += ANCHO_LETRA;
        v1.y += ALTO_LETRA;
        v1.s += 8.0f / LADO_FUENTE;
        v1.t += 8.0f / LADO_FUENTE;
        gs_sprite(&v0, &v1);
    }
}

/* Decimas de un valor positivo para imprimir sin printf de coma flotante. */
static void decimas(float v, int *entero, int *decima)
{
    int d = (int) (v * 10.0f + 0.5f);

    if (d < 0) {
        d = 0;
    }
    *entero = d / 10;
    *decima = d % 10;
}

static void contar_entidades(u32 *entidades, u32 *particulas)
{
    s32 i;

    *entidades = 0;
    *particulas = 0;
    if (g_ChrSlots != NULL) {
        for (i = 0; i < g_NumChrSlots; i++) {
            if (g_ChrSlots[i].chrnum >= 0) {
                (*entidades)++;
            }
        }
    }
    if (g_SmokeBuffer != NULL) {
        for (i = 0; i < g_NumSmokeEntries; i++) {
            if (g_SmokeBuffer[i].prop != NULL) {
                (*particulas)++;
            }
        }
    }
}

static int preparar_texto(void)
{
    const ResumenRendimiento *r = medidor_resumen();
    int e1, d1, e2, d2, e3, d3, e4, d4, e5, d5;
    u32 entidades;
    u32 particulas;
    u32 vram_total = cache_texturas_bloques_totales() / 4;
    u32 vram_usada = estadisticas_texturas.bloques_ocupados / 4;
    u32 monticulo = (u32) (0x01000000 - (u32) sbrk(0)) / 1024;

    contar_entidades(&entidades, &particulas);
    decimas(r->fps_suavizado, &e1, &d1);
    decimas(r->cuadro_ms, &e2, &d2);
    decimas(r->cuadro_maximo_ms, &e3, &d3);
    snprintf(lineas[0], sizeof(lineas[0]), "GE007 PS2 %s  FPS %d.%d  cuadro %d.%d ms (max %d.%d)", PS2_BUILD_ID, e1, d1,
             e2, d2, e3, d3);
    decimas(r->medida_ms[MEDIDA_LOGICA], &e1, &d1);
    decimas(r->medida_ms[MEDIDA_GRAFICOS], &e2, &d2);
    decimas(r->medida_ms[MEDIDA_AUDIO], &e3, &d3);
    decimas(r->medida_ms[MEDIDA_ESPERA_GS], &e4, &d4);
    decimas(r->carga_cpu, &e5, &d5);
    snprintf(lineas[1], sizeof(lineas[1]), "EE %d.%d%%  logica %d.%d  graficos %d.%d  audio %d.%d  espera DMA %d.%d ms", e5,
             d5, e1, d1, e2, d2, e3, d3, e4, d4);
    decimas(r->gs_ms, &e1, &d1);
    snprintf(lineas[2], sizeof(lineas[2]), "GS %d.%d ms  tri %u  sprites %u  paquete %u KB  estados %u", e1, d1,
             (unsigned) estadisticas_gs.triangulos, (unsigned) estadisticas_gs.sprites,
             (unsigned) (estadisticas_gs.qwords_paquete / 64), (unsigned) estadisticas_gs.cambios_estado);
    snprintf(lineas[3], sizeof(lineas[3]), "GBI cmd %u  vtx %u  tri %u  desc %u  recort %u  pasadas+ %u",
             (unsigned) estadisticas_gbi.comandos, (unsigned) estadisticas_gbi.vertices,
             (unsigned) estadisticas_gbi.triangulos, (unsigned) estadisticas_gbi.triangulos_descartados,
             (unsigned) estadisticas_gbi.triangulos_recortados, (unsigned) estadisticas_gbi.pasadas_extra);
    snprintf(lineas[4], sizeof(lineas[4]), "TEX subidas %u (%u KB)  aciertos %u  fallos %u  VRAM %u/%u KB",
             (unsigned) estadisticas_gs.subidas, (unsigned) (estadisticas_gs.bytes_subidos / 1024),
             (unsigned) estadisticas_texturas.aciertos, (unsigned) estadisticas_texturas.fallos, (unsigned) vram_usada,
             (unsigned) vram_total);
    snprintf(lineas[5], sizeof(lineas[5]), "RAM nivel %u KB libres  fija %u KB  monticulo %u KB  codigo %u KB",
             (unsigned) (mempGetBankSizeLeft(MEMPOOL_STAGE) / 1024), (unsigned) (mempGetBankSizeLeft(MEMPOOL_PERMANENT) / 1024),
             (unsigned) monticulo, (unsigned) (((u32) _etext - (u32) __start) / 1024));
    snprintf(lineas[6], sizeof(lineas[6]), "Entidades %u  humo %u  VU1 sin uso: transformacion en el EE", (unsigned) entidades,
             (unsigned) particulas);
    snprintf(lineas[7], sizeof(lineas[7]), "L3+R3 oculta el panel");
    return LINEAS_PANEL;
}

/* Se llama al final de cada cuadro, antes del FINISH. */
void panel_rendimiento_dibujar(void)
{
    u16 botones = mando_botones_ps2(0);
    u16 combinacion = PAD_L3 | PAD_R3;
    EstadoGs e;
    int n;
    int i;

    if ((botones & combinacion) == combinacion && (botones_anteriores & combinacion) != combinacion) {
        visible = !visible;
    }
    botones_anteriores = botones;
    medidor_cerrar_cuadro();
    if (!visible) {
        return;
    }
    if (!fuente_subida) {
        gs_subir_imagen(tbp_fuente, LADO_FUENTE / 64, PSM_TEX_T4, 0, 0, LADO_FUENTE, LADO_FUENTE, imagen_fuente,
                        sizeof(imagen_fuente));
        gs_subir_imagen(cbp_fuente, 1, PSM_TEX_CT32, 0, 0, 8, 2, clut_fuente, sizeof(clut_fuente));
        fuente_subida = 1;
    }
    n = preparar_texto();
    dibujar_fondo(n);
    estado_texto(&e);
    gs_aplicar_estado(&e);
    for (i = 0; i < n; i++) {
        dibujar_linea(i, lineas[i], 0xFF, i == 0 ? 0xE0 : 0xFF, i == 0 ? 0x40 : 0xFF);
    }
}

#endif
