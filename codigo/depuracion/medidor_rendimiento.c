#include <tamtypes.h>
#include <kernel.h>
#include <string.h>

#include <ultra64.h>

#include "depuracion/medidor_rendimiento.h"
#include "depuracion/registro.h"
#include "menus/menus.h"
#include "graficos/sintetizador_gs.h"
#include "graficos/estado_gbi.h"
#include "graficos/memoria_texturas.h"
#include "sistema/sistema_ps2.h"
#include "depuracion/muestreo_cpu.h"

#ifndef GE_PERFIL_INICIO
#define GE_PERFIL_INICIO 900
#endif
#ifndef GE_PERFIL_FIN
#define GE_PERFIL_FIN 2700
#endif

/* Mediciones de rendimiento. medidor_ciclos_gs alimenta al grafico de velocidad del juego (que en
 * la N64 leia los contadores del RDP) tambien en RELEASE; el resto solo existe en DEBUG y DEV. */

#define CICLOS_EE_POR_SEGUNDO 294912000u
#define RELOJ_RDP_N64         62500000u
#define MAXIMO_PASO_OCIO      4096u

u32 medidor_ciclos_gs(void)
{
    u64 c = (u64) gs_ciclos_ultimo_cuadro() * RELOJ_RDP_N64;

    return (u32) (c / CICLOS_EE_POR_SEGUNDO);
}

#ifdef GE_DEBUG

static u32 inicio[MEDIDAS_TOTAL];
static u32 acumulado[MEDIDAS_TOTAL];
static u32 profundidad[MEDIDAS_TOTAL];
static volatile u32 ciclos_ocio;
static u32 ultimo_cierre;
static ResumenRendimiento resumen;

/* Sumas del intervalo entre informes: el registro da medias, porque algunas tareas (el audio,
 * cada dos retrazos) no caen en todos los cuadros. */
static u64 suma_intervalo[MEDIDAS_TOTAL];
static u64 ciclos_intervalo;
static u64 ocio_intervalo;
static u32 maximo_intervalo;

void medidor_inicio(int medida)
{
    if (profundidad[medida]++ == 0) {
        inicio[medida] = leer_ciclos_ee();
    }
}

void medidor_fin(int medida)
{
    if (profundidad[medida] > 0 && --profundidad[medida] == 0) {
        acumulado[medida] += leer_ciclos_ee() - inicio[medida];
    }
}

void medidor_sumar(int medida, u32 ciclos)
{
    acumulado[medida] += ciclos;
}

/* Hilo de menor prioridad: solo corre cuando el resto espera. Cuenta los ciclos entre vueltas
 * seguidas; un salto grande quiere decir que otro hilo tuvo el procesador. */
void medidor_ocio(void)
{
    u32 anterior = leer_ciclos_ee();

    for (;;) {
        u32 ahora = leer_ciclos_ee();
        u32 paso = ahora - anterior;

        if (paso < MAXIMO_PASO_OCIO) {
            ciclos_ocio += paso;
        }
        anterior = ahora;
    }
}

static inline float a_ms(u32 ciclos)
{
    return (float) ciclos * (1000.0f / (float) CICLOS_EE_POR_SEGUNDO);
}

extern s32 g_StageNum;

/* Informe periodico en el registro (unos 5 segundos a 60 cuadros por segundo). */
#define CUADROS_ENTRE_INFORMES 300
#define DECIMAS(v)    (unsigned) (v), (unsigned) ((u32) ((v) * 10.0f) % 10)
#define CENTESIMAS(v) (unsigned) (v), (unsigned) ((u32) ((v) * 100.0f) % 100)

void medidor_cerrar_cuadro(void)
{
    u32 ahora = leer_ciclos_ee();
    u32 total = ahora - ultimo_cierre;
    u32 ocio = ciclos_ocio;
    int i;

    ciclos_ocio = 0;
    ultimo_cierre = ahora;
    if (total == 0) {
        return;
    }
    resumen.cuadro_ms = a_ms(total);
    resumen.fps_suavizado = resumen.fps_suavizado * 0.9f + (1000.0f / resumen.cuadro_ms) * 0.1f;
    if (resumen.cuadro_ms > resumen.cuadro_maximo_ms || resumen.cuadros % 120 == 0) {
        resumen.cuadro_maximo_ms = resumen.cuadro_ms;
    }
    for (i = 0; i < MEDIDAS_TOTAL; i++) {
        resumen.medida_ms[i] = a_ms(acumulado[i]);
        suma_intervalo[i] += acumulado[i];
        acumulado[i] = 0;
    }
    ciclos_intervalo += total;
    ocio_intervalo += (ocio < total) ? ocio : total;
    if (total > maximo_intervalo) {
        maximo_intervalo = total;
    }
#ifdef GE_DEV
    /* Un cuadro de mas de un quinto de segundo fuera de las cargas de nivel es un tiron visible
     * (y deja al audio sin consumir si el IOP estaba ocupado): se dice donde estuvo cada hilo. */
    if (total > CICLOS_EE_POR_SEGUNDO / 5 && resumen.cuadros > CUADROS_ENTRE_INFORMES) {
        u32 retrazos = (u32) (((u64) total * 60) / CICLOS_EE_POR_SEGUNDO);

        registrar("tiron: el cuadro %u tardo %u ms", (unsigned) resumen.cuadros,
                  (unsigned) (total / (CICLOS_EE_POR_SEGUNDO / 1000)));
        mostrar_muestras_pc(retrazos);
    }
#endif
    resumen.gs_ms = a_ms(gs_ciclos_ultimo_cuadro());
    resumen.carga_cpu = ocio >= total ? 0.0f : 100.0f * (float) (total - ocio) / (float) total;
    resumen.estadisticas.comandos_gbi = estadisticas_gbi.comandos;
    resumen.estadisticas.vertices = estadisticas_gbi.vertices;
    resumen.estadisticas.triangulos = estadisticas_gbi.triangulos;
    resumen.estadisticas.triangulos_descartados = estadisticas_gbi.triangulos_descartados;
    resumen.estadisticas.triangulos_gs = estadisticas_gs.triangulos;
    resumen.estadisticas.sprites_gs = estadisticas_gs.sprites;
    resumen.estadisticas.subidas_textura = estadisticas_gs.subidas;
    resumen.estadisticas.bytes_textura = estadisticas_gs.bytes_subidos;
    resumen.estadisticas.bytes_paquete_gs = estadisticas_gs.qwords_paquete * 16;
    resumen.cuadros++;
#ifdef GE_PERFIL
    if (resumen.cuadros == GE_PERFIL_INICIO) {
        perfil_empezar();
    } else if (resumen.cuadros == GE_PERFIL_FIN) {
        perfil_terminar("perfil");
    }
#endif
    if (resumen.cuadros % CUADROS_ENTRE_INFORMES == 0) {
        float media[MEDIDAS_TOTAL];
        float cuadro_medio = a_ms((u32) (ciclos_intervalo / CUADROS_ENTRE_INFORMES));
        u32 carga = (u32) (100 - (ocio_intervalo * 100) / (ciclos_intervalo ? ciclos_intervalo : 1));

        for (i = 0; i < MEDIDAS_TOTAL; i++) {
            media[i] = a_ms((u32) (suma_intervalo[i] / CUADROS_ENTRE_INFORMES));
            suma_intervalo[i] = 0;
        }
        registrar("rendimiento: cuadro %u, nivel %d, menu %d, %u.%u fps, %u.%02u ms de media (max %u.%02u)",
                  (unsigned) resumen.cuadros, (int) g_StageNum, (int) current_menu,
                  DECIMAS(cuadro_medio > 0.0f ? 1000.0f / cuadro_medio : 0.0f), CENTESIMAS(cuadro_medio),
                  CENTESIMAS(a_ms(maximo_intervalo)));
        registrar("rendimiento: logica %u.%02u, graficos %u.%02u, texturas %u.%02u, espera GS %u.%02u ms",
                  CENTESIMAS(media[MEDIDA_LOGICA]), CENTESIMAS(media[MEDIDA_GRAFICOS]),
                  CENTESIMAS(media[MEDIDA_TEXTURAS]), CENTESIMAS(media[MEDIDA_ESPERA_GS]));
        registrar("rendimiento: vertices %u.%02u, triangulos %u.%02u, lotes %u.%02u, rectangulos %u.%02u ms",
                  CENTESIMAS(media[MEDIDA_VERTICES]), CENTESIMAS(media[MEDIDA_TRIANGULOS]),
                  CENTESIMAS(media[MEDIDA_LOTES]), CENTESIMAS(media[MEDIDA_RECTANGULOS]));
        registrar("rendimiento: matrices %u.%02u, cargas TMEM %u.%02u ms", CENTESIMAS(media[MEDIDA_MATRICES]),
                  CENTESIMAS(media[MEDIDA_TMEM]));
        registrar("rendimiento: audio %u.%02u ms, GS %u.%02u ms, CPU %u%%, %u bufers de audio descartados",
                  CENTESIMAS(media[MEDIDA_AUDIO]), CENTESIMAS(resumen.gs_ms), (unsigned) carga,
                  (unsigned) audio_bufers_descartados());
        registrar("rendimiento: GBI %u comandos, %u vertices, %u triangulos (%u descartados)",
                  (unsigned) resumen.estadisticas.comandos_gbi, (unsigned) resumen.estadisticas.vertices,
                  (unsigned) resumen.estadisticas.triangulos, (unsigned) resumen.estadisticas.triangulos_descartados);
        registrar("rendimiento: GS %u triangulos, %u sprites, %u texturas (%u KB), paquete %u KB",
                  (unsigned) resumen.estadisticas.triangulos_gs, (unsigned) resumen.estadisticas.sprites_gs,
                  (unsigned) resumen.estadisticas.subidas_textura, (unsigned) (resumen.estadisticas.bytes_textura / 1024),
                  (unsigned) (resumen.estadisticas.bytes_paquete_gs / 1024));
        registrar("rendimiento: TMEM por cuadro %u cargas, %u KB con hash, %u hashes recordados, claves %u rapidas y %u "
                  "lentas, %u copias, %u desbordes",
                  (unsigned) (estadisticas_tmem.cargas / CUADROS_ENTRE_INFORMES),
                  (unsigned) (estadisticas_tmem.bytes_hash / CUADROS_ENTRE_INFORMES / 1024),
                  (unsigned) (estadisticas_tmem.hashes_recordados / CUADROS_ENTRE_INFORMES),
                  (unsigned) (estadisticas_tmem.claves_rapidas / CUADROS_ENTRE_INFORMES),
                  (unsigned) (estadisticas_tmem.claves_lentas / CUADROS_ENTRE_INFORMES),
                  (unsigned) (estadisticas_tmem.copias / CUADROS_ENTRE_INFORMES),
                  (unsigned) (estadisticas_tmem.desbordes / CUADROS_ENTRE_INFORMES));
        memset(&estadisticas_tmem, 0, sizeof(estadisticas_tmem));
        ciclos_intervalo = 0;
        ocio_intervalo = 0;
        maximo_intervalo = 0;
    }
}

const ResumenRendimiento *medidor_resumen(void)
{
    return &resumen;
}

#endif
