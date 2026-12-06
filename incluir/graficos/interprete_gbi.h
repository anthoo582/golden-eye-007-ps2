#ifndef GRAFICOS_INTERPRETE_GBI_H
#define GRAFICOS_INTERPRETE_GBI_H

#include <ultra64.h>
#include <PR/sptask.h>

/* Ejecuta las tareas de graficos del juego (listas F3D con TRI4) sobre el GS. */
void inicializar_renderizador(void);
void ejecutar_tarea_graficos(OSTask *tarea);

#endif
