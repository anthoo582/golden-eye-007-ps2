#!/usr/bin/env python3
"""Pruebas en el PC de las herramientas de datos (sin ROM ni compilador de la PS2).

Uso: python3 herramientas/pruebas/prueba_datos.py
"""

import os
import struct
import subprocess
import sys
import tempfile
import zlib

RAIZ = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(RAIZ, "herramientas"))
sys.path.insert(0, os.path.join(RAIZ, "herramientas", "pruebas"))

import comprimir_1172  # noqa: E402
import convertir_ai_print  # noqa: E402
import convertir_audio  # noqa: E402
import convertir_binarios  # noqa: E402
import convertir_colisiones  # noqa: E402
import convertir_escenario  # noqa: E402
import convertir_modelo  # noqa: E402
import datos_sinteticos  # noqa: E402

fallos = 0


def comprobar(condicion, mensaje):
    global fallos
    if not condicion:
        print("FALLO: " + mensaje)
        fallos += 1


def inflar(datos):
    comprobar(datos[:2] == b"\x11\x72", "falta la cabecera 1172")
    d = zlib.decompressobj(-15)
    return d.decompress(datos[2:]) + d.flush()


def prueba_1172():
    original = bytes(range(256)) * 37
    comprobar(inflar(comprimir_1172.comprimir(original)) == original, "1172 no reproduce los datos")


def prueba_binarios():
    demo = bytearray(0xE8 + 4)
    struct.pack_into(">QQi", demo, 0, 0x0102030405060708, 9, 21)
    struct.pack_into(">H", demo, 0x28, 0xABCD)
    struct.pack_into(">i", demo, 0x7C, 123456)
    salida = convertir_binarios.demo(bytearray(demo))
    comprobar(struct.unpack_from("<Q", salida, 0)[0] == 0x0102030405060708, "demo: semilla")
    comprobar(struct.unpack_from("<i", salida, 0x10)[0] == 21, "demo: nivel")
    comprobar(struct.unpack_from("<H", salida, 0x28)[0] == 0xABCD, "demo: opciones")
    comprobar(struct.unpack_from("<i", salida, 0x7C)[0] == 123456, "demo: tiempo")
    rle = convertir_binarios.rle(bytearray(struct.pack(">HH", 320, 240) + b"\x01\x02"))
    comprobar(struct.unpack_from("<HH", rle, 0) == (320, 240) and rle[4:] == b"\x01\x02", "rle")
    texto = convertir_binarios.texto(bytearray(datos_sinteticos.texto()))
    a, b, c = struct.unpack_from("<III", texto, 0)
    comprobar((a, c) == (12, 0) and texto[a:a + 7] == b"PRUEBA\0" and texto[b:b + 6] == b"TEXTO\0", "texto")


def prueba_audio():
    ctl, tbl = datos_sinteticos.banco()
    banco = convertir_audio.Banco(ctl)
    salida = banco.convertir()
    comprobar(struct.unpack_from("<H", salida, 0)[0] == 0x4231, "banco: revision")
    comprobar(struct.unpack_from("<I", salida, 4)[0] == 0x10, "banco: desplazamiento del banco")
    comprobar(struct.unpack_from("<i", salida, 0x60)[0] == 1000, "banco: envolvente")
    comprobar(struct.unpack_from("<ii", salida, 0xD0) == (2, 1), "banco: libro")
    comprobar(salida[0x20] == 127 and salida[0x21] == 64, "banco: bytes del instrumento")
    # Varios sonidos que comparten las mismas estructuras: se giran una sola vez.
    salida = convertir_audio.Banco(datos_sinteticos.banco(3)[0]).convertir()
    comprobar(struct.unpack_from("<hIII", salida, 0x2E) == (3, 0x40, 0x40, 0x40), "banco: sonidos compartidos")
    comprobar(struct.unpack_from("<i", salida, 0x60)[0] == 1000, "banco: envolvente compartida")
    secuencia = convertir_audio.convertir_secuencia(datos_sinteticos.secuencia())
    comprobar(struct.unpack_from("<I", secuencia, 0)[0] == 0x44, "secuencia: pista 0")
    comprobar(secuencia[0x44:0x48] == b"\x60\xff\x2f\x00", "secuencia: datos byte a byte")


def prueba_colisiones():
    camino = os.path.join(RAIZ, "recursos", "colisiones", "Tbg_dam_all_p_stanZ.c")
    with open(camino, encoding="latin-1") as f:
        texto = f.read()
    salida = convertir_colisiones.convertir(texto)
    comprobar(salida.count("{ .half = ") == 2 * texto.count("StandTile tile_") - 2, "colisiones: casillas")
    comprobar("extern StandTile tile_0;" in salida, "colisiones: declaracion adelantada")
    comprobar("{ .half = (s16) 0x0fff },\n    { .half = (s16) 0x4013 }" in salida, "colisiones: tile_0")


def prueba_escenario():
    n64 = datos_sinteticos.escenario()
    ee = convertir_escenario.convertir(n64)
    comprobar(len(ee) % 16 == 0, "escenario: tamanio")
    salas = struct.unpack_from("<I", ee, 4)[0] - convertir_escenario.BASE
    vertices = struct.unpack_from("<I", ee, salas + 24)[0] - convertir_escenario.BASE
    lista = struct.unpack_from("<I", ee, salas + 28)[0] - convertir_escenario.BASE
    v = inflar(ee[vertices:])
    comprobar(struct.unpack_from("<hhhHhhBBBB", v, 16) == (1, 1, 1, 0, 0, 0, 255, 255, 255, 255), "escenario: vertice")
    g = inflar(ee[lista:])
    comprobar(struct.unpack_from("<IIII", g, 0) == (0x04300040, 0x0E000000, 0xB8000000, 0), "escenario: lista")


def prueba_modelo():
    n64 = datos_sinteticos.modelo(2, 3)
    ee = convertir_modelo.Modelo(n64, "sintetico").convertir(2, 3)
    raiz = 4 * 2 + 12 * 3
    comprobar(struct.unpack_from("<I", ee, 0)[0] == 0x05000000 + raiz + 24, "modelo: conmutador")
    comprobar(struct.unpack_from("<IBB", ee, 8 + 12)[0:3] == (1, 32, 32), "modelo: textura")
    comprobar(struct.unpack_from("<H", ee, raiz)[0] == 2, "modelo: opcode")
    grupo = struct.unpack_from("<I", ee, raiz + 4)[0] - 0x05000000
    comprobar(struct.unpack_from("<fff", ee, grupo) == (1.0, 2.0, 3.0), "modelo: origen del grupo")
    comprobar(struct.unpack_from("<f", ee, grupo + 0x18)[0] == 10.0, "modelo: radio del grupo")
    registro = grupo + 0x1C
    vertices = struct.unpack_from("<I", ee, registro + 0xC)[0] - 0x05000000
    comprobar(struct.unpack_from("<H", ee, registro + 0x10)[0] == 3, "modelo: numero de vertices")
    comprobar(struct.unpack_from("<hhhHhhBBBB", ee, vertices + 16) == (1, -1, 1, 0, 32, 32, 255, 0, 0, 255),
              "modelo: vertice")
    gfx = struct.unpack_from("<I", ee, registro)[0] - 0x05000000
    comprobar(struct.unpack_from("<II", ee, gfx) == (0x04200030, 0x04000000), "modelo: lista de dibujo")


def prueba_modelo_personaje():
    n64 = datos_sinteticos.modelo(6, 1, personaje=True)
    ee = convertir_modelo.Modelo(n64, "personaje").convertir(6, 1)
    conmutadores = struct.unpack_from("<6I", ee, 0)
    raiz = 4 * 6 + 12
    hijo = struct.unpack_from("<I", ee, raiz + 0x14)[0] - 0x05000000
    comprobar(conmutadores[:3] == (0, 0, 0), "personaje: conmutadores vacios")
    comprobar(conmutadores[3] == conmutadores[5] == 0x05000000 + hijo, "personaje: manos en la lista")
    cabeza = conmutadores[4] - 0x05000000
    comprobar(struct.unpack_from("<H", ee, cabeza)[0] == 23, "personaje: nodo de cabeza")
    comprobar(struct.unpack_from("<I", ee, hijo + 0xC)[0] == conmutadores[4], "personaje: cabeza hermana de la lista")
    comprobar(struct.unpack_from("<I", ee, cabeza + 8)[0] == 0x05000000 + raiz, "personaje: padre de la cabeza")


def prueba_modelo_objeto():
    n64 = datos_sinteticos.modelo(1, 1, objeto=True)
    ee = convertir_modelo.Modelo(n64, "objeto").convertir(1, 1)
    raiz = 4 + 12
    hijo = struct.unpack_from("<I", ee, raiz + 0x14)[0] - 0x05000000
    nieto = struct.unpack_from("<I", ee, hijo + 0x14)[0] - 0x05000000
    comprobar(struct.unpack_from("<H", ee, nieto)[0] == 24, "objeto: lista con colision")
    comprobar(struct.unpack_from("<I", ee, nieto + 8)[0] == 0x05000000 + hijo, "objeto: padre de la colision")
    registro = struct.unpack_from("<I", ee, nieto + 4)[0] - 0x05000000
    primaria, _, vertices, cantidad, cantidad_colision, colision, usos = struct.unpack_from("<IIIhhII", ee, registro)
    comprobar((cantidad, cantidad_colision) == (4, 4), "objeto: numero de vertices de la colision")
    comprobar(struct.unpack_from("<II", ee, primaria - 0x05000000) == (0x04200030, 0x04000000),
              "objeto: lista de la colision")
    comprobar(struct.unpack_from("<hhh", ee, vertices - 0x05000000 + 16 * 3) == (16, 16, 0),
              "objeto: vertice de la colision")
    comprobar(struct.unpack_from("<hhhhI", ee, colision - 0x05000000 + 16 * 2) == (0, 16, 0, 2, vertices + 32),
              "objeto: vertice de colision enlazado")
    comprobar(struct.unpack_from("<4h", ee, usos - 0x05000000) == (0, 1, 2, 3), "objeto: usos de puntos")


def prueba_configuracion():
    texto = ("PadRecord padlist[];\nextern s32 ya[];\nstatic u8 propio[];\nchar *padnames[];\n"
             "stagesetup UsetupZ = { &padlist };\nPadRecord padlist[] = { 0 };\n")
    salida = convertir_ai_print.declaraciones_externas(texto)
    comprobar(salida.startswith("extern PadRecord padlist[];\nextern s32 ya[];\nstatic u8 propio[];\n"
                                "extern char *padnames[];\n"), "configuracion: declaraciones adelantadas")
    comprobar("\nPadRecord padlist[] = { 0 };" in salida, "configuracion: definiciones intactas")
    ia = convertir_ai_print.convertir('u8 ai_0[] = { PRINT("a\\n") };\n')
    comprobar("AI_PRINT,'a','\\n','\\0'," in ia, "configuracion: PRINT")


def prueba_datos_be():
    with tempfile.TemporaryDirectory() as tmp:
        argumentos = [sys.executable, os.path.join(RAIZ, "herramientas", "convertir_datos_be.py"), "animaciones"]
        argumentos += [os.path.join(RAIZ, "recursos", "animaciones", n) for n in
                       ("animationtable_entries.c", "animationtable_data.c", "animationtable_entries.h",
                        "animationtable_data.h")]
        argumentos += [os.path.join(tmp, "e.c"), os.path.join(tmp, "d.c")]
        r = subprocess.run(argumentos, capture_output=True, text=True)
        comprobar(r.returncode == 0, "animaciones: " + r.stderr.strip())
        if r.returncode == 0:
            with open(os.path.join(tmp, "d.c")) as f:
                texto = f.read()
            comprobar("u32 ANIM_DATA_idle[74] =\n{\n    0x00000000,0x000c00a3," in texto, "animaciones: cabecera de idle")


def main():
    for prueba in (prueba_1172, prueba_binarios, prueba_audio, prueba_colisiones, prueba_escenario, prueba_modelo,
                   prueba_modelo_objeto, prueba_modelo_personaje, prueba_configuracion, prueba_datos_be):
        try:
            prueba()
        except SystemExit as e:
            comprobar(False, "%s: %s" % (prueba.__name__, e))
    print("prueba_datos: %s" % ("FALLOS" if fallos else "bien"))
    return 1 if fallos else 0


if __name__ == "__main__":
    sys.exit(main())
