#include <ultra64.h>

#include "memoria/paginas_codigo.h"
#include "sistema/sistema_ps2.h"

/* En la N64 el codigo del juego vive en la ROM y se pagina con la TLB en 90 paginas de 8 KB al
 * final de la RAM; los bancos de memoria del juego terminan donde empiezan esas paginas. En la
 * PS2 el codigo ya esta cargado en el ELF: la memoria del juego termina en _finMemoriaJuego
 * (compilacion/ps2.ld) y nunca hay fallos de pagina que atender. */

extern u8 _finMemoriaJuego[];

static u32 cargas_pagina;

void tlbmanageEstablishManagementTable(void)
{
    cargas_pagina = 0;
}

void tlbmanageResetCurrentEntriesCount(void)
{
    cargas_pagina = 0;
}

/* La pantalla de fallo la llama con la direccion que fallo para traer su pagina de codigo: aqui
 * esa direccion ya es la del codigo cargado. */
void tlbmanageTranslateLoadRomFromTlbAddress(u32 address)
{
    cargas_pagina++;
    registrar("fallo de pagina en %08x: el codigo de la PS2 no se pagina", (unsigned) address);
}

u8 (*tlbmanageGetTlbAllocatedBlock(void))[TLB_BLOCK_SIZE]
{
    return (u8(*)[TLB_BLOCK_SIZE]) _finMemoriaJuego;
}
