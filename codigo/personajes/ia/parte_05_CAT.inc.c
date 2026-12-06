            /*
             * GE uses long Switch/case while PD uses Bool functions and tests
             * for TRUE/FALSE if(funcpointer[ai]) break;
             */
            switch ((AiListp + Offset)->cmd)
            {
                // unfortunately we cannot use the cmdbuilder in matching rom as the ordering is not sequential
#ifdef USECMDBUILDER
    #define _AI_DEBUG_ID(CMD, AI_NUMBER_OF_PARAMS, PARAM, DESC)
    #define _AI_CMD_POLYMORPH(C, N, P1, P2, D)
    #define _AI_CMD_ID(CMD, AI_NUMBER_OF_PARAMS, PARAM, DESC, CODE) /*  HACK: Multiline Comments make Newlines in macro */ \
        case CAT(CAT(AI_, CMD), ):                                  /*                                                     \
                                                                     */                                                    \
            CODE
    #include "personajes/comandos_ia.def"
#else
                case AI_GotoNext:
                {
                    AiGotoNextRecord *ai = AiListp + Offset;
                    Offset               = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
    #ifdef ENABLE_LOG
                    osSyncPrintf("GOTO Next (%d)\n", ai->GOTOLABEL);
    #endif
                    break;
                }
                case AI_GotoFirst:
                {
                    AiGotoFirstRecord *ai = AiListp + Offset;
                    Offset                = chraiGoToLabel(AiListp, 0, ai->GOTOLABEL);
    #ifdef ENABLE_LOG
                    osSyncPrintf("GOTO First (%d)\n", ai->GOTOLABEL);
    #endif
                    break;
                }
                case AI_Label:
                {
                    Offset += sizeof(AiLabelRecord);
                    break;
                }
                case AI_Yield:
                {
                    Offset += sizeof(AiYieldRecord);
                    if (ChrEntityp)
                    {
                        ChrEntityp->ailist   = AiListp;
                        ChrEntityp->aioffset = Offset;
                    }
                    else if (VehichleEntityp)
                    {
                        VehichleEntityp->ailist   = AiListp;
                        VehichleEntityp->aioffset = Offset;
                    }
                    else if (AircraftEntityp)
                    {
                        AircraftEntityp->ailist   = AiListp;
                        AircraftEntityp->aioffset = Offset;
                    }
                    return;
                }
                case AI_EndList:
                {
                    // Not an error to be here, same as yield except without pushing offset past it. (just keeps looping)
    #ifdef ENABLE_LOG
        #ifdef IS_PD
                    listID = chraiGetAIListID(AIList, &isGlobalAIList);
                    if (isGlobalAIList)
                    {
                        debAIListTypeString = "global";
                    }
                    else
                    {
                        debAIListTypeString = "local";
                    }
                    osSyncPrintf("AI error: endlist reached %s list=%d!\n", debAIListTypeString, listID);
        #endif
                    osSyncPrintf("AI error: endlist reached!\n");
    #endif

                    return;
                }
                case AI_SetChrAiList:
                {
                    AiSetChrAiListRecord *ai = AiListp + Offset;              /* needed for stack count inflation */
                    ChrRecord            *chr;                                // ok, so mips does not hoist vars in stack, they are in order so must be declaired here
                    u16                   AI_LIST_ID = ntohs(ai->AI_LIST_ID); /* This is the only way to match despite assetrs below */
                    u8                    CHR_NUM    = ai->CHR_NUM;

                    if (CHR_NUM == ((u8)CHR_SELF))
                    {
                        AiListp = ailistFindById(AI_LIST_ID);
                        Offset  = 0;
                    }
                    else
                    {
                        chr = chrFindById(ChrEntityp, CHR_NUM);
                        if (chr)
                        {
                            chr->ailist   = ailistFindById(AI_LIST_ID);
                            chr->aioffset = 0;
                            chr->sleep    = 0;
                        }
                        Offset += sizeof(AiSetChrAiListRecord);
                    }
                    break;
                }
                case AI_SetReturnAiList:
                {
                    AiSetReturnAiListRecord *ai         = AiListp + Offset;
                    u16                      AI_LIST_ID = ntohs(ai->AI_LIST_ID);

                    if (ChrEntityp)
                    {
                        ChrEntityp->aireturnlist = AI_LIST_ID;
                    }
                    else if (VehichleEntityp)
                    {
                        VehichleEntityp->aireturnlist = AI_LIST_ID;
                    }
                    else if (AircraftEntityp)
                    {
                        AircraftEntityp->aireturnlist = AI_LIST_ID;
                    }

                    Offset += sizeof(AiSetReturnAiListRecord);
                    break;
                }
                case AI_Return:
                {
                    if (ChrEntityp)
                    {
                        AiListp = ailistFindById(ChrEntityp->aireturnlist);
                    }
                    else if (VehichleEntityp)
                    {
                        AiListp = ailistFindById(VehichleEntityp->aireturnlist);
                    }
                    else if (AircraftEntityp)
                    {
                        AiListp = ailistFindById(AircraftEntityp->aireturnlist);
                    }
                    Offset = 0;
                    break;
                }
                case AI_Stop:
                {
                    chraiStopAnimation(ChrEntityp);
                    Offset += sizeof(AiStopRecord);
                    break;
                }
                case AI_Kneel:
                {
                    check_if_able_to_then_kneel(ChrEntityp);
                    Offset += sizeof(AiKneelRecord);
                    break;
                }
                case AI_PlayAnimation:
                {
                    AiPlayAnimationRecord *ai = AiListp + Offset;
                    s32                    startframe, anim_id, zero, endframe;

                    anim_id    = ntohs(ai->ANIMATION_ID);
                    startframe = ntohs(ai->START_TIME30);
                    endframe   = ntohs(ai->END_TIME30);

                    if (startframe == (u16)-1)
                    {
                        startframe = 0;
                    }
                    if (endframe == (u16)-1)
                    {
                        endframe = -1;
                    }

                    if (ChrEntityp)
                    {
                        check_if_able_to_then_perform_animation(ChrEntityp, anim_id, startframe, endframe, ai->BITFIELD, ai->INTERPOL_TIME60);
                    }
                    else if (AircraftEntityp)
                    {
                        zero = 0; // debug value maybe?
                        modelSetAnimation(AircraftEntityp->model, animation_table_ptrs2[anim_id], zero, startframe, 0.5f, (s32)ai->INTERPOL_TIME60);
                        if (endframe >= 0)
                        {
                            modelSetAnimEndFrame(AircraftEntityp->model, endframe);
                        }
                    }
                    Offset += sizeof(AiPlayAnimationRecord);
                    break;
                }
                case AI_IFPlayingAnimation:
                {
                    AiIFPlayingAnimationRecord *ai = (AiListp + Offset);

                    if (ChrEntityp->actiontype == ACT_ANIM)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFPlayingAnimationRecord);
                    }
                    break;
                }
                case AI_PointAtBond:
                {
                    chrTrySurprisedOneHand(ChrEntityp);
                    Offset += sizeof(AiPointAtBondRecord);
                    break;
                }
                case AI_LookSurprised:
                {
                    chrTrySurprisedLookAround(ChrEntityp);
                    Offset += sizeof(AiLookSurprisedRecord);
                    break;
                }
                case AI_IFImOnPatrolOrStopped:
                {
                    AiIFImOnPatrolOrStoppedRecord *ai = AiListp + Offset;
                    if (chrHasStoppedOrPatroling(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImOnPatrolOrStoppedRecord);
                    }
                    break;
                }
                case AI_IFChrDyingOrDead:
                {
                    AiIFChrDyingOrDeadRecord *ai  = AiListp + Offset;
                    ChrRecord                *chr = chrFindById(ChrEntityp, ai->CHR_NUM);

                    if (!chr || chrIsDead(chr))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrDyingOrDeadRecord);
                    }
                    break;
                }
                case AI_IFChrDoesNotExist:
                {
                    AiIFChrDoesNotExistRecord *ai  = AiListp + Offset;
                    ChrRecord                 *chr = chrFindById(ChrEntityp, ai->CHR_NUM);

                    if (!chr || !chr->model)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrDoesNotExistRecord);
                    }
                    break;
                }
                case AI_IFISeeBond:
                {
                    AiIFISeeBondRecord *ai = AiListp + Offset;

                    if (chrCheckTargetInSight(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFISeeBondRecord);
                    }
                    break;
                }

                case AI_TRYSidestepping:
                {
                    AiTRYSidesteppingRecord *ai = AiListp + Offset;

                    if (actor_steps_sideways(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSidesteppingRecord);
                    }
                    break;
                }
                case AI_TRYSideHopping:
                {
                    AiTRYSideHoppingRecord *ai = AiListp + Offset;

                    if (actor_hops_sideways(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSideHoppingRecord);
                    }
                    break;
                }
                case AI_TRYSideRunning:
                {
                    AiTRYSideRunningRecord *ai = AiListp + Offset;

                    if (actor_jogs_sideways(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSideRunningRecord);
                    }
                    break;
                }
                case AI_TRYFiringWalk:
                {
                    AiTRYFiringWalkRecord *ai = AiListp + Offset;

                    if (actor_walks_and_fires(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFiringWalkRecord);
                    }
                    break;
                }
                case AI_TRYFiringRun:
                {
                    AiTRYFiringRunRecord *ai = AiListp + Offset;

                    if (actor_runs_and_fires(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFiringRunRecord);
                    }
                    break;
                }
                case AI_TRYFiringRoll:
                {
                    AiTRYFiringRollRecord *ai = AiListp + Offset;

                    if (actor_rolls_fires_crouched(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFiringRollRecord);
                    }
                    break;
                }
                case AI_TRYFireOrAimAtTarget:
                {
                    AiTRYFireOrAimAtTargetRecord *ai         = AiListp + Offset;
                    s32                           targetid   = ntohs(ai->TARGET);
                    s32                           targettype = ntohs(ai->BITFIELD);
                    if (actor_aim_at_actor(ChrEntityp, targettype, targetid))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFireOrAimAtTargetRecord);
                    }
                    break;
                }
                case AI_TRYFireOrAimAtTargetKneel:
                {
                    AiTRYFireOrAimAtTargetKneelRecord *ai         = AiListp + Offset;
                    s32                                targetid   = ntohs(ai->TARGET);
                    s32                                targettype = ntohs(ai->BITFIELD);
                    if (actor_kneel_aim_at_actor(ChrEntityp, targettype, targetid))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFireOrAimAtTargetKneelRecord);
                    }
                    break;
                }
                case AI_IFImFiringAndLockedForward:
                {
                    AiIFImFiringAndLockedForwardRecord *ai = AiListp + Offset;

                    if (ChrEntityp->actiontype == ACT_ATTACK &&
                        !ChrEntityp->act_attack.type_of_motion &&
                        ChrEntityp->act_attack.attacktype & ATTACKTYPE_DONTTURN)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImFiringAndLockedForwardRecord);
                    }
                    break;
                }
                case AI_IFImFiring:
                {
                    AiIFImFiringRecord *ai = AiListp + Offset;

                    if (ChrEntityp->actiontype == ACT_ATTACK)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImFiringRecord);
                    }
                    break;
                }

                case AI_TRYFireOrAimAtTargetUpdate:
                {
                    AiTRYFireOrAimAtTargetUpdateRecord *ai         = AiListp + Offset;
                    s32                                 targetid   = ntohs(ai->TARGET);
                    s32                                 targettype = ntohs(ai->BITFIELD);
                    if (actor_fire_or_aim_at_target_update(ChrEntityp, targettype, targetid))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFireOrAimAtTargetUpdateRecord);
                    }
                    break;
                }
                case AI_TRYFacingTarget:
                {
                    AiTRYFacingTargetRecord *ai         = AiListp + Offset;
                    s32                      targetid   = ntohs(ai->TARGET);
                    s32                      targettype = ntohs(ai->BITFIELD);
                    if (check_set_actor_standing_still(ChrEntityp, targettype, targetid))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFacingTargetRecord);
                    }
                    break;
                }
                case AI_HitChrWithItem:
                {
                    AiHitChrWithItemRecord *ai  = AiListp + Offset;
                    ChrRecord              *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    vec3d                   vec = New_Vector();

                    if (chr && chr->prop)
                    {
                        handles_shot_actors(chr, ai->PART_NUM, &vec, ai->ITEM_NUM, FALSE);
                    }

                    Offset += sizeof(AiHitChrWithItemRecord);
                    break;
                }
                case AI_ChrHitChr:
                {
                    AiChrHitChrRecord *ai   = AiListp + Offset;
                    ChrRecord         *chr1 = chrFindById(ChrEntityp, ai->CHR_NUM);
                    ChrRecord         *chr2 = chrFindById(ChrEntityp, ai->CHR_NUM_TARGET);

                    if (chr1 && chr2 && chr1->prop && chr2->prop)
                    {
                        PropRecord      *prop = chrGetEquippedWeaponPropWithCheck(chr1, GUNRIGHT);
                        WeaponObjRecord *weapon;
                        vec3d            vec = New_Vector();

                        if (!prop) // not Right hand? try left
                        {
                            prop = chrGetEquippedWeaponPropWithCheck(chr1, GUNLEFT);
                        }

                        if (prop) // hopefully have gun else exit
                        {
                            vec.x = chr2->prop->pos.x - chr1->prop->pos.x;
                            vec.y = chr2->prop->pos.y - chr1->prop->pos.y;
                            vec.z = chr2->prop->pos.z - chr1->prop->pos.z;
                            guNormalize(&vec.x, &vec.y, &vec.z);
                            if (prop)
                            {
                            } // prop needs upgrading to v1 instead of t
                            weapon = prop->weapon;
                            handles_shot_actors(chr2, ai->PART_NUM, &vec, weapon->weaponnum, 0);
                        }
                    }
                    Offset += sizeof(AiChrHitChrRecord);
                    break;
                }
                case AI_TRYThrowingGrenade:
                {
                    AiTRYThrowingGrenadeRecord *ai = AiListp + Offset;

                    if (actor_draws_throws_grenade_at_player_if_possible(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYThrowingGrenadeRecord);
                    }
                    break;
                }
                case AI_TRYDroppingItem:
                {
                    AiTRYDroppingItemRecord *ai       = AiListp + Offset;
                    u16                      modelnum = ntohs(ai->PROP_NUM);
                    if (chrDropItem(ChrEntityp, modelnum, ai->ITEM_NUM))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYDroppingItemRecord);
                    }
                    break;
                }

                case AI_Surrender:
                {
                    chrTrySurrender(ChrEntityp);
                    Offset += sizeof(AiSurrenderRecord);
                    break;
                }
                case AI_RemoveMe:
                {
                    chrFadeOut(ChrEntityp);
                    Offset += sizeof(AiRemoveMeRecord);
                    break;
                }
                case AI_ChrRemoveInstant:
                {
                    AiChrRemoveInstantRecord *ai  = AiListp + Offset;
                    ChrRecord                *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && chr->prop)
                    {
                        chr->hidden |= CHRHIDDEN_REMOVE;
                    }
                    Offset += sizeof(AiChrRemoveInstantRecord);
                    break;
                }
                case AI_TRYTriggeringAlarmAtPad:
                {
                    AiTRYTriggeringAlarmAtPadRecord *ai     = AiListp + Offset;
                    u16                              pad_id = ntohs(ai->PAD);
                    if (chrTryStartAlarm(ChrEntityp, pad_id))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYTriggeringAlarmAtPadRecord);
                    }
                    break;
                }
                case AI_AlarmOn:
                {
                    alarmActivate();
                    Offset += sizeof(AiAlarmOnRecord);
                    break;
                }
                case AI_AlarmOff:
                {
                    alarmDeactivate();
                    Offset += sizeof(AiAlarmOffRecord);
                    break;
                }
                case AI_TRYRunFromBond:
                { // run from bond
                    AiTRYRunFromBondRecord *ai = AiListp + Offset;
                    if (removed_animation_routine_27(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYRunFromBondRecord);
                    }
                    break;
                }
                case AI_TRYRunToBond:
                {
                    AiTRYRunToBondRecord *ai = AiListp + Offset;
                    if (chrGoToBond(ChrEntityp, SPEED_RUN))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYRunToBondRecord);
                    }
                    break;
                }
                case AI_TRYWalkToBond:
                {
                    AiTRYWalkToBondRecord *ai = AiListp + Offset;
                    if (chrGoToBond(ChrEntityp, SPEED_WALK))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYWalkToBondRecord);
                    }
                    break;
                }
                case AI_TRYSprintToBond:
                {
                    AiTRYSprintToBondRecord *ai = AiListp + Offset;
                    if (chrGoToBond(ChrEntityp, SPEED_SPRINT))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSprintToBondRecord);
                    }
                    break;
                }
                case AI_TRYFindCover:
                { // Find Cover
                    AiTRYFindCoverRecord *ai = AiListp + Offset;
                    if (removed_animation_routine_2B(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYFindCoverRecord);
                    }
                    break;
                }
                case AI_TRYRunToChr:
                {
                    AiTRYRunToChrRecord *ai = AiListp + Offset;
                    if (chrGoToChr(ChrEntityp, ai->CHR_NUM, SPEED_RUN))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYRunToChrRecord);
                    }
                    break;
                }
                case AI_TRYWalkToChr:
                {
                    AiTRYWalkToChrRecord *ai = AiListp + Offset;
                    if (chrGoToChr(ChrEntityp, ai->CHR_NUM, SPEED_WALK))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYWalkToChrRecord);
                    }
                    break;
                }
                case AI_TRYSprintToChr:
                {
                    AiTRYSprintToChrRecord *ai = AiListp + Offset;

                    if (chrGoToChr(ChrEntityp, ai->CHR_NUM & 0xff, SPEED_SPRINT)) // &0xff is here to increase t reg by 1
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSprintToChrRecord);
                    }
                    break;
                }

                case AI_SetNewRandom:
                {
                    ChrEntityp->random = randomGetNext();
                    Offset += sizeof(AiSetNewRandomRecord);
                    break;
                }
                case AI_IFRandomLessThan:
                {
                    AiIFRandomLessThanRecord *ai = AiListp + Offset;

                    if (ai->BYTE > ChrEntityp->random)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFRandomLessThanRecord);
                    }
                    break;
                }
                case AI_IFRandomGreaterThan:
                {
                    AiIFRandomGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->BYTE < ChrEntityp->random)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFRandomGreaterThanRecord);
                    }
                    break;
                }

                case AI_RunToPad:
                {
                    AiRunToPadRecord *ai  = AiListp + Offset;
                    u16               pad = ntohs(ai->PAD);
                    chrGoToPad(ChrEntityp, pad, SPEED_RUN);
                    Offset += sizeof(AiRunToPadRecord);
                    break;
                }
                case AI_RunToPadPreset:
                {
                    /* PD uses GoTo Pad (speed) which seems better
                    switch (ai->val[0])
                    {
                        case SPEED_WALK:
                            chrGoToPad(ChrEntityp, ChrEntityp->padpreset1, SPEED_WALK);
                            break;
                        case SPEED_RUN:
                            etc...
                     */
                    chrGoToPad(ChrEntityp, ChrEntityp->padpreset1, SPEED_RUN);
                    Offset += sizeof(AiRunToPadPresetRecord);
                    break;
                }
                case AI_WalkToPad:
                {
                    AiWalkToPadRecord *ai  = AiListp + Offset;
                    u16                pad = ntohs(ai->PAD);
                    chrGoToPad(ChrEntityp, pad, SPEED_WALK);
                    Offset += sizeof(AiWalkToPadRecord);
                    break;
                }
                case AI_SprintToPad:
                {
                    AiSprintToPadRecord *ai  = AiListp + Offset;
                    u16                  pad = ntohs(ai->PAD);
                    chrGoToPad(ChrEntityp, pad, SPEED_SPRINT);
                    Offset += sizeof(AiSprintToPadRecord);
                    break;
                }
                case AI_StartPatrol:
                {
                    AiStartPatrolRecord *ai   = AiListp + Offset;
                    PathRecord          *path = pathFindById(ai->PATH_NUM);
                    if_actor_able_set_on_path(ChrEntityp, path);
                    Offset += sizeof(AiStartPatrolRecord);
                    break;
                }
                case AI_IFICanHearAlarm:
                {
                    AiIFICanHearAlarmRecord *ai = AiListp + Offset;
                    if (chrCanHearAlarm(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFICanHearAlarmRecord);
                    }
                    break;
                }
                case AI_IFAlarmIsOn:
                {
                    AiIFAlarmIsOnRecord *ai = AiListp + Offset;
                    if (alarmIsActive())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFAlarmIsOnRecord);
                    }
                    break;
                }
                case AI_IFGasIsLeaking:
                {
                    AiIFGasIsLeakingRecord *ai = AiListp + Offset;
                    if (check_if_toxic_gas_activated())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFGasIsLeakingRecord);
                    }
                    break;
                }
                case AI_IFIHeardBond:
                {
                    AiIFIHeardBondRecord *ai = AiListp + Offset;
                    if (chrIsHearingBond(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFIHeardBondRecord);
                    }
                    break;
                }
                case AI_IFISeeSomeoneShot:
                {
                    AiIFISeeSomeoneShotRecord *ai = AiListp + Offset;
                    if (chrSawInjury(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFISeeSomeoneShotRecord);
                    }
                    break;
                }
                case AI_IFISeeSomeoneDie:
                {
                    AiIFISeeSomeoneDieRecord *ai = AiListp + Offset;
                    if (chrSawDeath(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFISeeSomeoneDieRecord);
                    }
                    break;
                }
                case AI_IFICouldSeeBond:
                {
                    AiIFICouldSeeBondRecord *ai = AiListp + Offset;
                    if (chrCanSeeBond(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFICouldSeeBondRecord);
                    }
                    break;
                }
                case AI_IFICouldSeeBondsStan:
                {
                    AiIFICouldSeeBondsStanRecord *ai = AiListp + Offset;
                    if (chrIsTargetNearlyInSight(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFICouldSeeBondsStanRecord);
                    }
                    break;
                }
                case AI_IFIWasShotRecently:
                {
                    AiIFIWasShotRecentlyRecord *ai = AiListp + Offset;
                    if (chrSawTargetRecently(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFIWasShotRecentlyRecord);
                    }
                    break;
                }
                case AI_IFIHeardBondRecently:
                {
                    AiIFIHeardBondRecentlyRecord *ai = AiListp + Offset;
                    if (chrHeardTargetRecently(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFIHeardBondRecentlyRecord);
                    }
                    break;
                }
                case AI_IFImInRoomWithChr:
                {
                    AiIFImInRoomWithChrRecord *ai  = AiListp + Offset;
                    ChrRecord                 *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && chr->prop && check_if_position_in_same_room(ChrEntityp, &chr->prop->pos, chr->prop->stan))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImInRoomWithChrRecord);
                    }
                    break;
                }
                case AI_IFIveNotBeenSeen:
                {
                    AiIFIveNotBeenSeenRecord *ai = AiListp + Offset;
                    if (!(ChrEntityp->chrflags & CHRFLAG_HAS_BEEN_ON_SCREEN))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFIveNotBeenSeenRecord);
                    }
                    break;
                }
                case AI_IFImOnScreen:
                {
                    AiIFImOnScreenRecord *ai = AiListp + Offset;
                    if ((ChrEntityp->prop->flags & PROPFLAG_ONSCREEN))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImOnScreenRecord);
                    }
                    break;
                }
                case AI_IFMyRoomIsOnScreen:
                {
                    AiIFMyRoomIsOnScreenRecord *ai = AiListp + Offset;

                    if (getROOMID_isRendered(getTileRoom(ChrEntityp->prop->stan))) // embedded func to match, must be s32 not u8
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyRoomIsOnScreenRecord);
                    }
                    break;
                }
                case AI_IFRoomWithPadIsOnScreen:
#endif /* bloque partido */
