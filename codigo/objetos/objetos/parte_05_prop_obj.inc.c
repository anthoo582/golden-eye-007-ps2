{
    ObjectRecord *prop_obj; // sp92
    s32 playernum; // sp88
#if defined(VERSION_JP) || defined(VERSION_EU)
    s32 ret;
#endif
    struct PropRecord *parent;
    struct StandTile *stan; // sp80
    struct coord3d pos;
    Mtxf *mtx;

    prop_obj = prop->obj;
    playernum = (prop_obj->runtime_bitflags & RUNTIMEBITFLAG_OWNER) >> RUNTIMEBITSHIFT_OWNER;

    if (prop->parent)
    {
        parent = prop->parent;

        while (parent->parent)
        {
			parent = parent->parent;
		}

        stan = parent->stan;

        if (prop->flags & PROPFLAG_ONSCREEN)
        {
            mtx = getsubmatrix(prop_obj->model);

            pos.x = mtx->m[3][0];
			pos.y = mtx->m[3][1];
			pos.z = mtx->m[3][2];

            mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), &pos);
        }
        else
        {
            pos.x = parent->pos.x;
			pos.y = parent->pos.y;
			pos.z = parent->pos.z;
        }

        if ((parent->flags & PROPFLAG_00000008) == 0
            && walkTilesBetweenPoints_NoCallback(&stan, parent->pos.f[0], parent->pos.f[2], pos.x, pos.z))
        {
#if defined(VERSION_JP) || defined(VERSION_EU)
    ret =
#endif
            explosionCreate(0, &pos, stan, (s16) explosionType, (prop_obj->flags & 0xE) == 0, playernum, parent->rooms, 0);
        }
        else
        {
#if defined(VERSION_JP) || defined(VERSION_EU)
    ret =
#endif
            explosionCreate(0, &pos, stan, (s16) explosionType, 0, playernum, parent->rooms, 1);
        }
    }
    else
    {
#if defined(VERSION_JP) || defined(VERSION_EU)
    ret =
#endif
        explosionCreate(
            0,
            &prop_obj->runtime_pos,
            prop->stan,
            (s16) explosionType,
            (prop_obj->flags & 0xE) == 0 && (prop->flags & PROPFLAG_00000008) == 0,
            playernum,
            prop->rooms,
            (prop->flags & PROPFLAG_00000008) != 0);
    }

#if defined(VERSION_JP) || defined(VERSION_EU)
    return ret;
#endif
}



/**
 * US address 7F043D70.
 * JP address 7F044074.
 * EU address 7F043E34.
 *
 * Seems to be a subset of Perfect Dark weaponTick.
*/
void chrobjWeaponTick(struct PropRecord* prop)
{
    struct ObjectRecord* obj;
    struct WeaponObjRecord *weapon;
#if defined(VERSION_US)
    u32 owner_player_number;
    u32 owner_player_as_bitflag;
#else
    s32 exp_result;
    u32 owner_player_number;
    s32 p1;
    u32 owner_player_as_bitflag;
#endif
    struct PropRecord* player_prop;
    f32 diff_x;
    f32 diff_z;
    f32 diff_y;

    obj = prop->obj;

    if (get_player_position_in_shuffled(get_cur_playernum()) != 0)
    {
        return;
    }

    if (obj->type == PROP_TYPE_EXPLOSION) // 7
    {
        if (obj->flags & PROPFLAG_IS_DRONE_GUN)
        {
            propExplode(prop, EXPLOSION_DEF_DRONE);
            obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
        }

        return;
    }

    if (obj->type == PROP_TYPE_SMOKE) // 8
    {
        weapon = prop->weapon;

        if (((weapon->weaponnum == ITEM_GRENADE) || (weapon->weaponnum == ITEM_GRENADEROUND )) && (weapon->timer >= 0))
        {
            weapon->timer -= g_ClockTimer;

            if (weapon->timer < 0)
            {
                propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
            }
        }
        else if (weapon->weaponnum == ITEM_ROCKETROUND)
        {
            if (weapon->timer == 0)
            {
                propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
            }
        }
        else if (weapon->weaponnum == ITEM_PLASTIQUE)
        {
            if (weapon->timer == 0)
            {
                propExplode(prop, EXPLOSION_DEF_MASSIVE);
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
                SurroundWithExplosions(PLASTIQUE_EXPLOSION_DELAY_TICKS);
                countdownTimerSetVisible(2, FALSE);
            }
        }
        else if (((weapon->weaponnum == ITEM_TIMEDMINE) || (weapon->weaponnum == ITEM_BOMBCASE)) && (weapon->timer >= 0))
        {
            weapon->timer -= g_ClockTimer;

            if (weapon->timer < 0)
            {
#if defined(VERSION_US)
                propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
#else
                exp_result = propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
                if (exp_result == 0)
                {
                    return;
                }
#endif
                weapon->timer = -1;
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;

            }
        }
        else if (weapon->weaponnum == ITEM_REMOTEMINE)
        {
            if (g_RemoteMineOwnerTriggerFlag)
            {
                owner_player_number = (obj->runtime_bitflags & RUNTIMEBITFLAG_OWNER) >> RUNTIMEBITSHIFT_OWNER;
                owner_player_as_bitflag = (1 << owner_player_number);
                if (g_RemoteMineOwnerTriggerFlag & owner_player_as_bitflag)
                {
                    weapon->timer = 0;
                }
            }

            if (weapon->timer > 1)
            {
                weapon->timer -= g_ClockTimer;

                if (weapon->timer < 2)
                {
                    weapon->timer = 1;
                }
            }
            else if (weapon->timer == 0)
            {
#if defined(VERSION_US)
                if (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM)
                {
                    propExplode(prop, EXPLOSION_DEF_MASSIVE);
                }
                else if (bossGetStageNum() == LEVELID_FACILITY)
                {
                    propExplode(prop, EXPLOSION_DEF_FACILITY_REMOTE);
                }
                else
                {
                    propExplode(prop, EXPLOSION_DEF_STANDARD);
                }
#else
                if (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM)
                {
                    p1 = EXPLOSION_DEF_MASSIVE;
                }
                else
                {
                    p1 = EXPLOSION_DEF_STANDARD;

                    if (bossGetStageNum() == LEVELID_FACILITY)
                    {
                        p1 = EXPLOSION_DEF_FACILITY_REMOTE;
                    }
                }

                exp_result = propExplode(prop, p1);
                if (exp_result == 0)
                {
                    return;
                }
#endif
                weapon->timer = -1;
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
            }

        }
        else if (weapon->weaponnum == ITEM_PROXIMITYMINE)
        {
            if (weapon->timer > 1)
            {
                weapon->timer -= g_ClockTimer;

                if (weapon->timer < 2)
                {
                    weapon->timer = 1;
                    add_obj_to_temp_proxmine_table(weapon);
                }
            }
            else if (weapon->timer == 1)
            {
                player_prop = getCurrentPlayerProp();

                diff_x = player_prop->pos.f[0] - prop->pos.f[0];
                diff_y = player_prop->pos.f[1] - prop->pos.f[1];
                diff_z = player_prop->pos.f[2] - prop->pos.f[2];

                if ((diff_x * diff_x) + (diff_y * diff_y) + (diff_z * diff_z) < PROXIMITY_MINE_TRIGGER_DISTANCE)
                {
                    weapon->timer = 0;
                }
            }

            if (weapon->timer == 0)
            {
#if defined(VERSION_US)
                propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
#else
                exp_result = propExplode(prop, (obj->flags2 & PROPFLAG2_DOOR_ALTCOORDSYSTEM) ? EXPLOSION_DEF_MASSIVE : EXPLOSION_DEF_STANDARD);
                if (exp_result == 0)
                {
                    return;
                }
#endif

                weapon->timer = -1;
                obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
                remove_obj_from_temp_proxmine_table(weapon);
            }
        }
    }
}



void objDropRecursively(PropRecord *prop)
{
	PropRecord *child = prop->child;

	while (child)
    {
		PropRecord *prev = child->prev;
		objDropRecursively(child);
		objDrop(child);
		child = prev;
	}
}


void sub_GAME_7F04424C(PropRecord* prop)
{
    ObjectRecord* obj;
    PropRecord* next;
    PropRecord* child;

    obj = prop->obj;
    if (obj->runtime_bitflags & RUNTIMEBITFLAG_REMOVE)
    {
        objFree(obj, 1, obj->state & PROPSTATE_RESPAWN);
        return;
    }

    prop->flags &= ~(PROPFLAG_ONSCREEN);
    chrobjWeaponTick(prop);

    child = prop->child;
    while (child != NULL)
    {
        next = child->prev;
        sub_GAME_7F04424C(child);
        child = next;
    }
}


void sub_GAME_7F0442DC(PropRecord* prop)
{
    ObjectRecord* obj;
    Model* model;
    PropRecord* child;
    PropRecord* prev;
    Mtxf* mtx;

    obj = prop->obj;
    model = obj->model;

    if (obj->runtime_bitflags & RUNTIMEBITFLAG_REMOVE)
    {
        objFree(obj, 1, (obj->state & PROPSTATE_RESPAWN));
        return;
    }

    if ((model->attachedto_objinst != NULL) && (obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED))
    {
        mtx = modelFindNodeMtx(model->attachedto, model->attachedto_objinst, 0);
        prop->flags |= PROPFLAG_ONSCREEN;
        model->render_pos = (RenderPosView*)dynAllocate(model->obj->numMatrices << 6);

        matrix_4x4_multiply_homogeneous(mtx, &obj->embedment->matrix, (Mtxf*)model->render_pos);
        modelUpdateRelationsQuick(model, model->obj->RootNode);
        chrobjWeaponTick(prop);

        child = prop->child;
        while (child != NULL)
        {
            prev = child->prev;
            sub_GAME_7F0442DC(child);
            child = prev;
        }
    }
    else
    {
        prop->flags &= ~(PROPFLAG_ONSCREEN);
        chrobjWeaponTick(prop);

        child = prop->child;
        while (child != NULL)
        {
            prev = child->prev;
            sub_GAME_7F04424C(child);
            child = prev;
        }
    }
}


/**
 * Address: 7F044414
 * Description: Separating Axis Theorem
 *
 * Return true if both blocks are not intersecting on the X/Z plane.
 * PD: cdBlockExcludesBlockLaterally
 */
bool chrobjSeparatingAxisTheorem(rect4f* rect1, s32 numvertices0, rect4f* rect2, s32 numvertices1)
{
    f64 diff2;
    f64 diff1;
    s32 j;
    s32 k;
    s32 next;
    s32 i;
    f64 sum3;
    f64 sum2;
    f64 sum1;
    coord3d tmp;

    for (i = 0; i < numvertices0; i++)
    {
        next = (i + 1) % numvertices0;
        diff1 = rect1->points[next].y - (f64)rect1->points[i].y;
        diff2 = rect1->points[i].x - (f64)rect1->points[next].x;

        if (diff1 == 0.0f && diff2 == 0.0f)
        {
            tmp.x = rect1->points[i].x;
            tmp.y = 0.0f;
            tmp.z = rect1->points[i].y;
            if (chrpropTestPointInPolygon(&tmp, rect2, numvertices1))
            {
                return FALSE;
            }
        }
        else
        {
            sum1 = rect1->points[i].x * diff1 + rect1->points[i].y * diff2;
            j = (next + 1) % numvertices0;

            while (j != i)
            {
                sum2 = rect1->points[j].x * diff1 + rect1->points[j].y * diff2;

                if (sum2 != sum1) { break; }

                j = (j + 1) % numvertices0;
            }

            for (k = 0; k < numvertices1; k++)
            {
                sum3 = rect2->points[k].x * diff1 + rect2->points[k].y * diff2;

                if (sum2 == sum1)
                {
                    sum2 = sum1 - sum3 + sum1;
                }

                if (sum3 < sum1 && sum2 < sum1) { break; }
                if (sum3 > sum1 && sum2 > sum1) { break; }
            }

            if (k == numvertices1)
            {
                return TRUE;
            }
        }
    }

    return FALSE;
}


/**
 * Address 0x7F0446B8 (NTSC)
 * Address 0x7F0449A0 (NTSC-J)
 *
 * Description: Does a 2D collision check between two (convex?) polygons.
 *
 * Note: The NTSC version is 7 to 8 times faster than the others.
 *       Was this an attempt at optimization or to fix a bug?
 *
 * Deepseek says JP/EU's new code will detect edges cases such as a polygon
 * fully contained into another. NTSC's only check is SAT, which misses when
 * the polygons have edges that don’t overlap. NTSC's code handles 95% of
 * collisions so it should be called first.
 *
 * So they fixed a bug, but didn't do it the right way so it wouldn't affect performance.
*/
s32 chrobjTestPolygonsTouchingOrOverlap2D(struct rect4f *arg0, s32 arg1, struct rect4f *arg2, s32 arg3)
{
#if defined(VERSION_JP) || defined(VERSION_EU)
    s32 i;
    struct coord3d sp48;

    for (i=0; i<arg1; i++)
    {
        sp48.f[0] = arg0->points[i].f[0];
        sp48.f[1] = 0.0f;
        sp48.f[2] = arg0->points[i].f[1];

        if (chrpropTestPointInPolygon(&sp48, arg2, arg3) != 0)
        {
            return 1;
        }
    }

    for (i=0; i<arg3; i++)
    {
        sp48.f[0] = arg2->points[i].f[0];
        sp48.f[1] = 0.0f;
        sp48.f[2] = arg2->points[i].f[1];

        if (chrpropTestPointInPolygon(&sp48, arg0, arg1) != 0)
        {
            return 1;
        }
    }
#endif

    if (chrobjSeparatingAxisTheorem(arg0, arg1, arg2, arg3))
    {
        return 0;
    }

    if (chrobjSeparatingAxisTheorem(arg2, arg3, arg0, arg1))
    {
        return 0;
    }

    return 1;
}






/**
 * Checks whether a point collision with a convex polygon is within the specified radius.
 * @param point: 3d point to test collision with polygon. Only (x,z) are used.
 * @param collision_radius: Collision radius of point to test.
 * @param polygon: Convex polygon.
 * @param edges: Number of edges to test in polygon.
 *
 * Address 0x7F044718.
*/
s32 chrobjTestPointPolygonCollision(struct coord3d *point, f32 collision_radius, struct rect4f *polygon, s32 edges)
{
    f32 temp_f0;
    f32 temp_f26;
    f32 px;
    f32 pz;
    f32 temp_f30;
    s32 i;
    struct coord2d *temp_s0;

    px = point->f[0];
    pz = point->f[2];

    for (i=0; i<edges; i++)
    {
        temp_s0 = &polygon->points[(i+1) % edges];

        temp_f0 = stanGetSignedPointLineDistance(polygon->points[i].f[0], polygon->points[i].f[1], temp_s0->f[0], temp_s0->f[1], px, pz);

        if (temp_f0 < 0.0f)
        {
            temp_f0 = -temp_f0;
        }

        temp_f26 = distBetweenPoints2d(polygon->points[i].f[0], polygon->points[i].f[1], px, pz);
        temp_f30 = distBetweenPoints2d(temp_s0->f[0], temp_s0->f[1], px, pz);

        if ((temp_f0 < collision_radius)
            && ((temp_f26 < collision_radius)
                || (temp_f30 < collision_radius)
                || stanPointProjectsOntoEdge(polygon->points[i].f[0], polygon->points[i].f[1], temp_s0->f[0], temp_s0->f[1], px, pz)
            )
        )
        {
            return 1;
        }
    }

    return 0;
}


/**
 * NTSC address 0x7F0448A8.
*/
s32 sub_GAME_7F0448A8(struct PropRecord *argProp)
{
    s32 var_s0;
    struct rect4f *polygon2;
    s32 edges2;
    f32 chrTop;
    f32 chrBottom;
    s32 roomids[8];
    s16 *temp_s0;
    f32 height;
    f32 arbitratyNumber;
    f32 radius;
    f32 ground;
    PropRecord *propss;
    ObjectRecord *temp_v0_2;
    struct rect4f *polygon;
    s32 edges;
    f32 top;
    f32 bottom;

    chraiGetCollisionBounds(argProp, &polygon2, &edges2, &chrTop, &chrBottom);

    if (edges2 <= 0)
    {
        return 1;
    }

    chraiGetPropRoomIds(argProp, (s32*)&roomids);
    roomGetProps((s32*)&roomids);

    propss = (PropRecord *)&g_Props;

    for (temp_s0 = ptr_list_object_lookup_indices; *temp_s0 >= 0; temp_s0++)
    {
        PropRecord *prop = &propss[*temp_s0];

        if (prop != argProp)
        {
            if ((prop->type == PROP_TYPE_VIEWER) || (prop->type == PROP_TYPE_CHR))
            {
                temp_v0_2 = prop->obj;
                if ((temp_v0_2 == NULL) || !((s32) temp_v0_2->model & 0x400))
                {
                    chrpropGetCollisionBounds(prop, &radius, &height, &arbitratyNumber);

                    ground = sub_GAME_7F03CFE8(prop);
                    arbitratyNumber += ground;
                    height += ground;

                    if (arbitratyNumber <= chrTop)
                    {
                        var_s0 = 1;

                        if (chrBottom <= height)
                        {
                            if (chrpropTestPointInPolygon(&prop->pos, polygon2, edges2) != 0)
                            {
                                var_s0 = 0;
                            }

                            // 'else if' avoided here
                            if ((var_s0 != 0) && (chrobjTestPointPolygonCollision(&prop->pos, radius, polygon2, edges2) != 0))
                            {
                                var_s0 = 0;
                            }

                            if (var_s0 == 0)
                            {
                                if ((prop->type == PROP_TYPE_CHR) && (argProp->type == PROP_TYPE_DOOR))
                                {
                                    prop->chr->hidden |= CHRHIDDEN_OFFSCREEN_PATROL;
                                }

                                return 0;
                            }
                        }
                    }
                }
            }
            else if (
                ((prop->type == PROP_TYPE_OBJ) || (prop->type == PROP_TYPE_WEAPON) || (prop->type == PROP_TYPE_DOOR))
                && (
                    (argProp->type != PROP_TYPE_DOOR)
                    || ((prop->type != PROP_TYPE_DOOR) && ((prop->obj->type != PROPDEF_SAFE)) && (prop->obj->type != PROPDEF_AIRCRAFT))))
            {
                chraiGetCollisionBounds(prop, &polygon, &edges, &top, &bottom);

                if ((edges > 0)
                    && (bottom <= chrTop)
                    && (chrBottom <= top)
                    && (chrobjTestPolygonsTouchingOrOverlap2D(polygon, edges, polygon2, edges2) != 0))
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}


/**
 * Address: 7F044B38
 */
s32 sub_GAME_7F044B38(ObjectRecord *obj)
{
    Model *model;
    PropRecord *prop;
    f32 *normalzptr;
    coord3d *modelpoint0;
    coord3d *modelpoint1;
    coord3d *modelpoint2;
    coord3d *modelpoint3;
    coord3d point0;
    coord3d point1;
    coord3d point2;
    coord3d point3;
    s32 result;
    Mtxf mtx;
    StandTile *tile;
    ModelRoData_BoundingBoxRecord *bbox;
    coord3d edge0;
    coord3d edge1;
    coord3d edge2;
    coord3d edge3;
    f32 cross2y;
    f32 cross0y;
    f32 cross1y;
    f32 cross3y;
    coord3d normal;
    coord3d yawvec;
    f32 ypos;

    model = obj->model;
    prop = obj->prop;
    modelpoint0 = (coord3d *) model->obj->Switches[1]->Data;
    modelpoint1 = (coord3d *) model->obj->Switches[2]->Data;
    modelpoint2 = (coord3d *) model->obj->Switches[3]->Data;
    modelpoint3 = (coord3d *) model->obj->Switches[4]->Data;
    result = 1;
    bbox = (ModelRoData_BoundingBoxRecord *) model->obj->Switches[6]->Data;

    matrix_4x4_set_rotation_around_y(((VehichleRecord *)obj)->roty, &mtx);
    matrix_scalar_multiply(model->scale, (f32 *) (&mtx));
    matrix_4x4_set_position(&obj->runtime_pos, &mtx);

    matrix_4x4_transform_vector(&mtx, modelpoint0, &point0);
    matrix_4x4_transform_vector(&mtx, modelpoint1, &point1);
    matrix_4x4_transform_vector(&mtx, modelpoint2, &point2);
    matrix_4x4_transform_vector(&mtx, modelpoint3, &point3);

    tile = prop->stan;
    if (walkTilesBetweenPoints_NoCallback(&tile, prop->pos.x, prop->pos.z, point0.x, point0.z))
    {
        point0.y = stanGetPositionYValue(tile, point0.x, point0.z);
    }
    else
    {
        result = 0;
    }

    tile = prop->stan;
    if (walkTilesBetweenPoints_NoCallback(&tile, prop->pos.x, prop->pos.z, point1.x, point1.z))
    {
        point1.y = stanGetPositionYValue(tile, point1.x, point1.z);
    }
    else
    {
        result = 0;
    }

    tile = prop->stan;
    if (walkTilesBetweenPoints_NoCallback(&tile, prop->pos.x, prop->pos.z, point2.x, point2.z))
    {
        point2.y = stanGetPositionYValue(tile, point2.x, point2.z);
    }
    else
    {
        result = 0;
    }

    tile = prop->stan;
    if (walkTilesBetweenPoints_NoCallback(&tile, prop->pos.x, prop->pos.z, point3.x, point3.z))
    {
        point3.y = stanGetPositionYValue(tile, point3.x, point3.z);
    }
    else
    {
        result = 0;
    }

    if (result)
    {
        edge0.x = point1.x - point0.x;
        edge0.y = point1.y - point0.y;
        edge0.z = point1.z - point0.z;
        guNormalize(&edge0.x, &edge0.y, &edge0.z);

        edge1.x = point3.x - point1.x;
        edge1.y = point3.y - point1.y;
        edge1.z = point3.z - point1.z;
        guNormalize(&edge1.x, &edge1.y, &edge1.z);

        edge2.x = point2.x - point3.x;
        edge2.y = point2.y - point3.y;
        edge2.z = point2.z - point3.z;
        guNormalize(&edge2.x, &edge2.y, &edge2.z);

        edge3.x = point0.x - point2.x;
        edge3.y = point0.y - point2.y;
        edge3.z = point0.z - point2.z;
        guNormalize(&edge3.x, &edge3.y, &edge3.z);

        normalzptr = &edge1.z;

        cross0y = (edge0.z * edge1.x) - ((*normalzptr) * edge0.x);
        cross1y = ((*normalzptr) * edge2.x) - (edge2.z * edge1.x);
        cross2y = (edge2.z * edge3.x) - (edge3.z * edge2.x);
        cross3y = (edge3.z * edge0.x) - (edge0.z * edge3.x);

        if (((cross1y <= cross0y) && (cross2y <= cross0y)) && (cross3y <= cross0y))
        {
            normal.x = (edge0.y * edge1.z) - (edge1.y * edge0.z);
            normal.y = cross0y;
            normal.z = (edge0.x * edge1.y) - (edge1.x * edge0.y);
        }
        else if ((cross2y <= cross1y) && (cross3y <= cross1y))
        {
            normal.x = (edge1.y * edge2.z) - (edge2.y * edge1.z);
            normal.y = cross1y;
            normal.z = (edge1.x * edge2.y) - (edge2.x * edge1.y);
        }
        else if (cross3y <= cross2y)
        {
            normal.x = (edge2.y * edge3.z) - (edge3.y * edge2.z);
            normal.y = cross2y;
            normal.z = (edge2.x * edge3.y) - (edge3.x * edge2.y);
        }
        else
        {
            normal.x = (edge3.y * edge0.z) - (edge0.y * edge3.z);
            normal.y = cross3y;
            normal.z = (edge3.x * edge0.y) - (edge0.x * edge3.y);
        }

        normalzptr = &normal.z;

        yawvec.x = sinf(((VehichleRecord *)obj)->roty);
        yawvec.y = 0.0f;
        yawvec.z = cosf(((VehichleRecord *)obj)->roty);

        matrix_4x4_set_identity(&obj->mtx);

        if (obj->mtx.m[0][0])
        {
            // empty
        }

        if (obj->mtx.m[1][1])
        {
            // empty
        }

        obj->mtx.m[1][0] = normal.x;

        if (obj->mtx.m[1][0])
        {
            // empty
        }

        obj->mtx.m[1][1] = normal.y;

        if ((&yawvec) && (&yawvec))
        {
            // empty
        }

        obj->mtx.m[1][2] = ((f32*)&normal)[2];

        if (normal.x)
        {
            // empty
        }

        obj->mtx.m[0][0] = (obj->mtx.m[1][1] * yawvec.f[2]) - (obj->mtx.m[1][2] * yawvec.f[1]);
        obj->mtx.m[0][1] = (obj->mtx.m[1][2] * yawvec.f[0]) - (obj->mtx.m[1][0] * yawvec.f[2]);
        obj->mtx.m[0][2] = (obj->mtx.m[1][0] * (f32)(yawvec.y)) - (obj->mtx.m[1][1] * yawvec.f[0]);

        obj->mtx.m[2][0] = (((f32 *)(&obj->mtx))[1] * ((f32 *)(&obj->mtx))[6]) - (((f32 *)(&obj->mtx))[2] * obj->mtx.m[1][1]);
        obj->mtx.m[2][1] = (((f32 *)(&obj->mtx))[2] * ((f32 *)(&obj->mtx))[4]) - (((f32 *)(&obj->mtx))[0] * ((f32 *)(&obj->mtx))[6]);
        obj->mtx.m[2][2] = (((f32 *)(&obj->mtx))[0] * obj->mtx.m[1][1]) - (((f32 *)(&obj->mtx))[1] * ((f32 *)(&obj->mtx))[4]);

        matrix_scalar_multiply(model->scale, (f32 *) (&obj->mtx));
        matrix_4x4_transform_vector(&obj->mtx, modelpoint0, &point1);

        ypos = (point0.y - (chrpropBBOXGetYmin(bbox) * model->scale)) - point1.y;
        prop->pos.y = ypos;
        obj->runtime_pos.y = ypos;
    }
    else
    {
        matrix_4x4_set_rotation_around_y(((VehichleRecord *)obj)->roty, &obj->mtx);
        matrix_scalar_multiply(model->scale, (f32 *) (&obj->mtx));

        ypos = stanGetPositionYValue(prop->stan, prop->pos.x, prop->pos.z) - ((chrpropBBOXGetYmin(bbox) + modelpoint0->f[1]) * model->scale);

        prop->pos.y = ypos;
        obj->runtime_pos.y = ypos;
    }

    return result;
}


s32 glassCalculateOpacity(coord3d *pos, f32 xludist, f32 opadist, f32 arg3)
{
    coord3d *campos = &getCurrentPlayerProp()->pos;
    s32 opacity;
    f32 xdiff = pos->x - campos->x;
    f32 ydiff = pos->y - campos->y;
    f32 zdiff = pos->z - campos->z;

    f32 distance = sqrtf(xdiff * xdiff + ydiff * ydiff + zdiff * zdiff);

    if (distance > opadist)
    {
        opacity = 255;
    } else if (distance < xludist)
    {
        opacity = arg3 * 255;
    }
    else
    {
        opacity = (((distance - xludist) * (1.0f - arg3)) / (opadist - xludist) + arg3) * 255;
    }

    return opacity;
}

