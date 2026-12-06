#ifndef GRAFICOS_VI_PS2_H
#define GRAFICOS_VI_PS2_H

#include <ultra64.h>

/* Los framebuffers del juego (cfb_16, el de los menus a 440x330, el de la camara) no existen en
 * la RAM de la PS2: cada direccion se asocia al buffer del GS en el que se dibuja y que despues
 * muestra osViSwapBuffer. */

/* Buffer del GS en el que dibujar una imagen de color del juego. */
int vi_buffer_para_imagen(u32 direccion);

/* Desplazamiento vertical de la pantalla (temblor) en lineas del GS. */
int vi_desplazamiento_vertical(void);

void inicializar_vi(void);

#endif
