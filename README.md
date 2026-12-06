# GoldenEye 007 para PlayStation 2

Port nativo del decomp de GoldenEye 007 (N64) al Emotion Engine. Funciona en una PS2 real
(OPL por USB, HDD o SMB, o un disco grabado) y en PCSX2.

El repositorio no contiene datos del juego: se sacan de la ROM NTSC-U v1.0 del usuario
(`baserom.u.z64`, SHA1 `abe01e4aeb033b6c0836819f549c791b26cfde83`; tambien se aceptan .v64 y .n64).

## Requisitos

- PS2SDK, gsKit y ps2sdk-ports en `/usr/local/ps2dev` (o `PS2DEV` apuntando a ellos).
- Python 3 y GNU make 4.3 o posterior.
- gcc del PC con soporte de 32 bits (`gcc -m32`) para `make test`.

## Compilacion

```
. herramientas/entorno.sh
cp /ruta/a/GoldenEye.z64 baserom.u.z64
make -j$(nproc) datos      # extrae la ROM y arma build/ps2/GE007.DAT
make -j$(nproc)            # build/ps2/SLUS_999.07
make iso                   # compilaciones/SLUS_999.07.GoldenEye007.iso
```

Variantes: `make DEBUG=1` (panel de rendimiento con L3 + R3: FPS, tiempos de CPU y GS, RAM,
VRAM, DMA, entidades, particulas y texturas) y `make DEV=1` (DEBUG mas registro por `host:`).

## Uso

- OPL: copiar la ISO a la carpeta `CD` del USB, disco duro o recurso SMB (la imagen ocupa
  menos de 700 MB). Lanzado desde OPL, el juego no reinicia el IOP: OPL ya lo deja con su
  CDVDMAN y el controlador del dispositivo, y asi no tiene que volver a montarlo.
- Desde USB sin ISO: `SLUS_999.07` y `GE007.DAT` en la misma carpeta, lanzados con uLaunchELF.
- PCSX2: abrir la ISO (o el ELF con `GE007.DAT` al lado).
- Play!: abrir la ISO. Play! emula la BIOS sin la ROM de Sony (no tiene `rom0:ROMVER`); el juego
  lo detecta y usa los modulos de la BIOS que Play! emula (`XSIO2MAN`, `XPADMAN`, `XMCMAN`,
  `XMCSERV`) en vez de los de ps2sdk: con `padman.irx` Play! no ve el mando y `mtapman.irx` lo
  cierra. Por eso en Play! no hay multitap (dos jugadores, uno por puerto). Con el renderizador
  Vulkan de Play! la ventana se puede capturar; con OpenGL las capturas salen en blanco.

### Controles

| DualShock 2 | N64 |
|---|---|
| Stick izquierdo | stick |
| Stick derecho | botones C |
| Cruz / Triangulo | A |
| Cuadrado / Circulo | B |
| R1 / R2 | Z (disparar) |
| L2 | R (apuntar) |
| L1 / Select | L |
| Start | Start |
| Cruceta | cruceta |

En `make DEBUG=1`, L3 + R3 muestra el panel de rendimiento.

### Arranque directo

El ELF acepta la linea de comandos de desarrollo del juego original como argumentos:
`-level_33` arranca la presa, `-hard2` elige la dificultad 00 Agent y `-ma400` reserva 400 KB
para la memoria dinamica (mema). El numero de nivel lleva siempre dos cifras (`-level_09` para
Bunker 1): como en el original, `-level_9` arma un numero que no existe. En `make DEV=1`, si el
ELF se lanza sin argumentos se leen de `host:argumentos.txt` (o de `ARGS.TXT` en el disco, para
Play!, que no tiene `host:` al arrancar desde la ISO), y `-vs2` (a `-vs4`) juega el nivel de
`-level_` en multijugador con ese numero de jugadores: asi se arrancan Complex (`-level_31`),
Temple (`-level_38`), Basement (`-level_45`), Stack (`-level_46`), Library (`-level_48`) y Caves
(`-level_50`), los escenarios que no tienen mision. `-level_40` (Citadel) no carga: es un
escenario que se quito del juego y la ROM no trae su archivo de setup.

En `make DEV=1` el mando 1 tambien puede seguir un guion de `host:mando.txt` (o `MANDO.TXT` en el
disco): tramos `retrazos botones x y`, contados desde el arranque, con botones `-` o letras unidas
con `+` (`A B Z L R S`, `CU CD CL CR`, `DU DD DL DR`) y el stick de -80 a 80. Sirve para jugar
pruebas en el emulador sin teclado ni foco en la ventana, por ejemplo:

```
2100 - 0 0
20 A 0 0
180 - 0 70
20 Z 0 0
```

espera 35 s, pulsa A (salta la intro), camina 3 s hacia adelante y dispara. Las ISO de prueba
con esos archivos se arman con `herramientas/crear_iso.py ELF GE007.DAT salida.iso SLUS_999.07
ARGS.TXT MANDO.TXT`.

Hasta cuatro jugadores con multitap en el puerto 1 (en la consola y en PCSX2). Las partidas se
guardan en la Memory Card del puerto 1 (`BASLUS-99907GE007`).

## Pruebas sin la ROM

- `make test`: pruebas en el PC del cargador de texturas, el microcodigo de audio, el combinador
  de color y los conversores de datos.
- `make prueba-sintetica`: extrae una ROM sintetica (bancos de sonido, secuencias, escenarios,
  modelos, texturas e imagenes con el formato real y contenido minimo), arma con ella un
  GE007.DAT completo y compila el ELF de DEBUG en `build/ps2/sintetica`. Sirve para comprobar
  todo el camino de los datos y arrancar los niveles en un emulador sin distribuir la ROM.

## Pruebas en emulador

`herramientas/emulador/` usa el AutoTest de Play! con un parche propio (`play_autotest.patch`):
GS por OpenGL sin ventana con capturas de pantalla, arranque desde la ISO, volcado de la RAM al
terminar o al fallar y vigilancia de escrituras con un punto de parada por hardware.

```
herramientas/emulador/preparar_play.sh                      # build/play/obj/.../autotest
herramientas/emulador/probar_niveles.sh build/ps2/sintetica/dev/goldeneye.elf \
    build/ps2/sintetica/GE007.DAT build/niveles.txt 9 20 22 23 33
herramientas/emulador/probar_iso.sh compilaciones/SLUS_999.07.GoldenEye007_DEBUG.iso 60 build/capturas
herramientas/emulador/hilos_en_ram.py goldeneye.elf build/niveles.txt.d/22.ram
```

`AUTOTEST_HWWATCH=0xDIRECCION` en el entorno del autotest avisa de cada escritura del EE en esa
direccion con el PC, RA y argumentos del codigo que la hace. `AUTOTEST_ALINEACION=1` avisa una
vez por instruccion de cada lectura o escritura desalineada del EE: en la consola son una
excepcion de direccion y Play! las alinea en silencio. Con `AUTOTEST_SEGUNDOS` el autotest
muestrea el PC del EE cada milisegundo y al terminar lista los `AUTOTEST_TOP` mas frecuentes (24
por defecto); el muestreo pesa el coste del emulador, no los ciclos del EE.

El ELF de DEBUG y DEV escribe cada 300 cuadros un informe de rendimiento medido con el contador de
ciclos del EE: logica, graficos (con vertices, triangulos, lotes enviados al GS, rectangulos,
matrices, cargas de TMEM y claves de textura por separado), audio, espera del GS y contadores del
interprete GBI y del GS. En Play! el contador avanza una vez por instruccion ejecutada, asi que
los tiempos son un minimo de lo que tardaria la consola. En DEV, un cuadro de mas de 200 ms fuera de la carga
inicial deja una linea `tiron:` y el PC en el que el VBLANK encontro a cada hilo durante ese
cuadro (`perfil: hilo ee N en DIRECCION`). Cada 10 segundos DEV dice que hilo ocupo la CPU y en
que espera esta cada hilo, tambien segun el kernel (`kernel: estado, prioridad, espera tipo/id`):
asi se distingue un bloqueo de un hilo que gira. Para saber donde gira, `make DEV=1 OPT="-O2 -g
-finstrument-functions" EXTRA_DEFINES=-DGE_RASTRO` lista (`rastro:`) las ultimas 64 funciones en
las que se entro cuando un hilo ocupa la mitad del muestreo o mas; en PCSX2 el EPC que lee el
VBLANK siempre cae dentro del despachador del kernel y no sirve para eso.

## Estructura

| Carpeta | Contenido |
|---|---|
| `codigo/` | logica del juego (decomp) y capa PS2: sistema, graficos (GS), audio, entrada, guardado |
| `incluir/` | cabeceras |
| `recursos/` | fuentes de los datos (niveles, textos, colisiones, animaciones, fuentes) |
| `herramientas/` | extraccion de la ROM, conversores de datos, ISO, pruebas en el PC |
| `compilacion/` | guiones de enlace del ELF, del paquete y de los archivos de datos |
| `compilaciones/` | imagenes ISO generadas |
