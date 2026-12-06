#!/usr/bin/env python3
"""Convierte PRINT("texto") de las listas de IA en AI_PRINT,'t','e','x','t','o','\\0',

Equivale a la expresion sed del build original: el comando de IA guarda el texto como bytes
dentro de la lista, sin terminar en una cadena de C.

Con --declaraciones-externas las declaraciones adelantadas de arreglos sin tamanio pasan a extern.
Sin extern son definiciones provisionales y GCC (-fno-toplevel-reorder) coloca cada arreglo donde
se declaro por primera vez, delante de la cabecera stagesetup que el juego lee en el offset 0.
    python3 herramientas/convertir_ai_print.py [--declaraciones-externas] entrada.c > salida.c
"""
import re
import sys

RE_PRINT = re.compile(r'(?<![A-Za-z0-9_])PRINT\(\s*"((?:[^"\\]|\\.)*)"\s*\)')
RE_DECLARACION = re.compile(r'^(?!extern\b|static\b|typedef\b)([A-Za-z_][A-Za-z0-9_]*(?:\s+[A-Za-z_][A-Za-z0-9_]*)*'
                            r'[\s\*]+[A-Za-z_][A-Za-z0-9_]*\s*\[\s*\]\s*;)', re.M)


def a_caracteres(cadena):
    salida = []
    i = 0
    while i < len(cadena):
        c = cadena[i]
        if c == "\\" and i + 1 < len(cadena):
            salida.append("'\\%s'" % cadena[i + 1])
            i += 2
            continue
        if c == "'":
            salida.append("'\\''")
        else:
            salida.append("'%s'" % c)
        i += 1
    salida.append("'\\0'")
    return "AI_PRINT," + ",".join(salida) + ","


def convertir(texto):
    resultado = []
    for linea in texto.splitlines(keepends=True):
        codigo, sep, comentario = linea.partition("//")
        partes = re.split(r'(/\*.*?\*/)', codigo)
        for i in range(0, len(partes), 2):
            partes[i] = RE_PRINT.sub(lambda m: a_caracteres(m.group(1)), partes[i])
        resultado.append("".join(partes) + sep + comentario)
    return "".join(resultado)


def declaraciones_externas(texto):
    return RE_DECLARACION.sub(r"extern \1", texto)


def main():
    argumentos = sys.argv[1:]
    externas = "--declaraciones-externas" in argumentos
    argumentos = [a for a in argumentos if a != "--declaraciones-externas"]
    with open(argumentos[0], encoding="utf-8", errors="surrogateescape") as f:
        texto = f.read()
    texto = convertir(texto)
    if externas:
        texto = declaraciones_externas(texto)
    sys.stdout.write('#line 1 "%s"\n' % argumentos[0])
    sys.stdout.write(texto)


if __name__ == "__main__":
    main()
