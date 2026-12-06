
    struct act_attackroll
    {
        struct weapon_firing_animation_table *animfloats; /*0x2c*/

        s8                                    unk30; /*0x30*/
        s8                                    unk31;
        s8                                    unk32; /*0x32*/
        s8                                    unk33; /*0x33*/

        s8                                    unk34; /*0x34*/
        s8                                    unk35; /*0x35*/
        s8                                    unk36; /*0x36*/
        s8                                    unk37;

        s8                                    unk38[2]; /*0x38*/
        s8                                    unk3a[2];

        s8                                    unk3c[2]; /*0x3c*/
        s8                                    unk3e;
        s8                                    unk3f;

        u32                                   unk40; /*0x40*/

        /**
         * Related to attack_time, maybe previous attack time?
         * Offset 0x44.
         */
        s32                                   unk44;

        /**
         * Offset 0x48.
         */
        s32                                   attack_time;

        s32                                   unk4c[2];
        s32                                   unk54[2];

        u32                                   unk5C;

        u32                                   unk60;
        u32                                   unk64;
        u32                                   unk68;
        u32                                   unk6c;

        u32                                   unk70;
        u32                                   unk74;
        u32                                   unk78;
        u32                                   unk7c;

        s8                                    attack_item;
        u8                                    unk81;
        u8                                    unk82;
        u8                                    unk83;
    };

    struct act_sidestep
    {
        bool side; /*0x2c*/
    };

    struct act_jumpout
    {
        bool side; /*0x2c*/
    };

    struct act_runpos
    {
        coord3d pos; /*0x2c*/

        /**
         * chr offset 0x38.
         */
        f32     neardist; /*0x38*/

        /**
         * chr offset 0x3c.
         */
        s32     eta60; /*0x3c*/

        /**
         * chr offset 0x40.
         */
        f32     turnspeed; /*0x40*/
    };

    struct patrol_path
    {
        s32 *data;
        u8   unk04;
        u8   flags;
        u16  len;
    };

    struct act_patrol
    {
        struct patrol_path *path;     /*0x02c*/
        s32                 nextstep; /*0x030*/
        bool                forward;  /*0x034*/
        struct waydata      waydata;  /*0x038*/
        s32                 lastvisible60;

        /**
         * Offset 0x7c.
         */
        f32                 speed;

        s32                 unk80;
        s32                 unk84;
        s32                 unk88;
        s32                 unk8c;
        s32                 unk90;
        s32                 unk94;
        s32                 unk98;
        s32                 unk9c;
        s32                 unka0;
    };

    struct act_gopos
    {
        coord3d        targetpos; // Target pos                           /*0x02c*/
        StandTile     *target;    // Target/final waypoint                  /*0x038*/

        waypoint      *target_path; /*0x03c*/

        // Array of pointers to the next couple of waypoints. Recalculated each time
        // a waypoint is reached, and probably even more frequently than that.
        waypoint      *waypoints[MAX_CHRWAYPOINTS]; /*0x040*/

        // Index of the waypoint in the above array that the chr is running to. If
        // the chr has line of sight (through doors) to the next or next + 1 then
        // the index can be changed to that one and the chr will run straight to it.
        // This index will always be 0, 1 or 2. When it reaches 3 the pathfinding is
        // recalculated, the array replaced with a new one and index set to 0.
        /* player offset 0x58 */
        u8             curindex;
        u8             unk59; // guess: room

        // g_ClockTimer related
        u16            unk5a;

        // offset 0x5c
        struct waydata waydata;

        // last update time?
        s32            unk9c;

        /**
         * Offset 0x9a.
         */
        f32            speed;

        // PD reference below:

        // Array of pointers to the next couple of waypoints. Recalculated each time
        // a waypoint is reached, and probably even more frequently than that.
        // struct waypoint *waypoints[5]; // MAX_CHRWAYPOINTS];               /*0x040*/

        // Index of the waypoint in the above array that the chr is running to. If
        // the chr has line of sight (through doors) to the next or next + 1 then
        // the index can be changed to that one and the chr will run straight to it.
        // This index will always be 0, 1 or 2. When it reaches 3 the pathfinding is
        // recalculated, the array replaced with a new one and index set to 0.
        //u8 curindex;                                                       /*0x054*/

        // x....... = walking directly to pad due to PADFLAG_AIWALKDIRECT
        // .x...... = ducking due to PADFLAG_AIDUCK
        // ....x... = on preset path
        // ......xx = speed
        //u8 flags;                                                          /*0x055*/
        //u16 restartttl;                                                    /*0x056*/

        //struct waydata waydata;                                            /*0x058*/
        ///////////////////////////////////////////
        // u8 mode;                 /*0x00 58*/
        // u8 unk01;                /*0x01 59*/
        // u16 unk02;               /*0x02 5a*/
        // coord3d pos;      /*0x04 5c*/
        // coord3d pos2;     /*0x10 68*/
        // u32 unk1c;               /*0x1c 74*/
        // u32 unk20;               /*0x20 78*/
        // u32 unk24;               /*0x24 7c*/
        // s32 age;                 /*0x28 80*/
        // coord3d pos_copy; /*0x2c 84*/

        // // These are the distances between the current waypoint and the previous
        // // when using cheap mode.
        // f32 segdistdone;  /*0x38 90*/
        // f32 segdisttotal; /*0x3c 94*/
        ///////////////////////////////////////////

        //s32 cheapend60; // lvframe60 time that the chr exited cheap method of wayfinding /*0x098*/
        //f32 unk0ac;                                                        /*0x09c*/
    };
    struct act_surrender
    {
        int padding[30];
    };

    struct act_lookattarget
    {
        int padding[30];
    };

    struct act_surprised
    {
        u32 type; /*0x2c*/
    };

    struct act_startalarm
    {
        int padding[30];
    };

    struct act_throwgrenade
    {
        u32  entitytype; /*0x2c*/
        u32  entityid;   /*0x30*/
        u32  hand;       /*0x34*/
        bool needsequip; /*0x38*/
    };

    struct act_turndir
    {
        int padding[30];
    };

    struct act_test
    {
        int padding[30];
    };

    struct act_bondintro
    {
        int padding[30];
    };

    struct act_bonddie
    {
        int padding[30];
    };

    struct act_bondmulti
    {
        f32 *unk2c; // probably pointer to animation data, similar to weapon_firing_animation_table

        s32  unk30;
        s32  unk34;
        s32  unk38;
        s32  unk3c;

        int  padding[25];
    };

    struct act_null
    {
        int padding[30];
    };

    struct act_bytes
    {
        s8 padding[120];
    };

    struct act_ubytes
    {
        u8 padding[120];
    };
#pragma endregion ACT_TYPES

#pragma region Prop, Chr and Definition Records



    /**
     * Prop Record holds the relationship between various "props" on a stage.
     */
    typedef struct PropRecord
    {
        u8  type;        /*0x00   PROP_TYPE */
        u8  flags;       /*0x01*/
        s16 timetoregen; // ticks down /*0x02*/
        union
        {
            struct ChrRecord       *chr;
            struct ObjectRecord    *obj;
            struct DoorRecord      *door;
            struct WeaponObjRecord *weapon;
            struct Explosion *explosion;
            struct Smoke *smoke;
            struct Scorch *scorch;
            void                   *voidp;
        };                       /*0x04*/
        coord3d            pos;  /*0x08*/
        StandTile         *stan; /*0x14 canonical name */

        /**
         * Maybe float. Something related to draw (render) distance.
         */
        f32                zDepth;                          /*0x18*/
        struct PropRecord *parent;                          /*0x1c*/
        struct PropRecord *child;                           /*0x20*/
        struct PropRecord *prev;                            /*0x24*/
        struct PropRecord *next;                            /*0x28*/
        u8                 rooms[PROPRECORD_STAN_ROOM_LEN]; /*0x2c*/

        // u16 unk38;         /*0x38* /
        // s16 unk3a;         /*0x3a* /
        // u8 unk3c;          /*0x3c* /
        // u8 propstateindex; /*0x3d* /
        // u8 unk3e;          /*0x3e* /
        // u8 unk3f_00 : 1;   /*0x3f* /
        // u8 unk3f_01 : 1;   /*0x3f* /
        // u8 unk3f_02 : 1;   /*0x3f* /
        // u8 unk3f_03 : 1;   /*0x3f* /
        // u8 unk3f_04 : 1;   /*0x3f* /
        // u8 unk3f_05 : 1;   /*0x3f* /
        // u8 unk3f_06 : 1;   /*0x3f* /
        // u8 unk3f_07 : 1;   /*0x3f* /
        // u32 unk40;         /*0x40* /
        // u32 unk44;         /*0x44*/
    } PropRecord;

    #pragma region GlobalPropDef

    /**
     * Record for bullet/laser beam tracers.
     * 
     * sizeof = 0x2c = 44 bytes.
     */
    typedef struct BeamRecord
    {
        /***/
        s8      unk00;
        s8      item_id; // type ITEM_IDS
        char    unk02;
        char    unk03;

        coord3d pos;

        /**
     * Offset 0x10
    */
        struct coord3d delta;
        f32     unk1c;

        f32     unk20;
        f32     unk24;
        f32     unk28;
    } BeamRecord;


    typedef struct PropDefHeaderRecord
    {
        u16 extrascale; /*0x0 Fixed-Point format u8.8 eg: 0x03.80 = 3.5*/
        /*
          Destroyed, respawn, defused etc
            8x    destroyed
            4x    datathief/defuser/decoder used on obj (activated?)
            2x
            1x
            x8    external allocated collision block present
            x4    respawn enabled
            x2
            x1    damaged
        */
        u8  state;
        u8  type;       /*0x3*/
    } PropDefHeaderRecord;
    #define New_PropDefHeaderRecord(scale, Type) \
        {                                 \
            (scale) * 256, PROPSTATE_NORMAL, Type \
        }

    #pragma endregion GlobalPropDef

    /* unfinished struct, WIP */
    typedef struct ChrRecord
    {
        s16             chrnum;                      /* 0x0000 */
        s8              accuracyrating;              /* 0x0002 */
        s8              speedrating;                 /* 0x0003 */    //0-100
        u8              firecount[2];                /* 0x0004 */
        s8              headnum;                     /* 0x0006 */
        ACT_TYPE        actiontype : 8;              /* 0x0007 */ //force 8bit
        s8              sleep;                       /* 0x0008 */
        s8              invalidmove;                 /* 0x0009 */
        s8              numclosearghs;               /* 0x000A */
        s8              numarghs;                    /* 0x000B */
        u8              fadealpha;                   /* 0x000C */
        s8              arghrating;                  /* 0x000D */
        s8              aimendcount;                 /* 0x000E */
        s8              bodynum;                     /* 0x000F */
        u8              grenadeprob;                 /* 0x0010 */
        s8              flinchcnt;                   /* 0x0011 */
        u16             hidden;                      /* 0x0012 */
        CHRFLAG         chrflags;                    /* 0x0014 */
        PropRecord     *prop;                        /* 0x0018 */
        Model          *model;                       /* 0x001C */
        ModelHitEntry  *field_20;                    /* 0x0020 */
        f32             chrwidth;                    /* 0x0024 */
        f32             chrheight;                   /* 0x0028 */
        union
        {
            struct act_init         act_init;
            struct act_stand        act_stand;
            struct act_kneel        act_kneel;
            struct act_anim         act_anim;
            struct act_die          act_die;
            struct act_dead         act_dead;
            struct act_argh         act_argh;
            struct act_preargh      act_preargh;
            struct act_attack       act_attack;
            struct act_attackwalk   act_attackwalk;
            struct act_attackroll   act_attackroll;
            struct act_sidestep     act_sidestep;
            struct act_jumpout      act_jumpout;
            struct act_runpos       act_runpos;
            struct act_patrol       act_patrol;
            struct act_gopos        act_gopos;
            struct act_surrender    act_surrender;
            struct act_lookattarget act_lookattarget;
            struct act_surprised    act_surprised;
            struct act_startalarm   act_startalarm;
            struct act_throwgrenade act_throwgrenade;
            struct act_turndir      act_turndir;
            struct act_test         act_test;
            struct act_bondintro    act_bondintro;
            struct act_bonddie      act_bonddie;
            struct act_bondmulti    act_bondmulti;
            struct act_null         act_null;
            struct act_bytes        act_bytes;
            struct act_ubytes       act_ubytes;
        };
        f32     sumground;          /*0xA4*/
        f32     manground;          /*0xA8*/
        f32     ground;             /*0xAC*/
        coord3d fallspeed;          /*0xB0*/
        coord3d prevpos;            /*0xBC*/
        s32     lastwalk60;         /*0xC8*/
        s32     lastmoveok60;       /*0xCC*/
        f32     visionrange;        /*0xD0*/
        s32     lastseetarget60;    /*0xD4*/
        coord3d lastknowntargetpos; /*0xD8 confirmed*/
        void   *targetTile;         /*0xE4 maybe lastshooter*/

        /*0xE8 */
        union
        {
            s32 seen_bond_time;
            struct
            {
                s16 lastshooter; /*0xE8 */
                s16 timeshooter; /*0xEA*/
            };
        };
        f32            hearingscale;     /*0xEC increases when shot at*/
        s32            lastheartarget60; /*0xF0 increases after hearing bond (NOTE s32 not u32) */
                                         /* this next block MUST exist here */
        rgba_u8        shadecol;         /*0xF4 stan colour eg, white = 0,0,0,0, grey = 0,0,0,64, black = 0,0,0,128, red = 255,0,0,128*/
        rgba_u8        nextcol;          /*0xF8 (allows gradual transition) Stan colour is applied via "FOG" colour reg*/
        f32            damage;           /* 0x00FC confirmed*/
        f32            maxdamage;        /* 0x0100 confirmed*/
        AIRecord      *ailist;           /* 0x0104 confirmed*/
        u16            aioffset;         /* 0x0108 confirmed*/
        s16            aireturnlist;     /* 0x010A confirmed*/
        u8             morale;           /* used by ai commands 81-85 */
        u8             alertness;        /* used by ai commands 86-8A */
        u8             flags2;         /*canonical name */
        u8             random;
        s32            timer60;    /* 0x0110 */
        s16            padpreset1; /* ID PAD_PRESET */
        s16            chrpreset1; /* ID CHR_PRESET */
        s16            chrseeshot; /* ID CHR_SEE_SHOT - ignores invincible/armoured guards */
        s16            chrseedie;  /* ID CHR_SEE_DIE */
                                   /* 0x011C */
        /**
         * Four pairs are:
         * - Stans? head
         * - yminmax
         * - xz
         * - width
         * Offset 0x011c.
         */
        rect4f         collision_bounds;

        /* 0x013c */
        f32            shotbondsum;
        /* 0x0140 */
        f32            aimuplshoulder;
        f32            aimuprshoulder;
        f32            aimupback;
        f32            aimsideback;
        /* 0x0150 */
        f32            aimendlshoulder;
        f32            aimendrshoulder;
        f32            aimendback;
        f32            aimendsideback;

        PropRecord    *weapons_held[2]; /* handle_positiondata 0x0160 0x0164 Right, Left */
        struct { /* 0x0168 */
            ALSoundState *ptr_SEbuffer1;
            ALSoundState *ptr_SEbuffer2;
        } field_160[2];
        s32            field_178[2];  // 0x178-17c

        /* 0x0180 */
        /**
         * Method chrlvFireWeaponRelated calls CapBeamLengthAndDecideIfRendered, and passes an address
         * which makes it look like this is an array at ChrRecord offset 180.
        */
        BeamRecord beams[2];

        PropRecord    *handle_positiondata_hat;
    } ChrRecord;
    // ChrRecord *pChrData; //not Global, local to Object or function

    typedef struct ChrRenderContext {
        s32 unk00;
        ChrRecord *chr;
    } ChrRenderContext;

    #pragma region IndividualObjectTypes

    typedef struct collision_data
    {
        s32 edges;          // 0x00
        coord2d polygon[8]; // 0x04 - 0x43
        f32 top;            // 0x44
        f32 bottom;         // 0x48
    } collision_data;

    typedef struct Projectile {
        u32 flags;
        coord3d speed;
        coord3d unk10;

        f32 unk1C;
        Mtxf mtx; // 0x20-0x5c

        f32 unk60;
        f32 unk64;

        f32 unk68[4];
        f32 unk78[4];

        struct PropRecord* ownerprop; // 0x88
        f32 unk8C;

        u32 unk90;
        f32 unk94;
        struct ALSoundState* sounds[2]; // 0x98

        u32 lastSfxTimer; // 0xa0
        u32 soundSlot; // 0xa4
        u32 unkA8;
        u32 unkAC;

        f32 unkB0; // runtime y position?
        f32 unkB4; // previous pos.y?
        DROPTYPE droptype; // 0xB8
        s32 refreshrate; // 0xBC;

        f32 unkC0;
        f32 unkC4;
        f32 unkC8;

        u8 unkCC[8]; // array of rooms

        f32 unkd4; // probably struct coord3d
        u32 unkD8;
        u32 unkDC;

        u32 age; //0xE0
        struct ObjectRecord* obj; // 0xE4;
        s32 unkE8;
    } Projectile;

    typedef struct Embedment {
        /*0x000*/ s32 flags;
        /*0x004*/ Mtxf matrix;
        /*0x044*/ struct Projectile *projectile;
    } Embedment;

    // Not exactly sure where this belongs or if it may even already have an existing struct
    typedef struct AttachmentChild {
        u8 pad00[0x01];
        u8 flags1;        // 0x01
        u8 pad02[0x16];
        f32 unk18;        // 0x18
    } AttachmentChild;

    // Not exactly sure where this belongs or if it may even already have an existing struct
    typedef struct AttachedObj {
        u8 pad00[0x10];
        AttachmentChild *child;   // 0x10
        Model *model;             // 0x14
        Mtxf transform;           // 0x18
        coord3d position;         // 0x58
    } AttachedObj;

    /**
     * Object (Prop Definition) Record holds common data such as pad and health.
     */
    typedef struct ObjectRecord
    {
        inherits    PropDefHeaderRecord;
        s16         obj; //canonical name, use with PROP_ enum eg PROP_ALARM1
        /* ID 0x6
            0000+ or 2710+ (10,000+) to use standard presets.
            -1 to -256 to set this object
                inside the previous object.(solo only)
            if control nibble 4x is set at 0xB,
            then this number matches the ID of a guard
        */
        s16         pad;
        /*0x8
            8x    indicates right-handed gun assignment
            4x    08 weapon does not provide ammunition when collected
            2x    indicates object in motion or special function is activated
            1x    indicates left-handed normal pickup or opposite alignment
            0x    indicates no control features set
            x8
            x4    (unknown) Jungle bushes
            x2    (unknown) pete grenade
            x1    indicates embedded crate or other object, creating a chain of boxes, for
            example      x0    indicates normal preset, or beginning/end of chain
            Doors:
            8x    open by default
            4x    area behind door is always visible (no blackouts for gates, lab doors, etc)
            2x    open backwards
            1x    same as 0 as far as I can tell
            x8    always open away from the player regardless what side you're on
            x4
            x2    player can't activate door (spawn block or 16 type activation)
            x1
            0x9:
            8x
            4x    immobile
            2x    (unknown) Silo DAT tape
            1x    uncollectable
            x8
            x4    allows object pickup (chr_name objects only)
            x2    invincibility
            x1
            0xA:
            8x    indicates contained within another object (forward or back # objects = preset value)
            4x    indicates object does not use normal presets but is assigned to guard #preset
            2x    (unknown) part of forced collectable objects
            1x    think this sets object to absolute position.  (similar to 2xxx type)
            x8    something to do with free-standing glass (glass walls)
            x4    (unknown) streets buildings/roadblocks
            x2    seems to align image to preset values for glass
            x1    force collisions (2xxx presets, mostly)
            0xB:
                0xxx presets:
                00    default, on ground
                x1    forced to ground
                x2    room upper limit, rotated y 90 degrees.  top faces direction, front faces up
                x4    room upper limit, upside-down
                x8    room upper limit, right side up
            2xxx presets:
                x1    normal placement
                x2    rotated y 90 degrees.  top faces direction, front faces up. (use on obj 68-6B)
                x4    upside-down
                x8    in-air
                1x    scale object to fit completely within preset bounds
                2x    x set to preset bounds
                4x    y set to preset bounds
                8x    z set to preset bounds
        */
        u32         flags;
        /*0xC:
            8x    force maximum explosion radius/disable detecting
                    player
            4x    autoturrets: reset to default, not preset position
            2x    no AI interaction
            1x    1-way lock (back)
            x8    1-way lock (front)
            x4
            x2    Objects (rockets, mines, etc) do not collide with object
            x1    don't load 4 player
            0xD:
            8x    don't load 3 player
            4x    don't load 2 player
            2x    immune to explosions (only gunfire damages object)
            1x    bulletproof
            x8    invisible! can't shoot, but can hit with rockets, bugs, etc.  not counted as a hit
            x4
            x2    (unknown) streets buildings
            x1
            0xE:
            8x    Can fire through object
            4x    immune to gunfire (Only explosives damage object)
            2x    Remove from game when destroyed (anything on top doesn't fall off!  Just Poof! gone)
            1x
            x8    only activate at close range
            x4
            x2    explode on contact with tank?
            x1    (unknown) jungle bush
            0xF:
            8x    don't load on 007
            4x    don't load on 00 agent
            2x    don't load on secret agent
            1x    don't load on agent
            x8    don't load multiplayer (difficulty = -1)
            x4    disable activation text
            x2    lightweight (previous: 2xxx drops to ground when destroyed)
            x1    used on stuff in egyptian, sevx
        */
        u32         flags2;
        PropRecord *prop;  /*0x10*/
        Model      *model; /*0x14*/
                           // mtx realrot;
#if 0
        void *runtime_MATRIX0; /*0x18*/
        void *runtime_MATRIX1; /*0x1c*/
        void *runtime_MATRIX2; /*0x20*/
        void *runtime_MATRIX3; /*0x14*/
        void *runtime_MATRIX4; /*0x28*/
        void *runtime_MATRIX5; /*0x2c*/
        void *runtime_MATRIX6; /*0x30*/
        void *runtime_MATRIX7; /*0x34*/
        void *runtime_MATRIX8; /*0x38*/
        void *runtime_MATRIX9; /*0x3c*/
        void *runtime_MATRIXA; /*0x40*/
        void *runtime_MATRIXB; /*0x44*/
        void *runtime_MATRIXC; /*0x48*/
        void *runtime_MATRIXD; /*0x4c*/
        void *runtime_MATRIXE; /*0x50*/
        void *runtime_MATRIXF; /*0x54*/
#endif
        Mtxf    mtx;         /* Hopefully this is 16 words long*/
        coord3d runtime_pos; /*0x58 - 0x60*/
        union
        {
            #if 0
            /*This union is a test but is less efficient than doing binary compare by hand eg runtimebitflags && REMOVED*/
            struct
            {
                bool _80000000     : 1;
                bool _40000000     : 1;
                bool _20000000     : 1;
                bool _10000000     : 1;
                bool _08000000     : 1;
                bool _04000000     : 1;
                bool _02000000     : 1;
                bool _01000000     : 1;
                bool _00800000     : 1;
                bool _00400000     : 1;
                bool _00200000     : 1;
                bool _00100000     : 1;
                bool _00080000     : 1;
                s32  owner         : 2; /*Owner 2bit (0-3)*/
                bool _00010000     : 1;
                bool _00008000     : 1;
                bool isActivated   : 1; /* activated*/
                bool _00002000     : 1;
                bool _00001000     : 1;
                bool _00000800     : 1;
                bool _00000400     : 1;
                bool isDestroyed   : 1; /* only set with disabled or destroyed doors    */
                bool hasBeenOpened : 1;
                bool isDeposited   : 1; /* depositted (thrown)  */
                bool _00000040     : 1;
                bool _00000020     : 1;
                bool _00000010     : 1;
                bool _00000008     : 1;
                bool remove        : 1; /* removes object when set   */
                bool _00000002     : 1;
                bool _00000001     : 1;
            } runtime_bitflag;
            #endif
            /*0x64*
                10000000
                00060000    owner (0-3); used to attribute kills to players
                00004000    activated
                00000200    only set with disabled or destroyed doors
                00000080    depositted (thrown)
                00000004    removes object when set
            */
            u32 runtime_bitflags;
        };
        collision_data *ptr_allocated_collisiondata_block;

        union {
            struct Projectile *projectile; // 0x6c
            struct Embedment *embedment; // 0x6c
        };

        f32             maxdamage; // 0x70
        f32             damage; // 0x74
        rgba_u8         shadecol; // 0x78
        rgba_u8         nextcol; // 0x7C
    } ObjectRecord;
    #define New_ObjectRecord(pad)                                                       \
        {                                                                               \
            New_PropDefHeaderRecord(3), 0, pad + 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xbadbee6c, 0, 1000, 0, 0,       \
                0, 0, 0, 0, 0, 0, 0                                                     \
        }
