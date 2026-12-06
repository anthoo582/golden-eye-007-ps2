#!/usr/bin/env python3
"""Genera el icono 3D de la partida para la Memory Card (formato .ico del navegador de la PS2).

El modelo es un panel plano (dos triangulos) con una textura de 128x128 en RGB5551 dibujada
aqui mismo: el interior de un canon visto de frente y el numero 007 en el centro.

Formato del .ico:
  cabecera   u32 0x00010000, u32 formas, u32 tipo de textura, f32 1.0, u32 vertices
  vertices   por forma s16 x, y, z, u16 0; normal s16 x, y, z, u16 0; s16 u, v; u8 r, g, b, a
  animacion  u32 1, u32 longitud, f32 velocidad, u32 desplazamiento, u32 cuadros
  cuadros    u32 forma, u32 claves, u32 0, u32 0, claves (f32 tiempo, f32 valor)
  textura    128 * 128 * 2 bytes sin comprimir (bit 0-4 R, 5-9 G, 10-14 B, 15 A)
Las coordenadas son de punto fijo con 12 bits de fraccion (0x1000 = 1.0); el eje Y apunta hacia
abajo y el suelo del navegador esta en Y = 0.
"""

import math
import struct
import sys

LADO = 128
TEXTURA_SIN_COMPRIMIR = 0x07
UNO = 0x1000

# Digitos de 5x7 para el 007.
DIGITOS = {
    "0": ["01110", "10001", "10011", "10101", "11001", "10001", "01110"],
    "7": ["11111", "00001", "00010", "00100", "01000", "01000", "01000"],
}


def color16(r, g, b, a=1):
    return (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) | (a << 15)


def dibujar_textura():
    fondo = (10, 14, 28)
    pixeles = [[fondo for _ in range(LADO)] for _ in range(LADO)]
    centro = (LADO - 1) / 2.0
    for y in range(LADO):
        for x in range(LADO):
            d = math.hypot(x - centro, y - centro)
            # Estrias del canon: anillos concentricos que se oscurecen hacia el centro.
            if d < 60:
                anillo = int(d) % 8 < 3
                luz = 40 + int(d * 1.6)
                if anillo:
                    luz = min(255, luz + 50)
                pixeles[y][x] = (luz // 2, luz // 2, min(255, luz))
            if 54 <= d < 60:
                pixeles[y][x] = (230, 230, 240)
    texto = "007"
    escala = 4
    ancho_texto = len(texto) * 6 * escala - escala
    x0 = (LADO - ancho_texto) // 2
    y0 = (LADO - 7 * escala) // 2
    for i, caracter in enumerate(texto):
        filas = DIGITOS[caracter]
        for fy, fila in enumerate(filas):
            for fx, bit in enumerate(fila):
                if bit != "1":
                    continue
                for dy in range(escala):
                    for dx in range(escala):
                        px = x0 + i * 6 * escala + fx * escala + dx
                        py = y0 + fy * escala + dy
                        pixeles[py][px] = (255, 255, 255)
    # Linea roja en el borde inferior.
    for y in range(LADO - 10, LADO - 4):
        for x in range(8, LADO - 8):
            pixeles[y][x] = (200, 20, 20)
    datos = bytearray()
    for fila in pixeles:
        for r, g, b in fila:
            datos += struct.pack("<H", color16(r, g, b))
    return bytes(datos)


def vertice(x, y, u, v):
    datos = struct.pack("<hhhH", x, y, 0, 0)
    datos += struct.pack("<hhhH", 0, 0, -UNO, 0)
    datos += struct.pack("<hh", u, v)
    datos += struct.pack("<BBBB", 0x80, 0x80, 0x80, 0x80)
    return datos


def crear_icono():
    medio_ancho = int(1.6 * UNO)
    alto = int(3.2 * UNO)
    esquinas = {
        "si": (-medio_ancho, -alto, 0, 0),
        "sd": (medio_ancho, -alto, UNO, 0),
        "ii": (-medio_ancho, 0, 0, UNO),
        "id": (medio_ancho, 0, UNO, UNO),
    }
    orden = ["si", "sd", "ii", "sd", "id", "ii"]
    salida = bytearray()
    salida += struct.pack("<IIIfI", 0x00010000, 1, TEXTURA_SIN_COMPRIMIR, 1.0, len(orden))
    for nombre in orden:
        salida += vertice(*esquinas[nombre])
    salida += struct.pack("<IIfII", 1, 1, 1.0, 0, 1)
    salida += struct.pack("<IIII", 0, 1, 0, 0)
    salida += struct.pack("<ff", 1.0, 1.0)
    salida += dibujar_textura()
    return bytes(salida)


def main():
    if len(sys.argv) != 2:
        print("uso: crear_icono.py salida.ico", file=sys.stderr)
        return 1
    with open(sys.argv[1], "wb") as f:
        f.write(crear_icono())
    return 0


if __name__ == "__main__":
    sys.exit(main())
