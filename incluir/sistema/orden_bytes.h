#ifndef SISTEMA_ORDEN_BYTES_H
#define SISTEMA_ORDEN_BYTES_H

#include <ultra64.h>

/* Acceso a datos que el RDP (o un lector byte a byte) espera en el orden de bytes de la N64:
 * texeles, paletas y cabeceras de archivos de la ROM. */

/* Constantes de 16 y 32 bits guardadas en memoria con el orden de la N64 (paletas y texeles
 * declarados en C que el emulador de la TMEM copia byte a byte). */
#define CONSTANTE_N64_16(v) ((u16) ((((u32) (v) & 0xFFu) << 8) | (((u32) (v) >> 8) & 0xFFu)))
#define CONSTANTE_N64_32(v) ((u32) ((((u32) (v) & 0xFFu) << 24) | (((u32) (v) & 0xFF00u) << 8) | \
                                    (((u32) (v) >> 8) & 0xFF00u) | (((u32) (v) >> 24) & 0xFFu)))

static inline void escribir_be16(void *p, u32 v)
{
    u8 *b = (u8 *) p;

    b[0] = (u8) (v >> 8);
    b[1] = (u8) v;
}

static inline void escribir_be32(void *p, u32 v)
{
    u8 *b = (u8 *) p;

    b[0] = (u8) (v >> 24);
    b[1] = (u8) (v >> 16);
    b[2] = (u8) (v >> 8);
    b[3] = (u8) v;
}

static inline u16 leer_be16(const void *p)
{
    const u8 *b = (const u8 *) p;

    return (u16) ((b[0] << 8) | b[1]);
}

static inline u32 leer_be32(const void *p)
{
    const u8 *b = (const u8 *) p;

    return ((u32) b[0] << 24) | ((u32) b[1] << 16) | ((u32) b[2] << 8) | b[3];
}

#endif
