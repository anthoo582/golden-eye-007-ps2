
//==============================================================================
//## END LEVEL
//==============================================================================


/*******************************************************************************
  Exits the level
********************************************************************************
  @exception: Recommend not to use this command, instead use GAILIST_END_LEVEL for
        exit cutscene ailist.
        Retail game has a glitch with hires mode that needs to execute this
        command in a loop, check Cuba's 1000 List
*******************************************************************************/
#define EndLevel()  \
                    AI_EndLevel  ,

#define AI_EndLevel_LENGTH   (AICMDSIZE    )



//==============================================================================
//# CINEMATICS
//==============================================================================
/*******************************************************************************
  Prepare to Transition to bond from Camera
*******************************************************************************/
#define   CameraTransitionToBond()         Yield()        Yield()        Yield()


/*******************************************************************************
  Prepare to Transition from bond to Camera
*******************************************************************************/
#define   CameraTransitionFromBond()         BondHideWeapons()        Yield()        Yield()        Yield()


//==============================================================================
//## CAMERA RETURN TO BOND
//==============================================================================


/*******************************************************************************
  Switch back to first person view
********************************************************************************
  @exception: Unused command, never used in retail game.
        Tagged items within inventory will become invalid after command - only
        weapons are safe.
        Must have 3 Yield commands before executing this command or else
        engine will crash on console (use CameraTransitionToBond).
        Mission time is resumed on return to first person view
*******************************************************************************/
#define CameraReturnToBond()  \
                    AI_CameraReturnToBond  ,

#define AI_CameraReturnToBond_LENGTH   (AICMDSIZE    )



# 10102 "src/aicommands.def"
//POLYMORPHS
//==============================================================================
//## CAMERA LOOK AT BOND FROM PAD
//==============================================================================


/*******************************************************************************
  Change view to PAD and look at Bond
********************************************************************************
  @exception: Must have a BondHideWeapons and 3 Yield commands before executing
        or else engine will crash on console (use CameraTransitionFromBond).
        If camera mode is already in third person then you do NOT need to
        do the above.
        Mission time is paused while in third person
*******************************************************************************/
#define CameraLookAtBondFromPad(PAD)  \
                    AI_CameraLookAtBondFromPad  ,  \
                    CharArrayFrom16(PAD) ,

#define AI_CameraLookAtBondFromPad_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## CAMERA SWITCH
//==============================================================================


/*******************************************************************************
  Change view to tagged cameras position and rotation
********************************************************************************
  @exception: Must have a BondHideWeapons and 3 Yield commands before executing
        or else engine will crash on console (use CameraTransitionFromBond).
        If camera mode is already in third person then you do NOT need to
        do the above
        Only look at Bond if flag is set.
        Unused flag may have separated look at Bond as x/y flags instead of
        a single flag - for retail unused flag does nothing
        Mission time is paused while in third person
*******************************************************************************/
#define CameraSwitch(OBJECT_TAG, LOOK_AT_BOND_FLAG, UNUSED_FLAG)  \
                    AI_CameraSwitch  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom16(LOOK_AT_BOND_FLAG) , \
                    CharArrayFrom16(UNUSED_FLAG) ,

#define AI_CameraSwitch_LENGTH   (AICMDSIZE +1   +2   +2    )



//==============================================================================
//## IF BOND Y POS LESS THAN
//==============================================================================


/*******************************************************************************
  If Bond's y axis position < Y_POS
********************************************************************************
  @return     Continue execution from LABEL if TRYE
  @param Y_POS signed Integer
  @exception: Checks if Bond's y axis is below Y_POS.
        Uses world units. (scale is 1:1 to in-game position.)
        Bond's point of view is accounted for by command (like debug's manpos)
*******************************************************************************/
#define IFBondYPosLessThan(Y_POS, GOTOLABEL)  \
                    AI_IFBondYPosLessThan  ,  \
                    CharArrayFrom16(Y_POS) , \
                    GOTOLABEL ,

#define AI_IFBondYPosLessThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## HUD HIDE AND LOCK CONTROLS AND PAUSE MISSION TIME
//==============================================================================


/*******************************************************************************
  hide hud elements, lock player controls and pause mission time
********************************************************************************
  @param BITFIELD use HUD_# flags to hide indavidual Hud Elements
  @exception: Will not hide element on command execution.
        This is needed for dialog/HUD countdown while in cinema mode.
        Flags can be combined together to show multiple elements.
        Sequential executions of HUD_HIDE can be used to hide more elements,
        but once an element has been hidden it cannot be shown again until
        HUD_SHOW_ALL is executed.
        Bond can take damage while in locked state.
        Mission time is paused while in locked state
*******************************************************************************/
#define BondDisableControl(BITFIELD)  \
                    AI_BondDisableControl  ,  \
                    BITFIELD ,

#define AI_BondDisableControl_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## HUD SHOW ALL AND UNLOCK CONTROLS AND RESUME MISSION TIME
//==============================================================================


/*******************************************************************************
  Show all hud elements, unlock player control and resume mission time
********************************************************************************
  @exception: Should only be executed after HUD_HIDE_AND_LOCK_CONTROLS
        Mission time is resumed
*******************************************************************************/
#define BondEnableControl()  \
                    AI_BondEnableControl  ,

#define AI_BondEnableControl_LENGTH   (AICMDSIZE    )



//==============================================================================
//## CHR TRY TELEPORTING TO PAD
//==============================================================================


/*******************************************************************************
  Teleport chr to PAD
********************************************************************************
  @return     Continue execution from LABEL if Successful
*******************************************************************************/
#define TRYTeleportingChrToPad(CHR_NUM, PAD, GOTOLABEL)  \
                    AI_TRYTeleportingChrToPad  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_TRYTeleportingChrToPad_LENGTH   (AICMDSIZE +1   +2   +1    )



# 10426 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Teleport chr to PAD
********************************************************************************
  @return     Continue execution from LABEL if Successful
*******************************************************************************/
#define TRYTeleportingMeToPad(PAD, GOTOLABEL)  \
                TRYTeleportingChrToPad(CHR_SELF, PAD, GOTOLABEL)



# 10433 "src/aicommands.def"
//==============================================================================
//## SCREEN FADE TO BLACK
//==============================================================================


/*******************************************************************************
  Fades the screen out to black
********************************************************************************
  @exception: Fade duration is 1 second
*******************************************************************************/
#define ScreenFadeToBlack()  \
                    AI_ScreenFadeToBlack  ,

#define AI_ScreenFadeToBlack_LENGTH   (AICMDSIZE    )



//==============================================================================
//## SCREEN FADE FROM BLACK
//==============================================================================


/*******************************************************************************
  Fades the screen from black
********************************************************************************
  @exception: Fade duration is 1 second
*******************************************************************************/
#define ScreenFadeFromBlack()  \
                    AI_ScreenFadeFromBlack  ,

#define AI_ScreenFadeFromBlack_LENGTH   (AICMDSIZE    )



//==============================================================================
//## IF SCREEN FADE COMPLETED
//==============================================================================


/*******************************************************************************
  When screen fade has completed (from/to black)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Fade duration is 1 second
*******************************************************************************/
#define IFScreenFadeCompleted(GOTOLABEL)  \
                    AI_IFScreenFadeCompleted  ,  \
                    GOTOLABEL ,

#define AI_IFScreenFadeCompleted_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## CHR HIDE ALL
//==============================================================================


/*******************************************************************************
  Hide all characters in level - including Bond's third person model.
********************************************************************************
  @exception: Hidden characters will halt their AI List execution until unhidden
        Execute this before switching to exit camera or Bond will disappear
*******************************************************************************/
#define HideAllChrs()  \
                    AI_HideAllChrs  ,

#define AI_HideAllChrs_LENGTH   (AICMDSIZE    )



//==============================================================================
//## CHR SHOW ALL
//==============================================================================


/*******************************************************************************
  Show all characters previously hidden by HideAllChrs
*******************************************************************************/
#define ShowAllChrs()  \
                    AI_ShowAllChrs  ,

#define AI_ShowAllChrs_LENGTH   (AICMDSIZE    )



//==============================================================================
//# CINEMATICS END
//==============================================================================
//==============================================================================
//## DOOR OPEN INSTANT
//==============================================================================


/*******************************************************************************
  Instantly open tagged door
********************************************************************************
  @exception: Mostly used for cutscenes, does NOT trigger door opening sfx.
        Open tagged door even if locked
*******************************************************************************/
#define DoorOpenInstant(OBJECT_TAG)  \
                    AI_DoorOpenInstant  ,  \
                    OBJECT_TAG ,

#define AI_DoorOpenInstant_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## CHR REMOVE ITEM IN HAND
//==============================================================================


/*******************************************************************************
  Remove the item held by HAND_INDEX
********************************************************************************
  @exception: Does NOT drop item, instead clears holding item flag for HAND_INDEX
*******************************************************************************/
#define ChrRemoveItemInHand(CHR_NUM, HAND_INDEX)  \
                    AI_ChrRemoveItemInHand  ,  \
                    CHR_NUM , \
                    HAND_INDEX ,

#define AI_ChrRemoveItemInHand_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF NUMBER OF ACTIVE PLAYERS LESS THAN
//==============================================================================


/*******************************************************************************
  If the number of active players < NUMBER
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Single player always has a total of active players set to 1
*******************************************************************************/
#define IfNumberOfActivePlayersLessThan(NUMBER, GOTOLABEL)  \
                    AI_IfNumberOfActivePlayersLessThan  ,  \
                    NUMBER , \
                    GOTOLABEL ,

#define AI_IfNumberOfActivePlayersLessThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If Single Player
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFSinglePlayer(GOTOLABEL)  \
                IfNumberOfActivePlayersLessThan(2, GOTOLABEL)



# 10765 "src/aicommands.def"
//==============================================================================
//## IF BOND ITEM TOTAL AMMO LESS THAN
//==============================================================================


/*******************************************************************************
  If Bond's total ammo for item < AMMO_TOTAL
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param AMMO_TOTAL singed char includes loaded gun + reserve
*******************************************************************************/
#define IFBondItemTotalAmmoLessThan(ITEM_NUM, AMMO_TOTAL, GOTOLABEL)  \
                    AI_IFBondItemTotalAmmoLessThan  ,  \
                    ITEM_NUM , \
                    AMMO_TOTAL , \
                    GOTOLABEL ,

#define AI_IFBondItemTotalAmmoLessThan_LENGTH   (AICMDSIZE +1   +1   +1    )



//==============================================================================
//## BOND EQUIP ITEM
//==============================================================================


/*******************************************************************************
  Forces Bond to equip an item - only works in first person
********************************************************************************
  @exception: Can be used for any item, even if Bond does NOT have it in inventory
*******************************************************************************/
#define BondEquipItem(ITEM_NUM)  \
                    AI_BondEquipItem  ,  \
                    ITEM_NUM ,

#define AI_BondEquipItem_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## BOND EQUIP ITEM CINEMA
//==============================================================================


/*******************************************************************************
  Forces Bond to equip an item - only works in third person (cinema)
********************************************************************************
  @exception: Can be used for any item, even if Bond does NOT have it in inventory
*******************************************************************************/
#define BondEquipItemCinema(ITEM_NUM)  \
                    AI_BondEquipItemCinema  ,  \
                    ITEM_NUM ,

#define AI_BondEquipItemCinema_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## BOND SET LOCKED VELOCITY
//==============================================================================


/*******************************************************************************
  Forces Bond to move in X/Z direction
********************************************************************************
  @param X/Z_SPEED60 is number of world units per tick (1 = 0.6m/s)
  @exception: Only works when Bond has been locked by HUD_HIDE_AND_LOCK_CONTROLS.
        Used for dam jump.
        Uses world units. (scale is 1:1 to in-game position.)
*******************************************************************************/
#define BondSetLockedVelocity(X_SPEED60, Z_SPEED60)  \
                    AI_BondSetLockedVelocity  ,  \
                    X_SPEED60 , \
                    Z_SPEED60 ,

#define AI_BondSetLockedVelocity_LENGTH   (AICMDSIZE +1   +1    )



# 10911 "src/aicommands.def"
//==============================================================================
//## IF OBJECT IN ROOM WITH PAD
//==============================================================================


/*******************************************************************************
  If tagged object in the same room with PAD
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectInRoomWithPad(OBJECT_TAG, PAD, GOTOLABEL)  \
                    AI_IFObjectInRoomWithPad  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFObjectInRoomWithPad_LENGTH   (AICMDSIZE +1   +2   +1    )



//==============================================================================
//## IF GUARD IS FIRING AND LOCKED FORWARD
//==============================================================================


/*******************************************************************************
  If guard is in firing state (ACT_ATTACK) and TARGET_180_RANGE is set
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFImFiringAndLockedForward(GOTOLABEL)  \
                    AI_IFImFiringAndLockedForward  ,  \
                    GOTOLABEL ,

#define AI_IFImFiringAndLockedForward_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD IS FIRING
//==============================================================================


/*******************************************************************************
  If guard is in firing state (ACT_ATTACK)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFImFiring(GOTOLABEL)  \
                    AI_IFImFiring  ,  \
                    GOTOLABEL ,

#define AI_IFImFiring_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## SWITCH ENVIRONMENT
//==============================================================================


/*******************************************************************************
  Instantly switch Sky to the Alternative Sky
********************************************************************************
  @exception: Can NOT be stopped after executing.
        Level must have a Sky assigned or will crash!
*******************************************************************************/
#define SwitchSky()  \
                    AI_SwitchSky  ,

#define AI_SwitchSky_LENGTH   (AICMDSIZE    )



# 11074 "src/aicommands.def"
//==============================================================================
//## TRIGGER FADE AND EXIT LEVEL ON BUTTON PRESS
//==============================================================================


/*******************************************************************************
  If player pressed any button, fade to black and exit level
********************************************************************************
  @exception: This command activates a state where game will fade to black when
        button input is detected from controller 1.
        Does NOT pause mission time
*******************************************************************************/
#define TriggerFadeAndExitLevelOnButtonPress()  \
                    AI_TriggerFadeAndExitLevelOnButtonPress  ,

#define AI_TriggerFadeAndExitLevelOnButtonPress_LENGTH   (AICMDSIZE    )



//==============================================================================
//## IF BOND IS DEAD
//==============================================================================


/*******************************************************************************
  If Bond has died/been killed
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFBondIsDead(GOTOLABEL)  \
                    AI_IFBondIsDead  ,  \
                    GOTOLABEL ,

#define AI_IFBondIsDead_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## BOND DISABLE DAMAGE AND PICKUPS
//==============================================================================


/*******************************************************************************
  Disables Bond damage and ability to pick up items
********************************************************************************
  @exception: Commonly used for level exit AI Lists - prevents Bond dying after
        triggering exit cutscene.
        Use IF_BOND_DAMAGE_AND_PICKUPS_DISABLED to check if flag is set on
*******************************************************************************/
#define BondDisableDamageAndPickups()  \
                    AI_BondDisableDamageAndPickups  ,

#define AI_BondDisableDamageAndPickups_LENGTH   (AICMDSIZE    )



# 11184 "src/aicommands.def"
//==============================================================================
//## BOND HIDE WEAPONS
//==============================================================================


/*******************************************************************************
  Set Bond's left/right weapons to be invisible
*******************************************************************************/
#define BondHideWeapons()  \
                    AI_BondHideWeapons  ,

#define AI_BondHideWeapons_LENGTH   (AICMDSIZE    )



//==============================================================================
//## CAMERA ORBIT PAD
//==============================================================================


/*******************************************************************************
  Change view to orbit a pad with set speed
********************************************************************************
  @param LAT_DISTANCE: Unsigned camera distance from pad in centimeters
  @param VERT_DISTANCE: Signed camera distance from pad in centimeters
  @param ORBIT_SPEED: Normalised angle -0.5 - 0 - 0.5 (8000 - 7FFF) to rotate
                      per frame. Generally stick to a low range as it is used
                      for delta timing (FF00-0100) (-0.02 - 0 - 0.02)
  @param PAD: pad for camera to target and orbit around
  @param Y_POS_OFFSET: Signed offset the relative y position for pad
                       (boom/jib)
  @param INITIAL_ROTATION: Counter-clockwise normalised angle 0 - 1.0 (65535)
  @exception: Must have a BondHideWeapons and 3 Yield commands before executing
        or else engine will crash on console (use CameraTransitionFromBond).
        If camera mode is already in third person then you do NOT need to do
        the above.
        Mission time is paused while in third person
*******************************************************************************/
#define CameraOrbitPad(LAT_DISTANCE, VERT_DISTANCE, ORBIT_SPEED60, PAD, Y_POS_OFFSET, INITIAL_ROTATION)  \
                    AI_CameraOrbitPad  ,  \
                    CharArrayFrom16(LAT_DISTANCE) , \
                    CharArrayFrom16(VERT_DISTANCE) , \
                    CharArrayFrom16(ORBIT_SPEED60) , \
                    CharArrayFrom16(PAD) , \
                    CharArrayFrom16(Y_POS_OFFSET) , \
                    CharArrayFrom16(INITIAL_ROTATION) ,

#define AI_CameraOrbitPad_LENGTH   (AICMDSIZE +2   +2   +2   +2   +2   +2    )



//==============================================================================
//## CREDITS ROLL
//==============================================================================


/*******************************************************************************
  Trigger credits crawl
********************************************************************************
  @exception: Credits text and positions are stored in setup intro struct
*******************************************************************************/
#define CreditsRoll()  \
                    AI_CreditsRoll  ,

#define AI_CreditsRoll_LENGTH   (AICMDSIZE    )



# 11313 "src/aicommands.def"
//==============================================================================
//## IF CREDITS HAS COMPLETED
//==============================================================================


/*******************************************************************************
  If credits crawl has finished
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFCreditsHasCompleted(GOTOLABEL)  \
                    AI_IFCreditsHasCompleted  ,  \
                    GOTOLABEL ,

#define AI_IFCreditsHasCompleted_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF OBJECTIVE ALL COMPLETED
//==============================================================================


/*******************************************************************************
  If all objectives for current difficulty has been completed
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Uses objective difficulty settings within setup, briefing file
        settings are not referenced.
        Ensure both setup and briefing files are consistent
*******************************************************************************/
#define IFObjectiveAllCompleted(GOTOLABEL)  \
                    AI_IFObjectiveAllCompleted  ,  \
                    GOTOLABEL ,

#define AI_IFObjectiveAllCompleted_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF FOLDER ACTOR IS EQUAL
//==============================================================================


/*******************************************************************************
  If current Bond equal to folder actor index
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: In retail release only index 0 works.
        Originally this would have checked which Bond
        (Brosnan/Connery/Moore/Dalton) is currently used, with each briefing
        folder using a different Bond likeness in-game. However Rare didn't
        have the license to use the other actor's faces so this feature was
        removed. Command is only used for Cuba (credits)
*******************************************************************************/
#define IFFolderActorIsEqual(BOND_ACTOR_INDEX, GOTOLABEL)  \
                    AI_IFFolderActorIsEqual  ,  \
                    BOND_ACTOR_INDEX , \
                    GOTOLABEL ,

#define AI_IFFolderActorIsEqual_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF BOND DAMAGE AND PICKUPS DISABLED
//==============================================================================


/*******************************************************************************
  If Bond damage and ability to pick up items disabled
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Used to check when Bond has exited level, usually to stop guards from
        spawning during mission cinema.
        Use BOND_DISABLE_DAMAGE_AND_PICKUPS to set state on
*******************************************************************************/
#define IFBondDamageAndPickupsDisabled(GOTOLABEL)  \
                    AI_IFBondDamageAndPickupsDisabled  ,  \
                    GOTOLABEL ,

#define AI_IFBondDamageAndPickupsDisabled_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## MUSIC XTRACK PLAY
//==============================================================================


/*******************************************************************************
  Play levels x track for duration
********************************************************************************
  @param SECONDS unsigned
  @param MUSIC_SLOT available music slots range is 0-3
  @exception: SECONDS_STOPPED_DURATION is used by MUSIC_XTRACK_STOP
        When a slot is stopped, the xtrack will continue to play until
        this or SECONDS_TOTAL_DURATION reaches 0.
        If you do not want this to happen, set SECONDS_STOPPED_DURATION to 0
*******************************************************************************/
#define MusicPlaySlot(MUSIC_SLOT, SECONDS_STOPPED_DURATION, SECONDS_TOTAL_DURATION)  \
                    AI_MusicPlaySlot  ,  \
                    MUSIC_SLOT , \
                    SECONDS_STOPPED_DURATION , \
                    SECONDS_TOTAL_DURATION ,

#define AI_MusicPlaySlot_LENGTH   (AICMDSIZE +1   +1   +1    )



# 11519 "src/aicommands.def"
//==============================================================================
//## MUSIC XTRACK STOP
//==============================================================================


/*******************************************************************************
  Stop currently playing x track in slot
********************************************************************************
  @param MUSIC_SLOT available music slots range is 0-3
  @exception: Use slot -1 to stop all xtrack slots instantly.
        When stopping a music slot, it will let the track continue to play
        until the seconds stopped duration time or total time
        (set by MUSIC_XTRACK_PLAY) reaches zero.
        This is ignored when using music slot -1
*******************************************************************************/
#define MusicStopSlot(MUSIC_SLOT)  \
                    AI_MusicStopSlot  ,  \
                    MUSIC_SLOT ,

#define AI_MusicStopSlot_LENGTH   (AICMDSIZE +1    )



# 11557 "src/aicommands.def"
//==============================================================================
//## TRIGGER EXPLOSIONS AROUND BOND
//==============================================================================


/*******************************************************************************
  Triggers explosions around Bond, will continue forever
********************************************************************************
  @exception: Does NOT trigger level exit or killed in action state
*******************************************************************************/
#define TriggerExplosionsAroundBond()  \
                    AI_TriggerExplosionsAroundBond  ,

#define AI_TriggerExplosionsAroundBond_LENGTH   (AICMDSIZE    )



# 11589 "src/aicommands.def"
//==============================================================================
//## IF KILLED CIVILIANS GREATER THAN
//==============================================================================


/*******************************************************************************
  If total civilians killed > CIVILIANS_KILLED
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Guards flagged with CHRFLAG_COUNT_DEATH_AS_CIVILIAN will count towards
        total when killed.
        Usually set for scientists/civilians/innocent NPCs
*******************************************************************************/
#define IFKilledCiviliansGreaterThan(CIVILIANS_KILLED, GOTOLABEL)  \
                    AI_IFKilledCiviliansGreaterThan  ,  \
                    CIVILIANS_KILLED , \
                    GOTOLABEL ,

#define AI_IFKilledCiviliansGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF CHR WAS SHOT SINCE LAST CHECK
//==============================================================================


/*******************************************************************************
  If chr was shot since last check
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Checks chr->chrflags if CHRFLAG_WAS_HIT is set.
        If true, unset flag and Goto LABEL.
        CHRFLAG_WAS_HIT is set even if guard is invincible
*******************************************************************************/
#define IFChrWasShotSinceLastCheck(CHR_NUM, GOTOLABEL)  \
                    AI_IFChrWasShotSinceLastCheck  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFChrWasShotSinceLastCheck_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## BOND KILLED IN ACTION
//==============================================================================


/*******************************************************************************
  Sets briefing status to killed in action, automatic mission failure
********************************************************************************
  @exception: Does NOT kill Bond, only changes the mission status
*******************************************************************************/
#define BondKilledInAction()  \
                    AI_BondKilledInAction  ,

#define AI_BondKilledInAction_LENGTH   (AICMDSIZE    )



# 11707 "src/aicommands.def"
//==============================================================================
//## GUARD RAISES ARMS
//==============================================================================


/*******************************************************************************
  Makes me raise my arms for half a second
*******************************************************************************/
#define RaiseArms()  \
                    AI_RaiseArms  ,

#define AI_RaiseArms_LENGTH   (AICMDSIZE    )



# 11737 "src/aicommands.def"
//==============================================================================
//## GAS LEAK AND FADE FOG
//==============================================================================


/*******************************************************************************
  Trigger gas leak event and slowly transition fog to the next fogs slot
********************************************************************************
  @exception: This command triggers a gas leak.
        For the level egypt, this command will not trigger a gas leak, but
        instead will only transition the fog.
        Can NOT be stopped after executing.
        Level must have a fog assigned or will crash!
*******************************************************************************/
#define GasLeakAndFadeFog()  \
                    AI_GasLeakAndFadeFog  ,

#define AI_GasLeakAndFadeFog_LENGTH   (AICMDSIZE    )



//POLYMORPHS
/*******************************************************************************
  Trigger gas leak event and slowly transition fog to the next fogs slot
********************************************************************************
  @exception: This command triggers a gas leak.
        For the level egypt, this command will not trigger a gas leak, but
        instead will only transition the fog.
        Can NOT be stopped after executing.
        Level must have a fog assigned or will crash!
        ONLY WORKS FOR LEVEL ID AZTEC
*******************************************************************************/
#define FADE_FOG()  \
                GasLeakAndFadeFog()



# 11790 "src/aicommands.def"
//==============================================================================
//## OBJECT ROCKET LAUNCH
//==============================================================================


/*******************************************************************************
  Launch a tagged object like a rocket
********************************************************************************
  @exception: If tagged object can NOT be turned upright, object will be destroyed
        instead.
        Can be used to drop attached props
*******************************************************************************/
#define ObjectRocketLaunch(OBJECT_TAG)  \
                    AI_ObjectRocketLaunch  ,  \
                    OBJECT_TAG ,

#define AI_ObjectRocketLaunch_LENGTH   (AICMDSIZE +1    )



//POLYMORPHS
/*******************************************************************************
  Launch a tagged object like a rocket
********************************************************************************
  @exception: If tagged object can NOT be turned upright, object will be destroyed
        instead.
        Can be used to drop attached props
*******************************************************************************/
#define PROP_DROP_FROM_ATTACHMENT(OBJECT_TAG)  \
                ObjectRocketLaunch(OBJECT_TAG)



# 11846 "src/aicommands.def"
//UNDEF CMDS
# 195 "tools/cmdbuilder.c"

#pragma pack(1)

typedef struct AiGotoNextRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiGotoNextRecord;

typedef struct AiGotoFirstRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiGotoFirstRecord;

typedef struct AiLabelRecord
{
    u8 cmd;
    u8 ID;
} AiLabelRecord;

typedef struct AiYieldRecord
{
    u8 cmd;
} AiYieldRecord;

typedef struct AiEndListRecord
{
    u8 cmd;
} AiEndListRecord;

typedef struct AiSetChrAiListRecord
{
    u8  cmd;
    s8  CHR_NUM;
    s16 AI_LIST_ID;
} AiSetChrAiListRecord;

typedef struct AiSetReturnAiListRecord
{
    u8  cmd;
    s16 AI_LIST_ID;

} AiSetReturnAiListRecord;
