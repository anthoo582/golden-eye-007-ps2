#if !defined(USECMDBUILDER) /* continuacion */
                {
                    AiIFSfxChannelVolumeLessThanRecord *ai  = AiListp + Offset;
                    s16                                 vol = ntohs(ai->VOLUME);
                    /*
                     * "ai_ifmusicqueueemptyjumpf : %s, State=%x (getlvleveltime60=%f)\n"
                     */

                    if ((ai->slotID >= 0) && (ai->slotID < 8) && (sfx_related[ai->slotID].Volume2 < vol))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFSfxChannelVolumeLessThanRecord);
                    }
                    break;
                }
                case AI_VehicleStartPath:
                {
                    AiVehicleStartPathRecord *ai   = AiListp + Offset;
                    PathRecord               *path = pathFindById(ai->PATH_NUM);
                    if (VehichleEntityp)
                    {
                        VehichleEntityp->path     = path;
                        VehichleEntityp->nextstep = 0;
                    }
                    Offset += sizeof(AiVehicleStartPathRecord);
                    break;
                }
                case AI_VehicleSpeed:
                {
                    AiVehicleSpeedRecord *ai        = AiListp + Offset;
                    f32                   speedtime = ntohs(ai->ACCELERATION_TIME60);
                    f32                   speedaim  = ntohs(ai->TOP_SPEED) * 100.0f / 15360.0f;
                    if (VehichleEntityp)
                    {
                        VehichleEntityp->speedaim    = speedaim;
                        VehichleEntityp->speedtime60 = speedtime;
                    }
                    Offset += sizeof(AiVehicleSpeedRecord);
                    break;
                }
                case AI_AircraftRotorSpeed:
                {
                    AiAircraftRotorSpeedRecord *ai        = AiListp + Offset;
                    f32                         speedtime = ntohs(ai->ACCELERATION_TIME60);
                    f32                         speedaim  = ntohs(ai->ROTOR_SPEED) * M_TAU_F / 3600.0f;
                    if (AircraftEntityp)
                    {
                        AircraftEntityp->rotaryspeedaim  = speedaim;
                        AircraftEntityp->rotaryspeedtime = speedtime;
                    }
                    Offset += sizeof(AiAircraftRotorSpeedRecord);
                    break;
                }
                case AI_IFCameraIsInIntro:
                {
                    AiIFCameraIsInIntroRecord *ai = AiListp + Offset;
                    if ((bondviewGetCameraMode() == 1) || (bondviewGetCameraMode() == 2))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFCameraIsInIntroRecord);
                    }
                    break;
                }
                case AI_IFCameraIsInBondSwirl:
                {
                    AiIFCameraIsInBondSwirlRecord *ai = AiListp + Offset;
                    if (bondviewGetCameraMode() == 3)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFCameraIsInBondSwirlRecord);
                    }
                    break;
                }
                case AI_TvChangeScreenBank:
                {
                    AiTvChangeScreenBankRecord *ai  = AiListp + Offset;
                    ObjectRecord               *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        if (obj->type == PROPDEF_MONITOR)
                        {
                            MonitorObjRecord *sm = (MonitorObjRecord *)obj;
                            monitorSetImageByNum(&sm->Monitor.cmdlist, ai->SCREEN_BANK);
                        }
                        else if (obj->type == PROPDEF_MULTI_MONITOR)
                        {
                            u8 slot = ai->SCREEN_INDEX;
                            if (slot < 4)
                            {
                                MultiMonitorObjRecord *mm = (MultiMonitorObjRecord *)obj; // need new size here 0x74 (116) + 0x80 (so monitor is obj + 74)
                                monitorSetImageByNum(&mm->Monitor[slot].cmdlist, ai->SCREEN_BANK);
                            }
                        }
                    }
                    Offset += sizeof(AiTvChangeScreenBankRecord);
                    break;
                }
                case AI_IFBondInTank: // canonical name
                {
                    AiIFBondInTankRecord *ai = AiListp + Offset;
    #ifdef ENABLE_LOG
                    osSyncPrintf("ai_ifbondintank\n");
    #endif
                    if (isBondInTank() == TRUE)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondInTankRecord);
                    }
                    break;
                }
                case AI_EndLevel: // canonical name
                {
                    /*"aiEndLevel" */
                    if (cameraBufferToggle)
                    {
                        if (cameraFrameCounter2 == FALSE)
                        {
                            cameraFrameCounter2 = TRUE;
                        }
                    }
                    else
                    {
                        bossReturnTitleStage();
                    }
                    Offset += sizeof(AiEndLevelRecord);
                    break;
                }
                case AI_CameraReturnToBond:
                {
                    bondviewSetCameraMode(CAMERAMODE_FP_NOINPUT);
                    Offset += sizeof(AiCameraReturnToBondRecord);
                    break;
                }
                case AI_CameraLookAtBondFromPad:
                {
                    AiCameraLookAtBondFromPadRecord *ai     = AiListp + Offset;
                    u16                              padnum = ntohs(ai->PAD);
                    if (isNotBoundPad(padnum))
                    {
                        g_CameraLookAtBondPad = &g_CurrentSetup.pads[padnum];
                    }
                    else
                    {
                        g_CameraLookAtBondPad = (PadRecord *)&g_CurrentSetup.boundpads[getBoundPadNum(padnum)];
                    }
                    bondviewSetCameraMode(CAMERAMODE_POSEND);
                    Offset += sizeof(AiCameraLookAtBondFromPadRecord);
                    break;
                }
                case AI_CameraSwitch:
                {
                    AiCameraSwitchRecord *ai  = AiListp + Offset;
                    TagObjectRecord      *tag = sub_GAME_7F057080(ai->OBJECT_TAG);
                    if (tag)
                    {
                        int TagIndex = tagGetCommandIndex(tag); // get index
                        if (TagIndex >= 0)
                        {
                            CutsceneRecord *cdef = setupGetPtrToCommandByIndex(tag->OffsetToObj + TagIndex); // get obj

    #ifdef ENABLE_LOG
                            /*".\\ported\\chrai.c", 0xc2b, "Assertion failed: cdef->type==PROPDEF_CAMERAPOS") */
                            assert(cdef->type == PROPDEF_CAMERAPOS);
    #endif
                            g_CameraLookAtBondPad = NULL;
                            gBondViewCutscene       = cdef;
                            dword_CODE_bss_80079A18 = ntohs(ai->LOOK_AT_BOND_FLAG);
                            dword_CODE_bss_80079A1C = ntohs(ai->UNUSED_FLAG);
                            bondviewSetCameraMode(CAMERAMODE_POSEND);
                        }
                    }
                    Offset += AI_CameraSwitch_LENGTH;
                    break;
                }
                case AI_IFBondYPosLessThan:
                {
                    AiIFBondYPosLessThanRecord *ai      = AiListp + Offset;
                    f32                         bondpos = (s16)ntohs(ai->Y_POS);
                    if (getCurrentPlayerProp()->pos.y < bondpos)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondYPosLessThanRecord);
                    }
                    break;
                }
                case AI_BondDisableControl:
                {
                    AiBondDisableControlRecord *ai = AiListp + Offset;
                    gunSetSightVisible(GUNSIGHTREASON_NOCONTROL, FALSE);
                    gunSetGunAmmoVisible(GUNAMMOREASON_NOCONTROL, FALSE);
                    if (!(PLAYERFLAG_NOCONTROL & ai->val))
                    {
                        hudmsgsSetOff(PLAYERFLAG_NOCONTROL);
                    }
                    if (!(ai->val & PLAYERFLAG_LOCKCONTROLS))
                    {
                        bondviewSetUpperTextDisplayFlag(PLAYERFLAG_NOCONTROL);
                    }
                    if (!(ai->val & PLAYERFLAG_NOTIMER))
                    {
                        countdownTimerSetVisible(16, FALSE);
                    }
                    is_timer_active = FALSE;
                    Offset += sizeof(AiBondDisableControlRecord);
                    break;
                }
                case AI_BondEnableControl:
                {
    #ifdef ENABLE_LOG
                    osSyncPrintf("AI_BONDENABLECONTROL\n");
    #endif
                    gunSetSightVisible(GUNSIGHTREASON_NOCONTROL, TRUE);
                    gunSetGunAmmoVisible(GUNAMMOREASON_NOCONTROL, TRUE);
                    hudmsgsSetOn(PLAYERFLAG_NOCONTROL);
                    bondviewClearUpperTextDisplayFlag(2);
                    countdownTimerSetVisible(16, TRUE);
                    is_timer_active = TRUE;
                    Offset += sizeof(AiBondEnableControlRecord);
                    break;
                }
                case AI_TRYTeleportingChrToPad:
                {
                    AiTRYTeleportingChrToPadRecord *ai     = AiListp + Offset;
                    s32                             padnum = ntohs(ai->PAD);
                    ChrRecord                      *chr    = chrFindById(ChrEntityp, ai->CHR_NUM);
                    bool                            pass   = FALSE;
                    PadRecord                      *pad;
                    f32                             FacingDirection;
                    coord3d                         pos;
                    StandTile                      *stan;

                    if (chr)
                    {
                        padnum = chrResolvePadId(ChrEntityp, padnum);
                        if (isNotBoundPad(padnum))
                        {
                            pad = &g_CurrentSetup.pads[padnum];
                        }
                        else
                        {
                            pad = (PadRecord *)&g_CurrentSetup.boundpads[getBoundPadNum(padnum)];
                        }

                        FacingDirection = atan2f(pad->look.x, pad->look.z);
                        pos.x           = pad->pos.x;
                        pos.y           = pad->pos.y;
                        pos.z           = pad->pos.z;
                        // pos  = pad->pos; <-uses lw instead of lwc1
                        stan            = pad->stan;
                        sub_GAME_7F03D058(chr->prop, FALSE);

                        if (chrAdjustPosForSpawn(&pos, &stan, FacingDirection, TRUE))
                        {
                            {
                                chr->prop->pos.x = pos.x;
                                chr->prop->pos.y = pos.y;
                                chr->prop->pos.z = pos.z;
                            }
                            // chr->prop->pos  = pos;
                            chr->prop->stan = stan;
                            chr->chrflags   = chr->chrflags | CHRFLAG_INIT;
                            setsubroty(chr->model, FacingDirection);
                            setsuboffset(chr->model, &pos);
                            chrDetectRooms(chr);
                            if (chr->prop == g_CurrentPlayer->prop)
                            {
                                g_CurrentPlayer->field_488.collision_position.x = pos.x;
                                g_CurrentPlayer->field_488.collision_position.y = pos.y;
                                g_CurrentPlayer->field_488.collision_position.z = pos.z;

                                // g_CurrentPlayer->pos = pos;
                                g_CurrentPlayer->field_488.current_tile_ptr = stan;
                            }
                            pass = TRUE;
                        }
                        sub_GAME_7F03D058(chr->prop, TRUE);
                    }
                    if (pass)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYTeleportingChrToPadRecord);
                    }
                    break;
                }
                case AI_ScreenFadeToBlack:
                {
                    if (stop_time_flag != 2)
                    {
                        currentPlayerSetFadeColour(0, 0, 0, 0);
                        currentPlayerSetFadeFrac(CHRAI_TICKRATE_F, 1);
                    }
                    Offset += sizeof(AiScreenFadeToBlackRecord);
                    break;
                }
                case AI_ScreenFadeFromBlack:
                {
                    if (stop_time_flag != 2)
                    {
                        currentPlayerSetFadeColour(0, 0, 0, 1);
                        currentPlayerSetFadeFrac(CHRAI_TICKRATE_F, 0);
                    }
                    Offset += sizeof(AiScreenFadeFromBlackRecord);
                    break;
                }
                case AI_IFScreenFadeCompleted:
                {
                    AiIFScreenFadeCompletedRecord *ai = AiListp + Offset;
                    if (g_CurrentPlayer->colourfadetimemax60 < 0)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFScreenFadeCompletedRecord);
                    }
                    break;
                }
                case AI_HideAllChrs:
                {
                    s32 num;
                    for (num = get_numguards() - 1; num >= 0; num--)
                    {
                        if (g_ChrSlots[num].model != NULL)
                        {
                            g_ChrSlots[num].chrflags |= CHRFLAG_HIDDEN;
                        }
                    }
                    Offset += sizeof(AiHideAllChrsRecord);
                    break;
                }
                case AI_ShowAllChrs:
                {
                    s32 num;
                    for (num = get_numguards() - 1; num >= 0; num--)
                    {
                        g_ChrSlots[num].chrflags &= ~CHRFLAG_HIDDEN;
                    }

                    Offset += sizeof(AiShowAllChrsRecord);
                    break;
                }
                case AI_DoorOpenInstant:
                {
                    AiDoorOpenInstantRecord *ai   = AiListp + Offset;
                    DoorRecord              *door = objFindByTagId(ai->OBJECT_TAG);
                    if (door && door->prop)
                    {
                        // DoorRecord *door   = (DoorRecord *)obj;
                        door->speed        = 0;
                        door->openPosition = door->maxFrac;
                        door->openedTime   = g_GlobalTimer;
                        door->openstate    = DOORSTATE_STATIONARY;
                        doorUpdateBbox(door);
                        doorActivatePortal(door); // doorActivatePortal
                        door7F053B10(door);
                    }
                    Offset += sizeof(AiDoorOpenInstantRecord);
                    break;
                }
                case AI_ChrRemoveItemInHand:
                {
                    AiChrRemoveItemInHandRecord *ai  = AiListp + Offset;
                    ChrRecord                   *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr)
                    {
                        chrSetWeaponFlag4(chr, ai->HAND_INDEX);
                    }
                    Offset += sizeof(AiChrRemoveItemInHandRecord);
                    break;
                }
                case AI_IfNumberOfActivePlayersLessThan:
                {
                    AiIfNumberOfActivePlayersLessThanRecord *ai = AiListp + Offset;
                    if (getPlayerCount() < ai->NUMBER)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIfNumberOfActivePlayersLessThanRecord);
                    }
                    break;
                }
                case AI_IFBondItemTotalAmmoLessThan:
                {
                    AiIFBondItemTotalAmmoLessThanRecord *ai = AiListp + Offset;
                    if (currentPlayerGetAmmoCount(ai->ITEM_NUM) < ai->AMMO_TOTAL)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondItemTotalAmmoLessThanRecord);
                    }
                    break;
                }
                case AI_BondEquipItem:
                {
                    AiBondEquipItemRecord *ai = AiListp + Offset;
                    currentPlayerEquipWeaponWrapper(GUNRIGHT, ai->ITEM_NUM);
                    currentPlayerEquipWeaponWrapper(GUNLEFT, 0);
                    Offset += sizeof(AiBondEquipItemRecord);
                    break;
                }
                case AI_BondEquipItemCinema:
                {
                    AiBondEquipItemCinemaRecord *ai = AiListp + Offset;
                    currentPlayerUnEquipWeaponWrapper(GUNRIGHT, ai->ITEM_NUM);
                    currentPlayerUnEquipWeaponWrapper(GUNLEFT, 0);
                    Offset += sizeof(AiBondEquipItemCinemaRecord);
                    break;
                }
                case AI_BondSetLockedVelocity:
                {
                    /*
                    g_Vars.currentplayer->bondforcespeed.x = (s8)ai->val[1];
                    g_Vars.currentplayer->bondforcespeed.y = 0;
                    g_Vars.currentplayer->bondforcespeed.z = (s8)ai->val[2];
                    */
                    AiBondSetLockedVelocityRecord *ai = AiListp + Offset;
                    g_ForceBondMoveOffset.x           = ai->X_SPEED60;
                    g_ForceBondMoveOffset.y           = 0;
                    g_ForceBondMoveOffset.z           = ai->Z_SPEED60;
                    Offset += sizeof(AiBondSetLockedVelocityRecord);
                    break;
                }
                case AI_IFObjectInRoomWithPad:
                {
                    AiIFObjectInRoomWithPadRecord *ai     = AiListp + Offset;
                    u16                            padnum = ntohs(ai->PAD);
                    PadRecord                     *pad;
                    ObjectRecord                  *obj = objFindByTagId(ai->OBJECT_TAG);

                    if (isNotBoundPad(padnum))
                    {
                        pad = &g_CurrentSetup.pads[padnum * 1]; // needs a mult by 1 to correct s0/v1
                    }
                    else
                    {
                        pad = (PadRecord *)&g_CurrentSetup.boundpads[getBoundPadNum(padnum)];
                    }

                    if (pad->stan && obj && obj->prop && (pad->stan->room == obj->prop->stan->room))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectInRoomWithPadRecord);
                    }
                    break;
                }
                case AI_SwitchSky:
                { // SWITCHENVIRONMENT
                    fogSwitchToSolosky2(1.0);
                    Offset += sizeof(AiSwitchSkyRecord);
                    break;
                }
                case AI_TriggerFadeAndExitLevelOnButtonPress:
                {
                    if (stop_time_flag == FALSE)
                    {
                        stop_time_flag = TRUE;
                    }
                    Offset += sizeof(AiTriggerFadeAndExitLevelOnButtonPressRecord);
                    break;
                }
                case AI_IFBondIsDead:
                {
                    AiIFBondIsDeadRecord *ai = AiListp + Offset;
                    if (g_CurrentPlayer->bonddead)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondIsDeadRecord);
                    }
                    break;
                }
                case AI_BondDisableDamageAndPickups:
                {
                    g_PlayerInvincible = TRUE;
                    Offset += sizeof(AiBondDisableDamageAndPickupsRecord);
                    break;
                }
                case AI_BondHideWeapons:
                {
                    /*"remove guntype %d\n" */
                    remove_item_in_hand(GUNRIGHT);
                    remove_item_in_hand(GUNLEFT);
                    Offset += sizeof(AiBondHideWeaponsRecord);
                    break;
                }
                case AI_CameraOrbitPad: // sp order from xbla
                {
                    AiCameraOrbitPadRecord *ai = AiListp + Offset;
                    s32                     padnum;
                    s32                     speed60;
                    s32                     camDististance;
                    s32                     targetHeight;
                    s32                     camHeight;
                    s32                     start;
                    camDististance          = ntohs(ai->LAT_DISTANCE);
                    camHeight               = (s16)ntohs(ai->VERT_DISTANCE);
                    speed60                 = (s16)ntohs(ai->ORBIT_SPEED60);
                    padnum                  = ntohs(ai->PAD);
                    targetHeight            = (s16)ntohs(ai->Y_POS_OFFSET);
                    start                   = ntohs(ai->INITIAL_ROTATION);
                    g_CameraLookAtBondPad = NULL;
                    gBondViewCutscene       = NULL;
                    flt_CODE_bss_80079A00   = (start * M_TAU_F) / M_U16_MAX_VALUE_F;   /*unit direction 0 - 1 (increments are 0.000001) */
                    flt_CODE_bss_80079A04   = (speed60 * M_TAU_F) / M_U16_MAX_VALUE_F; /*how many increments per frame */
                    flt_CODE_bss_80079A08   = camDististance;
                    flt_CODE_bss_80079A0C   = camHeight;
                    flt_CODE_bss_80079A10   = targetHeight;
                    dword_CODE_bss_80079A14 = padnum;
                    bondviewSetCameraMode(CAMERAMODE_POSEND);
                    Offset += sizeof(AiCameraOrbitPadRecord);
                    break;
                }
                case AI_CreditsRoll:
                {
                    credits_state = TRUE;
                    Offset += sizeof(AiCreditsRollRecord);
                    break;
                }
                case AI_IFCreditsHasCompleted:
                {
                    AiIFCreditsHasCompletedRecord *ai = AiListp + Offset;
                    if (credits_state == 2)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFCreditsHasCompletedRecord);
                    }
                    break;
                }
                case AI_IFObjectiveAllCompleted:
                {
                    AiIFObjectiveAllCompletedRecord *ai = AiListp + Offset;
                    // bool a = objectiveIsAllComplete();
                    if (objectiveIsAllComplete())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectiveAllCompletedRecord);
                    }
                    break;
                }
                case AI_IFFolderActorIsEqual:
                {
                    AiIFFolderActorIsEqualRecord *ai = AiListp + Offset;
                    if (fileGetBondForCurrentFolder() == ai->BOND_ACTOR_INDEX)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFFolderActorIsEqualRecord);
                    }
                    break;
                }
                case AI_IFBondDamageAndPickupsDisabled:
                {
                    AiIFBondDamageAndPickupsDisabledRecord *ai = AiListp + Offset;
                    if (g_PlayerInvincible)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondDamageAndPickupsDisabledRecord);
                    }
                    break;
                }
                case AI_MusicPlaySlot:
                {
                    AiMusicPlaySlotRecord *ai = AiListp + Offset;
                    Offset += sizeof(AiMusicPlaySlotRecord);
                    musicPlaySlot(ai->MUSIC_SLOT, ai->SECONDS_STOPPED_DURATION, ai->SECONDS_TOTAL_DURATION);
    #ifdef ENABLE_LOG
                    osSyncPrintf("ai: enery tune on (%d, %d, %d)\n", ai->MUSIC_SLOT, ai->SECONDS_STOPPED_DURATION, ai->SECONDS_TOTAL_DURATION);
    #endif
                    break;
                }
                case AI_MusicStopSlot:
                {
                    AiMusicStopSlotRecord *ai = AiListp + Offset;
                    Offset += sizeof(AiMusicStopSlotRecord);
                    musicStopSlot(ai->MUSIC_SLOT);
    #ifdef ENABLE_LOG
                    osSyncPrintf("ai: enery tune off (%d)\n", ai->MUSIC_SLOT);
    #endif
                    break;
                }
                case AI_TriggerExplosionsAroundBond:
                {
                    SurroundWithExplosions(0);
                    Offset += sizeof(AiTriggerExplosionsAroundBondRecord);
                    break;
                }
                case AI_IFKilledCiviliansGreaterThan:
                {
                    AiIFKilledCiviliansGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->CIVILIANS_KILLED < get_civilian_casualties())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFKilledCiviliansGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFChrWasShotSinceLastCheck:
                {
                    AiIFChrWasShotSinceLastCheckRecord *ai  = AiListp + Offset;
                    ChrRecord                          *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && chr->chrflags & CHRFLAG_WAS_HIT)
                    {
                        chr->chrflags &= ~CHRFLAG_WAS_HIT;
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrWasShotSinceLastCheckRecord);
                    }
                    break;
                }
                case AI_BondKilledInAction:
                {
                    g_isBondKIA = TRUE;
                    Offset += sizeof(AiBondKilledInActionRecord);
                    break;
                }
                case AI_RaiseArms:
                {
                    chrTrySurprisedSurrender(ChrEntityp);
                    Offset += sizeof(AiRaiseArmsRecord);
                    break;
                }
                case AI_GasLeakAndFadeFog:
                {
                    coord3d emitPos = New_Coord3d();
                    init_trigger_toxic_gas_effect(&emitPos);
                    Offset += sizeof(AiGasLeakAndFadeFogRecord);
                    break;
                }
                case AI_ObjectRocketLaunch:
                {
                    AiObjectRocketLaunchRecord *ai  = AiListp + Offset;
                    ObjectRecord               *obj = objFindByTagId(ai->OBJECT_TAG);

                    if (obj && obj->prop)
                    {
                        sub_GAME_7F03FDA8(obj->prop);

                        if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
                        {
                            obj->projectile->flags |= 0x601;
                            projectileSetSticky(obj->prop);
                            matrix_4x4_set_identity(&obj->projectile->mtx);
                            obj->projectile->speed.x = 0;
                            obj->projectile->speed.y = 0.016666666f; // step height?
                            obj->projectile->speed.z = 0;
                            obj->projectile->unk10.x = 0;
                            obj->projectile->unk10.y = 0.29166666f; // direction to move?
                            obj->projectile->unk10.z = 0;
                        }
                    }
                    Offset += sizeof(AiObjectRocketLaunchRecord);
                    break;
                } //============================================================================================================
#endif
                default:
                    /*
                     * No Command found, advance ailist by 1.
                     * This is attempting to handle situations where the command
                     * type is invalid by passing over them and continuing
                     * execution.
                     * chraiitemsize returns 1 which is pointless really
                     * could have done it here without a jump
                     *
                     * Outcome:crash
                     */
                    {
                        Offset += chraiitemsize(AiListp, Offset);
                    }
            } // switch
        } // for
    } // Has ailist
#ifdef ENABLE_LOG
    osSyncPrintf("SERIOUS AI ERROR!!!!!! Null ailist!\n");
#endif
} // ai()
