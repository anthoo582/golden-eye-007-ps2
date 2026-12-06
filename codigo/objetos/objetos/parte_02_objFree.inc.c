
void objFree(ObjectRecord* obj, s32 freeprop, s32 canregen)
{
    PropRecord *child;

    if (obj->type == PROPDEF_AUTOGUN)
    {
        AutogunRecord* record = (AutogunRecord*)obj;
        if ((record->unkC4 != NULL) && (sndGetPlayingState(record->unkC4) != 0))
        {
            sndDeactivate(record->unkC4);
        }

        if ((record->unkC8 != NULL) && (sndGetPlayingState(record->unkC8) != 0))
        {
            sndDeactivate(record->unkC8);
        }
    }
    else if (obj->type == PROPDEF_COLLECTABLE)
    {
        WeaponObjRecord* record = (WeaponObjRecord*) obj;
        WeaponObjRecord* record2 = record->dualweapon;
        if (record2 != NULL)
        {
            record2->dualweapon = NULL;
            record->dualweapon = NULL;
        }
    }
    else if (obj->type == PROPDEF_DOOR)
    {
        DoorRecord* record = (DoorRecord*) obj;
        if ((record->openSoundState != NULL) && (sndGetPlayingState(record->openSoundState) != 0))
        {
            sndDeactivate(record->openSoundState);
        }

        if ((record->closeSoundState != NULL) && (sndGetPlayingState(record->closeSoundState) != 0))
        {
            sndDeactivate(record->closeSoundState);
        }
    }
    else if (obj->type == PROPDEF_TINTED_GLASS)
    {
        TintedGlassRecord* record = (TintedGlassRecord*) obj;
        if (record->portalnum >= 0)
        {
            bgToggleDataPortalsContrlBytes1Bit1(record->portalnum, 1);
        }
    }
    else if (obj->type == PROPDEF_AIRCRAFT)
    {
        AircraftRecord* record = (AircraftRecord*) obj;
        if ((record->Sound != NULL) && (sndGetPlayingState(record->Sound) != 0))
        {
            sndDeactivate(record->Sound);
        }
    }
    else if (obj->type == PROPDEF_VEHICHLE)
    {
        VehichleRecord* record = (VehichleRecord*) obj;
        if ((record->Sound != NULL) && (sndGetPlayingState(record->Sound) != 0))
        {
            sndDeactivate(record->Sound);
        }
    }

    if (obj->prop != NULL)
    {
        explosionClearBulletImpactRoomByFlag(obj->prop, FALSE);
        explosionClearBulletImpactRoomByFlag(obj->prop, TRUE);

        if (canregen == 0)
        {
            objFreeEmbedmentOrProjectile(obj->prop);

            if (obj->prop->parent != NULL)
            {
                objDetach(obj->prop);
            }

            chrpropDeregisterRooms(obj->prop);

            child = obj->prop->child;
            while (child)
            {
                PropRecord* next = child->prev;
                objFreePermanently(child->obj, TRUE);
                child = next;
            }

            if (obj->prop->type != PROP_TYPE_DOOR)
            {
                sub_GAME_7F050DE8(obj->model);
            }

            if (obj->type == PROPDEF_AIRCRAFT)
            {
                clear_aircraft_model_obj(obj->model);
            }
            else
            {
                clear_model_obj(obj->model);
            }

            if (freeprop != 0)
            {
                chrpropDelist(obj->prop);
                chrpropDisable(obj->prop);
                chrpropFree(obj->prop);
            }

            obj->prop = NULL;
        }
    }
}


void objFreePermanently(struct ObjectRecord * obj, bool freeprop)
{
    objFree(obj, freeprop, 0);
}


float objGetWidth(struct ObjectRecord * obj)
{
    if (obj->type == PROP_TYPE_WEAPON)
    {
        return 20.0f;
    }
    return 10.0f;
}


/**
 * Address: 7F041074
 */
bool projectileTestPropBoundingSphere(coord3d *zeropos, coord3d *pos, coord3d *vec, f32 scale)
{
    vec3d vector;
    f32 dist2rd;

    vector.x = vec->x - zeropos->x;
    vector.y = vec->y - zeropos->y;
    vector.z = vec->z - zeropos->z;

    dist2rd = pos->f[0] * vector.f[0] + pos->f[1] * vector.f[1] + pos->f[2] * vector.f[2];

    if (dist2rd > 0) {
        f32 a = pos->f[0] * pos->f[0] + pos->f[1] * pos->f[1] + pos->f[2] * pos->f[2];
        f32 b = vector.f[0] * vector.f[0] + vector.f[1] * vector.f[1] + vector.f[2] * vector.f[2];

        if ((b - scale * scale) * a <= dist2rd * dist2rd) {
            return TRUE;
        }
    }

    return FALSE;
}


/**
 * Address: 7F041160
 */
bool projectileLineTestModel(ObjectRecord *obj, coord3d *modelRayOrigin, coord3d *modelRayDir, coord3d *hitPos, coord3d *hitNormal, Model **hitModel, ModelNode **hitNode)
{
    bool found;
    Mtxf *mtx;
    ModelNode *node;
    struct HitThing hitthing;
    s32 mtxindex;
    ModelNode *hitnode;
    Model *model;

    model = obj->model;
    found = 0;
    node = NULL;
    hitnode = NULL;

    // Fast path: test door bounding box.
    if (obj->type == PROPDEF_DOOR) 
    {
        found = modelTestRayIntersectsTransformedBBox(&((DoorRecord *)obj)->bbox, &model->render_pos[0].pos, modelRayOrigin, modelRayDir);
        node = model->obj->RootNode;
        if (found > 0) 
        {
            if (propobjFindHit(model, node, modelRayOrigin, modelRayDir, &hitthing, &mtxindex, &hitnode) == 0) 
            {
                found = 0;
            }
        }
    // General case: traverse model's nodes for collision.
    } 
    else 
    {
        do 
        {
            found = modelFindNextProjectileHitCandidate(model, modelRayOrigin, modelRayDir, &node);

            if (found > 0) 
            {
                bool hit = propobjFindHit(model, node, modelRayOrigin, modelRayDir, &hitthing, &mtxindex, &hitnode);
                if (hit != 0) 
                {
                    break;
                }
            }
        } while (found > 0);
    }

    if (found > 0) 
    {
        mtx = &model->render_pos[mtxindex].pos;

        hitPos->x = hitthing.hitpos.x;
        hitPos->y = hitthing.hitpos.y;
        hitPos->z = hitthing.hitpos.z;

        mtx4TransformVecInPlace(mtx, hitPos);
        mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), hitPos);

        hitNormal->x = hitthing.normal.x;
        hitNormal->y = hitthing.normal.y;
        hitNormal->z = hitthing.normal.z;

        mtx4RotateVecInPlace(mtx, hitNormal);

        if (hitNormal->f[0] * modelRayDir->f[0] + hitNormal->f[1] * modelRayDir->f[1] + hitNormal->f[2] * modelRayDir->f[2] > 0.0f) 
        {
            hitNormal->x = -hitNormal->x;
            hitNormal->y = -hitNormal->y;
            hitNormal->z = -hitNormal->z;
        }

        mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), hitNormal);

        if (hitNormal->x != 0.0f || hitNormal->y != 0.0f || hitNormal->z != 0.0f) 
        {
            guNormalize(&hitNormal->x, &hitNormal->y, &hitNormal->z);
        } 
        else 
        {
            hitNormal->z = 1.0f;
        }

        *hitModel = model;
        *hitNode = hitnode;
        return TRUE;
    }

    return FALSE;
}


bool sub_GAME_7F041400(PropRecord *prop, coord3d *rayStart, coord3d *rayEnd, coord3d *rayDir, coord3d *hitPos, coord3d *hitNormal, f32 *hitDist)
{
    struct rect4f *polygon;
    s32 numedges;
    f32 ymax;
    f32 ymin;
    s32 pad;
    s32 pad2;
    s32 i;
    f32 bestfrac;
    coord2d edgeStart2d;
    coord2d edgeEnd2d;
    coord2d rayStart2d;
    coord2d rayEnd2d;
    s32 bestedge;
    coord3d edgeStart3d;
    coord3d edgeEnd3d;
    f32 dist;
    coord3d intersection;
    s32 next;

    bestfrac = 1.0f;
    bestedge = -1;
    chraiGetCollisionBounds(prop, &polygon, &numedges, &ymax, &ymin);

    if (numedges > 0)
    {
        if (!(((ymax < rayStart->y) && (ymax < rayEnd->y)) || ((rayStart->y < ymin) && (rayEnd->y < ymin))))
        {
            rayStart2d.x = rayStart->x;
            rayStart2d.y = rayStart->z;
            rayEnd2d.x = rayEnd->x;
            rayEnd2d.y = rayEnd->z;
            for (i = 0; i < numedges; i++)
            {
                next = (i + 1) % numedges;
                if (doSegmentsIntersect(rayStart->x, rayStart->z, rayEnd->x, rayEnd->z, polygon->points[i].x, polygon->points[i].y, polygon->points[next].x, polygon->points[next].y))
                {
                    edgeStart2d.x = polygon->points[i].x;
                    edgeStart2d.y = polygon->points[i].y;
                    edgeEnd2d.x = polygon->points[next].x;
                    edgeEnd2d.y = polygon->points[next].y;
                    dist = calculateSegmentIntersectionFraction(&rayStart2d, &rayEnd2d, &edgeStart2d, &edgeEnd2d);

                    if (dist < bestfrac)
                    {
                        bestfrac = dist;
                        bestedge = i;
                    }
                }
            }
            if (bestedge > 0)
            {
                next = (bestedge + 1) % numedges;
                edgeStart3d.x = polygon->points[bestedge].x;
                edgeStart3d.y = 0.0f;
                edgeStart3d.z = polygon->points[bestedge].y;
                edgeEnd3d.x = polygon->points[next].x;
                edgeEnd3d.y = 0.0f;
                edgeEnd3d.z = polygon->points[next].y;

                chrlvLineLineIntersection(&edgeStart3d, &edgeEnd3d, rayStart, rayDir, &intersection);
                dist = (rayDir->z * (intersection.z - rayStart->z)) + (((intersection.x - rayStart->x) * rayDir->x) + ((intersection.y - rayStart->y) * rayDir->y));

                if (dist < (*hitDist))
                {
                    *hitDist = dist;
                    hitPos->x = intersection.x;
                    hitPos->y = intersection.y;
                    hitPos->z = intersection.z;
                    hitNormal->x = -rayDir->x;
                    hitNormal->y = 0.0f;
                    hitNormal->z = -rayDir->z;

                    if ((hitNormal->x != 0.0f) || (hitNormal->z != 0.0f))
                    {
                        guNormalize(&hitNormal->x, &hitNormal->y, &hitNormal->z);
                    } else
                    {
                        hitNormal->z = 1.0f;
                    }

                    D_80030B0C = prop;
                    bodypartshot = HIT_NULL_PART;
                    g_CurrentProjectileModel = NULL;
                    dword_CODE_bss_80075B74 = NULL;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}


/**
 * Address: 7F0417DC
 *
 * Test a single object for collision between the object and a projectile.
 * If there is a collision, update hit parameters with collision data.
 * @return TRUE if the object and projectile collide, FALSE otherwise.
 */
bool projectileTestObjectCollision(ObjectRecord *obj, coord3d *worldRayOrigin, coord3d *worldRayEnd, coord3d *worldRayDir, f32 maxDist, coord3d *modelRayOrigin, coord3d *modelRayDir, coord3d *hitPos, coord3d *hitNormal, f32 *hitDist, Model **hitModel, ModelNode **hitNode)
{
    Model *modelstack[1];
    f32 instsize;
    f32 value;
    f32 dx;
    f32 dy;
    f32 dz;
    PropRecord *prop;

    instsize = getinstsize(modelstack[0] = obj->model);
    prop = obj->prop;
    value = 0.0f;

    if (prop->parent == NULL) {
        dx = obj->runtime_pos.x - worldRayOrigin->x;
        dy = obj->runtime_pos.y - worldRayOrigin->y;
        dz = obj->runtime_pos.z - worldRayOrigin->z;
        value = (dz * worldRayDir->z) + ((dx * worldRayDir->x) + (dy * worldRayDir->y));
    }

    if (-instsize <= value) {
        if (value <= maxDist + instsize) {
            // Precise line test for on screen props.
            if (prop->flags & PROPFLAG_ONSCREEN) {
                if (projectileLineTestModel(obj, modelRayOrigin, modelRayDir, hitPos, hitNormal, hitModel, hitNode)) {
                    dx = hitPos->x - worldRayOrigin->x;
                    dy = hitPos->y - worldRayOrigin->y;
                    dz = hitPos->z - worldRayOrigin->z;
                    value = (dz * worldRayDir->z) + ((dx * worldRayDir->x) + (dy * worldRayDir->y));

                    if (0.0f <= value) {
                        if (value <= maxDist) {
                            *hitDist = value;
                            return TRUE;
                        }
                    }
                }
            // Cheaper bounds test for off screen props.
            } else {
                prop = obj->prop;
                instsize = getinstsize(modelstack[0]);

                if (projectileTestPropBoundingSphere(worldRayOrigin, worldRayDir, &obj->runtime_pos, instsize)) {
                    *hitDist = maxDist;

                    if (sub_GAME_7F041400(prop, worldRayOrigin, worldRayEnd, worldRayDir, hitPos, hitNormal, hitDist))
                    {
                        *hitModel = modelstack[0];
                        *hitNode = *(ModelNode **)modelstack[0]->obj;
                        return TRUE;
                    }
                }
            }
        }
    }

    return FALSE;
}


/**
 * Address: 7F0419E4
 *
 * Tests an object and its on screen child hierarchy for projectile collision.
 * If a closer hit is found, updates the caller's hit collision data.
 * @returns TRUE if this object or one of its recursive children produced a closer hit, FALSE otherwise.
 */
bool projectileTestObjectCollisionRecursive(ObjectRecord *obj, coord3d *worldRayOrigin, coord3d *worldRayEnd, coord3d *worldRayDir, f32 maxDist, coord3d *modelRayOrigin, coord3d *modelRayDir, coord3d *bestHitPos, coord3d *bestHitNormal, f32 *bestHitDist)
{
    coord3d hitPos;
    coord3d hitNormal;
    f32 hitDist;
    Model *hitModel;
    ModelNode *hitNode;
    bool found;
    PropRecord *prop;
    PropRecord *child;

    prop = obj->prop;
    found = FALSE;

    if (projectileTestObjectCollision(obj, worldRayOrigin, worldRayEnd, worldRayDir, maxDist, modelRayOrigin, modelRayDir, &hitPos, &hitNormal, &hitDist, &hitModel, &hitNode))
    {
        if (hitDist < *bestHitDist)
        {
            *bestHitDist = hitDist;

            bestHitPos->x = hitPos.x;
            bestHitPos->y = hitPos.y;
            bestHitPos->z = hitPos.z;

            bestHitNormal->x = hitNormal.x;
            bestHitNormal->y = hitNormal.y;
            bestHitNormal->z = hitNormal.z;

            D_80030B0C = obj->prop;
            bodypartshot = -1;
            g_CurrentProjectileModel = hitModel;
            dword_CODE_bss_80075B74 = hitNode;

            found = TRUE;
        }
    }

    if (prop->flags & PROPFLAG_ONSCREEN)
    {
        child = prop->child;

        while (child != NULL)
        {
            if (child->flags & PROPFLAG_ONSCREEN)
            {
                if (projectileTestObjectCollisionRecursive(child->obj, worldRayOrigin, worldRayEnd, worldRayDir, maxDist, modelRayOrigin, modelRayDir, bestHitPos, bestHitNormal, bestHitDist))
                {
                    found = TRUE;
                }
            }

            child = child->prev;
        }
    }

    return found;
}




bool sub_GAME_7F041BB8(ChrRecord *chr, coord3d *arg1, coord3d *arg2, f32 arg3, coord3d *arg4, coord3d *arg5, coord3d *arg6, coord3d *arg7, f32 *arg8) {
    f32 instSize;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 planeDist;
    f32 *new_var2;
    f32 hitDist;
    f32 pad;
    s32 bodyPart;
    Model *model;
    ModelNode *node;
    ModelHitEntry *entry;
    Mtxf *mtx;
    PropRecord *prop;

    prop = chr->prop;
    instSize = getinstsize(chr->model);
    dx = prop->pos.x - arg1->x;
    dy = prop->pos.y - arg1->y;
    dz = prop->pos.z - arg1->z;
    planeDist = (dz * arg2->z) + ((dx * arg2->x) + (dy * arg2->y));

    if ((-instSize <= planeDist) && (planeDist <= (arg3 + instSize)) && (prop->flags & PROPFLAG_ONSCREEN)) {
        entry = chr->field_20;
        bodyPart = sub_GAME_7F06C010(&entry, arg4, arg5, &model, &node);
        if (bodyPart > 0) {
            mtx = modelFindNodeMtx(model, node, 0);
            dx = mtx->m[3][0] - arg4->x;
            dy = mtx->m[3][1] - arg4->y;
            new_var2 = mtx->m[3];
            dz = new_var2[2] - arg4->z;
            hitDist = (dz * arg5->z) + ((dx * arg5->x) + (dy * arg5->y));
            if (hitDist < *arg8) {
                *arg8 = hitDist;
                arg6->x = (arg2->x * hitDist) + arg1->x;
                arg6->y = (arg2->y * hitDist) + arg1->y;
                arg6->z = (arg2->z * hitDist) + arg1->z;
                arg7->x = -arg2->x;
                arg7->y = 0.0f;
                arg7->z = -arg2->z;
                if ((arg7->x != 0.0f) || (arg7->z != 0.0f)) {
                    guNormalize(&arg7->x, &arg7->y, &arg7->z);
                } else {
                    arg7->z = 1.0f;
                }
                D_80030B0C = prop;
                bodypartshot = bodyPart;
                g_CurrentProjectileModel = model;
                dword_CODE_bss_80075B74 = node;
                return 1;
            }
        }
    }
    return 0;
}


bool projectileFindCollidingProp(PropRecord *ignoreProp, coord3d *worldRayStart, coord3d *worldRayEnd, u32 cdtypes, coord3d *outHitPos, coord3d *outHitNormal, s32 *rooms)
{
    bool result;
    f32 dist;
    s16 *propnumptr;
    f32 spa8;
    bool found_collision;
    coord3d sp98;
    ChrRecord *chr;
    coord3d sp88;
    coord3d sp7c;
    PropRecord *iterprop;
    PropRecord *playerstank;
    ObjectRecord *obj;
    s32 unused;

    result = FALSE;
    found_collision = FALSE;
    playerstank = get_ptr_for_players_tank();

    sp98.x = worldRayEnd->x - worldRayStart->x;
    sp98.y = worldRayEnd->y - worldRayStart->y;
    sp98.z = worldRayEnd->z - worldRayStart->z;

    dist = sqrtf(sp98.f[0] * sp98.f[0] + sp98.f[1] * sp98.f[1] + sp98.f[2] * sp98.f[2]);

    if (dist == 0.0f)
    {
        return FALSE;
    }

    sp98.x *= (1.0f / dist);
    sp98.y *= (1.0f / dist);
    sp98.z *= (1.0f / dist);

    sp88.x = worldRayStart->x;
    sp88.y = worldRayStart->y;
    sp88.z = worldRayStart->z;

    mtx4TransformVecInPlace(camGetWorldToScreenMtxf(), &sp88);

    sp7c.x = sp98.x;
    sp7c.y = sp98.y;
    sp7c.z = sp98.z;

    mtx4RotateVecInPlace(camGetWorldToScreenMtxf(), sp7c.f);

    spa8 = dist;

    if (cdtypes != 0)
    {
        roomGetProps(rooms);

        for (propnumptr = ptr_list_object_lookup_indices; *propnumptr >= 0; propnumptr++)
        {
            iterprop = &g_Props[*propnumptr];

            if (iterprop != ignoreProp)
            {
                if (iterprop->type == PROP_TYPE_OBJ
                        || iterprop->type == PROP_TYPE_WEAPON
                        || iterprop->type == PROP_TYPE_DOOR)
                {
                    obj = iterprop->obj;

                    if ((obj->runtime_bitflags & RUNTIMEBITFLAG_ISRETICK) == 0 && (obj->flags2 & PROPFLAG2_THROWTHROUGH) == 0) {
                        if (iterprop->type == PROP_TYPE_DOOR)
                        {
                            if ((cdtypes & CDTYPE_DOORS) == 0 && (propDoorGetCdTypes(iterprop) & cdtypes) == 0)
                            {
                                continue;
                            }
                        }
                        else
                        {
                            if ((cdtypes & CDTYPE_OBJS) == 0)
                            {
                                continue;
                            }
                        }

                        if ((iterprop != playerstank) || !(obj->state & PROPSTATE_20))
                        {
                            if (projectileTestObjectCollisionRecursive(obj, worldRayStart, worldRayEnd, &sp98, dist, &sp88, &sp7c, outHitPos, outHitNormal, &spa8))
                            {
                                found_collision = TRUE;
                            }
                        }
                    }
                } else if (iterprop->type == PROP_TYPE_CHR
                        || (iterprop->type == PROP_TYPE_VIEWER && iterprop->chr))
                {
                    chr = iterprop->chr;

                    if (iterprop->type == PROP_TYPE_VIEWER)
                    {
                        if (!g_playerPointers[getPlayerPointerIndex(iterprop)]->field_AC || (cdtypes & CDTYPE_PLAYERS) == 0)
                        {
                            continue;
                        }
                    }
                    else if (iterprop->type == PROP_TYPE_CHR)
                    {
                        if ((chr->hidden & CHRHIDDEN_MOVING) || (cdtypes & CDTYPE_CHRS) == 0)
                        {
                            continue;
                        }
                    }

                    if (sub_GAME_7F041BB8(chr, worldRayStart, &sp98, dist, &sp88, &sp7c, outHitPos, outHitNormal, &spa8))
                    {
                        found_collision = TRUE;
                    }
                }
                else if (iterprop->type == PROP_TYPE_VIEWER && g_playerPointers[getPlayerPointerIndex(iterprop)]->field_AC)
                {
                    if (sub_GAME_7F041400(iterprop, worldRayStart, worldRayEnd, &sp98, outHitPos, outHitNormal, &spa8))
                    {
                        found_collision = TRUE;
                    }
                }
            }
        }
    }

    if (found_collision)
    {
        result = TRUE;

        flt_CODE_bss_80075B78.x = sp98.x;
        flt_CODE_bss_80075B78.y = sp98.y;
        flt_CODE_bss_80075B78.z = sp98.z;

        flt_CODE_bss_80075B88.x = sp7c.x;
        flt_CODE_bss_80075B88.y = sp7c.y;
        flt_CODE_bss_80075B88.z = sp7c.z;

    }

    return result;
}


/**
 * this function contains 
 * osSyncPrintf("stanLineObjGfx: %d rooms is more than %d\n",arg0+0x58,20);
 */
s32 handles_projectile_motion(struct ObjectRecord *arg0, coord3d *arg1, coord3d *arg2, coord3d *arg3, s32 arg4, s32 arg5)
{
    PropRecord *prop;
    StandTile *tile;
    s32 result;
    HitThing hit;
    coord3d endpos;
    s32 i;
    s32 roomCount;
    s32 roomNums[121];
    u8 roomSet[8];
    coord3d *hitpos;
    coord3d diff;
    struct ObjectRecord *obj;
    s32 *roomPtr;
    f32 dist;
    f32 factor;
    f32 scale;

    prop = arg0->prop;
    tile = prop->stan;
    result = 1;
    D_80030B0C = NULL;
    obj = arg0;
    hitpos = arg2;

    if (((obj->runtime_pos.x == arg1->x) && (obj->runtime_pos.y == arg1->y)) && (obj->runtime_pos.z == arg1->z))
    {
        goto end;
    }

    endpos.x = arg1->x;
    endpos.y = arg1->y;
    endpos.z = arg1->z;

    if ((!(obj->runtime_bitflags & RUNTIMEBITFLAG_00000080)) || (!(obj->projectile->flags & PROPFLAG_ENABLED)))
    {
        goto end;
    }

    roomCount = 0;
    bgFindRoomsAlongSegment(&obj->runtime_pos, &endpos, obj->projectile->unkCC, roomSet, roomNums, &roomCount, 20);

    if (roomCount > 20)
    {
        roomCount = 20;
    }

    i = bgCopyVisibleRoomsToList(&roomNums[roomCount], 100);
    roomCount = roomCount + i;
    roomNums[roomCount] = -1;

    if (roomNums[0] < 0)
    {
        goto after_bg_loop;
    }

    roomPtr = roomNums;

bg_loop:
    if (bgTestBulletHitBackground(&arg0->runtime_pos, &endpos, *roomPtr, &hit))
    {
        scale = get_room_data_float2();

        // Keep this for matching.
        if (roomPtr && roomPtr && roomPtr);

        hit.hitpos.x *= scale;
        hit.hitpos.y *= scale;
        hit.hitpos.z *= scale;

        if ((((((arg0->runtime_pos.x <= endpos.x) && (hit.hitpos.x <= endpos.x)) && (arg0->runtime_pos.x <= hit.hitpos.x))
           || (((endpos.x <= obj->runtime_pos.x) && (endpos.x <= hit.hitpos.x)) && (hit.hitpos.x <= obj->runtime_pos.x)))
           && ((((obj->runtime_pos.y <= endpos.y) && (hit.hitpos.y <= endpos.y)) && (arg0->runtime_pos.y <= hit.hitpos.y))
           || (((endpos.y <= obj->runtime_pos.y) && (endpos.y <= hit.hitpos.y)) && (arg0->runtime_pos.y >= hit.hitpos.y))))
           && ((((obj->runtime_pos.z <= endpos.z) && (hit.hitpos.z <= endpos.z)) && (arg0->runtime_pos.z <= hit.hitpos.z))
           || (((endpos.z <= arg0->runtime_pos.z) && (endpos.z <= hit.hitpos.z)) && (hit.hitpos.z <= obj->runtime_pos.z))))
        {
            if (!(((arg0->runtime_pos.x == ((0, hit.hitpos)).x)  && (obj->runtime_pos.y == ((0, hit.hitpos)).y)) && (arg0->runtime_pos.z == ((0, hit.hitpos)).z)))
            {
                result = 0;

                hitpos->x = hit.hitpos.x;
                hitpos->y = hit.hitpos.y;
                hitpos->z = hit.hitpos.z;

                arg3->x = hit.normal.x;
                arg3->y = hit.normal.y;
                arg3->z = hit.normal.z;

                if (((arg3->x != 0.0f) || (arg3->y != 0.0f)) || (arg3->z != 0.0f))
                {
                    guNormalize(&arg3->x, &arg3->y, &arg3->z);
                }
                else
                {
                    arg3->z = 1.0f;
                }
            }
        }
    }

    roomPtr++;

    if ((*roomPtr) >= 0)
    {
        goto bg_loop;
    }

after_bg_loop:
    if (result == 0)
    {
        diff.x = arg1->x - arg0->runtime_pos.x;
        diff.y = arg1->y - arg0->runtime_pos.y;
        diff.z = arg1->z - arg0->runtime_pos.z;

        dist = sqrtf((diff.z * diff.z) + ((diff.x * diff.x) + (diff.y * diff.y)));

        if (&diff);

        if (0.1f < dist)
        {
            factor = 0.1f;
            factor = factor / dist;
        }
        else
        {
            factor = 0.5f;
        }

        hitpos->x -= factor * diff.x;
        hitpos->y -= factor * diff.y;
        hitpos->z -= factor * diff.z;

        endpos.x = hitpos->x;
        endpos.y = hitpos->y;
        endpos.z = hitpos->z;
    }

    if (!projectileFindCollidingProp(prop, &obj->runtime_pos, &endpos, CDTYPE_ALL & ~CDTYPE_BG, hitpos, arg3, roomNums))
    {
        if ((result == 0) && (arg4 != 0))
        {
            result = 2;

            if (arg5 == 0)
            {
                bgFindRoomsAlongSegment(&arg0->runtime_pos, hitpos, obj->projectile->unkCC, roomSet, roomNums, &roomCount, 20);
            }
        }
        else if ((result == 1) || (arg5 == 0))
        {
            if (result != 1)
            {
                bgFindRoomsAlongSegment(&arg0->runtime_pos, &endpos, obj->projectile->unkCC, roomSet, roomNums, &roomCount, 20);
            }

            obj->runtime_pos.x = endpos.x;
            obj->runtime_pos.z = endpos.z;
            prop->pos.y = (dist = ((0, endpos)).y);
            arg0->runtime_pos.y = dist;
        }
    }
    else if (arg5 == 0)
    {
        // Keep if (1) for matching.
        if (1)
        {
            endpos.x = obj->runtime_pos.x;
            endpos.z = arg0->runtime_pos.z;

            bgFindRoomsAlongSegment(&arg0->runtime_pos, &endpos, obj->projectile->unkCC, roomSet, roomNums, &roomCount, 20);

            dist = endpos.y;
        }

        prop->pos.y = dist;
        obj->runtime_pos.y = dist;

        if (arg4)
        {
            result = 2;
        }
        else
        {
            result = 0;
        }
    }

    if ((result != 1) && (arg5 != 0))
    {
        goto end;
    }

    i = 0;

    if (!(obj->projectile->flags & PROPFLAG_00000008))
    {
        tile = prop->stan;

        if ((walkTilesBetweenPoints_NoCallback(&tile, prop->pos.x, prop->pos.z, obj->runtime_pos.x, arg0->runtime_pos.z) == TRUE) && (tile != NULL))
        {
            prop->stan = tile;
            prop->pos.x = arg0->runtime_pos.x;
            prop->pos.z = obj->runtime_pos.z;
        }
        else
        {
            obj->projectile->flags |= PROPFLAG_00000008;
            prop->flags |= PROPFLAG_00000008;
        }
    }

    if (obj->projectile->flags & PROPFLAG_00000008)
    {
        tile = stanFindTileBelowPos(&obj->runtime_pos, roomSet, NULL);

        if (tile != NULL)
        {
            prop->stan = tile;
            prop->pos.x = obj->runtime_pos.x;
            prop->pos.z = obj->runtime_pos.z;
            obj->projectile->flags &= ~PROPFLAG_00000008;
            prop->flags &= ~PROPFLAG_00000008;
        }
    }

    if (roomSet[0] != 0xff)
    {
        do
        {
            obj->projectile->unkCC[i] = roomSet[i];
            i++;
        }
        while ((roomSet[i] != 0xff) && (i != 7));
    }

    arg0->projectile->unkCC[i] = 0xff;

end:
    return result;
}

