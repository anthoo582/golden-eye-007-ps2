
struct player
{
  s32 cameramode; // canonical name

  /**
   * Offset 0x0004.
   */
  coord3d pos; // canonical "memcampos" ?

  /**
   * Offset 0x0010.
   */
  coord3d pos2;

  /**
   * Offset 0x001c.
   */
  coord3d offset;

  /**
   * Offset 0x0028.
   */
  coord3d pos3;

  /**
   * Offset 0x0034.
   */
  StandTile *cameratile;

  /**
   * Offset 0x0038.
   */
  coord3d current_model_pos;

  /**
   * Offset 0x0044.
   */
  coord3d previous_model_pos;

  /**
   * Offset 0x0050.
   */
  coord3d current_room_pos;

  /**
   * Used as parameter to gbi macro.
   * Offset 0x005c.
   */
  s32 field_5C;

  /* 0x0060 */ s32 field_60;
  /* 0x0064 */ s32 field_64;
  /* 0x0068 */ s32 field_68;

  /**
   * Collision / clipping related.
   * Related to y offset.
   * Offset 0x006c.
   */
  /* 0x006c */ f32 field_6C;

  /**
   * Collision / clipping related.
   * Seems to hold save value as stanHeight.
   * Offset 0x0070.
   */
  /* 0x0070 */ f32 field_70;

  /* 0x0074 0x800c67d4 */ f32 stanHeight;

  /* 0x0078 */ f32 field_78;

  /**
   * Collision / clipping related.
   * Used when descending down stairs/ramp.
   * Offset 0x007c.
   */
  /* 0x007c */ f32 field_7C;

  /* 0x0080 */ f32 field_80;

  /**
   * Collision / clipping related.
   * Offset 0x0084.
   */
  /* 0x0084 */ f32 field_84;

  /**
   * Collision / clipping related.
   * Offset 0x0088.
   */
  /* 0x0088 */ f32 field_88;

  /**
   * Collision / clipping related.
   * Offset 0x008c.
   */
  /* 0x008c */ s32 field_8C;

  /**
   * Collision / clipping related.
   * When Bond falls off a ladder or similar, will "overshoot" vertical default.
   * Current offset is stored in this field.
   *
   * Offset 0x0090.
   */
  /* 0x0090 */ f32 vertical_bounce_adjust;
  /* 0x0094 */ s32 field_94;
  /* 0x0098 */ f32 field_98;

  /**
   * Flag: 0, 1, 2
  */
  /* 0x009c */ s32 crouchpos; // canonical name

  /**
   * Varies from 0.0f to -100.0f
   */
  /* 0x00a0 */ f32 ducking_height_offset; // canonical "crouchoffset" ?

  /**
   * Crouch related, only used while moving up or down into or
   * out of crouch position.
  */
  /* 0x00a4 */ f32 field_A4;
  /* 0x00a8 */ PropRecord* prop;
  /* 0x00ac */ s32 field_AC;

  /**
   * Offset 0x00b0.
   */
  struct rect4f collision_bounds;

  /* 0x00d0 */ s32 field_D0;

  /**
   * bodyModel is the third person model - it's seen by the other players in MP, and
   * during intro/outros/death scenes in SP.
   */
  /* 0x00d4 */ struct Model *bodyModel; //canonically bondsub
  
  /* 0x00d8 */ s32 bonddead; // canonical name
  /* 0x00dc */ f32 bondhealth; // canonical name
  /* 0x00e0 */ f32 bondarmour;
  /* 0x00e4 */ f32 oldhealth; // canonical name
  /* 0x00e8 */ f32 oldarmour; // canonical name
  /* 0x00ec */ f32 apparenthealth; // canonical name
  /* 0x00f0 */ f32 apparentarmour; // canonical name

#if defined(VERSION_JP) || defined (VERSION_EU)

    /*
    * When a non-negative integer:
    * - hide ammo and aim sight
    * - hide any active speech text
    * - disable shoot and B press interact
    * Otherwise,
    * - undo the above.
    * 0x00f4
    **/
    f32 damageshowtime;

    /**
     * When a non-negative integer:
     * - Show health and body armor overlay if Bond isn't dead.
     * Otherwise,
     * - undo the above.
     * 0x00f8
     **/
    f32 healthshowtime;
#else
  /* See comments above. 0x00f4 */ s32 damageshowtime; // canonical name
  /* See comments above. 0x00f8 */ s32 healthshowtime; // canonical name
#endif


  /* 0x00fc */ s32 healthshowmode; // canonical name
  /* 0x0100 */ s32 field_100; // unused

  /**
  * The field names from this point up to bondbreathing are canonical names
  * with the exceptions of autoaim_target_y and autoaim_target_x.
  */

  /* 0x0104 */ bool docentreupdown;

  /**
   * Assigned to 0 but never read.
   * Probably "lastupdown60" based on this list: https://gist.github.com/kholdfuzion/ec713f2c0a36fbfbd4f71568073f47bc
   * 0x0108
   */
  s32 lastupdown60;

  /**
   * When the player is doing manual pitch inputs, this is set to true so
   * the automatic look ahead pitch adjust is interrupted.
   * 0x010c
   */
  bool prevupdown;

  /**
  * If the player is moving forward quickly, and has made a manual pitch adjustment, suppress
  * the automatic look ahead pitch adjusting until the player has slowed down.
  * 0x0110
  */
  bool movecentrerelease;

  /**
   * If enabled, test the tiles ahead of the player for the look ahead functionality.
   * This is always enabled.
   * 0x0114
   */
  bool lookaheadcentreenabled;

  /**
   * Look Ahead Setting in the watch menu.
   * 0x0118
   */
  bool automovecentreenabled;

  /**
   * Always false.
   * 0x011c
   */
  bool fastmovecentreenabled;

  /**
   * True when Look Ahead is enabled and the player is giving strong
   * forwards or backwards input.
   * 0x0120
   */
  bool automovecentre;

  /**
   * 0: crosshair shown on screen
   * 1: crosshair hidden
   * Only applies in level, when in control of bond.
   * Address 0x800c6884
  */
  /* 0x0124 */ s32 insightaimmode;
  /* 0x0128 */ s32 autoyaimenabled;
  /* 0x012c */ f32 autoaimy;
  /* 0x0130 */ struct PropRecord *autoaim_target_y;
  /* 0x0134 */ s32 autoyaimtime60;
  /* 0x0138 */ s32 autoxaimenabled;
  /* 0x013c */ f32 autoaimx;
  /* 0x0140 */ struct PropRecord *autoaim_target_x;
  /* 0x0144 */ s32 autoxaimtime60;

  /* 0x0148 */ f32 vv_theta;
  /* 0x014c */ f32 speedtheta;

  /**
   * Computed value from vv_theta, used to calculate boost direction.
   * 0x0150
   **/
  f32 vv_costheta;

  /**
   * Computed value from vv_theta, used to calculate boost direction.
   * 0x0154
   **/
  f32 vv_sintheta;

  /**
   * Vertical look angle.
   * 0x0158
   **/
  f32 vv_verta;

  /**
   * Vertical look angle. Computed value from vv_verta, should always be between 0 and 360 degrees.
   * 0x015c
   **/
  f32 vv_verta360;

  /* 0x0160 */ f32 speedverta;

  /**
   * Computed value from vv_verta360, but otherwise unused?
   * 0x0164
   **/
  f32 vv_cosverta;

  /**
   * Computed value from vv_verta360, but otherwise unused?
   * 0x0168
   **/
  f32 vv_sinverta;

  /* 0x016c */ f32 speedsideways;
  /* 0x0170 */ f32 speedstrafe;
  /* 0x0174 */ f32 speedforwards;

  /**
   * Normal run speed: 1.0
   * After 3 seconds of running: 1.35.
   * Address 0x80c68d8
  */
  /* 0x0178 */ f32 speedboost;

  /**
   * How long Bond has been running
  */
  /* 0x017c */ s32 speedmaxtime60;

  coord3d bondshotspeed; //0x180

  // offset 0x18c
  f32 bondfadetime60;

  // offset 0x190
  f32 bondfadetimemax60;

  // offset 0x194
  f32 bondfadefracold;

  // offset 0x198
  f32 bondfadefracnew;

  // offset 0x19c
  f32 bondbreathing;

  s32 field_1A0;
  s32 field_1A4;
  s32 field_1A8;
  s32 field_1AC;
  s32 field_1B0;
  s32 field_1B4;
  s32 field_1B8;
  s32 field_1BC;

  /**
   * Current pause time.
   * Resets after every new pause.
   * Address 0x800c6920
  */
  s32 watch_pause_time;

  /* 0x01c4 */ s32 timer_1C4;
  /* 0x01c8 */ s32 watch_animation_state;

  /**
   * 1 = level is active
   * 0 = game is paused
   * Changes to zero only after fully entering watch.
   * Address 0x800c692c
  */
  s32 outside_watch_menu;
  s32 open_close_solo_watch_menu;
  f32 field_1D4;
  f32 field_1D8;
  f32 pause_watch_position;
  f32 field_1E0;
  f32 field_1E4;
  f32 field_1E8;
  f32 field_1EC;
  f32 field_1F0;
  f32 field_1F4;
  s32 field_1F8;
  s32 field_1FC;
  /**
   * Pausing flag.
   * 0 = level is active
   * 1 = begin pause animation. Set as soon as moving arm begins, cleared when moving arm ends.
   * 0x800C6960
  */
  s32 pausing_flag; // 0x200
  f32 pause_starting_angle; // 0x204
  f32 pause_saved_verta; // 0x208, camera pitch to restore after pause
  f32 pause_target_verta; // 0x20c
  f32 pause_transition_time; // 0x210, elapsed time
  f32 pause_transition_duration; // 0x214, max/duration

  /**
   * Pausing states.
   * 0 = Unpaused
   * 1 = Entering pause.
   * 2 = Leaving pause.
   * 3 = Paused.
   */
  s32 pause_state; // 0x218
  s32 field_21C;
  s32 step_in_view_watch_animation;
  f32 pause_animation_counter;

  /**
   * Offset 0x0228.
   */
  f32 pause_watch_related;

  /**
   * Looks to be same as pause_watch_related, but adjusted by scale factor.
   * Offset 0x022c.
   */
  f32 pause_watch_related_scaled;

  s32 something_with_watch_object_instance;

  s32 field_234;
  s32 field_238;
  s32 field_23C;
  s32 field_240;
  f32 watch_scale_destination;
  s32 field_248;
  s32 field_24C;
  s32 field_250;
  s32 field_254;

  /**
   * Some kind of adjustment applied before scaling to set pause_watch_related_scaled.
   * Offset 0x0258.
   */
  f32 pause_watch_related_adjust;
  s32 field_25C;
  s32 field_260;
  s32 field_264;
  s32 field_268;
  s32 field_26C;
  s32 field_270;
  s32 field_274;
  s32 field_278;
  s32 field_27C;
  s32 field_280;
  s32 field_284;
  s32 field_288;
  s32 field_28C;
  s32 field_290;
  s32 field_294;
  s32 field_298;
  s32 field_29C;
  s32 field_2A0;
  s32 field_2A4;
  s32 field_2A8;
  s32 field_2AC;
  s32 field_2B0;
  s32 field_2B4;
  s32 field_2B8;
  s32 field_2BC;
  s32 field_2C0;
  s32 field_2C4;
  s32 field_2C8;
  s32 field_2CC;
  s32 field_2D0;
  s32 field_2D4;
  s32 field_2D8;
  s32 field_2DC;
  s32 field_2E0;
  s32 field_2E4;
  s32 field_2E8;
  s32 field_2EC;
  s32 field_2F0;
  s32 field_2F4;
  s32 field_2F8;
  s32 field_2FC;
  s32 field_300;
  s32 field_304;
  s32 field_308;
  s32 field_30C;
  s32 field_310;
  s32 field_314;
  s32 field_318;
  s32 field_31C;
  s32 field_320;
  s32 field_324;
  s32 field_328;
  s32 field_32C;
  s32 field_330;
  s32 field_334;
  s32 field_338;
  s32 field_33C;
  s32 field_340;
  s32 field_344;
  s32 field_348;
  s32 field_34C;
  s32 field_350;
  s32 field_354;
  s32 field_358;
  s32 field_35C;
  s32 field_360;
  s32 field_364;
  s32 field_368;
  s32 field_36C;
  s32 field_370;
  s32 field_374;
  s32 field_378;
  s32 field_37C;
  s32 field_380;
  s32 field_384;
  s32 field_388;
  s32 field_38C;
  s32 field_390;
  s32 field_394;
  s32 field_398;
  s32 field_39C;
  s32 field_3A0;
  s32 field_3A4;
  s32 field_3A8;
  s32 field_3AC;
  s32 field_3B0;

  /**
   * Copy of buttons pressed.
   * Address 0x800C6B17
  */
  u16 buttons_pressed;
  u16 prev_buttons_pressed;

  struct coord3d field_3B8;

  f32 field_3C4;
  f32 field_3C8;
  f32 field_3CC;

  /**
   * Canonical names from here up through deathanimfinished.
   */
  s32 colourscreenred;
  s32 colourscreengreen;
  s32 colourscreenblue;
  f32 colourscreenfrac;
  f32 colourfadetime60;

  /**
   * Offset 0x3e4.
   */
  f32 colourfadetimemax60;
  s32 colourfaderedold;
  s32 colourfaderednew;
  s32 colourfadegreenold;
  s32 colourfadegreennew;
  s32 colourfadeblueold;
  s32 colourfadebluenew;
  f32 colourfadefracold;
  f32 colourfadefracnew;

  /*
  * Something with position, like previous x position.
  * Offset 0x408.
  */
  coord3d bondprevpos;

  f32 thetadie; //0x414
  f32 vertadie; //0x418
  s32 bondtype; //0x41c
  s32 startnewbonddie; //0x420

  /**
   * Multiplayer related.
   * Offset 0x424.
   */
  s32 redbloodfinished;

  /**
   * Multiplayer related.
   * Offset 0x428.
   */
  s32 deathanimfinished;
  s32 field_42c; 
  s32 controldef; //0x430 canonical name

  struct collision434 previous_collision_info; // canonical "periminfo" ?
  struct collision434 field_488;

  /**
   * Canonical names from here up to standcnt.
   */

  s32 resetheadpos; // bool
  s32 resetheadrot; // bool
  s32 resetheadtick; // bool 0x4e4

  s32 headanim; // index into array of pointers. Pointers are for animations.

  // has NTSC<->PAL difference, but not (5/6)
  f32 headdamp;
  s32 headwalkingtime60; //0x4f0
  f32 headamplitude; //0x4f4
  f32 sideamplitude; //0x4f8
  coord3d headpos;
  vec3d headlook;

  vec3d headup;
  coord3d headpossum;

  // headlooksum[2] has NTSC->PAL conversion rate (5/6)
  coord3d headlooksum;

  // headupsum[1] has NTSC->PAL conversion rate (5/6)
  vec3d headupsum;
  coord3d headbodyoffset; //0x544
  f32 standheight; // old name stationary_ground_offset

  // f32[4] ?? or 2 x f32[2] ??
  coord3d standbodyoffset; //0x554
  f32 standfrac; //0x560

  // offset 0x564
  vec3d standlook[2];

  // offset 0x57C
  vec3d standup[2];

  // offset 0x594
  s32 standcnt;
  Model *model;
  s32 field_59C;
  s32 field_5A0;
  s32 field_5A4;
  s32 field_5A8;
  s32 field_5AC;
  s32 field_5B0;
  s32 field_5B4;
  s32 field_5B8;
  s8 animFlipFlag;
  s8 field_5BD;
  s8 field_5BE;
  s8 field_5BF;

  f32 field_5C0;

  s32 field_5C4;
  s32 field_5C8;
  s32 field_5CC;
  s32 field_5D0;
  s32 field_5D4;
  s32 field_5D8;
  s32 field_5DC;
  s32 field_5E0;
  s32 field_5E4;
  s32 field_5E8;
  s32 field_5EC;
  s32 field_5F0;
  s32 field_5F4;
  s32 field_5F8;
  s32 field_5FC;
  s32 field_600;
  s32 field_604;
  s32 field_608;
  s32 field_60C;
  s32 field_610;
  s32 field_614;
  s32 field_618;
  s32 field_61C;
  s32 field_620;
  s32 field_624;
  s32 field_628;
  s32 field_62C;
  s32 field_630;
  s32 field_634;
  s32 field_638;
  s32 field_63C;
  s32 field_640;
  s32 field_644;
  s32 field_648;
  s32 field_64C;
  s32 field_650;
  s32 field_654;
  s32 field_658;
  s32 field_65C;
  s32 field_660;
  s32 field_664;
  s32 field_668;
  s32 field_66C;
  s32 field_670;
  s32 field_674;
  s32 field_678;
  s32 field_67C;
  s32 field_680;
  s32 field_684;
  s32 field_688;
  s32 field_68C;
  s32 field_690;
  s32 field_694;
  s32 field_698;
  s32 field_69C;
  s32 field_6A0;
  s32 field_6A4;
  s32 field_6A8;
  s32 field_6AC;
  s32 field_6B0;
  s32 field_6B4;
  s32 field_6B8;
  s32 field_6BC;
  s32 field_6C0;
  s32 field_6C4;
  s32 field_6C8;
  s32 field_6CC;

  Mtxf bondheadmatrices[4];

  Vp viewports[2];

  /**
   * Offset 0x7f0.
   */
  s16 viewx;

  /**
   * Offset 0x7f2.
   */
  s16 viewy;

  /**
   * Offset 0x7f4.
   */
  s16 viewleft;

  /**
   * Offset 0x7f6.
   */
  s16 viewtop;

  s32 hand_invisible[2]; /* 0x7f8*/
  ITEM_IDS hand_item[2]; /* 0x800 */
  ModelFileHeader *ptr_hand_weapon_buffer[2]; /* 0x808 */

  /**
   * Offset 0x810.
   */
  ModelFileHeader copy_of_body_obj_header[2];

  struct texpool item_related[2]; /* 0x850 */

  /**
   * Offset 0x870.
   */
  struct hand hands[2];
  f32 gunposamplitude; // canonical name
  f32 gunxamplitude; // canonical name

  // Whether the trigger was released this frame.
  s32 trigger_released;

  /**
   * Whether player is currently holding the trigger button.
   * Offset 0xfcc.
   */
  s32 trigger_down;

  // Whether player was holding the trigger button on the previous frame.
  s32 prev_trigger_down;

  s32 z_trigger_timer;

  // Which hand will fire when the Z trigger is pressed.
  s32 current_trigger_hand;
  
  struct rgba_u8 tileColor;

  s32 resetshadecol; // canonical name

  // unused. Name comes from XBLA debug.
  s32 aimtype;

  /**
   * Crosshair or bullet angle related.
   * Offset 0xfe8.
  */
  coord2d crosshair_angle;
  f32 crosshair_x_pos;
  f32 crosshair_y_pos;
  f32 guncrossdamp; // canonical name
  coord2d field_FFC;
  f32 gun_azimuth_angle;
  f32 gun_azimuth_turning;
  f32 gunaimdamp; // canonical name
  coord3d field_1010;
  Mtxf field_101C;
  s32 last_z_trigger_timer;
  s32 copiedgoldeneye; // canonical name
  s32 gunammooff; // canonical name
  s32 field_1068;
  f32 gunsync; // canonical name
  f32 syncchange; // canonical name
  f32 synccount; // canonical name
  s32 syncoffset; // canonical name
  f32 field_107C;
  f32 field_1080;
  f32 sniper_zoom;
  f32 camera_zoom;
  s32 curRoomIndex;

  /**
   * Canonical names from here up through c_recipscaley.
   */

  /**
   * Offset 0x1090.
   */
  f32 c_screenwidth;

  /**
   * Offset 0x1094.
   */
  f32 c_screenheight;

  /**
   * Offset 0x1098.
   */
  f32 c_screenleft;

  /**
   * Offset 0x109c.
   */
  f32 c_screentop;

  /**
   * Offset 0x10a0.
   */
  f32 c_perspnear;

  /**
   * Offset 0x10a4.
   */
  f32 c_perspfovy;

  /**
   * Offset 0x10a8.
   */
  f32 c_perspaspect;

  /**
   * Offset 0x10ac.
   */
  f32 c_halfwidth;

  /**
   * Offset 0x10b0.
   */
  f32 c_halfheight;

  /**
   * Offset 0x10b4.
   */
  f32 c_scalex;

  /**
   * Offset 0x10b8.
   */
  f32 c_scaley;

  /**
   * Offset 0x10bc.
   */
  f32 c_recipscalex;
  f32 c_recipscaley;

  Mtx* field_10C4;
  Mtx* field_10C8;
  Mtxf* field_10CC;
  s32 field_10D0; // ptr

  /**
   * Offset 0x10d4.
   */
  Mtxf* viewtoworldmtxf;
  Mtx* projmatrix;
  Mtxf* projmatrixf;
  s32 field_10E0; // ptr
  s32 field_10E4; // ptr
  Mtxf* field_10E8;
  Mtxf* field_10EC;
  f32 c_scalelod60; // canonical name
  f32 c_scalelod; // canonical name
  f32 c_lodscalez; // canonical name
  u32 c_lodscalezu32; // canonical name
  coord3d c_cameratopnorm; // canonical name
  coord3d c_cameraleftnorm; // canonical name

  /**
   * Offset 0x1118.
   */
  struct bbox2d screensize;

  /**
   * Used during level.
   * 0x2: no crosshair
   * 0x0: cross hair shown on screen.
   *
   * Offset 0x1128.
   */
  s32 gunsightmode;
  s32 field_112C;
  s32 ammoheldarr[30]; // canonical name
  u8 *bloodImgCur;
  u8 *bloodImgNxt;
  u8 *bloodImgBufPtrArray[2];
  s32 bloodImgIdx;

  /**
   * Canonical names from here up through bondmesscnt.
   */

  f32 zoomintime;
  f32 zoomintimemax;
  f32 zoominfovy;
  f32 zoominfovyold;
  f32 zoominfovynew;
  f32 fovy;
  f32 aspect;
  s32 hudmessoff;
  s32 bondmesscnt;

  InvItem *ptr_inventory_first_in_cycle;
  InvItem *p_itemcur;
  s32 equipmaxitems; // canonical name
  s32 equipallguns;  // canonical name
  s32 equipcuritem;  // canonical name
  textoverride *textoverrides;
  gunheld gunheldarr[10]; // canonical name

  // -1 for inactive, 0 or greater for active.
  s32 magnetattracttime; // canonical name

  f32 swaytarget;
  f32 swayoffset0;
  f32 swayoffset2;
  f32 field_1280;
  s32 players_cur_animation;
  f32 field_1288;

  /**
   * This buffers button presses.
   * L_TRIGGER and R_TRIGGER do not add entry by themselves.
   * Entry seems to be added only on other button presses.
   * Offset 0x128c.
   */
  u16 cheatInputBuffer[20]; // canonically "buthist"

  /**
   * Offset 0x12b4.
   */
  /* 0x12B4 */ u8 cheatInputBufferIndex; // canonically "buthistindex"
  /* 0x12B5 */ u8 cheatInputCount; // canonically "buthistlen"
  /* 0x12B6 */ u8 cheatBondInvincible; // canonically "bondinvincible"
  /* 0x12B7 */ u8 field_12B7;
  /* 0x12B8 */ struct damage_display_parent armor_display_values[23];
  /* 0x1598 */ struct damage_display_parent health_display_values[23];

  /**
   * Offset 0x1878
  */
  struct WatchRectangle buffer_for_watch_greenbackdrop_vertices[WATCH_NUMBER_SCREENS];

  /**
   * Watch static, not "static vertices".
   * Offset 0x19b8.
  */
  struct WatchRectangle buffer_for_watch_static_vertices[1];

  /**
   * Offset 0x19f8
  */
  s32 watch_body_armor_bar_gdl; // used in watch

  s32 field_19FC;
  s32 field_1A00;
  s32 field_1A04;
  s32 field_1A08;
  s32 field_1A0C;
  s32 field_1A10;
  s32 field_1A14;
  s32 field_1A18;
  s32 field_1A1C;
  s32 field_1A20;
  s32 field_1A24;
  s32 field_1A28;
  s32 field_1A2C;
  s32 field_1A30;
  s32 field_1A34;
  s32 field_1A38;
  s32 field_1A3C;
  s32 field_1A40;
  s32 field_1A44;
  s32 field_1A48;
  s32 field_1A4C;
  s32 field_1A50;
  s32 field_1A54;
  s32 field_1A58;
  s32 field_1A5C;
  s32 field_1A60;
  s32 field_1A64;
  s32 field_1A68;
  s32 field_1A6C;
  s32 field_1A70;
  s32 field_1A74;
  s32 field_1A78;
  s32 field_1A7C;
  s32 field_1A80;
  s32 field_1A84;
  s32 field_1A88;
  s32 field_1A8C;
  s32 field_1A90;
  s32 field_1A94;
  s32 field_1A98;
  s32 field_1A9C;
