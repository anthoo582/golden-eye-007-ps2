/* GE007.DAT: los segmentos de datos de la ROM de la N64 en el orden de ge007.ld, compilados
 * para el EE. Cada segmento termina alineado a 16 bytes como en la ROM: el juego reserva memoria
 * con el tamanio de los segmentos y las listas de dibujo tienen que quedar alineadas a 8. Cada segmento conserva la direccion virtual con la que el juego lo usa (los
 * segmentos 0x01000000 y 0x02000000 del RSP, o 0 para los que se reubican al cargarlos) y su
 * posicion en el archivo es la "direccion de ROM" que pasa a osPiStartDma. El ELF del juego toma
 * los simbolos de aqui con -R. */

#define BEGIN_SEG(name, rompos, rampos) \
	_##name##SegmentStart = ADDR(.name); \
	_##name##SegmentRomStart = rompos; \
	.name rampos : AT(rompos)

#define END_SEG(name) \
	_##name##SegmentEnd = ADDR(.name) + SIZEOF(.name); \
	_##name##SegmentRomEnd = _##name##SegmentRomStart + SIZEOF(.name);

OUTPUT_ARCH(mips)

SECTIONS
{
   BEGIN_SEG(cabecera, 0, 0)
   {
      LONG(0x37304547);
      LONG(1);
      LONG(__paquete_tamanio);
      LONG(0);
      . = ALIGN(16);
   }
   END_SEG(cabecera)

   BEGIN_SEG(fontdl, ALIGN(_cabeceraSegmentRomEnd, 16), 0x01000000)
   {
      DIR_OBJ/fuentes/font_dl.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(fontdl)

   BEGIN_SEG(jfontchardata, ALIGN(_fontdlSegmentRomEnd, 16), 0x00000000)
   {
      DIR_OBJ/fuentes/font_chardataj.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(jfontchardata)

   BEGIN_SEG(efontchardata, ALIGN(_jfontchardataSegmentRomEnd, 16), 0x00000000)
   {
      DIR_OBJ/fuentes/font_chardatae.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(efontchardata)

   BEGIN_SEG(animation_entries, ALIGN(_efontchardataSegmentRomEnd, 16), 0x00000000)
   {
      DIR_OBJ/animaciones/animationtable_entries.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(animation_entries)

   BEGIN_SEG(animation_data, ALIGN(_animation_entriesSegmentRomEnd, 16), 0x00000000)
   {
      DIR_OBJ/animaciones/animationtable_data.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(animation_data)

   BEGIN_SEG(Globalimagetable, ALIGN(_animation_dataSegmentRomEnd, 16), 0x02000000)
   {
      DIR_OBJ/comunes/listas_globales.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(Globalimagetable)

   BEGIN_SEG(rarewarelogo, ALIGN(_GlobalimagetableSegmentRomEnd, 16), 0x02000000)
   {
      DIR_OBJ/logo_rare/logo_rare.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(rarewarelogo)

   BEGIN_SEG(romfiles2, ALIGN(_rarewarelogoSegmentRomEnd, 16), ALIGN(_rarewarelogoSegmentRomEnd, 16))
   {
      DIR_OBJ/comunes/datos_titulo.o (.data);
      . = ALIGN(16);
   }
   END_SEG(romfiles2)

   BEGIN_SEG(ramromfiles, ALIGN(_romfiles2SegmentRomEnd, 16), ALIGN(_romfiles2SegmentRomEnd, 16))
   {
      DIR_OBJ/demos/ramrom.o (.data);
      . = ALIGN(16);
   }
   END_SEG(ramromfiles)

   BEGIN_SEG(fontbankgothic, ALIGN(_ramromfilesSegmentRomEnd, 16), 0)
   {
      DIR_OBJ/fuentes/fontBankGothic.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(fontbankgothic)

   BEGIN_SEG(fontzurichbold, ALIGN(_fontbankgothicSegmentRomEnd, 16), 0)
   {
      DIR_OBJ/fuentes/fontZurichBold.o (.data .data.* .rodata .rodata.*);
      . = ALIGN(16);
   }
   END_SEG(fontzurichbold)

   BEGIN_SEG(musicfiles, ALIGN(_fontzurichboldSegmentRomEnd, 16), ALIGN(_fontzurichboldSegmentRomEnd, 16))
   {
      DIR_OBJ/sonido/sfx.ctl.o (.data);
      DIR_OBJ/sonido/sfx.tbl.o (.data);
      DIR_OBJ/sonido/instruments.ctl.o (.data);
      DIR_OBJ/sonido/instruments.tbl.o (.data);
      DIR_OBJ/sonido/music.o (.music);
      DIR_OBJ/sonido/music.o (.musiccompressed);
      . = ALIGN(16);
   }
   END_SEG(musicfiles)

   BEGIN_SEG(obseg, ALIGN(_musicfilesSegmentRomEnd, 16), ALIGN(_musicfilesSegmentRomEnd, 16))
   {
      DIR_OBJ/archivos/ob_seg.o (.data);
      . = ALIGN(16);
   }
   END_SEG(obseg)

   BEGIN_SEG(images, ALIGN(_obsegSegmentRomEnd, 16), ALIGN(_obsegSegmentRomEnd, 16))
   {
      DIR_OBJ/imagenes/imagenes.o (.data);
      . = ALIGN(16);
   }
   END_SEG(images)

   BEGIN_SEG(tablaremuestreo, ALIGN(_imagesSegmentRomEnd, 16), ALIGN(_imagesSegmentRomEnd, 16))
   {
      DIR_OBJ/sonido/tabla_remuestreo.o (.data);
      . = ALIGN(16);
   }
   END_SEG(tablaremuestreo)

   __paquete_tamanio = ALIGN(_tablaremuestreoSegmentRomEnd, 16);
   _romSegmentEnd = __paquete_tamanio;

   /DISCARD/ : {
      *(.musicdecompressed)
      *(.MIPS.abiflags)
      *(.gnu.attributes)
      *(.pdr)
      *(.mdebug*)
      *(.reginfo)
      *(.comment)
   }
}
