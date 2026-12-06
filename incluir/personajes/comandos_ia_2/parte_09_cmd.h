
typedef struct AiUnsetMychrflagsRecord
{
    u8  cmd;
    s32 CHRFLAGS;
} AiUnsetMychrflagsRecord;

typedef struct AiIFMychrflagsHasRecord
{
    u8  cmd;
    s32 CHRFLAGS;
    u8  GOTOLABEL;
} AiIFMychrflagsHasRecord;

typedef struct AiSetChrchrflagsRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s32 CHRFLAGS;
} AiSetChrchrflagsRecord;

typedef struct AiUnsetChrchrflagsRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s32 CHRFLAGS;
} AiUnsetChrchrflagsRecord;

typedef struct AiIFChrchrflagsHasRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s32 CHRFLAGS;
    u8  GOTOLABEL;
} AiIFChrchrflagsHasRecord;

typedef struct AiSetObjectFlagsRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITFIELD;
} AiSetObjectFlagsRecord;

typedef struct AiUnsetObjectFlagsRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITFIELD;
} AiUnsetObjectFlagsRecord;

typedef struct AiIFObjectFlagsHasRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITS;
    u8  GOTOLABEL;
} AiIFObjectFlagsHasRecord;

typedef struct AiSetObjectFlags2Record
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITS;
} AiSetObjectFlags2Record;

typedef struct AiUnsetObjectFlags2Record
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITS;
} AiUnsetObjectFlags2Record;

typedef struct AiIFObjectFlags2HasRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s32 BITFIELD;
    u8  GOTOLABEL;
} AiIFObjectFlags2HasRecord;

typedef struct AiSetMyChrPresetRecord
{
    u8 cmd;
    u8 PRESET;
} AiSetMyChrPresetRecord;

typedef struct AiSetChrChrPresetRecord
{
    u8 cmd;
    u8 CHR_NUM;
    u8 PRESET;
} AiSetChrChrPresetRecord;

typedef struct AiSetMyPadPresetRecord
{
    u8  cmd;
    s16 PAD_PRESET;
} AiSetMyPadPresetRecord;

typedef struct AiSetChrPadPresetRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s16 PAD_PRESET;
} AiSetChrPadPresetRecord;

typedef struct AiPRINTRecord
{
    u8 cmd;
    u8 val[];
} AiPRINTRecord;

typedef struct AiMyTimerStartRecord
{
    u8 cmd;
} AiMyTimerStartRecord;

typedef struct AiMyTimerResetRecord
{
    u8 cmd;
} AiMyTimerResetRecord;

typedef struct AiMyTimerPauseRecord
{
    u8 cmd;
} AiMyTimerPauseRecord;

typedef struct AiMyTimerResumeRecord
{
    u8 cmd;
} AiMyTimerResumeRecord;

typedef struct AiIFMyTimerIsNotRunningRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFMyTimerIsNotRunningRecord;

typedef struct AiIFMyTimerLessThanTicksRecord
{
    u8 cmd;
    u8 TICKS[3];
    u8 GOTOLABEL;
} AiIFMyTimerLessThanTicksRecord;

typedef struct AiIFMyTimerGreaterThanTicksRecord
{
    u8 cmd;
    u8 TICKS[3];
    u8 GOTOLABEL;
} AiIFMyTimerGreaterThanTicksRecord;

typedef struct AiHudCountdownShowRecord
{
    u8 cmd;
} AiHudCountdownShowRecord;

typedef struct AiHudCountdownHideRecord
{
    u8 cmd;
} AiHudCountdownHideRecord;

typedef struct AiHudCountdownSetRecord
{
    u8  cmd;
    s16 SECONDS;
} AiHudCountdownSetRecord;

typedef struct AiHudCountdownStopRecord
{
    u8 cmd;
} AiHudCountdownStopRecord;

typedef struct AiHudCountdownStartRecord
{
    u8 cmd;
} AiHudCountdownStartRecord;

typedef struct AiIFHudCountdownIsNotRunningRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFHudCountdownIsNotRunningRecord;

typedef struct AiIFHudCountdownLessThanRecord
{
    u8  cmd;
    s16 SECONDS;
    u8  GOTOLABEL;
} AiIFHudCountdownLessThanRecord;

typedef struct AiIFHudCountdownGreaterThanRecord
{
    u8  cmd;
    s16 SECONDS;
    u8  GOTOLABEL;
} AiIFHudCountdownGreaterThanRecord;

typedef struct AiTRYSpawningChrAtPadRecord
{
    u8  cmd;
    u8  BODY_NUM;
    s8  HEAD_NUM;
    s16 PAD;
    s16 AI_LIST_ID;
    s32 BITFIELD;
    u8  GOTOLABEL;
} AiTRYSpawningChrAtPadRecord;

typedef struct AiTRYSpawningChrNextToChrRecord
{
    u8  cmd;
    u8  BODY_NUM;
    s8  HEAD_NUM;
    u8  CHR_NUM_TARGET;
    s16 AI_LIST_ID;
    s32 BITFIELD;
    u8  GOTOLABEL;
} AiTRYSpawningChrNextToChrRecord;

typedef struct AiTRYGiveMeItemRecord
{
    u8  cmd;
    s16 PROP_NUM;
    u8  ITEM_NUM;
    s32 PROPFLAG;
    u8  GOTOLABEL;
} AiTRYGiveMeItemRecord;

typedef struct AiTRYGiveMeHatRecord
{
    u8  cmd;
    s16 PROP_NUM;
    s32 PROP_BITFIELD;
    u8  GOTOLABEL;
} AiTRYGiveMeHatRecord;

typedef struct AiTRYCloningChrRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s16 AI_LIST_ID;
    u8  GOTOLABEL;
} AiTRYCloningChrRecord;

typedef struct AiTextPrintBottomRecord
{
    u8  cmd;
    s16 txt;
} AiTextPrintBottomRecord;

typedef struct AiTextPrintTopRecord
{
    u8  cmd;
    s16 txt;
} AiTextPrintTopRecord;

typedef struct AiSfxPlayRecord
{
    u8  cmd;
    s16 SOUND_NUM;
    s8  CHANNEL_NUM;
} AiSfxPlayRecord;

typedef struct AiSfxEmitFromObjectRecord
{
    u8  cmd;
    s8  slotID;
    u8  OBJECT_TAG;
    s16 sfxID;
} AiSfxEmitFromObjectRecord;

typedef struct AiSfxEmitFromPadRecord
{
    u8  cmd;
    s8  slotID;
    s16 PAD;
    s16 sfxID;
} AiSfxEmitFromPadRecord;

typedef struct AiSfxSetChannelVolumeRecord
{
    u8  cmd;
    s8  slotID;
    s16 TARGET_VOLUME;
    s16 sfxID;
} AiSfxSetChannelVolumeRecord;

typedef struct AiSfxFadeChannelVolumeRecord
{
    u8  cmd;
    s8  slotID;
    s16 TARGET_VOLUME;
    s16 sfxID;
} AiSfxFadeChannelVolumeRecord;

typedef struct AiSfxStopChannelRecord
{
    u8 cmd;
    s8 CHANNEL_NUM;
} AiSfxStopChannelRecord;

typedef struct AiIFSfxChannelVolumeLessThanRecord
{
    u8  cmd;
    s8  slotID;
    s16 VOLUME;
    u8  GOTOLABEL;
} AiIFSfxChannelVolumeLessThanRecord;

typedef struct AiVehicleStartPathRecord
{
    u8 cmd;
    u8 PATH_NUM;
} AiVehicleStartPathRecord;

typedef struct AiVehicleSpeedRecord
{
    u8  cmd;
    s16 TOP_SPEED;
    s16 ACCELERATION_TIME60;
} AiVehicleSpeedRecord;

typedef struct AiAircraftRotorSpeedRecord
{
    u8  cmd;
    s16 ROTOR_SPEED;
    s16 ACCELERATION_TIME60;
} AiAircraftRotorSpeedRecord;

typedef struct AiIFCameraIsInIntroRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFCameraIsInIntroRecord;

typedef struct AiIFCameraIsInBondSwirlRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFCameraIsInBondSwirlRecord;

typedef struct AiTvChangeScreenBankRecord
{
    u8 cmd;
    u8 OBJECT_TAG;
    u8 SCREEN_INDEX;
    u8 SCREEN_BANK;
} AiTvChangeScreenBankRecord;

typedef struct AiIFBondInTankRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFBondInTankRecord;

typedef struct AiEndLevelRecord
{
    u8 cmd;
} AiEndLevelRecord;

typedef struct AiCameraReturnToBondRecord
{
    u8 cmd;
} AiCameraReturnToBondRecord;

typedef struct AiCameraLookAtBondFromPadRecord
{
    u8  cmd;
    s16 PAD;
} AiCameraLookAtBondFromPadRecord;

typedef struct AiCameraSwitchRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s16 LOOK_AT_BOND_FLAG;
    s16 UNUSED_FLAG;
} AiCameraSwitchRecord;

typedef struct AiIFBondYPosLessThanRecord
{
    u8  cmd;
    s16 Y_POS;
    u8  GOTOLABEL;
} AiIFBondYPosLessThanRecord;

typedef struct AiBondDisableControlRecord
{
    u8 cmd;
    u8 val;
} AiBondDisableControlRecord;

typedef struct AiBondEnableControlRecord
{
    u8 cmd;
} AiBondEnableControlRecord;

typedef struct AiTRYTeleportingChrToPadRecord
{
    u8  cmd;
    u8  CHR_NUM;
    s16 PAD;
    u8  GOTOLABEL;
} AiTRYTeleportingChrToPadRecord;

typedef struct AiScreenFadeToBlackRecord
{
    u8 cmd;
} AiScreenFadeToBlackRecord;

typedef struct AiScreenFadeFromBlackRecord
{
    u8 cmd;
} AiScreenFadeFromBlackRecord;

typedef struct AiIFScreenFadeCompletedRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFScreenFadeCompletedRecord;

typedef struct AiHideAllChrsRecord
{
    u8 cmd;
} AiHideAllChrsRecord;

typedef struct AiShowAllChrsRecord
{
    u8 cmd;
} AiShowAllChrsRecord;

typedef struct AiDoorOpenInstantRecord
{
    u8 cmd;
    u8 OBJECT_TAG;
} AiDoorOpenInstantRecord;

typedef struct AiChrRemoveItemInHandRecord
{
    u8 cmd;
    u8 CHR_NUM;
    u8 HAND_INDEX;
} AiChrRemoveItemInHandRecord;

typedef struct AiIfNumberOfActivePlayersLessThanRecord
{
    u8 cmd;
    s8 NUMBER;
    u8 GOTOLABEL;
} AiIfNumberOfActivePlayersLessThanRecord;

typedef struct AiIFBondItemTotalAmmoLessThanRecord
{
    u8 cmd;
    s8 ITEM_NUM;
    s8 AMMO_TOTAL;
    u8 GOTOLABEL;
} AiIFBondItemTotalAmmoLessThanRecord;

typedef struct AiBondEquipItemRecord
{
    u8 cmd;
    s8 ITEM_NUM;
} AiBondEquipItemRecord;

typedef struct AiBondEquipItemCinemaRecord
{
    u8 cmd;
    s8 ITEM_NUM;
} AiBondEquipItemCinemaRecord;

typedef struct AiBondSetLockedVelocityRecord
{
    u8 cmd;
    s8 X_SPEED60;
    s8 Z_SPEED60;
} AiBondSetLockedVelocityRecord;

typedef struct AiIFObjectInRoomWithPadRecord
{
    u8  cmd;
    u8  OBJECT_TAG;
    s16 PAD;
    u8  GOTOLABEL;
} AiIFObjectInRoomWithPadRecord;

typedef struct AiIFImFiringAndLockedForwardRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFImFiringAndLockedForwardRecord;

typedef struct AiIFImFiringRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFImFiringRecord;

typedef struct AiSwitchSkyRecord
{
    u8 cmd;
} AiSwitchSkyRecord;

typedef struct AiTriggerFadeAndExitLevelOnButtonPressRecord
{
    u8 cmd;
} AiTriggerFadeAndExitLevelOnButtonPressRecord;

typedef struct AiIFBondIsDeadRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFBondIsDeadRecord;

typedef struct AiBondDisableDamageAndPickupsRecord
{
    u8 cmd;
} AiBondDisableDamageAndPickupsRecord;

typedef struct AiBondHideWeaponsRecord
{
    u8 cmd;
} AiBondHideWeaponsRecord;

typedef struct AiCameraOrbitPadRecord
{
    u8  cmd;
    s16 LAT_DISTANCE;
    s16 VERT_DISTANCE;
    s16 ORBIT_SPEED60;
    s16 PAD;
    s16 Y_POS_OFFSET;
    s16 INITIAL_ROTATION;
} AiCameraOrbitPadRecord;

typedef struct AiCreditsRollRecord
{
    u8 cmd;
} AiCreditsRollRecord;

typedef struct AiIFCreditsHasCompletedRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFCreditsHasCompletedRecord;

typedef struct AiIFObjectiveAllCompletedRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFObjectiveAllCompletedRecord;

typedef struct AiIFFolderActorIsEqualRecord
{
    u8 cmd;
    s8 BOND_ACTOR_INDEX;
    u8 GOTOLABEL;
} AiIFFolderActorIsEqualRecord;

typedef struct AiIFBondDamageAndPickupsDisabledRecord
{
    u8 cmd;
    u8 GOTOLABEL;
} AiIFBondDamageAndPickupsDisabledRecord;

typedef struct AiMusicPlaySlotRecord
{
    u8 cmd;
    s8 MUSIC_SLOT;
    u8 SECONDS_STOPPED_DURATION;
    u8 SECONDS_TOTAL_DURATION;
} AiMusicPlaySlotRecord;

typedef struct AiMusicStopSlotRecord
{
    u8 cmd;
    s8 MUSIC_SLOT;
} AiMusicStopSlotRecord;

typedef struct AiTriggerExplosionsAroundBondRecord
{
    u8 cmd;
} AiTriggerExplosionsAroundBondRecord;

typedef struct AiIFKilledCiviliansGreaterThanRecord
{
    u8 cmd;
    u8 CIVILIANS_KILLED;
    u8 GOTOLABEL;
} AiIFKilledCiviliansGreaterThanRecord;

typedef struct AiIFChrWasShotSinceLastCheckRecord
{
    u8 cmd;
    u8 CHR_NUM;
    u8 GOTOLABEL;
} AiIFChrWasShotSinceLastCheckRecord;

typedef struct AiBondKilledInActionRecord
{
    u8 cmd;
} AiBondKilledInActionRecord;

typedef struct AiRaiseArmsRecord
{
    u8 cmd;
} AiRaiseArmsRecord;

typedef struct AiGasLeakAndFadeFogRecord
{
    u8 cmd;
} AiGasLeakAndFadeFogRecord;

typedef struct AiObjectRocketLaunchRecord
{
    u8 cmd;
    u8 OBJECT_TAG;
} AiObjectRocketLaunchRecord;

#pragma pack(0)
