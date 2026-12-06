#include <tamtypes.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>

#include "sistema/sistema_ps2.h"
#include "sistema/argumentos.h"

/* Linea de comandos del juego (-level_09, -hard2, -nochr, -ma400...). En la N64 la escribia el
 * kit de desarrollo en el cartucho, a partir de 0xFFB000, y tokenReadIo la leia palabra a palabra
 * con osPiReadIo. En la PS2 sale de los argumentos del ELF y, en DEV, de host:argumentos.txt (o de
 * ARGS.TXT en el disco) cuando el ELF se lanza sin argumentos. */

#define DIRECCION_ARGUMENTOS 0xFFB000u
#define BYTES_ARGUMENTOS     (G_TOKEN_STRING_LEN * 4)

static char linea[BYTES_ARGUMENTOS];
static int linea_preparada;

void guardar_argumentos(int argc, char *argv[])
{
    u32 usados = 0;
    int i;

    memset(linea, 0, sizeof(linea));
    for (i = 1; i < argc; i++) {
        u32 largo = (u32) strlen(argv[i]);

        if (usados + largo + 2 > sizeof(linea)) {
            registrar("argumentos: linea demasiado larga, se ignora desde '%s'", argv[i]);
            break;
        }
        linea[usados++] = ' ';
        memcpy(linea + usados, argv[i], largo);
        usados += largo;
    }
}

#ifdef GE_DEV
static void leer_archivo_argumentos(void)
{
    FILE *f;
    size_t leidos;
    size_t i;

    if (linea[0] != '\0') {
        return;
    }
    f = fopen("host:argumentos.txt", "rb");
    /* Play! no tiene host: al arrancar desde el disco: la ISO de prueba lleva ARGS.TXT. */
    if (f == NULL) {
        f = fopen("cdrom0:\\ARGS.TXT;1", "rb");
    }
    if (f == NULL) {
        return;
    }
    linea[0] = ' ';
    leidos = fread(linea + 1, 1, sizeof(linea) - 2, f);
    fclose(f);
    for (i = 1; i <= leidos; i++) {
        if (linea[i] == '\n' || linea[i] == '\r' || linea[i] == '\t') {
            linea[i] = ' ';
        }
    }
    linea[leidos + 1] = '\0';
    registrar("argumentos: leidos del archivo de argumentos");
}
#endif

int leer_palabra_argumentos(u32 direccion, u32 *valor)
{
    u32 o;

    if (direccion < DIRECCION_ARGUMENTOS || direccion >= DIRECCION_ARGUMENTOS + BYTES_ARGUMENTOS) {
        return 0;
    }
    if (!linea_preparada) {
#ifdef GE_DEV
        leer_archivo_argumentos();
#endif
        if (linea[0] != '\0') {
            registrar("argumentos:%s", linea);
        }
        linea_preparada = 1;
    }
    /* La cadena se guarda en un arreglo de u32: cada palabra lleva sus bytes en el orden de la
     * cadena. */
    o = (direccion - DIRECCION_ARGUMENTOS) & ~3u;
    *valor = (u32) (u8) linea[o] | ((u32) (u8) linea[o + 1] << 8) | ((u32) (u8) linea[o + 2] << 16) |
             ((u32) (u8) linea[o + 3] << 24);
    return 1;
}
