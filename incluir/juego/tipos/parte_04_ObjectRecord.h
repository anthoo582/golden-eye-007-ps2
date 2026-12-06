
    // PROPDEF_DOOR (1)
    typedef struct DoorRecord
    {
        inherits           ObjectRecord;
        /* GE Door maybe different to PD?
        80:	linked with other doors (4 bytes)
            if used, uses # objects up/down to other door.
            when this object activates, targetted object also activates
            you usually want both doors to point at each other, obviously
        84:	distance door travels when opening/closing (total%)
        88:	distance before door loses collisions (total%)
        00150000 -> 41a80000
        8C:	open/close accelleration rate
        90:	rate used when someone activates a door as it opens/closes
        0100 -> 3B800000
        94:	open/close max speed
        1999 -> 3DCCC800
        note:	*speed sets the speed the door opens at.
            the two rate features affect how long it takes to reach this max speed.
        98:	open technique (2+2 bytes)
            0000 0000	slider (left/right) clears the door away as it slides, stopping visual problems when opening into a wall
            0004 0000	slider (left/right)
            0000 0004	shutter (up/down) clears the door as it slides
            0004 0004	shutter (up/down)
            0000 0005	special (swinging) defined here
            0000 0006	special (eye) defined here in block
            0000 0007	special (iris) defined here
        9F:	nonzero to lock
        A0:	amount of ms door remains open
        A7:	opening sound effect
        A8:	runtime - (float)
        AC:	runtime - (float)
        B0:	runtime - (float)
        B4:	runtime - (float) current distance travelled
        B8:	runtime - (float)
        BC:	runtime -
        BD:	runtime -
        C8:	runtime -
        CC:	runtime - p->vertex buffer when door does not clear
        F0:	runtime -
        F4:	runtime -
        F8:	runtime -
        */

        s32                linkedDoorOffset; /*0x80*/

        /**
         * Distance door travels when opening/closing (total%).
         * Offset 0x84.
         */
        f32                maxFrac;

        /**
         * Distance before door loses collisions (total%) (vertical height % until Bond can walk through).
         * Offset 0x88.
         */
        f32                perimFrac;

        /**
         * Start moving acceleration rate (when a door is first opened/closed).
         * Offset 0x8c.
         */
        f32                accel;

        /**
         * Start slowing down acceleration rate (when a door is almost entirely opened/closed).
         * Offset 0x90.
         */
        f32                decel;

        /**
         * Maximum speed door can move on each update.
         * Offset 0x94.
         */
        f32                maxSpeed;

        /**
         * open technique (2+2 bytes).
         *
         *  0000 0000	slider (left/right) clears the door away as it slides, stopping visual problems when opening into a wall
         *  0004 0000	slider (left/right)
         *  0000 0004	shutter (up/down) clears the door as it slides
         *  0004 0004	shutter (up/down)
         *  0000 0005	special (swinging) defined here
         *  0000 0006	special (eye) defined here in block
         *  0000 0007	special (iris) defined here
         *
         * Offset 0x98.
         */
        u16                doorFlags;

        /**
         * See doorFlags.
         * Offset 0x9a.
         */
        u16                doorType;

        /**
         * nonzero to lock.
         * Offset 0x9c.
         */
        u32                keyflags;

        /**
         * Number of frames the door remains open before closing.
         * Offset 0xa0.
         */
        u32                autoCloseFrames;

        /**
         * Sound effect played when the door is opened.
         * (Actually sets the initial open, continued opening, and final open sounds).
         * Offset 0xa4.
         */
        u32                doorOpenSound;

        /**
         * Max fraction open, aka max displacement.
         * Offset 0xa8.
         */
        f32                frac;

        f32                unkac; /*0xac*/
        f32                unkb0; /*0xb0*/

        /**
         * Current distance travelled, aka displacement percent.
         * Offset 0xb4.
         */
        f32                openPosition;

        /**
         * Current speed of the door as it is opening or closing.
         * Offset 0xb8.
         */
        f32                speed;

        /**
         * Current open/close/other state of the door.
         * States are defined in enum DOORSTATE, but asm expects a single byte.
         * Offset 0xbc.
         */
        s8                 openstate;

        s8                 unkbd; /*0xbd*/

        // something related to rendering
        s16                calculatedopacity;      /*0xbe*/
        s32                TintDist;      /*0xc0*/
        s16                CullDist;      /*0xc4*/
        s8                 soundType;  /*0xc6*/
        s8                 fadeTime60; /*0xc7*/

        /**
        * Connected door. Opening/closing this door will also open the linkedDoor.
        * Offset 0xc8.
        */
        struct DoorRecord *linkedDoor;

        Vertex*            unkcc; /*0xcc*/

        struct ModelRoData_BoundingBoxRecord bbox;

        /**
         * When the door completely opens, the current global timer value is
         * copied into this property. Once autoCloseFrames have elapsed
         * (once the difference between the timer and this value has exceeded autoCloseFrames)
         * the door will start closing.
         * Offset 0xec.
         */
        u32                openedTime;

        /**
         * Portal number.
         * Offset 0xf0.
         */
        s32                portalNumber;

        /**
         * Unknown. Changes at runtime. Appears to be set to a pointer
         * while the door is moving, then cleared when the door is stationary.
         * If you reset this to 0 (NULL pointer), then the door opening
         * sound never stops playing.
         */
        ALSoundState *openSoundState;

        ALSoundState *closeSoundState;

        /**
         * Copy of global timer value.
         *
         * For each sibling, the original frac is backed up into the sibling's
         * lastcalc60 field. The desired frac is then calculated and set in the
         * sibling's frac property. Then collision checks are done, and the original
         * frac is restored if any sibling is blocked.
         * Offset 0xfc.
         */
        union {
            s32 lastcalc60i;
            f32 lastcalc60f;
        };
    } DoorRecord;

    #define New_DoorRecord(pad)                               \
        {                                                     \
            New_PropDefHeaderRecord(1), New_ObjectRecord(pad) \
        }


    /** PROPDEF_GLOBAL_DOOR_SCALE (2)
     * The value is used for door calculations.  Changing it will shrink/enlarge doors.
     * Why they ever made it is beyond me.
     * @param Scale: Fixed-Point converted to float and divided by 65536 (0x10000)
     */
    typedef struct GlobalDoorScaleRecord
    {
        inherits PropDefHeaderRecord;
        s32      Scale;
    } GlobalDoorScaleRecord;

    #define New_GlobalDoorScaleRecord(Scale)      \
        {                                         \
            New_PropDefHeaderRecord(2), Scale + 0 \
        }

    // PROPDEF_PROP (3) - See ObjectRecord above

    // PROPDEF_KEY (4)
    typedef struct KeyRecord
    {
        inherits ObjectRecord;
        union
        {
            s8  keyID;
            u32 keyflags;
        };
    } KeyRecord;

    #define New_KeyRecord              \
        {                              \
            New_PropDefHeaderRecord(4) \
        }

    // PROPDEF_ALARM = ObjectRecord (5)
    #define New_AlarmRecord(pad)                   \
        {                                          \
            New_PropDefHeaderRecord(5), 0, pad + 0 \
        }

    struct beam {
        /*0x00*/ s8 age;
        /*0x01*/ s8 weaponnum;
        /*0x04*/ struct coord3d from;
        /*0x10*/ struct coord3d dir;
        /*0x1c*/ f32 maxdist;
        /*0x20*/ f32 speed;
        /*0x24*/ f32 mindist;
        /*0x28*/ f32 dist;
    };

    typedef struct AutogunRecord
    {
        inherits ObjectRecord;
        s32 padID; // 0x80

        // Units seem to be radians.
        f32 rot_related; // 0x84

        // Units seem to be radians.
        f32 unk88;

        // yzero or limit related. Units might be radians.
        f32 unk8C;

        // Units seem to be radians. Changes when active/firing.
        f32 unk90;

        // changes when active/firing
        f32 unk94;
        f32 unk98;

        // changes when active/firing
        f32 unk9C;

        // Units seem to be radians. Changes when active/firing
        f32 unkA0;

        // How fast the gun turns. Runway default is around 0.01f.
        f32 speed; // 0xA4

        /**
         * Distance before deactivating.
         * Default (on Runway at least): 7500.0f
         * Offset 0xa0.
        */
        f32 aimdist; // 0xA8
        s32 unkAC;

        // changes when active/firing
        f32 unkB0;

        // changes when active/firing
        f32 unkB4;
        s32 unkB8;
        s32 unkBC;
        s32  unkC0;
        ALSoundState *unkC4;
        ALSoundState *unkC8;
        struct beam *beam;

        /**
         * Offset 0xd0.
         * Used in objTick, setting to zero won't disable.
        */
        s32 is_active; // 0xD0

        // changes when active/firing
        f32 unkD4;
    } AutogunRecord;

    // PROPDEF_CCTV (6)
    typedef struct CCTVRecord
    {
        inherits ObjectRecord;
        s32      lookpad; /* pad al que mira la camara; en IDO tapaba a ObjectRecord.pad */
        Mtxf     unk84;
        f32 unkC4;
        f32 unkC8;
        f32 unkCC;

        f32 unkD0;
        s32 unkD4;
        f32 unkD8;
        f32 unkDC;

        s32 timer; // 0xe0
        s32 convert_to_f32;
        f32 unkE8;
        s32 unkEC;

        s32 unkF0;
        s32 unkF4;
        s32 unkF8;
    } CCTVRecord;

    #define New_CCTVRecord(pad)                    \
        {                                          \
            New_PropDefHeaderRecord(6), 0, pad + 0 \
        }

    // PROPDEF_MAGAZINE (7)
    typedef struct AmmoCrateRecord
    {
        inherits ObjectRecord;
        AMMOTYPE ammoType; /*0x80*/
    } AmmoCrateRecord;

    #define New_AmmoCrateRecord(pad)               \
        {                                          \
            New_PropDefHeaderRecord(7), 0, pad + 0 \
        }

    // PROPDEF_COLLECTABLE (8)
    typedef struct WeaponObjRecord
    {
        inherits                ObjectRecord;
        s8                      weaponnum;        /*0x80 ITEM_IDS*/
        s8                      LinkedWeaponType; /*0x81*/
        s16                     timer;            /*0x82*/
        //u8 thrown;        // Dragon and Laptop Gun /*0x83*/
        //s8 unk60;         /*0x60*/
        //s8 dualweaponnum; /*0x61*/

        /**
         * Appears to have multiple uses:
         * Grenades = timer?
         * Proxy mines = timer? Or isarmed
         * CTC briefcase = team index
         */
        //s16 unk62; /*0x62*/

        struct WeaponObjRecord *dualweapon; // other weapon when dual wielding /*0x84*/
    } WeaponObjRecord;

    #define New_WeaponObjRecord(pad)               \
        {                                          \
            New_PropDefHeaderRecord(8), 0, pad + 0 \
        }
#define Collectable(index, type, flag, value) _mkword(256, _mkshort(0, 8)), _mkword(184, index), flag, value, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,



    // PROPDEF_GUARD (9) (7 words)
    typedef struct GuardRecord
    {
        inherits   PropDefHeaderRecord;
        u16        chrnum;       /*0x4*/
        u16        PadID;        /*0x6*/
        u16        BodyID;       /*0x8*/
        u16        AIListID;     /*0xa*/
        u16        Preset;       /*0xc*/
        u16        chrpreset1;   /*0xe*/
        u16        health;       /*0x10*/
        u16        ReactionTime; /*0x12*/

        /**
         * Bitflags.
         * See enum GUARD_SETUP_FLAG.
        */
        u16        bitflags;     /*0x14*/
        s16        HeadID;       /*0x16*/
        ChrRecord *Data;         /*0x18*/
    } GuardRecord;

    #define New_GuardRecord(pad)                   \
        {                                          \
            New_PropDefHeaderRecord(9), 0, pad + 0 \
        }

    //[This struct uses original names]
    typedef struct MonitorRecord
    {
        u32 *cmdlist;   // 0x80	4	image pointer for this monitor
        u16 offset;     // 0x84	2	[runtime] cur. #commands from start of routine
        s16 pause60;    // 0x86	2	[runtime] loop counter
        struct sImageTableEntry *tconfig;      //0x88	4	[runtime] monitor image# or p->image header
        f32 rot;        // 0x8C 4 [runtime][float] rotation
        f32 xscale;     // 0x90	4	[runtime] [float] cur. horizontal zoom
        f32 xscalefrac; // 0x94	4	[runtime] [float] cur. h.zoom time
        f32 xscaleinc;  // 0x98	4	[runtime] [float] final h.zoom time
        f32 xscaleold;  // 0x9C	4	[runtime] [float] initial h.zoom
        f32 xscalenew;  // 0xA0	4	[runtime] [float] final h.zoom
        f32 yscale;     // 0xA4	4	[runtime] [float] cur. vertical zoom
        f32 yscalefrac; // 0xA8	4	[runtime] [float] cur. v.zoom time
        f32 yscaleinc;  // 0xAC	4	[runtime] [float] final v.zoom time
        f32 yscaleold;  // 0xB0	4	[runtime] [float] initial v.zoom
        f32 yscalenew;  // 0xB4	4	[runtime] [float] final v.zoom
        f32 xmid;       // 0xB8	4	[runtime] [float] cur. horizontal position
        f32 xmidfrac;   // 0xBC	4	[runtime] [float] cur. h.scroll time
        f32 xmidinc;    // 0xC0	4	[runtime] [float] final h.scroll time
        f32 xmidold;    // 0xC4	4	[runtime] [float] initial h.pos.
        f32 xmidnew;    // 0xC8	4	[runtime] [float] final h.pos.
        f32 ymid;       // 0xCC	4	[runtime] [float] cur. vertical position
        f32 ymidfrac;   // 0xD0	4	[runtime] [float] cur. v.scroll time
        f32 ymidinc;    // 0xD4	4	[runtime] [float] final v.scroll time
        f32 ymidold;    // 0xD8	4	[runtime] [float] initial v.pos.
        f32 ymidnew;    // 0xDC	4	[runtime] [float] final v.pos.
        u8  red;        // 0xE0	1	[runtime] cur. Red
        u8  redold;     // 0xE1	1	[runtime] initial R
        u8  rednew;     // 0xE2	1	[runtime] final R
        u8  green;      // 0xE3	1	[runtime] cur. Green
        u8  greenold;   // 0xE4	1	[runtime] initial G
        u8  greennew;   // 0xE5	1	[runtime] final G
        u8  blue;       // 0xE6	1	[runtime] cur. Blue
        u8  blueold;    // 0xE7	1	[runtime] initial B
        u8  bluenew;    // 0xE8	1	[runtime] final B
        u8  alpha;      // 0xE9	1	[runtime] cur. Alpha
        u8  alphaold;   // 0xEA	1	[runtime] initial A
        u8  alphanew;   // 0xEB	1	[runtime] final A
        f32 colfrac;    // 0xEC	4	[runtime] [float] cur. colour transition time
        f32 colinc;     // 0xF0	4	[runtime] [float] final colour transition time
    } MonitorRecord;

    // PROPDEF_MONITOR (10)
    typedef struct MonitorObjRecord /*116 (0x74) long*/
    {
        inherits      ObjectRecord;
        MonitorRecord Monitor;
        s32           OwnerOffset;
        s32           OwnerPart;
        s32           ImageNum;
    } MonitorObjRecord;
    #define New_MonitorObjRecord(pad)               \
        {                                           \
            New_PropDefHeaderRecord(10), 0, pad + 0 \
        }

    // PROPDEF_MULTI_MONITOR (11)
    typedef struct MultiMonitorObjRecord
    {
        inherits      ObjectRecord;
        MonitorRecord Monitor[4];
        u8            ImageNums[4];
    } MultiMonitorObjRecord;
    #define New_MultiMonitorObjRecord(pad)                \
        {                                           \
            New_PropDefHeaderRecord(11), 0, pad + 0 \
        }

    // PROPDEF_RACK (12) - see ObjectRecrd
        #define New_RackRecord(pad)                  \
        {                                           \
            New_PropDefHeaderRecord(12), 0, pad + 0 \
        }

    // PROPDEF_AUTOGUN (13)
    #define New_AutogunRecord(pad)                  \
        {                                           \
            New_PropDefHeaderRecord(13), 0, pad + 0 \
        }

    // PROPDEF_LINK (14)
    typedef struct LinkRecord
    {
        inherits PropDefHeaderRecord;
        union
        {
            struct PropRecord *first;
            s32 Index1;
        };
        union
        {
            struct PropRecord *second;
            s32 Index2;
        };
        struct LinkRecord *next;
    } LinkRecord;
    #define New_LinkRecord(ID1, ID2)                      \
        {                                                 \
            New_PropDefHeaderRecord(14), ID1 + 0, ID2 + 0 \
        }

    //Types 15,16 missing?

    // PROPDEF_HAT (17)
    typedef struct HatRecord
    {
        inherits ObjectRecord;
    } HatRecord;

    // PROPDEF_GUARD_ATTRIBUTE (18)
    typedef struct GuardAttributeRecord
    {
        inherits PropDefHeaderRecord;
        s32      chrnum; //0x4
        s16      unk8; //0x8
        s8       unkA;   // 0xa
        s8       GrenadeProb; //0xb
    } GuardAttributeRecord;
    #define New_GuardAttributeRecord(ID1, ID2)                    \
        {                                                 \
            New_PropDefHeaderRecord(19), ID1 + 0, ID2 + 0 \
        }

    // PROPDEF_SWITCH (19) - see LinkRecord
    typedef LinkRecord SwitchRecord;
    #define New_SwitchRecord(ID1, ID2)                    \
        {                                                 \
            New_PropDefHeaderRecord(19), ID1 + 0, ID2 + 0 \
        }

    struct multiammocrateslot {
        u16 modelnum;
        u16 quantity;
    };
    // PROPDEF_AMMO (20)
    typedef struct MultiAmmoCrateRecord
    {
        inherits ObjectRecord;
        struct multiammocrateslot slots[AMMOTYPE_GLOBAL_MAX];
    } MultiAmmoCrateRecord;
    #define New_MultiAmmoCrateRecord(pad)           \
        {                                           \
            New_PropDefHeaderRecord(20), 0, pad + 0 \
        }

    // PROPDEF_ARMOUR (21)
    typedef struct BodyArmourRecord
    {
        inherits ObjectRecord;
        f32 initialamount;
        f32 amount;
    } BodyArmourRecord;
    #define New_BodyArmourRecord(pad)               \
        {                                           \
            New_PropDefHeaderRecord(21), 0, pad + 0 \
        }

    // PROPDEF_TAG (22)
    typedef struct TagObjectRecord
    {
        inherits                PropDefHeaderRecord;
        u16                     ID;
        s16                     OffsetToObj; //offset from tag
        struct TagObjectRecord *NextTag;
        ObjectRecord *          TaggedObject;
    } TagObjectRecord;
#define New_TagObjectRecord(Object)                \
    {                                              \
        New_PropDefHeaderRecord(22), 0, Object + 0 \
    }

    // PROPDEF_WATCH_MENU_OBJECTIVE_TEXT (35)
    typedef struct WatchMenuObjectiveTextRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } WatchMenuObjectiveTextRecord;
#define New_CollectObjectRecord(TagID)         \
    {                                          \
        New_PropDefHeaderRecord(28), TagID + 0 \
    }

    // PROPDEF_OBJECTIVE_x (23,24 ) - maybe wrong...
    typedef struct MissionObjectiveRecord
    {
        inherits                      PropDefHeaderRecord; /*0*/
        s32                           ObjRefID;            /*4*/
        u32                           TextID;              /*8*/
        DIFFICULTY                    MinDificulty;        /*c*/
        WatchMenuObjectiveTextRecord *nextentry;           /*10*/
    } MissionObjectiveRecord;
    #define New_MissionObjectiveRecord(TextID)         \
        {                                              \
            New_PropDefHeaderRecord(23), 0, TextID + 0 \
        }
    #define New_EndMissionObjectiveRecord(TextID)      \
        {                                              \
            New_PropDefHeaderRecord(24), 0, TextID + 0 \
        }

    // PROPDEF_OBJECTIVE_DESTROY_OBJECT (25)
    typedef struct DestroyObjectRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } DestroyObjectRecord;
    #define New_DestroyObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(25), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_COMPLETE_CONDITION (26)
    typedef struct CompleteConditionRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } CompleteConditionRecord;
    #define New_CompleteConditionRecord(TagID)     \
        {                                          \
            New_PropDefHeaderRecord(25), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_FAIL_CONDITION (27)
    typedef struct FailConditionRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } FailConditionRecord;
    #define New_FailConditionRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(27), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_COLLECT_OBJECT (28)
    typedef struct CollectObjectRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } CollectObjectRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_DEPOSIT_OBJECT (29)
    typedef struct DepositObjectRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } DepositObjectRecord;
#define New_CollectObjectRecord(TagID)         \
    {                                          \
        New_PropDefHeaderRecord(28), TagID + 0 \
    }

    // PROPDEF_OBJECTIVE_PHOTOGRAPH (30)
    typedef struct PhotographObjectRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
        u16 unk6;
        u32      unk8;
        PropRecord *lastprop;
    } PhotographObjectRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_NULL (31)
    typedef struct NULLObjectRecord
    {
        inherits PropDefHeaderRecord;
    } NULLObjectRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_ENTER_ROOM (32)
    typedef struct EnterRoomRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
        u32 unk8;
        s32      lastroomentered;
    } EnterRoomRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_DEPOSIT_OBJECT_IN_ROOM (33)
    typedef struct DepositObjectInRoomRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } DepositObjectInRoomRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_OBJECTIVE_COPY_ITEM (34)
    typedef struct CoopyObjectRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } CoopyObjectRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_GAS_RELEASING (36)
    typedef struct GasReleasingRecord
    {
        inherits PropDefHeaderRecord;
        u16      unk4;
    } GasReleasingRecord;
    #define New_CollectObjectRecord(TagID)         \
        {                                          \
            New_PropDefHeaderRecord(28), TagID + 0 \
        }

    // PROPDEF_RENAME (37)
    typedef struct RenameObjectRecord
    {
        inherits PropDefHeaderRecord;
        s32 TagID;
        s32 unk08;
        s32 unk0c;
        s32 unk10;
        s32 unk14;
        s32 unk18;
        s32 unk1c;
        s32 unk20;
        ObjectRecord *renobj;
    } RenameObjectRecord;
    #define New_RenameObjectRecord(TagID)          \
        {                                          \
            New_PropDefHeaderRecord(37), TagID + 0 \
        }

    // PROPDEF_LOCK_DOOR (38)
    typedef struct LockDoorRecord
    {
        inherits PropDefHeaderRecord;
        union
        {
            struct DoorRecord*     door;
            s32 Index1;
        };
        union
        {
            struct ObjectRecord*   lock;
            s32 Index2;
        };
        struct LockDoorRecord* next;
    } LockDoorRecord;
    #define New_RenameObjectRecord(TagID)          \
        {                                          \
            New_PropDefHeaderRecord(37), TagID + 0 \
        }

    // PROPDEF_TRUCK (39)
    // Vehichle Record attaches AI ailist to Object.
    // [This struct uses original names]
    typedef struct VehichleRecord
    {
        inherits    ObjectRecord;
        AIRecord *  ailist;       /*0x80*/
        u16         aioffset;     /*0x84*/
        s16         aireturnlist; /*0x86*/
        f32         speed;        /*0x88 ?*/
        f32         wheelxrot;    /*0x8c ? changes when onscreen*/
        f32         wheelyrot;    /*0x90 ?*/
        f32         speedaim;     /*0x94 CONFIRNMED*/
        f32         speedtime60;  /*0x98 CONFIRNMED*/
        f32         turnrot60;    /*0x9c*/
        f32         roty;         /*0xa0*/
        PathRecord *path;         /*0xa4*/
        s32         nextstep;     /*0xa8*/
        struct ALSoundState *Sound;      /*0xac*/
    } VehichleRecord;
    // VehichleRecord *pVehichleData;//not Global, local to Object or function
    // VehichleRecord *pAircraftData;//not Global, local to Object or function
    #define New_VehichleRecord(pad)                 \
        {                                           \
            New_PropDefHeaderRecord(39), 0, pad + 0 \
        }

    // PROPDEF_HELI (40)
    // Aircraft Record attaches Rotors to Vehichle.
    // [This struct uses original names]
    typedef struct AircraftRecord
    {
        inherits      ObjectRecord;
        AIRecord *    ailist;          /*0x80*/
        u16           aioffset;        /*0x84*/
        s16           aireturnlist;    /*0x86*/
        f32           rotoryrot;       /*0x88 changes when onscreen even after destruction*/
        f32           rotaryspeed;     /*0x8c*/
        f32           rotaryspeedaim;  /*0x90 CONFIRMED*/
        f32           rotaryspeedtime; /*0x94 CONFIRMED*/
        f32           speed;           /*0x98*/
        f32           speedaim;        /*0x9c*/
        f32           speedtime60;     /*0xa0*/
        f32           yrot;            /*0xa4*/
        s32           nextstep;        /*0xa8*/
        PathRecord   *path;            /*0xac*/
        struct ALSoundState *Sound;           /*0xb0*/
    } AircraftRecord;
    #define New_AircraftRecord(pad)                 \
        {                                           \
            New_PropDefHeaderRecord(40), 0, pad + 0 \
        }

    //PROPDEF_UNKNOWN (41)

    //PROPDEF_glass (42)
    typedef struct GlassRecord
    {
        inherits ObjectRecord;
        coord3d  normal;
    } GlassRecord;

    //PROPDEF_SAFE (42)
    typedef struct SafeRecord
    {
        inherits ObjectRecord;
        coord3d  normal;
    } SafeRecord;

    //PROPDEF_SAFE_ITEM (42)
    typedef struct SafeObjectRecord
    {
        inherits PropDefHeaderRecord;
        union {
            struct ObjectRecord *item;
            s32 Index1;
        };
        union {
            struct SafeRecord *safe;
            s32 Index2;
        };
        union {
            struct DoorRecord *door;
            s32 Index3;
        };
        struct SafeObjectRecord *next;
    } SafeObjectRecord;

    // PROPDEF_TANK (45)
    // [This struct uses original names] - Locs need confirming
    typedef struct TankRecord
    {
        inherits ObjectRecord;
        collision_data *collision /*0x80*/;
        rect4f  rect;       /*0x84*/
        //s32 unk88;
        //s32 unk8C;
        //s32 unk90;
        //s32 unk94;
        //s32 unk98;
        //s32 unk9C;
        //s32 unkA0;
        s32 unkA4;
        s32 unkA8;
        s32 unkAC;
        s32 unkB0;
        s32 unkB4; // Tank! Acceleration
        s32 unkB8; // Tank! Top Speed, Low Angle, Gun Type, Gun Check
        s32 unkBC; // Tank! Ignition sfx, Idle sfx
        s32 unkC0; // Tank! Motion sfx, crush sfx
        s32 is_firing_tank;
        f32 turret_vertical_angle;
        f32 turret_orientation_angle;
        f32 unkD0;
        f32 stan_y;
        s32 unkD8; // ammo related
        f32 tank_orientation_angle;
    } TankRecord;
    #define New_TankRecord(pad)                     \
        {                                           \
            New_PropDefHeaderRecord(45), 0, pad + 0 \
        }

    // PROPDEF_CAMERAPOS (46)
    typedef struct CutsceneRecord
    {
        inherits PropDefHeaderRecord;
        coord3d pos;
        f32      theta; //10
        f32      verta; //14
        s32      pad;   //18
    } CutsceneRecord;
    #define New_CutsceneRecord(pad)                             \
        {                                                       \
            New_PropDefHeaderRecord(46), 0, 0, 0, 0, 0, pad + 0 \
        }

    // objtype 47
    typedef struct TintedGlassRecord
    {
        inherits ObjectRecord;
        s32      TintDist;
        s32      CullDist;
        s32      calculatedopacity;
        s32      portalnum;
        f32      unk90;
    } TintedGlassRecord;
    #define New_TintedGlassRecord(pad)              \
        {                                           \
            New_PropDefHeaderRecord(47), 0, pad + 0 \
        }
    // objtype 48+
    #define EndObjectList PropDefHeaderRecord endme = New_PropDefHeaderRecord(48)
    #pragma endregion IndividualObjectTypes


#pragma endregion //Propdefs

#pragma region Intro
#define MemberRename(from, to) \
    union                      \
    {                          \
        from;                  \
        to;                    \
    }

    typedef union fs15_16
    {
        f32 fval;
        s32 ival;
        s32 full;
        struct
        {
            s16 integer  : 16;
            u16 fraction : 16;
        };

    } fs15_16;

    union SetupFloatInt
{
    f32 fval;
    s32 ival;
};

/**
 * sizeof == 0x4
*/
typedef struct SetupIntroEmpty
{
    s32 type;
} SetupIntroEmpty;

/**
 * type == INTROTYPE_SPAWN
 * sizeof == 0xc
*/
typedef struct SetupIntroSpawn
{
    s32 type;
    s32 index;                                        // pad
    MemberRename(s32 is_demo_playback, s32 demoSlot); // demoindex, perhaps called during demo
} SetupIntroSpawn;
