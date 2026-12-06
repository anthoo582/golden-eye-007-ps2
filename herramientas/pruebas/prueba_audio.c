#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <unistd.h>

#include <ultra64.h>
#include <PR/abi.h>

/* Pruebas del microcodigo de audio en el EE con listas de comandos armadas a mano. */

u8 _tablaremuestreoSegmentRomStart[1];

/* Tabla de prueba: la fase 0 deja pasar la segunda muestra, las demas promedian la segunda y
 * la tercera. */
s32 osPiRawStartDma(s32 sentido, u32 direccion, void *destino, u32 bytes)
{
    u8 *d = (u8 *) destino;
    u32 fase;

    (void) sentido;
    (void) direccion;
    memset(d, 0, bytes);
    for (fase = 0; fase < 64; fase++) {
        s16 c1 = fase == 0 ? 0x7FFF : 0x4000;
        s16 c2 = fase == 0 ? 0 : 0x4000;

        d[fase * 8 + 2] = (u8) ((u16) c1 >> 8);
        d[fase * 8 + 3] = (u8) c1;
        d[fase * 8 + 4] = (u8) ((u16) c2 >> 8);
        d[fase * 8 + 5] = (u8) c2;
    }
    return 0;
}

void registrar(const char *formato, ...)
{
    va_list a;

    va_start(a, formato);
    vprintf(formato, a);
    va_end(a);
    printf("\n");
}

#include "../../codigo/audio/microcodigo_audio.c"

static int fallos;

#define COMPROBAR(c, ...)                                         \
    do {                                                          \
        if (!(c)) {                                               \
            printf("FALLO %s:%d: ", __FILE__, __LINE__);          \
            printf(__VA_ARGS__);                                  \
            printf("\n");                                         \
            fallos++;                                             \
        }                                                         \
    } while (0)

static Acmd lista[64];
static int n;

/* El microcodigo toma los bits 24 a 27 de una direccion como segmento (en la PS2 los datos del
 * juego estan por debajo de 16 MB): los bufers de la prueba se piden en esa zona. */
#define ZONA_BAJA 0x00F00000u
static u8 *zona;
static u32 usado;

static void *bajo(u32 bytes)
{
    void *p;

    if (zona == NULL) {
        zona = mmap((void *) ZONA_BAJA, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                    -1, 0);
        if (zona == MAP_FAILED) {
            printf("no se pudo reservar memoria por debajo de 16 MB\n");
            _exit(2);
        }
    }
    p = zona + usado;
    usado += (bytes + 15) & ~15u;
    memset(p, 0, bytes);
    return p;
}

static void comando(u32 w0, u32 w1)
{
    lista[n].words.w0 = w0;
    lista[n].words.w1 = w1;
    n++;
}

static void ejecutar(void)
{
    OSTask t;

    memset(&t, 0, sizeof(t));
    t.t.data_ptr = (u64 *) lista;
    t.t.data_size = (u32) (n * sizeof(Acmd));
    ejecutar_tarea_audio(&t);
    n = 0;
}

static void prueba_adpcm(void)
{
    u8 *comprimido = bajo(16 * sizeof(u8));
    s16 *libro = bajo(16 * 8 * sizeof(s16));
    s16 *estado = bajo(16 * sizeof(s16));
    s16 *salida = bajo(64 * sizeof(s16));
    int i;

    /* Escala 12 (sin desplazamiento) y libro nulo: cada nibble pasa como (nibble << 12) >> 11
     * << 11 = nibble << 12. */
    memset(libro, 0, (16 * 8 * sizeof(s16)));
    comprimido[0] = 0xC0;
    for (i = 0; i < 8; i++) {
        comprimido[1 + i] = (u8) ((i << 4) | (i + 1));
    }
    comando(_SHIFTL(A_SEGMENT, 24, 8), 0);
    comando(_SHIFTL(A_LOADADPCM, 24, 8) | (16 * 8 * sizeof(s16)), (u32) libro);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x000 << 16) | 16);
    comando(_SHIFTL(A_LOADBUFF, 24, 8), (u32) comprimido);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x100 << 16) | 32);
    comando(_SHIFTL(A_ADPCM, 24, 8) | _SHIFTL(A_INIT, 16, 8), (u32) estado);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x100 << 16) | 64);
    comando(_SHIFTL(A_SAVEBUFF, 24, 8), (u32) salida);
    ejecutar();
    for (i = 0; i < 16; i++) {
        COMPROBAR(salida[i] == 0, "historial %d = %d", i, salida[i]);
    }
    for (i = 0; i < 8; i++) {
        s16 alto = (s16) ((s16) (i << 12));
        s16 bajo = (s16) ((s16) ((i + 1) << 12));

        COMPROBAR(salida[16 + i * 2] == alto, "muestra %d: %d != %d", i * 2, salida[16 + i * 2], alto);
        COMPROBAR(salida[17 + i * 2] == bajo, "muestra %d: %d != %d", i * 2 + 1, salida[17 + i * 2], bajo);
    }
    COMPROBAR(estado[15] == salida[31], "estado guardado %d", estado[15]);
}

static void prueba_mezcla_intercalado(void)
{
    s16 *izquierda = bajo(16 * sizeof(s16));
    s16 *derecha = bajo(16 * sizeof(s16));
    s16 *salida = bajo(32 * sizeof(s16));
    int i;

    for (i = 0; i < 16; i++) {
        izquierda[i] = (s16) (i * 100);
        derecha[i] = (s16) (-i * 100);
    }
    comando(_SHIFTL(A_SEGMENT, 24, 8), 0);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0x000, (0 << 16) | 32);
    comando(_SHIFTL(A_LOADBUFF, 24, 8), (u32) izquierda);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0x040, (0 << 16) | 32);
    comando(_SHIFTL(A_LOADBUFF, 24, 8), (u32) derecha);
    comando(_SHIFTL(A_CLEARBUFF, 24, 8) | 0x080, 32);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0 << 16) | 32);
    comando(_SHIFTL(A_MIXER, 24, 8) | 0x7FFF, (0x000 << 16) | 0x080);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x100 << 16) | 32);
    comando(_SHIFTL(A_INTERLEAVE, 24, 8), (0x080 << 16) | 0x040);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x100 << 16) | 64);
    comando(_SHIFTL(A_SAVEBUFF, 24, 8), (u32) salida);
    ejecutar();
    for (i = 0; i < 16; i++) {
        s16 l = (s16) ((izquierda[i] * 0x7FFF) >> 15);

        COMPROBAR(salida[i * 2] == l, "izquierda %d: %d != %d", i, salida[i * 2], l);
        COMPROBAR(salida[i * 2 + 1] == derecha[i], "derecha %d: %d != %d", i, salida[i * 2 + 1], derecha[i]);
    }
}

static void prueba_remuestreo(void)
{
    s16 *entrada = bajo(32 * sizeof(s16));
    s16 *salida = bajo(32 * sizeof(s16));
    s16 *estado = bajo(16 * sizeof(s16));
    int i;

    for (i = 0; i < 32; i++) {
        entrada[i] = (s16) (i * 64);
    }
    /* Tono 1.0: con la fase 0 sale la muestra que entra, retrasada por el historial de 4. */
    comando(_SHIFTL(A_SEGMENT, 24, 8), 0);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0x100, (0 << 16) | 64);
    comando(_SHIFTL(A_LOADBUFF, 24, 8), (u32) entrada);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0x100, (0x200 << 16) | 32);
    comando(_SHIFTL(A_RESAMPLE, 24, 8) | _SHIFTL(A_INIT, 16, 8) | 0x8000, (u32) estado);
    comando(_SHIFTL(A_SETBUFF, 24, 8) | 0, (0x200 << 16) | 32);
    comando(_SHIFTL(A_SAVEBUFF, 24, 8), (u32) salida);
    ejecutar();
    COMPROBAR(salida[0] == 0 && salida[1] == 0 && salida[2] == 0, "historial inicial %d %d %d", salida[0], salida[1],
              salida[2]);
    for (i = 3; i < 16; i++) {
        s16 esperado = (s16) (((i - 3) * 64 * 0x7FFF) >> 15);

        COMPROBAR(salida[i] == esperado, "remuestreo %d: %d != %d", i, salida[i], esperado);
    }
    COMPROBAR(estado[4] == 0, "acumulador de tono %d", estado[4]);
}

int main(void)
{
    prueba_adpcm();
    prueba_mezcla_intercalado();
    prueba_remuestreo();
    printf("prueba_audio: %s\n", fallos ? "FALLOS" : "bien");
    return fallos != 0;
}
