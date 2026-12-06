
  s32 kills_this_life;    // 29F8 canonically "killsthislife"
  s32 autocrouchpos;
  s32 healthdisplaytime; // canonically "healthdisplaytime60"

  /**
   * Current tile pointer -> room.
   *
   * Offset 0x2a04.
   */
  s16 registeredroom;
  f32 field_2A08;
  f32 field_2A0C;
  s32 ptr_text_first_mp_award;
  s32 ptr_text_second_mp_award;
  coord3d field_2A18[2];
  s32 field_2A30;
  s32 field_2A34;
  s32 cur_item_weapon_getname;
  /* 0x2a3c */ f32 actual_health;
  /* 0x2a40 */ f32 actual_armor;
  ITEM_IDS field_2A44[2];
  f32 speedgo;
  s32 lock_hand_model[2];
  s32 cur_player_control_type_0;
  s32 cur_player_control_type_1;             //0x2a5c
  f32 cur_player_control_type_2;             //0x2a60
  s32 neg_vspacing_for_control_type_entry;   //0x2a64
  u32 has_set_control_type_data;             //0x2a68
  /**
   * Collision / clipping related.
   * Related to 0ffset 0x2a70.
   * Offset 0x2a6c.
   */
  s32 field_2A6C;

  /**
   * Collision / clipping related.
   * Offset 0x2a70
   */
  struct StandTile *field_2A70;

  s32 field_2A74;
  s32 field_2A78;
  s32 field_2A7C;
};

struct firing_anim_struct {
    struct weapon_firing_animation_table * pointer;
    u32 anim;
    f32 x;
    f32 y;
    f32 z;
};

struct struct_4 {
    int anonymous_0;
    float anonymous_1;
    float anonymous_2;
    float anonymous_3;
};

#ifdef BUGFIX_R0
typedef struct DamageType
{
    u32 field_0x0;
    u32 field_0x4;
    s32 field_0x8;
    f32 field_0xC;
    s32 flashStartFrame;
    u32 flashFullFrame;
    s32 flashEndFrame;
    f32 maxAlpha;
    u32 red;
    u32 green;
    u32 blue;
} DamageType;
#else
typedef struct DamageType
{
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xC;
    f32 flashStartFrame;
    f32 flashFullFrame;
    f32 flashEndFrame;
    f32 maxAlpha;
    u32 red;
    u32 green;
    u32 blue;
} DamageType;
#endif

typedef struct HealthDisplayDuration 
{
    s32 validStartFrame;          // When positive the health display does not show up at all.
    s32 updateToRealHealthFrame;  // Frame to switch from showing the health before taking damage, to showing the new health value.
    s32 hideHealthFrame;          // Frame to remove the health/armor gauge from the screen.
} HealthDisplayDuration;

/**
 * First person weapon animation keyframe. Used for special weapons like the Throwing Knife and Taser.
 */
typedef struct Weapon1PTransformKeyframe {
    u32 isFinalKey;
    coord3d pos; // local space (+right/-left, +up/-down, +backward/-forward)
    coord3d rot;
    f32 interpParam; // Not sure, maybe some kind of interpolation between frames.
    f32 duration;
} Weapon1PTransformKeyframe;

// placeholder while matching
struct move_bond_temp_struct {
    s32 unk00;
    s32 unk04;
};

//D:80036424
extern s32 g_bondviewForceDisarm;
//D:80036428
extern s32 resolution;
//D:8003642C
extern s32 cameraBufferToggle;
//D:80036430
extern s32 cameraFrameCounter1;
//D:80036434
extern s32 cameraFrameCounter2;
//D:80036438
extern s32 camera_80036438;
//D:8003643C
extern s32 credits_state;
//D:80036440
extern CreditsEntry *credits_pointer;
//D:80036444
extern s32 g_SurroundBondWithExplosionsFlag;
//D:80036448
extern s32 g_PlayerIsInTank;
//D:8003644C
extern struct PropRecord *g_WorldTankProp;

//D:80036450
extern struct PropRecord *g_PlayerTankProp;

/**
 * Related to g_PlayerTankProp.
 * Address 0x80036454.
 */
extern f32 g_PlayerTankYOffset;

//D:80036458
extern ALSoundState * g_TankSfxState[2];

//D:80036460
extern f32 g_TankTurnSpeed;
//D:80036464
extern f32 g_TankOrientationAngle;
//D:80036468
extern f32 tank_turret_unused_angle;
//D:8003646C
extern f32 g_TankTurretVerticalAngle;
//D:80036470
extern f32 g_TankTurretVerticalAngleRelated;
//D:80036474
extern f32 g_TankTurretOrientationAngleRad;
//D:80036478
extern f32 g_TankTurretOrientationAngleDeg;
//D:8003647C
extern f32 tank_turret_turn_speed;
//D:80036480
extern s32 g_BondCanEnterTank;
//D:80036484
extern f32 g_TankTurretAngle;
//D:80036488
extern f32 g_TankTurretTurn;
//D:8003648C
extern s32 g_ExplodeTankOnDeathFlag;
//D:80036490
extern s32 g_TankDamagePenaltyTicks;
//D:80036494
extern enum CAMERAMODE g_CameraMode;
//D:80036498
extern enum CAMERAMODE g_CameraAfterCinema;
//D:8003649C
extern s32 camera_fade_active;
//D:800364A0
extern s32 stop_time_flag;
//D:800364A4
extern f32 camera_transition_timer;
//D:800364A8
extern s32 intro_camera_index;
//D:800364AC
extern struct SetupIntroSwirl *g_IntroSwirl;
//D:800364B0
extern s32 is_timer_active;
//D:800364B4
/**
 * Used to make the player invincible upon level completion.
 * This is separate from the invincibility cheat, stored in cheatBondInvincible.
 */
extern bool g_PlayerInvincible;
//D:800364B8
extern struct SetupIntroCamera* g_CurrentSetupIntroCamera;
//D:800364BC
extern s32 g_SetupIntroCameraCount;
//D:800364C0
extern struct SetupIntroCamera *ptr_random06cam_entry;
//D:800364C4
extern s32 g_VisibleToGuardsFlag;
//D:800364C8
extern s32 obj_collision_flag;
//D:800364CC
extern f32 D_800364CC;
//D:800364D0
extern f32 D_800364D0;
//D:800364D4
extern f32 D_800364D4;
//D:800364D8
extern s32 g_bondviewBondDeathAnimations[];

//D:8003650C
extern s32 g_bondviewBondDeathAnimationsCount;
//D:80036510
extern enum CAMERAMODE camera_mode;
//D:80036514
extern s32 g_IntroAnimationIndex;
/*
D:80036518     stage_intro_anim_table:struct_4 <0x5744, 95.0, -1.0, 0.02>
D:80036528                     struct_4 <0x6254, 7.0, 40.0, 0.5>
D:80036538                     struct_4 <0x78C8, 0.0, -1.0, 0.5>
D:80036548                     struct_4 <0x7AA8, 0.0, -1.0, 0.5>
D:80036558                     struct_4 <0x7C4C, 0.0, -1.0, 0.5>
D:80036568                     struct_4 <0x7D04, 0.0, -1.0, 0.5>
D:80036578                     struct_4 <0x7F0C, 0.0, -1.0, 0.5>
D:80036588                     struct_4 <0x7FB4, 0.0, -1.0, 0.5>
D:80036598                     struct_4 <0xD89C, 0.0, -1.0, 0.5>
D:800365A8     flt_watch_transition_time: .float 0.90909088
D:800365AC     dummy_08_pp7_obj:.word 0x1000008
D:800365B0                     .word 0xBF4000
D:800365B4                     .word 0, 0, 0, 0
D:800365C4                     .byte 0x3F
D:800365C5                     .byte 0x80, 0, 0
D:800365C8                     .word 0, 0, 0, 0
D:800365D8                     .byte 0x3F
D:800365D9                     .byte 0x80, 0, 0
D:800365DC                     .word 0, 0, 0, 0
D:800365EC                     .byte 0x3F
D:800365ED                     .byte 0x80, 0, 0
D:800365F0                     .align 5
D:80036600                     .byte 0x3F
D:80036601                     .byte 0x80, 0, 0
D:80036604                     .align 5
D:80036620                     .byte 0x44
D:80036621                     .byte 0x7A, 0, 0
D:80036624                     .word 0xFFFFFF00, 0xFFFFFF00, 0x4FFFFFF
*/
//D:80036630
extern u32 D_80036630;
//D:80036634
extern struct DamageType g_DamageTypes[];
/*
D:80036638                     .byte 0
D:80036639                     .byte 0, 0, 0xA
D:8003663C                     .word 0x3C, 0x3F19999A, 0
D:80036648                     .byte 0
D:80036649                     .byte 0, 0, 5
D:8003664C                     .word 0x28, 0x3F800000, 0xFF, 0xFF, 0xFF, 0
D:80036664                     .byte 0
D:80036665                     .byte 0, 0, 0xA
D:80036668                     .word 0x3C, 0x3F19999A, 0
D:80036674                     .byte 0
D:80036675                     .byte 0, 0, 5
D:80036678                     .word 0x28, 0x3F800000, 0xFF, 0xFF, 0xFF, 0
D:80036690                     .byte 0
D:80036691                     .byte 0, 0, 0xA
D:80036694                     .word 0x32, 0x3F19999A, 0
D:800366A0                     .word 5, 0x1E, 0x3F4CCCCD, 0xFF, 0xFF, 0xFF, 0
D:800366BC                     .byte 0
D:800366BD                     .byte 0, 0, 0xA
D:800366C0                     .word 0x28, 0x3F19999A, 0
D:800366CC                     .byte 0
D:800366CD                     .byte 0, 0, 5
D:800366D0                     .word 0x19, 0x3F19999A, 0xFF, 0xFF, 0xFF, 0
D:800366E8                     .byte 0
D:800366E9                     .byte 0, 0, 0xA
D:800366EC                     .word 0x23, 0x3F19999A, 0
D:800366F8                     .byte 0
D:800366F9                     .byte 0, 0, 5
D:800366FC                     .word 0x16, 0x3F0CCCCD, 0xFF, 0xFF, 0xFF, 0
D:80036714                     .byte 0
D:80036715                     .byte 0, 0, 0xA
D:80036718                     .word 0x1E, 0x3F19999A, 0
D:80036724                     .word 5, 0x13, 0x3F000000, 0xFF, 0xFF, 0xFF, 0
D:80036740                     .byte 0
D:80036741                     .byte 0, 0, 0xA
D:80036744                     .word 0x1E, 0x3F19999A, 0
D:80036750                     .word 5, 0x11, 0x3EE66666, 0xFF, 0xFF, 0xFF, 0
D:8003676C                     .byte 0
D:8003676D                     .byte 0, 0, 0xA
D:80036770                     .word 0x1E, 0x3F19999A, 0
D:8003677C                     .word 5, 0xF, 0x3ECCCCCD, 0xFF, 0xFF, 0xFF
D:80036794     g_HealthDisplayDurations:.word 0
D:80036798                     .byte 0
D:80036799                     .byte 0, 0, 0x28
D:8003679C                     .word 0x64, 0
D:800367A4                     .byte 0
D:800367A5                     .byte 0, 0, 0x1E
D:800367A8                     .word 0x50, 0
D:800367B0                     .byte 0
D:800367B1                     .byte 0, 0, 0x14
D:800367B4                     .word 0x3C, 0
D:800367BC                     .byte 0
D:800367BD                     .byte 0, 0, 0x14
D:800367C0                     .word 0x3C, 0
D:800367C8                     .byte 0
D:800367C9                     .byte 0, 0, 0x14
D:800367CC                     .word 0x3C, 0
D:800367D4                     .byte 0
D:800367D5                     .byte 0, 0, 0x14
D:800367D8                     .word 0x32, 0
D:800367E0                     .word 0x14, 0x32, 0
D:800367EC                     .byte 0
D:800367ED                     .byte 0, 0, 0x14
D:800367F0                     .word 0x32
*/

extern struct coord3d g_DefaultFrozenPlayerPos;
extern struct coord3d g_DefaultFrozenPlayerPos2;
extern struct coord3d g_DefaultFrozenPlayerOffset;
extern struct coord3d g_DefaultFrozenMoveOffset;

//D:80036830
extern coord3d ZeroCoord;
//D:8003683C
extern ModelRenderData D_8003683C;
//D:8003687C
extern coord3d ZeroCoordWatchPos;
//D:8003688C
extern coord3d ZeroCoordSpawnPos;
//D:80036898
extern s32 status_bar_text_buffer_index;
//D:8003689C
extern s32 display_statusbar;
//D:800368A0
extern s32 copy_1stfonttable;
//D:800368A4
extern s32 copy_2ndfonttable;
//D:800368A8
extern s32 upper_text_buffer_index;
//D:800368AC
extern s32 display_upper_text_window;
//D:800368B0
extern s32 upper_text_window_timer;
extern s32 g_UpperTextDisplayFlag;
/*
D:800368D8     firing_animation_groups:firing_anim_struct <pistol_firing_animation_group1, 0, 0.1, 79.0, 87.0>
D:800368D8                                              # DATA XREF: sub_CODE_7F08B0F0+720o
D:800368EC                     firing_anim_struct <stru_D_800306F0, 0, 0.5, 0.0, -1.0>
D:80036900                     firing_anim_struct <stru_D_80030738, 0, 0.5, 0.0, -1.0>
D:80036914                     firing_anim_struct <stru_D_800308A0, 0, 0.5, 0.0, -1.0>
D:80036928                     firing_anim_struct <stru_D_800308E8, 0, 0.5, 0.0, -1.0>
D:8003693C                     firing_anim_struct <crouched_pistol_firing_animation_group1, 0, 0.1, 56.0, 68.0>
D:80036950                     firing_anim_struct <rifle_firing_animation_group1, 0, 0.050000001, 35.0, 40.0>
D:80036964                     firing_anim_struct <stru_D_80030660, 0, 0.5, 0.0, -1.0>
D:80036978                     firing_anim_struct <stru_D_800306A8, 0, 0.5, 0.0, -1.0>
D:8003698C                     firing_anim_struct <stru_D_800308A0, 0, 0.5, 0.0, -1.0>
D:800369A0                     firing_anim_struct <stru_D_800308E8, 0, 0.5, 0.0, -1.0>
D:800369B4                     firing_anim_struct <stru_D_8002F7A8, 0, 0.1, 45.0, 55.0>
D:800369C8                     firing_anim_struct <0, 0x8194, 0.25, 0.0, -1.0>
D:800369DC                     firing_anim_struct <0, 0x8204, 0.5, 0.0, -1.0>
D:800369F0                     firing_anim_struct <0, 0x777C, 0.5, 0.0, -1.0>
D:80036A04                     firing_anim_struct <stru_D_800308A0, 0, 0.5, 0.0, -1.0>
D:80036A18                     firing_anim_struct <stru_D_800308E8, 0, 0.5, 0.0, -1.0>
D:80036A2C                     firing_anim_struct <0, 0x6C18, 0.050000001, 28.0, 29.0>
D:80036A40                     firing_anim_struct <doubles_firing_animation_group1, 0, 0.1, 32.0, 42.0>
D:80036A54                     firing_anim_struct <stru_D_80030780, 0, 0.5, 0.0, -1.0>
D:80036A68                     firing_anim_struct <stru_D_800307C8, 0, 0.5, 0.0, -1.0>
D:80036A7C                     firing_anim_struct <stru_D_800308A0, 0, 0.5, 0.0, -1.0>
D:80036A90                     firing_anim_struct <stru_D_800308A0, 0, 0.5, 0.0, -1.0>
D:80036AA4                     firing_anim_struct <crouched_doubles_firing_animation_group1, 0, 0.1, 37.0, 47.0>
*/
//D:80036AB8
extern s32 D_80036AB8;
//D:80036ABC
extern s32 D_80036ABC;
//D:80036AC0
extern f32 D_80036AC0;
//D:80036AC4
extern f32 D_80036AC4;

extern s32 startpadcount;
extern vec3d g_ForceBondMoveOffset;
extern s32 mission_timer;

#if defined(VERSION_JP) || defined(VERSION_EU)
extern f32 watch_time_0;
#else
extern s32 watch_time_0;
#endif

extern f32 watch_transition_time;
// ITEM_IDS
extern ITEM_IDS starting_weapon[2];
extern PadRecord *g_Startpad[];
extern s32 startpadcount;
extern StandTilePoint *dword_CODE_bss_80079DA0;
extern StandTilePoint *dword_CODE_bss_80079DA4;

#define BSS_80079DA8_LENGTH 8
extern s32 dword_CODE_bss_80079DA8[];




PropRecord* getCurrentPlayerProp(void);

f32 currentPlayerGetHealth(void);
f32 currentPlayerGetArmor(void);

bool currentPlayerGetIsAiming(void);

void currentPlayerSetScreenSize(f32 width, f32 height);
void currentPlayerSetCameraScale(void);
void currentPlayerSetScreenPosition(f32 left, f32 top);
void currentPlayerSetPerspective(f32 near, f32 fovy, f32 aspect);

f32 getPlayer_c_screenwidth(void);
f32 getPlayer_c_screenheight(void);
f32 getPlayer_c_screenleft(void);
f32 getPlayer_c_screentop(void);
f32 getPlayer_c_perspfovy(void);
f32 getPlayer_c_perspaspect(void);

void currentPlayerSetXAutoAimEnabled(bool enabled);
bool currentPlayerGetXAutoAimEnabled(void);
bool currentPlayerGetXAutoAimEnabledRedirect(void);
void currentPlayerSetYAutoAimEnabled(s32 enabled);
bool currentPlayerGetYAutoAimEnabled(void);
bool currentPlayerGetYAutoAimEnabledRedirect(void);
void currentPlayerSetLookAheadSetting(bool enabled);

u32 bondviewGetCameraMode(void);

void bondviewTriggerWatchZoom(f32 zoominfovy);

void trigger_watch_zoom(f32 final, f32 time);

void set_open_close_solo_watch_menu_to1(void);

void init_player_BONDdata(void);
void bondviewPlayerBeginLife(void);


void bondviewMovePlayerUpdateViewport(s8 arg0, s8 arg1, u16 arg2);

#if defined(BUGFIX_R1)
#define HUDMESSAGEBOTTOM jp_hudmsgBottomShow
void hudmsgBottomShow(char *string, s32 arg1, s32 arg2);
void jp_hudmsgBottomShow(char *string);
#else
// VERSION_US
#define HUDMESSAGEBOTTOM hudmsgBottomShow
void hudmsgBottomShow(char *string);
void setFontTables(s32 arg0, s32 arg1);
#endif

Gfx * bondviewRenderDebugBondView(Gfx *arg0);
s32 bond_pressed_reload_activate(void);
Gfx* write_stan_tiles_in_yellow(Gfx *arg0);
Gfx * maybe_mp_interface(Gfx *arg0);
Gfx * bondviewRemoved7F08BCB8(Gfx *arg0);
bool camIsPosInScreen(coord3d *vec_scale, f32 norm_scale);
bool camIsPosInScreenBox(coord3d *, f32, struct bbox2d *);
s32 getMissiontimer(void);
void solo_char_load(void);
void bondviewUpdateYAutoAimTime(struct PropRecord *autoaim_target, f32 auto_aim_y);
void bondviewUpdateXAutoAimTime(struct PropRecord *autoaim_target, f32 auto_aim_x);
void bondviewSet3dCoord7F07CEB0(coord3d *arg0);
f32 bondviewYPositionRelated(struct StandTile *arg0, f32 arg1, f32 arg2);
f32 bondviewGetPlayerDuckingHeightRelated(struct player *player);
void bondviewGetCollisionRadius(PropRecord* arg0, f32 *collision_radius, f32 *height, f32 *always_30);
void bondviewUpdatePlayerY(s32 use_stanHeight, f32 stanHeight_offset);
void currentPlayerSetFadeColour(s32 r, s32 g, s32 b, f32 frac);
void currentPlayerSetFadeFrac(f32 maxfadetime, f32 frac);
f32 bondviewGetPlayerStanHeight(struct player *player);
void record_damage_kills(f32, f32, f32, s32, s32);
void bondviewCallRecordDamageKills(f32 arg0, f32 rad, s32 arg2, s32 arg3);
int bondviewGetIfCurrentPlayerDamageShowTime(void);
int bondviewGetIfCurrentPlayerHealthShowTime(void);
u8 bondviewGetCurrentPlayersRoom(void);
coord3d *bondviewGetCurrentPlayersPosition(void);
void bondviewUpdateGuardTankFlagsRelated(PropRecord *prop, s32 flag);
void bondviewGetPropHeightRelatedValues(PropRecord *arg0, struct rect4f **field_B0, s32 *arg2, f32 *height_related, f32 *collision);
void bondviewAddCurrentPlayerArmor(f32 arg0);
void bondviewResetIntroCameraMessageDialogs(void);
void hudmsgsSetOn(s32 flag);
void hudmsgsSetOff(s32 flags);
Gfx* bondviewGfxPlayerField5cMatrix(Gfx* gdl);
Mtxf *currentPlayerGetViewToWorldMtxf(void);
void sub_GAME_7F08BEEC(Mtxf *arg0, s32 arg1);
void currentPlayerStartChrFade(f32 duration60, f32 targetfrac);
s32 bondviewGetVisibleToGuardsFlag(void);
u8 get_bondata_invincible_flag(void);
void set_bondata_invincible_flag(u32 arg0);
void bondviewSetVisibleToGuardsFlag(s32 param_1);
Mtxf *currentPlayerGetMatrix10EC(void);
f32 bondviewGetPlayerYawRadians(void);
Mtxf *camGetWorldToScreenMtxf(void);
void transformAndNormalizeByLength2Dto3D(struct coord2d *in, coord3d *out, f32 value);
void bondviewTransformManyPosToViewMatrix(RenderPosView *arg0, s32 arg1);
s32 sub_GAME_7F078474(void);
s32 get_BONDdata_field_10E0(void);
Mtx *currentPlayerGetProjectionMatrix(void);
Gfx *bondviewRenderProp(PropRecord *arg0, Gfx *arg1, s32 arg2);
f32 getPlayer_c_lodscalez(void);
f32 bondviewGetBondBreathing(void);
void     bondviewClearUpperTextDisplayFlag(int param_1);

void     bondviewSetUpperTextDisplayFlag(PLAYERFLAG flag);
void     bondviewSetCameraMode(s32 arg0);
bool     isBondInTank(void);
void     hudmsgTopShow(char* string);
void     SurroundWithExplosions(int delay);
s32 check_watch_page_transistion_running(void);
f32 bondviewWatchAnimationRelated(void);
struct coord3d *getCurrentPlayerPrevPos(void);
struct PropRecord *get_ptr_for_players_tank(void);
s32 bondviewGetRandomSpawnPadIndex(void);
void change_player_pos_to_target(struct collision434* arg0, struct coord3d *arg1, struct StandTile *arg2);
void sub_GAME_7F089718(f32);
void bondviewResetUpperTextDisplay(void);
Mtxf *currentPlayerGetProjectionMatrixF(void);
void transform3Dto2DCoords(coord3d *in, coord2d *out);
void bondviewRemovePlayerBody(void);
void currentPlayerAdjustFade(f32 maxfadetime, s32 r, s32 g, s32 b, f32 frac);
void bondviewSelectCuff(Model *model, ModelFileHeader *header, s32 switchindex);
void sub_GAME_7F08976C(f32 param_1);

