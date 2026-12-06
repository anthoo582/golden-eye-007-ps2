#ifndef SISTEMA_PAQUETE_DATOS_H
#define SISTEMA_PAQUETE_DATOS_H

#include <ultra64.h>

#define NOMBRE_PAQUETE  "GE007.DAT"
#define MAGIA_PAQUETE   0x37304547u /* "GE07" */
#define VERSION_PAQUETE 1u

/* Primeros 16 bytes de GE007.DAT; los simbolos _xxxSegmentRomStart son desplazamientos desde aqui. */
typedef struct {
    u32 magia;
    u32 version;
    u32 tamanio;
    u32 reservado;
} CabeceraPaquete;

#endif
