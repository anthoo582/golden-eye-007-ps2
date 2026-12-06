#include <tamtypes.h>
#include <stddef.h>

/* memcpy, memset y memmove para todo el programa (el enlace los sustituye con --wrap). Los de
 * newlib solo usan palabras grandes con los dos punteros alineados a 16 bytes y 32 bytes o mas:
 * cualquier otro caso (copias de estructuras, bufers alineados a 8) iba byte a byte. Estos copian
 * de 8 en 8 con cualquier alineacion: si las direcciones no casan, la lectura usa LDL/LDR.
 *
 * Sin optimize("no-tree-loop-distribute-patterns") GCC convertiria los bucles de bytes en llamadas
 * a memcpy y memset, es decir, en llamadas a si mismos. */

#define SIN_IDIOMAS __attribute__((optimize("no-tree-loop-distribute-patterns")))

void *__wrap_memcpy(void *destino, const void *origen, size_t n);
void *__wrap_memset(void *destino, int valor, size_t n);
void *__wrap_memmove(void *destino, const void *origen, size_t n);

static inline u64 leer64_desalineado(const u8 *p)
{
    u64 v;

    __asm__("ldl %0, 7(%1)\n\tldr %0, 0(%1)" : "=&r"(v) : "r"(p) : "memory");
    return v;
}

SIN_IDIOMAS void *__wrap_memcpy(void *destino, const void *origen, size_t n)
{
    u8 *d = (u8 *) destino;
    const u8 *s = (const u8 *) origen;

    if (n >= 16) {
        while (((u32) d & 7) != 0) {
            *d++ = *s++;
            n--;
        }
        if (((u32) s & 7) == 0) {
            while (n >= 32) {
                u64 a = ((const u64 *) s)[0];
                u64 b = ((const u64 *) s)[1];
                u64 c = ((const u64 *) s)[2];
                u64 e = ((const u64 *) s)[3];

                ((u64 *) d)[0] = a;
                ((u64 *) d)[1] = b;
                ((u64 *) d)[2] = c;
                ((u64 *) d)[3] = e;
                d += 32;
                s += 32;
                n -= 32;
            }
            while (n >= 8) {
                *(u64 *) d = *(const u64 *) s;
                d += 8;
                s += 8;
                n -= 8;
            }
        } else {
            while (n >= 16) {
                u64 a = leer64_desalineado(s);
                u64 b = leer64_desalineado(s + 8);

                ((u64 *) d)[0] = a;
                ((u64 *) d)[1] = b;
                d += 16;
                s += 16;
                n -= 16;
            }
            while (n >= 8) {
                *(u64 *) d = leer64_desalineado(s);
                d += 8;
                s += 8;
                n -= 8;
            }
        }
    }
    while (n-- > 0) {
        *d++ = *s++;
    }
    return destino;
}

SIN_IDIOMAS void *__wrap_memset(void *destino, int valor, size_t n)
{
    u8 *d = (u8 *) destino;
    u8 b = (u8) valor;

    if (n >= 16) {
        u64 v = b;

        v |= v << 8;
        v |= v << 16;
        v |= v << 32;
        while (((u32) d & 7) != 0) {
            *d++ = b;
            n--;
        }
        while (n >= 32) {
            ((u64 *) d)[0] = v;
            ((u64 *) d)[1] = v;
            ((u64 *) d)[2] = v;
            ((u64 *) d)[3] = v;
            d += 32;
            n -= 32;
        }
        while (n >= 8) {
            *(u64 *) d = v;
            d += 8;
            n -= 8;
        }
    }
    while (n-- > 0) {
        *d++ = b;
    }
    return destino;
}

SIN_IDIOMAS void *__wrap_memmove(void *destino, const void *origen, size_t n)
{
    u8 *d = (u8 *) destino;
    const u8 *s = (const u8 *) origen;

    /* Hacia delante se puede copiar si el destino esta antes o no se pisan. */
    if (d <= s || d >= s + n) {
        return __wrap_memcpy(destino, origen, n);
    }
    d += n;
    s += n;
    if ((((u32) d | (u32) s) & 7) == 0) {
        while (n >= 8) {
            d -= 8;
            s -= 8;
            *(u64 *) d = *(const u64 *) s;
            n -= 8;
        }
    }
    while (n-- > 0) {
        *--d = *--s;
    }
    return destino;
}
