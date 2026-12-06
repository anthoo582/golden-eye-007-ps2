# GoldenEye 007 PS2 Port
#
#   make                 ELF final (build/ps2/SLUS_999.07) + paquete de datos (build/ps2/GE007.DAT)
#   make iso             imagen ISO para OPL o PCSX2 (compilaciones/)
#   make DEBUG=1         panel de rendimiento (L3 + R3) y registro por printf (build/ps2/debug)
#   make DEV=1           DEBUG + registro y guiones por host: (build/ps2/dev)
#   make DEV=1 PROTEGER_PILA=1  DEV que detecta escrituras de variables locales sobre la pila
#   make DEV=1 SANEAR=1  DEV con comprobacion de indices y tamanios de objetos (trap)
#   make datos           solo el paquete de datos GE007.DAT
#   make test            pruebas en el PC
#   make clean           borra el codigo compilado (conserva los datos convertidos)
#   make limpiar-todo    borra build/ps2 entero

ifeq ($(PS2SDK),)
  $(error PS2SDK no definido: ejecuta '. herramientas/entorno.sh')
endif
PS2DEV ?= /usr/local/ps2dev
GSKIT  ?= $(PS2DEV)/gsKit

BUILD   := build/ps2
PREFIJO := mips64r5900el-ps2-elf-
CC      := $(PREFIJO)gcc
AS      := $(PREFIJO)as
LD      := $(PREFIJO)ld
OBJCOPY := $(PREFIJO)objcopy
NM      := $(PREFIJO)nm
STRIP   := $(PREFIJO)strip
PYTHON  ?= python3

V ?= @
ifeq ($(V),1)
  V :=
endif

# --- Opciones -------------------------------------------------------------------

DEV ?= 0
DEBUG ?= $(DEV)
BUILD_ID ?= 2026-10-16
ID_JUEGO := SLUS_999.07

DEFINES := -D_EE -D_LANGUAGE_C -DTARGET_PS2=1 -DVERSION_US -DLANG_US -DREFRESH_NTSC -DLEFTOVERDEBUG \
           -DLEFTOVERSPECTRUM -DBUGFIX_R0 -D_FINALROM -DF3D_GBI $(EXTRA_DEFINES)
OBJDIR := $(BUILD)
ifeq ($(DEV),1)
  DEFINES += -DGE_DEV=1 -DGE_DEBUG=1 -DPS2_BUILD_ID=\"$(BUILD_ID)-dev\"
  OBJDIR  := $(BUILD)/dev
else ifeq ($(DEBUG),1)
  DEFINES += -DGE_DEBUG=1 -DPS2_BUILD_ID=\"$(BUILD_ID)-debug\"
  OBJDIR  := $(BUILD)/debug
else
  DEFINES += -DNDEBUG -DPS2_BUILD_ID=\"$(BUILD_ID)\"
endif

# PROTEGER_PILA=1: cada funcion comprueba al volver que sus variables locales no pisaron los
# registros guardados (depuracion/proteccion_pila.c dice cual fue). El codigo decompilado se
# ajusto al marco de pila de IDO y a veces escribe mas alla de un struct o array local.
PROTEGER_PILA ?= 0
ifeq ($(PROTEGER_PILA),1)
  DEFINES      += -DGE_PROTEGER_PILA=1
  OBJDIR       := $(OBJDIR)-pila
  OPCIONES_PILA := -fstack-protector-all
endif

# SANEAR=1: los indices de arrays de tamanio conocido y los accesos por puntero a objetos de
# tamanio conocido se comprueban en ejecucion; uno fuera de rango ejecuta un trap y la pantalla
# de fallo (y ultima_excepcion en la RAM) dice donde. No necesita bibliotecas de ejecucion.
SANEAR ?= 0
ifeq ($(SANEAR),1)
  DEFINES       += -DGE_SANEAR=1
  OBJDIR        := $(OBJDIR)-saneado
  OPCIONES_PILA += -fsanitize=bounds,object-size -fsanitize-trap=all
endif

INCLUDES := -Iincluir -Iincluir/libultra -Iincluir/libultra/libc -Iincluir/libultra/PR -I$(BUILD)/generado -I. \
            -I$(PS2SDK)/ee/include -I$(PS2SDK)/common/include -I$(GSKIT)/include

# El codigo original se escribio para IDO: conversiones implicitas, miembros anonimos por
# etiqueta ("inherits") y definiciones tentativas repetidas. Las constantes sin sufijo se
# tratan como float: el EE no tiene FPU de doble precision. En IDO char es sin signo (el texto
# compara *text < 0x80 para separar los caracteres de dos bytes) y GCC para MIPS lo hace con signo.
# IDO deja las variables de cada archivo en el orden del fuente y algunas tablas del juego siguen
# en la de al lado (crouched_rifle_firing_animation_group1 seguia en groupA); GCC las emite al
# reves si no se le pide lo contrario.
DIALECTO := -std=gnu89 -fpermissive -fms-extensions -fcommon -fno-strict-aliasing -fwrapv \
            -fsingle-precision-constant -funsigned-char -fno-toplevel-reorder
AVISOS   := -Wall -Wno-unused -Wno-unknown-pragmas -Wno-missing-braces -Wno-pointer-sign \
            -Wno-incompatible-pointer-types -Wno-int-conversion -Wno-implicit-function-declaration \
            -Wno-builtin-declaration-mismatch -Wno-main -Wno-parentheses -Wno-format \
            -Wno-maybe-uninitialized -Wno-array-bounds -Wno-stringop-overflow -Wno-address-of-packed-member \
            -Werror=return-type -Wno-implicit-int -Wno-old-style-declaration -Wno-dangling-else \
            -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-switch -Wno-char-subscripts \
            -Wno-misleading-indentation -Wno-address -Wno-unused-value -Wno-empty-body

ifeq ($(DEBUG),1)
  OPT ?= -O2 -g
else
  OPT ?= -O2
endif

CFLAGS    := $(OPT) $(OPCIONES_PILA) -G0 $(DIALECTO) $(AVISOS) $(DEFINES) $(INCLUDES)
DATAFLAGS := -O1 -G0 -std=gnu89 -fpermissive -fms-extensions -fno-common -fno-toplevel-reorder \
             -fno-zero-initialized-in-bss -fsingle-precision-constant -funsigned-char -w $(DEFINES) $(INCLUDES)

LDFLAGS := -T compilacion/ps2.ld -L$(PS2SDK)/ee/lib -L$(GSKIT)/lib -Wl,-zmax-page-size=128 \
           -Wl,--gc-sections -Wl,-Map,$(OBJDIR)/goldeneye.map -Wl,-R,$(BUILD)/paquete/paquete.elf
# memcpy, memset y memmove rapidos para todo el programa (codigo/sistema/memoria_rapida.c)
LDFLAGS += -Wl,--wrap=memcpy -Wl,--wrap=memset -Wl,--wrap=memmove
LIBS    := -lgskit_toolkit -lgskit -ldmakit -laudsrv -lpad -lmtap -lmc -lcdvd -lpatches -leedebug -ldebug -lkernel -lm -lc

# --- Codigo ----------------------------------------------------------------------

AREAS := sistema sistema/matematicas sistema/libultra sistema/libultra/gu memoria graficos audio \
         audio/libaudio entrada guardado jugador camara personajes armas objetos niveles colisiones \
         menus interfaz depuracion datos spectrum
CODIGO_SRC := $(filter-out %.inc.c,$(foreach a,$(AREAS),$(wildcard codigo/$(a)/*.c)))
CODIGO_ASM := $(foreach a,$(AREAS),$(wildcard codigo/$(a)/*.S))

CODIGO_OBJS := $(addprefix $(OBJDIR)/,$(CODIGO_SRC:.c=.o) $(CODIGO_ASM:.S=.o))

ELF       := $(OBJDIR)/goldeneye.elf
ELF_FINAL := $(OBJDIR)/$(ID_JUEGO)
PAQUETE   := $(BUILD)/GE007.DAT

FLAGS_STAMP := $(OBJDIR)/.cflags_$(shell echo '$(CFLAGS)' | md5sum | cut -c1-12)
# El sello se crea al leer el Makefile: con .SECONDARY sin prerrequisitos make no rehace un
# objetivo solo porque le falte un prerrequisito secundario, y un cambio de opciones no
# recompilaba nada. Recien creado es mas nuevo que todos los objetos.
$(shell mkdir -p $(OBJDIR) && test -f $(FLAGS_STAMP) || { rm -f $(OBJDIR)/.cflags_*; touch $(FLAGS_STAMP); })

.PHONY: all elf codigo datos iso clean limpiar-todo test
.SECONDARY:

all: elf datos

elf: $(ELF_FINAL)

codigo: $(CODIGO_OBJS)

$(FLAGS_STAMP):
	@mkdir -p $(dir $@)
	@rm -f $(OBJDIR)/.cflags_*
	@touch $@

$(OBJDIR)/%.o: %.c $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	@echo "  CC      $<"
	$(V)$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJDIR)/%.o: %.S $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	@echo "  AS      $<"
	$(V)$(CC) $(CFLAGS) -Wa,-I$(PS2SDK)/iop/irx -Wa,-I$(BUILD)/generado -MMD -MP -c $< -o $@

$(BUILD)/generado/icono_partida.ico: herramientas/crear_icono.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) $< $@

$(OBJDIR)/codigo/guardado/icono_partida.o: $(BUILD)/generado/icono_partida.ico

# Los comandos AI_PRINT("texto") de datos_ia.c pasan a bytes antes de compilar.
$(BUILD)/generado/datos_ia.c: codigo/personajes/datos_ia.c herramientas/convertir_ai_print.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_ai_print.py $< > $@

$(OBJDIR)/codigo/personajes/datos_ia.o: $(BUILD)/generado/datos_ia.c $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	@echo "  CC(ia)  codigo/personajes/datos_ia.c"
	$(V)$(CC) $(CFLAGS) -iquote codigo/personajes -MMD -MP -c $< -o $@

$(ELF): $(CODIGO_OBJS) $(BUILD)/paquete/paquete.elf compilacion/ps2.ld
	@echo "  LD      $(notdir $@)"
	$(V)$(CC) $(CFLAGS) -o $@ $(CODIGO_OBJS) $(LDFLAGS) $(LIBS)

$(ELF_FINAL): $(ELF)
	$(V)$(STRIP) -o $@ $<
	@echo "  ELF     $@ ($$(stat -c %s $@) bytes)"

# --- Datos: recursos/ -> GE007.DAT ---------------------------------------------------
#
#   1. Los binarios que el juego lee con cargas de mas de un byte pasan al orden del EE en
#      $(CONVERTIDO) (bancos y secuencias de audio, demos, imagen del titulo).
#   2. Los archivos del segmento obseg (modelos, escenarios, colisiones, configuraciones de
#      nivel, informes y textos) se compilan para el EE, se enlazan en su direccion de la N64,
#      se pasan a binario y se comprimen en el formato 1172 de Rare; quedan en
#      $(ARCHIVOS)/build/u/assets/..., la ruta que esperan ob_seg.s y music.s.
#   3. compilacion/paquete.ld junta todos los segmentos en paquete.elf (que el ELF del juego usa
#      para resolver los simbolos) y objcopy saca GE007.DAT.
#
# Los datos se compilan con -mabi=32: con 64 bits por palabra GCC alinea los arreglos y las
# estructuras a 8 bytes, y los desplazamientos dentro de cada archivo tienen que ser los de la N64.

CONVERTIDO := $(BUILD)/convertido
ARCHIVOS   := $(BUILD)/archivos
PAQ        := $(BUILD)/paquete
OBJ_PAQ    := $(PAQ)/obj
GEN_PAQ    := $(PAQ)/fuentes
OBSEG      := $(ARCHIVOS)/build/u/assets/obseg
TRABAJO    := $(BUILD)/obseg

DATOS_CFLAGS  := -mabi=32 $(DATAFLAGS)
DATOS_ASFLAGS := -mabi=32 -march=r5900 -mno-shared -mhard-float -msingle-float -call_nonpic -G0 --defsym VERSION_US=1 \
                 -I$(ARCHIVOS) -I$(CONVERTIDO) -I.
DATOS_LD      := $(LD) -m elf32lr5900
COMPRIMIR     := $(PYTHON) herramientas/comprimir_1172.py

TAMANIO_MAXIMO_PAQUETE := 15204352

datos: $(PAQUETE)

# Nombres que usan ob_seg.s y music.s (sin las entradas de otras versiones).
LISTA_OBSEG = $(shell awk '/^\.ifdef VERSION_(EU|JP|DEBUG)/{s=1;next} /^\.endif/{s=0;next} \
                !s && $$1 ~ /^obseg_file/ {gsub(",","");if($$2=="$(1)")print $$3}' recursos/archivos/ob_seg.s)
LISTA_BG     := $(shell awk '$$1=="bg_file_seg"{gsub(",","");print $$3}' recursos/archivos/ob_seg.s)
LISTA_MUSICA := $(shell awk '$$1=="music_file"{print $$2}' recursos/sonido/music.s)

NOMBRES_TEXTO     := $(call LISTA_OBSEG,text)
NOMBRES_INFORME   := $(call LISTA_OBSEG,brief)
NOMBRES_COLISION  := $(call LISTA_OBSEG,stan)
NOMBRES_NIVEL     := $(call LISTA_OBSEG,setup)
NOMBRES_OBJETO    := $(call LISTA_OBSEG,prop)
NOMBRES_ARMA      := $(call LISTA_OBSEG,gun)
NOMBRES_PERSONAJE := $(call LISTA_OBSEG,chr)

# --- Audio, demos e imagen del titulo -----------------------------------------------

BANCOS := sfx instruments
AUDIO_CONVERTIDO := $(foreach b,$(BANCOS),$(CONVERTIDO)/assets/music/$(b).ctl $(CONVERTIDO)/assets/music/$(b).tbl)

$(CONVERTIDO)/assets/music/%.ctl $(CONVERTIDO)/assets/music/%.tbl &: \
		recursos/sonido/%.ctl recursos/sonido/%.tbl herramientas/convertir_audio.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_audio.py banco $(word 1,$^) $(word 2,$^) \
	    $(CONVERTIDO)/assets/music/$*.ctl $(CONVERTIDO)/assets/music/$*.tbl

$(CONVERTIDO)/assets/music/%.bin: recursos/sonido/musica/%.bin herramientas/convertir_audio.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_audio.py secuencia $< $@

$(ARCHIVOS)/build/u/assets/music/%.rz: $(CONVERTIDO)/assets/music/%.bin herramientas/comprimir_1172.py
	@mkdir -p $(dir $@)
	$(V)$(COMPRIMIR) $< $@

MUSICA_RZ  := $(foreach m,$(LISTA_MUSICA),$(ARCHIVOS)/build/u/assets/music/$(m).rz)
MUSICA_BIN := $(foreach m,$(LISTA_MUSICA),$(CONVERTIDO)/assets/music/$(m).bin)

DEMOS := $(shell awk '/^\.ifdef VERSION_EU/{s=1;next} /^\.else/{s=0;next} /^\.endif/{s=0;next} \
           !s && $$1==".incbin"{gsub("\"","",$$2);print $$2}' recursos/demos/ramrom.s)
DEMOS_CONVERTIDAS := $(addprefix $(CONVERTIDO)/,$(DEMOS))

$(CONVERTIDO)/assets/ramrom/%.bin: recursos/demos/%.bin herramientas/convertir_binarios.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_binarios.py demo $< $@

IMAGEN_TITULO := $(CONVERTIDO)/assets/ge007.u.2A4D50.usedby7F008DE4.bin

$(IMAGEN_TITULO): recursos/comunes/imagen_titulo.bin herramientas/convertir_binarios.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_binarios.py rle $< $@

# --- Fuentes C de datos adaptadas al orden del EE ---------------------------------------

CONVERTIR_DATOS := $(PYTHON) herramientas/convertir_datos_be.py

$(GEN_PAQ)/animaciones/animationtable_entries.c $(GEN_PAQ)/animaciones/animationtable_data.c &: \
		recursos/animaciones/animationtable_entries.c recursos/animaciones/animationtable_data.c \
		recursos/animaciones/animationtable_entries.h recursos/animaciones/animationtable_data.h \
		herramientas/convertir_datos_be.py
	@mkdir -p $(GEN_PAQ)/animaciones
	$(V)$(CONVERTIR_DATOS) animaciones $(wordlist 1,4,$^) $(GEN_PAQ)/animaciones/animationtable_entries.c \
	    $(GEN_PAQ)/animaciones/animationtable_data.c

$(GEN_PAQ)/fuentes/fontBankGothic.c $(GEN_PAQ)/fuentes/fontZurichBold.c: $(GEN_PAQ)/fuentes/%.c: \
		recursos/fuentes/%.c herramientas/convertir_datos_be.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_DATOS) palabras $< $@ '.*_fontbytes'

$(GEN_PAQ)/fuentes/font_chardatae.c: recursos/fuentes/font_chardatae.c herramientas/convertir_datos_be.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_DATOS) palabras $< $@ 'echardata_\d+'

$(GEN_PAQ)/fuentes/font_chardataj.c: recursos/fuentes/font_chardataj.c herramientas/convertir_datos_be.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_DATOS) palabras $< $@ 'jchardata_\d+'

$(GEN_PAQ)/logo_rare/logo_rare.c: recursos/logo_rare/logo_rare.c herramientas/convertir_datos_be.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_DATOS) palabras $< $@ 'img\w+' 'D_02004FE8' 'D_02005FF0'

# --- Objetos de los segmentos del paquete ------------------------------------------------

$(OBJ_PAQ)/%.o: $(GEN_PAQ)/%.c
	@mkdir -p $(dir $@)
	@echo "  CC(dat) $*"
	$(V)$(CC) $(DATOS_CFLAGS) -iquote recursos/$(dir $*) -c $< -o $@

$(OBJ_PAQ)/fuentes/font_dl.o: recursos/fuentes/font_dl.c
	@mkdir -p $(dir $@)
	@echo "  CC(dat) $<"
	$(V)$(CC) $(DATOS_CFLAGS) -c $< -o $@

$(OBJ_PAQ)/comunes/listas_globales.o: recursos/comunes/listas_globales.c
	@mkdir -p $(dir $@)
	@echo "  CC(dat) $<"
	$(V)$(CC) $(DATOS_CFLAGS) -c $< -o $@

$(OBJ_PAQ)/%.o: recursos/%.s
	@mkdir -p $(dir $@)
	@echo "  AS(dat) $<"
	$(V)$(AS) $(DATOS_ASFLAGS) -o $@ $<

$(OBJ_PAQ)/sonido/sfx.ctl.o $(OBJ_PAQ)/sonido/sfx.tbl.o $(OBJ_PAQ)/sonido/instruments.ctl.o \
	$(OBJ_PAQ)/sonido/instruments.tbl.o: $(AUDIO_CONVERTIDO)
$(OBJ_PAQ)/sonido/music.o: $(MUSICA_RZ) $(MUSICA_BIN)
$(OBJ_PAQ)/sonido/tabla_remuestreo.o: recursos/sonido/tabla_remuestreo.bin
$(OBJ_PAQ)/demos/ramrom.o: $(DEMOS_CONVERTIDAS)
$(OBJ_PAQ)/comunes/datos_titulo.o: $(IMAGEN_TITULO)
$(OBJ_PAQ)/imagenes/imagenes.o: recursos/imagenes/imagenes.bin

# --- Archivos del segmento obseg ------------------------------------------------------
# Cada tipo termina en $(OBSEG)/<tipo>/<nombre>.rz (comprimido 1172) o, los escenarios, en
# $(OBSEG)/bg/<nombre>.seg, que es lo que incluye recursos/archivos/ob_seg.s.

GUION_0         := $(TRABAJO)/guion_0x00000000.ld
GUION_ESCENARIO := $(TRABAJO)/guion_0x0F000000.ld

$(TRABAJO)/guion_%.ld: compilacion/archivo_datos.ld
	@mkdir -p $(dir $@)
	$(V)$(CC) -E -P -undef -x c -DBASE=$* $< -o $@

# Objeto -> ELF enlazado en su direccion -> binario. $(1) = guion, $(2) = opciones de ld.
define ENLAZAR_ARCHIVO
	@mkdir -p $(dir $@)
	$(V)$(DATOS_LD) $(2) -T $(1) -o $@.elf $<
	$(V)$(OBJCOPY) -O binary $@.elf $@
endef

$(OBSEG)/%.rz: $(TRABAJO)/%.bin herramientas/comprimir_1172.py
	@mkdir -p $(dir $@)
	$(V)$(COMPRIMIR) $< $@

# Textos: los .c guardan las cadenas con los bytes del juego (los japoneses no son UTF-8); los
# textos japoneses de la version americana solo existen como binario.
TEXTO_C   := $(foreach n,$(NOMBRES_TEXTO),$(if $(wildcard recursos/textos/$(n).c),$(n)))
TEXTO_BIN := $(filter-out $(TEXTO_C),$(NOMBRES_TEXTO))

$(TRABAJO)/text/%.o: recursos/textos/%.c
	@mkdir -p $(dir $@)
	@echo "  CC(txt) $<"
	$(V)$(CC) $(DATOS_CFLAGS) -finput-charset=iso-8859-1 -fexec-charset=iso-8859-1 -c $< -o $@

$(addprefix $(TRABAJO)/text/,$(addsuffix .bin,$(TEXTO_C))): $(TRABAJO)/text/%.bin: $(TRABAJO)/text/%.o $(GUION_0)
	$(call ENLAZAR_ARCHIVO,$(GUION_0))

$(addprefix $(TRABAJO)/text/,$(addsuffix .bin,$(TEXTO_BIN))): $(TRABAJO)/text/%.bin: \
		recursos/textos/%.bin herramientas/convertir_binarios.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_binarios.py texto $< $@

# Informes de mision.
$(TRABAJO)/brief/%.o: recursos/informes/%.c
	@mkdir -p $(dir $@)
	@echo "  CC(dat) $<"
	$(V)$(CC) $(DATOS_CFLAGS) -iquote recursos/informes -c $< -o $@

$(TRABAJO)/brief/%.bin: $(TRABAJO)/brief/%.o $(GUION_0)
	$(call ENLAZAR_ARCHIVO,$(GUION_0))

# Colisiones. Citadel se guarda en la ROM con el formato de depuracion (identificadores de texto
# y puntos en coma flotante), que el juego no lee; se usa su version convertida al formato normal.
fuente_colision = recursos/colisiones/$(if $(filter Tbg_cat_all_p_stanZ,$(1)),$(1)_conv,$(1)).c

.SECONDEXPANSION:
$(TRABAJO)/stan/%.c: $$(call fuente_colision,$$*) herramientas/convertir_colisiones.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_colisiones.py $< $@

$(TRABAJO)/stan/%.o: $(TRABAJO)/stan/%.c
	@echo "  CC(dat) stan/$*"
	$(V)$(CC) $(DATOS_CFLAGS) -iquote recursos/colisiones -c $< -o $@

$(TRABAJO)/stan/%.bin: $(TRABAJO)/stan/%.o $(GUION_0)
	$(call ENLAZAR_ARCHIVO,$(GUION_0))

# Configuracion de los niveles. Las listas de IA llevan PRINT("texto") que pasa a bytes y las
# declaraciones adelantadas pasan a extern para que la cabecera stagesetup quede en el offset 0;
# las definiciones de props se reordenan al cargar el archivo (codigo/objetos/orden_definiciones.c).
$(TRABAJO)/setup/%.c: recursos/configuracion_niveles/u/%.c herramientas/convertir_ai_print.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_ai_print.py --declaraciones-externas $< > $@

$(TRABAJO)/setup/%.c: recursos/configuracion_niveles/%.c herramientas/convertir_ai_print.py
	@mkdir -p $(dir $@)
	$(V)$(PYTHON) herramientas/convertir_ai_print.py --declaraciones-externas $< > $@

$(TRABAJO)/setup/%.o: $(TRABAJO)/setup/%.c
	@echo "  CC(dat) setup/$*"
	$(V)$(CC) $(DATOS_CFLAGS) -iquote recursos/configuracion_niveles -c $< -o $@

$(TRABAJO)/setup/%.bin: $(TRABAJO)/setup/%.o $(GUION_0)
	$(call ENLAZAR_ARCHIVO,$(GUION_0))

# Escenarios. Las fuentes C se compilan big-endian (-EB) para obtener el archivo de la N64 tal
# cual; bg_jun y bg_pete solo existen como binario. convertir_escenario.py pasa los dos al formato
# del EE. Los niveles sin escenario tienen un archivo vacio.
ESCENARIOS_C     := $(foreach n,$(LISTA_BG),$(if $(wildcard recursos/escenarios/$(n).c),$(n)))
ESCENARIOS_BIN   := $(foreach n,$(LISTA_BG),$(if $(wildcard recursos/escenarios/$(n).bin),$(n)))
ESCENARIOS_VACIO := $(filter-out $(ESCENARIOS_C) $(ESCENARIOS_BIN),$(LISTA_BG))

$(TRABAJO)/bg/%.o: recursos/escenarios/%.c
	@mkdir -p $(dir $@)
	@echo "  CC(n64) $<"
	$(V)$(CC) -EB $(DATOS_CFLAGS) -iquote recursos/escenarios -c $< -o $@

$(addprefix $(TRABAJO)/bg/,$(addsuffix .bin,$(ESCENARIOS_C))): $(TRABAJO)/bg/%.bin: $(TRABAJO)/bg/%.o $(GUION_ESCENARIO)
	$(call ENLAZAR_ARCHIVO,$(GUION_ESCENARIO),-EB)

$(addprefix $(TRABAJO)/bg/,$(addsuffix .bin,$(ESCENARIOS_BIN))): $(TRABAJO)/bg/%.bin: recursos/escenarios/%.bin
	@mkdir -p $(dir $@)
	$(V)cp $< $@

$(addprefix $(TRABAJO)/bg/,$(addsuffix .bin,$(ESCENARIOS_VACIO))):
	@mkdir -p $(dir $@)
	$(V): > $@

$(OBSEG)/bg/%.seg: $(TRABAJO)/bg/%.bin herramientas/convertir_escenario.py
	@mkdir -p $(dir $@)
	@echo "  BG      $*"
	$(V)$(PYTHON) herramientas/convertir_escenario.py $< $@

# Modelos: los binarios (ya descomprimidos) se pasan al orden del EE campo por campo.
CONVERTIR_MODELO := $(PYTHON) herramientas/convertir_modelo.py

$(TRABAJO)/prop/P%Z.bin: recursos/modelos/objetos/%/modelo.bin recursos/modelos/objetos/%/ModelFileHeader.inc.c \
		herramientas/convertir_modelo.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_MODELO) $< recursos/modelos/objetos/$*/ModelFileHeader.inc.c $@

$(TRABAJO)/gun/G%Z.bin: recursos/modelos/armas/%/modelo.bin recursos/modelos/armas/%/ModelFileHeader.inc.c \
		herramientas/convertir_modelo.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_MODELO) $< recursos/modelos/armas/$*/ModelFileHeader.inc.c $@

$(TRABAJO)/chr/C%Z.bin: recursos/modelos/personajes/%/modelo.bin recursos/modelos/personajes/%/modelFileHeader.inc.c \
		herramientas/convertir_modelo.py
	@mkdir -p $(dir $@)
	$(V)$(CONVERTIR_MODELO) $< recursos/modelos/personajes/$*/modelFileHeader.inc.c $@

ARCHIVOS_OBSEG := \
	$(foreach n,$(NOMBRES_PERSONAJE),$(OBSEG)/chr/$(n).rz) \
	$(foreach n,$(NOMBRES_ARMA),$(OBSEG)/gun/$(n).rz) \
	$(foreach n,$(NOMBRES_OBJETO),$(OBSEG)/prop/$(n).rz) \
	$(foreach n,$(NOMBRES_COLISION),$(OBSEG)/stan/$(n).rz) \
	$(foreach n,$(NOMBRES_INFORME),$(OBSEG)/brief/$(n).rz) \
	$(foreach n,$(NOMBRES_NIVEL),$(OBSEG)/setup/$(n).rz) \
	$(foreach n,$(NOMBRES_TEXTO),$(OBSEG)/text/$(n).rz) \
	$(foreach n,$(LISTA_BG),$(OBSEG)/bg/$(n).seg)

$(OBJ_PAQ)/archivos/ob_seg.o: $(ARCHIVOS_OBSEG)

# --- Paquete -----------------------------------------------------------------------------

OBJETOS_PAQUETE := \
	$(OBJ_PAQ)/fuentes/font_dl.o $(OBJ_PAQ)/fuentes/font_chardataj.o $(OBJ_PAQ)/fuentes/font_chardatae.o \
	$(OBJ_PAQ)/animaciones/animationtable_entries.o $(OBJ_PAQ)/animaciones/animationtable_data.o \
	$(OBJ_PAQ)/comunes/listas_globales.o $(OBJ_PAQ)/logo_rare/logo_rare.o $(OBJ_PAQ)/comunes/datos_titulo.o \
	$(OBJ_PAQ)/demos/ramrom.o $(OBJ_PAQ)/fuentes/fontBankGothic.o $(OBJ_PAQ)/fuentes/fontZurichBold.o \
	$(OBJ_PAQ)/sonido/sfx.ctl.o $(OBJ_PAQ)/sonido/sfx.tbl.o $(OBJ_PAQ)/sonido/instruments.ctl.o \
	$(OBJ_PAQ)/sonido/instruments.tbl.o $(OBJ_PAQ)/sonido/music.o $(OBJ_PAQ)/archivos/ob_seg.o \
	$(OBJ_PAQ)/imagenes/imagenes.o $(OBJ_PAQ)/sonido/tabla_remuestreo.o

$(PAQ)/paquete.ld: compilacion/paquete.ld
	@mkdir -p $(dir $@)
	$(V)$(CC) -E -P -undef -x c -DDIR_OBJ=$(OBJ_PAQ) $< -o $@

$(PAQ)/paquete.elf: $(PAQ)/paquete.ld $(OBJETOS_PAQUETE)
	@echo "  LD      paquete.elf"
	$(V)$(DATOS_LD) -T $(PAQ)/paquete.ld -Map $(PAQ)/paquete.map -o $@

$(PAQUETE): $(PAQ)/paquete.elf
	$(V)$(OBJCOPY) -O binary $< $@
	@tamanio=$$(stat -c %s $@); if [ $$tamanio -gt $(TAMANIO_MAXIMO_PAQUETE) ]; then \
	    echo "GE007.DAT ocupa $$tamanio bytes y la memoria reservada es de $(TAMANIO_MAXIMO_PAQUETE)"; \
	    rm -f $@; exit 1; fi
	@echo "  DAT     $@ ($$(stat -c %s $@) bytes)"

# --- ISO -----------------------------------------------------------------------------------
# Nombre que OPL reconoce en la carpeta CD: ID del juego + titulo. compilaciones/disco/ guarda el
# contenido del disco (para uLaunchELF o un USB sin OPL) y una copia de la ISO lista para OPL.

NOMBRE_ISO := $(ID_JUEGO).GoldenEye007$(if $(filter 1,$(DEBUG)),_DEBUG).iso
ISO        := compilaciones/$(NOMBRE_ISO)
CONTENIDO  := compilaciones/disco/contenido$(if $(filter 1,$(DEBUG)),_debug)
CARPETA_OPL := compilaciones/disco/OPL/CD

iso: $(ISO)

$(ISO): $(ELF_FINAL) $(PAQUETE) herramientas/crear_iso.py
	@mkdir -p $(dir $@) $(CONTENIDO) $(CARPETA_OPL)
	$(V)$(PYTHON) herramientas/crear_iso.py $(ELF_FINAL) $(PAQUETE) $@ $(ID_JUEGO)
	$(V)cp $(ELF_FINAL) $(CONTENIDO)/$(ID_JUEGO)
	$(V)cp $(PAQUETE) $(CONTENIDO)/GE007.DAT
	$(V)printf 'BOOT2 = cdrom0:\\%s;1\r\nVER = 1.00\r\nVMODE = NTSC\r\n' $(ID_JUEGO) > $(CONTENIDO)/SYSTEM.CNF
	$(V)cp $@ $(CARPETA_OPL)/$(NOMBRE_ISO)
	@echo "  OPL     $(CARPETA_OPL)/$(NOMBRE_ISO) (copiar la carpeta CD/ al USB, HDD o recurso SMB)"

# --- Pruebas en el PC ------------------------------------------------------------------------
# x86 de 32 bits: punteros de 32 bits y little-endian, como el EE. prueba_audio necesita mmap.

PRUEBAS_DIR    := $(BUILD)/pruebas
CC_PRUEBAS     ?= gcc
CFLAGS_PRUEBAS := -m32 -O1 -g -std=gnu99 -fno-strict-aliasing -funsigned-char -Wall -Wno-unused -Wno-missing-braces \
                  -Wno-unknown-pragmas -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -D_LANGUAGE_C -DF3D_GBI \
                  -D_GNU_SOURCE -DTARGET_PS2=1 -DVERSION_US -Iherramientas/pruebas/incluir -Iincluir -Iincluir/libultra \
                  -Iincluir/libultra/PR -I$(PS2SDK)/common/include
PRUEBAS        ?= $(PRUEBAS_DIR)/prueba_texturas $(PRUEBAS_DIR)/prueba_audio $(PRUEBAS_DIR)/prueba_combinador

test: $(PRUEBAS)
	@for p in $(PRUEBAS); do $$p || exit 1; done
	$(V)$(PYTHON) herramientas/pruebas/prueba_datos.py

$(PRUEBAS_DIR)/prueba_texturas: herramientas/pruebas/prueba_texturas.c codigo/graficos/memoria_texturas.c
	@mkdir -p $(dir $@)
	$(V)$(CC_PRUEBAS) $(CFLAGS_PRUEBAS) -o $@ $^

$(PRUEBAS_DIR)/prueba_audio: herramientas/pruebas/prueba_audio.c codigo/audio/microcodigo_audio.c
	@mkdir -p $(dir $@)
	$(V)$(CC_PRUEBAS) $(CFLAGS_PRUEBAS) -o $@ herramientas/pruebas/prueba_audio.c

$(PRUEBAS_DIR)/prueba_combinador: herramientas/pruebas/prueba_combinador.c codigo/graficos/combinador_color.c
	@mkdir -p $(dir $@)
	$(V)$(CC_PRUEBAS) $(CFLAGS_PRUEBAS) -o $@ $^

# --- Limpieza ----------------------------------------------------------------------------------

clean:
	rm -rf $(BUILD)/dev $(BUILD)/debug $(BUILD)/codigo $(BUILD)/generado $(BUILD)/pruebas $(ELF) $(ELF_FINAL)

# Borra tambien los datos convertidos y el paquete.
limpiar-todo: clean
	rm -rf $(BUILD)

-include $(CODIGO_OBJS:.o=.d)
