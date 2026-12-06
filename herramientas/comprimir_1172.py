#!/usr/bin/env python3
"""Comprime un archivo en el formato 1172 de Rare (0x11 0x72 + deflate sin cabecera, nivel 9).

Uso: comprimir_1172.py entrada salida
"""

import sys
import zlib


def comprimir(datos):
    compresor = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
    return b"\x11\x72" + compresor.compress(datos) + compresor.flush()


def main():
    if len(sys.argv) != 3:
        print(__doc__, file=sys.stderr)
        return 1
    with open(sys.argv[1], "rb") as f:
        datos = f.read()
    with open(sys.argv[2], "wb") as f:
        f.write(comprimir(datos))
    return 0


if __name__ == "__main__":
    sys.exit(main())
