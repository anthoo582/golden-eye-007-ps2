#include <tamtypes.h>
#include <kernel.h>
#include <delaythread.h>
#include <libcdvd.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "sistema/paquete_datos.h"

/* La ROM del cartucho pasa a GE007.DAT: los mismos segmentos que la ROM de la N64 (archivos de
 * obseg, imagenes, sonido, fuentes, animaciones...) ya convertidos para la PS2. Se copia entero a
 * la RAM a partir de 0x01000000 en segundo plano, por trozos; un osPiStartDma que pide un trozo
 * todavia no leido espera solo por ese trozo. */

#define TROZO            (64 * 1024)
#define SECTORES_TROZO   (TROZO / 2048)
#define TROZOS_MAXIMOS   256
#define TROZOS_POR_LECTURA 2
#define PRIORIDAD_CARGADOR 20
#define MS_LECTURA_DISCO 10000

static volatile u8 trozo_cargado[TROZOS_MAXIMOS];
static volatile s32 trozo_pedido = -1;
static volatile u32 trozos_cargados;
static u32 total_trozos;
static u32 bytes_paquete;
static s32 semaforo_cargado = -1;

static int desde_disco;
static u32 primer_sector;
static FILE *archivo;
static u8 pila_cargador[16 * 1024] __attribute__((aligned(16)));

extern void *_gp;
extern const u8 _ftext[];

#define FIN_RAM_EE 0x02000000u

u32 tamanio_paquete_datos(void)
{
    return bytes_paquete;
}

static int esperar_disco(void)
{
    int ms;
    int error;

    for (ms = 0; sceCdSync(1); ms++) {
        if (ms >= MS_LECTURA_DISCO) {
            registrar("paquete: la lectura del disco no termino en %d ms", MS_LECTURA_DISCO);
            sceCdBreak();
            sceCdSync(0);
            return 0;
        }
        DelayThread(1000);
    }
    error = sceCdGetError();
    if (error != SCECdErNO) {
        registrar("paquete: error %d del lector tras %d ms", error, ms);
        return 0;
    }
    return 1;
}

static int leer_trozos(u32 primero, u32 cantidad)
{
    u8 *destino = __paquete_inicio + primero * TROZO;
    u32 bytes = cantidad * TROZO;

    /* El ultimo trozo suele estar incompleto y el paquete es lo ultimo del disco: leer el trozo
     * entero pediria sectores despues del final de la imagen y el lector daria error. */
    if (primero + cantidad >= total_trozos) {
        bytes = bytes_paquete - primero * TROZO;
    }
    if (desde_disco) {
        sceCdRMode modo;
        u32 sectores = (bytes + 2047) / 2048;
        int intento;

        modo.trycount = 16;
        modo.spindlctrl = SCECdSpinNom;
        modo.datapattern = SCECdSecS2048;
        modo.pad = 0;
        for (intento = 0; intento < 8; intento++) {
            if (!sceCdRead(primer_sector + primero * SECTORES_TROZO, sectores, destino, &modo)) {
                registrar("paquete: el lector rechazo la lectura del sector %u",
                          (unsigned) (primer_sector + primero * SECTORES_TROZO));
            } else if (esperar_disco()) {
                return 1;
            }
            registrar("paquete: error de lectura en el trozo %u (intento %d)", (unsigned) primero, intento + 1);
            DelayThread(20000);
        }
        /* Ultimo recurso: el mismo archivo por el sistema de archivos del lector (cdrom0:), que
         * pasa por CDVDFSV en vez de por los comandos N de sceCdRead. */
        archivo = fopen("cdrom0:\\" NOMBRE_PAQUETE ";1", "rb");
        if (archivo == NULL) {
            return 0;
        }
        registrar("paquete: se lee GE007.DAT por cdrom0: tras fallar sceCdRead");
        desde_disco = 0;
    }
    if (fseek(archivo, (long) (primero * TROZO), SEEK_SET) != 0) {
        return 0;
    }
    return fread(destino, 1, bytes, archivo) == bytes;
}

static void hilo_cargador(void *parametro)
{
    u32 siguiente = 0;

    (void) parametro;
    while (trozos_cargados < total_trozos) {
        u32 primero;
        u32 cantidad;
        u32 i;
        s32 pedido = trozo_pedido;

        if (pedido >= 0 && (u32) pedido < total_trozos && !trozo_cargado[pedido]) {
            primero = (u32) pedido;
            cantidad = 1;
        } else {
            while (siguiente < total_trozos && trozo_cargado[siguiente]) {
                siguiente++;
            }
            if (siguiente >= total_trozos) {
                break;
            }
            primero = siguiente;
            for (cantidad = 1; cantidad < TROZOS_POR_LECTURA && primero + cantidad < total_trozos &&
                               !trozo_cargado[primero + cantidad];
                 cantidad++) {
            }
        }
        if (!leer_trozos(primero, cantidad)) {
            detener_por_error("no se pudo leer GE007.DAT");
        }
        for (i = 0; i < cantidad; i++) {
            trozo_cargado[primero + i] = 1;
        }
        trozos_cargados += cantidad;
        SignalSema(semaforo_cargado);
    }
    if (archivo != NULL) {
        fclose(archivo);
        archivo = NULL;
    }
    registrar("paquete: %u KB cargados", (unsigned) (bytes_paquete / 1024));
    SignalSema(semaforo_cargado);
    ExitDeleteThread();
}

static int abrir_desde_disco(void)
{
    sceCdlFILE f;

    sceCdInit(SCECdINoD);
    if (!sceCdSearchFile(&f, "\\" NOMBRE_PAQUETE ";1")) {
        return 0;
    }
    primer_sector = f.lsn;
    bytes_paquete = f.size;
    return 1;
}

static int abrir_archivo(const char *camino)
{
    archivo = fopen(camino, "rb");
    if (archivo == NULL) {
        return 0;
    }
    fseek(archivo, 0, SEEK_END);
    bytes_paquete = (u32) ftell(archivo);
    fseek(archivo, 0, SEEK_SET);
    return 1;
}

/* Directorio del ELF (mass:/GE007/SLUS_999.07 -> mass:/GE007/GE007.DAT). */
static void camino_junto_al_elf(char *salida, u32 tamanio)
{
    const char *elf = camino_arranque();
    const char *barra;
    u32 largo;

    salida[0] = '\0';
    if (elf == NULL) {
        return;
    }
    barra = strrchr(elf, '/');
    if (barra == NULL) {
        barra = strrchr(elf, ':');
    }
    if (barra == NULL) {
        return;
    }
    largo = (u32) (barra - elf) + 1;
    if (largo + sizeof(NOMBRE_PAQUETE) >= tamanio) {
        return;
    }
    memcpy(salida, elf, largo);
    strcpy(salida + largo, NOMBRE_PAQUETE);
}

int inicializar_paquete_datos(void)
{
    char camino[256];
    const char *elf = camino_arranque();
    CabeceraPaquete *cabecera;
    ee_sema_t sema;
    ee_thread_t th;
    s32 id;

    desde_disco = elf != NULL && strncmp(elf, "cdrom", 5) == 0;
    if (desde_disco) {
        if (!abrir_desde_disco()) {
            registrar("paquete: no se encontro %s en el disco", NOMBRE_PAQUETE);
            return 0;
        }
    } else {
        camino_junto_al_elf(camino, sizeof(camino));
        if ((camino[0] == '\0' || !abrir_archivo(camino)) && !abrir_archivo("host:" NOMBRE_PAQUETE)) {
            desde_disco = 1;
            if (!abrir_desde_disco()) {
                registrar("paquete: no se encontro %s", NOMBRE_PAQUETE);
                return 0;
            }
        }
    }
    if (bytes_paquete > (u32) (__paquete_fin_maximo - __paquete_inicio)) {
        registrar("paquete: %u bytes no caben en la RAM reservada", (unsigned) bytes_paquete);
        return 0;
    }
    total_trozos = (bytes_paquete + TROZO - 1) / TROZO;
    memset((void *) trozo_cargado, 0, sizeof(trozo_cargado));
    trozos_cargados = 0;

    memset(&sema, 0, sizeof(sema));
    sema.init_count = 0;
    sema.max_count = TROZOS_MAXIMOS + 1;
    semaforo_cargado = CreateSema(&sema);
#ifdef GE_DEV
    registrar("paquete: semaforo de trozos %d", (int) semaforo_cargado);
#endif

    memset(&th, 0, sizeof(th));
    th.func = (void *) hilo_cargador;
    th.stack = pila_cargador;
    th.stack_size = sizeof(pila_cargador);
    th.gp_reg = &_gp;
    th.initial_priority = PRIORIDAD_CARGADOR;
    id = CreateThread(&th);
    if (id < 0) {
        detener_por_error("no se pudo crear el hilo del paquete");
    }
    StartThread(id, NULL);

    esperar_paquete_datos(0, sizeof(CabeceraPaquete));
    cabecera = (CabeceraPaquete *) __paquete_inicio;
    if (cabecera->magia != MAGIA_PAQUETE || cabecera->version != VERSION_PAQUETE ||
        cabecera->tamanio != bytes_paquete) {
        registrar("paquete: cabecera invalida (magia %08x version %u tamanio %u)", (unsigned) cabecera->magia,
                  (unsigned) cabecera->version, (unsigned) cabecera->tamanio);
        return 0;
    }
    return 1;
}

#ifdef GE_DEBUG
/* Quien pidio la ultima lectura: se muestra si una lectura se sale del paquete. */
void *llamador_pi;
void *llamador_copia_rom;
void *llamador_copia_rom_alineada;
#endif

void esperar_paquete_datos(u32 desplazamiento, u32 tamanio)
{
    u32 primero;
    u32 ultimo;
    u32 i;

    if (tamanio == 0) {
        return;
    }
    if (desplazamiento + tamanio > bytes_paquete) {
        registrar("paquete: lectura fuera de rango %08x+%x", (unsigned) desplazamiento, (unsigned) tamanio);
#ifdef GE_DEBUG
        registrar("paquete: pedida desde %p (romCopy %p, romCopyAligned %p)", llamador_pi, llamador_copia_rom,
                  llamador_copia_rom_alineada);
#endif
        detener_por_error("lectura fuera del paquete de datos");
    }
    primero = desplazamiento / TROZO;
    ultimo = (desplazamiento + tamanio - 1) / TROZO;
    for (i = primero; i <= ultimo; i++) {
        while (!trozo_cargado[i]) {
            trozo_pedido = (s32) i;
            WaitSema(semaforo_cargado);
        }
    }
    trozo_pedido = -1;
}

/* --- PI: lecturas del "cartucho" ---------------------------------------------------- */

static OSMesgQueue *cola_pi;

void osCreatePiManager(OSPri prioridad, OSMesgQueue *cola, OSMesg *mensajes, s32 cantidad)
{
    (void) prioridad;
    osCreateMesgQueue(cola, mensajes, cantidad);
    cola_pi = cola;
}

OSMesgQueue *osPiGetCmdQueue(void)
{
    return cola_pi;
}

static void copiar_desde_paquete(u32 direccion, void *destino, u32 bytes, s32 sentido)
{
    if (sentido != OS_READ) {
        registrar("PI: escritura al cartucho ignorada (%08x)", (unsigned) direccion);
        return;
    }
    /* Un destino por debajo del ELF o fuera de la RAM viene de una reserva fallida (NULL mas un
     * desplazamiento): en la N64 pisaba RAM sin uso, en el EE pisaria el kernel. */
    if ((const u8 *) destino < _ftext || (u32) destino + bytes > FIN_RAM_EE) {
        registrar("PI: destino invalido %p para %08x+%x", destino, (unsigned) direccion, (unsigned) bytes);
#ifdef GE_DEBUG
        registrar("PI: pedida desde %p (romCopy %p, romCopyAligned %p)", llamador_pi, llamador_copia_rom,
                  llamador_copia_rom_alineada);
#endif
        detener_por_error("lectura del paquete a una direccion invalida");
    }
    esperar_paquete_datos(direccion, bytes);
    memmove(destino, __paquete_inicio + direccion, bytes);
}

s32 osPiStartDma(OSIoMesg *mb, s32 prioridad, s32 sentido, u32 direccion, void *destino, u32 bytes,
                 OSMesgQueue *mq)
{
    (void) prioridad;
#ifdef GE_DEBUG
    llamador_pi = __builtin_return_address(0);
#endif
    copiar_desde_paquete(direccion, destino, bytes, sentido);
    if (mb != NULL) {
        mb->hdr.retQueue = mq;
        mb->dramAddr = destino;
        mb->devAddr = direccion;
        mb->size = bytes;
    }
    if (mq != NULL) {
        osSendMesg(mq, (OSMesg) mb, OS_MESG_NOBLOCK);
    }
    return 0;
}

s32 osEPiStartDma(OSPiHandle *manejador, OSIoMesg *mb, s32 sentido)
{
    (void) manejador;
    return osPiStartDma(mb, mb->hdr.pri, sentido, mb->devAddr, mb->dramAddr, mb->size, mb->hdr.retQueue);
}

s32 osPiRawStartDma(s32 sentido, u32 direccion, void *destino, u32 bytes)
{
#ifdef GE_DEBUG
    llamador_pi = __builtin_return_address(0);
#endif
    copiar_desde_paquete(direccion, destino, bytes, sentido);
    return 0;
}

u32 osPiGetStatus(void)
{
    return 0;
}

/* Las lecturas de E/S del cartucho solo servian para la linea de comandos de los kits de
 * desarrollo (argumentos.c): esa zona devuelve los argumentos del ELF y el resto se lee a cero. */
s32 osPiRawReadIo(u32 direccion, u32 *valor)
{
    if (!leer_palabra_argumentos(direccion, valor)) {
        *valor = 0;
    }
    return 0;
}

s32 osPiReadIo(u32 direccion, u32 *valor)
{
    return osPiRawReadIo(direccion, valor);
}

s32 osPiWriteIo(u32 direccion, u32 valor)
{
    (void) direccion;
    (void) valor;
    return 0;
}

s32 osPiRawWriteIo(u32 direccion, u32 valor)
{
    return osPiWriteIo(direccion, valor);
}

OSPiHandle *osCartRomInit(void)
{
    static OSPiHandle manejador;

    return &manejador;
}
