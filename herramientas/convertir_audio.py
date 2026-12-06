#!/usr/bin/env python3
"""Pasa los bancos de sonido y las secuencias de musica de la N64 al orden de bytes del EE.

Uso:
  convertir_audio.py banco entrada.ctl entrada.tbl salida.ctl salida.tbl
  convertir_audio.py secuencia entrada.bin salida.bin

Bancos (.ctl, formato ALBankFile de libaudio): se recorre el grafo igual que alBnkfNew y se
cambia el orden de cada campo de 16 y 32 bits una sola vez (sonidos, envolventes, libros y
bucles se comparten). Las muestras ADPCM del .tbl son bytes y no cambian; las RAW16 se pasan a
s16 nativos porque el microcodigo del EE copia la DMEM tal cual.

Secuencias (ALCMidiHdr): solo la cabecera (16 desplazamientos de pista y la division) se lee
con cargas de 32 bits; el resto de la secuencia se lee byte a byte y queda igual.
"""

import struct
import sys

REVISION_BANCO = 0x4231
TIPO_ADPCM = 0
TIPO_RAW16 = 1
PALABRAS_CABECERA_SECUENCIA = 17


class Banco:
    def __init__(self, ctl):
        self.d = bytearray(ctl)
        self.vistos = set()
        self.raw16 = []

    def leer16(self, o):
        return struct.unpack_from(">H", self.d, o)[0]

    def leer32(self, o):
        return struct.unpack_from(">I", self.d, o)[0]

    def girar16(self, o):
        v = self.leer16(o)
        struct.pack_into("<H", self.d, o, v)
        return v

    def girar32(self, o):
        v = self.leer32(o)
        struct.pack_into("<I", self.d, o, v)
        return v

    def primera_vez(self, tipo, o):
        if o == 0:
            return False
        if o + 4 > len(self.d):
            raise SystemExit("convertir_audio: %s fuera del banco (%x)" % (tipo, o))
        clave = (tipo, o)
        if clave in self.vistos:
            return False
        self.vistos.add(clave)
        return True

    def convertir(self):
        revision = self.girar16(0)
        if revision != REVISION_BANCO:
            raise SystemExit("convertir_audio: revision de banco %04x (se esperaba %04x)" % (revision, REVISION_BANCO))
        bancos = self.girar16(2)
        for i in range(bancos):
            self.banco(self.girar32(4 + i * 4))
        return bytes(self.d)

    def banco(self, o):
        if not self.primera_vez("banco", o):
            return
        instrumentos = self.girar16(o)
        self.girar32(o + 4)
        percusion = self.girar32(o + 8)
        self.instrumento(percusion)
        for i in range(instrumentos):
            self.instrumento(self.girar32(o + 0xC + i * 4))

    def instrumento(self, o):
        if not self.primera_vez("instrumento", o):
            return
        self.girar16(o + 0xC)
        sonidos = self.girar16(o + 0xE)
        for i in range(sonidos):
            self.sonido(self.girar32(o + 0x10 + i * 4))

    def sonido(self, o):
        if not self.primera_vez("sonido", o):
            return
        envolvente = self.girar32(o)
        self.girar32(o + 4)
        onda = self.girar32(o + 8)
        self.envolvente(envolvente)
        self.onda(onda)

    def envolvente(self, o):
        if not self.primera_vez("envolvente", o):
            return
        for i in range(3):
            self.girar32(o + i * 4)

    def onda(self, o):
        if not self.primera_vez("onda", o):
            return
        base = self.girar32(o)
        largo = self.girar32(o + 4)
        tipo = self.d[o + 8]
        bucle = self.girar32(o + 0xC)
        if tipo == TIPO_ADPCM:
            libro = self.girar32(o + 0x10)
            self.libro(libro)
            self.bucle_adpcm(bucle)
        elif tipo == TIPO_RAW16:
            self.bucle_raw(bucle)
            self.raw16.append((base, largo))
        else:
            raise SystemExit("convertir_audio: tipo de onda desconocido %d en %x" % (tipo, o))

    def libro(self, o):
        if not self.primera_vez("libro", o):
            return
        orden = self.girar32(o)
        predictores = self.girar32(o + 4)
        for i in range(orden * predictores * 8):
            self.girar16(o + 8 + i * 2)

    def bucle_adpcm(self, o):
        if not self.primera_vez("bucle", o):
            return
        for i in range(3):
            self.girar32(o + i * 4)
        for i in range(16):
            self.girar16(o + 0xC + i * 2)

    def bucle_raw(self, o):
        if not self.primera_vez("bucle_raw", o):
            return
        for i in range(3):
            self.girar32(o + i * 4)


def convertir_tabla(tbl, raw16):
    d = bytearray(tbl)
    hechos = set()
    for base, largo in raw16:
        if base % 2 or largo % 2:
            raise SystemExit("convertir_audio: muestras RAW16 desalineadas (%x, %x)" % (base, largo))
        for o in range(base, base + largo, 2):
            if o in hechos:
                continue
            hechos.add(o)
            d[o], d[o + 1] = d[o + 1], d[o]
    return bytes(d)


def convertir_secuencia(datos):
    d = bytearray(datos)
    palabras = min(PALABRAS_CABECERA_SECUENCIA, len(d) // 4)
    for i in range(palabras):
        v = struct.unpack_from(">I", d, i * 4)[0]
        struct.pack_into("<I", d, i * 4, v)
    return bytes(d)


def leer(camino):
    with open(camino, "rb") as f:
        return f.read()


def escribir(camino, datos):
    with open(camino, "wb") as f:
        f.write(datos)


def main():
    if len(sys.argv) == 6 and sys.argv[1] == "banco":
        banco = Banco(leer(sys.argv[2]))
        ctl = banco.convertir()
        tbl = convertir_tabla(leer(sys.argv[3]), banco.raw16)
        escribir(sys.argv[4], ctl)
        escribir(sys.argv[5], tbl)
        return 0
    if len(sys.argv) == 4 and sys.argv[1] == "secuencia":
        escribir(sys.argv[3], convertir_secuencia(leer(sys.argv[2])))
        return 0
    print(__doc__, file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main())
