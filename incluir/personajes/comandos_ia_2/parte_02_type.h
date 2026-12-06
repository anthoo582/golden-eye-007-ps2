
/*******************************************************************************
  Try getting me to throw a grenade at Bond
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: A random number is generated and compared against chr->grenadeprob,
              if number is less than grenadeprob throw grenade and Goto LABEL,
              else do nothing.
              Chr->grenadeprob default is 0 - to change use setup
              object 12 or GUARD_SET_GRENADE_PROBABILITY
*******************************************************************************/
#define TRYThrowingGrenade(GOTOLABEL)  \
                    AI_TRYThrowingGrenade  ,  \
                    GOTOLABEL ,

#define AI_TRYThrowingGrenade_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD TRY DROPPING ITEM
//==============================================================================


/*******************************************************************************
  Try spawning and drop item with Prop model
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: Dropped item uses item type (08) with model number -
              They can be picked up.
              Grenade/Mines will be dropped live - this is used for cradle
              (ailist #0411)
*******************************************************************************/
#define TRYDroppingItem(PROP_NUM, ITEM_NUM, GOTOLABEL)  \
                    AI_TRYDroppingItem  ,  \
                    CharArrayFrom16(PROP_NUM) , \
                    ITEM_NUM , \
                    GOTOLABEL ,

#define AI_TRYDroppingItem_LENGTH   (AICMDSIZE +2   +1   +1    )



//==============================================================================
//## GUARD RUNS TO PAD
//==============================================================================


/*******************************************************************************
  Makes me Run to pad
********************************************************************************
  @param 16bit PAD ID
*******************************************************************************/
#define RunToPad(PAD)  \
                    AI_RunToPad  ,  \
                    CharArrayFrom16(PAD) ,

#define AI_RunToPad_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## GUARD RUNS TO PAD PRESET
//==============================================================================


/*******************************************************************************
  Makes me Run to my Preset Pad
*******************************************************************************/
#define RunToPadPreset()  \
                    AI_RunToPadPreset  ,

#define AI_RunToPadPreset_LENGTH   (AICMDSIZE    )



# 1686 "src/aicommands.def"
//==============================================================================
//## GUARD WALKS TO PAD
//==============================================================================


/*******************************************************************************
  Makes me walk to pad
********************************************************************************
  @param 16bit PAD ID
*******************************************************************************/
#define WalkToPad(PAD)  \
                    AI_WalkToPad  ,  \
                    CharArrayFrom16(PAD) ,

#define AI_WalkToPad_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## GUARD SPRINTS TO PAD
//==============================================================================


/*******************************************************************************
  Makes me Sprint to pad - dont ask me to do this too long
********************************************************************************
  @param 16bit PAD ID
*******************************************************************************/
#define SprintToPad(PAD)  \
                    AI_SprintToPad  ,  \
                    CharArrayFrom16(PAD) ,

#define AI_SprintToPad_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## GUARD START PATROL
//==============================================================================


/*******************************************************************************
  Makes me walk a predefined path within setup
********************************************************************************
  @exception: Usually paired with GAILIST_SIMPLE_GUARD_DEAF
              or GAILIST_SIMPLE_GUARD
*******************************************************************************/
#define StartPatrol(PATH_NUM)  \
                    AI_StartPatrol  ,  \
                    PATH_NUM ,

#define AI_StartPatrol_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD SURRENDERS
//==============================================================================


/*******************************************************************************
  Makes me surrender and drop all attached and held items
********************************************************************************
  @exception: Will NOT drop items embedded within guard
*******************************************************************************/
#define Surrender()  \
                    AI_Surrender  ,

#define AI_Surrender_LENGTH   (AICMDSIZE    )



# 1829 "src/aicommands.def"
//==============================================================================
//## GUARD REMOVE FADE
//==============================================================================


/*******************************************************************************
  Makes me fade away - fade time is 90 ticks (1.5 seconds). When
  the fade finishes, automatically remove guard
********************************************************************************
  @exception: Guard collision is ignored during fade
              Will NOT drop items
*******************************************************************************/
#define RemoveMe()  \
                    AI_RemoveMe  ,

#define AI_RemoveMe_LENGTH   (AICMDSIZE    )



# 1865 "src/aicommands.def"
//==============================================================================
//## CHR REMOVE INSTANT
//==============================================================================


/*******************************************************************************
  Instantly remove CHR_NUM unlike RemoveMe
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Will NOT drop items
*******************************************************************************/
#define ChrRemoveInstant(CHR_NUM)  \
                    AI_ChrRemoveInstant  ,  \
                    CHR_NUM ,

#define AI_ChrRemoveInstant_LENGTH   (AICMDSIZE +1    )



//POLYMORPHS
/*******************************************************************************
  Instantly remove me unlike RemoveMe
********************************************************************************
  @exception: Will NOT drop items
*******************************************************************************/
#define RemoveMeInstantly()  \
                ChrRemoveInstant(CHR_SELF)



# 1920 "src/aicommands.def"
//==============================================================================
//## GUARD TRY TRIGGERING ALARM AT PAD
//==============================================================================


/*******************************************************************************
  Try to activate alarm assigned to pad
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: Does NOT care what object type is at pad, as long as the object
              is NOT destroyed.
              Checks if guard is alive before activating alarm.
              When triggering alarm, guard will be set to state ACT_STARTALARM
              and play animation
*******************************************************************************/
#define TRYTriggeringAlarmAtPad(PAD, GOTOLABEL)  \
                    AI_TRYTriggeringAlarmAtPad  ,  \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_TRYTriggeringAlarmAtPad_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## ALARM ON
//==============================================================================


/*******************************************************************************
  Activates alarm
*******************************************************************************/
#define AlarmOn()  \
                    AI_AlarmOn  ,

#define AI_AlarmOn_LENGTH   (AICMDSIZE    )



# 1997 "src/aicommands.def"
//==============================================================================
//## ALARM OFF
//==============================================================================


/*******************************************************************************
  Deactivates alarm
*******************************************************************************/
#define AlarmOff()  \
                    AI_AlarmOff  ,

#define AI_AlarmOff_LENGTH   (AICMDSIZE    )



# 2027 "src/aicommands.def"
//==============================================================================
//## REMOVED COMMAND27
//==============================================================================


/*******************************************************************************
  Try running from Bond
********************************************************************************
  @return     Continue execution from LABEL if successful
*******************************************************************************/
#define TRYRunFromBond(GOTOLABEL)  \
                    AI_TRYRunFromBond  ,  \
                    GOTOLABEL ,

#define AI_TRYRunFromBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD TRY RUNNING TO BOND POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to Run to Bond
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: Guard has died or Bond is at an unreachable area (no navigation
              pads in area)
*******************************************************************************/
#define TRYRunToBond(GOTOLABEL)  \
                    AI_TRYRunToBond  ,  \
                    GOTOLABEL ,

#define AI_TRYRunToBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD TRY WALKING TO BOND POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to walk to Bond
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: Guard has died or Bond is at an unreachable area (no navigation
              pads in area)
*******************************************************************************/
#define TRYWalkToBond(GOTOLABEL)  \
                    AI_TRYWalkToBond  ,  \
                    GOTOLABEL ,

#define AI_TRYWalkToBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD TRY SPRINTNING TO BOND POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to Sprint to Bond
********************************************************************************
  @return     Continue execution from LABEL if successful
  @exception: Guard has died or Bond is at an unreachable area (no navigation
              pads in area)
*******************************************************************************/
#define TRYSprintToBond(GOTOLABEL)  \
                    AI_TRYSprintToBond  ,  \
                    GOTOLABEL ,

#define AI_TRYSprintToBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## REMOVED COMMAND2B
//==============================================================================


/*******************************************************************************
  Try finding cover
********************************************************************************
  @return     Continue execution from LABEL if successful
*******************************************************************************/
#define TRYFindCover(GOTOLABEL)  \
                    AI_TRYFindCover  ,  \
                    GOTOLABEL ,

#define AI_TRYFindCover_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD TRY RUNNING TO CHR POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to Run to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYRunToChr(CHR_NUM, GOTOLABEL)  \
                    AI_TRYRunToChr  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_TRYRunToChr_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Try getting me to Run to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYRunToPresetChr(GOTOLABEL)  \
                TRYRunToChr(CHR_PRESET, GOTOLABEL)



# 2285 "src/aicommands.def"
//==============================================================================
//## GUARD TRY WALKING TO CHR POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to walk to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYWalkToChr(CHR_NUM, GOTOLABEL)  \
                    AI_TRYWalkToChr  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_TRYWalkToChr_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Try getting me to walk to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYWalkToPresetChr(GOTOLABEL)  \
                TRYWalkToChr(CHR_PRESET, GOTOLABEL)



# 2334 "src/aicommands.def"
//==============================================================================
//## GUARD TRY SPRINTNING TO CHR POSITION
//==============================================================================


/*******************************************************************************
  Try getting me to Sprint to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYSprintToChr(CHR_NUM, GOTOLABEL)  \
                    AI_TRYSprintToChr  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_TRYSprintToChr_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Try getting me to Sprint to CHR_NUM
********************************************************************************
  @return     Continue execution from LABEL if successful
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Guard has died or CHR_NUM is at an unreachable area (no navigation
              pads in area) or CHR_NUM is dead
*******************************************************************************/
#define TRYSprintToPresetChr(GOTOLABEL)  \
                TRYSprintToChr(CHR_PRESET, GOTOLABEL)



# 2383 "src/aicommands.def"
//==============================================================================
//## IF GUARD HAS STOPPED MOVING
//==============================================================================


/*******************************************************************************
  Have I stopped moving?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Check if guard is NOT looking for Bond or if guard has finished
              moving to destination
*******************************************************************************/
#define IFImOnPatrolOrStopped(GOTOLABEL)  \
                    AI_IFImOnPatrolOrStopped  ,  \
                    GOTOLABEL ,

#define AI_IFImOnPatrolOrStopped_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF CHR DYING OR DEAD
//==============================================================================


/*******************************************************************************
  Is CHR_NUM dying or dead?
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFChrDyingOrDead(CHR_NUM, GOTOLABEL)  \
                    AI_IFChrDyingOrDead  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFChrDyingOrDead_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is CHR_NUM dying or dead?
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFImDyingOrDead(GOTOLABEL)  \
                IFChrDyingOrDead(CHR_SELF, GOTOLABEL)



# 2475 "src/aicommands.def"
//==============================================================================
//## IF CHR DOES NOT EXIST
//==============================================================================


/*******************************************************************************
  Does CHR_NUM NOT exist? (died and faded/not spawned)
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @return     Continue execution from LABEL if TRUE
  @exception: This command is used to check if chr has finished dying animation
              and faded away, or chr num is free
*******************************************************************************/
#define IFChrDoesNotExist(CHR_NUM, GOTOLABEL)  \
                    AI_IFChrDoesNotExist  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFChrDoesNotExist_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Does CHR_NUM NOT exist? (died and faded/not spawned)
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @return     Continue execution from LABEL if TRUE
  @exception: This command is used to check if chr has finished dying animation
              and faded away, or chr num is free
*******************************************************************************/
#define IFIDoNotExist(GOTOLABEL)  \
                IFChrDoesNotExist(CHR_SELF, GOTOLABEL)



# 2525 "src/aicommands.def"
/*******************************************************************************
  Does CHR_NUM NOT exist? (died and faded/not spawned)
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @return     Continue execution from LABEL if TRUE
  @exception: This command is used to check if chr has finished dying animation
              and faded away, or chr num is free
*******************************************************************************/
#define IFMyCloneDoesNotExist(GOTOLABEL)  \
                IFChrDoesNotExist(CHR_CLONE, GOTOLABEL)



# 2530 "src/aicommands.def"
//==============================================================================
//## IF GUARD SEES BOND
//==============================================================================


/*******************************************************************************
  Can I see Bond?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Uses chr->visionrange while checking for Bond. Once Bond has been
              spotted, check if Bond and guard are within line of sight
              (ignores facing direction).
              injured guards will also set spotted Bond state (won't work with
              invincible/armored guards).
              If Bond breaks line of sight, do not Goto LABEL. If Bond has broken
              line of sight for more than 10 seconds, reset spotted bond state.
              When using with IF_GUARD_WAS_SHOT_OR_SEEN_WITHIN_LAST_10_SECS, make
              sure IF_GUARD_SEES_BOND takes priority over
              IF_GUARD_WAS_SHOT_OR_SEEN_WITHIN_LAST_10_SECS
*******************************************************************************/
#define IFISeeBond(GOTOLABEL)  \
                    AI_IFISeeBond  ,  \
                    GOTOLABEL ,

#define AI_IFISeeBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## RANDOM GENERATE SEED
//==============================================================================


/*******************************************************************************
  Generate a random byte and store to My/BG Random
********************************************************************************
  @exception: Random byte range is 00-FF (unsigned)
*******************************************************************************/
#define SetNewRandom()  \
                    AI_SetNewRandom  ,

#define AI_SetNewRandom_LENGTH   (AICMDSIZE    )



# 2613 "src/aicommands.def"
//==============================================================================
//## IF RANDOM SEED LESS THAN
//==============================================================================


/*******************************************************************************
  Is My/BG Random Less Than BYTE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Compare is unsigned
*******************************************************************************/
#define IFRandomLessThan(BYTE, GOTOLABEL)  \
                    AI_IFRandomLessThan  ,  \
                    BYTE , \
                    GOTOLABEL ,

#define AI_IFRandomLessThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is My/BG Random Less Than BYTE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Compare is unsigned
*******************************************************************************/
#define IFNewRandomLessThan(BYTE, GOTOLABEL)  \
                SetNewRandom()IFRandomLessThan(BYTE, GOTOLABEL)



# 2662 "src/aicommands.def"
//==============================================================================
//## IF RANDOM SEED GREATER THAN
//==============================================================================


/*******************************************************************************
  Is My/BG Random Greater Than BYTE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Compare is unsigned
*******************************************************************************/
#define IFRandomGreaterThan(BYTE, GOTOLABEL)  \
                    AI_IFRandomGreaterThan  ,  \
                    BYTE , \
                    GOTOLABEL ,

#define AI_IFRandomGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is My/BG Random Greater Than BYTE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Compare is unsigned
*******************************************************************************/
#define IFNewRandomGreaterThan(BYTE, GOTOLABEL)  \
                SetNewRandom()IFRandomGreaterThan(BYTE, GOTOLABEL)



# 2711 "src/aicommands.def"
//==============================================================================
//## IF ALARM IS ON UNUSED
//==============================================================================


/*******************************************************************************
  Is alarm is activated and in range?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: This command works but is unused in retail game, use IF_ALARM_IS_ON
              instead.
*******************************************************************************/
#define IFICanHearAlarm(GOTOLABEL)  \
                    AI_IFICanHearAlarm  ,  \
                    GOTOLABEL ,

#define AI_IFICanHearAlarm_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF ALARM IS ON
//==============================================================================


/*******************************************************************************
  Is alarm is activated?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFAlarmIsOn(GOTOLABEL)  \
                    AI_IFAlarmIsOn  ,  \
                    GOTOLABEL ,

#define AI_IFAlarmIsOn_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GAS IS LEAKING
//==============================================================================


/*******************************************************************************
  Is gas leaking?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Once gas leak event has started, always Goto LABEL
*******************************************************************************/
#define IFGasIsLeaking(GOTOLABEL)  \
                    AI_IFGasIsLeaking  ,  \
                    GOTOLABEL ,

#define AI_IFGasIsLeaking_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD HEARD BOND
//==============================================================================


/*******************************************************************************
  Did I hear Bond fire a weapon?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Uses chr->hearingscale while listening for Bond. To check if Bond has
              shot within the last 10 seconds, use
              IFIHeardBondRecently
*******************************************************************************/
#define IFIHeardBond(GOTOLABEL)  \
                    AI_IFIHeardBond  ,  \
                    GOTOLABEL ,

#define AI_IFIHeardBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD SEE ANOTHER GUARD SHOT
//==============================================================================


/*******************************************************************************
  Did I see another chr shot? (by anyone)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Guard friendly fire (if flagged) will also trigger Goto LABEL.
              Checks if chr->chrseeshot is set to valid chrnum (not -1).
              Does NOT work with shot invincible/armoured guards
*******************************************************************************/
#define IFISeeSomeoneShot(GOTOLABEL)  \
                    AI_IFISeeSomeoneShot  ,  \
                    GOTOLABEL ,

#define AI_IFISeeSomeoneShot_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD SEE ANOTHER GUARD DIE
//==============================================================================


/*******************************************************************************
  Did I see another chr die? (for any reason)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: When a chr in sight switches to ACT_DIE/ACT_DEAD, Goto LABEL.
              Checks if chr->chrseedie is set to valid chrnum (not -1)
*******************************************************************************/
#define IFISeeSomeoneDie(GOTOLABEL)  \
                    AI_IFISeeSomeoneDie  ,  \
                    GOTOLABEL ,

#define AI_IFISeeSomeoneDie_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD AND BOND WITHIN LINE OF SIGHT
//==============================================================================


/*******************************************************************************
  If I looked at Bond, could I walk in a straight line to him?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Uses Stand Tiles & ignores facing direction of Bond/guard.
              If Prop/guard is in the way do not Goto LABEL.
              Does NOT use chr->visionrangefor line of sight check.
              Use IFISeeBond to check using chr->visionrange and
              IFImOnScreen to account for Bond's view
*******************************************************************************/
#define IFICouldSeeBond(GOTOLABEL)  \
                    AI_IFICouldSeeBond  ,  \
                    GOTOLABEL ,

#define AI_IFICouldSeeBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD AND BOND WITHIN PARTIAL LINE OF SIGHT
//==============================================================================


/*******************************************************************************
  If I looked at Bond, could I walk in a straight line to his Stan Tile?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Unused command, functions like above but only Goto LABEL if Bond is
              half occluded by Stand Tiles (Neither blocked or within full view)
*******************************************************************************/
#define IFICouldSeeBondsStan(GOTOLABEL)  \
                    AI_IFICouldSeeBondsStan  ,  \
                    GOTOLABEL ,

#define AI_IFICouldSeeBondsStan_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD WAS SHOT WITHIN LAST 10 SECS
//==============================================================================


/*******************************************************************************
  Was I shot (by anyone) or seen Bond within the last 10 seconds?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: This will NOT count guard as shot if they are invincible/have armour.
              When using with IFISeeBond, make sure IFISeeBond takes
              priority over IFIWasShotRecently.
              To check if guard was hit/damaged use
              IFChrWasDamagedSinceLastCheck/IFIWasShotRecently
              instead, or check if flags CHRFLAG_WAS_DAMAGED/CHRFLAG_WAS_HIT are set
              using IFMyFlagsAreSet OR IFChrFlagsAreSet
*******************************************************************************/
#define IFIWasShotRecently(GOTOLABEL)  \
                    AI_IFIWasShotRecently  ,  \
                    GOTOLABEL ,

#define AI_IFIWasShotRecently_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD HEARD BOND WITHIN LAST 10 SECS
//==============================================================================


/*******************************************************************************
  Did I hear Bond fire weapon within the last 10 seconds?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Uses chr->hearingscale while listening for Bond. To check if Bond has
              now fired weapon instead of within the last 10 seconds, use
              IF_GUARD_HEARD_BOND
*******************************************************************************/
#define IFIHeardBondRecently(GOTOLABEL)  \
                    AI_IFIHeardBondRecently  ,  \
                    GOTOLABEL ,

#define AI_IFIHeardBondRecently_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD IN ROOM WITH CHR
//==============================================================================


/*******************************************************************************
  Am I in same room as chr?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFImInRoomWithChr(CHR_NUM, GOTOLABEL)  \
                    AI_IFImInRoomWithChr  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFImInRoomWithChr_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GUARD HAS NOT BEEN SEEN
//==============================================================================


/*******************************************************************************
  Have I been on-screen yet?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: When Bond has seen guard, it will add flag CHRFLAG_HAS_BEEN_ON_SCREEN
              to chr->chrflags. The seen flag will be set for duration of level
*******************************************************************************/
#define IFIveNotBeenSeen(GOTOLABEL)  \
                    AI_IFIveNotBeenSeen  ,  \
                    GOTOLABEL ,

#define AI_IFIveNotBeenSeen_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD IS ON SCREEN
//==============================================================================


/*******************************************************************************
  Am I currently being rendered on screen?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Portals will affect this commands output.
*******************************************************************************/
#define IFImOnScreen(GOTOLABEL)  \
                    AI_IFImOnScreen  ,  \
                    GOTOLABEL ,

#define AI_IFImOnScreen_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD ROOM CONTAINING SELF IS ON SCREEN
//==============================================================================


/*******************************************************************************
  Is my room being rendered on screen?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Only checks if room is being rendered, not if Bond can see guard.
              To check if guard is being rendered use IF_GUARD_IS_ON_SCREEN
              instead.
*******************************************************************************/
#define IFMyRoomIsOnScreen(GOTOLABEL)  \
                    AI_IFMyRoomIsOnScreen  ,  \
                    GOTOLABEL ,

#define AI_IFMyRoomIsOnScreen_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF ROOM CONTAINING PAD IS ON SCREEN
//==============================================================================


/*******************************************************************************
  Is the room containing PAD being rendered on screen?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Only checks if room is being rendered, not if Bond can see inside
              room
*******************************************************************************/
#define IFRoomWithPadIsOnScreen(PAD, GOTOLABEL)  \
                    AI_IFRoomWithPadIsOnScreen  ,  \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFRoomWithPadIsOnScreen_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF GUARD IS TARGETED BY BOND
//==============================================================================

