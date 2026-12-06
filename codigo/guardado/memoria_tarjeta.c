#include <tamtypes.h>
#include <kernel.h>
#include <delaythread.h>
#include <libmc.h>
#include <fcntl.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "sistema/modulos_iop.h"
#include "guardado/memoria_tarjeta.h"

/* El cartucho de GoldenEye guarda las partidas en una EEPROM de 4 Kbit (64 bloques de 8 bytes).
 * Aqui la EEPROM es una copia en RAM: se carga de la Memory Card del puerto 1 al arrancar y un
 * hilo de baja prioridad la vuelve a escribir poco despues de cada cambio, para que el juego
 * nunca espere a la tarjeta. Si no hay tarjeta, los cambios quedan pendientes y se escriben
 * cuando se inserte una. */

#define PUERTO_TARJETA     0
#define RANURA_TARJETA     0
#define DIRECTORIO         "/BASLUS-99907GE007"
#define ARCHIVO_DATOS      DIRECTORIO "/GE007.EEP"
#define ARCHIVO_ICON_SYS   DIRECTORIO "/icon.sys"
#define ARCHIVO_ICONO      DIRECTORIO "/ge007.ico"
#define MAGIA_GUARDADO     0x45374547u /* "GE7E" */
#define VERSION_GUARDADO   1u
#define PRIORIDAD_ESCRITOR 110
#define MS_ESPERA_ESCRITURA 500
#define MS_REINTENTO        2000

typedef struct {
    u32 magia;
    u32 version;
    u32 suma;
    u32 tamanio;
    u8 eeprom[TAMANIO_EEPROM];
} ArchivoGuardado;

static u8 eeprom[TAMANIO_EEPROM] __attribute__((aligned(64)));
static ArchivoGuardado bufer_archivo __attribute__((aligned(64)));
static volatile int cambios_pendientes;
static volatile u32 generacion_cambios;
static int tarjeta_disponible;
static s32 semaforo_escritor = -1;
static u8 pila_escritor[16 * 1024] __attribute__((aligned(16)));

extern u8 icono_partida[];
extern u32 icono_partida_tamanio;
extern void *_gp;

static u32 suma_datos(const u8 *datos, u32 tamanio)
{
    u32 suma = 0x9E3779B9u;
    u32 i;

    for (i = 0; i < tamanio; i++) {
        suma = (suma ^ datos[i]) * 0x01000193u;
    }
    return suma;
}

static int esperar_mc(void)
{
    int resultado;

    mcSync(0, NULL, &resultado);
    return resultado;
}

static int tarjeta_presente(void)
{
    int tipo;
    int libre;
    int formato;

    mcGetInfo(PUERTO_TARJETA, RANURA_TARJETA, &tipo, &libre, &formato);
    esperar_mc();
    return tipo == MC_TYPE_PS2 && formato;
}

static int escribir_archivo(const char *nombre, const void *datos, u32 tamanio)
{
    int fd;
    int escrito;

    mcOpen(PUERTO_TARJETA, RANURA_TARJETA, nombre, O_WRONLY | O_CREAT);
    fd = esperar_mc();
    if (fd < 0) {
        return 0;
    }
    mcWrite(fd, datos, (int) tamanio);
    escrito = esperar_mc();
    mcClose(fd);
    esperar_mc();
    return escrito == (int) tamanio;
}

static void preparar_icon_sys(mcIcon *icono)
{
    static const iconIVECTOR fondo[4] = { { 68, 23, 116, 0 }, { 255, 255, 255, 0 }, { 255, 255, 255, 0 }, { 68, 23, 116, 0 } };
    static const iconFVECTOR direcciones[3] = { { 0.5f, 0.5f, 0.5f, 0.0f }, { 0.0f, -0.4f, -0.1f, 0.0f }, { -0.5f, -0.5f, 0.5f, 0.0f } };
    static const iconFVECTOR colores[3] = { { 0.3f, 0.3f, 0.3f, 0.0f }, { 0.4f, 0.4f, 0.4f, 0.0f }, { 0.5f, 0.5f, 0.5f, 0.0f } };
    static const iconFVECTOR ambiente = { 0.5f, 0.5f, 0.5f, 0.0f };
    static const char titulo[] = "GoldenEye 007";
    unsigned int i;

    memset(icono, 0, sizeof(*icono));
    memcpy(icono->head, "PS2D", 4);
    icono->nlOffset = 0;
    icono->trans = 0x60;
    memcpy(icono->bgCol, fondo, sizeof(fondo));
    memcpy(icono->lightDir, direcciones, sizeof(direcciones));
    memcpy(icono->lightCol, colores, sizeof(colores));
    memcpy(&icono->lightAmbient, &ambiente, sizeof(ambiente));
    /* El titulo va en Shift-JIS de ancho completo: 0x8260 es la 'A' y 0x8281 la 'a'. */
    for (i = 0; i < sizeof(titulo) - 1; i++) {
        char c = titulo[i];
        u16 sjis;

        if (c >= 'A' && c <= 'Z') {
            sjis = 0x8260 + (c - 'A');
        } else if (c >= 'a' && c <= 'z') {
            sjis = 0x8281 + (c - 'a');
        } else if (c >= '0' && c <= '9') {
            sjis = 0x824F + (c - '0');
        } else {
            sjis = 0x8140;
        }
        icono->title[i] = (u16) ((sjis >> 8) | (sjis << 8));
    }
    strcpy((char *) icono->view, "ge007.ico");
    strcpy((char *) icono->copy, "ge007.ico");
    strcpy((char *) icono->del, "ge007.ico");
}

static int guardar_en_tarjeta(void)
{
    static mcIcon icono __attribute__((aligned(64)));

    if (!tarjeta_presente()) {
        return 0;
    }
    mcMkDir(PUERTO_TARJETA, RANURA_TARJETA, DIRECTORIO);
    esperar_mc();
    preparar_icon_sys(&icono);
    if (!escribir_archivo(ARCHIVO_ICON_SYS, &icono, sizeof(icono)) ||
        !escribir_archivo(ARCHIVO_ICONO, icono_partida, icono_partida_tamanio)) {
        return 0;
    }
    bufer_archivo.magia = MAGIA_GUARDADO;
    bufer_archivo.version = VERSION_GUARDADO;
    bufer_archivo.tamanio = TAMANIO_EEPROM;
    memcpy(bufer_archivo.eeprom, eeprom, TAMANIO_EEPROM);
    bufer_archivo.suma = suma_datos(bufer_archivo.eeprom, TAMANIO_EEPROM);
    return escribir_archivo(ARCHIVO_DATOS, &bufer_archivo, sizeof(bufer_archivo));
}

static int cargar_de_tarjeta(void)
{
    int fd;
    int leido;

    if (!tarjeta_presente()) {
        return 0;
    }
    mcOpen(PUERTO_TARJETA, RANURA_TARJETA, ARCHIVO_DATOS, O_RDONLY);
    fd = esperar_mc();
    if (fd < 0) {
        return 0;
    }
    mcRead(fd, &bufer_archivo, sizeof(bufer_archivo));
    leido = esperar_mc();
    mcClose(fd);
    esperar_mc();
    if (leido != (int) sizeof(bufer_archivo) || bufer_archivo.magia != MAGIA_GUARDADO ||
        bufer_archivo.version != VERSION_GUARDADO || bufer_archivo.tamanio != TAMANIO_EEPROM ||
        bufer_archivo.suma != suma_datos(bufer_archivo.eeprom, TAMANIO_EEPROM)) {
        registrar("memory card: %s ilegible o danado, se ignora", ARCHIVO_DATOS);
        return 0;
    }
    memcpy(eeprom, bufer_archivo.eeprom, TAMANIO_EEPROM);
    return 1;
}

static void hilo_escritor(void *parametro)
{
    (void) parametro;
    for (;;) {
        u32 generacion;

        WaitSema(semaforo_escritor);
        while (cambios_pendientes) {
            /* Espera a que el juego termine de escribir todos los bloques de la partida. */
            do {
                generacion = generacion_cambios;
                DelayThread(MS_ESPERA_ESCRITURA * 1000);
            } while (generacion != generacion_cambios);
            cambios_pendientes = 0;
            if (!guardar_en_tarjeta()) {
                cambios_pendientes = 1;
                DelayThread(MS_REINTENTO * 1000);
            }
        }
    }
}

void inicializar_memory_card(void)
{
    ee_sema_t sema;
    ee_thread_t th;
    s32 id;

    memset(eeprom, 0, sizeof(eeprom));
    /* Con la BIOS emulada de Play! el sio2man es el de la BIOS (mandos.c) y la tarjeta va con sus
     * XMCMAN y XMCSERV, que Play! emula. */
    if (bios_de_sony()) {
        tarjeta_disponible = ejecutar_modulo_iop("mcman", irx_mcman, irx_mcman_tamanio) &&
                             ejecutar_modulo_iop("mcserv", irx_mcserv, irx_mcserv_tamanio);
    } else {
        tarjeta_disponible = cargar_modulo_iop("rom0:XMCMAN") && cargar_modulo_iop("rom0:XMCSERV");
    }
    tarjeta_disponible = tarjeta_disponible && mcInit(MC_TYPE_XMC) >= 0;
    if (!tarjeta_disponible) {
        registrar("memory card: modulos no disponibles, las partidas no se guardaran");
        return;
    }
    if (cargar_de_tarjeta()) {
        registrar("memory card: partida cargada");
    }

    memset(&sema, 0, sizeof(sema));
    sema.init_count = 0;
    sema.max_count = 1;
    semaforo_escritor = CreateSema(&sema);
#ifdef GE_DEV
    registrar("memory card: semaforo del escritor %d", (int) semaforo_escritor);
#endif

    memset(&th, 0, sizeof(th));
    th.func = (void *) hilo_escritor;
    th.stack = pila_escritor;
    th.stack_size = sizeof(pila_escritor);
    th.gp_reg = &_gp;
    th.initial_priority = PRIORIDAD_ESCRITOR;
    id = CreateThread(&th);
    if (id >= 0) {
        StartThread(id, NULL);
    }
}

static void marcar_cambio(void)
{
    generacion_cambios++;
    if (!cambios_pendientes) {
        cambios_pendientes = 1;
        if (semaforo_escritor >= 0) {
            SignalSema(semaforo_escritor);
        }
    }
}

s32 osEepromProbe(OSMesgQueue *mq)
{
    (void) mq;
    return EEPROM_TYPE_4K;
}

s32 osEepromRead(OSMesgQueue *mq, u8 bloque, u8 *bufer)
{
    (void) mq;
    if (bloque >= EEPROM_MAXBLOCKS) {
        return -1;
    }
    memcpy(bufer, eeprom + bloque * EEPROM_BLOCK_SIZE, EEPROM_BLOCK_SIZE);
    return 0;
}

s32 osEepromWrite(OSMesgQueue *mq, u8 bloque, u8 *bufer)
{
    (void) mq;
    if (bloque >= EEPROM_MAXBLOCKS) {
        return -1;
    }
    memcpy(eeprom + bloque * EEPROM_BLOCK_SIZE, bufer, EEPROM_BLOCK_SIZE);
    marcar_cambio();
    return 0;
}

s32 osEepromLongRead(OSMesgQueue *mq, u8 bloque, u8 *bufer, int bytes)
{
    (void) mq;
    if (bloque >= EEPROM_MAXBLOCKS || bloque * EEPROM_BLOCK_SIZE + bytes > TAMANIO_EEPROM) {
        return -1;
    }
    memcpy(bufer, eeprom + bloque * EEPROM_BLOCK_SIZE, bytes);
    return 0;
}

s32 osEepromLongWrite(OSMesgQueue *mq, u8 bloque, u8 *bufer, int bytes)
{
    (void) mq;
    if (bloque >= EEPROM_MAXBLOCKS || bloque * EEPROM_BLOCK_SIZE + bytes > TAMANIO_EEPROM) {
        return -1;
    }
    memcpy(eeprom + bloque * EEPROM_BLOCK_SIZE, bufer, bytes);
    marcar_cambio();
    return 0;
}

int memory_card_escribiendo(void)
{
    return cambios_pendientes;
}
