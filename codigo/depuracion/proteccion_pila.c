#include <tamtypes.h>

#include <ultra64.h>

#include "sistema/sistema_ps2.h"

/* Compilacion con PROTEGER_PILA=1 (-fstack-protector-all): cada funcion deja un valor testigo
 * entre sus variables locales y los registros guardados y lo comprueba al volver. El codigo de
 * la decompilacion se ajusto al marco de pila de IDO, que a veces dejaba sitio de sobra detras de
 * un struct o array local; con GCC una escritura de mas pisa los registros del llamador. Este
 * manejador dice en que funcion paso. */

#ifdef GE_PROTEGER_PILA

u32 __stack_chk_guard = 0x8A2F1C5Bu;

void __stack_chk_fail(void) __attribute__((noreturn, no_stack_protector));

void __stack_chk_fail(void)
{
    /* La llamada (jal y su hueco de retardo) esta en el epilogo de la funcion danada. Como no
     * vuelve, puede ser lo ultimo de la funcion y la direccion de retorno caer ya en la
     * siguiente: se da la del propio jal. */
    registrar("pila: testigo pisado en la funcion de %p", (u8 *) __builtin_return_address(0) - 8);
    detener_por_error("pila corrupta: una variable local escribio sobre los registros guardados");
}

#endif
