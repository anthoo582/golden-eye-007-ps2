#include <tamtypes.h>
#include <kernel.h>
#include <delaythread.h>
#include <iopcontrol.h>
#include <loadfile.h>
#include <sbv_patches.h>
#include <sifrpc.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>

#include "sistema/sistema_ps2.h"
#include "sistema/inicio_juego.h"
#include "sistema/modulos_iop.h"
#include "graficos/interprete_gbi.h"

/* main() de la PS2: prepara el IOP y el hardware que reemplaza a la N64 y llama a init(),
 * que en la N64 era lo primero que corria despues del codigo de arranque. */

#define PRIORIDAD_HILO_ARRANQUE 126
#define MS_REINICIO_IOP         10000
#define MODULO_NO_RESIDENTE     1

extern int SifExecModuleBuffer(void *ptr, u32 tamanio, u32 largo_args, const char *args, int *resultado);

static const char *ruta_elf;

const char *camino_arranque(void)
{
    return ruta_elf;
}

static void reiniciar_iop(void)
{
    int ms;

    SifInitRpc(0);
    for (ms = 0; !SifIopReset("", 0); ms++) {
        if (ms >= MS_REINICIO_IOP) {
            detener_por_error("el IOP no acepto el reinicio");
        }
        DelayThread(1000);
    }
    for (ms = 0; !SifIopSync(); ms++) {
        if (ms >= MS_REINICIO_IOP) {
            detener_por_error("el IOP no termino de reiniciarse");
        }
        DelayThread(1000);
    }
    SifInitRpc(0);
    SifLoadFileInit();
    /* Permite cargar modulos desde la RAM del EE y desde cualquier dispositivo. */
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();
}

/* Configuracion residente del EE core de OPL (entre 0x84000 y 0x100000): empieza con estas dos
 * palabras ("0GaM1gaM", ee_core/include/coreconfig.h de OPL). */
#define FIRMA_OPL_0      0x4D614730u
#define FIRMA_OPL_1      0x4D616731u
#define INICIO_EE_CORE   0x00084000u
#define FIN_EE_CORE      0x00100000u

static int arrancado_desde_opl(void)
{
    const volatile u32 *p;

    if (ruta_elf == NULL || strncmp(ruta_elf, "cdrom", 5) != 0) {
        return 0;
    }
    for (p = (const volatile u32 *) INICIO_EE_CORE; p < (const volatile u32 *) (FIN_EE_CORE - 8); p++) {
        if (p[0] == FIRMA_OPL_0 && p[1] == FIRMA_OPL_1) {
            return 1;
        }
    }
    return 0;
}

/* OPL entrega el IOP ya reiniciado con su CDVDMAN y el controlador del dispositivo (USB, HDD o
 * red). Un reinicio obligaria a OPL a cargarlos y montar el dispositivo otra vez; basta con
 * preparar la carga de modulos. */
static void preparar_iop_de_opl(void)
{
    SifInitRpc(0);
    SifLoadFileInit();
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();
}

int cargar_modulo_iop(const char *camino)
{
    int resultado = MODULO_NO_RESIDENTE;
    int id = SifLoadStartModule(camino, 0, NULL, &resultado);

    if (id < 0 || (resultado & 3) == MODULO_NO_RESIDENTE) {
        registrar("IOP: %s no quedo cargado (id %d, resultado %d)", camino, id, resultado);
        return 0;
    }
    return 1;
}

/* Toda BIOS de Sony tiene rom0:ROMVER (la consola, PCSX2 y OPL). Play! emula la BIOS sin la ROM
 * y no lo tiene. */
int bios_de_sony(void)
{
    static int resultado = -1;

    if (resultado < 0) {
        FILE *f = fopen("rom0:ROMVER", "rb");

        resultado = f != NULL;
        if (f != NULL) {
            fclose(f);
        }
    }
    return resultado;
}

int ejecutar_modulo_iop(const char *nombre, void *irx, u32 tamanio)
{
    int resultado = MODULO_NO_RESIDENTE;
    int id = SifExecModuleBuffer(irx, tamanio, 0, NULL, &resultado);

    if (id < 0 || (resultado & 3) == MODULO_NO_RESIDENTE) {
        registrar("IOP: %s no quedo cargado (id %d, resultado %d)", nombre, id, resultado);
        return 0;
    }
    return 1;
}

/* Los controladores USB solo hacen falta si el ELF se lanzo desde un pendrive (uLaunchELF):
 * GE007.DAT se lee entonces desde la misma carpeta. Desde el disco u OPL no se cargan. */
static void cargar_usb_si_hace_falta(void)
{
    int ms;

    if (ruta_elf == NULL || strncmp(ruta_elf, "mass", 4) != 0) {
        return;
    }
    ejecutar_modulo_iop("usbd", irx_usbd, irx_usbd_tamanio);
    ejecutar_modulo_iop("bdm", irx_bdm, irx_bdm_tamanio);
    ejecutar_modulo_iop("bdmfs_fatfs", irx_bdmfs_fatfs, irx_bdmfs_fatfs_tamanio);
    ejecutar_modulo_iop("usbmass_bd", irx_usbmass_bd, irx_usbmass_bd_tamanio);
    /* El pendrive tarda en enumerarse despues de cargar el controlador. */
    for (ms = 0; ms < 3000; ms += 100) {
        DelayThread(100 * 1000);
    }
}

int main(int argc, char *argv[])
{
    ruta_elf = argc > 0 ? argv[0] : NULL;
    guardar_argumentos(argc, argv);

    inicializar_depuracion();
    if (arrancado_desde_opl()) {
        preparar_iop_de_opl();
        registrar("arranque: lanzado por OPL, el IOP no se reinicia");
    } else {
        reiniciar_iop();
    }
    ChangeThreadPriority(GetThreadId(), PRIORIDAD_HILO_ARRANQUE);

    cargar_usb_si_hace_falta();
    inicializar_hilos();
    inicializar_reloj();
    if (!inicializar_paquete_datos()) {
        detener_por_error("falta GE007.DAT: genera el paquete con 'make datos' y copialo junto al ELF o en la ISO");
    }
    inicializar_renderizador();
    inicializar_mandos();
    inicializar_memory_card();
    inicializar_salida_audio();
    inicializar_retrazo();

    registrar("arranque: %s", PS2_BUILD_ID);
    init();

    for (;;) {
        SleepThread();
    }
    return 0;
}
