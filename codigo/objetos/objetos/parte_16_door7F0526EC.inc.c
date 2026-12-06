
/**
 * US address 7F0526EC.
*/
void door7F0526EC(DoorRecord *door, Mtxf *rhs)
{
    Mtxf lhs;
    struct coord3d sp54;
    struct coord3d sp48;
    BoundPadRecord* temp_v0_2;
    struct coord3d sp38;
    struct coord3d sp2C;

    if ((door->doorType == DOORTYPE_SWINGING) || (door->doorType == DOORTYPE_AZTECCHAIR))
    {
        temp_v0_2 = &g_CurrentSetup.boundpads[door->pad];

        sp38.f[0] = (temp_v0_2->up.f[1] * temp_v0_2->look.f[2]) - (temp_v0_2->up.f[2] * temp_v0_2->look.f[1]); // cross product
        sp38.f[1] = (temp_v0_2->up.f[2] * temp_v0_2->look.f[0]) - (temp_v0_2->up.f[0] * temp_v0_2->look.f[2]); // cross product
        sp38.f[2] = (temp_v0_2->up.f[0] * temp_v0_2->look.f[1]) - (temp_v0_2->up.f[1] * temp_v0_2->look.f[0]); // cross product

        sp54.f[0] = temp_v0_2->pos.f[0] + (temp_v0_2->up.f[0] * temp_v0_2->bbox.ymin);
        sp54.f[1] = temp_v0_2->pos.f[1] + (temp_v0_2->up.f[1] * temp_v0_2->bbox.ymin);
        sp54.f[2] = temp_v0_2->pos.f[2] + (temp_v0_2->up.f[2] * temp_v0_2->bbox.ymin);

        if (door->doorType == DOORTYPE_AZTECCHAIR)
        {
            sp54.f[0] += sp38.f[0] * temp_v0_2->bbox.xmax;
            sp54.f[1] += sp38.f[1] * temp_v0_2->bbox.xmax;
            sp54.f[2] += sp38.f[2] * temp_v0_2->bbox.xmax;
        }
        else if (door->flags & PROPFLAG_DOOR_OPENTOFRONT)
        {
            sp54.f[0] += sp38.f[0] * temp_v0_2->bbox.xmax;
            sp54.f[1] += sp38.f[1] * temp_v0_2->bbox.xmax;
            sp54.f[2] += sp38.f[2] * temp_v0_2->bbox.xmax;
        }
        else
        {
            sp54.f[0] += sp38.f[0] * temp_v0_2->bbox.xmin;
            sp54.f[1] += sp38.f[1] * temp_v0_2->bbox.xmin;
            sp54.f[2] += sp38.f[2] * temp_v0_2->bbox.xmin;
        }

        sp48.f[0] = door->runtime_pos.f[0] - sp54.f[0];
        sp48.f[1] = door->runtime_pos.f[1] - sp54.f[1];
        sp48.f[2] = door->runtime_pos.f[2] - sp54.f[2];

        matrix_4x4_copy(&door->mtx, rhs);
        matrix_4x4_set_identity_and_position(&sp48, &lhs);
        matrix_4x4_multiply_in_place(&lhs, rhs);

        if (door->doorType == DOORTYPE_AZTECCHAIR)
        {
            if (door->flags & PROPFLAG_DOOR_OPENTOFRONT)
            {
                matrix_4x4_set_rotation_around_z(M_TAU_F - ((door->openPosition * M_TAU_F) / 360.0f), &lhs);
            }
            else
            {
                matrix_4x4_set_rotation_around_z((door->openPosition * M_TAU_F) / 360.0f, &lhs);
            }
        }
        else if (door->flags & PROPFLAG_DOOR_OPENTOFRONT)
        {
            matrix_4x4_set_rotation_around_y(M_TAU_F - ((door->openPosition * M_TAU_F) / 360.0f), &lhs);
        }
        else
        {
            matrix_4x4_set_rotation_around_y((door->openPosition * M_TAU_F) / 360.0f, &lhs);
        }

        matrix_4x4_multiply_in_place(&lhs, rhs);
        matrix_4x4_set_identity_and_position(&sp54, &lhs);
        matrix_4x4_multiply_in_place(&lhs, rhs);
    }
    else if ((door->doorType == DOORTYPE_EYE) || (door->doorType == DOORTYPE_IRIS))
    {
        matrix_4x4_copy(&door->mtx, rhs);
        matrix_4x4_set_position(&door->runtime_pos, rhs);
    }
    else
    {
        sp2C.f[0] = (door->frac * door->openPosition) + door->runtime_pos.x;
        sp2C.f[1] = (door->unkac * door->openPosition) + door->runtime_pos.y;
        sp2C.f[2] = (door->unkb0 * door->openPosition) + door->runtime_pos.z;

        matrix_4x4_copy(&door->mtx, rhs);
        matrix_4x4_set_position(&sp2C, rhs);
    }

    if (door->doorFlags & DOORFLAG_FLIP)
    {
        matrix_column_3_scalar_multiply_2(-1.0f, rhs);
    }
}



/**
 * NTSC address 0x7F052B00.
*/
void doorUpdateBbox(DoorRecord *door)
{
    struct ModelRoData_BoundingBoxRecord *door_bb;
    Mtxf sp2C;

    door_bb = (struct ModelRoData_BoundingBoxRecord *)door->model->obj->RootNode->Child->Data;

    // struct copy
    door->bbox = *door_bb;

    // Resize the door's bounding box.
    if (door->doorFlags & DOORFLAG_CLIP_TO_BBOX)
    {
        if (door->doorType == DOORTYPE_VERTICAL)
        {
            door->bbox.Bounds.ymax = door_bb->Bounds.ymax + (door_bb->Bounds.ymin - door_bb->Bounds.ymax) * door->openPosition;
        }
        else
        {
            door->bbox.Bounds.xmin = door_bb->Bounds.xmin + (door_bb->Bounds.xmax - door_bb->Bounds.xmin) * door->openPosition;
        }
    }

    if (door->perimFrac <= door->openPosition)
    {
        door->ptr_allocated_collisiondata_block->edges = 0;

        return;
    }

    door7F0526EC(door, &sp2C);
    sub_GAME_7F03F540(&door->bbox, &sp2C, &door->ptr_allocated_collisiondata_block->polygon, door->ptr_allocated_collisiondata_block);

    if (door->doorType == DOORTYPE_VERTICAL)
    {
        door->ptr_allocated_collisiondata_block->bottom = door->runtime_pos.f[1] + chrpropSumMatrixPosY(&door->bbox, &sp2C);
    }
    else if (door->doorType == DOORTYPE_FALLAWAY)
    {
        door->ptr_allocated_collisiondata_block->bottom = door->runtime_pos.f[1] - 10000.0f;
    }
    else
    {
        door->ptr_allocated_collisiondata_block->bottom = sp2C.m[3][1] + chrpropSumMatrixPosY(&door->bbox, &sp2C);

        if (door->doorFlags & DOORFLAG_EXTENDEDY)
        {
            door->ptr_allocated_collisiondata_block->bottom -= 1000.0f;
        }
    }

    if (((door->doorType == DOORTYPE_EYE) && (0 < door->openPosition - (0.4f * door->maxFrac)))
        || ((door->doorType == DOORTYPE_IRIS) && (0 < door->openPosition - (0.4f * door->maxFrac)))
        )
    {

        door->ptr_allocated_collisiondata_block->top = door->ptr_allocated_collisiondata_block->bottom + 50.0f;
    }
    else if (door->doorType == DOORTYPE_FALLAWAY)
    {
        door->ptr_allocated_collisiondata_block->top = door->runtime_pos.f[1] + 1000.0f;
    }
    else
    {
        door->ptr_allocated_collisiondata_block->top = sp2C.m[3][1] + chrpropSumMatrixNegY(&door->bbox, &sp2C);

        if (door->doorFlags & DOORFLAG_EXTENDEDY)
        {
            door->ptr_allocated_collisiondata_block->top += 1000.0f;
        }
    }

}


/**
 * Address: 7F052D8C
 * 
 * This function physically resizes sliding doors with DOORFLAG_CLIP_TO_BBOX as they move.
 * When the door is opening, it shrinks. When the door is closing, it expands.
 * This prevents z-fighting if the door's face is parallel with the suface it's sliding into.
 * Examples include the brown security doors in Facility and the sliding stone doors in Egyptian and Temple.
 */
void doorBuildClippedVertices(DoorRecord *inDoor)
{
    Model *mdl;
    ModelNode *mdlDLCNode;
    struct ModelRoData_DisplayList_CollisionRecord *src;
    DoorRecord *door;
    s32 k;
    s16 cutoff;
    s32 i;
    s32 j;
    Vertex *cur;
    Vertex *n1;
    Vertex *n2;
    Vertex *n3;
    Vertex *dcur;
    Vertex *d1;
    Vertex *d2;
    Vertex *d3;

    if (inDoor->doorFlags & DOORFLAG_CLIP_TO_BBOX)
    {
        door = inDoor;
        mdl = inDoor->model;
        mdlDLCNode = mdl->obj->RootNode->Child->Child;
        src = (struct ModelRoData_DisplayList_CollisionRecord *)mdlDLCNode->Data;
        inDoor = (DoorRecord *)modelGetNodeRwData(mdl, mdlDLCNode);

        if (door->doorType == DOORTYPE_VERTICAL)
        {
            cutoff = door->bbox.Bounds.ymax + 0.5f;
        }
        else
        {
            cutoff = door->bbox.Bounds.xmin + 0.5f;
        }

        ((struct ModelRwData_DisplayList_CollisionRecord *)inDoor)->Vertices = dynAllocateVertices(src->numVertices);

        for (i = 0; i < src->numVertices / 4; i++)
        {
            for (j = 0; j < 4; j++)
            {
                dcur = &(&((struct ModelRwData_DisplayList_CollisionRecord *)inDoor)->Vertices[i * 4])[j];
                d1 = &(&((struct ModelRwData_DisplayList_CollisionRecord *)inDoor)->Vertices[i * 4])[(j + 1) % 4];
                d2 = &(&((struct ModelRwData_DisplayList_CollisionRecord *)inDoor)->Vertices[i * 4])[(j + 2) % 4];
                d3 = &(&((struct ModelRwData_DisplayList_CollisionRecord *)inDoor)->Vertices[i * 4])[(j + 3) % 4];
                cur = &(&src->Vertices[i * 4])[j];
                n1 = &(&src->Vertices[i * 4])[(j + 1) % 4];
                n2 = &(&src->Vertices[i * 4])[(j + 2) % 4];
                n3 = &(&src->Vertices[i * 4])[(j + 3) % 4];

                if (j == 0)
                {
                    *dcur = *cur;
                    *d1 = *n1;
                    *d2 = *n2;
                    *d3 = *n3;
                    if (1);
                }

                // Rebuild the S/T coords for vertically sliding doors to mask the door's resizing.
                if (door->doorType == DOORTYPE_VERTICAL)
                {
                    if (cur->coord.y >= cutoff)
                    {
                        if (cur->coord.x == n1->coord.x && cur->coord.z == n1->coord.z && cur->coord.y != n1->coord.y)
                        {
                            dcur->s = ((cur->coord.y - cutoff) * (n1->s - cur->s) / (cur->coord.y - n1->coord.y)) + cur->s;
                            dcur->t = ((cur->coord.y - cutoff) * (n1->t - cur->t) / (cur->coord.y - n1->coord.y)) + cur->t;
                        }
                        else if (cur->coord.x == n2->coord.x && cur->coord.z == n2->coord.z && cur->coord.y != n2->coord.y)
                        {
                            dcur->s = ((cur->coord.y - cutoff) * (n2->s - cur->s) / (cur->coord.y - n2->coord.y)) + cur->s;
                            dcur->t = ((cur->coord.y - cutoff) * (n2->t - cur->t) / (cur->coord.y - n2->coord.y)) + cur->t;
                        }
                        else if (cur->coord.x == n3->coord.x && cur->coord.z == n3->coord.z && cur->coord.y != n3->coord.y)
                        {
                            dcur->s = ((cur->coord.y - cutoff) * (n3->s - cur->s) / (cur->coord.y - n3->coord.y)) + cur->s;
                            dcur->t = ((cur->coord.y - cutoff) * (n3->t - cur->t) / (cur->coord.y - n3->coord.y)) + cur->t;
                        }

                        dcur->coord.y = cutoff;
                    }
                }
                // Rebuild the S/T coords for horizontally sliding doors.
                else
                {
                    if (cur->coord.x <= cutoff)
                    {
                        if (cur->coord.y == n1->coord.y && cur->coord.z == n1->coord.z && cur->coord.x != n1->coord.x)
                        {
                            dcur->s = ((cutoff - cur->coord.x) * (n1->s - cur->s) / (n1->coord.x - cur->coord.x)) + cur->s;
                            dcur->t = ((cutoff - cur->coord.x) * (n1->t - cur->t) / (n1->coord.x - cur->coord.x)) + cur->t;
                        }
                        else if (cur->coord.y == n2->coord.y && cur->coord.z == n2->coord.z && cur->coord.x != n2->coord.x)
                        {
                            dcur->s = ((cutoff - cur->coord.x) * (n2->s - cur->s) / (n2->coord.x - cur->coord.x)) + cur->s;
                            dcur->t = ((cutoff - cur->coord.x) * (n2->t - cur->t) / (n2->coord.x - cur->coord.x)) + cur->t;
                        }
                        else if (cur->coord.y == n3->coord.y && cur->coord.z == n3->coord.z && cur->coord.x != n3->coord.x)
                        {
                            dcur->s = ((cutoff - cur->coord.x) * (n3->s - cur->s) / (n3->coord.x - cur->coord.x)) + cur->s;
                            dcur->t = ((cutoff - cur->coord.x) * (n3->t - cur->t) / (n3->coord.x - cur->coord.x)) + cur->t;
                        }

                        dcur->coord.x = cutoff;
                    }
                }
            }
        }
    }
}


/**
 * objToggleDoorPortal / doorActivatePortal
 * Toggles (Open/Closed) the portal linked with door
 * @param door: Door to toggle portal on
 */
void doorActivatePortal(DoorRecord *door)
{
    if (door->portalNumber >= 0)
    {
        bgToggleDataPortalsContrlBytes1Bit1(door->portalNumber, TRUE);
    }
}


/**
 * objToggleDoorPortal / doorDeactivatePortal
 * Toggles (Open/Closed) the portal linked with door
 * @param door: Door to toggle portal on
 */
void doorDeactivatePortal(DoorRecord *door) {
    if (door->portalNumber >= 0)
    {
        bgToggleDataPortalsContrlBytes1Bit1(door->portalNumber, FALSE);
    }
}


PropRecord* doorInit(DoorRecord* door, coord3d* pos, Mtxf* mtx, StandTile* stan, coord3d* coord, coord3d* centre) {
    PropRecord* prop;
    f32 scale;

    prop = objInitWithAutoModel((ObjectRecord* ) door);
    scale = PitemZ_entries[door->obj].scale;
    door->ptr_allocated_collisiondata_block = mempAllocBytesInBank(0x50U, MEMPOOL_STAGE);

    matrix_4x4_copy(mtx, &door->mtx);
    matrix_scalar_multiply(scale, door->mtx.m[0]);

    door->frac  = (f32) coord->x;
    door->unkac = (f32) coord->y;
    door->unkb0 = (f32) coord->z;

    if (door->flags & PROPFLAG_80000000) {
        door->openPosition = door->maxFrac;
    } else {
        door->openPosition = 0.0f;
    }

    door->speed = 0.0f;
    door->openstate = DOORSTATE_STATIONARY;
    door->unkbd = 0;
    door->linkedDoor = NULL;

    if (door->doorFlags & DOORFLAG_CLIP_TO_BBOX) {
        union ModelRoData *rodata = door->model->obj->RootNode->Child->Child->Data;
        door->unkcc = mempAllocBytesInBank(rodata->DisplayListCollisions.numVertices * sizeof(Vertex), MEMPOOL_STAGE);
    } else {
        door->unkcc = NULL;
    }

    door->portalNumber = -1;
    door->openSoundState = 0;
    door->closeSoundState = 0;

    prop->type = PROP_TYPE_DOOR;
    prop->door = door;
    prop->pos.x = pos->x;
    prop->pos.y = pos->y;
    prop->pos.z = pos->z;
    prop->stan = stan;

    door->runtime_pos.x = centre->x;
    door->runtime_pos.y = centre->y;
    door->runtime_pos.z = centre->z;
    door->flags |= PROPFLAG_00000100;

    doorUpdateBbox(door);
    doorBuildClippedVertices(door);
    sub_GAME_7F0402B4(door->prop, &door->nextcol);

    door->shadecol.r = door->nextcol.r;
    door->shadecol.g = door->nextcol.g;
    door->shadecol.b = door->nextcol.b;
    door->shadecol.a = door->nextcol.a;

    return prop;
}


s32 sub_GAME_7F0537B8(f32 distance, f32 min, f32 max)
{
    s32 retval;

    if (distance <= 200.0f)
    {
        retval = SHRT_MAX;
    }
    else if (max <= distance)
    {
        retval = 0.0f;
    }
    else if (min <= distance)
    {
        retval = ((max - distance) * 10000.0f) / (max - min);
    }
    else
    {
        retval = SHRT_MAX - (s32)((sqrtf(distance - 200.0f) * 22767.0f) / sqrtf(min - 200.0f));
    }

    return retval;
}


s32 sub_GAME_7F053894(coord3d *pos, f32 low, f32 high)
{
    PropRecord *prop;
    s32 index;
    f32 shortest_distance;
    f32 diffx;
    f32 diffy;
    f32 diffz;
    f32 distance;
    s32 count;

    shortest_distance = high;
    count = getPlayerCount();

    for (index = 0; index < count; index++)
    {
        prop  = g_playerPointers[index]->prop;
        diffx = prop->pos.x - pos->x;
        diffy = prop->pos.y - pos->y;
        diffz = prop->pos.z - pos->z;
        distance = sqrtf(diffx * diffx + diffy * diffy + diffz * diffz);

        if (distance < shortest_distance)
        {
            shortest_distance = distance;
        }
    }
    return sub_GAME_7F0537B8(shortest_distance, low, high);
}


void chrobjSndCreatePostEvent(ALSoundState *state, coord3d *pos, f32 low, f32 high)
{
    sndCreatePostEvent(state, 8, sub_GAME_7F053894(pos, low, high));
}


s32 sub_GAME_7F0539B8(f32 vol)
{
    return sub_GAME_7F0537B8(vol, 5000.0f, 6000.0f);
}


s32 sub_GAME_7F0539E4(coord3d *pos)
{
    return sub_GAME_7F053894(pos, 5000.0f, 6000.0f);
}


void chrobjSndCreatePostEventDefault(ALSoundState *state, coord3d *pos)
{
    chrobjSndCreatePostEvent(state, pos, 5000.0f,  6000.0f);
}


void sub_GAME_7F053A3C(DoorRecord* arg0)
{
    s32 open_playing;
    s32 close_playing;
    s32 sp1C;

    open_playing = (arg0->openSoundState != NULL) && (sndGetPlayingState(arg0->openSoundState) != 0);
    close_playing = (arg0->closeSoundState != NULL) && (sndGetPlayingState(arg0->closeSoundState) != 0);

    if ((open_playing != 0) || (close_playing != 0))
    {

        sp1C = sub_GAME_7F0539E4(&arg0->prop->pos);

        if (lvlGetControlsLockedFlag() != 0)
        {
            sp1C = 0;
        }

        if (open_playing != 0)
        {
            #ifdef DEBUG
            assert( po->audiostate!=NULL);
            #endif
            sndCreatePostEvent(arg0->openSoundState, 8, sp1C);
        }

        if (close_playing != 0)
        {
            #ifdef DEBUG
            assert( po->audiostate2!=NULL);
            #endif
            sndCreatePostEvent(arg0->closeSoundState, 8, sp1C);
        }
    }
}


void door7F053B10(DoorRecord *door) //#MATCH
{
    if (door->openSoundState && sndGetPlayingState(door->openSoundState))
    {
        sndDeactivate(door->openSoundState);
    }

    if (door->closeSoundState && sndGetPlayingState(door->closeSoundState))
    {
        sndDeactivate(door->closeSoundState);
    }
}




void doorPlayOpenSound0(DoorRecord *door) {
    ALSoundState *soundState = NULL;
    ALSoundState *pendingState = NULL;

    door7F053B10(door);

    if (door->openSoundState == NULL)
    {
        pendingState = &door->openSoundState;
    }
    else if (door->closeSoundState == NULL)
    {
        pendingState = &door->closeSoundState;
    }

    switch (door->doorOpenSound)
    {
    case DOOR_OPEN_SOUND_01:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_SLIDE1_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_02:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_METAL:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_LOOP_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_04:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SINGLE_LOOP_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_WOOD:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_06:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_CATCH_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_WOOD_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_09:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SHUTTER_OPEN_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_METAL_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_METAL_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_11:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_METAL_OPEN3_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_13:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_HYDROLIC:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_HYDRAL_CLOSE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_STONE:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SLIDE_STONE_OPEN_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_16:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_4:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        if (soundState != NULL)
        {
            chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
        }
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_LOOP_SFX, pendingState);
        }
        break;
    }

    if (soundState != NULL)
    {
        chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
    }

    sub_GAME_7F053A3C(door);
}






void doorPlayOpenSound1(DoorRecord *door) {
    ALSoundState *soundState = NULL;
    ALSoundState *pendingState = NULL;

    door7F053B10(door);

    if (door->openSoundState == NULL)
    {
        pendingState = &door->openSoundState;
    }
    else if (door->closeSoundState == NULL)
    {
        pendingState = &door->closeSoundState;
    }

    switch (door->doorOpenSound)
    {
    case DOOR_OPEN_SOUND_01:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_SLIDE1_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_02:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_METAL:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_LOOP_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_04:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SINGLE_LOOP_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_WOOD_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_CATCH_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_WOOD_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_09:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SHUTTER_OPEN_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_13:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_HYDROLIC:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_HYDRAL_CLOSE_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_STONE:
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, DOOR_SLIDE_STONE_OPEN_SFX, pendingState);
        }
        break;
    case DOOR_OPEN_SOUND_16:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_4:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        if (soundState != NULL)
        {
            chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
        }
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_OPEN_SFX, NULL);
        if (pendingState != NULL)
        {
            sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_LOOP_SFX, pendingState);
        }
        break;
    }

    if (soundState != NULL)
    {
        chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
    }

    sub_GAME_7F053A3C(door);
}





void doorPlayCloseSound0(DoorRecord *door) {
    ALSoundState *soundState = NULL;

    door7F053B10(door);

    switch (door->doorOpenSound)
    {
    case DOOR_OPEN_SOUND_01:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_02:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_04:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_09:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SHUTTER_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_13:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_HYDROLIC:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_HYDRAL_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_STONE:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SLIDE_STONE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_16:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_4:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_CLOSE_SFX, NULL);
        break;
    }

    if (door); // Fix for recomp not matching

    if (soundState != NULL)
    {
        chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
    }

    sub_GAME_7F053A3C(door);
}





void doorPlayCloseSound1(DoorRecord *door)
{
    ALSoundState *soundState = NULL;

    door7F053B10(door);

    switch (door->doorOpenSound)
    {
    case DOOR_OPEN_SOUND_01:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_02:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_04:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_06:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SMART_CATCH1_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_WOOD_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_WOOD_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_09:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SHUTTER_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_2:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_METAL_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_11:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_METAL_CLOSE2_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_3:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_METAL_CLOSE3_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_13:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, TRAIN_SLIDE_DOOR_SLIDE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_HYDROLIC:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_HYDRAL_OPEN_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_STONE:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, DOOR_SLIDE_STONE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_16:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, HEAVY_SLIDE_CLOSE_SFX, NULL);
        break;
    case DOOR_OPEN_SOUND_METAL_4:
        soundState = sndPlaySfx(g_musicSfxBufferPtr, METAL_SLIDE_CLOSE_SFX, NULL);
        break;
    }

    if (door); // Fix for recomp not matching

    if (soundState != NULL) {
        chrobjSndCreatePostEventDefault(soundState, &door->prop->pos);
    }

    sub_GAME_7F053A3C(door);
}


/**
 * Play the door open sound and activate the door's portal,
 */
void doorStartOpen(DoorRecord *door)
{
    door->flags &= ~PROPFLAG_DOOR_KEEPOPEN;
    door->runtime_bitflags |= RUNTIMEBITFLAG_BEENOPENED;

    doorPlayOpenSound0(door);
    doorActivatePortal(door);

    if (door->doorType == DOORTYPE_FALLAWAY)
    {
        struct collision_data *col = door->ptr_allocated_collisiondata_block;
        door->flags |= PROPFLAG_CANNOT_ACTIVATE;
        door->perimFrac = 0;

        if (col) { col->edges = 0; }
        door->flags &= ~PROPFLAG_00000100;
    }
}


/**
 * Play the door close sound
 */
void doorStartClose(DoorRecord *door)
{
    door->flags &= ~PROPFLAG_DOOR_KEEPOPEN;
    doorPlayOpenSound1(door);
}


void doorFinishOpen(DoorRecord *door)
{
    doorPlayCloseSound0(door);

    if (door->doorType == DOORTYPE_FALLAWAY)
    {
        sub_GAME_7F03FDA8(door->prop);

        if (door->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
        {
            door->projectile->flags |= 1;
            matrix_4x4_set_identity(&door->projectile->mtx);
        }
    }
}


void doorFinishClose(DoorRecord* door)
{
    doorPlayCloseSound1(door);
    doorDeactivatePortal(door);
}


/**
 * Apply the given state to an individual door (not its siblings).
 *
 * Handles playing door open/close sounds and activating the portal if opening.
 */
void doorSetOpenState(DoorRecord *door, s32 newstate)
{
    if (newstate == DOORSTATE_OPENING)
    {
        if (door->openstate == DOORSTATE_STATIONARY || door->openstate == DOORSTATE_WAITING)
        {
            doorStartOpen(door);
        }

        door->openstate = newstate;
    }
    else if (newstate == DOORSTATE_CLOSING)
    {
        if (door->openstate == DOORSTATE_STATIONARY && door->openPosition > 0)
        {
            doorStartClose(door);
        }

        if ((door->openstate != DOORSTATE_STATIONARY && door->openstate != DOORSTATE_WAITING) || door->openPosition > 0)
        {
            door->openstate = newstate;
        }
        else if (door->openstate == DOORSTATE_WAITING)
        {
            door->openstate = DOORSTATE_STATIONARY;
        }
    }
    else
    {
        door->openstate = newstate;
    }
}

