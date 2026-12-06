#!/usr/bin/env python3
"""Pasa un modelo (P*Z, G*Z o C*Z, ya descomprimido) del orden de bytes de la N64 al del EE.

Uso: convertir_modelo.py modelo_n64.bin cabecera.inc.c salida.bin

cabecera.inc.c es el ModelFileHeader.inc.c del modelo en recursos/modelos: de el salen el numero
de conmutadores y de texturas, que fijan donde empieza el arbol de nodos (igual que
load_object_fill_header).

El archivo se recorre como lo hace el juego: tabla de conmutadores (punteros), tabla de texturas
(ModelFileTextures), arbol de ModelNode y el registro de cada nodo, los vertices, vertices de
colision y usos de puntos que nombran los registros de listas de dibujo y, desde la primera
lista de dibujo hasta el final del archivo, las listas (sub_GAME_7F0762E0 trata todo ese tramo
como Gfx). Cada campo de 16 o 32 bits se gira una sola vez; los bytes sueltos no cambian. Un
campo que dos estructuras interpretan con anchos distintos es un error. Los bytes distintos de
cero que no pertenecen a ninguna estructura se avisan y se dejan como estan.
"""

import re
import struct
import sys

BASE = 0x05000000
TAMANIO_NODO = 24
TAMANIO_TEXTURA = 12
TAMANIO_VERTICE = 16
MAX_NODOS = 20000

# Campos de cada registro: (desplazamiento, ancho). Los campos de un byte no se nombran.
F32 = 4
PTR = 4
H = 2
CAMPOS_REGISTRO = {
    1: [(0x0, H), (0x2, H), (0x4, PTR), (0x8, F32), (0xC, H), (0xE, H)],
    2: [(0x0, F32), (0x4, F32), (0x8, F32), (0xC, H), (0xE, H), (0x10, H), (0x12, H), (0x14, PTR),
        (0x18, F32)],
    4: [(0x0, PTR), (0x4, PTR), (0x8, PTR), (0xC, PTR), (0x10, H)],
    8: [(0x0, F32), (0x4, F32), (0x8, PTR), (0xC, H), (0xE, H)],
    9: [(0x0, F32), (0x4, F32), (0x8, F32), (0xC, F32), (0x10, F32), (0x14, F32), (0x18, PTR), (0x1C, PTR),
        (0x20, H), (0x22, H)],
    10: [(0x0, 4)] + [(0x4 + 4 * i, F32) for i in range(6)],
    12: [(4 * i, F32) for i in range(6)] + [(0x18, PTR), (0x1C, F32), (0x20, H), (0x22, H), (0x24, 4)],
    13: [(0x0, F32), (0x4, F32), (0x8, F32), (0xC, F32), (0x10, PTR), (0x14, PTR), (0x18, F32), (0x1C, PTR)],
    15: [(4 * i, F32) for i in range(7)],
    18: [(0x0, PTR), (0x4, H), (0x6, H)],
    21: [(0x0, F32), (0x4, F32), (0x8, F32), (0xC, H), (0xE, H), (0x10, F32)],
    22: [(0x0, 4), (0x4, PTR), (0x8, PTR), (0xC, PTR)],
    23: [(0x0, H)],
    24: [(0x0, PTR), (0x4, PTR), (0x8, PTR), (0xC, H), (0xE, H), (0x10, PTR), (0x14, PTR), (0x18, H), (0x1A, H),
          (0x1C, PTR)],
}
# Tamanio de cada registro: sus bytes sueltos (tipos, modos, rellenos) tambien son del registro.
TAMANIO_REGISTRO = {1: 0x10, 2: 0x1C, 4: 0x14, 8: 0x10, 9: 0x24, 10: 0x1C, 12: 0x28, 13: 0x20, 15: 0x1C,
                    18: 0x8, 21: 0x14, 22: 0x10, 23: 0x2, 24: 0x20}
NOMBRES = {1: "cabecera", 2: "grupo", 4: "lista", 8: "lod", 9: "bsp", 10: "caja", 12: "fogonazo",
           13: "sombra", 15: "enlace", 18: "conmutador", 21: "grupo simple", 22: "lista primaria",
           23: "cabeza", 24: "lista con colision"}
# Punteros a nodos dentro de cada registro.
NODOS_EN_REGISTRO = {1: [0x4], 2: [0x14], 8: [0x8], 9: [0x18, 0x1C], 13: [0x14], 18: [0x0]}
# Vertex de dibujo: x, y, z, flag, s, t (16 bits) y cuatro bytes de color o normal.
CAMPOS_VERTICE = [(0, H), (2, H), (4, H), (6, H), (8, H), (10, H)]
# Vertex de colision: x, y, z, indice, nodo relacionado (puntero), indice relacionado, reserva.
CAMPOS_VERTICE_COLISION = [(0, H), (2, H), (4, H), (6, H), (8, PTR), (0xC, H), (0xE, H)]

PATRON_CABECERA = re.compile(r"^\s*MODELFILEHEADER\s*\((.*)\)\s*$", re.M)


def error(mensaje):
    raise SystemExit("convertir_modelo: " + mensaje)


def entero(texto):
    return int(texto.strip(), 0)


def leer_cabecera(camino):
    with open(camino, "r", encoding="latin-1") as f:
        texto = f.read()
    texto = re.sub(r"/\*.*?\*/", " ", texto, flags=re.S)
    m = PATRON_CABECERA.search(texto)
    if not m:
        error("%s: falta MODELFILEHEADER" % camino)
    campos = [c.strip() for c in m.group(1).split(",")]
    if len(campos) != 9:
        error("%s: MODELFILEHEADER con %d campos" % (camino, len(campos)))
    return entero(campos[4]), entero(campos[8])


class Modelo:
    def __init__(self, datos, nombre):
        self.n64 = bytes(datos)
        self.d = bytearray(datos)
        self.nombre = nombre
        self.campo = [0] * len(datos)   # inicio + 1 del campo al que pertenece cada byte
        self.ancho = [0] * len(datos)
        self.listas = set()

    def fallo(self, mensaje):
        error("%s: %s" % (self.nombre, mensaje))

    def u32(self, o):
        return struct.unpack_from(">I", self.n64, o)[0]

    def u16(self, o):
        return struct.unpack_from(">H", self.n64, o)[0]

    def s16(self, o):
        return struct.unpack_from(">h", self.n64, o)[0]

    def puntero(self, valor, que, ancho_minimo=1):
        """Desplazamiento de un puntero 0x05xxxxxx dentro del archivo, o None si es nulo."""
        if valor == 0:
            return None
        o = valor - BASE
        if o < 0 or o + ancho_minimo > len(self.n64):
            self.fallo("%s apunta fuera del archivo (%08x)" % (que, valor))
        return o

    def girar(self, o, ancho, que):
        if o < 0 or o + ancho > len(self.d):
            self.fallo("%s fuera del archivo (%x)" % (que, o))
        if self.campo[o] == o + 1 and self.ancho[o] == ancho:
            return
        for i in range(o, o + ancho):
            if self.campo[i]:
                self.fallo("%s en %x choca con un campo de %d bytes en %x" %
                           (que, o, self.ancho[i], self.campo[i] - 1))
        for i in range(o, o + ancho):
            self.campo[i] = o + 1
            self.ancho[i] = ancho
        self.d[o:o + ancho] = self.n64[o:o + ancho][::-1]

    def marcar(self, o, cantidad, que):
        """Bytes sueltos de una estructura: no se giran, pero ya no pueden ser parte de otro campo."""
        if o < 0 or o + cantidad > len(self.d):
            self.fallo("%s fuera del archivo (%x)" % (que, o))
        for i in range(o, o + cantidad):
            if self.campo[i] and self.ancho[i] != 1:
                continue
            self.campo[i] = i + 1
            self.ancho[i] = 1

    def campos(self, base, lista, que):
        for desplazamiento, ancho in lista:
            self.girar(base + desplazamiento, ancho, que)

    def vertices(self, o, cantidad, lista, que):
        if o is None or cantidad <= 0:
            return
        if o + cantidad * TAMANIO_VERTICE > len(self.n64):
            self.fallo("%s: %d vertices en %x no caben" % (que, cantidad, o))
        for i in range(cantidad):
            self.campos(o + i * TAMANIO_VERTICE, lista, que)
            self.marcar(o + i * TAMANIO_VERTICE, TAMANIO_VERTICE, que)

    def usos(self, o, cantidad):
        if o is None or cantidad <= 0:
            return
        for i in range(cantidad):
            self.girar(o + 2 * i, H, "uso de punto")

    def registro(self, opcode, o):
        if opcode not in CAMPOS_REGISTRO:
            self.fallo("opcode de nodo %d sin formato conocido (registro en %x)" % (opcode, o))
        que = "registro de " + NOMBRES[opcode]
        self.campos(o, CAMPOS_REGISTRO[opcode], que)
        self.marcar(o, TAMANIO_REGISTRO[opcode], que)
        nodos = [self.puntero(self.u32(o + p), que, TAMANIO_NODO) for p in NODOS_EN_REGISTRO.get(opcode, [])]
        if opcode == 4:
            for p in (0x0, 0x4):
                self.lista(self.u32(o + p), que)
            self.vertices(self.puntero(self.u32(o + 0xC), que), self.u16(o + 0x10), CAMPOS_VERTICE, que)
        elif opcode == 22:
            self.lista(self.u32(o + 0x8), que)
            self.vertices(self.puntero(self.u32(o + 0x4), que), struct.unpack_from(">i", self.n64, o)[0],
                          CAMPOS_VERTICE, que)
        elif opcode == 24:
            for p in (0x0, 0x4):
                self.lista(self.u32(o + p), que)
            vertices = self.s16(o + 0xC)
            self.vertices(self.puntero(self.u32(o + 0x8), que), vertices, CAMPOS_VERTICE, que)
            self.vertices(self.puntero(self.u32(o + 0x10), que), self.s16(o + 0xE), CAMPOS_VERTICE_COLISION,
                          que + " (vertices de colision)")
            self.usos(self.puntero(self.u32(o + 0x14), que), vertices)
        return [n for n in nodos if n is not None]

    def lista(self, valor, que):
        o = self.puntero(valor, "lista de dibujo de " + que, 8)
        if o is not None:
            if o % 8:
                self.fallo("lista de dibujo desalineada en %x" % o)
            self.listas.add(o)

    def nodos(self, raiz):
        pendientes = [raiz]
        vistos = set()
        while pendientes:
            o = pendientes.pop()
            if o in vistos:
                continue
            if len(vistos) >= MAX_NODOS:
                self.fallo("demasiados nodos")
            vistos.add(o)
            if o % 4 or o + TAMANIO_NODO > len(self.n64):
                self.fallo("nodo invalido en %x" % o)
            opcode = self.u16(o) & 0xFF
            self.campos(o, [(0x0, H), (0x2, H), (0x4, PTR), (0x8, PTR), (0xC, PTR), (0x10, PTR), (0x14, PTR)],
                        "nodo")
            datos = self.puntero(self.u32(o + 4), "datos del nodo %x" % o)
            if datos is not None:
                pendientes.extend(self.registro(opcode, datos))
            for p in (0xC, 0x14):
                siguiente = self.puntero(self.u32(o + p), "nodo %x" % o, TAMANIO_NODO)
                if siguiente is not None:
                    pendientes.append(siguiente)
        return vistos

    def convertir(self, conmutadores, texturas):
        if len(self.n64) % 4:
            self.fallo("tamanio %d no es multiplo de 4" % len(self.n64))
        for i in range(conmutadores):
            self.girar(4 * i, PTR, "conmutador")
            self.puntero(self.u32(4 * i), "conmutador %d" % i, TAMANIO_NODO)
        inicio_texturas = 4 * conmutadores
        for i in range(texturas):
            self.girar(inicio_texturas + TAMANIO_TEXTURA * i, 4, "textura")
            self.marcar(inicio_texturas + TAMANIO_TEXTURA * i, TAMANIO_TEXTURA, "textura")
        raiz = inicio_texturas + TAMANIO_TEXTURA * texturas
        self.nodos(raiz)
        if self.listas:
            inicio = min(self.listas)
            for o in range(inicio, len(self.n64), 4):
                self.girar(o, 4, "lista de dibujo")
        sueltos = [o for o in range(len(self.n64)) if not self.campo[o] and self.n64[o]]
        if sueltos:
            tramos = []
            for o in sueltos:
                if tramos and tramos[-1][1] == o:
                    tramos[-1][1] = o + 1
                else:
                    tramos.append([o, o + 1])
            print("convertir_modelo: %s: %d bytes sin estructura conocida (%s)" %
                  (self.nombre, len(sueltos), ", ".join("%x-%x" % (a, b) for a, b in tramos[:8])),
                  file=sys.stderr)
        return bytes(self.d)


def main():
    if len(sys.argv) != 4:
        print(__doc__, file=sys.stderr)
        return 1
    conmutadores, texturas = leer_cabecera(sys.argv[2])
    with open(sys.argv[1], "rb") as f:
        datos = f.read()
    salida = Modelo(datos, sys.argv[1]).convertir(conmutadores, texturas)
    with open(sys.argv[3], "wb") as f:
        f.write(salida)
    return 0


if __name__ == "__main__":
    sys.exit(main())
