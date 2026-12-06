
typedef enum MP_STAGE_SELECTED
{
    MP_STAGE_RANDOM,
    MP_STAGE_TEMPLE,
    MP_STAGE_COMPLEX,
    MP_STAGE_CAVES,
    MP_STAGE_LIBRARY,
    MP_STAGE_BASEMENT,
    MP_STAGE_STACK,
    MP_STAGE_FACILITY,
    MP_STAGE_BUNKER,
    MP_STAGE_ARCHIVES,
    MP_STAGE_CAVERNS,
    MP_STAGE_EGYPT,
    MP_STAGE_SELECTED_MAX
} MP_STAGE_SELECTED;

typedef enum MPMENU
{
    MENU_GOWOC,
    MENU_LOSSES,
    MENU_KILLS,
    MENU_SCORES,
    MENU_PAUSE,
    MENU_EXIT,
    MENU_EXIT_CONFIRM,
    MENU_FINISHED
} MPMENU;

typedef enum MPSCENARIOS
{
    SCENARIO_NORMAL,
    SCENARIO_YOLT,     // you only live twice
    SCENARIO_TLD,      // The Living Daylights [Flag Tag]
    SCENARIO_MWTGG,    // The Man With the Golden Gun
    SCENARIO_LTK,      // License to Kill
    SCENARIO_2v2,
    SCENARIO_3v1,
    SCENARIO_2v1,
    MPSCENARIOS_MAX
} MPSCENARIOS;

typedef enum MUSIC_TRACKS
{
    M_NONE,
    M_SHORT_SOLO_DEATH,
    M_INTRO,
    M_TRAIN,
    M_DEPOT,
    M_MPTHEME,
    M_CITADEL,
    M_FACILITY,
    M_CONTROL,
    M_DAM,
    M_FRIGATE,
    M_ARCHIVES,
    M_SILO,
    M_MPTHEME2,
    M_STREETS,
    M_BUNKER1,
    M_BUNKER2,
    M_STATUE,
    M_ELEVATOR_CONTROL,
    M_CRADLE,
    M_UNK,
    M_ELEVATOR_WC,
    M_EGYPTIAN,
    M_FOLDERS,
    M_WATCH,
    M_AZTEC,
    M_WATERCAVERNS,
    M_DEATHSOLO,
    M_SURFACE2,
    M_TRAINX,
    M_UNK2,
    M_FACILITYX,
    M_DEPOTX,
    M_CONTROLX,
    M_WATERCAVERNSX,
    M_DAMX,
    M_FRIGATEX,
    M_ARCHIVESX,
    M_SILOX,
    M_EGYPTIANX,
    M_STREETSX,
    M_BUNKER1X,
    M_BUNKER2X,
    M_JUNGLEX,
    M_INTROSWOOSH,
    M_STATUEX,
    M_AZTECX,
    M_EGYPTX,
    M_CRADLEX,
    M_CUBA,
    M_RUNWAY,
    M_RUNWAYPLANE,
    M_MPTHEME3,
    M_WIND,
    M_GUITARGLISS,
    M_JUNGLE,
    M_RUNWAYX,
    M_SURFACE1,
    M_MPDEATH,
    M_SURFACE2X,
    M_SURFACE2END,
    M_STATUEPART,
    M_END_SOMETHING
} MUSIC_TRACKS;

#if 0
//these dont match the listing at all, however they imply a listing was used
    char *MUSIC_TRACK_ToString[] = {
        "01Goldeneye 64 - James Bond Theme",
        "02Goldeneye 64 - Train",
        "03Goldeneye 64 - Depot",
        "04Goldeneye 64 - Citadel",
        "05Goldeneye 64 - _Unsquare Water Dance_",
        "06Goldeneye 64 - Facility",
        "07Goldeneye 64 - Control",
        "08Goldeneye 64 - Dam",
        "09Goldeneye 64 - Frigate",
        "10Goldeneye 64 - Archives",
        "11Goldeneye 64 - Silo",
        "12Goldeneye 64 - Surface 2 X",
        "13Goldeneye 64 - Streets",
        "14Goldeneye 64 - Bunker 1",
        "15Goldeneye 64 - Bunker 2",
        "16Goldeneye 64 - Statue",
        "17Goldeneye 64 - Elevator (control)",
        "18Goldeneye 64 - Cradle",
        "19Goldeneye 64 - Elevator (caverns)",
        "20Goldeneye 64 - Egypt",
        "56Goldeneye 64 - Mission Select",
        "21Goldeneye 64 - 007 Watch Theme",
        "22Goldeneye 64 - Aztec",
        "23Goldeneye 64 - Caverns",
        "24Goldeneye 64 - Mission Death",
        "25Goldeneye 64 - Surface 2",
        "26Goldeneye 64 - Train X",
        "27Goldeneye 64 - Facility X",
        "28Goldeneye 64 - Depot X",
        "29Goldeneye 64 - Control X",
        "30Goldeneye 64 - Caverns X",
        "31Goldeneye 64 - Dam X",
        "32Goldeneye 64 - Frigate X",
        "33Goldeneye 64 - Archives X",
        "34Goldeneye 64 - Silo X",
        "35Goldeneye 64 - Streets X",
        "36Goldeneye 64 - Bunker 1 X",
        "37Goldeneye 64 - Bunker 2 X",
        "38Goldeneye 64 - Jungle X",
        "39Goldeneye 64 - Nintendo and Rareware",
        "40Goldeneye 64 - Statue X",
        "41Goldeneye 64 - Aztec X",
        "42Goldeneye 64 - Egypt X",
        "43Goldeneye 64 - Cradle X",
        "44Goldeneye 64 - Ending Theme",
        "45Goldeneye 64 - Runway",
        "46Goldeneye 64 - Runway Plane",
        "47Goldeneye 64 - The Basement",
        "48Goldeneye 64 - Bungeee!",
        "49Goldeneye 64 - Jungle",
        "50Goldeneye 64 - Runway X",
        "51Goldeneye 64 - Surface 1",
        "52Goldeneye 64 - Multiplayer Death",
        "53Goldeneye 64 - Captured! (surface)",
        "54Goldeneye 64 - Captured! (statue)",
        "55Goldeneye 64 - Frigate (beta)" };
#endif

typedef enum OPTIONS
{
    PLAYER_OPTION_LOOK,
    PLAYER_OPTION_AUTOAIM,
    PLAYER_OPTION_AIM,
    PLAYER_OPTION_SIGHT,
    PLAYER_OPTION_LOOKAHEAD,
    PLAYER_OPTION_AMMODISPLAY,
    PLAYER_OPTION_SCREEN,
    PLAYER_OPTION_RATIO
} OPTIONS;

typedef enum PLAYER_ID
{
    PLAYER_1,
    PLAYER_2,
    PLAYER_3,
    PLAYER_4
} PLAYER_ID;

typedef enum PORTALFLAGS
{
    PORTALFLAG_DISABLED    = 0x01,
    PORTALFLAG_SPECIAL     = 0x02
} PORTALFLAGS;

#define SAVESLOT1 0x0
#define SAVESLOT2 0x1
#define SAVESLOT3 0x2
#define SAVESLOT4 0x3
#define SAVESLOTRAMROM 0x5
#define SAVESLOTMAX 0x6

#define SAVEFLAG_FOLDER 0x7
#define SAVEFLAG_SLOT 0x18
#define SAVEFLAG_BOND 0x60
#define SAVEFLAG_DORESET 0x80

#define SAVEFLAGS_SET(folder, slot, bond, reset) (((folder << 5) & 0xE0) | ((slot * 8) & 0x18) | ((bond << 1) & 0x6) | (reset & 1 ? SAVEFLAG_DORESET : 0))

#define BLANKSAVEDATA {0, 0, SAVEFLAGS_SET(0,0,BOND_BROSNAN,1), 0x00, 0xFF, 0xFF, DEFAULT_OPTIONS, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}

#define MAX_PLAYER_COUNT 4

#define FOLDER_INVALID -1
#define FOLDER1 0x0
#define FOLDER2 0x1
#define FOLDER3 0x2
#define FOLDER4 0x3
#define MAX_FOLDER_COUNT 4
#define RAMROM_FOLDERNUM 0x64

typedef enum RGBA_ENUM
{
    RED,
    GREEN,
    BLUE,
    ALPHA
} RGBA_ENUM;


typedef enum SFX_ID
{
    NOTHING_SFX,
    ROCKET_LAUNCH_SFX,
    GLASS_SHATTERING_SFX,
    KNIFE_HIT_WALL_SFX,
    GRENADE_THROW_SFX,          //Grenade/Mine or in fact Any object thrown.
    GRENADE_THROW_QUIET_SFX,
    GRENADE_THROW_FAINT_SFX,
    TRAIN_SLIDE_DOOR_SLIDE_SFX, //Ding used on elevator
    TRAIN_RAILS_SFX,
    TRAIN_RAILS2_SFX,
    WATCH_INTERFERENCE_SFX,
    GUN_TANK2BIG_1_SFX,         //Used for Tank rounds
    GUN_TANK2BIGBIG_1_SFX,      //used for Grenade Launcher
    GET_HIT_GIRL1_SFX,
    GET_HIT_GIRL2_SFX,
    GET_HIT_GIRL3_SFX,
    BEEP_SFX,
    BEEP_QUIET_SFX,
    OPTION_CLICK2_SFX,
    RICO_12_GBU_A_SFX,
    RICO_12_GBU_B_SFX,
    RICO_12_GBU_C_SFX,
    RICO_12_GBU_D_SFX,
    RICO_6_TAJ_A_SFX,
    RICO_6_TAJ_B_SFX,
    RICO_6_TAJ_C_SFX,
    RICO_6_TAJ_D_SFX,
    RICO_8_AFDM_A_SFX,
    RICO_8_AFDM_B_SFX,
    RICO_8_AFDM_C_SFX,
    RICO_8_AFDM_D_SFX,
    RICO_4_A_SFX,
    RICO_4_B_SFX,
    RICO_4_C_SFX,
    RICO_4_D_SFX,
    RICO_5_A_SFX,
    RICO_5_B_SFX,
    RICO_5_C_SFX,
    RICO_5_D_SFX,
    RICO_6_HBBA_A_SFX,
    RICO_6_HBBA_B_SFX,
    RICO_6_HBBA_C_SFX,
    RICO_6_HBBA_D_SFX,
    OPTION_CHOOSE_SFX,
    UNKNOWN1_SFX,
    DROP_GUN_SFX,
    GUN_SILPPK_A_SFX,
    PUNCH1_SFX,
    PUNCH2_SFX,
    PUNCH3_SFX,
    GUN_RIFLECOCK_SFX,
    TRAIN_CLUTTER3_SFX,
    TRAIN_CLUTTER3B_SFX,
    TRAIN_CLUTTER3C_SFX,
    EVIL_LAUGH_SFX,
    EVIL_LAUGH_QUIET_SFX,
    EVIL_LAUGH_FAINT_SFX,
    EVIL_LAUGH_HUSH_SFX,
    HELI_RUN_SFX,
    HELI_FLY_SFX,
    ENGINE_ROOM_SFX,
    TRAIN_STOP_STILL_SFX,
    TANK_SFX,
    TRAIN_STOP_SFX,
    TRAIN_GO_SFX,
    TRUCK_RUN_SFX,
    TRUCK_START_SFX,
    TRUCK_ENGINE_SFX,
    BOND_GET_HIT1_SFX,
    HIT_BULLET_FLESH_SFX,
    HIT_BULLET_GLASS_SFX,
    HIT_GLASS_SMASH_SFX,
    HIT_BULLET_METAL_A_SFX,
    HIT_BULLET_METAL_B_SFX,
    HIT_BULLET_SNOW_SFX,        //Also used for knife hit
    HIT_BULLET_WOOD_SFX,
    HIT_BULLET_WATER_SFX,
    PAPER_TURN_SFX,
    PAPER_TURN_2_SFX,
    COPY_FILE_SFX,
    RADIO_MESSAGE_SFX,
    ARMOUR_COLLECT_SFX,
    OBJ_REGEN_SFX,
    DOOR_DECODER_SFX,
    GIRL_GET_HIT1_SFX,
    CONSOLE_OFF_SFX,
    CONSOLE_OFF2_SFX,
    CONSOLE_ON2_SFX,
    CONSOLE_ON3_SFX,
    EMPTY_GUN_FIRE_SFX,
    SHELL_CASE_SFX,
    RICO_LASER1_SFX,
    RICO_LASER2_SFX,
    RICO_LASER3_SFX,
    RADIO_SFX,
    KNIFE_THROW1_SFX,
    KNIFE_THROW2_SFX,
    KNIFE_THROW3_SFX,
    COUGH_SFX,
    COUGH2_SFX,
    GUN_TASER_SFX,
    GUN_TASER_LOOP_SFX,
    GAS_HISS_SFX,
    UNKNOWN2_SFX,
    UNKNOWN3_SFX,
    PUNCHING_AIR_SFX,
    GUN_B1_MGUN3_3_SFX,         //Used for Skorpion (Klobb)
    GUN_B2_HEAVY_SFX,           //Used for PPK
    GUN_UNKNOWN_SFX,
    GUN_B4_BOLTACTION_SFX,      //used for AK47
    GUN_B5_WINC44_SFX,
    GUN_RIFLE7BIG_1_SFX,        //used for Rugar
    GUN_B8_ANOTHER_SFX,         //used for TT33
    GUN_B9_CANNON_SFX,          //used for M16
    GUN_GRENADE_LAUNCHER_SFX,
    GUN_UNKNOWN2_SFX,
    GUN_B12_FULLAMRIFLE_SFX,    //used for Auto Shotgun
    GUN_B13_M60AMMGUN_SFX,      //used for Golden Gun
    GUN_M60AMMGUN_3_SFX,
    GUN_UNKNOWN3_SFX,
    HIT_METAL_OBJECT1_SFX,
    GUN_B17_RIFLE_SFX,          //used for Shotgun
    CART_SPENT_SFX,
    BODY_FALL_C1_SFX,
    BODY_FALL_C2_SFX,
    BODY_FALL_C3_SFX,
    BODY_FALL_D1_SFX,
    BODY_FALL_D2_SFX,
    BODY_FALL_D3_SFX,
    BODY_FALL_D4_SFX,
    BODY_FALL_E1_SFX,
    BODY_FALL_E2_SFX,
    BODY_FALL_E3_SFX,
    BODY_ROLLOVER_SFX,
    GET_HIT_MALE0_SFX,
    GET_HIT_MALE1_SFX,
    GET_HIT_MALE2_SFX,
    GET_HIT_MALE3_SFX,
    GET_HIT_MALE4_SFX,
    GET_HIT_MALE5_SFX,
    GET_HIT_MALE6_SFX,
    GET_HIT_MALE7_SFX,
    GET_HIT_MALE8_SFX,
    GET_HIT_MALE9_SFX,
    GET_HIT_MALE10_SFX,
    GET_HIT_MALE11_SFX,
    GET_HIT_MALE12_SFX,
    GET_HIT_MALE13_SFX,
    GET_HIT_MALE14_SFX,
    GET_HIT_MALE15_SFX,
    GET_HIT_MALE16_SFX,
    GET_HIT_MALE17_SFX,
    GET_HIT_MALE18_SFX,
    GET_HIT_MALE19_SFX,
    GET_HIT_MALE20_SFX,
    GET_HIT_MALE21_SFX,
    GET_HIT_MALE22_SFX,
    GET_HIT_MALE23_SFX,
    GET_HIT_MALE24_SFX,
    CAMERA_BEEP1_SFX,           //Used for Watch Beeping
    BING_SFX,
    ALARM1_SFX,
    ALARM2_SFX,
    ALARM3_SFX,
    RICO_EAR_WHISTLE1_SFX,
    RICO_EAR_WHISTLE2_SFX,
    RICO_EAR_WHISTLE3_SFX,
    RICO_EAR_WHISTLE4_SFX,
    RICO_EAR_WHISTLE5_SFX,
    EXPLOSION_2A_SFX,
    EXPLOSION_2B_SFX,
    EXPLOSION_3_SFX,
    EXPLOSION_4A_SFX,
    EXPLOSION_4B_SFX,
    EXPLOSION_5A_SFX,
    EXPLOSION_5B_SFX,
    EXPLOSION_5C_SFX,
    EXPLOSION_6_SFX,
    EXPLOSION_7_SFX,
    EXPLOSION_8_SFX,
    EXPLOSION_9_SFX,
    EXPLOSION_1B_SFX,
    EXPLOSION_1C_SFX,
    CRUSHED_YELL_SFX,
    KEY_SEQUENCE_SFX,
    HIT_BULLET_DIRT2_SFX,
    ALARM_SWITCH_SFX,
    DOOR_WOOD_CLOSE_SFX,
    DOOR_WOOD_OPEN_SFX,
    ATOMIC_BOMB_SFX,
    KEY_ANALYSER2_SFX,
    DOOR_WOOD_SLIDE_SFX,
    TRAIN_SLIDE_DOOR_CATCH_SFX,
    GAS_LEAK_SFX,
    DOOR_SHUTTER_OPEN_SFX,
    DOOR_SHUTTER_CLOSE_SFX,
    DOOR_METAL_OPEN_SFX,
    DOOR_METAL_CLOSE_SFX,
    CONSOLE_ON_SFX,
    DOOR_METAL_CLOSE2_SFX,
    DOOR_METAL_OPEN3_SFX,
    DOOR_METAL_CLOSE3_SFX,
    METAL_SLIDE_OPEN_SFX,
    METAL_SLIDE_CLOSE_SFX,
    METAL_SLIDE_LOOP_SFX,
    UNKNOWN4_SFX,
    UNKNOWN5_SFX,
    UNKNOWN6_SFX,
    HIT_BULLET_STONE1_SFX,
    HIT_BULLET_STONE2_SFX,
    DOOR_SMART_CATCH1_SFX,
    DOOR_SMART_SLIDE1_SFX,
    HIT_BULLET_TILE_SFX,
    TANK_CRUSH_MAN_SFX,
    HEAVY_SLIDE_OPEN_SFX,
    HEAVY_SLIDE_CLOSE_SFX,
    HEAVY_SINGLE_LOOP_SFX,
    HIT_BULLET_WOOD2_SFX,
    DOOR_HYDRAL_CLOSE_SFX,      // Main Hydrolic Door loop
    DOOR_HYDRAL_OPEN_SFX,       // Hudrolic Door Stop sound
    HIT_BULLET_DIRT1_SFX,
    HIT_METAL_OBJECT2_SFX,
    DOOR_LOCK_SFX,              //Also used for button Presses
    TRAIN_CLUTTER2_SFX,
    HIT_BULLET_MUD3_SFX,
    DOOR_SLIDE_STONE_OPEN_SFX,  //Main Stone Door Loop
    DOOR_SLIDE_STONE_CLOSE_SFX, //Stone Door Stop
    DATA_DOWNLOAD_SFX,
    LASER_GUN_SFX,
    KEYCARD_SFX,
    HIT_BULLET_MUD2_SFX,
    HIT_BULLET_MUD1_SFX,
    PICKUP_GUN_SFX,
    PICKUP_KNIFE_SFX,
    PICKUP_AMMO_SFX,
    PICKUP_MINE_SFX,
    WATCH_STATIC_SFX,
    WATCH_ON_SFX,
    WATCH_OFF_SFX,
    HIT_BULLET_METAL_A3_SFX,
    HIT_BULLET_METAL_A4_SFX,
    ATTACH_MINE_SFX,
    PICKUP_LASER_SFX,
    WATCH_DETONATE_MINE_SFX,    //Watch Trigger
    CAMERA_CLICK_SFX,           //Camera Shutter
    KEY_ANALYSER_SFX,
    MAGNETIC_HUM_SFX,
    BOMB_DEFUSE_SFX,
    BI_PLANE_SFX,
    TRAIN_CLUTTER_SFX,
    TRAIN_CLUTTERB_SFX,
    TRAIN_CLUTTERC_SFX,
    TRAIN_CLUTTERD_SFX,
    GUN_B9_CANNON_SHORT_SFX,
    UNKNOWN_QUIET_SFX,
    CAMERA_ZOOM_LOOP_SFX,
    CAMERA_ZOOM_STOP_SFX,
    SNEEZE_SFX,
    RARELOGO_SFX,
    RARELOGO_QUIET_SFX,
    RARELOGO_FAINT_SFX,
    BIG_CLANK_SFX
} SFX_ID;

#ifdef DEBUG
    char *SFX_ID_ToString[] = {
    "0_NOTHING_SFX",
    "1_ROCKET_LAUNCH_SFX",
    "2_GLASS_SHATTERING_SFX",
    "3_KNIFE_HIT_WALL_SFX",
    "4_GRENADE_THROW_SFX",            //Grenade/Mine or in fact Any object thrown.
    "5_GRENADE_THROW_QUIET_SFX",
    "6_GRENADE_THROW_FAINT_SFX",
    "7_TRAIN_SLIDE_DOOR_SLIDE_SFX",   //Ding used on elevator
    "8_TRAIN_RAILS_SFX",
    "9_TRAIN_RAILS2_SFX",
    "10_WATCH_INTERFERENCE_SFX",
    "11_GUN_TANK2BIG_1_SFX",          //Used for Tank rounds
    "12_GUN_TANK2BIGBIG_1_SFX",       //used for Grenade Launcher
    "13_GET_HIT_GIRL1_SFX",
    "14_GET_HIT_GIRL2_SFX",
    "15_GET_HIT_GIRL3_SFX",
    "16_BEEP_SFX",
    "17_BEEP_QUIET_SFX",
    "18_OPTION_CLICK2_SFX",
    "19_RICO_12_GBU_A_SFX",
    "20_RICO_12_GBU_B_SFX",
    "21_RICO_12_GBU_C_SFX",
    "22_RICO_12_GBU_D_SFX",
    "23_RICO_6_TAJ_A_SFX",
    "24_RICO_6_TAJ_B_SFX",
    "25_RICO_6_TAJ_C_SFX",
    "26_RICO_6_TAJ_D_SFX",
    "27_RICO_8_AFDM_A_SFX",
    "28_RICO_8_AFDM_B_SFX",
    "29_RICO_8_AFDM_C_SFX",
    "30_RICO_8_AFDM_D_SFX",
    "31_RICO_4_A_SFX",
    "32_RICO_4_B_SFX",
    "33_RICO_4_C_SFX",
    "34_RICO_4_D_SFX",
    "35_RICO_5_A_SFX",
    "36_RICO_5_B_SFX",
    "37_RICO_5_C_SFX",
    "38_RICO_5_D_SFX",
    "39_RICO_6_HBBA_A_SFX",
    "40_RICO_6_HBBA_B_SFX",
    "41_RICO_6_HBBA_C_SFX",
    "42_RICO_6_HBBA_D_SFX",
    "43_OPTION_CHOOSE_SFX",
    "44_UNKNOWN1_SFX",
    "45_DROP_GUN_SFX",
    "46_GUN_SILPPK_A_SFX",
    "47_PUNCH1_SFX",
    "48_PUNCH2_SFX",
    "49_PUNCH3_SFX",
    "50_GUN_RIFLECOCK_SFX",
    "51_TRAIN_CLUTTER3_SFX",
    "52_TRAIN_CLUTTER3B_SFX",
    "53_TRAIN_CLUTTER3C_SFX",
    "54_EVIL_LAUGH_SFX",
    "55_EVIL_LAUGH_QUIET_SFX",
    "56_EVIL_LAUGH_FAINT_SFX",
    "57_EVIL_LAUGH_HUSH_SFX",
    "58_HELI_RUN_SFX",
    "59_HELI_FLY_SFX",
    "60_ENGINE_ROOM_SFX",
    "61_TRAIN_STOP_STILL_SFX",
    "62_TANK_SFX",
    "63_TRAIN_STOP_SFX",
    "64_TRAIN_GO_SFX",
    "65_TRUCK_RUN_SFX",
    "66_TRUCK_START_SFX",
    "67_TRUCK_ENGINE_SFX",
    "68_BOND_GET_HIT1_SFX",
    "69_HIT_BULLET_FLESH_SFX",
    "70_HIT_BULLET_GLASS_SFX",
    "71_HIT_GLASS_SMASH_SFX",
    "72_HIT_BULLET_METAL_A_SFX",
    "73_HIT_BULLET_METAL_B_SFX",
    "74_HIT_BULLET_SNOW_SFX",         //Also used for knife hit
    "75_HIT_BULLET_WOOD_SFX",
    "76_HIT_BULLET_WATER_SFX",
    "77_PAPER_TURN_SFX",
    "78_PAPER_TURN_2_SFX",
    "79_COPY_FILE_SFX",
    "80_RADIO_MESSAGE_SFX",
    "81_ARMOUR_COLLECT_SFX",
    "82_OBJ_REGEN_SFX",
    "83_DOOR_DECODER_SFX",
    "84_GIRL_GET_HIT1_SFX",
    "85_CONSOLE_OFF_SFX",
    "86_CONSOLE_OFF2_SFX",
    "87_CONSOLE_ON2_SFX",
    "88_CONSOLE_ON3_SFX",
    "89_EMPTY_GUN_FIRE_SFX",
    "90_SHELL_CASE_SFX",
    "91_RICO_LASER1_SFX",
    "92_RICO_LASER2_SFX",
    "93_RICO_LASER3_SFX",
    "94_RADIO_SFX",
    "95_KNIFE_THROW1_SFX",
    "96_KNIFE_THROW2_SFX",
    "97_KNIFE_THROW3_SFX",
    "98_COUGH_SFX",
    "99_COUGH2_SFX",
    "100_GUN_TASER_SFX",
    "101_GUN_TASER_LOOP_SFX",
    "102_GAS_HISS_SFX",
    "103_UNKNOWN2_SFX",
    "104_UNKNOWN3_SFX",
    "105_PUNCHING_AIR_SFX",
    "106_GUN_B1_MGUN3_3_SFX",         //Used for Spyder (Klobb)
    "107_GUN_B2_HEAVY_SFX",           //Used for PPK
    "108_GUN_UNKNOWN_SFX",
    "109_GUN_B4_BOLTACTION_SFX",      //used for AK47
    "110_GUN_B5_WINC44_SFX",
    "111_GUN_RIFLE7BIG_1_SFX",        //used for Rugar
    "112_GUN_B8_ANOTHER_SFX",         //used for TT33
    "113_GUN_B9_CANNON_SFX",          //used for M16
    "114_GUN_GRENADE_LAUNCHER_SFX",
    "115_GUN_UNKNOWN2_SFX",
    "116_GUN_B12_FULLAMRIFLE_SFX",    //used for Auto Shotgun
    "117_GUN_B13_M60AMMGUN_SFX",      //used for Golden Gun
    "118_GUN_M60AMMGUN_3_SFX",
    "119_GUN_UNKNOWN3_SFX",
    "120_HIT_METAL_OBJECT1_SFX",
    "121_GUN_B17_RIFLE_SFX",          //used for Shotgun
    "122_CART_SPENT_SFX",
    "123_BODY_FALL_C1_SFX",
    "124_BODY_FALL_C2_SFX",
    "125_BODY_FALL_C3_SFX",
    "126_BODY_FALL_D1_SFX",
    "127_BODY_FALL_D2_SFX",
    "128_BODY_FALL_D3_SFX",
    "129_BODY_FALL_D4_SFX",
    "130_BODY_FALL_E1_SFX",
    "131_BODY_FALL_E2_SFX",
    "132_BODY_FALL_E3_SFX",
    "133_BODY_ROLLOVER_SFX",
    "134_GET_HIT_MALE0_SFX",
    "135_GET_HIT_MALE1_SFX",
    "136_GET_HIT_MALE2_SFX",
    "137_GET_HIT_MALE3_SFX",
    "138_GET_HIT_MALE4_SFX",
    "139_GET_HIT_MALE5_SFX",
    "140_GET_HIT_MALE6_SFX",
    "141_GET_HIT_MALE7_SFX",
    "142_GET_HIT_MALE8_SFX",
    "143_GET_HIT_MALE9_SFX",
    "144_GET_HIT_MALE10_SFX",
    "145_GET_HIT_MALE11_SFX",
    "146_GET_HIT_MALE12_SFX",
    "147_GET_HIT_MALE13_SFX",
    "148_GET_HIT_MALE14_SFX",
    "149_GET_HIT_MALE15_SFX",
    "150_GET_HIT_MALE16_SFX",
    "151_GET_HIT_MALE17_SFX",
    "152_GET_HIT_MALE18_SFX",
    "153_GET_HIT_MALE19_SFX",
    "154_GET_HIT_MALE20_SFX",
    "155_GET_HIT_MALE21_SFX",
    "156_GET_HIT_MALE22_SFX",
    "157_GET_HIT_MALE23_SFX",
    "158_GET_HIT_MALE24_SFX",
    "159_CAMERA_BEEP1_SFX",           //Used for Watch Beeping
    "160_BING_SFX",
    "161_ALARM1_SFX",
    "162_ALARM2_SFX",
    "163_ALARM3_SFX",
    "164_RICO_EAR_WHISTLE1_SFX",
    "165_RICO_EAR_WHISTLE2_SFX",
    "166_RICO_EAR_WHISTLE3_SFX",
    "167_RICO_EAR_WHISTLE4_SFX",
    "168_RICO_EAR_WHISTLE5_SFX",
    "169_EXPLOSION_2A_SFX",
    "170_EXPLOSION_2B_SFX",
    "171_EXPLOSION_3_SFX",
    "172_EXPLOSION_4A_SFX",
    "173_EXPLOSION_4B_SFX",
    "174_EXPLOSION_5A_SFX",
    "175_EXPLOSION_5B_SFX",
    "176_EXPLOSION_5C_SFX",
    "177_EXPLOSION_6_SFX",
    "178_EXPLOSION_7_SFX",
    "178_EXPLOSION_8_SFX",
    "178_EXPLOSION_9_SFX",
    "181_EXPLOSION_1B_SFX",
    "182_EXPLOSION_1C_SFX",
    "183_CRUSHED_YELL_SFX",
    "184_KEY_SEQUENCE_SFX",
    "185_HIT_BULLET_DIRT2_SFX",
    "186_ALARM_SWITCH_SFX",
    "187_DOOR_WOOD_CLOSE_SFX",
    "188_DOOR_WOOD_OPEN_SFX",
    "189_ATOMIC_BOMB_SFX",
    "190_KEY_ANALYSER2_SFX",
    "191_DOOR_WOOD_SLIDE_SFX",
    "192_TRAIN_SLIDE_DOOR_CATCH_SFX",
    "193_GAS_LEAK_SFX",
    "194_DOOR_SHUTTER_OPEN_SFX",
    "195_DOOR_SHUTTER_CLOSE_SFX",
    "196_DOOR_METAL_OPEN_SFX",
    "197_DOOR_METAL_CLOSE_SFX",
    "198_CONSOLE_ON_SFX",
    "199_DOOR_METAL_CLOSE2_SFX",
    "200_DOOR_METAL_OPEN3_SFX",
    "201_DOOR_METAL_CLOSE3_SFX",
    "202_METAL_SLIDE_OPEN_SFX",
    "203_METAL_SLIDE_CLOSE_SFX",
    "204_METAL_SLIDE_LOOP_SFX",
    "205_UNKNOWN4_SFX",
    "206_UNKNOWN5_SFX",
    "207_UNKNOWN6_SFX",
    "208_HIT_BULLET_STONE1_SFX",
    "209_HIT_BULLET_STONE2_SFX",
    "210_DOOR_SMART_CATCH1_SFX",
    "211_DOOR_SMART_SLIDE1_SFX",
    "212_HIT_BULLET_TILE_SFX",
    "213_TANK_CRUSH_MAN_SFX",
    "214_HEAVY_SLIDE_OPEN_SFX",
    "215_HEAVY_SLIDE_CLOSE_SFX",
    "216_HEAVY_SINGLE_LOOP_SFX",
    "217_HIT_BULLET_WOOD2_SFX",
    "218_DOOR_HYDRAL_CLOSE_SFX",      // Main Hydrolic Door loop
    "219_DOOR_HYDRAL_OPEN_SFX",       // Hudrolic Door Stop sound
    "220_HIT_BULLET_DIRT1_SFX",
    "221_HIT_METAL_OBJECT2_SFX",
    "222_DOOR_LOCK_SFX",              //Also used for button Presses
    "223_TRAIN_CLUTTER2_SFX",
    "224_HIT_BULLET_MUD3_SFX",
    "225_DOOR_SLIDE_STONE_OPEN_SFX",  //Main Stone Door Loop
    "226_DOOR_SLIDE_STONE_CLOSE_SFX", //Stone Door Stop
    "227_DATA_DOWNLOAD_SFX",
    "228_LASER_GUN_SFX",
    "229_KEYCARD_SFX",
    "230_HIT_BULLET_MUD2_SFX",
    "231_HIT_BULLET_MUD1_SFX",
    "232_PICKUP_GUN_SFX",
    "233_PICKUP_KNIFE_SFX",
    "234_PICKUP_AMMO_SFX",
    "235_PICKUP_MINE_SFX",
    "236_WATCH_STATIC_SFX",
    "237_WATCH_ON_SFX",
    "238_WATCH_OFF_SFX",
    "239_HIT_BULLET_METAL_A3_SFX",
    "240_HIT_BULLET_METAL_A4_SFX",
    "241_ATTACH_MINE_SFX",
    "242_PICKUP_LASER_SFX",
    "243_WATCH_DETONATE_MINE_SFX",    //Watch Trigger
    "244_CAMERA_CLICK_SFX",           //Camera Shutter
    "245_KEY_ANALYSER_SFX",
    "246_MAGNETIC_HUM_SFX",
    "247_BOMB_DEFUSE_SFX",
    "248_BI_PLANE_SFX",
    "249_TRAIN_CLUTTER_SFX",
    "250_TRAIN_CLUTTERB_SFX",
    "251_TRAIN_CLUTTERC_SFX",
    "252_TRAIN_CLUTTERD_SFX",
    "253_GUN_B9_CANNON_SHORT_SFX",
    "254_UNKNOWN_QUIET_SFX",
    "255_CAMERA_ZOOM_LOOP_SFX",
    "256_CAMERA_ZOOM_STOP_SFX",
    "257_SNEEZE_SFX",
    "258_RARELOGO_SFX",
    "259_RARELOGO_QUIET_SFX",
    "260_RARELOGO_FAINT_SFX",
    "261_BIG_CLANK_SFX"
};
#endif

typedef enum SHOT_REGISTER
{
    SHOT_REGISTER_TOTAL,
    SHOT_REGISTER_HEAD,
    SHOT_REGISTER_BODY,
    SHOT_REGISTER_LIMB,
    SHOT_REGISTER_GUN,
    SHOT_REGISTER_HAT,
    SHOT_REGISTER_OBJECT
} SHOT_REGISTER;

typedef enum SPEED
{
    SPEED_WALK,
    SPEED_RUN,
    SPEED_SPRINT
} SPEED;

typedef enum STAGESTATUS
{
    STAGESTATUS_LOCKED,
    STAGESTATUS_UNLOCKED,
    STAGESTATUS_NOTCOMPLETED,
    STAGESTATUS_COMPLETED
} STAGESTATUS;

typedef enum TEXTBANK_LEVEL_INDEX
{
    LNULL,       /* Null (unused) */
    LAME,        /* Library (multi) */
    LARCH,       /* Archives */
    LARK,        /* Facility */
    LASH,        /* Stack (multi) */
    LAZT,        /* Aztec */
    LCAT,        /* Citadel (multi) */
    LCAVE,       /* Caverns */
    LAREC,       /* Control */
    LCRAD,       /* Cradle */
    LCRYP,       /* Egypt */
    LDAM,        /* Dam */
    LDEPO,       /* Depot */
    LDEST,       /* Frigate */
    LDISH,       /* Temple (multi) */
    LEAR,        /* Ear (unused) */
    LELD,        /* Eld (unused) */
    LIMP,        /* Basement (multi) */
    LJUN,        /* Jungle */
    LLEE,        /* Lee (unused) */
    LLEN,        /* Cuba */
    LLIP,        /* Lip (unused) */
    LLUE,        /* Lue (unused) */
    LOAT,        /* Cave (multi) */
    LPAM,        /* Pam (unused) */
    LPETE,       /* Streets */
    LREF,        /* Complex (multi) */
    LRIT,        /* Rit (unused) */
    LRUN,        /* Runway */
    LSEVB,       /* Bunker 2 */
    LSEV,        /* Bunker 1 */
    LSEVX,       /* Surface 1 */
    LSEVXB,      /* Surface 2 */
    LSHO,        /* Sho (unused) */
    LSILO,       /* Silo */
    LSTAT,       /* Statue */
    LTRA,        /* Train */
    LWAX,        /* Wax (unused) */
    LGUN,        /* Guns */
    LTITLE,      /* Stage and menu titles */
    LMPMENU,     /* Multi menus */
    LPROPOBJ,    /* In-game pickups */
    LMPWEAPONS,  /* Multi weapon select */
    LOPTIONS,    /* Solo in-game menus */
    LMISC        /* Cheat options */
} TEXTBANK_LEVEL_INDEX;
#ifdef AIPARSE
char *TEXTBANK_LEVEL_INDEX_ToString[] =
    {
        "LNULL",      /* Null (unused) */
        "LAME",       /* Library (multi) */
        "LARCH",      /* Archives */
        "LARK",       /* Facility */
        "LASH",       /* Stack (multi) */
        "LAZT",       /* Aztec */
        "LCAT",       /* Citadel (multi) */
        "LCAVE",      /* Caverns */
        "LAREC",      /* Control */
        "LCRAD",      /* Cradle */
        "LCRYP",      /* Egypt */
        "LDAM",       /* Dam */
        "LDEPO",      /* Depot */
        "LDEST",      /* Frigate */
        "LDISH",      /* Temple (multi) */
        "LEAR",       /* Ear (unused) */
        "LELD",       /* Eld (unused) */
        "LIMP",       /* Basement (multi) */
        "LJUN",       /* Jungle */
        "LLEE",       /* Lee (unused) */
        "LLEN",       /* Cuba */
        "LLIP",       /* Lip (unused) */
        "LLUE",       /* Lue (unused) */
        "LOAT",       /* Cave (multi) */
        "LPAM",       /* Pam (unused) */
        "LPETE",      /* Streets */
        "LREF",       /* Complex (multi) */
        "LRIT",       /* Rit (unused) */
        "LRUN",       /* Runway */
        "LSEVB",      /* Bunker 2 */
        "LSEV",       /* Bunker 1 */
        "LSEVX",      /* Surface 1 */
        "LSEVXB",     /* Surface 2 */
        "LSHO",       /* Sho (unused) */
        "LSILO",      /* Silo */
        "LSTAT",      /* Statue */
        "LTRA",       /* Train */
        "LWAX",       /* Wax (unused) */
        "LGUN",       /* Guns */
        "LTITLE",     /* Stage and menu titles */
        "LMPMENU",    /* Multi menus */
        "LPROPOBJ",   /* In-game pickups */
        "LMPWEAPONS", /* Multi weapon select */
        "LOPTIONS",   /* Solo in-game menus */
        "LMISC"       /* Cheat options */
};

#endif


#define GUNSIGHTREASON_1         0x01
#define GUNSIGHTREASON_NOTAIMING 0x02
#define GUNSIGHTREASON_NOCONTROL 0x04
#define GUNSIGHTREASON_DAMAGE    0x10

#define GUNAMMOREASON_OPTION     0x01
#define GUNAMMOREASON_NOCONTROL  0x02
#define GUNAMMOREASON_DAMAGE     0x08

typedef enum WATCH_ANIMATION_STATE_IDS {
    WATCH_ANIMATION_0x0,      /* Watch closed, normal play. */
    WATCH_ANIMATION_0x1,      /* Pause initiated, lower any weapon in left hand. */
    WATCH_ANIMATION_0x2,      /* Tilt player camera to watch angle. */
    WATCH_ANIMATION_0x3,      /* Raise left arm. */
    WATCH_ANIMATION_0x4,      /* Zoom into watch face. */
    WATCH_ANIMATION_0x5,      /* Watch open, game paused. */
    WATCH_ANIMATION_0x6,      /* Zoom out from watch face. */
    WATCH_ANIMATION_0x7,      /* Lower left arm. */
    WATCH_ANIMATION_0x8,      /* Tilt player camera to where it was before pause initiated, finish pause. */
    WATCH_ANIMATION_0x9,
    WATCH_ANIMATION_0xa,
    WATCH_ANIMATION_0xb,
    WATCH_ANIMATION_0xc,
    WATCH_ANIMATION_0xd
} WATCH_ANIMATION_STATE;

typedef enum WATCH_BRIEFING_PAGE
{
    BRIEFING_INVALID = -1,
    BRIEFING_TITLE,
    BRIEFING_OVERVIEW,
    BRIEFING_M,
    BRIEFING_Q,
    BRIEFING_MONEYPENNY
} WATCH_BRIEFING_PAGE;

typedef enum AWARD {

    AWARD_MOSTSUICIDAL     = 0x00001,
    AWARD_WHONEEDSAMMO     = 0x00002,
    AWARD_WHERESTHEARMOUR  = 0x00004,
    AWARD_ACNEGATIVE10     = 0x00008,
    AWARD_MARKSMANSHIP     = 0x00010,
    AWARD_MOSTPROFESSIONAL = 0x00020,
    AWARD_MOSTDEADLY       = 0x00040,
    AWARD_MOSTHARMLESS     = 0x00080,
    AWARD_MOSTCOWARDLY     = 0x00100,
    AWARD_MOSTFRANTIC      = 0x00200,
    AWARD_MOSTHONORABLE    = 0x00400,
    AWARD_MOSTDISHONORABLE = 0x00800,
    AWARD_SHORTESTINNINGS  = 0x01000,
    AWARD_LONGESTINNINGS   = 0x02000,
    AWARD_DOUBLEKILL       = 0x04000,
    AWARD_TRIPLEKILL       = 0x08000,
    AWARD_QUADKILL         = 0x10000
} AWARD;

typedef enum WAYMODE
{
    WAYMODE_0,
    WAYMODE_1,
    WAYMODE_2,
    WAYMODE_3,
    WAYMODE_4,
    WAYMODE_5,
    WAYMODE_MAGIC
} WAYMODE;

typedef enum SPSEGMENT
{
    SPSEGMENT_PHYSICAL   = 0,
    SPSEGMENT_UNKNOWN    = 1,
    SPSEGMENT_GETITLE    = 2,
    SPSEGMENT_MODEL_MTX  = 3,
    SPSEGMENT_MODEL_VTX  = 4,
    SPSEGMENT_MODEL_COL1 = 5,
    SPSEGMENT_MODEL_COL2 = 6,
    SPSEGMENT_BG_COL     = 13,
    SPSEGMENT_BG_VTX     = 14,
    SPSEGMENT_BG_DL      = 15
} SPSEGMENT;

typedef enum TVCMD
{
    TVCMD_STOPSCROLL,
    TVCMD_SCROLLRELX,
    TVCMD_SCROLLRELY,
    TVCMD_SCROLLABSX,
    TVCMD_SCROLLABSY,
    TVCMD_SCALEABSX,
    TVCMD_SCALEABSY,
    TVCMD_SETTEXTURE,
    TVCMD_PAUSE,
    TVCMD_SETCMDLIST,
    TVCMD_RANDSETCMDLIST,
    TVCMD_RESTART,
    TVCMD_YIELD,
    TVCMD_SETCOLOUR,
    TVCMD_ROTATEABS,
    TVCMD_ROTATEREL
} TVCMD;
