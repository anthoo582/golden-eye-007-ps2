#include <ultra64.h>
#include <limits.h>
#include "juego/constantes.h"
#include "juego/tipos.h"
#include "juego/juego.h"
#include "audio/musica.h"
#include "audio/efectos_sonido.h"
#include "jugador/vista_bond.h"
#include "jugador/inventario.h"
#include "armas/armas.h"
#include "datos/datos_objetos_personajes.h"
#include "objetos/objetos.h"
#include "niveles/estado_objetivos.h"
#include "sistema/matematicas/cuaterniones.h"
#include "graficos/banco_imagenes.h"
#include "graficos/rectangulos_texturados.h"
#include "graficos/modos_microcodigo.h"
#include "jugador/jugadores.h"
#include "niveles/nivel.h"
#include "sistema/aleatorio.h"
#include "sistema/matematicas/asinf_acosf.h"
#include "objetos/cargar_modelo_objeto.h"
#include "objetos/manejador_objetos.h"
#include "graficos/imagenes.h"
#include "graficos/texturas.h"
#include "depuracion/manejador_menu_depuracion.h"
#include "graficos/ajustes_video.h"
#include "recursos/textos/LgunE.h"
#include "interfaz/texto.h"
#include "personajes/ia.h"
#include "graficos/modelos.h"
#include "menus/opciones.h"
#include "menus/menu_multijugador.h"
#include "entrada/mandos_juego.h"
#include "sistema/matematicas/matrices.h"
#include "jugador/inventario.h"
#include "colisiones/tiles_colision.h"
#include <gbi_extension.h>


#ifdef REFRESH_PAL
#define THROWN_ITEM_REFRESH_RATE 50
#define DUAL_WIELD_TRIGGER_SWAP_TICKS 24
#define DUAL_WIELD_SINGLE_TRIGGER_SWAP_TICKS 36
#define WATCH_SOUND_DURATION_TICKS 250
#define GUN_SPRING_DAMP 0.9402999877929688f
#define GUN_SPRING_SCALE 0.05970001220703125f
#else
#define THROWN_ITEM_REFRESH_RATE 60
#define DUAL_WIELD_TRIGGER_SWAP_TICKS 20
#define DUAL_WIELD_SINGLE_TRIGGER_SWAP_TICKS 30
#define WATCH_SOUND_DURATION_TICKS 300
#define GUN_SPRING_DAMP 0.95f
#define GUN_SPRING_SCALE 0.050000012f
#endif

extern f32 g_TankShellSpeed;

extern coord3d D_80035C40;
extern coord3d D_80035C4C;
extern coord3d D_80035C58;
extern coord3d D_80035C64;
extern coord3d D_80035C70;
extern coord3d D_80035C7C;
extern coord3d D_80035C88;
extern Vtx D_80035C98;
extern coord3d D_80035CA8;
extern coord3d D_80035CB4;
extern coord3d D_80035EA4;
extern GunModelFileRecord gitem_structs[];
extern struct gun_trigger_state g_ZeroTriggerState;
extern Lights1 g_WeaponEnvmapLight;
extern ALSoundState *g_ImpactSfxStates[NUM_IMPACT_SFX_STATES];
extern struct RicochetSoundsSmall ricochet_sounds_small;
extern struct PunchSounds punch_sounds;
extern struct BulletFleshSounds bullet_flesh_sounds;
extern struct LaserRichochetSounds laser_ricochet_sounds;
extern struct RicochetSoundsLarge ricochet_sounds_large;
extern struct EarWhistleSounds ear_whistle_sounds;
extern struct sfx2 watchlaser_fire_sounds;
extern struct sfx3 knife_throw_sounds;
extern u32 D_80032458;
extern u32 D_80034CA4[];
extern u32 D_80034E0C[];
extern Weapon1PTransformKeyframe throwKnifeDrawBackKeyframes[];
extern Weapon1PTransformKeyframe throwKnifeReleaseKeyframes[];
extern Weapon1PTransformKeyframe grenadeThrowKeyframes[];
extern Weapon1PTransformKeyframe timedMineThrowKeyframes[];
extern Weapon1PTransformKeyframe proxMineThrowKeyframes[];
extern Weapon1PTransformKeyframe remoteMineThrowKeyframes[];
extern Weapon1PTransformKeyframe fistMeleeKeyframes1[];
extern Weapon1PTransformKeyframe fistMeleeKeyframes2[];
extern Weapon1PTransformKeyframe sniperMeleeKeyframes1[];
extern Weapon1PTransformKeyframe sniperMeleeKeyframes2[];
extern Weapon1PTransformKeyframe taserFireKeyFrames[];
extern Weapon1PTransformKeyframe taserRaiseKeyframes[];
extern struct ModelSkeleton skeleton_gun_kf7;

typedef struct ModelHeader {
    s16 unk00;
    s16 Type;
    struct ChrRecord *chr;
    ModelFileHeader *obj;
    RenderPosView *render_pos;
    union ModelRwData **datas;
    f32 scale;
    struct Model *attachedto;
    ModelNode *attachedto_objinst;
} ModelHeader;

void gunCreateBeamForHand(enum GUNHAND hand);
void bullet_path_from_screen_center(coord3d *arg0, coord3d *arg1, enum GUNHAND arg2);
void gunInitProjectileFromPlayer(ObjectRecord *obj, coord3d *targetpos, Mtxf *arg2, coord3d *velocity, Mtxf *arg4);
s32 gunSample1PTransform(Weapon1PTransformKeyframe *keyframes, f32 time, Mtxf *matrix, GUNHAND hand);
void analyzeGEKey(void);
void give_weapon_case_items(void);
struct ModelFileHeader *get_ptr_weapon_model_header_line(ITEM_IDS weapon);
s32 get_ammo_in_hands_weapon(enum GUNHAND hand);
s32 get_ammo_type_for_weapon(ITEM_IDS weapon);
f32 gunSetHorizontalOffset(GUNHAND hand);
f32 get_value_if_watch_is_on_hand_or_not(GUNHAND hand);
void sub_GAME_7F05DA8C(GUNHAND hand, ITEM_IDS weaponnum_watchmenu);
void sub_GAME_7F05E808(GUNHAND hand);
void sub_GAME_7F05EA94(Model *model, s32 val);
void sub_GAME_7F0649D8(enum GUNHAND hand);
void sub_GAME_7F068508(GUNHAND handnum, f32 floor_y_pos);
Vtx *dynAllocateVertices(s32 count);
Mtx *dynAllocateMatrix(void);
void divide3DCoordinates(coord3d *in, f32 divisor, coord3d *out);

#if !defined(VERSION_EU)
void sub_GAME_7F05FB00(enum GUNHAND hand)
{
    struct hand* hand_ptr;
    ObjectRecord* hand_obj_record;

    hand_ptr = &g_CurrentPlayer->hands[hand];
    hand_obj_record = hand_ptr->rocket;

    if (hand_obj_record != NULL)
    {
        objFreePermanently(hand_obj_record, 1);
        hand_ptr->rocket = NULL;
    }
}


extern f32 D_80053DDC;

/*
* Address: 0x7F05FB64
*/
void gunFireTankShell(s32 handnum)
{
    WeaponObjRecord *obj;
    struct hand *hand;
    Mtxf identitymtx;
    coord3d velocity;
    ObjectRecord *tankobj;
    coord3d unscaledvelocity;
    Mtxf shellmtx;
    coord3d screenpos;
    coord3d aimdir;
    PropRecord *playerprop;
    coord3d *prevplayerpos;
    ITEM_IDS weaponid;
    coord3d spawnpos;
    PropRecord *tankprop;

    hand = &g_CurrentPlayer->hands[handnum];

    playerprop = getCurrentPlayerProp();
    prevplayerpos = getCurrentPlayerPrevPos();
    weaponid = getCurrentPlayerWeaponId(handnum);

    matrix_4x4_set_identity(&identitymtx);

    if (weaponid == ITEM_TANKSHELLS) 
    {
        tankprop = get_ptr_for_players_tank();

        if (1);

        if ((tankprop != NULL) && (tankprop->flags & TANK_RUN_STATE_RUNNING)) 
        {
            bondviewSet3dCoord7F07CEB0(&aimdir);
        } 
        else 
        {
            sub_GAME_7F068190(&screenpos, &aimdir);
            mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), &aimdir);
        }

        velocity.x = aimdir.x * g_TankShellSpeed;
        velocity.y = aimdir.y * g_TankShellSpeed;
        velocity.z = aimdir.z * g_TankShellSpeed;

        if (g_ClockTimer > 0) {
            velocity.x += (playerprop->pos.x - prevplayerpos->x) / g_GlobalTimerDelta;
            velocity.y += (playerprop->pos.y - prevplayerpos->y) / g_GlobalTimerDelta;
            velocity.z += (playerprop->pos.z - prevplayerpos->z) / g_GlobalTimerDelta;
        }

        if ((tankprop != NULL) && (tankprop->flags & TANK_RUN_STATE_RUNNING)) 
        {
            tankobj = tankprop->obj;
            spawnpos.x = tankobj->model->render_pos[4].pos.m[3][0];
            spawnpos.y = tankobj->model->render_pos[4].pos.m[3][1];
            spawnpos.z = tankobj->model->render_pos[4].pos.m[3][2];

            mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), &spawnpos);
        } 
        else 
        {
            spawnpos.x = playerprop->pos.x;
            spawnpos.y = playerprop->pos.y;
            spawnpos.z = playerprop->pos.z;
        }

        if ((g_CurrentPlayer && g_CurrentPlayer));

        setSixExplosionAndSmokeEntries();
    } 
    else 
    {
        bullet_path_from_screen_center(&screenpos, &aimdir, handnum);
        mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), &aimdir);

        spawnpos.x = hand->field_B58.x;
        spawnpos.y = hand->field_B58.y;
        spawnpos.z = hand->field_B58.z;

        if (1);

        unscaledvelocity.x = aimdir.x * D_80053DDC;
        unscaledvelocity.y = aimdir.y * D_80053DDC;
        unscaledvelocity.z = aimdir.z * D_80053DDC;

        velocity.x = unscaledvelocity.x * g_GlobalTimerDelta;
        velocity.y = unscaledvelocity.y * g_GlobalTimerDelta;
        velocity.z = unscaledvelocity.z * g_GlobalTimerDelta;

        if (g_ClockTimer > 0) 
        {
            velocity.x += (playerprop->pos.x - prevplayerpos->x) / g_GlobalTimerDelta;
            velocity.y += (playerprop->pos.y - prevplayerpos->y) / g_GlobalTimerDelta;
            velocity.z += (playerprop->pos.z - prevplayerpos->z) / g_GlobalTimerDelta;
        }
    }

    matrix_4x4_copy(&g_CurrentPlayer->hands[handnum].throw_item_pos_related, &shellmtx);

    shellmtx.m[3][0] = 0.0f;
    shellmtx.m[3][1] = 0.0f;
    shellmtx.m[3][2] = 0.0f;

    if (hand->rocket != NULL) 
    {
        obj = (WeaponObjRecord *) hand->rocket;
        hand->firedrocket = 1;
    } 
    else 
    {
        obj = (WeaponObjRecord *) create_new_item_instance_of_model(PROP_CHRROCKET, ITEM_ROCKETROUND);
    }

    if (obj == NULL) 
    {
        return;
    }

    obj->timer = -1;
    obj->runtime_bitflags &= ~RUNTIMEBITFLAG_OWNER;
    obj->runtime_bitflags |= get_cur_playernum() << RUNTIMEBITSHIFT_OWNER;

    gunInitProjectileFromPlayer(obj, &spawnpos, &shellmtx, &velocity, (s32 *) &identitymtx);

    if (obj->runtime_bitflags & RUNTIMEBITFLAG_00000080)
    {
        obj->projectile->flags |= PROJECTILEFLAG_LAUNCHING;

        if (weaponid != ITEM_TANKSHELLS)
        {
            obj->projectile->flags |= PROJECTILEFLAG_00000020;
            obj->projectile->unkB0 = obj->runtime_pos.y;
            obj->projectile->unkB4 = obj->projectile->speed.y;
            obj->projectile->unk10.x = unscaledvelocity.x;
            obj->projectile->unk10.y = unscaledvelocity.y;
            obj->projectile->unk10.z = unscaledvelocity.z;
            obj->projectile->refreshrate = THROWN_ITEM_REFRESH_RATE;

            if (obj->projectile->sounds[0] == NULL)
            {
                sndPlaySfx(g_musicSfxBufferPtr, 1, &obj->projectile->sounds[0]);
            } 
            else if (obj->projectile->sounds[1] == NULL)
            {
                sndPlaySfx(g_musicSfxBufferPtr, 1, &obj->projectile->sounds[1]);
            }
        }
    }
}


/**
 * D_80053DDC belongs to gunFireTankShell, but must sit here
 * immediately ahead of this function's pool for that function to match.
 */
#endif
#include "disparos/parte_02_gunUpdateAndFire.inc.c"
#include "disparos/parte_03_sub_GAME_7F061E18.inc.c"
#include "disparos/parte_04_watchRenderController.inc.c"
#include "disparos/parte_05_gunTickHandState.inc.c"
#include "disparos/parte_06_weapon_action_state.inc.c"
#include "disparos/parte_07_gunTickGameplay.inc.c"
#include "disparos/parte_08_sub_GAME_7F068508.inc.c"
#include "disparos/parte_09_generate_ammo_total_microcode.inc.c"
