#include <tamtypes.h>
#include <kernel.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"

/* Variables que la N64 deja en 0x80000300 al arrancar (osTvType, osMemSize...). El juego
 * es la version NTSC y no usa el Expansion Pak. */
u32 osTvType = OS_TV_NTSC;
s32 osRomType = 0;
u32 osRomBase = 0;
u32 osResetType = 0;
s32 osCicId = 6102;
s32 osVersion = 0;
u32 osMemSize = 0x400000;
u8 osAppNMIBuffer[64];
u64 osClockRate = OS_CLOCK_RATE;

/* El EE no lanza excepciones de coma flotante como el VR4300: el registro de control solo se
 * guarda para que __osGetFpcCsr devuelva lo que el juego escribio. */
static u32 control_fpu;

u32 __osGetFpcCsr(void)
{
    return control_fpu;
}

u32 __osSetFpcCsr(u32 valor)
{
    u32 previo = control_fpu;

    control_fpu = valor;
    return previo;
}

void osInitialize(void)
{
}

u32 osVirtualToPhysical(void *direccion)
{
    return (u32) direccion;
}

void *osPhysicalToVirtual(u32 direccion)
{
    return (void *) direccion;
}

/* El RSP, el RDP y el PI se emulan en el EE leyendo la memoria a traves de la cache; solo los
 * envios por DMA al GS y al IOP necesitan vaciarla, y eso lo hace quien envia. */
void osWritebackDCache(void *direccion, s32 bytes)
{
    (void) direccion;
    (void) bytes;
}

void osWritebackDCacheAll(void)
{
}

void osInvalDCache(void *direccion, s32 bytes)
{
    (void) direccion;
    (void) bytes;
}

void osInvalICache(void *direccion, s32 bytes)
{
    (void) direccion;
    (void) bytes;
}

u32 osGetMemSize(void)
{
    return osMemSize;
}

/* Sin TLB: el codigo del juego esta enlazado entero en el ELF. */
void osUnmapTLB(s32 indice)
{
    (void) indice;
}

OSThread *__osGetCurrFaultedThread(void)
{
    return NULL;
}
