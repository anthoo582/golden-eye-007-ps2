#include <ultra64.h>
#include "sistema/matematicas/seno_coseno.h"

/* Traduccion a C de math_sincos.s: el seno y coseno propios del juego (reduccion por pi y
 * polinomio de grado 9), con las mismas constantes que la ROM. */

#define MEDIO_PI      1.5707963f
#define INVERSO_PI    0.31830987f
#define PI_ALTO       3.1415927f
#define PI_BAJO       3.17865085e-08f
#define COEF_1        -0.1666666f
#define COEF_2        0.0083330665f
#define COEF_3        -0.00019809602f
#define COEF_4        0.0000026057805f

typedef union {
    f32 f;
    u32 u;
} FlotanteBits;

/* round.w.s del VR4300 (al par mas cercano); la FPU del EE solo trunca. */
static s32 redondear_al_par(f32 x)
{
    f32 piso = (f32) (s32) x;
    f32 resto;
    s32 entero;

    if (piso > x) {
        piso -= 1.0f;
    }
    entero = (s32) piso;
    resto = x - piso;
    if (resto > 0.5f || (resto == 0.5f && (entero & 1))) {
        entero++;
    }
    return entero;
}

static f32 polinomio(f32 x)
{
    f32 x2 = x * x;
    f32 p = COEF_4 * x2;

    p = (COEF_3 + p) * x2;
    p = (COEF_2 + p) * x2;
    p = (COEF_1 + p) * x2;
    return p * x + x;
}

f32 sinf(f32 x)
{
    FlotanteBits b;
    s32 exponente;
    s32 n;
    f32 fn;
    f32 r;

    b.f = x;
    exponente = (s32) ((b.u >> 22) & 0x1FF);
    if (exponente < 0xFF) {
        if (exponente < 0xE6) {
            return x;
        }
        return polinomio(x);
    }
    if (exponente >= 0x136) {
        return 0.0f;
    }
    n = redondear_al_par(x * INVERSO_PI);
    fn = (f32) n;
    x = x - PI_ALTO * fn;
    x = x - PI_BAJO * fn;
    r = polinomio(x);
    return (n & 1) ? -r : r;
}

f32 cosf(f32 x)
{
    return sinf(x + MEDIO_PI);
}
