
/**
 * Can change global variables
 * - D_800413BC
 * - stanSavedColl_pntA
 * - stanSavedColl_pntB
 * - stanSavedColl_tile
 * - stanSavedColl_pointI
 * - stanSavedColl_posData
 *
 * US address 7F0B18B8.
 * Perfect Dark cdTestVolume (from context)
*/
s32 stanTestVolume(StandTile **arg0, f32 arg1, f32 arg2, f32 arg3, s32 cdtypes, f32 arg5, f32 arg6)
{
    s32 i; // stack ??
    f32 var_f20; // stack ??
    f32 var_f24; // stack ??
    s32 temp_v0; // stack ??
    s32 next; // stack ??

    s32 sp108;
    f32 temp_f0;  // stack ??
    s16 *sp100;
    s32 spFC;
    struct PropRecord *prop; // no stack
    s32 spA8[0x14];
    struct rect4f *polygon;
    s32 numvertices0;  // spa0
    f32 temp_f0_3; // stack ??
    f32 temp_f0_2; // stack ??
    f32 sp94;
    f32 sp90;

    s32 padding1;
    s32 padding2;

    sp108 = (arg6 <= arg5);

    spFC = 0;

    temp_v0 = sub_GAME_7F0B21B0(arg0, arg1, arg2, arg3, &spA8[0], &spFC, 20);
    if (temp_v0 >= 0)
    {
        return temp_v0;
    }


    if (spFC > 20)
    {
        #ifdef DEBUG
            osSyncPrintf("stanCircleLegalXFObjTypeY: %d rooms is more than %d\n",spFC,20);
        #endif
        spFC = 20;
    }

    stanSavedColl_posData = NULL;

    if (cdtypes)
    {
        if (sp108)
        {
            temp_f0 = stanGetPositionYValue(*arg0, arg1, arg2);
            arg5 += temp_f0;
            arg6 += temp_f0;
        }

        spA8[spFC] = -1;
        roomGetProps(&spA8[0]);

        for (sp100 = ptr_list_object_lookup_indices; *sp100 >= 0; sp100++)
        {
            prop = &g_Props[*sp100];

            if (propIsOfCdType(prop, cdtypes) != 0)
            {
                chraiGetCollisionBounds(prop, &polygon, &numvertices0, &sp94, &sp90);
                if ((numvertices0 > 0) && ((sp108 == 0) || ((sp90 <= arg5) && (arg6 <= sp94))))
                {
                    var_f24 = -1.0f;

                    i=0;
                    while(1)
                    {
                        next = (i + 1) % numvertices0;

                        var_f20 = stanGetSignedPointLineDistance(polygon->points[i].f[0], polygon->points[i].f[1], polygon->points[next].f[0], polygon->points[next].f[1], arg1, arg2);

                        if (var_f20 < 0.0f)
                        {
                            var_f20 = -var_f20;
                        }

                        if (var_f24 < var_f20)
                        {
                            temp_f0_2 = distBetweenPoints2d(polygon->points[i].f[0], polygon->points[i].f[1], arg1, arg2);
                            temp_f0_3 = distBetweenPoints2d(polygon->points[next].f[0], polygon->points[next].f[1], arg1, arg2);

                            if ((var_f20 < arg3)
                                && (
                                    (temp_f0_2 < arg3)
                                    || (temp_f0_3 < arg3)
                                    || (stanPointProjectsOntoEdge(polygon->points[i].f[0], polygon->points[i].f[1], polygon->points[next].f[0], polygon->points[next].f[1], arg1, arg2) != 0)))
                            {
                                D_800413BC = 1;
                                var_f24 = var_f20;

                                stanSavedColl_pntA.f[0] = polygon->points[i].f[0];
                                stanSavedColl_pntA.f[1] = polygon->points[i].f[1];
                                stanSavedColl_pntB.f[0] = polygon->points[next].f[0];
                                stanSavedColl_pntB.f[1] = polygon->points[next].f[1];
                                stanSavedColl_tile = NULL;
                                stanSavedColl_pointI = 0;
                                stanSavedColl_posData = prop;
                            }
                        }

                        if (next == 0)
                        {
                            break;
                        }

                        i = next;
                    }

                    if (var_f24 > -1.0f)
                    {
                        return 2;
                    }
                }
            }
        }
    }

    return -2;
}



//stanResetHits
void stanResetHits(void) {
    stanSavedColl_tile = 0;
    stanSavedColl_pointI = 0;
    D_800413BC = 0;
}

StandTile *sub_GAME_7F0B1CE0(void)
{
    #ifdef DEBUG
        osSyncPrintf("Don\'t call stanCircleLegalHit()!\n");
    #endif
    return stanSavedColl_tile;
}

s32 sub_GAME_7F0B1CEC(void)
{
    #ifdef DEBUG
        osSyncPrintf("Don\'t call stanCircleLegalHitEdge()!\n");
    #endif

    return stanSavedColl_pointI;
}


void getTileEdgePoints(StandTile *tile, s32 pointI, coord3d *currPntRtn, coord3d *nextPointRtn)
{
    f32 scale;

    scale = inv_level_scale;

    currPntRtn->x = tile->points[pointI].x * scale;
    currPntRtn->y = tile->points[pointI].y * scale;
    currPntRtn->z = tile->points[pointI].z * scale;

    /**
     * This line could potentially become:
     * pointI = (pointI + 1) % STAN_POINT_COUNT(tile);
     * 
     * If STAN_POINT_COUNT were redefined as:
     * #define STAN_POINT_COUNT(tile) (((tile)->tail.half >> 12) & 0xf)
     * Something to consider?
     */
    pointI = (pointI + 1) % ((tile->tail.half >> 12) & 0xf);

    nextPointRtn->x = tile->points[pointI].x * scale;
    nextPointRtn->y = tile->points[pointI].y * scale;
    nextPointRtn->z = tile->points[pointI].z * scale;
}


/**
 * Traverses linked stan tiles that intersect a circle at the given X/Z
 * position. The callbacks can observe visited tiles, reject linked edges, or
 * allow traversal to continue after encountering a blocking edge.
 *
 * @return STAN_COLLISION_FOUND when a blocking edge is found,
 * STAN_COLLISION_TRAVERSAL_LIMIT when the tile stack limit is reached, or
 * STAN_COLLISION_NONE when traversal completes without a collision.
 */
StanCollisionResult sub_GAME_7F0B1DDC(StandTile **startTile, f32 x, f32 z, f32 radius, standTileLocusCallback_A_t callbackA, standTileLocusCallback_B_t callbackB, standTileLocusCallback_C_t callbackC, struct StandTileLocusCallbackRecord *record)
{
    s32 i;
    /* El limite de abajo (cat >= 41) se comprueba despues de recorrer una baldosa entera, que
     * puede apilar una vecina por cada uno de sus hasta 15 lados: hacen falta 41 + 15 huecos.
     * Con 39 el resto caia sobre la pila del llamador (en el marco de IDO habia sitio). */
    StandTile *tileStack[41 + 15];
    StandTile *tile;
    StandTile *linkedTile;
    s32 visitedCount;
    s32 cat;
    s32 pointI;
    s32 pointINext;
    s32 nextPointI;
    f32 edgeDist;
    f32 pointDistA;
    f32 pointDistB;

    /* Un objeto en un pad sin casilla (fuera de la malla de colision) no tiene desde donde
     * recorrer: el bucle leia la cabecera de la direccion 0, una excepcion de TLB en el EE. */
    if (*startTile == NULL)
    {
        return STAN_COLLISION_NONE;
    }

    x *= level_scale;
    z *= level_scale;
    radius *= level_scale;
    visitedCount = 0;
    cat = 1;
    tileStack[0] = *startTile;

    do
    {
        tile = tileStack[visitedCount++];
        pointI = 0;

        if (callbackA != NULL)
        {
            callbackA(tile, record);
        }

        if (((tile->tail.half >> 12) & 0xf) > 0)
        {
            do
            {
                pointINext = pointI;
                do
                {
                    i = cat;
                    pointINext = pointINext + 1;
                    if (i);

                    nextPointI = pointINext;
                    nextPointI %= (tile->tail.half >> 12) & 0xf;
                    edgeDist = getShortest2dDispToInfTileEdge(tile, pointI, x, z);
                    pointDistA = distToTilePnt2D(tile, pointI, x, z);
                    pointDistB = distToTilePnt2D(tile, nextPointI, x, z);

                    if (edgeDist < radius && (pointDistA < radius || pointDistB < radius || stanPointProjectsOntoTileEdge(tile, pointI, x, z)))
                    {
                        if ((callbackB == NULL || !callbackB(tile, pointI, edgeDist, pointDistA, pointDistB, record)) && (tile->points[pointI].link >> 4))
                        {
                            linkedTile = ((u32) standTileStart) + (tile->points[pointI].link << 3);
                            for (i = cat - 1; i >= 0; i--)
                            {
                                if (linkedTile == tileStack[i])
                                {
                                    goto next_point;
                                }
                            }
                            tileStack[cat] = linkedTile;
                            cat++;
                            goto next_point;
                        }

                        stanSavedColl_tile = tile;
                        stanSavedColl_pointI = pointI;
                        if (callbackC != NULL && callbackC(tileStack, cat, record) == 1)
                        {
                            goto next_point;
                        }
                        return STAN_COLLISION_FOUND;
                    }
                    next_point:
                    pointI = pointINext;
                }
                while (FALSE);
            }
            while (pointINext < (((*tile).tail.half >> 12) & 0xf));
        }

#ifdef DEBUG
        if (cat>= 0x190)
        {
            osSyncPrintf("cat=%d !!!!!!!!!!!!!!!!!!!! NEED TO INCREASE ARRAY SIZE\n",cat);
        }
#endif
        // if (cat >= 0x320)
        // {
        //     return 5; //error value?
        // }

        if (((u32) cat) >= 41)
        {
            return STAN_COLLISION_TRAVERSAL_LIMIT;
        }
    }
    while (visitedCount < cat);

    visitedCount = radius;

    if (callbackC != NULL)
    {
        if (visitedCount);
        callbackC(tileStack, cat, record);
    }

    return STAN_COLLISION_NONE;
}




s32 sub_GAME_7F0B20D0(StandTile **tileStack, f32 target_x, f32 target_z, f32 unknown) {
    return sub_GAME_7F0B1DDC(tileStack, target_x, target_z, unknown, NULL, NULL, NULL, NULL);
}


/**
 * Address: 7F0B2110
 * 
 * Callback for stan locus traversal.
 * 
 * Adds the current tile's room ID to the caller-provided room list if it
 * has not already been recorded. The callback always returns 0 so traversal
 * continues.
 */
s32 stanLocusAddTileRoomIfNew(StandTile *tile, struct StandTileLocusCallbackRecord *rec)
{
    s32 roomCount;
    s32 room;
    StandTile *t;
    struct StandTileLocusCallbackRecord *record;
    s32 i;
    s32 *ptr;
    
    record = rec;
    i = 0;
    roomCount = record->count;
    t = tile;
    
    // Only search for duplicates if more than 0 rooms have been collected.
    if (roomCount > 0)
    {
        room = t->room;
        ptr = record->rooms;
        
        //If the tile's room is already in the room list, return immediately.
        do
        {
            if (room == (*ptr))
            {
                return 0;
            }
            
            i++;
            ptr++;
        }
        while (i < record->count);
    }
    
    // The room has not been collected yet so append it.
    if (roomCount < rec->bufMax)
    {
        rec->rooms[roomCount] = tile->room;
        rec->count = rec->count + 1;
    }
    
    return 0;
}


s32 incrNearEdgeCount(StandTile **tileStack, s32 stackHeight, struct StandTileLocusCallbackRecord* data) {
    data->nearEdgeCount += 1;
    return 1;
}


/**
 * Address: 7F0B21B0
 */
s32 sub_GAME_7F0B21B0(StandTile **tileStack, f32 target_x, f32 target_z, f32 radius, s32 *rooms, s32 *count_rtn, s32 bufMax)
{
    struct StandTileLocusCallbackRecord data;
    s32 rtn;

    data.rooms = rooms;
    data.count = 0;
    data.bufMax = bufMax;
    data.nearEdgeCount = 0;

    rtn = sub_GAME_7F0B1DDC(tileStack, target_x, target_z, radius,
        stanLocusAddTileRoomIfNew, NULL, incrNearEdgeCount, &data
    );

    *count_rtn = data.count;

    if (1 < data.nearEdgeCount) {
        return 2;
    }

    return rtn;
}


/**
 * Address 0x7F0B2244.
*/
s32 stanIsSpecialBit1Set(StandTile *arg0, struct StandTileLocusCallbackRecord *arg1)
{
    s32 val = arg0->mid.half >> 0xC;
    if (g_StanTileSpecialFlags[val] & STANTILEFLAG_FORCECROUCH)
    {
        arg1->rooms = 1;
    }

    return 0;
}


/**
 * Address: 7F0B2274
 */
s32 stanCheckLinkedSpecialTile(StandTile *tile, s32 pointIdx, s32 arg2, s32 arg3, s32 arg4, s32 *outFlags)
{
    u16 link;
    StandTile *target;
    s32 mid;

    link = tile->points[pointIdx].link;

    if ((link >> 4) != 0) {
        target = (StandTile *)(link + (StandTile *)standTileStart);

        mid = target->mid.half;

        if (g_StanTileSpecialFlags[mid >> 0xc] & STANTILEFLAG_FORCECROUCH) {
            outFlags[0] = 1;
            return 1;
        }

        mid = target->mid.half;

        if (g_StanTileSpecialFlags[mid >> 0xc] & STANTILEFLAG_LADDER) {
            dword_CODE_bss_8007BA0C = target;
            outFlags[1] = 1;
            return 0;
        }
    }

    return 0;
}


/**
 * Address 0x7F0B2314.
*/
s32 stanTileDistanceRelated(StandTile **arg0, f32 arg1, f32 arg2, f32 arg3, struct StandTileLocusCallbackRecord *arg4)
{
    s32 i;

    // HACK:
    for(i=0;;)
    {
        ((s32*)arg4)[i+0] = 0;
        ((s32*)arg4)[i+1] = 0;
        ((s32*)arg4)[i+2] = 0;
        ((s32*)arg4)[i+3] = 0;
        i+=4;
        if (i>PALABRAS_REGISTRO_LOCUS - 1) break;
    }

    // maybe something like:
    /*
    for(i=0;i<3;i++)
    {
        arg4[i].unk00 = 0;
        arg4[i].count = 0;
        arg4[i].bufMax = 0;
        arg4[i].nearEdgeCount = 0;
    }
    */

    return sub_GAME_7F0B1DDC(arg0, arg1, arg2, arg3, stanIsSpecialBit1Set, stanCheckLinkedSpecialTile, NULL, arg4);
}


s32 stanGetLocusField0(struct StandTileLocusCallbackRecord *arg0)
{
    return arg0->rooms;
}


s32 stanGetLocusCount(struct StandTileLocusCallbackRecord *arg0)
{
    return arg0->count;
}


/**
 * Address: 7F0B23AC
 */
void stanGetTileOrderedPointWorldPos(StandTile *tile, s32 pointnum, coord3d *out)
{
    StandTilePoint *point;
    f32 scale;

    pointnum = tile->tail.half >> (8 - (pointnum * 4));

    point = &tile->points[pointnum & 0xf];

    scale = inv_level_scale;

    out->x = point->x * scale;
    out->y = point->y * scale;
    out->z = point->z * scale;
}


void stanGetMoveBondCollisionTiles(StandTile **tile1, StandTile **tile2, coord3d *coords)
{
    StandTile *curtileStore;
    StandTile *baseTile;
    StandTile *linktile;
    s32 curtilePointI;
    s32 i;
    s32 j;
    s32 k;
    s32 target;

    baseTile = dword_CODE_bss_8007BA0C;

    target = baseTile->tail.hdrTail.pointCount & 0xf;

    i = 0;

    if (i < target)
    {
        do
        {
            linktile = (StandTile *)((u8 *)standTileStart + (baseTile->points[i].link << 3));

            if ((baseTile->points[i].link >> 4) != 0)
            {
                s32 linkTileMid;
            
                linkTileMid = linktile->mid.half;
            
                if (g_StanTileSpecialFlags[linkTileMid >> 12] & STANTILEFLAG_LADDER)
                {
#ifdef DEBUG
                    assert(getsides(linktile) == 3);
#endif
                    curtilePointI = (i + 2) % 3;
            
                    *tile1 = baseTile;
                    *tile2 = linktile;
            
                    j = 0;
                    curtileStore = baseTile;

                    while (1)
                    {
                        for (k = 0; k < 3; k++)
                        {
                            stanGetTileOrderedPointWorldPos(
                                linktile,
                                ((j >> 2) + k) % 3,
                                (coord3d *)((s32)coords + (((j + k) & 3) * 0xc)));
                        }

                        stanGetTileOrderedPointWorldPos(
                            curtileStore,
                            curtilePointI,
                            (coord3d *)((s32)coords + (((j + 3) & 3) * 0xc)));

                        j++;

                        if (j == 12)
                        {
#ifdef DEBUG
                            osSyncPrintf("rotate==12\n");
#endif
                            break;
                        }

                        if (!(coords[2].y < coords[0].y)
                                && !(coords[2].y < coords[1].y)
                                && !(coords[3].y < coords[0].y)
                                && !(coords[3].y < coords[1].y))
                        {
                            break;
                        }
                    }

                    return;
                }
            }

            i++;

            if (i < target)
            {
                continue;
            }

            break;
        }
        while (TRUE);
    }
#ifdef DEBUG
    osSyncPrintf("Ladder %s has no neighbouring ladder stan\n", GetStanRoomID(baseTile));
#endif
}


/**
 * Address: 7F0B260C
 * 
 * Callback function.
 * 
 * For a given edge, return true if the edge is vertically above yThreshold.
 */
bool stanLocusEdgeIsAboveY(StandTile *tile, s32 edgeIndex, f32 edgeDist, f32 distToPointA, f32 distToPointB, f32 *yThreshold)
{
    s32 nextIndex;
    s32 pointCount;
    f32 *threshold;
    s32 pointCountReload;

    threshold = yThreshold;

    if (*yThreshold < (f32)tile->points[edgeIndex].y)
    {
        /**  
         * The duplicated point count calculation is required for matching.
         * This is really just nextIndex = (edgeIndex + 1) % pointCount;
         */
        pointCount = (tile->tail.half >> 12) & 0xf;
        pointCountReload = (tile->tail.half >> 12) & 0xf;

        nextIndex = (edgeIndex + 1) % pointCount;

        pointCount = pointCountReload;

        if (*threshold < (f32)tile->points[nextIndex].y)
        {
            return TRUE;
        }
    }

    return FALSE;
}


/**
 * US address 7F0B26B8.
*/
s32 stanTestLocusEdgeAboveY(StandTile **tile, f32 target_x, f32 target_z, f32 radius, f32 yThreshold)
{
    f32 data;

    data = yThreshold * level_scale;


    return sub_GAME_7F0B1DDC(tile, target_x, target_z, radius, NULL, stanLocusEdgeIsAboveY, NULL, (struct StandTileLocusCallbackRecord*)&data);
}


typedef struct BfsSearchLocals {
    StandTile **stackptr;
    s32 pad48;
    s32 pad4c;
    s32 pad50;
    s32 pad54;
    s32 lastnumtiles;
} BfsSearchLocals;


// Horrifc BFS on tiles
//
// Four things look like they could be improved
// 1. The outer loop always restarts at bfsTileStack[0].
//    The next 'wave' will process tiles it already scanned in the second wave
//    Neighbors are checked again needlessly
//    This has a high cost if the waypoint the game is trying to find
//    is far away on the stans
//    Should reset to the previous value of loc.lastnumtiles
// 2. 'seenCount' can become really big because it's all the stans discovered so far
//    Neighbor checks thus become exponentially expensive
//    There could be a faster way to check that a stan was already visited
// 3. The closest pad to a tile is something that could be precomputed
//    because it's static and never changes at run-time
// 4. This function is called at one single location and the second arg
//    is always the same. It could return the result from tilePred already.
StandTile *stanFillSearch(StandTile *starttile, tilePredicate_t predicate) // stanFillSearch is the canonical name for this function
{
    StandTile **stackbase;
    BfsSearchLocals loc;
    StandTile **tileStartAddr;
    StandTilePoint *point;
    StandTile *linkedtile;
    s32 seenCount;
    s32 pointindex;
    s32 pointcount;
    s32 link;
    s32 i;
    s32 stackindex;
    StandTile **tileStack;

    /* Un personaje sin casilla no tiene desde donde buscar: el llamador trata NULL como "sin
     * camino" y la busqueda leia la cabecera de la direccion 0. */
    if (starttile == NULL)
    {
        return NULL;
    }

    if (predicate(starttile))
    {
        return starttile;
    }

    tileStartAddr = &standTileStart;

    // Add the starting tile to the discovered tile stack.
    bfsTileStack[0] = starttile;
    seenCount = 1;

    // Process the discovered tiles in waves. loc.lastnumtiles is the number of tiles that existed at the beginning of the current wave.
    for (loc.lastnumtiles = 1, tileStack = bfsTileStack, stackbase = tileStack;; loc.lastnumtiles = seenCount)
    {
        stackindex = 0;

        if (seenCount > 0)
        {
            // This restarts at the beginning of the stack for every wave rather than beginning at the new frontier.
            loc.stackptr = tileStack;

            do
            {
                pointindex = 0;
                starttile = *loc.stackptr;
                point = (StandTilePoint *)starttile;
                pointcount = (starttile->tail.half >> 12) & 0xf;

                // Loop over the tile's linked points.
                if (pointcount > 0)
                {
                    do
                    {
                        link = point[1].link;

                        // This assignment is logically redundant but needed for matching.
                        tileStartAddr = &standTileStart;

                        // Keep this expression as written. Simplifying it to "link << 3" changes register usage.
                        linkedtile = (StandTile *)(((u8 *)(*tileStartAddr)) + (link << ((0, 3))));

                        // A zero high portion indicates that there is no valid linked tile to visit.
                        if ((link >> 4) != 0)
                        {
                            // Loop to see if this is a new tile (disgusting)
                            for (i = 0; i < seenCount; i++)
                            {
                                if (linkedtile == tileStack[i])
                                {
                                    goto nextpoint;
                                }
                            }

                            // Return as soon as a matching tile is found.
                            if (predicate(linkedtile))
                            {
                                return linkedtile;
                            }

                            // Add the newly discovered tile to the stack.
                            stackbase[seenCount] = linkedtile;
                            seenCount++;

                            if ((u32)seenCount >= 351)
                            {
                                #ifdef DEBUG
                                    osSyncPrintf("Out of confs[] in stanFillSearch()\n");
                                #endif
                                return 0;
                            }

                            pointcount = (starttile->tail.half >> 12) & 0xf;
                        }

nextpoint:
                        pointindex++;
                        point++;
                    }
                    while (pointindex < pointcount);
                }

                stackindex++;
                loc.stackptr++;
            }
            while (stackindex < loc.lastnumtiles);
        }

        if (predicate || tileStartAddr);

        // We only continue if we made progress with this iteration
        if (seenCount != loc.lastnumtiles)
        {
            // This is logically redundant because both pointers refer to bfsTileStack, but it's still needed for matching.
            stackbase = tileStack;

            continue;
        }

        // No new tiles were discovered so the search is exhausted.
        return 0;
    }
}


/**
 * @param pntA: out parameter, will contain stanSavedColl_pntA (x,z)
 * @param pntB: out parameter, will contain stanSavedColl_pntB (x,z)
 */
bool getCollisionEdge_maybe(coord3d *pntA, coord3d *pntB)
{
    if (stanSavedColl_tile)
    {
        getTileEdgePoints(stanSavedColl_tile, stanSavedColl_pointI, pntA, pntB);

        return TRUE;
    }
    else
    {
        if (D_800413BC)
        {
            pntA->x = stanSavedColl_pntA.f[0];
            pntA->y = 0;
            pntA->z = stanSavedColl_pntA.f[1];

            pntB->x = stanSavedColl_pntB.f[0];
            pntB->y = 0;
            pntB->z = stanSavedColl_pntB.f[1];

            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }
}



void setLevelScale(f32 ls)
{
    level_scale = ls;
    inv_level_scale = (1.0f / ls);
    #ifdef DEBUG
    if (level_scale != 1.0)
    {
        osSyncPrintf("%5.2fm squared total area\n", /*lots of math*/ 1* inv_level_scale * inv_level_scale * 0.01 * 0.01);
        //...
        osSyncPrintf("%5.2fm squared BB extent\n\n",/*more maths*/ 1 * inv_level_scale * inv_level_scale * 0.01 * 0.01);
    }
    #endif
    return;
}




/**
 * Calculates y value on a tile, according to (x,z) position.
 *
 * Address 0x7F0B2970.
 */
f32 stanGetPositionYValue(StandTile *tile, f32 p_x, f32 p_z)
{
    f32 a[3]; // sp 132, vector a
    f32 b[3]; // sp 120, vector b
    s64 cp[3]; // sp 96, cross product vector (a x b)
    s64 rsum;
    s32 temp_a3;
    s32 temp_t6;
    s32 temp_t7;

    /* Sin casilla (pad fuera de la malla) no hay plano: leer sus puntos era una excepcion de TLB. */
    if (tile == NULL)
    {
        return 0.0f;
    }

    p_x *= level_scale;
    temp_t6 = STAN_TAIL_D(tile);
    temp_t7 = STAN_TAIL_C(tile);
    temp_a3 = STAN_TAIL_POINT_COUNT(tile);
    p_z *= level_scale;

    a[0] = (f32) (tile->points[temp_t7].x - tile->points[temp_t6].x);
    a[1] = (f32) (tile->points[temp_t7].y - tile->points[temp_t6].y);
    a[2] = (f32) (tile->points[temp_t7].z - tile->points[temp_t6].z);

    b[0] = (f32) (tile->points[temp_a3].x - tile->points[temp_t6].x);
    b[1] = (f32) (tile->points[temp_a3].y - tile->points[temp_t6].y);
    b[2] = (f32) (tile->points[temp_a3].z - tile->points[temp_t6].z);

    // implicit call to __f_to_ll
    // This is the cross product, a x b
    cp[0] = (s64)((a[1] * b[2]) - (a[2] * b[1]));
    cp[1] = (s64)((a[2] * b[0]) - (a[0] * b[2]));
    cp[2] = (s64)((a[0] * b[1]) - (a[1] * b[0]));

    // implicit call to __ll_mul
    rsum = ((s64)cp[0] * (s64)tile->points[temp_t6].x)
        + ((s64)cp[1] * (s64)tile->points[temp_t6].y)
        + ((s64)cp[2] * (s64)tile->points[temp_t6].z);

    // don't divide by zero
    if (cp[1] == 0)
    {
        return (f32) tile->points[temp_t6].y * inv_level_scale;
    }

    return (f32) ((((f64)(rsum) - ((f64) p_x * (f64)cp[0])) - ((f64) p_z * (f64)cp[2])) / (f64)(cp[1])) * inv_level_scale;
}


void copy_tile_RGB_as_24bit(StandTile *tile, f32 p_x, f32 p_z, u8 *rtn)
{
    u8 B;
    u8 C;
    u8 D;

    /* Sin casilla no hay luz que copiar: blanco deja el color del objeto como esta. */
    if (tile == NULL)
    {
        rtn[0] = rtn[1] = rtn[2] = 0xFF;
        return;
    }
    B = (tile->mid.half >> 0x8) & 0xF;
    C = (tile->mid.half >> 0x4) & 0xF;
    D = (tile->mid.half >> 0x0) & 0xF;
    rtn[0] = (B << 0x4) | B;
    rtn[1] = (C << 0x4) | C;
    rtn[2] = (D << 0x4) | D;
}


/**
 * Address: 7F0B2C74
 */
void stanGetTileHeaderCYBounds(StandTile *tile, f32 *out)
{
    f32 y0;
    f32 y1;
    f32 y2;
    f32 min;
    f32 max;

     /*
     * This seems like a bug.
     * The function is structured like it wants the min/max Y of the
     * three packed indices headerC/headerD/headerE, but
     * all three reads use headerC: (tail >> 8) & 0xf.
     * 
     * Ultimately the function call chain leads nowhere so this is
     * dead code and the bug doesn't matter.
     */
    y0 = (f32)tile->points[(tile->tail.half >> 8) & 0xf].y;
    y1 = (f32)tile->points[(tile->tail.half >> 8) & 0xf].y;
    y2 = (f32)tile->points[(tile->tail.half >> 8) & 0xf].y;

    min = y1;

    if (y0 < y1)
    {
        min = y0;
    }

    if (y2 < min)
    {
        min = y2;
    }

    max = y0;

    if (y0 < y1)
    {
        max = y1;
    }

    if (max < y2)
    {
        max = y2;
    }

    out[0] = min * inv_level_scale;
    out[1] = max * inv_level_scale;
}


/**
 * Address: 7F0B2D14
 */
f32 stanGetTileHeaderCMinY(StandTile *tile) {
    f32 vs[2];

    stanGetTileHeaderCYBounds(tile, vs);
    return vs[0];
}


void debugStanView(s8 joyX, s8 joyY, u16 joyBtns) {
    return;
}

