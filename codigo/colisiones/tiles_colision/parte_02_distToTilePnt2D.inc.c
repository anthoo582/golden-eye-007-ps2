
f32 distToTilePnt2D(StandTile *tile,int pntI,f32 p_x,f32 p_z)
{
  f32 len;

  p_x -= (f32)tile->points[pntI].x;
  p_z -= (f32)tile->points[pntI].z;
  return sqrtf(p_x * p_x + p_z * p_z);
}


/**
 * Unreferenced.
 */
f32 sub_GAME_7F0B00C4(StandTile *tile, s32 pntI, f32 p_x, f32 p_z)
{
    p_x *= level_scale;
    p_z *= level_scale;

    p_x -= tile->points[pntI].x;
    p_z -= tile->points[pntI].z;

    return sqrtf((p_x * p_x) + (p_z * p_z)) * inv_level_scale;
}


/**
 * Address: 7F0B0140
 * 
 * Unreferenced.
 */
f32 stanPointDot2D(StandTile *tile, s32 index, f32 x, f32 z)
{
    StandTilePoint *point;

    point = &tile->points[index];

    x *= level_scale;
    z *= level_scale;

    return (((f32)point->z * z) + (x * (f32)point->x)) * inv_level_scale;
}


/**
 * Address: 7F0B0198
 * 
 * Returns true if the perpendicular projection of the X/Z point onto the
 * tile edge's infinite line falls between the edge endpoints.
 *
 * Example:
 *
 *     A -------- B
 *          |
 *          |
 *          P
 *
 * P is not on the edge, but its projection lands between A and B.
 */
bool stanPointProjectsOntoTileEdge(StandTile *tile, s32 edgeIndex, f32 p_x, f32 p_z)
{
    StandTilePoint *point;
    f32 edgeXCopy;
    f32 startX;
    f32 startZ;
    f32 edgeX;
    f32 edgeZ;
    StandTilePoint *nextPoint;

    point = &tile->points[edgeIndex];

    startX = point->x;
    startZ = point->z;

    edgeIndex = (edgeIndex + 1) % ((tile->tail.half >> 12) & 0xf);

    point = (nextPoint = &tile->points[edgeIndex]);

    edgeX = point->x;
    edgeX = edgeX - startX;

    edgeZ = point->z;
    edgeZ = edgeZ - startZ;

    p_x -= startX;
    p_z -= startZ;

    edgeXCopy = edgeX;

    startZ = (edgeXCopy * edgeXCopy) + (edgeZ * edgeZ);
    startX = (p_x * edgeXCopy) + (p_z * edgeZ);

    edgeZ = startX;

    return ((startZ < edgeZ) && (edgeZ < 0.0f))
        || ((0.0f < edgeZ) && (edgeZ < startZ));
}


// Determines if inside (presumably - it effectively does an && of the checks on signs of cross products)
//   based on the 3 edges. So probably only for triangular tiles.
s32 isPointInsideTriStandTile_Maybe(StandTile *tile, f32 p_x, f32 p_z)
{
    f32 disp;
    s32 i;

    for (i = 0; i != 3; i++)
    {
        disp = getShortest2dDispToInfTripleEdge(tile,i,p_x,p_z);
        if (disp < 0) {
            return 0;
        }
    }

    return 1;
}



s32 isPointInsideTriStandTileUnscaled_Maybe(StandTile *tile, f32 p_x, f32 p_z)
{
    f32 disp;
    s32 i;

    for (i = 0; i != 3; i++)
    {
        disp = getShortest2dDispToInfTripleEdgeUnscaled(tile,i,p_x,p_z);
        if (disp < 0) {
            return 0;
        }
    }

    return 1;
}


/*
* Address: 0x7F0B0400
*/
f32 sub_GAME_7F0B0400(StandTile *tile, s32 start3index, f32 p_x, f32 p_z)
{
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f14;
    s32 var_a0;
    s32 padding;

    f32 tempf;
    s32 extra_padding[2];

    #ifdef DEBUG
    assert(ei<getsides(sf));
    #endif

    /* Sin casilla no hay arista (leer sus puntos era una excepcion de TLB en el EE). */
    if (tile == NULL) {
        return 0.0f;
    }

    var_a0 = (start3index != 2) ? start3index + 1 : 0;

    start3index = (tile->tail.half >> (8 - (start3index << 2))) & 0xF;
    var_a0 = (tile->tail.half >> (8 - (var_a0 << 2))) & 0xF;

    temp_f2 = (f32)(tile->points[var_a0].x - tile->points[start3index].x);
    temp_f14 = (f32)(tile->points[var_a0].z - tile->points[start3index].z);

    temp_f0 = sqrtf((temp_f2 * temp_f2) + (temp_f14 * temp_f14));

    if (temp_f0 == 0.0f) {
        return 0.0f;
    }

    #ifdef DEBUG
    assert(d>0.0f);
    #endif

    tempf = (temp_f14 * (p_x - tile->points[start3index].x)) + ((p_z - tile->points[start3index].z) * -temp_f2);
    return tempf / temp_f0;
}




bool stanTestPointWithinTileBoundsMaybe(StandTile *tile, f32 p_x, f32 p_z)
{
    f32 unk;
    s32 i;

    p_x *= level_scale;
    p_z *= level_scale;

    for (i = 0; i != 3; i++)
    {
        unk = sub_GAME_7F0B0400(tile, i, p_x, p_z);

        if (unk < -2)
        {
            return FALSE;
        }
    }

    return TRUE;
}



// A->B ACWS returns 1, CWS (including opposite) returns -1.
// Identical direction and |A| >= |B| returns 0
int getRotationalDirectionBetween(f32 a_x,f32 a_z,f32 b_x,f32 b_z)
{
    // The main 2 cases : return the sign of AxB where it's non-zero
    if (a_z * b_x < a_x * b_z) {
        return 1;
    }
    if (a_x * b_z < a_z * b_x) {
        return -1;
    }

    // [AxB == 0 now]

    // If the vectors are opposite, default to clockwise
    if ((a_x * b_x < 0) || (a_z * b_z < 0)) {
      return -1;
    }

    // If A is shorter, return anti-clockwise
    if (a_x * a_x + a_z * a_z < b_x * b_x + b_z * b_z) {
        return 1;   // ACWS
    }

    // Identical direction, |A| >= |B|
    return 0;
}


/**
 * Address: 7F0B0688
 * 
 * Test if two 2D line segments intersect.
 * 
 * Segment 1 runs from start1 -> end1. Segment 2 runs from start2 -> end2.
 * 
 * This function acts as a gate for calculateSegmentIntersectionFraction,
 * so callers can decide if it's worth computing where along segment 1 the crossing lands.
 */
bool doSegmentsIntersect(f32 start1X, f32 start1Z, f32 end1X, f32 end1Z, f32 start2X, f32 start2Z, f32 end2X, f32 end2Z)
{
    s32 unused1;
    s32 unused2;
    f32 start1RelX;
    f32 start1RelZ;
    f32 seg1Dx;
    f32 seg1Dz;
 
    start1RelX = start1X - start2X;
    start1RelZ = start1Z - start2Z;
    seg1Dx = end1X - start1X;
    seg1Dz = end1Z - start1Z;
 
    return
        (
            (getRotationalDirectionBetween(seg1Dx, seg1Dz, -start1RelX, -start1RelZ)
            * getRotationalDirectionBetween(seg1Dx, seg1Dz, end2X - start1X, end2Z - start1Z)) < 1)
        &&
        (
            (getRotationalDirectionBetween(end2X - start2X, end2Z - start2Z, start1RelX, start1RelZ)
            * getRotationalDirectionBetween(end2X - start2X, end2Z - start2Z, end1X - start2X, end1Z - start2Z)) < 1)
        ;
}


#if defined(LEFTOVERDEBUG)
s32 sub_GAME_7F0B07BC(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                      f32 arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8) {
    f32 a_x;
    f32 a_z;
    f32 b_x;
    f32 b_z;
    f32 c_x;
    f32 c_z;

    s32 val1;
    s32 unused4;
    s32 rc;
    s32 unused5;
    s32 unused6;
    s32 val2;
    s32 unused7;
    s32 unused8;
    s32 tmp;

    rc = 1;

    b_x = arg0 - arg4;
    b_z = arg1 - arg5;
    a_x = arg2 - arg0;
    a_z = arg3 - arg1;

    tmp = getRotationalDirectionBetween(a_x, a_z, -b_x, -b_z);
    val1 = tmp * getRotationalDirectionBetween(a_x, a_z, arg6 - arg0, arg7 - arg1);

    c_x = arg6 - arg4;
    c_z = arg7 - arg5;

    tmp = getRotationalDirectionBetween(c_x, c_z, b_x, b_z);
    val2 = tmp * getRotationalDirectionBetween(c_x, c_z, arg2 - arg4, arg3 - arg5);

    if (val1 >= arg8) {
        rc = 0;
    }

    if (val2 >= arg8) {
        rc = 0;
    }

    return rc;
}
#else
s32 sub_GAME_7F0B07BC(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8) {
    f32 a_z;
    f32 a_x;
    f32 b_z;
    f32 b_x;
    f32 c_x;

    s32 val2;
    s32 val1;
	f32 c_z;
    s32 rc;

    rc = 1;

    b_x = -(arg0 - arg4);
    b_z = -(arg1 - arg5);
	a_x = (arg2 - arg0);
    a_z = (arg3 - arg1);
    c_x = arg6 - arg0;
    c_z = arg7 - arg1;
    val1 = getRotationalDirectionBetween(a_x, a_z, b_x, b_z) * getRotationalDirectionBetween(a_x, a_z, c_x, c_z);

	a_x = (arg6 - arg4);
    a_z = (arg7 - arg5);
    b_x = (arg0 - arg4);
    b_z = (arg1 - arg5);
    c_x = arg2 - arg4;
    c_z = arg3 - arg5;

    val2 = getRotationalDirectionBetween(a_x, a_z, b_x, b_z) * getRotationalDirectionBetween(a_x, a_z, c_x, c_z);

    if (val1 >= arg8) {
        rc = 0;
    }

    if (val2 >= arg8) {
        rc = 0;
    }
    return rc;
}
#endif


bool sub_GAME_7F0B0914(StandTile **tileStack, f32 start_x, f32 start_z, f32 dest_x, f32 dest_z, standTileWalkCallback_t callback, struct StandTileWalkCallbackRecord *callbackData)
{
    StandTile *tile;
    StandTile *previousTile;
    StandTile *previousPreviousTile;
    StandTile *linkedTile;
    StandTile *nextTile;
    f32 lineNegDz;
    f32 lineDx;
    s32 edgeIndex;
    s32 crossings;
    s32 iterationCount;
    s32 savedPointIndex;
    StandTilePoint *nextPoint;
    StandTilePoint *curPoint;
    s32 nextPointIndex;
    s32 hasLink;

    start_x *= level_scale;
    start_z *= level_scale;
    dest_x *= level_scale;
    dest_z *= level_scale;

    tile = *tileStack;
    previousTile = *tileStack;
    previousPreviousTile = *tileStack;
    /* Un pad fuera de la malla de colision no tiene casilla (el original avisaba "vol number %d has
     * no stan!") y domakedefaultobj recorre igual desde el. Con la casilla en NULL el bucle leia la
     * cuenta de puntos de la direccion 4, que en el EE es una excepcion de TLB; sin aristas que
     * cruzar el resultado es el de una linea libre. */
    if (tile == NULL) {
        return TRUE;
    }
    lineNegDz = -(dest_z - start_z);
    crossings = 0;
    nextTile = NULL;
    iterationCount = 0;
    lineDx = dest_x - start_x;

    /* IDO dejaba aqui un registro sin inicializar; si ninguna arista cruza, el indice termina en
     * stanSavedColl_pointI y se usa para leer los puntos de la casilla: 0 siempre es valido. */
    savedPointIndex = 0;
    while (1)
    {
        crossings = 0;

        if (callback)
        {
            callback(tile, previousTile, callbackData);
#ifdef DEBUG
            ossyncPrintf("{\"%s\",0x%08x,0x%08x,0x%08x,0x%08x},\t/* %8.3f %8.3f  %8.3f %8.3f */\n", GetStanRoomID(*tilestack), start_x, start_z, dest_x, dest_z, start_x, start_z);
#endif
        }

        curPoint = (StandTilePoint *) tile;

        for (edgeIndex = 0; edgeIndex < (tile->tail.hdrTail.pointCount & 0xF); edgeIndex++, curPoint++)
        {
            nextPointIndex = (edgeIndex + 1) % (tile->tail.hdrTail.pointCount & 0xF);
            nextPoint = &((StandTilePoint *) tile)[nextPointIndex];

            if (((lineNegDz * (nextPoint[1].x - curPoint[1].x)) + (lineDx * (nextPoint[1].z - curPoint[1].z))) <= 0.0f)
            {
                hasLink = curPoint[1].link >> 4 != 0;

                if (sub_GAME_7F0B07BC(start_x, start_z, dest_x, dest_z, curPoint[1].x, curPoint[1].z, nextPoint[1].x, nextPoint[1].z, hasLink))
                {
                    linkedTile = &standTileStart[curPoint[1].link];
                    crossings++;

                    if (previousTile != linkedTile && previousPreviousTile != linkedTile)
                    {
                        savedPointIndex = edgeIndex;
                        nextTile = curPoint[1].link >> 4 != 0 ? linkedTile : NULL;
                    }

                    // Optimized away but required to allocate edgeIndex to the target register.
                    if (edgeIndex && edgeIndex && edgeIndex)
                    {
                    }
                }
            }
        }

#ifdef DEBUG
        assert(crossings != 0);
        assert(crossings != 3);
        osSyncPrintf("sf: stanLineDo %d   %5.1f %5.1f %5.1f %5.1f  %s %s %s\n", 3, start_x, start_z, dest_x, dest_z, sub_GAME_7F0AEF3C(tile), sub_GAME_7F0AEF3C(previousTile), sub_GAME_7F0AEF3C(previousPreviousTile));
#endif

        previousPreviousTile = previousTile;
        previousTile = tile;

        if (tile == nextTile)
        {
            crossings = 0;
        }

        tile = nextTile;

        if (crossings == 0)
        {
            return TRUE;
        }

        if (iterationCount++ >= 0x1f5 || nextTile == NULL || crossings == 0)
        {
            stanSavedColl_tile = previousTile;
            stanSavedColl_pointI = savedPointIndex;
#ifdef DEBUG
            osSyncPrintf("stanLine: Looping; ret=0\n");
#endif
            return FALSE;
        }

        *tileStack = nextTile;
    }
}


/**
 * Name: walkTilesBetweenPoints_NoCallback
 * Address 0x7F0B0BE4.
*/
s32 walkTilesBetweenPoints_NoCallback(StandTile **tileStack, f32 start_x, f32 start_z, f32 dest_x, f32 dest_z)
{
    return sub_GAME_7F0B0914(tileStack, start_x, start_z, dest_x, dest_z, 0, 0);
}


/**
 * Name: walkTilesBetweenPoints_NotingRooms
 * Address 0x7F0B0BE4.
*/
s32 sub_GAME_7F0B0C24(StandTile **tileStack, f32 start_x, f32 start_z, f32 dest_x, f32 dest_z, s32 *roomBuffer, s32 *rtnCountSize, s32 maxBufSize)
{
    struct StandTileWalkCallbackRecord callbackData;
    s32 rtn;


    callbackData.roomBuf = roomBuffer;
    callbackData.count = 0;
    callbackData.bufMax = maxBufSize;
    callbackData.lastRoom = -1;

    rtn = sub_GAME_7F0B0914(tileStack, start_x, start_z, dest_x, dest_z, noteTileRoomIfDifferentToPrev, &callbackData);

    *rtnCountSize = callbackData.count;
    return rtn;
}


/*
* Address: 0x0x7f0b0c98
*/
void noteTileRoomIfDifferentToPrev(StandTile *tile, StandTile *unused, struct StandTileWalkCallbackRecord *data)
{
    s32 newRoom;

    if (tile->room != data->lastRoom && data->count < data->bufMax)
    {
        newRoom = (s32)tile->room;
        *data->roomBuf = newRoom;
        data->lastRoom = newRoom;
        data->roomBuf += 1;
        data->count += 1;
    }

    return;
}



/*
* Address: 0x7f0b0cec
*/
void noteTileRoomIfDifferentToPrev_2(StandTile *tile, StandTile *unused, struct StandTileWalkCallbackRecord *data) {
    noteTileRoomIfDifferentToPrev(tile, unused, data);
}


/**
 * Builds a list of room IDs between a start position and a destination position.
 * Only used for objects on set paths e.g. patrolling guards.
 */
s32 sub_GAME_7F0B0D0C(StandTile *tile, f32 start_x, f32 start_z, StandTile **destTile, f32 dest_x, f32 dest_z, s32 *roomBuffer, s32 maxBufSize)
{
    StandTile *savedTile;
    s32 count;

    savedTile = tile;
    count = 0;

    if (*destTile != NULL) {
        u8 roomA; // Source tile's room
        u8 roomB; // Destination tile's room

        roomA = tile->room;
        roomB = (*destTile)->room;

        // Fast path: start and destination tiles are in the same room, return a count of 1.
        if (roomB == roomA) {  
            roomBuffer[0] = roomA;
            return 1;
        }

        // Next fastest case: both rooms directly connected by a portal, write two room IDs and return a count of 2.
        if (bgRoomsSharePortal(roomA & 0xff, roomB & 0xff)) { 
            roomBuffer[0] = tile->room;
            roomBuffer[1] = (*destTile)->room;
            return 2;
        }
    }

    /**
     * Full path check needed. Find the rooms between the points, store them in roomBuffer, and save the number of rooms in count.
     * If the path check fails, return 0.
     */
    if (!sub_GAME_7F0B0C24(&savedTile, start_x, start_z, dest_x, dest_z, roomBuffer, &count, maxBufSize)) {
        return 0;
    }

    if (maxBufSize < count) {
        count = maxBufSize;
    }

    if (*destTile == NULL) {
        *destTile = savedTile;
    }

    if (savedTile != *destTile) {
        #ifdef DEBUG
        osSyncPrintf("stan %s(%d) != %s(%d) from=%s\n", GetStanRoomID(savedTile),
        /*funcForTileNumber(savedTile)*/, GetStanRoomID(tile), /*funcForTileNumber(tile)*/, GetStanRoomID(roomBuffer));
        #endif
        return 0;
    }

    return count;
}


/**
 * Can change global variables:
 *
 * - D_800413BC
 * - stanSavedColl_pntA
 * - stanSavedColl_pntB
 * - stanSavedColl_tile
 * - stanSavedColl_pointI
 * - stanSavedColl_posData
 *
 * US address 7F0B0E24.
 *
 * 'testLineUnobstructed'
*/
s32 stanTestLineUnobstructed(StandTile **pTile, f32 p_x, f32 p_z, f32 dest_x, f32 dest_z, s32 cdtypes, f32 unkHeight, f32 unkA, f32 unkB, f32 unkC)
{
    struct PropRecord *prop;
    s32 retval; // sp158
    StandTile *sp154; // sp154
    struct coord2d sp14C;
    struct coord2d sp144;
    f32 sp140;
    s32 point_index;
    struct coord2d sp134;
    struct coord2d sp12C;
    s32 loop_flag;
    s32 sp124; // sp124
    s32 padding;
    s32 spD0[0x14]; //spD0
    s32 spCC; // spCC
    s32 next;
    f32 spC4;
    f32 spC0;
    f32 temp_f0_2;
    s16 *spB8;
    struct rect4f *polygon; // spB4
    s32 numvertices0; // spB0
    //f32 unused2;
    s32 i;
    f32 temp_f0;
    f32 spA4;
    f32 spA0; // spA0
    f32 temp_f2;
    s32 already_set;

    sp140 = 1.0f;
    sp124 = 0;
    spCC = (unkA <= unkHeight);
    already_set = 0;

    sp154 = *pTile;
    sp14C.f[0] = p_x;
    sp14C.f[1] = p_z;
    sp144.f[0] = dest_x;
    sp144.f[1] = dest_z;

    retval = sub_GAME_7F0B0C24(&sp154, p_x, p_z, dest_x, dest_z, &spD0[0], &sp124, 0x14);


    if (sp124 > 20)
    {
        #ifdef DEBUG
            osSyncPrintf("stanLineObjType: %d rooms is more than %d\n", retval, 20);
#endif

        sp124 = 20;
    }

    if (retval == 0)
    {
        s32 padding[2];

        point_index = (stanSavedColl_pointI + 1) % (s32)((stanSavedColl_tile->tail.half >> 0xC) & 0xF);
        D_800413BC = 1;

        stanSavedColl_pntA.f[0] = (f32) stanSavedColl_tile->points[stanSavedColl_pointI].x * inv_level_scale;
        stanSavedColl_pntA.f[1] = (f32) stanSavedColl_tile->points[stanSavedColl_pointI].z * inv_level_scale;

        stanSavedColl_pntB.f[0] = (f32) stanSavedColl_tile->points[point_index].x * inv_level_scale;
        stanSavedColl_pntB.f[1] = (f32) stanSavedColl_tile->points[point_index].z * inv_level_scale;

        sp140 = calculateSegmentIntersectionFraction(&sp14C, &sp144, &stanSavedColl_pntA, &stanSavedColl_pntB);
    }
    else
    {
        //
    }

    stanSavedColl_posData = NULL;

    if (cdtypes != 0)
    {
        spD0[sp124] = -1;
        roomGetProps((s32 *)&spD0);

        for (spB8 = ptr_list_object_lookup_indices; *spB8 >= 0; spB8++)
        {
            prop = &g_Props[*spB8];

            if (propIsOfCdType(prop, cdtypes) != 0)
            {
                chraiGetCollisionBounds(prop, &polygon, &numvertices0, &spA4, &spA0);

                if (numvertices0 > 0)
                {
                    for (i = 0; i < numvertices0; i++)
                    {
                        next = (i + 1) % numvertices0;

                        if (doSegmentsIntersect(p_x, p_z, dest_x, dest_z, polygon->points[i].f[0], polygon->points[i].f[1], polygon->points[next].f[0], polygon->points[next].f[1]) != 0)
                        {
                            sp134.f[0] = polygon->points[i].f[0];
                            sp134.f[1] = polygon->points[i].f[1];
                            sp12C.f[0] = polygon->points[next].f[0];
                            sp12C.f[1] = polygon->points[next].f[1];

                            temp_f0 = calculateSegmentIntersectionFraction(&sp14C, &sp144, &sp134, &sp12C);

                            if (temp_f0 < sp140)
                            {
                                loop_flag = 1;

                                if (spCC != 0)
                                {
                                    if (already_set == 0)
                                    {
                                        already_set = 1;

                                        if (unkC <= unkB)
                                        {
                                            spC4 = unkB - unkHeight;
                                            spC0 = unkC - unkA;
                                        }
                                        else
                                        {
                                            if (sp140 < 1.0f)
                                            {
                                                dest_x -= p_x;
                                                dest_x *= sp140;
                                                dest_x = p_x + dest_x;

                                                dest_z -= p_z;
                                                dest_z *= sp140;
                                                dest_z = p_z + dest_z;
                                            }

                                            temp_f0_2 = stanGetPositionYValue(*pTile, p_x, p_z);
                                            unkHeight += temp_f0_2;
                                            unkA += temp_f0_2;
                                            temp_f2 = (stanGetPositionYValue(sp154, dest_x, dest_z) - temp_f0_2) / sp140;
                                            spC0 = temp_f2;
                                            spC4 = temp_f2;
                                        }
                                    }

                                    if ((spA4 <= ((spC0 * temp_f0) + unkA)) || (((spC4 * temp_f0) + unkHeight) <= spA0))
                                    {
                                        loop_flag = 0;
                                    }
                                }

                                if (loop_flag != 0)
                                {
                                    retval = 0;
                                    sp140 = temp_f0;
                                    D_800413BC = 1;
                                    stanSavedColl_pntA = sp134;
                                    stanSavedColl_pntB = sp12C;
                                    stanSavedColl_tile = NULL;
                                    stanSavedColl_pointI = 0;
                                    stanSavedColl_posData = prop;
                                    sp154 = NULL;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (sp154 == NULL)
    {
        sp154 = *pTile;

        dest_x -= p_x;
        dest_x *= sp140;
        dest_x = p_x + dest_x;

        dest_z -= p_z;
        dest_z *= sp140;
        dest_z = p_z + dest_z;
        /*stanlineret = */ walkTilesBetweenPoints_NoCallback(&sp154, p_x, p_z, dest_x, dest_z);
        #ifdef DEBUG
        assert(stanlineret==1)
        #endif
    }

    *pTile = sp154;
    stanSavedColl_someMin = sp140;

    return retval;
}


PropRecord *sub_GAME_7F0B1410(StandTile *t, f32 start_x, f32 start_z, f32 end_x, f32 end_z, s32 cdtypes)
{
    f32 frac;
    PropRecord *prop;
    coord2d lineStart;
    coord2d lineEnd;
    struct coord2d *tmp;
    s32 pad;
    coord2d edgeStart;
    coord2d edgeEnd;
    s32 i;
    StandTile *tile;
    s32 roomCount;
    s32 roomBuffer[21];
    s16 *propIndexPtr;
    struct rect4f *polygon;
    s32 numEdges;
    PropRecord *bestProp;
    s32 next;
    f32 bestFrac;

    bestProp = NULL;
    bestFrac = 1.0f;

    tile = t;
    roomCount = 0;

    sub_GAME_7F0B0C24(&tile, start_x, start_z, end_x, end_z, roomBuffer, &roomCount, 20);

    if (roomCount >= 21)
    {
        // The comment below was in the unmatched function. I have left it where I think it was most likely meant to go.
        //osSyncPrintf("stanLineDoor: %d rooms is more than %d\n");
        roomCount = 20;
    }

    lineStart.f[0] = start_x;
    lineStart.f[1] = start_z;
    lineEnd.f[0] = end_x;
    lineEnd.f[1] = end_z;

    if (cdtypes != 0)
    {
        roomBuffer[roomCount] = -1;
        roomGetProps(roomBuffer);

        propIndexPtr = ptr_list_object_lookup_indices;

        // Fake but needed for matching.
        if (polygon);

        if (*propIndexPtr >= 0)
        {
            do
            {
                prop = &g_Props[*propIndexPtr];

                if (propIsOfCdType(prop, cdtypes))
                {
                    chraiGetCollisionBoundsWithoutY(prop, &polygon, &numEdges);

                    if (numEdges > 0)
                    {
                        i = 0;

                        while (i < numEdges)
                        {
                            next = (i + 1) % numEdges;

                            if (doSegmentsIntersect(start_x, start_z, end_x, end_z, polygon->points[i].f[0], polygon->points[i].f[1], polygon->points[next].f[0], polygon->points[next].f[1]))
                            {
                                edgeStart.f[0] = polygon->points[i].f[0];
                                tmp = &polygon->points[i];
                                edgeStart.f[1] = (*tmp).f[1];

                                edgeEnd.f[0] = polygon->points[next].f[0];
                                edgeEnd.f[1] = polygon->points[next].f[1];

                                frac = calculateSegmentIntersectionFraction(&lineStart, &lineEnd, &edgeStart, &edgeEnd);

                                if (frac < bestFrac)
                                {
                                    bestFrac = frac;
                                    bestProp = prop;
                                }
                            }

                            i++;
                        }
                    }
                }

                propIndexPtr++;
            }
            while (*propIndexPtr >= 0);
        }
    }

    return bestProp;
}


/**
 * Address: 7F0B16C4
 * 
 * Computes the signed perpendicular distance from point P to the infinite
 * line that goes through point A and point B.
 * The sign indicates which side of the line the point is on.
 */
f32 stanGetSignedPointLineDistance(f32 a_x, f32 a_z, f32 b_x, f32 b_z, f32 p_x, f32 p_z)
{
    u32 stack[8];
    f32 result; //d

    result = sqrtf((b_x - a_x) * (b_x - a_x) + (b_z - a_z) * (b_z - a_z));

    if (result == 0.0f)
    {
        return sqrtf((p_x - b_x) * (p_x - b_x) + (p_z - b_z) * (p_z - b_z));
    }
    #ifdef DEBUG
    assert(d>0.0F);
    #endif
    return ((b_z - a_z) * (p_x - a_x) + -(b_x - a_x) * (p_z - a_z)) / result;
}


f32 distBetweenPoints2d(f32 o_x,f32 o_z,f32 p_x,f32 p_z)
{
    p_x -= o_x;
    p_z -= o_z;
    return sqrtf(p_x * p_x + p_z * p_z);
}


/**
 * Address: 7F0B17E4
 * 
 * Tests whether a point P's perpendicular projection onto the infinite line
 * going through points A and B falls inside the finite edge segment.
 */
bool stanPointProjectsOntoEdge(f32 a_x, f32 a_z, f32 b_x, f32 b_z, f32 p_x, f32 p_z)
{
    f32 f0;
    f32 f2;
    f32 f16;
    f32 f18;

    p_x -= a_x;
    p_z -= a_z;

    f0 = b_x - a_x;
    f2 = b_z - a_z;

    f16 = p_x * f0 + p_z * f2;
    f18 = f0 * f0 + f2 * f2;

    return (f18 < f16 && f16 < 0) || (f16 > 0 && f16 < f18);
}

