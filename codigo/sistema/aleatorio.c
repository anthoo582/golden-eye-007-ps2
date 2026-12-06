#include <ultra64.h>
#include "sistema/aleatorio.h"
#include "sistema/aleatorio_objetos.h"

/* Traduccion a C de random.s y chrObjRandom.s (VR4300, instrucciones de 64 bits). Las semillas
 * son los mismos 64 bits que la ROM guardaba como .word 0xAB8D9F77, 0x81280783; las demos de
 * ramrom dependen de que la secuencia sea identica. */

u64 g_randomSeed = 0xAB8D9F7781280783ULL;
u64 g_chrObjRandomSeed = 0xAB8D9F7781280783ULL;

static u32 avanzar_semilla(u64 *semilla)
{
    u64 a0 = *semilla;
    u64 a2 = (a0 << 63) >> 31;     /* dsll32 a2,a0,31 ; dsrl a2,a2,31 */
    u64 a1 = (a0 << 31) >> 32;     /* dsll a1,a0,31 ; dsrl32 a1,a1,0 */
    u64 t;

    a2 |= a1;
    t = (a0 << 44) >> 32;          /* dsll32 a0,a0,12 ; dsrl32 a0,a0,0 */
    a2 ^= t;
    a0 = ((a2 >> 20) & 0xFFF) ^ a2;
    *semilla = a0;
    return (u32) a0;               /* dsll32 + dsra32: los 32 bits bajos */
}

u32 randomGetNext(void)
{
    return avanzar_semilla(&g_randomSeed);
}

/* daddiu sobre el argumento, que en la N64 llega extendido en signo a 64 bits. */
void randomSetSeed(u32 semilla)
{
    g_randomSeed = (u64) ((s64) (s32) semilla + 1);
}

u32 randomGetNextFrom(u64 *semilla)
{
    return avanzar_semilla(semilla);
}

u32 chrObjRandomGetNext(void)
{
    return avanzar_semilla(&g_chrObjRandomSeed);
}

void chrObjRandomSetSeed(u32 semilla)
{
    g_chrObjRandomSeed = (u64) ((s64) (s32) semilla + 1);
}
