#if !defined(USECMDBUILDER) /* continuacion */
                {
                    AiSubtractFromMyMoraleRecord *ai = AiListp + Offset;
                    if (ai->val > ChrEntityp->morale) // clamp to 0
                    {
                        ChrEntityp->morale = 0;
                    }
                    else
                    {
                        ChrEntityp->morale -= ai->val;
                    }
    #ifdef ENABLE_LOG
                    osSyncPrintf("MORALE IS NOW %d \n", ChrEntityp->morale);
    #endif
                    Offset += sizeof(AiSubtractFromMyMoraleRecord);
                    break;
                }
                case AI_IFMyMoraleLessThan:
                {
                    AiIFMyMoraleLessThanRecord *ai = AiListp + Offset;
                    if (ai->val > ChrEntityp->morale)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyMoraleLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyMoraleLessThanRandom:
                {
                    AiIFMyMoraleLessThanRandomRecord *ai = AiListp + Offset;
                    if (ChrEntityp->morale < ChrEntityp->random)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyMoraleLessThanRandomRecord);
                    }
                    break;
                }
                case AI_SetMyAlertness:
                {
                    AiSetMyAlertnessRecord *ai = AiListp + Offset;
                    ChrEntityp->alertness      = ai->val;
    #ifdef ENABLE_LOG
                    osSyncPrintf("AI_PRINT(void) Alertness =  %d!\n", ChrEntityp->alertness);
    #endif
                    Offset += sizeof(AiSetMyAlertnessRecord);
                    break;
                }
                case AI_AddToMyAlertness:
                {
                    AiAddToMyAlertnessRecord *ai = AiListp + Offset;
                    if (255 - ai->val < ChrEntityp->alertness) // clamp to 255
                    {
                        ChrEntityp->alertness = 255; // max
                    }
                    else
                    {
                        ChrEntityp->alertness += ai->val;
                    }
                    Offset += sizeof(AiAddToMyAlertnessRecord);
                    break;
                }
                case AI_SubtractFromMyAlertness:
                {
                    AiSubtractFromMyAlertnessRecord *ai = AiListp + Offset;
                    if (ai->val > ChrEntityp->alertness) // clamp to 0
                    {
                        ChrEntityp->alertness = 0;
                    }
                    else
                    {
                        ChrEntityp->alertness -= ai->val;
                    }
                    Offset += sizeof(AiSubtractFromMyAlertnessRecord);
                    break;
                }
                case AI_IFMyAlertnessLessThan:
                {
                    AiIFMyAlertnessLessThanRecord *ai = AiListp + Offset;
                    if (ai->CHRBYTE > ChrEntityp->alertness)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAlertnessLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyAlertnessLessThanRandom:
                {
                    AiIFMyAlertnessLessThanRandomRecord *ai = AiListp + Offset;
                    if (ChrEntityp->alertness < ChrEntityp->random)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAlertnessLessThanRandomRecord);
                    }
                    break;
                }
                case AI_SetMyHearingScale:
                {
                    AiSetMyHearingScaleRecord *ai       = AiListp + Offset;
                    f32                        distance = ntohs(ai->HEARING_SCALE) / 1000.0f;
                    ChrEntityp->hearingscale            = distance;
                    Offset += sizeof(AiSetMyHearingScaleRecord);
                    break;
                }
                case AI_SetMyVisionRange:
                {
                    AiSetMyVisionRangeRecord *ai = AiListp + Offset;
                    ChrEntityp->visionrange      = (ai->VISION_RANGE);
                    Offset += sizeof(AiSetMyVisionRangeRecord);
                    break;
                }
                case AI_SetMyGrenadeProbability:
                {
                    AiSetMyGrenadeProbabilityRecord *ai = AiListp + Offset;
                    ChrEntityp->grenadeprob             = ai->GRENADE_PROB;
                    Offset += sizeof(AiSetMyGrenadeProbabilityRecord);
                    break;
                }
                case AI_SetMyChrNum:
                {
                    AiSetMyChrNumRecord *ai = AiListp + Offset;
                    ChrEntityp->chrnum      = ai->CHR_NUM;
                    Offset += sizeof(AiSetMyChrNumRecord);
                    break;
                }
                case AI_SetMyHealthTotal:
                {
                    AiSetMyHealthTotalRecord *ai     = AiListp + Offset;
                    f32                       amount = ntohs(ai->HEALTH) * 0.1f;
                    chrSetMaxDamage(ChrEntityp, amount);
                    Offset += sizeof(AiSetMyHealthTotalRecord);
                    break;
                }
                case AI_SetMyArmour:
                {
                    AiSetMyArmourRecord *ai     = AiListp + Offset;
                    f32                  amount = ntohs(ai->AMOUNT) * 0.1f; /*if (cheatIsActive(CHEAT_ENEMYSHIELDS)) { amount = amount < 8 ? 8 : amount; } */
                    chrAddHealth(ChrEntityp, amount);
                    Offset += sizeof(AiSetMyArmourRecord);
                    break;
                }
                case AI_SetMySpeedRating:
                {
                    AiSetMySpeedRatingRecord *ai = AiListp + Offset;
    #ifdef DEBUG
                    /*
                        ".\\ported\\chrai.c", 2258, "Assertion failed: ai->val>=0"
                        ".\\ported\\chrai.c", 2259, "Assertion failed: ai->val<=100"
                     */
                    assert(ai->val >= 0);
                    assert(ai->val <= 100);
    #endif
                    ChrEntityp->speedrating = ai->val;
                    Offset += sizeof(AiSetMySpeedRatingRecord);
                    break;
                }
                case AI_SetMyArghRating:
                {
                    AiSetMyArghRatingRecord *ai = AiListp + Offset;
    #ifdef DEBUG
                    /*
                        ".\\ported\\chrai.c", 2268, "Assertion failed: ai->val>=0"
                        ".\\ported\\chrai.c", 2269, "Assertion failed: ai->val<=100"
                    */
                    assert(ai->val >= 0);
                    assert(ai->val <= 100);
    #endif
                    ChrEntityp->arghrating = ai->val;
                    Offset += sizeof(AiSetMyArghRatingRecord);
                    break;
                }
                case AI_SetMyAccuracyRating:
                {
                    AiSetMyAccuracyRatingRecord *ai = AiListp + Offset;
                    ChrEntityp->accuracyrating      = ai->val;
                    Offset += sizeof(AiSetMyAccuracyRatingRecord);
                    break;
                }
                case AI_SetMyFlags2:
                {
                    AiSetMyFlags2Record *ai = AiListp + Offset;
                    chrSetFlags2(ChrEntityp, ai->BITS);
                    Offset += sizeof(AiSetMyFlags2Record);
                    break;
                }
                case AI_UnsetMyFlags2:
                {
                    AiUnsetMyFlags2Record *ai = AiListp + Offset;
                    chrUnsetFlags2(ChrEntityp, ai->BITS);
                    Offset += sizeof(AiUnsetMyFlags2Record);
                    break;
                }
                case AI_IFMyFlags2Has:
                {
                    AiIFMyFlags2HasRecord *ai = AiListp + Offset;
                    if (chrHasFlags2(ChrEntityp, ai->BITS))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyFlags2HasRecord);
                    }
                    break;
                }
                case AI_SetChrBitfield:
                {
                    AiSetChrBitfieldRecord *ai = AiListp + Offset;
                    chrSetFlags2ById(ChrEntityp, ai->CHR_NUM, ai->BITS);
                    Offset += sizeof(AiSetChrBitfieldRecord);
                    break;
                }
                case AI_UnsetChrBitfield:
                {
                    AiUnsetChrBitfieldRecord *ai = AiListp + Offset;
                    chrUnsetFlags2ById(ChrEntityp, ai->CHR_NUM, ai->BITS);
                    Offset += sizeof(AiUnsetChrBitfieldRecord);
                    break;
                }
                case AI_IFChrBitfieldHas:
                {
                    AiIFChrBitfieldHasRecord *ai = AiListp + Offset;
                    if (chrHasFlags2ById(ChrEntityp, ai->CHR_NUM, ai->BITS))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrBitfieldHasRecord);
                    }
                    break;
                }
                case AI_SetObjectiveBitfield:
                {
                    AiSetObjectiveBitfieldRecord *ai    = AiListp + Offset;
                    s32                           flags = ntohl(ai->BITFIELD);
                    chrSetStageFlags(ChrEntityp, flags);
                    Offset += sizeof(AiSetObjectiveBitfieldRecord);
                    break;
                }
                case AI_UnsetObjectiveBitfield:
                {
                    AiUnsetObjectiveBitfieldRecord *ai    = AiListp + Offset;
                    s32                             flags = ntohl(ai->BITFIELD);
                    chrUnsetStageFlags(ChrEntityp, flags);
                    Offset += sizeof(AiUnsetObjectiveBitfieldRecord);
                    break;
                }
                case AI_IFObjectiveBitfieldHas:
                {
                    AiIFObjectiveBitfieldHasRecord *ai    = AiListp + Offset;
                    s32                             flags = ntohl(ai->BITS);
                    if (chrHasStageFlag(ChrEntityp, flags)) /* PD && ai->val[4] == 1) || (!chrHasStageFlag(ChrEntityp, flags) && ai->val[4] == 0  * */
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectiveBitfieldHasRecord);
                    }
                    break;
                }
                case AI_SetMychrflags:
                {
                    AiSetMychrflagsRecord *ai    = AiListp + Offset;
                    CHRFLAG                flags = ntohl(ai->CHRFLAGS);
                    ChrEntityp->chrflags |= flags;
                    Offset += sizeof(AiSetMychrflagsRecord);
                    break;
                }
                case AI_UnsetMychrflags:
                {
                    AiUnsetMychrflagsRecord *ai    = AiListp + Offset;
                    CHRFLAG                  flags = ntohl(ai->CHRFLAGS);
                    ChrEntityp->chrflags &= ~flags;
                    Offset += sizeof(AiUnsetMychrflagsRecord);
                    break;
                }
                case AI_IFMychrflagsHas:
                {
                    AiIFMychrflagsHasRecord *ai    = AiListp + Offset;
                    CHRFLAG                  flags = ntohl(ai->CHRFLAGS);
                    if ((ChrEntityp->chrflags & flags) == flags)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMychrflagsHasRecord);
                    }
                    break;
                }
                case AI_SetChrchrflags:
                {
                    AiSetChrchrflagsRecord *ai    = AiListp + Offset;
                    CHRFLAG                 flags = ntohl(ai->CHRFLAGS);
                    ChrRecord              *chr   = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr)
                    {
                        chr->chrflags |= flags;
                    }
                    Offset += sizeof(AiSetChrchrflagsRecord);
                    break;
                }
                case AI_UnsetChrchrflags:
                {
                    AiUnsetChrchrflagsRecord *ai    = AiListp + Offset;
                    CHRFLAG                   flags = ntohl(ai->CHRFLAGS);
                    ChrRecord                *chr   = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr)
                    {
                        chr->chrflags &= ~flags;
                    }
                    Offset += sizeof(AiUnsetChrchrflagsRecord);
                    break;
                }
                case AI_IFChrchrflagsHas:
                {
                    AiIFChrchrflagsHasRecord *ai    = AiListp + Offset;
                    CHRFLAG                   flags = ntohl(ai->CHRFLAGS);
                    ChrRecord                *chr   = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && (chr->chrflags & flags) == flags)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrchrflagsHasRecord);
                    }
                    break;
                }
                case AI_SetObjectFlags:
                {
                    AiSetObjectFlagsRecord *ai    = AiListp + Offset;
                    s32                     flags = ntohl(ai->BITFIELD);
                    ObjectRecord           *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        obj->flags |= flags;
                    }
                    Offset += sizeof(AiSetObjectFlagsRecord);
                    break;
                }
                case AI_UnsetObjectFlags:
                {
                    AiUnsetObjectFlagsRecord *ai    = AiListp + Offset;
                    s32                       flags = ntohl(ai->BITFIELD);
                    ObjectRecord             *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        obj->flags &= ~flags;
                    }
                    Offset += sizeof(AiUnsetObjectFlagsRecord);
                    break;
                }
                case AI_IFObjectFlagsHas:
                {
                    AiIFObjectFlagsHasRecord *ai    = AiListp + Offset;
                    s32                       flags = ntohl(ai->BITS);
                    ObjectRecord             *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && (obj->flags & flags) == flags)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectFlagsHasRecord);
                    }
                    break;
                }
                case AI_SetObjectFlags2:
                {
                    AiSetObjectFlags2Record *ai    = AiListp + Offset;
                    s32                      flags = ntohl(ai->BITS);
                    ObjectRecord            *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        obj->flags2 |= flags;
                    }
                    Offset += sizeof(AiSetObjectFlags2Record);
                    break;
                }
                case AI_UnsetObjectFlags2:
                {
                    AiUnsetObjectFlags2Record *ai    = AiListp + Offset;
                    s32                        flags = ntohl(ai->BITS);
                    ObjectRecord              *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        obj->flags2 &= ~flags;
                    }
                    Offset += sizeof(AiUnsetObjectFlags2Record);
                    break;
                }
                case AI_IFObjectFlags2Has:
                {
                    AiIFObjectFlags2HasRecord *ai    = AiListp + Offset;
                    s32                        flags = ntohl(ai->BITFIELD);
                    ObjectRecord              *obj   = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && ((obj->flags2 & flags) == flags))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectFlags2HasRecord);
                    }
                    break;
                }
                case AI_SetMyChrPreset:
                {
                    AiSetMyChrPresetRecord *ai = AiListp + Offset;
                    chrSetChrPreset(ChrEntityp, ai->PRESET);
                    Offset += sizeof(AiSetMyChrPresetRecord);
                    break;
                }
                case AI_SetChrChrPreset:
                {
                    AiSetChrChrPresetRecord *ai = AiListp + Offset;
                    chrSetChrPreset2(ChrEntityp, ai->CHR_NUM, ai->PRESET);
                    Offset += sizeof(AiSetChrChrPresetRecord);
                    break;
                }
                case AI_SetMyPadPreset:
                {
                    AiSetMyPadPresetRecord *ai     = AiListp + Offset;
                    u16                     pad_id = ntohs(ai->PAD_PRESET);
                    if (ChrEntityp)
                    {
    #ifdef ENABLE_LOG
                        if (pad_id == PAD_PRESET1 && ChrEntityp->padpreset1 == PAD_PRESET1)
                        {
                            osSyncPrintf("RUSS : Pad is bollox -> Num=%d (%d) - PAD_PRESET1=%d\n", pad_id, ChrEntityp->padpreset1, PAD_PRESET1);
                        }
    #endif
                        chrSetPadPreset(ChrEntityp, pad_id);
                    }
                    else if (AircraftEntityp)
                    {
                        AircraftEntityp->pad = pad_id;
                    }
                    Offset += sizeof(AiSetMyPadPresetRecord);
                    break;
                }
                case AI_SetChrPadPreset:
                {
                    AiSetChrPadPresetRecord *ai     = AiListp + Offset;
                    u16                      pad_id = ntohs(ai->PAD_PRESET);
                    chrSetPadPresetByChrnum(ChrEntityp, ai->CHR_NUM, pad_id);
                    Offset += sizeof(AiSetChrPadPresetRecord);
                    break;
                }
                case AI_PRINT:
                {
    #ifdef ENABLE_LOG
                    AIRecord *ai = AiListp + Offset;
                    osSyncPrintf("AI_PRINT: %s\n", ai->val);
        #ifdef IS_PD
                    if (ChrEntityp)
                    {
                        osSyncPrintf("AI_PRINT(void) [%d] %s\n", ChrEntityp->chrnum, ai->val);
                    }
                    else if (VehichleEntityp)
                    {
                        osSyncPrintf("AI_PRINT(void) [hover vehicle] %s\n", ai->val);
                    }
        #endif
    #endif
                    Offset += chraiitemsize(AiListp, Offset);
                    break;
                }
                case AI_MyTimerStart:
                {
                    chrRestartTimer(ChrEntityp); // Set timer60 to 0 and set flag
                    Offset += sizeof(AiMyTimerStartRecord);
                    break;
                }
                case AI_MyTimerReset:
                {
                    ChrEntityp->timer60 = 0;
                    Offset += sizeof(AiMyTimerResetRecord);
                    break;
                }
                case AI_MyTimerPause:
                {
                    ChrEntityp->hidden &= ~CHRHIDDEN_TIMER_ACTIVE;
                    Offset += sizeof(AiMyTimerPauseRecord);
                    break;
                }
                case AI_MyTimerResume:
                {
                    ChrEntityp->hidden |= CHRHIDDEN_TIMER_ACTIVE;
                    Offset += sizeof(AiMyTimerResumeRecord);
                    break;
                }
                case AI_IFMyTimerIsNotRunning:
                {
                    AiIFMyTimerIsNotRunningRecord *ai = AiListp + Offset;
                    if (((ChrEntityp->hidden & CHRHIDDEN_TIMER_ACTIVE) == 0))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyTimerIsNotRunningRecord);
                    }
                    break;
                }
                case AI_IFMyTimerLessThanTicks:
                {
                    AiIFMyTimerLessThanTicksRecord *ai   = AiListp + Offset;
                    f32                             valf = ((unsigned)CharArrayTo24(((unsigned char *)(&(ai->TICKS))), 0)) / CHRAI_TICKRATE_F;

                    if (chrGetTimer(ChrEntityp) < valf)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyTimerLessThanTicksRecord);
                    }
                    break;
                }
                case AI_IFMyTimerGreaterThanTicks:
                {
                    AiIFMyTimerGreaterThanTicksRecord *ai   = AiListp + Offset;
                    f32                                valf = ((unsigned)CharArrayTo24(((unsigned char *)(&(ai->TICKS))), 0)) / CHRAI_TICKRATE_F;
                    if (chrGetTimer(ChrEntityp) > valf)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyTimerGreaterThanTicksRecord);
                    }
                    break;
                }
                case AI_HudCountdownShow:
                {
                    countdownTimerSetVisible(1, TRUE);
                    Offset += sizeof(AiHudCountdownShowRecord);
                    break;
                }
                case AI_HudCountdownHide:
                {
                    countdownTimerSetVisible(1, FALSE);
                    Offset += sizeof(AiHudCountdownHideRecord);
                    break;
                }
                case AI_HudCountdownSet:
                {
                    AiHudCountdownSetRecord *ai      = AiListp + Offset;
                    f32                      seconds = ntohs(ai->SECONDS);
                    countdownTimerSetValue(seconds * CHRAI_TICKRATE_F);
                    Offset += sizeof(AiHudCountdownSetRecord);
                    break;
                }
                case AI_HudCountdownStop:
                {
                    countdownTimerSetRunning(FALSE);
                    Offset += sizeof(AiHudCountdownStopRecord);
                    break;
                }
                case AI_HudCountdownStart:
                {
                    countdownTimerSetRunning(TRUE);
                    Offset += sizeof(AiHudCountdownStartRecord);
                    break;
                }
                case AI_IFHudCountdownIsNotRunning:
                {
                    AiIFHudCountdownIsNotRunningRecord *ai = AiListp + Offset;
                    if (!countdownTimerIsRunning())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFHudCountdownIsNotRunningRecord);
                    }
                    break;
                }
                case AI_IFHudCountdownLessThan:
                {
                    AiIFHudCountdownLessThanRecord *ai    = AiListp + Offset;
                    f32                             value = ntohs(ai->SECONDS);
                    if (countdownTimerGetValue() < value * CHRAI_TICKRATE_F)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFHudCountdownLessThanRecord);
                    }
                    break;
                }
                case AI_IFHudCountdownGreaterThan:
                {
                    AiIFHudCountdownGreaterThanRecord *ai    = AiListp + Offset;
                    f32                                value = ntohs(ai->SECONDS);
                    if (countdownTimerGetValue() > value * CHRAI_TICKRATE_F)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFHudCountdownGreaterThanRecord);
                    }
                    break;
                }
                case AI_TRYSpawningChrAtPad:
                {
                    AiTRYSpawningChrAtPadRecord *ai       = AiListp + Offset;
                    u16                          pad      = ntohs(ai->PAD);
                    CHRFLAG                      flags    = ntohl(ai->BITFIELD);
                    u16                          ailistid = ntohs(ai->AI_LIST_ID);
                    AIRecord                    *ailist   = ailistFindById(ailistid);
    #ifdef ENABLE_LOG
                    if (flags & 32)
                    {
                        osSyncPrintf("ai_createchrheadthenjumpf : Flag set CHRSTART_FORCENOBLOOD\n");
                    }
    #endif
                    if (chrSpawnAtPad(ChrEntityp, ai->BODY_NUM, ai->HEAD_NUM, pad, ailist, flags))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSpawningChrAtPadRecord);
                    }
                    break;
                }
                case AI_TRYSpawningChrNextToChr:
                {
                    AiTRYSpawningChrNextToChrRecord *ai       = AiListp + Offset;
                    CHRFLAG                          flags    = ntohl(ai->BITFIELD);
                    u16                              ailistid = ntohs(ai->AI_LIST_ID);
                    AIRecord                        *ailist   = ailistFindById(ailistid);
                    if (chrSpawnAtChr(ChrEntityp, ai->BODY_NUM, ai->HEAD_NUM, ai->CHR_NUM_TARGET, ailist, flags))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSpawningChrNextToChrRecord);
                    }
                    break;
                }
                case AI_TRYGiveMeItem:
                {
                    AiTRYGiveMeItemRecord *ai    = AiListp + Offset;
                    s32                    flags = ntohl(ai->PROPFLAG);
                    s32                    model = ntohs(ai->PROP_NUM);
                    PropRecord            *prop  = NULL;

                    if (ChrEntityp && ChrEntityp->prop && ChrEntityp->model)
                    {
                        /*  more nice PD code that might be usefull in future
                        if (cheatIsActive(CHEAT_MARQUIS))
                        {
                            flags &= ~0x10000000;
                            flags |= 0x20000000;
                            prop = chrGiveWeapon(ChrEntityp, model, ai->val[2], flags);
                        }
                        else
                        */
                        if (cheatIsActive(28)) // CHEAT_ENEMYROCKETS
                        {
                            switch (ai->ITEM_NUM) // ITEM_IDS
                            {
                                case ITEM_KNIFE:
                                case ITEM_THROWKNIFE:
                                case ITEM_WPPK:
                                case ITEM_WPPKSIL:
                                case ITEM_TT33:
                                case ITEM_SKORPION:
                                case ITEM_AK47:
                                case ITEM_UZI:
                                case ITEM_MP5K:
                                case ITEM_MP5KSIL:
                                case ITEM_SPECTRE:
                                case ITEM_M16:
                                case ITEM_FNP90:
                                case ITEM_SHOTGUN:
                                case ITEM_AUTOSHOT:
                                case ITEM_SNIPERRIFLE:
                                case ITEM_RUGER:
                                case ITEM_GOLDENGUN:
                                case ITEM_SILVERWPPK:
                                case ITEM_GOLDWPPK:
                                case ITEM_LASER:
                                case ITEM_WATCHLASER:
                                case ITEM_REMOTEMINE:
                                case ITEM_TRIGGER:
                                case ITEM_TASER:

                                    prop = chrGiveWeapon(ChrEntityp, PROP_CHRROCKETLAUNCH, ITEM_ROCKETLAUNCH, flags);
                                    //! Bug, No Break! relying on chrGiveWeapon checking weapon already given
                                case ITEM_TIMEDMINE:
                                case ITEM_PROXIMITYMINE:
                                default:
                                    prop = chrGiveWeapon(ChrEntityp, model, ai->ITEM_NUM, flags);
                                    break;
                            }
                        }
                        else
                        {
                            prop = chrGiveWeapon(ChrEntityp, model, ai->ITEM_NUM, flags);
                        }
                    }
                    if (prop)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYGiveMeItemRecord);
                    }
                    break;
                }
                case AI_TRYGiveMeHat:
                {
                    AiTRYGiveMeHatRecord *ai       = AiListp + Offset;
                    s32                   flags    = ntohl(ai->PROP_BITFIELD);
                    s32                   modelnum = ntohs(ai->PROP_NUM);
                    bool                  ok       = FALSE;
                    if (ChrEntityp && ChrEntityp->prop && ChrEntityp->model)
                    {
                        ok = hatCreateForChr(ChrEntityp, modelnum, flags);
                    }
                    if (ok)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYGiveMeHatRecord);
                    }
                    break;
                }
                case AI_TRYCloningChr:
                {
                    AiTRYCloningChrRecord *ai       = AiListp + Offset;
                    // int zero                        = 0; //on stack in xbla, but matches without
                    u16                    ailistid = ntohs(ai->AI_LIST_ID);
                    u8                    *ailist   = ailistFindById((u16)ailistid);
                    ChrRecord             *chr      = chrFindById(ChrEntityp, ai->CHR_NUM);
                    bool                   pass     = FALSE; // 564
                    int                    chrnum;
                    PropRecord            *srcweaponLprop   = NULL;
                    PropRecord            *srcweaponRprop   = NULL;
                    PropRecord            *cloneweaponRprop = NULL;
                    PropRecord            *cloneweaponLprop = NULL;
                    PropRecord            *cloneprop        = NULL;
                    ChrRecord             *clone            = NULL; // 536
                    WeaponObjRecord       *srcweaponL       = NULL;
                    WeaponObjRecord       *cloneweaponL     = NULL; // 528
                    WeaponObjRecord       *cloneweaponR     = NULL; // 524
                    WeaponObjRecord       *srcweaponR       = NULL;
                    PropRecord            *hatprop;
                    ObjectRecord          *hatobj;
                    // bool tryhat;
                    if (chr && (chr->chrflags & CHRFLAG_CLONE))
                    {
                        cloneprop = chrSpawnAtChr(ChrEntityp, chr->bodynum, -1, chr->chrnum, ailist, 0);
                        if (cloneprop)
                        {
                            clone  = cloneprop->chr;
                            chrnum = chr->chrnum + 10000;
                            if (!chrFindById(ChrEntityp, chrnum))
                            {
                                clone->chrnum = chrnum;
                            }
                            // chrSetChrnum(clone, getLowestUnusedChrId());
                            // chr->chrdup = clone->chrnum;
                            srcweaponRprop = chrGetEquippedWeaponProp(chr, GUNRIGHT);
                            if (srcweaponRprop)
                            {
                                srcweaponR       = srcweaponRprop->weapon;
                                cloneweaponRprop = chrGiveWeapon(clone, srcweaponR->obj, srcweaponR->weaponnum, 0);
                                if (cloneweaponRprop)
                                {
                                    cloneweaponR = cloneweaponRprop->weapon;
                                }
                            }

                            srcweaponLprop = chrGetEquippedWeaponProp(chr, GUNLEFT);
                            if (srcweaponLprop)
                            {
                                srcweaponL       = srcweaponLprop->weapon;
                                cloneweaponLprop = chrGiveWeapon(clone, srcweaponL->obj, srcweaponL->weaponnum, 0x10000000);
                                if (cloneweaponLprop)
                                {
                                    cloneweaponL = cloneweaponLprop->weapon;
                                }
                            }

                            if (srcweaponL && srcweaponR && cloneweaponL && cloneweaponR && srcweaponR == srcweaponL->dualweapon && srcweaponL == srcweaponR->dualweapon)
                            {
                                propweaponSetDual(cloneweaponL, cloneweaponR);
                            }
                            {
                                hatprop = chr->handle_positiondata_hat;
                                if (hatprop)
                                {
                                    hatobj = hatprop->obj;

                                    hatCreateForChr(clone, hatobj->obj, 0);
                                }
                            }
                            /* PD extras */
                            // clone->morale     = chr->morale;
                            // clone->alertness  = chr->alertness;
                            // clone->padpreset1 = chr->padpreset1;
                            pass = TRUE;
                        }
                    }
                    if (pass)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYCloningChrRecord);
                    }
                    break;
                }
                case AI_TextPrintBottom:
                {
                    AiTextPrintBottomRecord *ai   = AiListp + Offset;
                    char                    *text = langGet(ntohs(ai->txt));
    #ifdef ENABLE_LOG
                    osSyncPrintf("USING HUD MESSAGE Stringy = %d, ai->txt = %d\n", text, ntohs(ai->txt));
    #endif
    #ifdef BUGFIX_R1
                    jp_hudmsgBottomShow(text);
    #else
                    hudmsgBottomShow(text);
    #endif
                    Offset += sizeof(AiTextPrintBottomRecord);
                    break;
                }
                case AI_TextPrintTop:
                {
                    AiTextPrintTopRecord *ai   = AiListp + Offset;
                    char                 *text = langGet(ntohs(ai->txt));

    #ifdef ENABLE_LOG
                    osSyncPrintf("ptop =  %f \n", text);
                    osSyncPrintf("USING HUD MESSAGE Stringy = %d, ai->txt = %d\n", text, ntohs(ai->txt));

    #endif

                    hudmsgTopShow(text);
                    Offset += sizeof(AiTextPrintTopRecord);
                    break;
                }
                case AI_SfxPlay:
                {
                    AiSfxPlayRecord *ai       = AiListp + Offset;
                    s16              audio_id = ntohs(ai->SOUND_NUM);
                    audioPlayFromProp((s8)ai->CHANNEL_NUM, audio_id);
                    Offset += sizeof(AiSfxPlayRecord);
                    break;
                }

                case AI_SfxStopChannel:
                {
                    AiSfxStopChannelRecord *ai = AiListp + Offset;
                    sub_GAME_7F0349BC(ai->CHANNEL_NUM);
                    Offset += sizeof(AiSfxStopChannelRecord);
                    break;
                }
                case AI_SfxSetChannelVolume:
                {
                    AiSfxSetChannelVolumeRecord *ai    = AiListp + Offset;
                    s16                          vol   = ntohs(ai->TARGET_VOLUME);
                    u16                          sfxID = ntohs(ai->sfxID);
                    if (ai->slotID >= 0 && ai->slotID < 8)
                    {
    #ifdef VERSION_EU
                        sfx_related[ai->slotID].sfxID = (sfxID * 50) / 60;
    #else
                        sfx_related[ai->slotID].sfxID = sfxID;
    #endif
                        sfx_related[ai->slotID].Volume = vol;
                        sfx_related[ai->slotID].pos    = NULL;
                        sfx_related[ai->slotID].Obj    = NULL;
                        if (sfxID == 0)
                        {
                            audioPlayFromProp2(ai->slotID);
                        }
                    }
                    /*
                      "AI : Bad sound setup command\n"
                    */
                    Offset += sizeof(AiSfxSetChannelVolumeRecord);
                    break;
                }
                case AI_SfxFadeChannelVolume:
                {
                    AiSfxFadeChannelVolumeRecord *ai    = AiListp + Offset;
                    f32                           vol   = ntohs(ai->TARGET_VOLUME);
                    u16                           sfxID = ntohs(ai->sfxID);
                    /*
                        "fadeTo\n"
                     */
                    if (ai->slotID >= 0 && ai->slotID < 8)
                    {
    #ifdef VERSION_EU
                        sfx_related[ai->slotID].sfxID = (sfxID * 50) / 60;
    #else
                        sfx_related[ai->slotID].sfxID = sfxID;
    #endif
                        sfx_related[ai->slotID].Volume = sub_GAME_7F0539B8(vol);
                        sfx_related[ai->slotID].pos    = NULL;
                        sfx_related[ai->slotID].Obj    = NULL;
                        if (sfxID == 0)
                        {
                            audioPlayFromProp2(ai->slotID);
                        }
                    }
                    Offset += sizeof(AiSfxFadeChannelVolumeRecord);
                    break;
                }
                case AI_SfxEmitFromObject:
#endif /* bloque partido */
#if (!defined(USECMDBUILDER)) /* continuacion */
                {
                    AiSfxEmitFromObjectRecord *ai    = AiListp + Offset;
                    ObjectRecord              *obj   = objFindByTagId(ai->OBJECT_TAG);
                    u16                        sfxID = ntohs(ai->sfxID);
                    if (ai->slotID >= 0 && ai->slotID < 8 && obj)
                    {
    #ifdef VERSION_EU
                        sfx_related[ai->slotID].sfxID = (sfxID * 50) / 60;
    #else
                        sfx_related[ai->slotID].sfxID = sfxID;
    #endif
                        sfx_related[ai->slotID].pos = NULL;
                        sfx_related[ai->slotID].Obj = obj;
                        if (sfxID == 0)
                        {
                            audioPlayFromProp2(ai->slotID);
                        }
                    }
                    Offset += sizeof(AiSfxEmitFromObjectRecord);
                    break;
                }
                case AI_SfxEmitFromPad:
                {
                    AiSfxEmitFromPadRecord *ai     = AiListp + Offset;
                    u16                     padnum = ntohs(ai->PAD);
                    PadRecord              *pad;
                    u16                     sfxID = ntohs(ai->sfxID);
                    if (isNotBoundPad(padnum))
                    {
                        pad = &g_CurrentSetup.pads[padnum];
                    }
                    else
                    {
                        pad = (PadRecord *)&g_CurrentSetup.boundpads[getBoundPadNum(padnum)];
                    }
                    if (ai->slotID >= 0 && ai->slotID < 8 && pad)
                    {
    #ifdef VERSION_EU
                        sfx_related[ai->slotID].sfxID = (sfxID * 50) / 60;
    #else
                        sfx_related[ai->slotID].sfxID = sfxID;
    #endif
                        sfx_related[ai->slotID].pos = pad;
                        sfx_related[ai->slotID].Obj = NULL;
                        if (sfxID == 0)
                        {
                            audioPlayFromProp2(ai->slotID);
                        }
                    }
                    Offset += sizeof(AiSfxEmitFromPadRecord);
                    break;
                }

                case AI_IFSfxChannelVolumeLessThan:
#endif /* bloque partido */
