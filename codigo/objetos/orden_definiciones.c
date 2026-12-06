#include <ultra64.h>

#include "juego/constantes.h"
#include "juego/tipos.h"
#include "objetos/cargar_modelo_objeto.h"
#include "objetos/orden_definiciones.h"

/* Las definiciones de props del archivo de configuracion del nivel se declaran como palabras s32
 * armadas para la N64 (_mkword/_mkshort o constantes), pero el juego las lee con estructuras de
 * campos u16 y u8. En el EE cada palabra con campos menores se reordena una vez al cargar el
 * archivo para que esos campos queden donde los espera la estructura. Las palabras que se leen
 * enteras (s32, f32, punteros, el dano 16.16 de los objetos y la palabra 0xC4 de las puertas, que
 * se lee como s32) no cambian. */

/* u16, u16 */
#define ORDEN_HH(v)  ((((u32) (v)) << 16) | (((u32) (v)) >> 16))
/* u16, u8, u8 */
#define ORDEN_HBB(v) ((((u32) (v)) >> 16) | (((((u32) (v)) >> 8) & 0xFF) << 16) | ((((u32) (v)) & 0xFF) << 24))
/* u8, u8, u16 */
#define ORDEN_BBH(v) (((((u32) (v)) >> 24) & 0xFF) | (((((u32) (v)) >> 16) & 0xFF) << 8) | ((((u32) (v)) & 0xFFFF) << 16))
/* u8 x 4 */
#define ORDEN_B4(v)  (((((u32) (v)) >> 24) & 0xFF) | (((((u32) (v)) >> 16) & 0xFF) << 8) | \
                      (((((u32) (v)) >> 8) & 0xFF) << 16) | ((((u32) (v)) & 0xFF) << 24))

#define PALABRA(desplazamiento) ((desplazamiento) / 4)

/* Tipos con la cabecera ObjectRecord (obj y pad en +0x04). */
static int es_objeto(u32 tipo)
{
    switch (tipo) {
        case PROPDEF_DOOR:
        case PROPDEF_PROP:
        case PROPDEF_KEY:
        case PROPDEF_ALARM:
        case PROPDEF_CCTV:
        case PROPDEF_MAGAZINE:
        case PROPDEF_COLLECTABLE:
        case PROPDEF_MONITOR:
        case PROPDEF_MULTI_MONITOR:
        case PROPDEF_RACK:
        case PROPDEF_AUTOGUN:
        case PROPDEF_HAT:
        case PROPDEF_AMMO:
        case PROPDEF_ARMOUR:
        case PROPDEF_GAS_RELEASING:
        case PROPDEF_VEHICHLE:
        case PROPDEF_AIRCRAFT:
        case PROPDEF_UNK41:
        case PROPDEF_GLASS:
        case PROPDEF_SAFE:
        case PROPDEF_TANK:
        case PROPDEF_TINTED_GLASS:
            return 1;
        default:
            return 0;
    }
}

static void convertir_registro(u32 *r, u32 tipo)
{
    int i;

    if (es_objeto(tipo)) {
        r[PALABRA(0x04)] = ORDEN_HH(r[PALABRA(0x04)]);
    }
    switch (tipo) {
        case PROPDEF_GUARD:
            for (i = 0x04; i <= 0x14; i += 4) {
                r[PALABRA(i)] = ORDEN_HH(r[PALABRA(i)]);
            }
            break;
        case PROPDEF_DOOR:
            r[PALABRA(0x98)] = ORDEN_HH(r[PALABRA(0x98)]);
            break;
        case PROPDEF_COLLECTABLE:
            r[PALABRA(0x80)] = ORDEN_BBH(r[PALABRA(0x80)]);
            break;
        case PROPDEF_AMMO:
            for (i = 0x80; i <= 0xB0; i += 4) {
                r[PALABRA(i)] = ORDEN_HH(r[PALABRA(i)]);
            }
            break;
        case PROPDEF_MULTI_MONITOR:
            r[PALABRA(0x250)] = ORDEN_B4(r[PALABRA(0x250)]);
            break;
        case PROPDEF_TAG:
            r[PALABRA(0x04)] = ORDEN_HH(r[PALABRA(0x04)]);
            break;
        case PROPDEF_GUARD_ATTRIBUTE:
            r[PALABRA(0x08)] = ORDEN_HBB(r[PALABRA(0x08)]);
            break;
        case PROPDEF_WATCH_MENU_OBJECTIVE_TEXT:
            r[PALABRA(0x08)] = ORDEN_HH(r[PALABRA(0x08)]);
            break;
        case PROPDEF_OBJECTIVE_START:
            r[PALABRA(0x08)] = ORDEN_HH(r[PALABRA(0x08)]);
            r[PALABRA(0x0C)] = ORDEN_HBB(r[PALABRA(0x0C)]);
            break;
        default:
            break;
    }
}

void definiciones_props_a_orden_ee(u32 *definiciones)
{
    u32 *r = definiciones;

    if (r == NULL) {
        return;
    }
    for (;;) {
        /* Antes de convertir la cabecera el tipo es el byte bajo de la palabra. */
        u32 tipo = r[0] & 0xFF;

        r[0] = ORDEN_HBB(r[0]);
        if (tipo == PROPDEF_END) {
            break;
        }
        convertir_registro(r, tipo);
        r += sizepropdef((PropDefHeaderRecord *) r);
    }
}
