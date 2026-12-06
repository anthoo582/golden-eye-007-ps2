#include <ultra64.h>
#include <math.h>
#include "juego/tipos.h"
#include "sistema/bucle_principal.h"
#include "graficos/ajustes_video.h"
#include "entrada/mandos_juego.h"
#include "audio/musica.h"
#include "audio/efectos_sonido.h"
#include "sistema/cadenas.h"
#include "menus/opciones.h"
#include "graficos/escenario.h"
#include "graficos/transicion_salas.h"
#include "graficos/animacion_sangre.h"
#include "jugador/cabeza_bond.h"
#include "jugador/inventario.h"
#include "jugador/vista_bond.h"
#include "personajes/personajes.h"
#include "personajes/personajes_b.h"
#include "personajes/acciones.h"
#include "personajes/ia.h"
#include "depuracion/manejador_menu_depuracion.h"
#include "armas/explosiones.h"
#include "guardado/archivo_partida.h"
#include "sistema/ritmo_fotogramas.h"
#include "menus/menus.h"
#include "graficos/cristales.h"
#include "armas/armas.h"
#include "personajes/tabla_animaciones.h"
#include "interfaz/idioma.h"
#include "objetos/cargar_modelo_objeto.h"
#include "niveles/nivel.h"
#include "sistema/matematicas/atan2f.h"
#include "sistema/matematicas/matrices.h"
#include "graficos/modelos.h"
#include "audio/musica_multijugador.h"
#include "menus/menu_multijugador.h"
#include "objetos/manejador_objetos.h"
#include "niveles/estado_objetivos.h"
#include <os_extension.h>
#include "jugador/jugadores.h"
#include "objetos/objetos.h"
#include "sistema/matematicas/cuaterniones.h"
#include "sistema/aleatorio.h"
#include "colisiones/tiles_colision.h"
#include "colisiones/interseccion_tiles.h"
#include "interfaz/texto.h"

#ifdef VERSION_EU

    #define BONDVIEW_AUTOAIM_TIME 0x19 /* 25 */

    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_A 0x1a
    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_B 0x19
    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_C 0x64

    #define BONDVIEW_UPPER_TEXT_TIMER_A 0x33
    #define BONDVIEW_UPPER_TEXT_TIMER_B 0x32
    #define BONDVIEW_UPPER_TEXT_TIMER_C 0xc8

    #define EU_CAMERA_8003642C_ASPECT 1.19047617912f

#else

    #define BONDVIEW_AUTOAIM_TIME 0x1e /* 30 */

    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_A 0x1f
    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_B 0x1e
    #define BONDVIEW_INTRO_CAMERA_BONDMESSCNT_C 0x78

    #define BONDVIEW_UPPER_TEXT_TIMER_A 0x3d
    #define BONDVIEW_UPPER_TEXT_TIMER_B 0x3c
    #define BONDVIEW_UPPER_TEXT_TIMER_C 0xf0

#endif

/*cannonically these are both*/
#define BONDVIEW_HUD_MSG_TOP_BUFFER_LENGTH 0x97
#define BONDVIEW_HUD_MSG_BOTTOM_BUFFER_LENGTH 0x65
/*these*/
#define MAXTALKMESSLEN 150
#define MAXMESSAGELEN 100



#if defined(VERSION_US)
    #define BONDVIEW_2ND_FONTTABLE(_param) copy_2ndfonttable
    #define BONDVIEW_1ST_FONTTABLE(_param) copy_1stfonttable
#elif defined(VERSION_JP) || defined(VERSION_EU)
    #define BONDVIEW_2ND_FONTTABLE(_param) dword_CODE_bss_jp80079CEC[_param]
    #define BONDVIEW_1ST_FONTTABLE(_param) dword_CODE_bss_jp80079Cd8[_param]
#endif


#if defined(VERSION_US) || defined(VERSION_JP)
    #define BONDVIEW_VIEW_TOP_OFFSET_1 0x0C
    #define BONDVIEW_VIEW_TOP_OFFSET_2 0x28
    #define BONDVIEW_VIEW_TOP_OFFSET_3 0x10
#elif defined(VERSION_EU)
    #define BONDVIEW_VIEW_TOP_OFFSET_1 0x16
    #define BONDVIEW_VIEW_TOP_OFFSET_2 0x32
    #define BONDVIEW_VIEW_TOP_OFFSET_3 0x14
#endif


#if defined(VERSION_EU)
    #define TANKUPDATEROTATION_SCALE 0.904799997807f
    #define TANKTURRETVERTICALANGLERELATED_SCALE 0.928399980068f
    #define TANK_UNKD0_SCALE 0.79960000515f
    #define CHR_OBJ_ACCEL_SPEED_FACTOR 0.6f
    #define CHR_OBJ_MAXSPEED 6.0f
    #define MAX_SPEED_FACTOR 0.8f
    #define TANK_DAMAGE_PENTALTY_TICKS 75

    #define TANK_VERT_ANGLE_FACTOR 0.0716000199318f
    #define TANK_VERT_ANGLE_RAD_FACTOR 0.0952f

    #define MAX_AIMLOCK_SPEED_DEFAULT 0.8344f

    #define THREE_SECOND_TICKS 150
    #define PLAYER_TICKEXPLODE_FACTOR 12

    #define CLIPPING_CLOCK_FACTOR 0.765100002289f
    #define CLIPPING_FIELD88_FACTOR 0.234899997711f
    #define CLIPPING_FIELD8C_VALUE 12
    #define CLIPPING_FIELD90_VALUE -5.625f
#else
    #define TANKUPDATEROTATION_SCALE 0.92f
    #define TANKTURRETVERTICALANGLERELATED_SCALE 0.94f
    #define TANK_UNKD0_SCALE 0.83f
    #define CHR_OBJ_ACCEL_SPEED_FACTOR 0.5f
    #define CHR_OBJ_MAXSPEED 5.0f
    #define MAX_SPEED_FACTOR 0.8f
    #define TANK_DAMAGE_PENTALTY_TICKS 90

    #define TANK_VERT_ANGLE_FACTOR 0.0600000023842f
    #define TANK_VERT_ANGLE_RAD_FACTOR 0.0799999833107f
    #define MAX_AIMLOCK_SPEED_DEFAULT 0.86f

    #define THREE_SECOND_TICKS 180
    #define PLAYER_TICKEXPLODE_FACTOR 15

    #define CLIPPING_CLOCK_FACTOR 0.8f
    #define CLIPPING_FIELD88_FACTOR 0.19999999f
    #define CLIPPING_FIELD8C_VALUE 15
    #define CLIPPING_FIELD90_VALUE -4.5f
#endif

#define FULL_CROUCH_OFFSET -100.0f

#define SPEED_REGULAR_MAX  1.0f
#define SPEED_RUN_MAX      1.25f
#define SPEED_TICK_ADJUST  0.01f
#define TANK_MAX_SPEED     15.0f


#define FLOAT_TEN_A 10.0f
#define FLOAT_TEN_B 10.00f

#include "jugador/vista_bond_interno.h"

#define a8s "%8s"
#define aX4_0f "x %4.0f"
#define aY4_0f "y %4.0f"
#define aZ4_0f "z %4.0f"
#define aS3d "%s %3d"


vec3d g_ForceBondMoveOffset;

//CODE.bss:8007999C
s32 g_SurroundBondWithExplosionsTicks;
//CODE.bss:800799A0
s32 g_PlayerTickExplodeCreatePosition;
//CODE.bss:800799A4
s32 dword_CODE_bss_800799A4; // unused

//CODE.bss:800799A8
struct coord3d g_TankModelPositionOffset;

//CODE.bss:800799B4
s32 g_TankEngineSfxVolume;

/**
 * Address 0x800799B8.
 * State 0: begin.
 * State 1: Finished sitting down/turning, queue audio.
 * State 2: complete
*/
s32 g_EnterTankAudioState;

/**
 * Address 0x800799BC.
*/
f32 g_TankEnteringSitHeight;

/**
 * Address 0x800799C0.
*/
f32 g_TankEnteringSitHeightRemain;

/**
 * Address 0x800799C4.
*/
f32 g_TankEnterBondHorizAngleDeg;

/**
 * Address 0x800799C8.
*/
f32 g_TankEnterBondVertAngleDeg;

//CODE.bss:800799CC
f32 flt_CODE_bss_800799CC; // unused/padding

//CODE.bss:800799D0
struct coord3d g_EnterTankCoord;

//CODE.bss:800799DC
f32 flt_CODE_bss_800799DC; // unused/padding

//CODE.bss:800799E0
ITEM_IDS starting_weapon[2];

//CODE.bss:800799E8
struct coord3d flt_CODE_bss_800799E8;

//CODE.bss:800799F4
struct PropRecord* dword_CODE_bss_800799F4;

//CODE.bss:800799F8
PadRecord * g_CameraLookAtBondPad;
//CODE.bss:800799FC
CutsceneRecord *gBondViewCutscene;
//CODE.bss:80079A00
f32 flt_CODE_bss_80079A00;
//CODE.bss:80079A04
f32 flt_CODE_bss_80079A04;
//CODE.bss:80079A08
f32 flt_CODE_bss_80079A08;
//CODE.bss:80079A0C
f32 flt_CODE_bss_80079A0C;
//CODE.bss:80079A10
f32 flt_CODE_bss_80079A10;
//CODE.bss:80079A14
s32 dword_CODE_bss_80079A14;
//CODE.bss:80079A18
enum CAMERAMODE dword_CODE_bss_80079A18;
//CODE.bss:80079A1C
s32 dword_CODE_bss_80079A1C;
//CODE.bss:80079A20
s32 mission_timer;

#if defined(VERSION_JP) || defined(VERSION_EU)
//CODE.bss:80079A24
f32 watch_time_0;
#else
//CODE.bss:80079A24
s32 watch_time_0;
#endif

/**
 * Address 80079A28
 * EU .bss 80068508
*/
char stringbuffer_lowerleft[0x5][BONDVIEW_HUD_MSG_BOTTOM_BUFFER_LENGTH];
char dword_CODE_bss_80079c21[0x04];

#if defined(BUGFIX_R1)
//CODE.bss:80079Cd8
s32 dword_CODE_bss_jp80079Cd8[0x05];
s32 dword_CODE_bss_jp80079CEC[0x05];
#endif

/**
 * Address 80079C28
 * EU .bss 80068738
*/
PadRecord *g_Startpad[0x10];

//CODE.bss:80079C68
s32 startpadcount;
//CODE.bss:80079C6C
s32 dword_CODE_bss_80079C6C;

#if defined LEFTOVERDEBUG
//CODE.bss:80079C70
/***/
char stringbuffer_top[0x2][BONDVIEW_HUD_MSG_TOP_BUFFER_LENGTH];
u16 dword_CODE_bss_80079d9E;
#endif

//CODE.bss:80079DA0
/**
 * EU .bss 80078780
*/
StandTilePoint *dword_CODE_bss_80079DA0;
//CODE.bss:80079DA4
StandTilePoint *dword_CODE_bss_80079DA4;

//CODE.bss:80079DA8
s32 dword_CODE_bss_80079DA8[BSS_80079DA8_LENGTH];

#ifndef VERSION_EU
//CODE.bss:80079DC8
char dword_CODE_bss_80079DC8[0x3C];
#else
char dword_CODE_bss_80079DC8[0x2][BONDVIEW_HUD_MSG_TOP_BUFFER_LENGTH];
char dword_CODE_bss_80079EF6[0x3C];
#endif

//CODE.bss:80079E04
f32 g_MpSwirlRotateSpeed;
//CODE.bss:80079E08
f32 g_MpSwirlAngleDegrees;
//CODE.bss:80079E0C
f32 g_MpSwirlForwardSpeed;
//CODE.bss:80079E10
f32 g_MpSwirlDistance;

#define ALIGN64_V3(val) (((val) | 0x3f) ^ 0x3f)

void solo_char_load(void)
{
    f32                         yaw;
    ChrRecord                  *self;
    struct texpool              pool;
    ModelFileHeader            *bodyheader;
    ModelFileHeader            *headheader;
    ModelFileHeader            *pitemheader;
    u8                         *weaponbuf0;
    u8                         *weaponbuf1;
    s32                         cursor;
    s32                         size0;
    s32                         size1;
    s32                         helddst;
    WeaponObjRecord             weapon;
    struct player             **pp;
    s32                         prop;
    ITEM_IDS                    item;
    s32                         body;
    s32                         head;
    struct ItemModelFileRecord *unusedpitem;
    Model                      *model;

    yaw = bondviewGetPlayerYawRadians();
    if (g_CurrentPlayer->prop->chr == NULL)
    {
        weaponbuf0 = getPlayerWeaponBufferForHand(GUNRIGHT);
        weaponbuf1 = getPlayerWeaponBufferForHand(GUNLEFT);
        cursor     = 0;
        size0      = getSizeBufferWeaponInHand(GUNRIGHT);
        size1      = getSizeBufferWeaponInHand(GUNLEFT);
        weapon     = dummy_08_pp7_obj[0];
        item       = get_item_in_hand_or_watch_menu(GUNRIGHT);
        body       = BODY_Formal_Wear;
        head       = HEAD_Male_Brosnan_Default;
        model      = NULL;
        bodyheader = NULL;

        bondviewDeregisterPlayerRoom(g_CurrentPlayer);

        if (getPlayerCount() == 1)
        {
            helddst = fileGetBondForCurrentFolder();
            switch (g_CurrentPlayer->bondtype)
            {
                case CUFF_BLUE:
                    break;

                case CUFF_BOILER:
                    body = BODY_Special_Operations_Uniform;
                    break;

                case CUFF_JUNGLE:
                    body = BODY_Jungle_Fatigues;
                    break;

                case CUFF_SNOW:
                    body = BODY_Parka;
                    break;

                case CUFF_BROSNAN:
                    body = BODY_Brosnan_Tuxedo;
                    break;

                case CUFF_CONNERY:
                    body = BODY_Brosnan_Tuxedo;
                    break;

                case CUFF_DALTON:
                    body = BODY_Brosnan_Tuxedo;
                    break;

                case CUFF_MOORE:
                    body = BODY_Brosnan_Tuxedo;
                    break;

                case CUFF_FOLDER:
                    switch (helddst)
                    {
                        case BOND_BROSNAN:
                            body = BODY_Brosnan_Tuxedo;
                            break;

                        case BOND_CONNERY:
                            body = BODY_Brosnan_Tuxedo;
                            break;

                        case BOND_DALTON:
                            body = BODY_Brosnan_Tuxedo;
                            break;

                        case BOND_MOORE:
                            body = BODY_Brosnan_Tuxedo;
                            break;
                    }

                    break;
            }

            switch (helddst)
            {
                case BOND_BROSNAN:
                    switch (g_CurrentPlayer->bondtype)
                    {
                        case CUFF_BLUE:
                            break;

                        case CUFF_BOILER:
                            head = HEAD_Male_Brosnan_Boiler;
                            break;

                        case CUFF_JUNGLE:
                            head = HEAD_Male_Brosnan_Jungle;
                            break;

                        case CUFF_BROSNAN:
                            head = HEAD_Male_Brosnan_Tuxedo;
                            break;

                        case CUFF_CONNERY:
                            head = HEAD_Male_Brosnan_Tuxedo;
                            break;

                        case CUFF_DALTON:
                            head = HEAD_Male_Brosnan_Tuxedo;
                            break;

                        case CUFF_MOORE:
                            head = HEAD_Male_Brosnan_Tuxedo;
                            break;

                        case CUFF_FOLDER:
                            head = HEAD_Male_Brosnan_Tuxedo;
                            break;
                    }

                    break;

                case BOND_CONNERY:
                    head = HEAD_Male_Brosnan_Tuxedo;
                    break;

                case BOND_DALTON:
                    head = HEAD_Male_Brosnan_Tuxedo;
                    break;

                case BOND_MOORE:
                    head = HEAD_Male_Brosnan_Tuxedo;
                    break;
            }
        }
        else
        {
            head = get_player_mp_char_head(get_cur_playernum());
            body = get_player_mp_char_body(get_cur_playernum());
        }

        if (g_CameraMode == CAMERAMODE_SWIRL)
        {
            item = starting_weapon[GUNRIGHT];
        }

        if (getPlayerCount() == 1)
        {
            remove_item_in_hand(GUNLEFT);
            remove_item_in_hand(GUNRIGHT);
            texInitPool(&pool, weaponbuf1, size1);
            bodyheader  = get_ptr_itemheader_in_hand(GUNRIGHT);
            *bodyheader = *c_item_entries[body].header;
            load_object_fill_header(bodyheader, (u8 *)c_item_entries[body].filename, weaponbuf0, size0, &pool);
            cursor = get_pc_buffer_remaining_value((u8 *)c_item_entries[body].filename);

            do
            {
                cursor      = ALIGN64_V3(cursor + 0x3f);
                headheader  = (ModelFileHeader *)(weaponbuf0 + cursor);
                cursor      = ALIGN64_V3(cursor + sizeof(ModelFileHeader) + 0x3f);
                *headheader = *c_item_entries[head].header;

                if(1);

                load_object_fill_header(headheader, (u8 *)c_item_entries[head].filename, weaponbuf0 + cursor, size0 - cursor, &pool);
                cursor = ALIGN64_V3(get_pc_buffer_remaining_value((u8 *)c_item_entries[head].filename) + cursor + 0x3f);
                model  = (Model *)(weaponbuf0 + cursor);
                cursor = ALIGN64_V3(cursor + 0xfb);
                modelCalculateRwDataLen(bodyheader);
                modelCalculateRwDataLen(headheader);

                {
                    u32 *animdata;
                    s32  nrec;
                    animdata = (u32 *)(weaponbuf0 + cursor);
                    nrec     = (bodyheader->numRecords + headheader->numRecords) + 0xa;
                    cursor   = ALIGN64_V3(cursor + (nrec << 2) + 0x3f);
                    animInit(model, bodyheader, animdata);
                    model->rwdatalen = nrec;
                }

            } while (FALSE);
        }
        else
        {
            bodyheader = c_item_entries[body].header;

            if (bodyheader->RootNode == NULL)
            {
                fileLoad(bodyheader, c_item_entries[body].filename);
            }
#ifndef VERSION_US
            if (c_item_entries[body].hasHead)
            {
                head       = -1;
                headheader = NULL;
            }
            else
#endif
            {
                headheader = c_item_entries[head].header;

                if (headheader->RootNode == NULL)
                {
                    fileLoad(headheader, c_item_entries[head].filename);
                }
            }
        }

        g_CurrentPlayer->bodyModel = makeonebody(body, head, bodyheader, headheader, 0, model);
        modelSetScale(g_CurrentPlayer->bodyModel, g_CurrentPlayer->bodyModel->scale * 0.97f);
        init_GUARDdata_with_set_values(g_CurrentPlayer->prop, g_CurrentPlayer->bodyModel, &g_CurrentPlayer->prop->pos, yaw, g_CurrentPlayer->prop->stan, NULL);
        pp = &g_CurrentPlayer;
        (*pp)->prop->type = PROP_TYPE_VIEWER;
        self              = (*pp)->prop->chr;
        self->chrflags |= CHRFLAG_INIT;
        setsuboffset((*pp)->bodyModel, &(*pp)->prop->pos);
        setsubroty(g_CurrentPlayer->bodyModel, yaw);
#ifndef VERSION_US
        self->headnum = head;
        self->bodynum = body;
#endif
        prop = getPropForHeldItem(item);

        if (prop >= 0)
        {
            if (getPlayerCount() == 1)
            {
                helddst      = cursor;
                helddst      = ((s32)weaponbuf0) + helddst;
                cursor       = ALIGN64_V3(cursor + 0xc7);
                pitemheader  = get_ptr_itemheader_in_hand(GUNLEFT);
                *pitemheader = *PitemZ_entries[prop].header;
                load_object_fill_header(pitemheader, (u8 *)PitemZ_entries[prop].filename, weaponbuf0 + cursor, size0 - cursor, &pool);
                get_pc_buffer_remaining_value((u8 *)PitemZ_entries[prop].filename);
                modelCalculateRwDataLen(pitemheader);
            }
            else
            {
                helddst     = 0;
                pitemheader = NULL;
            }

            something_with_generating_object(self, prop, item, 0, (WeaponObjRecord *)helddst, (ItemModelFileRecord *)pitemheader);
        }

        chrlvMergeKneelToStand(self, 0.0f);
    }
    else
    {
        self = g_CurrentPlayer->prop->chr;

        if (self->model->anim != NULL)
        {
            return;
        }

        self->chrflags |= CHRFLAG_INIT;
        chrlvMergeKneelToStand(self, 0.0f);
        setsuboffset(g_CurrentPlayer->bodyModel, &g_CurrentPlayer->prop->pos);
        setsubroty(g_CurrentPlayer->bodyModel, yaw);
    }
}


/**
 * Address 0x7F07A4A0.
 */
void bondviewRemovePlayerBody(void)
{
    if ((g_CurrentPlayer->prop->chr) && (getPlayerCount() == 1))
    {
        chrpropCleanupForRemoval(g_CurrentPlayer->prop);
        g_CurrentPlayer->prop->chr = NULL;
        g_CurrentPlayer->bodyModel = 0;
        g_bondviewForceDisarm = 1;
        bondviewUpdatePlayerRoom(g_CurrentPlayer);
    }
}


u32 bondviewGetCameraMode(void) {
    return g_CameraMode;
}


s32 pickDeathCameraAngles(PropRecord *prop1, coord3d *pos, PropRecord *prop2, coord3d *collision_pos, StandTile *tile, f32 camera_dist)
{
    s32 found;
    s32 outertries;
    f32 camclearance;
    f32 spD0;
    f32 angle;
    StandTile *spC8;
    coord3d spBC;
    coord3d spB0;
    f32 angleRange;
    f32 frac;
    f32 floorY;
    s32 lineok;
    s32 angletries;

    dword_CODE_bss_800799F4 = prop1;

    found = 0;
    outertries = 0;
    angleRange = M_TAU_F;

    while ((outertries <= 0x80) && (!found))
    {
        camclearance = g_CurrentPlayer->field_488.collision_radius;
        spD0 = 1500.0f + camclearance;

        angle = ((f32) randomGetNext()) * 2.3283064e-10f;
        angle = angle * angleRange;

        angletries = 0;

        while ((angletries < 0x10) && (!found))
        {
            angleRange = M_TAU_F;

            angle += 0.39269909f;

            if (angleRange <= angle)
            {
                angle -= angleRange;
            }

            spBC.x = sinf(angle);
            spBC.y = 0.0f;
            spBC.z = cosf(angle);

            spB0.x = (((f32 *) (&spBC))[0] * spD0) + pos->x;
            spB0.y = pos->y;
            spB0.z = (((f32 *) (&spBC))[2] * spD0) + pos->z;

            stanResetHits();

            spC8 = tile;

            sub_GAME_7F03D058(prop2, 0);

            lineok = stanTestLineUnobstructed(&spC8, collision_pos->x, collision_pos->z, spB0.x, spB0.z, 0x13, 0.0f, 1.0f, 0.0f, 1.0f);

            sub_GAME_7F03D058(prop2, 1);

            if (!lineok)
            {
                chrlvStanPointPointIntersection(collision_pos, &spBC, &spB0);

                {
                    f32 dx = spB0.x - collision_pos->x;
                    f32 dz = spB0.z - collision_pos->z;

                    spD0 = sqrtf((dx * dx) + (dz * dz));
                }
            }

            spD0 -= camclearance;

            if (camera_dist <= spD0)
            {
                frac = 1.0f;

                while ((0.0f < frac) && (!found))
                {
                    f32 sp90;
                    f32 candidateDist;

                    sp90 = spD0 - camera_dist;

                    candidateDist = ((f32) randomGetNext()) * 2.3283064e-10f;
                    candidateDist *= sp90;
                    candidateDist *= frac;
                    candidateDist += camera_dist;

                    flt_CODE_bss_800799E8.x = (spBC.x * candidateDist) + pos->x;
                    flt_CODE_bss_800799E8.y = pos->y;
                    flt_CODE_bss_800799E8.z = (spBC.z * candidateDist) + pos->z;

                    spC8 = tile;

                    sub_GAME_7F03D058(prop2, 0);

                    lineok = stanTestLineUnobstructed(&spC8, collision_pos->x, collision_pos->z, flt_CODE_bss_800799E8.x, flt_CODE_bss_800799E8.z, 0x13, 0.0f, 1.0f, 0.0f, 1.0f);

                    sub_GAME_7F03D058(prop2, 1);

                    if (lineok)
                    {
                        lineok = stanTestVolume(&spC8, flt_CODE_bss_800799E8.x, flt_CODE_bss_800799E8.z, camclearance, 0x1f, 0.0f, 1.0f);

                        if (lineok < 0)
                        {
                            floorY = stanGetPositionYValue(spC8, flt_CODE_bss_800799E8.x, flt_CODE_bss_800799E8.z);

                            flt_CODE_bss_800799E8.y = (floorY + camclearance) + ((((f32) randomGetNext()) * 2.3283064e-10f) * (185.0f - camclearance));

                            candidateDist = flt_CODE_bss_800799E8.y - pos->y;

                            if (((-1000.0f) < candidateDist) && (candidateDist < 1000.0f))
                            {
                                found = 1;
                            }
                        }
                    }

                    frac -= 0.25f;

                    if (pos);
                }
            }

            angletries++;
        }

        angleRange = M_TAU_F;

        outertries++;
    }

    return found;
}

#include "vista_bond_2/parte_02_bondviewSetCameraMode.inc.c"
#include "vista_bond_2/parte_03_change_player_pos_to_target.inc.c"
#include "vista_bond_2/parte_04_bondviewInitPauseTransition.inc.c"
#include "vista_bond_2/parte_05_trigger_solo_watch_menu.inc.c"
#include "vista_bond_2/parte_06_bondviewProcessInput.inc.c"
#include "vista_bond_2/parte_07_speedboost.inc.c"
#include "vista_bond_2/parte_08_bondviewPlayerTickDamageAndHealth.inc.c"
#include "vista_bond_2/parte_09_MoveBond.inc.c"
#include "vista_bond_2/parte_10_sp220.inc.c"
#include "vista_bond_2/parte_11_bondviewUpdateCameraMatrices.inc.c"
#include "vista_bond_2/parte_12_maybe_mp_interface.inc.c"
#include "vista_bond_2/parte_13_bondviewClearUpperTextDisplayFlag.inc.c"
