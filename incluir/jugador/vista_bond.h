#ifndef _BOND_H_
#define _BOND_H_

#include <ultra64.h>
#include "juego/tipos.h"
#include "personajes/personajes.h"
#include "sistema/matematicas/matrices.h"
#include "menus/opciones.h"
#include "graficos/imagenes.h"

typedef struct invitem_weap
{
	s32 weapon;
} invitem_weap;

typedef struct invitem_prop
{
  PropRecord *prop;
} invitem_prop;

typedef struct invitem_dual
{
	s32 weapon_right;
	s32 weapon_left;
} invitem_dual;

/**
 * We know this is a struct from the compiler auto-generated
 * code to copy structs in bondview.c bondviewKillCurrentPlayer.
 *
 * sizeof == 84 (0x54)
 */
struct collision434 {

    /**
     * Offset 0x00.
     */
    struct StandTile *current_tile_ptr;

    /**
     * Offset 0x04.
     */
    coord3d collision_position;

    /**
     * This affects Bond's movement, but not the viewport.
     * This does not affect boost direction.
     *
     * f[0]: forward component (sin theta) in radians
     * f[1]: zero
     * f[2]: sideways component (cos theta) in radians.
     * Offset 0x10.
     */
    struct coord3d theta_transform;

    /**
     * Some kind of alternative to pos3 (in player struct).
     * Offset 0x1c.
     */
    coord3d pos3;

    /**
     * Offset 0x28.
     */
    f32 collision_radius;

    /**
     * Some kind of alternative to pos (in player struct).
     * Offset 0x2c.
     */
    coord3d pos;

    /**
     * bondviewMoveAnimationTick calculates 4x4 view matrix transform and then writes rotation
     * to this property and applied_view2. Removing the update to this property will fix
     * Bond's camera orientation such that Bond can still turn, but the camera is always
     * locked facing the starting position.
     * Offset 0x38.
     */
    struct coord3d applied_view;

    /**
     * Offset 0x44.
     */
    struct coord3d applied_view2;

    /**
     * Offset 0x50.
     */
    StandTile *current_tile_ptr_for_portals;
};

typedef struct
{
  u8 labels[9][3];
} DirectionLabels;

typedef struct TopMessageLocals
{
  s32 textwidth;
  s32 textheight;
  s32 bottom;
  s32 y;
  s32 x;
} TopMessageLocals;

typedef struct DebugTextBuffers
{
  char angle[0x10];
  char z[0x10];
  char y[0x10];
  char x[0x10];
  char room[0x10];
} DebugTextBuffers;

/**
 * first hand: 0x800c6fd0
*/
struct hand
{
  ITEM_IDS weaponnum;
  ITEM_IDS weaponnum_watchmenu;
  ITEM_IDS previous_weapon;

  s8 weapon_firing_status;

  s8 field_87D;
  s8 field_87E;
  s8 field_87F;

  /**
   * Time holding weapon
  */
  s32 weapon_hold_time;
  s32 field_884;
  s32 field_888;
  s32 field_88C;
  s32 field_890;
  s32 weapon_action_state;
  s32 weapon_current_animation;
  s32 weapon_ammo_in_magazine;
  s32 field_8A0;
  s32 numvisibleshells;
  s32 field_8A8;
  s32 weapon_next_weapon;
  s32 field_8B0;
  s32 weapon_animation_trigger;
  s32 field_8B8;
  f32 field_8BC;
  f32 field_8C0;
  f32 field_8C4;
  f32 field_8C8;
  f32 field_8CC;
  f32 field_8D0;
  f32 field_8D4;
  f32 field_8D8;
  f32 field_8DC;
  f32 field_8E0;
  f32 field_8E4;
  f32 field_8E8;
  Mtxf field_8EC;
  s32 field_92C;
  f32 sway_pos_x;
  f32 sway_pos_y;
  f32 sway_pos_z;
  f32 sway_look_x;
  f32 sway_look_y;
  f32 sway_look_z;
  f32 sway_up_x;
  f32 sway_up_y;
  f32 sway_up_z;
  f32 spring_pos_x;
  f32 spring_pos_y;
  f32 spring_pos_z;
  f32 spring_look_x;
  f32 spring_look_y;
  f32 spring_look_z;
  f32 spring_up_x;
  f32 spring_up_y;
  f32 spring_up_z;
  coord3d blendpos[4];
  coord3d blendlook[4];
  coord3d blendup[4];
  s32 curblendpos;
  f32 dampt;
  f32 blendscale;
  f32 blendscale1;
  s32 sideflag;
  f32 weapon_theta_displacement;
  f32 weapon_verta_displacement;
  s32 field_A24;
  f32 gunofs2_x;
  f32 gunofs2_y;
  f32 gunofs2_z;
  f32 field_A34;
  f32 field_A38;
  f32 field_A3C;
  f32 field_A40;
  ALSoundState * audioHandle;
  s32 field_A48;
  s32 field_A4C;
  s32 field_A50;
  BeamRecord weapon_beam;
  f32 noise;
  f32 field_A84;
  f32 field_A88;
  s32 field_A8C;
  AttachedObj* rocket;
  s32 firedrocket;
  Mtxf gunmtx_camspace;
  // offset 0xad8
  Mtxf throw_item_pos_related;
  // offset 0xb18
  Mtxf throw_item_pos_related_prev;
  coord3d field_B58;
  f32 field_B64;
  s32 field_B68;
  s32 field_B6C;
  s32 field_B70;
  Mtxf *mtxlist;
  s32 field_B78;
  s32 field_B7C;
  s32 field_B80;
  s32 field_B84;
  s32 modeldatas;
  s32 field_B8C;
  s32 field_B90;
  s32 field_B94;
  s32 field_B98;
  s32 field_B9C;
  s32 field_BA0;
  s32 field_BA4;
  s32 field_BA8;
  s32 field_BAC;
  s32 field_BB0;
  s32 field_BB4;
  s32 field_BB8;
  s32 field_BBC;
  s32 field_BC0;
  s32 field_BC4;
  s32 field_BC8;
  s32 field_BCC;
  s32 field_BD0;
  s32 field_BD4;
  s32 field_BD8;
  s32 field_BDC;
  s32 field_BE0;
  s32 field_BE4;
  s32 field_BE8;
  s32 field_BEC;
  s32 field_BF0;
  s32 field_BF4;
  s32 field_BF8;
  s32 field_BFC;
  s32 field_C00;
  s32 field_C04;
  s32 volley;  // Number of bullets discharged in a row. For pistols, it's always 1 even if the fire button is held.
  coord3d item_related;
};

typedef struct InvItem {
    s32 type;

    union {
		struct invitem_weap type_weap;
		struct invitem_prop type_prop;
		struct invitem_dual type_dual;

	} type_inv_item;

    struct InvItem *next;
    struct InvItem *prev;

} InvItem;

typedef struct textoverride {

  /*0x00*/ u32 unk1;
	/*0x04*/ s32 objoffset;
	/*0x08*/ s32 weapon;
	/*0x0c*/ u32 titletext1; //1st title
	/*0x10*/ u32 titletext2;//2nd title
	/*0x14*/ u32 shorttext;
	/*0x18*/ u32 longtext; //longname
	/*0x1c*/ u32 pickuptext;
	/*0x20*/ struct textoverride *next;
	/*0x24*/ struct ObjectRecord *obj;
} textoverride;


typedef struct gunheld {
	s32 weapon1;
	s32 weapon2;
	s32 totaltime;
} gunheld;

#include "vista_bond/parte_02_cameramode.h"
#include "vista_bond/parte_03_field_1AA0.h"
#include "vista_bond/parte_04_kills_this_life.h"
#endif
