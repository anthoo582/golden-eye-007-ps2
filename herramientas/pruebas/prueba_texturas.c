#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/memoria_texturas.h"

/* Pruebas de la emulacion de la TMEM: cargas con LOADBLOCK y LOADTLUT, decodificacion a los
 * formatos del GS, espejo y variante blanca. */

static int fallos;

#define COMPROBAR(c, ...)                         \
    do {                                          \
        if (!(c)) {                               \
            printf("FALLO %s:%d: ", __FILE__, __LINE__); \
            printf(__VA_ARGS__);                  \
            printf("\n");                         \
            fallos++;                             \
        }                                         \
    } while (0)

static u8 imagen[4096] __attribute__((aligned(8)));
static u8 salida[65536];
static u32 paleta[256];

static void fijar_tile(int t, int fmt, int siz, int linea, int tmem, int pal, int cms, int cmt, int masks, int maskt,
                       int ancho, int alto)
{
    Tile *tile = &estado_tmem.tiles[t];

    memset(tile, 0, sizeof(*tile));
    tile->formato = (u8) fmt;
    tile->tamanio = (u8) siz;
    tile->linea = (u16) linea;
    tile->tmem = (u16) tmem;
    tile->paleta = (u8) pal;
    tile->cms = (u8) cms;
    tile->cmt = (u8) cmt;
    tile->masks = (u8) masks;
    tile->maskt = (u8) maskt;
    tile->lrs = (u16) ((ancho - 1) << 2);
    tile->lrt = (u16) ((alto - 1) << 2);
}

static void fijar_imagen(int fmt, int siz, int ancho, void *datos)
{
    estado_tmem.imagen.formato = (u8) fmt;
    estado_tmem.imagen.tamanio = (u8) siz;
    estado_tmem.imagen.ancho = (u16) ancho;
    estado_tmem.imagen.direccion = (u32) datos;
}

static void prueba_rgba16(void)
{
    FormatoTexturaGs f;
    int x;
    int y;

    tmem_reiniciar();
    /* 4x4 RGBA16 en orden de bytes de la N64: el texel (x, y) vale (y << 8) | (x << 1) | 1. */
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            u16 v = (u16) ((y << 11) | (x << 6) | 1);

            imagen[(y * 4 + x) * 2] = (u8) (v >> 8);
            imagen[(y * 4 + x) * 2 + 1] = (u8) v;
        }
    }
    fijar_imagen(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, imagen);
    fijar_tile(7, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_bloque(7, 0, 0, 15, 2048);
    fijar_tile(0, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, 0, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 4, 4);
    tmem_clave_textura(0, 0, 0, &f);
    COMPROBAR(f.psm == PSM_TEX_CT16, "psm %x", f.psm);
    COMPROBAR(f.ancho == 8 && f.alto == 4, "tamanio %ux%u", f.ancho, f.alto);
    tmem_decodificar(0, 0, &f, salida, NULL);
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 8; x++) {
            int fx = x < 4 ? x : 3;
            u16 esperado = (u16) (y | (fx << 5) | 0x8000);
            u16 obtenido;

            memcpy(&obtenido, salida + (y * 8 + x) * 2, 2);
            COMPROBAR(obtenido == esperado, "rgba16 (%d,%d) %04x != %04x", x, y, obtenido, esperado);
        }
    }
}

static void prueba_ci4(void)
{
    FormatoTexturaGs f;
    u8 tlut[32];
    int i;

    tmem_reiniciar();
    for (i = 0; i < 16; i++) {
        u16 color = (u16) ((i << 11) | 1);

        tlut[i * 2] = (u8) (color >> 8);
        tlut[i * 2 + 1] = (u8) color;
    }
    fijar_imagen(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, tlut);
    fijar_tile(7, 0, 0, 0, 256, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_tlut(7, 0, 0, 15 << 2, 0);
    /* 16x2 CI4: los indices van de 0 a 15 en cada fila. */
    for (i = 0; i < 16; i++) {
        imagen[i] = (u8) (((2 * i) & 0xF) << 4 | ((2 * i + 1) & 0xF));
    }
    fijar_imagen(G_IM_FMT_CI, G_IM_SIZ_16b, 1, imagen);
    fijar_tile(7, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_bloque(7, 0, 0, 7, 0);
    fijar_tile(0, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 0, 0, 0, 0, 4, 1, 16, 2);
    tmem_clave_textura(0, 0, 0, &f);
    COMPROBAR(f.psm == PSM_TEX_T4 && f.clut == 16, "ci4 psm %x clut %u", f.psm, f.clut);
    tmem_decodificar(0, 0, &f, salida, paleta);
    COMPROBAR((salida[0] & 0xF) == 0 && (salida[0] >> 4) == 1, "indices %02x", salida[0]);
    COMPROBAR((salida[7] & 0xF) == 14 && (salida[7] >> 4) == 15, "indices fila 0 %02x", salida[7]);
    for (i = 0; i < 16; i++) {
        u32 r = (u32) i * 8 | ((u32) i >> 2);

        COMPROBAR((paleta[i] & 0xFF) == r && (paleta[i] >> 24) == 0x80, "paleta %d %08x", i, paleta[i]);
    }
}

/* La paleta de las texturas de los modelos va detras de los texeles y texWriteLoadToTmemAddr la
 * carga con una imagen de un texel de ancho y el desplazamiento repartido entre ult y uls. */
static void prueba_tlut_con_filas(void)
{
    u32 desplazamiento = 1500;
    u32 ult = 0x3FF - 255;
    u32 uls = desplazamiento - ult;
    u32 i;

    tmem_reiniciar();
    memset(imagen, 0, sizeof(imagen));
    for (i = 0; i < 256; i++) {
        u16 color = (u16) ((i << 6) | 1);

        imagen[(desplazamiento + i) * 2] = (u8) (color >> 8);
        imagen[(desplazamiento + i) * 2 + 1] = (u8) color;
    }
    fijar_imagen(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, imagen);
    fijar_tile(7, 0, 0, 1, 256, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_tlut(7, uls << 2, ult << 2, (255 + uls) << 2, ult << 2);
    tmem_materializar();
    for (i = 0; i < 256; i++) {
        u32 d = (256 + i) * 8;
        u16 e = (u16) ((estado_tmem.tmem[d] << 8) | estado_tmem.tmem[d + 1]);

        COMPROBAR(e == (u16) ((i << 6) | 1), "tlut con filas %u: %04x", i, e);
    }
}

static void prueba_espejo(void)
{
    FormatoTexturaGs f;
    int x;

    tmem_reiniciar();
    memset(imagen, 0, sizeof(imagen));
    imagen[0] = 10;
    imagen[1] = 20;
    fijar_imagen(G_IM_FMT_I, G_IM_SIZ_8b, 8, imagen);
    fijar_tile(7, G_IM_FMT_I, G_IM_SIZ_8b, 1, 0, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_bloque(7, 0, 0, 7, 0);
    fijar_tile(0, G_IM_FMT_I, G_IM_SIZ_8b, 1, 0, 0, G_TX_MIRROR, 0, 1, 0, 2, 1);
    tmem_clave_textura(0, 0, 0, &f);
    COMPROBAR(f.ancho == 8, "ancho espejo %u", f.ancho);
    tmem_decodificar(0, 0, &f, salida, NULL);
    for (x = 0; x < 8; x++) {
        static const u8 esperado[8] = { 10, 20, 20, 10, 10, 20, 20, 10 };

        COMPROBAR(salida[x] == esperado[x], "espejo %d: %u != %u", x, salida[x], esperado[x]);
    }
}

static void prueba_blanca(void)
{
    FormatoTexturaGs f;
    u32 v;

    tmem_reiniciar();
    imagen[0] = 0x12;
    imagen[1] = 0x34;
    imagen[2] = 0x56;
    imagen[3] = 0xFF;
    fijar_imagen(G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, imagen);
    fijar_tile(7, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0, 0, 0, 0, 0, 0, 1, 1);
    tmem_cargar_bloque(7, 0, 0, 1, 0);
    fijar_tile(0, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, 0, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 1, 1);
    tmem_clave_textura(0, 0, 1, &f);
    COMPROBAR(f.blanca && f.psm == PSM_TEX_CT32, "variante blanca");
    tmem_decodificar(0, 0, &f, salida, NULL);
    memcpy(&v, salida, 4);
    COMPROBAR(v == 0x80FFFFFFu, "texel blanco %08x", v);
    tmem_clave_textura(0, 0, 0, &f);
    tmem_decodificar(0, 0, &f, salida, NULL);
    memcpy(&v, salida, 4);
    COMPROBAR(v == 0x80563412u, "texel rgba32 %08x", v);
}

int main(void)
{
    prueba_rgba16();
    prueba_ci4();
    prueba_tlut_con_filas();
    prueba_espejo();
    prueba_blanca();
    printf("prueba_texturas: %s\n", fallos ? "FALLOS" : "bien");
    return fallos != 0;
}
