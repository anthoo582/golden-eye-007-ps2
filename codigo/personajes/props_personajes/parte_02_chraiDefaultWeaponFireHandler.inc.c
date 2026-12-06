
/*
* Address: 0x7F03B15C
*
* This function has a bunch of issues. It allows the player to shoot through walls
* and even creates sparks in the distance when they shoot at the sky. Some of these
* issues arise because it traces over the stan tiles to find the first room to test.
* This leads to the player being able to shoot through floors if they have a portal
* in front of them (because it's a room boundary which leads to another room) as
* the code tracing over stan tiles only cares about the furthest stan's room. Luckily,
* none of those bugs affect props, so prop hits are always the best candidate.
*/
void chraiDefaultWeaponFireHandler(s32 hand)
{
    f32 new_var;
    coord3d *playerpos;
    s32 hitbgstan;
    coord3d stanhit;
    StandTile *hittile;
    s32 createSpark;
    s32 gotbghit;
    coord3d visiblehitpos;
    s32 bestroom;
    s32 besttexture;
    HitThing bghit;
    f32 negz;
    coord3d besthitpos;
    s32 pad;
    StandTile *fromtile;
    coord3d dest;
    ShotData shotdata;
    coord3d *finalpos;
    s32 numhits;
    u8 visited[256];
    struct image_sound *impact_sounds;
    coord3d scaleddir;
    coord3d hitdir;
    f32 distscale;
    PropRecord *playerprop;
    PropRecord *prop;
    PropRecord **pp;
    s32 startroom;
    s32 k;
    s32 i;
    u8 rooms[2];

    hitbgstan = 0;
    hittile = 0;
    gotbghit = 0;
    bestroom = 0;
    playerprop = getCurrentPlayerProp();
    fromtile = playerprop->stan;
    numhits = 0;
    bullet_path_from_screen_center(&shotdata.viewOrigin, &shotdata.viewDir, hand);
    shotdata.weapon = getCurrentPlayerWeaponId(hand);
    shotdata.maxdist = M_U32_MAX_VALUE_F;

    for (k = 0; k < 10; k++)
    {
        shotdata.hits[k].prop = 0;
        shotdata.hits[k].hitpart = 0;
        shotdata.hits[k].node = 0;
    }

    shotdata.gunpos.x = shotdata.viewOrigin.x;
    shotdata.gunpos.y = shotdata.viewOrigin.y;
    shotdata.gunpos.z = shotdata.viewOrigin.z;

    mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), &shotdata.gunpos);

    shotdata.dir.x = shotdata.viewDir.x;
    shotdata.dir.y = shotdata.viewDir.y;
    shotdata.dir.z = shotdata.viewDir.z;

    mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), &shotdata.dir);

    dest.x = (shotdata.dir.x * M_U16_MAX_VALUE_F) + shotdata.gunpos.x;
    dest.y = (shotdata.dir.y * M_U16_MAX_VALUE_F) + shotdata.gunpos.y;
    dest.z = (shotdata.dir.z * M_U16_MAX_VALUE_F) + shotdata.gunpos.z;

    if (walkTilesBetweenPoints_NoCallback(&fromtile, playerprop->pos.x, playerprop->pos.z, shotdata.gunpos.x, shotdata.gunpos.z))
    {
        distscale = get_room_data_float1() * bgGetLevelVisibilityScale();
        playerpos = bondviewGetCurrentPlayersPosition();

        new_var++;
        new_var--;

        if (new_var == new_var);

        stanResetHits();

        if (!walkTilesBetweenPoints_NoCallback(&fromtile, shotdata.gunpos.x, shotdata.gunpos.z, dest.x, dest.z))
        {
            chrlvStanLineDirIntersection(&shotdata.gunpos, &shotdata.dir, &stanhit);
            hitbgstan = 1;
        }
        else
        {
            stanhit.x = dest.x;
            stanhit.y = dest.y;
            stanhit.z = dest.z;
        }

        hitdir.x = stanhit.x - playerpos->x;
        hitdir.y = stanhit.y - playerpos->y;
        hitdir.z = stanhit.z - playerpos->z;
        scaleddir.x = playerpos->x * distscale;
        scaleddir.y = playerpos->y * distscale;
        scaleddir.z = playerpos->z * distscale;
        hittile = fromtile;
        startroom = getTileRoom(fromtile);

        for (i = 0; i < 256; i++)
        {
            visited[i] = 0;
        }

        if (bgTestBulletHitBackground(playerpos, &stanhit, startroom, &bghit))
        {
            bestroom = startroom;
        }

        visited[startroom] = 1;

        if (bestroom <= 0)
        {
            if (g_BgPortals[0].offset_portal != 0)
            {
                bestroom = chrpropFindFirstBgHitInConnectedRooms(getTileRoom(getCurrentPlayerProp()->stan), playerpos, &stanhit, &hitdir, &scaleddir, visited, &bghit);
            }
            else
            {
                bestroom = chrpropFindClosestBgHitRoom(getTileRoom(getCurrentPlayerProp()->stan), playerpos, &stanhit, &hitdir, &scaleddir, visited, &bghit);
            }
        }

        if (bestroom > 0)
        {
            distscale = get_room_data_float2();
            bghit.hitpos.x *= distscale;
            bghit.hitpos.y *= distscale;
            bghit.hitpos.z *= distscale;
        }

        bestroom = chrpropFindCloserBgHitInVisibleRooms(playerpos, &stanhit, &hitdir, &scaleddir, visited, &bghit, bestroom);

        if (bestroom > 0)
        {
            gotbghit = 1;
            besttexture = bghit.texturenum;
            besthitpos.f[0] = (visiblehitpos.f[0] = bghit.hitpos.f[0]);
            besthitpos.f[1] = (visiblehitpos.f[1] = bghit.hitpos.f[1]);
            besthitpos.f[2] = (visiblehitpos.f[2] = bghit.hitpos.f[2]);
        }
        else
        {
            bestroom = startroom;
            besttexture = -1;
            besthitpos.x = dest.x;
            besthitpos.y = dest.y;
            besthitpos.z = dest.z;
        }

        if (hitbgstan || gotbghit)
        {
            mtx4TransformVecInPlace(camGetWorldToScreenMtxf(), &besthitpos);
            negz = -besthitpos.f[2];
            shotdata.maxdist = negz;
        }
    }

    new_var = 300.0f;

    if ((shotdata.weapon == 23) && (shotdata.maxdist > new_var))
    {
        shotdata.maxdist = new_var;
    }

    for (pp = g_LastOnScreenProp; (--pp) >= g_OnScreenPropList;)
    {
        prop = *pp;

        if (prop != 0)
        {
            if ((prop->type == PROP_TYPE_CHR) || (((prop->type == PROP_TYPE_VIEWER) && (prop->chr != 0)) && (getPlayerPointerIndex(prop) != get_cur_playernum())))
            {
                chrTestHit(prop, &shotdata);
            }
            else if (((prop->type == PROP_TYPE_OBJ) || (prop->type == PROP_TYPE_WEAPON)) || (prop->type == PROP_TYPE_DOOR))
            {
                sub_GAME_7F04E9BC(prop, &shotdata);
            }
        }
    }

    for (k = 0; k < 10; k++)
    {
        if (shotdata.hits[k].prop != 0)
        {
#ifdef DEBUG
        assert(!IsBadVec3d((vec3d *)&shotdata.hits[k].hit.hitpos));
#endif
            if ((shotdata.hits[k].prop->type == PROP_TYPE_CHR) || (shotdata.hits[k].prop->type == PROP_TYPE_VIEWER))
            {
                chrHandleBulletHit(&shotdata, &shotdata.hits[k]);
            }
            else if (((shotdata.hits[k].prop->type == PROP_TYPE_OBJ) || (shotdata.hits[k].prop->type == PROP_TYPE_WEAPON)) || (shotdata.hits[k].prop->type == PROP_TYPE_DOOR))
            {
                objHit(&shotdata, &shotdata.hits[k]);
            }

            if (shotdata.hits[k].countsAsPenetration)
            {
                numhits++;

                if (numhits >= bondwalkItemGetObjectsShootThrough(shotdata.weapon))
                {
                    gotbghit = 0;
                    hitbgstan = 0;
                }
            }
        }
    }

    if (gotbghit || hitbgstan)
    {
        finalpos = 0;
        createSpark = 1;

        if ((shotdata.weapon == 23) && (negz > new_var))
        {
            createSpark = 0;
        }

        if (gotbghit)
        {
            if (bghit.texturenum < 0)
            {
                impact_sounds = g_HitTypeSounds[0];
            }
            else
            {
                impact_sounds = g_HitTypeSounds[g_Textures[bghit.texturenum].hitTexture];
            }

            if (createSpark)
            {
                if ((impact_sounds->thing2_len > 0) && (shotdata.weapon != 23))
                {
                    pad = randomGetNext() % impact_sounds->thing2_len;
                    explosionCreateBulletImpact(&visiblehitpos, &bghit.normal, impact_sounds->thing2[pad], bestroom, 0, -1, 0);
                }

                if (check_if_imageID_is_light(bghit.texturenum))
                {
                    lightFixtureBreak(bghit.tricmd, bghit.unk28, bestroom);
                }
            }

            finalpos = &visiblehitpos;
        }
        else if (hitbgstan)
        {
            stanhit.x = (shotdata.dir.x * M_U16_MAX_VALUE_F) + shotdata.gunpos.x;
            stanhit.y = (shotdata.dir.y * M_U16_MAX_VALUE_F) + shotdata.gunpos.y;
            stanhit.z = (shotdata.dir.z * M_U16_MAX_VALUE_F) + shotdata.gunpos.z;
            finalpos = &stanhit;
        }

        if (finalpos != 0)
        {
            if (createSpark)
            {
                recall_joy2_hits_edit_flag(shotdata.weapon, finalpos, besttexture);

                if ((g_Textures[besttexture].hitTexture != 5) && (g_Textures[besttexture].hitTexture != 6))
                {
                    rooms[0] = bestroom;
                    rooms[1] = 255;
                    explosionCreate(0, finalpos, hittile, 1, 0, get_cur_playernum(), rooms, 0);
                }
            }

            finalpos->x -= 26.0f * shotdata.dir.x;
            finalpos->y -= 26.0f * shotdata.dir.y;
            finalpos->z -= 26.0f * shotdata.dir.z;

            gunSetTracerTarget(finalpos);

            if (createSpark)
            {
                bullet_spark_create(finalpos, 1, 26.0f, bestroom);
            }
        }
    }
}


/**
 * Address: 7F03B9C0
 *
 * Hitscans gather candidate hits along the bullet path. This function records each candidate hit into shotdata
 * and enforces pentration limits and removes hits that should be blocked by closer objects.
 */
void chrpropAddBulletHit(struct ShotData *shotdata, PropRecord *prop, f32 dist, s32 hitpart, ModelNode *node, struct HitThing *hitthing, s32 room, s32 unk44, Model *model, bool countsAsPenetration, s32 blocksFurtherHits)
{
    s32 pad;
    s32 i;
    s32 furthestindex;
    f32 prevfurthest;
    s32 numPenetratedObjects;
    f32 furthest;
    struct ShotData *localshot; // Assigned but never used, required for matching.

    /**
     * If countsAsPenetration is true, then this hit is on an object that bullets may pass through,
     * and it counts against the weapon's shoot-through object limit.
     */
    if (countsAsPenetration)
    {
        furthest = 0.0f;
        prevfurthest = furthest;
        furthestindex = 0;
        numPenetratedObjects = 0;
        localshot = shotdata;

        for (i = 0; i < ARRAYCOUNT(shotdata->hits); i++)
        {
            if (shotdata->hits[i].prop != NULL && shotdata->hits[i].countsAsPenetration)
            {
                numPenetratedObjects++;

                if (furthest < shotdata->hits[i].dist)
                {
                    prevfurthest = furthest;
                    furthest = shotdata->hits[i].dist;
                    furthestindex = i;
                }
            }
        }

        /**
         * The bullet has reached the max number of objects it can penetrate.
         */
        if (numPenetratedObjects >= bondwalkItemGetObjectsShootThrough(shotdata->weapon))
        {
            // Make room for this new hit.
            shotdata->hits[furthestindex].prop = NULL;
            shotdata->maxdist = prevfurthest;

            // Update the shot's useful distance.
            if (prevfurthest < dist)
            {
                shotdata->maxdist = dist;
            }

            // Remove hits that are beyond the penetration limit.
            for (i = 0; i < ARRAYCOUNT(shotdata->hits); i++)
            {
                if (shotdata->hits[i].prop != NULL && (!shotdata->hits[i].countsAsPenetration) && prevfurthest < shotdata->hits[i].dist)
                {
                    shotdata->hits[i].prop = NULL;
                }
            }
        }
        else
        {
            /**
             * This hit is the final allowed penetrable object.
             */
            if (numPenetratedObjects + 1 == bondwalkItemGetObjectsShootThrough(shotdata->weapon))
            {
                if (dist < shotdata->maxdist)
                {
                    shotdata->maxdist = dist;
                }
            }
        }
    }

    /**
     * If true, this stops the bullets for all weapons except the Cougar Magnum and Silver PP7.
     * Any already recorded hits farther than this one are removed,
     * and the shot's max distance is clamped to this hit distance.
     * Used by bulletproof glass.
    */
    if (blocksFurtherHits)
    {
        if (shotdata->weapon != ITEM_RUGER && shotdata->weapon != ITEM_SILVERWPPK)
        {
            for (i = 0; i < ARRAYCOUNT(shotdata->hits); i++)
            {
                if (shotdata->hits[i].prop != NULL && dist < shotdata->hits[i].dist)
                {
                    shotdata->hits[i].prop = NULL;
                }
            }

            shotdata->maxdist = dist;
        }
    }

    for (i = 0; i < ARRAYCOUNT(shotdata->hits); i++)
    {
        if (shotdata->hits[i].prop == NULL)
        {
            shotdata->hits[i].dist = dist;
            shotdata->hits[i].prop = prop;
            shotdata->hits[i].hitpart = hitpart;
            shotdata->hits[i].node = node;
            shotdata->hits[i].hit = *hitthing;
            shotdata->hits[i].room = room;
            shotdata->hits[i].unk44 = unk44;
            shotdata->hits[i].model = model;
            shotdata->hits[i].countsAsPenetration = countsAsPenetration;
            break;
        }
    }
}


void chraiFistAttackHandler(s32 hand, s32 item_id)
{
    PropRecord *playerprop;
    f32 ducking;
    s32 hit;
    PropRecord *prop;
    PropRecord **propptr;
    ChrRecord *chr;
    f32 max0;
    f32 min0;
    f32 max1;
    f32 min1;
    f32 max2;
    f32 min2;
    s32 hitpart;
    StandTile *tile;
    coord3d from;
    coord3d vector;
    f32 reach;

    hit = 0;
    playerprop = getCurrentPlayerProp();
    ducking = bondviewGetPlayerDuckingHeightRelated(g_CurrentPlayer);

    for (propptr = g_LastOnScreenProp - 1; propptr >= g_OnScreenPropList; propptr--)
    {
        prop = *propptr;

        if (prop == NULL)
        {
            continue;
        }

        if (!(prop->zDepth < 500.0f))
        {
            continue;
        }

        if (prop->type != PROP_TYPE_CHR)
        {
            if (prop->type != PROP_TYPE_VIEWER)
            {
                continue;
            }

            if (prop->chr == NULL)
            {
                continue;
            }

            if (getPlayerPointerIndex(prop) == get_cur_playernum())
            {
                continue;
            }
        }

        reach = 50.0f;
        chr = prop->chr;

        if (getCurrentWeaponOrItem() == ITEM_SNIPERRIFLE)
        {
            reach = 100.0f;
        }

        modelGetAxisExtents(chr->model, &max0, &min0, 0);

        if (!(0.0f <= max0))
        {
            continue;
        }

        if (!(min0 <= 0.0f))
        {
            continue;
        }

        modelGetAxisExtents(chr->model, &max1, &min1, 1);

        if (!(0.0f <= max1))
        {
            continue;
        }

        if (!(min1 <= 0.0f))
        {
            continue;
        }

        modelGetAxisExtents(chr->model, &max2, &min2, 2);

        if (!(min2 <= 0.0f))
        {
            continue;
        }

        if (!((-reach) <= max2))
        {
            continue;
        }

        tile = playerprop->stan;

        if (!stanTestLineUnobstructed(&tile, playerprop->pos.x, playerprop->pos.z, prop->pos.x, prop->pos.z, CDTYPE_OBJS | CDTYPE_DOORS | CDTYPE_PATHBLOCKER, ducking, ducking, 0.0f, 1.0f))
        {
            continue;
        }

        if (tile != prop->stan) {
            continue;
        }

        hitpart = HIT_CHEST;

        if (currentPlayerGetCrouchPos() == CROUCH_HALF) {
            hitpart = HIT_GENERAL;
        }
        else if (currentPlayerGetCrouchPos() == CROUCH_SQUAT)
        {
            hitpart = HIT_GENERALHALF;
        }

        if (g_musicSfxBufferPtr && g_musicSfxBufferPtr);

        bullet_path_from_screen_center(&from, &vector, hand);
        mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), &vector);

        if (handles_shot_actors(chr, hitpart, &vector, item_id, 1))
        {
            recall_joy2_hits_edit_detail_edit_flag(item_id, prop, -1);
            hit = 1;
        }
    }

    if ((!hit) && (item_id == ITEM_FIST))
    {
        sndPlaySfx(g_musicSfxBufferPtr, PUNCHING_AIR_SFX, 0);
    }
}


void chraiDefaultWeaponFireHandler(s32);

/**
 * Address 0x7F03C0F0.
*/
void chraiCheckUseHeldItem(s32 hand)
{
    s32 item_id;
    s32 i;

    if (get_hands_firing_status(hand) != 0)
    {
        item_id = getCurrentPlayerWeaponId(hand);

        if (item_id == ITEM_TRIGGER)
        {
            trigger_remote_mine_detonation();
        }
        else if (item_id == ITEM_GRENADELAUNCH
            || item_id == ITEM_ROCKETLAUNCH
            || item_id == ITEM_GRENADE
            || item_id == ITEM_THROWKNIFE
            || item_id == ITEM_REMOTEMINE
            || item_id == ITEM_PROXIMITYMINE
            || item_id == ITEM_TIMEDMINE
            || item_id == ITEM_FLAREPISTOL
            || item_id == ITEM_PITONGUN
            || item_id == ITEM_BOMBCASE
            || item_id == ITEM_BUG
            || item_id == ITEM_MICROCAMERA
            || item_id == ITEM_GOLDENEYEKEY
            || item_id == ITEM_TOKEN
            || item_id == ITEM_PLASTIQUE
        )
        {
            // nothing to do
        }
        else if (item_id == ITEM_TANKSHELLS)
        {
            gunFireTankShell(hand);
        }
        else if (item_id == ITEM_FIST || item_id == ITEM_KNIFE)
        {
            chraiFistAttackHandler(hand, item_id);
        }
        else if (item_id == ITEM_SHOTGUN || item_id == ITEM_AUTOSHOT)
        {
            inc_curplayer_hitcount_with_weapon(item_id, SHOT_REGISTER_TOTAL);

            for (i=0; i<NUMBER_SHOTGUN_BULLETS; i++)
            {
                chraiDefaultWeaponFireHandler(hand);
            }
        }
        else if (item_id == ITEM_CAMERA)
        {
            objectiveTakePictureHandler();
        }
        else if (item_id == ITEM_WATCHMAGNETATTRACT)
        {
            g_CurrentPlayer->magnetattracttime = 0;
        }
        else
        {
            inc_curplayer_hitcount_with_weapon(item_id, SHOT_REGISTER_TOTAL);
            chraiDefaultWeaponFireHandler(hand);
        }
    }
}


/**
 * Address 0x7F03C294.
*/
void chraiCheckUseHeldItems(void)
{
    chraiCheckUseHeldItem(GUNRIGHT);
    chraiCheckUseHeldItem(GUNLEFT);
}


void propExecuteTickOperation(PropRecord *prop, TICKOP op)
{
    ObjectRecord *propobj;

    if (op == TICKOP_FREE)
    {
        if ((prop->type == PROP_TYPE_WEAPON) || (prop->type == PROP_TYPE_OBJ))
        {
            propobj = prop->obj;
            if (prop->obj->state & PROPSTATE_RESPAWN) //matches only if called directly (not propobj)
            {
                #ifndef VERSION_EU
                prop->timetoregen = 0x4B0;
                #else
                prop->timetoregen = 0x3E8;
                #endif
                propobj->runtime_bitflags |= RUNTIMEBITFLAG_00000800;
                propobj->runtime_bitflags &= ~RUNTIMEBITFLAG_REMOVE;
                propobj->state &= ~0x80;
                propobj->maxdamage = 0.0f;
                chrpropDeregisterRooms(prop);
                chrpropDisable(prop);
                return;
            }
        }
        chrpropDeregisterRooms(prop);
        chrpropDelist(prop);
        chrpropDisable(prop);
        chrpropFree(prop);
    }
    else if (op == TICKOP_DISABLE)
    {
        chrpropDeregisterRooms(prop);
        chrpropDelist(prop);
        chrpropDisable(prop);
    }
    else if (op == TICKOP_GIVETOPLAYER)
    {
        chrpropDeregisterRooms(prop);
        chrpropDelist(prop);
        chrpropDisable(prop);
        objDetach(prop);
        objFreeEmbedmentOrProjectile(prop);
        chrpropReparent(prop, getCurrentPlayerProp());
    }
}


PropRecord *propFindForInteract(void)
{
    PropRecord **ptr;
    s32 i;
    bool checkmore = TRUE;

    g_InteractProp = NULL;

    // Iterate onscreen list near to far
    for (ptr = g_LastOnScreenProp - 1; ptr >= g_OnScreenPropList; ptr--)
    {
        PropRecord *prop = *ptr;

        if (prop)
        {
            if (prop->type == PROP_TYPE_CHR)
            {
                // empty
            }
            else if (prop->type == PROP_TYPE_OBJ || prop->type == PROP_TYPE_WEAPON)
            {
                checkmore = objTestForInteract(prop);
            }
            else if (prop->type == PROP_TYPE_DOOR)
            {
                checkmore = doorTestForInteract(prop);
            }
            else if (prop->type == PROP_TYPE_EXPLOSION)
            {
                // empty
            }
            else if (prop->type == PROP_TYPE_SMOKE)
            {
                // empty
            }

            if (!checkmore)
            {
                break;
            }
        }
    }

    return g_InteractProp;
}


bool bond_interact_object(void)
{
    PropRecord *prop;
    TICKOP tickop;

    prop = propFindForInteract();
    tickop = TICKOP_NONE;

    if (prop)
    {
        switch (prop->type)
        {
            case PROP_TYPE_OBJ:
            case PROP_TYPE_WEAPON:
                tickop = propobjInteract(prop);
                break;
            case PROP_TYPE_DOOR:
                tickop = propdoorInteract(prop);
                break;
            case PROP_TYPE_CHR:
            case PROP_TYPE_PLAYER:
            case PROP_TYPE_EXPLOSION:
            case PROP_TYPE_SMOKE:
                break;
        }

        propExecuteTickOperation(prop, tickop);

        return FALSE;
    }

    return TRUE;
}


/**
* Returns true when the given prop isn't within 400 units of any player prop.
*/
s32 chrpropIsFarFromPlayers(PropRecord* prop)
{
    PropRecord* player_prop;
    coord3d pos_diff;
    s32 uninitialized; // needed for match
    s32 rc;
    s32 i;
    s32 player_count;

    player_count = getPlayerCount();
    rc = 1;

    for (i = 0; i < player_count; i++)
    {
        player_prop = g_playerPointers[i]->prop;
        pos_diff.x = player_prop->pos.x - prop->pos.x;
        pos_diff.y = player_prop->pos.y - prop->pos.y;
        pos_diff.z = player_prop->pos.z - prop->pos.z;
        if (sqrtf((pos_diff.x * pos_diff.x) + (pos_diff.y * pos_diff.y) + (pos_diff.z * pos_diff.z)) < 400.0f)
        {
            rc = 0;
            break;
        }
    }

    return rc;
}

