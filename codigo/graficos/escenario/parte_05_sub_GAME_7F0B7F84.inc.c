
/**
 * EU version drops the value parameter and is type void unlike US/JP which returns s32.
 * 
 * bgPortalDescend
 */
#if defined(VERSION_EU)
void sub_GAME_7F0B7F84(s32 roomnum, s32 portalnum /*canonically p*/, s32 depth, bbox2d *parentbox)
{
    bbox2d screenbox;
    coord3d *playerpos;
    s32 otherroom;
    struct PortalMetric metric;
    f32 playermetric;
    f32 portalmetric;
    s32 i;
 
    D_80044898++;
 
    if (depth >= 101)
    {
#ifdef DEBUG
        osSyncPrintf("bg: << Deep\n");
#endif
        return;
    }
 
    if (D_8004489C < depth)
    {
        return;
    }
 
    if (depth >= 16)
    {
        return;
    }
 
    if (depth);
 
#ifdef DEBUG
    assert(portalnum < PORTMAX);
    osSyncPrintf("bg: << bgPortalDescend: Inside out portal '%s' ", bgDebPrintPORTALID(portalnum));
#endif

    if (g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_DISABLED)
    {
        return;
    }
 
    i = (s32) &D_800442FC[portalnum];

    if (i);
 
    playerpos = bondviewGetCurrentPlayersPosition();
    sub_GAME_7F0B96CC(portalnum, &metric);
    playermetric = ((metric.normal.z * playerpos->z) + ((metric.normal.x * playerpos->x) + (metric.normal.y * playerpos->y))) * room_data_float1;
    portalmetric = sub_GAME_7F0B9990(portalnum);
 
    if (roomnum == g_BgPortals[portalnum].connectedRoom1)
    {
        otherroom = g_BgPortals[portalnum].connectedRoom2;
 
        if (metric.max <= (playermetric - portalmetric))
        {
            return;
        }
    }
    else
    {
        otherroom = g_BgPortals[portalnum].connectedRoom1;
 
        if ((playermetric + portalmetric) <= metric.min)
        {
            return;
        }
    }
 
    if (((metric.min - portalmetric) < playermetric) && (playermetric < (metric.max + portalmetric)))
    {
        screenbox.f[0][0] = g_CurrentPlayer->screensize.f[0][0];
        screenbox.f[0][1] = g_CurrentPlayer->screensize.f[0][1];
        screenbox.f[1][0] = g_CurrentPlayer->screensize.f[1][0];
        screenbox.f[1][1] = g_CurrentPlayer->screensize.f[1][1];
    }
    else
    {
        if (g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_SPECIAL)
        {
            if (!sub_GAME_7F0B5864(portalnum, &screenbox))
            {
                return;
            }
 
            otherroom = (g_BgPortals[portalnum].connectedRoom1 ^ g_BgPortals[portalnum].connectedRoom2) ^ roomnum;
 
            if (!bgIsRoomOnScreen(otherroom, (struct rectbbox *) &screenbox))
            {
                return;
            }
 
            screenbox.f[0][0] = g_CurrentPlayer->screensize.f[0][0];
            screenbox.f[0][1] = g_CurrentPlayer->screensize.f[0][1];
            screenbox.f[1][0] = g_CurrentPlayer->screensize.f[1][0];
            screenbox.f[1][1] = g_CurrentPlayer->screensize.f[1][1];
        }
        else
        {
            if (!sub_GAME_7F0B5864(portalnum, &screenbox))
            {
                return;
            }
 
            bgRectIntersect(&screenbox, parentbox);
            bgRectIntersect(&screenbox, &g_CurrentPlayer->screensize);
        }
 
        if ((screenbox.max.x <= screenbox.min.x) || (screenbox.max.y <= screenbox.min.y))
        {
            return;
        }
    }
 
    *((u8 *) i) = depth;
 
    if ((screenbox.min.x < screenbox.max.x) && (screenbox.min.y < screenbox.max.y))
    {
        if (sub_GAME_7F0B39BC(otherroom, depth, &screenbox, g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_SPECIAL))
        {
            return;
        }
    }
    else
    {
        return;
    }
 
    for (i = 0; g_BgPortals[i].offset_portal != NULL; i++)
    {
        if (i != portalnum)
        {
            if ((otherroom == g_BgPortals[i].connectedRoom1) || (otherroom == g_BgPortals[i].connectedRoom2))
            {
                bgQueuePortalTraversal(otherroom, i, depth + 1, &screenbox);
            }
        }
    }
}
#else
s32 sub_GAME_7F0B7F84(s32 value, s32 roomnum, s32 portalnum /*canonically p*/, s32 depth, bbox2d *parentbox)
{
    bbox2d screenbox;
    coord3d *playerpos;
    s32 otherroom;
    struct PortalMetric metric;
    f32 playermetric;
    f32 portalmetric;
    s32 i;
 
    D_80044898++;
 
    if (depth >= 101)
    {
#ifdef DEBUG
        osSyncPrintf("bg: << Deep\n");
#endif
        return value;
    }
 
    if (D_8004489C < depth)
    {
        return value;
    }
 
    if (depth >= 16)
    {
        return value;
    }
 
    if (depth);
 
#ifdef DEBUG
    assert(portalnum < PORTMAX);
    osSyncPrintf("bg: << bgPortalDescend: Inside out portal '%s' ", bgDebPrintPORTALID(portalnum));
#endif
 
    if (g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_DISABLED)
    {
        return value;
    }
 
    i = (s32) &D_800442FC[portalnum];

    if (i);
 
    playerpos = bondviewGetCurrentPlayersPosition();
    sub_GAME_7F0B96CC(portalnum, &metric);
    playermetric = ((metric.normal.z * playerpos->z) + ((metric.normal.x * playerpos->x) + (metric.normal.y * playerpos->y))) * room_data_float1;
    portalmetric = sub_GAME_7F0B9990(portalnum);
 
    if (roomnum == g_BgPortals[portalnum].connectedRoom1)
    {
        otherroom = g_BgPortals[portalnum].connectedRoom2;
 
        if (metric.max <= (playermetric - portalmetric))
        {
            return value;
        }
    }
    else
    {
        otherroom = g_BgPortals[portalnum].connectedRoom1;
 
        if ((playermetric + portalmetric) <= metric.min)
        {
            return value;
        }
    }
 
    if (((metric.min - portalmetric) < playermetric) && (playermetric < (metric.max + portalmetric)))
    {
        screenbox.f[0][0] = g_CurrentPlayer->screensize.f[0][0];
        screenbox.f[0][1] = g_CurrentPlayer->screensize.f[0][1];
        screenbox.f[1][0] = g_CurrentPlayer->screensize.f[1][0];
        screenbox.f[1][1] = g_CurrentPlayer->screensize.f[1][1];
    }
    else
    {
        if (g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_SPECIAL)
        {
            if (!sub_GAME_7F0B5864(portalnum, &screenbox))
            {
                return value;
            }
 
            otherroom = (g_BgPortals[portalnum].connectedRoom1 ^ g_BgPortals[portalnum].connectedRoom2) ^ roomnum;
 
            if (!bgIsRoomOnScreen(otherroom, (struct rectbbox *) &screenbox))
            {
                return value;
            }
 
            screenbox.f[0][0] = g_CurrentPlayer->screensize.f[0][0];
            screenbox.f[0][1] = g_CurrentPlayer->screensize.f[0][1];
            screenbox.f[1][0] = g_CurrentPlayer->screensize.f[1][0];
            screenbox.f[1][1] = g_CurrentPlayer->screensize.f[1][1];
        }
        else
        {
            if (!sub_GAME_7F0B5864(portalnum, &screenbox))
            {
                return value;
            }
 
            bgRectIntersect(&screenbox, parentbox);
            bgRectIntersect(&screenbox, &g_CurrentPlayer->screensize);
        }
 
        if ((screenbox.max.x <= screenbox.min.x) || (screenbox.max.y <= screenbox.min.y))
        {
            return value;
        }
    }
 
    *((u8 *) i) = depth;
 
    if ((screenbox.min.x < screenbox.max.x) && (screenbox.min.y < screenbox.max.y))
    {
        if (sub_GAME_7F0B39BC(otherroom, depth, &screenbox, g_BgPortals[portalnum].controlbytes1 & PORTALFLAG_SPECIAL))
        {
            return value;
        }
    }
    else
    {
        return value;
    }
 
    for (i = 0; g_BgPortals[i].offset_portal != NULL; i++)
    {
        if (i != portalnum)
        {
            if ((otherroom == g_BgPortals[i].connectedRoom1) || (otherroom == g_BgPortals[i].connectedRoom2))
            {
                bgQueuePortalTraversal(value, otherroom, i, depth + 1, &screenbox);
            }
        }
    }
 
    return value;
}
#endif


/**
 * Add to stack. Push and then increment position. Will wrap on overflow.
 *
 * Address 0x7F0B8374.
 */
s32 bgStackPush(s32 arg0)
{
    g_BgStack[g_BgStackCount] = arg0;
    g_BgStackCount = (s32) (g_BgStackCount + 1) % BG_STACK_SIZE;
    return arg0;
}


/**
 * Pop from stack. Decrement position and retrieve from there. Wraps on underflow.
 *
 * Address 0x7F0B83B0.
 */
s32 bgStackPop(void)
{
    s32 val;

    // ok, who thought this was a good idea
    val = g_BgStack[g_BgStackCount = (g_BgStackCount + (BG_STACK_SIZE-1)) % BG_STACK_SIZE];
    return val;
}


s32 bgStackGetNthValueFromEnd(s32 n) 
{
    return g_BgStack[((g_BgStackCount - n) + (BG_STACK_SIZE - 1)) % BG_STACK_SIZE];
}

GlobalVisCommand *parse_global_vis_command_list(GlobalVisCommand *cmd, s32 execute)
{
    static Unk80081600 dword_CODE_bss_80081600;

    GlobalVisCommand  *ret;
    s32                value;
    bbox2d             sp68;
    bbox2d             sp58;
    u8                 preload_ok = TRUE;

    dword_CODE_bss_80081600.unk10 = FALSE;

    if (cmd == NULL)
    {
        return cmd;
    }

    while (TRUE)
    {
        switch (cmd->type)
        {
            case VISOP_END:
                return cmd;

            case VISOP_PUSH:
                if (execute)
                {
                    bgStackPush(cmd->arg);
                }

                cmd += cmd->length;
                break;

            case VISOP_POP:
                if (execute)
                {
                    bgStackPop();
                }

                cmd += cmd->length;
                break;

            case VISOP_AND:
                if (execute)
                {
                    value = bgStackPop();
                    bgStackPush(bgStackPop() & value);
                }

                cmd += cmd->length;
                break;

            case VISOP_OR:
                if (execute)
                {
                    value = bgStackPop();
                    bgStackPush(bgStackPop() | value);
                }

                cmd += cmd->length;
                break;

            case VISOP_NOT:
                if (execute)
                {
                    bgStackPush(bgStackPop() == 0);
                }

                cmd += cmd->length;
                break;

            case VISOP_XOR:
                if (execute)
                {
                    value = bgStackPop();
                    bgStackPush(bgStackPop() ^ value);
                }

                cmd += cmd->length;
                break;

            case VISOP_PUSH_IF_ROOM_IN_RANGE:
                if (execute)
                {
                    s32 curroom;

                    curroom = g_BgCurrentRoom;

                    bgStackPush(cmd[1].arg <= curroom && curroom <= cmd[2].arg);
                }

                cmd += cmd->length;
                break;

            case VISOP_FORCE_VISIBLE:
                if (execute)
                {
                    dword_CODE_bss_80081600.unk0.f[0][0] = g_CurrentPlayer->screensize.f[0][0];
                    dword_CODE_bss_80081600.unk0.f[0][1] = g_CurrentPlayer->screensize.f[0][1];
                    dword_CODE_bss_80081600.unk0.f[1][0] = g_CurrentPlayer->screensize.f[1][0];
                    dword_CODE_bss_80081600.unk0.f[1][1] = g_CurrentPlayer->screensize.f[1][1];

                    current_visibility = FALSE;
                }

                cmd += cmd->length;
                break;

            case VISOP_MATCH_PORTAL_VIS:
                if (execute)
                {
                    if (sub_GAME_7F0B5864(cmd[1].arg, &dword_CODE_bss_80081600.unk0) == 0)
                    {
                        current_visibility = TRUE;
                    }
                    else if (bgRectIntersect(&dword_CODE_bss_80081600.unk0, &g_CurrentPlayer->screensize) == 0)
                    {
                        current_visibility = TRUE;
                    }
                    else
                    {
                        current_visibility = FALSE;
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_VISIBLE_IF_SEEN_THROUGH_PORTAL:
                if (execute)
                {
                    if (sub_GAME_7F0B5864(cmd[1].arg, &sp68) && bgRectIntersect(&sp68, &g_CurrentPlayer->screensize))
                    {
                        if (current_visibility)
                        {
                            bbox2dCopy(&dword_CODE_bss_80081600.unk0, &sp68);
                            current_visibility = FALSE;
                        }
                        else
                        {
                            bgRectOutersect(&dword_CODE_bss_80081600.unk0, &sp68);
                        }
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_NOT_VISIBLE_IF_SEEN_THROUGH_PORTAL:
                if (execute && !current_visibility)
                {
                    if (!sub_GAME_7F0B5864(cmd[1].arg, &sp58))
                    {
                        current_visibility = TRUE;
                    }
                    else if (!bgRectIntersect(&sp58, &g_CurrentPlayer->screensize))
                    {
                        current_visibility = TRUE;
                    }
                    else if (!bgRectIntersect(&dword_CODE_bss_80081600.unk0, &sp58))
                    {
                        current_visibility = TRUE;
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_ADD_VISIBLE_ROOM:
                if (execute && !current_visibility)
                {
                    if (bgIsRoomOnScreen(cmd[1].arg, (struct rectbbox *)&dword_CODE_bss_80081600.unk0))
                    {
                        sub_GAME_7F0B39BC(cmd[1].arg, 0, &dword_CODE_bss_80081600.unk0, 0);

                        list_visible_rooms_in_cur_global_vis_packet[num_visible_rooms_in_cur_global_vis_packet] = cmd[1].arg;

                        num_visible_rooms_in_cur_global_vis_packet++;
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_DISABLE_ROOM:
                if (execute)
                {
                    g_BgRoomInfo[cmd[1].arg].room_loaded_mask = TRUE;
                }

                cmd += cmd->length;
                break;

            case VISOP_DISABLE_ROOM_RANGE:
                if (execute)
                {
                    s32 room;

                    room = cmd[1].arg;

                    while (room <= cmd[2].arg)
                    {
                        g_BgRoomInfo[room].room_loaded_mask = TRUE;
                        room++;
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_PRELOAD_ROOM:
                if (execute && preload_ok)
                {
                    preload_ok = !bgCheckIfRoomModelNeedsLoad(cmd[1].arg);
                }

                cmd += cmd->length;
                break;

            case VISOP_PRELOAD_ROOM_RANGE:
                if (execute)
                {
                    s32 room;

                    room = cmd[1].arg;

                    while (room <= cmd[2].arg)
                    {
                        if (preload_ok)
                        {
                            preload_ok = !bgCheckIfRoomModelNeedsLoad(room);
                        }

                        room++;
                    }
                }

                cmd += cmd->length;
                break;

            case VISOP_REMOVE_VIS:
                if (execute)
                {
                    current_visibility = TRUE;
                }

                cmd += cmd->length;
                break;

            case VISOP_IF_STATEMENT:
                ret = parse_global_vis_command_list(cmd + cmd->length, execute);
                ret += ret->length;
                cmd = ret;
                break;

            case VISOP_ENDIF_CONTINUE_EXEC:
                cmd += cmd->length;
                dword_CODE_bss_80081600.unk10 = FALSE;
                return cmd;

            case VISOP_DONT_EXEC_COMMANDS_EVEN_ON_RETURN:
                cmd += cmd->length;

                if (execute)
                {
                    execute                       = FALSE;
                    dword_CODE_bss_80081600.unk10 = TRUE;
                }
                else
                {
                    execute = FALSE;
                }

                break;

            case VISOP_IF_STATEMENT_PULL_FROM_STACK:
                value = bgStackPop();

                ret = parse_global_vis_command_list(cmd + cmd->length, value & execute);
                cmd = ret;

                if (!dword_CODE_bss_80081600.unk10)
                {
                    continue;
                }

                execute = FALSE;
                break;

            case VISOP_TOGGLE_EXEC_VS_READONLY:
                execute ^= TRUE;
                cmd += cmd->length;
                break;

            case VISOP_ENDIF:
                cmd += cmd->length;
                return cmd;

            default:
                return cmd;
        }
    }
}

#ifndef VERSION_EU
struct unk_portalstruct table_for_portals[PORTMAX];
#endif

#define RS_STOP 0


// Something about portals. Void* are structs.
void *sub_GAME_7F0B8A24(s32 *pc) 
{

    current_visibility = 0;
    if (!pc)
    {
        return pc;
    }

    bgStackGetNthValueFromEnd(0);
    #ifdef DEBUG
    assert( pc->type==RS_STOP)
    #endif

    return parse_global_vis_command_list(pc, 1);
}


/**
 * Address: 7F0B8A6C
 */
void bgDetermineVisibleRooms(void) 
{
    f32 screenbounds[4];
    s32 var_s0;
    s32 temp_a0;
#if defined(LEFTOVERDEBUG)
    s32 sp44;
#endif
    s32 temp_v1;
    s32 i;

    bgUpdateCurrentPlayerScreenMinMax();

    screenbounds[0] = g_CurrentPlayer->screensize.min.x;
    screenbounds[1] = g_CurrentPlayer->screensize.min.y;
    screenbounds[2] = g_CurrentPlayer->screensize.max.x;
    screenbounds[3] = g_CurrentPlayer->screensize.max.y;

    bgResetPortalVisitCounts();

    for (i = 0; i < MAXROOMCOUNT; i++) 
    {
        g_BgRoomInfo[i].room_rendered = 0;
        g_BgRoomInfo[i].room_neighbor_to_rendered = 0;
        g_BgRoomInfo[i].room_loaded_mask = 0;
    }

    for (i = 0; i < PORTMAX; i++) 
    {
        D_800442FC[i] = 0;
    }
    
    D_80044858 = (s32) (D_80044858 + 1) % 10;

#if defined(LEFTOVERDEBUG)
    dword_CODE_bss_8007FF98 = 0;
#else
    *(s32 *) &dword_CODE_bss_8007FFA0[120] = 0;
#endif
    D_80044898 = 0;

    bgResetPortalQueue();
    sub_GAME_7F0B5168();
    sub_GAME_7F0B8A24(dword_CODE_bss_8007FF90);

    if (1);

    /**
     * If the level is Cradle, or has no portals, skip the portal occlusion culling algorithm. Just add every room in the player's
     * screen bounds to the list of rooms to draw.
     */
    if ((levelentry_index == LEVEL_INDEX_CRAD) || (g_BgPortals->offset_portal == NULL)) 
    {
        if (levelentry_index == LEVEL_INDEX_CRAD) 
        {
            sub_GAME_7F0B39BC(9, 0, &g_CurrentPlayer->screensize, 1);
        }

        for (var_s0 = 1; var_s0 < g_MaxNumRooms; var_s0++) 
        {
            if (bgIsRoomOnScreen(var_s0, &g_CurrentPlayer->screensize) != 0) 
            {
                sub_GAME_7F0B39BC(var_s0, 0, &g_CurrentPlayer->screensize, 1);
            }
        }
    } 
    else 
    {
        // This can never execute since the above branch is taken if the level is Cradle.
        if (levelentry_index == LEVEL_INDEX_CRAD) 
        {
            sub_GAME_7F0B39BC(9, 0, &g_CurrentPlayer->screensize, 1);
        }

        sub_GAME_7F0B39BC(g_BgCurrentRoom, 0, &g_CurrentPlayer->screensize, 1);

        for (var_s0 = 0; g_BgPortals[var_s0].offset_portal != NULL; var_s0++) 
        {
            if ((g_BgCurrentRoom == g_BgPortals[var_s0].connectedRoom1) || (g_BgCurrentRoom == g_BgPortals[var_s0].connectedRoom2)) 
            {
#if defined(LEFTOVERDEBUG)
                bgQueuePortalTraversal(0, g_BgCurrentRoom, var_s0, 1, screenbounds);
#else
                bgQueuePortalTraversal(g_BgCurrentRoom, var_s0, 1, screenbounds);
#endif
            }
        }

#if defined(LEFTOVERDEBUG)
        sp44 = 0;

        while (bgProcessNextQueuedPortal(&sp44) != 0) 
        {
            // empty
        }

        if (1);
#else
        while (bgProcessNextQueuedPortal() != 0) 
        {
            // empty
        }
#endif
    }

    for (var_s0 = 0; g_BgPortals[var_s0].offset_portal != NULL; var_s0++) 
    {
        temp_v1 = g_BgPortals[var_s0].connectedRoom1;
        temp_a0 = g_BgPortals[var_s0].connectedRoom2;

        if ((g_BgRoomInfo[temp_v1].room_rendered != 0) && (g_BgRoomInfo[temp_a0].room_rendered == 0)) 
        {
            g_BgRoomInfo[temp_a0].room_neighbor_to_rendered = 1;
        } 
        else if ((g_BgRoomInfo[temp_a0].room_rendered != 0) && (g_BgRoomInfo[temp_v1].room_rendered == 0)) 
        {
            g_BgRoomInfo[temp_v1].room_neighbor_to_rendered = 1;
        }
    }
}


/**
 * Address 0x7F0B8D78.
*/
Gfx *sub_GAME_7F0B8D78(Gfx *arg0)
{
    s32 i;
    if (levelentry_index == LEVEL_INDEX_DAM)
    {
        for (i=0; i<g_BgNumberOfRoomsDrawn; i++)
        {
            // The lake in dam is a single giant room, id 0x23
            if (dword_CODE_bss_8007FFA0[i].roomid == 0x23)
            {
                // speculation in discord: unk1 is probably draw order or similar,
                // this is a hack to draw the lake first.
                dword_CODE_bss_8007FFA0[i].unk1 = 0;
                break;
            }
        }
    }

    return bgScissorCurrentPlayerViewDefault(sub_GAME_7F0B3C8C(arg0));
}


/**
 * Unreferenced.
 */
s32 sub_GAME_7F0B8DF4(s32 room, s32 *portalnums, s32 max)
{
    bg_portal_data_entry *base;
    bg_portal_data_entry *portal;
    s32 count;
    s32 i;
    s32 offset;

    count = 0;
    i = 0;
    base = g_BgPortals;

    if (room);

    if (base->offset_portal != NULL)
    {
        offset = 0;
        portal = base;

        do
        {
            if ((room == portal->connectedRoom1) || (room == portal->connectedRoom2))
            {
                portalnums[count] = i;
                count++;
            }

            if (count >= max)
            {
                return count;
            }

            offset += 8;
            i++;
            portal = (bg_portal_data_entry *) (((u8 *) g_BgPortals) + offset);
        }
        while (portal->offset_portal != NULL);
    }

    return count;
}


// Copies visible rooms to a list
// Address: 0x7F0B8E98
s32 bgCopyVisibleRoomsToList(s32 *rooms, s32 max)
{
    s32 i;

    for (i = 0; (i < num_visible_rooms_in_cur_global_vis_packet) && (i < max); i++) {
        rooms[i] = list_visible_rooms_in_cur_global_vis_packet[i];
    }

    return i;
}


/**
 * Create a list of rooms connected to roomIndex.
 * @param roomIndex    Room to query.
 * @param list         Output buffer for connected room indices.
 * @param max          Max number of entries to write.
 * @return             Number of rooms written to the list.
 */
s32 bgGetConnectedRooms(s32 roomIndex, s32* list, s32 max)
{
    s32 len = 0;
    s32 i;
    s32 p;
    s32 connectedRoom1;
    s32 connectedRoom2;

    for (p = 0; g_BgPortals[p].offset_portal != NULL; p++) {
        connectedRoom1 = g_BgPortals[p].connectedRoom1;
        connectedRoom2 = g_BgPortals[p].connectedRoom2;

        if (connectedRoom1 == roomIndex) {
            connectedRoom1 = connectedRoom2;
            connectedRoom2 = roomIndex;
        }

        if (connectedRoom2 == roomIndex) {
            for (i = 0; i < len; i++) {
                if (list[i] == connectedRoom1) {
                    goto end;
                }
            }

            list[len] = connectedRoom1;
            len++;

            if (len >= max) {
                return len;
            }
end:
            if (1);
        }
    }

    return len;
}


// Scan all portals to see if these rooms are connected
//
// Room data doesn't contain a list of its portals, so it goes through
// the whole list of portals which seems naive and inefficient.
//
// Address: 0x7F0B8FD0
bool bgRoomsSharePortal(s32 room1, s32 room2) 
{
    s32 i;

    for (i = 0; g_BgPortals[i].offset_portal != NULL; i++)
    {
        s32 v0 = g_BgPortals[i].connectedRoom1;
        s32 v1 = g_BgPortals[i].connectedRoom2;

        if (v0 == room1 && v1 == room2)
        {
            return TRUE;
        }

        if (v1 == room1 && v0 == room2)
        {
            return TRUE;
        }
    }
    return FALSE;
}


/**
 * Unreferenced.
 *
 * Adjusts value in bgViewRelated and returns the new value.
 *
 * @param index: index into bgViewRelated.
 * @param times: multiples value by this amount first.
 * @param add: then adds this.
 *
 * Address 0x7F0B9040.
 */
f32 bgTimesAddViewRelatedMaybe(s32 index, f32 times, f32 add)
{
    bgViewRelated[index] = (s32) (((f32) bgViewRelated[index] * times) + add);
    return (f32) bgViewRelated[index];
}




