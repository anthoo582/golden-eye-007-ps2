#ifndef SISTEMA_SISTEMA_PS2_H
#define SISTEMA_SISTEMA_PS2_H

#include <ultra64.h>

/* Capa que reemplaza el hardware de la N64 (CPU, VI, PI, SI, AI, RSP) con el de la PS2. */

/* Arranque e IOP */
int cargar_modulo_iop(const char *camino);
int ejecutar_modulo_iop(const char *nombre, void *irx, u32 tamanio);
const char *camino_arranque(void);
int bios_de_sony(void);

/* Argumentos del ELF como linea de comandos del juego (argumentos_ps2.c). */
void guardar_argumentos(int argc, char *argv[]);
int leer_palabra_argumentos(u32 direccion, u32 *valor);

/* Hilos y colas de mensajes (hilos.c) */
void inicializar_hilos(void);
int prioridad_ee(OSPri prioridad);
void enviar_evento_sistema(OSEvent evento);
OSThread *hilo_actual(void);

/* Tiempo (reloj.c): el contador de la N64 corre a 46.875 MHz */
u64 tiempo_actual(void);
void inicializar_reloj(void);

/* Retrazo vertical y temporizadores (retrazo_vertical.c) */
void inicializar_retrazo(void);
u32 contador_vblank(void);
void avanzar_temporizadores(void);

/* Paquete de datos GE007.DAT, la "ROM" del juego (paquete_datos.c) */
extern u8 __paquete_inicio[];
extern u8 __paquete_fin_maximo[];
int inicializar_paquete_datos(void);
void esperar_paquete_datos(u32 desplazamiento, u32 tamanio);
u32 tamanio_paquete_datos(void);

/* Tareas del RSP (tareas_rsp.c) */
void ejecutar_tarea_graficos(OSTask *tarea);
void ejecutar_tarea_audio(OSTask *tarea);

/* Mandos, memory card y audio */
void inicializar_mandos(void);
void inicializar_memory_card(void);
void inicializar_salida_audio(void);
u32 audio_bufers_descartados(void);

/* Registro y fallos (depuracion/registro.c, depuracion/pantalla_fallo_ps2.c) */
void registrar(const char *formato, ...) __attribute__((format(printf, 1, 2)));
#ifdef GE_DEV
void mostrar_hilos(void);
void mostrar_muestras_pc(u32 retrazos);
#endif
void detener_por_error(const char *mensaje) __attribute__((noreturn));
void inicializar_depuracion(void);

#endif
