
void doorActivate(DoorRecord *door, DOORSTATE State) //#MATCH
{
    DoorRecord *linkeddoor;
    DOORSTATE   LinkedState = State;

    if (door->flags2 & 0x40000000) //Close first door before opening second
    {
        if (State == DOORSTATE_OPENING)
        {
            LinkedState = DOORSTATE_CLOSING;
            if (door->openstate == DOORSTATE_STATIONARY)
            {
                State = DOORSTATE_WAITING;
            }
        }
    }

    doorSetOpenState(door, State);

    linkeddoor = door->linkedDoor;

    while (linkeddoor && linkeddoor != door)
    {
        doorSetOpenState(linkeddoor, LinkedState);
        linkeddoor = linkeddoor->linkedDoor;
    };
}


bool doorIsClosed(DoorRecord *door)
{
    return ((door->openstate == DOORSTATE_STATIONARY) || (door->openstate == DOORSTATE_WAITING)) && (door->openPosition <= 0.0f);
}

/*
* Address: 7F054A64
* Description: Computes the 2D bounding box for every room the prop is in
*              so it can be used for scissors. Returns true when the prop
*              has at least one room bounding box.
*/
s32 getPropCombinedRoomsBBox2D(PropRecord *prop, bbox2d *bbox)
{
    s32 room_ids[8];
    s32 *rooms;
    bool result = FALSE;
    s32 room_id;
    bbox2d bbox2;

    chraiGetPropRoomIds(prop, room_ids);
    rooms = room_ids;
    room_id = *rooms;

    while (room_id >= 0)
    {
        if (bgGet2dBboxByRoomId(room_id, &bbox2))
        {
            if (result)
            {
                if (bbox->min.x > bbox2.min.x)
                {
                    bbox->min.x = bbox2.min.x;
                }
                if (bbox->min.y > bbox2.min.y)
                {
                    bbox->min.y = bbox2.min.y;
                }
                if (bbox->max.x < bbox2.max.x)
                {
                    bbox->max.x = bbox2.max.x;
                }
                if (bbox->max.y < bbox2.max.y)
                {
                    bbox->max.y = bbox2.max.y;
                }
            }
            else
            {
                bbox->min.x = bbox2.min.x;
                bbox->min.y = bbox2.min.y;
                bbox->max.x = bbox2.max.x;
                bbox->max.y = bbox2.max.y;
            }
            result = TRUE;
        }
        rooms++;
        room_id = *rooms;
    }

    return result;
}


/**
 * Address 0x7F054B80.
*/
f32 chrobjFogVisRangeRelated(PropRecord *prop, f32 size)
{
    f32 ret;
#if defined(LEFTOVERDEBUG)
    struct NearFogRecord *nfd;
#else
    struct NearFogRecordF *nfd;
#endif
    f32 temp_f12;

    ret = 1.0f;
    nfd = fogGetNearFogValuesP();

    if ((nfd != NULL) && (nfd->MaxObfuscationRange < prop->zDepth))
    {
        temp_f12 = getPlayer_c_lodscalez();
        temp_f12 = ((((prop->zDepth - nfd->MaxObfuscationRange) * 100.0f) / size) + nfd->MaxObfuscationRange) * temp_f12;

        if (nfd->MaxVisRange <= temp_f12)
        {
            ret = 0.0f; //im invisible
        }
        else
        {
            if (nfd->NearFog < temp_f12)
            {
                ret = (nfd->MaxVisRange - temp_f12) / (nfd->MaxVisRange - nfd->NearFog);// power of fog (0 - 1 ) where 0 is full fog, and 1 is no fog
            }
        }
    }

    return ret;
}


bool sub_GAME_7F054C58(coord3d *coord, f32 arg1)
{
    bool result = TRUE;
    coord3d *ptr = (coord3d*)fogGetNearFogValuesP();
    coord3d tmp;
    f32 sp20;

    if (ptr != NULL)
    {
        coord3d *campos = bondviewGetCurrentPlayersPosition();
        Mtxf *mtx = camGetWorldToScreenMtxf();

        tmp.x = coord->x - campos->x;
        tmp.y = coord->y - campos->y;
        tmp.z = coord->z - campos->z;

        sp20 = tmp.f[0] * mtx->m[0][0] + tmp.f[1] * mtx->m[0][1] + tmp.f[2] * mtx->m[0][2];

        if (sp20 > ptr->z)
        {
            f32 scalez = getPlayer_c_lodscalez();
            sp20 = ((sp20 - ptr->z) * 100 / arg1 + ptr->z) * scalez;

            if (sp20 >= ptr->y)
            {
                result = FALSE;
            }
        }
    }

    return result;
}


/**
 * Address: 7F054D6C
 */
bool posIsOnScreen(PropRecord *prop, coord3d *pos, f32 arg2, bool arg3)
{
    s32 room_ids[8];
    s32 *rooms;
    s32 roomnum;
    bool result;
    bbox2d bbox;

    result = FALSE;
    chraiGetPropRoomIds(prop, room_ids);
    rooms = room_ids;
    roomnum = *rooms;

    while (roomnum >= 0)
    {
        if (getROOMID_isRendered(roomnum) != 0)
        {
            if (fogPositionIsVisibleThroughFog(pos, arg2) && (!arg3 || sub_GAME_7F054C58(pos, arg2)))
            {
                if (getPropCombinedRoomsBBox2D(prop, &bbox) != 0)
                {
                    result = camIsPosInScreenBox(pos, arg2, &bbox);
                }
                else
                {
                    result = camIsPosInScreen(pos, arg2);
                }

                if (result)
                {
                    coord3d *campos = bondviewGetCurrentPlayersPosition();
                    f32 xdiff = pos->x - campos->x;
                    f32 ydiff = pos->y - campos->y;
                    f32 zdiff = pos->z - campos->z;

                    if (xdiff * xdiff + ydiff * ydiff + zdiff * zdiff > 32000 * 32000)
                    {
                        result = FALSE;
                    }
                }
            }

            break;
        }

        rooms++;
        roomnum = *rooms;
        result = FALSE;
    }

    return result;
}


/**
* Loaded to 7F054EA8.
*/
s32 updateDoorDisplacement(DoorRecord* door)
{
    int isMoving = 0;

    if (door->openstate == DOORSTATE_OPENING)
    {
        chrobjApplySpeed(&door->openPosition, door->maxFrac, &door->speed, door->accel, door->decel, door->maxSpeed);

        if (door->maxFrac <= door->openPosition)
        {
            door->openPosition = door->maxFrac;
        }
        else
        {
            if (door->openPosition <= 0.0f)
            {
                door->openPosition = 0.0f;
            }
        }

        isMoving = 1;
    }
    else if (door->openstate == DOORSTATE_CLOSING)
    {
        chrobjApplySpeed(&door->openPosition, 0.0f, &door->speed, door->accel, door->decel, door->maxSpeed);

        if (door->maxFrac <= door->openPosition)
        {
            door->openPosition = door->maxFrac;
        }
        else
        {
            if (door->openPosition <= 0.0f)
            {
                door->openPosition = 0.0f;
            }
        }

        isMoving = 1;
    }

    return isMoving;
}



/**
 * NTSC address 0x7F054FB4.
*/
void door7F054FB4(DoorRecord *door)
{
    Model *temp_a0;
    ModelNode *temp_a1;
    s32 var_s4;
    DoorRecord *var_s1;
    s32 var_s5;
    s32 var_a0;

    struct ModelRoData_DisplayList_CollisionRecord *temp_s0;
    struct ModelRwData_DisplayList_CollisionRecord *temp_v0_3;

    var_s4 = 0;
    var_s5 = 1;

    var_s1 = door;
    while (var_s1 != NULL)
    {
        var_s1->lastcalc60f = var_s1->openPosition;
        if (updateDoorDisplacement(var_s1) != 0)
        {
            var_s4 = 1;
        }

        var_s1 = var_s1->linkedDoor;

        if (var_s1 == door)
        {
            break;
        }
    }

    var_s1 = door;
    if ((var_s4 != 0))
    {
        while (var_s1 != NULL)
        {
            doorUpdateBbox(var_s1);
            var_s5 = sub_GAME_7F0448A8(var_s1->prop);

            if (var_s5 == 0)
            {
                break;
            }

            var_s1 = var_s1->linkedDoor;

            if (var_s1 == door)
            {
                break;
            }
        }
    }

    var_s1 = door;
    while (var_s1 != NULL)
    {
        if (var_s4)
        {
            if (var_s5 != 0)
            {
                if (var_s1->openstate == DOORSTATE_OPENING)
                {
                    if (var_s1->maxFrac <= var_s1->openPosition)
                    {
                        var_s1->openstate = DOORSTATE_STATIONARY;
                        var_s1->speed = 0.0f;
                        var_s1->openedTime = (u32) g_GlobalTimer;

                        doorFinishOpen(var_s1);
                    }
                }
                else if ((var_s1->openstate == DOORSTATE_CLOSING) && (var_s1->openPosition <= 0.0f))
                {
                    var_s1->openstate = DOORSTATE_STATIONARY;
                    var_s1->speed = 0.0f;
                    var_s1->openedTime = 0;

                    doorFinishClose(var_s1);
                }

                sub_GAME_7F0402B4(var_s1->prop, &var_s1->nextcol);
            }
            else
            {
                var_s1->speed = 0.0f;
                var_s1->openPosition = var_s1->lastcalc60f;

                doorUpdateBbox(var_s1);
            }

            doorBuildClippedVertices(var_s1);
        }
        /* Una puerta que no se pudo colocar no tiene modelo cuyos vertices recortar. */
        else if  ((var_s1->doorFlags & DOORFLAG_CLIP_TO_BBOX) && var_s1->model != NULL)
        {
            temp_a0 = var_s1->model;
            temp_a1 = temp_a0->obj->RootNode->Child->Child;
            temp_s0 = (struct ModelRoData_DisplayList_CollisionRecord *)temp_a1->Data;
            temp_v0_3 = (struct ModelRwData_DisplayList_CollisionRecord*)modelGetNodeRwData(temp_a0, temp_a1);

            if (temp_v0_3->Vertices != var_s1->unkcc)
            {
                for (var_a0 = 0; var_a0 < temp_s0->numVertices; var_a0++)
                {
                    // struct copy
                    var_s1->unkcc[var_a0] = temp_v0_3->Vertices[var_a0];
                }
            }

            temp_v0_3->Vertices = var_s1->unkcc;
        }

        var_s1->lastcalc60i = g_GlobalTimer;

        var_s1 = var_s1->linkedDoor;

        if (var_s1 == door)
        {
            break;
        }
    }
}


// PD: door0f08f604
void door7F05522C(DoorRecord *door, f32 *arg1, f32 *arg2, s32 altcoordsystem)
{
    f32 anglediff;
    PropRecord *playerprop;
    BoundPadRecord *pad;
    coord3d backImpactPuffCount;
    coord3d normal;
    f32 xmin;
    f32 xmax;
    coord3d playerpos;
    f32 angle2;
    f32 cosine;
    f32 sine;
    f32 angle;
    f32 y1;
    f32 x1;
    f32 playerangle;
    f32 anglediff2;
    f32 scale;
    f32 xbound;

    pad = &g_CurrentSetup.boundpads[door->pad];
    playerprop = getCurrentPlayerProp();

    if (1) { scale = 1.0f; }
    playerpos.f[0] = (((g_CurrentPlayer->field_488.theta_transform.x * 30.0f) * scale) * 0.75f) + playerprop->pos.x;
    playerpos.f[1] = playerprop->pos.y;
    playerpos.f[2] = (((g_CurrentPlayer->field_488.theta_transform.z * 30.0f) * scale) * 0.75f) + playerprop->pos.z;

    if (altcoordsystem != 0)
    {
        xmin = pad->bbox.xmin;
        xmax = pad->bbox.xmax;
        normal.f[0] = (pad->up.y * pad->look.z) - (pad->look.y * pad->up.z);
        normal.f[1] = (pad->up.z * pad->look.x) - (pad->look.z * pad->up.x);
        normal.f[2] = (pad->up.x * pad->look.y) - (pad->look.x * pad->up.y);
    }
    else
    {
        xmin = pad->bbox.ymin;
        xmax = pad->bbox.ymax;
        normal.f[0] = pad->up.x;
        normal.f[1] = pad->up.y;
        normal.f[2] = pad->up.z;
    }

    x1 = (pad->pos.x + (normal.x * xmin)) - playerpos.x;
    y1 = (pad->pos.z + (normal.z * xmin)) - playerpos.z;
    angle = atan2f(x1, y1);

    playerangle = bondviewGetPlayerYawRadians();
    anglediff = angle - playerangle;

    scale = (angle - playerangle) + M_TAU_F;
    if (angle < playerangle)
    {
        anglediff = scale;
    }

    if (anglediff > M_PI_F)
    {
        anglediff = anglediff - M_TAU_F;
    }

    if (door->doorType == DOORTYPE_SWINGING)
    {
        angle2 = (door->openPosition * M_TAU_F) / 360.0f;

        if (door->flags & 0x20000000)
        {
            angle2 = M_TAU_F - angle2;
        }

        cosine = cosf(angle2);
        sine = sinf(angle2);

        xbound = xmax - xmin;
        x1 = ((pad->pos.x + (normal.x * xmin)) + (xbound * ((normal.x * cosine) + (normal.z * sine)))) - playerpos.x;
        y1 = ((pad->pos.z + (normal.z * xmin)) + (xbound * (((-normal.x) * sine) + (normal.z * cosine)))) - playerpos.z;

        angle = atan2f(x1, y1);
        playerangle = bondviewGetPlayerYawRadians();

        anglediff2 = angle - playerangle;
        if (angle < playerangle)
        {
            anglediff2 += M_TAU_F;
        }
        if (anglediff2 > M_PI_F)
        {
            anglediff2 -= M_TAU_F;
        }
    }
    else
    {
        x1 = (pad->pos.x + (normal.x * xmax)) - playerpos.x;
        y1 = (pad->pos.z + (normal.z * xmax)) - playerpos.z;

        angle = atan2f(x1, y1);
        playerangle = bondviewGetPlayerYawRadians();

        anglediff2 = angle - playerangle;

        if (normal.x);
        if (xmax);

        if (angle < playerangle)
        {
            anglediff2 += M_TAU_F;
        }

        if (anglediff2 > M_PI_F)
        {
            anglediff2 -= M_TAU_F;
        }
    }

    if (anglediff < anglediff2)
    {
        *arg1 = anglediff;
        *arg2 = anglediff2;
    }
    else
    {
        *arg1 = anglediff2;
        *arg2 = anglediff;
    }
}


// PD: func0f08f968
bool door7F0555F8(DoorRecord *door, bool altcoordsystem)
{
    bool checkmore;
    f32 sp50;
    f32 sp4c;
    DoorRecord *sibling;
    f32 limit;
    f32 sp40;
    f32 sp3c;

    checkmore = TRUE;
    limit = 0.34906587f;

    if (g_InteractProp == NULL)
    {
        door7F05522C(door, &sp50, &sp4c, altcoordsystem);

        if ((sp50 >= -limit) && (sp50 <= limit) && (sp4c >= -limit) && (sp4c <= limit))
        {
            g_InteractProp = door->prop;
            checkmore = FALSE;
        }
        else
        {
            sibling = door->linkedDoor;

            while (sibling != NULL && sibling != door && (sp50 >= 0.0f || sp4c < 0.0f))
            {
                door7F05522C(sibling, &sp40, &sp3c, altcoordsystem);

                if ((sp50 > 0.0f) && (sp40 < sp50))
                {
                    sp50 = sp40;
                }

                if ((sp4c < 0.0f) && (sp4c < sp3c))
                {
                    sp4c = sp3c;
                }

                sibling = sibling->linkedDoor;
            }

            if ((sp4c - sp50) < M_PI_F && (sp50 < 0.0f) && (sp4c > 0.0f))
            {
                g_InteractProp = door->prop;
                checkmore = FALSE;
            }
        }
    }

    return checkmore;
}


bool doorTestForInteract(PropRecord *prop)
{
	bool checkmore;
	DoorRecord *door;
    bool maybe;
    PropRecord *playerprop;
    f32 xdiff;
    f32 ydiff;
    f32 zdiff;
    BoundPadRecord *boundpads;
    u8 rooms1[32];
    u8 rooms2[32];
    s32 unused[2];

    checkmore = TRUE;
    door = prop->door;

	if ((door->flags & PROPFLAG_CANNOT_ACTIVATE) == 0
			&& door->maxFrac > 0
			&& (prop->flags & PROPFLAG_ONSCREEN))
    {
		maybe = FALSE;
		playerprop = getCurrentPlayerProp();

		xdiff = door->runtime_pos.x - playerprop->pos.x;
		ydiff = door->runtime_pos.y - playerprop->pos.y;
		zdiff = door->runtime_pos.z - playerprop->pos.z;

		if (xdiff * xdiff + zdiff * zdiff < 40000.0f && ydiff < 200.0f && ydiff > -200.0f)
        {
			maybe = TRUE;
		}
        else
        {
            chraiGetPropRoomIds(prop, (s32*)rooms1);
            chraiGetPropRoomIds(playerprop, (s32*)rooms2);
            if (sub_GAME_7F03DB70((s32*)rooms1, (s32*)rooms2) != 0)
            {
                boundpads = &g_CurrentSetup.boundpads[door->pad];
                if (chrpropTestPointInPaddedBoundPad(&playerprop->pos, 150.0f, boundpads))
                {
                    maybe = TRUE;
                }
            }
		}

		if (maybe)
        {
            checkmore = door7F0555F8(door, FALSE);

            if (checkmore && (door->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM))
            {
                checkmore = door7F0555F8(door, TRUE);
            }
		}
	}

	return checkmore;
}


void doorActivateWrapper(PropRecord *prop) //#MATCH
{
    DoorRecord *door = prop->door;

    if ((door->openstate == DOORSTATE_OPENING) || (door->openstate == DOORSTATE_WAITING))
    {
        doorActivate(door, DOORSTATE_CLOSING);
    }
    else if (door->openstate == DOORSTATE_CLOSING)
    {
        doorActivate(door, DOORSTATE_OPENING);
    }
    else if (door->openstate == DOORSTATE_STATIONARY)
    {
        if (door->openPosition > 0.5f)
        {
            doorActivate(door, DOORSTATE_CLOSING);
        }
        else
        {
            doorActivate(door, DOORSTATE_OPENING);
        }
    }
    door->runtime_bitflags |= RUNTIMEBITFLAG_ACTIVATED;
    door->flags2 &= ~8;
    sub_GAME_7F03E6A0(prop);
}


bool posIsInFrontOfDoor(PropRecord *prop, DoorRecord *door)
{
    BoundPadRecord *pad;
    coord3d diff;
    coord3d normal;
    f32 dot;
    f32 side;

    pad = &g_CurrentSetup.boundpads[((ObjectRecord *) door)->pad];

    normal.f[0] = (pad->up.y * pad->look.z) - (pad->look.y * pad->up.z);
    normal.f[1] = (pad->up.z * pad->look.x) - (pad->look.z * pad->up.x);
    normal.f[2] = (pad->up.x * pad->look.y) - (pad->look.x * pad->up.y);

    diff.x = prop->pos.x - pad->pos.x;
    diff.y = prop->pos.y - pad->pos.y;
    diff.z = prop->pos.z - pad->pos.z;

    dot = (side = ((diff.x * normal.f[0]) + (diff.y * normal.f[1])) + (diff.z * normal.f[2]));

    if (door->doorFlags & DOORFLAG_FLIP)
    {
        side = -dot;
    }

    if (side < 0.0f)
    {
        return FALSE;
    }
    else if (side > 0.0f)
    {
        return TRUE;
    }
    else
    {
        return TRUE;
    }
}


void doorsChooseSwingDirection(PropRecord *chrprop, DoorRecord *door)
{
    if ((door->flags & PROPFLAG_DOOR_TWOWAY) && door->openstate == PROPSTATE_NONE && door->openPosition == 0.0f)
    {
        bool infront = posIsInFrontOfDoor(chrprop, door);
        u32 wantflag = 0;

        if ((door->doorFlags & DOORFLAG_FLIP) == 0)
        {
            if (!infront)
            {
                wantflag = PROPFLAG_DOOR_OPENTOFRONT;
            }
        }
        else
        {
            if (infront)
            {
                wantflag = PROPFLAG_DOOR_OPENTOFRONT;
            }
        }

        // If flags are different
        if ((s32)((door->flags ^ wantflag) << 2) < 0)
        {
            // Toggle direction on door and siblings
            DoorRecord *sibling = door;

            do
            {
                sibling->flags ^= PROPFLAG_DOOR_OPENTOFRONT;
                sibling = sibling->linkedDoor;
            } while (sibling && sibling != door);
        }
    }
}


TICKOP propdoorInteract(PropRecord* doorprop)
{
    s32 unused;
    s32 sp28;
    PropRecord* playerprop;
    DoorRecord* door;
    textoverride* txt;

    door = doorprop->door;
    sp28 = 0;
    playerprop = getCurrentPlayerProp();

    if (door->keyflags == 0)
    {
        sp28 = 1;
    }
    else if (bondinvCheckHasKeyFlags(door->keyflags) != 0)
    {
        sp28 = 1;
    }
    else if (posIsInFrontOfDoor(playerprop, door) != 0)
    {
        if ((door->flags2 & PROPFLAG2_10000000) && !(door->flags2 & PROPFLAG2_08000000))
        {
            sp28 = 1;
        }
    }
    else if (!(door->flags2 & PROPFLAG2_10000000) && (door->flags2 & PROPFLAG2_08000000))
    {
        sp28 = 1;
    }

    if (doorIsPadlockFree(door) == 0)
    {
        sp28 = 0;
    }

    if (sp28 != 0)
    {
        doorsChooseSwingDirection(playerprop, door);
        doorActivateWrapper(doorprop);
    }
    else if ((door->openstate == DOORSTATE_STATIONARY) && (door->openPosition < 0.5f))
    {
        if (!(door->flags2 & PROPFLAG2_00000004))
        {
            txt = bondinvGetTextbyObj((ObjectRecord*)door);
            if ((txt != NULL) && (txt->pickuptext != 0))
            {
#ifdef VERSION_US
                hudmsgBottomShow(langGet((s32) txt->pickuptext));
#else
                jp_hudmsgBottomShow(langGet((s32) txt->pickuptext));
#endif
            }
            else
            {
#ifdef VERSION_US
                hudmsgBottomShow(langGet(0xA440));
#else
                jp_hudmsgBottomShow(langGet(0xA440));
#endif
            }
        }
        door->runtime_bitflags |= RUNTIMEBITFLAG_ACTIVATED;
        door->flags2 |= PROPFLAG2_00000008;
        #ifdef XBLA
        //part of showing key marker
            if ((door->keyflags) && (get_current_difficulty() == DIFFICULTY_AGENT)) {
                Function_822881F8(door->keyflags);
            }
        #endif
    }

    return TICKOP_NONE;
}


void alarmActivate(void)
{
    if (alarm_timer < 1) {
        alarm_timer = 1;
    }
    return;
}


void deactivate_alarm_sound_effect(void)
{
    if ((ptr_alarm_sfx != 0) && (sndGetPlayingState(ptr_alarm_sfx) != AL_STOPPED)) {
        sndDeactivate(ptr_alarm_sfx);
    }
    return;
}


void alarmDeactivate(void)
{
  alarm_timer = 0;
  deactivate_alarm_sound_effect();
  return;
}


bool alarmIsActive(void)
{
  return (0 < alarm_timer);
}


void init_trigger_toxic_gas_effect(coord3d *source) //#MATCH
{
    activate_gas_sound_timer = TRUE;
    gasLeakTimer               = 0.0f;
    gasLeakSource.x             = source->x;
    gasLeakSource.y             = source->y;
    gasLeakSource.z             = source->z;
    if (bossGetStageNum() == LEVELID_EGYPT)
    {
        gasTimeToFullOpacity = 120.0f;
        gasDoesDamageFlag = FALSE;
        return;
    }
    gasTimeToFullOpacity = 3600.0f;
    gasDoesDamageFlag = TRUE;
}


void check_deactivate_gas_sound(void)
{
    if ((ptr_gas_sound != NULL) && (sndGetPlayingState(ptr_gas_sound) != AL_STOPPED)) {
        sndDeactivate(ptr_gas_sound);
    }
    return;
}


bool check_if_toxic_gas_activated() //#MATCH
{
    return (toxic_gas_sound_timer > 0);
}


void handle_gas_damage(void)
{
    if (activate_gas_sound_timer != 0)
    {
        toxic_gas_sound_timer += g_GlobalTimerDelta;
        if (gasTimeToFullOpacity <= toxic_gas_sound_timer)
        {
            toxic_gas_sound_timer = gasTimeToFullOpacity;
            activate_gas_sound_timer = 0;
        }
    }

    if (toxic_gas_sound_timer > 0.0f && g_PlayerInvincible == FALSE)
    {
        fogSwitchToSolosky2(toxic_gas_sound_timer / gasTimeToFullOpacity);

        if (gasDoesDamageFlag == 0) { return; }

#ifdef VERSION_EU
        if (D_80030ADC < (g_GlobalTimer - 0xBB))
#else
        if (D_80030ADC < (g_GlobalTimer - 0xE1))
#endif
        {
            D_80030ADC = g_GlobalTimer;
            if (toxic_gas_sound_timer >= 600.0f)
            {
                sndPlaySfx((struct ALBankAlt_s* ) g_musicSfxBufferPtr, COUGH_SFX, NULL);
            }
            if (toxic_gas_sound_timer >= 1800.0f)
            {
                record_damage_kills(0.125f, 0.0f, 0.0f, -1, 0);
            }
        }

        if (gasLeakTimer < gasTimeToFullOpacity)
        {
            gasLeakTimer = gasLeakTimer + g_GlobalTimerDelta;
            if ((ptr_gas_sound == NULL) && (lvlGetControlsLockedFlag() == 0))
            {
                sndPlaySfx((struct ALBankAlt_s* ) g_musicSfxBufferPtr, GAS_HISS_SFX, (ALSoundState* ) &ptr_gas_sound);
            }
            if (ptr_gas_sound != NULL)
            {
                chrobjSndCreatePostEventDefault(ptr_gas_sound, &gasLeakSource);
            }
        }
        else
        {
            if ((ptr_gas_sound != NULL) && (sndGetPlayingState(ptr_gas_sound) != 0))
            {
                sndDeactivate(ptr_gas_sound);
            }
        }
    }
}


void countdownTimerSetVisible(int clocklockbits, bool unset)
{
    if (unset)
    {
        clock_drawn_flag &= ~clocklockbits;
        return;
    }
    clock_drawn_flag |= clocklockbits;
}

bool is_clock_drawn_onscreen(void)
{
    return clock_drawn_flag == FALSE;
}

void countdownTimerSetValue(f32 time)
{
    clock_time = time;
}

f32 countdownTimerGetValue(void)
{
    return clock_time;
}

void countdownTimerSetRunning(bool enable)
{
    clock_enable = enable;
}

bool countdownTimerIsRunning(void)
{
    return clock_enable;
}

void if_enabled_reset_clock(void)
{
    if (clock_enable != 0) {
        clock_time = clock_time - g_GlobalTimerDelta;
    }
}

const char D_80052A44[] = ":\n";
