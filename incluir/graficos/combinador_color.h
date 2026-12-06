#ifndef GRAFICOS_COMBINADOR_COLOR_H
#define GRAFICOS_COMBINADOR_COLOR_H

#include <ultra64.h>

#include "graficos/sintetizador_gs.h"
#include "graficos/estado_gbi.h"

/* Traduccion del combinador de color y del blender del RDP a una o dos pasadas del GS.
 *
 * Cada canal del combinador se evalua como t*T + a*Ta + ta*T*Ta + c, donde T es el texel y Ta
 * su alfa, con la sombra, el color primitivo y el de entorno ya sustituidos. El GS solo sabe
 * hacer T*K (MODULATE) por vertice, asi que:
 *   - sin textura en el RGB: color del vertice;
 *   - T*K: una pasada MODULATE (y otra aditiva si queda un termino constante);
 *   - mezcla por el alfa de la textura: el color base y despues la textura mezclada con Ta. */

#define MAX_PASADAS 2

enum {
    TEXTURA_NINGUNA,
    TEXTURA_NORMAL,
    TEXTURA_BLANCA
};

enum {
    NIEBLA_NINGUNA,
    NIEBLA_SOMBRA,          /* F = 255 - alfa de la sombra */
    NIEBLA_SOMBRA_INVERSA,  /* F = alfa de la sombra */
    NIEBLA_CONSTANTE        /* F = 255 - alfa del color de niebla */
};

enum {
    FORMA_COLOR,            /* RGB sin textura */
    FORMA_MODULAR,          /* T*K */
    FORMA_MODULAR_SUMAR,    /* T*K + C: segunda pasada aditiva */
    FORMA_MEZCLAR           /* C*(1-Ta) + T*K*Ta: segunda pasada mezclada con Ta */
};

typedef struct {
    int textura;            /* TEXTURA_* */
    int tcc;                /* el alfa sale de la textura */
    int decal;              /* TFX DECAL en vez de MODULATE */
    EstadoGs gs;            /* sin TEX0 ni CLAMP de la textura */
} PasadaGs;

typedef struct {
    int pasadas;
    PasadaGs pasada[MAX_PASADAS];
    int forma_rgb;
    int alfa_textura;       /* el alfa usa Ta */
    int usa_sombra;         /* la salida depende del color del vertice */
    int niebla;             /* NIEBLA_* */
    int color_fijo;         /* 2: color de relleno (modo FILL) */
    int omitir;             /* modo sin equivalente visible en el GS */
    int translucido;
    int ciclo;              /* G_CYC_* >> G_MDSFT_CYCLETYPE */
    int filtro;             /* bilineal */
    float desplazamiento_texel; /* 0.5 con filtro bilineal */
    u32 sesgo_z;            /* para ZMODE_DEC */
    u32 identidad;          /* estado que decide el color por vertice (combinador_color.c) */
} PlanCombinador;

/* Rehace el plan a partir del estado del RDP. con_z indica si la geometria tiene Z (G_ZBUFFER en
 * triangulos, profundidad primitiva en rectangulos). */
void combinador_compilar(PlanCombinador *plan, int con_z, int rectangulo);

/* Color, alfa y niebla de un vertice para una pasada a partir de su sombra (RGBA). */
void combinador_color(const PlanCombinador *plan, int pasada, const u8 *sombra, VerticeGs *salida);

#endif
