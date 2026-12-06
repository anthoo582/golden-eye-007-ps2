#ifdef AIPARSE
char *ANIMATIONS_ToString[] = {
    "ANIM_idle",
    "ANIM_fire_standing",
    "ANIM_fire_standing_fast",
    "ANIM_fire_hip",
    "ANIM_fire_shoulder_left",
    "ANIM_fire_turn_right1",
    "ANIM_fire_turn_right2",
    "ANIM_fire_kneel_right_leg",
    "ANIM_fire_kneel_left_leg",
    "ANIM_fire_kneel_left",
    "ANIM_fire_kneel_right",
    "ANIM_fire_roll_left",
    "ANIM_fire_roll_right1",
    "ANIM_fire_roll_left_fast",
    "ANIM_hit_left_shoulder",
    "ANIM_hit_right_shoulder",
    "ANIM_hit_left_arm",
    "ANIM_hit_right_arm",
    "ANIM_hit_left_hand",
    "ANIM_hit_right_hand",
    "ANIM_hit_left_leg",
    "ANIM_hit_right_leg",
    "ANIM_death_genitalia", /* Thank you Mr. Botwood", here is your award */
    "ANIM_hit_neck",
    "ANIM_death_neck",
    "ANIM_death_stagger_back_to_wall",
    "ANIM_death_forward_face_down",
    "ANIM_death_forward_spin_face_up",
    "ANIM_death_backward_fall_face_up1",
    "ANIM_death_backward_spin_face_down_right",
    "ANIM_death_backward_spin_face_up_right",
    "ANIM_death_backward_spin_face_down_left",
    "ANIM_death_backward_spin_face_up_left",
    "ANIM_death_forward_face_down_hard",
    "ANIM_death_forward_face_down_soft",
    "ANIM_death_fetal_position_right",
    "ANIM_death_fetal_position_left",
    "ANIM_death_backward_fall_face_up2",
    "ANIM_side_step_left",
    "ANIM_fire_roll_right2",
    "ANIM_walking",
    "ANIM_sprinting",
    "ANIM_running",
    "ANIM_bond_eye_walk",
    "ANIM_bond_eye_fire",
    "ANIM_bond_watch",
    "ANIM_surrendering_armed",
    "ANIM_surrendering_armed_drop_weapon",
    "ANIM_fire_walking",
    "ANIM_fire_running",
    "ANIM_null50", /* invalid slot */
    "ANIM_null51", /* invalid slot */
    "ANIM_fire_jump_to_side_left",
    "ANIM_fire_jump_to_side_right",
    "ANIM_hit_butt_long",
    "ANIM_hit_butt_short",
    "ANIM_death_head",
    "ANIM_death_left_leg",
    "ANIM_slide_right",
    "ANIM_slide_left",
    "ANIM_jump_backwards",
    "ANIM_extending_left_hand",
    "ANIM_fire_throw_grenade",
    "ANIM_spotting_bond", /* used by chr ai command guard_points_at_bond */
    "ANIM_look_around",   /* used by chr ai command GUARD_ANIM_LOOKS_AROUND_SELF */
    "ANIM_fire_standing_one_handed_weapon",
    "ANIM_fire_standing_draw_one_handed_weapon_fast",
    "ANIM_fire_standing_draw_one_handed_weapon_slow",
    "ANIM_fire_hip_one_handed_weapon_fast",
    "ANIM_fire_hip_one_handed_weapon_slow",
    "ANIM_fire_hip_forward_one_handed_weapon",
    "ANIM_fire_standing_right_one_handed_weapon",
    "ANIM_fire_step_right_one_handed_weapon",
    "ANIM_fire_standing_left_one_handed_weapon_slow",
    "ANIM_fire_standing_left_one_handed_weapon_fast",
    "ANIM_fire_kneel_forward_one_handed_weapon_slow",
    "ANIM_fire_kneel_forward_one_handed_weapon_fast",
    "ANIM_fire_kneel_right_one_handed_weapon_slow",
    "ANIM_fire_kneel_right_one_handed_weapon_fast",
    "ANIM_fire_kneel_left_one_handed_weapon_slow",
    "ANIM_fire_kneel_left_one_handed_weapon_fast",
    "ANIM_fire_kneel_left_one_handed_weapon",
    "ANIM_aim_walking_one_handed_weapon",
    "ANIM_aim_walking_left_one_handed_weapon",
    "ANIM_aim_walking_right_one_handed_weapon",
    "ANIM_aim_running_one_handed_weapon",
    "ANIM_aim_running_right_one_handed_weapon",
    "ANIM_aim_running_left_one_handed_weapon",
    "ANIM_aim_sprinting_one_handed_weapon",
    "ANIM_running_one_handed_weapon",
    "ANIM_sprinting_one_handed_weapon",
    "ANIM_null91", /* invalid slot */
    "ANIM_null92", /* invalid slot */
    "ANIM_null93", /* invalid slot */
    "ANIM_null94", /* invalid slot */
    "ANIM_null95", /* invalid slot */
    "ANIM_null96", /* invalid slot */
    "ANIM_draw_one_handed_weapon_and_look_around",
    "ANIM_draw_one_handed_weapon_and_stand_up",
    "ANIM_aim_one_handed_weapon_left_right",
    "ANIM_cock_one_handed_weapon_and_turn_around",
    "ANIM_holster_one_handed_weapon_and_cross_arms",
    "ANIM_cock_one_handed_weapon_turn_around_and_stand_up",
    "ANIM_draw_one_handed_weapon_and_turn_around",
    "ANIM_step_foward_and_hold_one_handed_weapon",
    "ANIM_holster_one_handed_weapon_and_adjust_suit",
    "ANIM_idle_unarmed",
    "ANIM_walking_unarmed",
    "ANIM_fire_walking_dual_wield",
    "ANIM_fire_walking_dual_wield_hands_crossed",
    "ANIM_fire_running_dual_wield",
    "ANIM_fire_running_dual_wield_hands_crossed",
    "ANIM_fire_sprinting_dual_wield",
    "ANIM_fire_sprinting_dual_wield_hands_crossed",
    "ANIM_walking_female",
    "ANIM_running_female",
    "ANIM_fire_kneel_dual_wield",
    "ANIM_fire_kneel_dual_wield_left",
    "ANIM_fire_kneel_dual_wield_right",
    "ANIM_fire_kneel_dual_wield_hands_crossed",
    "ANIM_fire_kneel_dual_wield_hands_crossed_left",
    "ANIM_fire_kneel_dual_wield_hands_crossed_right",
    "ANIM_fire_standing_dual_wield",
    "ANIM_fire_standing_dual_wield_left",
    "ANIM_fire_standing_dual_wield_right",
    "ANIM_fire_standing_dual_wield_hands_crossed_left",
    "ANIM_fire_standing_dual_wield_hands_crossed_right",
    "ANIM_fire_standing_aiming_down_sights",
    "ANIM_fire_kneel_aiming_down_sights",
    "ANIM_hit_taser", /* unused tazer boy hit reaction */
    "ANIM_death_explosion_forward",
    "ANIM_death_explosion_left1",
    "ANIM_death_explosion_back_left",
    "ANIM_death_explosion_back1",
    "ANIM_death_explosion_right",
    "ANIM_death_explosion_forward_right1",
    "ANIM_death_explosion_back2",
    "ANIM_death_explosion_forward_roll",
    "ANIM_death_explosion_forward_face_down",
    "ANIM_death_explosion_left2",
    "ANIM_death_explosion_forward_right2",
    "ANIM_death_explosion_forward_right2_alt", /* copy of right2 with different fall */
    "ANIM_death_explosion_forward_right3",
    "ANIM_null143", /* invalid slot */
    "ANIM_null144", /* invalid slot */
    "ANIM_null145", /* invalid slot */
    "ANIM_null146", /* invalid slot */
    "ANIM_running_hands_up",
    "ANIM_sprinting_hands_up",
    "ANIM_aim_and_blow_one_handed_weapon",
    "ANIM_aim_one_handed_weapon_left",
    "ANIM_aim_one_handed_weapon_right",
    "ANIM_conversation",
    "ANIM_drop_weapon_and_show_fight_stance", /* orthodox stance woo */
    "ANIM_yawning",
    "ANIM_swatting_flies",
    "ANIM_scratching_leg",
    "ANIM_scratching_butt",
    "ANIM_adjusting_crotch",
    "ANIM_sneeze",
    "ANIM_conversation_cleaned", /* cleaned up copy of "ANIM_conversation (compare left wrist) */
    "ANIM_conversation_listener",
    "ANIM_startled_and_looking_around",
    "ANIM_laughing_in_disbelief",
    "ANIM_surrendering_unarmed",
    "ANIM_coughing_standing",
    "ANIM_coughing_kneel1",
    "ANIM_coughing_kneel2",
    "ANIM_standing_up",
    "ANIM_null169", /* invalid slot */
    "ANIM_dancing",
    "ANIM_dancing_one_handed_weapon",
    "ANIM_keyboard_right_hand1",
    "ANIM_keyboard_right_hand2",
    "ANIM_keyboard_left_hand",
    "ANIM_keyboard_right_hand_tapping",
    "ANIM_bond_eye_fire_alt", /* unused */
    "ANIM_dam_jump",
    "ANIM_surface_vent_jump",
    "ANIM_cradle_jump",
    "ANIM_cradle_fall",
    "ANIM_credits_bond_kissing",
    "ANIM_credits_natalya_kissing"};

#endif
typedef enum AIRCRAFT_ANIMATION
{
    AIRCRAFT_ANIMATION_helicopter_cradle,
    AIRCRAFT_ANIMATION_plane_runway,
    AIRCRAFT_ANIMATION_helicopter_takeoff,
    AIRCRAFT_ANIMATION_MAX
} AIRCRAFT_ANIMATION;

#ifdef AIPARSE
char *AIRCRAFT_ANIMATION_ToString[] = {
    "AIRCRAFT_ANIMATION_helicopter_cradle",
    "AIRCRAFT_ANIMATION_plane_runway",
    "AIRCRAFT_ANIMATION_helicopter_takeoff"};
#endif

/*
values need to be verified against cheat.c : void cheatButtonHandleCheatsTurnedOn(CHEAT_ID cheat)
*/
typedef enum CHEAT_IDS
{

    CHEAT_UNUSED,
    CHEAT_EXTRA_MP_CHARS,
    CHEAT_INVINCIBILITY,
    CHEAT_ALLGUNS,
    CHEAT_MAXAMMO,
    CHEAT_DEBUG_UNK5, /* unverified */
    CHEAT_DEACTIVATE_INVINCIBILITY,
    CHEAT_LINEMODE,
    CHEAT_2X_HEALTH,
    CHEAT_2X_ARMOR,
    CHEAT_INVISIBILITY,
    CHEAT_INFINITE_AMMO,
    CHEAT_DK_MODE,
    CHEAT_EXTRA_WEAPONS,
    CHEAT_TINY_BOND,
    CHEAT_PAINTBALL,
    CHEAT_10X_HEALTH,
    CHEAT_MAGNUM,
    CHEAT_LASER,
    CHEAT_GOLDEN_GUN,
    CHEAT_SILVER_PP7,
    CHEAT_GOLD_PP7,
    CHEAT_BONDPHASE,
    CHEAT_NO_RADAR_MP,
    CHEAT_TURBO_MODE,
    CHEAT_DEBUG_POS,
    CHEAT_FAST_ANIMATION,
    CHEAT_SLOW_ANIMATION,
    CHEAT_ENEMY_ROCKETS,
    CHEAT_2X_ROCKET_LAUNCHER,
    CHEAT_2X_GRENADE_LAUNCHER,
    CHEAT_2X_RCP90,
    CHEAT_2X_THROWING_KNIFE,
    CHEAT_2X_HUNTING_KNIFE,
    CHEAT_2X_LASER,

    CHEAT_UNLOCK_PAINTBALL,
    CHEAT_UNLOCK_INVINCIBLE,
    CHEAT_UNLOCK_DKMODE,
    CHEAT_UNLOCK_2XGL,
    CHEAT_UNLOCK_2XRL,
    CHEAT_UNLOCK_TURBO,
    CHEAT_UNLOCK_NORADAR,
    CHEAT_UNLOCK_TINY,
    CHEAT_UNLOCK_2XTKNIFE,
    CHEAT_UNLOCK_FAST,
    CHEAT_UNLOCK_INVIS,
    CHEAT_UNLOCK_ENEMYRL,
    CHEAT_UNLOCK_SLOW,
    CHEAT_UNLOCK_SILVERPPK,
    CHEAT_UNLOCK_2XHKNIFE,
    CHEAT_UNLOCK_INFAMMO,
    CHEAT_UNLOCK_2XFNP0,
    CHEAT_UNLOCK_GOLDPPK,
    CHEAT_UNLOCK_2XLASER,
    CHEAT_UNLOCK_ALLGUNS,

    CHEAT_UNLOCK_DAM,
    CHEAT_UNLOCK_FACILITY,
    CHEAT_UNLOCK_RUNWAY,
    CHEAT_UNLOCK_SURFACE,
    CHEAT_UNLOCK_BUNKER,
    CHEAT_UNLOCK_SILO,
    CHEAT_UNLOCK_FRIGATE,
    CHEAT_UNLOCK_SURFACE2,
    CHEAT_UNLOCK_BUNKER2,
    CHEAT_UNLOCK_STATUE,
    CHEAT_UNLOCK_ARCHIVES,
    CHEAT_UNLOCK_STREETS,
    CHEAT_UNLOCK_DEPOT,
    CHEAT_UNLOCK_TRAIN,
    CHEAT_UNLOCK_JUNGLE,
    CHEAT_UNLOCK_CONTROL,
    CHEAT_UNLOCK_CAVERNS,
    CHEAT_UNLOCK_CRADLE,
    CHEAT_UNLOCK_AZTEK,
    CHEAT_UNLOCK_EGYPT,

    CHEAT_INVALID,

    CHEAT_MAX = CHEAT_INVALID+5
} CHEAT_ID;

//Controller stuff including Rumble Pak are in joy.c

typedef enum CONTROLLER_CONFIG
{
    /* 1.1 */
    CONTROLLER_CONFIG_HONEY,

    /* 1.2 */
    CONTROLLER_CONFIG_SOLITARE,

    /* 1.3 */
    CONTROLLER_CONFIG_KISSY,

    /* 1.4 */
    CONTROLLER_CONFIG_GOODNIGHT,

    /* 2.1 */
    CONTROLLER_CONFIG_PLENTY,

    /* 2.2 */
    CONTROLLER_CONFIG_GALORE,

    /* 2.3 */
    CONTROLLER_CONFIG_DOMINO,

    /* 2.4 */
    CONTROLLER_CONFIG_GOODHEAD,

    CONTROLLER_CONFIG_CINEMA
} CONTROLLER_CONFIG;

enum WALLETBOND_SWITCHNAMES
{
    SW_TABS,
    SW_PAPER,
    SW_EYESONLY,
    SW_OHMSS,
    SW_CONFIDENTIAL,
    SW_CONFIDENTIAL2,
    SW_CLASSIFIED,
    SW_PHOTOBOND,
    SW_BROSNAN,
    SW_CONNERY,
    SW_DALTON,
    SW_MOORE,
    SW_PHOTOBRIEF,
    SW_COVER,
    SW_PHOTOCOVER,
    SW_BROSNANCOVER,
    SW_CONNERYCOVER,
    SW_DALTONCOVER,
    SW_MOORECOVER,
    SW_SLIDES,
    SW_PICS,
    GFXHIT0_PICS,
    SW_BRIEF1,
    SW_BRIEF2,
    SW_BRIEF3,
    SW_BRIEF4,
    SW_BRIEF5,
    SW_BRIEF6,
    SW_BRIEF7,
    SW_BRIEF8,
    SW_BRIEF9,
    SW_BRIEF10,
    SW_BRIEF11,
    SW_BRIEF12,
    SW_BRIEF13,
    SW_BRIEF14,
    SW_BRIEF15,
    SW_BRIEF16,
    SW_BRIEF17,
    SW_BRIEF18,
    SW_BRIEF19,
    SW_BRIEF20,
    SW_BLANK
} ;

typedef enum GAMELENGTH
{
    LEN_UNLIMITED,
    LEN_5MIN,
    LEN_10MIN,
    LEN_20MIN,
    LEN_5PT,
    LEN_10PT,
    LEN_20PT,
    LEN_LAST
} GAMELENGTH;

typedef enum CUFF_TYPES
{
    CUFF_BLUE,
    CUFF_BROSNAN,
    CUFF_JUNGLE,
    CUFF_BOILER,
    CUFF_SNOW,
    CUFF_CONNERY,
    CUFF_DALTON,
    CUFF_MOORE,
    CUFF_FOLDER
} CUFF_TYPES;
#ifdef AIPARSE
char *CUFF_TYPES_ToString[] = {
    "CUFF_BLUE",
    "CUFF_BROSNAN",
    "CUFF_JUNGLE",
    "CUFF_BOILER",
    "CUFF_SNOW",
    "CUFF_CONNERY",
    "CUFF_DALTON",
    "CUFF_MOORE",
    "CUFF_FOLDER"};
#endif

typedef enum CREDITS_ALIGNMENT
{
    CREDITS_ALIGN_PREVIOUS = -1,
    CREDITS_ALIGN_RIGHT,
    CREDITS_ALIGN_LEFT,
    CREDITS_ALIGN_CENTER
} CREDITS_ALIGNMENT;

typedef enum CROUCH
{
    CROUCH_SQUAT,
    CROUCH_HALF,
    CROUCH_STAND
}CROUCH;

typedef enum DEBUG_OPTIONS
{
    DEB_MOVE_VIEW,
    DEB_STAN_VIEW,
    DEB_BOND_VIEW,
    DEB_LEVEL,
    DEB_REGION,
    DEB_SCALE,
    DEB_PLAYTITLE,
    DEB_BONDDIE,
    DEB_SELANIM,
    DEB_GUNPOS,
    DEB_FLASHCOLOR,
    DEB_HITCOLOR,
    DEB_MUSIC,
    DEB_SFX,
    DEB_INVINCIBLE,
    DEB_VISIBILE,
    DEB_COLLISIONS,
    DEB_ALLGUNS,
    DEB_MAXAMMO,
    DEB_DISPSPEED,
    DEB_BG,
    DEB_PROPS,
    DEB_STANHIT,
    DEB_STANREGION,
    DEB_STANPROBLEMS,
    DEB_PRTMANPOS,
    DEB_PORTCLOSE,
    DEB_PORT_INF,
    DEB_PORT_APPROX,
    DEB_PRROOMLOADS,
    DEB_SHOWMEMUSE,
    DEB_SHOWMEMBARS,
    DEB_GRABRGB,
    DEB_GRABJPG,
    DEB_TASKGRAB,
    DEB_RNDWALK,
    DEB_RECRAMROM,
    DEB_RECORD1,
    DEB_RECORD2,
    DEB_RECORD3,
    DEB_REPLAYRAMROM,
    DEB_SAVERAMROM,
    DEB_LOADRAMROM,
    DEB_AUTOAIMY,
    DEB_AUTOAIMX,
    DEB_007,
    DEB_AGENT,
    DEB_ALL,
    DEB_FAST,
    DEB_OBJECTIVES,
    DEB_MARGTOP,
    DEB_MARGBOT,
    DEB_MARGLEFT,
    DEB_MARGRIGHT,
    DEB_MARGRESET,
    DEB_SCREENSIZE,
    DEB_SCREENPOS,
    DEB_SHOWPATROLS,
    DEB_INTRO,
    DEB_INTRO_EDIT,
    DEB_INTRO_POS,
    DEB_WORLD_POS,
    DEB_GUNKEYPOS,
    DEB_VISCVG,
    DEB_CHRNUM,
    DEB_ROOMBLOCKS,
    DEB_PROFILE,
    DEB_OBJLOAD,
    DEB_WEAPONLOAD,
    DEB_JOY2SKYEDIT,
    DEB_JOY2HITSEDIT,
    DEB_JOY2DETAILEDIT,
    DEB_EXPLOSIONINFO,
    DEB_MAGICFOG,
    DEB_GUNWATCHPOS,
    DEB_TESTINGMANPOS,
    DEB_FOG
} DEBUG_MODES;


typedef enum DIFFICULTY
{
    DIFFICULTY_MULTI = -1,
    DIFFICULTY_AGENT,
    DIFFICULTY_SECRET,
    DIFFICULTY_00,
    DIFFICULTY_007,
    DIFFICULTY_MAX
} DIFFICULTY;
#ifdef AIPARSE
// Add 1 to ID for correct string
char *DIFFICULTY_ToString[] = {
    "DIFFICULTY_MULTI", //-1
    "DIFFICULTY_AGENT",
    "DIFFICULTY_SECRET",
    "DIFFICULTY_00",
    "DIFFICULTY_007",
};
#endif

typedef enum ENVIRONMENTDATA_IDS
{
    ENVIRONMENTDATA_PLAYERS_1,
    ENVIRONMENTDATA_ALT       = 100,
    ENVIRONMENTDATA_PLAYERS_2 = 200,
    ENVIRONMENTDATA_PLAYERS_3 = 300,
    ENVIRONMENTDATA_PLAYERS_4 = 400,
    ENVIRONMENTDATA_CINEMA    = 900

} ENVIRONMENTDATA_IDS;

#define ENVIRONMENTDATA_END 0

typedef enum E_EXPLOSIONTYPE
{
    EXPLOSION_BREAK_OBJECT,
    EXPLOSION_BREAK_OBJECT2,
    EXPLOSION_MEDIUM,
    EXPLOSION_MEDIUM2,
    EXPLOSION_LARGE,
    EXPLOSION_LARGE2,
    EXPLOSION_SMALL,
    EXPLOSION_SMALL2,
    EXPLOSION_MEDUIM_SMALLFIRE,
    EXPLOSION_MULTIFIRE,
    EXPLOSION_MEDIUM3,
    EXPLOSION_MEDIUM4,
    EXPLOSION_EXTINGUISHER,
    EXPLOSION_LARGE4,
    EXPLOSION_MUSHROOM,
    EXPLOSION_BITS,
    E_EXPLOSIONTYPE_COUNT
} E_EXPLOSIONTYPE;

/* index into g_ExplosionTypes.
* Is this the same as E_EXPLOSIONTYPE ?
* Some names are based on logic in chrobjWeaponTick method.
*/
typedef enum EXPLOSION_DEF
{
    EXPLOSION_DEF_00,
    EXPLOSION_DEF_01,
    EXPLOSION_DEF_02,
    EXPLOSION_DEF_03,
    EXPLOSION_DEF_04,
    EXPLOSION_DEF_05,
    EXPLOSION_DEF_06,
    EXPLOSION_DEF_07,
    EXPLOSION_DEF_08,
    EXPLOSION_DEF_09,
    EXPLOSION_DEF_10,
    EXPLOSION_DEF_11,
    EXPLOSION_DEF_DRONE,
    // used with grenades and mines
    EXPLOSION_DEF_STANDARD,
    EXPLOSION_DEF_14,
    EXPLOSION_DEF_15,
    EXPLOSION_DEF_16,
    EXPLOSION_DEF_MASSIVE,
    EXPLOSION_DEF_PLAYER,
    EXPLOSION_DEF_FACILITY_REMOTE,
    EXPLOSION_DEF_20,
    EXPLOSION_DEF_21
} EXPLOSION_DEF;

typedef enum GAMEMODE
{
    GAMEMODE_INTRO = -1,
    GAMEMODE_SOLO,
    GAMEMODE_MULTI,
    GAMEMODE_CHEATS
} GAMEMODE;

typedef enum GUN_ANIMATION_STATE_IDS
{
    GUN_ANIM_STATE_IDLE,
    GUN_ANIM_STATE_TRIGGER_PRESS,
    GUN_ANIM_STATE_FIRE,
    GUN_ANIM_STATE_RECOIL1,
    GUN_ANIM_STATE_RECOIL2,
    GUN_ANIM_STATE_SWITCH_LOWER,
    GUN_ANIM_STATE_SWITCH_SWAP,
    GUN_ANIM_STATE_SWITCH_HOLD,
    GUN_ANIM_STATE_SWITCH_RAISE,
    GUN_ANIM_STATE_RELOAD_START,
    GUN_ANIM_STATE_RELOAD_LOWER,
    GUN_ANIM_STATE_RELOAD_SWAP,
    GUN_ANIM_STATE_RELOAD_RAISE,
    GUN_ANIM_STATE_DRY_FIRE,
    GUN_ANIM_STATE_WATCH_LOWER,
    GUN_ANIM_STATE_WATCH_SWAP,
    GUN_ANIM_STATE_WATCH_RAISE,
    GUN_ANIM_STATE_KNIFE_SLASH1_BEGIN, // Slash right to left
    GUN_ANIM_STATE_KNIFE_SLASH1_STRIKE,
    GUN_ANIM_STATE_KNIFE_SLASH1_RECOVER,
    GUN_ANIM_STATE_KNIFE_SLASH2_BEGIN, // Slash left to right
    GUN_ANIM_STATE_KNIFE_SLASH2_STRIKE,
    GUN_ANIM_STATE_KNIFE_SLASH2_RECOVER,
    GUN_ANIM_STATE_THROWKNIFE_DRAW,
    GUN_ANIM_STATE_THROWKNIFE_THROW,
    GUN_ANIM_STATE_THROWKNIFE_RECOVER,
    GUN_ANIM_STATE_GRENADE_THROW,
    GUN_ANIM_STATE_GRENADE_RECOVER,
    GUN_ANIM_STATE_MINE_PLACE,
    GUN_ANIM_STATE_MINE_RECOVER,
    GUN_ANIM_STATE_PUNCH1_STRIKE,
    GUN_ANIM_STATE_PUNCH1_RECOVER,
    GUN_ANIM_STATE_PUNCH2_STRIKE,
    GUN_ANIM_STATE_PUNCH2_RECOVER,
    GUN_ANIM_STATE_UNUSED_34,
    GUN_ANIM_STATE_UNUSED_35,
    GUN_ANIM_STATE_USE_ITEM
} GUN_ANIMATION_STATE_IDS;

typedef enum GUNHAND //Canonical name
{
    GUNRIGHT,
    GUNLEFT,
    GUNHANDS
} GUNHAND;


/*Hit Type for triangle (Canonical name)*/
typedef enum HIT_TYPE
{
    HIT_DEFAULT,
    HIT_STONE,
    HIT_WOOD,
    HIT_METAL,
    HIT_GLASS,
    HIT_WATER,
    HIT_SNOW,
    HIT_DIRT,
    HIT_MUD,
    HIT_TILE,
    HIT_METALOBJ,
    HIT_CHR,
    HIT_GLASS_XLU,
    HIT_TYPE_COUNT
}HIT_TYPE;
#ifdef DEBUG
    char *HIT_TYPE_ToString[] = {
         "HIT_DEFAULT",
        "HIT_STONE",
        "HIT_WOOD",
        "HIT_METAL",
        "HIT_GLASS",
        "HIT_WATER",
        "HIT_SNOW",
        "HIT_DIRT",
        "HIT_MUD",
        "HIT_TILE",
        "HIT_METALOBJ",
        "HIT_CHR",
        "HIT_GLASS_XLU"};
#endif

#ifndef AIPARSE
#define IMAGE(NAME, SZ, HS, HT, F3, F4, F5, F6) IMAGE_##NAME,
    typedef enum IMAGEIDS
{
#include "recursos/imagenes/images.def"
    IMAGEIDS_COUNT
} IMAGEIDS;
#undef IMAGE

#define IMAGE(NAME, SZ, HS, HT, F3, F4, F5, F6) IMAGE_ ## NAME ## _SIZE = SZ,
typedef enum IMGAGESIZES
{
#include "recursos/imagenes/images.def"
    IMGAGESIZES_COUNT
} IMGAGESIZES;
#undef IMAGE
#endif

typedef enum LEVELID
{ // skyID since only used by Sky and does not reflect levelID, rather in past
  // SkyID has been confused with Sky[Index].
    LEVELID_NONE    = -1,
    LEVELID_DEFAULT,

    LEVELID_BUNKER1 = 9,

    LEVELID_SILO    = 20,

    LEVELID_STATUE  = 22,
    LEVELID_CONTROL,
    LEVELID_ARCHIVES,
    LEVELID_TRAIN,
    LEVELID_FRIGATE,
    LEVELID_BUNKER2,
    LEVELID_AZTEC,
    LEVELID_STREETS,
    LEVELID_DEPOT,
    LEVELID_COMPLEX,
    LEVELID_EGYPT,
    LEVELID_DAM,
    LEVELID_FACILITY,
    LEVELID_RUNWAY,
    LEVELID_SURFACE,
    LEVELID_JUNGLE,
    LEVELID_TEMPLE,
    LEVELID_CAVERNS,
    LEVELID_CITADEL,
    LEVELID_CRADLE,
    LEVELID_SHO,
    LEVELID_SURFACE2,
    LEVELID_ELD,
    LEVELID_BASEMENT,
    LEVELID_STACK,
    LEVELID_LUE,
    LEVELID_LIBRARY,
    LEVELID_RIT,
    LEVELID_CAVES,
    LEVELID_EAR,
    LEVELID_LEE,
    LEVELID_LIP,
    LEVELID_CUBA,
    LEVELID_WAX,
    LEVELID_PAM,
    LEVELID_MAX,
    LEVELID_TITLE = 90,
    LEVELID_BUNKER2_MP  = LEVELID_BUNKER2 + ENVIRONMENTDATA_PLAYERS_4,
    LEVELID_ARCHIVES_MP = LEVELID_ARCHIVES + ENVIRONMENTDATA_PLAYERS_4,
    LEVELID_CAVERNS_MP  = LEVELID_CAVERNS + ENVIRONMENTDATA_PLAYERS_4,
    LEVELID_FACILITY_MP = LEVELID_FACILITY + ENVIRONMENTDATA_PLAYERS_4,
    LEVELID_EGYPT_MP    = LEVELID_EGYPT + ENVIRONMENTDATA_PLAYERS_4
} LEVELID;
#ifdef AIPARSE
char *LEVELID_ToString[] = {
    "LEVELID_NONE",
    "LEVELID_DEFAULT",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "LEVELID_BUNKER1",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "LEVELID_SILO",
    "21",
    "LEVELID_STATUE",
    "LEVELID_CONTROL",
    "LEVELID_ARCHIVES",
    "LEVELID_TRAIN",
    "LEVELID_FRIGATE",
    "LEVELID_BUNKER2",
    "LEVELID_AZTEC",
    "LEVELID_STREETS",
    "LEVELID_DEPOT",
    "LEVELID_COMPLEX",
    "LEVELID_EGYPT",
    "LEVELID_DAM",
    "LEVELID_FACILITY",
    "LEVELID_RUNWAY",
    "LEVELID_SURFACE",
    "LEVELID_JUNGLE",
    "LEVELID_TEMPLE",
    "LEVELID_CAVERNS",
    "LEVELID_CITADEL",
    "LEVELID_CRADLE",
    "LEVELID_SHO",
    "LEVELID_SURFACE2",
    "LEVELID_ELD",
    "LEVELID_BASEMENT",
    "LEVELID_STACK",
    "LEVELID_LUE",
    "LEVELID_LIBRARY",
    "LEVELID_RIT",
    "LEVELID_CAVES",
    "LEVELID_EAR",
    "LEVELID_LEE",
    "LEVELID_LIP",
    "LEVELID_CUBA",
    "LEVELID_WAX",
    "LEVELID_PAM",
    "LEVELID_MAX"};

#endif

typedef enum LEVEL_SOLO_SEQUENCE
{
    /* Con IDO los enum son int; GCC hace sin signo un enum sin valores negativos, y entonces
     * "for (stageid = SP_LEVEL_EGYPT; stageid >= SP_LEVEL_DAM; stageid--)" no terminaba nunca (la
     * pantalla de carpetas se colgaba con una partida sin misiones) y el "ninguna" SP_LEVEL_DAM - 1
     * era mayor que todas. Este valor solo lo hace con signo. */
    SP_LEVEL_NONE = -1,
    SP_LEVEL_DAM = 0,
    SP_LEVEL_FACILITY,
    SP_LEVEL_RUNWAY,
    SP_LEVEL_SURFACE1,
    SP_LEVEL_BUNKER1,
    SP_LEVEL_SILO,     // 5
    SP_LEVEL_FRIGATE,
    SP_LEVEL_SURFACE2,
    SP_LEVEL_BUNKER2,
    SP_LEVEL_STATUE,
    SP_LEVEL_ARCHIVES, // 10
    SP_LEVEL_STREETS,
    SP_LEVEL_DEPOT,
    SP_LEVEL_TRAIN,
    SP_LEVEL_JUNGLE,
    SP_LEVEL_CONTROL,  // 15
    SP_LEVEL_CAVERNS,
    SP_LEVEL_CRADLE,
    SP_LEVEL_AZTEC,
    SP_LEVEL_EGYPT,    // 19
    SP_LEVEL_MAX       // 20
} LEVEL_SOLO_SEQUENCE;

typedef enum LEVEL_INDEX
{
    LEVEL_INDEX_SEVBUNKER,
    LEVEL_INDEX_SILO,
    LEVEL_INDEX_STATUE,
    LEVEL_INDEX_CONTROL,
    LEVEL_INDEX_ARCH,
    LEVEL_INDEX_TRA,
    LEVEL_INDEX_DEST,
    LEVEL_INDEX_SEVB,
    LEVEL_INDEX_AZT,
    LEVEL_INDEX_PETE,
    LEVEL_INDEX_DEPO,
    LEVEL_INDEX_REF,
    LEVEL_INDEX_CRYP,
    LEVEL_INDEX_DAM,
    LEVEL_INDEX_ARK,
    LEVEL_INDEX_RUN,
    LEVEL_INDEX_SEVX,
    LEVEL_INDEX_JUN,
    LEVEL_INDEX_DISH,
    LEVEL_INDEX_CAVE,
    LEVEL_INDEX_CAT,
    LEVEL_INDEX_CRAD,
    LEVEL_INDEX_SHO,
    LEVEL_INDEX_SEVXB,
    LEVEL_INDEX_ELD,
    LEVEL_INDEX_IMP,
    LEVEL_INDEX_ASH,
    LEVEL_INDEX_LUE,
    LEVEL_INDEX_AME,
    LEVEL_INDEX_RIT,
    LEVEL_INDEX_OAT,
    LEVEL_INDEX_EAR,
    LEVEL_INDEX_LEE,
    LEVEL_INDEX_LIP,
    LEVEL_INDEX_LEN,
    LEVEL_INDEX_WAX,
    LEVEL_INDEX_PAM,
    LEVEL_INDEX_X,
    LEVEL_INDEX_MAX = LEVEL_INDEX_X
} LEVEL_INDEX;

typedef enum TEXT_ALIGNMENT
{
    LEFT_ALIGN,
    CENTER_ALIGN,
    RIGHT_ALIGN,
    TOP_ALIGN = LEFT_ALIGN,
    BOTTOM_ALIGN = RIGHT_ALIGN
} TEXT_ALIGNMENT;



typedef enum MENU
{
    MENU_INVALID = -1,
    MENU_LEGAL_SCREEN,
    MENU_NINTENDO_LOGO,
    MENU_RAREWARE_LOGO,
    MENU_EYE_INTRO,
    MENU_GOLDENEYE_LOGO,
    MENU_FILE_SELECT,
    MENU_MODE_SELECT,
    MENU_MISSION_SELECT,
    MENU_DIFFICULTY,
    MENU_007_OPTIONS,
    MENU_BRIEFING,
    MENU_RUN_STAGE,
    MENU_MISSION_FAILED,
    MENU_MISSION_COMPLETE,
    MENU_MP_OPTIONS,
    MENU_MP_CHAR_SELECT,
    MENU_MP_HANDICAP,
    MENU_MP_CONTROL_STYLE,
    MENU_MP_STAGE_SELECT,
    MENU_MP_SCENARIO_SELECT,
    MENU_MP_TEAMS,
    MENU_CHEAT,
    MENU_NO_CONTROLLERS,
    MENU_SWITCH_SCREENS,
    MENU_DISPLAY_CAST,
    MENU_SPECTRUM_EMU,
    MENU_MAX
} MENU;

typedef enum mission_setup_type
{
    MISSION_PART,
    MISSION_HEADER
} mission_setup_type;

typedef enum MISSION_BRIEFING
{
    BRIEF_OVERVIEW,
    BRIEF_M,
    BRIEF_Q,
    BRIEF_MONEYPENNY
} MISSION_BRIEFING;

typedef enum MODELNODE_OPCODE
{
    MODELNODE_OPCODE_NULL,
    MODELNODE_OPCODE_HEADER,
    MODELNODE_OPCODE_GROUP,
    MODELNODE_OPCODE_OP03,
    MODELNODE_OPCODE_DL,
    MODELNODE_OPCODE_OP05,
    MODELNODE_OPCODE_OP06,
    MODELNODE_OPCODE_OP07,
    MODELNODE_OPCODE_LOD,
    MODELNODE_OPCODE_BSP,
    MODELNODE_OPCODE_BBOX,
    MODELNODE_OPCODE_OP11,
    MODELNODE_OPCODE_GUNFIRE,
    MODELNODE_OPCODE_SHADOW,
    MODELNODE_OPCODE_OP14,
    MODELNODE_OPCODE_INTERLINK,
    MODELNODE_OPCODE_OP16,
    MODELNODE_OPCODE_OP17,
    MODELNODE_OPCODE_SWITCH,
    MODELNODE_OPCODE_OP19,
    MODELNODE_OPCODE_OP20,
    MODELNODE_OPCODE_GROUPSIMPLE,
    MODELNODE_OPCODE_DLPRIMARY,
    MODELNODE_OPCODE_HEAD,
    MODELNODE_OPCODE_DLCOLLISION,
    MODELNODE_OPCODE_MAX
} MODELNODE_OPCODE;

typedef enum MODELNODE_CHILD
{
    MODELNODE_CHILD_NULL,
    MODELNODE_CHILD_VTX,
    MODELNODE_CHILD_IMAGE,
    MODELNODE_CHILD_TRI,
    MODELNODE_CHILD_MAX
} MODELNODE_CHILD;

typedef enum MODEL_GROUP_MTX_BUILD_FLAGS
{
    MODELGROUP_MTX_HAS_MATRIX1 = 0x0100,
    MODELGROUP_MTX_HAS_MATRIX2 = 0x0200
} MODEL_GROUP_MTX_BUILD_FLAGS;

typedef enum BOND
{
    BOND_BROSNAN,
    BOND_CONNERY,
    BOND_DALTON,
    BOND_MOORE
} BOND;
