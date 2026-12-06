#ifndef OBJETOS_ORDEN_DEFINICIONES_H
#define OBJETOS_ORDEN_DEFINICIONES_H

#include <ultra64.h>

/* Reordena en el sitio las palabras de las definiciones de props de un archivo de configuracion
 * de nivel recien cargado (orden de campos de la N64 -> estructuras del EE). Se llama una vez por
 * carga, antes de recorrer la lista. */
void definiciones_props_a_orden_ee(u32 *definiciones);

#endif
