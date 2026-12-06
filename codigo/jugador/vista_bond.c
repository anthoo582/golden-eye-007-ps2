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


// bss
coord3d g_CamFrustumTopNormal;
f32 g_CamFrustumTopOffset;
coord3d g_CamFrustumBottomNormal;
f32 g_CamFrustumBottomOffset;
coord3d g_CamFrustumLeftNormal;
f32 g_CamFrustumLeftOffset;
coord3d g_CamFrustumRightNormal;
f32 g_CamFrustumRightOffset;
f32 g_CamFrustumNearOffset;

f32 flt_CODE_bss_80079984; // unused
f32 flt_CODE_bss_80079988; // unused
f32 flt_CODE_bss_8007998C; // unused

// data
//D:80036420
s32 D_80036420 = 0;

/**
 * When set, will increment each tick until reaching a threshold value (4).
 * Then current items will be unequipped from left and run hands.
 * Address 0x80036424.
*/
s32 g_bondviewForceDisarm = 0;

//D:80036428
s32 resolution = 0;
//D:8003642C
s32 cameraBufferToggle = 0;
//D:80036430
s32 cameraFrameCounter1 = 0;
//D:80036434
s32 cameraFrameCounter2 = 0;
//D:80036438
s32 camera_80036438 = 0;
//D:8003643C
s32 credits_state = 0;
//D:80036440
CreditsEntry *credits_pointer = NULL;
//D:80036444
s32 g_SurroundBondWithExplosionsFlag = 0;

//D:80036448
s32 g_PlayerIsInTank = 0;

//D:8003644C
struct PropRecord *g_WorldTankProp = NULL;

//D:80036450 cannonically bondonprop2
struct PropRecord *g_PlayerTankProp = NULL;

/**
 * Related to g_PlayerTankProp.
 * Address 0x80036454.
 */
f32 g_PlayerTankYOffset = 0;

/**
 * US address 80036458.
*/
ALSoundState * g_TankSfxState[2] = { NULL, NULL };

/**
 * min -3.749999, max +3.749999
 * Address 0x80036460.
*/
f32 g_TankTurnSpeed = 0;

/**
 * Address 0x80036464.
*/
f32 g_TankOrientationAngle = 0;

//D:80036468
f32 tank_turret_unused_angle = 0.0f;

/**
 * Argument to sinf,cosf.
 *
 * Address 0x8003646C.
 */
f32 g_TankTurretVerticalAngle = 0;

/**
 * Address 0x80036470.
*/
f32 g_TankTurretVerticalAngleRelated = 0;

/**
 * Address 0x80036474.
*/
f32 g_TankTurretOrientationAngleRad = 0;

//D:80036478
f32 g_TankTurretOrientationAngleDeg = 0;

//D:8003647C
f32 tank_turret_turn_speed = 0;

/**
 * Can enter tank, remains set once Bond is in tank.
 * Address 0x80036480.80036480
*/
s32 g_BondCanEnterTank = 0;

/**
 * Address 0x80036484.
*/
f32 g_TankTurretAngle = 0;

/**
 * Address 0x80036488.
*/
f32 g_TankTurretTurn = 0;

//D:8003648C
s32 g_ExplodeTankOnDeathFlag = 0;
//D:80036490
s32 g_TankDamagePenaltyTicks = 0;
//D:80036494
enum CAMERAMODE g_CameraMode = CAMERAMODE_NONE;
//D:80036498
enum CAMERAMODE g_CameraAfterCinema = CAMERAMODE_NONE;
//D:8003649C
s32 camera_fade_active = 0;
//D:800364A0
s32 stop_time_flag = 0;
//D:800364A4
f32 camera_transition_timer = 0;
//D:800364A8
s32 intro_camera_index = 1;
//D:800364AC
struct SetupIntroSwirl *g_IntroSwirl = NULL;
//D:800364B0
s32 is_timer_active = 1;
//D:800364B4
bool g_PlayerInvincible = FALSE;
//D:800364B8
struct SetupIntroCamera* g_CurrentSetupIntroCamera = NULL;
//D:800364BC
s32 g_SetupIntroCameraCount = 0;
//D:800364C0
struct SetupIntroCamera *ptr_random06cam_entry = NULL;

/**
 * Flag to toggle invisibility cheat.
 * 1 = visible to guards
 * 0 = not visible to guards
 *
 * Address 0x800364C4.
 */
s32 g_VisibleToGuardsFlag = TRUE;

//D:800364C8
s32 obj_collision_flag = TRUE;
//D:800364CC
f32 D_800364CC = 1.0;
//D:800364D0
f32 D_800364D0 = 1.0;
//D:800364D4
f32 D_800364D4 = 1.0;

/**
 * Address 0x800364D8.
*/
s32 g_bondviewBondDeathAnimations[] = {
    PTR_ANIM_death_forward_face_down,
    PTR_ANIM_death_forward_spin_face_up,
    PTR_ANIM_death_backward_fall_face_up1,
    PTR_ANIM_death_backward_spin_face_down_right,
    PTR_ANIM_death_backward_spin_face_up_right,
    PTR_ANIM_death_backward_spin_face_down_left,
    PTR_ANIM_death_backward_spin_face_up_left,
    PTR_ANIM_death_forward_face_down_hard,
    PTR_ANIM_death_forward_face_down_soft,
    PTR_ANIM_death_fetal_position_right,
    PTR_ANIM_death_fetal_position_left,
    PTR_ANIM_death_backward_fall_face_up2,
    0
};

/**
 * Address 0x8003650C.
*/
s32 g_bondviewBondDeathAnimationsCount = 0;

//D:80036510
enum CAMERAMODE camera_mode = CAMERAMODE_NONE;
//D:80036514
s32 g_IntroAnimationIndex = 0;

//D:80036518
struct struct_4 stage_intro_anim_table[] = {
    {PTR_ANIM_extending_left_hand, 95.0, -1.0, 0.02},
    {PTR_ANIM_fire_standing_draw_one_handed_weapon_fast, 7.0, 40.0, 0.5},
    {PTR_ANIM_draw_one_handed_weapon_and_look_around, 0.0, -1.0, 0.5},
    {PTR_ANIM_draw_one_handed_weapon_and_stand_up, 0.0, -1.0, 0.5},
    {PTR_ANIM_aim_one_handed_weapon_left_right, 0.0, -1.0, 0.5},
    {PTR_ANIM_cock_one_handed_weapon_and_turn_around, 0.0, -1.0, 0.5},
    {PTR_ANIM_cock_one_handed_weapon_turn_around_and_stand_up, 0.0, -1.0, 0.5},
    {PTR_ANIM_draw_one_handed_weapon_and_turn_around, 0.0, -1.0, 0.5},
    {PTR_ANIM_bond_eye_fire_alt, 0.0, -1.0, 0.5}
};

//D:800365A8
f32 watch_transition_time = 0.90909088;

//D:800365AC
WeaponObjRecord dummy_08_pp7_obj[] = {
    0x0100,
    0x00,
    0x08,
    PROP_CHRWPPK,
    0x4000,
    0x00000000,
    0x00000000,
    NULL,
    NULL,
    {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    },
    {0.0f, 0.0f, 0.0f},
    {0x00000000},
    NULL,
    NULL,
    0.0f,
    1000.0f,
    {0xff, 0xff, 0xff, 0x00},
    0xff,
    0xff,
    0xff,
    0x00,
    ITEM_WPPK,
    -1,
    -1,
    NULL
};


//D:80036634
struct DamageType g_DamageTypes[] = {
        {   0,    10.0,    60.0,    0.6,    0,    5.0,    40.0,    1.0,            0xFF,       0xFF,       0xFF}, // 1 bars
        {   0,    10.0,    60.0,    0.6,    0,    5.0,    40.0,    1.0,            0xFF,       0xFF,       0xFF},
        {   0,    10.0,    50.0,    0.6,    0,    5.0,    30.0,    0.800000011921, 0xFF,       0xFF,       0xFF},
        {   0,    10.0,    40.0,    0.6,    0,    5.0,    25.0,    0.600000023842, 0xFF,       0xFF,       0xFF},
        {   0,    10.0,    35.0,    0.6,    0,    5.0,    22.0,    0.550000011921, 0xFF,       0xFF,       0xFF},
        {   0,    10.0,    30.0,    0.6,    0,    5.0,    19.0,    0.5,            0xFF,       0xFF,       0xFF},
        {   0,    10.0,    30.0,    0.6,    0,    5.0,    17.0,    0.449999988079, 0xFF,       0xFF,       0xFF},
        {   0,    10.0,    30.0,    0.6,    0,    5.0,    15.0,    0.40000000596,  0xFF,       0xFF,       0xFF}  // 8 bars
};


//D:80036794
/**
 * The second column is how many frames before the gauge switches from showing the old health to the new health.
 * The third column is how many frames before the health display is hidden.
 */
struct HealthDisplayDuration g_HealthDisplayDurations[8] = {
    { 0, 40, 100 }, // 1 bar of health
    { 0, 30, 80 },
    { 0, 20, 60 },
    { 0, 20, 60 },
    { 0, 20, 60 },
    { 0, 20, 50 },
    { 0, 20, 50 },
    { 0, 20, 50 }  // 8 bars of health
};

/**
 * US Address 0x800367F4.
*/
struct coord3d g_DefaultMoveBondOffset = { 0 };

/**
 * struct player property `pos` .
 * US address 80036800.
 */
struct coord3d g_DefaultFrozenPlayerPos = { 0 };

/**
 * struct player property `pos2`.
 * US address 8003680C.
 */
struct coord3d g_DefaultFrozenPlayerPos2 = { 0, 0, 1.0f };

/**
 * struct player property `offset`.
 * US address 80036818.
 */
struct coord3d g_DefaultFrozenPlayerOffset = { 0, 1.0f, 0 };

/**
 * struct player property `offset`.
 * US address 80036824.
 */
struct coord3d g_DefaultFrozenMoveOffset = { 0 };

//D:80036830
struct coord3d ZeroCoordShake = { 0 };

ModelRenderData D_8003683C = {NULL,
                              TRUE,
                              0x00000003,
                              NULL,
                              NULL,
                              0,
                              0,
                              0,
                              0,
                              0,
                              0,
                              0,
                              0,
                              {0, 0, 0, 0},
                              {0, 0, 0, 0},
                              CULLMODE_BOTH};

//D:8003687C
coord3d ZeroCoordWatchPos = {0};
//D:80036888
s32 D_80036888 = 0; // unused/padding
//D:8003688C
coord3d ZeroCoordSpawnPos = {0};
//D:80036898
s32 status_bar_text_buffer_index = 0;
//D:8003689C
s32 display_statusbar = 0;
#ifdef BUGFIX_R0
//D:800368A0
s32 copy_1stfonttable = 0;
//D:800368A4
s32 copy_2ndfonttable = 0;
#endif
//D:800368A8
s32 upper_text_buffer_index = 0;
//D:800368AC
s32 display_upper_text_window = 0;
//D:800368B0
s32 upper_text_window_timer = 0xFFFFFFFF;
s32 g_UpperTextDisplayFlag = 0;
//D:800368B8
DirectionLabels g_DebugCompassLabels = {{"n", "ne", "e", "se", "s", "sw", "w", "nw", "n"}};
s32 g_PlayerTickCount = 0;

//D:800368D8
struct firing_anim_struct firing_animation_groups[][6] = {
    {{pistol_firing_animation_group1, 0, 0.1, 79.0, 87.0},
     {&D_80030660[2], 0, 0.5, 0.0, -1.0},
     {&D_80030660[3], 0, 0.5, 0.0, -1.0},
     {&D_80030660[8], 0, 0.5, 0.0, -1.0},
     {&D_80030660[9], 0, 0.5, 0.0, -1.0},
     {crouched_pistol_firing_animation_group1, 0, 0.1, 56.0, 68.0}},
    {{rifle_firing_animation_group1, 0, 0.050000001, 35.0, 40.0},
     {&D_80030660[0], 0, 0.5, 0.0, -1.0},
     {&D_80030660[1], 0, 0.5, 0.0, -1.0},
     {&D_80030660[8], 0, 0.5, 0.0, -1.0},
     {&D_80030660[9], 0, 0.5, 0.0, -1.0},
     {crouched_rifle_firing_animation_groupA, 0, 0.1, 45.0, 55.0}},
    {{NULL, 0x8194, 0.25, 0.0, -1.0},
     {NULL, 0x8204, 0.5, 0.0, -1.0},
     {NULL, 0x777C, 0.5, 0.0, -1.0},
     {&D_80030660[8], 0, 0.5, 0.0, -1.0},
     {&D_80030660[9], 0, 0.5, 0.0, -1.0},
     {NULL, 0x6C18, 0.050000001, 28.0, 29.0}},
    {{doubles_firing_animation_group1, 0, 0.1, 32.0, 42.0},
     {&D_80030660[4], 0, 0.5, 0.0, -1.0},
     {&D_80030660[5], 0, 0.5, 0.0, -1.0},
     {&D_80030660[8], 0, 0.5, 0.0, -1.0},
     {&D_80030660[8], 0, 0.5, 0.0, -1.0},
     {crouched_doubles_firing_animation_group1, 0, 0.1, 37.0, 47.0}}
 };

//D:80036AB8
s32 D_80036AB8 = 2;
//D:80036ABC
s32 D_80036ABC = 0xFFFFFFFF;
//D:80036AC0
f32 D_80036AC0 = 1.0;
//D:80036AC4
f32 D_80036AC4 = 0.1;

// forward declarations

void bondviewUpdatePlayerRoom(struct player *player);
s32 chrTick(PropRecord *prop);
void bondviewDeregisterPlayerRoom(struct player *player);
void bondviewUpdateWatchZoomIn(void);
void bondviewSetPauseWatchRelated(f32 arg0);
void bondviewSetPauseWatchRelatedAlt(f32 arg0);
void bondviewStepWatchAnimation(void);
f32 bondviewGetPauseAnimationPercent(void);
void bondviewCurrentPlayerUpdateSpeedVerta(f32 value);
void bondviewCurrentPlayerUpdateSpeedTheta(f32 value);
s16 bondviewGetCurrentPlayerViewportWidth(void);
s16 bondviewGetCurrentPlayerViewportHeight(void);
s16 bondviewGetCurrentPlayerViewportUly(void);
void currentPlayerTickChrFade(void);
void currentPlayerUpdateColourScreenProperties(void);
s16 getWidth320or440(void);
s16 getHeight330or240(void);
void bondviewAdvanceCameraMode(void);
bool currentPlayerIsFadeComplete(void);
s16 get_curplayer_viewport_ulx(void);
void bondviewFrozenMoveBond(s8, s8, u16, u16);
void bondviewMovePlayerUpdateViewport(s8 arg0, s8 arg1, u16 arg2);
void bondviewUpdateCurrentRoomPosition(s32 arg0);
void trigger_solo_watch_menu(s32 arg0);
void bondviewUpdatePlayerCollisionBounds(void);
void bondviewGetTankCollisionBounds(struct rect4f *, coord3d *, f32);
void bondviewIntroCameraTextTick(void);
void bondviewUpperTextWindowTimerTick(void);
void MoveBond(s8 arg0, s8 arg1, u16 arg2, u16 arg3);
void bondviewProcessInput(s8 arg0, s8 arg1, u16 arg2, u16 arg3);
void bondviewPlayerTickDamageAndHealth(void);
void bondviewPlayerTickExplode(void);
void bondviewPlayerStopAudioForPause(void);
void bondviewWatchAnimationTick(void);
void bondviewUpdatePlayerCollisionPositionFields(void);
void bondviewTankModelRotationRelated(void);
s32 bondviewTankCollisionStatus(struct coord3d *collision_position, StandTile *arg1, f32 tank_orientation_angle, struct coord3d *arg3, struct coord3d *arg4);
s32 bondviewCallTankCollisionStatus(struct coord3d *arg0, struct StandTile *arg1, f32 arg2);
s32 sub_GAME_7F07CDD4(struct coord3d *arg0, f32 arg1, struct StandTile **arg2);
s32 bondviewTryMoveToStan(struct coord3d *arg0, struct StandTile **stan);
s32 bondviewTestLineUnobstructed(StandTile **pTile, f32 p_x, f32 p_z, f32 dest_x, f32 dest_z, s32 cdtypes, struct coord3d *coord_p, struct coord3d *coord_dest);

s32 bondviewTryFractionMovePlayerCollision(struct coord3d *next_pos, struct coord3d *collision1_pt0, struct coord3d *collision1_pt1, struct coord3d *collision2_pt0, struct coord3d *collision2_pt1);
s32 bondviewTryEdgeMovePlayerCollision(struct coord3d *prior_next_pos, struct coord3d *collision_pt0, struct coord3d *collision_pt1);
s32 bondviewTryEndHopPlayerCollision(struct coord3d *prior_next_pos, struct coord3d *collision_pt0, struct coord3d *collision_pt1);
void bondviewApplyVertaTheta(void);

f32 bheadGetBreathingValue(void);
void bondviewMoveAnimationTick(f32 speed, f32 speedforwards, f32 speedsideways);
void bondviewCalcUpdatePlayerCollision(struct coord3d *offset, s32 allow_scoot);
f32 bondviewSetupPauseTransition(bool topause);
void bondviewStartPauseTransition(f32 duration);
void bondviewStartUnpauseTransition(f32 duration);
bool bondViewIsPauseTransitioning(void);
f32 sub_GAME_7F080228(f32 arg0);
void currentPlayerSetSwayTarget(s32 value);
void currentPlayerAdjustCrouchPos(s32 value);
void bondviewUpdateSpeedSideways(s32 arg0);
void bondviewUpdateSpeedForwards(s32 arg0);
void bondviewFrozenCameraTick(u16 buttons, u16 oldbuttons, struct coord3d *pos, struct coord3d *pos2, struct coord3d *offset, struct StandTile **stan, struct coord3d *arg6);
void bondviewCalcIntroSwirlCamera(s32, f32, struct coord3d *, struct coord3d *);
s32 pickDeathCameraAngles(PropRecord *prop1, coord3d *pos, PropRecord *prop2, coord3d *collision_pos, StandTile *tile, f32 camera_dist);
Gfx* hudmsgBottomRender(Gfx* arg0);
Gfx *sub_GAME_7F08AAE8(Gfx *gdl);
Gfx *bondviewRenderCredits(Gfx *gdl);
Gfx *bondviewRenderWatch(Gfx *gdl);
Gfx *bondviewRenderGaugeBars(Gfx *gdl);

// end forward declarations

void nullsub_75(void)
{
    return;
}


void currentPlayerSetScreenSize(f32 width, f32 height)
{
    g_CurrentPlayer->c_screenwidth = width;
    g_CurrentPlayer->c_screenheight = height;
    g_CurrentPlayer->c_halfwidth = width * 0.5f;
    g_CurrentPlayer->c_halfheight = height * 0.5f;
}


void currentPlayerSetScreenPosition(f32 left, f32 top)
{
    g_CurrentPlayer->c_screenleft = left;
    g_CurrentPlayer->c_screentop = top;
}


void currentPlayerSetPerspective(f32 near, f32 fovy, f32 aspect)
{
    g_CurrentPlayer->c_perspnear = near;
    g_CurrentPlayer->c_perspfovy = fovy;
    g_CurrentPlayer->c_perspaspect = aspect;
}


void currentPlayerSetCameraScale(void)
{
	f32 fVar4;
	f32 tmp;
	f32 fVar5;
	f32 fVar2;

	g_CurrentPlayer->c_scaley = sinf(mDegToHalfRad(g_CurrentPlayer->c_perspfovy)) / (cosf(mDegToHalfRad(g_CurrentPlayer->c_perspfovy)) * g_CurrentPlayer->c_halfheight);
	g_CurrentPlayer->c_scalex = (g_CurrentPlayer->c_scaley * g_CurrentPlayer->c_perspaspect * g_CurrentPlayer->c_halfheight) / g_CurrentPlayer->c_halfwidth;

	g_CurrentPlayer->c_recipscalex = 1.0f / g_CurrentPlayer->c_scalex;
	g_CurrentPlayer->c_recipscaley = 1.0f / g_CurrentPlayer->c_scaley;

    g_CurrentPlayer->c_scalelod = g_CurrentPlayer->c_scaley;
    g_CurrentPlayer->c_scalelod60 = sinf(DegToRad(30)) / (cosf(DegToRad(30)) * 120.0f);
	g_CurrentPlayer->c_lodscalez = g_CurrentPlayer->c_scalelod / g_CurrentPlayer->c_scalelod60;
	tmp = (g_CurrentPlayer->c_lodscalez * M_U16_MAX_VALUE_F);

	if (tmp > M_U32_MAX_VALUE_F) 
    {
		g_CurrentPlayer->c_lodscalezu32 = -1;
	} 
    else 
    {
		g_CurrentPlayer->c_lodscalezu32 = tmp;
	}

	fVar2 = g_CurrentPlayer->c_halfheight * g_CurrentPlayer->c_scaley;
	fVar4 = 1.0f / sqrtf(fVar2 * fVar2 + 1.0f);
	g_CurrentPlayer->c_cameratopnorm.x = 0;
	g_CurrentPlayer->c_cameratopnorm.y = fVar4;
	g_CurrentPlayer->c_cameratopnorm.z = fVar2 * fVar4;

	fVar5 = -g_CurrentPlayer->c_halfwidth * g_CurrentPlayer->c_scalex;
	fVar4 = 1.0f / sqrtf(fVar5 * fVar5 + 1.0f);
	g_CurrentPlayer->c_cameraleftnorm.x = -fVar4;
	g_CurrentPlayer->c_cameraleftnorm.y = 0;
	g_CurrentPlayer->c_cameraleftnorm.z = -fVar5 * fVar4;
}


/**
 * Address: 7F077EEC.
 * 
 * Transforms a 2D screen coordinate to a 3D world coordinate
 *
 * 'out' looks to be a vector which probably has the length 'length'
 * It starts from the middle of the screenn.
 */
void transformAndNormalizeByLength2Dto3D(coord2d *in, coord3d *out, f32 length)
{
    f32 norm;
    f32 x;
    f32 y;
    f32 z;

    y = (g_CurrentPlayer->c_halfheight - (in->y - g_CurrentPlayer->c_screentop)) * g_CurrentPlayer->c_scaley;
    x = ((in->x - g_CurrentPlayer->c_screenleft) - g_CurrentPlayer->c_halfwidth) * g_CurrentPlayer->c_scalex;
    z = -1.0f;
    norm = length / sqrtf((x * x) + (y * y) + (z * z));
    out->x = (x * norm);
    out->y = (y * norm);
    out->z = (-1.0f * norm);
}


void scale3DCoordinates(coord3d *in, f32 value, coord3d *out)
{
    out->y = ((in->y * value) * g_CurrentPlayer->c_scaley);
    out->x = ((in->x * value) * g_CurrentPlayer->c_scalex);
}


void transform3Dto2DCoords(coord3d *in, coord2d *out)
{
    f32 inv_z = (1.0f / in->z);
    out->y = (in->y * inv_z * g_CurrentPlayer->c_recipscaley) + (g_CurrentPlayer->c_screentop + g_CurrentPlayer->c_halfheight);
    out->x = (g_CurrentPlayer->c_screenleft + g_CurrentPlayer->c_halfwidth) - (in->x * inv_z * g_CurrentPlayer->c_recipscalex);
}


void transform3Dto2DWithZScaling(coord3d *in, coord3d *out)
{
	f32 inv_z;

	if (in->z == 0.0f)
    {
		inv_z = -100000000000000000000.0f;
	} 
    else
    {
		inv_z = 1.0f / in->z;
	}

	out->y = in->y * inv_z * g_CurrentPlayer->c_recipscaley + (g_CurrentPlayer->c_screentop + g_CurrentPlayer->c_halfheight);
	out->x = (g_CurrentPlayer->c_screenleft + g_CurrentPlayer->c_halfwidth) - in->x * inv_z * g_CurrentPlayer->c_recipscalex;
}


void divide3DCoordinates(coord3d *in, f32 divisor, coord3d *out)
{
	out->y = in->y * (1.0f / divisor) * g_CurrentPlayer->c_recipscaley;
	out->x = in->x * (1.0f / divisor) * g_CurrentPlayer->c_recipscalex;
}


void transform3DCoordinatesWithAngle(coord3d *in, coord3d *out, f32 value1, f32 angle, f32 value2)
{
    f32 var1;
    f32 x;
    f32 y;
    f32 z;
    f32 var2 = sinf(mDegToHalfRad(angle)) / (cosf(mDegToHalfRad(angle)) * g_CurrentPlayer->c_halfheight);
    f32 var3 = (var2 * value2 * g_CurrentPlayer->c_halfheight) / g_CurrentPlayer->c_halfwidth;
    y = (g_CurrentPlayer->c_halfheight - (in->y - g_CurrentPlayer->c_screentop)) * var2;
    x = ((in->x - g_CurrentPlayer->c_screenleft) - g_CurrentPlayer->c_halfwidth) * var3;
    z = -1.0f;
    var1 = value1 / sqrtf((x * x) + (y * y) + (z * z));
    out->x = (x * var1);
    out->y = (y * var1);
    out->z = (-1.0f * var1);
}


/**
 * Unreferenced.
 *
 * Address 0x7F078258.
 */
void transform3DCoordinatesWithAngleAndValue(coord3d *in, coord3d *out, f32 angle, f32 value)
{
    f32 var1 = (cosf(mDegToHalfRad(angle)) * g_CurrentPlayer->c_halfheight) / (sinf(mDegToHalfRad(angle)) * in->f[2]);
    f32 var2 = (var1 * g_CurrentPlayer->c_halfwidth) / (value * g_CurrentPlayer->c_halfheight);

    out->f[1] = (in->f[1] * var1) + (g_CurrentPlayer->c_screentop + g_CurrentPlayer->c_halfheight);
    out->f[0] = (g_CurrentPlayer->c_screenleft + g_CurrentPlayer->c_halfwidth) - (in->f[0] * var2);
}

void currentPlayerSetMatrix10C4(Mtx *matrix) {
    g_CurrentPlayer->field_10C4 = matrix;
}

Mtx *currentPlayerGetMatrix10C4(void) {
    return g_CurrentPlayer->field_10C4;
}

void currentPlayerSetMatrix10C8(Mtx *matrix) {
    g_CurrentPlayer->field_10C8 = matrix;
}

Mtx *currentPlayerGetMatrix10C8(void) {
    return g_CurrentPlayer->field_10C8;
}

void currentPlayerSetProjectionMatrix(Mtx *matrix) {
    g_CurrentPlayer->projmatrix = matrix;
}

Mtx *currentPlayerGetProjectionMatrix(void) {
    return g_CurrentPlayer->projmatrix;
}

void set_BONDdata_field_10E0(s32 arg0) {
    g_CurrentPlayer->field_10E0 = arg0;
}

s32 get_BONDdata_field_10E0(void) {
    return g_CurrentPlayer->field_10E0;
}

void *currentPlayerSetMatrix10CC(Mtxf *matrix) {
    g_CurrentPlayer->field_10E8 = g_CurrentPlayer->field_10CC;
    g_CurrentPlayer->field_10CC = matrix;
    return matrix;
}

Mtxf *camGetWorldToScreenMtxf(void) {
    return g_CurrentPlayer->field_10CC;
}

void currentPlayerSetProjectionMatrixF(Mtxf *matrix) {
    g_CurrentPlayer->projmatrixf = matrix;
}

Mtxf *currentPlayerGetProjectionMatrixF(void) {
    return g_CurrentPlayer->projmatrixf;
}

Mtxf *currentPlayerGetMatrix10E8(void) {
    return g_CurrentPlayer->field_10E8;
}

void sub_GAME_7F078404(s32 arg0) {
    g_CurrentPlayer->field_10D0 = arg0;
}

s32 sub_GAME_7F078414(void) {
    return g_CurrentPlayer->field_10D0;
}

void currentPlayerSetViewToWorldMtxf(Mtxf *matrix) {
    g_CurrentPlayer->field_10EC = g_CurrentPlayer->viewtoworldmtxf;
    g_CurrentPlayer->viewtoworldmtxf = matrix;
}

Mtxf *currentPlayerGetViewToWorldMtxf(void) {
    return g_CurrentPlayer->viewtoworldmtxf;
}

Mtxf *currentPlayerGetMatrix10EC(void) {
    return g_CurrentPlayer->field_10EC;
}

void sub_GAME_7F078464(s32 arg0) {
    g_CurrentPlayer->field_10E4 = arg0;
}

s32 sub_GAME_7F078474(void)
{
    return g_CurrentPlayer->field_10E4;
}

f32 getPlayer_c_lodscalez(void)
{
    return g_CurrentPlayer->c_lodscalez;
}

u32 getPlayer_c_lodscalezu32(void)
{
    return g_CurrentPlayer->c_lodscalezu32;
}

f32 getPlayer_c_screenwidth(void)
{
    return g_CurrentPlayer->c_screenwidth;
}

f32 getPlayer_c_screenheight(void)
{
    return g_CurrentPlayer->c_screenheight;
}

f32 getPlayer_c_screenleft(void)
{
    return g_CurrentPlayer->c_screenleft;
}

f32 getPlayer_c_screentop(void)
{
    return g_CurrentPlayer->c_screentop;
}

f32 getPlayer_c_perspfovy(void)
{
    return g_CurrentPlayer->c_perspfovy;
}

f32 getPlayer_c_perspaspect(void)
{
    return g_CurrentPlayer->c_perspaspect;
}

void getPlayer_c_cameratopnorm(coord3d *out)
{
    out->x = (g_CurrentPlayer->c_cameratopnorm).x;
    out->y = (g_CurrentPlayer->c_cameratopnorm).y;
    out->z = (g_CurrentPlayer->c_cameratopnorm).z;
}

void getPlayer_c_cameratopnorm_inverted_y(coord3d *out)
{
    out->x = (g_CurrentPlayer->c_cameratopnorm).x;
    out->y = -(g_CurrentPlayer->c_cameratopnorm).y;
    out->z = (g_CurrentPlayer->c_cameratopnorm).z;
}

void getPlayer_c_cameraleftnorm(coord3d *out)
{
    out->x = (g_CurrentPlayer->c_cameraleftnorm).x;
    out->y = (g_CurrentPlayer->c_cameraleftnorm).y;
    out->z = (g_CurrentPlayer->c_cameraleftnorm).z;
}

void getPlayer_c_cameraleftnorm_inverted_x(coord3d *out)
{
    out->x = -(g_CurrentPlayer->c_cameraleftnorm).x;
    out->y = (g_CurrentPlayer->c_cameraleftnorm).y;
    out->z = (g_CurrentPlayer->c_cameraleftnorm).z;
}

f32 getPlayer_c_perspnear(void)
{
    return g_CurrentPlayer->c_perspnear;
}

#include "vista_bond/parte_02_bondviewUpdateFrustumPlanes.inc.c"
