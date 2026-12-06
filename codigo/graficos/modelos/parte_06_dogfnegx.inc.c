
// PD: modelRenderNodeChrGunfire
void dogfnegx(ModelRenderData *renderdata, Model *model, ModelNode *node)
{
    u32 unused[3];
    f32 negspc0;
    ModelRoData_GunfireRecord *rodata = &node->Data->Gunfire;
    union ModelRwData *rwdata = modelGetNodeRwData(model, node);
    sImageTableEntry *tconfig;
    f32 spf0;
    f32 spec;
    coord3d spe0;
    f32 spdc;
    f32 spd8;
    f32 spd4;
    f32 spd0;
    f32 spcc;
    f32 spc8;
    f32 spc4;
    f32 spc0;
    f32 spbc;
    f32 negspcc;
    f32 negspc8;
    f32 scale;
    Mtxf *mtx;
    f32 tmp;
    coord3d sp9c;
    coord3d sp90;
    Vertex vtxtemplate = D_800363E0;
    Vertex *vertices;
    f32 distance;

    if ((renderdata->flags & 2) && rwdata->Gunfire.visible)
    {
        s32 index = modelFindNodeMtxIndex(node, 0);
        mtx = &model->render_pos[index].pos;

        spe0.x = -(rodata->Offset.f[0] * mtx->m[0][0] + rodata->Offset.f[1] * mtx->m[1][0] + rodata->Offset.f[2] * mtx->m[2][0] + mtx->m[3][0]);
        spe0.y = -(rodata->Offset.f[0] * mtx->m[0][1] + rodata->Offset.f[1] * mtx->m[1][1] + rodata->Offset.f[2] * mtx->m[2][1] + mtx->m[3][1]);
        spe0.z = -(rodata->Offset.f[0] * mtx->m[0][2] + rodata->Offset.f[1] * mtx->m[1][2] + rodata->Offset.f[2] * mtx->m[2][2] + mtx->m[3][2]);

        distance = sqrtf(spe0.f[0] * spe0.f[0] + spe0.f[1] * spe0.f[1] + spe0.f[2] * spe0.f[2]);

        if (distance > 0)
        {
            f32 tmp = 1 / (model->scale * distance);
            spe0.f[0] *= tmp;
            spe0.f[1] *= tmp;
            spe0.f[2] *= tmp;
        }
        else
        {
            spe0.f[0] = 0;
            spe0.f[1] = 0;
            spe0.f[2] = 1 / model->scale;
        }

        spec = acosf(spe0.f[0] * mtx->m[1][0] + spe0.f[1] * mtx->m[1][1] + spe0.f[2] * mtx->m[1][2]);
        spf0 = acosf(-(spe0.f[0] * mtx->m[2][0] + spe0.f[1] * mtx->m[2][1] + spe0.f[2] * mtx->m[2][2]) / sinf(spec));

        tmp = -(spe0.f[0] * mtx->m[0][0] + spe0.f[1] * mtx->m[0][1] + spe0.f[2] * mtx->m[0][2]);

        if (tmp < 0)
        {
            spf0 = M_TAU_F - spf0;
        }

        spdc = cosf(spf0);
        spd8 = sinf(spf0);
        spd4 = cosf(spec);
        spd0 = sinf(spec);

        scale = 0.75f + (randomGetNext() % 128) * (1.0f / 256.0f); // 0.75 to 1.25

        sp9c.f[0] = rodata->Size.f[0] * scale;
        sp9c.f[1] = rodata->Size.f[1] * scale;
        sp9c.f[2] = rodata->Size.f[2] * scale;

        spcc = sp9c.f[0] * spdc * 0.5f;
        spc8 = sp9c.f[2] * spd8 * 0.5f;
        spc4 = sp9c.f[1] * spd0 * 0.5f;

        spc0 = sp9c.f[0] * spd4 * spd8 * 0.5f;
        spbc = sp9c.f[2] * spd4 * spdc * 0.5f;

        negspcc = -spcc;
        negspc8 = -spc8;
        negspc0 = -spc0;

        sp90.f[0] = rodata->Offset.f[0] - sp9c.f[0] * 0.5f;
        sp90.f[1] = rodata->Offset.f[1];
        sp90.f[2] = rodata->Offset.f[2];

#if defined (LEFTOVERDEBUG)
        if (vtxallocator == NULL) {
            osSyncPrintf("dogfnegx: no vtx allocator!\n");
            return_null();
        }
#endif

        vertices = vtxallocator(4);

        vertices[0] = vtxtemplate;
        vertices[1] = vtxtemplate;
        vertices[2] = vtxtemplate;
        vertices[3] = vtxtemplate;

        vertices[0].coord.x = sp90.f[0] + negspcc + negspc0;
        vertices[0].coord.y = sp90.f[1] - spc4;
        vertices[0].coord.z = sp90.f[2] - negspc8 + -spbc;
        vertices[1].coord.x = sp90.f[0] + negspcc - negspc0;
        vertices[1].coord.y = sp90.f[1] + spc4;
        vertices[1].coord.z = sp90.f[2] - negspc8 - -spbc;
        vertices[2].coord.x = sp90.f[0] - negspcc - negspc0;
        vertices[2].coord.y = sp90.f[1] + spc4;
        vertices[2].coord.z = sp90.f[2] + negspc8 - -spbc;
        vertices[3].coord.x = sp90.f[0] - negspcc + negspc0;
        vertices[3].coord.y = sp90.f[1] - spc4;
        vertices[3].coord.z = sp90.f[2] + negspc8 + -spbc;

        gSPSegment(renderdata->gdl++, SPSEGMENT_MODEL_COL1, osVirtualToPhysical(rodata->BaseAddr));

        if (rodata->Image)
        {
            s32 centre;
            u16 sp62;
            s32 sp5c;
            s32 sp58;

            tconfig = rodata->Image;

            sp62 = (randomGetNext() * 1024) & 0xffff;
            sp5c = (coss(sp62) * tconfig->width * 0xb5) >> 18;
            sp58 = (sins(sp62) * tconfig->width * 0xb5) >> 18;

            centre = tconfig->width << 4;

            vertices[0].s = centre - sp5c;
            vertices[0].t = centre - sp58;
            vertices[1].s = centre + sp58;
            vertices[1].t = centre - sp5c;
            vertices[2].s = centre + sp5c;
            vertices[2].t = centre + sp58;
            vertices[3].s = centre - sp58;
            vertices[3].t = centre + sp5c;

            sub_GAME_7F073038(renderdata, tconfig, 4);
        }
        else
        {
            sub_GAME_7F073038(renderdata, NULL, 1);
        }

        gSPSetGeometryMode(renderdata->gdl++, G_CULL_BACK);
        gSPMatrix(renderdata->gdl++, osVirtualToPhysical(mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPVertex(renderdata->gdl++, osVirtualToPhysical(vertices), 4, 0);
        if (1);
        gSP2Triangles(renderdata->gdl++, 0, 1, 2, 0, 2, 3, 0, 0);
    }
}


void sub_GAME_7F073FC8(s32 arg0)
{
    D_800363F0 = arg0;
}


#ifdef LEFTOVERDEBUG
//D:80054A94
const char aDoshadowNoVtxAllocator[] = "doshadow: no vtx allocator!\n";
#endif

void doshadow(ModelRenderData *renderdata, Model *model, ModelNode *node)
{
    sImageTableEntry *image;
    RenderPosView *mtx;
    ModelRoData_ShadowRecord *shadow;
    Vtx vtxtemplate;
    Vtx *vtx;
    s16 y;
    s32 temp;
    f32 sizex;
    f32 sizey;
    f32 height;
    ModelRwData_HeaderRecord *rwdata;

    if ((s32) D_800363F0 <= 0)
    {
        return;
    }

    shadow = &node->Data->Shadow;
    vtxtemplate = D_800363F8;
    rwdata = (ModelRwData_HeaderRecord *) modelGetNodeRwData(model, shadow->HeaderNode);
    height = rwdata->pos.y - rwdata->ground;
    sizex = shadow->size.x;
    sizey = shadow->size.y;

    if (!(renderdata->flags & 2))
    {
        return;
    }

    if ((renderdata->PropType == PROP_TYPE_CHR) || (renderdata->PropType == PROP_TYPE_SMOKE))
    {
        temp = (vtxtemplate.v.cn[3] = ((renderdata->envcolour.word & 0xff) * D_800363F0) / 255);
    }
    else
    {
        vtxtemplate.v.cn[3] = D_800363F0;
    }

    temp = modelFindNodeMtxIndex(node, 0);
    mtx = &model->render_pos[temp];

    if (renderdata->zbufferenabled)
    {
        y = (2.0f - height) / model->scale;
    }
    else
    {
        y = (-height) / model->scale;
    }

    if (height < 50.0f)
    {
        sizex *= 1.25f;
        sizey *= 1.25f;
    }
    else if (300.0f < height)
    {
        sizex = 0.0f;
        sizey = sizex;
    }
    else
    {
        sizex *= (300.0f - height) / 200.0f;
        sizey *= (300.0f - height) / 200.0f;
    }

#ifdef LEFTOVERDEBUG
    if (vtxallocator == NULL)
    {
        if (1);
        osSyncPrintf(aDoshadowNoVtxAllocator);
        return_null();
    }
#endif

    vtx = (Vtx *) vtxallocator(4);

    vtx[0] = vtxtemplate;
    vtx[1] = vtxtemplate;
    vtx[2] = vtxtemplate;
    vtx[3] = vtxtemplate;

    vtx[0].v.ob[0] = shadow->pos.x - sizex;
    vtx[0].v.ob[1] = y;
    vtx[0].v.ob[2] = shadow->pos.y - sizey;
    vtx[1].v.ob[0] = shadow->pos.x - sizex;
    vtx[1].v.ob[1] = y;
    vtx[1].v.ob[2] = shadow->pos.y + sizey;
    vtx[2].v.ob[0] = shadow->pos.x + sizex;
    vtx[2].v.ob[1] = y;
    vtx[2].v.ob[2] = shadow->pos.y + sizey;
    vtx[3].v.ob[0] = shadow->pos.x + sizex;
    vtx[3].v.ob[1] = y;
    vtx[3].v.ob[2] = shadow->pos.y - sizey;

    gSPSegment(renderdata->gdl++, SPSEGMENT_MODEL_COL1, osVirtualToPhysical(shadow->BaseAddr));

    if (shadow->image != NULL)
    {
        image = shadow->image;

        vtx[0].v.tc[0] = 0;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.tc[0] = (image->width << 5) - 1;
        vtx[1].v.tc[1] = 0;
        vtx[2].v.tc[0] = (image->width << 5) - 1;
        vtx[2].v.tc[1] = (image->height << 5) - 1;
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (image->height << 5) - 1;

        sub_GAME_7F073038(renderdata, image, 4);
    }
    else
    {
        sub_GAME_7F073038(renderdata, NULL, 1);
    }

    gSPSetGeometryMode(renderdata->gdl++, G_CULL_BACK);

    {
        Gfx *gdl;
        gSPMatrix(renderdata->gdl++, osVirtualToPhysical(mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPVertex(renderdata->gdl++, osVirtualToPhysical(vtx), 4, 0);
        // gSP2Triangles(gdl, 0, 1, 2, 0, 2, 3, 0, 0) via GE's G_TRI4. The macro
        // itself can't be used here: its inner Gfx temp would be the block's gfx
        // pointer local and shift the spill homes off the original layout.
        gdl = renderdata->gdl++;
        gdl->words.w0 = _SHIFTL(G_TRI4, 24, 8) | _SHIFTL(2, 0, 4); gdl->words.w1 = _SHIFTL(3, 12, 4) | _SHIFTL(2, 8, 4) | _SHIFTL(1, 4, 4);
    }
}


void sub_GAME_7F074514(s32 param_1,struct Model *param_2,struct ModelNode *param_3)
{
    return;
}


void sub_GAME_7F074524(Gfx *param_1,struct Model *param_2, struct ModelNode *param_3)
{
    return;
}


void sub_GAME_7F074534(ModelRenderData* data, Model* model, ModelNode* node) {
    u32 id = node->Opcode & 0xFF;
    switch (id) {
    case MODELNODE_OPCODE_LOD:
        modelApplyDistanceRelations(model, node);
        return;
    case MODELNODE_OPCODE_SWITCH:
        modelApplyToggleRelations(model, node);
        return;
    case MODELNODE_OPCODE_HEAD:
        modelApplyHeadRelations(model, node);
        return;
    case MODELNODE_OPCODE_BSP:
        modelApplyReorderRelations(model, node);
        return;
    case MODELNODE_OPCODE_OP11:
        sub_GAME_7F0737FC(data, model, node);
        return;
    case MODELNODE_OPCODE_GUNFIRE:
        dogfnegx(data, model, node);
        return;
    case MODELNODE_OPCODE_SHADOW:
        doshadow(data, model, node);
        return;
    case MODELNODE_OPCODE_BBOX:
        sub_GAME_7F074514(data, model, node);
        return;
    case MODELNODE_OPCODE_OP17:
        sub_GAME_7F074524(data, model, node);
        return;
    case MODELNODE_OPCODE_DL:
        modelRenderNodeGundl(data, node);
        return;
    case MODELNODE_OPCODE_DLCOLLISION:
        modelRenderNodeDl(data, model, node);
        return;
    case MODELNODE_OPCODE_OP20:
        sub_GAME_7F072C10(data, model, node);
        return;
    case MODELNODE_OPCODE_DLPRIMARY:
        dorottex(data, node);
        return;
    case MODELNODE_OPCODE_OP05:
        sub_GAME_7F07306C(data, model, node);
        return;
    case MODELNODE_OPCODE_OP07:
        dotube(data, model, node);
        return;
    case MODELNODE_OPCODE_OP06:
        sub_GAME_7F0737EC(data,model,node);
        return;
    case MODELNODE_OPCODE_HEADER:
    case MODELNODE_OPCODE_GROUP:
    case MODELNODE_OPCODE_OP03:
    case MODELNODE_OPCODE_OP14:
    case MODELNODE_OPCODE_INTERLINK:
    case MODELNODE_OPCODE_OP16:
    default:
        return;
    }
}


void subdraw(ModelRenderData *mrData, Model *mdl)
{
    ModelNode *root = mdl->obj->RootNode;
    #if defined(LEFTOVERDEBUG)

    if (mrData->gdl == NULL)
    {
        osSyncPrintf("subdraw: no gfxlist!\n");
        return_null();
    }

    if (mdl->obj->isLoaded)
    {
    }
    else
    {
        osSyncPrintf("subdraw: object not initialised! (0x%X)\n", (u32)mdl->obj);
        return_null();
    }
    #endif
    gSPSegment(mrData->gdl++, 3, osVirtualToPhysical(mdl->render_pos));

    while (root != NULL)
    {
        sub_GAME_7F074534(mrData, mdl, root);

        if (root->Child)
        {
            root = root->Child;
        }
        else
        {
            while (root)
            {
                if (root->Next)
                {
                    root = root->Next;
                    break;
                }
                root = root->Parent;
            }
        }
    }
}


// unreferenced
void sub_GAME_7F074790(ModelRenderData* arg0, Model* arg1)
{
    subcalcpos(arg1);
    subcalcmatrices(arg0, arg1);
    subdraw((s32) arg0, arg1);
}


/**
 * Address: 7F0747D0
 * 
 * Ray vs transformed bounding box test. The bbox is transformed by mtx while the ray
 * is defined by pos and dir.
 * 
 * @returns TRUE if the ray intersects the bbox, otherwise FALSE.
 */
bool modelTestRayIntersectsTransformedBBox(ModelRoData_BoundingBoxRecord *bbox, Mtxf *mtx, coord3d *pos, coord3d *dir)
{
    f32 xthingx;
    f32 xthingy;
    f32 xthingz;
    u32 stack1[1];
    f32 xpmin;
    f32 xpmax;
    f32 xsum1;
    f32 xsum2;
    f32 xsum3;
    f32 negL2;
    f32 pmin;
    f32 ythingx;
    f32 ythingy;
    f32 ythingz;
    f32 pmax;
    f32 ypmin;
    f32 ypmax;
    f32 ysum1;
    f32 ysum2;
    f32 ysum3;
    f32 mult1;
    f32 mult2;
    f32 bestsum2;
    f32 bestsum1;
    f32 anotherbestsum3;
    f32 anotherbestsum1;
    f32 mult3;
    f32 mult4;
    f32 zthingx;
    f32 zthingy;
    f32 zthingz;
    u32 stack3[1];
    f32 zpmin;
    f32 zpmax;
    f32 zsum1;
    f32 zsum2;
    f32 zsum3;

    xthingx = mtx->m[0][0] * mtx->m[0][0];
    xthingy = mtx->m[0][1] * mtx->m[0][1];
    xthingz = mtx->m[0][2] * mtx->m[0][2];

    negL2 = -((xthingx + xthingy) + xthingz);

    xpmin = negL2;
    xpmin *= bbox->Bounds.xmin;

    xpmax = negL2;
    xpmax *= bbox->Bounds.xmax;

    xsum1 = ((mtx->m[0][0] * dir->f[0]) + (mtx->m[0][1] * dir->f[1])) + (mtx->m[0][2] * dir->f[2]);
    xsum2 = ((mtx->m[0][0] * (pos->f[0] - mtx->m[3][0])) + (mtx->m[0][1] * (pos->f[1] - mtx->m[3][1]))) + (mtx->m[0][2] * (pos->f[2] - mtx->m[3][2]));

    xsum3 = -(xsum2 + xpmax);
    xsum2 = -(xsum2 + xpmin);

    if (xsum1 < 0.0f)
    {
        xsum1 = -xsum1;
        xsum2 = -xsum2;
        xsum3 = -xsum3;
    }

    if ((xsum2 < 0.0f) && (xsum3 < 0.0f))
    {
        return FALSE;
    }

    if (xsum3 < xsum2)
    {
        f32 tmp = xsum2;

        xsum2 = xsum3;
        xsum3 = tmp;
    }

    ythingx = mtx->m[1][0] * mtx->m[1][0];
    ythingy = mtx->m[1][1] * mtx->m[1][1];
    ythingz = mtx->m[1][2] * mtx->m[1][2];

    negL2 = -((ythingx + ythingy) + ythingz);

    ypmin = negL2;
    ypmin *= bbox->Bounds.ymin;

    ypmax = negL2;
    ypmax *= bbox->Bounds.ymax;

    ysum1 = ((mtx->m[1][0] * dir->f[0]) + (mtx->m[1][1] * dir->f[1])) + (mtx->m[1][2] * dir->f[2]);
    ysum2 = ((mtx->m[1][0] * (pos->f[0] - mtx->m[3][0])) + (mtx->m[1][1] * (pos->f[1] - mtx->m[3][1]))) + (mtx->m[1][2] * (pos->f[2] - mtx->m[3][2]));

    ysum3 = -(ysum2 + ypmax);
    ysum2 = -(ysum2 + ypmin);

    if (ysum1 < 0.0f)
    {
        ysum1 = -ysum1;
        ysum2 = -ysum2;
        ysum3 = -ysum3;
    }

    if ((ysum2 < 0.0f) && (ysum3 < 0.0f))
    {
        return FALSE;
    }

    if (ysum3 < ysum2)
    {
        f32 tmp = ysum2;

        ysum2 = ysum3;
        ysum3 = tmp;
    }

    mult1 = ysum2 * xsum1;
    mult2 = xsum2 * ysum1;
    mult3 = xsum3 * ysum1;
    mult4 = ysum3 * xsum1;

    if (mult1 < mult2)
    {
        if (mult4 < mult2)
        {
            return FALSE;
        }

        bestsum2 = xsum2;
        bestsum1 = xsum1;
    }
    else
    {
        if (mult3 < mult1)
        {
            return FALSE;
        }

        bestsum2 = ysum2;
        bestsum1 = ysum1;
    }

    if (mult3 < mult4)
    {
        anotherbestsum3 = xsum3;
        anotherbestsum1 = xsum1;
    }
    else
    {
        anotherbestsum3 = ysum3;
        anotherbestsum1 = ysum1;
    }

    zthingx = mtx->m[2][0] * mtx->m[2][0];
    zthingy = mtx->m[2][1] * mtx->m[2][1];
    zthingz = mtx->m[2][2] * mtx->m[2][2];

    negL2 = -((zthingx + zthingy) + zthingz);

    zpmin = negL2;
    zpmin *= bbox->Bounds.zmin;

    zpmax = negL2;
    zpmax *= bbox->Bounds.zmax;

    zsum1 = ((mtx->m[2][0] * dir->f[0]) + (mtx->m[2][1] * dir->f[1])) + (mtx->m[2][2] * dir->f[2]);
    zsum2 = ((mtx->m[2][0] * (pos->f[0] - mtx->m[3][0])) + (mtx->m[2][1] * (pos->f[1] - mtx->m[3][1]))) + (mtx->m[2][2] * (pos->f[2] - mtx->m[3][2]));

    zsum3 = -(zsum2 + zpmax);
    zsum2 = -(zsum2 + zpmin);

    if (zsum1 < 0.0f)
    {
        zsum1 = -zsum1;
        zsum2 = -zsum2;
        zsum3 = -zsum3;
    }

    if ((zsum2 < 0.0f) && (zsum3 < 0.0f))
    {
        return FALSE;
    }

    if (zsum3 < zsum2)
    {
        f32 tmp = zsum2;

        zsum2 = zsum3;
        zsum3 = tmp;
    }

    if ((bestsum2 * zsum1) < (zsum2 * bestsum1))
    {
        if ((anotherbestsum3 * zsum1) < (zsum2 * anotherbestsum1))
        {
            return FALSE;
        }
    }
    else if ((zsum3 * bestsum1) < (bestsum2 * zsum1))
    {
        return FALSE;
    }

    return TRUE;
}


/**
 * Address: 7F074C68
 */
bool modelTestRayIntersectsNodeBBox(Model *model, ModelNode *node, coord3d *pos, coord3d *dir)
{
    ModelRoData_BoundingBoxRecord *bbox = &node->Data->BoundingBox;

    return modelTestRayIntersectsTransformedBBox(bbox, modelFindNodeMtx(model, node, 0), pos, dir);
}


/**
 * Address: 7F074CAC
 */
s32 sub_GAME_7F074CAC(Model *model, ModelNode *node, coord3d *raypos, coord3d *raydir)
{
    ModelRoData_Op17Record *hitData;
    Mtxf *nodeMtx;
    ModelOp17MainStack rayData[1];
    f32 centerProjection;
    Mtxf *otherNodeMtx;
    ModelOp17AxisStack axisData[1];
    f32 scaledProjection;
    f32 projectionScalar;
    f32 secondAxisScale;
    f32 centerDistanceSq;
    u32 nodeFlags;
    f32 directionDotProduct;
    
    hitData = (ModelRoData_Op17Record *) node->Data;
    nodeMtx = modelFindNodeMtx(model, node, 0);
    rayData->data.rel = D_80036408;
    rayData->data.radiusSq = hitData->radiusSq;
    rayData->data.dir.f[0] = raydir->x;
    rayData->data.dir.f[1] = raydir->y;
    rayData->data.dir.f[2] = raydir->z;
    nodeFlags = node->Opcode;
    
    if (nodeFlags & 0x100)
    {
        rayData->data.pos.f[0] = hitData->pos.f[0];
        rayData->data.pos.f[1] = hitData->pos.f[1];
        rayData->data.pos.f[2] = hitData->pos.f[2];
        rayData->data.rel.f[0] = (((rayData->data.pos.f[0] * nodeMtx->m[0][0]) + (rayData->data.pos.f[1] * nodeMtx->m[1][0])) + (rayData->data.pos.f[2] * nodeMtx->m[2][0])) + (nodeMtx->m[3][0] - raypos->x);
        rayData->data.rel.f[1] = (((rayData->data.pos.f[0] * nodeMtx->m[0][1]) + (rayData->data.pos.f[1] * nodeMtx->m[1][1])) + (rayData->data.pos.f[2] * nodeMtx->m[2][1])) + (nodeMtx->m[3][1] - raypos->y);
        rayData->data.rel.f[2] = (((rayData->data.pos.f[0] * nodeMtx->m[0][2]) + (rayData->data.pos.f[1] * nodeMtx->m[1][2])) + (rayData->data.pos.f[2] * nodeMtx->m[2][2])) + (nodeMtx->m[3][2] - raypos->z);
    }
    else if (nodeFlags & 0x200)
    {
        if (hitData->othernode != NULL)
        {
            otherNodeMtx = modelFindNodeMtx(model, hitData->othernode, 0);
            rayData->data.rel.f[0] = ((nodeMtx->m[3][0] + otherNodeMtx->m[3][0]) * 0.5f) - (*raypos).f[0];
            rayData->data.rel.f[1] = ((nodeMtx->m[3][1] + otherNodeMtx->m[3][1]) * 0.5f) - (*raypos).f[1];
            rayData->data.rel.f[2] = ((nodeMtx->m[3][2] + otherNodeMtx->m[3][2]) * 0.5f) - (*raypos).f[2];
        }
        else
        {
            rayData->data.rel.f[0] = nodeMtx->m[3][0] - raypos->x;
            rayData->data.rel.f[1] = nodeMtx->m[3][1] - raypos->y;
            rayData->data.rel.f[2] = nodeMtx->m[3][2] - raypos->z;
        }
    }
    else
    {
        rayData->data.rel.f[0] = nodeMtx->m[3][0] - raypos->x;
        rayData->data.rel.f[1] = nodeMtx->m[3][1] - raypos->y;
        rayData->data.rel.f[2] = nodeMtx->m[3][2] - raypos->z;
    }

    nodeFlags = node->Opcode;

    if (nodeFlags & 0x400)
    {
        projectionScalar = hitData->scale1;
        secondAxisScale = hitData->scale2;
        scaledProjection = (((rayData->data.dir.f[0] * nodeMtx->m[0][0]) + (rayData->data.dir.f[1] * nodeMtx->m[0][1])) + (rayData->data.dir.f[2] * nodeMtx->m[0][2])) * projectionScalar;
        directionDotProduct = scaledProjection;
        rayData->data.dir.f[0] = rayData->data.dir.f[0] + (nodeMtx->m[0][0] * directionDotProduct);
        rayData->data.dir.f[1] = rayData->data.dir.f[1] + (nodeMtx->m[0][1] * directionDotProduct);
        rayData->data.dir.f[2] = rayData->data.dir.f[2] + (nodeMtx->m[0][2] * directionDotProduct);
        centerProjection = (((rayData->data.rel.f[0] * nodeMtx->m[0][0]) + (rayData->data.rel.f[1] * nodeMtx->m[0][1])) + (rayData->data.rel.f[2] * nodeMtx->m[0][2])) * projectionScalar;
        rayData->data.rel.f[0] = rayData->data.rel.f[0] + (nodeMtx->m[0][0] * centerProjection);
        rayData->data.rel.f[1] = rayData->data.rel.f[1] + (nodeMtx->m[0][1] * centerProjection);
        rayData->data.rel.f[2] = rayData->data.rel.f[2] + (nodeMtx->m[0][2] * centerProjection);
        scaledProjection = (((rayData->data.dir.f[0] * nodeMtx->m[1][0]) + (rayData->data.dir.f[1] * nodeMtx->m[1][1])) + (rayData->data.dir.f[2] * nodeMtx->m[1][2])) * secondAxisScale;
        directionDotProduct = scaledProjection;
        rayData->data.dir.f[0] = rayData->data.dir.f[0] + (nodeMtx->m[1][0] * directionDotProduct);
        rayData->data.dir.f[1] = rayData->data.dir.f[1] + (nodeMtx->m[1][1] * directionDotProduct);
        rayData->data.dir.f[2] = rayData->data.dir.f[2] + (nodeMtx->m[1][2] * directionDotProduct);
        projectionScalar = (((rayData->data.rel.f[0] * nodeMtx->m[1][0]) + (rayData->data.rel.f[1] * nodeMtx->m[1][1])) + (rayData->data.rel.f[2] * nodeMtx->m[1][2])) * secondAxisScale;
        rayData->data.rel.f[0] = rayData->data.rel.f[0] + (nodeMtx->m[1][0] * projectionScalar);
        rayData->data.rel.f[1] = rayData->data.rel.f[1] + (nodeMtx->m[1][1] * projectionScalar);
        rayData->data.rel.f[2] = rayData->data.rel.f[2] + (nodeMtx->m[1][2] * projectionScalar);
    }
    else if (((nodeFlags & 0x800) || (nodeFlags & 0x1000)) || (nodeFlags & 0x2000))
    {
        axisData->axisAdjustment.scale = hitData->scale1;
        if ((nodeFlags & 0x800))
        {
            axisData->axisAdjustment.axis.f[0] = nodeMtx->m[0][0];
            axisData->axisAdjustment.axis.f[1] = nodeMtx->m[0][1];
            axisData->axisAdjustment.axis.f[2] = nodeMtx->m[0][2];
        }
        else if (nodeFlags & 0x1000)
        {
            axisData->axisAdjustment.axis.f[0] = nodeMtx->m[1][0];
            axisData->axisAdjustment.axis.f[1] = nodeMtx->m[1][1];
            axisData->axisAdjustment.axis.f[2] = nodeMtx->m[1][2];
        }
        else if (nodeFlags & 0x2000)
        {
            axisData->axisAdjustment.axis.f[0] = nodeMtx->m[2][0];
            axisData->axisAdjustment.axis.f[1] = nodeMtx->m[2][1];
            axisData->axisAdjustment.axis.f[2] = nodeMtx->m[2][2];
        }
        
        directionDotProduct = axisData->axisAdjustment.scale * (
        (rayData->data.dir.f[0] * axisData->axisAdjustment.axis.f[0]) +
        (rayData->data.dir.f[1] * axisData->axisAdjustment.axis.f[1]) +
        (rayData->data.dir.f[2] * axisData->axisAdjustment.axis.f[2])
        );
        
        rayData->data.dir.f[0] = rayData->data.dir.f[0] + (axisData->axisAdjustment.axis.f[0] * directionDotProduct);
        rayData->data.dir.f[1] = rayData->data.dir.f[1] + (axisData->axisAdjustment.axis.f[1] * directionDotProduct);
        rayData->data.dir.f[2] = rayData->data.dir.f[2] + (axisData->axisAdjustment.axis.f[2] * directionDotProduct);
        
        scaledProjection = axisData->axisAdjustment.scale * (
        (rayData->data.rel.f[0] * axisData->axisAdjustment.axis.f[0]) +
        (rayData->data.rel.f[1] * axisData->axisAdjustment.axis.f[1]) +
        (rayData->data.rel.f[2] * axisData->axisAdjustment.axis.f[2])
        );
        
        rayData->data.rel.f[0] = rayData->data.rel.f[0] + (axisData->axisAdjustment.axis.f[0] * scaledProjection);
        rayData->data.rel.f[1] = rayData->data.rel.f[1] + (axisData->axisAdjustment.axis.f[1] * scaledProjection);
        rayData->data.rel.f[2] = rayData->data.rel.f[2] + (axisData->axisAdjustment.axis.f[2] * scaledProjection);
    }
    
    projectionScalar = 
    (rayData->data.dir.f[0] * rayData->data.rel.f[0]) +
    (rayData->data.dir.f[1] * rayData->data.rel.f[1]) +
    (rayData->data.dir.f[2] * rayData->data.rel.f[2]);
    
    if (0.0f < projectionScalar)
    {
        directionDotProduct = (rayData->data.dir.f[0] * rayData->data.dir.f[0]) + (rayData->data.dir.f[1] * rayData->data.dir.f[1]) + (rayData->data.dir.f[2] * rayData->data.dir.f[2]);
        centerDistanceSq = (rayData->data.rel.f[0] * rayData->data.rel.f[0]) + (rayData->data.rel.f[1] * rayData->data.rel.f[1]) + (0, rayData->data.rel.f[2] * rayData->data.rel.f[2]);

        if (((centerDistanceSq - rayData->data.radiusSq) * directionDotProduct) <= (projectionScalar * projectionScalar))
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    return 0;
}


/**
 * Address: 7F0752FC
 */
u32 modelFindNextProjectileHitCandidate(Model *model, coord3d *arg1, coord3d *arg2, ModelNode **nodeptr)
{
    ModelNode *node;
    s32 descend;
    u32 opcode;

    descend = TRUE;

    if (*nodeptr != NULL) {
        node = *nodeptr;
        *nodeptr = NULL;
    } else {
        node = model->obj->RootNode;
    }

    if (node != NULL) {
        do {
            if (descend != 0 && node->Child != NULL) {
                node = node->Child;
            } else {
                if (node != NULL) {
                    do {
                        if (node->Next != NULL) {
                            node = node->Next;
                            break;
                        }

                        node = node->Parent;
                    } while (node != NULL);
                }

                if (node == NULL) {
                    break;
                }
            }

            descend = TRUE;
            opcode = node->Opcode & 0xff;

            /*
            * This switch is written as opcode - 1 to match the compiler's jump-table generation.
            * The real opcodes run from HEADER=1 through DLCOLLISION=24, so the compiler
            * normalizes them to a zero-based table index by subtracting 1.
            */
            switch (opcode - 1) {
            case MODELNODE_OPCODE_BBOX - 1:
                if (modelTestRayIntersectsNodeBBox(model, node, arg1, arg2) != 0) {
                    *nodeptr = node;
                    return *(u32 *)node->Data;
                }
                descend = FALSE;
                break;

            case MODELNODE_OPCODE_OP17 - 1:
                if (sub_GAME_7F074CAC(model, node, arg1, arg2) != 0) {
                    *nodeptr = node;
                    return *(u32 *)node->Data;
                }
                descend = FALSE;
                break;

            case MODELNODE_OPCODE_LOD - 1:
                modelApplyDistanceRelations(model, node);
                break;

            case MODELNODE_OPCODE_SWITCH - 1:
                modelApplyToggleRelations(model, node);
                break;

            case MODELNODE_OPCODE_HEAD - 1:
                modelApplyHeadRelations(model, node);
                break;
            case MODELNODE_OPCODE_HEADER - 1:
            case MODELNODE_OPCODE_DLCOLLISION - 1:
            default:
                break;
            }
        } while (node != NULL);
    }

    return 0;
}


/**
 * Unreferenced
 */
u32 *sub_GAME_7F07549C(void *arg0, f32 *arg1, f32 *arg2, ModelNode **nodeptr)
{
    *nodeptr = NULL;
    return modelFindNextProjectileHitCandidate(arg0, arg1, arg2, nodeptr);
}


/**
 * Address 7F0754BC.
 * Copy animation from ROM to RAM
*/
s32 loadAnimationFrame(ModelAnimation* anim, s32 frame, ModelSkeleton* unused)
{
    s32 ret;
    s32 source;
    s32 frameSize;
    u32 dest;
    u32 size;

    ret = 0;
    frameSize = anim->unk0E >> 3; // divide by 8

    if (anim->address & 0x80000000) // If animation's address is in RAM
    {
        // Load that frame from RAM
        ret = anim->address + (frame * frameSize);
    }
    else if (D_80036414 != NULL) // should never be NULL after initAnimationsBuffer is called
    {
        // Get dest from this D_80036414 which points to an array. Align to 16 bytes.
        dest = ((u32) (D_80036414->animBufferPtr2 + 15) >> 4) * 16;
        ret = dest;

        // Get source of this animation in ROM with the offset of the frame we'll load
        source = anim->address + (frame * frameSize);
        if (source & 1)
        {
            source--;
            frameSize++;
            ret++;
        }

        // Size of frame but 16-bytes aligned. Observed to be 80 bytes. Might differ for non-guards.
        size = ((u32) (frameSize + 15) >> 4) * 16;

        // This copies one animation frame from ROM to the destination in RAM
        romCopy((void* ) dest, (void* ) source, size);

        // Increment this which serves nothing
        D_80036414->uselessPointer += 1;

        // Set this to point to the end of the copied frame
        // This allows to copy another frame after this one
        D_80036414->animBufferPtr2 = dest + size;
    }
    return ret;
}


/**
 * Address 7F0755B0.
*/
void modelResetAnimationsScratchBuffer(void)
{
    if (D_80036414 != NULL) // should never be NULL after initAnimationsBuffer is called
    {
        // Reset the pointer to point to the start of the array
        D_80036414->animBufferPtr2 = D_80036414->animBufferPtr1;
        D_80036414->uselessPointer = NULL;
    }
}


#define PROMOTE(var) \
    if (var) \
        var = (void *)((u32)var + diff)
