#include <tamtypes.h>
#include <kernel.h>
#include <audsrv.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>
#include <PR/rcp.h>

#include "sistema/sistema_ps2.h"
#include "sistema/modulos_iop.h"

/* El AI de la N64 (osAiSetFrequency, osAiSetNextBuffer, osAiGetLength) pasa a audsrv, que
 * mezcla en el SPU2. Las muestras ya salen del microcodigo de audio como s16 nativas del EE. */

#define VOLUMEN_SALIDA MAX_VOLUME

static int audio_disponible;
static u32 frecuencia_actual;
static u32 bytes_ultimo_bufer;
static u32 bufers_descartados;

void inicializar_salida_audio(void)
{
    audio_disponible = ejecutar_modulo_iop("libsd", irx_libsd, irx_libsd_tamanio) &&
                       ejecutar_modulo_iop("audsrv", irx_audsrv, irx_audsrv_tamanio) && audsrv_init() == 0;
    if (!audio_disponible) {
        registrar("audio: audsrv no disponible, el juego seguira sin sonido");
        return;
    }
    audsrv_set_volume(VOLUMEN_SALIDA);
}

s32 osAiSetFrequency(u32 frecuencia)
{
    struct audsrv_fmt_t formato;
    u32 tasa_dac;

    /* Misma cuenta que la N64: la frecuencia real sale del reloj del VI dividido por un entero. */
    tasa_dac = (u32) (((f32) VI_NTSC_CLOCK / (f32) frecuencia) + 0.5f);
    if (tasa_dac < 132) {
        return -1;
    }
    frecuencia_actual = VI_NTSC_CLOCK / tasa_dac;
    if (audio_disponible) {
        formato.freq = (int) frecuencia;
        formato.bits = 16;
        formato.channels = 2;
        if (audsrv_set_format(&formato) != 0) {
            registrar("audio: audsrv no acepto %u Hz", (unsigned) frecuencia);
        } else {
            registrar("audio: %u Hz, cola de audsrv de %d bytes", (unsigned) frecuencia,
                      audsrv_available() + audsrv_queued());
        }
    }
    return (s32) frecuencia_actual;
}

/* Lo que no cabe en la cola de audsrv espera aqui al siguiente envio. La N64 tiene dos bufers
 * en el DAC y el juego genera el tercero mientras suenan; la cola de audsrv (unos 9 KB a 22 kHz)
 * no siempre alcanza para los tres y cuando el hilo de audio se retrasa y genera dos cuadros
 * seguidos se llena. Esperar a que haya sitio frenaria al hilo de audio, y el juego espera en
 * otros hilos a que este procese las ordenes de los secuenciadores: igual que en la N64, el DAC
 * nunca lo frena. La reserva entra en osAiGetLength, asi que el juego genera menos hasta
 * vaciarla; solo se descarta audio si se acumula mas de lo que cabe en ella. */
#define BYTES_RESERVA_AUDIO (16 * 1024)

static u8 reserva[BYTES_RESERVA_AUDIO] __attribute__((aligned(64)));
static u32 bytes_reserva;

/* Envia lo que quepa (en muestras estereo enteras) y devuelve cuantos bytes entraron. */
static u32 enviar_a_audsrv(const u8 *datos, u32 bytes)
{
    int libre = audsrv_available();
    u32 cantidad;

    if (libre <= 0) {
        return 0;
    }
    cantidad = ((u32) libre < bytes ? (u32) libre : bytes) & ~3u;
    if (cantidad == 0) {
        return 0;
    }
    /* audsrv copia los datos por SIF: deben estar en la RAM, no solo en la cache. */
    SyncDCache((void *) datos, (u8 *) datos + cantidad);
    audsrv_play_audio((const char *) datos, (int) cantidad);
    return cantidad;
}

s32 osAiSetNextBuffer(void *bufer, u32 bytes)
{
    const u8 *datos = (const u8 *) bufer;
    u32 enviados;
    u32 resto;

    if (!audio_disponible || bytes == 0) {
        return 0;
    }
    if (bytes_reserva > 0) {
        enviados = enviar_a_audsrv(reserva, bytes_reserva);
        bytes_reserva -= enviados;
        if (bytes_reserva > 0 && enviados > 0) {
            memmove(reserva, reserva + enviados, bytes_reserva);
        }
    }
    enviados = (bytes_reserva == 0) ? enviar_a_audsrv(datos, bytes) : 0;
    resto = bytes - enviados;
    bytes_ultimo_bufer = bytes;
    if (resto == 0) {
        return 0;
    }
    if (bytes_reserva + resto > BYTES_RESERVA_AUDIO) {
        if (bufers_descartados++ == 0) {
            registrar("audio: la cola de audsrv y la reserva estan llenas, se descarta audio");
        }
        return -1;
    }
    memcpy(reserva + bytes_reserva, datos + enviados, resto);
    bytes_reserva += resto;
    return 0;
}

/* Bufers que no cupieron ni en la cola de audsrv ni en la reserva desde el arranque. */
u32 audio_bufers_descartados(void)
{
    return bufers_descartados;
}

/* En la N64 devuelve lo que falta del bufer que suena, con el siguiente ya en cola. El juego
 * lo usa para calcular cuantas muestras generar: se descuenta el ultimo bufer enviado. */
u32 osAiGetLength(void)
{
    int en_cola;

    if (!audio_disponible) {
        return 0;
    }
    en_cola = audsrv_queued() + (int) bytes_reserva;
    if (en_cola <= (int) bytes_ultimo_bufer) {
        return 0;
    }
    return (u32) (en_cola - (int) bytes_ultimo_bufer) & ~3u;
}

u32 osAiGetStatus(void)
{
    return 0;
}
