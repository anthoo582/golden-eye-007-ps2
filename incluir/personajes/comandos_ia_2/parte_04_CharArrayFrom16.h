
/*******************************************************************************
  Move object to PAD
********************************************************************************
  @exception: If object is assigned to padextra type, then object scale will be
              lost after moving to target pad.
              Object will inherit rotation from target pad
*******************************************************************************/
#define MoveObject(OBJECT_TAG, PAD)  \
                    AI_MoveObject  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom16(PAD) ,

#define AI_MoveObject_LENGTH   (AICMDSIZE +1   +2    )



//==============================================================================
//## DOOR OPEN
//==============================================================================


/*******************************************************************************
  Open tagged door even if locked
*******************************************************************************/
#define DoorOpen(OBJECT_TAG)  \
                    AI_DoorOpen  ,  \
                    OBJECT_TAG ,

#define AI_DoorOpen_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## DOOR CLOSE
//==============================================================================


/*******************************************************************************
  Close tagged door
*******************************************************************************/
#define DoorClose(OBJECT_TAG)  \
                    AI_DoorClose  ,  \
                    OBJECT_TAG ,

#define AI_DoorClose_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF DOOR STATE EQUAL
//==============================================================================


/*******************************************************************************
  If tagged door state matches any of bitfield
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Use DOOR_STATE_# flags for door state argument.
              Flags can be combined
*******************************************************************************/
#define IFDoorStateEqual(OBJECT_TAG, DOOR_STATE, GOTOLABEL)  \
                    AI_IFDoorStateEqual  ,  \
                    OBJECT_TAG , \
                    DOOR_STATE , \
                    GOTOLABEL ,

#define AI_IFDoorStateEqual_LENGTH   (AICMDSIZE +1   +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorClosed(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5306 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpen(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN, GOTOLABEL)



# 5310 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorClosing(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_CLOSING, GOTOLABEL)



# 5314 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpening(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPENING, GOTOLABEL)



# 5318 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpenOrClosed(GOTOLABEL)  \
                IFDoorStateEqual(IFAI_DOOR_STATE_OPEN | AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5322 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpeningOrClosing(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5326 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpenOrClosing(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN | AI_DOOR_STATE_CLOSING, GOTOLABEL)



# 5330 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorNotOpening(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN | AI_DOOR_STATE_CLOSING | AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5334 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorClosedOrOpening(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_OPENING, GOTOLABEL)



# 5338 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpenOrOpening(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN | AI_DOOR_STATE_OPENING, GOTOLABEL)



# 5342 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorNotClosing(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN | AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5346 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorOpeningOrClosed(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSED, GOTOLABEL)



# 5350 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorNotOpen(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSED | AI_DOOR_STATE_CLOSING, GOTOLABEL)



# 5354 "src/aicommands.def"
/*******************************************************************************
  If tagged door state is ...
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFDoorNotClosed(GOTOLABEL)  \
                IFDoorStateEqual(AI_DOOR_STATE_OPEN | AI_DOOR_STATE_OPENING | AI_DOOR_STATE_CLOSING, GOTOLABEL)



# 5358 "src/aicommands.def"
//==============================================================================
//## IF DOOR HAS BEEN OPENED BEFORE
//==============================================================================


/*******************************************************************************
  If tagged door has been opened before
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: If tagged door is open by default in setup, then it must be closed
        before it will check if opened again
*******************************************************************************/
#define IFDoorHasBeenOpenedBefore(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFDoorHasBeenOpenedBefore  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFDoorHasBeenOpenedBefore_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## DOOR SET LOCK
//==============================================================================


/*******************************************************************************
  Set tagged doors lock with flags
********************************************************************************
  @exception: Use DOOR_LOCK_# flags for LOCK argument.
        Lock flags are same as used within setup for doors and keys
*******************************************************************************/
#define DoorSetLock(OBJECT_TAG, LOCK_FLAG)  \
                    AI_DoorSetLock  ,  \
                    OBJECT_TAG , \
                    LOCK_FLAG ,

#define AI_DoorSetLock_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## DOOR UNSET LOCK
//==============================================================================


/*******************************************************************************
  Unset tagged doors lock with flags
********************************************************************************
  @exception: Use DOOR_LOCK_# flags for LOCK argument.
        Lock flags are same as used within setup for doors and keys
*******************************************************************************/
#define DoorUnsetLock(OBJECT_TAG, LOCK_FLAG)  \
                    AI_DoorUnsetLock  ,  \
                    OBJECT_TAG , \
                    LOCK_FLAG ,

#define AI_DoorUnsetLock_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF DOOR LOCK EQUAL
//==============================================================================


/*******************************************************************************
  If tagged doors lock flags matches any lock flag argument
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Use DOOR_LOCK_# flags for LOCK argument.
        Lock flags are same as used within setup for doors and keys
*******************************************************************************/
#define IFDoorLockEqual(OBJECT_TAG, LOCK_FLAG, GOTOLABEL)  \
                    AI_IFDoorLockEqual  ,  \
                    OBJECT_TAG , \
                    LOCK_FLAG , \
                    GOTOLABEL ,

#define AI_IFDoorLockEqual_LENGTH   (AICMDSIZE +1   +1   +1    )



//==============================================================================
//## IF OBJECTIVE NUM COMPLETE
//==============================================================================


/*******************************************************************************
  If objective ID completed
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Ignores difficulty settings.
              For example - if game on agent and player
                 completes an unlisted 00 agent objective, checking that
                 objective num will Goto LABEL
*******************************************************************************/
#define IFObjectiveNumComplete(OBJ_NUM, GOTOLABEL)  \
                    AI_IFObjectiveNumComplete  ,  \
                    OBJ_NUM , \
                    GOTOLABEL ,

#define AI_IFObjectiveNumComplete_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## GUARD TRY UNKNOWN6E
//==============================================================================


/*******************************************************************************
  Unknown command, Goto LABEL
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @exception: Sets chr->padpreset1
              BITFIELD (hex):
              0001: Sets to nearest pad to path to Bond
              0004: ???
              0008: ???
              0010: ???
              0020: ???
*******************************************************************************/
#define TRYUnknown6e(UNKNOWN_FLAG, GOTOLABEL)  \
                    AI_TRYUnknown6e  ,  \
                    UNKNOWN_FLAG , \
                    GOTOLABEL ,

#define AI_TRYUnknown6e_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## GUARD TRY UNKNOWN6F
//==============================================================================


/*******************************************************************************
  Unknown command
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @exception: Sets chr->padpreset1
              BITFIELD (hex):
              0001: Sets to nearest pad to path to Bond
              0004: ???
              0008: ???
              0010: ???
              0020: ???
*******************************************************************************/
#define TRYUnknown6f(UNKNOWN_FLAG, GOTOLABEL)  \
                    AI_TRYUnknown6f  ,  \
                    UNKNOWN_FLAG , \
                    GOTOLABEL ,

#define AI_TRYUnknown6f_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GAME DIFFICULTY LESS THAN
//==============================================================================


/*******************************************************************************
  If current difficulty is less than DIFFICULTY_ID
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DIFICULTY_ID
                01: agent only
                02: agent/secret agent
                03: agent/secret agent/00 agent
*******************************************************************************/
#define IFGameDifficultyLessThan(DIFICULTY_ID, GOTOLABEL)  \
                    AI_IFGameDifficultyLessThan  ,  \
                    DIFICULTY_ID , \
                    GOTOLABEL ,

#define AI_IFGameDifficultyLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GAME DIFFICULTY GREATER THAN
//==============================================================================


/*******************************************************************************
  If current difficulty is greater than DIFFICULTY_ID
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DIFICULTY_ID
                00: secret agent/00 agent/007
                01: 00 agent/007
                02: 007 only
*******************************************************************************/
#define IFGameDifficultyGreaterThan(DIFICULTY_ID, GOTOLABEL)  \
                    AI_IFGameDifficultyGreaterThan  ,  \
                    DIFICULTY_ID , \
                    GOTOLABEL ,

#define AI_IFGameDifficultyGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF MISSION TIME LESS THAN
//==============================================================================


/*******************************************************************************
  If current mission time (in seconds) < SECONDS
********************************************************************************
  @return         Continue execution from LABEL if TRUE
  @param SECONDS: Unsigned Integer seconds, compares against mission timer
*******************************************************************************/
#define IFMissionTimeLessThan(SECONDS, GOTOLABEL)  \
                    AI_IFMissionTimeLessThan  ,  \
                    CharArrayFrom16(SECONDS) , \
                    GOTOLABEL ,

#define AI_IFMissionTimeLessThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF MISSION TIME GREATER THAN
//==============================================================================


/*******************************************************************************
  If current mission time (in seconds) > SECONDS
********************************************************************************
  @return         Continue execution from LABEL if TRUE
  @param SECONDS: Unsigned Integer seconds, compares against mission timer
*******************************************************************************/
#define IFMissionTimeGreaterThan(SECONDS, GOTOLABEL)  \
                    AI_IFMissionTimeGreaterThan  ,  \
                    CharArrayFrom16(SECONDS) , \
                    GOTOLABEL ,

#define AI_IFMissionTimeGreaterThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF SYSTEM POWER TIME LESS THAN
//==============================================================================


/*******************************************************************************
  If system powered on time (in minutes) < MINUTES
********************************************************************************
  @return         Continue execution from LABEL if TRUE
  @param MINUTES: Unsigned Integer minutes, compares against mission time
r*******************************************************************************/
#define IFSystemPowerTimeLessThan(MINUTES, GOTOLABEL)  \
                    AI_IFSystemPowerTimeLessThan  ,  \
                    CharArrayFrom16(MINUTES) , \
                    GOTOLABEL ,

#define AI_IFSystemPowerTimeLessThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF SYSTEM POWER TIME GREATER THAN
//==============================================================================


/*******************************************************************************
  If system powered on time (in minutes) > MINUTES
********************************************************************************
  @return         Continue execution from LABEL if TRUE
  @param MINUTES: Unsigned Integer minutes, compares against mission time
*******************************************************************************/
#define IFSystemPowerTimeGreaterThan(MINUTES, GOTOLABEL)  \
                    AI_IFSystemPowerTimeGreaterThan  ,  \
                    CharArrayFrom16(MINUTES) , \
                    GOTOLABEL ,

#define AI_IFSystemPowerTimeGreaterThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF LEVEL ID LESS THAN
//==============================================================================


/*******************************************************************************
  If current level id < LEVEL_ID
********************************************************************************
  @return          Continue execution from LABEL if TRUE
  @param LEVEL_ID: Uses LEVELID enum values, not briefing menu stage number
*******************************************************************************/
#define IFLevelIdLessThan(LEVEL_ID, GOTOLABEL)  \
                    AI_IFLevelIdLessThan  ,  \
                    LEVEL_ID , \
                    GOTOLABEL ,

#define AI_IFLevelIdLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF LEVEL ID GREATER THAN
//==============================================================================


/*******************************************************************************
  If current level id > LEVEL_ID
********************************************************************************
  @return          Continue execution from LABEL if TRUE
  @param LEVEL_ID: Uses LEVELID enum values, not briefing menu stage number
*******************************************************************************/
#define IFLevelIdGreaterThan(LEVEL_ID, GOTOLABEL)  \
                    AI_IFLevelIdGreaterThan  ,  \
                    LEVEL_ID , \
                    GOTOLABEL ,

#define AI_IFLevelIdGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GUARD HITS LESS THAN
//==============================================================================


/*******************************************************************************
  If I have been hit less than HIT_NUM
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      HIT_NUM: Unsigned Integer to test against numarghs
  @exception: Hits count even if guard is invincible
*******************************************************************************/
#define IFMyNumArghsLessThan(HIT_NUM, GOTOLABEL)  \
                    AI_IFMyNumArghsLessThan  ,  \
                    HIT_NUM , \
                    GOTOLABEL ,

#define AI_IFMyNumArghsLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GUARD HITS GREATER THAN
//==============================================================================


/*******************************************************************************
  If I have been Hit Greater Than HIT_NUM
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      HIT_NUM: Unsigned Integer to test against numarghs
  @exception: Hits count even if guard is invincible
*******************************************************************************/
#define IFMyNumArghsGreaterThan(HIT_NUM, GOTOLABEL)  \
                    AI_IFMyNumArghsGreaterThan  ,  \
                    HIT_NUM , \
                    GOTOLABEL ,

#define AI_IFMyNumArghsGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GUARD HITS MISSED LESS THAN
//==============================================================================


/*******************************************************************************
  If Bond's shots missed/landed near me less than MISSED_NUM
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      MISSED_NUM: Unsigned Integer to test against numclosearghs
*******************************************************************************/
#define IFMyNumCloseArghsLessThan(MISSED_NUM, GOTOLABEL)  \
                    AI_IFMyNumCloseArghsLessThan  ,  \
                    MISSED_NUM , \
                    GOTOLABEL ,

#define AI_IFMyNumCloseArghsLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF GUARD HITS MISSED GREATER THAN
//==============================================================================


/*******************************************************************************
  If Bond's shots missed/landed near me Greater Than MISSED_NUM
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      MISSED_NUM: Unsigned Integer to test against numclosearghs
*******************************************************************************/
#define IFMyNumCloseArghsGreaterThan(MISSED_NUM, GOTOLABEL)  \
                    AI_IFMyNumCloseArghsGreaterThan  ,  \
                    MISSED_NUM , \
                    GOTOLABEL ,

#define AI_IFMyNumCloseArghsGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF CHR HEALTH LESS THAN
//==============================================================================


/*******************************************************************************
  If My/chrs health < HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFChrHealthLessThan(CHR_NUM, HEALTH, GOTOLABEL)  \
                    AI_IFChrHealthLessThan  ,  \
                    CHR_NUM , \
                    HEALTH , \
                    GOTOLABEL ,

#define AI_IFChrHealthLessThan_LENGTH   (AICMDSIZE +1   +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If My/chrs health < HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFChrHealthLessThanF(CHR_NUM,HEALTH,GOTOLABEL)  \
                IFChrHealthLessThan(CHR_NUM,(u8)(HEALTH*10), GOTOLABEL)



# 6217 "src/aicommands.def"
/*******************************************************************************
  If My/chrs health < HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFMyHealthLessThan(HEALTH, GOTOLABEL)  \
                IFChrHealthLessThan(CHR_SELF,HEALTH, GOTOLABEL)



# 6221 "src/aicommands.def"
/*******************************************************************************
  If My/chrs health < HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFMyHealthLessThanF(HEALTH,GOTOLABEL)  \
                IFChrHealthLessThan(CHR_SELF, (u8)(HEALTH*10), GOTOLABEL)



# 6225 "src/aicommands.def"
//==============================================================================
//## IF CHR HEALTH GREATER THAN
//==============================================================================


/*******************************************************************************
  If My/chrs health > HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFChrHealthGreaterThan(CHR_NUM, HEALTH, GOTOLABEL)  \
                    AI_IFChrHealthGreaterThan  ,  \
                    CHR_NUM , \
                    HEALTH , \
                    GOTOLABEL ,

#define AI_IFChrHealthGreaterThan_LENGTH   (AICMDSIZE +1   +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If My/chrs health > HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFChrHealthGreaterThanF(CHR_NUM,HEALTH,GOTOLABEL)  \
                IFChrHealthGreaterThan(CHR_NUM,(u8)(HEALTH*10), GOTOLABEL)



# 6277 "src/aicommands.def"
/*******************************************************************************
  If My/chrs health > HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFMyHealthGreaterThan(HEALTH, GOTOLABEL)  \
                IFChrHealthGreaterThan(CHR_SELF,HEALTH, GOTOLABEL)



# 6281 "src/aicommands.def"
/*******************************************************************************
  If My/chrs health > HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @param      HEALTH (Default = 40 (4.0f))
  @exception: HEALTH is unsigned, converted to float and compares difference
              between chr->maxdamage - chr->damage.
              Armour is tested
*******************************************************************************/
#define IFMyHealthGreaterThanF(HEALTH,GOTOLABEL)  \
                IFChrHealthGreaterThan(CHR_SELF, (u8)(HEALTH*10), GOTOLABEL)



# 6285 "src/aicommands.def"
//==============================================================================
//## IF CHR WAS DAMAGED SINCE LAST CHECK
//==============================================================================


/*******************************************************************************
  If chr has taken damage since last check
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Checks chr->chrflags if CHRFLAG_WAS_DAMAGED is set.
              If true, unset flag and Goto LABEL.
              CHRFLAG_WAS_DAMAGED is set if guard took damage (not invincible)
*******************************************************************************/
#define IFChrWasDamagedSinceLastCheck(CHR_NUM, GOTOLABEL)  \
                    AI_IFChrWasDamagedSinceLastCheck  ,  \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFChrWasDamagedSinceLastCheck_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If chr has taken damage since last check
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Checks chr->chrflags if CHRFLAG_WAS_DAMAGED is set.
              If true, unset flag and Goto LABEL.
              CHRFLAG_WAS_DAMAGED is set if guard took damage (not invincible)
*******************************************************************************/
#define IFIWasDamagedSinceLastCheck(GOTOLABEL)  \
                IFChrWasDamagedSinceLastCheck(CHR_SELF, GOTOLABEL)



# 6337 "src/aicommands.def"
//==============================================================================
//## IF BOND HEALTH LESS THAN
//==============================================================================


/*******************************************************************************
  If Bond's health < HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      HEALTH u8 where 255 equal to 100% health
  @exception: Does NOT check armour.
*******************************************************************************/
#define IFBondHealthLessThan(HEALTH, GOTOLABEL)  \
                    AI_IFBondHealthLessThan  ,  \
                    HEALTH , \
                    GOTOLABEL ,

#define AI_IFBondHealthLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF BOND HEALTH GREATER THAN
//==============================================================================


/*******************************************************************************
  If Bond's health > HEALTH
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      HEALTH u8 where 255 equal to 100% health
  @exception: Does NOT check armour.
*******************************************************************************/
#define IFBondHealthGreaterThan(HEALTH, GOTOLABEL)  \
                    AI_IFBondHealthGreaterThan  ,  \
                    HEALTH , \
                    GOTOLABEL ,

#define AI_IFBondHealthGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## LOCAL BYTE 1 SET
//==============================================================================


/*******************************************************************************
  Set My Morale
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
*******************************************************************************/
#define SetMyMorale(CHRBYTE)  \
                    AI_SetMyMorale  ,  \
                    CHRBYTE ,

#define AI_SetMyMorale_LENGTH   (AICMDSIZE +1    )



# 6454 "src/aicommands.def"
//==============================================================================
//## LOCAL BYTE 1 ADD
//==============================================================================


/*******************************************************************************
  Add To My Morale - Make me Happier
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
  @exception Anything above 255 is clamped to 255
*******************************************************************************/
#define AddToMyMorale(CHRBYTE)  \
                    AI_AddToMyMorale  ,  \
                    CHRBYTE ,

#define AI_AddToMyMorale_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## LOCAL BYTE 1 SUBTRACT
//==============================================================================


/*******************************************************************************
  Subtract from My Morale - Make me Sad
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
  @exception Anything below 0 is clamped to 0
*******************************************************************************/
#define SubtractFromMyMorale(CHRBYTE)  \
                    AI_SubtractFromMyMorale  ,  \
                    CHRBYTE ,

#define AI_SubtractFromMyMorale_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF LOCAL BYTE 1 LESS THAN
//==============================================================================


/*******************************************************************************
  If My Morale Less Than
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFMyMoraleLessThan(CHRBYTE, GOTOLABEL)  \
                    AI_IFMyMoraleLessThan  ,  \
                    CHRBYTE , \
                    GOTOLABEL ,

#define AI_IFMyMoraleLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF LOCAL BYTE 1 LESS THAN RANDOM SEED
//==============================================================================


/*******************************************************************************
  If My Morale is Less Than My Random (Use SetRandom)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFMyMoraleLessThanRandom(GOTOLABEL)  \
                    AI_IFMyMoraleLessThanRandom  ,  \
                    GOTOLABEL ,

#define AI_IFMyMoraleLessThanRandom_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## LOCAL BYTE 2 SET
//==============================================================================


/*******************************************************************************
  Set My Morale
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
*******************************************************************************/
#define SetMyAlertness(CHRBYTE)  \
                    AI_SetMyAlertness  ,  \
                    CHRBYTE ,

#define AI_SetMyAlertness_LENGTH   (AICMDSIZE +1    )



# 6647 "src/aicommands.def"
//==============================================================================
//## LOCAL BYTE 2 ADD
//==============================================================================


/*******************************************************************************
  Add To My Alertness - Make me See Things
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
  @exception Anything above 255 is clamped to 255
*******************************************************************************/
#define AddToMyAlertness(CHRBYTE)  \
                    AI_AddToMyAlertness  ,  \
                    CHRBYTE ,

#define AI_AddToMyAlertness_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## LOCAL BYTE 2 SUBTRACT
//==============================================================================

