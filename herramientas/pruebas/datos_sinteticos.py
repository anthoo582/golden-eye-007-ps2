#!/usr/bin/env python3
"""Datos sinteticos con el formato real de la N64 para las pruebas de los conversores (prueba_datos.py):
bancos de audio minimos, secuencias, textos, escenarios con una sala y modelos con un nodo de grupo y
una lista de dibujo.
"""

import struct
import zlib


def comprimir(datos):
    c = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
    return b"\x11\x72" + c.compress(datos) + c.flush()


def banco(sonidos=1):
    """ALBankFile con un banco y un instrumento de `sonidos` sonidos, todos el mismo sonido ADPCM
    con libro y bucle. El juego pide los efectos por indice dentro del instrumento, asi que el banco
    de efectos necesita tantos como indices use el juego."""
    s = (0x30 + 4 * sonidos + 15) & ~15
    ctl = bytearray(s + 0xC0)
    struct.pack_into(">HHI", ctl, 0, 0x4231, 1, 0x10)
    struct.pack_into(">HHII", ctl, 0x10, 1, 0, 0, 0)
    struct.pack_into(">I", ctl, 0x1C, 0x20)
    struct.pack_into(">12Bhh", ctl, 0x20, 127, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, sonidos)
    for i in range(sonidos):
        struct.pack_into(">I", ctl, 0x30 + 4 * i, s)
    struct.pack_into(">III", ctl, s, s + 0x20, s + 0x30, s + 0x40)
    struct.pack_into(">iii", ctl, s + 0x20, 1000, 2000, 3000)
    struct.pack_into(">IIBBHII", ctl, s + 0x40, 0, 64, 0, 0, 0, s + 0x60, s + 0x90)
    struct.pack_into(">III", ctl, s + 0x60, 0, 16, 0)
    struct.pack_into(">ii", ctl, s + 0x90, 2, 1)
    return bytes(ctl), bytes(64)



def secuencia():
    datos = bytearray(0x60)
    struct.pack_into(">I", datos, 0, 0x44)
    struct.pack_into(">I", datos, 64, 96)
    # Pista 0: espera de 96 pulsos y fin de pista (meta 0x2F).
    datos[0x44:0x48] = b"\x60\xff\x2f\x00"
    return bytes(datos)


def texto():
    cadenas = [b"PRUEBA\0", b"TEXTO\0"]
    tabla = 4 * (len(cadenas) + 1)
    datos = bytearray()
    o = tabla
    for c in cadenas:
        datos += struct.pack(">I", o)
        o += len(c)
    datos += struct.pack(">I", 0)
    for c in cadenas:
        datos += c
    datos += b"\0" * ((4 - len(datos) % 4) % 4)
    return bytes(datos)


def escenario():
    """Segmento bg big-endian: una sala con vertices y lista primaria, la sala final vacia."""
    base = 0x0F000000
    vertices = b"".join(struct.pack(">hhhHhhBBBB", i, i, i, 0, 0, 0, 255, 255, 255, 255) for i in range(4))
    lista = struct.pack(">II", 0x04300040, 0x0E000000) + struct.pack(">II", 0xB8000000, 0)
    bloques = [comprimir(vertices), comprimir(lista)]
    bloques = [b + b"\0" * ((4 - len(b) % 4) % 4) for b in bloques]
    tabla_salas = 0x14
    tabla_portales = tabla_salas + 24 * 4
    visibilidad = tabla_portales + 8
    inicio = visibilidad + 8
    sala1 = (inicio, inicio + len(bloques[0]))
    vacio = inicio + len(bloques[0]) + len(bloques[1])
    datos = bytearray(vacio + 8)
    struct.pack_into(">5I", datos, 0, 0, base + tabla_salas, base + tabla_portales, base + visibilidad, 0)
    struct.pack_into(">3I3f", datos, tabla_salas + 24, base + sala1[0], base + sala1[1], 0, 0.0, 0.0, 0.0)
    struct.pack_into(">3I3f", datos, tabla_salas + 48, base + vacio, base + vacio, base + vacio, 0.0, 0.0, 0.0)
    datos[inicio:inicio + len(bloques[0])] = bloques[0]
    datos[sala1[1]:sala1[1] + len(bloques[1])] = bloques[1]
    return bytes(datos)


# Conmutador de los personajes que el juego trata como el hueco de la cabeza (MODELNODE_OPCODE_HEAD)
# y los que usa como posiciones: manos derecha e izquierda (armas) y sombrero.
CONMUTADOR_CABEZA = 4
CONMUTADORES_POSICION = (3, 5, 6)
OPCODE_CABEZA = 23
OPCODE_LISTA_COLISION = 24
VERTICES_COLISION = 4


def modelo(conmutadores, texturas, personaje=False, es_cabeza=False, objeto=False):
    """Conmutadores y texturas, un nodo de grupo con un hijo de lista de dibujo y sus datos.

    En un personaje el conmutador 4 es un nodo de cabeza (hermano de la lista), los de las manos
    y el sombrero apuntan a la lista (solo se usan como posicion) y el resto quedan vacios: el
    juego da por hecho el tipo de nodo de cada conmutador de los personajes (cabeza, gafas) y una
    lista de dibujo en su lugar le haria escribir fuera de los datos. Las cabezas (que se cuelgan
    del nodo de cabeza del cuerpo) no tienen ninguno: un nodo de cabeza en ellas cerraria un ciclo
    de padres si el cuerpo y la cabeza son el mismo archivo.

    Los objetos llevan ademas, como hijo de la lista, una lista con colision (opcode 24) de
    VERTICES_COLISION vertices: las puertas que se recortan a su caja (DOORFLAG_CLIP_TO_BBOX) leen
    ese nodo en RootNode->Child->Child, reservan sitio para sus vertices al crearse y los copian en
    cada cuadro."""
    base = 0x05000000
    raiz = 4 * conmutadores + 12 * texturas
    hijo = raiz + 24
    con_cabeza = personaje and not es_cabeza and conmutadores > CONMUTADOR_CABEZA
    cabeza = hijo + 24
    colision = cabeza + (24 if con_cabeza else 0)
    grupo = colision + (24 if objeto else 0)
    lista_registro = grupo + 0x1C
    registro_cabeza = lista_registro + 0x14
    registro_colision = registro_cabeza + (4 if con_cabeza else 0)
    vertices = registro_colision + (0x20 if objeto else 0)
    vertices_lista_colision = vertices + 16 * 3
    vertices_colision = vertices_lista_colision + 16 * VERTICES_COLISION
    usos = vertices_colision + 16 * VERTICES_COLISION
    gfx = (usos + 2 * VERTICES_COLISION) if objeto else vertices_lista_colision
    gfx += (8 - gfx % 8) % 8
    datos = bytearray(gfx + 16)
    for i in range(conmutadores):
        if not personaje:
            struct.pack_into(">I", datos, 4 * i, base + hijo)
        elif con_cabeza and i == CONMUTADOR_CABEZA:
            struct.pack_into(">I", datos, 4 * i, base + cabeza)
        elif not es_cabeza and i in CONMUTADORES_POSICION:
            struct.pack_into(">I", datos, 4 * i, base + hijo)
    for i in range(texturas):
        struct.pack_into(">IBBBBBBB", datos, 4 * conmutadores + 12 * i, i, 32, 32, 0, 0, 2, 0, 0)
    struct.pack_into(">HHIIIII", datos, raiz, 2, 0, base + grupo, 0, 0, 0, base + hijo)
    struct.pack_into(">HHIIIII", datos, hijo, 4, 0, base + lista_registro, base + raiz,
                     base + cabeza if con_cabeza else 0, 0, base + colision if objeto else 0)
    if con_cabeza:
        struct.pack_into(">HHIIIII", datos, cabeza, OPCODE_CABEZA, 0, base + registro_cabeza, base + raiz, 0,
                         base + hijo, 0)
    struct.pack_into(">fffHhhhIf", datos, grupo, 1.0, 2.0, 3.0, 0, 0, -1, -1, 0, 10.0)
    struct.pack_into(">IIIIHbx", datos, lista_registro, base + gfx, 0, 0, base + vertices, 3, 0)
    for i in range(3):
        struct.pack_into(">hhhHhhBBBB", datos, vertices + 16 * i, i, -i, i, 0, i * 32, i * 32, 255, 0, 0, 255)
    if objeto:
        struct.pack_into(">HHIIIII", datos, colision, OPCODE_LISTA_COLISION, 0, base + registro_colision,
                         base + hijo, 0, 0, 0)
        struct.pack_into(">IIIhhIIhHI", datos, registro_colision, base + gfx, 0, base + vertices_lista_colision,
                         VERTICES_COLISION, VERTICES_COLISION, base + vertices_colision, base + usos, 0, 0, 0)
        for i in range(VERTICES_COLISION):
            x, y = (i & 1) * 16, (i >> 1) * 16
            struct.pack_into(">hhhHhhBBBB", datos, vertices_lista_colision + 16 * i, x, y, 0, 0, x * 32, y * 32,
                             255, 255, 255, 255)
            struct.pack_into(">hhhhIhh", datos, vertices_colision + 16 * i, x, y, 0, i,
                             base + vertices_lista_colision + 16 * i, i, 0)
            struct.pack_into(">h", datos, usos + 2 * i, i)
    struct.pack_into(">IIII", datos, gfx, 0x04200030, 0x04000000, 0xB8000000, 0)
    return bytes(datos)
