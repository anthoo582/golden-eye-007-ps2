#!/usr/bin/env python3
"""Crea la imagen ISO9660 del juego para OPL (USB, HDD, SMB) y PCSX2.

Uso: crear_iso.py ELF GE007.DAT salida.iso [ID_JUEGO [EXTRA...]]

Contenido del disco (nivel 1 de ISO9660, nombres en mayusculas con ';1'):
  SYSTEM.CNF    BOOT2 = cdrom0:\\SLUS_999.07;1, VER = 1.00, VMODE = NTSC
  SLUS_999.07   el ELF del juego
  EXTRA...      archivos opcionales (las ISO de prueba de DEV llevan ARGS.TXT y MANDO.TXT)
  GE007.DAT     el paquete de datos
Los archivos van en sectores consecutivos de 2048 bytes; el paquete queda al final para que el
cargador lo lea en orden.
"""

import os
import struct
import sys
import time

SECTOR = 2048
SECTOR_DESCRIPTOR = 16


def ambos16(v):
    return struct.pack("<H", v) + struct.pack(">H", v)


def ambos32(v):
    return struct.pack("<I", v) + struct.pack(">I", v)


def fecha_registro(t):
    return struct.pack("7B", t.tm_year - 1900, t.tm_mon, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, 0)


def fecha_volumen(t):
    texto = time.strftime("%Y%m%d%H%M%S", t) + "00"
    return texto.encode("ascii") + b"\x00"


def registro_directorio(nombre, sector, tamanio, es_directorio, t):
    identificador = nombre if isinstance(nombre, bytes) else nombre.encode("ascii")
    longitud = 33 + len(identificador)
    if longitud % 2:
        longitud += 1
    datos = struct.pack("BB", longitud, 0)
    datos += ambos32(sector)
    datos += ambos32(tamanio)
    datos += fecha_registro(t)
    datos += struct.pack("B", 0x02 if es_directorio else 0x00)
    datos += struct.pack("BB", 0, 0)
    datos += ambos16(1)
    datos += struct.pack("B", len(identificador)) + identificador
    datos += b"\x00" * (longitud - len(datos))
    return datos


def texto_fijo(texto, largo):
    return texto.encode("ascii").ljust(largo, b" ")[:largo]


def sectores(bytes_):
    return (bytes_ + SECTOR - 1) // SECTOR


def crear_iso(elf, paquete, salida, id_juego, extras=()):
    t = time.gmtime()
    with open(elf, "rb") as f:
        datos_elf = f.read()
    tamanio_paquete = os.path.getsize(paquete)
    system_cnf = ("BOOT2 = cdrom0:\\%s;1\r\nVER = 1.00\r\nVMODE = NTSC\r\n" % id_juego).encode("ascii")

    sector_tabla_l = 18
    sector_tabla_m = 19
    sector_raiz = 20
    sector_cnf = 21
    sector_elf = sector_cnf + sectores(len(system_cnf))
    siguiente = sector_elf + sectores(len(datos_elf))
    datos_extras = []
    for camino in extras:
        with open(camino, "rb") as f:
            datos = f.read()
        datos_extras.append((os.path.basename(camino).upper() + ";1", siguiente, datos))
        siguiente += sectores(len(datos))
    sector_paquete = siguiente
    total = sector_paquete + sectores(tamanio_paquete)

    archivos = [
        ("GE007.DAT;1", sector_paquete, tamanio_paquete),
        (id_juego + ";1", sector_elf, len(datos_elf)),
        ("SYSTEM.CNF;1", sector_cnf, len(system_cnf)),
    ] + [(nombre, sector, len(datos)) for nombre, sector, datos in datos_extras]
    archivos.sort(key=lambda a: a[0])
    raiz = registro_directorio(b"\x00", sector_raiz, SECTOR, True, t)
    raiz += registro_directorio(b"\x01", sector_raiz, SECTOR, True, t)
    for nombre, sector, tamanio in archivos:
        raiz += registro_directorio(nombre, sector, tamanio, False, t)
    if len(raiz) > SECTOR:
        raise SystemExit("crear_iso: el directorio raiz no cabe en un sector")

    tabla_l = struct.pack("<BBIH", 1, 0, sector_raiz, 1) + b"\x00\x00"
    tabla_m = struct.pack(">BBIH", 1, 0, sector_raiz, 1) + b"\x00\x00"

    pvd = struct.pack("B", 1) + b"CD001" + struct.pack("BB", 1, 0)
    pvd += texto_fijo("PLAYSTATION", 32)
    pvd += texto_fijo("GOLDENEYE007", 32)
    pvd += b"\x00" * 8
    pvd += ambos32(total)
    pvd += b"\x00" * 32
    pvd += ambos16(1) + ambos16(1) + ambos16(SECTOR)
    pvd += ambos32(len(tabla_l))
    pvd += struct.pack("<I", sector_tabla_l) + struct.pack("<I", 0)
    pvd += struct.pack(">I", sector_tabla_m) + struct.pack(">I", 0)
    pvd += registro_directorio(b"\x00", sector_raiz, SECTOR, True, t)[:34]
    pvd += texto_fijo("", 128) + texto_fijo("", 128) + texto_fijo("", 128) + texto_fijo("GE007 PS2", 128)
    pvd += texto_fijo("", 37) * 3
    pvd += fecha_volumen(t) * 2 + b"0000000000000000\x00" * 2
    pvd += struct.pack("BB", 1, 0)
    pvd = pvd.ljust(SECTOR, b"\x00")
    terminador = (struct.pack("B", 255) + b"CD001" + struct.pack("B", 1)).ljust(SECTOR, b"\x00")

    with open(salida, "wb") as iso:
        iso.write(b"\x00" * SECTOR * SECTOR_DESCRIPTOR)
        iso.write(pvd)
        iso.write(terminador)
        iso.write(tabla_l.ljust(SECTOR, b"\x00"))
        iso.write(tabla_m.ljust(SECTOR, b"\x00"))
        iso.write(raiz.ljust(SECTOR, b"\x00"))
        iso.write(system_cnf.ljust(sectores(len(system_cnf)) * SECTOR, b"\x00"))
        iso.write(datos_elf.ljust(sectores(len(datos_elf)) * SECTOR, b"\x00"))
        for _, _, datos in datos_extras:
            iso.write(datos.ljust(sectores(len(datos)) * SECTOR, b"\x00"))
        with open(paquete, "rb") as f:
            while True:
                trozo = f.read(1 << 20)
                if not trozo:
                    break
                iso.write(trozo)
        relleno = sectores(tamanio_paquete) * SECTOR - tamanio_paquete
        iso.write(b"\x00" * relleno)
    return total


def main():
    if len(sys.argv) < 4:
        print(__doc__, file=sys.stderr)
        return 1
    id_juego = sys.argv[4] if len(sys.argv) >= 5 else "SLUS_999.07"
    total = crear_iso(sys.argv[1], sys.argv[2], sys.argv[3], id_juego, sys.argv[5:])
    print("crear_iso: %s (%d sectores)" % (sys.argv[3], total))
    return 0


if __name__ == "__main__":
    sys.exit(main())
