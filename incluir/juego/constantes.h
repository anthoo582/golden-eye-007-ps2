/*************************************************************************
 *
 *  File: bondconstants.h
 *
 *  Declares the bondconstants.
 *
 *  $Revision: $
 *  $Date: 2021/12/28 {HOUR}:{MINUTE}:{SECOND} $
 *  $Source: /bondconstants.h,v $
 *
 **************************************************************************/


#ifndef _BONDCONSTANTS_H_
#  define _BONDCONSTANTS_H_
#include <ultra64.h>
#include "juego/macros_preprocesador.h"

#pragma region Tools
#ifdef __INTELLISENSE__
/* This is only a helper for VS as the IF macro is a little complex for it to work out */

#    define IF(a) IF1
#    define IF1(a)     TRY_EXPAND(a)
#    define IF_ELSE(a) _IF_E1
#    define _IF_E1(a)  TRY_EXPAND(a) EAT
#    define COMMA_IF_I(a) COMMA()
#endif

/**
 *  A single list can be made into an enum and string array for debug.
 *  Also Known as X-Macros
 *
 *  Usage: `CREATE_TYPES(ENUM, ACT, ACT_TYPES)`
 *
 *  @param type: ENUM or STRINGS
 *  @param prefix: Prefix to be applied to Enum, eg ACT for ACT_INIT
 *  @param name: Name of list to use for Enum or String  Array
 *  @return The list from name in form of type
 */
#define CREATE_TYPES(type, prefix, name)            \
            EVAL2(DEFER(EMPTY)(name(DEFER(RPAREN)() \
                CREATE_##type DEFER(LPAREN)()       \
                prefix DEFER(COMMA)()))             \
                )
#define CREATE_STRINGS(prefix, name) IF_ELSE(prefix) \
(#prefix "_" #name)(#name),
#define CREATE_ENUM(prefix, name)    IF_ELSE(prefix) \
(prefix##_##name)(name),
#define CREATE_SIZES(prefix, name, size)    IF_ELSE(prefix) \
(prefix##_##name##_size = size)(name = size),


/**
 *  A single list can be made into an enum and string array for debug.
 *  Also Known as X-Macros
 *
 *  Usage: `CREATE_TYPES1(ACT, ACT_TYPES)`
 *
 *  @param prefix: Prefix to be applied to Enum, eg ACT for ACT_INIT
 *  @param name: Name of list to use for Enum or String  Array
 *  @return an enum and (if debug) a toString list.
 */
#define CREATE_TYPES1(prefix, name)                                                      \
typedef enum prefix                                                                      \
{                                                                                        \
            EVAL2(DEFER(EMPTY)(name(DEFER(RPAREN)()                                      \
                CREATE_ENUM DEFER(LPAREN)()                                              \
                prefix DEFER(COMMA)()))                                                  \
                )                                                                        \
    prefix ##_TYPE_MAX};                                                                 \
            IF(DEFINED(DEBUG))(                                                          \
           char *prefix ## _TYPE_ToString[] = {) EVAL2(DEFER(EMPTY)(name(DEFER(RPAREN)() \
                CREATE_STRINGS1 DEFER(LPAREN)()                                          \
                prefix DEFER(COMMA)()))                                                  \
                )IF(DEFINED(DEBUG))(};)
#define CREATE_STRINGS1(prefix, name) IF_VA(DEFINED(DEBUG))(IF_ELSE(prefix)              \
(#prefix "_" #name)(#name)COMMA())

#ifdef __sgi
/**
 * Auto Generate Bitflag enums. (up to 32bit) - Unfortunatly we loose intellisense comments
 * @param NAME: Name of bitflag
 * @param a-af: bitfield names (will be appended to bitflag name for every field)
 * @return Enum of bitflags
 */
#define BITFLAG(NAME,a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa,ab,ac,ad,ae,af)\
typedef enum NAME \
{ /*\
  */NAME ## _NONE,/*\
  */IF(NOT(IS_EMPTY(a)))(NAME ## _ ## a = 1 << 0) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(b))))/*\
  */IF(NOT(IS_EMPTY(b)))(NAME ## _ ## b = 1 << 1) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(c))))/*\
  */IF(NOT(IS_EMPTY(c)))(NAME ## _ ## c = 1 << 2) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(d))))/*\
  */IF(NOT(IS_EMPTY(d)))(NAME ## _ ## d = 1 << 3) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(e))))/*\
  */IF(NOT(IS_EMPTY(e)))(NAME ## _ ## e = 1 << 4) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(f))))/*\
  */IF(NOT(IS_EMPTY(f)))(NAME ## _ ## f = 1 << 5) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(g))))/*\
  */IF(NOT(IS_EMPTY(g)))(NAME ## _ ## g = 1 << 6) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(h))))/*\
  */IF(NOT(IS_EMPTY(h)))(NAME ## _ ## h = 1 << 7) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(i))))/*\
  */IF(NOT(IS_EMPTY(i)))(NAME ## _ ## i = 1 << 8) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(j))))/*\
  */IF(NOT(IS_EMPTY(j)))(NAME ## _ ## j = 1 << 9) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(k))))/*\
  */IF(NOT(IS_EMPTY(k)))(NAME ## _ ## k = 1 << 10) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(l))))/*\
  */IF(NOT(IS_EMPTY(l)))(NAME ## _ ## l = 1 << 11) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(m))))/*\
  */IF(NOT(IS_EMPTY(m)))(NAME ## _ ## m = 1 << 12) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(n))))/*\
  */IF(NOT(IS_EMPTY(n)))(NAME ## _ ## n = 1 << 13) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(o))))/*\
  */IF(NOT(IS_EMPTY(o)))(NAME ## _ ## o = 1 << 14) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(p))))/*\
  */IF(NOT(IS_EMPTY(p)))(NAME ## _ ## p = 1 << 15) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(q))))/*\
  */IF(NOT(IS_EMPTY(q)))(NAME ## _ ## q = 1 << 16) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(r))))/*\
  */IF(NOT(IS_EMPTY(r)))(NAME ## _ ## r = 1 << 17) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(s))))/*\
  */IF(NOT(IS_EMPTY(s)))(NAME ## _ ## s = 1 << 18) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(t))))/*\
  */IF(NOT(IS_EMPTY(t)))(NAME ## _ ## t = 1 << 19) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(u))))/*\
  */IF(NOT(IS_EMPTY(u)))(NAME ## _ ## u = 1 << 20) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(v))))/*\
  */IF(NOT(IS_EMPTY(v)))(NAME ## _ ## v = 1 << 21) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(w))))/*\
  */IF(NOT(IS_EMPTY(w)))(NAME ## _ ## w = 1 << 22) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(x))))/*\
  */IF(NOT(IS_EMPTY(x)))(NAME ## _ ## x = 1 << 23) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(y))))/*\
  */IF(NOT(IS_EMPTY(y)))(NAME ## _ ## y = 1 << 24) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(z))))/*\
  */IF(NOT(IS_EMPTY(z)))(NAME ## _ ## z = 1 << 25) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(aa))))/*\
  */IF(NOT(IS_EMPTY(aa)))(NAME ## _ ## aa = 1 << 26) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(ab))))/*\
  */IF(NOT(IS_EMPTY(ab)))(NAME ## _ ## ab = 1 << 27) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(ac))))/*\
  */IF(NOT(IS_EMPTY(ac)))(NAME ## _ ## ac = 1 << 28) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(ad))))/*\
  */IF(NOT(IS_EMPTY(ad)))(NAME ## _ ## ad = 1 << 29) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(ae))))/*\
  */IF(NOT(IS_EMPTY(ae)))(NAME ## _ ## ae = 1 << 30) EVAL1(COMMA_IF_I(NOT(IS_EMPTY(af))))/*\
  */IF(NOT(IS_EMPTY(af)))(NAME ## _ ## af = 1 << 31)                   /*\
*/} NAME;
#else
#    define BITFLAG(...)
#endif

#pragma endregion

#pragma region Bitflags

/**
 * Reverted to manual Enums for intellisense descriptions (comments)
 * Advantage of BITFLAG macro is auto-numbering but with loss of comments
 * if the Auto numbering sounds better or I find a way to keep comments then I can revert.
 */

typedef enum ATTACKTYPE
{
    ATTACKTYPE_NONE,
    ATTACKTYPE_BOND      = 1 << 0, // aim/shoot at Bond
    ATTACKTYPE_FORWARD   = 1 << 1, // aim/shoot in front of self
    ATTACKTYPE_CHR       = 1 << 2, // aim/shoot at chr (ID should be given in entity_id)
    ATTACKTYPE_PAD       = 1 << 3, // aim/shoot at pad (ID should be given in entity_id)
    ATTACKTYPE_DIRECTION = 1 << 4, // aim/shoot in compass direction (0000, 4000, 8000, c000)
    ATTACKTYPE_AIMONLY   = 1 << 5, // aim only - do not shoot
    ATTACKTYPE_DONTTURN  = 1 << 6, // dont do a shooting animation that would change the chrs direction
    ATTACKTYPE_TARGET    = 1 << 7  // aim/shoot at whatever is in the chrs `target` field
}ATTACKTYPE;
#if 0
BITFLAG(ATTACKTYPE,
        BOND,      /* aim/shoot at Bond                                                */
        FORWARD,   /* aim/shoot in front of self                                       */
        CHR,       /* aim/shoot at chr (ID should be given in entity_id)               */
        PAD,       /* aim/shoot at pad (ID should be given in entity_id)               */
        DIRECTION, /* aim/shoot in compass direction (0000, 4000, 8000, c000)          */
        AIMONLY,   /* aim only - do not shoot                                          */
        DONTTURN,  /* dont do a shooting animation that would change the chrs direction*/
        TARGET     /* aim/shoot at whatever is in the chrs `target` field              */
)
#endif

// character flags
typedef enum CHRHIDDEN
{
    CHRHIDDEN_NONE,
    CHRHIDDEN_DROP_HELD_ITEMS       = 0x0001, // drop held items/weapons
    CHRHIDDEN_ALERT_GUARD_RELATED   = 0x0002, // Alert Guard
    CHRHIDDEN_FIRE_WEAPON_LEFT      = 0x0004, // firing left weapon
    CHRHIDDEN_FIRE_WEAPON_RIGHT     = 0x0008, // firing right weapon
                                              /*
                                                 The only time 0x10 flag is kept is when the enemy is standing.
                                                 Moving, patrolling or going to pad always clears 0x10.
                                                 A guard can keep the 0x10 flag when moving, but only if it's been
                                                 off screen and using the cheap movement logic where it doesn't
                                                 calculate collision. It'll keep the 0x10 flag until the guard
                                                 appears on screen.
                                              */
    CHRHIDDEN_OFFSCREEN_PATROL      = 0x0010,
    CHRHIDDEN_REMOVE                = 0x0020, // remove character
    CHRHIDDEN_TIMER_ACTIVE          = 0x0040, // chr timer is active
    CHRHIDDEN_FIRE_TRACER           = 0x0080, // spawn a tracer
    CHRHIDDEN_MOVING                = 0x0100, // moving
    CHRHIDDEN_BACKGROUND_AI         = 0x0200, // chr has an AI script currently running
    CHRHIDDEN_0400                  = 0x0400, // unknown
    CHRHIDDEN_FREEZE                = 0x0800, // freeze current animation state
    CHRHIDDEN_RAND_FLINCH_1         = 0x1000, // unknown
    CHRHIDDEN_RAND_FLINCH_2         = 0x2000, // unknown
    CHRHIDDEN_RAND_FLINCH_4         = 0x4000, // unknown
    CHRHIDDEN_RAND_FLINCH_8         = 0x8000  // unknown
}CHRHIDDEN;

#define CHRHIDDEN_RAND_FLINCH_MASK (CHRHIDDEN_RAND_FLINCH_1 | CHRHIDDEN_RAND_FLINCH_2 | CHRHIDDEN_RAND_FLINCH_4 | CHRHIDDEN_RAND_FLINCH_8)

typedef enum CHRFLAG
{
    CHRFLAG_NONE,
    CHRFLAG_INIT                         = 0x00000001 , // initialize chr
    CHRFLAG_CLONE                        = 0x00000002 , // clone on heard gunfire (used by GAILIST_STANDARD_GUARD)
    CHRFLAG_NEAR_MISS                    = 0x00000004 , // chr was just nearly shot (sometimes set on direct hit) - resets every tick
    CHRFLAG_HAS_BEEN_ON_SCREEN           = 0x00000008 , // chr has been on screen before
    CHRFLAG_INVINCIBLE                   = 0x00000010 , // invincible
    CHRSTART_FORCENOBLOOD                = 0x00000020,  // canonical name
    CHRFLAG_CAN_SHOOT_CHRS               = 0x00000040 , // can shoot other guards
    CHRFLAG_00000080                     = 0x00000080 , // unknown
    CHRFLAG_WAS_DAMAGED                  = 0x00000100 , // chr has taken damage (not invincible)
    CHRFLAG_00000200                     = 0x00000200 , // Possibly isBGAI
    CHRFLAG_HIDDEN                       = 0x00000400 , // hidden
    CHRFLAG_NO_AUTOAIM                   = 0x00000800 , // no autoaim
    CHRFLAG_LOCK_Y_POS                   = 0x00001000 , // lock y position (no gravity, used for dam/cradle jump)
    CHRFLAG_NO_SHADOW                    = 0x00002000 , // no shadow
    CHRFLAG_IGNORE_ANIM_TRANSLATION      = 0x00004000 , // ignore animation translation
    CHRFLAG_IMPACT_ALWAYS                = 0x00008000 , // Trev on cradle sets this flag so he can be shot off the platform
    CHRFLAG_00010000                     = 0x00010000 , // unknown
    CHRFLAG_00020000                     = 0x00020000 , // unknown
    CHRFLAG_00040000                     = 0x00040000 , // maybe: update guard ACTION ?
    CHRFLAG_INCREASE_RUNNING_SPEED       = 0x00080000 , // increase sprinting speed (used by trevelyan)
    CHRFLAG_COUNT_DEATH_AS_CIVILIAN      = 0x00100000 , // count death as civilian killed
    CHRFLAG_WAS_HIT                      = 0x00200000 , // chr has been hit (even if invincible)
    CHRFLAG_00400000                     = 0x00400000 , // unknown
    CHRFLAG_CULL_USING_HITBOX            = 0x00800000 , // cull chr using hitbox instead of tile/clipping (useful with lock y pos flag)
    CHRFLAG_01000000                     = 0x01000000 , // unknown
    CHRFLAG_02000000                     = 0x02000000 , // unknown
    CHRFLAG_04000000                     = 0x04000000 , // unknown NoFade
    CHRFLAG_08000000                     = 0x08000000 , // unknown
    CHRFLAG_10000000                     = 0x10000000 , // unknown
    CHRFLAG_20000000                     = 0x20000000 , // unknown
    CHRFLAG_40000000                     = 0x40000000 , // unknown
    CHRFLAG_80000000                     = 0x80000000   // unknown
}CHRFLAG;

enum CHR_RENDER_PART {
    CHR_RENDERPART_HEAD,
    CHR_RENDERPART_TORSO,
    CHR_RENDERPART_LEFT_ARM,
    CHR_RENDERPART_RIGHT_ARM
};

// collision detection types
typedef enum CDTYPE
{
    CDTYPE_OBJS                   = 0x0001,
    CDTYPE_DOORS                  = 0x0002,
    CDTYPE_PLAYERS                = 0x0004,
    CDTYPE_CHRS                   = 0x0008,
    CDTYPE_PATHBLOCKER            = 0x0010, // glass and scenery with OBJFLAG_PATHBLOCKER
    CDTYPE_BG                     = 0x0020,
    CDTYPE_OBJSIMMUNETOGUNFIRE    = 0x0080,
    CDTYPE_AIOPAQUE               = 0x0100, // exclude objects with OBJFLAG_AISEETHROUGH
    CDTYPE_OBJSIMMUNETOEXPLOSIONS = 0x0200,
    CDTYPE_OBJSNOTSAFEORHELI      = 0x0400,
    CDTYPE_DOORSWITHOUTFLAG       = 0x0800,
    CDTYPE_CLOSEDDOORS            = 0x1000,
    CDTYPE_OPENDOORS              = 0x2000,
    CDTYPE_AJARDOORS              = 0x4000,
    CDTYPE_DOORSLOCKEDTOAI        = 0x8000,
    CDTYPE_ALL                    = 0x003f
} CDTYPE;

typedef enum GUARD_SETUP_FLAG // u16
{
    GUARD_SETUP_FLAG_NONE                = 0,
    GUARD_SETUP_FLAG_SUNGLASSES          = 0x0001,
    GUARD_SETUP_FLAG_SUNGLASSES_50       = 0x0002, // 50% chance of sunglasses
    GUARD_SETUP_FLAG_CHR_CLONE           = 0x0004, // set CHRFLAG_CLONE
    GUARD_SETUP_FLAG_CHR_INVINCIBLE      = 0x0008, // set CHRFLAG_INVINCIBLE
    GUARD_SETUP_FLAG_0010                = 0x0010, // unused
    GUARD_SETUP_FLAG_0020                = 0x0020, // unused
    GUARD_SETUP_FLAG_0040                = 0x0040, // unknown, used in train
    GUARD_SETUP_FLAG_0080                = 0x0080, // unused
    GUARD_SETUP_FLAG_0100                = 0x0100, // unused
    GUARD_SETUP_FLAG_0200                = 0x0200, // unused
    GUARD_SETUP_FLAG_0400                = 0x0400, // unused
    GUARD_SETUP_FLAG_0800                = 0x0800, // unused
    GUARD_SETUP_FLAG_1000                = 0x1000, // unused
    GUARD_SETUP_FLAG_2000                = 0x2000, // unused
    GUARD_SETUP_FLAG_4000                = 0x4000, // unused
    GUARD_SETUP_FLAG_8000                = 0x8000 // unused
} GUARD_SETUP_FLAG;

//chr flags2
typedef enum FLAGS2
{
    FLAGS2_NONE,
    FLAGS2_DONT_POINT_AT_BOND = 1u << 0,
    FLAGS2_02 = 1u << 1,
    FLAGS2_04 = 1u << 2
} FLAGS2;

//PROP SOUND (Unknown values, only name known)
typedef enum PS_FLAGS2
{
    PS_FLAGS2_NONE,
    PS_FLAGS2_NO_DISTANCEQ = 1u << 0
} PS_FLAGS2;

// prop definition flags
typedef enum PROPFLAG
{
    PROPFLAG_RENDERPOSTBG                = 0x00000001, // Fall to Ground
    PROPFLAG_ONSCREEN                    = 0x00000002, // In Air Rotated 90 Deg Upside-Down
    PROPFLAG_ENABLED                     = 0x00000004, // In Air Upside-Down
    PROPFLAG_00000008                    = 0x00000008, // In Air
    PROPFLAG_00000010                    = 0x00000010, // Scale to Pad Bounds
    PROPFLAG_00000020                    = 0x00000020, // Scale X to Pad Bounds
    PROPFLAG_00000040                    = 0x00000040, // Scale Y to Pad Bounds
    PROPFLAG_00000080                    = 0x00000080, // Scale Z to Pad Bounds
    PROPFLAG_00000100                    = 0x00000100, // Force Collisions
    PROPFLAG_00000200                    = 0x00000200, // Glass Env Mapping Style
    PROPFLAG_ILLUMINATED                 = 0x00000400, // ignore Stan Colour?
    PROPFLAG_00000800                    = 0x00000800, // Free Standing Glass
    PROPFLAG_00001000                    = 0x00001000, // Absolute Position
    PROPFLAG_AIUNDROPPABLE               = 0x00002000, // Item Not Droppedz
    PROPFLAG_ASSIGNEDTOCHR               = 0x00004000, // Assigned to Actor
    PROPFLAG_INSIDEANOTHEROBJ            = 0x00008000, // Embedded Object
    PROPFLAG_FORCEMORTAL                 = 0x00010000, // unknown
    PROPFLAG_INVINCIBLE                  = 0x00020000, // Invincible
    PROPFLAG_00040000                    = 0x00040000, // Allow Pickup (chr_type)
    PROPFLAG_00080000                    = 0x00080000, // Collect Object by Interaction Button Only
    PROPFLAG_UNCOLLECTABLE               = 0x00100000, // Item Not Collectable
    PROPFLAG_00200000                    = 0x00200000, // Bounce and Destroy If Shot
    PROPFLAG_00400000                    = 0x00400000, // unknown
    PROPFLAG_00800000                    = 0x00800000, // unknown
    PROPFLAG_01000000                    = 0x01000000, // Embedded Object
    PROPFLAG_CANNOT_ACTIVATE             = 0x02000000, // Cannot Activate Door/Object
    PROPFLAG_04000000                    = 0x04000000, // AI Sees Through Door/Object
    PROPFLAG_DOOR_TWOWAY                 = 0x08000000, // Open Away From Player
    PROPFLAG_WEAPON_LEFTHANDED           = 0x10000000, // Left-Handed weapon
    PROPFLAG_GLASS_HASPORTAL             = 0x10000000, // Glass Has Portal
    PROPFLAG_CULL_BEHIND_DOOR            = 0x10000000, // Area Behind Door Invisible
    PROPFLAG_FIXED_MONITOR               = 0x10000000, // Monitor Fixed
    PROPFLAG_CCTV_DISABLED               = 0x10000000, // Disable security camera
    PROPFLAG_IS_DRONE_GUN                = 0x10000000, // drone gun
    PROPFLAG_DOOR_OPENTOFRONT            = 0x20000000, // Open Backwards
    PROPFLAG_SPECIAL_FUNC                = 0x20000000, // Special Function
    PROPFLAG_INMOTION                    = 0x20000000, // projectile/prop is in motion
    PROPFLAG_CONCEAL_GUN                 = 0x20000000, // Conceal Weapon
    PROPFLAG_MONITOR_RENDERPOSTBG        = 0x40000000,
    PROPFLAG_NO_PORTAL_CLOSE             = 0x40000000, // Area Behind Door Visible
    PROPFLAG_NO_AMMO                     = 0x40000000, // No Ammo on pickup
    PROPFLAG_80000000                    = 0x80000000, // Open By Default/Weapon Paired for Player
    PROPFLAG_IS_DOUBLE                   = 0x80000000,
    PROPFLAG_DOOR_KEEPOPEN               = 0x80000000
}PROPFLAG;

// prop definition flags
typedef enum PROPFLAG2
{
    PROPFLAG2_00000001            = 0x00000001, // Activate Drone Gun
    PROPFLAG2_00000002            = 0x00000002, // lightweight (move when shot)
    PROPFLAG2_00000004            = 0x00000004, // Interaction Text Not Shown for Doors
    PROPFLAG2_00000008            = 0x00000008, // Don't Load in Multiplayer
    PROPFLAG2_00000010            = 0x00000010, // Don't Load on Agent Mode
    PROPFLAG2_00000020            = 0x00000020, // Don't Load on Secret Agent Mode
    PROPFLAG2_00000040            = 0x00000040, // Don't Load on 00 Agent Mode
    PROPFLAG2_00000080            = 0x00000080, // Don't Load on 007 Mode
    PROPFLAG2_NOFALL              = 0x00000100, // immobile
    PROPFLAG2_FALLWITHOUTROTATION = 0x00000200, // used with mines
    PROPFLAG2_LINKEDTOSAFE        = 0x00000400, // unknown
    PROPFLAG2_INTERACTCHECKLOS    = 0x00000800, // Don't activate if stan gap Bond/Object
    PROPFLAG2_00001000            = 0x00001000, // Watch Magnet Attract through Walls/Objects
    PROPFLAG2_00002000            = 0x00002000, // Remove When Destroyed
    PROPFLAG2_00004000            = 0x00004000, // Immune to Gunfire
    PROPFLAG2_SHOOTTHROUGH        = 0x00008000, // Can Shoot Through Object
    PROPFLAG2_00010000            = 0x00010000, // Always Visible (in front)
    PROPFLAG2_00020000            = 0x00020000, // unknown
    PROPFLAG2_00040000            = 0x00040000, // Hide inventory item (for tagged armor/ammo/magazine)
    PROPFLAG2_00080000            = 0x00080000, // Invincible Except to Explosions
    PROPFLAG2_00100000            = 0x00100000, // Bulletproof Glass
    PROPFLAG2_00200000            = 0x00200000, // Immune to Explosions
    PROPFLAG2_00400000            = 0x00400000, // Don't load on 2P
    PROPFLAG2_00800000            = 0x00800000, // Don't load on 3P
    PROPFLAG2_01000000            = 0x01000000, // Don't load on 4P
    PROPFLAG2_THROWTHROUGH        = 0x02000000, // Rockets/Mines/Grenades Pass Through
    PROPFLAG2_04000000            = 0x04000000, // unknown
    PROPFLAG2_08000000            = 0x08000000, // One-Way Lock (Front)
    PROPFLAG2_10000000            = 0x10000000, // One-Way Lock (Back)
    PROPFLAG2_20000000            = 0x20000000, // Character AI Cannot Operate
    PROPFLAG2_40000000            = 0x40000000, // Deactivate Special Feature
    PROPFLAG2_DOOR_ALTCOORDSYSTEM = 0x80000000  // Massive Explosion (08 Type)/Rotating Disabled Drone Gun (0D Type)
} PROPFLAG2;

// Flags on DoorRecord.doorFlags (u16, offset 0x98)
typedef enum DOORFLAG
{
    DOORFLAG_EXTENDEDY       = 0x00000001,
    DOORFLAG_WINDOWED        = 0x00000002,
    DOORFLAG_CLIP_TO_BBOX    = 0x00000004, // Clip the mesh to the shrinking/expanding bbox while sliding
    DOORFLAG_FLIP            = 0x00000008
} DOORFLAG;

typedef enum DOORSTATE
{
    DOORSTATE_STATIONARY,
    DOORSTATE_OPENING, // also OPEN but NOT AIlist compatible (02)
    DOORSTATE_CLOSING, // also CLOSE but NOT AIlist compatible (01)
    DOORSTATE_WAITING  // Waiting for sibling door to close. Eg. Dam gates
} DOORSTATE;

typedef enum DOORTYPE
{
    DOORTYPE_SLIDING,
    DOORTYPE_FLEXI1,   // Bunker flexi door
    DOORTYPE_FLEXI2,
    DOORTYPE_FLEXI3,
    DOORTYPE_VERTICAL,
    DOORTYPE_SWINGING,
    DOORTYPE_EYE,      // Caverns
    DOORTYPE_IRIS,     // Caverns
    DOORTYPE_FALLAWAY, // Surface grate and Train floor panel
    DOORTYPE_AZTECCHAIR
} DOORTYPE;

typedef enum DOOR_OPEN_SOUND
{
    DOOR_OPEN_SOUND_NONE,
    DOOR_OPEN_SOUND_01,
    DOOR_OPEN_SOUND_02,
    DOOR_OPEN_SOUND_METAL,
    DOOR_OPEN_SOUND_04,
    DOOR_OPEN_SOUND_WOOD,
    DOOR_OPEN_SOUND_06,
    DOOR_OPEN_SOUND_WOOD_2,
    DOOR_OPEN_SOUND_WOOD_3,
    DOOR_OPEN_SOUND_09,
    DOOR_OPEN_SOUND_METAL_2,
    DOOR_OPEN_SOUND_11,
    DOOR_OPEN_SOUND_METAL_3,
    DOOR_OPEN_SOUND_13,
    DOOR_OPEN_SOUND_HYDROLIC,
    DOOR_OPEN_SOUND_STONE,
    DOOR_OPEN_SOUND_16,
    DOOR_OPEN_SOUND_METAL_4,
    DOOR_OPEN_SOUND_18
} DOOR_OPEN_SOUND;

typedef enum DROPTYPE
{
    DROPTYPE_DEFAULT      = 1,
    DROPTYPE_SURRENDER    = 2,
    DROPTYPE_THROWGRENADE = 3,
    DROPTYPE_HAT          = 4
} DROPTYPE;

typedef enum PROJECTILEFLAG
{
    PROJECTILEFLAG_AIRBORNE    = 0x00000001,
    PROJECTILEFLAG_00000002    = 0x00000002,
    PROJECTILEFLAG_STICKY      = 0x00000004,
    PROJECTILEFLAG_00000008    = 0x00000008,
    PROJECTILEFLAG_POWERED     = 0x00000010,
    PROJECTILEFLAG_00000020    = 0x00000020,
    PROJECTILEFLAG_00000040    = 0x00000040,
    PROJECTILEFLAG_LAUNCHING   = 0x00000080,
    PROJECTILEFLAG_00000100    = 0x00000100,
    PROJECTILEFLAG_00000200    = 0x00000200,
    PROJECTILEFLAG_FALLING     = 0x00000400,
    PROJECTILEFLAG_SLIDING     = 0x00000800,
    PROJECTILEFLAG_00001000    = 0x00001000,
    PROJECTILEFLAG_00002000    = 0x00002000,
    PROJECTILEFLAG_NOTIMELIMIT = 0x00004000,
    PROJECTILEFLAG_INROOM      = 0x00008000,
    PROJECTILEFLAG_00010000    = 0x00010000,
    PROJECTILEFLAG_LIGHTWEIGHT = 0x40000000,
    PROJECTILEFLAG_FREE        = 0x80000000
} PROJECTILE_FLAG;

// Might be the same flags as PROJECTILEFLAG
#define EMBEDMENTFLAG_FREE 0x00000001

/* door lock flags*/
typedef enum DOOR_LOCK
{
    DOOR_LOCK_NONE,
    DOOR_LOCK_0 = 1u << 0,
    DOOR_LOCK_1 = 1u << 1,
    DOOR_LOCK_2 = 1u << 2,
    DOOR_LOCK_3 = 1u << 3,
    DOOR_LOCK_4 = 1u << 4,
    DOOR_LOCK_5 = 1u << 5,
    DOOR_LOCK_6 = 1u << 6,
    DOOR_LOCK_7 = 1u << 7
} DOOR_LOCK;

/** PropDefHeaderRecord->state only u8 */
typedef enum PROPSTATE {
    PROPSTATE_NONE = 0x00,
    PROPSTATE_DAMAGED = 0x01,
    PROPSTATE_2 = 0x02, // maybe "double damaged"
    PROPSTATE_RESPAWN = 0x04,
    PROPSTATE_EXT_COLISION_BLOCK = 0x08,
    PROPSTATE_10 = 0x10,
    PROPSTATE_20 = 0x20,
    PROPSTATE_ACTIVATED = 0x40,
    PROPSTATE_DESTROYED = 0x80
} PROPSTATE;

#define PROPSTATE_NORMAL PROPSTATE_NONE

typedef enum STANTILEFLAG
{
    STANTILEFLAG_NORMAL      = 0x01,
    STANTILEFLAG_FORCECROUCH = 0x02,
    STANTILEFLAG_04          = 0x04,
    STANTILEFLAG_08          = 0x08,
    STANTILEFLAG_10          = 0x10,
    STANTILEFLAG_20          = 0x20,
    STANTILEFLAG_LADDER      = 0x40
} STANTILE_FLAG;

typedef enum PLAYERFLAG
{
    PLAYERFLAG_NONE,
    PLAYERFLAG_LOCKCONTROLS = 1u << 0,
    PLAYERFLAG_NOCONTROL = 1u << 1,
    PLAYERFLAG_NOTIMER = 1u << 2
} PLAYERFLAG;
//PropDef bitflag canonically PROPHID_
typedef enum RUNTIMEBITFLAG
{
    RUNTIMEBITFLAG_NONE,
    RUNTIMEBITFLAG_00000001 = 1u << 0,
    RUNTIMEBITFLAG_00000002 = 1u << 1,
    RUNTIMEBITFLAG_REMOVE = 1u << 2,             /* removes object when set */
    RUNTIMEBITFLAG_ISRETICK = 1u << 3,
    RUNTIMEBITFLAG_TAGGED = 1u << 4,
    RUNTIMEBITFLAG_THROWING_KNIFE_RELATED = 1u << 5,
    RUNTIMEBITFLAG_EMBEDDED = 1u << 6,
    RUNTIMEBITFLAG_HASPROJECTILE = 1u << 7,      /* this object owns a live Projectile record in obj->projectile */
    RUNTIMEBITFLAG_00000100 = 1u << 8,
    RUNTIMEBITFLAG_BEENOPENED = 1u << 9,
    RUNTIMEBITFLAG_DESTROYED = 1u << 10,         /* only set with disabled or destroyed doors */
    RUNTIMEBITFLAG_00000800 = 1u << 11,
    RUNTIMEBITFLAG_00001000 = 1u << 12,
    RUNTIMEBITFLAG_PADLOCKEDDOOR = 1u << 13,
    RUNTIMEBITFLAG_ACTIVATED = 1u << 14,         /* activated */
    RUNTIMEBITFLAG_00008000 = 1u << 15,
    RUNTIMEBITFLAG_00010000 = 1u << 16,
    RUNTIMEBITFLAG_00020000 = 1u << 17,          /* owner 2bit (0-3) used to */
    RUNTIMEBITFLAG_00040000 = 1u << 18,          /* attribute kills to players */
    RUNTIMEBITFLAG_HASOWNER = 1u << 19,
    RUNTIMEBITFLAG_00100000 = 1u << 20,
    RUNTIMEBITFLAG_00200000 = 1u << 21,
    RUNTIMEBITFLAG_00400000 = 1u << 22,
    RUNTIMEBITFLAG_00800000 = 1u << 23,
    RUNTIMEBITFLAG_01000000 = 1u << 24,
    RUNTIMEBITFLAG_02000000 = 1u << 25,
    RUNTIMEBITFLAG_04000000 = 1u << 26,
    RUNTIMEBITFLAG_08000000 = 1u << 27,
    RUNTIMEBITFLAG_10000000 = 1u << 28,
    RUNTIMEBITFLAG_20000000 = 1u << 29,
    RUNTIMEBITFLAG_40000000 = 1u << 30,
    RUNTIMEBITFLAG_80000000 = 1u << 31
} RUNTIMEBITFLAG;

#define RUNTIMEBITFLAG_OWNER          0x60000
#define RUNTIMEBITSHIFT_OWNER         0x11
#define RUNTIMEBITFLAG_00000001       0x1
#define RUNTIMEBITFLAG_00000080       0x00000080
#define RUNTIMEBITFLAG_00000100       0x00000100
#define RUNTIMEBITFLAG_00001000       0x00001000
#define RUNTIMEBITFLAG_00000800       0X00000800
#define RUNTIMEBITFLAG_PADLOCKEDDOOR  0X00002000
#define RUNTIMEBITFLAG_HASOWNER       0X00080000

#define WEAPONSTATBITFLAG_00000001 0x1
/* skip from fire to reload animation; item "disappears" after use, redrawn from off-screen like knives" */
#define WEAPONSTATBITFLAG_SINGLE_USE_RELOAD 0x2

/* fire three round burst*/
#define WEAPONSTATBITFLAG_BURST_FIRE 0x4

/* auto aim capable*/
#define WEAPONSTATBITFLAG_HAS_AUTO_AIM 0x8

/* if holding trigger, click if empty */
#define WEAPONSTATBITFLAG_CLICKY 0x10
#define WEAPONSTATBITFLAG_00000020 0x20
#define WEAPONSTATBITFLAG_00000040 0x40

/* dual wield prefers to fire one hand then the other (e.g. pistols) instead of both together (e.g. automatics) */
#define WEAPONSTATBITFLAG_DUAL_WIELD_ALTERNATING_FIRE 0x80

/* requires HOLD_AS_GUN as well */
#define WEAPONSTATBITFLAG_ONLY_1_HANDED 0x100

/* default 2 handed*/
#define WEAPONSTATBITFLAG_HOLD_AS_GUN 0x200

/* mirror double weapon, not copy */
#define WEAPONSTATBITFLAG_MIRROR_DUAL 0x400

/* display 1st person model */
#define WEAPONSTATBITFLAG_SHOW_FIRST_PERSON 0x800

/* for a single first shot, inaccuracy multiplied by 0.25 */
#define WEAPONSTATBITFLAG_FIRST_SHOT_ACCURACY 0x1000

/* hide first person model in hand */
#define WEAPONSTATBITFLAG_HIDE_FIRST_PERSON_HAND 0x2000

/* hide first person model in menu */
#define WEAPONSTATBITFLAG_HIDE_FIRST_PERSON_MENU 0x4000

/* can not crouch */
#define WEAPONSTATBITFLAG_DISABLE_CROUCH 0x8000

/* count hits in player statistics */
#define WEAPONSTATBITFLAG_PLAYER_STAT_HIT 0x10000

/* increment hold time when used, to consider as weapon of choice */
#define WEAPONSTATBITFLAG_USE_HOLD_TIME 0x20000
#define WEAPONSTATBITFLAG_HAS_AMMO 0x40000

/* do not display ammo on screen */
#define WEAPONSTATBITFLAG_HIDE_AMMO_DISPLAY 0x80000

/* capable of doubles */
#define WEAPONSTATBITFLAG_CAN_DUAL_WIELD 0x100000

/* limit ammo to assigned value on clip */
#define WEAPONSTATBITFLAG_AMMO_CLIP_LIMIT 0x200000

/* no ammo clip/reloads - draw straight from ammo supply (right of icon) */
#define WEAPONSTATBITFLAG_NO_CLIP_RELOADS 0x400000
#define WEAPONSTATBITFLAG_00800000
#define WEAPONSTATBITFLAG_01000000
#define WEAPONSTATBITFLAG_02000000
#define WEAPONSTATBITFLAG_04000000
#define WEAPONSTATBITFLAG_08000000
#define WEAPONSTATBITFLAG_10000000
#define WEAPONSTATBITFLAG_20000000
#define WEAPONSTATBITFLAG_40000000
#define WEAPONSTATBITFLAG_80000000


#define OBJECTTYPE_00 0x00
#define OBJECTTYPE_01 0x01
#define OBJECTTYPE_02 0x02
#define OBJECTTYPE_03 0x03
#define OBJECTTYPE_04 0x04
#define OBJECTTYPE_05 0x05
#define OBJECTTYPE_06 0x06
#define OBJECTTYPE_07 0x07
#define OBJECTTYPE_WEAPON 0x08
#define OBJECTTYPE_09 0x09
#define OBJECTTYPE_10 0x10
#define OBJECTTYPE_11 0x11
#define OBJECTTYPE_12 0x12
#define OBJECTTYPE_13 0x13
#define OBJECTTYPE_14 0x14
#define OBJECTTYPE_15 0x15
#define OBJECTTYPE_16 0x16
#define OBJECTTYPE_17 0x17
#define OBJECTTYPE_18 0x18
#define OBJECTTYPE_19 0x19
#define OBJECTTYPE_20 0x20
#define OBJECTTYPE_21 0x21
#define OBJECTTYPE_22 0x22
#define OBJECTTYPE_23 0x23
#define OBJECTTYPE_24 0x24
#define OBJECTTYPE_25 0x25
#define OBJECTTYPE_26 0x26
#define OBJECTTYPE_27 0x27
#define OBJECTTYPE_28 0x28
#define OBJECTTYPE_29 0x29
#define OBJECTTYPE_30 0x30
#define OBJECTTYPE_31 0x31
#define OBJECTTYPE_32 0x32
#define OBJECTTYPE_33 0x33
#define OBJECTTYPE_34 0x34
#define OBJECTTYPE_35 0x35
#define OBJECTTYPE_36 0x36

#define QUADRANT_BACK          0x01
#define QUADRANT_SIDE1         0x02
#define QUADRANT_SIDE2         0x04
#define QUADRANT_FRONT         0x08
#define QUADRANT_2NDWPTOTARGET 0x10 // second waypoint on route to target
#define QUADRANT_20            0x20 // second waypoint on route to target

#define CULLMODE_BOTH  0
#define CULLMODE_NONE  1
#define CULLMODE_FRONT 2
#define CULLMODE_BACK  3

#pragma endregion

#pragma region Constants

#define SP_BOOT_SZ 0x10
#define SP_RMON_SZ 0x300
#define SP_IDLE_SZ 0x40
#define SP_SHED_SZ 0x200
#define SP_MAIN_SZ 0x8000
#define SP_AUDI_SZ 0x1000
#define SP_DEBUG_SZ 0x6B0

/*
Enums Index by adding 1 to the list from the first value, unless this value
is not 0, it should not be set for every item
Enums with -1 in them should be declaired first allowing subsequent values to
once again be 0 based indices.
I have replaced below except where non-linear values are used.
RegEx for hex matching \b = 0x(?:[0-9A-Fa-f]{1}|[0-9A-Fa-f]{2})\b
RegEx for enum cleanup (enums define a sequential list without having to specify
each and every value) \b *= (?:[0-9])*\b
Regex Tabulisation (,[^,]*?){n}\}.$ where n is a number (from end)
Typed enums only apply to C++ as E_RGBA var = BRIEF_M is valid in C,
however its good practice to type them.
For C though, manual Typing info must be embedded in the enum
eg BRIEF_M is C equivelant to C++ MISSION_BRIEFING var = M
    or C#/VB var = BRIEF.M
COUNT does not cause allocation of storage or change resulting
      asm, just a nice helper if one wanted to loop through an
      enum
      Note: Count also serves as a nice debug tool verifying auto-enums
*/

//typedef u16 PAD;
//typedef u16 PAD3D;

typedef enum AI_CMD
{
#ifndef _SYNHILITE

// makes enum list
#    ifdef __sgi
#        define _AI_CMD(C) CAT(AI_, CMDNAME),
#        define _AI_DEBUG(C) CAT(AI_, CMDNAME),
#        define _AI_CMD_POLYMORPH(CMD, A, P, Q, D)
#        define DEFINE(x)
#    else
#        define _AI_CMD(...)   CAT(AI_, CMDNAME),
#        define _AI_DEBUG(...) CAT(AI_, CMDNAME),
#        define _AI_CMD_POLYMORPH(...)
#        define DEFINE(...)
#    endif


#    include "personajes/comandos_ia.def"
#endif /* !_SYNHILITE */

    AI_CMD_COUNT
} AI_CMD;

// Number of bytes for AI cmds, GE 1, PD 2
#define AICMDSIZE ((u8)(AI_CMD_COUNT / 255) + 1)


/* Motion capture actor:      Duncan Botwood
 * Motion capture assistance: B Jones
 * Recorded using 'flock of birds' system by Ascension Technology Corporation,
 * in a freezing metal barn in the depths of winter
 * Note: Animations are double handed weapon (KF7) unless specified (unarmed,
 * one_handed_weapon, dual_wield)
 */
typedef enum ANIMATIONS
{
    ANIM_idle,
    ANIM_fire_standing,
    ANIM_fire_standing_fast,
    ANIM_fire_hip,
    ANIM_fire_shoulder_left,
    ANIM_fire_turn_right1,
    ANIM_fire_turn_right2,
    ANIM_fire_kneel_right_leg,
    ANIM_fire_kneel_left_leg,
    ANIM_fire_kneel_left,
    ANIM_fire_kneel_right,
    ANIM_fire_roll_left,
    ANIM_fire_roll_right1,
    ANIM_fire_roll_left_fast,
    ANIM_hit_left_shoulder,
    ANIM_hit_right_shoulder,
    ANIM_hit_left_arm,
    ANIM_hit_right_arm,
    ANIM_hit_left_hand,
    ANIM_hit_right_hand,
    ANIM_hit_left_leg,
    ANIM_hit_right_leg,
    ANIM_death_genitalia,                                  /* Thank you Mr. Botwood, here is your award */
    ANIM_hit_neck,
    ANIM_death_neck,
    ANIM_death_stagger_back_to_wall,
    ANIM_death_forward_face_down,
    ANIM_death_forward_spin_face_up,
    ANIM_death_backward_fall_face_up1,
    ANIM_death_backward_spin_face_down_right,
    ANIM_death_backward_spin_face_up_right,
    ANIM_death_backward_spin_face_down_left,
    ANIM_death_backward_spin_face_up_left,
    ANIM_death_forward_face_down_hard,
    ANIM_death_forward_face_down_soft,
    ANIM_death_fetal_position_right,
    ANIM_death_fetal_position_left,
    ANIM_death_backward_fall_face_up2,
    ANIM_side_step_left,
    ANIM_fire_roll_right2,
    ANIM_walking,
    ANIM_sprinting,
    ANIM_running,
    ANIM_bond_eye_walk,
    ANIM_bond_eye_fire,
    ANIM_bond_watch,
    ANIM_surrendering_armed,
    ANIM_surrendering_armed_drop_weapon,
    ANIM_fire_walking,
    ANIM_fire_running,
    ANIM_null50,                                           /* invalid slot */
    ANIM_null51,                                           /* invalid slot */
    ANIM_fire_jump_to_side_left,
    ANIM_fire_jump_to_side_right,
    ANIM_hit_butt_long,
    ANIM_hit_butt_short,
    ANIM_death_head,
    ANIM_death_left_leg,
    ANIM_slide_right,
    ANIM_slide_left,
    ANIM_jump_backwards,
    ANIM_extending_left_hand,
    ANIM_fire_throw_grenade,
    ANIM_spotting_bond,                                    /* used by chr ai command guard_points_at_bond */
    ANIM_look_around,                                      /* used by chr ai command GUARD_ANIM_LOOKS_AROUND_SELF  */
    ANIM_fire_standing_one_handed_weapon,
    ANIM_fire_standing_draw_one_handed_weapon_fast,
    ANIM_fire_standing_draw_one_handed_weapon_slow,
    ANIM_fire_hip_one_handed_weapon_fast,
    ANIM_fire_hip_one_handed_weapon_slow,
    ANIM_fire_hip_forward_one_handed_weapon,
    ANIM_fire_standing_right_one_handed_weapon,
    ANIM_fire_step_right_one_handed_weapon,
    ANIM_fire_standing_left_one_handed_weapon_slow,
    ANIM_fire_standing_left_one_handed_weapon_fast,
    ANIM_fire_kneel_forward_one_handed_weapon_slow,
    ANIM_fire_kneel_forward_one_handed_weapon_fast,
    ANIM_fire_kneel_right_one_handed_weapon_slow,
    ANIM_fire_kneel_right_one_handed_weapon_fast,
    ANIM_fire_kneel_left_one_handed_weapon_slow,
    ANIM_fire_kneel_left_one_handed_weapon_fast,
    ANIM_fire_kneel_left_one_handed_weapon,
    ANIM_aim_walking_one_handed_weapon,
    ANIM_aim_walking_left_one_handed_weapon,
    ANIM_aim_walking_right_one_handed_weapon,
    ANIM_aim_running_one_handed_weapon,
    ANIM_aim_running_right_one_handed_weapon,
    ANIM_aim_running_left_one_handed_weapon,
    ANIM_aim_sprinting_one_handed_weapon,
    ANIM_running_one_handed_weapon,
    ANIM_sprinting_one_handed_weapon,
    ANIM_null91,                                           /* invalid slot */
    ANIM_null92,                                           /* invalid slot */
    ANIM_null93,                                           /* invalid slot */
    ANIM_null94,                                           /* invalid slot */
    ANIM_null95,                                           /* invalid slot */
    ANIM_null96,                                           /* invalid slot */
    ANIM_draw_one_handed_weapon_and_look_around,
    ANIM_draw_one_handed_weapon_and_stand_up,
    ANIM_aim_one_handed_weapon_left_right,
    ANIM_cock_one_handed_weapon_and_turn_around,
    ANIM_holster_one_handed_weapon_and_cross_arms,
    ANIM_cock_one_handed_weapon_turn_around_and_stand_up,
    ANIM_draw_one_handed_weapon_and_turn_around,
    ANIM_step_foward_and_hold_one_handed_weapon,
    ANIM_holster_one_handed_weapon_and_adjust_suit,
    ANIM_idle_unarmed,
    ANIM_walking_unarmed,
    ANIM_fire_walking_dual_wield,
    ANIM_fire_walking_dual_wield_hands_crossed,
    ANIM_fire_running_dual_wield,
    ANIM_fire_running_dual_wield_hands_crossed,
    ANIM_fire_sprinting_dual_wield,
    ANIM_fire_sprinting_dual_wield_hands_crossed,
    ANIM_walking_female,
    ANIM_running_female,
    ANIM_fire_kneel_dual_wield,
    ANIM_fire_kneel_dual_wield_left,
    ANIM_fire_kneel_dual_wield_right,
    ANIM_fire_kneel_dual_wield_hands_crossed,
    ANIM_fire_kneel_dual_wield_hands_crossed_left,
    ANIM_fire_kneel_dual_wield_hands_crossed_right,
    ANIM_fire_standing_dual_wield,
    ANIM_fire_standing_dual_wield_left,
    ANIM_fire_standing_dual_wield_right,
    ANIM_fire_standing_dual_wield_hands_crossed_left,
    ANIM_fire_standing_dual_wield_hands_crossed_right,
    ANIM_fire_standing_aiming_down_sights,
    ANIM_fire_kneel_aiming_down_sights,
    ANIM_hit_taser,                                        /* unused tazer boy hit reaction */
    ANIM_death_explosion_forward,
    ANIM_death_explosion_left1,
    ANIM_death_explosion_back_left,
    ANIM_death_explosion_back1,
    ANIM_death_explosion_right,
    ANIM_death_explosion_forward_right1,
    ANIM_death_explosion_back2,
    ANIM_death_explosion_forward_roll,
    ANIM_death_explosion_forward_face_down,
    ANIM_death_explosion_left2,
    ANIM_death_explosion_forward_right2,
    ANIM_death_explosion_forward_right2_alt,               /* copy of right2 with different fall */
    ANIM_death_explosion_forward_right3,
    ANIM_null143,                                          /* invalid slot */
    ANIM_null144,                                          /* invalid slot */
    ANIM_null145,                                          /* invalid slot */
    ANIM_null146,                                          /* invalid slot */
    ANIM_running_hands_up,
    ANIM_sprinting_hands_up,
    ANIM_aim_and_blow_one_handed_weapon,
    ANIM_aim_one_handed_weapon_left,
    ANIM_aim_one_handed_weapon_right,
    ANIM_conversation,
    ANIM_drop_weapon_and_show_fight_stance,                /* orthodox stance woo */
    ANIM_yawning,
    ANIM_swatting_flies,
    ANIM_scratching_leg,
    ANIM_scratching_butt,
    ANIM_adjusting_crotch,
    ANIM_sneeze,
    ANIM_conversation_cleaned,                             /* cleaned up copy of ANIM_conversation (compare left wrist) */
    ANIM_conversation_listener,
    ANIM_startled_and_looking_around,
    ANIM_laughing_in_disbelief,
    ANIM_surrendering_unarmed,
    ANIM_coughing_standing,
    ANIM_coughing_kneel1,
    ANIM_coughing_kneel2,
    ANIM_standing_up,
    ANIM_null169,                                          /* invalid slot */
    ANIM_dancing,
    ANIM_dancing_one_handed_weapon,
    ANIM_keyboard_right_hand1,
    ANIM_keyboard_right_hand2,
    ANIM_keyboard_left_hand,
    ANIM_keyboard_right_hand_tapping,
    ANIM_bond_eye_fire_alt,                                /* unused */
    ANIM_dam_jump,
    ANIM_surface_vent_jump,
    ANIM_cradle_jump,
    ANIM_cradle_fall,
    ANIM_credits_bond_kissing,
    ANIM_credits_natalya_kissing,
    ANIM_MAX
} ANIMATIONS;
#include "constantes/parte_02_ANIMATIONS_ToString.h"
#include "constantes/parte_03_MP_STAGE_SELECTED.h"
#include "constantes/parte_04_BODY_Male_Karl.h"
#include "constantes/parte_05_ACT_TYPE.h"
#endif

