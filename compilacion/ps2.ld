/* GoldenEye 007 para PS2: mapa de memoria del EE (32 MB).
 *
 *   0x00100000  codigo, datos y BSS del ELF
 *   _bssSegmentEnd .. _finMemoriaJuego   memoria de los bancos del juego (mempool)
 *   _end .. 0x01000000                    monticulo de newlib (gsKit, libpad, ...)
 *   0x01000000 .. 0x01E80000              GE007.DAT (la ROM del juego, la lee osPiStartDma)
 *   0x01E80000 .. 0x01F00000              pila del hilo principal
 *
 * Todo lo que el juego pasa al RSP queda por debajo de 16 MB: el microcodigo toma los bits 24 a
 * 27 de una direccion como numero de segmento. */

ENTRY(__start);

PHDRS {
  text PT_LOAD;
}

TAMANIO_MEMORIA_JUEGO = 0x00600000;
LIMITE_DATOS_JUEGO    = 0x01000000;

SECTIONS {
	.text 0x00100000: {
		_ftext = . ;
		_codeSegmentStart = . ;
		*(.text)
		*(.text.*)
		*(.gnu.linkonce.t*)
		KEEP(*(.init))
		KEEP(*(.fini))
		QUAD(0)
	} :text

	_codeSegmentEnd = . ;
	PROVIDE(_etext = .);
	PROVIDE(etext = .);

	.ctors ALIGN(16): {
		KEEP(*crtbegin*.o(.ctors))
		KEEP(*(EXCLUDE_FILE(*crtend*.o) .ctors))
		KEEP(*(SORT(.ctors.*)))
		KEEP(*(.ctors))
	}
	.dtors ALIGN(16): {
		KEEP(*crtbegin*.o(.dtors))
		KEEP(*(EXCLUDE_FILE(*crtend*.o) .dtors))
		KEEP(*(SORT(.dtors.*)))
		KEEP(*(.dtors))
	}

	.reginfo : { *(.reginfo) }

	.data ALIGN(128): {
		_fdata = . ;
		_dataSegmentStart = . ;
		*(.data)
		*(.data.*)
		*(.gnu.linkonce.d*)
		SORT(CONSTRUCTORS)
	}

	.rodata ALIGN(128): {
		*(.rodata)
		*(.rodata.*)
		*(.gnu.linkonce.r*)
	}

	.rdata ALIGN(128): { *(.rdata) }
	.gcc_except_table ALIGN(128): { *(.gcc_except_table) }

	_gp = ALIGN(128) + 0x7ff0;
	.lit4 ALIGN(128): { *(.lit4) }
	.lit8 ALIGN(128): { *(.lit8) }

	.sdata ALIGN(128): {
		*(.sdata)
		*(.sdata.*)
		*(.gnu.linkonce.s*)
	}

	_edata = .;
	_dataSegmentEnd = .;
	PROVIDE(edata = .);

	.sbss ALIGN(128) : {
		_fbss = . ;
		_bssSegmentStart = . ;
		*(.sbss)
		*(.sbss.*)
		*(.gnu.linkonce.sb*)
		*(.scommon)
	}

	.bss ALIGN(128) : {
		*(.bss)
		*(.bss.*)
		*(.gnu.linkonce.b*)
		*(COMMON)
	}
	_end_bss = .;

	_bssSegmentEnd = ALIGN(0x2000);
	_finMemoriaJuego = _bssSegmentEnd + TAMANIO_MEMORIA_JUEGO;

	_end = _finMemoriaJuego;
	PROVIDE(end = _end);

	ASSERT(_end < LIMITE_DATOS_JUEGO - 0x100000, "los datos del juego tienen que quedar por debajo de 16 MB")

	.spad 0x70000000: {
		*(.spad)
	}

	__paquete_inicio = 0x01000000;
	__paquete_fin_maximo = 0x01E80000;

	PROVIDE(_heap_size = LIMITE_DATOS_JUEGO - _end);
	PROVIDE(_stack = 0x01E80000);
	PROVIDE(_stack_size = 0x00080000);

	/DISCARD/ : {
		*(.MIPS.abiflags)
		*(.gnu.attributes)
		*(.pdr)
		*(.mdebug*)
	}
}
