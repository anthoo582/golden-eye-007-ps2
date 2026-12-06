

/*
==============================================================================
//# AI Lists and Commands
//## Programmed by Mark Edmonds
==============================================================================

 AI lists are responsible for all character programming and much of the logic
 used in each stage. Without AI lists guards would not talk, move, or even
 respond to you.

 Each character has an AI list assigned to it. An AI list is a list of commands
 for characters to follow. Commands could be things like go to a certain room,
 shoot the player or say something. AI lists also contain if-statements, so it
 may for example check if the player is in sight then jump to a different part
 of the AI list if so.

 In some cases AI lists are assigned to objects as well (Dam truck, the
 runway plane and Cradle helicopter). Some AI lists, such as those
 which implement general level logic, are run automatically for the duration
 of the level without being assigned to a character or object.

 There are 17 "global" AI lists. These global AI lists handle common tasks such
 as generic combat, patrolling and sitting idle in a chair. They are available
 to use in any stage. The rest of the AI lists are specific to each stage and
 can only be used by that stage.

 Under the hood, AI in GoldenEye and Perfect Dark use a Symbolic Language
 (similar to Bytecode/Pcode) with a 1 or 2 byte "Command" followed by a variable
 length array of parameters.
 At run-time, a small "interpreter" - ai() scans over the code and runs
 the subroutine identified by the instruction - also known as a "branch table".
 However, All these details are abstracted away via meaningful C macros.

==============================================================================
//###Terminology:
 chr              Character
 BG               Background
 Entiry           Character or Object that can use an AI list (like guards and
                  Trucks)
 GAIList          Global List
 Global AI Lists  0000-0011 range
 Chr AI Lists     0401-04FF range
 BG AI Lists      1000-10FF range

==============================================================================

//## IDs and Naming
#############################

 Every AI list has a unique ID. These IDs are required so AI lists can
 reference other AI lists, such as assigning a different one. The IDs also
 determine what type of AI list it is and if/when it's started automatically
 depending on what range the ID falls into.

//### Global AI List info
==============================================================================
 Global AI lists can be assigned as the initial AI list for characters or
 assigned manually by other AI lists. They are not started automatically.
 Global AI lists can be referenced using constants such as GAILIST_AIM_AT_BOND

//### Entity AI List info
==============================================================================
 These are similar to global AI lists, but they are specific to individual
 stages. They are defined in each stage's setup file and use constants such
 as AILIST_SCIENTIST (no G prefix). They do not run automatically; they must
 be assigned as the initial function for an Entity or invoked by another
 function.
 Multiple Entities can use the same AI List - each Entity is treated as an
 independent thread with their own instance of unique data.

//### Background AI List info
==============================================================================
 AI lists in this range will be started automatically when the stage is
 started using gameplay (but not run when using the cinema menu). They are
 commonly used for overarching stage logic that isn't specific to a character,
 such as monitoring objectives, or waiting for the player to enter a room then
 triggering a radio message.
 BG AI Lists cannot run Entity commands due to the lack of level presence.
 Attempting to do so will crash the game.

//## AI Commands
######################

 //### AI commands with CHR_NUM argument
==============================================================================
 Most commands with "chr" in the name use a CHR_NUM argument. For the most
 part, this can be used with any loaded chr number and it will work fine.
 There is however one exception to this and that is the special CHR_XXX ID :
 CHR_BOND_CINEMA.
 This ID only works when bond has a third person model assigned (intro/exit
 cutscene).
 Only use CHR_BOND_CINEMA for intro/exit cutscene specific logic

//### Vehicle/aircraft AI command
==============================================================================
 Commands with a vehicle/aircraft prefix can only be executed by
 vehicle/aircraft objects. These types of objects do not use a chr struct.
 Most non-vehicle commands will crash if they try to access caller's
 chr struct

//### AI commands with label argument
==============================================================================
 Most commands will have a label argument in their function description. This
 is used when a command has a false/true state. For example, the jog to bond
 command (28) has goto label argument. When the command is executed, it will
 check if the guard is able to jog to bond. If for some reason the command
 fails (bond is unreachable/guard is dying/etc) then the command will not
 goto label and the next command will be executed. The most common use of
 commands with goto labels are jumping out of an infinite loop - for an
 example check global AI List GAILIST_STARTLE_AND_RUN_TO_BOND

 //### Yielding
==============================================================================
 When rendering a frame, the engine needs to iterate all characters and allow
 each of them to process a bit of their AI list. They can't process the list
 for too long or the engine will not be able to produce a frame in time and
 will cause frame lag. But it's also not desirable to give each AI list a
 fixed amount of CPU time before pausing it for the next frame, because then
 the state of the game may change between any two commands which would
 introduce bugs.
 Instead, each AI list is able to choose when to pause and yield control back
 to the game engine. This is done using the yield command. When yielding, the
 AI list is declaring that it's done for this frame. The game engine will
 continue the AI list from the next command in a later frame.
 Any time there's a loop, there must be a yield inside it otherwise the game
 would soft lock. Yields should also be done around relatively CPU heavy
 operations such as when spawning characters in bulk.

//### Labels, If Statements and Loops
==============================================================================
 AI lists lack native language constructs such as if/else/endif and while
 loops, however they do have primitive if/goto statements which can be used to
 achieve the same effect, albeit with less readable code.

 The primitive building blocks are:

     Labels: A label is a marker in the AI list. It is given a number so it can
             be identified. This number should be unique if it marks the start
             of a while loop. If it's the destination of an if statement then it
             can be a reused number.

     Goto Next: Jumps to the next label with the given ID.

     Goto First: Jumps to the first label in the AI list with the given ID. These
                 are used for loops.

 IF statements: Many commands will check for a condition then jump to the next
                label with the given ID if the condition passes. If the
                condition fails execution continues from the next command as
                normal.

 TRY statements: These commands make the character attempt to do something and
                 then go to the label if successful, otherwise execution
                 continues from the next command. An example is pathfinding;
                 if the character can't find a path to the destination then it
                 will fail.

 This project provides some macros to help give some structure to the AI lists:

    DO: Is just the same as declaring a label followed by yield.

    LOOP: Is literally just a GotoFirst, but LOOP was a more meaningful name
          given the intention.

    CONTINUE: Used when a loop has multiple points that jump back to the top of
              the loop. Like LOOP, it's also the same as a GotoFirst but with a
              more meaningful name.

    BREAK: Used then we want to exit a loop, the lable given should be below as
           this is literally a GotoNext but with a more meaningful name.

//### Co-Ordinate System
==============================================================================

 The N64 uses the right-handed coordinate system as do most others.
 In the right-handed system, the Z axis points out toward the viewer.
 However, The view coordinate system puts the view (camera) at the point of
 origin and places the direction of the view along the Z-axis. This means X
 "points left" according to Bond and other Entities.
 This is also known as North-counterclockwise convention.

 GE will also turn Negative angles into positive angles for AI
 so -90 becomes 270.

     Ortho View
                    90 Y+. Azimuth
                        /|\
                      .''|''
                     '   |
                    -    |
                   .     |
                         |  S  180
                  E 270  |  /
                      '-.|/`
                -      /' '''--..
                .    /'          ''--..     .
              0 .  /'                  ''--:.`.
                ./`                       :----' X+ W 90
            |'-.`
            |    `-
         Z+ '''''''' N 0


     10x10 Grid showing angles at distance from origin (Chr)

       45  39  31  22  11 ^ 349 338 329 321 315
       51  45  37  27  14 0 346 333 323 315 309
       59  53  45  34  18 | 342 326 315 307 301
       68  63  56  45  27 | 333 315 304 297 292
       79  76  72  63  45 | 315 297 288 284 281
       90 <-------------------------------- -90
      101 104 108 117 135 | 225 243 252 256 259
      112 117 124 135 154 | 206 225 236 243 248
      121 127 135 146 162 1 198 214 225 233 239
      129 135 143 154 166 8 194 206 217 225 231
      135 141 149 158 169 0 191 202 211 219 225


 Calling Angle Commands such as AngleToBondGreaterThan will therefore accept
 angles in a Counter-Clockwise rotation from 0 to 360 (or 0 - 6.28 Radian)

 ===========================================================================
*/

#ifndef _BONDAICOMMANDS_H_
#define _BONDAICOMMANDS_H_
#include <ultra64.h>



// Reverse endieness, to write things like 0x700 to be translated into 0x00, 0x07.
// This is not compatible with aicommands2.h
#define CharArrayFrom16Rev(input) (input) & 0x00FF, ((input) & 0xFF00) >> 8
#define CharArrayFrom24Rev(input) (input) & 0x0000FF, ((input) & 0x00FF00) >> 8, ((input) & 0xFF0000) >> 16
#define CharArrayFrom32Rev(input) (input) & 0x000000FF, ((input) & 0x0000FF00) >> 8, ((input) & 0x00FF0000) >> 16, ((input) & 0xFF000000) >> 24


 // "standard" aicommands2.h definition
#define CharArrayFrom16(input) ((input) & 0xFF00) >> 8, (input) & 0x00FF
#define CharArrayFrom24(input) ((input) & 0xFF0000) >> 16, ((input) & 0x00FF00) >> 8, (input) & 0x0000FF
#define CharArrayFrom32(input) ((input) & 0xFF000000) >> 24, ((input) & 0x00FF0000) >> 16, ((input) & 0x0000FF00) >> 8, (input) & 0x000000FF

#define AI_LIST_GLOBAL_START 0x0000
#define AI_LIST_CHR_START 0x0401
#define AI_LIST_OBJ_START 0x1000

// Print Helpful Compile-time error messages
#if defined(__INTELLISENSE__)
#    define AI_ERR_SUB (GAILIST_DEAD_AI)
#    define AI_ERR_NOTSUB (GAILIST_DEAD_AI)
#    define AI_ERR_NOTCHR (GAILIST_DEAD_AI)
#    define AI_ERR_NO_THIS 1
#else
#    define AI_ERR_SUB (('E','R','R','O','R',':',' ','A','I','_','L','I','S','T',' ','I','S',' ','A',' ','S','U','B','R','O','U','T','I','N','E',' ','O','R',' ','N','O','T',' ','F','O','R',' ','C','H','R'), 1)
#    define AI_ERR_NOTSUB (('E','R','R','O','R',':',' ','A','I','_','L','I','S','T',' ','N','O','T',' ','A',' ','S','U','B','R','O','U','T','I','N','E',' ','O','R',' ','N','O','T',' ','F','O','R',' ','C','H','R'), 1)
#    define AI_ERR_NOTCHR (('E','R','R','O','R',':',' ','A','I','_','L','I','S','T',' ','N','O','T',' ','F','O','R',' ','C','H','R'), 1)
#    define AI_ERR_NO_THIS ((('E','R','R','O','R',':',' ','C','a','n','n','o','t',' ','C','a','l','l',' ','A','I','_','L','I','S','T',' ','w','i','t','h','o','u','t',' ','d','e','f','i','n','i','n','g',' ','T','H','I','S',' ','f','o','r',' ','r','e','t','u','r','n'),1))\

#endif


/*=============================================================================
// global ai lists - gailists
//===========================================================================*/

/**
 * Is the called AI List a subroutine (will it return)
 * Per Setup Subroutines should be added to SETUPSUBROUTINES at the top of the
 * setup.
 * eg
 * #define SETUPSUBROUTINES(ID) (ID == ACTIVATE_OBJECT) |\
 */
#ifndef SETUPSUBROUTINES
/* Cada configuracion de nivel puede redefinirla con sus propias subrutinas. */
#define SETUPSUBROUTINES(ID) 0
#endif
#define isSubroutine(ID) ((ID == GAILIST_PLAY_IDLE_ANIMATION) |\
                            (ID == GAILIST_BASH_KEYBOARD) | \
                            (ID == GAILIST_ATTACK_BOND) | \
                            (ID == GAILIST_RUN_TO_BOND) | \
                            (ID == GAILIST_STARTLE_AND_RUN_TO_BOND) | \
                            (ID == GAILIST_WAIT_ONE_SECOND) | \
                            (SETUPSUBROUTINES(ID)))


typedef enum GAILISTID
{
    /**
      Try aiming at bond, otherwise do nothing
      @return No Return - AI List can only be changed by a 3rd party via SetChrAiList
     */
    GAILIST_AIM_AT_BOND,

    /**
      Dead or Removed AI.
      Use when AI has no more to do (or use YIELD_FOREVER)
      @return No Return - AI List can only be changed by a 3rd party via SetChrAiList
    */
    GAILIST_DEAD_AI,

    /**
      Stand Guard and Kill Time or patrol (Not typicaly used for patrolling).
      While killing time, play Idle animations
      On detecting Bond, Send a clone OR Run to Bond and Attack.
      This AI List is used by nearly all guards either as default or as a result
      of detecting Bond or finnishing their assigned behaivior.
      @return No Return - AI List can only be changed by a 3rd party via SetChrAiList
     */
    GAILIST_STANDARD_GUARD,

    /**
      Play one random idle animation
      @return to caller if called with CALL
      -or-
      return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_PLAY_IDLE_ANIMATION,

    /**
      Bash that Keyboard once with a random animation
      @return to caller if called with CALL
      -or-
      return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_BASH_KEYBOARD,

    /**
      Stand Guard Statically (No Clones, No animations) or patrol.
      On detecting Bond (sight/near-miss only), Act like a Standard Guard.
      @return to Standard Guard
     */
    GAILIST_SIMPLE_GUARD_DEAF,

    /**
      Attack Bond once via 1 random animation
      @return to caller if called with CALL
      -or-
      return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_ATTACK_BOND,

    /**
      Stand Guard Statically (No Clones, No animations) or patrol (Typical use of this type).
      On detecting Bond, Act like a Standard Guard.
      @return to Standard Guard
     */
    GAILIST_SIMPLE_GUARD,

    /**
      Run to bond and fire if seen, otherwise wait.
      @return to caller if called with CALL
      -or-
      return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_RUN_TO_BOND,

    /**
      Stand Guard Statically (No Clones, No animations) or patrol.
      On detecting Bond, Run to padpreset1 and activate alarm.
      Act like a Standard Guard thereafter
      @return to Standard Guard
     */
    GAILIST_SIMPLE_GUARD_ALARM_RAISER,

    /**
      Startle character then Run To Bond
      @return to caller if called with CALL
      -or-
      return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_STARTLE_AND_RUN_TO_BOND,

     /**
      If Calling Chr NOT been seen, Send Clone after Bond, otherwise Act like a
      Standard Guard
      @return to Standard Guard
     */
    GAILIST_TRY_CLONE_SEND_OR_RUN_TO_BOND,

    /**
      Run to bond then act like a Standard Guard
      @return to Standard Guard
     */
    GAILIST_STANDARD_CLONE,

    /**
       Persistently chase Bond and Attack (halt randomly)
       @return No Return - AI List can only be changed by a 3rd party via SetChrAiList
     */
    GAILIST_PERSISTENTLY_CHASE_AND_ATTACK_BOND,

    /**
      Wait for one second then return
      @return to caller if called with CALL -or- return to List set by SetReturnAiList - If not set will crash
     */
    GAILIST_WAIT_ONE_SECOND,

    /**
      Exit level and set BG AI to nothing
      @return No Return - AI is Dead
     */
    GAILIST_END_LEVEL,

    /**
      Draw TT33, Aim and fire.
      Act like a Standard Guard thereafter
      @return to Standard Guard
     */
    GAILIST_DRAW_TT33_AND_ATTCK_BOND,

    /**
      Remove Calling chr and set AI to nothing
      @return No Return - AI is dead
     */
    GAILIST_REMOVE_CHR
} GAILISTID;

#ifdef AIPARSE
char *GAILIST_ToString[] = {
    "GAILIST_AIM_AT_BOND",
    "GAILIST_DEAD_AI",
    "GAILIST_STANDARD_GUARD",
    "GAILIST_PLAY_IDLE_ANIMATION",
    "GAILIST_BASH_KEYBOARD",
    "GAILIST_SIMPLE_GUARD_DEAF",
    "GAILIST_ATTACK_BOND",
    "GAILIST_SIMPLE_GUARD",
    "GAILIST_RUN_TO_BOND",
    "GAILIST_SIMPLE_GUARD_ALARM_RAISER",
    "GAILIST_STARTLE_AND_RUN_TO_BOND",
    "GAILIST_TRY_CLONE_SEND_OR_RUN_TO_BOND",
    "GAILIST_STANDARD_CLONE",
    "GAILIST_PERSISTENTLY_CHASE_AND_ATTACK_BOND",
    "GAILIST_WAIT_ONE_SECOND",
    "GAILIST_END_LEVEL",
    "GAILIST_DRAW_TT33_AND_ATTCK_BOND",
    "GAILIST_REMOVE_CHR"};

#endif


/*===========================================================================*/

/*=============================================================================
## command bitfield flags and common settings
//===========================================================================*/

// command 0A - animation flags
#define ANIM_MIRROR                     0x01 /* Mirror animation*/
#define ANIM_UNKNOWN                    0x02 /* ?? (cancels no translation flag)*/
#define ANIM_LOOP_HOLD_LAST_FRAME       0x04 /* Loop/hold last frame (required for reverse flag)*/
#define ANIM_PLAY_SFX                   0x08 /* Play sneeze sfx with animation 9f (triggers 50% of the time)*/
#define ANIM_IDLE_POSE_WHEN_COMPLETE    0x10 /* Idle pose after animation has completed (does not work with looping animations)*/
#define ANIM_TRANSLATION_SCALE_4X       0x20 /* Translation scale multiplier x4 (used for dam and cradle cinema)*/
#define ANIM_NO_TRANSLATION             0x40 /* No translation*/
#define ANIM_REVERSE_LOOPING_ANIMATION  0x80 /* Reverse animation (only for looped animations)*/

#define ANIM_DEFAULT_INTERPOLATION      0x10 /* Use this if interpolation value isn't important*/

// command 14/15/16/17 - target flags
#define TARGET_BOND                     0x0001 /* Set target to bond (ignores target argument)*/
#define TARGET_FRONT_OF_CHR             0x0002 /* Set target to front of chr*/
#define TARGET_CHR                      0x0004 /* Set target type to chr_num*/
#define TARGET_PAD                      0x0008 /* Set target type to pad*/
#define TARGET_COMPASS                  0x0010 /* Set target to compass direction (hex) N: 0000 E: C000 S: 8000: W: 4000*/
#define TARGET_AIM_ONLY                 0x0020 /* Aim at target instead of firing*/
#define TARGET_DONTTURN                 0x0040 /* Limits target to 180 degrees in front of guard (cannot be used with TARGET_BOND flag)*/

// command 18/19 - target body part values
typedef enum HITTARGET
{
    HIT_NULL_PART,          /* Null part, no reaction - 1x damage*/
    HIT_LEFT_FOOT,          /* Left foot              - 1x damage*/
    HIT_LEFT_LEG,           /* Left leg               - 1x damage*/
    HIT_LEFT_THIGH,         /* Left thigh             - 1x damage*/
    HIT_RIGHT_FOOT,         /* Right foot             - 1x damage*/
    HIT_RIGHT_LEG,          /* Right leg              - 1x damage*/
    HIT_RIGHT_THIGH,        /* Right thigh            - 1x damage*/
    HIT_PELVIS,             /* Pelvis                 - 1x damage*/
    HIT_HEAD,               /* Head                   - 4x damage*/
    HIT_LEFT_HAND,          /* Left hand              - 1x damage*/
    HIT_LEFT_ARM,           /* Left arm               - 1x damage*/
    HIT_LEFT_SHOULDER,      /* Left shoulder          - 1x damage*/
    HIT_RIGHT_HAND,         /* Right hand             - 1x damage*/
    HIT_RIGHT_ARM,          /* Right arm              - 1x damage*/
    HIT_RIGHT_SHOULDER,     /* Right shoulder         - 1x damage*/
    HIT_CHEST,              /* Chest                  - 2x damage*/
    HIT_GUN         = 0x64, /* GUN                    - 0x damage*/
    HIT_HAT         = 0x6E, /* HAT                    - 0x damage*/
    HIT_GENERAL     = 0xC8,
    HIT_GENERALHALF = 0xC9
} HITTARGET;

#ifdef AIPARSE
char *HITTARGET_ToString[] = {
    "HIT_NULL_PART",      /* Null part, no reaction - 1x damage*/
    "HIT_LEFT_FOOT",      /* Left foot              - 1x damage*/
    "HIT_LEFT_LEG",       /* Left leg               - 1x damage*/
    "HIT_LEFT_THIGH",     /* Left thigh             - 1x damage*/
    "HIT_RIGHT_FOOT",     /* Right foot             - 1x damage*/
    "HIT_RIGHT_LEG",      /* Right leg              - 1x damage*/
    "HIT_RIGHT_THIGH",    /* Right thigh            - 1x damage*/
    "HIT_PELVIS",         /* Pelvis                 - 1x damage*/
    "HIT_HEAD",           /* Head                   - 4x damage*/
    "HIT_LEFT_HAND",      /* Left hand              - 1x damage*/
    "HIT_LEFT_ARM",       /* Left arm               - 1x damage*/
    "HIT_LEFT_SHOULDER",  /* Left shoulder          - 1x damage*/
    "HIT_RIGHT_HAND",     /* Right hand             - 1x damage*/
    "HIT_RIGHT_ARM",      /* Right arm              - 1x damage*/
    "HIT_RIGHT_SHOULDER", /* Right shoulder         - 1x damage*/
    "HIT_CHEST",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
    "25",
    "26",
    "27",
    "28",
    "29",
    "30",
    "31",
    "32",
    "33",
    "34",
    "35",
    "36",
    "37",
    "38",
    "39",
    "40",
    "41",
    "42",
    "43",
    "44",
    "45",
    "46",
    "47",
    "48",
    "49",
    "50",
    "51",
    "52",
    "53",
    "54",
    "55",
    "56",
    "57",
    "58",
    "59",
    "60",
    "61",
    "62",
    "63",
    "64",
    "65",
    "66",
    "67",
    "68",
    "69",
    "70",
    "71",
    "72",
    "73",
    "74",
    "75",
    "76",
    "77",
    "78",
    "79",
    "80",
    "81",
    "82",
    "83",
    "84",
    "85",
    "86",
    "87",
    "88",
    "89",
    "90",
    "91",
    "92",
    "93",
    "94",
    "95",
    "96",
    "97",
    "98",
    "99",
    "HIT_GUN", /* GUN                    - 0x damage*/
    "101",
    "102",
    "103",
    "104",
    "105",
    "106",
    "107",
    "108",
    "109",
    "HIT_HAT", /* HAT                    - 0x damage*/
    "111",
    "112",
    "113",
    "114",
    "115",
    "116",
    "117",
    "118",
    "119",
    "120",
    "121",
    "122",
    "123",
    "124",
    "125",
    "126",
    "127",
    "128",
    "129",
    "130",
    "131",
    "132",
    "133",
    "134",
    "135",
    "136",
    "137",
    "138",
    "139",
    "140",
    "141",
    "142",
    "143",
    "144",
    "145",
    "146",
    "147",
    "148",
    "149",
    "150",
    "151",
    "152",
    "153",
    "154",
    "155",
    "156",
    "157",
    "158",
    "159",
    "160",
    "161",
    "162",
    "163",
    "164",
    "165",
    "166",
    "167",
    "168",
    "169",
    "170",
    "171",
    "172",
    "173",
    "174",
    "175",
    "176",
    "177",
    "178",
    "179",
    "180",
    "181",
    "182",
    "183",
    "184",
    "185",
    "186",
    "187",
    "188",
    "189",
    "190",
    "191",
    "192",
    "193",
    "194",
    "195",
    "196",
    "197",
    "198",
    "199",
    "HIT_GENERAL",
    "HIT_GENERALHALF"};

#endif
// command 68 - door states
#define AI_DOOR_STATE_CLOSED  0x01 /* Closed*/
#define AI_DOOR_STATE_OPEN    0x02 /* Opened*/
#define AI_DOOR_STATE_CLOSING 0x04 /* Closing*/
#define AI_DOOR_STATE_OPENING 0x08 /* Opening*/
#ifdef AIPARSE
char *DOORSTATE_ToString[] = {
    " 0",                    // undefined
    " AI_DOOR_STATE_CLOSED", /* Closed*/
    " AI_DOOR_STATE_OPEN",   /* Opened*/
    " AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_CLOSING", /* Closing*/
    " AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED ",
    " AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_OPENING", /* Opening*/
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSED",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSING",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSING AI_DOOR_STATE_OPEN",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED",
    " AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_OPEN"};
#endif
// command BD/BE - spawn flags
#define SPAWN_SUNGLASSES                0x00000001 /* Sunglasses*/
#define SPAWN_SUNGLASSES_RANDOM         0x00000002 /* Sunglasses (random, 50% of the time)*/
#define SPAWN_00000004                  0x00000004 /* Unknown*/
#define SPAWN_00000008                  0x00000008 /* unknown*/
#define SPAWN_IGNORE_PAD_SIGHT_CHECK    0x00000010 /* Ignore check for pad within view (force spawn)*/
#define SPAWN_00000020                  0x00000020 /* unknown*/
#define SPAWN_00000040                  0x00000040 /* unknown*/
#define SPAWN_00000080                  0x00000080 /* unknown*/
#define SPAWN_00000100                  0x00000100 /* unknown*/
#define SPAWN_00000200                  0x00000200 /* unknown*/
#define SPAWN_00000400                  0x00000400 /* unknown*/
#define SPAWN_00000800                  0x00000800 /* unknown*/
#define SPAWN_00001000                  0x00001000 /* unknown*/
#define SPAWN_00002000                  0x00002000 /* unknown*/
#define SPAWN_00004000                  0x00004000 /* unknown*/
#define SPAWN_00008000                  0x00008000 /* unknown*/
#define SPAWN_00010000                  0x00010000 /* unknown*/
#define SPAWN_00020000                  0x00020000 /* unknown*/
#define SPAWN_00040000                  0x00040000 /* unknown*/
#define SPAWN_00080000                  0x00080000 /* unknown*/
#define SPAWN_00100000                  0x00100000 /* unknown*/
#define SPAWN_00200000                  0x00200000 /* unknown*/
#define SPAWN_00400000                  0x00400000 /* unknown*/
#define SPAWN_00800000                  0x00800000 /* unknown*/
#define SPAWN_01000000                  0x01000000 /* unknown*/
#define SPAWN_02000000                  0x02000000 /* unknown*/
#define SPAWN_04000000                  0x04000000 /* unknown*/
#define SPAWN_08000000                  0x08000000 /* unknown*/
#define SPAWN_10000000                  0x10000000 /* unknown*/
#define SPAWN_20000000                  0x20000000 /* unknown*/
#define SPAWN_40000000                  0x40000000 /* unknown*/
#define SPAWN_80000000                  0x80000000 /* unknown*/

// command D7 - hud flags
#define HUD_HIDE_ALL                    0x00 /* Hide all*/
#define HUD_SHOW_TEXT_TOP               0x01 /* Don't hide top text*/
#define HUD_SHOW_TEXT_BOTTOM            0x02 /* Don't hide bottom text*/
#define HUD_SHOW_HUD_COUNTDOWN          0x04 /* Don't hide hud countdown*/

/*===========================================================================*/

/* SWITCH y AND dependian de como el preprocesador de IDO expandia argumentos con comas;
 * las listas que los usaban estan expandidas a mano en codigo/personajes/datos_ia.c. */

#include "personajes/comandos_ia_2.h"
#include "comandos_ia_bond/parte_02_CharArrayFrom16Rev.h"
#include "comandos_ia_bond/parte_03_CharArrayFrom16Rev.h"
#include "comandos_ia_bond/parte_04_continuacion.h"
#include "comandos_ia_bond/parte_05_CharArrayFrom16Rev.h"
#include "comandos_ia_bond/parte_06_CharArrayFrom16Rev.h"
#endif


