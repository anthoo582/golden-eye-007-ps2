/*---------------------------------------------------------------------

	File		propobj.c

	Comments	Prop Objects code.

  ---------------------------------------------------------------------*/

#include <ultra64.h>
#include <PR/R4300.h>
#include <math.h>
#include <PR/libaudio.h>
#include "recursos/comunes/listas_globales.h"
#include "juego/juego.h"
#include "sistema/bucle_principal.h"
#include <limits.h>
#include "audio/musica.h"
#include "memoria/bancos_memoria.h"
#include "audio/efectos_sonido.h"
#include <gbi_extension.h>
#include "objetos/objetos.h"
#include "recursos/textos/LpropobjE.h"
#include "graficos/escenario.h"
#include "graficos/niebla.h"
#include "personajes/comandos_ia_bond.h"
#include "jugador/inventario.h"
#include "jugador/vista_bond.h"
#include "personajes/personajes.h"
#include "personajes/ia.h"
#include "personajes/acciones.h"
#include "datos/datos_objetos_personajes.h"
#include "armas/explosiones.h"
#include "graficos/ajustes_video.h"
#include "graficos/cristales.h"
#include "armas/armas.h"
#include "graficos/banco_imagenes.h"
#include "niveles/nivel.h"
#include "interfaz/idioma.h"
#include "sistema/matematicas/suelo.h"
#include "sistema/matematicas/asinf_acosf.h"
#include "sistema/matematicas/atan2f.h"
#include "sistema/matematicas/matrices.h"
#include "graficos/modelos.h"
#include "objetos/manejador_objetos.h"
#include "niveles/estado_objetivos.h"
#include "jugador/jugadores.h"
#include "sistema/matematicas/cuaterniones.h"
#include "sistema/aleatorio.h"
#include "colisiones/tiles_colision.h"
#include "colisiones/interseccion_tiles.h"
#include "graficos/texturas.h"
#include "interfaz/texto.h"
#include "graficos/almacen_vertices.h"


#if defined(VERSION_JP) || defined(VERSION_EU)
#define MONITOR_TIMER_DELTA g_JP_GlobalTimerDelta
#else
#define MONITOR_TIMER_DELTA g_GlobalTimerDelta
#endif

#if defined(VERSION_JP)
#define OBJECT_INTERACTION_TIMER_DELTA g_JP_GlobalTimerDelta
#else
#define OBJECT_INTERACTION_TIMER_DELTA g_GlobalTimerDelta
#endif

#define PROXIMITY_MINE_TRIGGER_DISTANCE 62500.0f

// aprox 135 deg/s/s divided by 60fps
// (135/60/60/(180/M_PI_F))
#define CAM_ACCEL 0.00065449846f 

// 34.3 deg/s/s
#define AUTOGUN_SPIN_ACCEL_PER_FRAME    0.009973311f

// 2058 deg/s or 5.7 rotations per second
#define AUTOGUN_SPIN_MAX_SPEED          0.5983986f

//If squared speed exceeds this, the rocket stops accelerating. This corresponds to ~166.6 units/s.
#define ROCKET_SPEED_BREAK_THRESHOLD    27777.773f

//Horizontal friction applied when projectile is sliding.
#define PROJECTILE_FRICTION_FACTOR      0.9f

#if defined(VERSION_EU)

#define AUTOGUN_YAW_MAX_SPEED          0.0008377581f

#define AUTOGUN_YAW_ACCEL_PER_FRAME    0.0000139626345f

#define AUTOGUN_PITCH_ACCEL_PER_FRAME  0.0000069813173f

#define AUTOGUN_PITCH_MAX_SPEED        0.00041887906f

#define AUTOGUN_ALERT_ACCEL_PER_FRAME  0.0010471976f

#define AUTOGUN_TRACKING_FRAMES 100

#define TRUCK_TURN_ACCEL_PER_FRAME     0.0001308997f

#define TRUCK_TURN_DECEL_PER_FRAME     0.0002617994f

#define TRUCK_TURN_MAX_SPEED           0.007853982f

#define PROJECTILE_LIFETIME_FRAMES 2000

#define GRENADE_SMOKE_FRAMES 0xFB

#define CCTV_ALARM_FRAMES 250.0f

#else

// 2.4 deg/s (2.4/60/(180/M_PI_F}))
#define AUTOGUN_YAW_MAX_SPEED          0.00069813174f

// 2.4 deg/s/s (2.4/60/60/(180/M_PI_F))
#define AUTOGUN_YAW_ACCEL_PER_FRAME    0.000011635529f

// 1.2 deg/s 
#define AUTOGUN_PITCH_ACCEL_PER_FRAME  0.0000058177643f

// 1.2 deg/s/s 
#define AUTOGUN_PITCH_MAX_SPEED        0.00034906587f

//Faster rotation when autogun is actively tracking. 3 deg/s
#define AUTOGUN_ALERT_ACCEL_PER_FRAME  0.0008726647f

#define AUTOGUN_TRACKING_FRAMES 120

//0.375 deg/s/s - hmm, wheels maybe?
#define TRUCK_TURN_ACCEL_PER_FRAME     0.000109083085f

//0.75 deg/s/s
#define TRUCK_TURN_DECEL_PER_FRAME     0.00021816617f

// 22.5 deg/s 
#define TRUCK_TURN_MAX_SPEED           0.006544985f

// 40 seconds
#define PROJECTILE_LIFETIME_FRAMES 2400

#define GRENADE_SMOKE_FRAMES 301

#define CCTV_ALARM_FRAMES 300.0f

#endif


/* From the decomp.me ctx -- not present in any repo header. Without the macro,
 * C89 turns U32_TO_F32(...) into an implicit function call (5 sites, ~31 insns
 * short, wrong FP allocation everywhere downstream). */
#define U32MAX 4294967295
#define U32_TO_F32(x) (x*(1.0f/U32MAX))

/* The two named pool constants from the retired GLOBAL_ASM block. Both are the
 * compiler's own literal pool regenerated from these literals (menu18 precedent);
 * value 0x3e8e38e4 = 0.27777779f in both slots of the shipped pool. */
#define ROCKET_INITIAL_GRAVITY_MODIFIER  0.27777779f
#define PROP_PROJECTILE_GRAVITY_MODIFIER 0.27777779f

/* 0x80030AC8 */ s32 alarm_timer = 0;
/* 0x80030ACC */ s32 *ptr_alarm_sfx = 0;
/* 0x80030AD0 */ f32 toxic_gas_sound_timer = 0.0;
/* 0x80030AD4 */ s32 activate_gas_sound_timer = FALSE;
/* 0x80030AD8 */ coord3d gasLeakSource = { 0.0f, 0.0f, 0.0f };
/* 0x80030ADC */ s32 D_80030ADC = 0;
/* 0x80030AE0 */ f32 gasLeakTimer = 0.0f;
/* 0x80030AE4 */ ALSoundState *ptr_gas_sound = NULL;
/* 0x80030AE8 */ s32 clock_drawn_flag = 1;
/* 0x80030AEC */ s32 clock_enable = 0;
/* 0x80030AF0 */ f32 clock_time = 0;
/* 0x80030AF4 */ s32 g_RemoteMineOwnerTriggerFlag = 0;
/* 0x80030AF8 */ s32 g_NextWeaponSlot = 0; // numbers between 0 and 30
/* 0x80030AFC */ s32 g_NextHatSlot = 0;
/* 0x80030B00 */ ObjectRecord *g_LevelLoadPropSwitch = NULL;
/* 0x80030B04 */ LockDoorRecord *g_LevelLoadPropLockDoor = NULL;
/* 0x80030B08 */ ObjectRecord *g_LevelLoadPropSafeItem = NULL;
/* 0x80030B0C */ struct PropRecord * D_80030B0C = NULL;
/* 0x80030B10 */ s32 bodypartshot = 0xFFFFFFFF;
/* 0x80030B14 */ f32 F_80030B14 = 1.0;
/* 0x80030B18 */ f32 F_80030B18 = 1.0;
/* 0x80030B1C */ f32 g_AutogunPendingDamageTick = 1.0;
/* 0x80030B20 */ f32 g_AutogunDamageScalar = 1.0;
/* 0x80030B24 */ f32 F_80030B24 = 1.0;

/*
* Set on level load.
*/
f32 g_SoloAmmoMultiplier = 1.0;

extern struct ModelAnimation *animation_table_ptrs2[];

struct tvcmd {
    u32 type;
    s32 time;
    u32 arg2;
};

// Forward declarations.

s32 updateDoorDisplacement(DoorRecord* door);
s32 objGetShotsTaken(ObjectRecord *);
void sub_GAME_7F04AC20(PropRecord *prop, ModelRenderData *, s32 arg2);
bool chrobjSeparatingAxisTheorem(rect4f* rect1, s32 numvertices0, rect4f* rect2, s32 numvertices1);
void chrobjSndCreatePostEvent(ALSoundState *state, coord3d *pos, f32 low, f32 high);
void remove_obj_from_temp_proxmine_table(WeaponObjRecord* proxy);
void add_obj_to_temp_proxmine_table(WeaponObjRecord* proxy);
s32 sub_GAME_7F042EB4(struct ObjectRecord *arg0, f32 *arg1, struct coord3d *arg2, struct coord3d *arg3, s32 arg4, s32 arg5);
s32 objTryMovePropWithCollision(ObjectRecord *obj, coord3d *arg1, coord3d *arg2, coord3d *arg3, s32 arg4);
s32 handles_projectile_motion(struct ObjectRecord *arg0, coord3d *arg1, coord3d *arg2, coord3d *arg3, s32 arg4, s32 arg5);
void objSettle(struct ObjectRecord *arg0, struct coord3d *arg1);
void door7F054FB4(struct DoorRecord *arg0);
void door7F0526EC(DoorRecord *door, Mtxf *rhs);
void objBreakCCTVGlass(ObjectRecord *obj);
void save_img_index_to_obj_ani_slot(MonitorRecord *mon, void *unk88);
void save_ptr_monitor_ani_code_to_obj_ani_slot(MonitorRecord *mon, void *image);
s32 sub_GAME_7F06C010(ModelHitEntry **entryptr, coord3d *modelRayStart, coord3d *modelRayDir, Model **outModel, ModelNode **outNode);
AmmoCrateRecord *ammocrateAllocate(void);
ModelNode* sub_GAME_7F04B478(ObjectRecord* obj);
bool sub_GAME_7F04B590(ModelFileHeader* arg0, ModelNode* arg1);
void detonate_proxmine_In_range(coord3d *pos);
void doorDeactivatePortal(DoorRecord *door);
void doorSetOpenState(DoorRecord *door, s32 state);
s32  sub_GAME_7F053894(coord3d *pos, f32 low, f32 high);
void sub_GAME_7F053A3C(DoorRecord *door);

// End forward declarations.

u32 chrObjRandomGetNext(void);

/* PD: projectileFree (similar but not the same structure) */
void projectileFree(Projectile* projectile)
{
    ALSoundState* sound1;
    ALSoundState* sound2;

    if (projectile->flags & PROJECTILEFLAG_LAUNCHING)
    {
        sound1 = projectile->sounds[0];
        if ((sound1 != 0) && (sndGetPlayingState((ALSoundState* ) sound1) != 0))
        {
            sndDeactivate((ALSoundState* ) projectile->sounds[0]);
        }

        sound2 = projectile->sounds[1];
        if ((sound2 != 0) && (sndGetPlayingState((ALSoundState* ) sound2) != 0))
        {
            sndDeactivate((ALSoundState* ) projectile->sounds[1]);
        }
    }
    projectile->flags |= PROJECTILEFLAG_FREE;
}


void projectileReset(Projectile *projectile)
{
    projectile->flags = 0;

    projectile->speed.x = 0.0f;
    projectile->speed.y = 0.0f;
    projectile->speed.z = 0.0f;

    projectile->unk10.x = 0.0f;
    projectile->unk10.y = 0.0f;
    projectile->unk10.z = 0.0f;

    projectile->unk1C = 0.0f;

    projectile->unk60 = 1.0f;
    projectile->ownerprop = NULL;
    projectile->unk8C = 0.05f;
    projectile->unk90 = 0;
    projectile->unk94 = 0.0f;
    projectile->lastSfxTimer = -1;
    projectile->soundSlot = 0;
    projectile->unkA8 = 0;
    projectile->unkAC = -1;
    projectile->droptype = DROPTYPE_DEFAULT;
    projectile->refreshrate = 0;
    projectile->unkC0 = 1.0f;
    projectile->unkC4 = 1.0f;
    projectile->unkC8 = 1.0f;
    projectile->age = 0;
    projectile->obj = 0;
    projectile->unkE8 = 0;
}


Projectile *projectileAllocate(void)
{
    s32 bestindex;
    s32 i;

    bestindex = -1;

    // Happy path - find one that is already free
    for (i = 0; i < PROJECTILES_ARR_MAX; i++)
    {
        if (g_Projectiles[i].flags & PROJECTILEFLAG_FREE)
        {
            projectileReset(g_Projectiles + i);
            return (g_Projectiles + i);
        }
    }

    // Find one with the lowest unkE8 (some kind of age/timer?)
    // and some other conditions
    for (i = 0; i < PROJECTILES_ARR_MAX; i++)
    {
        if (g_Projectiles[i].obj && (bestindex < 0 || g_Projectiles[i].unkE8 < g_Projectiles[bestindex].unkE8))
        {
            bestindex = i;
        }
    }

    if (bestindex >= 0)
    {
        // Reset and return it
        objFreeEmbedmentOrProjectile(g_Projectiles[bestindex].obj->prop);
        g_Projectiles[bestindex].obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;

        projectileReset(g_Projectiles + bestindex);
        return (g_Projectiles + bestindex);
    }
    else
    {
        return NULL;
    }
}


void sub_GAME_7F03FDA8(PropRecord *prop)
{
    ObjectRecord *po = prop->obj; //canonical name
    if (po->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED)
    {
        #ifdef DEBUG
        assert(po->move.attach->fallinfo==NULL);
        #endif
        po->embedment->projectile = projectileAllocate();
    }
    else if ((po->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) == 0)
    {
        po->projectile = projectileAllocate();

        if (po->projectile)
        {
            po->runtime_bitflags |= RUNTIMEBITFLAG_HASPROJECTILE;
        }
    }
}


void projectileSetSticky(PropRecord *prop)
{
    ObjectRecord *obj = prop->obj;
    Projectile *projectile = NULL;

    if (obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED)
    {
        projectile = obj->embedment->projectile;
    }
    else if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
    {
        projectile = obj->projectile;
    }

    if (projectile)
    {
        projectile->flags |= PROJECTILEFLAG_STICKY;
        if (prop->stan)
        {
            projectile->unkCC[0] = prop->stan->room;
            projectile->unkCC[1] = 0xFF;
            return;
        }
        projectile->unkCC[0] = 0xFFU;
    }
}


void embedmentFree(Embedment *embedment)
{
    embedment->flags |= EMBEDMENTFLAG_FREE;
}


Embedment *embedmentAllocate(void)
{
    s32 i;

    for (i = 0; i < EMBEDMENT_ARR_MAX; i++)
    {
        if (g_Embedments[i].flags & 1)
        {
            g_Embedments[i].flags = 0;
            g_Embedments[i].projectile = NULL;
            return &g_Embedments[(u32)i];
        }
    }

    return NULL;
}


/**
 * This doesn't exactly return the number of shots taken but it's the best way
 * to describe the behaviour of the function without writing a novel into the
 * function's name.
 *
 * The number returned is 0 when at full health and only ever increments as the
 * object takes damage. While healthy, the number scales from 0 to 4 based on
 * how close it is to being destroyed, where 4 is destroyed. After being
 * destroyed, the number increments at 1 per shot up to a max of 12.
 */

s32 objGetShotsTaken(ObjectRecord *obj)
{
    if (!(obj->state & PROPSTATE_DESTROYED))
    {
        return (obj->maxdamage * 3.0f) / obj->damage;
    }

    return obj->maxdamage + 4.0f;
}


/**
 * Return 0 if not destroyed
 * Return 1 if at destroyed level 1
 * Return 2 if at destroyed level 2
 * Return 3 if at destroyed level 3
 *
 * Each destroyed level is a new phase of visual brokenness. Typically the
 * object is destroyed and it looks broken (level 1), then after a couple of
 * shots it enters level 2, and a few shots later level 3.
 *
 * While healthy, damage goes from 0 to maxdamage (eg. 1000) but this function
 * returns 0 due to the if statement.
 *
 * When destroyed, damage is reset to 0 then incremented at one unit per shot,
 * so four shots causes it to enter a new destroyed level.
 */

s32 objGetDestroyedLevel(ObjectRecord *obj)
{
    if (!(obj->state & PROPSTATE_DESTROYED))
    {
        return 0; //if Not Dead
    }
    return ((s32) obj->maxdamage >> 2) + 1;
}


ModelRoData_BoundingBoxRecord *chrobjGetBboxFromObjFile(ModelFileHeader *obj)
{
    ModelNode *mdlnext;

    if (obj->RootNode->Child)
    {
        //for each next node, check for BBox
        for (mdlnext = obj->RootNode->Child; mdlnext; mdlnext = mdlnext->Next)
        {
            if (mdlnext->Opcode == MODELNODE_OPCODE_BBOX)
            {
                return mdlnext->Data;
            }
        }

        //none found, check FIRST child
        if (obj->RootNode->Child->Child)
        {
            //for each next node, check for BBox
            for (mdlnext = obj->RootNode->Child->Child; mdlnext; mdlnext = mdlnext->Next)
            {
                if (mdlnext->Opcode == MODELNODE_OPCODE_BBOX)
                {
                    return mdlnext->Data;
                }
            }
        }
    }
    return NULL;
}


struct ModelRoData_BoundingBoxRecord* chrobjGetBboxFromObjectRecord(ObjectRecord *arg0)
{
    return (struct ModelRoData_BoundingBoxRecord *)chrobjGetBboxFromObjFile(arg0->model->obj);
}


void set_color_shading_from_tile(PropRecord *prop, u8 col[4])
{
    s32 tmp;
    s32 min;
    s32 med;
    s32 max;
    s32 tmp2;
    s32 range;

    copy_tile_RGB_as_24bit(prop->stan, prop->pos.x, prop->pos.z, col);

    tmp = (col[0] * 79 + col[1] * 156 + col[2] * 21) >> 8;
    col[3] = (255 - tmp) * 0.75f;

    max = 0;
    min = 0;
	med = 0;

	if (col[1] > col[0]) {
		max = 1;
	} else {
		min = 1;
	}

	if (col[2] > col[max]) {
		med = max;
		max = 2;
	} else if (col[2] > col[min]) {
		med = 2;
	} else {
		med = min;
		min = 2;
	}

	if (col[max] > 0) {
		tmp2 = col[med] * (col[max] - col[min]) / col[max];
		range = col[max] - col[min];
		col[min] = 0;
		col[med] = tmp2;
		col[max] = range;
	}

    col[0] >>= 1;
    col[1] >>= 1;
    col[2] >>= 1;
}


/*
 * Address: 0x7F0402B4
*/
void sub_GAME_7F0402B4(PropRecord *prop, rgba_u8 *color)
{
    struct DoorRecord *door = prop->door;
    if (door->flags & 0x400 ){ return; }

    set_color_shading_from_tile(prop, color);
    color->r >>= 1;
    color->g >>= 1;
    color->b >>= 1;
}


void update_color_shading(rgba_u8 *dest, rgba_u8 *src)
{
    s32 val_diff;
    s32 val_new;
    s32 i;

    for (i = 0; i < 4; i++)
    {
        val_diff = (src->rgba[i] - dest->rgba[i]);
        val_new = dest->rgba[i] + ((val_diff + 7) >> 3);
        dest->rgba[i] = val_new;
    }
}


/*
 * Address: 0x7F040384
*/
void lerp_rgba_s32_with_rgba_f32(rgba_s32* dest, s32 enable, rgba_f32* src)
{
    if (enable == 1)
    {
        src->r *= 255.0f;
        src->g *= 255.0f;
        src->b *= 255.0f;

        if (1) { dest->r = (s32)((src->a * (src->r - dest->r)) + dest->r); }
        if (1) { dest->g = (s32)((src->a * (src->g - dest->g)) + dest->g); }
        if (1) { dest->b = (s32)((src->a * (src->b - dest->b)) + dest->b); }
        dest->a = (s32)((src->a * (255.0f - dest->a)) + dest->a);
    }
}


/**
 * Address 0x7F040484.
*/
void chrobjCollisionRelated(ObjectRecord *obj)
{
    struct ModelRoData_BoundingBoxRecord *bbox;
    Mtxf sp24;

    if (obj->ptr_allocated_collisiondata_block != NULL)
    {
        bbox = chrobjGetBboxFromObjectRecord(obj);
        matrix_4x4_copy(&obj->mtx, &sp24);
        matrix_4x4_set_position(&obj->runtime_pos, &sp24);
        sub_GAME_7F03F540(bbox, &sp24, &obj->ptr_allocated_collisiondata_block->polygon, obj->ptr_allocated_collisiondata_block);

        obj->ptr_allocated_collisiondata_block->bottom = obj->runtime_pos.f[1] + chrpropSumMatrixPosY(bbox, &sp24);
        obj->ptr_allocated_collisiondata_block->top = obj->runtime_pos.f[1] + chrpropSumMatrixNegY(bbox, &sp24);

        if (obj->type == PROPDEF_AIRCRAFT)
        {
            obj->ptr_allocated_collisiondata_block->bottom -= 200.0f;
        }
    }
}


PropRecord* objInit(ObjectRecord* obj, ModelFileHeader* model_header, PropRecord* prop, Model* model)
{
    if (prop == NULL)
    {
        prop = chrpropAllocate();
    }

    if (model == NULL)
    {
        if (obj->type == PROPDEF_AIRCRAFT)
        {
            model = modelmgrInstantiateModelWithAnim(model_header);
        }
        else
        {
            model = modelmgrInstantiateModel(model_header);
        }
    }

    if ((prop != NULL) && (model != NULL))
    {
        obj->model = model;
        obj->ptr_allocated_collisiondata_block = NULL;

        if (obj->flags & 0x100)
        {
            obj->ptr_allocated_collisiondata_block = mempAllocBytesInBank(0x50U, MEMPOOL_STAGE);
            obj->state = (u8) (obj->state | PROPSTATE_EXT_COLISION_BLOCK);
        }
        else
        {
            obj->state = (u8) (obj->state & 0xFFF7);
        }

        obj->prop = prop;
        obj->projectile = NULL;

        obj->shadecol.r = 0;
        obj->shadecol.g = 0;
        obj->shadecol.b = 0;
        obj->shadecol.a = 0;

        obj->nextcol.r = 0;
        obj->nextcol.g = 0;
        obj->nextcol.b = 0;
        obj->nextcol.a = 0;

        obj->maxdamage = 0.0f;
        *((s16*)&obj->model->unk00) = -1;
        obj->model->chr = NULL;
        modelSetScale(obj->model, PitemZ_entries[obj->obj].scale);
        prop->type = 1;
        prop->obj = obj;
        prop->pos.x = 0.0f;
        obj->runtime_pos.x = 0.0f;
        prop->pos.y = 0.0f;
        obj->runtime_pos.y = 0.0f;
        prop->pos.z = 0.0f;
        obj->runtime_pos.z = 0.0f;
        prop->stan = NULL;
    }
    else
    {
        if (model != NULL)
        {
            if (obj->type == PROPDEF_AIRCRAFT)
            {
                clear_aircraft_model_obj(model);
            }
            else
            {
                clear_model_obj(model);
            }
        }

        if (prop != NULL)
        {
            chrpropFree(prop);
            prop = NULL;
        }
    }

    return prop;
}


PropRecord* objInitWithModelDef(ObjectRecord* object, ModelFileHeader* header)
{
  return objInit(object, header, 0, 0);
}


PropRecord* objInitWithAutoModel(ObjectRecord* obj)
{
    return objInitWithModelDef(obj, PitemZ_entries[obj->obj].header);
}


// Changes the color shade on the object, e.g. when walking in a darker area or under a colored light.
void objChangeShading(ObjectRecord* obj, coord3d* pos, Mtxf* matrix, StandTile* stan) {

    PropRecord *prop = obj->prop;

    matrix_4x4_copy(matrix, &obj->mtx);

    obj->runtime_pos.x = prop->pos.x = pos->x;
    obj->runtime_pos.y = prop->pos.y = pos->y;
    obj->runtime_pos.z = prop->pos.z = pos->z;

    prop->stan = stan;

    sub_GAME_7F0402B4(obj->prop, &obj->nextcol);

    obj->shadecol.r = obj->nextcol.r;
    obj->shadecol.g = obj->nextcol.g;
    obj->shadecol.b = obj->nextcol.b;
    obj->shadecol.a = obj->nextcol.a;
}


// Unreferenced function (unused)
void sub_GAME_7F0407F4(ObjectRecord* obj, coord3d* pos, Mtxf* matrix, StandTile* stan)
{
    u32 a; // Adds 4 bytes to the stack so it matches. Could be anything 4 bytes long.
    struct ModelRoData_BoundingBoxRecord *modelunk = chrobjGetBboxFromObjFile(obj->model->obj);

    pos->y = stanGetPositionYValue(stan, pos->x, pos->z) + 4.0f;
    pos->y = pos->y - chrpropSumMatrixPosY(modelunk, matrix);

    objChangeShading(obj, pos, matrix, stan);
    chrobjCollisionRelated(obj);
}


//moveToPad
void sub_GAME_7F04088C(ObjectRecord *baseobj, struct coord3d *pos, Mtxf *matrix, StandTile *stan, struct coord3d *pos2)
{
    int padd[1];
    ModelRoData_BoundingBoxRecord *modelBoundingBox;
    f32 xmax;
    f32 ymin;
    coord3d newPos;
    StandTile *mStan;
    Mtxf mtxcopy;

    modelBoundingBox = chrobjGetBboxFromObjFile(baseobj->model->obj);
    xmax = chrpropBBOXGetYmin(modelBoundingBox);
    ymin = chrpropBBOXGetYmax(modelBoundingBox);
    mStan = stan;

    if (baseobj->flags & 4)
    {
        matrix_4x4_set_rotation_around_z(M_PI, &mtxcopy);
        matrix_4x4_multiply_in_place(matrix, &mtxcopy);
        newPos.x = pos2->f[0] - (mtxcopy.m[1][0] * ymin);
        newPos.y = pos2->f[1] - (mtxcopy.m[1][1] * ymin);
        newPos.z = pos2->f[2] - (mtxcopy.m[1][2] * ymin);
    }
    else if (baseobj->flags & 8)
    {
        matrix_4x4_copy(matrix, &mtxcopy);
        newPos.x = pos2->f[0] - (mtxcopy.m[1][0] * xmax);
        newPos.y = pos2->f[1] - (mtxcopy.m[1][1] * xmax);
        newPos.z = pos2->f[2] - (mtxcopy.m[1][2] * xmax);
    }
    else
    {
        ObjectRecord *roomObj;
        f32 distfromTileCenter;
        f32 byrefA;
        f32 byrefB;
        f32 byrefC;
        f32 byrefD;

        distfromTileCenter = stanGetPositionYValue(mStan, pos->f[0], pos->f[2]);

        matrix_4x4_copy(matrix, &mtxcopy);
        newPos.x = pos2->f[0] - (mtxcopy.m[1][0] * xmax);
        newPos.z = pos2->f[2] - (mtxcopy.m[1][2] * xmax);
        roomObj  = sub_GAME_7F03FAB0(pos, stan->room);

        if (roomObj)
        {
            PropRecord *roomObjProp = roomObj->prop;
            chraiGetCollisionBounds(roomObjProp, &byrefA, &byrefB, &byrefC, &byrefD);

            if ((distfromTileCenter < byrefC) && (byrefD < ((mtxcopy.m[1][1] * (ymin - xmax)) + distfromTileCenter + 4.0f)))
            {
                newPos.y = byrefC - (mtxcopy.m[1][1] * xmax);
                baseobj->runtime_bitflags |= RUNTIMEBITFLAG_00008000;
            }
            else
            {
                newPos.y = (distfromTileCenter - (mtxcopy.m[1][1] * xmax)) + 4.0f;
            }
        }
        else
        {
            newPos.y = (distfromTileCenter - (mtxcopy.m[1][1] * xmax)) + 4.0f;
        }
    }

    if (!(baseobj->flags2 & 1) && walkTilesBetweenPoints_NoCallback(&mStan, pos->f[0], pos->f[2], newPos.x, newPos.z))
    {
        objChangeShading(baseobj, &newPos, &mtxcopy, mStan);
    }
    else
    {
        objChangeShading(baseobj, pos, &mtxcopy, stan);
        if ((baseobj->flags2 & 1) || (baseobj->flags & 0x1000))
        {
            baseobj->runtime_pos.x = newPos.x;
            baseobj->runtime_pos.y = newPos.y;
            baseobj->runtime_pos.z = newPos.z;
        }
        #ifdef DEBUG
        else
        {
            osSyncPrintf("prop not positioned correctly!\n");
        }
        #endif
    }

    chrobjCollisionRelated(baseobj);
}


void sub_GAME_7F040BA0(ObjectRecord *obj, coord3d *pos, Mtxf *arg2, StandTile *stan2, coord3d *pos2)
{
    Mtxf *sp6C_ptr;
    f32 (*sp6Cm_ptr)[4];
    f32 spBC;
    coord3d posdiff;
    StandTile *stan;
    Mtxf matrix;
    Mtxf sp2C;

    spBC = chrpropBBOXGetZmin(chrobjGetBboxFromObjFile(obj->model->obj));
    stan = stan2;
    sp6C_ptr = &matrix;

    matrix_4x4_set_rotation_around_x(4.712389f, sp6C_ptr);

    sp6Cm_ptr = matrix.m;

    matrix_4x4_set_rotation_around_y(M_PI_F, &sp2C);
    matrix_4x4_multiply_in_place(&sp2C, sp6C_ptr);
    matrix_4x4_multiply_in_place(arg2, &matrix);

    posdiff.x = pos2->x - (sp6Cm_ptr[2][0] * spBC);
    posdiff.y = pos2->y - (sp6Cm_ptr[2][1] * spBC);
    posdiff.z = pos2->z - (sp6Cm_ptr[2][2] * spBC);

    if ((!(((s32) obj->flags2) & 1)) && (walkTilesBetweenPoints_NoCallback(&stan, pos->x, pos->z, posdiff.x, posdiff.z) != 0))
    {
        objChangeShading(obj, &posdiff, &matrix, stan);
    }
    else
    {
        objChangeShading(obj, pos, &matrix, stan2);
        obj->runtime_pos.x = posdiff.x;
        obj->runtime_pos.y = posdiff.y;
        obj->runtime_pos.z = posdiff.z;
    }

    chrobjCollisionRelated(obj);
}


void objFreeEmbedmentOrProjectile(PropRecord *prop)
{
    ObjectRecord *obj = prop->obj;
    if (obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED)
    {
        if (obj->embedment)
        {
            if (obj->embedment->projectile)
            {
                projectileFree(obj->embedment->projectile);
            }
            #ifdef DEBUG
            else
            {
                osSyncPrintf("ERROR: PROPHIDD_ATTACHED was, but move.attach was NULL\a\n");
            osSyncPrintf("po->obj=%d\n", obj->obj);
                osSyncPrintf("p->flags=%08x\n", prop->flags);
                osSyncPrintf("po->flags2=%08x\n", obj->flags2);
                osSyncPrintf("p->timetoregen=%d\n", prop->timetoregen);
            }
            #endif

            embedmentFree(obj->embedment);
        }
        obj->embedment = NULL;
        obj->runtime_bitflags &= ~RUNTIMEBITFLAG_EMBEDDED;
    }
    else if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
    {
        projectileFree(obj->projectile);
        obj->projectile = NULL;
        obj->runtime_bitflags &= ~RUNTIMEBITFLAG_HASPROJECTILE;
    }
}

#include "objetos/parte_02_objFree.inc.c"
#include "objetos/parte_03_objTryMovePropWithCollision.inc.c"
#include "objetos/parte_04_objUpdateThrowKnifeSound.inc.c"
#include "objetos/parte_05_prop_obj.inc.c"
#include "objetos/parte_06_objTick.inc.c"
#include "objetos/parte_07_Rocket.inc.c"
#include "objetos/parte_08_type.inc.c"
#include "objetos/parte_09_update_color_shading.inc.c"
#include "objetos/parte_10_process_monitor_animation_microcode.inc.c"
#include "objetos/parte_11_objDeform.inc.c"
#include "objetos/parte_12_bgTestHitOnObj.inc.c"
#include "objetos/parte_13_sub_GAME_7F04E720.inc.c"
#include "objetos/parte_14_generate_language_specific_text_for_weapon.inc.c"
#include "objetos/parte_15_weaponCreate.inc.c"
#include "objetos/parte_16_door7F0526EC.inc.c"
#include "objetos/parte_17_doorActivate.inc.c"
#include "objetos/parte_18_countdownTimerSetValue.inc.c"
