
void bgBuildRoomVtxBounds(s32 roomID)
{
    s32 cmdindex;
    Gfx *gdl;
    Vtx *vertices;
    RoomVtxBatchBounds *points;
    s32 numpoints;
    RoomVtxBatchBounds *point;
    s32 i;
    s32 numvertices;
    Vtx *vtx;

    // Check if a cached bounding box is already present for this room
    if (g_BgRoomInfo[roomID].vtx_batch_bounds != NULL)
    {
        return;
    }

    gdl = g_BgRoomInfo[roomID].ptr_expanded_mapping_info;

    vertices = g_BgRoomInfo[roomID].vertices;
    cmdindex = 0;
    numpoints = 0;

    while (GFX_COMANDO(&gdl[cmdindex]) != G_ENDDL)
    {
        if (GFX_COMANDO(&gdl[cmdindex]) == G_VTX) 
        {
            numpoints++;
        }
        cmdindex++;
    }

    points = memaAlloc(ALIGN16(numpoints * sizeof(RoomVtxBatchBounds)));

    if (ALIGN16(numpoints * sizeof(RoomVtxBatchBounds))) {}

    if (points == NULL)
    {
        return;
    }

    g_BgRoomInfo[roomID].vtx_batch_bounds = points;
    g_BgRoomInfo[roomID].num_vtx_batch_bounds = numpoints;

    numpoints = 0;
    cmdindex = 0;

    while (GFX_COMANDO(&gdl[cmdindex]) != G_ENDDL)
    {
        if (GFX_COMANDO(&gdl[cmdindex]) == G_VTX)
        {
            point = &points[numpoints];

            points[numpoints].gdlindex = cmdindex;

            for (i = 0; i < 3; i++) 
            {
                points[numpoints].min[i] = 0x7fff;
                points[numpoints].max[i] = -0x8000;
            }

            numvertices = ((GFX_DMA_PARAMETRO(&gdl[cmdindex]) >> 4) & 0xf) + 1;

            vtx = (Vtx *)(SEGMENT_OFFSET(GFX_DMA_DIRECCION(&gdl[cmdindex])) + (u32)vertices);

            for (i = 0; i < numvertices; i++)
            {
                if (points[numpoints].xmin > vtx[i].v.ob[0])
                {
                    points[numpoints].xmin = vtx[i].v.ob[0];
                }

                if (points[numpoints].ymin > vtx[i].v.ob[1])
                {
                    points[numpoints].ymin = vtx[i].v.ob[1];
                }

                if (points[numpoints].zmin > vtx[i].v.ob[2])
                {
                    points[numpoints].zmin = vtx[i].v.ob[2];
                }

                if (points[numpoints].xmax < vtx[i].v.ob[0])
                {
                    points[numpoints].xmax = vtx[i].v.ob[0];
                }

                if (points[numpoints].ymax < vtx[i].v.ob[1])
                {
                    points[numpoints].ymax = vtx[i].v.ob[1];
                }

                if (points[numpoints].zmax < vtx[i].v.ob[2])
                {
                    points[numpoints].zmax = vtx[i].v.ob[2];
                }
            }


            if (points[numpoints].xmin == points[numpoints].xmax)
            {
                points[numpoints].xmax++;
            }

            if (points[numpoints].ymin == points[numpoints].ymax)
            {
                points[numpoints].ymax++;
            }

            if (points[numpoints].zmin == points[numpoints].zmax)
            {
                points[numpoints].zmax++;
            }


            points[numpoints].xmin += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.x;
            points[numpoints].ymin += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.y;
            points[numpoints].zmin += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.z;

            points[numpoints].xmax += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.x;
            points[numpoints].ymax += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.y;
            points[numpoints].zmax += (s32)ptr_bgdata_room_fileposition_list[roomID].pos.z;
            numpoints++;
        }
        cmdindex++;
    }
}

#undef ALIGN16
#undef SEGMENT_OFFSET


/**
 * Slab method ray vs axis aligned bounding box test, written to be division-free.
 */
bool bgTestRayIntersectsBbox(coord3d *origin, coord3d *dir, s32 *bbox_min, s32 *bbox_max)
{
    coord3d bbox_min_f;
    coord3d bbox_max_f;
    u32 stack[4];
    f32 f0;
    f32 f0_2;
    f32 f2;
    f32 f2_2;
    f32 f6;
    f32 f10;
    f32 sp34;
    f32 sp30;
    f32 f16;
    f32 f18;
    f32 f18_2;
    f32 sp20;
    f32 f12;
    f32 f12_2;
    f32 f14;
    f32 f14_2;

    bbox_min_f.f[0] = bbox_min[0];
    bbox_min_f.f[1] = bbox_min[1];
    bbox_min_f.f[2] = bbox_min[2];

    bbox_max_f.f[0] = bbox_max[0];
    bbox_max_f.f[1] = bbox_max[1];
    bbox_max_f.f[2] = bbox_max[2];

    // x
    f18 = dir->x;
    f16 = bbox_max_f.x - origin->x;
    f14 = bbox_min_f.x - origin->x;

    if (f18 < 0.0f)
    {
        f18 = -f18;
        f14 = -f14;
        f16 = -f16;
    }

    if (f14 < 0.0f && f16 < 0.0f)
    {
        return FALSE;
    }

    if (f16 < f14)
    {
        f32 tmp = f14;
        f14 = f16;
        f16 = tmp;
    }

    // y
    f12 = dir->y;
    f2 = bbox_max_f.y - origin->y;
    f0 = bbox_min_f.y - origin->y;

    if (f12 < 0.0f)
    {
        f12 = -f12;
        f0 = -f0;
        f2 = -f2;
    }

    if (f0 < 0.0f && f2 < 0.0f)
    {
        return FALSE;
    }

    if (f2 < f0)
    {
        sp20 = f0;
        f0 = f2;
        f2 = sp20;
    }

    f6 = f14 * f12;
    f10 = f0 * f18;

    if (f10 < f6)
    {
        if (f2 * f18 < f6)
        {
            return FALSE;
        }

        sp34 = f14;
        sp30 = f18;
    }
    else
    {
        if (f16 * f12 < f10)
        {
            return FALSE;
        }

        sp34 = f0;
        sp30 = f12;
    }

    if (f16 * f12 < f2 * f18)
    {
        f0_2 = f16;
        f14_2 = f18;
    }
    else
    {
        f0_2 = f2;
        f14_2 = f12;
    }

    // z
    f2_2 = dir->z;
    f12_2 = bbox_max_f.z - origin->z;
    f18_2 = bbox_min_f.z - origin->z;

    if (f2_2 < 0.0f)
    {
        f2_2 = -f2_2;
        f18_2 = -f18_2;
        f12_2 = -f12_2;
    }

    if (f18_2 < 0.0f && f12_2 < 0.0f)
    {
        return FALSE;
    }

    if (f12_2 < f18_2)
    {
        f32 tmp = f18_2;
        f18_2 = f12_2;
        f12_2 = tmp;
    }

    if (sp34 * f2_2 < f18_2 * sp30)
    {
        if (f0_2 * f2_2 < f18_2 * f14_2)
        {
            return FALSE;
        }
    }
    else
    {
        if (f12_2 * sp30 < sp34 * f2_2)
        {
            return FALSE;
        }
    }

    return TRUE;
}


bool bgTestRayIntersectionInRoom(coord3d *from, coord3d *to, coord3d *dir, RoomVtxBatchBounds *point, s32 roomnum, struct HitThing *hitthing)
{
    Vertex *vtxbase;
    Vertex *v;

    union {
        s32 word;
        Vertex *vertices;
        s_room_info *roominfo;
    } temp;

    s32 op;
    s32 found;
    Gfx *gdl;
    HitThing hitbuf;
    Gfx *tcmd;
    s32 bestScore;
    s32 idx[3];
    s32 vtxoff;
    BoundVec bboxMin;
    BoundVec bboxMax;
    s32 *p;
    s32 i;
    s32 s2;
    s32 texnum;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 dist;
    s32 idx2[3];
    s32 score;
    BoundVec bboxMin2;
    BoundVec bboxMax2;

    struct {
        s32 unused;
        s_room_info *roominfo;
        s32 padding[6];
    } local;

    gdl = (Gfx *) g_BgRoomInfo[roomnum].ptr_expanded_mapping_info;
    gdl = &gdl[point->gdlindex];
    vtxoff = GFX_BYTE(gdl, 1) & 0xf;
    temp.vertices = (Vertex *)g_BgRoomInfo[roomnum].vertices;
    vtxbase = (Vertex *)((s32)temp.vertices + (((u32 *)gdl)[1] & 0x00ffffff));
    temp.roominfo = &g_BgRoomInfo[roomnum];
    bestScore = 0x7FFFFFFF;
    found = 0;
    gdl++;
    op = GFX_COMANDO(gdl);

    if ((op != G_VTX) && (op != ((s8) G_ENDDL)))
    {
        local.roominfo = temp.roominfo;

        do
        {
            if (op == ((s8) G_TRI1))
            {
                bboxMin = D_80044868;
                bboxMax = D_80044874;
                score = dist;
                idx[0] = (GFX_BYTE(gdl, 5) / 10) - vtxoff;
                idx[1] = (GFX_BYTE(gdl, 6) / 10) - vtxoff;
                idx[2] = (GFX_BYTE(gdl, 7) / 10) - vtxoff;
                i = 0;
                
                do
                {
                    v = vtxbase;
                    v += idx[i];

                    if (v->coord.x < bboxMin.x)
                    {
                        bboxMin.x = v->coord.x;
                    }
                    if (bboxMax.x < v->coord.x)
                    {
                        bboxMax.x = v->coord.x;
                    }
                    if (v->coord.y < bboxMin.y)
                    {
                        bboxMin.y = v->coord.y;
                    }
                    if (bboxMax.y < v->coord.y)
                    {
                        bboxMax.y = v->coord.y;
                    }

                    if (roomnum);

                    if (v->coord.z < bboxMin.z)
                    {
                        bboxMin.z = v->coord.z;
                    }
                    if (bboxMax.z < v->coord.z)
                    {
                        bboxMax.z = v->coord.z;
                    }
                    i++;
                } 
                while (i < 3);

                bboxMin.x += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.x;
                bboxMin.y += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.y;
                bboxMin.z += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.z;
                bboxMax.x += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.x;
                bboxMax.y += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.y;
                bboxMax.z += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.z;

                if (bgTestRayIntersectsBbox(from, dir, (s32 *) (&bboxMin), (s32 *) (&bboxMax)))
                {
                    if (intersectRayTriangle((Vertex *)((s32)vtxbase - (0 - (idx[0] << 4))), (Vertex *)((s32)vtxbase - (0 - (idx[1] << 4))), (Vertex *)((s32)vtxbase - (0 - (idx[2] << 4))), (coord3d *) (((roomnum * 24) + ((s32) ptr_bgdata_room_fileposition_list)) + 12), from, to, dir, &hitbuf))
                    {
                        tcmd = gdl;
                        dx = ((s32) hitbuf.hitpos.x) - ((s32) from->x);
                        dy = ((s32) hitbuf.hitpos.y) - ((s32) from->y);
                        dz = ((s32) hitbuf.hitpos.z) - ((s32) from->z);
                        dist = ((dx * dx) + (dy * dy)) + (dz * dz);
                        score = dist;
                        found = 1;

                        if ((GFX_BYTE(gdl, 0) != G_SETTIMG) && (dist || vtxbase || 1) && (((Gfx *) local.roominfo->ptr_expanded_mapping_info) < gdl))
                        {
                            do
                            {
                                tcmd--;
                                if (GFX_BYTE(tcmd, 0) == G_SETTIMG)
                                {
                                    break;
                                }
                            }
                            while (((Gfx *) local.roominfo->ptr_expanded_mapping_info) < tcmd);
                        }

                        if (tcmd == ((Gfx *) local.roominfo->ptr_expanded_mapping_info))
                        {
                            texnum = -1;
                        }
                        else
                        {
                            temp.word = ((u32 *) tcmd)[1] - 8;
                            texnum = *((u16 *) PHYS_TO_K0(temp.word));
                        }

                        if (check_if_imageID_is_light(texnum))
                        {
                            score = dist - 4;
                        }

                        if (dist);

                        // Texture 0x4FD is used for the light shafts that come through windows in Archives.
                        if ((score < bestScore) && (texnum != 0x4FD))
                        {
                            bestScore = score;
                            hitthing->hitpos.x = hitbuf.hitpos.x;
                            hitthing->hitpos.y = hitbuf.hitpos.y;
                            hitthing->hitpos.z = hitbuf.hitpos.z;
                            hitthing->normal.x = hitbuf.normal.x;
                            hitthing->normal.y = hitbuf.normal.y;
                            hitthing->normal.z = hitbuf.normal.z;
                            hitthing->vtx0 = &vtxbase[idx[0]];
                            hitthing->vtx1 = &vtxbase[idx[1]];
                            hitthing->vtx2 = &vtxbase[idx[2]];
                            hitthing->texturenum = texnum;
                            hitthing->tricmd = gdl;
                            hitthing->unk28 = 0;
                        }
                    }
                }
            }
            else
            {
                if (op == ((s8) G_TRI4))
                {
                    // Keep this line as-is for matching.
                    s2 = 0; do
                    {
                        bboxMin2 = D_80044880;
                        bboxMax2 = D_8004488C;

                        if (s2 == 0)
                        {
                            idx2[0] = (((u32 *) gdl)[1] & 0xf) - vtxoff;
                            idx2[1] = (((u32) GFX_BYTE(gdl, 7)) >> 4) - vtxoff;
                            idx2[2] = (((u32 *) gdl)[0] & 0xf) - vtxoff;
                        }
                        else if (s2 == 1)
                        {
                            idx2[0] = (GFX_BYTE(gdl, 6) & 0xf) - vtxoff;
                            idx2[1] = (((u32) GFX_MEDIA(gdl, 3)) >> 12) - vtxoff;
                            idx2[2] = (((u32) GFX_BYTE(gdl, 3)) >> 4) - vtxoff;
                        }
                        else if (s2 == 2)
                        {
                            idx2[0] = (GFX_MEDIA(gdl, 2) & 0xf) - vtxoff;
                            idx2[1] = (((u32) GFX_BYTE(gdl, 5)) >> 4) - vtxoff;
                            idx2[2] = (GFX_BYTE(gdl, 2) & 0xf) - vtxoff;
                        }
                        else
                        {
                            idx2[0] = (GFX_BYTE(gdl, 4) & 0xf) - vtxoff;
                            idx2[1] = (((u32 *) gdl)[1] >> 28) - vtxoff;
                            idx2[2] = (((u32) GFX_MEDIA(gdl, 1)) >> 12) - vtxoff;
                        }

                        i = 0;

                        do
                        {
                            v = vtxbase;
                            v += idx2[i];
                            if (v->coord.x < bboxMin2.x)
                            {
                                bboxMin2.x = v->coord.x;
                            }
                            if (bboxMax2.x < v->coord.x)
                            {
                                bboxMax2.x = v->coord.x;
                            }
                            if (v->coord.y < bboxMin2.y)
                            {
                                bboxMin2.y = v->coord.y;
                            }
                            if (bboxMax2.y < v->coord.y)
                            {
                                bboxMax2.y = v->coord.y;
                            }
                            if (v->coord.z < bboxMin2.z)
                            {
                                bboxMin2.z = v->coord.z;
                            }
                            if (bboxMax2.z < v->coord.z)
                            {
                                bboxMax2.z = v->coord.z;
                            }
                            i++;
                        } 
                        while (i < 3);
                        
                        bboxMin2.x += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.x;
                        bboxMin2.y += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.y;
                        bboxMin2.z += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.z;
                        bboxMax2.x += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.x;
                        bboxMax2.y += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.y;
                        bboxMax2.z += (s32) ptr_bgdata_room_fileposition_list[roomnum].pos.z;

                        if (bgTestRayIntersectsBbox(from, dir, (s32 *) (&bboxMin2), (s32 *) (&bboxMax2)))
                        {
                            if (intersectRayTriangle((Vertex *)((s32)vtxbase - (0 - (idx2[0] << 4))), (Vertex *)((s32)vtxbase - (0 - (idx2[1] << 4))), (Vertex *)((s32)vtxbase - (0 - (idx2[2] << 4))), (coord3d *) (((roomnum * 24) + ((s32) ptr_bgdata_room_fileposition_list)) + 12), from, to, dir, &hitbuf))
                            {
                                tcmd = gdl;
                                dx = ((s32) hitbuf.hitpos.x) - ((s32) from->x);
                                dy = ((s32) hitbuf.hitpos.y) - ((s32) from->y);
                                dz = ((s32) hitbuf.hitpos.z) - ((s32) from->z);
                                dist = ((dx * dx) + (dy * dy)) + (dz * dz);
                                score = dist;
                                found = 1;

                                if ((GFX_BYTE(gdl, 0) != G_SETTIMG) && (dist || vtxbase || 1) && (((Gfx *) local.roominfo->ptr_expanded_mapping_info) < gdl))
                                {
                                    do
                                    {
                                        tcmd--;
                                        if (GFX_BYTE(tcmd, 0) == G_SETTIMG)
                                        {
                                            break;
                                        }
                                    }
                                    while (((Gfx *) local.roominfo->ptr_expanded_mapping_info) < tcmd);
                                }
                                
                                if (tcmd == ((Gfx *) local.roominfo->ptr_expanded_mapping_info))
                                {
                                    texnum = -1;
                                }
                                else
                                {
                                    temp.word = ((u32 *) tcmd)[1] - 8;
                                    texnum = *((u16 *) PHYS_TO_K0(temp.word));
                                }

                                if (check_if_imageID_is_light(texnum))
                                {
                                    score = dist - 4;
                                }

                                if ((score || dist));

                                if ((score < bestScore) && (texnum != 0x4FD))
                                {
                                    bestScore = score;
                                    hitthing->hitpos.x = hitbuf.hitpos.x;
                                    hitthing->hitpos.y = hitbuf.hitpos.y;
                                    hitthing->hitpos.z = hitbuf.hitpos.z;
                                    hitthing->normal.x = hitbuf.normal.x;
                                    hitthing->normal.y = hitbuf.normal.y;
                                    hitthing->normal.z = hitbuf.normal.z;
                                    hitthing->vtx0 = &vtxbase[idx2[0]];
                                    hitthing->vtx1 = &vtxbase[idx2[1]];
                                    hitthing->vtx2 = &vtxbase[idx2[2]];
                                    hitthing->texturenum = texnum;
                                    hitthing->tricmd = gdl;
                                    hitthing->unk28 = s2 + 1;
                                }
                            }
                        }
                        s2++;
                    }
                    while (s2 != 4);
                }
            }

            gdl++;
            op = GFX_COMANDO(gdl);
        }
        while ((op != G_VTX) && (op != ((s8) G_ENDDL)));
    }

    return found;
}


/**
 * In order to make bgTestBulletHitBackground match, 4 bytes had to dropped from the regular HitThing struct.
 * There might be an alternate way of matching this that doesn't require the sub-struct.
 */
struct HitThingSub {
    coord3d hitpos;     // 0x00
    coord3d normal;     // 0x0c

    Vertex *vtx0;       // 0x18
    Vertex *vtx1;       // 0x1c
    Vertex *vtx2;       // 0x20

    Gfx *tricmd;        // 0x24 - display-list command associated with hit triangle

    s16 unk28;          // 0x28
    s16 texturenum;     // 0x2a
};


bool bgTestBulletHitBackground(coord3d *from, coord3d *to, s32 roomnum, struct HitThing *hit)
{
    RoomVtxBatchBounds *point;
    s16 numpoints;
    coord3d fromscaled;
    coord3d toscaled;
    coord3d dir;
    s32 i;
    struct HitThingSub tmp;
    f32 scale;
    s32 bestdist;
    s32 dist;
    bool found;
    s32 score;
    s32 dx;
    s32 dy;
    s32 dz;

    found = FALSE;
    bestdist = 0x7fffffff;

    scale = room_data_float1;
    fromscaled.x = from->x * scale;
    fromscaled.y = from->y * scale;
    fromscaled.z = from->z * scale;
    toscaled.x = to->x * scale;
    toscaled.y = to->y * scale;
    toscaled.z = to->z * scale;
    dir.x = toscaled.x - fromscaled.x;
    dir.y = toscaled.y - fromscaled.y;
    dir.z = toscaled.z - fromscaled.z;
    point = g_BgRoomInfo[roomnum].vtx_batch_bounds;
    point = g_BgRoomInfo[roomnum].vtx_batch_bounds;

    if (point == NULL)
    {
        return FALSE;
    }

    numpoints = g_BgRoomInfo[roomnum].num_vtx_batch_bounds;

    for (i = 0; i < numpoints; i++) 
    {
        if (!bgTestRayIntersectsBbox(&fromscaled, &dir, &point[i].xmin, &point[i].xmax)) 
        {
            continue;
        }

        if (!bgTestRayIntersectionInRoom(&fromscaled, &toscaled, &dir, &point[i], roomnum, (struct HitThing *)&tmp)) 
        {
            continue;
        }

        dx = tmp.hitpos.x - fromscaled.x;
        dy = tmp.hitpos.y - fromscaled.y;
        dz = tmp.hitpos.z - fromscaled.z;
        dist = score = dx * dx + dy * dy + dz * dz;
        found = TRUE;

        if (check_if_imageID_is_light(tmp.texturenum)) 
        {
            score = dist - 4;
        }

        if (score < bestdist) 
        {
            bestdist = score;
            hit->hitpos.x = tmp.hitpos.x;
            hit->hitpos.y = tmp.hitpos.y;
            hit->hitpos.z = tmp.hitpos.z;
            hit->normal.x = tmp.normal.x;
            hit->normal.y = tmp.normal.y;
            hit->normal.z = tmp.normal.z;
            hit->vtx0 = tmp.vtx0;
            hit->vtx1 = tmp.vtx1;
            hit->vtx2 = tmp.vtx2;
            hit->texturenum = tmp.texturenum;
            hit->tricmd = tmp.tricmd;
            hit->unk28 = tmp.unk28;
        }
    }

    if (found) 
    {
        point = (RoomVtxBatchBounds *)hit->tricmd;

        if (GFX_BYTE((Gfx *) point, 0) != G_SETTILE) 
        {
            while ((Gfx *)g_BgRoomInfo[roomnum].ptr_expanded_mapping_info < ((Gfx*)point)) 
            {
                point = (RoomVtxBatchBounds *)((Gfx *)point - 1);
                if (GFX_BYTE((Gfx *) point, 0) == G_SETTILE) 
                {
                    break;
                }
            }
        }

        if (((Gfx*)point) == g_BgRoomInfo[roomnum].ptr_expanded_mapping_info) 
        {
            hit->tileformat = -1;
            hit->tilesize = -1;
        } 
        else 
        {
            hit->tileformat = ((u32)GFX_BYTE((Gfx *) point, 1)) >> 5;
            hit->tilesize = (((Gfx*)point)->words.w0 << 11) >> 30;
        }
    }

    return found;
}


/**
 * Address: 7F0B7D94
 */
void bgResetPortalQueue(void)
{
    g_BgPortalQueueWriteIndex = 0;
    g_BgPortalQueueReadIndex = 0;
}


/**
 * Address: 7F0B7DA8
 */
u8 bgIncrementRoomPortalVisitCount(s32 roomnum)
{
    s_room_info* room_info;
    u8 tmp;
    u8 count;
    u8 out;

    room_info = &g_BgRoomInfo[roomnum];
    count = room_info->portal_visit_count;
    out = count;

    if ((s32) count < 0xFF)
    {
        tmp = count + 1;
        room_info->portal_visit_count = tmp;
        out = tmp & 0xFF;
    }

    return out;
}


/**
 * Address: 7F0B7DE4
 */
#ifdef VERSION_EU
void bgQueuePortalTraversal(s32 arg0, s32 arg1, s32 portalnum, f32 *arg4)
{
    bg_queued_portal_entry *entry;
    entry = &g_BgPortalQueue[g_BgPortalQueueWriteIndex];
    if (portalnum >= 2)
    {
        if (bgIncrementRoomPortalVisitCount((g_BgPortals[arg1].connectedRoom2 ^ g_BgPortals[arg1].connectedRoom1) ^ arg0) >= 9)
        {
            return;
        }
    }
    entry->arg0 = arg0;
    entry->roomnum = arg1;
    entry->portalnum = portalnum;
    entry->sp4[0] = arg4[0];
    entry->sp4[1] = arg4[1];
    entry->sp4[2] = arg4[2];
    entry->sp4[3] = arg4[3];
    g_BgPortalQueueWriteIndex++;
    if (g_BgPortalQueueWriteIndex == BG_PORTAL_QUEUE_LEN)
    {
        g_BgPortalQueueWriteIndex = 0;
    }
    if (g_BgPortalQueueWriteIndex == g_BgPortalQueueReadIndex)
    {
        g_BgPortalQueueWriteIndex--;
    }
}
#else
void bgQueuePortalTraversal(s32 arg0, s32 arg1, s32 portalnum, s32 depth, f32 *arg4)
{
    bg_queued_portal_entry *entry;
    entry = &g_BgPortalQueue[g_BgPortalQueueWriteIndex];
    if (depth >= 2)
    {
        if (bgIncrementRoomPortalVisitCount((g_BgPortals[portalnum].connectedRoom2 ^ g_BgPortals[portalnum].connectedRoom1) ^ arg1) >= 9)
        {
            return;
        }
    }
    entry->arg0 = arg0;
    entry->roomnum = arg1;
    entry->portalnum = portalnum;
    entry->arg3 = depth;
    entry->sp10[0] = arg4[0];
    entry->sp10[1] = arg4[1];
    entry->sp10[2] = arg4[2];
    entry->sp10[3] = arg4[3];
    g_BgPortalQueueWriteIndex++;
    if (g_BgPortalQueueWriteIndex == BG_PORTAL_QUEUE_LEN)
    {
        g_BgPortalQueueWriteIndex = 0;
    }
    if (g_BgPortalQueueWriteIndex == g_BgPortalQueueReadIndex)
    {
            #ifdef DEBUG
            osSyncPrintf("bg: pstackat: Overflow ");
            #endif
        g_BgPortalQueueWriteIndex--;
    }
}
#endif


/**
 * Address: 7F0B7EE4
 */
#if defined(VERSION_EU)
bool bgProcessNextQueuedPortal(void)
{
    bg_queued_portal_entry *entry;

    if (g_BgPortalQueueReadIndex == g_BgPortalQueueWriteIndex) {
        return 0;
    }

    entry = &g_BgPortalQueue[g_BgPortalQueueReadIndex];

    sub_GAME_7F0B7F84(entry->arg0, entry->roomnum, entry->portalnum, entry->sp4);

    g_BgPortalQueueReadIndex++;

    if (g_BgPortalQueueReadIndex == BG_PORTAL_QUEUE_LEN) {
        g_BgPortalQueueReadIndex = 0;
    }

    return 1;
}
#else
bool bgProcessNextQueuedPortal(s32 *arg0)
{
    bg_queued_portal_entry *entry;
    s32 value;

    value = *arg0;

    if (g_BgPortalQueueReadIndex == g_BgPortalQueueWriteIndex) {
        return 0;
    }

    entry = &g_BgPortalQueue[g_BgPortalQueueReadIndex];

    value = sub_GAME_7F0B7F84(value, entry->roomnum, entry->portalnum, entry->arg3, entry->sp10);

    g_BgPortalQueueReadIndex++;

    if (g_BgPortalQueueReadIndex == BG_PORTAL_QUEUE_LEN) {
        g_BgPortalQueueReadIndex = 0;
    }

    *arg0 = value;

    return 1;
}
#endif

