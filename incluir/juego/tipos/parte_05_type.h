
/**
 * type == INTROTYPE_ITEM
 * sizeof == 0x10
 */
struct SetupIntroItem
{
    s32 type;
    s32 item_right;
    s32 item_left;
    MemberRename(s32 is_demo_playback, s32 demoSlot); // demoindex, perhaps called during demo
};

/**
 * type == INTROTYPE_AMMO
 * sizeof == 0x10
 */
struct SetupIntroAmmo
{
    s32 type;
    s32 ammo_type;
    s32 ammo_amount;
    MemberRename(s32 is_demo_playback, s32 demoSlot); // demoindex, perhaps called during demo
};

/**
 * type == INTROTYPE_SWIRL
 * sizeof == 0x20
 */
struct SetupIntroSwirl
{
    s32 type;
    MemberRename(s32 unk04, s32 bitflags);               // bitflags
    MemberRename(struct {fs15_16 unk08; fs15_16 unk0C; fs15_16 unk10; }, fs15_16 offsetfromBond[3]); // offset from Bond in cm
    MemberRename(fs15_16 unk14, fs15_16 scale);          // splinescale
    MemberRename(fs15_16 unk18, fs15_16 duration);       // duration
    MemberRename(s32 unk1C, s32 pad);                    // lookAt
};

/**
 * type == INTROTYPE_ANIM
 * sizeof == 0x8
 */
struct SetupIntroAnim
{
    s32 type;
    s32 intro_anim;
};

/**
 * type == INTROTYPE_CUFF
 * sizeof == 0x8
 */
struct SetupIntroCuff
{
    s32 type;
    s32 bondtype;
};

/**
 * type == INTROTYPE_CAMERA
 * sizeof == 0x28
 */
typedef struct SetupIntroCamera
{
    s32 type;
    MemberRename(struct {
        fs15_16 unk04;
        fs15_16 unk08;
        fs15_16 unk0C; }, fs15_16 coords[3]); // co-ordinates in cm scale
    fs15_16 unk10;                               // yaw in radians
    fs15_16 unk14;                               // pitch in radians
    s32     unk18;                               // pad
    union
    {
        u16   lang_index[2];
        s32   lang_palabra; /* el archivo guarda el indice de texto como s32 */
        char *lang_ptr;
    } lang1c;
    union
    {
        s32   lang_index;
        char *lang_ptr;
    } lang20;
    struct SetupIntroCamera *prev;
} SetupIntroCamera;

/**
 * type == INTROTYPE_WATCH
 * sizeof == 0xc
 */
struct SetupIntroWatch
{
    s32 type;
    s32 hours;
    s32 minutes;
};

/**
 * sizeof == 0xc
 */
typedef struct CreditsEntry_s
{
    u16 TextId1;
    u16 TextId2;
    s16 Position1;

    /**
     * See CREDITS_ALIGNMENT.
     */
    u16 Alignment1;

    s16 Position2;

    /**
     * See CREDITS_ALIGNMENT.
     */
    u16 Alignment2;

} CreditsEntry;

/**
 * type == INTROTYPE_CREDITS
 * sizeof == 0x8
 */
struct SetupIntroCredits
{
    s32 type;
    s32 unk04;
};
#define CharArrayFrom32(input) ((input) & 0xFF000000) >> 24, ((input) & 0x00FF0000) >> 16, ((input) & 0x0000FF00) >> 8, (input) & 0x000000FF
#define CharArrayFrom16(input) ((input) & 0xFF00) >> 8, (input) & 0x00FF

#define IntroEmpty()                                                          CharArrayFrom32(0)
#define IntroSpawn(index, is_demo_playback)                                   CharArrayFrom32(INTROTYPE_SPAWN), CharArrayFrom32(index), CharArrayFrom32(is_demo_playback)
#define IntroItem(item_right, item_left, is_demo_playback)                    CharArrayFrom32(INTROTYPE_ITEM), CharArrayFrom32(item_right), CharArrayFrom32(item_left), CharArrayFrom32(is_demo_playback)
#define IntroAmmo(ammo_type, ammo_amount, is_demo_playback)                   CharArrayFrom32(INTROTYPE_AMMO), CharArrayFrom32(ammo_type), CharArrayFrom32(ammo_amount), CharArrayFrom32(is_demo_playback)
#define IntroSwirl(unk04, unk08, unk0C, unk10, unk14, unk18, unk1C)           CharArrayFrom32(INTROTYPE_SWIRL), CharArrayFrom32(unk04), CharArrayFrom32(unk08), CharArrayFrom32(unk0C), CharArrayFrom32(unk10), CharArrayFrom32(unk14), CharArrayFrom32(unk18), CharArrayFrom32(unk1C)
#define IntroAnim(intro_anim)                                                 CharArrayFrom32(INTROTYPE_ANIM), CharArrayFrom32(intro_anim)
#define IntroCuff(bondtype)                                                   CharArrayFrom32(INTROTYPE_CUFF), CharArrayFrom32(bondtype)
#define IntroCamera(unk04, unk08, unk0C, unk10, unk14, unk18, lang1c, lang20) CharArrayFrom32(INTROTYPE_CAMERA), CharArrayFrom32(unk04), CharArrayFrom32(unk08), CharArrayFrom32(unk0C), CharArrayFrom32(unk10), CharArrayFrom32(unk14), CharArrayFrom32(unk18), CharArrayFrom32(lang1c), CharArrayFrom32(lang20), 0
#define IntroWatch(hours, minutes)                                            CharArrayFrom32(INTROTYPE_WATCH), CharArrayFrom32(hours), CharArrayFrom32(minutes)
#define IntroCredits(unk04)                                                   CharArrayFrom32(INTROTYPE_CREDITS), CharArrayFrom32(unk04)

#pragma endregion Intro

#pragma region Objectives
// PROPDEF_WATCH_MENU_OBJECTIVE_TEXT (35)
struct watchMenuObjectiveText
{
    u32                            id;
    enum WATCH_BRIEFING_PAGE       menu;
    u16                            reserved;
    u16                            text;
    struct watchMenuObjectiveText *nextentry;
};
// PROPDEF_OBJECTIVE_x (23,24 ) - maybe not a propdef
// Only the text field has been verified.
struct objective_entry
{
    u32                      id;         // 0
    enum WATCH_BRIEFING_PAGE menu;       // 4
    u16                      reserved;   // 8
    u16                      text;       // a
    u16                      unkC;       // c
    u8                       unkD;       // d
    s8                       difficulty; // f
};
#pragma endregion Objectives

#pragma region gamefile
#pragma endregion gamefile

#pragma region Images
typedef struct sImageTableEntry
{
    u32 index;
    u8  width;
    u8  height;
    u8  level;
    u8  format;
    u8  depth;
    u8  flagsS;
    u8  flagsT;
    u8  pad;
} sImageTableEntry;
#pragma endregion Images

#pragma region Player

typedef struct SkyRelated38
{
    f32 unk00; /*0x00*/
    f32 unk04; /*0x04*/
    f32 unk08; /*0x08*/
    f32 unk0c; /*0x0c*/
    f32 r;     /*0x10*/
    f32 g;     /*0x14*/
    f32 b;     /*0x18*/
    f32 a;     /*0x1c*/
    f32 unk20; /*0x20*/
    f32 unk24; /*0x24*/
    f32 unk28; /*0x28*/
    f32 unk2c; /*0x2c*/
    f32 unk30; /*0x30*/
    f32 unk34; /*0x34*/
} SkyRelated38;

typedef struct SkyRelated18
{
    f32 unk00; /*0x00*/
    f32 unk04; /*0x04*/
    f32 unk08; /*0x08*/
    f32 unk0c; /*0x0c*/
    f32 unk10; /*0x10*/
    u8  r;     /*0x14*/
    u8  g;     /*0x15*/
    u8  b;     /*0x16*/
    u8  a;     /*0x17*/
} SkyRelated18;

#pragma endregion Player

#pragma region stagesetup.h
typedef struct pname
{
    union
    {
        char *p;
        s32   offset;
    };
} pname;

typedef struct stagesetup
{
    waypoint            *pathwaypoints;
    waygroup            *waypointgroups;
    s32                 *intro;
    PropDefHeaderRecord *propDefs;
    PathRecord          *patrolpaths;
    AIListRecord        *ailists;
    PadRecord           *pads;
    BoundPadRecord      *boundpads;
    pname               *padnames;
    pname               *boundpadnames;
} stagesetup;



#pragma endregion stagesetup.h

    typedef struct sfxRecord //Need 24 size
    {
        ALSoundState *state; //0
        s32           Volume2;   //4
        s32           sfxID;     //8
        s32           Volume;    //12
        coord3d      *pos;       //16
        ObjectRecord *Obj;       //20
    } sfxRecord;

    struct sfx2 {
        u16 half[2];
    };

    struct sfx3 {
        u16 half[3];
    };

typedef struct object_standard {
    s16 scale;
    u8 state;
    u8 type;
    u16 objectID;
    u16 presetID;
    u32 flags1;
    u32 flags2;
    void* ptrPOSData;
    void* ptrObjInstanceController;
    f32 runtime_MATRIX[4][4];
    f32 xPOS;
    f32 yPOS;
    f32 zPOS;
    int bitflags;
    int ptrCollisionblock;
    int field_6C;
    float field_70;
    short damage;
    short maxdamage;
    int field_78;
    int field_7C;
} object_standard;

typedef struct object_weapon {
    object_standard object;
    u8 gun_pickup;
    u8 linked_item;
    s16 timer;
    void* ptr_linkeditem;
} object_weapon;


struct MoveData {
    // 0x0, bondviewProcessInput sp120
    s32 analogWalk;  // sp120 ?
    s32 analogStrafe;  // sp124 ?
    s32 analogPitch; // sp128 ?
    s32 analogTurn; // sp12C ?

    // 0x10
    s32 controlStickYRaw;
    s32 controlStickXRaw;
    s32 controlStickYSafe;
    s32 controlStickXSafe;

    // 0x20
    s32 disableLookAhead;
    s32 invertPitch;
    s32 canAutoAim;
    s32 detonating;

    // 0x30
    s32 rLeanRight;
    s32 rLeanLeft;
    s32 crouchUp;
    s32 crouchDown;

    // 0x40, bondviewProcessInput sp160
    f32 zoomInFovPersec;
    // sp164
    f32 zoomOutFovPersec;
    s32 zooming;
    s32 aiming;

    // 0x50
    s32 weaponForwardOffset;
    s32 weaponBackOffset;
    f32 aimTurnRightSpeed;
    f32 aimTurnLeftSpeed;

    // 0x60
    f32 speedVertaUp;
    f32 speedVertaDown;
    f32 tankTurnRightSpeed;
    f32 tankTurnLeftSpeed;

    // 0x70
    s32 digitalStepRight;
    s32 digitalStepLeft;
    s32 digitalStepBack;
    s32 digitalStepForward;

    // 0x80
    s32 canNaturalPitch;
    s32 canNaturalTurn;
    s32 canTurnTank;
    s32 canLookAhead;

    // 0x90
    s32 btap;
    s32 triggerOn;
    s32 canManualAim;
    // sp1BC
    s32 canSwivelGun;
};


struct gun_trigger_state
{
    s32 triggerOn[2]; // 0 = weapon trigger not held, 1 = weapon trigger held
};

struct setup_objective_text {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    struct setup_objective_text *next;
};

/* matches Perfect Dark */
struct criteria_roomentered {
    u32 unk00;
    u32 pad;
    u32 status;
    struct criteria_roomentered *next;
};


/* completely made up */
struct criteria_deposit {
    s32 unk00;
    s32 weaponnum;
    s32 padid;
    s32 flag;
    struct criteria_deposit *next;
};

struct criteria_picture {
    s32 unk00;
    s32 tag_id;
    s32 flag;
    struct criteria_picture *next;
};

struct PortalMetric {
    struct coord3d normal;
    f32 min;
    f32 max;
};

struct FolderSelectColour {
    s32 red;
    s32 green;
    s32 blue;
};

struct damage_display_val {
    coord16 pos;
    coord16 normal;
    rgba_u8 colour;
};

struct damage_display_parent {
    struct damage_display_val items[2];
};

// is this the same as damage_display_val ?
struct s_display_list_something
{
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
};

struct fontchar {
    s32 index;
    s32 baseline;
    s32 height;
    s32 width;
    s32 kerningindex;
    u8 *pixeldata;
};

struct font {
	s32 kerning[13 * 13];
	struct fontchar chars[94]; // can be 135 in PAL
};

