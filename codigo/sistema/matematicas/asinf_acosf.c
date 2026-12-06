#include <ultra64.h>
#include "sistema/matematicas/asin_acos.h"
#include "sistema/matematicas/asinf_acosf.h"

f32 acosf(f32 cosinef)
{
    s16 cosines;

    if (1.0f <= cosinef) {
        cosines = 0x7FFF;
    } else if (cosinef <= -1.0f) {
        cosines = -0x7FFF;
    } else {
        cosines = (cosinef * 32767.0f);
    }

    return (acos_fijo(cosines) * M_PI_F) / 65535.0f;
}

f32 asinf(f32 sinef)
{
    s16 sines;

    if (1.0f <= sinef) {
        sines = 0x7FFF;
    } else if (sinef <= -1.0f) {
        sines = -0x7FFF;
    } else {
        sines = (sinef * 32767.0f);
    }

    return (asin_fijo(sines) * M_PI_F) / 65535.0f;
}
