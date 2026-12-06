#!/usr/bin/env python3
"""Pasa un archivo de escenario (bg_*_all_p) del formato de la N64 al del EE.

Uso: convertir_escenario.py entrada_n64.bin salida.seg

La entrada es el segmento tal como esta en la ROM (big-endian, direcciones 0x0F000000): el que
se extrae para los niveles que solo existen como binario o el que resulta de compilar con -EB la
fuente C de recursos/escenarios. Una entrada vacia (niveles sin escenario) da una salida vacia.

Parte residente (cabecera, tabla de salas, tabla de portales, ordenes de visibilidad y formas de
los portales): las palabras de 32 bits pasan al orden del EE salvo los dos bytes de salas y el
u16 de control de cada portal y la cuenta de puntos de cada forma de portal. Las estructuras del
juego leen la primera palabra de cada orden de visibilidad como u32 y el u16 de control entero.

Bloques de las salas (formato 1172): se descomprimen, los vertices (Vtx de 16 bytes) cambian sus
seis campos de 16 bits y las listas de dibujo cada palabra de 32 bits, y se vuelven a comprimir.
Los bloques se colocan en el mismo orden y la tabla de salas se reescribe con sus posiciones
nuevas, que es de donde el juego calcula el tamanio comprimido de cada uno.

Al terminar se comprueban sobre el resultado las ordenes de visibilidad que nombran portales y
que cada sala se pueda recargar con el margen MARGEN_RECARGA_SALA del juego.
"""

import struct
import sys
import zlib

BASE = 0x0F000000
MARGEN_RECARGA_SALA = 0x100
TAMANIO_SALA = 24
TAMANIO_PORTAL = 8
TIPO_VISIBILIDAD_PORTAL = 0x64
TIPOS_BLOQUE = ("vertices", "primaria", "secundaria")
ESTRATEGIAS = (zlib.Z_DEFAULT_STRATEGY, zlib.Z_FILTERED, zlib.Z_RLE)


def error(mensaje):
    raise SystemExit("convertir_escenario: " + mensaje)


def be32(datos, o):
    return struct.unpack_from(">I", datos, o)[0]


def le32(datos, o):
    return struct.unpack_from("<I", datos, o)[0]


def desplazamiento(direccion, tamanio, que):
    if direccion == 0:
        return 0
    o = direccion - BASE
    if o < 0 or o >= tamanio:
        error("%s fuera del archivo (%08x)" % (que, direccion))
    return o


class Escenario:
    def __init__(self, datos):
        self.datos = datos
        self.tamanio = len(datos)
        self.salas = []
        self.portales = []
        self.formas = set()
        self.visibilidad = 0

    def leer(self):
        d = self.datos
        if self.tamanio < 20 or self.tamanio % 4:
            error("tamanio de escenario invalido (%d)" % self.tamanio)
        tabla_salas = desplazamiento(be32(d, 4), self.tamanio, "tabla de salas")
        tabla_portales = desplazamiento(be32(d, 8), self.tamanio, "tabla de portales")
        self.visibilidad = desplazamiento(be32(d, 12), self.tamanio, "ordenes de visibilidad")
        if tabla_salas == 0:
            error("el escenario no tiene tabla de salas")
        o = tabla_salas
        while True:
            if o + TAMANIO_SALA > self.tamanio:
                error("la tabla de salas no termina")
            palabras = struct.unpack_from(">6I", d, o)
            if self.salas and not any(palabras):
                self.salas.append((o, (0, 0, 0)))
                break
            bloques = tuple(desplazamiento(p, self.tamanio, "bloque de la sala %d" % len(self.salas))
                            for p in palabras[:3])
            self.salas.append((o, bloques))
            o += TAMANIO_SALA
        if tabla_portales:
            o = tabla_portales
            while True:
                if o + TAMANIO_PORTAL > self.tamanio:
                    error("la tabla de portales no termina")
                forma = be32(d, o)
                self.portales.append(o)
                if forma == 0:
                    break
                self.formas.add(desplazamiento(forma, self.tamanio, "forma de portal"))
                o += TAMANIO_PORTAL

    def bloques(self):
        """Posicion y tipos de cada bloque comprimido, en orden de archivo (la sala final de
        cada escenario apunta al mismo bloque vacio como lista primaria y secundaria)."""
        tipos = {}
        for _, bloques in self.salas:
            for tipo, o in zip(TIPOS_BLOQUE, bloques):
                if o:
                    tipos.setdefault(o, set()).add(tipo)
        return sorted(tipos.items())

    def salas_cargables(self):
        """g_MaxNumRooms: salas desde la 1 con lista primaria."""
        n = 0
        for _, bloques in self.salas[1:]:
            if bloques[1] == 0:
                break
            n += 1
        return n


def convertir_residente(esc, fin):
    d = bytearray(esc.datos[:fin])
    for o in range(0, fin, 4):
        d[o:o + 4] = d[o:o + 4][::-1]
    for o in esc.portales:
        palabra = esc.datos[o + 4:o + 8]
        d[o + 4:o + 8] = palabra[0:2] + palabra[2:4][::-1]
    for o in esc.formas:
        if o + 4 > fin:
            error("forma de portal %x fuera de la parte residente" % o)
        puntos = esc.datos[o]
        if esc.datos[o + 1:o + 4] != b"\0\0\0" or puntos == 0:
            error("forma de portal %x con cabecera invalida" % o)
        if o + 4 + puntos * 12 > fin:
            error("la forma de portal %x no cabe" % o)
        d[o:o + 4] = esc.datos[o:o + 4]
    return d


def inflar(bloque, o):
    if bloque[:2] != b"\x11\x72":
        error("el bloque %x no esta en formato 1172" % o)
    descompresor = zlib.decompressobj(-15)
    salida = descompresor.decompress(bytes(bloque[2:])) + descompresor.flush()
    if not descompresor.eof:
        error("el bloque %x no termina" % o)
    if any(descompresor.unused_data):
        error("datos despues del bloque %x" % o)
    return salida


def girar(datos, ancho):
    salida = bytearray(datos)
    for o in range(0, len(salida), ancho):
        salida[o:o + ancho] = salida[o:o + ancho][::-1]
    return salida


def convertir_contenido(contenido, tipo, o):
    if tipo == "vertices":
        if len(contenido) % 16:
            error("vertices del bloque %x: %d bytes" % (o, len(contenido)))
        salida = bytearray(contenido)
        for v in range(0, len(salida), 16):
            for campo in range(0, 12, 2):
                salida[v + campo:v + campo + 2] = salida[v + campo:v + campo + 2][::-1]
        return bytes(salida)
    if len(contenido) % 8:
        error("lista de dibujo del bloque %x: %d bytes" % (o, len(contenido)))
    return bytes(girar(contenido, 4))


def comprimir(contenido):
    mejor = None
    for estrategia in ESTRATEGIAS:
        compresor = zlib.compressobj(9, zlib.DEFLATED, -15, 9, estrategia)
        flujo = compresor.compress(contenido) + compresor.flush()
        if mejor is None or len(flujo) < len(mejor):
            mejor = flujo
    descompresor = zlib.decompressobj(-15)
    if descompresor.decompress(mejor) + descompresor.flush() != contenido:
        error("la recompresion no reproduce el contenido")
    return b"\x11\x72" + mejor


def alinear(n, a):
    return (n + a - 1) & ~(a - 1)


def siguiente(salas, desde, columna):
    i = desde
    while i < len(salas) and salas[i][columna] == 0:
        i += 1
    if i >= len(salas):
        error("no hay bloque %s despues de la sala %d" % (TIPOS_BLOQUE[columna], desde))
    return i


def tamanios_comprimidos(posiciones, cargables):
    """Tamanio comprimido de cada bloque tal como lo calcula load_bg_file."""
    salas = posiciones
    resultado = []
    for i in range(1, cargables):
        vertices, primaria, secundaria = salas[i]
        cv = cp = cs = 0
        if primaria:
            p = siguiente(salas, i + 1, 1)
            s = siguiente(salas, i, 2)
            cp = (salas[p][1] if p <= s else salas[s][2]) - primaria
        if secundaria:
            p = siguiente(salas, i + 1, 1)
            s = siguiente(salas, i + 1, 2)
            cs = (salas[p][1] if p <= s else salas[s][2]) - secundaria
        if vertices:
            cv = salas[siguiente(salas, i + 1, 0)][0] - vertices
        resultado.append((i, cv, cp, cs))
    return resultado


def comprobar_recarga(posiciones, cargables, descomprimidos):
    """Cota inferior del espacio de cada etapa al recargar una sala (texLoadFromGdl solo puede
    alargar las listas, lo que deja mas sitio)."""
    for i, cv, cp, cs in tamanios_comprimidos(posiciones, cargables):
        uv, up, us = (descomprimidos.get(o, 0) for o in posiciones[i])
        for nombre, c, libre in (("vertices", cv, uv + up + us + 0x11 + MARGEN_RECARGA_SALA),
                                 ("primaria", cp, up + us + 0x11 + MARGEN_RECARGA_SALA),
                                 ("secundaria", cs, us + 0x11 + MARGEN_RECARGA_SALA)):
            if c < 0:
                error("sala %d: tamanio comprimido %s negativo" % (i, nombre))
            if c and libre < alinear(c, 16) + 0x20:
                error("sala %d: el bloque %s (%d bytes) no cabe al recargar" % (i, nombre, c))


def comprobar_visibilidad(salida, esc):
    portales = set()
    for o in esc.portales:
        forma = le32(salida, o)
        if forma:
            portales.add(forma)
    if not esc.visibilidad:
        return
    o = esc.visibilidad
    while True:
        if o + 8 > len(salida):
            error("las ordenes de visibilidad no terminan")
        orden = le32(salida, o)
        tipo = orden >> 24
        if tipo == 0:
            break
        if tipo == TIPO_VISIBILIDAD_PORTAL and le32(salida, o + 4) not in portales:
            error("la orden de visibilidad en %x nombra %08x, que no es un portal" % (o, le32(salida, o + 4)))
        o += 8


def convertir(datos):
    if not datos:
        return b""
    esc = Escenario(datos)
    esc.leer()
    bloques = esc.bloques()
    if not bloques:
        error("el escenario no tiene bloques de salas")
    inicio = bloques[0][0]
    residente = convertir_residente(esc, inicio)

    nuevos = {}
    descomprimidos = {}
    cola = bytearray()
    for k, (o, tipos) in enumerate(bloques):
        fin = bloques[k + 1][0] if k + 1 < len(bloques) else len(datos)
        bloque = datos[o:fin]
        nuevos[o] = inicio + len(cola)
        if not any(bloque):
            cola += bloque
            continue
        if len(tipos) != 1:
            error("el bloque %x se usa como %s" % (o, " y ".join(sorted(tipos))))
        tipo = next(iter(tipos))
        contenido = inflar(bloque, o)
        descomprimidos[o] = len(contenido)
        flujo = comprimir(convertir_contenido(contenido, tipo, o))
        cola += flujo + b"\0" * (alinear(len(flujo), 4) - len(flujo))

    posiciones = [(0, 0, 0)]
    for o_sala, bloques_sala in esc.salas[1:]:
        nuevas = tuple(nuevos[b] if b else 0 for b in bloques_sala)
        posiciones.append(nuevas)
        for k, b in enumerate(nuevas):
            struct.pack_into("<I", residente, o_sala + 4 * k, BASE + b if b else 0)

    salida = bytes(residente) + bytes(cola)
    salida += b"\0" * (alinear(len(salida), 16) - len(salida))
    comprobar_visibilidad(salida, esc)
    descomprimidos_nuevos = {nuevos[o]: u for o, u in descomprimidos.items()}
    comprobar_recarga(posiciones, esc.salas_cargables(), descomprimidos_nuevos)
    return salida


def main():
    if len(sys.argv) != 3:
        print(__doc__, file=sys.stderr)
        return 1
    with open(sys.argv[1], "rb") as f:
        datos = f.read()
    salida = convertir(datos)
    with open(sys.argv[2], "wb") as f:
        f.write(salida)
    return 0


if __name__ == "__main__":
    sys.exit(main())
