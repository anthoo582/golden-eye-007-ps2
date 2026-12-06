#include <ultra64.h>
#include "juego/juego.h"

#include "graficos/ajustes_video.h"

/* SCREEN_HEIGHT #define changes based on version (PAL or NTSC) */
u8 cfb_16[NUM_VIDEO_FRAME_BUFFERS][SCREEN_WIDTH * SCREEN_HEIGHT * 2];


