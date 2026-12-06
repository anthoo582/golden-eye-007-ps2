
/*******************************************************************************
  Is Bond looking/aiming at me?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Also checks if player's crosshair is aiming at guard
*******************************************************************************/
#define IFImTargetedByBond(GOTOLABEL)  \
                    AI_IFImTargetedByBond  ,  \
                    GOTOLABEL ,

#define AI_IFImTargetedByBond_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD SHOT FROM BOND MISSED
//==============================================================================


/*******************************************************************************
  Did Bond's shot miss/land near me?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Command will sometimes Goto LABEL if guard was shot - use
              IF_GUARD_WAS_SHOT_OR_SEEN_WITHIN_LAST_10_SECS instead to check if
              guard was shot recently (more consistent)
*******************************************************************************/
#define IFBondMissedMe(GOTOLABEL)  \
                    AI_IFBondMissedMe  ,  \
                    GOTOLABEL ,

#define AI_IFBondMissedMe_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF GUARD COUNTER CLOCKWISE DIRECTION TO BOND LESS THAN
//==============================================================================
// Alternative Names?
// aiIfTargetInFovLeft or aiIfBondOutOfFov


/*******************************************************************************
  Is my counter-clockwise angle to Bond Less Than ANGLE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      ANGLE: 0 - 255 Unsigned Integer
  @exception: This is RAW byte command, use either Deg or Rad Varient
*******************************************************************************/
#define IFMyAngleToBondLessThan(ANGLE, GOTOLABEL)  \
                    AI_IFMyAngleToBondLessThan  ,  \
                    ANGLE , \
                    GOTOLABEL ,

#define AI_IFMyAngleToBondLessThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my counter-clockwise angle to Bond Less Than DEG?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DEG: Degrees
               00: Never TRUE, angle is always above 0
               90: Bond must be within my 9-to-12 o'clock
              180: Bond must be on my left-side 6-to-12 o'clock
              270: Bond must be within my 3-to-12 o'clock
              360: Always TRUE - angle is always Less Than 360
*******************************************************************************/
#define IFMyAngleToBondLessThanDeg(DEG, GOTOLABEL)  \
                IFMyAngleToBondLessThan(DEG2BYTE(DEG), GOTOLABEL)



# 3519 "src/aicommands.def"
/*******************************************************************************
  Is my counter-clockwise angle to Bond Less Than RAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param RAD: Radians
               00: Never TRUE, angle is always above 0
               PI: Bond must be on my left-side 6-to-12 o'clock
              TAU: Always TRUE - angle is always Less Than TAU
*******************************************************************************/
#define IFMyAngleToBondLessThanRad(RAD, GOTOLABEL)  \
                IFMyAngleToBondLessThan(RAD2BYTE(RAD), GOTOLABEL)



# 3536 "src/aicommands.def"
//==============================================================================
//## IF GUARD COUNTER CLOCKWISE DIRECTION TO BOND GREATER THAN
//==============================================================================


/*******************************************************************************
  Is my counter-clockwise angle to Bond Greater Than ANGLE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      ANGLE: 0 - 255 Unsigned Integer
  @exception: This is RAW byte command, use either Deg or Rad Varient
*******************************************************************************/
#define IFMyAngleToBondGreaterThan(ANGLE, GOTOLABEL)  \
                    AI_IFMyAngleToBondGreaterThan  ,  \
                    ANGLE , \
                    GOTOLABEL ,

#define AI_IFMyAngleToBondGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my counter-clockwise angle to Bond Greater Than DEG?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DEG: Degrees
               00: Always TRUE, angle is always above 0
               90: Bond must be within my 12-to-9 o'clock
              180: Bond must be on my right-side 12-to-6 o'clock
              270: Bond must be within my 12-to-3 o'clock
              360: Never TRUE - angle is always Less Than 360
******************************************************************************/
#define IFMyAngleToBondGreaterThanDeg(DEG, GOTOLABEL)  \
                IFMyAngleToBondGreaterThan(DEG2BYTE(DEG), GOTOLABEL)



# 3599 "src/aicommands.def"
/*******************************************************************************
  Is my counter-clockwise angle to Bond Greater Than RAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param RAD: Radians
               00: Always TRUE, angle is always above 0
               PI: Bond must be on my right-side 6-to-12 o'clock
              TAU: Never TRUE - angle is always Less Than TAU
*******************************************************************************/
#define IFMyAngleToBondGreaterThanRad(RAD, GOTOLABEL)  \
                IFMyAngleToBondGreaterThan(RAD2BYTE(RAD), GOTOLABEL)



# 3616 "src/aicommands.def"
//==============================================================================
//## IF GUARD COUNTER CLOCKWISE DIRECTION FROM BOND LESS THAN
//==============================================================================


/*******************************************************************************
  Is my counter-clockwise angle from Bond Less Than ANGLE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      ANGLE: 0 - 255 Unsigned Integer
  @exception: This is RAW byte command, use either Deg or Rad Varient
*******************************************************************************/
#define IFMyAngleFromBondLessThan(ANGLE, GOTOLABEL)  \
                    AI_IFMyAngleFromBondLessThan  ,  \
                    ANGLE , \
                    GOTOLABEL ,

#define AI_IFMyAngleFromBondLessThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my counter-clockwise angle from Bond Less Than DEG?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DEG: Degrees
               00: Never TRUE, angle is always above 0
               90: I must be within Bond's 9-to-12 o'clock
              180: I must be on Bond's left-side 6-to-12 o'clock
              270: I must be within Bond's 3-to-12 o'clock
              360: Always TRUE - angle is always Less Than 360
*******************************************************************************/
#define IFMyAngleFromBondLessThanDeg(DEG, GOTOLABEL)  \
                IFMyAngleFromBondLessThan(DEG2BYTE(DEG), GOTOLABEL)



# 3677 "src/aicommands.def"
/*******************************************************************************
  Is my counter-clockwise angle from Bond Less Than RAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param RAD: Radians
               00: Never TRUE, angle is always above 0
               PI: Bond must be on my left-side 6-to-12 o'clock
              TAU: Always TRUE - angle is always Less Than TAU
*******************************************************************************/
#define IFMyAngleFromBondLessThanRad(ANGLE, GOTOLABEL)  \
                IFMyAngleFromBondLessThan(RAD2BYTE(ANGLE), GOTOLABEL)



# 3694 "src/aicommands.def"
//==============================================================================
//## IF GUARD COUNTER CLOCKWISE ANGLE FROM BOND GREATER THAN
//==============================================================================


/*******************************************************************************
  Is my counter-clockwise angle from Bond Greater Than ANGLE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      ANGLE: 0 - 255 Unsigned Integer
  @exception: This is RAW byte command, use either Deg or Rad Varient
*******************************************************************************/
#define IFMyAngleFromBondGreaterThan(ANGLE, GOTOLABEL)  \
                    AI_IFMyAngleFromBondGreaterThan  ,  \
                    ANGLE , \
                    GOTOLABEL ,

#define AI_IFMyAngleFromBondGreaterThan_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my counter-clockwise angle from Bond Greater Than DEG?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param DEG: Degrees
               00: Always TRUE, angle is always above 0
               90: I must be within Bond's 12-to-9 o'clock
              180: I must be on Bond's right-side 12-to-6 o'clock
              270: I must be within Bond's 12-to-3 o'clock
              360: Never TRUE - angle is always Less Than 360
*******************************************************************************/
#define IFMyAngleFromBondGreaterThanDeg(DEG, GOTOLABEL)  \
                IFMyAngleFromBondGreaterThan(DEG2BYTE(DEG), GOTOLABEL)



# 3755 "src/aicommands.def"
/*******************************************************************************
  Is my counter-clockwise angle from Bond Greater Than RAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param RAD: Radians
               00: Always TRUE, angle is always above 0
               PI: I must be on Bond's right-side 12-to-6 o'clock
              TAU: Never TRUE - angle is always Less Than TAU
*******************************************************************************/
#define IFMyAngleFromBondGreaterThanRad(ANGLE, GOTOLABEL)  \
                IFMyAngleFromBondGreaterThan(RAD2BYTE(ANGLE), GOTOLABEL)



# 3772 "src/aicommands.def"
//==============================================================================
//## IF GUARD DISTANCE TO BOND LESS THAN
//==============================================================================


/*******************************************************************************
  Is my distance to Bond Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
*******************************************************************************/
#define IFMyDistanceToBondLessThanDecimeter(DISTANCE, GOTOLABEL)  \
                    AI_IFMyDistanceToBondLessThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    GOTOLABEL ,

#define AI_IFMyDistanceToBondLessThanDecimeter_LENGTH   (AICMDSIZE +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my distance to Bond Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to bond
********************************************************************************/
#define IFMyDistanceToBondLessThanMeter(DISTANCE, GOTOLABEL)  \
                IFMyDistanceToBondLessThanDecimeter((u16)(DISTANCE * 10), GOTOLABEL)



# 3827 "src/aicommands.def"
//==============================================================================
//## IF GUARD DISTANCE TO BOND GREATER THAN
//==============================================================================


/*******************************************************************************
  Is my distance to Bond Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
*******************************************************************************/
#define IFMyDistanceToBondGreaterThanDecimeter(DISTANCE, GOTOLABEL)  \
                    AI_IFMyDistanceToBondGreaterThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    GOTOLABEL ,

#define AI_IFMyDistanceToBondGreaterThanDecimeter_LENGTH   (AICMDSIZE +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is My distance to Bond Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to Bond
********************************************************************************/
#define IFMyDistanceToBondGreaterThanMeter(DISTANCE, GOTOLABEL)  \
                IFMyDistanceToBondGreaterThanDecimeter((u16)(DISTANCE * 10), GOTOLABEL)



# 3883 "src/aicommands.def"
//==============================================================================
//## IF CHR DISTANCE TO PAD LESS THAN
//==============================================================================


/*******************************************************************************
  Is My/Chr distance to PAD Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFChrDistanceToPadLessThanDecimeter(CHR_NUM, DISTANCE, PAD, GOTOLABEL)  \
                    AI_IFChrDistanceToPadLessThanDecimeter  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(DISTANCE) , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFChrDistanceToPadLessThanDecimeter_LENGTH   (AICMDSIZE +1   +2   +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is My/Chr distance to PAD Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFMyDistanceToPadLessThanDecimeter(DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadLessThanDecimeter(CHR_SELF, (DISTANCE), PAD, GOTOLABEL)



# 3934 "src/aicommands.def"
/*******************************************************************************
  Is My/Chr distance to PAD Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFChrDistanceToPadLessThanMeter(CHR_NUM, DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadLessThanDecimeter(CHR_NUM, (u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 3949 "src/aicommands.def"
/*******************************************************************************
  Is My/Chr distance to PAD Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFMyDistanceToPadLessThanMeter(DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadLessThanDecimeter(CHR_SELF, (u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 3953 "src/aicommands.def"
//==============================================================================
//## IF CHR DISTANCE TO PAD GREATER THAN
//==============================================================================


/*******************************************************************************
  Is My/Chr distance to PAD Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFChrDistanceToPadGreaterThanDecimeter(CHR_NUM, DISTANCE, PAD, GOTOLABEL)  \
                    AI_IFChrDistanceToPadGreaterThanDecimeter  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(DISTANCE) , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFChrDistanceToPadGreaterThanDecimeter_LENGTH   (AICMDSIZE +1   +2   +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is My/Chr distance to PAD Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFMyDistanceToPadGreaterThanDecimeter(DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadGreaterThanDecimeter(CHR_SELF, (DISTANCE), PAD, GOTOLABEL)



# 4004 "src/aicommands.def"
/*******************************************************************************
  Is My/Chr distance to PAD Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
  @param      CHR_NUM: ID of Chr (0-255)
********************************************************************************/
#define IFChrDistanceToPadGreaterThanMeter(CHR_NUM, DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadGreaterThanDecimeter(CHR_NUM, (u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 4018 "src/aicommands.def"
/*******************************************************************************
  Is My/Chr distance to PAD Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
  @param      CHR_NUM: ID of Chr (0-255)
********************************************************************************/
#define IFMyDistanceToPadGreaterThanMeter(DISTANCE, PAD, GOTOLABEL)  \
                IFChrDistanceToPadGreaterThanDecimeter(CHR_SELF, (u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 4022 "src/aicommands.def"
//==============================================================================
//## IF GUARD DISTANCE TO CHR LESS THAN
//==============================================================================


/*******************************************************************************
  Is my distance to CHR_NUM Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFMyDistanceToChrLessThanDecimeter(DISTANCE, CHR_NUM, GOTOLABEL)  \
                    AI_IFMyDistanceToChrLessThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFMyDistanceToChrLessThanDecimeter_LENGTH   (AICMDSIZE +2   +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my distance to CHR_NUM Less Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to chr
  @param      CHR_NUM: ID of Chr (0-255)
********************************************************************************/
#define IFMyDistanceToChrLessThanMeter(DISTANCE, CHR_NUM, GOTOLABEL)  \
                IFMyDistanceToChrLessThanDecimeter((u16)(DISTANCE * 10), CHR_NUM, GOTOLABEL)



# 4080 "src/aicommands.def"
//==============================================================================
//## IF GUARD DISTANCE TO CHR GREATER THAN
//==============================================================================


/*******************************************************************************
  Is my distance to CHR_NUM Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @param      CHR_NUM: ID of Chr (0-255)
********************************************************************************/
#define IFMyDistanceToChrGreaterThanDecimeter(DISTANCE, CHR_NUM, GOTOLABEL)  \
                    AI_IFMyDistanceToChrGreaterThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    CHR_NUM , \
                    GOTOLABEL ,

#define AI_IFMyDistanceToChrGreaterThanDecimeter_LENGTH   (AICMDSIZE +2   +1   +1    )



//POLYMORPHS
/*******************************************************************************
  Is my distance to CHR_NUM Greater Than DISTANCE?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to chr
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFMyDistanceToChrGreaterThanMeters(DISTANCE, CHR_NUM, GOTOLABEL)  \
                IFMyDistanceToChrGreaterThanDecimeter((u16)(DISTANCE * 10), CHR_NUM, GOTOLABEL)



# 4138 "src/aicommands.def"
//==============================================================================
//## GUARD TRY SETTING CHR PRESET TO GUARD WITHIN DISTANCE
//==============================================================================


/*******************************************************************************
  Try setting my padpreset to the pad of the first Chr found within DISTANCE
********************************************************************************
  @return     Continue execution from LABEL if a Chr is found
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
  @exception: Does NOT pick the closest found chr, but whoever was found first
              within the DISTANCE argument.
*******************************************************************************/
#define TRYSettingMyPresetToChrWithinDistanceDecimeter(DISTANCE, GOTOLABEL)  \
                    AI_TRYSettingMyPresetToChrWithinDistanceDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    GOTOLABEL ,

#define AI_TRYSettingMyPresetToChrWithinDistanceDecimeter_LENGTH   (AICMDSIZE +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Try setting my padpreset to the pad of the first Chr found within DISTANCE
********************************************************************************
  @return     Continue execution from LABEL if a Chr is found
  @param      DISTANCE: Float, meters to test
  @exception: Does NOT pick the closest found chr, but whoever was found first
              within the DISTANCE argument.
*******************************************************************************/
#define TRYSettingMyPresetToChrWithinDistanceMeters(DISTANCE,  GOTOLABEL)  \
                TRYSettingMyPresetToChrWithinDistanceDecimeter((u16)(DISTANCE * 10), GOTOLABEL)



# 4198 "src/aicommands.def"
//==============================================================================
//## IF BOND DISTANCE TO PAD LESS THAN
//==============================================================================


/*******************************************************************************
  Is Bond within DISTANCE to PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
********************************************************************************/
#define IFBondDistanceToPadLessThanDecimeter(DISTANCE, PAD, GOTOLABEL)  \
                    AI_IFBondDistanceToPadLessThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFBondDistanceToPadLessThanDecimeter_LENGTH   (AICMDSIZE +2   +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is Bond within DISTANCE to PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
********************************************************************************/
#define IFBondDistanceToPadLessThanMeter(DISTANCE, PAD, GOTOLABEL)  \
                IFBondDistanceToPadLessThanDecimeter((u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 4255 "src/aicommands.def"
//==============================================================================
//## IF BOND DISTANCE TO PAD GREATER THAN
//==============================================================================


/*******************************************************************************
  Is Bond further than DISTANCE to PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Integer, scale is 10 units per meter (decimeter)
********************************************************************************/
#define IFBondDistanceToPadGreaterThanDecimeter(DISTANCE, PAD, GOTOLABEL)  \
                    AI_IFBondDistanceToPadGreaterThanDecimeter  ,  \
                    CharArrayFrom16(DISTANCE) , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFBondDistanceToPadGreaterThanDecimeter_LENGTH   (AICMDSIZE +2   +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Is Bond further than DISTANCE to PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      DISTANCE: Float, meters to pad
********************************************************************************/
#define IFBondDistanceToPadGreaterThanMeter(DISTANCE, PAD, GOTOLABEL)  \
                IFBondDistanceToPadGreaterThanDecimeter((u16)(DISTANCE * 10), PAD, GOTOLABEL)



# 4312 "src/aicommands.def"
//==============================================================================
//## IF CHR IN ROOM WITH PAD
//==============================================================================


/*******************************************************************************
  Is CHR_NUM in room with PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param      CHR_NUM: ID of Chr (0-255)
*******************************************************************************/
#define IFChrInRoomWithPad(CHR_NUM, PAD, GOTOLABEL)  \
                    AI_IFChrInRoomWithPad  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFChrInRoomWithPad_LENGTH   (AICMDSIZE +1   +2   +1    )



//POLYMORPHS
/*******************************************************************************
  Am I in room with PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
********************************************************************************/
#define IFImInRoomWithPad(PAD, GOTOLABEL)  \
                IFChrInRoomWithPad(CHR_SELF, PAD, GOTOLABEL)



# 4367 "src/aicommands.def"
//==============================================================================
//## IF BOND IN ROOM WITH PAD
//==============================================================================


/*******************************************************************************
  Is Bond in room with PAD?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFBondInRoomWithPad(PAD, GOTOLABEL)  \
                    AI_IFBondInRoomWithPad  ,  \
                    CharArrayFrom16(PAD) , \
                    GOTOLABEL ,

#define AI_IFBondInRoomWithPad_LENGTH   (AICMDSIZE +2   +1    )



//==============================================================================
//## IF BOND COLLECTED OBJECT
//==============================================================================


/*******************************************************************************
  Did Bond collect Tagged Object OBJECT_TAG?
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFBondCollectedObject(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFBondCollectedObject  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFBondCollectedObject_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF ITEM IS STATIONARY WITHIN LEVEL
//==============================================================================


/*******************************************************************************
  Is item, if it exists, stationary? (not moving/in mid-air)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Used to check if Bond threw an item in level. Also checks if item
              was attached to an object (item is stationary within level).
              Make sure IF_ITEM_IS_ATTACHED_TO_OBJECT takes priority over
              IF_ITEM_IS_STATIONARY_WITHIN_LEVEL when using both commands
*******************************************************************************/
#define IFKeyDropped(ITEM_NUM, GOTOLABEL)  \
                    AI_IFKeyDropped  ,  \
                    ITEM_NUM , \
                    GOTOLABEL ,

#define AI_IFKeyDropped_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF ITEM IS ATTACHED TO OBJECT
//==============================================================================


/*******************************************************************************
  Was ITEM_NUM thrown onto Tagged Object
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Used to check if Bond threw an item onto a tagged object.
              If used with IFItemIsStationaryWithinLevel, make sure
              IFItemIsAttachedToObject take priority over
              IFItemIsStationaryWithinLevel
*******************************************************************************/
#define IFItemIsAttachedToObject(ITEM_NUM, OBJECT_TAG, GOTOLABEL)  \
                    AI_IFItemIsAttachedToObject  ,  \
                    ITEM_NUM , \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFItemIsAttachedToObject_LENGTH   (AICMDSIZE +1   +1   +1    )



//==============================================================================
//## IF BOND HAS ITEM EQUIPPED
//==============================================================================


/*******************************************************************************
  If Bond has an item equipped (currently held)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFBondHasItemEquipped(ITEM_NUM, GOTOLABEL)  \
                    AI_IFBondHasItemEquipped  ,  \
                    ITEM_NUM , \
                    GOTOLABEL ,

#define AI_IFBondHasItemEquipped_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF OBJECT EXISTS
//==============================================================================


/*******************************************************************************
  If tagged object exists in level
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectExists(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFObjectExists  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFObjectExists_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF OBJECT NOT DESTROYED
//==============================================================================


/*******************************************************************************
  If tagged object is not destroyed
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectNotDestroyed(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFObjectNotDestroyed  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFObjectNotDestroyed_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF OBJECT WAS ACTIVATED
//==============================================================================


/*******************************************************************************
  If tagged object was activated since last check
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: When executed, it will clear tagged objects activated flag.
              Only Bond and OBJECT_ACTIVATE can activate tagged objects.
              Bond can NOT activate destroyed objects
*******************************************************************************/
#define IFObjectWasActivated(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFObjectWasActivated  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFObjectWasActivated_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF BOND USED GADGET ON OBJECT
//==============================================================================


/*******************************************************************************
  If Bond used a gadget item on a tagged object since last check
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @exception: Gadgets are a pre-defined list of items set to gadget flag:
                ITEM_BOMBDEFUSER
                ITEM_DATATHIEF
                ITEM_DOORDECODER
                ITEM_EXPLOSIVEFLOPPY
                ITEM_DATTAPE
*******************************************************************************/
#define IFBondUsedGadgetOnObject(OBJECT_TAG, GOTOLABEL)  \
                    AI_IFBondUsedGadgetOnObject  ,  \
                    OBJECT_TAG , \
                    GOTOLABEL ,

#define AI_IFBondUsedGadgetOnObject_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## OBJECT ACTIVATE
//==============================================================================


/*******************************************************************************
  Activate a tagged object
********************************************************************************
  @exception: Does NOT check if object has been destroyed
*******************************************************************************/
#define ActivateObject(OBJECT_TAG)  \
                    AI_ActivateObject  ,  \
                    OBJECT_TAG ,

#define AI_ActivateObject_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//##  DESTROY OBJECT
//==============================================================================
// Canonical Name : destroyobj


/*******************************************************************************
  Destroy/explode a tagged object
********************************************************************************
  @exception: Only works if object is not destroyed.
              Can NOT destroy invincible objects
*******************************************************************************/
#define DestroyObject(OBJECT_TAG)  \
                    AI_DestroyObject  ,  \
                    OBJECT_TAG ,

#define AI_DestroyObject_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## OBJECT DROP FROM CHR
//==============================================================================


/*******************************************************************************
  Drop tagged object held by/attached to chr
********************************************************************************
  @exception: Item must be held by or attached to a chr.
              Embedded objects will not drop, only works with attached objects.
              Props can be damaged on drop
*******************************************************************************/
#define DropObject(OBJECT_TAG)  \
                    AI_DropObject  ,  \
                    OBJECT_TAG ,

#define AI_DropObject_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## CHR DROP ALL CONCEALED ITEMS
//==============================================================================


/*******************************************************************************
  Make chr drop all concealed attachments
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Item must be attached to chr, to drop held items use
              ChrDropAllHeldItems.
              Embedded objects will not drop, only works with attached objects.
              Props can be damaged on drop
*******************************************************************************/
#define ChrDropAllConcealedItems(CHR_NUM)  \
                    AI_ChrDropAllConcealedItems  ,  \
                    CHR_NUM ,

#define AI_ChrDropAllConcealedItems_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## CHR DROP ALL HELD ITEMS
//==============================================================================


/*******************************************************************************
  Make chr drop all held items
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: Items must be held by chr, to drop concealed attachments use
              ChrDropAllConcealedItems.
              Embedded objects will not drop, only works with attached objects
*******************************************************************************/
#define ChrDropAllHeldItems(CHR_NUM)  \
                    AI_ChrDropAllHeldItems  ,  \
                    CHR_NUM ,

#define AI_ChrDropAllHeldItems_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## BOND COLLECT OBJECT
//==============================================================================


/*******************************************************************************
  Force Bond to instantly collect a tagged object
********************************************************************************
  @exception: Does not trigger bottom text telling player they collected an item
*******************************************************************************/
#define BondCollectObject(OBJECT_TAG)  \
                    AI_BondCollectObject  ,  \
                    OBJECT_TAG ,

#define AI_BondCollectObject_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## CHR EQUIP OBJECT
//==============================================================================


/*******************************************************************************
  Makes chr hold tagged object
********************************************************************************
  @param      CHR_NUM: ID of Chr (0-255)
  @exception: If chrs hands are occupied, object will be equipped as a concealed
              attachment, but if tagged object's GUNHAND flag is free on guard
              then guard will equip weapon.
              Tagged objects Prop MUST have a holding position command within
              the model file
*******************************************************************************/
#define ChrEquipObject(OBJECT_TAG, CHR_NUM)  \
                    AI_ChrEquipObject  ,  \
                    OBJECT_TAG , \
                    CHR_NUM ,

#define AI_ChrEquipObject_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## Move Object (Canonical Name)
//==============================================================================
//Canonical Name: MoveObj

