    /*Action Type to be performed by chr (canonical names)*/
    typedef enum ACT_TYPE
    {
        ACT_INIT,
        ACT_STAND,
        ACT_KNEEL,
        ACT_ANIM,
        ACT_DIE,
        ACT_DEAD,
        ACT_ARGH,
        ACT_PREARGH,
        ACT_ATTACK,
        ACT_ATTACKWALK,
        ACT_ATTACKROLL, // 10
        ACT_SIDESTEP,
        ACT_JUMPOUT,
        ACT_RUNPOS,
        ACT_PATROL,
        ACT_GOPOS,
        ACT_SURRENDER,
        ACT_LOOKATTARGET,
        ACT_SURPRISED,
        ACT_STARTALARM,
        ACT_THROWGRENADE, // 20
        ACT_TURNDIR,
        ACT_TEST,
        ACT_BONDINTRO,
        ACT_BONDDIE,
        ACT_BONDMULTI,
        /*	PD ONLY
        ACT_BOT_ATTACKSTAND
        ACT_BOT_ATTACKKNEEL
        ACT_BOT_ATTACKSTRAFE
        ACT_DRUGGEDDROP
        ACT_DRUGGEDKO
        ACT_DRUGGEDCOMINGUP
        ACT_ATTACKAMOUNT
        ACT_ROBOTATTACK
        ACT_SKJUMP*
        */
        ACT_NULL,
        ACT_TYPE_MAX
    } ACT_TYPE;

        #ifdef DEBUG
    char *ACT_TYPE_ToString[] = {
        "ACT_INIT",
        "ACT_STAND",
        "ACT_KNEEL",
        "ACT_ANIM",
        "ACT_DIE",
        "ACT_DEAD",
        "ACT_ARGH",
        "ACT_PREARGH",
        "ACT_ATTACK",
        "ACT_ATTACKWALK",
        "ACT_ATTACKROLL", // 10
        "ACT_SIDESTEP",
        "ACT_JUMPOUT",
        "ACT_RUNPOS",
        "ACT_PATROL",
        "ACT_GOPOS",
        "ACT_SURRENDER",
        "ACT_LOOKATTARGET",
        "ACT_SURPRISED",
        "ACT_STARTALARM",
        "ACT_THROWGRENADE", // 20
        "ACT_TURNDIR",
        "ACT_TEST",
        "ACT_BONDINTRO",
        "ACT_BONDDIE",
        "ACT_BONDMULTI",
        "ACT_NULL"};
    #endif


    typedef enum AMMOTYPE
    {
        AMMO_NONE,
        AMMO_9MM,
        AMMO_9MM_2,
        AMMO_RIFLE,
        AMMO_SHOTGUN,
        AMMO_GRENADE,
        AMMO_ROCKETS,
        AMMO_REMOTEMINE,
        AMMO_PROXMINE,
        AMMO_TIMEDMINE,
        AMMO_KNIFE,
        AMMO_GRENADEROUND,
        AMMO_MAGNUM,
        AMMO_GGUN,
        AMMOTYPE_GLOBAL_MAX = AMMO_GGUN,
        // Ammo available in both SP and MP must be listed above this line.
        AMMO_DARTS,
        AMMO_EXPLOSIVEPEN,
        AMMO_BOMBCASE,
        AMMO_FLARE,
        AMMO_PITON,
        AMMO_DYNAMITE,
        AMMO_BUG,
        AMMO_MICRO_CAMERA,
        AMMO_GEKEY,
        AMMO_PLASTIQUE,
        AMMO_WATCH_LASER,
        AMMO_WATCH_MAGNET,
        AMMO_UNK,
        AMMO_CAMERA,
        AMMO_TANK,
        AMMO_TOKEN,
        AMMOTYPE_MAX
    } AMMOTYPE;
#ifdef AIPARSE
    char *AMMOTYPE_ToString[] = {
        "AMMO_NONE",
        "AMMO_9MM",
        "AMMO_9MM_2",
        "AMMO_RIFLE",
        "AMMO_SHOTGUN",
        "AMMO_GRENADE",
        "AMMO_ROCKETS",
        "AMMO_REMOTEMINE",
        "AMMO_PROXMINE",
        "AMMO_TIMEDMINE",
        "AMMO_KNIFE",
        "AMMO_GRENADEROUND",
        "AMMO_MAGNUM",
        "AMMO_GGUN",
        "AMMO_DARTS",
        "AMMO_EXPLOSIVEPEN",
        "AMMO_BOMBCASE",
        "AMMO_FLARE",
        "AMMO_PITON",
        "AMMO_DYNAMITE",
        "AMMO_BUG",
        "AMMO_MICRO_CAMERA",
        "AMMO_GEKEY",
        "AMMO_PLASTIQUE",
        "AMMO_WATCH_LASER",
        "AMMO_WATCH_MAGNET",
        "AMMO_UNK",
        "AMMO_CAMERA",
        "AMMO_TANK",
        "AMMO_TOKEN"};

#endif
    typedef enum HATTYPE
    {
        HATTYPE_OTHER = -1,
        HATTYPE_BERRET,
        HATTYPE_BIRD, //pilotka/Side cap
        HATTYPE_PEAKED,
        HATTYPE_HELMATE,
        HATTYPE_FURRY,
        HATTYPE_MOON
    } HATTYPE;
    
    typedef enum INV_ITEM_TYPE
    {
        INV_ITEM_NONE,
        INV_ITEM_WEAPON,
        INV_ITEM_PROP,
        INV_ITEM_DUAL,
        INV_ITEM_PICKUP
    } INV_ITEM_TYPE;

    /**
     * Tick operations
     * The per-prop tick functions like chrTick, objTick, playerTick, explosionTick, explosionSmokeTick
     * and the collect/interact chain returns a tickop telling the game what to do with the prop it just processed.
     * 
     * TICKOP_DISABLE and TICKOP_RETICK are handled but never actually used.
     */
     typedef enum TICKOP
     {
         TICKOP_NONE,         // Default, do nothing.
         TICKOP_FREE,         // Deregister, delist, disable and free the prop except for weapons flagged PROPSTATE_RESPAWN which begin their respawn timer instead.
         TICKOP_DISABLE,      // Deregister, delist and disable the prop, but keep the record.
         TICKOP_RETICK,       // Delist the prop and reactivate it so it is ticked again this frame.
         TICKOP_GIVETOPLAYER, // Detach the prop and reparent it to the player prop e.g. collected pickups.
         TICKOP_CHANGEDLIST   // The tick restructured the prop list (such as being embedded), so prop->prev is stale. The loop resumes from the prev captured before the tick.
     } TICKOP;

    typedef enum ITEM_IDS
    {
        ITEM_NOTHING = -1,

        ITEM_UNARMED,
        ITEM_FIST,
        ITEM_KNIFE,
        ITEM_THROWKNIFE,
        ITEM_WPPK,
        ITEM_WPPKSIL,
        ITEM_TT33,
        ITEM_SKORPION,
        ITEM_AK47,
        ITEM_UZI,
        ITEM_MP5K,
        ITEM_MP5KSIL,
        ITEM_SPECTRE,
        ITEM_M16,
        ITEM_FNP90,
        ITEM_SHOTGUN,
        ITEM_AUTOSHOT,
        ITEM_SNIPERRIFLE,
        ITEM_RUGER,
        ITEM_GOLDENGUN,
        ITEM_SILVERWPPK,
        ITEM_GOLDWPPK,
        ITEM_LASER,
        ITEM_WATCHLASER,
        ITEM_GRENADELAUNCH,
        ITEM_ROCKETLAUNCH,
        ITEM_GRENADE,
        ITEM_TIMEDMINE,
        ITEM_PROXIMITYMINE,
        ITEM_REMOTEMINE,
        ITEM_TRIGGER,
        ITEM_TASER,
        ITEM_TANKSHELLS,
        ITEM_BOMBCASE,
        ITEM_PLASTIQUE,
        ITEM_FLAREPISTOL,
        ITEM_PITONGUN,
        ITEM_BUNGEE,
        ITEM_DOORDECODER,
        ITEM_BOMBDEFUSER,
        ITEM_CAMERA,
        ITEM_LOCKEXPLODER,
        ITEM_DOOREXPLODER,
        ITEM_BRIEFCASE,
        ITEM_WEAPONCASE,
        ITEM_SAFECRACKERCASE,
        ITEM_KEYANALYSERCASE,
        ITEM_BUG,
        ITEM_MICROCAMERA,
        ITEM_BUGDETECTOR,
        ITEM_EXPLOSIVEFLOPPY,
        ITEM_POLARIZEDGLASSES,
        ITEM_DARKGLASSES,
        ITEM_CREDITCARD,
        ITEM_GASKEYRING,
        ITEM_DATATHIEF,
        ITEM_WATCHIDENTIFIER,
        ITEM_WATCHCOMMUNICATOR,
        ITEM_WATCHGEIGERCOUNTER,
        ITEM_WATCHMAGNETREPEL,
        ITEM_WATCHMAGNETATTRACT,
        ITEM_GOLDENEYEKEY,
        ITEM_BLACKBOX,
        ITEM_CIRCUITBOARD,
        ITEM_CLIPBOARD,
        ITEM_STAFFLIST,
        ITEM_DOSSIERRED,
        ITEM_PLANS,
        ITEM_SPYFILE,
        ITEM_BLUEPRINTS,
        ITEM_MAP,
        ITEM_AUDIOTAPE,
        ITEM_VIDEOTAPE,
        ITEM_DATTAPE,
        ITEM_SPOOLTAPE,
        ITEM_MICROFILM,
        ITEM_MICROCODE,
        ITEM_LECTRE,
        ITEM_MONEY,
        ITEM_GOLDBAR,
        ITEM_HEROIN,
        ITEM_KEYCARD,
        ITEM_KEYYALE,
        ITEM_KEYBOLT,
        ITEM_SUIT_LF_HAND,
        ITEM_JOYPAD,
        ITEM_ROCKETROUND,
        ITEM_GRENADEROUND ,
        ITEM_TOKEN,
        ITEM_IDS_MAX
    } ITEM_IDS;
#ifdef AIPARSE
    char *ITEM_IDS_ToString[] = {
        "ITEM_UNARMED",
        "ITEM_FIST",
        "ITEM_KNIFE",
        "ITEM_THROWKNIFE",
        "ITEM_WPPK",
        "ITEM_WPPKSIL",
        "ITEM_TT33",
        "ITEM_SKORPION",
        "ITEM_AK47",
        "ITEM_UZI",
        "ITEM_MP5K",
        "ITEM_MP5KSIL",
        "ITEM_SPECTRE",
        "ITEM_M16",
        "ITEM_FNP90",
        "ITEM_SHOTGUN",
        "ITEM_AUTOSHOT",
        "ITEM_SNIPERRIFLE",
        "ITEM_RUGER",
        "ITEM_GOLDENGUN",
        "ITEM_SILVERWPPK",
        "ITEM_GOLDWPPK",
        "ITEM_LASER",
        "ITEM_WATCHLASER",
        "ITEM_GRENADELAUNCH",
        "ITEM_ROCKETLAUNCH",
        "ITEM_GRENADE",
        "ITEM_TIMEDMINE",
        "ITEM_PROXIMITYMINE",
        "ITEM_REMOTEMINE",
        "ITEM_TRIGGER",
        "ITEM_TASER",
        "ITEM_TANKSHELLS",
        "ITEM_BOMBCASE",
        "ITEM_PLASTIQUE",
        "ITEM_FLAREPISTOL",
        "ITEM_PITONGUN",
        "ITEM_BUNGEE",
        "ITEM_DOORDECODER",
        "ITEM_BOMBDEFUSER",
        "ITEM_CAMERA",
        "ITEM_LOCKEXPLODER",
        "ITEM_DOOREXPLODER",
        "ITEM_BRIEFCASE",
        "ITEM_WEAPONCASE",
        "ITEM_SAFECRACKERCASE",
        "ITEM_KEYANALYSERCASE",
        "ITEM_BUG",
        "ITEM_MICROCAMERA",
        "ITEM_BUGDETECTOR",
        "ITEM_EXPLOSIVEFLOPPY",
        "ITEM_POLARIZEDGLASSES",
        "ITEM_DARKGLASSES",
        "ITEM_CREDITCARD",
        "ITEM_GASKEYRING",
        "ITEM_DATATHIEF",
        "ITEM_WATCHIDENTIFIER",
        "ITEM_WATCHCOMMUNICATOR",
        "ITEM_WATCHGEIGERCOUNTER",
        "ITEM_WATCHMAGNETREPEL",
        "ITEM_WATCHMAGNETATTRACT",
        "ITEM_GOLDENEYEKEY",
        "ITEM_BLACKBOX",
        "ITEM_CIRCUITBOARD",
        "ITEM_CLIPBOARD",
        "ITEM_STAFFLIST",
        "ITEM_DOSSIERRED",
        "ITEM_PLANS",
        "ITEM_SPYFILE",
        "ITEM_BLUEPRINTS",
        "ITEM_MAP",
        "ITEM_AUDIOTAPE",
        "ITEM_VIDEOTAPE",
        "ITEM_DATTAPE",
        "ITEM_SPOOLTAPE",
        "ITEM_MICROFILM",
        "ITEM_MICROCODE",
        "ITEM_LECTRE",
        "ITEM_MONEY",
        "ITEM_GOLDBAR",
        "ITEM_HEROIN",
        "ITEM_KEYCARD",
        "ITEM_KEYYALE",
        "ITEM_KEYBOLT",
        "ITEM_SUIT_LF_HAND",
        "ITEM_JOYPAD",
        "ITEM_NULL86",
        "ITEM_NULL87",
        "ITEM_TOKEN",
        "ITEM_IDS_MAX"};

#endif

    typedef enum PROPDEF_TYPE
    {
        PROPDEF_NOTHING,
        PROPDEF_DOOR,
        PROPDEF_DOOR_SCALE,
        PROPDEF_PROP,
        PROPDEF_KEY,
        PROPDEF_ALARM,
        PROPDEF_CCTV,
        PROPDEF_MAGAZINE,
        PROPDEF_COLLECTABLE,
        PROPDEF_GUARD,
        PROPDEF_MONITOR,
        PROPDEF_MULTI_MONITOR,
        PROPDEF_RACK,
        PROPDEF_AUTOGUN,
        PROPDEF_LINK,
        PROPDEF_DEBRIS,
        PROPDEF_UNK16,
        PROPDEF_HAT,
        PROPDEF_GUARD_ATTRIBUTE,
        PROPDEF_SWITCH,
        PROPDEF_AMMO,
        PROPDEF_ARMOUR,
        PROPDEF_TAG,
        PROPDEF_OBJECTIVE_START,
        PROPDEF_OBJECTIVE_END,
        PROPDEF_OBJECTIVE_DESTROY_OBJECT,
        PROPDEF_OBJECTIVE_COMPLETE_CONDITION,
        PROPDEF_OBJECTIVE_FAIL_CONDITION,
        PROPDEF_OBJECTIVE_COLLECT_OBJECT,
        PROPDEF_OBJECTIVE_DEPOSIT_OBJECT,
        PROPDEF_OBJECTIVE_PHOTOGRAPH,
        PROPDEF_OBJECTIVE_NULL,
        PROPDEF_OBJECTIVE_ENTER_ROOM,
        PROPDEF_OBJECTIVE_DEPOSIT_OBJECT_IN_ROOM,
        PROPDEF_OBJECTIVE_COPY_ITEM,
        PROPDEF_WATCH_MENU_OBJECTIVE_TEXT,
        PROPDEF_GAS_RELEASING,
        PROPDEF_RENAME,
        PROPDEF_LOCK_DOOR,
        PROPDEF_VEHICHLE,
        PROPDEF_AIRCRAFT,
        PROPDEF_UNK41,
        PROPDEF_GLASS,
        PROPDEF_SAFE,
        PROPDEF_SAFE_ITEM,
        PROPDEF_TANK,
        PROPDEF_CAMERAPOS, //canonical name
        PROPDEF_TINTED_GLASS,
        PROPDEF_END,
        PROPDEF_MAX
    } PROPDEF_TYPE;
#ifdef AIPARSE
    char *PROPDEF_TYPE_ToString[] = {
        "PROPDEF_NOTHING",
        "PROPDEF_DOOR",
        "PROPDEF_DOOR_SCALE",
        "PROPDEF_PROP",
        "PROPDEF_KEY",
        "PROPDEF_ALARM",
        "PROPDEF_CCTV",
        "PROPDEF_MAGAZINE",
        "PROPDEF_COLLECTABLE",
        "PROPDEF_GUARD",
        "PROPDEF_MONITOR",
        "PROPDEF_MULTI_MONITOR",
        "PROPDEF_RACK",
        "PROPDEF_AUTOGUN",
        "PROPDEF_LINK",
        "PROPDEF_DEBRIS",
        "PROPDEF_UNK16",
        "PROPDEF_HAT",
        "PROPDEF_GUARD_ATTRIBUTE",
        "PROPDEF_SWITCH",
        "PROPDEF_AMMO",
        "PROPDEF_ARMOUR",
        "PROPDEF_TAG",
        "PROPDEF_OBJECTIVE_START",
        "PROPDEF_OBJECTIVE_END",
        "PROPDEF_OBJECTIVE_DESTROY_OBJECT",
        "PROPDEF_OBJECTIVE_COMPLETE_CONDITION",
        "PROPDEF_OBJECTIVE_FAIL_CONDITION",
        "PROPDEF_OBJECTIVE_COLLECT_OBJECT",
        "PROPDEF_OBJECTIVE_DEPOSIT_OBJECT",
        "PROPDEF_OBJECTIVE_PHOTOGRAPH",
        "PROPDEF_OBJECTIVE_NULL",
        "PROPDEF_OBJECTIVE_ENTER_ROOM",
        "PROPDEF_OBJECTIVE_DEPOSIT_OBJECT_IN_ROOM",
        "PROPDEF_OBJECTIVE_COPY_ITEM",
        "PROPDEF_WATCH_MENU_OBJECTIVE_TEXT",
        "PROPDEF_GAS_RELEASING",
        "PROPDEF_RENAME",
        "PROPDEF_LOCK_DOOR",
        "PROPDEF_VEHICHLE",
        "PROPDEF_AIRCRAFT",
        "PROPDEF_UNK41",
        "PROPDEF_GLASS",
        "PROPDEF_SAFE",
        "PROPDEF_SAFE_ITEM",
        "PROPDEF_TANK",
        "PROPDEF_CAMERAPOS", // canonical name
        "PROPDEF_TINTED_GLASS",
        "PROPDEF_END",
    };

#endif

#pragma endregion

#pragma region Setup

    /**
     * enums were listed in a particular order, it appears the first few are associated with the start/intro
     * of a level:
     *     if (g_CurrentPlayer->redbloodfinished && g_CurrentPlayer->deathanimfinished && (camera_mode >= CAMERAMODE_SWIRL))
    */
   typedef enum CAMERAMODE
    {
        CAMERAMODE_NONE,
        CAMERAMODE_INTRO,
        CAMERAMODE_FADESWIRL,
        CAMERAMODE_SWIRL,
        CAMERAMODE_FP,
        CAMERAMODE_DEATH_CAM_SP,
        CAMERAMODE_DEATH_CAM_MP,
        CAMERAMODE_POSEND,
        CAMERAMODE_FP_NOINPUT,
        CAMERAMODE_MP,
        CAMERAMODE_FADE_TO_TITLE,
        CAMERAMODE_COUNT
    } CAMERAMODE;
#ifdef AIPARSE
    char *CAMERAMODE_ToString[] = {
        "CAMERAMODE_NONE",
        "CAMERAMODE_INTRO",
        "CAMERAMODE_FADESWIRL",
        "CAMERAMODE_SWIRL",
        "CAMERAMODE_FP",
        "CAMERAMODE_DEATH_CAM_SP",
        "CAMERAMODE_DEATH_CAM_MP",
        "CAMERAMODE_POSEND",
        "CAMERAMODE_FP_NOINPUT",
        "CAMERAMODE_MP",
        "CAMERAMODE_FADE_TO_TITLE",
    };

#endif

    typedef enum INTRO_TYPE
    {
        INTROTYPE_SPAWN,
        INTROTYPE_ITEM,
        INTROTYPE_AMMO,
        INTROTYPE_SWIRL,
        INTROTYPE_ANIM,
        INTROTYPE_CUFF,
        INTROTYPE_CAMERA,
        INTROTYPE_WATCH,
        INTROTYPE_CREDITS,
        INTROTYPE_END,
        INTROTYPE_MAX
    } INTRO_TYPE;
#ifdef AIPARSE
    char *INTRO_TYPE_ToString[] = {
        "INTROTYPE_SPAWN",
        "INTROTYPE_ITEM",
        "INTROTYPE_AMMO",
        "INTROTYPE_SWIRL",
        "INTROTYPE_ANIM",
        "INTROTYPE_CUFF",
        "INTROTYPE_CAMERA",
        "INTROTYPE_WATCH",
        "INTROTYPE_CREDITS",
        "INTROTYPE_END",
    };
#endif

    typedef enum INTRO_WEAPON_TYPE 
    {
        INTRO_WEAPON_TYPE_NONE,
        INTRO_WEAPON_TYPE_PISTOL,
        INTRO_WEAPON_TYPE_RIFLE
    } INTRO_WEAPON_TYPE;
    
    typedef enum MISSION_STATE_IDS
    {
        MISSION_STATE_0,
        MISSION_STATE_1,
        MISSION_STATE_2,
        MISSION_STATE_3,
        MISSION_STATE_4,
        MISSION_STATE_5,
        MISSION_STATE_6
    } MISSION_STATE_ID;
#ifdef AIPARSE
    char *MISSION_STATE_IDS_ToString[] = {
        "MISSION_STATE_0",
        "MISSION_STATE_1",
        "MISSION_STATE_2",
        "MISSION_STATE_3",
        "MISSION_STATE_4",
        "MISSION_STATE_5",
        "MISSION_STATE_6"};

#endif


    typedef enum OBJECTIVESTATUS
    {
        OBJECTIVESTATUS_INCOMPLETE,
        OBJECTIVESTATUS_COMPLETE,
        OBJECTIVESTATUS_FAILED
    } OBJECTIVESTATUS;
#ifdef AIPARSE
    char *OBJECTIVESTATUS_ToString[] = {
        "OBJECTIVESTATUS_INCOMPLETE",
        "OBJECTIVESTATUS_COMPLETE",
        "OBJECTIVESTATUS_FAILED"};
#endif


    typedef enum TANK_RUN_STATE
    {
        TANK_RUN_STATE_NOT_RUNNING,
        TANK_RUN_STATE_STARTING,
        TANK_RUN_STATE_RUNNING
    } TANK_RUN_STATE;

#pragma endregion

#pragma region VI
    typedef enum COLORMODE
    {
        COLORMODE_32BIT,
        COLORMODE_16BIT
    } COLORMODE;

    typedef enum SCREEN_SIZE
    {
        SCREEN_SIZE_320x240,
        SCREEN_SIZE_440x330
    } SCREEN_SIZE;

    typedef enum SCREEN_SIZE_OPTION
    {
        SCREEN_SIZE_FULLSCREEN,
        SCREEN_SIZE_WIDESCREEN,
        SCREEN_SIZE_CINEMA
    } SCREEN_SIZE_OPTION;

    typedef enum SCREEN_RATIO_OPTION
    {
        SCREEN_RATIO_NORMAL,
        SCREEN_RATIO_16_9
    } SCREEN_RATIO_OPTION;

    //canonically MD
    typedef enum VIDEOMODE
    {
        MD_BLACK,
        MD_NORMAL,
        MD_MAXIMUM,

        //just in case someone commits with old name
        VIDEOMODE_DISABLE_320x240 = MD_BLACK,
        VIDEOMODE_320x240 = MD_NORMAL,
        VIDEOMODE_640x480 = MD_MAXIMUM
    } VIDEOMODE;

    typedef enum ZBUFMODE
    {
        ZBUF_OFF,     /* G_RM_AA_*_SURF      (no z-buffer) */
        ZBUF_SURFACE, /* G_RM_AA_ZB_*_SURF                 */
        ZBUF_DECAL    /* G_RM_AA_ZB_*_DECAL                */
    } ZBUFMODE;

#pragma endregion

#if !defined(VERSION_EU)
#define MAXROOMCOUNT    150
#else
#define MAXROOMCOUNT    139
#endif


/* special chr num IDs */
#define CHR_BOND_CINEMA -8 /* only works when bond has a third person model (intro/exit cutscene) */
#define CHR_CLONE       -7
#define CHR_SEE_SHOT    -6 /* stored as chr->chrseeshot */
#define CHR_SEE_DIE     -5 /* stored as chr->chrseedie */
#define CHR_PRESET      -4 /* stored as chr->chrpreset1 */
#define CHR_SELF        -3

    /* private chr ID, cannot be accessed with ai commands */
#define CHR_OBJECTIVE        -2    /* objective ai list chr ID */
#define CHR_FREE             -1    /* chr IDs when free'd (killed or removed from level) */
#ifdef AIPARSE
    /* CHR to String needs a sign flipped number */
    char *CHR_ToString[] = {
        "",
        "CHR_FREE",
        "CHR_OBJECTIVE",
        "CHR_SELF",
        "CHR_PRESET",
        "CHR_SEE_DIE",
        "CHR_SEE_SHOT",
        "CHR_CLONE",
        "CHR_BOND_CINEMA"};
#endif
#define CHR_SPAWN_NUM_START  5000  /* default chr num for spawned guards with ai command BD/BE */
#define CHR_CLONED_NUM_START 10000 /* default chr num for cloed guards with ai command C1 */
    /* Special ID for selecting PadPreset in AI list */
#define PAD_PRESET1          9000 /* stored as chr->padpreset1 */

#define GAME_TICKRATE            60
#define OBJECTIVES_MAX           10
#define MAX_CHRWAYPOINTS         6
#define MAX_WAYMODE              ((s32)WAYMODE_MAGIC)
#define MAX_TEXTURES             3001
/* Hasta 7 salas y el terminador 0xff (chrpropUpdateRoomList); en el original la lista ocupa
 * 0x2c..0x33 del PropRecord y las copias en la pila son de 8 enteros. */
#define PROPRECORD_STAN_ROOM_LEN 8
/* StandTileLocusCallbackRecord en palabras. stanTileDistanceRelated limpia 16 aunque la
 * decompilacion solo nombre 4: en la N64 el relleno de pila de quien lo declara cubria el resto;
 * con GCC esas escrituras caian sobre otras variables y sobre los registros guardados. */
#define PALABRAS_REGISTRO_LOCUS 16
#define NUMBER_SHOTGUN_BULLETS   5

#ifdef VERSION_EU
    #define NTSC 0
    #define PAL 1
    #define TICKS_PER_SECOND 50
    #define FRAMES_PER_SECOND 25
#else
    #define NTSC 1
    #define PAL 0
    #define TICKS_PER_SECOND 60
    #define FRAMES_PER_SECOND 30
#endif

#pragma endregion

#define S32_MAX  2147483647
#define U32_MAX  4294967295
#define M_SQRT2_F 1.41412f
#pragma region Inline Macro Functions
#ifndef _MATH_EXT_H_
    #define M_TAU_F               6.2831855f
    #define SECS_TO_TIMER60(SECS) (SECS * GAME_TICKRATE)
    #define MINS_TO_TIMER60(MINS) (SECS_TO_TIMER60(MINS * GAME_TICKRATE))
    /* Gets the byte representation of an angle (degrees) */
    #define DEG2BYTE(DEG)         (char)(256.0f / 360.0f * (DEG))
    /* Gets the byte representation of an angle (radians) */
    #define RAD2BYTE(RAD)         (char)(256.0f / M_TAU_F * (RAD))
    /* Converts an angle from Degrees to Radians */
    #define DegToRad(DEG)         (float)((DEG)*M_TAU_F / 360.0)
    /* Converts and halves an angle from Degrees to Radians */
    #define mDegToHalfRad(x)      ((x * M_PI_F) / 360.0f)
    /* Converts an angle from Radians to Degrees */
    #define RadToDeg(RAD)         (float)((RAD) / M_TAU_F * 360.0f)
    /* Gets the angle in radians represented by a byte */
    #define ByteToRadian(Byte)    ((Byte * M_TAU_F) * (1.0f / 256.0f))
    /*
        Inline Abs function - Not Needed, Compiler does this automatically
    */
    #define ABS_F(val)            (val) < 0 ? (float)(val) + 4294967296.0f /* -1.0f */: (float)(val)
    #define ABS(x)                ((x) < 0 ? -(x) : (x))
#endif
#define getVector(vec, a, b) \
    vec.x = b.x - a.x;       \
    vec.y = b.y - a.y;       \
    vec.z = b.z - a.z
#define getDistanceSquared(vec)             (vec.x * vec.x) + (vec.y * vec.y) + (vec.z * vec.z)
#define isVectorDistanceLessThan(dist, vec) (dist * dist) <= vec

#define _mkshort(a, b)            ((a << 8) | (b & 0xff))
#define _mkword(a, b)             ((a << 16) | (b & 0xffff))
#define CharArrayTo16(val, index) (                                         val[index+1] | val[index] << 8)
#define CharArrayTo24(val, index) (                     val[index+1] << 8 | val[index+2] | val[index] << 16)
#define CharArrayTo32(val, index) (val[index+1] << 16 | val[index+2] << 8 | val[index+3] | val[index] << 24)
    // rewrite these to use char array as system provided funcs do not.
    // converts the unsigned integer netlong from network byte order to host byte order

#define btol(var)  *(int *)&(var) = CharArrayTo32(((unsigned char *)(&(var))), 0)
#define ntohl(var) CharArrayTo32(((unsigned char *)(&(var))), 0)
#define ntohs(var) CharArrayTo16(((unsigned char *)(&(var))), 0)

    /* Pad Catagory */
#define isNotBoundPad(pad)        pad < 10000
#define getBoundPadNum(pad)       pad - 10000
#define setBoundPadNum(pad)       pad + 10000
    /* AI Catagory */
#define isGlobalAIListID(ID)      ((ID) <= 1024)
#define isBGAIListID(ID)          ((ID) >= 4096)
#define isChrAIListID(ID)         (!isGlobalAIListID(ID) && !isBGAIListID(ID))
#define setGlobalAIListID(ID)     ((ID) + 0)
#define setChrAIListID(ID)        ((ID) + 1025)
#define setBGAIListID(ID)         ((ID) + 4096)
#define getGlobalAIListID(ID)     ((ID) - 0)
#define getChrAIListID(ID)        ((ID) - 1025)
#define getBGAIListID(ID)         ((ID) - 4096)

    /* language file to slot allocation */
#define getStringID(TEXTBANK, TEXTSLOT) ((TEXTBANK * 0x0400U) + TEXTSLOT)

    /* Image ID to RAM allocation */
#define IMAGESEG(id)             0xABCD0000 | id

/*Doesnt work! might be handy for something else
#define setMask(t)\
      (t) <=   2 ? 1\
    : (t) <=   4 ? 2\
    : (t) <=   8 ? 3\
    : (t) <=  16 ? 4\
    : (t) <=  32 ? 5\
    : (t) <=  64 ? 6\
    : (t) <= 128 ? 7\
    : (t) <= 256 ? 8\
    : (t) <= 512 ? 9\
    : (t) <=1024 ? 10\
    : "TEXTURE TOO BIG (>1024)"*/

    //macros for FILERECORDS
#define SKELETON(NAME)    skeleton_ ## NAME
#define JOINTLIST(NAME)   jointlist_ ## NAME
#define JOINTNAMES(NAME)  jointnames_ ## NAME
#define SWITCHNAMES(NAME) switchnames_ ## NAME

/**
 * Define a New Model Skeleton
 * @param NAME: Name of Skeleton
 * @param SKELSIZE:  -TBC- its not always the skel size
 * @param HASNAMES:  (Optional TRUE/FALSE) Has debug names
 * @param NUMJOINTS: (Optional Integer) Number of Joints
 */
#define New_ModelSkeleton(NAME, SKELSIZE, HASNAMES, NUMJOINTS) \
    ModelSkeleton SKELETON(##NAME##) = {                   \
    IF_ELSE(IS_EMPTY(NUMJOINTS))                           \
    (                                                      \
        sizeof(JOINTLIST(NAME))/sizeof(ModelJoint)         \
    )                                                      \
    (                                                      \
        NUMJOINTS                                          \
    ),                                                     \
    0,                                                     \
    JOINTLIST(##NAME##),                                   \
    SKELSIZE,                                              \
    0                                                      \
    IF(AND(DEFINED(DEBUG), BOOL(HASNAMES)))                \
    (                                                      \
        DEFER(COMMA)() jointnames_##NAME                   \
    )                                                      \
    };

#define MODELSKELETON(NAME, NUMJOINTS, SKELSIZE) ModelSkeleton SKELETON(NAME) = {NUMJOINTS, 0, JOINTLIST(NAME), SKELSIZE, 0};


/**
 * Define a New Model Header
 * @param NAME:           Name of Model
 * @param SKELETONNAME:   Name of base Skeleton eg standard_object
 * @param BOUNDINGRADIUS: Float Bounding Volume Radius
 * @param NUMSWITCHES:    (Optional Integer) Number of Switches
 * @param HASNAMES:       (Optional TRUE/FALSE) Has debug names
 * @param NUMMATRICES:    (Optional Integer) Number of Matices used *AUTO
 * @param NUMTEXTURES:    (Optional Integer) Number of Textures defined *AUTO
 * @param NUMRECORDS:     (Optional Integer)Number of Records in Model
 * @param SWITCHES:       (Optional Pointer) Pointer to Switch Array (Never Used)
 * @param ROOTNODE:       (Optional Pointer) Pointer to Root Node (Never Used)
 */
/* Los parametros opcionales del original dependian del preprocesador de IDO; solo se usa con
 * los cinco primeros, los demas toman su valor automatico. */
#define New_ModelFileHeader(NAME, SKELETONNAME, BOUNDINGRADIUS, NUMSWITCHES, HASNAMES)            \
    ModelFileHeader NAME##_header = {                                                             \
        0,                                                                                        \
        &SKELETON(SKELETONNAME),                                                                  \
        0,                                                                                        \
        NUMSWITCHES,                                                                              \
        sizeof(JOINTLIST(SKELETONNAME)) / sizeof(ModelJoint),                                     \
        BOUNDINGRADIUS,                                                                           \
        0,                                                                                        \
        sizeof(NAME##_textures) / sizeof(ModelFileTextures),                                      \
        0,                                                                                        \
        FALSE                                                                                     \
    };

#if defined(VERSION_EU)
#define MODELFILEHEADER(NAME, ROOTNODE, SKELETON, SWITCHES, NUMSWITCHES, NUMMATRICES, BOUNDINGRADIUS, NUMRECORDS, NUMTEXTURES) struct ModelFileHeader NAME ## _header = {ROOTNODE, SKELETON, SWITCHES, NUMSWITCHES, NUMMATRICES, BOUNDINGRADIUS, NUMRECORDS, NUMTEXTURES, 0};
#else
#define MODELFILEHEADER(NAME, ROOTNODE, SKELETON, SWITCHES, NUMSWITCHES, NUMMATRICES, BOUNDINGRADIUS, NUMRECORDS, NUMTEXTURES) struct ModelFileHeader NAME ## _header = {ROOTNODE, SKELETON, SWITCHES, NUMSWITCHES, NUMMATRICES, BOUNDINGRADIUS, NUMRECORDS, NUMTEXTURES, 0, 0};
#endif

#define CHRFILERECORD(NAME, SCALE, OFFSET, HASHEAD, ISMALE) \
    {&NAME##_header, STR(C##NAME##Z), SCALE, OFFSET, HASHEAD, ISMALE},

#define GUNSTATS(NAME) &NAME##_stats
#define GUNFILERECORD(NAME, NOMODEL, STATS, UPPERTEXTID, LOWERTEXTID, POSX, POSY, POSZ, XROT, YROT, WOCTEXT, EQUIPTEXT, EQUIPX, EQUIPY, EQUIPZ) \
    { &NAME##_header, STR(G##NAME##Z), NOMODEL, STATS, UPPERTEXTID, LOWERTEXTID, POSX, POSY, POSZ, XROT, YROT, WOCTEXT, EQUIPTEXT, EQUIPX, EQUIPY, EQUIPZ},
#define SUIT_LFRECORD(NAME, NOMODEL, STATS, UPPERTEXTID, LOWERTEXTID, POSX, POSY, POSZ, XROT, YROT, WOCTEXT, EQUIPTEXT, EQUIPX, EQUIPY, EQUIPZ) \
    { &NAME##_header, STR(C##NAME##Z), NOMODEL, STATS, UPPERTEXTID, LOWERTEXTID, POSX, POSY, POSZ, XROT, YROT, WOCTEXT, EQUIPTEXT, EQUIPX, EQUIPY, EQUIPZ},
/**
 * Define a New Item Record
 * @param NAME:  Name of Model
 * @param SCALE: (Optional float) Scale of Model
 */
#define PROPFILERECORD(NAME, SCALE) {&NAME##_header, STR(P##NAME##Z), SCALE},

#define forever for (;;)

#define ARRAYCOUNT(a) (s32)(sizeof(a) / sizeof(a[0]))
#define ALIGN8(val)         (((val) + 0x7 | 0x7) ^ 0x7)
#define RANDOMFRAC() ((f32) randomGetNext() * 2.3283064e-10f)
#ifndef MAXFLOAT
#define MAXFLOAT ((float)3.40282346638528860e+38)
#endif
#define SQ(x) ((x) * (x))

#define HUDHALIGN_RIGHT  0
#define HUDHALIGN_LEFT   1
#define HUDHALIGN_MIDDLE 2

#define HUDVALIGN_BOTTOM 0
#define HUDVALIGN_TOP    1
#define HUDVALIGN_MIDDLE 2

#pragma endregion

