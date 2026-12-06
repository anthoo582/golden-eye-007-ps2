#ifndef GRAFICOS_SINTETIZADOR_GS_H
#define GRAFICOS_SINTETIZADOR_GS_H

#include <ultra64.h>

/* Salida al Graphics Synthesizer: paquetes GIF enviados por DMA (canal 2, PATH3), framebuffer
 * doble de 16 bits, Z de 24 bits y volteo en el retrazo cuando el GS termina el cuadro. */

#define GS_ANCHO 640
#define GS_ALTO  448

/* Bits de PRIM salvo el tipo de primitiva. */
#define GS_PRIM_IIP (1u << 3)
#define GS_PRIM_TME (1u << 4)
#define GS_PRIM_FGE (1u << 5)
#define GS_PRIM_ABE (1u << 6)
#define GS_PRIM_FST (1u << 8)

typedef struct {
    u64 tex0;
    u64 tex1;
    u64 clamp;
    u64 alpha;
    u64 test;
    u64 zbuf;
    u64 fogcol;
    u64 scissor;
    u64 texa;
    u32 prim;
    u32 fba;
    u32 dither;
    u32 mascara_color; /* FRAME.FBMSK */
} EstadoGs;

/* Vertice ya proyectado: x, y en pixeles del framebuffer del GS, z de 24 bits (mayor es mas
 * cerca), s/t/q para texturas con perspectiva (s y t ya divididos por w) o texeles para sprites. */
typedef struct {
    float x, y;
    u32 z;
    float s, t, q;
    u8 r, g, b, a;
    u8 niebla;
} VerticeGs;

void gs_inicializar(void);

/* Un cuadro: se dibuja en el buffer indicado y al terminar queda pendiente de mostrarse. */
void gs_comenzar_cuadro(int buffer);
void gs_terminar_cuadro(void);
void gs_mostrar_buffer(int buffer);
int gs_buffer_en_pantalla(void);
int gs_volteo_pendiente(void);
void gs_en_vblank(void);
void gs_pantalla_negra(int negra);
void gs_ceder_pantalla(void);
void gs_desplazar_pantalla(int lineas);

void gs_aplicar_estado(const EstadoGs *estado);
void gs_triangulo(const VerticeGs *a, const VerticeGs *b, const VerticeGs *c);
void gs_sprite(const VerticeGs *a, const VerticeGs *b);

/* Subida de una imagen a la VRAM. Los datos deben seguir intactos hasta que el GS los lea:
 * se copian al paquete o se referencian si estan en el bufer de texturas del cuadro. */
void gs_subir_imagen(u32 tbp, u32 tbw, u32 psm, u32 x, u32 y, u32 w, u32 h, const void *datos, u32 bytes);
u8 *gs_reservar_bufer_textura(u32 bytes);

void gs_limpiar_z(int x0, int y0, int x1, int y1);
void gs_rellenar(int x0, int y0, int x1, int y1, u8 r, u8 g, u8 b, u8 a);

/* VRAM libre para texturas (en bloques de 256 bytes). */
u32 gs_vram_inicio_texturas(void);
u32 gs_vram_fin_texturas(void);
u64 gs_registro_zbuf(int escribir);
u64 gs_registro_frame(int buffer, u32 mascara);

typedef struct {
    u32 triangulos;
    u32 sprites;
    u32 subidas;
    u32 bytes_subidos;
    u32 qwords_paquete;
    u32 cambios_estado;
    u32 ciclos_espera_dma;
} EstadisticasGs;

extern EstadisticasGs estadisticas_gs;

/* Ciclos del EE que tardo el GS en el ultimo cuadro (del primer envio al FINISH). */
u32 gs_ciclos_ultimo_cuadro(void);

#endif
