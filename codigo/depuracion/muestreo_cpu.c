#include <tamtypes.h>
#include <kernel.h>
#include <timer.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>

#include "sistema/sistema_ps2.h"
#include "depuracion/muestreo_cpu.h"

/* Perfil por muestreo (make DEV=1 EXTRA_DEFINES=-DGE_PERFIL): el temporizador 1 del EE interrumpe
 * unas 4000 veces por segundo y el manejador anota el PC interrumpido en un histograma de trozos de
 * 16 bytes del codigo, el hilo que corria y los pares (PC exacto, RA) para saber desde donde se llama a las
 * funciones hoja (memcpy, la doble precision por software...). Al terminar se guarda en
 * host:perfil.bin; herramientas/pruebas/perfil.py lo pasa a funciones con los simbolos del ELF.
 *
 * El kernel llama a los manejadores de INTC desde un trampolin en modo usuario, asi que el EPC del
 * COP0 apunta a ese trampolin. El PC y el RA interrumpidos quedan guardados en la memoria del
 * kernel; la primera vez se busca donde: el hilo gira en un bucle conocido con una marca en RA y el
 * manejador busca las dos cosas. */

#ifdef GE_PERFIL

#define DESPLAZAMIENTO_TROZO 4
#define TROZOS               ((0x180000) >> DESPLAZAMIENTO_TROZO)
#define HILOS_PERFIL         64
#define PARES                32768
#define RELOJ_BUS_256        2
#define PERIODO              144
#define INICIO_KERNEL        0x80000000u
#define FIN_KERNEL           0x80080000u
#define MARCA_RA             0x5EEDABCDu

#define TMODE_ZRET (1 << 6)
#define TMODE_CUE  (1 << 7)
#define TMODE_CMPE (1 << 8)
#define TMODE_EQUF (1 << 10)
#define TMODE_OVFF (1 << 11)

extern char _ftext[];
extern char perfil_bucle_marca[];

typedef struct {
    u32 pc;
    u32 ra;
    u32 veces;
} Par;

static u32 trozos[TROZOS];
static Par pares[PARES];
static volatile u32 muestras_hilo[HILOS_PERFIL];
static volatile u32 muestras_total;
static volatile u32 muestras_fuera;
static volatile u32 pares_perdidos;
static volatile int activo;
static int manejador = -1;

volatile u32 perfil_encontrado;
static volatile int buscando;
static volatile u32 *pc_guardado;
static volatile u32 *ra_guardado;

static void buscar_contexto_guardado(void)
{
    u32 a;

    ee_kmode_enter();
    for (a = INICIO_KERNEL; a < FIN_KERNEL; a += 4) {
        u32 v = *(volatile u32 *) a;

        if (pc_guardado == NULL && v - (u32) perfil_bucle_marca < 12) {
            pc_guardado = (volatile u32 *) a;
        } else if (ra_guardado == NULL && v == MARCA_RA) {
            ra_guardado = (volatile u32 *) a;
        }
    }
    ee_kmode_exit();
}

static void anotar_par(u32 pc, u32 ra)
{
    u32 i = ((pc >> DESPLAZAMIENTO_TROZO) * 0x9E3779B1u ^ (ra >> 2) * 0x85EBCA77u) & (PARES - 1);
    u32 intentos;

    for (intentos = 0; intentos < 8; intentos++, i = (i + 1) & (PARES - 1)) {
        if (pares[i].veces == 0) {
            pares[i].pc = pc;
            pares[i].ra = ra;
            pares[i].veces = 1;
            return;
        }
        if (pares[i].pc == pc && pares[i].ra == ra) {
            pares[i].veces++;
            return;
        }
    }
    pares_perdidos++;
}

static s32 manejador_muestreo(s32 causa)
{
    (void) causa;
    *T1_MODE = RELOJ_BUS_256 | TMODE_ZRET | TMODE_CUE | TMODE_CMPE | TMODE_EQUF;
    if (buscando) {
        buscar_contexto_guardado();
        buscando = 0;
        perfil_encontrado = 1;
    } else if (activo && pc_guardado != NULL) {
        u32 pc;
        u32 ra = 0;
        u32 d;
        s32 hilo = _iGetThreadId();

        ee_kmode_enter();
        pc = *pc_guardado;
        if (ra_guardado != NULL) {
            ra = *ra_guardado;
        }
        ee_kmode_exit();
        d = pc - (u32) _ftext;
        muestras_total++;
        muestras_hilo[(hilo > 0 && hilo < HILOS_PERFIL) ? hilo : 0]++;
        if ((d >> DESPLAZAMIENTO_TROZO) < TROZOS) {
            trozos[d >> DESPLAZAMIENTO_TROZO]++;
            anotar_par(pc, ra);
        } else {
            muestras_fuera++;
        }
    }
    ExitHandler();
    return 0;
}

static void descubrir_contexto_guardado(void)
{
    perfil_encontrado = 0;
    buscando = 1;
    __asm__ __volatile__(
        ".set push\n"
        ".set noreorder\n"
        "move $10, $31\n"
        "lui $31, 0x5EED\n"
        "ori $31, $31, 0xABCD\n"
        "lui $9, %%hi(perfil_encontrado)\n"
        ".globl perfil_bucle_marca\n"
        "perfil_bucle_marca:\n"
        "lw $8, %%lo(perfil_encontrado)($9)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "beq $8, $0, perfil_bucle_marca\n"
        "nop\n"
        "move $31, $10\n"
        ".set pop\n"
        :
        :
        : "$8", "$9", "$10", "memory");
    registrar("perfil: el kernel guarda el PC interrumpido en %p y el RA en %p", pc_guardado, ra_guardado);
}

void perfil_empezar(void)
{
    activo = 0;
    memset(trozos, 0, sizeof(trozos));
    memset(pares, 0, sizeof(pares));
    memset((void *) muestras_hilo, 0, sizeof(muestras_hilo));
    muestras_total = muestras_fuera = pares_perdidos = 0;
    if (manejador < 0) {
        *T1_MODE = 0;
        *T1_COUNT = 0;
        *T1_COMP = PERIODO;
        manejador = AddIntcHandler(INTC_TIM1, manejador_muestreo, 0);
        EnableIntc(INTC_TIM1);
        *T1_MODE = RELOJ_BUS_256 | TMODE_ZRET | TMODE_CUE | TMODE_CMPE | TMODE_EQUF | TMODE_OVFF;
    }
    if (pc_guardado == NULL) {
        descubrir_contexto_guardado();
    }
    activo = 1;
    registrar("perfil: muestreo iniciado");
}

void perfil_terminar(const char *nombre)
{
    char camino[64];
    FILE *f;
    u32 i;
    u32 usados = 0;
    u32 con_pares = 0;
    u32 cabecera[8];

    activo = 0;
    for (i = 0; i < TROZOS; i++) {
        usados += trozos[i] != 0;
    }
    for (i = 0; i < PARES; i++) {
        con_pares += pares[i].veces != 0;
    }
    snprintf(camino, sizeof(camino), "host:%s.bin", nombre);
    f = fopen(camino, "wb");
    if (f == NULL) {
        registrar("perfil: no se pudo crear %s", camino);
        return;
    }
    memcpy(&cabecera[0], "GEP2", 4);
    cabecera[1] = muestras_total;
    cabecera[2] = con_pares;
    cabecera[3] = muestras_fuera;
    cabecera[4] = DESPLAZAMIENTO_TROZO;
    cabecera[5] = (u32) _ftext;
    cabecera[6] = usados;
    cabecera[7] = HILOS_PERFIL;
    fwrite(cabecera, sizeof(cabecera), 1, f);
    fwrite((const void *) muestras_hilo, sizeof(muestras_hilo), 1, f);
    for (i = 0; i < TROZOS; i++) {
        if (trozos[i] != 0) {
            u32 par[2] = { i, trozos[i] };

            fwrite(par, sizeof(par), 1, f);
        }
    }
    for (i = 0; i < PARES; i++) {
        if (pares[i].veces != 0) {
            fwrite(&pares[i], sizeof(Par), 1, f);
        }
    }
    fclose(f);
    registrar("perfil: %s con %u muestras (fuera del codigo %u, pares perdidos %u)", camino, (unsigned) muestras_total,
              (unsigned) muestras_fuera, (unsigned) pares_perdidos);
}

#endif
