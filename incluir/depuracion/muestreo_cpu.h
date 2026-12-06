#ifndef DEPURACION_MUESTREO_CPU_H
#define DEPURACION_MUESTREO_CPU_H

/* Perfil por muestreo del PC (solo con -DGE_PERFIL). */
#ifdef GE_PERFIL
void perfil_empezar(void);
void perfil_terminar(const char *nombre);
#endif

#endif
