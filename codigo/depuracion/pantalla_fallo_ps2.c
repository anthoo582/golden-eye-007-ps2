#include <tamtypes.h>
#include <kernel.h>
#include <debug.h>
#include <ee_debug.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "depuracion/registro.h"
#include "graficos/sintetizador_gs.h"

/* Pantalla de fallo de la PS2: reemplaza al manejador de excepciones de la N64 (crash.c dibujaba
 * en el framebuffer con el VI). Las excepciones del EE (direccion invalida, bus, TLB, break,
 * instruccion reservada, trap) muestran la causa, los registros y las ultimas lineas del registro. */

static const char *nombres_causa[] = {
    "interrupcion", "TLB modificado", "TLB lectura", "TLB escritura", "direccion invalida (lectura)",
    "direccion invalida (escritura)", "error de bus (instruccion)", "error de bus (datos)", "syscall",
    "break", "instruccion reservada", "coprocesador", "desbordamiento", "trap",
};

static volatile int en_fallo;

/* Copia de la ultima excepcion en la RAM, para leerla desde un volcado (el depurador de PCSX2)
 * aunque la pantalla de fallo no llegue a verse. */
volatile u32 ultima_excepcion[6];   /* causa, EPC, BadVAddr, RA, SP, hilo */

static void mostrar_fallo(const char *titulo, const struct st_EE_RegFrame *marco)
{
    int i;

    gs_ceder_pantalla();
    init_scr();
    scr_setbgcolor(0x00200000);
    scr_clear();
    scr_printf("\n  GoldenEye 007 PS2 - fallo %s\n\n", PS2_BUILD_ID);
    scr_printf("  %s\n\n", titulo);
    if (marco != NULL) {
        scr_printf("  EPC %08x  BadVAddr %08x  Causa %08x\n", (unsigned) marco->epc, (unsigned) marco->badvaddr,
                   (unsigned) marco->cause);
        scr_printf("  RA  %08x  SP %08x  GP %08x  Hilo %d\n", (unsigned) marco->ra[0], (unsigned) marco->sp[0],
                   (unsigned) marco->gp[0], (int) GetThreadId());
        scr_printf("  A0  %08x  A1 %08x  A2 %08x  A3 %08x\n", (unsigned) marco->a0[0], (unsigned) marco->a1[0],
                   (unsigned) marco->a2[0], (unsigned) marco->a3[0]);
        scr_printf("  V0  %08x  V1 %08x  S0 %08x  S1 %08x\n\n", (unsigned) marco->v0[0], (unsigned) marco->v1[0],
                   (unsigned) marco->s0[0], (unsigned) marco->s1[0]);
    }
    scr_printf("  Registro:\n");
    for (i = LINEAS_REGISTRO - 1; i >= 0; i--) {
        const char *linea = linea_registro((u32) i);

        if (linea != NULL) {
            scr_printf("   %.70s\n", linea);
        }
    }
}

static int manejador_excepcion(struct st_EE_RegFrame *marco)
{
    u32 causa = (marco->cause >> 2) & 0x1F;
    char titulo[64];

    ultima_excepcion[0] = causa;
    ultima_excepcion[1] = (u32) marco->epc;
    ultima_excepcion[2] = (u32) marco->badvaddr;
    ultima_excepcion[3] = (u32) marco->ra[0];
    ultima_excepcion[4] = (u32) marco->sp[0];
    ultima_excepcion[5] = (u32) GetThreadId();
    if (!en_fallo) {
        en_fallo = 1;
        snprintf(titulo, sizeof(titulo), "Excepcion: %s",
                 causa < sizeof(nombres_causa) / sizeof(nombres_causa[0]) ? nombres_causa[causa] : "desconocida");
        mostrar_fallo(titulo, marco);
        /* Despues de la pantalla: la salida del registro puede necesitar al IOP. */
        registrar("fallo: %s, EPC %08x, BadVAddr %08x, RA %08x, SP %08x, hilo %d", titulo, (unsigned) marco->epc,
                  (unsigned) marco->badvaddr, (unsigned) marco->ra[0], (unsigned) marco->sp[0], (int) GetThreadId());
    }
    for (;;) {
    }
    return 0;
}

void inicializar_depuracion(void)
{
    static const int causas[] = { 1, 2, 3, 4, 5, 6, 7, 9, 10, 13 };
    unsigned int i;

    ee_dbg_install(1);
    for (i = 0; i < sizeof(causas) / sizeof(causas[0]); i++) {
        ee_dbg_set_level1_handler(causas[i], manejador_excepcion);
    }
}

void detener_por_error(const char *mensaje)
{
    registrar("ERROR: %s", mensaje);
    if (!en_fallo) {
        en_fallo = 1;
        mostrar_fallo(mensaje, NULL);
    }
    for (;;) {
        SleepThread();
    }
}
