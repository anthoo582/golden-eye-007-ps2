
/*******************************************************************************
  Start My/BG timer from 0. Counts up 60 times a second.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define MyTimerStart()  \
                    AI_MyTimerStart  ,

#define AI_MyTimerStart_LENGTH   (AICMDSIZE    )



# 8286 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Start My/BG timer from 0. Counts up 60 times a second.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define BGTimerResetStart()  \
                MyTimerStart()



# 8293 "src/aicommands.def"
//==============================================================================
//## LOCAL TIMER RESET
//==============================================================================


/*******************************************************************************
  Reset My/BG timer to 0. Does Not start or stop timer.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define MyTimerReset()  \
                    AI_MyTimerReset  ,

#define AI_MyTimerReset_LENGTH   (AICMDSIZE    )



# 8326 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Reset My/BG timer to 0. Does Not start or stop timer.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define BGTimerReset()  \
                MyTimerReset()



# 8333 "src/aicommands.def"
//==============================================================================
//## LOCAL TIMER STOP
//==============================================================================


/*******************************************************************************
  Pause My/BG timer.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define MyTimerPause()  \
                    AI_MyTimerPause  ,

#define AI_MyTimerPause_LENGTH   (AICMDSIZE    )



# 8366 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Pause My/BG timer.
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define BGTimerPause()  \
                MyTimerPause()



# 8373 "src/aicommands.def"
//==============================================================================
//## LOCAL TIMER START
//==============================================================================


/*******************************************************************************
  Resume My/BG timer. If you want to Start from 0, use MyTimerStart()
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define MyTimerResume()  \
                    AI_MyTimerResume  ,

#define AI_MyTimerResume_LENGTH   (AICMDSIZE    )



# 8406 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Resume My/BG timer. If you want to Start from 0, use MyTimerStart()
********************************************************************************
  @exception: Local timer is unique for each chr, while hud countdown is global
              for the entire mission.
*******************************************************************************/
#define BGTimerResume()  \
                MyTimerResume()



# 8413 "src/aicommands.def"
//==============================================================================
//## IF LOCAL TIMER HAS STOPPED
//==============================================================================


/*******************************************************************************
  If My/BG timer is NOT running (paused)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: By default, timer is inactive
*******************************************************************************/
#define IFMyTimerIsNotRunning(GOTOLABEL)  \
                    AI_IFMyTimerIsNotRunning  ,  \
                    GOTOLABEL ,

#define AI_IFMyTimerIsNotRunning_LENGTH   (AICMDSIZE +1    )



//POLYMORPHS
/*******************************************************************************
  If My/BG timer is NOT running (paused)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: By default, timer is inactive
*******************************************************************************/
#define IFBGTimerIsNotRunning(GOTOLABEL)  \
                IFMyTimerIsNotRunning(GOTOLABEL)



# 8460 "src/aicommands.def"
//==============================================================================
//## IF LOCAL TIMER LESS THAN
//==============================================================================


/*******************************************************************************
  If My/BG Timer is Less Than TICKS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      TICKS: Unsigned integer 1/60 or 1/50 Second
  @exception: TICKS is converted to float and compared.
*******************************************************************************/
#define IFMyTimerLessThanTicks(TICKS, GOTOLABEL)  \
                    AI_IFMyTimerLessThanTicks  ,  \
                    CharArrayFrom24(TICKS) , \
                    GOTOLABEL ,

#define AI_IFMyTimerLessThanTicks_LENGTH   (AICMDSIZE +3   +1    )



//POLYMORPHS
/*******************************************************************************
  If My/BG Timer is Less Than TICKS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      TICKS: Unsigned integer 1/60 or 1/50 Second
  @exception: TICKS is converted to float and compared.
*******************************************************************************/
#define IFBGTimerLessThanTicks(TICKS,GOTOLABEL)  \
                IFMyTimerLessThanTicks(TICKS,GOTOLABEL)



# 8509 "src/aicommands.def"
/*******************************************************************************
  If My/BG Timer is Less Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned integer
*******************************************************************************/
#define IFMyTimerLessThanSeconds(SECONDS, GOTOLABEL)  \
                IFMyTimerLessThanTicks((SECS_TO_TIMER60(SECONDS)), GOTOLABEL)



# 8522 "src/aicommands.def"
/*******************************************************************************
  If My/BG Timer is Less Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned integer
*******************************************************************************/
#define IFBGTimerLessThanSeconds(SECONDS, GOTOLABEL)  \
                IFMyTimerLessThanTicks((SECS_TO_TIMER60(SECONDS)), GOTOLABEL)



# 8526 "src/aicommands.def"
//==============================================================================
//## IF LOCAL TIMER GREATER THAN
//==============================================================================


/*******************************************************************************
  If My/BG Timer is Greater Than TICKS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      TICKS: Unsigned integer 1/60 or 1/50 Second
  @exception: TICKS is converted to float and compared.
*******************************************************************************/
#define IFMyTimerGreaterThanTicks(TICKS, GOTOLABEL)  \
                    AI_IFMyTimerGreaterThanTicks  ,  \
                    CharArrayFrom24(TICKS) , \
                    GOTOLABEL ,

#define AI_IFMyTimerGreaterThanTicks_LENGTH   (AICMDSIZE +3   +1    )



//POLYMORPHS
/*******************************************************************************
  If My/BG Timer is Greater Than TICKS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      TICKS: Unsigned integer 1/60 or 1/50 Second
  @exception: TICKS is converted to float and compared.
*******************************************************************************/
#define IFBGTimerGreaterThanTicks(TICKS,GOTOLABEL)  \
                IFMyTimerGreaterThanTicks(TICKS,GOTOLABEL)



# 8576 "src/aicommands.def"
/*******************************************************************************
  If My/BG Timer is Less Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned integer
*******************************************************************************/
#define IFMyTimerGreaterThanSeconds(SECONDS, GOTOLABEL)  \
                IFMyTimerGreaterThanTicks((SECS_TO_TIMER60(SECONDS)), GOTOLABEL)



# 8589 "src/aicommands.def"
/*******************************************************************************
  If My/BG Timer is Less Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned integer
*******************************************************************************/
#define IFBGTimerGreaterThanSeconds(SECONDS, GOTOLABEL)  \
                IFMyTimerGreaterThanTicks((SECS_TO_TIMER60(SECONDS)), GOTOLABEL)



# 8593 "src/aicommands.def"
//==============================================================================
//## HUD COUNTDOWN SHOW
//==============================================================================


/*******************************************************************************
  Shows the hud countdown
*******************************************************************************/
#define HudCountdownShow()  \
                    AI_HudCountdownShow  ,

#define AI_HudCountdownShow_LENGTH   (AICMDSIZE    )



# 8622 "src/aicommands.def"
//==============================================================================
//## HUD COUNTDOWN HIDE
//==============================================================================


/*******************************************************************************
  Hides the hud countdown
********************************************************************************
  @exception: Can be used as a hidden global timer for objective logic
*******************************************************************************/
#define HudCountdownHide()  \
                    AI_HudCountdownHide  ,

#define AI_HudCountdownHide_LENGTH   (AICMDSIZE    )



# 8654 "src/aicommands.def"
//==============================================================================
//## HUD COUNTDOWN SET
//==============================================================================


/*******************************************************************************
  Set the hud countdown
********************************************************************************
  @exception: To make the timer count up, set to 0 and start timer
*******************************************************************************/
#define HudCountdownSet(SECONDS)  \
                    AI_HudCountdownSet  ,  \
                    CharArrayFrom16(SECONDS) ,

#define AI_HudCountdownSet_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## HUD COUNTDOWN STOP
//==============================================================================


/*******************************************************************************
  Stops the hud countdown
*******************************************************************************/
#define HudCountdownStop()  \
                    AI_HudCountdownStop  ,

#define AI_HudCountdownStop_LENGTH   (AICMDSIZE    )



# 8718 "src/aicommands.def"
//==============================================================================
//## HUD COUNTDOWN START
//==============================================================================


/*******************************************************************************
  Start the hud countdown
*******************************************************************************/
#define HudCountdownStart()  \
                    AI_HudCountdownStart  ,

#define AI_HudCountdownStart_LENGTH   (AICMDSIZE    )



# 8748 "src/aicommands.def"
//==============================================================================
//## IF HUD COUNTDOWN HAS STOPPED
//==============================================================================


/*******************************************************************************
  If Hud Countdown is NOT running (paused)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: By default, timer is inactive
*******************************************************************************/
#define IFHudCountdownIsNotRunning(GOTOLABEL)  \
                    AI_IFHudCountdownIsNotRunning  ,  \
                    GOTOLABEL ,

#define AI_IFHudCountdownIsNotRunning_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF HUD COUNTDOWN LESS THAN
//==============================================================================


/*******************************************************************************
  if hud countdown is Less Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned Integer, 0 means TRUE on count-up only.
  @exception: SECONDS can NOT test negative values (counting up)
*******************************************************************************/
#define IFHudCountdownLessThan(SECONDS, GOTOLABEL)  \
                    AI_IFHudCountdownLessThan  ,  \
                    CharArrayFrom16(SECONDS) , \
                    GOTOLABEL ,

#define AI_IFHudCountdownLessThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF HUD COUNTDOWN GREATER THAN
//==============================================================================


/*******************************************************************************
  if hud countdown is Greater Than SECONDS
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      SECONDS: Unsigned Integer, 0 means TRUE on count-down only.
  @exception: SECONDS can NOT test negative values (counting up)
*******************************************************************************/
#define IFHudCountdownGreaterThan(SECONDS, GOTOLABEL)  \
                    AI_IFHudCountdownGreaterThan  ,  \
                    CharArrayFrom16(SECONDS) , \
                    GOTOLABEL ,

#define AI_IFHudCountdownGreaterThan_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## CHR TRY SPAWNING AT PAD
//==============================================================================


/*******************************************************************************
  Spawn new chr at pad
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      BITFIELD: uses SPAWN_# defines
  @param      AI_LIST_ID: Assign this 16bit AI_LIST ID to Chr
  @exception: If out of memory chr can NOT spawn.
              If pad is blocked, attempt to spawn chr around pad.
              By default, guard will NOT spawn if target pad can be seen by Bond.
              However this is ignored if passed SPAWN_IGNORE_PAD_SIGHT_CHECK flag.
*******************************************************************************/
#define TRYSpawningChrAtPad(BODY_NUM, HEAD_NUM, PAD, AI_LIST_ID, BITFIELD, GOTOLABEL)  \
                    AI_TRYSpawningChrAtPad  ,  \
                    BODY_NUM , \
                    HEAD_NUM , \
                    CharArrayFrom16(PAD) , \
                    CharArrayFrom16(AI_LIST_ID) , \
                    CharArrayFrom32(BITFIELD) , \
                    GOTOLABEL ,

#define AI_TRYSpawningChrAtPad_LENGTH   (AICMDSIZE +1   +1   +2   +2   +4   +1    )



# 8921 "src/aicommands.def"
//==============================================================================
//## CHR TRY SPAWNING NEXT TO UNSEEN CHR
//==============================================================================


/*******************************************************************************
  Spawn a chr next to another chr
*******************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      BITFIELD: uses SPAWN_# defines
  @param      AI_LIST_ID: Assign this 16bit AI_LIST ID to Chr
  @exception: If out of memory or chr/pad is in view of Bond - chr can NOT spawn.
              Target chr must still exist in level or else command will crash.
              Will not spawn chr if target chr has been seen before
              (CHRFLAG_HAS_BEEN_ON_SCREEN)
*******************************************************************************/
#define TRYSpawningChrNextToChr(BODY_NUM, HEAD_NUM, CHR_NUM_TARGET, AI_LIST_ID, BITFIELD, GOTOLABEL)  \
                    AI_TRYSpawningChrNextToChr  ,  \
                    BODY_NUM , \
                    HEAD_NUM , \
                    CHR_NUM_TARGET , \
                    CharArrayFrom16(AI_LIST_ID) , \
                    CharArrayFrom32(BITFIELD) , \
                    GOTOLABEL ,

#define AI_TRYSpawningChrNextToChr_LENGTH   (AICMDSIZE +1   +1   +1   +2   +4   +1    )



# 8969 "src/aicommands.def"
//==============================================================================
//## GUARD TRY SPAWNING ITEM
//==============================================================================


/*******************************************************************************
  Spawn Item/Weapon for Me
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      PROPFLAG uses PROPFLAG defines - NOT PROPFLAG2!
  @param      PROP_NUM: use PROP_xxx eg PROP_CHRWPPK for visible model
  @param      ITEM_NUM: use ITEM_xxx eg ITEM_WPPK for item type
  @exception: If out of memory or hands occupied - Item can NOT spawn.
              Spawned Prop must have a holding position command within the
              model file, else use conceal flag so guard does not attempt to
              hold Prop
*******************************************************************************/
#define TRYGiveMeItem(PROP_NUM, ITEM_NUM, PROPFLAG, GOTOLABEL)  \
                    AI_TRYGiveMeItem  ,  \
                    CharArrayFrom16(PROP_NUM) , \
                    ITEM_NUM , \
                    CharArrayFrom32(PROPFLAG) , \
                    GOTOLABEL ,

#define AI_TRYGiveMeItem_LENGTH   (AICMDSIZE +2   +1   +4   +1    )



# 9072 "src/aicommands.def"
//==============================================================================
//## GUARD TRY SPAWNING HAT
//==============================================================================


/*******************************************************************************
  Spawn hat on Me
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      PROPFLAG uses PROPFLAG defines - NOT PROPFLAG2!
  @param      PROP_NUM: use PROP_xxx eg PROP_CHRWPPK for visible model
  @exception: If out of memory or already have hat - Item can NOT spawn.
              Spawned Prop must have a holding position command within the
              model file.
*******************************************************************************/
#define TRYGiveMeHat(PROP_NUM, PROP_BITFIELD, GOTOLABEL)  \
                    AI_TRYGiveMeHat  ,  \
                    CharArrayFrom16(PROP_NUM) , \
                    CharArrayFrom32(PROP_BITFIELD) , \
                    GOTOLABEL ,

#define AI_TRYGiveMeHat_LENGTH   (AICMDSIZE +2   +4   +1    )



//==============================================================================
//## CHR TRY SPAWNING CLONE
//==============================================================================


/*******************************************************************************
  If CHR_NUM has clone flag on, spawn a clone
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      AI_LIST_ID Assign this 16bit AI_LIST ID to Clone
  @exception: Clone flag is stored in chr->chrflags which is assigned at setup
              Newly spawned clone is placed in front of original chr
*******************************************************************************/
#define TRYCloningChr(CHR_NUM, AI_LIST_ID, GOTOLABEL)  \
                    AI_TRYCloningChr  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(AI_LIST_ID) , \
                    GOTOLABEL ,

#define AI_TRYCloningChr_LENGTH   (AICMDSIZE +1   +2   +1    )



# 9233 "src/aicommands.def"
/*******************************************************************************
  If I have clone flag on, spawn a clone
********************************************************************************
  @return     Continue execution from LABEL if Successful
  @param      AI_LIST_ID Assign this 16bit AI_LIST ID to Clone
  @exception: Clone flag is stored in chr->chrflags which is assigned at setup
              Newly spawned clone is placed in front of original chr
*******************************************************************************/
#define TRYCloningMe(AI_LIST_ID, GOTOLABEL)  \
                TRYCloningChr(CHR_SELF, AI_LIST_ID, GOTOLABEL)



# 9249 "src/aicommands.def"
//==============================================================================
//## TEXT PRINT BOTTOM
//==============================================================================


/*******************************************************************************
  Print text slot to bottom left part of screen (where pickup text is located)
********************************************************************************
  @exception: If text slot is not currently allocated in memory, game will softlock.
        Expects string to end with '\n' (LF) character
*******************************************************************************/
#define TextPrintBottom(TEXT_SLOT)  \
                    AI_TextPrintBottom  ,  \
                    CharArrayFrom16(TEXT_SLOT) ,

#define AI_TextPrintBottom_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//## TEXT PRINT TOP
//==============================================================================


/*******************************************************************************
  Print text slot to top part of screen
********************************************************************************
  @exception: If text slot is not currently allocated in memory, game will softlock.
        Expects string to end with '\n' (LF) character
*******************************************************************************/
#define TextPrintTop(TEXT_SLOT)  \
                    AI_TextPrintTop  ,  \
                    CharArrayFrom16(TEXT_SLOT) ,

#define AI_TextPrintTop_LENGTH   (AICMDSIZE +2    )



//==============================================================================
//# SFX COMMANDS
//==============================================================================
//==============================================================================
//## SFX PLAY
//==============================================================================


/*******************************************************************************
  Play a sound effect
********************************************************************************
  @exception: Channel argument range is 0-7.
        Use a channel if you plan on modifying sfx volume with SFX Commands;
            SFX_EMIT_FROM_OBJECT
            SFX_EMIT_FROM_PAD
            SFX_SET_CHANNEL_VOLUME
            SFX_FADE_CHANNEL_VOLUME
            SFX_STOP_CHANNEL
            IF_SFX_CHANNEL_VOLUME_LESS_THAN
        If you do NOT plan on doing this, use an invalid channel such as -1.
        This will play the sfx but not bother initializing channel
        data for SFX Commands.
        If a sfx is already occupying channel, retriggering sfx will overwrite
        old sfx slot data and no longer can be used by SFX Commands
*******************************************************************************/
#define SfxPlay(SOUND_NUM, CHANNEL_NUM)  \
                    AI_SfxPlay  ,  \
                    CharArrayFrom16(SOUND_NUM) , \
                    CHANNEL_NUM ,

#define AI_SfxPlay_LENGTH   (AICMDSIZE +2   +1    )



# 9372 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Play a sound effect
********************************************************************************
  @exception: Channel argument range is 0-7.
        Use a channel if you plan on modifying sfx volume with SFX Commands;
            SFX_EMIT_FROM_OBJECT
            SFX_EMIT_FROM_PAD
            SFX_SET_CHANNEL_VOLUME
            SFX_FADE_CHANNEL_VOLUME
            SFX_STOP_CHANNEL
            IF_SFX_CHANNEL_VOLUME_LESS_THAN
        If you do NOT plan on doing this, use an invalid channel such as -1.
        This will play the sfx but not bother initializing channel
        data for SFX Commands.
        If a sfx is already occupying channel, retriggering sfx will overwrite
        old sfx slot data and no longer can be used by SFX Commands
*******************************************************************************/
#define SFX_PLAY_SIMPLE(SOUND_NUM)  \
                SfxPlay(SOUND_NUM, -1)



# 9379 "src/aicommands.def"
//==============================================================================
//## SFX EMIT FROM OBJECT
//==============================================================================


/*******************************************************************************
  Sets an occupied sfx channel to emit from a tagged object
********************************************************************************
  @param      VOL_DECAY_TIME60: is number of ticks to fully transition from
              max volume to target volume
  @exception: Panning is not calculated (mono), only affects volume.
*******************************************************************************/
#define SfxEmitFromObject(CHANNEL_NUM, OBJECT_TAG, VOL_DECAY_TIME60)  \
                    AI_SfxEmitFromObject  ,  \
                    CHANNEL_NUM , \
                    OBJECT_TAG , \
                    CharArrayFrom16(VOL_DECAY_TIME60) ,

#define AI_SfxEmitFromObject_LENGTH   (AICMDSIZE +1   +1   +2    )



//==============================================================================
//## SFX EMIT FROM PAD
//==============================================================================


/*******************************************************************************
  Sets an occupied sfx channel to emit from a pad
********************************************************************************
  @param VOL_DECAY_TIME60 is number of ticks to fully transition from
                max volume to target volume
  @exception: Panning is not calculated (mono), only affects volume.
*******************************************************************************/
#define SfxEmitFromPad(CHANNEL_NUM, PAD, VOL_DECAY_TIME60)  \
                    AI_SfxEmitFromPad  ,  \
                    CHANNEL_NUM , \
                    CharArrayFrom16(PAD) , \
                    CharArrayFrom16(VOL_DECAY_TIME60) ,

#define AI_SfxEmitFromPad_LENGTH   (AICMDSIZE +1   +2   +2    )



//==============================================================================
//## SFX SET CHANNEL VOLUME
//==============================================================================


/*******************************************************************************
  Sets an occupied sfx channel's volume
********************************************************************************
  @param      TRANSITION_TIME60: is number of ticks to fade between current
              volume to TARGET_VOLUME
  param       TARGET_VOLUME: signed range 0 - 100% (0x0000-0x7FFF)
  @exception: TARGET_VOLUME can NOT be negative
*******************************************************************************/
#define SfxSetChannelVolume(CHANNEL_NUM, TARGET_VOLUME, TRANSITION_TIME60)  \
                    AI_SfxSetChannelVolume  ,  \
                    CHANNEL_NUM , \
                    CharArrayFrom16(TARGET_VOLUME) , \
                    CharArrayFrom16(TRANSITION_TIME60) ,

#define AI_SfxSetChannelVolume_LENGTH   (AICMDSIZE +1   +2   +2    )



//==============================================================================
//## SFX FADE CHANNEL VOLUME
//==============================================================================


/*******************************************************************************
  Fade out an occupied sfx channel's volume by volume percent
********************************************************************************
  @param TRANSITION_TIME60: is number of ticks to fade between current
                volume to TARGET_VOLUME
  @param TARGET_VOLUME: signed range 0 - 100% (0x0000-0x7FFF)
  @exception: TARGET_VOLUME can NOT be negative
*******************************************************************************/
#define SfxFadeChannelVolume(CHANNEL_NUM, TARGET_VOLUME, TRANSITION_TIME60)  \
                    AI_SfxFadeChannelVolume  ,  \
                    CHANNEL_NUM , \
                    CharArrayFrom16(TARGET_VOLUME) , \
                    CharArrayFrom16(TRANSITION_TIME60) ,

#define AI_SfxFadeChannelVolume_LENGTH   (AICMDSIZE +1   +2   +2    )



//==============================================================================
//## SFX STOP CHANNEL
//==============================================================================


/*******************************************************************************
  Stop playing sfx in occupied sfx channel
*******************************************************************************/
#define SfxStopChannel(CHANNEL_NUM)  \
                    AI_SfxStopChannel  ,  \
                    CHANNEL_NUM ,

#define AI_SfxStopChannel_LENGTH   (AICMDSIZE +1    )



# 9627 "src/aicommands.def"
//==============================================================================
//## IF SFX CHANNEL VOLUME LESS THAN
//==============================================================================


/*******************************************************************************
  If a sfx channel's volume is < volume argument
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param VOLUME signed range 0 - 100% (0x0000-0x7FFF)
  @exception: If sfx channel is free (no audio playing), Goto LABEL.
        VOLUME can NOT be negative
*******************************************************************************/
#define IFSfxChannelVolumeLessThan(CHANNEL_NUM, VOLUME, GOTOLABEL)  \
                    AI_IFSfxChannelVolumeLessThan  ,  \
                    CHANNEL_NUM , \
                    CharArrayFrom16(VOLUME) , \
                    GOTOLABEL ,

#define AI_IFSfxChannelVolumeLessThan_LENGTH   (AICMDSIZE +1   +2   +1    )



//==============================================================================
//# SFX COMMANDS END
//==============================================================================
//==============================================================================
//# VEHICHLE COMMANDS
//==============================================================================
//==============================================================================
//## VEHICLE START PATH
//==============================================================================


/*******************************************************************************
  Makes vehicle follow a predefined path within setup
*******************************************************************************/
#define VehicleStartPath(PATH_NUM)  \
                    AI_VehicleStartPath  ,  \
                    PATH_NUM ,

#define AI_VehicleStartPath_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## VEHICLE SPEED
//==============================================================================


/*******************************************************************************
  Sets vehicle speed, usually paired with VEHICLE_START_PATH
********************************************************************************
  @param TOP_SPEED Unsigned (1000 = 1 meter per second)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define VehicleSpeed(TOP_SPEED, ACCELERATION_TIME60)  \
                    AI_VehicleSpeed  ,  \
                    CharArrayFrom16(TOP_SPEED) , \
                    CharArrayFrom16(ACCELERATION_TIME60) ,

#define AI_VehicleSpeed_LENGTH   (AICMDSIZE +2   +2    )



//POLYMORPHS
/*******************************************************************************
  Sets vehicle speed, usually paired with VEHICLE_START_PATH
********************************************************************************
  @param TOP_SPEED Unsigned (1000 = 1 meter per second)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define VEHICLE_SPEED_MPH(TOP_SPEED, MPH_PER_SECOND)  \
                VehicleSpeed((TOP_SPEED * 447), TOP_SPEED*(60/MPH_PER_SECOND))



# 9766 "src/aicommands.def"
/*******************************************************************************
  Sets vehicle speed, usually paired with VEHICLE_START_PATH
********************************************************************************
  @param TOP_SPEED Unsigned (1000 = 1 meter per second)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define VEHICLE_SPEED_KPH(TOP_SPEED, KPH_PER_SECOND)  \
                VehicleSpeed((TOP_SPEED * 278), TOP_SPEED*(60/KPH_PER_SECOND))



# 9770 "src/aicommands.def"
/*******************************************************************************
  Sets vehicle speed, usually paired with VEHICLE_START_PATH
********************************************************************************
  @param TOP_SPEED Unsigned (1000 = 1 meter per second)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define VEHICLE_SPEED_MS(TOP_SPEED, MSS)  \
                VehicleSpeed((TOP_SPEED * 1000), TOP_SPEED*(60/MSS))



# 9774 "src/aicommands.def"
//==============================================================================
//## AIRCRAFT ROTOR SPEED
//==============================================================================


/*******************************************************************************
  Sets aircrafts rotor speed
********************************************************************************
  @param ROTOR_SPEED Unsigned Revolutions Per Minute (RPM)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define AircraftRotorSpeed(ROTOR_SPEED, ACCELERATION_TIME60)  \
                    AI_AircraftRotorSpeed  ,  \
                    CharArrayFrom16(ROTOR_SPEED) , \
                    CharArrayFrom16(ACCELERATION_TIME60) ,

#define AI_AircraftRotorSpeed_LENGTH   (AICMDSIZE +2   +2    )



//POLYMORPHS
/*******************************************************************************
  Sets aircrafts rotor speed
********************************************************************************
  @param ROTOR_SPEED Unsigned Revolutions Per Minute (RPM)
              ACCELERATION_TIME60 is number of game ticks to reach top speed
              (lower = faster)
*******************************************************************************/
#define AIRCRAFT_ROTOR_SPEED_RPMS(ROTOR_SPEED, RPMS)  \
                AircraftRotorSpeed(ROTOR_SPEED, ROTOR_SPEED*(60/RPMS))



# 9822 "src/aicommands.def"
//==============================================================================
//# VEHICHLE COMMANDS END
//==============================================================================
//==============================================================================
//## IF CAMERA IS IN INTRO
//==============================================================================


/*******************************************************************************
  If camera mode equal to INTRO_CAM/FADESWIRL_CAM (viewing mission intro)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: If setup lacks intro camera structs, intro will be skipped
*******************************************************************************/
#define IFCameraIsInIntro(GOTOLABEL)  \
                    AI_IFCameraIsInIntro  ,  \
                    GOTOLABEL ,

#define AI_IFCameraIsInIntro_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF CAMERA IS IN BOND SWIRL
//==============================================================================


/*******************************************************************************
  If camera mode equal to SWIRL_CAM (moving to back of Bond's head)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: If setup lacks swirl points, intro swirl will be skipped
*******************************************************************************/
#define IFCameraIsInBondSwirl(GOTOLABEL)  \
                    AI_IFCameraIsInBondSwirl  ,  \
                    GOTOLABEL ,

#define AI_IFCameraIsInBondSwirl_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## TV CHANGE SCREEN BANK
//==============================================================================


/*******************************************************************************
  Change the screen bank of a tagged TV monitor
********************************************************************************
  @exception: If tagged object has multiple screens, use SCREEN_INDEX to set.
        If tagged object has one screen, SCREEN_INDEX is ignored
*******************************************************************************/
#define TvChangeScreenBank(OBJECT_TAG, SCREEN_INDEX, SCREEN_BANK)  \
                    AI_TvChangeScreenBank  ,  \
                    OBJECT_TAG , \
                    SCREEN_INDEX , \
                    SCREEN_BANK ,

#define AI_TvChangeScreenBank_LENGTH   (AICMDSIZE +1   +1   +1    )



//==============================================================================
//## IF BOND IN TANK
//==============================================================================


/*******************************************************************************
  If Bond is controlling tank
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFBondInTank(GOTOLABEL)  \
                    AI_IFBondInTank  ,  \
                    GOTOLABEL ,

#define AI_IFBondInTank_LENGTH   (AICMDSIZE +1    )


