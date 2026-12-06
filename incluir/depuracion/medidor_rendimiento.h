#ifndef DEPURACION_MEDIDOR_RENDIMIENTO_H
#define DEPURACION_MEDIDOR_RENDIMIENTO_H

#include <ultra64.h>

/* Medidor de rendimiento (DEBUG y DEV): tiempos por subsistema medidos con el contador de
 * ciclos del EE (294.912 MHz) y estadisticas del cuadro. En RELEASE no queda codigo de medida. */

enum {
    MEDIDA_LOGICA,
    MEDIDA_GRAFICOS,
    MEDIDA_AUDIO,
    MEDIDA_ESPERA_GS,
    MEDIDA_TEXTURAS,
    MEDIDA_VERTICES,
    MEDIDA_TRIANGULOS,
    MEDIDA_TMEM,
    MEDIDA_MATRICES,
    MEDIDA_LOTES,
    MEDIDA_RECTANGULOS,
    MEDIDAS_TOTAL
};

/* Copia, al cerrar el cuadro, de los contadores del interprete GBI y del GS. */
typedef struct {
    u32 comandos_gbi;
    u32 vertices;
    u32 triangulos;
    u32 triangulos_descartados;
    u32 triangulos_gs;
    u32 sprites_gs;
    u32 subidas_textura;
    u32 bytes_textura;
    u32 bytes_paquete_gs;
} EstadisticasCuadro;

static inline u32 leer_ciclos_ee(void)
{
    u32 c;

    __asm__ __volatile__("mfc0 %0, $9" : "=r"(c));
    return c;
}

typedef struct {
    float cuadro_ms;
    float cuadro_maximo_ms;
    float fps_suavizado;
    float medida_ms[MEDIDAS_TOTAL];
    float gs_ms;
    float carga_cpu;            /* porcentaje del EE ocupado */
    u32 cuadros;
    EstadisticasCuadro estadisticas;
} ResumenRendimiento;

#ifdef GE_DEBUG
void medidor_inicio(int medida);
void medidor_fin(int medida);
void medidor_sumar(int medida, u32 ciclos);
void medidor_cerrar_cuadro(void);
void medidor_ocio(void);
const ResumenRendimiento *medidor_resumen(void);

/* Panel en pantalla (depuracion/panel_rendimiento.c), se alterna con L3 + R3. */
void panel_rendimiento_inicializar(void);
void panel_rendimiento_dibujar(void);
#define MEDIR_INICIO(m) medidor_inicio(m)
#define MEDIR_FIN(m)    medidor_fin(m)
#else
#define MEDIR_INICIO(m) ((void) 0)
#define MEDIR_FIN(m)    ((void) 0)
#endif

u32 medidor_ciclos_gs(void);

#endif
