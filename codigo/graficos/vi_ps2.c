#include <tamtypes.h>

#include <ultra64.h>
#include <PR/os.h>

#include "graficos/vi_ps2.h"
#include "graficos/sintetizador_gs.h"
#include "graficos/ajustes_video.h"

/* Interfaz de video del N64 sobre el GS. El modo (resolucion, escalas) lo resuelve el
 * renderizador con el ancho de la imagen de color; aqui quedan el intercambio de buffers, la
 * pantalla negra y el desplazamiento vertical con el que el juego hace temblar la imagen. */

static u32 direcciones[2];
static volatile u32 siguiente;
static OSViMode *modo_actual;
static u32 caracteristicas;
static int desplazamiento;

void inicializar_vi(void)
{
    direcciones[0] = (u32) cfb_16[0];
    direcciones[1] = (u32) cfb_16[1];
    siguiente = direcciones[0];
    modo_actual = &osViModeTable[OS_VI_NTSC_LAN1];
    gs_pantalla_negra(1);
}

int vi_buffer_para_imagen(u32 direccion)
{
    int atras = gs_buffer_en_pantalla() ^ 1;

    if (direccion != 0) {
        direcciones[atras] = direccion;
    }
    return atras;
}

int vi_desplazamiento_vertical(void)
{
    return desplazamiento;
}

void osViSwapBuffer(void *framebuffer)
{
    u32 d = (u32) framebuffer;
    int pantalla = gs_buffer_en_pantalla();
    int atras = pantalla ^ 1;

    siguiente = d;
    if (direcciones[atras] == d || direcciones[pantalla] != d) {
        direcciones[atras] = d;
        gs_mostrar_buffer(atras);
    }
}

void *osViGetCurrentFramebuffer(void)
{
    return (void *) direcciones[gs_buffer_en_pantalla()];
}

void *osViGetNextFramebuffer(void)
{
    if (gs_volteo_pendiente()) {
        return (void *) siguiente;
    }
    return (void *) direcciones[gs_buffer_en_pantalla()];
}

/* El temblor mueve el inicio vertical (en medias lineas) respecto del modo de la tabla. */
void osViSetMode(OSViMode *modo)
{
    const OSViMode *base = &osViModeTable[OS_VI_NTSC_LAN1];
    s32 delta;

    modo_actual = modo;
    delta = (s32) (s16) (modo->fldRegs[0].vStart >> 16) - (s32) (s16) (base->fldRegs[0].vStart >> 16);
    if (modo->type == OS_VI_MPAL_LAN1 || modo->type == OS_VI_MPAL_LAN2 || modo->type == OS_VI_MPAL_HAF1) {
        base = &osViModeTable[OS_VI_MPAL_LAN1];
        delta = (s32) (s16) (modo->fldRegs[0].vStart >> 16) - (s32) (s16) (base->fldRegs[0].vStart >> 16);
    }
    if (delta > 64 || delta < -64) {
        delta = 0;
    }
    desplazamiento = (delta * GS_ALTO) / 480;
    gs_desplazar_pantalla(desplazamiento);
}

u32 osViGetCurrentMode(void)
{
    return modo_actual->type;
}

void osViBlack(u8 activo)
{
    gs_pantalla_negra(activo != 0);
}

void osViFade(u8 activo, u16 retrazos)
{
    (void) retrazos;
    gs_pantalla_negra(activo != 0);
}

/* El GS ya filtra y no tiene correccion de gamma ni repeticion de lineas que activar. */
void osViSetSpecialFeatures(u32 funciones)
{
    caracteristicas = funciones;
}

void osViRepeatLine(u8 activo)
{
    (void) activo;
}

/* El GS dibuja cada framebuffer a pantalla completa con la escala que sale de su ancho, que es
 * lo que el juego consigue con estas escalas del VI (siempre vista / buffer = 1). */
void osViSetXScale(f32 escala)
{
    (void) escala;
}

void osViSetYScale(f32 escala)
{
    (void) escala;
}

u32 osViGetStatus(void)
{
    return caracteristicas;
}

u32 osViGetCurrentField(void)
{
    return 0;
}
