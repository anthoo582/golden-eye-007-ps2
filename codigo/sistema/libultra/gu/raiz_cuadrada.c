#include <ultra64.h>
#include "guint.h"

/* sqrtf.s y libm_vals.s de libultra. sqrt.s existe tanto en el VR4300 como en el EE. */

f32 sqrtf(f32 x)
{
    f32 r;

    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* NaN silencioso de libultra (0x7F810000). El EE no tiene NaN: el patron se lee como un numero
 * muy grande. Se define por bits porque C no tiene literales de NaN con un patron concreto. */
__asm__(".section .rodata\n"
        ".balign 4\n"
        ".globl __libm_qnan_f\n"
        "__libm_qnan_f:\n"
        ".word 0x7F810000\n"
        ".previous\n");
