#!/usr/bin/env python3
"""Adapta fuentes C de datos de la N64 al orden de bytes del EE sin cambiar su disposicion.

Uso:
  convertir_datos_be.py palabras entrada.c salida.c REGEX [REGEX...]
  convertir_datos_be.py animaciones entradas.c datos.c entradas.h datos.h salida_entradas.c salida_datos.c

palabras: los arreglos u32/s32/u16/s16 cuyo nombre encaja con alguna REGEX guardan en memoria
los bytes de la N64 (texeles, glifos, flujos que se leen byte a byte); cada elemento pasa por
CONSTANTE_N64_32 o CONSTANTE_N64_16. El resto del archivo no cambia.

animaciones: ANIM_ENTRY_* se lee byte a byte y queda con los bytes de la N64. En ANIM_DATA_*
las cabeceras (ModelAnimation: s32, u16, u8, u8, puntero, u16, u16, puntero) y los descriptores
de 6 bytes (u16 bitOffset, u8 bitCount, u8 relleno, u16 valueOffset) que senalan pasan al orden
nativo; los flujos de bits siguen con los bytes de la N64. Los descriptores de una animacion van
en [bitDescriptors, bitStream), desplazamientos desde el inicio del segmento. Se comprueba que
los desplazamientos PTR_ANIM_* de las cabeceras coinciden con la disposicion.
"""

import re
import struct
import sys

PATRON_ARREGLO = re.compile(r"\b(u32|s32|u16|s16)\s+(\w+)\s*\[([^\]]*)\]\s*=\s*\{(.*?)\}\s*;", re.S)
PATRON_DEFINE = re.compile(r"^\s*#define\s+(\w+)\s+(0x[0-9a-fA-F]+|\d+)\s*$", re.M)
TAMANIO_CABECERA = 0x14
TAMANIO_DESCRIPTOR = 6


def error(mensaje):
    raise SystemExit("convertir_datos_be: " + mensaje)


def leer(camino):
    with open(camino, "r", encoding="latin-1") as f:
        return f.read()


def escribir(camino, texto):
    with open(camino, "w", encoding="latin-1") as f:
        f.write(texto)


def quitar_comentarios(texto):
    texto = re.sub(r"/\*.*?\*/", " ", texto, flags=re.S)
    return re.sub(r"//[^\n]*", " ", texto)


def elementos(cuerpo):
    return [e.strip() for e in quitar_comentarios(cuerpo).split(",") if e.strip()]


def palabras(entrada, salida, expresiones):
    patrones = [re.compile(e) for e in expresiones]
    texto = leer(entrada)
    cambiados = 0

    def sustituir(m):
        nonlocal cambiados
        tipo, nombre, dimension, cuerpo = m.groups()
        if not any(p.fullmatch(nombre) for p in patrones):
            return m.group(0)
        macro = "CONSTANTE_N64_32" if tipo in ("u32", "s32") else "CONSTANTE_N64_16"
        valores = ",\n    ".join("%s(%s)" % (macro, e) for e in elementos(cuerpo))
        cambiados += 1
        return "%s %s[%s] = {\n    %s\n};" % (tipo, nombre, dimension, valores)

    nuevo = PATRON_ARREGLO.sub(sustituir, texto)
    if cambiados == 0:
        error("%s: ningun arreglo coincide con %s" % (entrada, " ".join(expresiones)))
    escribir(salida, '#include "sistema/orden_bytes.h"\n' + nuevo)


def definiciones(*caminos):
    tabla = {}
    for camino in caminos:
        for nombre, valor in PATRON_DEFINE.findall(leer(camino)):
            tabla[nombre] = int(valor, 0)
    return tabla


def valor(token, tabla):
    if re.fullmatch(r"0[xX][0-9a-fA-F]+|\d+", token):
        return int(token, 0) & 0xFFFFFFFF
    if token in tabla:
        return tabla[token] & 0xFFFFFFFF
    error("valor desconocido %s" % token)


def arreglos_u32(texto, tabla):
    salida = []
    for tipo, nombre, _, cuerpo in PATRON_ARREGLO.findall(texto):
        if tipo not in ("u32", "s32"):
            error("arreglo %s de tipo %s" % (nombre, tipo))
        salida.append((nombre, [valor(e, tabla) for e in elementos(cuerpo)]))
    return salida


def imagen(arreglos):
    datos = bytearray()
    posiciones = {}
    for nombre, valores in arreglos:
        posiciones[nombre] = len(datos)
        for v in valores:
            datos += struct.pack(">I", v)
    return datos, posiciones


class Conversion:
    def __init__(self, datos):
        self.datos = datos
        self.ocupados = bytearray(len(datos))

    def reservar(self, desde, largo, que):
        if desde < 0 or desde + largo > len(self.datos):
            error("%s fuera del segmento (%x)" % (que, desde))
        for i in range(desde, desde + largo):
            if self.ocupados[i]:
                error("%s se solapa con otra conversion en %x" % (que, i))
            self.ocupados[i] = 1

    def girar(self, desde, ancho):
        trozo = self.datos[desde:desde + ancho]
        self.datos[desde:desde + ancho] = trozo[::-1]

    def cabecera(self, o, nombre):
        self.reservar(o, TAMANIO_CABECERA, "cabecera de " + nombre)
        for desde, ancho in ((0, 4), (4, 2), (8, 4), (0xC, 2), (0xE, 2), (0x10, 4)):
            self.girar(o + desde, ancho)

    def descriptores(self, desde, hasta, nombre):
        if hasta < desde or (hasta - desde) % TAMANIO_DESCRIPTOR:
            error("descriptores de %s en [%x, %x)" % (nombre, desde, hasta))
        self.reservar(desde, hasta - desde, "descriptores de " + nombre)
        for o in range(desde, hasta, TAMANIO_DESCRIPTOR):
            self.girar(o, 2)
            self.girar(o + 4, 2)


def como_c(arreglos, datos, posiciones, cabecera):
    lineas = [cabecera]
    for nombre, valores in arreglos:
        o = posiciones[nombre]
        palabras_nativas = struct.unpack_from("<%dI" % len(valores), datos, o)
        lineas.append("u32 %s[%d] =\n{" % (nombre, len(valores)))
        for i in range(0, len(palabras_nativas), 8):
            lineas.append("    " + ",".join("0x%08x" % p for p in palabras_nativas[i:i + 8]) + ",")
        lineas.append("};\n")
    return "\n".join(lineas)


def animaciones(entradas_c, datos_c, entradas_h, datos_h, salida_entradas, salida_datos):
    tabla = definiciones(entradas_h, datos_h)

    entradas = arreglos_u32(leer(entradas_c), tabla)
    bytes_entradas, pos_entradas = imagen(entradas)
    for nombre, o in pos_entradas.items():
        clave = "PTR_" + nombre
        if clave in tabla and tabla[clave] != o:
            error("%s en %x y %s = %x" % (nombre, o, clave, tabla[clave]))
    escribir(salida_entradas, como_c(entradas, bytes_entradas, pos_entradas,
                                     "#include <ultra64.h>\n/* Generado por convertir_datos_be.py: bytes de la N64. */\n"))

    datos = arreglos_u32(leer(datos_c), tabla)
    bytes_datos, pos_datos = imagen(datos)
    conversion = Conversion(bytes_datos)
    cabeceras = 0
    for nombre, o in pos_datos.items():
        corto = nombre[len("ANIM_DATA_"):]
        clave = "PTR_ANIM_" + corto
        if clave not in tabla:
            continue
        if tabla[clave] != o:
            error("%s en %x y %s = %x" % (nombre, o, clave, tabla[clave]))
        descriptores, flujo = struct.unpack_from(">I", bytes_datos, o + 8)[0], struct.unpack_from(">I", bytes_datos, o + 0x10)[0]
        conversion.cabecera(o, corto)
        conversion.descriptores(descriptores, flujo, corto)
        cabeceras += 1
    if cabeceras == 0:
        error("no hay cabeceras de animacion")
    escribir(salida_datos, como_c(datos, bytes_datos, pos_datos,
                                  "#include <ultra64.h>\n/* Generado por convertir_datos_be.py: cabeceras y "
                                  "descriptores nativos, flujos de bits de la N64. */\n"))


def main():
    if len(sys.argv) >= 5 and sys.argv[1] == "palabras":
        palabras(sys.argv[2], sys.argv[3], sys.argv[4:])
        return 0
    if len(sys.argv) == 8 and sys.argv[1] == "animaciones":
        animaciones(*sys.argv[2:8])
        return 0
    print(__doc__, file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main())
