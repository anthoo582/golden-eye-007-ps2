#include <tamtypes.h>
#include <kernel.h>
#include <timer.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"

/* El contador de la N64 (COP0 Count) avanza a 46.875 MHz y el juego mide los cuadros con el
 * (CYCLES_PER_FRAME). El reloj del sistema de la PS2 avanza a la frecuencia del bus,
 * 147.456 MHz: 46875000 / 147456000 = 46875 / 147456. */
#define NUMERADOR_N64   46875ULL
#define DENOMINADOR_BUS 147456ULL

static u64 base_tiempo;

u64 tiempo_actual(void)
{
    u64 bus = GetTimerSystemTime();

    return (bus / DENOMINADOR_BUS) * NUMERADOR_N64 + ((bus % DENOMINADOR_BUS) * NUMERADOR_N64) / DENOMINADOR_BUS;
}

void inicializar_reloj(void)
{
    base_tiempo = tiempo_actual();
}

u32 osGetCount(void)
{
    return (u32) tiempo_actual();
}

OSTime osGetTime(void)
{
    return tiempo_actual() - base_tiempo;
}

void osSetTime(OSTime tiempo)
{
    base_tiempo = tiempo_actual() - tiempo;
}
