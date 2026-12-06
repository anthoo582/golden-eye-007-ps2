/* Un archivo del segmento obseg (modelo, escenario, colision, configuracion de nivel, informe o
 * texto): los datos y despues las constantes, en la direccion BASE con la que el juego los
 * reubica al cargarlos (0x05000000 los modelos, 0x0F000000 los escenarios, 0 el resto). El
 * tamanio queda alineado a 16 bytes como en la ROM: el juego ajusta cada reserva de memoria al
 * tamanio descomprimido y lo que se reserve despues tiene que seguir alineado. */

OUTPUT_ARCH(mips)

SECTIONS
{
   .datos BASE : AT(0)
   {
      *(.data .data.*)
      *(.rodata .rodata.*)
      *(.bss .bss.* COMMON)
      . = ALIGN(16);
   }

   /DISCARD/ : {
      *(.text .text.*)
      *(.MIPS.abiflags)
      *(.reginfo)
      *(.gnu.attributes)
      *(.pdr)
      *(.mdebug*)
      *(.comment)
      *(.options)
      *(.gptab.*)
   }
}
