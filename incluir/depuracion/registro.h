#ifndef DEPURACION_REGISTRO_H
#define DEPURACION_REGISTRO_H

#include <stdarg.h>
#include <ultra64.h>

#define LINEAS_REGISTRO       16
#define LARGO_LINEA_REGISTRO  96

void registrar_lista(const char *formato, va_list args);
/* 0 es la ultima linea registrada; NULL si no hay tantas. */
const char *linea_registro(u32 indice_desde_ultima);
void rmonPrintf(const char *formato, ...);

#endif
