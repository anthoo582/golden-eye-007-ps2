#ifndef GRAFICOS_MEMORIA_TEXTURAS_H
#define GRAFICOS_MEMORIA_TEXTURAS_H

#include <ultra64.h>

/* TMEM del RDP (4 KB) y descriptores de tile. Las cargas copian los texeles de la RAM igual que
 * el RDP (con el intercambio de palabras de las lineas impares), pero solo cuando hace falta: se
 * anotan con una firma y se copian al decodificar una textura nueva o al terminar la tarea. Las
 * texturas se decodifican desde la TMEM a formatos del GS solo cuando cambian. */

#define BYTES_TMEM 4096

typedef struct {
    u8 formato;      /* G_IM_FMT_* */
    u8 tamanio;      /* G_IM_SIZ_* */
    u16 linea;       /* palabras de 64 bits por fila */
    u16 tmem;        /* direccion en palabras de 64 bits */
    u8 paleta;
    u8 cmt, cms;     /* G_TX_MIRROR | G_TX_CLAMP */
    u8 maskt, masks;
    u8 shiftt, shifts;
    u16 uls, ult, lrs, lrt; /* 10.2 */
} Tile;

typedef struct {
    u8 formato;
    u8 tamanio;
    u16 ancho;
    u32 direccion;
} ImagenTextura;

typedef struct {
    u8 tmem[BYTES_TMEM] __attribute__((aligned(16)));
    Tile tiles[8];
    ImagenTextura imagen;
    u32 version_tmem;   /* cambia con cada carga */
} EstadoTmem;

extern EstadoTmem estado_tmem;

/* Texeles entre dos coordenadas 10.2 del tile (ambos extremos incluidos). */
static inline u32 texeles_tile(u16 inicio, u16 fin)
{
    return (fin >= inicio) ? (((u32) (fin - inicio)) >> 2) + 1 : 1;
}

void tmem_reiniciar(void);
void tmem_cargar_bloque(int tile, u32 uls, u32 ult, u32 lrs, u32 dxt);
void tmem_cargar_tile(int tile, u32 uls, u32 ult, u32 lrs, u32 lrt);
void tmem_cargar_tlut(int tile, u32 uls, u32 ult, u32 lrs, u32 lrt);
/* Copia a estado_tmem.tmem las cargas pendientes (la decodificacion lo hace sola). */
void tmem_materializar(void);
/* Al terminar una tarea de graficos: la siguiente puede usar lo que quedo en la TMEM. */
void tmem_terminar_tarea(void);
/* Comprueba en el EE que las sumas con MMI dan lo mismo que las de C (DEV). */
void tmem_autoprueba(void);

/* Contadores acumulados (el medidor los lee y los pone a cero en cada informe). */
typedef struct {
    u32 cargas;
    u32 bytes_hash;
    u32 hashes_recordados;
    u32 claves_rapidas;
    u32 claves_lentas;
    u32 copias;
    u32 desbordes;
} EstadisticasTmem;

extern EstadisticasTmem estadisticas_tmem;

/* Codigos de PSM del GS (los mismos de gs_psm.h); se repiten para poder probar el modulo en el PC
 * y no mezclar las definiciones distintas de gsKit y de ps2sdk. */
#define PSM_TEX_CT32 0x00
#define PSM_TEX_CT16 0x02
#define PSM_TEX_T8   0x13
#define PSM_TEX_T4   0x14

/* Formato del GS de una textura del N64 */
typedef struct {
    u32 psm;         /* GS_PSM_CT32, CT16, T8 o T4 */
    u32 ancho_log2;
    u32 alto_log2;
    u32 ancho;       /* potencia de dos, al menos 8 */
    u32 alto;
    u32 ancho_bufer; /* TBW en unidades de 64 texeles */
    u32 clut;        /* 0 sin paleta, 16 o 256 entradas */
    int paleta_fija; /* rampas de I/IA: CLUT fija en la VRAM */
    u32 indice_paleta_fija;
    int espejo_s, espejo_t;
    int blanca;      /* RGB blanco y solo el alfa de la textura (CT32) */
    u32 paleta_cubierta; /* entradas de la paleta que respalda la clave (PALETA_COMPLETA: todas) */
} FormatoTexturaGs;

#define PALETA_COMPLETA 0xFFFFu

/* Clave de la textura que usa el tile (formato, tile y contenido de la TMEM). La variante blanca
 * sirve a los combinadores que solo toman el alfa de la textura. Si la textura sale de cargas
 * intactas la clave es la de sus firmas; en una CI, la de la carga que empieza la paleta, que
 * respalda paleta_cubierta entradas. tmem_clave_contenido hace siempre la clave por contenido. */
u64 tmem_clave_textura(int tile, int tlut_ia16, int blanca, FormatoTexturaGs *formato);
u64 tmem_clave_contenido(int tile, int tlut_ia16, int blanca, FormatoTexturaGs *formato);

/* Decodifica al bufer (datos de texeles y, si hace falta, paleta CT32 aparte). En una CI deja en
 * tmem_paleta_usada el mayor indice de los texeles mas uno. */
u32 tmem_bytes_textura(const FormatoTexturaGs *formato);
void tmem_decodificar(int tile, int tlut_ia16, const FormatoTexturaGs *formato, u8 *texeles, u32 *paleta);
extern u32 tmem_paleta_usada;

/* Paletas fijas para I4, IA4, I8 e IA8 (indices de la rampa en la VRAM) y sus variantes blancas. */
enum {
    PALETA_I4,
    PALETA_IA4,
    PALETA_I8,
    PALETA_IA8,
    PALETA_I4_BLANCA,
    PALETA_IA4_BLANCA,
    PALETA_I8_BLANCA,
    PALETA_IA8_BLANCA,
    PALETAS_FIJAS
};
#define PALETA_DESPLAZAMIENTO_BLANCA (PALETA_I4_BLANCA - PALETA_I4)
void tmem_generar_paleta_fija(int indice, u32 *paleta, u32 *entradas);

#endif
