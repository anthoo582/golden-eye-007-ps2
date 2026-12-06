/*
 * Notes:
 * Hacky structures allows coords/rgb etc to be accessed using
 * coord->x, coord->y and coord->z, but also as
 * coord->AsArray[0], coord->AsArray[1] and coord->AsArray[2] or
 * u32 rgba = rgba.AsInteger
 *
 * In some places code only matches when using the float array.
 * Resources of the time including SDK use array.
 * Sometimes its nice to be verbose and see the structures instead of
 * random arrays or conglomerate integers.
 *
 * While typedefs are used to avoid typing "struct" and to help intellisence
 * they are not foolproof.
 * Using structs before they are declaired need to have the struct keyword or
 * be re-ordered.
 *
 * Structs that "inherit" other structs can use the syntax
 *     struct A {int adef};
 *     struct B {inherits A; int extra};
 *
 * using adef from B is as simple as calling B->adef, no need for sub-structs anymore
 */
#ifndef _BONDTYPES_H_
#define _BONDTYPES_H_
#include <ultra64.h>
#include "juego/constantes.h"
#include "audio/efectos_sonido.h"

        /**
 * Syntax Sugar for clarification of intent
 * Inheritance allows child structs to directly use parent elements
 * without sub-struct style calls
 *     obj->type and wep->base.type becomes simply
 *     obj->type and wep->type (wep inherits obj)
 * Usage:
 * Define the first entry to the inheriting struct as "inherits xxx"
 * to inherit all elements of xxx
 */
#define inherits struct

/*
 * Use of int is faster than char (1 less instruction)
 * If Sepertion of OS from Game means that it is undesirable to edit this file
 * then move bool to bondtypes.h
 */
typedef s32 bool; /* Boolean (TRUE/FALSE) */

// forward declare for inherit structures
typedef u32 romptr_t;
struct object_standard;
struct ChrRecord;
struct PropRecord;
struct ObjectRecord;
struct WeaponObjRecord;
struct WeaponObjRecordExtended;
union ModelRoData;

/**
 * The following region deals with various AI structures that can be applied to
 * the AI bytestream
 */
#pragma region AI

typedef struct AIRecord
{
    u8 cmd;
    u8 val[];
} AIRecord;
typedef struct AIRecord1
{
    u8 cmd;
    u8 val;
} AIRecord1;
typedef struct AIRecord1s
{
    u8 cmd;
    s8 val;
} AIRecord1s;

typedef struct AIListRecord
{
    AIRecord *ailist;
    int       ID;
} AIListRecord;

#pragma endregion AI

/**
 * This region contains all geometry related structures (points colours and volumes)
 */
#pragma region geometry
/*
    Float version of a graphics matrix, which has higher precision than an Mtx.
    Matrices are stored as Mtxfs then converted to an Mtx when passed to the GPU.
    Mtxs use a union and a long long int to force alignments. Mtxfs are not
    aligned but still use the union for consistency with Mtx.
*/
typedef union
{
    f32 m[4][4];
    s32 unused;
} Mtxf;

typedef union
{
    Mtxf pos;
    s32 view[4][4];
} RenderPosView;

    #pragma region colour

    typedef struct rgba_u8
    {
        union
        {
            struct
            {
                u8 r;
                u8 g;
                u8 b;
                u8 a;
            };
            u8  rgba[4];
            u32 word; //added to match
        };
    } rgba_u8;

    typedef struct rgba_16
    {
        union
        {
            struct
            {
                u16 r : 5;
                u16 g : 5;
                u16 b : 5;
                u16 a : 1;
            };
            u16 AsInteger;
        };
    } rgba_16;

    typedef struct rgba_f32
    {
        union
        {
            struct
            {
                f32 r;
                f32 g;
                f32 b;
                f32 a;
            };
            f32 rgba[4];
        };
    } rgba_f32;
    typedef struct rgb_s32
    {
        union
        {
            struct
            {
                s32 r;
                s32 g;
                s32 b;
            };
            s32 rgb[3];
        };
    } rgb_s32;
    typedef struct rgba_s32
    {
        union
        {
            struct
            {
                s32 r;
                s32 g;
                s32 b;
                s32 a;
            };
            s32 rgba[4];
        };
    } rgba_s32;

    #pragma endregion
    #pragma region coordinates

    /**
     2D Co-ordinate.
     Use either Z OR Y not both
     */
    typedef struct coord2d
    {
        union
        {
            struct
            {
                f32 x;
                f32 y;
            };
            f32 f[2];
        };
    } coord2d;

    /**
     2D Vector.
     Use either Z OR Y not both
     */
    typedef coord2d vec2;

    /**
     2D Co-ordinate.
     Use either Z OR Y not both
     */
    typedef struct point2d
    {
        union
        {
            struct
            {
                s32 x;
                s32 y;
            };
            s32 p[2];
        };
    } point2d;

    typedef struct coord3d
    {
        union
        {
            struct
            {
                f32 x;
                f32 y;
                f32 z;
            };
            f32 f[3];
        };
    } coord3d;
#define New_Coord3d(...) New_Coord3d_completo(__VA_ARGS__,,,)
#define New_Coord3d_completo(x, y, z, ...)            \
    {                                   \
        IF_ELSE(IS_EMPTY(x))            \
        (0)(x),                         \
            IF_ELSE(IS_EMPTY(y))(0)(y), \
            IF_ELSE(IS_EMPTY(z))(0)(z)  \
    }
    typedef coord3d vec3d; //canononical name
#define New_Vector(...) New_Vector_completo(__VA_ARGS__,,,)
#define New_Vector_completo(x, y, z, ...)        \
    {                              \
        IF_ELSE(IS_EMPTY(x))(0)(x),\
        IF_ELSE(IS_EMPTY(y))(0)(y),\
        IF_ELSE(IS_EMPTY(z))(0)(z) \
    }

    /**
     16bit Co-Ordinate used for Integer co-ordinates eg, pumping straight to RSP.
     */
    typedef struct coord16
    {
        union
        {
            struct
            {
                s16 x;
                s16 y;
                s16 z;
            };
            s16 AsArray[3];
        };
    } coord16;

    #pragma endregion

    // Used for rendering watch menu
    struct WatchVertex {
        struct coord16 coord1;
        struct coord16 coord2;
        struct rgba_u8 color;
    };

    // Buffer defined on player struct, used
    // to render rectangles in bottom of watch menu.
    // Vertex order:
    // upper left
    // lower left
    // upper right
    // lower right
    struct WatchRectangle {
        struct WatchVertex vtx[4];
    };

    #pragma region volumes and areas

    typedef struct bbox2d
    {
        union
        {
            struct
            {
                coord2d min;
                coord2d max;
            };
            f32 f[2][2];
        };
    } bbox2d;

    typedef struct bbox
    {
        union
        {
            struct
            {
                float xmin;
                float xmax;
                float ymin;
                float ymax;
                float zmin;
                float zmax;
            };
            struct
            {
                coord3d min;
                coord3d max;
            };
            f32 f[3][2];
            f32 AsArray[6];
        };
    } bbox;

    typedef struct view4s32
    {
        union
        {
            struct
            {
                s32 left;
                s32 top;
                s32 width;
                s32 height;
            };
            s32 v[4];
            f32 f[4];
        };
    }Vew4s32;

    typedef struct view4f
    {
        union
        {
            struct
            {
                f32 left;
                f32 top;
                f32 width;
                f32 height;
            };
            s32 v[4];
            f32 f[4];
        };
    }view4f;

    typedef struct rect4f
    {
        union
        {
            struct coord2d points[4];
            f32            f[8];
        };
    }rect4f;

    struct rectbbox
    {
        f32 left;
        f32 up;
        f32 right;
        f32 down;
    };
    #pragma endregion
#pragma endregion

#pragma region Stand Tiles

    /* They appear to have performed the bit field work themselves here,
        but we provide the members for clarity - it should be unused I believe.
        (I agree if match, I was thinking about other such scenarios too -Trevor)
        seen lh, not lhu. Also seen with an explicit unnecessary '& 0xF'
     */
    typedef struct StandTilePoint
    {
        inherits coord16; //points for tile
        u16 link; //link to another tile
    } StandTilePoint;
    /*
    unused struct for clarity of intent
    */
    /* En el EE los campos de bits se reparten desde el bit bajo: se declaran al reves para que
     * coincidan con las lecturas de half (special en los bits 15..12, como en la N64). */
    typedef struct StandTileHeaderMid
    {
#ifdef TARGET_PS2
        u16 b       : 4;
        u16 g       : 4;
        u16 r       : 4;
        u16 special : 4;
#else
        u16 special : 4;// 0=normal 1=kneeling 3=ladder
        u16 r       : 4;
        u16 g       : 4;
        u16 b       : 4;
#endif
    } StandTileHeaderMid;

    typedef struct StandTileHeaderTail
    {
#ifdef TARGET_PS2
        s16 headerE    : 4;
        s16 headerD    : 4;
        s16 headerC    : 4;
        s16 pointCount : 4;
#else
        s16 pointCount : 4; // seen lh, not lhu. Also seen with an explicit unnecessary '& 0xF'
        // Indices of the most extreme points (the resulting triangle should encompass _MOST_ of the tile)
        s16 headerC    : 4;
        s16 headerD    : 4;
        s16 headerE    : 4;
#endif
    } StandTileHeaderTail;

    typedef struct StandTile
    {
        /* u16 ID;         // Decimal
        u16 GroupID : 4;   // a1,a2,a3...z5,z6,z7
        u16 RoomID : 4;    // compared to 0xFF, not -1 in a function. Seen LBUs.
        */
        u32 id : 24;

        u8  room; // compared to 0xFF, not -1 in a function. Seen LBUs.

        union
        {
            StandTileHeaderMid headerMid;
            s16                half;
        } mid;

        /* 0x06 */
        // They appear to have performed the bit field work themselves here,
        //   but we provide the StandTileHeaderTail member for clarity - it should be unused I believe.
        union
        {
            StandTileHeaderTail hdrTail;
            s16                 half;
        } tail;

        /* 0x08 */
        StandTilePoint points[];
    } StandTile;

    typedef struct StandFilePoint
    {
        u16 x;
        u16 y;
        u16 z;
        u16 link;
    } StandFilePoint;

    typedef struct StandFileTile
    {
        u32 id : 24;
        //u8 name2;
        u8  room; // compared to 0xFF, not -1 in a function. Seen LBUs.
        union
        {
            StandTileHeaderMid headerMid;
            s16                half;
        } mid;

        /* 0x06 */
        // They appear to have performed the bit field work themselves here,
        //   but we provide the StandTileHeaderTail member for clarity - it should be unused I believe.
        union
        {
            StandTileHeaderTail hdrTail;
            s16                 half;
        } tail;

        /* 0x08 */
        //hack remove for compiling stan files
        //struct StandTilePoint points[1];
    } StandFileTile;

    typedef struct StandFileHeader
    {
        void *     unk1;
        StandTile *firstTile;
        u8         unk2[];
    } StandFileHeader;

    // May be internal only, nice here.
    struct StandTileWalkCallbackRecord
    {
        s32 *roomBuf;
        s32  count;
        s32  bufMax;
        s32  lastRoom;
    };
    typedef void (*standTileWalkCallback_t)(struct StandTile *, struct StandTile *, struct StandTileWalkCallbackRecord *);

    /* Ocupa 0x40 bytes: stanTileDistanceRelated limpia PALABRAS_REGISTRO_LOCUS palabras. */
    struct StandTileLocusCallbackRecord
    {
        s32 *rooms;         /* 0x00 */
        s32 count;          /* 0x04 */
        s32 bufMax;         /* 0x08 */
        s32 nearEdgeCount;  /* 0x0c */
        s32 resto[PALABRAS_REGISTRO_LOCUS - 4]; /* 0x10 */
    };

    typedef struct StandFileFooter
    {
        char  strictstring[8];
        void *unk3;
        void *unk4;
        void *unk5;
        void *unk6;
    } StandFileFooter;

    typedef s32 (*standTileLocusCallback_A_t)(struct StandTile *, struct StandTileLocusCallbackRecord *);
    typedef s32 (*standTileLocusCallback_B_t)(StandTile *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, struct StandTileLocusCallbackRecord *arg5);
    typedef s32 (*standTileLocusCallback_C_t)(struct StandTile **, s32, struct StandTileLocusCallbackRecord *);

    typedef s32 (*tilePredicate_t)(struct StandTile *);

    /* Beta definitions, to allow citadel stan in .c file to build into .bin */

    typedef struct BetaStandFilePoint
    {
        inherits coord3d;
        u32 link;
    } BetaStandFilePoint;

    typedef struct BetaStandTileHeaderTail
    {
        u8 pointCount;
        u8 headerC;
        u8 headerD;
        u8 headerE;
    } BetaStandTileHeaderTail;

    typedef struct BetaStandTile
    {
        const char               *id;
        StandTileHeaderMid        headerMid;
        u16                       betaUnknown;
        BetaStandTileHeaderTail   hdrTail;
        struct BetaStandFilePoint points[];
    } BetaStandTile;

#pragma endregion

//Animation controller located in initobjects.h
#pragma region AnimationStuff

    typedef struct AnimTable2
    {
        int  a;
        char b;
    } AnimTable2;

    typedef struct ModelAnimBitField {
        u16 bitOffset;
        u8 bitCount;
        u8 padding;
        u16 valueOffset;
    } ModelAnimBitField;

    typedef struct ModelAnimRootMotionChannel
    {
        u16 bitOffset;
        u8 bitCount;
        u8 padding;
        u16 valueOffset;
    } ModelAnimRootMotionChannel;

    typedef struct ModelAnimation
    {
        s32 address;
        u16 unk04; // number of frames in the animation
        u8 unk06;
        u8 unk07; // bit 0 is a loop flag: 0 means freeze anim at end, 1 means loop anim
        ModelAnimBitField *bitDescriptors; // 0x08
        u16 unk0C;
        u16 unk0E;
        u8  *bitStream; // 0x10
        s32 unk14;
        s32 unk18;
        s32 unk1c;
        s32 unk20;
        s32 unk24;
        s32 unk28;
        s32 unk2c;
        s32 unk30;
        s32 unk34;
        s32 unk38;
        s32 unk3c; // end frame
    } ModelAnimation;

    struct object_animation_controller
    {
        void *ptranimation;        // 0x00
        u16   offsettocurcmd;      // 0x04
        u16   waitcounter;         // 0x06
        u32   imagenum;            // 0x08
        f32   rotation;            // 0x0C
        f32   curzoomx;            // 0x10
        f32   startzoomx;          // 0x14
        f32   zoomxtimer;          // 0x18
        f32   initialzoomx;        // 0x1C
        f32   finalzoomx;          // 0x20
        f32   curzoomy;            // 0x24
        f32   startzoomy;          // 0x28
        f32   zoomytimer;          // 0x2C
        f32   initialzoomy;        // 0x30
        f32   finalzoomy;          // 0x34
        f32   curhorizontalpos;    // 0x38
        f32   starthorscroll;      // 0x3C
        f32   horscrolltimer;      // 0x40
        f32   horinitpos;          // 0x44
        f32   horfinalpos;         // 0x48
        f32   curverpos;           // 0x4C
        f32   startverscroll;      // 0x50
        f32   verscrolltimer;      // 0x54
        f32   verinitpos;          // 0x58
        f32   verfinalpos;         // 0x5C
        u8    curredcomponant;     // 0x60
        u8    initredcomponant;    // 0x61
        u8    finalredcomponant;   // 0x62
        u8    curgreencomponant;   // 0x63
        u8    initgreencomponant;  // 0x64
        u8    finalgreencomponant; // 0x65
        u8    curbluecomponant;    // 0x66
        u8    initbluecomponant;   // 0x67
        u8    finalbluecomponant;  // 0x68
        u8    curalphacomponant;   // 0x69
        u8    initalphacomponant;  // 0x6A
        u8    finalalphacomponant; // 0x6B
        f32   startcolorshift;     // 0x6C
        f32   colorshifttimer;     // 0x70
    };

#pragma endregion AnimationStuff

#pragma region ModelTypes

    /**
     * Taken from PD, unsure that all of the fields line up
     */
    typedef struct ModelRenderData
    {
        Mtxf   *basemtx;        /*0x00*/ // Canonical name. See instcalcmatrices in model.c.
        bool    zbufferenabled; /*0x04*/
        u32     flags;          /*0x08*/
        Gfx    *gdl;            /*0x0c*/

        Mtxf   *mtxlist;        /*0x10*/ // Canonical name. See instcalcmatrices in model.c.
        u32     unk14;          /*0x14*/
        u32     unk18;          /*0x18*/
        u32     unk1c;          /*0x1c*/

        u32     unk20;          /*0x20*/
        u32     unk24;          /*0x24*/
        u32     unk28;          /*0x28*/
        u32     unk2c;          /*0x2c*/

        s32     PropType;       /*0x30*/
        rgba_u8 envcolour;      /*0x34*/
        rgba_u8 fogcolour;      /*0x38*/
        u32     cullmode;       /*0x3c*/
    } ModelRenderData;

    /**
     * Binary compatible with gbi Vtx but more verbose and  with "collision"
     * information in place of "flags" for use in Openflight Records below
     */
    typedef struct Vertex
    {
        coord16 coord;

        s16 index; /* 0x6 Collisions Only - points to vertex */

        union
        {
            struct
            {
                s16 s; /* 0x8 */
                s16 t; /* 0xa */
            };

            struct Vertex *LinkedTo;

            /* Collision vertices only: points to related model node. */
            void *CollisionRelatedNode; /* 0x8 */
        };

        union
        {
            struct
            {
                u8 r; /* 0xc */
                u8 g; /* 0xd */
                u8 b; /* 0xe */
                u8 a; /* 0xf */
            };

            struct
            {
                u8 nx; /* 0xc */
                u8 ny; /* 0xd */
                u8 nz; /* 0xe */
                u8 nflag; /* 0xf */
            };

            struct
            {
                s16 CollisionRelatedIndex; /* 0xc */
                s16 CollisionReserved;     /* 0xe */
            };
        };
    } Vertex;

    #pragma region OpenFlight Records
    /*
     The following structures are derived from the MultiGen OpenFlight binary data
     format for use in GE/PD.
     Databases in this format can be created and edited using PerfectGold

     The format supports variable levels of detail, degrees of freedom, instancing
     (both within a file and to external files), animation sequences, bounding
     volumes (box for collision, sphere for culling), shadows, and several other
     features.

     The OpenFlight database hierarchy allows the visual database to be organized
     in logical groupings and is designed to facilitate real-time functions such
     as level of detail switching and instancing. The OpenFlight database is
     organized in a tree structure. Each node (or bead) of the tree can point down
     and/or across (see Figure 1-1).

     Header: There is one header record per file. It is always the first record in
     the file and represents the top of the database hierarchy and tree structure.
     The header always points down to a group.

     Group: A group node is used to organize a logical subset of a database.
     MultiGen allows groups to be manipulated (translated, rotated, scaled, etc.)
     as a single entity. Groups can point down and across to other groups, level
     of detail nodes, or objects.

     Level of Detail: A level of detail (LOD) node is similar to a group, but
     serves as a switch to turn the display of everything below it on or off based
     on range (the switch in/switch out distance and center location).

     Switch: A switch node is a more general case of an LOD node. It allows the
     selection of multiple children by invoking a selector mask.

     Object: An object node contains a logical collection of polygons. An object
     can point across to another object, group or LOD.

     Bounding Volume: A Bounding Volume can be used by the real-time software to
     determine if a particular group is in view. The (optional) bounding volume
     opcode records are placed immediately after the group record and include the
     extents created by instancing and replication. A bounding volume can be
     either a box, a sphere, or a cylinder. Each group node can have only one
     bounding volume.

     Pointers:
     Pointers are offsets relative to model root.
     eg, the first child of the model has an offset of
    */

    typedef struct ModelFileTextures
    {
        u32 TextureID;
        u8  Width;
        u8  Height;
        u8  MipMapTiles;
        u8  Type;
        u8  RenderDepth; /*use G_IM_SIZ_ Note: CI uses 16bit*/
        u8  sflags;      /*use G_TX_*/
        u8  tflags;      /*use G_TX_*/

    } ModelFileTextures;

    /*
     This defines each row of the Node Table
     */
    typedef struct ModelNode
    {
        //u8 UseAdditionalMatrices; //1 = group use MatrixID1 also. not actually used
        u16                  Opcode; /*0x00*/
        union ModelRoData    *Data;   /*0x04 Node Data*/
        struct ModelNode     *Parent; /*0x08*/
        struct ModelNode     *Next;   /*0x0c*/
        struct ModelNode     *Prev;   /*0x10*/
        struct ModelNode     *Child;  /*0x14*/
    } ModelNode;

    #pragma region Model Node OpCode Definitions

        /*
         * These are some extra RoData structs that are used by Op07 (and presumably Op05)
         * Not sure how these fit in with the rest, they appear to be separate
         */

        typedef struct ModelRoData_Child
        {
            u8   NumEntries; /*0x00*/
            u8   unk01;      /*0x01*/
            u16  unk02;      /*0x02*/
            u8  *unk04;      /*0x04*/
        } ModelRoData_Child;

        typedef struct ModelRoData_Child_Vtx
        {
            u8  Type;     /*0x00*/
            u8  unk01;    /*0x01*/
            u16 VtxIndex; /*0x02*/
        } ModelRoData_Child_Vtx;

        typedef struct ModelRoData_Child_Tri
        {
            u8 Type;      /*0x00*/
            u8 VtxIndex1; /*0x01*/
            u8 VtxIndex2; /*0x02*/
            u8 VtxIndex3; /*0x03*/
        } ModelRoData_Child_Tri;

        typedef struct ModelRoData_Child_Image
        {
            u8 Type;       /*0x00*/
            u8 ImageIndex; /*0x01*/
        } ModelRoData_Child_Image;

    #pragma endregion

    #pragma region Model Node OpCode Definitions

        /**
         *  Opcode 1
         *  The header record is found at the beginning of the database file.
         *  Used on Character Bodies Only
         */
        typedef struct ModelRoData_HeaderRecord
        {
            u16 AnimPart;    /* 0x00 */
            s16 MatrixIndex; /* 0x02 */
            union {                                       
                struct ModelRoData_GroupRecord *FirstGroup;  /* 0x04 */ /*0x4 First group in tree*/
                ModelNode *FirstGroupNode;
            }; 

            union
            {
                struct
                {
                    u16 Group1;      /*0x8*/
                    u16 Group2;      /*0xA*/
                };
                f32 GroupsAsF32; /*0x8*/
            };

            u16 RwDataIndex; /*0xC*/
            u16 reserved;    /*0xE padding*/
        } ModelRoData_HeaderRecord;

        typedef struct ModelRwData_HeaderRecord
        {
            s8 unk00;
            s8 unk01;
            s8 unk02;
            f32 ground;
            coord3d pos;
            f32 unk14; // angle
            f32 unk18;
            f32 unk1c;
            f32 unk20; // angle
            coord3d unk24;
            f32 unk30; // angle
            coord3d unk34;
            coord3d unk40; // "2" version of unk24
            coord3d unk4c; // "2" version of unk34
            f32 unk58;
            f32 unk5c;
        } ModelRwData_HeaderRecord;

        /**
         * Opcode 2
         * Positions Child nodes reletivly.
         * Used for character joints with assosiated Matrices
         *
         * Group flags are available to the real-time software as follows:
         * The animation flags specify that the nodes directly below the group are an
         * animation sequence, each node being one frame of the sequence.
         * The special effects IDs are normally zero, but can be set to support an
         * application program's interpretation of the data.
         * The group's relative priority specifies a fixed ordering of the object
         * relative to the other groups at this level.
         * Since MultiGen sorts based on this field before saving the database, it can
         * be ignored by the real-time software.
         */
        typedef struct ModelRoData_GroupRecord
        {
            coord3d                       Origin;               /*0x0*/
            u16                           JointID;              /*0xC*/
            union {
                s16 MatrixIDs[3]; /*0xE*/
                struct {
                    s16 MatrixID0; /*0xE*/
                    s16 MatrixID1; /*0x10*/
                    s16 MatrixID2; /*0x12 never used*/
                };
            };
            union {                                             /*0x14*/
                struct ModelRoData_GroupRecord *ChildGroup;
                ModelNode *ChildGroupNode;
            }; 
            f32                           BoundingVolumeRadius; /*0x18*/
        } ModelRoData_GroupRecord;

        /**
         *  Opcode 3
         *  unused
         */

        /**
         *  Opcode 4
         *  Collisionless Display List used primarely for guns
         */
        typedef struct ModelRoData_DisplayListRecord
        {
            Gfx    *Primary;           /*0x0*/
            Gfx    *Secondary;         /*0x4*/ // optional
            void   *BaseAddr;          /*0x8*/
            Vertex *Vertices;          /*0xC*/
            u16     numVertices;       /*0x10*/
            /*
                0x12 Type of pre-defined rendermode and combiner setup to use
                0 = NoSetup - RenderMode and Combiner must be set in DList
                1 = 1Cycle No Sec
                2 = 2Cycle No Sec
                3 = GunLighting - Reduced Secondary Commands (guns)
                4 = Normal Fog/Lighting object
            */
            s8      ModelType;
        } ModelRoData_DisplayListRecord;

        typedef struct ModelRwData_DisplayListRecord // this record is a guess
        {
            s32 unk00;
        } ModelRwData_DisplayListRecord;

        /**
         *  Opcode 5
         *  unused
         */
        typedef struct ModelRoData_Op05Record
        {
            // shares this structure with op07
            s32                       NumChildren; /*0x00*/
            struct ModelRoData_Child *Children;    /*0x04*/
            struct Vertex            *Vertices;    /*0x08*/
            struct sImageTableEntry  *Images;      /*0x0C*/
            u8                        Data[400];   /*0x10*/

            u32 unk1A0;     /*0x1A0*/
            void* BaseAddr; /*0x1A4*/
        } ModelRoData_Op05Record;

        /**
         *  Opcode 6
         *  unused
         */
        typedef struct ModelRoData_Op06Record
        {
            u32 unk00;
            u32 unk04;
            u32 unk08;
            u32 unk0C;
            u32 unk10;
            void* BaseAddr; /*0x14*/
        } ModelRoData_Op06Record;
#include "tipos/parte_02_unk00.h"
#include "tipos/parte_03_animfloats.h"
#include "tipos/parte_04_ObjectRecord.h"
#include "tipos/parte_05_type.h"
/* Declaraciones de las tablas de modelos: necesitan los tipos completos de arriba. */
#include "datos/datos_objetos_personajes.h"

#endif
