#!/usr/bin/env python3
"""Resume un perfil por muestreo (host:perfil.bin de make DEV=1 EXTRA_DEFINES=-DGE_PERFIL).

Uso: perfil.py perfil.bin goldeneye.elf [cantidad] [funcion...]

Lista las funciones con mas muestras (con nm del toolchain de la PS2), el reparto por hilo y, para
las funciones nombradas (o memcpy, memset y la doble precision por software si no se nombra
ninguna), desde que funciones se las llama (por el RA guardado en cada muestra).
"""

import bisect
import os
import struct
import subprocess
import sys

NM = os.environ.get("NM", "mips64r5900el-ps2-elf-nm")
HOJAS = ("memcpy", "memset", "memcmp", "memmove", "__muldf3", "__adddf3", "__subdf3", "__divdf3", "__extendsfdf2",
         "__truncdfsf2", "__floatsidf", "__fixdfsi", "__pack_d", "__unpack_d", "_fpadd_parts", "__fpcmp_parts_d",
         "__ltdf2", "__gtdf2", "__gedf2", "__ledf2", "__eqdf2", "__nedf2")


def leer_perfil(camino):
    with open(camino, "rb") as f:
        datos = f.read()
    magia, total, con_pares, fuera, desplazamiento, base, usados, hilos = struct.unpack_from("<4s7I", datos, 0)
    if magia not in (b"GEPF", b"GEP2"):
        raise SystemExit("perfil.py: %s no es un perfil" % camino)
    pos = 32
    por_hilo = struct.unpack_from("<%dI" % hilos, datos, pos)
    pos += 4 * hilos
    trozos = []
    for _ in range(usados):
        indice, veces = struct.unpack_from("<II", datos, pos)
        pos += 8
        trozos.append((base + (indice << desplazamiento), veces))
    pares = []
    if magia == b"GEP2":
        for _ in range(con_pares):
            pares.append(struct.unpack_from("<III", datos, pos))
            pos += 12
    return total, fuera, por_hilo, trozos, pares


def leer_simbolos(elf):
    salida = subprocess.run([NM, "-n", "--defined-only", elf], capture_output=True, text=True, check=True).stdout
    direcciones = []
    nombres = []
    for linea in salida.splitlines():
        partes = linea.split()
        # Las etiquetas locales ($L12) de las funciones en ensamblador no son funciones.
        if len(partes) == 3 and partes[1] in "TtW" and not partes[2].startswith("$"):
            direcciones.append(int(partes[0], 16))
            nombres.append(partes[2])
    return direcciones, nombres


def main():
    if len(sys.argv) < 3:
        print(__doc__, file=sys.stderr)
        return 1
    cantidad = int(sys.argv[3]) if len(sys.argv) > 3 else 40
    pedidas = sys.argv[4:] or HOJAS
    total, fuera, por_hilo, trozos, pares = leer_perfil(sys.argv[1])
    direcciones, nombres = leer_simbolos(sys.argv[2])

    def funcion(direccion):
        i = bisect.bisect_right(direcciones, direccion) - 1
        return nombres[i] if i >= 0 else "?"

    # Los pares guardan el PC exacto: con trozos de 16 bytes el comienzo de una funcion no alineada
    # contaria para la anterior (y las muestras se juntan al comienzo de los bloques).
    funciones = {}
    if pares and sum(v for _, _, v in pares) >= 0.98 * total:
        for pc, _, veces in pares:
            nombre = funcion(pc)
            funciones[nombre] = funciones.get(nombre, 0) + veces
    else:
        for direccion, veces in trozos:
            nombre = funcion(direccion)
            funciones[nombre] = funciones.get(nombre, 0) + veces
    total = max(total, 1)
    print("muestras %d, fuera del codigo %d" % (total, fuera))
    print("hilos: " + ", ".join("%d=%.1f%%" % (h, 100.0 * v / total) for h, v in enumerate(por_hilo) if v))
    acumulado = 0
    for nombre, veces in sorted(funciones.items(), key=lambda x: -x[1])[:cantidad]:
        acumulado += veces
        print("%6.2f%% %6.2f%%  %s" % (100.0 * veces / total, 100.0 * acumulado / total, nombre))
    if pares:
        llamadores = {}
        for pc, ra, veces in pares:
            hoja = funcion(pc)
            if hoja in pedidas:
                destino = llamadores.setdefault(hoja, {})
                quien = funcion(ra - 8)
                destino[quien] = destino.get(quien, 0) + veces
        for hoja in sorted(llamadores, key=lambda h: -funciones.get(h, 0)):
            print("llamadas a %s (%.2f%%):" % (hoja, 100.0 * funciones.get(hoja, 0) / total))
            for quien, veces in sorted(llamadores[hoja].items(), key=lambda x: -x[1])[:8]:
                print("    %6.2f%%  %s" % (100.0 * veces / total, quien))
    return 0


if __name__ == "__main__":
    sys.exit(main())
