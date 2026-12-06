#!/usr/bin/env python3
"""Adapta un archivo de colisiones (Tbg_*_all_p_stanZ.c) al EE.

Uso: convertir_colisiones.py entrada.c salida.c

Cada StandTile se inicializa en el original con los ocho nibbles de mid y tail por posicion
(special, r, g, b y pointCount, headerC, headerD, headerE), que en el EE caerian en otros bits:
se escriben como el valor half de 16 bits, que el juego lee con desplazamientos (special y
pointCount en los bits 15..12). Las declaraciones adelantadas "StandTile tile_N;" pasan a
extern: como definiciones tentativas GCC colocaria esas casillas antes de la cabecera.
"""

import re
import sys

NUMERO = r"(-?(?:0[xX][0-9a-fA-F]+|\d+))"
PATRON_CASILLA = re.compile(
    r"StandTile\s+(\w+)\s*=\s*\{\s*" + r"\s*,\s*".join([NUMERO] * 10) + r"\s*(,\s*\{(?:\s*\{[^{}]*\}\s*,?)*\s*\})?\s*\}\s*;",
    re.S,
)
PATRON_INICIO = re.compile(r"StandTile\s+\w+\s*=")
PATRON_TENTATIVA = re.compile(r"^(\s*)StandTile(\s+\w+\s*;)", re.M)
PATRON_COMENTARIO = re.compile(r'("(?:\\.|[^"\\])*")|/\*.*?\*/|//[^\n]*', re.S)


def error(mensaje):
    raise SystemExit("convertir_colisiones: " + mensaje)


def nibble(texto, nombre, campo):
    v = int(texto, 0)
    if v < -8 or v > 15:
        error("%s: %s = %s no cabe en 4 bits" % (nombre, campo, texto))
    return v & 0xF


def media(nombre, campos, valores):
    v = 0
    for campo, texto in zip(campos, valores):
        v = (v << 4) | nibble(texto, nombre, campo)
    return "(s16) 0x%04x" % v


def sustituir(m):
    nombre = m.group(1)
    identificador, sala = m.group(2), m.group(3)
    medio = media(nombre, ("special", "r", "g", "b"), m.groups()[3:7])
    cola = media(nombre, ("pointCount", "headerC", "headerD", "headerE"), m.groups()[7:11])
    puntos = m.group(12) or ""
    return "StandTile %s = {\n    %s, %s,\n    { .half = %s },\n    { .half = %s }%s\n};" % (
        nombre, identificador, sala, medio, cola, puntos.rstrip())


def sin_comentarios(texto):
    return PATRON_COMENTARIO.sub(lambda m: m.group(1) if m.group(1) else " ", texto)


def convertir(texto):
    texto = sin_comentarios(texto)
    esperadas = len(PATRON_INICIO.findall(texto))
    nuevo, hechas = PATRON_CASILLA.subn(sustituir, texto)
    if hechas != esperadas:
        error("%d casillas convertidas de %d" % (hechas, esperadas))
    if esperadas == 0:
        error("el archivo no tiene casillas")
    return PATRON_TENTATIVA.sub(r"\1extern StandTile\2", nuevo)


def main():
    if len(sys.argv) != 3:
        print(__doc__, file=sys.stderr)
        return 1
    with open(sys.argv[1], "r", encoding="latin-1") as f:
        texto = f.read()
    with open(sys.argv[2], "w", encoding="latin-1") as f:
        f.write(convertir(texto))
    return 0


if __name__ == "__main__":
    sys.exit(main())
