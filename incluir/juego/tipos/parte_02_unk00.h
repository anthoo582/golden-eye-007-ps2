
        /**
         *  Opcode 7
         *  unused but referenced
         */
        typedef struct ModelRoData_Op07Record
        {
            struct ModelNode* unk00;     /*0x00*/
            struct ModelNode* unk04;     /*0x04*/

            // shares this structure with op05
            s32                       NumChildren; /*0x08*/
            struct ModelRoData_Child *Children;    /*0x0C*/
            struct Vertex            *Vertices;    /*0x10*/
            struct sImageTableEntry  *Images;      /*0x14*/
            u8                        Data[400];   /*0x18*/

            u16 unk1A8;      /*0x1A8*/
            u16 RwDataIndex; /*0x1AA*/
            void* BaseAddr;
        } ModelRoData_Op07Record;

        typedef struct ModelRwData_Op07Record
        {
            s32 index;
        } ModelRwData_Op07Record;

        /**
         *  Opcode 8
         *  Level of Detail Record
         *  The distance is calculated by the real-time software by using the distance
         *  from the eye-point to the LOD center found
         */
        typedef struct ModelRoData_LODRecord
        {
            f32        MinDistance; /*0x0 Switch in distance*/
            f32        MaxDistance; /*0x4 Switch out distance*/
            ModelNode *Affects;     /*0x8 Affects this node (Must be child)*/
            u16        RwDataIndex; /*0xC*/
            u16        reserved;    /*0xE padding*/
        } ModelRoData_LODRecord;

        typedef struct ModelRwData_LODRecord
        {
            bool visible;
        } ModelRwData_LODRecord;

        /**
         *  Opcode 9
         *  Binary Separating Plane
         *  BSPs allow you to model 3D databases with the Z buffer turned off.
         */
        typedef struct ModelRoData_BSPRecord
        {
            coord3d    Point;       /*0x0*/
            coord3d    Vector;      /*0xC*/
            ModelNode *leftChild;   /*0x18 back/first */
            ModelNode *rightChild;  /*0x1C front/last */
            s16        reserved;    /*0x20 padding or u32*/
            u16        RwDataIndex; /*0x22*/
        } ModelRoData_BSPRecord;

        typedef struct ModelRwData_BSPRecord
        {
            bool visible;
        } ModelRwData_BSPRecord;

        /**
         *  Opcode 10 0xA
         *  Box within which collisions are tested
         */
        typedef struct ModelRoData_BoundingBoxRecord
        {
            u32         ModelNumber; /*0x0*/
            struct bbox Bounds;      /*0x4*/
        } ModelRoData_BoundingBoxRecord;

        /**
         *  Opcode 11
         *  unused but referenced
         */
        typedef struct ModelRoData_Op11Record
        {
            union {
                coord3d pos;       /* 0x00 */
                u32 unk0c[16];     /* 0x00 */
            };

            f32 BoundingVolumeRadius; /* 0x40 */
            u16 RwDataIndex;          /* 0x44 */
            u16 unk46;                /* 0x46 */
            void *BaseAddr;           /* 0x48 */
        } ModelRoData_Op11Record;

        typedef struct ModelRwData_Op11Record
        {
            s16 unk00;
            s16 unk02;
        } ModelRwData_Op11Record;

        /**
         *  Opcode 12 0xC
         */
        typedef struct ModelRoData_GunfireRecord
        {
            coord3d Offset;      /*0x0*/
            coord3d Size;        /*0xC*/
            void *  Image;       /*0x18*/
            f32     Scale;       /*0x1c*/
            u16     RwDataIndex; /*0x20*/
            u16     reserved;    /*0x22 padding*/
            u32     BaseAddr;    /*0x24 padding*/
        } ModelRoData_GunfireRecord;

        typedef struct ModelRwData_GunfireRecord
        {
            s16 visible;
            u16 unk02;
        } ModelRwData_GunfireRecord;

        /**
         *  Opcode 13 0xD
         *  Draws a shadow under character only
         */
        typedef struct ModelRoData_ShadowRecord
        {
            coord2d pos;      /* 0x00 */
            coord2d size;     /* 0x08 */
            void *image;      /* 0x10 */

            union {           /* 0x14 */
                ModelRoData_HeaderRecord *Header;
                ModelNode *HeaderNode;
            };

            f32 Scale;        /* 0x18 */
            void *BaseAddr;   /* 0x1c */
        } ModelRoData_ShadowRecord;

        /**
         *  Opcode 14
         *  unused
         */
        typedef struct ModelRoData_Op14Record
        {
            coord3d pos;   /*0x0*/
            f32     Scale; /*0xC*/

        } ModelRoData_Op14Record;

        /**
         *  Opcode 15 0xF
         *  Database linkages use key table records.
         *  Linkage data consists of two different constructs: nodes and arcs.
         *  Nodes usually contain data pertaining to database entities such as
         *  degrees of freedom (DOFs).
         *  In addition, the nodes may represent modeling driver functions and code nodes.
         *  The arcs contain information on how all the nodes are connected to each other.
         *  The key value is used to represent a node, an arc, or a node name, if the
         *  node represents a database entity
         */
        typedef struct ModelRoData_InterlinkageRecord
        {
            coord3d pos;      /* 0x00 */
            coord3d pos2;     /* 0x0c */
            f32     Scale;    /* 0x18 */
        } ModelRoData_InterlinkageRecord;

        /**
         *  Opcode 16
         *  unused but referenced
         */
        typedef struct ModelNode_Op16Record
        {
            coord3d pos;     /* 0x00 */
            s16 nodeindex0c; /* 0x0c */
            s16 nodeindex0e; /* 0x0e */
            s16 nodeindex10; /* 0x10 */
            s16 unk12;       /* 0x12 */
            f32 Scale;       /* 0x14 */
        } ModelNode_Op16Record;

        /**
         *  Opcode 17
         */
        typedef struct ModelRoData_Op17Record
        {
            s32        hitpart;     /* 0x00 */
            f32        radiusSq;    /* 0x04 */
            coord3d    pos;         /* 0x08 */
            ModelNode *othernode;   /* 0x14 */
            f32        scale1;      /* 0x18 */
            f32        scale2;      /* 0x1c */
        } ModelRoData_Op17Record;

        typedef struct 
        {
            u8 pad0[0x8];
            struct 
            {
                coord3d pos;
                f32     radiusSq;
                coord3d rel;
                coord3d dir;
            } data;
        } ModelOp17MainStack;

        typedef struct 
        {
            struct 
            {
                coord3d axis;
                f32     scale;
            } axisAdjustment;
            u8 pad0[0x0c];
        } ModelOp17AxisStack;

        /**
         *  Opcode 18 0x12
         *  A switch node is a set of masks that controls the display of its children.
         *  The mask may inhibit the display of some, none, or all of the switch node
         *  children.
         */
        typedef struct ModelRoData_SwitchRecord
        {
            ModelNode *Controls;    /*0x0 Which node to display (Must be Child)*/
            u16        RwDataIndex; /*0x4*/
            u16        reserved;    /*0x6 padding*/
        } ModelRoData_SwitchRecord;

        typedef struct ModelRwData_SwitchRecord
        {
            bool visible;
        } ModelRwData_SwitchRecord;

        /**
         *  Opcode 19
         *  unused
         */

        /**
         *  Opcode 20
         *  unused
         */

        /**
         *  Opcode 21 0x15
         *  Simple Group used to position Cartridge ejection and held items
         */
        typedef struct ModelRoData_GroupSimpleRecord
        {
            coord3d Origin;               /*0x0*/
            s16     Group1;               /*0xC*/
            u16     Group2;               /*0xE*/
            f32     BoundingVolumeRadius; /*0x10*/
        } ModelRoData_GroupSimpleRecord;

        /**
         *  Opcode 22 0x16
         *  Primary Display List Only
         */
        typedef struct ModelRoData_DisplayListPrimaryRecord
        {
            s32     numVertices; /*0x0*/
            Vertex *Vertices;    /*0x4*/
            Gfx    *Primary;     /*0x8*/
            void   *BaseAddr;    /*0xC*/
        } ModelRoData_DisplayListPrimaryRecord;

        /**
         *  Opcode 23 0x17
         *  Head Placeholder for Random Heads
         */
        typedef struct ModelRoData_HeadPlaceholderRecord
        {
            u16 RwDataIndex;
        } ModelRoData_HeadPlaceholderRecord;

        typedef struct ModelRwData_HeadPlaceholderRecord
        {
            struct ModelFileHeader *ModelFileHeader;
            void *RwDatas;
        } ModelRwData_HeadPlaceholderRecord;

        /**
         *  Opcode 24 0x18
         *  Full Display List with Collision Table
         */
        typedef struct ModelRoData_DisplayList_CollisionRecord
        {
            Gfx     *Primary;              /*0x0*/
            Gfx     *Secondary;            /*0x4*/    // optional
            Vertex  *Vertices;             /*0x8*/
            s16      numVertices;          /*0xC*/
            s16      numCollisionVertices; /*0xE*/
            Vertex  *CollisionVertices;    /*0x10 Table of vertices with unique point in space (UV's and Colour are disregarded). */
            s16     *PointUsage;           /*0x14*/
            s16      ModelType;            /*0x18*/
            u16      RwDataIndex;          /*0x1A*/
            void    *BaseAddr;             /*0x1C*/

        } ModelRoData_DisplayList_CollisionRecord;

        typedef struct ModelRwData_DisplayList_CollisionRecord
        {
            Vertex *Vertices;
            Gfx *gdl;
        } ModelRwData_DisplayList_CollisionRecord;

        // placeholder struct when need to access offset but don't know type.
        struct ModelRwData_Raw
        {
            s32 unk00;
        };

    #pragma endregion Model Node OpCode Definitions

    /*
     * Handy Union for each type of RoData
     */
    union ModelRoData
    {
        struct ModelRoData_HeaderRecord Header;
        struct ModelRoData_GroupRecord Group;
        struct ModelRoData_DisplayListRecord DisplayList;
        struct ModelRoData_Op05Record Op05;
        struct ModelRoData_Op06Record Op06;
        struct ModelRoData_Op07Record Op07;
        struct ModelRoData_LODRecord LOD;
        struct ModelRoData_BSPRecord BSP;
        struct ModelRoData_BoundingBoxRecord BoundingBox;
        struct ModelRoData_Op11Record Op11;
        struct ModelRoData_GunfireRecord Gunfire;
        struct ModelRoData_ShadowRecord Shadow;
        struct ModelRoData_Op14Record Op14;
        struct ModelRoData_InterlinkageRecord Interlinkage;
        struct ModelNode_Op16Record Op16;
        struct ModelRoData_SwitchRecord Switch;
        struct ModelRoData_GroupSimpleRecord GroupSimple;
        struct ModelRoData_DisplayListPrimaryRecord DisplayListPrimary;
        struct ModelRoData_HeadPlaceholderRecord HeadPlaceholder;
        struct ModelRoData_DisplayList_CollisionRecord DisplayListCollisions;
    };

    /*
     * Handy Union for each type of RwData
     */
    union ModelRwData
    {
        struct ModelRwData_HeaderRecord Header;
        struct ModelRwData_DisplayListRecord DisplayList;
        struct ModelRwData_Op07Record Op07;
        struct ModelRwData_LODRecord LOD;
        struct ModelRwData_BSPRecord BSP;
        struct ModelRwData_Op11Record Op11;
        struct ModelRwData_GunfireRecord Gunfire;
        struct ModelRwData_SwitchRecord Switch;
        struct ModelRwData_HeadPlaceholderRecord HeadPlaceholder;
        struct ModelRwData_DisplayList_CollisionRecord DisplayListCollisions;
        struct ModelRwData_Raw Raw;
    };


#pragma endregion OpenFlight Records

    #pragma region Data Structures

        //21990 stuff below

        /*
         Defines which Node is the Joint and which matrices are applied to it.
         This Node (usualy a group) will move/rotate accordingly, however to animate
         vertices, remember to paint them with the same matrices.
         */
        typedef struct ModelJoint
        {
            u16 NodeType;
            u16 mtxA;
            u16 mtxB;
        } ModelJoint;

        /*
          This struct defines joint nodes and the matrices assosiated with them.
          There is Always at least 1 Joint used for positioning the object in-game
         */
        typedef struct ModelSkeleton
        {
            short       numjoints; //Always at least 1 (root)
            short       pad1;      //pad
            ModelJoint *Joints;
            short       SkeletonSize;
            short       pad2;
#ifdef DEBUG
            char      **JointNames;
#endif
        } ModelSkeleton;

        typedef struct ModelFileHeader
        {
            ModelNode         *RootNode;             //possibly this is "root data"
            ModelSkeleton     *Skeleton;
            /* This is a pointer to a variable length array of pointers to modelnodes, but the array is followed by an s16 array of part numbers.*/
            ModelNode        **Switches;
            s16                numSwitches;          // c Number of "05"s, these link to positions/switches Note: Does not reflect number actually used
            s16                numMatrices;          // Number of matrices used. (GE Name is LCase)
            f32                BoundingVolumeRadius; // 10 radius from model center to frustrum edge before culling.
            s16                numRecords;           // 14 used in runtime for number of records
            s16                numtextures;          // 16 Number of textures in table
            ModelFileTextures *Textures;             // 18 offset to texture table
#ifdef DEBUG
            char             **SwitchNames;
#endif
#if defined(VERSION_EU)
#else
            s32                isLoaded;
#endif
        } ModelFileHeader;

        typedef struct ItemModelFileRecord
        {
            ModelFileHeader *header;
            char            *filename;
            float            scale;
#ifdef DEBUG
            bool             isLoaded;
#endif
        } ItemModelFileRecord;

        typedef struct ChrModelFileRecord
        {
            ModelFileHeader *header;
            char            *filename;
            float            scale;
            float            pov;
            u8               isMale;
            u8               hasHead;
            u8               pad1;
            u8               pad2;
#ifdef DEBUG
            char           **SwitchNames;
#endif
        } ChrModelFileRecord;
        /*
        typedef struct GunModelFileRecord
        {
            ModelFileHeader     *Header;
            char                *Filename;
            s32                  HasNoModel;
            struct weapon_stats *Stats;
            u16                  WatchUpperTextID;
            u16                  WatchLowerTextID;
            coord3d              WatchPos;
            coord2d              WatchRot;
            u16                  WeaponOfChoiceTextID;
            u16                  WatchEquipmentTextID;
            coord3d              WatchRotationOrigin;
        } GunModelFileRecord;

        struct CartrigeModelFileRecord
        {
            ModelFileHeader *Header;
            char            *FileName;
        };
        */
        /*
         * Model Root Runtime Data (pos, heading, height etc)
         */
        struct modeldata_root
        {                    // type 0x01
            u16     unk00;   /*0*/
            u8      unk02;   /*2*/
            f32     ground;  /*4*/
            coord3d pos;     //8, 12, 16 - this is the right poition for this, but no idea what this node actually is (used in modelGetNodeRwData)
            f32     subroty; //14 angle - this also happens to fit best for getsubroty
            f32     unk18;   /*18*/
            u32     unk1c;   /*1c*/
            f32     unk20;   //20 angle
            coord3d unk24;
            f32     unk30; // angle copy of 20
            coord3d unk34;
            coord3d unk40; // "2" version of unk24
            coord3d unk4c; // "2" version of unk34
            f32     unk58;
            f32     unk5c;
        };

        /**
         * I beleve that "datas" is actually " struct modeldata_root" and that
         * unk1c is the model node data array
         */
        typedef struct Model
        {
            s16                unk00;      /*0x00*/   // objInit() indicates that unk00 is a s16...
            s16                rwdatalen;  /*0x01*/

            struct ChrRecord  *chr;   /*0x04*/
            ModelFileHeader   *obj;   /*0x08 GE Name confirmed*/

            /**
             * List of length model->obj->numMatrices dynamically allocated.
            */
            RenderPosView     *render_pos; /*0x0c*/
            union ModelRwData **datas; // array of pointers to modeldata structs /*0x10*/

            f32               scale;              /*0x14*/
            struct Model     *attachedto;         /*0x18*/
            ModelNode        *attachedto_objinst; /*0x1c*/

            // need `struct anim` definition from AI branch.
            ModelAnimation   *anim; /*0x20*/

            s8                gunhand; // used by ACT_STAND
            s8                unk25;
            s8                animlooping; /*0x26*/
            s8                unk27;

            f32               animframe1; /*0x28*/
            f32               unk2c;

            /**
             * Animation framea (per debug message)
             * Offset 0x30.
            */
            s16               framea;

            /**
             * Animation frameb (per debug message)
             * Offset 0x32.
            */
            s16               frameb;
            s32               unk34;
            s32               unk38;
            f32               endframe;

            f32               speed; /*0x40*/
            f32               newspeed; /*0x44*/
            f32               oldspeed; /*0x48*/
            f32               timespeed; /*0x4C*/
            f32               elapsespeed; /*0x50*/

            ModelAnimation   *anim2;

            f32               animframe2; /* 0x58*/
            f32               unk5c;

            /**
             * Animation frame2a (per debug message)
             * Offset 0x60.
            */
            s16               frame2a;

            /**
             * Animation frame2b (per debug message)
             * Offset 0x62.
            */
            s16               frame2b;

            s32               unk64;
            s32               unk68;
            f32               unk6c;
            // 0x70
            f32               speed2;
            f32               unk74;
            f32               unk78;
            f32               unk7c;
            // 0x80
            f32               unk80;

            /**
             * Related to "anim2", per debug message.
            */
            f32               unk84;

            f32               unk88;
            f32               unk8c;
            // 0x90
            f32               animloopframe; /*0x90*/
            f32               animloopmerge; /*0x94*/
            s32               animflipfunc; /*0x98*/
            s32               unk9c;
            // 0xa0
            s32               unka0; // This is likely a function pointer, see sub_GAME_7F06D490()
            f32               playspeed; // used by ACT_STAND in chrlv
            f32               animrate;
            f32               unkac;
            // 0xb0
            f32               unkb0;
            f32               unkb4;
            f32               anim_translation_scale; // used by ACT_ANIM in chrlv
        } Model;

        /*
        typedef struct headHat
        {
            float xoffset;
            float yoffset;
            float zoffset;
            float xsize;
            float ysize;
            float zsize;
        } headHat;*/
    #pragma endregion Data Structures

#pragma endregion ModelTypes


#pragma region Explosion Stuff

        typedef struct ExplosionDetailsRecord
        {
            s16 TypeID;
            s16 Seed[6];
        } ExplosionDetailsRecord;

        struct ExplosionDetailsRecordSeed
        {
            s16 seed[6];
        };

        typedef struct ExplosionDetailsRecordEuList
        {
            u8                                typeids[344];
            struct ExplosionDetailsRecordSeed seeds[105];
        } ExplosionDetailsRecordEuList;
#pragma endregion Explosion Stuff

#pragma region Hit Structures

    typedef struct HitThing {
        coord3d hitpos;     // 0x00
        coord3d normal;     // 0x0c

        Vertex *vtx0;       // 0x18
        Vertex *vtx1;       // 0x1c
        Vertex *vtx2;       // 0x20

        Gfx *tricmd;        // 0x24 - display-list command associated with hit triangle

        s16 unk28;          // 0x28
        s16 texturenum;     // 0x2a

        s16 tileformat;     // 0x2c
        s16 tilesize;       // 0x2e
    } HitThing;

    typedef struct BulletHit {
        f32 dist;                   // 0x00
        struct PropRecord *prop;    // 0x04
        s32 hitpart;                // 0x08
        struct ModelNode *node;     // 0x0c
        HitThing hit;               // 0x10, size 0x30
        s32 room;                   // 0x40
        struct ModelNode *unk44;    // 0x44
        struct Model *model;        // 0x48
        s32 countsAsPenetration;    // 0x4c
    } BulletHit;

    typedef struct ShotData {
        coord3d viewOrigin;         // 0x00
        coord3d viewDir;            // 0x0c
        ITEM_IDS weapon;            // 0x18
        coord3d gunpos;             // 0x1c
        coord3d dir;                // 0x28
        f32 maxdist;                // 0x34
        BulletHit hits[10];         // 0x38
    } ShotData;

    typedef struct ModelHitEntry {
        struct Model *model;                  /* 0x00 */
        struct ModelNode *rootnode;           /* 0x04 */
        f32 sortvalue;                        /* 0x08 */
        struct ModelHitEntry *next;           /* 0x0c */
        struct ModelHitEntry *prev;           /* 0x10 */
    } ModelHitEntry;

#pragma endregion Hit Structures

#pragma region PadAndPaths
    /**
     * Pads hold a location in space and are tied to a specified Stand Tile.
     * Other attributes include its rotation and normal.
     */
    typedef struct PadRecord /*0x2c (44) long confirmed*/
    {
        coord3d    pos;   /*0x00*/
        coord3d    up;    /*0x0c*/
        coord3d    look;  /*0x18*/
        char      *plink; /*0x24 canonical name */
        StandTile *stan;  /*0x28 canonical name */
    } PadRecord;

    /**
     * Bound Pads hold an extra Bounding Box which any prop assigned will try to
     * fill (non-uniform scaling).
     */
    typedef struct BoundPadRecord /*0x44 (68) long confirmed*/
    {
        //inherits PadRecord; /*0x00 confirmed*/
        coord3d    pos;       /*0x00*/
        coord3d    up;        /*0x0c*/
        coord3d    look;      /*0x18*/
        char *     plink;     /*0x24 canonical name */
        StandTile *stan;      /*0x28 canonical name */
        //temporary fix for no inheritance support by glibtools
        bbox     bbox;      /*0x2c - 0x40 confirmed*/
    } BoundPadRecord;


    /**
     //##Paths
      Paths are formed by connecting several pads together in 3 tables.
      The first table is the waypoint node table which lists the pad used, and
      the subset group the waypoint belongs to.

      Next is the waygroup table which lists the IDs of the waypoints that
      belong to each group. waypoints are grouped into subsets to reduce
      calculations on large numbers of nodes.

      Finally is the Path table which again lists all the waypoints used in
      the path and gives the path an ID. Paths do not contribute to pathfinding.

      Possible Graph Algorithm used A*
     */


    /**
     * The waypoint table lists the pad used, and the group the waypoint
     * belongs to as well as any connected waypoints.
     */
    typedef struct waypoint
    {
        s32  padID;      // Pad ID to anchor waypoint to.
        s32 *neighbours; // Array of neighbouring (connected) waypoint IDs (ending in -1)
        s32  groupNum;   // index entry in the waygroup table that contains this path entry
        s32  dist;       // Initialise to 0, used by engine for pathfinding Heuristics between waypoints within a set.
    } waypoint;


    /**
     * The Subset waygroup table which lists the IDs of the waypoints that
     * belong to each group as well as any connected groups
     */
    typedef struct waygroup
    {
        s32 *neighbours; // Array of neighbouring (connected) waygroup IDs (ending in -1)
        s32 *waypoints;  // Array of waypoint IDs (ending in -1)
        s32  dist;       // Initialise to 0, used by engine for pathfinding Heuristics between sets
    } waygroup;


    /**
     * Path for guard to patrol (loop) or get from A to B (linear)
     */
    typedef struct PathRecord
    {
        s32 *waypoints; // array of waypoint IDs in path (ending in -1)
        u8   ID;        // path ID
        u8   isLoop;    // 0x05 Path loops
        u16  len;       /*0x06 unused*/
    } PathRecord;


    //path finder
    struct waydata
    {
        /**
         * player.act_gopos.waydata starts at 0x5c.
        */

        s8      mode; /*0x00 */

        // next mode?
        s8      unk01; /*0x01 */

        /**
         * Related to pos field.
         * Set/unset flag?
         * Offset 0x2.
        */
        s8      unk02;

        /**
         * Related to pos_copy field.
         * Set/unset flag?
         * Offset 0x3.
        */
        s8      unk03;

        coord3d pos; /*0x04 */

        // from PD - unverified/unmatched
        coord3d pos2; /*0x10 */

        coord3d pos3; /*0x1c */

        // from PD - unverified/unmatched
        s32     age; /*0x28 */

        // from PD - unverified/unmatched
        coord3d pos_copy; /*0x2c */

        // These are the distances between the current waypoint and the previous
        // when using cheap mode.
        // from PD - unverified/unmatched
        f32     segdistdone; /*0x38 */

        // from PD - unverified/unmatched
        f32     segdisttotal; /*0x3c */
    };


#pragma endregion PadAndPaths

#pragma region ACT_TYPES

    struct act_init
    {
        int padding[30];
    };

    struct act_stand
    {
        s32 prestand;          /*0x2c*/
        s32 face_entitytype; /*0x30*/
        s32 face_entityid;   /*0x34*/
        s32 reaim;          /*0x38*/
        s32 turning;          /*0x3c*/
        u32 checkfacingwall;          /*0x40*/
        s32 wallcount;          /*0x44*/
        f32 mergetime;          /*0x48*/
        s8  face_target;     /*0x4c*/
    };

    struct act_kneel
    {
        int padding[30];
    };

    struct act_anim
    {
        u32 unk02c;     /*0x2c*/
        u32 holdLastFrame;      /*0x30*/
        u32 playSfx;     /*0x34*/
        u32 idleOnEnd;     /*0x38*/
        u32 noTranslate;     /*0x3c*/
        u8  unk040;     /*0x40*/
        u8  unk041;     /*0x41*/
        u16 unk042;     /*0x42*/
        u16 unk044;     /*0x44*/
        u16 unk046;     /*0x46*/
        s16 animnum;    /*0x48*/
        u8  flip;       /*0x4a*/
        f32 startframe; /*0x4c*/
        f32 endframe;   /*0x50*/
        f32 unk054;     /*0x54*/
        f32 unk058;     /*0x58*/
    };

    struct act_die
    {
        s32     notifychrindex;                 /*0x2c*/
        f32     thudframe1;                     /*0x30*/
        f32     thudframe2;                     /*0x34*/
        f32     timeextra; /* name from PD */   /*0x38*/
        f32     elapseextra; /* name from PD */ /*0x3c*/
        coord3d extraspeed; /* name from PD */  /*0x40*/
        s16     drcarollimagedelay;             /*0x4c*/
    };

    struct act_dead
    {
        bool allowfade;      /*0x2c*/
        bool allowreap;      /*0x30*/
        s32  reaptimer;      /*0x34*/
        s32  fadetimer;      /*0x38*/
        s32  notifychrindex; /*0x3c*/
    };

    struct act_argh
    {
        s32 notifychrindex; /*0x2c*/
        s32 unk30;
    };

    struct act_preargh
    {
        coord3d pos;    /*0x2c vec*/
        f32     unk038; /*0x38 relshotangle*/
        s32     unk03c; /*0x3c hitpart*/
        s32     unk040; /*0x40 weaponid*/
        u32     unk044; /*0x44*/
    };

    struct act_attack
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

        /**
         * attack type is the target flag used by the AI fire at target commands.
         * chr offset 0x4c.
         */
        u32                                   attacktype;
        u32                                   entityid; /*0x50*/
        u32                                   unk54;    /*0x54*/

        s32                                   type_of_motion; /*0x58 reaim*/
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

    struct act_attackwalk
    {
        u32                                   unk02c;        /*0x2c*/
        s32                                   clock_timer30; /*0x30*/
        s32                                   clock_timer34; /*0x34*/
        u32                                   unk038;        /*0x38*/
        struct weapon_firing_animation_table *animfloats;    /*0x3c*/
        s32                                   timer40;       /*0x40*/

        s32                                   unk044; /*0x44*/

        s8                                    unk48[2]; /*0x48*/
        s8                                    unk4a[2]; /*0x48*/

        s8                                    unk4C[2]; /*0x4c*/
        u8                                    flip;     /*0x4e*/
        s8                                    unk4f;

        s32                                   unk50;
        f32                                   speed;

        u32                                   unk58;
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
