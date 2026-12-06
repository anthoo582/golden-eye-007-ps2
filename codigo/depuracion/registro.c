#include <tamtypes.h>
#include <kernel.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "depuracion/registro.h"
#include "depuracion/monitor_remoto.h"

/* Registro del port: guarda las ultimas lineas para la pantalla de fallo y, en DEBUG y DEV, las
 * imprime por la salida estandar (consola del emulador o host:). Tambien reemplaza a rmon, el
 * monitor remoto de los kits de desarrollo de la N64, que en una consola no esta conectado. */

static char lineas[LINEAS_REGISTRO][LARGO_LINEA_REGISTRO];
static volatile u32 siguiente_linea;

void registrar_lista(const char *formato, va_list args)
{
    char *destino;
    int intr = DI();

    destino = lineas[siguiente_linea % LINEAS_REGISTRO];
    siguiente_linea++;
    if (intr) {
        EI();
    }
    vsnprintf(destino, LARGO_LINEA_REGISTRO, formato, args);
#ifdef GE_DEBUG
    printf("[GE] %s\n", destino);
#endif
}

void registrar(const char *formato, ...)
{
    va_list args;

    va_start(args, formato);
    registrar_lista(formato, args);
    va_end(args);
}

const char *linea_registro(u32 indice_desde_ultima)
{
    u32 total = siguiente_linea;

    if (indice_desde_ultima >= LINEAS_REGISTRO || indice_desde_ultima >= total) {
        return NULL;
    }
    return lineas[(total - 1 - indice_desde_ultima) % LINEAS_REGISTRO];
}

/* osSyncPrintf de libultra: en la N64 salia por el monitor remoto del kit. */
void osSyncPrintf(const char *formato, ...)
{
#ifdef GE_DEBUG
    va_list args;

    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
#else
    (void) formato;
#endif
}

void osAsyncPrintf(const char *formato, ...)
{
#ifdef GE_DEBUG
    va_list args;

    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
#else
    (void) formato;
#endif
}

/* rmon: el juego comprueba si hay un kit conectado; en la PS2 nunca lo hay. */
#define INDY_NOT_DETECTED 1

void rmonMain(void)
{
}

s32 rmonGetToken(void)
{
    return 0;
}

s32 rmonStatus(void)
{
    return INDY_NOT_DETECTED;
}

void rmonPrintf(const char *formato, ...)
{
    (void) formato;
}

/* E/S con el PC del kit (indy_comms): solo se usaba con el kit conectado. */
void osWriteHost(void *bufer, u32 tamanio)
{
    (void) bufer;
    (void) tamanio;
}

void osReadHost(void *bufer, u32 tamanio)
{
    memset(bufer, 0, tamanio);
}
