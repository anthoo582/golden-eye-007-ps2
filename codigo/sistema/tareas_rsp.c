#include <tamtypes.h>
#include <kernel.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>
#include <PR/sptask.h>

#include "sistema/sistema_ps2.h"
#include "depuracion/medidor_rendimiento.h"

/* El RSP y el RDP no existen en la PS2: las tareas que el planificador les da se ejecutan en
 * el EE en el momento de arrancarlas. La de graficos convierte la lista de dibujo en paquetes
 * del GS (graficos/interprete_gbi.c) y la de audio ejecuta los comandos del microcodigo de
 * audio (audio/microcodigo_audio.c). Al terminar se avisa con los mismos eventos SP y DP que
 * enviaria la N64; el planificador los procesa despues de volver de __scExec. */

/* Simbolos del microcodigo que el juego guarda en las tareas; nunca se leen. */
long long int rspbootTextStart[2];
long long int rspbootTextEnd[1];
long long int gsp3DTextStart[2];
long long int gsp3DTextEnd[1];
long long int gsp3DDataStart[2];
long long int gsp3DDataEnd[1];
long long int aspMainTextStart[2];
long long int aspMainTextEnd[1];
long long int aspMainDataStart[2];
long long int aspMainDataEnd[1];

static OSTask *tarea_cargada;

void osSpTaskLoad(OSTask *tarea)
{
    tarea_cargada = tarea;
}

void osSpTaskStartGo(OSTask *tarea)
{
    if (tarea == NULL) {
        tarea = tarea_cargada;
    }
    tarea_cargada = NULL;
    if (tarea == NULL) {
        return;
    }
    switch (tarea->t.type) {
        case M_GFXTASK:
            MEDIR_INICIO(MEDIDA_GRAFICOS);
            ejecutar_tarea_graficos(tarea);
            MEDIR_FIN(MEDIDA_GRAFICOS);
            enviar_evento_sistema(OS_EVENT_SP);
            enviar_evento_sistema(OS_EVENT_DP);
            break;
        case M_AUDTASK:
            MEDIR_INICIO(MEDIDA_AUDIO);
            ejecutar_tarea_audio(tarea);
            MEDIR_FIN(MEDIDA_AUDIO);
            enviar_evento_sistema(OS_EVENT_SP);
            break;
        default:
            registrar("tarea RSP desconocida: %d", (int) tarea->t.type);
            enviar_evento_sistema(OS_EVENT_SP);
            break;
    }
}

/* Las tareas terminan dentro de osSpTaskStartGo: nunca hay una a medias que ceder. */
void osSpTaskYield(void)
{
}

OSYieldResult osSpTaskYielded(OSTask *tarea)
{
    (void) tarea;
    return 0;
}

void osDpSetStatus(u32 estado)
{
    (void) estado;
}

s32 osDpSetNextBuffer(void *buffer, u64 tamanio)
{
    (void) buffer;
    (void) tamanio;
    return 0;
}

/* Contadores del RDP (reloj, comandos, tuberia, TMEM): el grafico de velocidad de depuracion
 * muestra en su lugar el tiempo medido del GS. */
void osDpGetCounters(u32 *contadores)
{
    contadores[0] = medidor_ciclos_gs();
    contadores[1] = 0;
    contadores[2] = 0;
    contadores[3] = 0;
}
