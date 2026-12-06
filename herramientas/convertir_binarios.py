#!/usr/bin/env python3
"""Pasa al orden de bytes del EE los binarios extraidos de la ROM que el juego lee con cargas de
16, 32 o 64 bits.

Uso:
  convertir_binarios.py demo entrada.bin salida.bin
  convertir_binarios.py rle entrada.bin salida.bin
  convertir_binarios.py texto entrada.bin salida.bin

demo: cabecera ramromfilestructure (0xE8 bytes) de las demos grabadas; las ordenes por cuadro que
siguen se leen byte a byte.
rle: imagen RLE de la pantalla de carga (unknown2): ancho y alto u16 al principio, el resto son
bytes.
texto: archivo de texto L*J: tabla de desplazamientos u32 hasta la primera cadena.
"""

import struct
import sys

# ramromfilestructure: (desplazamiento, ancho) de cada campo de mas de un byte.
CAMPOS_DEMO = (
    [(0x00, 8), (0x08, 8), (0x10, 4), (0x14, 4), (0x18, 4)]
    + [(0x1C, 4), (0x20, 4), (0x28, 2)]
    + [(0x7C + 4 * i, 4) for i in range(26)]
)
TAMANIO_DEMO = 0xE8


def error(mensaje):
    raise SystemExit("convertir_binarios: " + mensaje)


def girar(datos, desde, ancho):
    datos[desde:desde + ancho] = datos[desde:desde + ancho][::-1]


def demo(datos):
    if len(datos) < TAMANIO_DEMO:
        error("demo de %d bytes (la cabecera ocupa %d)" % (len(datos), TAMANIO_DEMO))
    for desde, ancho in CAMPOS_DEMO:
        girar(datos, desde, ancho)
    return datos


def rle(datos):
    if len(datos) < 4:
        error("imagen RLE vacia")
    girar(datos, 0, 2)
    girar(datos, 2, 2)
    return datos


def texto(datos):
    if len(datos) < 4:
        error("texto vacio")
    primera = None
    o = 0
    while primera is None or o < primera:
        if o + 4 > len(datos):
            error("la tabla de cadenas no termina")
        v = struct.unpack_from(">I", datos, o)[0]
        if v != 0:
            if v >= len(datos) or v < o + 4:
                error("desplazamiento de cadena %x invalido en %x" % (v, o))
            primera = v if primera is None else min(primera, v)
        o += 4
        if primera is None and o >= len(datos):
            error("texto sin cadenas")
    for p in range(0, primera, 4):
        girar(datos, p, 4)
    return datos


def main():
    conversores = {"demo": demo, "rle": rle, "texto": texto}
    if len(sys.argv) != 4 or sys.argv[1] not in conversores:
        print(__doc__, file=sys.stderr)
        return 1
    with open(sys.argv[2], "rb") as f:
        datos = bytearray(f.read())
    with open(sys.argv[3], "wb") as f:
        f.write(conversores[sys.argv[1]](datos))
    return 0


if __name__ == "__main__":
    sys.exit(main())
