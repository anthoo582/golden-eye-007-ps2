
/*******************************************************************************
  Subtract from My Morale - Make me Blind
********************************************************************************
  @param      CHRBYTE is a value 0 - 255
  @exception Anything below 0 is clamped to 0
*******************************************************************************/
#define SubtractFromMyAlertness(CHRBYTE)  \
                    AI_SubtractFromMyAlertness  ,  \
                    CHRBYTE ,

#define AI_SubtractFromMyAlertness_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## IF LOCAL BYTE 2 LESS THAN
//==============================================================================


/*******************************************************************************
  If My Alertness is Less Than
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFMyAlertnessLessThan(CHRBYTE, GOTOLABEL)  \
                    AI_IFMyAlertnessLessThan  ,  \
                    CHRBYTE , \
                    GOTOLABEL ,

#define AI_IFMyAlertnessLessThan_LENGTH   (AICMDSIZE +1   +1    )



//==============================================================================
//## IF LOCAL BYTE 2 LESS THAN RANDOM SEED
//==============================================================================


/*******************************************************************************
  If My Morale is Less Than My Random (Use SetRandom)
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFMyAlertnessLessThanRandom(GOTOLABEL)  \
                    AI_IFMyAlertnessLessThanRandom  ,  \
                    GOTOLABEL ,

#define AI_IFMyAlertnessLessThanRandom_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD SET HEARING SCALE
//==============================================================================


/*******************************************************************************
  Set My hearing scale - the higher the value, the further away I
  can hear Bond's gunfire
********************************************************************************
  @param      HEARING_SCALE 0.0 - 32.0 (Default = 1.0f)
  @exception: HEARING_SCALE is converted to float and divided by 1000 before setting
              to hearingscale
*******************************************************************************/
#define SetMyHearingScale(HEARING_SCALE)  \
                    AI_SetMyHearingScale  ,  \
                    CharArrayFrom16(HEARING_SCALE) ,

#define AI_SetMyHearingScale_LENGTH   (AICMDSIZE +2    )



//POLYMORPHS
/*******************************************************************************
  Set My hearing scale - the higher the value, the further away I
  can hear Bond's gunfire
********************************************************************************
  @param      HEARING_SCALE 0.0 - 32.0 (Default = 1.0f)
  @exception: HEARING_SCALE is converted to float and divided by 1000 before setting
              to hearingscale
*******************************************************************************/
#define SetMyHearingScaleF(HEARING_SCALE)  \
                SetMyHearingScale((u16)(HEARING_SCALE * 1000))



# 6851 "src/aicommands.def"
//==============================================================================
//## GUARD SET VISION RANGE
//==============================================================================


/*******************************************************************************
  Set My vision range - the smaller the value, the longer I
  take to detect Bond with IFISeeBond.
********************************************************************************
  @param      VISION_RANGE 0-255 (Default = 100)
  @exception: Sets to chr->visionrange.
              Does NOT affect firing distance
*******************************************************************************/
#define SetMyVisionRange(VISION_RANGE)  \
                    AI_SetMyVisionRange  ,  \
                    VISION_RANGE ,

#define AI_SetMyVisionRange_LENGTH   (AICMDSIZE +1    )



# 6887 "src/aicommands.def"
//==============================================================================
//## GUARD SET GRENADE PROBABILITY
//==============================================================================


/*******************************************************************************
  Set My probability of lobbing a grenade  -  the higher the value, the
  more likely I will throw one when asked (TRYThrowingGrenade).
********************************************************************************
  @exception: Sets to chr->grenadeprob - (Default = 0)
              The only way to make guards throw grenades is by using this
              command or assigning setup object 0x12 to chr
*******************************************************************************/
#define SetMyGrenadeProbability(GRENADE_PROB)  \
                    AI_SetMyGrenadeProbability  ,  \
                    GRENADE_PROB ,

#define AI_SetMyGrenadeProbability_LENGTH   (AICMDSIZE +1    )



# 6923 "src/aicommands.def"
//==============================================================================
//## GUARD SET CHR NUM
//==============================================================================


/*******************************************************************************
  Set My Chr Number, or ID, for calling me later. eg respawn or clone.
********************************************************************************
  @param CHR_NUM: Should be a unique Integer 0-240
*******************************************************************************/
#define SetMyChrNum(CHR_NUM)  \
                    AI_SetMyChrNum  ,  \
                    CHR_NUM ,

#define AI_SetMyChrNum_LENGTH   (AICMDSIZE +1    )



# 6956 "src/aicommands.def"
//==============================================================================
//## GUARD SET HEALTH TOTAL
//==============================================================================


/*******************************************************************************
  Set My total HEALTH - the higher the value, the more shots needed
  to kill Me.
********************************************************************************
  @param      HEALTH: unsigned float (Default = 4.0) -1 will be set to 6553.5f
  @exception: Sets to chr->maxdamage.
              HEALTH is converted to float and divided by 10 before setting to
              maxdamage.
              Will use 007 health modifier If difficulty mode 007 is active
*******************************************************************************/
#define SetMyHealthTotal(HEALTH)  \
                    AI_SetMyHealthTotal  ,  \
                    CharArrayFrom16(HEALTH) ,

#define AI_SetMyHealthTotal_LENGTH   (AICMDSIZE +2    )



//POLYMORPHS
/*******************************************************************************
  Set My total HEALTH - the higher the value, the more shots needed
  to kill Me.
********************************************************************************
  @param      HEALTH: unsigned float (Default = 4.0) -1 will be set to 6553.5f
  @exception: Sets to chr->maxdamage.
              HEALTH is converted to float and divided by 10 before setting to
              maxdamage.
              Will use 007 health modifier If difficulty mode 007 is active
*******************************************************************************/
#define SetMyHealthTotalF(HEALTH)  \
                SetMyHealthTotal((u16)(HEALTH*10))



# 7002 "src/aicommands.def"
//==============================================================================
//## GUARD SET ARMOUR
//==============================================================================


/*******************************************************************************
  Set My armour value - the higher the value, the higher the armour.
  Armoured guards will not show hit reactions. They also do NOT instantly die
  from explosions, instead taking damaged based on how close they are to
  explosions like Bond. To any setup designers reading this, please use armour
  sparingly!
********************************************************************************
  @param      ARMOUR: Unsigned (Default = 0)
  @exception: Subtracts from chr->damage - negative damage means guard has armour.
              Instead of storing armour as a separate chr variable, we reuse the
              current damage and read negative damage as armour.
              Will use 007 health modifier if difficulty mode 007 is active.
              -1 will be set to 6553.5f armour, or -6553.5f damage (Invincible)
*******************************************************************************/
#define SetMyArmour(AMOUNT)  \
                    AI_SetMyArmour  ,  \
                    CharArrayFrom16(AMOUNT) ,

#define AI_SetMyArmour_LENGTH   (AICMDSIZE +2    )



//POLYMORPHS
/*******************************************************************************
  Set My armour value - the higher the value, the higher the armour.
  Armoured guards will not show hit reactions. They also do NOT instantly die
  from explosions, instead taking damaged based on how close they are to
  explosions like Bond. To any setup designers reading this, please use armour
  sparingly!
********************************************************************************
  @param      ARMOUR: Unsigned (Default = 0)
  @exception: Subtracts from chr->damage - negative damage means guard has armour.
              Instead of storing armour as a separate chr variable, we reuse the
              current damage and read negative damage as armour.
              Will use 007 health modifier if difficulty mode 007 is active.
              -1 will be set to 6553.5f armour, or -6553.5f damage (Invincible)
*******************************************************************************/
#define SetMyArmourF(AMOUNT)  \
                SetMyArmour((u16)(AMOUNT*10))



# 7051 "src/aicommands.def"
/*******************************************************************************
  Remove All damage from me
********************************************************************************
  @return     Continue execution from DONELABEL
  @param      LOOPLABEL: Private ID for internal loop
*******************************************************************************/
#define RemoveMyDamage(LOOPLABEL, DONELABEL)                    \
                     DO(LOOPLABEL)         IFMyHealthGreaterThanF(3.5,DONELABEL)SetMyArmour(5)     LOOP(LOOPLABEL)



# 7067 "src/aicommands.def"
//==============================================================================
//## GUARD SET SPEED RATING
//==============================================================================


/*******************************************************************************
  Set My speed rating - controls how quickly I animate.
********************************************************************************
  @param      SPEED_RATING: Signed* 0 - 100 (Default = 0)
  @exception: Sets to chr->speedrating.
              Negative values will make guard animate slower - this affects
              firing animations.
              Does NOT use 007 reaction speed modifier.
              Do NOT use values above 100 or below 0 or it may crash
*******************************************************************************/
#define SetMySpeedRating(SPEED_RATING)  \
                    AI_SetMySpeedRating  ,  \
                    SPEED_RATING ,

#define AI_SetMySpeedRating_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD SET ARGH RATING
//==============================================================================


/*******************************************************************************
  Set My argh rating - controls how quickly I recover from being shot.
********************************************************************************
  @param      ARGH_RATING Signed* 0-100 (Default = 0) (100 is almost no hit
              reaction)
  @exception: Sets to chr->arghrating.
              Negative values will make guard animate slower - this affects
              firing animations.
              Does NOT use 007 reaction speed modifier
              Do NOT use values above 100 or below 0 or it may crash
*******************************************************************************/
#define SetMyArghRating(ARGH_RATING)  \
                    AI_SetMyArghRating  ,  \
                    ARGH_RATING ,

#define AI_SetMyArghRating_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD SET ACCURACY RATING
//==============================================================================


/*******************************************************************************
  Set My Accuracy Rating - controls how accurately I fire my weapon
********************************************************************************
  @param      ACCURACY_RATING: Signed* 0 - 100 (Default = 0)
  @exception: Sets to chr->accuracyrating.
              Does NOT use 007 accuracy modifier
*******************************************************************************/
#define SetMyAccuracyRating(ACCURACY_RATING)  \
                    AI_SetMyAccuracyRating  ,  \
                    ACCURACY_RATING ,

#define AI_SetMyAccuracyRating_LENGTH   (AICMDSIZE +1    )



//==============================================================================
//## GUARD FLAGS2 SET ON
//==============================================================================


/*******************************************************************************
  Set My/BG flags2
********************************************************************************
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define SetMyFlags2(BITS)  \
                    AI_SetMyFlags2  ,  \
                    BITS ,

#define AI_SetMyFlags2_LENGTH   (AICMDSIZE +1    )



# 7227 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Set My/BG flags2
********************************************************************************
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define SetBGFlags2(BITS)  \
                SetMyFlags2(BITS)



# 7234 "src/aicommands.def"
//==============================================================================
//## GUARD FLAGS2 SET OFF
//==============================================================================


/*******************************************************************************
  Unset flags2
********************************************************************************
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define UnsetMyFlags2(BITS)  \
                    AI_UnsetMyFlags2  ,  \
                    BITS ,

#define AI_UnsetMyFlags2_LENGTH   (AICMDSIZE +1    )



# 7272 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Unset flags2
********************************************************************************
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define UnsetBGFlags2(BITS)  \
                UnsetMyFlags2(BITS)



# 7279 "src/aicommands.def"
//==============================================================================
//## IF GUARD FLAGS2 IS SET ON
//==============================================================================


/*******************************************************************************
  If flags2 has BITS enabled
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define IFMyFlags2Has(BITS, GOTOLABEL)  \
                    AI_IFMyFlags2Has  ,  \
                    BITS , \
                    GOTOLABEL ,

#define AI_IFMyFlags2Has_LENGTH   (AICMDSIZE +1   +1    )



//POLYMORPHS
/*******************************************************************************
  If flags2 has BITS enabled
********************************************************************************
  @return     Continue execution from LABEL if TRUE
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define IFBGFlags2Has(BITS)  \
                IFMyFlags2Has(BITS)



# 7330 "src/aicommands.def"
//==============================================================================
//## CHR FLAGS2 SET ON
//==============================================================================


/*******************************************************************************
  Set flags2 for CHR_NUM
********************************************************************************
  @param CHR_NUM: ID of Chr (0-240)
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define SetChrBitfield(CHR_NUM, BITS)  \
                    AI_SetChrBitfield  ,  \
                    CHR_NUM , \
                    BITS ,

#define AI_SetChrBitfield_LENGTH   (AICMDSIZE +1   +1    )



# 7368 "src/aicommands.def"
//==============================================================================
//## CHR FLAGS2 SET OFF
//==============================================================================


/*******************************************************************************
  Unet flags2 for CHR_NUM
********************************************************************************
  @param CHR_NUM: ID of Chr (0-240)
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define UnsetChrBitfield(CHR_NUM, BITS)  \
                    AI_UnsetChrBitfield  ,  \
                    CHR_NUM , \
                    BITS ,

#define AI_UnsetChrBitfield_LENGTH   (AICMDSIZE +1   +1    )



# 7406 "src/aicommands.def"
//==============================================================================
//## IF CHR FLAGS2 IS SET ON
//==============================================================================


/*******************************************************************************
  If flags2 has BITS enabled
********************************************************************************
  @return         Continue execution from LABEL if TRUE
  @param CHR_NUM: ID of Chr (0-240)
  @param BITS: Can be used to store a custom flag per chr, useful for missions.
               Global Lists use flag 01, which is defined as
               FLAGS2_DONT_POINT_AT_BOND.
               Other bits are free to use for setups AI Lists.
               BG Lists are free to utilize the entire spectrum of flags
*******************************************************************************/
#define IFChrBitfieldHas(CHR_NUM, BITS, GOTOLABEL)  \
                    AI_IFChrBitfieldHas  ,  \
                    CHR_NUM , \
                    BITS , \
                    GOTOLABEL ,

#define AI_IFChrBitfieldHas_LENGTH   (AICMDSIZE +1   +1   +1    )



//==============================================================================
//## OBJECTIVE BITFIELD SET ON
//==============================================================================


/*******************************************************************************
  Set bits in objective bitfield
********************************************************************************
  @param      BITFIELD: 32 bits
  @exception: Can be used to store a mission unique objective flag, which can be
              linked to mission objectives.
              It can also be used to store miscellaneous flags used by other
              AI Lists
              If a mission objective is changed while in third person, it will
              not be updated on the briefing page - all mission objectives
              status are locked while in third person
*******************************************************************************/
#define SetObjectiveBitfield(BITFIELD)  \
                    AI_SetObjectiveBitfield  ,  \
                    CharArrayFrom32(BITFIELD) ,

#define AI_SetObjectiveBitfield_LENGTH   (AICMDSIZE +4    )



//==============================================================================
//## OBJECTIVE BITFIELD SET OFF
//==============================================================================


/*******************************************************************************
  Unset bits in objective bitfield
********************************************************************************
  @param      BITFIELD: 32 bits
  @exception: Can be used to store a mission unique objective flag, which can be
              linked to mission objectives.
              It can also be used to store miscellaneous flags used by other
              AI Lists
              If a mission objective is changed while in third person, it will
              not be updated on the briefing page - all mission objectives
              status are locked while in third person
*******************************************************************************/
#define UnsetObjectiveBitfield(BITFIELD)  \
                    AI_UnsetObjectiveBitfield  ,  \
                    CharArrayFrom32(BITFIELD) ,

#define AI_UnsetObjectiveBitfield_LENGTH   (AICMDSIZE +4    )



//==============================================================================
//## IF OBJECTIVE BITFIELD IS SET ON
//==============================================================================


/*******************************************************************************
  If ObjectiveBitfield has BITS enabled
********************************************************************************
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectiveBitfieldHas(BITS, GOTOLABEL)  \
                    AI_IFObjectiveBitfieldHas  ,  \
                    CharArrayFrom32(BITS) , \
                    GOTOLABEL ,

#define AI_IFObjectiveBitfieldHas_LENGTH   (AICMDSIZE +4   +1    )



//==============================================================================
//## GUARD FLAGS SET ON
//==============================================================================


/*******************************************************************************
  Set My/BG chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define SetMychrflags(CHRFLAGS)  \
                    AI_SetMychrflags  ,  \
                    CharArrayFrom32(CHRFLAGS) ,

#define AI_SetMychrflags_LENGTH   (AICMDSIZE +4    )



//POLYMORPHS
/*******************************************************************************
  Set My/BG chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define SetBGchrflags(CHRFLAGS)  \
                SetMychrflags(CHRFLAGS)



# 7618 "src/aicommands.def"
//==============================================================================
//## GUARD FLAGS SET OFF
//==============================================================================


/*******************************************************************************
  Set My/BG chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define UnsetMychrflags(CHRFLAGS)  \
                    AI_UnsetMychrflags  ,  \
                    CharArrayFrom32(CHRFLAGS) ,

#define AI_UnsetMychrflags_LENGTH   (AICMDSIZE +4    )



//POLYMORPHS
/*******************************************************************************
  Set My/BG chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define UnsetBGchrflags(CHRFLAGS)  \
                UnsetMychrflags(CHRFLAGS)



# 7662 "src/aicommands.def"
//==============================================================================
//## IF GUARD FLAGS IS SET ON
//==============================================================================


/*******************************************************************************
  If My/BG chrflags has CHRFLAGS set
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @return     Continue execution from LABEL if TRUE
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define IFMychrflagsHas(CHRFLAGS, GOTOLABEL)  \
                    AI_IFMychrflagsHas  ,  \
                    CharArrayFrom32(CHRFLAGS) , \
                    GOTOLABEL ,

#define AI_IFMychrflagsHas_LENGTH   (AICMDSIZE +4   +1    )



//POLYMORPHS
/*******************************************************************************
  If My/BG chrflags has CHRFLAGS set
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @return     Continue execution from LABEL if TRUE
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
              Can be used by BG AI Lists, BG AI Lists are free to utilize the
              entire spectrum of flags
*******************************************************************************/
#define IFBGchrflagsHas(CHRFLAGS)  \
                IFMychrflagsHas(CHRFLAGS)



# 7714 "src/aicommands.def"
//==============================================================================
//## CHR FLAGS SET ON
//==============================================================================


/*******************************************************************************
  Set chr chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
*******************************************************************************/
#define SetChrchrflags(CHR_NUM, CHRFLAGS)  \
                    AI_SetChrchrflags  ,  \
                    CHR_NUM , \
                    CharArrayFrom32(CHRFLAGS) ,

#define AI_SetChrchrflags_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## CHR FLAGS SET OFF
//==============================================================================


/*******************************************************************************
  Unset chr chrflags
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
*******************************************************************************/
#define UnsetChrchrflags(CHR_NUM, CHRFLAGS)  \
                    AI_UnsetChrchrflags  ,  \
                    CHR_NUM , \
                    CharArrayFrom32(CHRFLAGS) ,

#define AI_UnsetChrchrflags_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## IF CHR FLAGS IS SET ON
//==============================================================================


/*******************************************************************************
  If Chr chrflags has CHRFLAGS set
********************************************************************************
  @param CHRFLAGS: uses CHRFLAG_# defines.
  @return     Continue execution from LABEL if TRUE
  @exception: Chr->chrflags are not AI List or setup exclusive, they are
              controlled by many parts of the engine.
*******************************************************************************/
#define IFChrchrflagsHas(CHR_NUM, CHRFLAGS, GOTOLABEL)  \
                    AI_IFChrchrflagsHas  ,  \
                    CHR_NUM , \
                    CharArrayFrom32(CHRFLAGS) , \
                    GOTOLABEL ,

#define AI_IFChrchrflagsHas_LENGTH   (AICMDSIZE +1   +4   +1    )



//==============================================================================
//## OBJECT FLAGS 1 SET ON
//==============================================================================


/*******************************************************************************
  Set object flags
********************************************************************************
  @param BITFIELD uses PROPFLAG_# defines
*******************************************************************************/
#define SetObjectFlags(OBJECT_TAG, BITFIELD)  \
                    AI_SetObjectFlags  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITFIELD) ,

#define AI_SetObjectFlags_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## OBJECT FLAGS 1 SET OFF
//==============================================================================


/*******************************************************************************
  Unset object flags
********************************************************************************
  @param BITFIELD uses PROPFLAG_# defines
*******************************************************************************/
#define UnsetObjectFlags(OBJECT_TAG, BITFIELD)  \
                    AI_UnsetObjectFlags  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITFIELD) ,

#define AI_UnsetObjectFlags_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## IF OBJECT FLAGS 1 IS SET ON
//==============================================================================


/*******************************************************************************
  If object flags has BITS
********************************************************************************
  @param BITS: uses PROPFLAG_# defines
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectFlagsHas(OBJECT_TAG, BITS, GOTOLABEL)  \
                    AI_IFObjectFlagsHas  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITS) , \
                    GOTOLABEL ,

#define AI_IFObjectFlagsHas_LENGTH   (AICMDSIZE +1   +4   +1    )



//==============================================================================
//## OBJECT FLAGS 2 SET ON
//==============================================================================


/*******************************************************************************
  Set object flags2
********************************************************************************
  @param BITS: uses PROPFLAG2_# defines
*******************************************************************************/
#define SetObjectFlags2(OBJECT_TAG, BITS)  \
                    AI_SetObjectFlags2  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITS) ,

#define AI_SetObjectFlags2_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## OBJECT FLAGS 2 SET OFF
//==============================================================================


/*******************************************************************************
  Unset object flags2
********************************************************************************
  @param BITS: uses PROPFLAG2_# defines
*******************************************************************************/
#define UnsetObjectFlags2(OBJECT_TAG, BITS)  \
                    AI_UnsetObjectFlags2  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITS) ,

#define AI_UnsetObjectFlags2_LENGTH   (AICMDSIZE +1   +4    )



//==============================================================================
//## IF OBJECT FLAGS 2 IS SET ON
//==============================================================================


/*******************************************************************************
  If object flags2 has BITS
********************************************************************************
  @param BITS: uses PROPFLAG2_# defines
  @return     Continue execution from LABEL if TRUE
*******************************************************************************/
#define IFObjectFlags2Has(OBJECT_TAG, BITFIELD, GOTOLABEL)  \
                    AI_IFObjectFlags2Has  ,  \
                    OBJECT_TAG , \
                    CharArrayFrom32(BITFIELD) , \
                    GOTOLABEL ,

#define AI_IFObjectFlags2Has_LENGTH   (AICMDSIZE +1   +4   +1    )



//==============================================================================
//## GUARD SET CHR PRESET
//==============================================================================


/*******************************************************************************
  Set My/BG Preset Chr to CHR_PRESET
*******************************************************************************/
#define SetMyChrPreset(CHR_PRESET)  \
                    AI_SetMyChrPreset  ,  \
                    CHR_PRESET ,

#define AI_SetMyChrPreset_LENGTH   (AICMDSIZE +1    )



# 8105 "src/aicommands.def"
//POLYMORPHS
/*******************************************************************************
  Set My/BG Preset Chr to CHR_PRESET
*******************************************************************************/
#define SetBGChrPreset(CHRFLAGS)  \
                SetMyChrPreset(CHRFLAGS)



# 8112 "src/aicommands.def"
//==============================================================================
//## CHR SET CHR PRESET
//==============================================================================


/*******************************************************************************
  Set Chr Preset Chr to CHR_PRESET
*******************************************************************************/
#define SetChrChrPreset(CHR_NUM, CHR_PRESET)  \
                    AI_SetChrChrPreset  ,  \
                    CHR_NUM , \
                    CHR_PRESET ,

#define AI_SetChrChrPreset_LENGTH   (AICMDSIZE +1   +1    )



# 8143 "src/aicommands.def"
//==============================================================================
//## GUARD SET PAD PRESET
//==============================================================================


/*******************************************************************************
  Set My/BG Preset Pad to PAD_PRESET
*******************************************************************************/
#define SetMyPadPreset(PAD_PRESET)  \
                    AI_SetMyPadPreset  ,  \
                    CharArrayFrom16(PAD_PRESET) ,

#define AI_SetMyPadPreset_LENGTH   (AICMDSIZE +2    )



//POLYMORPHS
/*******************************************************************************
  Set My/BG Preset Pad to PAD_PRESET
*******************************************************************************/
#define SetBGPadPreset(CHRFLAGS)  \
                SetMyPadPreset(CHRFLAGS)



# 8189 "src/aicommands.def"
//==============================================================================
//## CHR SET PAD PRESET
//==============================================================================


/*******************************************************************************
  Set Chr Preset Pad to PAD_PRESET
*******************************************************************************/
#define SetChrPadPreset(CHR_NUM, PAD_PRESET)  \
                    AI_SetChrPadPreset  ,  \
                    CHR_NUM , \
                    CharArrayFrom16(PAD_PRESET) ,

#define AI_SetChrPadPreset_LENGTH   (AICMDSIZE +1   +2    )



# 8221 "src/aicommands.def"
//==============================================================================
//## Print (Canonical name)
//==============================================================================


/*******************************************************************************
  Debug Comment
********************************************************************************
  @return: May have originally printed to stderr on host 1  devkit.
*******************************************************************************/
#define PRINT(STRING)  \
            AI_PRINT  ,



//==============================================================================
//## LOCAL TIMER RESET START
//==============================================================================

