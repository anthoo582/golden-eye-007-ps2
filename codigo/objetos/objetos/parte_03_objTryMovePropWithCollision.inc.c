
/**
 * Address: 7F042A0C
 */
s32 objTryMovePropWithCollision(ObjectRecord *obj, coord3d *targetpos, coord3d *arg2, coord3d *arg3, s32 arg4)
{
    PropRecord *prop;
    StandTile *stan;
    f32 width;
    s32 result;
    coord3d dir;
    coord3d target;
    f32 tmp;
    f32 ymax;
    f32 ymin;
    coord3d edgeA;
    coord3d edgeB;
    coord3d partialpos;
    coord3d rayinfo;
    coord2d edgeStart;
    coord2d edgeEnd;
    coord2d dir2d;
    f32 *new_var;
    s32 pad;

    prop = obj->prop;
    stan = prop->stan;
    width = objGetWidth(obj);
    result = 1;
    D_80030B0C = NULL;

    // Early return if target position and object's current position are the same.
    if (((targetpos->f[0] == prop->pos.f[0]) && (targetpos->f[1] == prop->pos.f[1])) && (targetpos->f[2] == prop->pos.f[2]))
    {
        goto done;
    }

    target.f[0] = targetpos->f[0];
    target.f[1] = targetpos->f[1];
    target.f[2] = targetpos->f[2];

    if ((obj->runtime_bitflags & RUNTIMEBITFLAG_00000080) == 0)
    {
        goto done;
    }

    tmp = stanGetPositionYValue(prop->stan, prop->pos.x, prop->pos.z);

    if ((obj->embedment->flags & PROJECTILEFLAG_00000040) == 0)
    {
        ymax = 0.0f;
        ymin = 1.0f;
    }
    else if (target.f[1] < prop->pos.y)
    {
        ymax = prop->pos.y - tmp;
        ymin = target.f[1] - tmp;
    }
    else
    {
        ymax = target.f[1] - tmp;
        ymin = prop->pos.y - tmp;
    }

    stanResetHits();

    if ((stanTestLineUnobstructed(&stan, prop->pos.x, prop->pos.z, target.f[0], target.f[2], CDTYPE_OBJS | CDTYPE_DOORS | CDTYPE_PLAYERS | CDTYPE_CHRS | CDTYPE_PATHBLOCKER, ymax, ymin, 0.0f, 1.0f) != 0) && (stan != NULL))
    {
        if (stanTestVolume(&stan, target.f[0], target.f[2], width, 0x1f, ymax, ymin) < 0)
        {
            obj->runtime_pos.x = target.f[0];
            obj->runtime_pos.z = target.f[2];
            prop->stan = stan;
            prop->pos.x = target.f[0];
            prop->pos.z = target.f[2];
            tmp = target.f[1];
            prop->pos.y = tmp;
            obj->runtime_pos.y = tmp;
            goto done;
        }
    }

    getCollisionEdge_maybe(&edgeA, &edgeB);

    arg3->x = edgeB.z - edgeA.z;
    arg3->y = 0.0f;
    arg3->z = edgeA.x - edgeB.x;

    if (arg3->x != 0.0f)
    {
        goto normalize;
    }

    if (arg3->z == 0.0f)
    {
        goto unitz;
    }

normalize:
    guNormalize(&arg3->x, &arg3->y, &arg3->z);
    goto normaldone;

unitz:
    arg3->z = 1.0f;

normaldone:
    if (((target.f[0] != prop->pos.f[0]) || (target.f[1] != prop->pos.f[1])) || (target.f[2] != prop->pos.f[2]))
    {
        dir.x = target.f[0] - prop->pos.x;
        dir.y = target.f[1] - prop->pos.y;
        dir.z = target.f[2] - prop->pos.z;

        chrlvStanLineDirIntersection(&prop->pos, &dir, arg2);

        rayinfo.x = width;
        rayinfo.y = prop->pos.x;
        rayinfo.z = prop->pos.z;

        edgeStart.x = edgeA.x;
        edgeStart.y = edgeA.z;
        edgeEnd.x = edgeB.x;
        edgeEnd.y = edgeB.z;

        dir2d.x = target.f[0] - prop->pos.x;
        dir2d.y = target.f[2] - prop->pos.z;

        new_var = &partialpos.z;
        tmp = calculateRayToSegmentIntersectionNormalized(&rayinfo, &edgeStart, &edgeEnd, &dir2d);

        stan = prop->stan;

        partialpos.x = prop->pos.x + ((dir2d.x * tmp) * 0.99000001f);
        partialpos.y = target.f[1];
        partialpos.z = prop->pos.z + ((dir2d.y * tmp) * 0.99000001f);

        if ((stanTestLineUnobstructed(&stan, prop->pos.x, prop->pos.z, partialpos.x, *new_var, CDTYPE_OBJS | CDTYPE_DOORS | CDTYPE_PLAYERS | CDTYPE_CHRS | CDTYPE_PATHBLOCKER, ymax, ymin, 0.0f, 1.0f) != 0) && (stan != NULL))
        {
            if (stanTestVolume(&stan, partialpos.x, partialpos.z, width, CDTYPE_OBJS | CDTYPE_DOORS | CDTYPE_PLAYERS | CDTYPE_CHRS | CDTYPE_PATHBLOCKER, ymax, ymin) < 0)
            {
                obj->runtime_pos.x = partialpos.x;
                obj->runtime_pos.z = partialpos.z;
                prop->stan = stan;
                prop->pos.x = partialpos.x;
                prop->pos.z = partialpos.z;
            }
        }
    }
    else
    {
        arg2->x = target.f[0];
        arg2->y = target.f[1];
        arg2->z = target.f[2];
    }

    tmp = partialpos.y;
    prop->pos.y = tmp;
    obj->runtime_pos.y = tmp;
    result = 0;

done:
    return result;
}


/**
 * US address 7F042EB4.
*/
s32 sub_GAME_7F042EB4(struct ObjectRecord *arg0, f32 *arg1, struct coord3d *arg2, struct coord3d *arg3, s32 arg4, s32 arg5)
{
    if ((arg0->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) && (arg0->projectile->flags & PROJECTILEFLAG_STICKY))
    {
        return handles_projectile_motion(arg0, arg1, arg2, arg3, arg4, arg5);
    }

    return objTryMovePropWithCollision(arg0, arg1, arg2, arg3, arg4);
}


/**
 * Update a speed and distance travelled, factoring in acceleration,
 * deceleration and the global update multiplier.
 *
 * The new speed and distance done are written back to those pointers.
 *
 * offsets: 077A48, 7F042F18
 * (copied from Perfect Dark)
 */
void chrobjApplySpeed(f32 *openPosition, f32 maxFrac, f32 *speedPtr, f32 accel, f32 decel, f32 maxSpeed)
{
    f32 speed = *speedPtr;
    s32 i;

    for (i = 0; i < g_ClockTimer; i++)
    {
        f32 limit = speed * speed * 0.5f / decel;
        f32 distRemaining = maxFrac - *openPosition;
        if (distRemaining > 0.0f)
        {
            if (speed > 0.0f && distRemaining <= limit)
            {
                // Slow down for end
                speed -= decel;

                if (speed < decel)
                {
                    speed = decel;
                }
            }
            else if (speed < maxSpeed)
            {
                // Accelerate
                if (speed < 0.0f)
                {
                    speed += decel;
                }
                else
                {
                    speed += accel;
                }

                if (speed > maxSpeed)
                {
                    speed = maxSpeed;
                }
            }

            if (speed >= distRemaining)
            {
                *openPosition = maxFrac;
                break;
            }

            *openPosition += speed;
        }
        else
        {
            if (speed < 0.0f && -distRemaining <= limit)
            {
                speed += decel;

                if (speed > -decel)
                {
                    speed = -decel;
                }
            }
            else if (speed > -maxSpeed)
            {
                if (speed > 0.0f)
                {
                    speed -= decel;
                }
                else
                {
                    speed -= accel;
                }

                if (speed < -maxSpeed)
                {
                    speed = -maxSpeed;
                }
            }

            if (speed <= distRemaining)
            {
                *openPosition = maxFrac;
                break;
            }

            *openPosition += speed;
        }
    }
    *speedPtr = speed;
}





/**
 * Address 0x7F04310C.
*/
void chrobjCallsApplySpeed(f32 *openPosition, f32 maxFrac, f32 *speedPtr, f32 accel, f32 decel, f32 maxSpeed)
{
    if (maxFrac - *openPosition < -M_PI_F)
    {
        maxFrac += M_TAU_F;
    }
    else if (maxFrac - *openPosition >= M_PI_F)
    {
        maxFrac -= M_TAU_F;
    }

    chrobjApplySpeed(openPosition, maxFrac, speedPtr, accel, decel, maxSpeed);

    if (*openPosition < 0.0f)
    {
        *openPosition = *openPosition + M_TAU_F;
    }

    if (*openPosition >= M_TAU_F)
    {
        *openPosition = *openPosition - M_TAU_F;
    }
}


/**
 * Address: 7F0431E4
 *
 * This function handles an object's transition from the bouncing state to the rest state.
 */
void objSettle(ObjectRecord *obj, coord3d *arg1)
{
    coord3d angles;
    Mtxf rotmtx;
    Mtxf aimmtx;
    Mtxf scalemtx;
    f32 x;
    f32 z;
    f32 invlen;
    f32 tmp;
    f32 modelscale;
    s32 pad;
    f32 angle;
    Projectile *projectile;

    if (((obj->runtime_bitflags &= ~0x00010000) & 0x80) == 0) {
        return;
    }

    projectile = obj->projectile;

    if (((u8 *)obj)[3] == 1) {
        projectileFree(projectile);
        obj->projectile = 0;
        obj->runtime_bitflags &= ~0x80;
        return;
    }

    projectile->ownerprop = 0;
    projectile->flags &= ~PROJECTILEFLAG_AIRBORNE;
    projectile->flags &= ~PROJECTILEFLAG_STICKY;

    matrix_4x4_get_rotation_around_xyz(&obj->mtx, &angles);
    matrix_4x4_set_rotation_around_xyz(&angles, &rotmtx);
    quaternion_set_rotation_around_xyzf((f32 *)&angles, projectile->unk68);

    matrix_4x4_set_rotation_inverse(&rotmtx, &aimmtx);
    matrix_4x4_multiply(&aimmtx, &obj->mtx, &scalemtx);

    projectile->unkC0 = sqrtf(
        ((scalemtx.m[0][0] * scalemtx.m[0][0])
        + (scalemtx.m[0][1] * scalemtx.m[0][1]))
        + (scalemtx.m[0][2] * scalemtx.m[0][2]));

    projectile->unkC4 = sqrtf(
        ((scalemtx.m[1][0] * scalemtx.m[1][0])
        + (scalemtx.m[1][1] * scalemtx.m[1][1]))
        + (scalemtx.m[1][2] * scalemtx.m[1][2]));

    projectile->unkC8 = sqrtf(
        ((scalemtx.m[2][0] * scalemtx.m[2][0])
        + (scalemtx.m[2][1] * scalemtx.m[2][1]))
        + (scalemtx.m[2][2] * scalemtx.m[2][2]));

    x = obj->mtx.m[0][0];
    z = obj->mtx.m[0][2];

    if ((x != 0.0f) || (z != 0.0f)) {
        invlen = 1.0f / sqrtf((x * x) + (z * z));
        x *= invlen;
        z *= invlen;
    } else {
        z = 1.0f;
        x = 0.0f;
    }

    aimmtx.m[0][0] = x;
    aimmtx.m[0][1] = 0.0f;
    aimmtx.m[0][2] = z;
    aimmtx.m[0][3] = 0.0f;

    if (obj->mtx.m[1][1] >= 0.0f) {
        aimmtx.m[1][0] = 0.0f;
        aimmtx.m[1][1] = 1.0f;
        aimmtx.m[1][2] = 0.0f;
        aimmtx.m[1][3] = 0.0f;

        aimmtx.m[2][0] = -z;
        aimmtx.m[2][1] = 0.0f;
        aimmtx.m[2][2] = x;
        aimmtx.m[2][3] = 0.0f;
    } else {
        aimmtx.m[1][0] = 0.0f;
        aimmtx.m[1][1] = -1.0f;
        aimmtx.m[1][2] = 0.0f;
        aimmtx.m[1][3] = 0.0f;

        aimmtx.m[2][0] = z;
        aimmtx.m[2][1] = 0.0f;
        aimmtx.m[2][2] = -x;
        aimmtx.m[2][3] = 0.0f;
    }

    aimmtx.m[3][0] = 0.0f;
    aimmtx.m[3][1] = 0.0f;
    aimmtx.m[3][2] = 0.0f;
    aimmtx.m[3][3] = 1.0f;

    matrix_4x4_get_rotation_around_xyz(&aimmtx, &angles);
    quaternion_set_rotation_around_xyzf((f32 *)&angles, projectile->unk78);
    quaternion_ensure_shortest_path(projectile->unk68, projectile->unk78);

    projectile->unk60 = 0.0f;

    angle = acosf(
        ((aimmtx.m[0][0] * rotmtx.m[0][0])
        + (aimmtx.m[0][1] * rotmtx.m[0][1]))
        + (aimmtx.m[0][2] * rotmtx.m[0][2]));

    if (((angle > 0.0f) && (obj->mtx.m[0][1] > 0.0f))
        && (arg1->y < obj->mtx.m[0][1]))
    {
        projectile->unk64 = 0.050000001f / ((angle * 4.0f) / M_TAU_F);
    } else if (((angle > 0.0f) && (obj->mtx.m[0][1] < 0.0f))
        && (obj->mtx.m[0][1] < arg1->y))
    {
        projectile->unk64 = 0.050000001f / ((angle * 4.0f) / M_TAU_F);
    } else {
        modelscale = obj->model->scale;

        tmp = acosf(
            (((arg1->x * obj->mtx.m[0][0])
            + (arg1->y * obj->mtx.m[0][1]))
            + (obj->mtx.m[0][2] * arg1->z))
            / (modelscale * modelscale));

        tmp = tmp / g_GlobalTimerDelta;

        if (angle != 0.0f) {
            projectile->unk64 = tmp / angle;
        } else {
            projectile->unk64 = 1.0f;
        }
    }

    if (projectile->unk64 < 0.0f) {
        projectile->unk64 = -projectile->unk64;
    }

    if (projectile->unk64 < 0.029999999f) {
        projectile->unk64 = 0.029999999f;
    } else if (0.15000001f < projectile->unk64) {
        projectile->unk64 = 0.15000001f;
    }
}

