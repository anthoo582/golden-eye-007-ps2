#ifndef GRAFICOS_CAMPOS_GFX_H
#define GRAFICOS_CAMPOS_GFX_H

/* En el EE (little-endian) los campos de bits de Gfx no caen en los mismos bits que en la
 * N64, asi que los comandos se leen y escriben siempre desde las dos palabras de 32 bits. */

#define GFX_COMANDO(g)            ((s8) ((g)->words.w0 >> 24))
#define GFX_DMA_PARAMETRO(g)      (((g)->words.w0 >> 16) & 0xFF)
#define GFX_DMA_LONGITUD(g)       ((g)->words.w0 & 0xFFFF)
#define GFX_DMA_DIRECCION(g)      ((g)->words.w1)
#define GFX_TRI_VERTICE(g, i)     (((g)->words.w1 >> (16 - 8 * (i))) & 0xFF)
#define GFX_BYTE_W0(g, i)         (((g)->words.w0 >> (24 - 8 * (i))) & 0xFF)

/* Byte i (0..7) y media palabra i (0..3) del comando tal como estaban en la memoria de la N64. */
#define GFX_BYTE(g, i)            ((u8) (((i) < 4 ? ((const Gfx *) (g))->words.w0 : ((const Gfx *) (g))->words.w1) \
                                         >> (24 - 8 * ((i) & 3))))
#define GFX_MEDIA(g, i)           ((u16) (((i) < 2 ? ((const Gfx *) (g))->words.w0 : ((const Gfx *) (g))->words.w1) \
                                          >> (16 - 16 * ((i) & 1))))

/* Gloadtile/Gsettilesize: sl en los bits 23..12 de w0 y tl en los bits 11..0. */
#define GFX_FIJAR_CARGA_SL(g, v)  ((g)->words.w0 = ((g)->words.w0 & ~(0xFFFu << 12)) | (((u32) (v) & 0xFFF) << 12))
#define GFX_FIJAR_CARGA_TL(g, v)  ((g)->words.w0 = ((g)->words.w0 & ~0xFFFu) | ((u32) (v) & 0xFFF))

#endif
