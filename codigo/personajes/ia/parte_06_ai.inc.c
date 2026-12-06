#if !defined(USECMDBUILDER) /* continuacion */
                {
                    AiIFRoomWithPadIsOnScreenRecord *ai     = AiListp + Offset;
                    u16                              pad_id = ntohs(ai->PAD);
                    if (check_if_room_for_preset_loaded(ChrEntityp, pad_id))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFRoomWithPadIsOnScreenRecord);
                    }
                    break;
                }
                case AI_IFImTargetedByBond:
                {
                    AiIFImTargetedByBondRecord *ai = AiListp + Offset;
                    if (sub_GAME_7F0333F8(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFImTargetedByBondRecord);
                    }
                    break;
                }
                case AI_IFBondMissedMe:
                {
                    AiIFBondMissedMeRecord *ai = AiListp + Offset;
                    if (chrIfNearMiss(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondMissedMeRecord);
                    }
                    break;
                }
                case AI_IFMyAngleToBondLessThan:
                {
                    // Alternative Names?
                    // aiIfTargetInFovLeft or aiIfBondOutOfFov
                    AiIFMyAngleToBondLessThanRecord *ai  = AiListp + Offset;
                    float                            rad = chrGetAngleToBond(ChrEntityp); // must use float to save "hidden var"
                    if (ByteToRadian((ai->ANGLE)) > rad)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAngleToBondLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyAngleToBondGreaterThan:
                {
                    AiIFMyAngleToBondGreaterThanRecord *ai  = AiListp + Offset;
                    float                               rad = chrGetAngleToBond(ChrEntityp);
                    if (ByteToRadian((ai->ANGLE)) < rad)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAngleToBondGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFMyAngleFromBondLessThan:
                {
                    AiIFMyAngleFromBondLessThanRecord *ai  = AiListp + Offset;
                    float                              rad = chrGetAngleFromBond(ChrEntityp);
                    if (ByteToRadian((ai->ANGLE)) > rad)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAngleFromBondLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyAngleFromBondGreaterThan:
                {
                    AiIFMyAngleFromBondGreaterThanRecord *ai  = AiListp + Offset;
                    float                                 rad = chrGetAngleFromBond(ChrEntityp);
                    if (ByteToRadian((ai->ANGLE)) < rad)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyAngleFromBondGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFMyDistanceToBondLessThanDecimeter:
                {
                    AiIFMyDistanceToBondLessThanDecimeterRecord *ai       = AiListp + Offset;
                    f32                                          distance = ntohs(ai->DISTANCE) * 10.0f;
                    if (distance > chrGetDistanceToBond(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyDistanceToBondLessThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFMyDistanceToBondGreaterThanDecimeter:
                {
                    AiIFMyDistanceToBondGreaterThanDecimeterRecord *ai       = AiListp + Offset;
                    f32                                             distance = ntohs(ai->DISTANCE) * 10.0f;
                    if (distance < chrGetDistanceToBond(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyDistanceToBondGreaterThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFChrDistanceToPadLessThanDecimeter:
                {
                    AiIFChrDistanceToPadLessThanDecimeterRecord *ai     = AiListp + Offset;
                    ChrRecord                                   *chr    = chrFindById(ChrEntityp, ai->CHR_NUM);
                    u16                                          padnum = ntohs(ai->PAD);
                    f32                                          value  = ntohs(ai->DISTANCE) * 10.0f;
                    if (chr && (value > chrGetDistanceToPad(chr, padnum)))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrDistanceToPadLessThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFChrDistanceToPadGreaterThanDecimeter:
                {
                    AiIFChrDistanceToPadGreaterThanDecimeterRecord *ai     = AiListp + Offset;
                    ChrRecord                                      *chr    = chrFindById(ChrEntityp, ai->CHR_NUM);
                    u16                                             padnum = ntohs(ai->PAD);
                    f32                                             value  = ntohs(ai->DISTANCE) * 10.0f;
                    if (chr && (value < chrGetDistanceToPad(chr, padnum)))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrDistanceToPadGreaterThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFMyDistanceToChrLessThanDecimeter:
                {
                    AiIFMyDistanceToChrLessThanDecimeterRecord *ai     = AiListp + Offset;
                    f32                                         cutoff = ntohs(ai->DISTANCE) * 10.0f;
                    if (cutoff > chrGetDistanceToChr(ChrEntityp, ai->CHR_NUM))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyDistanceToChrLessThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFMyDistanceToChrGreaterThanDecimeter:
                {
                    AiIFMyDistanceToChrGreaterThanDecimeterRecord *ai     = AiListp + Offset;
                    f32                                            cutoff = ntohs(ai->DISTANCE) * 10.0f;
                    if (cutoff < chrGetDistanceToChr(ChrEntityp, ai->CHR_NUM))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyDistanceToChrGreaterThanDecimeterRecord);
                    }
                    break;
                }
                case AI_TRYSettingMyPresetToChrWithinDistanceDecimeter:
                {
                    AiTRYSettingMyPresetToChrWithinDistanceDecimeterRecord *ai       = AiListp + Offset;
                    f32                                                     distance = ntohs(ai->DISTANCE) * 10.0f;
                    if (sub_GAME_7F033B38(ChrEntityp, distance))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYSettingMyPresetToChrWithinDistanceDecimeterRecord);
                    }
                    break;
                }
                case AI_IFBondDistanceToPadLessThanDecimeter:
                {
                    AiIFBondDistanceToPadLessThanDecimeterRecord *ai    = AiListp + Offset;
                    u16                                           pad   = ntohs(ai->PAD);
                    f32                                           value = ntohs(ai->DISTANCE) * 10.0f;
                    if (value > chrGetDistanceFromBondToPad(ChrEntityp, pad))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondDistanceToPadLessThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFBondDistanceToPadGreaterThanDecimeter:
                {
                    AiIFBondDistanceToPadGreaterThanDecimeterRecord *ai    = AiListp + Offset;
                    u16                                              pad   = ntohs(ai->PAD);
                    f32                                              value = ntohs(ai->DISTANCE) * 10.0f;
                    if (value < chrGetDistanceFromBondToPad(ChrEntityp, pad))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondDistanceToPadGreaterThanDecimeterRecord);
                    }
                    break;
                }
                case AI_IFChrInRoomWithPad:
                {
                    AiIFChrInRoomWithPadRecord *ai     = AiListp + Offset;
                    u16                         pad_id = ntohs(ai->PAD);
                    if (chrIfInPadRoom(ChrEntityp, ai->CHR_NUM, pad_id))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrInRoomWithPadRecord);
                    }
                    break;
                }
                case AI_IFBondInRoomWithPad:
                {
                    AiIFBondInRoomWithPadRecord *ai     = AiListp + Offset;
                    u16                          pad_id = ntohs(ai->PAD);
                    if (check_if_actor_is_at_preset(ChrEntityp, pad_id))
                    {
    #ifdef ENABLE_LOG
                        osSyncPrintf("BOND IN ROOM\n");
    #endif
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
    #ifdef ENABLE_LOG
                        osSyncPrintf("bond not in room\n");
    #endif
                        Offset += sizeof(AiIFBondInRoomWithPadRecord);
                    }
                    break;
                }
                case AI_IFBondCollectedObject:
                {
                    AiIFBondCollectedObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord                  *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && bondinvHasPropInInv(obj->prop))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondCollectedObjectRecord);
                    }
                    break;
                }
                case AI_IFKeyDropped:
                {
                    AiIFKeyDroppedRecord *ai = AiListp + Offset;
                    if (weaponFindThrown(ai->KEY_ID))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFKeyDroppedRecord);
                    }
                    break;
                }
                case AI_IFItemIsAttachedToObject:
                {
                    AiIFItemIsAttachedToObjectRecord *ai   = AiListp + Offset;
                    ObjectRecord                     *obj  = objFindByTagId(ai->OBJECT_TAG);
                    bool                              pass = FALSE;
                    if (obj && obj->prop)
                    {
                        PropRecord *prop = obj->prop->child;
                        while (prop)
                        {
                            if (prop->type == PROP_TYPE_WEAPON)
                            {
                                WeaponObjRecord *weapon = prop->weapon;
                                if (weapon->weaponnum == ai->ITEM_NUM)
                                {
                                    pass = TRUE;
                                    break;
                                }
                            }
                            prop = prop->prev;
                        }
                    }
                    if (pass)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFItemIsAttachedToObjectRecord);
                    }
                    break;
                }
                case AI_IFBondHasItemEquipped:
                {
                    AiIFBondHasItemEquippedRecord *ai = AiListp + Offset;
                    if (ai->ITEM_NUM == getCurrentPlayerWeaponId(GUNRIGHT) || ai->ITEM_NUM == getCurrentPlayerWeaponId(GUNLEFT)) // order matters
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondHasItemEquippedRecord);
                    }
                    break;
                }
                case AI_IFObjectExists:
                {
                    AiIFObjectExistsRecord *ai  = AiListp + Offset;
                    ObjectRecord           *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectExistsRecord);
                    }
                    break;
                }
                case AI_IFObjectNotDestroyed:
                {
                    AiIFObjectNotDestroyedRecord *ai  = AiListp + Offset;
                    ObjectRecord                 *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && objIsHealthy(obj))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectNotDestroyedRecord);
                    }
                    break;
                }
                case AI_IFObjectWasActivated:
                {
                    AiIFObjectWasActivatedRecord *ai  = AiListp + Offset;
                    ObjectRecord                 *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && (obj->runtime_bitflags & RUNTIMEBITFLAG_ACTIVATED))
                    {
                        obj->runtime_bitflags &= ~RUNTIMEBITFLAG_ACTIVATED;
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectWasActivatedRecord);
                    }
                    break;
                }
                case AI_IFBondUsedGadgetOnObject:
                {
                    AiIFBondUsedGadgetOnObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord                     *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && (obj->state & PROPSTATE_ACTIVATED))
                    {
                        obj->state &= ~PROPSTATE_ACTIVATED;
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondUsedGadgetOnObjectRecord);
                    }
                    break;
                }
                case AI_ActivateObject:
                {
                    AiActivateObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord           *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        if (obj->prop->type == PROP_TYPE_DOOR)
                        {
                            doorActivateWrapper(obj->prop);
                        }
                        else if (obj->prop->type == PROP_TYPE_OBJ || obj->prop->type == PROP_TYPE_WEAPON)
                        {
                            propobjInteract(obj->prop);
                        }
                    }
                    Offset += sizeof(AiActivateObjectRecord);
                    break;
                }
                case AI_DestroyObject: // canonicly destroyobj
                {
                    AiDestroyObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord          *obj = objFindByTagId(ai->OBJECT_TAG);
    #ifdef ENABLE_LOG
                    osSyncPrintf("ai_destroyobj 1 : \n");
    #endif
                    if (obj && obj->prop)
                    {
                        if (!objGetDestroyedLevel(obj))
                        {
                            f32 damage = ((obj->damage - obj->maxdamage) + 1) / 250.0f;
                            /*
                            osSyncPrintf("ai_destroyobj 2 : (def->obj == PROP_ELVIS_SAUCER)\n");
                            osSyncPrintf("Elvis BOOM\n");
                            */
    #ifdef ENABLE_LOG
                            osSyncPrintf("ai_destroyobj 3 : adddamageobj\n");
    #endif

                            objApplyDamage(obj, damage, &obj->runtime_pos, 0x1D, -1);
                        }
                    }
                    Offset += sizeof(AiDestroyObjectRecord);
                    break;
                }
                case AI_DropObject:
                {
                    AiDropObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord       *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->prop->parent && obj->prop->parent->type == PROP_TYPE_CHR)
                    {
                        ChrRecord *chr = obj->prop->parent->chr;
                        propobjSetDropped(obj->prop, 2);
                        chr->hidden |= CHRHIDDEN_DROP_HELD_ITEMS;
                    }
                    Offset += sizeof(AiDropObjectRecord);
                    break;
                }
                case AI_ChrDropAllConcealedItems:
                {
                    AiChrDropAllConcealedItemsRecord *ai  = AiListp + Offset;
                    ChrRecord                        *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && chr->prop)
                    {
                        chrDropItems(chr);
                    }
                    Offset += sizeof(AiChrDropAllConcealedItemsRecord);
                    break;
                }
                case AI_ChrDropAllHeldItems:
                {
                    AiChrDropAllHeldItemsRecord *ai  = AiListp + Offset;
                    ChrRecord                   *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && chr->prop)
                    {
                        if (chr->weapons_held[GUNRIGHT])
                        {
                            propobjSetDropped(chr->weapons_held[GUNRIGHT], 1);
                            chr->hidden |= CHRHIDDEN_DROP_HELD_ITEMS;
                        }
                        if (chr->weapons_held[GUNLEFT])
                        {
                            propobjSetDropped(chr->weapons_held[GUNLEFT], 1);
                            chr->hidden |= CHRHIDDEN_DROP_HELD_ITEMS;
                        }
                    }
                    Offset += sizeof(AiChrDropAllHeldItemsRecord);
                    break;
                }
                case AI_BondCollectObject:
                {
                    AiBondCollectObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord              *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop)
                    {
                        TICKOP op = propPickupByPlayer(obj->prop, FALSE);
                        propExecuteTickOperation(obj->prop, op);
                    }
                    Offset += sizeof(AiBondCollectObjectRecord);
                    break;
                }
                case AI_ChrEquipObject:
                {
                    AiChrEquipObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord           *obj = objFindByTagId(ai->OBJECT_TAG);
                    ChrRecord              *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (obj && obj->prop && chr)
                    {
                        if (obj->prop->parent)
                        {
                            objDetach(obj->prop);
                        }
                        else
                        {
                            chrpropDeregisterRooms(obj->prop);
                            chrpropDelist(obj->prop);
                            chrpropDisable(obj->prop);
                        }
                        if (obj->type != PROPDEF_COLLECTABLE || !chrEquipWeapon(obj, chr))
                        {
                            chrpropReparent(obj->prop, chr->prop);
                        }
                    }
                    Offset += sizeof(AiChrEquipObjectRecord);
                    break;
                }
                case AI_MoveObject: // canonicly aiMoveObj
                {
                    AiMoveObjectRecord *ai  = AiListp + Offset;
                    ObjectRecord       *obj = objFindByTagId(ai->OBJECT_TAG);
                    volatile PadRecord *pad;
                    u16                 padnum = ntohs(ai->PAD);
                    Mtxf                matrix;

                    if (obj && obj->prop)
                    {
                        if (isNotBoundPad(padnum))
                        {
                            pad = &g_CurrentSetup.pads[padnum];
                        }
                        else
                        {
                            pad = (PadRecord *)&g_CurrentSetup.boundpads[getBoundPadNum(padnum)];
                        }
    #ifdef ENABLE_LOG
                        osSyncPrintf("aiMoveObj: moving object to pad %d\n", pad);
    #endif
                        matrix_4x4_set_basis_and_position_target(&matrix, 0, 0, 0, -pad->look.x, -pad->look.y, -pad->look.z, pad->up.x, pad->up.y, pad->up.z);

                        if (obj->model)
                        {
                            matrix_scalar_multiply(obj->model->scale, &matrix);
                        }
                        sub_GAME_7F04088C(obj, &pad->pos, &matrix, pad->stan, &pad->pos);
                        setupUpdateObjectRoomPosition(obj);
                    }
                    Offset += sizeof(AiMoveObjectRecord);
                    break;
                }
                case AI_DoorOpen:
                {
                    AiDoorOpenRecord *ai  = AiListp + Offset;
                    DoorRecord       *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->prop->type == PROP_TYPE_DOOR)
                    {
                        // DoorRecord *door = (DoorRecord *)obj;
                        doorActivate(obj, DOORSTATE_OPENING);
                    }
                    Offset += sizeof(AiDoorOpenRecord);
                    break;
                }
                case AI_DoorClose:
                {
                    AiDoorCloseRecord *ai  = AiListp + Offset;
                    DoorRecord        *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->prop->type == PROP_TYPE_DOOR)
                    {
                        // DoorRecord *door = (DoorRecord *)obj;
                        doorActivate(obj, DOORSTATE_CLOSING);
                    }
                    Offset += sizeof(AiDoorCloseRecord);
                    break;
                }
                case AI_IFDoorStateEqual:
                {
                    AiIFDoorStateEqualRecord *ai   = AiListp + Offset;
                    ObjectRecord             *obj  = objFindByTagId(ai->OBJECT_TAG);
                    bool                      pass = FALSE;
                    if (obj && obj->prop && obj->type == PROPDEF_DOOR)
                    {
                        DoorRecord *door = (DoorRecord *)obj;
                        if (door->openstate == DOORSTATE_STATIONARY)
                        {
                            if (door->openPosition <= 0)
                            {
                                pass = (ai->DOOR_STATE & AI_DOOR_STATE_CLOSED) != 0;
                            }
                            else
                            {
                                pass = (ai->DOOR_STATE & AI_DOOR_STATE_OPEN) != 0;
                            }
                        }
                        else if (door->openstate == DOORSTATE_OPENING || door->openstate == DOORSTATE_WAITING)
                        {
                            pass = (ai->DOOR_STATE & AI_DOOR_STATE_OPENING) != 0;
                        }
                        else if (door->openstate == DOORSTATE_CLOSING)
                        {
                            pass = (ai->DOOR_STATE & AI_DOOR_STATE_CLOSING) != 0;
                        }
                    }
                    if (pass)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFDoorStateEqualRecord);
                    }
                    break;
                }
                case AI_IFDoorHasBeenOpenedBefore:
                {
                    AiIFDoorHasBeenOpenedBeforeRecord *ai  = AiListp + Offset;
                    ObjectRecord                      *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->type == PROPDEF_DOOR && (obj->runtime_bitflags & RUNTIMEBITFLAG_BEENOPENED))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFDoorHasBeenOpenedBeforeRecord);
                    }
                    break;
                }
                case AI_DoorSetLock:
                {
                    AiDoorSetLockRecord *ai  = AiListp + Offset;
                    ObjectRecord        *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->prop->type == PROP_TYPE_DOOR)
                    {
                        DoorRecord *door = (DoorRecord *)obj;
                        u8          bits = ai->LOCK_FLAG;
                        door->keyflags   = door->keyflags | bits;
                    }
                    Offset += sizeof(AiDoorSetLockRecord);
                    break;
                }
                case AI_DoorUnsetLock:
                {
                    AiDoorUnsetLockRecord *ai  = AiListp + Offset;
                    ObjectRecord          *obj = objFindByTagId(ai->OBJECT_TAG);
                    if (obj && obj->prop && obj->prop->type == PROP_TYPE_DOOR)
                    {
                        DoorRecord *door = (DoorRecord *)obj;
                        u8          bits = ai->LOCK_FLAG;
                        door->keyflags &= ~bits;
                    }
                    Offset += sizeof(AiDoorUnsetLockRecord);
                    break;
                }
                case AI_IFDoorLockEqual:
                {
                    AiIFDoorLockEqualRecord *ai   = AiListp + Offset;
                    ObjectRecord            *obj  = objFindByTagId(ai->OBJECT_TAG);
                    bool                     pass = FALSE;
                    if (obj && obj->prop && obj->prop->type == PROP_TYPE_DOOR)
                    {
                        DoorRecord *door = (DoorRecord *)obj;
                        s32         bits = ai->LOCK_FLAG;
                        if ((door->keyflags & bits) == bits)
                        {
                            pass = TRUE;
                        }
                    }
                    if (pass)
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFDoorLockEqualRecord);
                    }
                    break;
                }
                case AI_IFObjectiveNumComplete:
                {
                    AiIFObjectiveNumCompleteRecord *ai = AiListp + Offset;
                    /*  additional PD code for dificulty filtering
                     == OBJECTIVE_COMPLETE && objectivelvlGetSelectedDifficultyBits(ai->val[0]) & (1 << lvlGetSelectedDifficulty()))  *
                    */
                    if (objectiveGetCount() > ai->OBJ_NUM && OBJECTIVESTATUS_COMPLETE == objectiveGetStatus_WEAK(ai->OBJ_NUM * 1, ai->OBJ_NUM))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFObjectiveNumCompleteRecord);
                    }
                    break;
                }
                case AI_TRYUnknown6e:
                {
                    AiTRYUnknown6eRecord *ai = AiListp + Offset;
                    if (check_2328_preset_set_with_method(ChrEntityp, ai->val))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYUnknown6eRecord);
                    }
                    break;
                }
                case AI_TRYUnknown6f:
                {
                    AiTRYUnknown6fRecord *ai = AiListp + Offset;
                    if (sub_GAME_7F033AAC(ChrEntityp, ai->val))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiTRYUnknown6fRecord);
                    }
                    break;
                }

                case AI_IFMyNumArghsLessThan:
                {
                    AiIFMyNumArghsLessThanRecord *ai = AiListp + Offset;
                    if (ai->val > chrGetNumArghs(ChrEntityp)) // order matter
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyNumArghsLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyNumArghsGreaterThan:
                {
                    AiIFMyNumArghsGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->val < chrGetNumArghs(ChrEntityp)) // order matter
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyNumArghsGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFMyNumCloseArghsLessThan:
                {
                    AiIFMyNumCloseArghsLessThanRecord *ai = AiListp + Offset;
                    if (ai->val > chrGetNumCloseArghs(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyNumCloseArghsLessThanRecord);
                    }
                    break;
                }
                case AI_IFMyNumCloseArghsGreaterThan:
                {
                    AiIFMyNumCloseArghsGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->val < chrGetNumCloseArghs(ChrEntityp))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMyNumCloseArghsGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFChrHealthLessThan:
                {
                    AiIFChrHealthLessThanRecord *ai    = AiListp + Offset;
                    f32                          value = (ai->HEALTH) * 0.1f;
                    ChrRecord                   *chr   = chrFindById(ChrEntityp, ai->CHR_NUM);

                    if (chr && ((chr->maxdamage - chr->damage) < value))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrHealthLessThanRecord);
                    }
                    break;
                }
                case AI_IFChrHealthGreaterThan:
                {
                    AiIFChrHealthGreaterThanRecord *ai    = AiListp + Offset;
                    f32                             value = (ai->HEALTH) * 0.1f;
                    ChrRecord                      *chr   = chrFindById(ChrEntityp, ai->CHR_NUM);

                    if (chr && ((chr->maxdamage - chr->damage) > value))
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrHealthGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFChrWasDamagedSinceLastCheck:
                {
                    AiIFChrWasDamagedSinceLastCheckRecord *ai  = AiListp + Offset;
                    ChrRecord                             *chr = chrFindById(ChrEntityp, ai->CHR_NUM);
                    if (chr && (chr->chrflags & CHRFLAG_WAS_DAMAGED))
                    {
                        chr->chrflags &= ~CHRFLAG_WAS_DAMAGED; // disable flag
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFChrWasDamagedSinceLastCheckRecord);
                    }
                    break;
                }
                case AI_IFBondHealthLessThan:
                {
                    AiIFBondHealthLessThanRecord *ai  = AiListp + Offset;
                    float                         val = (ai->HEALTH) / 255.0f;
                    if (val > currentPlayerGetHealth())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondHealthLessThanRecord);
                    }
                    break;
                }
                case AI_IFBondHealthGreaterThan:
                {
                    AiIFBondHealthGreaterThanRecord *ai  = AiListp + Offset;
                    float                            val = (ai->HEALTH) / 255.0f;
                    if (val < currentPlayerGetHealth())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFBondHealthGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFGameDifficultyLessThan:
                {
                    AiIFGameDifficultyLessThanRecord *ai = AiListp + Offset;
                    if (ai->DIFICULTY_ID > lvlGetSelectedDifficulty())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFGameDifficultyLessThanRecord);
                    }
                    break;
                }
                case AI_IFGameDifficultyGreaterThan:
                {
                    AiIFGameDifficultyGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->DIFICULTY_ID < lvlGetSelectedDifficulty())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFGameDifficultyGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFMissionTimeLessThan:
                {
                    AiIFMissionTimeLessThanRecord *ai     = AiListp + Offset;
                    f32                            target = ntohs(ai->SECONDS);
                    if (target > lvlGetCurrentMultiPlayerSec())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMissionTimeLessThanRecord);
                    }
                    break;
                }
                case AI_IFMissionTimeGreaterThan:
                {
                    AiIFMissionTimeGreaterThanRecord *ai     = AiListp + Offset;
                    f32                               target = ntohs(ai->SECONDS);
                    if (target < lvlGetCurrentMultiPlayerSec())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFMissionTimeGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFSystemPowerTimeLessThan:
                {
                    AiIFSystemPowerTimeLessThanRecord *ai     = AiListp + Offset;
                    f32                                target = ntohs(ai->MINUTES) * CHRAI_TICKRATE_F;
                    if (target > lvlGetCurrentMultiPlayerMin())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFSystemPowerTimeLessThanRecord);
                    }
                    break;
                }
                case AI_IFSystemPowerTimeGreaterThan:
                {
                    AiIFSystemPowerTimeGreaterThanRecord *ai     = AiListp + Offset;
                    f32                                   target = ntohs(ai->MINUTES) * CHRAI_TICKRATE_F;
                    if (target < lvlGetCurrentMultiPlayerMin())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFSystemPowerTimeGreaterThanRecord);
                    }
                    break;
                }
                case AI_IFLevelIdLessThan:
#endif /* bloque partido */
#if (!defined(USECMDBUILDER)) /* continuacion */
                {
                    AiIFLevelIdLessThanRecord *ai = AiListp + Offset;
                    if (ai->LEVEL_ID > bossGetStageNum())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFLevelIdLessThanRecord);
                    }
                    break;
                }
                case AI_IFLevelIdGreaterThan:
                {
                    AiIFLevelIdGreaterThanRecord *ai = AiListp + Offset;
                    if (ai->LEVEL_ID < bossGetStageNum())
                    {
                        Offset = chraiGoToLabel(AiListp, Offset, ai->GOTOLABEL);
                    }
                    else
                    {
                        Offset += sizeof(AiIFLevelIdGreaterThanRecord);
                    }
                    break;
                }
                case AI_SetMyMorale:
                {
                    AiSetMyMoraleRecord *ai = AiListp + Offset;
                    ChrEntityp->morale      = ai->val;
    #ifdef ENABLE_LOG
                    osSyncPrintf("MORALE IS NOW %d \n", ChrEntityp->morale);
    #endif
                    Offset += sizeof(AiSetMyMoraleRecord);
                    break;
                }
                case AI_AddToMyMorale:
                {
                    AiAddToMyMoraleRecord *ai = AiListp + Offset;
                    if (255 - ai->val < ChrEntityp->morale) // clamp to 255
                    {
                        ChrEntityp->morale = 255; // max
                    }
                    else
                    {
                        ChrEntityp->morale += ai->val;
                    }
    #ifdef ENABLE_LOG
                    osSyncPrintf("MORALE IS NOW %d \n", ChrEntityp->morale);
    #endif

                    Offset += sizeof(AiAddToMyMoraleRecord);
                    break;
                }
                case AI_SubtractFromMyMorale:
#endif /* bloque partido */
