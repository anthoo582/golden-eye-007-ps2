
/*
 * Address: 0x7F0B4124
*/
void load_bg_file(LEVEL_INDEX levelid)
{
    typedef struct bg_envdata_entry_local {
#ifdef TARGET_PS2
        u8 pad[3];
        u8 type;
#else
        u8 type;
        u8 pad[3];
#endif
        s32 data;
    } bg_envdata_entry_local;
    s32 i;
    s32 size;
    s32 header[0x10];
    s32 *data;
 
    levelentry_index = 0;

    for (i = 0; i < MAXROOMCOUNT; i++) 
    {
        g_BgRoomInfo[i].vtx_batch_bounds = NULL;
    }
 
    for (i = 0; i < STAGES_MAX; i++)
    {
        if (levelinfotable[i].levelID == levelid)
        {
            levelentry_index = i;
        }
    }
 
    lightFixtureInitTables();
 
    ptr_bg_data = (s32)header;
    obLoadBGFileBytesAtOffset(levelinfotable[levelentry_index].bg_seg_filename, (u8 *) ptr_bg_data, 0, 0x40);

    if (((levelid && ptr_bg_data) && levelentry_index));

    ptr_bgdata_offsets = ptr_bg_data;
    ptr_bgdata_room_fileposition_list = (bg_room_data *) BG_SEG_TO_PTR(ptr_bg_data, ((s32 *)ptr_bg_data)[1]);
 
    size = (((((u32) ptr_bgdata_room_fileposition_list[1].pPointTableBin) & 0x00ffffff) - 1) | 0xf) + 1;
 
    ptr_bg_data = (s32) mempAllocBytesInBank(size, 4);
    obLoadBGFileBytesAtOffset(levelinfotable[levelentry_index].bg_seg_filename, (u8 *) ptr_bg_data, 0, size);
 
    gptr_stan = (s32) _fileNameLoadToBank(levelinfotable[levelentry_index].bg_stan_filename, 2, 0, 4);
 
    stanDetermineEOF((struct StanPrefixRecord *) gptr_stan, 0, (u8 *) gptr_stan);
    stanLoadFile((struct StanPrefixRecord *) gptr_stan);
 
    sub_GAME_7F0B4810(levelinfotable[levelentry_index].levelscale);
    setLevelScale(levelinfotable[levelentry_index].levelscale);
    setDebugCameraScale(levelinfotable[levelentry_index].levelscale);
    chrRemoved7F022E1C(levelinfotable[levelentry_index].levelscale);
 
    mCurrentLevelVisibilityScale = levelinfotable[levelentry_index].visibility;
 
    sub_GAME_7F08976C(mCurrentLevelVisibilityScale);
    matrix_4x4_7F058C4C(mCurrentLevelVisibilityScale);
 
    data = (s32 *)ptr_bg_data;
    dword_CODE_bss_8007BF98 = *data;
    dword_CODE_bss_8007FF88 = 1;
 
    if (dword_CODE_bss_8007BF98 == 0)
    {
        dword_CODE_bss_8007FF88 = 2;
        ptr_bgdata_offsets = (s32)data;
        ptr_bgdata_room_fileposition_list = (bg_room_data *) BG_SEG_TO_PTR(data, ((s32 *)ptr_bgdata_offsets)[1]);
        
        // Keep this fake goto for matching.
        goto dummy_label_543534; dummy_label_543534: ;
 
        g_MaxNumRooms = 0;

        for (i = 1; ptr_bgdata_room_fileposition_list[i].pPriMappingBin != NULL; i++) 
        {
            g_MaxNumRooms++;  
        }
 
        g_BgPortals = (bg_portal_data_entry *) BG_SEG_TO_PTR(data, ((s32 *)ptr_bgdata_offsets)[2]);

        if (1);

        if (((s32 *)ptr_bgdata_offsets)[3] == 0)
        {
            dword_CODE_bss_8007FF90 = 0;
        }
        else
        {
            dword_CODE_bss_8007FF90 = (s32 *) BG_SEG_TO_PTR(data, ((s32 *)ptr_bgdata_offsets)[3]);
 
            if (((s32 *)ptr_bgdata_offsets)[4] == 0)
            {
                dword_CODE_bss_8007FF94 = NULL;
            }
            else
            {
                dword_CODE_bss_8007FF94 = (f32 *) BG_SEG_TO_PTR(data, ((s32 *)ptr_bgdata_offsets)[4]);
            }
        }
 
        for (i = 0; g_BgPortals[i].offset_portal != (NULL); i++)
        {
            g_BgPortals[i].offset_portal = (bg_portal_entry *) BG_SEG_TO_PTR(ptr_bg_data, g_BgPortals[i].offset_portal);
        }
 
        if (dword_CODE_bss_8007FF90 != NULL)
        {
            for (i = 0; ((bg_envdata_entry_local *)dword_CODE_bss_8007FF90)[i].type != 0; i++)
            {
                if (((bg_envdata_entry_local *)dword_CODE_bss_8007FF90)[i].type == ENVIRONMENTDATA_ALT)
                {
                    ((bg_envdata_entry_local *)dword_CODE_bss_8007FF90)[i].data = getIndexOfPORTALID((s32) BG_SEG_TO_PTR(ptr_bg_data, ((bg_envdata_entry_local *)dword_CODE_bss_8007FF90)[i].data));
                }
            }
        }
 
        for (i = 1; i < g_MaxNumRooms; i++)
        {
            g_BgRoomInfo[i].model_bin_loaded = 0;
            g_BgRoomInfo[i].field_35 = 0;
 
            if (ptr_bgdata_room_fileposition_list[i].pPriMappingBin != (NULL))
            {
                s32 primaryindex;
                s32 secondaryindex;
                primaryindex = getPriMappingBinCount(i + 1);
                secondaryindex = getSecMappingBinCount(i);
 
                if (primaryindex <= secondaryindex)
                {
                    g_BgRoomInfo[i].csize_primary_DL_binary = ((s32) ptr_bgdata_room_fileposition_list[primaryindex].pPriMappingBin) - ((s32) ptr_bgdata_room_fileposition_list[i].pPriMappingBin);
                }
                else
                {
                    g_BgRoomInfo[i].csize_primary_DL_binary = ((s32) ptr_bgdata_room_fileposition_list[secondaryindex].pSecMappingBin) - ((s32) ptr_bgdata_room_fileposition_list[i].pPriMappingBin);
                }
            }
            else
            {
                g_BgRoomInfo[i].csize_primary_DL_binary = 0;
            }
 
            if (ptr_bgdata_room_fileposition_list[i].pSecMappingBin != (NULL))
            {
                s32 primaryindex;
                s32 secondaryindex;
                primaryindex = getPriMappingBinCount(i + 1);
                secondaryindex = getSecMappingBinCount(i + 1);
 
                if (primaryindex <= secondaryindex)
                {
                    g_BgRoomInfo[i].csize_secondary_DL_binary = ((s32) ptr_bgdata_room_fileposition_list[primaryindex].pPriMappingBin) - ((s32) ptr_bgdata_room_fileposition_list[i].pSecMappingBin);
                }
                else
                {
                    g_BgRoomInfo[i].csize_secondary_DL_binary = ((s32) ptr_bgdata_room_fileposition_list[secondaryindex].pSecMappingBin) - ((s32) ptr_bgdata_room_fileposition_list[i].pSecMappingBin);
                }
            }
            else
            {
                g_BgRoomInfo[i].csize_secondary_DL_binary = 0;
            }
 
            if (ptr_bgdata_room_fileposition_list[i].pPointTableBin != (NULL))
            {
                s32 pointindex;
                pointindex = getPointTableBinCount(i + 1);
                g_BgRoomInfo[i].csize_point_index_binary = ((s32) ptr_bgdata_room_fileposition_list[pointindex].pPointTableBin) - ((s32) ptr_bgdata_room_fileposition_list[i].pPointTableBin);
            }
            else
            {
                g_BgRoomInfo[i].csize_point_index_binary = 0;
            }
 
            g_BgRoomInfo[i].cur_room_totalsize = -1;
        }
 
        initializeRoomData();
 
        for (i = 1; i < g_MaxNumRooms; i++)
        {
            bgRoomCalcBB(i);
        }
 
        for (i = 0; g_BgPortals[i].offset_portal != (NULL); i++)
        {
            D_800443C4[i] = sub_GAME_7F0B993C(i);
        }
 
        for (i = 0; g_BgPortals[i].offset_portal != (NULL); i++)
        {
            bgOrderPortal(i);
        }
 
        for (i = 0; i < g_MaxNumRooms; i++)
        {
            sub_GAME_7F0B95D8(i);
        }
 
        for (i = 0; g_BgPortals[i].offset_portal != (NULL); i++)
        {
            g_BgPortals[i].controlbytes1 &= 0xfe;
        }
 
        sub_GAME_7F0B37EC();
    }
 
    fogRemoved7F0BAA5C(levelid);
    g_RoomLoadBudget = 200;
}


void cleanup_rooms(void) {
    unload_rooms();
    matrix_4x4_7F058C4C(1.0);
}


void sub_GAME_7F0B4810(f32 arg0) {
    room_data_float1 = arg0;
    room_data_float2 = (f32) (1.0f / arg0);
}


f32 get_room_data_float2(void){
  return room_data_float2;
}


f32 get_room_data_float1(void){
  return room_data_float1;
}


f32 sub_GAME_7F0B4848(void)
{
    return levelinfotable[levelentry_index].unknownfloat / levelinfotable[levelentry_index].levelscale;
}


//sub_GAME_7F0B4878
f32 bgGetLevelVisibilityScale(void) {
    return mCurrentLevelVisibilityScale;
}


// defined later in the same file
extern void bgRoomsTickUnload(void);

void bgRoomVisibilityRelated(void)
{
    bg_portal_data_entry *portal;
    bg_portal_entry *next;
    coord3d *pos;
    coord3d *pos3;
    u8 *portalflags;
    s32 room;
    s32 portalnum;
    s32 lastportal;
    s32 depth;
    s32 maxdepth;
    s32 offset;
    s32 cammode;

    lastportal = -1;

    num_visible_rooms_in_cur_global_vis_packet = 0;

    if (get_player_position_in_shuffled(get_cur_playernum()) == 0) {
        bgRoomsTickUnload();
    }

    cammode = bondviewGetCameraMode();

    g_RoomLoadBudget = 3;

    switch (cammode) {
    case CAMERAMODE_INTRO:
    case CAMERAMODE_FADESWIRL:
    case CAMERAMODE_SWIRL:
    case CAMERAMODE_POSEND:
    case CAMERAMODE_MP:
        g_RoomLoadBudget = 0xc8;
        break;
    case CAMERAMODE_FP:
    case CAMERAMODE_DEATH_CAM_SP:
    case CAMERAMODE_DEATH_CAM_MP:
    case CAMERAMODE_FP_NOINPUT:
        break;
    }

    room = bondviewGetCurrentPlayersRoom();
    g_BgCurrentRoom = room;

    pos = bondviewGetCurrentPlayersPosition();
    pos3 = bondviewGetCurrentPlayersPosition3();

    // FAKE
    if (1) {}

    for (depth = 0, maxdepth = 11; depth != maxdepth; depth++) {
        for (portalnum = 0; g_BgPortals[portalnum].offset_portal != NULL; portalnum++) {

            if (D_800443C4[portalnum] != 0) {
                continue;
            }
            if (portalnum == lastportal) {
                continue;
            }

            if (((room == g_BgPortals[portalnum].connectedRoom1 || room == g_BgPortals[portalnum].connectedRoom2) && sub_GAME_7F0B9F14(portalnum, pos, pos3))) {
                lastportal = portalnum;

                room = (room ^ g_BgPortals[portalnum].connectedRoom1) ^ g_BgPortals[portalnum].connectedRoom2;

                break;
            }
        }

        if (g_BgPortals[portalnum].offset_portal == NULL) {
            break;
        }
    }

    g_BgCurrentRoom = room;
    bgDetermineVisibleRooms();
}



void addToByteSetMaxSize15(u8* set, u8 newElement) {
    s32 i = 0;

    while (i < 0x10 && set[i] != 0xFF) {
        if (newElement == set[i]) {
            return;
        }
        i++;
    }

    if (i < 0xF) {
        set[i] = newElement;
        set[i+1] = -1;
    }
    return;
}


/**
 * Address: 7F0B4AB4
 */
void bgFindRoomsAlongSegment(coord3d *fromPos, coord3d *toPos, u8 *fromRooms, u8 *finalRooms, s32 *traversedRooms, s32 *traversedRoomCount, s32 maxTraversedRooms)
{
    u8 sourceRooms[16];
    u8 foundRooms[16];
    u8 allRooms[16];
    s32 portalnum;
    s32 i;
    s32 count;
    u8 portalStatuses[PORTMAX];

    for (portalnum = 0; g_BgPortals[portalnum].offset_portal != 0; portalnum++)
    {
        portalStatuses[portalnum] = sub_GAME_7F0B9F14(portalnum, fromPos, toPos);
    }

    for (count = 0; count < 8; count++)
    {
        sourceRooms[count] = fromRooms[count];
    }

    for (count = 0; count < 8; count++)
    {
        allRooms[count] = fromRooms[count];
    }

    count = 0;

    while ((sourceRooms[count] != 0xff) && (count < 16))
    {
        count++;
    }

    count = 0;

    do
    {
        foundRooms[0] = 0xff;

        for (portalnum = 0; g_BgPortals[portalnum].offset_portal != 0; portalnum++)
        {
            for (i = 0; (sourceRooms[i] != 0xff) && (i < 16); i++)
            {
                if (portalStatuses[portalnum] == 1)
                {
                    if (g_BgPortals[portalnum].connectedRoom1 == sourceRooms[i])
                    {
                        addToByteSetMaxSize15(foundRooms, g_BgPortals[portalnum].connectedRoom2);
                        addToByteSetMaxSize15(allRooms, g_BgPortals[portalnum].connectedRoom2);
                        portalStatuses[portalnum] = 0;
                    }
                }

                if (portalStatuses[portalnum] == 2)
                {
                    if (g_BgPortals[portalnum].connectedRoom2 == sourceRooms[i])
                    {
                        addToByteSetMaxSize15(foundRooms, g_BgPortals[portalnum].connectedRoom1);
                        addToByteSetMaxSize15(allRooms, g_BgPortals[portalnum].connectedRoom1);
                        portalStatuses[portalnum] = 0;
                    }
                }
            }
        }

        if (foundRooms[0] == 0xff)
        {
            break;
        }

        for (count = 0; count < 16; count++)
        {
            sourceRooms[count] = foundRooms[count];
        }

        count = 0;

        while ((foundRooms[count] != 0xff) && (count < 16))
        {
            count++;
        }

        count = 0;
    }
    while (foundRooms[count] != 0xff);

    for (count = 0; (count < 7) && (sourceRooms[count] != 0xff); count++)
    {
        finalRooms[count] = sourceRooms[count];
    }

    finalRooms[count] = 0xff;

    for (count = 0; (count < maxTraversedRooms) && (allRooms[count] != 0xff); count++)
    {
        traversedRooms[count] = allRooms[count];
    }

    *traversedRoomCount = count;
}


/**
 * Address 0x7F0B4E40.
*/
Gfx *bgLevelRender(Gfx *arg0)
{
    gSPSetLights1(arg0++, GlobalLight);
    gSPLookAt(arg0++, sub_GAME_7F078474());
    gSPSegment(arg0++, SPSEGMENT_BG_DL, ptr_bg_data);

    if (dword_CODE_bss_8007FF88 == 1)
    {
        gSPDisplayList(arg0++, dword_CODE_bss_8007BF98);
    }
    else
    {
        arg0 = fogRenderClearFogMode(bgScissorCurrentPlayerViewDefault(sub_GAME_7F0B8D78(fogSetRenderFogColor(arg0, 0))));
    }

    gSPMatrix(arg0++, g_viProjectionMatrix, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

    return bondviewGfxPlayerField5cMatrix(arg0++);
}





f32 sub_GAME_7F0B4F9C(s32 arg0)
{
	return dword_CODE_bss_8007FF94[arg0 + 1];
}






/**
 * Calls @see bgScissorCurrentPlayerView with default current player values.
 * Address 0x7F0B4FB4.
 */
Gfx* bgScissorCurrentPlayerViewDefault(Gfx* arg0)
{
    return bgScissorCurrentPlayerView(
        arg0,
        g_CurrentPlayer->viewleft,
        g_CurrentPlayer->viewtop,
        g_CurrentPlayer->viewleft + g_CurrentPlayer->viewx,
        g_CurrentPlayer->viewtop + g_CurrentPlayer->viewy);
}





/**
 * Same as @see bgScissorCurrentPlayerView, but accepts float parameters.
 * Address 0x7F0B4FF4.
 */
Gfx* bgScissorCurrentPlayerViewF(Gfx* arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    return bgScissorCurrentPlayerView(
        arg0,
        (s32)arg1,
        (s32)arg2,
        ceilFloatToInt(arg3),
        ceilFloatToInt(arg4));
}





/**
 * Specifies the drawing area (the scissoring box).
 * View is bound to current player view properties, but parameters can clip to smaller area.
 *
 * @param arg0: Display list pointer
 * @param left: Screen's left edge coordinates. Must be >= g_CurrentPlayer->viewleft otherwise ignored.
 * @param top: Screen's top edge coordinates. Must be >= g_CurrentPlayer->viewtop otherwise ignored.
 * @param width: Screen's right edge coordinates. Must be <= g_CurrentPlayer->viewleft+viewx otherwise ignored.
 * @param height: Screen's left bottom coordinates. Must be <= g_CurrentPlayer->viewtop+viewy otherwise ignored.
 *
 * Address 0x7F0B5058.
*/
Gfx *bgScissorCurrentPlayerView(Gfx *arg0, s32 left, s32 top, s32 width, s32 height)
{
    struct player *temp_v0;

    temp_v0 = g_CurrentPlayer;

    if (left < (s32) temp_v0->viewleft)
    {
        left = (s32) temp_v0->viewleft;
    }

    if (top < (s32) temp_v0->viewtop)
    {
        top = (s32) temp_v0->viewtop;
    }

    if (temp_v0->viewleft + temp_v0->viewx < width)
    {
        width = temp_v0->viewleft + temp_v0->viewx;
    }

    if (temp_v0->viewtop + temp_v0->viewy < height)
    {
        height = temp_v0->viewtop + temp_v0->viewy;
    }

    gDPSetScissor(arg0++, G_SC_NON_INTERLACE, left, top, width, height);

    return arg0;
}


void sub_GAME_7F0B5168(void) 
{
    s32 i;

    for (i = 0; i < PORTMAX; i++) 
    {
        table_for_portals[i].unk0 = -1;
    }
}


/**
 * Unreferenced.
 *
 * Loosely checks that arg1 surrounds arg0. Requires points be ordered according to min/max.
 *
 * Address 0x7F0B519C.
 */
s32 bgRectIsInside(struct bbox2d *arg0, struct bbox2d *arg1)
{
    if (arg1->min.x <= arg0->min.x)
    {
        if (arg0->min.x <= arg1->max.x)
        {
            if (arg1->min.y <= arg0->min.y)
            {
                if (arg0->min.y <= arg1->max.y)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}


/**
 * Address: 7F0B5208
 */
bool bgIsRoomOnScreen(s32 roomID, struct rectbbox *screenbox)
{
    s32 i;
    coord3d projected;
    coord3d corner;
    s32 count_z;
    s32 count_failed_projection;
    s32 count_left;
    s32 count_right;
    s32 count_top;
    s32 count_bottom;
    f32 zrange[2];

    count_z = 0;
    count_failed_projection = 0;
    count_left = 0;
    count_right = 0;
    count_top = 0;
    count_bottom = 0;

    viGetZRange(zrange);

    zrange[1] = zrange[1] / mCurrentLevelVisibilityScale;

    for (i = 0; i < 8; i++) {
        if (i & 1) {
            corner.x = g_BgRoomInfo[roomID].minbounds.x;
        } else {
            corner.x = g_BgRoomInfo[roomID].maxbounds.x;
        }

        if (i & 2) {
            corner.y = g_BgRoomInfo[roomID].minbounds.y;
        } else {
            corner.y = g_BgRoomInfo[roomID].maxbounds.y;
        }

        if (i & 4) {
            corner.z = g_BgRoomInfo[roomID].minbounds.z;
        } else {
            corner.z = g_BgRoomInfo[roomID].maxbounds.z;
        }

        if (bgProjectRoomCoordToScreen(&corner, &projected) == 0) {
            if (zrange[1] <= -projected.z) {
                count_z++;
            }

            if (screenbox->left <= projected.x) {
                count_left++;
            }

            if (projected.x <= screenbox->right) {
                count_right++;
            }

            if (screenbox->up <= projected.y) {
                count_top++;
            }

            if (projected.y <= screenbox->down) {
                count_bottom++;
            }

            count_failed_projection++;
        } else {
            if (zrange[1] <= -projected.z) {
                count_z++;
            }

            if (projected.x <= screenbox->left) {
                count_left++;
            } else if (screenbox->right <= projected.x) {
                count_right++;
            }

            if (projected.y <= screenbox->up) {
                count_top++;
            } else if (screenbox->down <= projected.y) {
                count_bottom++;
            }
        }
    }

    /**
     * If all 8 of the room's bounding box corners are behind the camera,
     * reject this room
     */
    if (count_failed_projection == 8
            || count_z == 8
            || count_left == 8
            || count_right == 8
            || count_top == 8
            || count_bottom == 8) {
        return FALSE;
    }

    return TRUE;
}


/**
 * Address: 7F0B5488
 */
bool bgProjectRoomCoordToScreen(coord3d* src, coord3d* dst)
{
    Mtxf* temp_a0;
    s32 var_v0;

    temp_a0 = camGetWorldToScreenMtxf();
    dst->x = src->x * room_data_float2;
    dst->y = src->y * room_data_float2;
    dst->z = src->z * room_data_float2;
    mtx4TransformVecInPlace(temp_a0, dst);

    transform3Dto2DWithZScaling(dst, dst);

    if (dst->z > 0.0f)
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}


s32 sub_GAME_7F0B5528(s32 portalnum, f32 arg1, coord3d *arg2)
{
    Mtxf *matrix;
    coord3d *point;
    s32 i;
    s32 next;
    f32 zrange[2];
    s32 allbehind;
    struct PortalMetric metric;
    s32 len;

    matrix = camGetWorldToScreenMtxf();
    allbehind = 1;
    viGetZRange(zrange);
    zrange[1] /= mCurrentLevelVisibilityScale;

    for (i = 0; i < g_BgPortals[portalnum].offset_portal->numPoints; i++) {
        point = &arg2[i];

        point->x = (&g_BgPortals[portalnum].offset_portal->point)[i].x;
        point->y = (&g_BgPortals[portalnum].offset_portal->point)[i].y;
        point->z = (&g_BgPortals[portalnum].offset_portal->point)[i].z;

        if (arg1 != 0.0f) {
            sub_GAME_7F0B96CC(portalnum, (f32 *) &metric);

            point->x += metric.normal.x * arg1;
            point->y += metric.normal.y * arg1;
            point->z += metric.normal.z * arg1;
        }

        point = &arg2[i];
        point->x *= room_data_float2;
        point->y *= room_data_float2;
        point->z *= room_data_float2;

        mtx4TransformVecInPlace(matrix, point);

        if (-zrange[1] * 0.9f < point->z) {
            allbehind = 0;
        }
    }

    if (allbehind) {
        return 0;
    }

    len = g_BgPortals[portalnum].offset_portal->numPoints;

    for (i = 0; i < g_BgPortals[portalnum].offset_portal->numPoints; i++) {
        point = &arg2[i];
        next = (i + 1) % g_BgPortals[portalnum].offset_portal->numPoints;

        if ((point->z > 0.0f && arg2[next].z <= 0.0f) || (point->z <= 0.0f && arg2[next].z > 0.0f)) {
            f32 scale = -point->z / (arg2[next].z - point->z);

            arg2[len].x = point->x + ((arg2[next].x - point->x) * scale);
            arg2[len].y = point->y + ((arg2[next].y - point->y) * scale);
            point = &arg2[i];
            arg2[len].z = 0.0f;
            len++;
        }
    }

    return len;
}


s32 sub_GAME_7F0B5864(s32 portalnum, bbox2d *bbox)
{
    f32 scale;
    PortalCache *cache;
    s32 j;
    coord3d points[19];
    coord2d screenpos;
    bbox2d bounds;
    s32 pointcount;
    s32 onscreencount;
    s32 i;

    cache = &table_for_portals[portalnum];

    if (cache->count >= 0)
    {
        bbox->min.x = cache->bbox.min.x;
        bbox->min.y = cache->bbox.min.y;
        bbox->max.x = cache->bbox.max.x;
        bbox->max.y = cache->bbox.max.y;
        
        return cache->count;
    }

    scale = sub_GAME_7F0B9990(portalnum);
    pointcount = sub_GAME_7F0B5528(portalnum, scale, points);

    if (scale > 0.0f)
    {
        pointcount += sub_GAME_7F0B5528(portalnum, -scale, &points[pointcount]);
    }

    onscreencount = 0;
    i = 0;

    if (pointcount > 0)
    {
        j = 0;

        do
        {
            if (points[j].z <= 0.0f)
            {
                transform3Dto2DWithZScaling(&points[j], &screenpos);

                if (onscreencount == 0)
                {
                    bounds.min.x = (bounds.max.x = screenpos.x);
                    bounds.min.y = (bounds.f[1][1] = screenpos.f[1]);
                }
                else
                {
                    if (screenpos.x < bounds.min.x)
                    {
                        bounds.min.x = screenpos.x;
                    }
                    
                    if (bounds.max.x < screenpos.x)
                    {
                        bounds.max.x = screenpos.x;
                    }
                    
                    if (screenpos.y < bounds.min.y)
                    {
                        bounds.min.y = screenpos.y;
                    }
                    
                    if (bounds.max.y < screenpos.y)
                    {
                        bounds.max.y = screenpos.y;
                    }
                }

            onscreencount++;
            }

        i++;
        j++;
            
        }
        while (i != pointcount);
    }

    if (onscreencount == 0)
    {
        bounds.max.y = (bounds.min.x = 0.0f);
        bounds.min.y = 0.0f;
        bounds.max.x = 0.0f;
    }
    else
    {
        if ((bounds.max.x <= bounds.min.x) || (bounds.max.y <= bounds.min.y))
        {
            bounds.min.x = g_CurrentPlayer->screensize.min.x;
            bounds.min.y = g_CurrentPlayer->screensize.min.y;
            bounds.max.x = g_CurrentPlayer->screensize.max.x;
            bounds.max.y = g_CurrentPlayer->screensize.max.y;
        }
    }

    bbox->min.x = bounds.min.x;
    bbox->min.y = bounds.min.y;
    bbox->max.x = bounds.max.x;
    bbox->max.y = bounds.max.y;

    cache->bbox.min.x = bbox->min.x;
    cache->bbox.min.y = bbox->min.y;
    cache->bbox.max.x = bbox->max.x;
    cache->bbox.max.y = bbox->max.y;
    cache->count = onscreencount;

    return onscreencount;
}


/**
 * Unreferenced.
 *
 * Address 0x7F0B5B14.
 */
Gfx *bgFillRectangle(Gfx *gdl, s32 ulx, s32 uly, s32 lrx, s32 lry)
{
    gDPFillRectangle(gdl++, ulx, uly, lrx + 1, lry + 1);
    return gdl;
}


/**
 * Unreferenced.
 */
void bgFillRectangleWithSides(Gfx *gdl, s32 ulx, s32 uly, s32 lrx, s32 lry)
{
    bgFillRectangle(
        bgFillRectangle(
            bgFillRectangle(
                bgFillRectangle(gdl,
                ulx, uly, lrx, uly), /* full rectangle */
                lrx, uly, lrx, lry), /* right side */
                ulx, lry, lrx, lry), /* bottom */
                ulx, uly, ulx, lry); /* top */
}



/**
 * Determines if two rectangles overlap, adjusting first argument to be the intersection.
 *
 * Returns 0 if no intersection (or edge equality), 1 otherwise.
 *
 * Address 0x7F0B5BDC.
 */
s32 bgRectIntersect(struct bbox2d *a, struct bbox2d *b)
{
	a->min.x = a->min.x > b->min.x ? a->min.x : b->min.x;
	a->min.y = a->min.y > b->min.y ? a->min.y : b->min.y;
	a->max.x = b->max.x > a->max.x ? a->max.x : b->max.x;
	a->max.y = b->max.y > a->max.y ? a->max.y : b->max.y;

	if (a->min.x >= a->max.x) {
		a->min.x = a->max.x;
		return FALSE;
	}

	if (a->max.y <= a->min.y) {
		a->min.y = a->max.y;
		return FALSE;
	}

	return TRUE;
}


// Address: 0x7F0B5CC0
// Does a union. Increases the size of 'a' so it contains 'b'.
void bgRectOutersect(struct bbox2d *a, struct bbox2d *b)
{
    (a->min).x = ((a->min).x < (b->min).x) ? (a->min).x : (b->min).x;
    (a->min).y = ((a->min).y < (b->min).y) ? (a->min).y : (b->min).y;
    (a->max).x = ((a->max).x > (b->max).x) ? (a->max).x : (b->max).x;
    (a->max).y = ((a->max).y > (b->max).y) ? (a->max).y : (b->max).y;
}
