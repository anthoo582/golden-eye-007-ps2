#ifndef GRAFICOS_CACHE_TEXTURAS_H
#define GRAFICOS_CACHE_TEXTURAS_H

#include <ultra64.h>

/* Texturas convertidas que viven en la VRAM del GS. Se buscan por el contenido de la TMEM y los
 * parametros del tile; la VRAM libre se usa como un anillo y se pisan las mas antiguas. */

typedef struct {
    u64 tex0;          /* sin TFX ni TCC: los pone el combinador */
    u64 clamp;
    u32 ancho;         /* tamanio de la imagen en la VRAM */
    u32 alto;
} TexturaGs;

typedef struct {
    u32 aciertos;
    u32 fallos;
    u32 expulsiones;
    u32 bytes_subidos;
    u32 bloques_ocupados;
    u32 entradas;
    u32 rechazadas;
} EstadisticasTexturas;

extern EstadisticasTexturas estadisticas_texturas;

void cache_texturas_inicializar(void);
void cache_texturas_comenzar_cuadro(void);
void cache_texturas_vaciar(void);
u32 cache_texturas_reservar_permanente(u32 bloques);
u32 cache_texturas_bloques_totales(void);

/* Devuelve 0 si la textura del tile no se puede usar (demasiado grande). Con blanca se pide la
 * variante con RGB blanco y el alfa de la textura. */
int cache_texturas_obtener(int tile, int tlut_ia16, int blanca, TexturaGs *salida);

#endif
