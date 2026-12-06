
Gfx *sub_GAME_7F061E18(Gfx *gdl, BeamRecord *flash, s32 arg2)
{
    f32 posz;
    Mtx *mtx;
    Mtxf mtxf;
    Vtx templatevtx;
    coord3d pos;
    coord3d *playerpos;
    f32 radius;
    f32 pad_after_radius[2];
    f32 startoffset;
    coord3d up;
    coord3d right;
    coord3d flareoffset;
    coord3d extraorigin;
    f32 extra_scale;
    struct sImageTableEntry *image;
    f32 d;
    Mtxf *worldtoscreen;
    coord3d tmp;
    coord3d divout;
    f32 divin[2];
    f32 f14;
    f32 f16;
    f32 f18;
    f32 dist_to_start;
    Vtx *vtx;
    f32 dist;
    Gfx *cmd;

    if (flash->unk00 >= 0)
    {
        templatevtx = D_80035C98;
        playerpos = bondviewGetCurrentPlayersPosition();
        startoffset = flash->unk28;
        dist = flash->unk24;
        flareoffset = D_80035CA8;
        extraorigin = D_80035CB4;
        extra_scale = 1.4142f; // ~√2
        image = flareimage3;
        worldtoscreen = camGetWorldToScreenMtxf();

        if (flash->item_id == ITEM_LASER)
        {
            radius = 50.0f;
            image = flareimage4;
        }
        else if (flash->item_id == ITEM_WATCHLASER)
        {
            radius = 10.0f;
            image = flareimage4;
            templatevtx.v.cn[3] = (randomGetNext() % 50) + 150;

            if ((randomGetNext() % 5) == 0)
            {
                templatevtx.v.cn[0] = (templatevtx.v.cn[1] = 255 - (randomGetNext() % 100));
            }
        }
        else
        {
            radius = 30.0f;
        }

        pos.f[0] = flash->pos.f[0];
        pos.f[1] = flash->pos.f[1];
        pos.f[2] = flash->pos.f[2];

        if (startoffset > 0.0f)
        {
            pos.f[0] += startoffset * flash->delta.f[0];
            pos.f[1] += startoffset * flash->delta.f[1];
            pos.f[2] += startoffset * flash->delta.f[2];
        }
        else
        {
            dist += startoffset;
            startoffset = 0.0f;
        }

        if (flash->unk1c < (startoffset + dist))
        {
            dist = flash->unk1c - startoffset;
        }

        right.f[0] = (flash->delta.f[1] * (playerpos->f[2] - (pos.f[2] + (dist * flash->delta.f[2])))) - (flash->delta.f[2] * (playerpos->f[1] - (pos.f[1] + (dist * flash->delta.f[1]))));
        right.f[1] = (flash->delta.f[2] * (playerpos->f[0] - (pos.f[0] + (dist * flash->delta.f[0])))) - (flash->delta.f[0] * (playerpos->f[2] - (pos.f[2] + (dist * flash->delta.f[2]))));
        right.f[2] = (flash->delta.f[0] * (playerpos->f[1] - (pos.f[1] + (dist * flash->delta.f[1])))) - (flash->delta.f[1] * (playerpos->f[0] - (pos.f[0] + (dist * flash->delta.f[0]))));

        if (((right.f[0] != 0.0f) || (right.f[1] != 0.0f)) || (right.f[2] != 0.0f))
        {
            guNormalize(&right.f[0], &right.f[1], &right.f[2]);
            right.f[0] *= radius;
            right.f[1] *= radius;
            right.f[2] *= radius;
        }
        else
        {
            right.f[0] = 0.0f;
            right.f[1] = radius;
            right.f[2] = 0.0f;
        }

        up.f[0] = (flash->delta.f[1] * right.f[2]) - (flash->delta.f[2] * right.f[1]);
        up.f[1] = (flash->delta.f[2] * right.f[0]) - (flash->delta.f[0] * right.f[2]);
        up.f[2] = (flash->delta.f[0] * right.f[1]) - (flash->delta.f[1] * right.f[0]);

        guNormalize(&up.f[0], &up.f[1], &up.f[2]);

        up.f[0] *= radius;
        up.f[1] *= radius;
        up.f[2] *= radius;

        if (flash->item_id == ITEM_LASER)
        {
            vtx = dynAllocateVertices(8);
        }
        else
        {
            vtx = dynAllocateVertices(4);
        }

        mtx = dynAllocateMatrix();

        matrix_4x4_set_identity_and_position(&pos, &mtxf);
        matrix_scalar_multiply(0.1f, (f32 *)&mtxf);
        matrix_4x4_multiply_homogeneous_in_place(worldtoscreen, &mtxf);
        matrix_4x4_f32_to_s32(&mtxf, (Mtxf *)mtx);

        vtx[0] = templatevtx;
        vtx[1] = templatevtx;
        vtx[2] = templatevtx;
        vtx[3] = templatevtx;

        if (flash->item_id == ITEM_LASER)
        {
            vtx[4] = templatevtx;
            vtx[5] = templatevtx;
            vtx[6] = templatevtx;
            vtx[7] = templatevtx;
        }

        if (flash->item_id == ITEM_WATCHLASER)
        {
            tmp.f[0] = pos.f[0] + flash->delta.f[0] * dist;
            tmp.f[1] = pos.f[1] + flash->delta.f[1] * dist;
            tmp.f[2] = pos.f[2] + flash->delta.f[2] * dist;

            mtx4TransformVecInPlace(worldtoscreen, &tmp);

            divin[0] = divin[1] = radius / 10.0f;

            dist_to_start = -tmp.f[2];
            divide3DCoordinates((coord3d *)divin, dist_to_start, &divout);

            if (divout.f[0] < 2.0f)
            {
                tmp.f[0] *= divout.f[0] * 0.5f;
                tmp.f[1] *= divout.f[0] * 0.5f;
                tmp.f[2] *= divout.f[0] * 0.5f;
            }

            mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), &tmp);

            tmp.f[0] -= pos.f[0];
            tmp.f[1] -= pos.f[1];
            tmp.f[2] -= pos.f[2];

            flareoffset.x = tmp.f[0] * 10.0f;
            flareoffset.y = tmp.f[1] * 10.0f;
            flareoffset.z = tmp.f[2] * 10.0f;
        }
        else
        {
            flareoffset.x = flash->delta.f[0] * (dist * 10.0f);
            flareoffset.y = flash->delta.f[1] * (dist * 10.0f);
            flareoffset.z = flash->delta.f[2] * (dist * 10.0f);
        }

        vtx[0].v.ob[0] = right.f[0];
        vtx[0].v.ob[1] = right.f[1];
        vtx[0].v.ob[2] = right.f[2];
        vtx[0].v.tc[0] = image->width << 5;
        vtx[0].v.tc[1] = 0;

        vtx[1].v.ob[0] = -right.f[0];
        vtx[1].v.ob[1] = -right.f[1];
        vtx[1].v.ob[2] = -right.f[2];
        vtx[1].v.tc[0] = 0;
        vtx[1].v.tc[1] = 0;

        vtx[2].v.ob[0] = flareoffset.f[0] + (right.f[0] * 0.9f);
        vtx[2].v.ob[1] = flareoffset.f[1] + (right.f[1] * 0.9f);
        vtx[2].v.ob[2] = flareoffset.f[2] + (right.f[2] * 0.9f);
        vtx[2].v.tc[0] = image->width << 5;
        vtx[2].v.tc[1] = image->height << 5;

        vtx[3].v.ob[0] = flareoffset.f[0] - (right.f[0] * 0.9f);
        vtx[3].v.ob[1] = flareoffset.f[1] - (right.f[1] * 0.9f);
        vtx[3].v.ob[2] = flareoffset.f[2] - (right.f[2] * 0.9f);
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = image->height << 5;

        if (flash->item_id == ITEM_LASER)
        {
            f14 = playerpos->f[0] - pos.f[0];
            f16 = playerpos->f[1] - pos.f[1];
            f18 = playerpos->f[2] - pos.f[2];

            dist_to_start = (f14 * f14) + (f16 * f16) + (f18 * f18);

            f14 = playerpos->f[0] - (pos.f[0] + (flash->delta.f[0] * dist));
            f16 = playerpos->f[1] - (pos.f[1] + (flash->delta.f[1] * dist));
            f18 = playerpos->f[2] - (pos.f[2] + (flash->delta.f[2] * dist));

            d = (f14 * f14) + (f16 * f16) + (f18 * f18);

            if (d < dist_to_start)
            {
                extraorigin.f[0] = flareoffset.f[0];
                extraorigin.f[1] = flareoffset.f[1];
                extraorigin.f[2] = flareoffset.f[2];
                extra_scale *= 0.9f;
            }

            vtx[4].v.ob[0] = extraorigin.f[0] + (up.f[0] * extra_scale);
            vtx[4].v.ob[1] = extraorigin.f[1] + (up.f[1] * extra_scale);
            vtx[4].v.ob[2] = extraorigin.f[2] + (up.f[2] * extra_scale);
            vtx[4].v.tc[0] = flareimage5->width << 5;
            vtx[4].v.tc[1] = flareimage5->height << 5;

            vtx[5].v.ob[0] = extraorigin.f[0] - (up.f[0] * extra_scale);
            vtx[5].v.ob[1] = extraorigin.f[1] - (up.f[1] * extra_scale);
            vtx[5].v.ob[2] = extraorigin.f[2] - (up.f[2] * extra_scale);
            vtx[5].v.tc[0] = 0;
            vtx[5].v.tc[1] = 0;

            vtx[6].v.ob[0] = extraorigin.f[0] + (right.f[0] * extra_scale);
            vtx[6].v.ob[1] = extraorigin.f[1] + (right.f[1] * extra_scale);
            vtx[6].v.ob[2] = extraorigin.f[2] + (right.f[2] * extra_scale);
            vtx[6].v.tc[0] = 0;
            vtx[6].v.tc[1] = flareimage5->height << 5;

            vtx[7].v.ob[0] = extraorigin.f[0] - (right.f[0] * extra_scale);
            vtx[7].v.ob[1] = extraorigin.f[1] - (right.f[1] * extra_scale);
            vtx[7].v.ob[2] = extraorigin.f[2] - (right.f[2] * extra_scale);
            vtx[7].v.tc[0] = flareimage5->width << 5;
            vtx[7].v.tc[1] = 0;
        }

        gSPClearGeometryMode(gdl++, G_CULL_BACK);

        // Ideally this should be something like gSPMatrix(gdl++ or cmd++, osVirtualToPhysical(mtx), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH) but I can't get these or similar forms to match
        {
            cmd = gdl++;
            cmd->words.w0 = _SHIFTL(G_MTX, 24, 8)
                | _SHIFTL(G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH, 16, 8)
                | _SHIFTL(sizeof(Mtx), 0, 16);
            cmd->words.w1 = osVirtualToPhysical(mtx);
        }

        if (flash->item_id == ITEM_LASER)
        {
            texSelect(&gdl, flareimage5, 4, arg2, 2);

            gSPVertex(gdl++, osVirtualToPhysical(vtx), 8, 0);

            gSP4Triangles(gdl++, 4, 5, 6, 4, 5, 7, 0, 0, 0, 0, 0, 0);

            texSelect(&gdl, image, 4, arg2, 2);

            gSP4Triangles(gdl++, 0, 2, 3, 0, 3, 1, 0, 0, 0, 0, 0, 0);
        }
        else
        {
            texSelect(&gdl, image, 4, arg2, 2);

            gSPVertex(gdl++, osVirtualToPhysical(vtx), 4, 0);

            gSP4Triangles(gdl++, 0, 2, 3, 0, 3, 1, 0, 0, 0, 0, 0, 0);
        }
    }

    return gdl;
}


/*
* Address: 0x7F062B00
*/
void gunAdvanceBeamTimer(BeamRecord* beam)
{
    if (beam->unk00 >= 0)
    {
        if (g_ClockTimer < 3)
        {
#ifdef VERSION_US
            beam->unk28 += beam->unk20 * g_GlobalTimerDelta;
#else
            beam->unk28 += beam->unk20 * g_JP_GlobalTimerDelta;
#endif
        }
        else
        {
            beam->unk28 += beam->unk20 * (2.0f + ((f32) randomGetNext() * 2.3283064e-10f * 0.5f));
        }

        if (beam->unk1c <= beam->unk28)
        {
            beam->unk00 = -1;
            return;
        }

        beam->unk00++;
    }
}

// Address: 0x7F062BE4
void gunRenderFirstPersonGunModels(Gfx **gdlptr)
{
    Gfx *gdl = *gdlptr;
    ModelRenderData renderdata;
    s32 handnum;
    Model *model;
 
    renderdata = *(ModelRenderData *)&D_80035CC0;
 
    for (handnum = 0; handnum != 2; handnum++) 
    {
        struct hand *handptr = &g_CurrentPlayer->hands[handnum];
        s32 item = get_item_in_hand_or_watch_menu(handnum);
 
        if (handptr->field_87F == 0) 
        {
            continue;
        }
 
        if (item != ITEM_WATCHLASER) 
        {
            gdl = sub_GAME_7F061E18(gdl, &handptr->weapon_beam, 0);
        }
 
        if (item == ITEM_GOLDENGUN || item == ITEM_RUGER || item == ITEM_KNIFE || item == ITEM_THROWKNIFE || item == ITEM_SILVERWPPK || item == ITEM_GOLDWPPK) 
        {
            gSPSetLights1(gdl++, g_WeaponEnvmapLight);
            gSPLookAt(gdl++, sub_GAME_7F078474());
        }
 
        gSPPerspNormalize(gdl++, matrix_4x4_calc_depth_scale(0.0f, 300.0f));
 
        if ((*(Model *)&handptr->field_B68).obj->numSwitches >= 0x11 && (*(Model *)&handptr->field_B68).obj->Switches[16] != NULL)
        {
            union ModelRwData *rwdata;
            model = (Model *)&handptr->field_B68;
            rwdata = modelGetNodeRwData(model, (*(Model *)&handptr->field_B68).obj->Switches[17]);
 
            if (rwdata != NULL) 
            {
                rwdata->Raw.unk00 = 1;
            }
 
            if (item == ITEM_ROCKETLAUNCH) 
            {
                save_img_index_to_obj_ani_slot(&g_UnknownAnimController, crosshairimage);
                gdl = process_monitor_animation_microcode(model, (*(Model *)&handptr->field_B68).obj->Switches[16], &g_UnknownAnimController, gdl, 0, 4);
            } 
            else 
            {
                gdl = process_monitor_animation_microcode(model, (*(Model *)&handptr->field_B68).obj->Switches[16], &g_TaserAnimController, gdl, 0, 1);
            }
        }
 
        renderdata.gdl = gdl;
        renderdata.PropType = 4;
        renderdata.envcolour.word = g_CurrentPlayer->tileColor.a
                                  | ((u32)g_CurrentPlayer->tileColor.r << 24)
                                  | ((u32)g_CurrentPlayer->tileColor.g << 16)
                                  | ((u32)g_CurrentPlayer->tileColor.b << 8);
        renderdata.zbufferenabled = 0;
 
        matrix_4x4_7F058C64();
 
        if (item == ITEM_ROCKETLAUNCH && handptr->rocket != NULL) 
        {
            model = handptr->rocket->model;
 
            subdraw(&renderdata, model);
            bondviewTransformManyPosToViewMatrix(model->render_pos, model->obj->numMatrices);
 
            if (handptr->firedrocket != 0) 
            {
                handptr->rocket = NULL;
            }
        }
 
        if (bondwalkItemCheckBitflags(item, WEAPONSTATBITFLAG_MIRROR_DUAL) != 0) 
        {
            gSPClearGeometryMode(renderdata.gdl++, G_CULL_BOTH);
 
            if (handnum == 0) 
            {
                renderdata.cullmode = 3;
            } 
            else 
            {
                renderdata.cullmode = 2;
            }
        }
 
        subdraw(&renderdata, (Model *)&handptr->field_B68);
        gdl = renderdata.gdl;
 
        if (bondwalkItemCheckBitflags(item, WEAPONSTATBITFLAG_MIRROR_DUAL) != 0) 
        {
            gSPClearGeometryMode(gdl++, G_CULL_BOTH);
        }
 
        bondviewTransformManyPosToViewMatrix((*(Model *)&handptr->field_B68).render_pos, (*(Model *)&handptr->field_B68).obj->numMatrices);
        matrix_4x4_7F058C88();
 
        gSPPerspNormalize(gdl++, viGetPerspNorm());
 
        if (item == ITEM_WATCHLASER) 
        {
            gdl = sub_GAME_7F061E18(gdl, &handptr->weapon_beam, 0);
        }
    }
 
    *gdlptr = gdl;
}


Gfx *set_enviro_fog_for_items_in_solo_watch_menu(Gfx *gdl, ITEM_IDS itemid, Mtxf *mtx, s32 arg3, s32 arg4)
{
    ModelRenderData renderdata = *((ModelRenderData *) (&D_80035D00));
    /* Model entero y a cero: la decompilacion usaba ModelHeader (los 0x20 primeros bytes) y el resto
     * de campos que leen las funciones de dibujo quedaba en otras variables de la pila. */
    Model model = { 0 };
    u8 spb8[0x80];
    s32 padb4;
    Mtxf sp74;
    Mtxf *matrices;
    union ModelRwData *rwdata;
    s32 i;
    s32 j;
    ModelFileHeader *bodymodel;

    if ((itemid == ITEM_TRIGGER) || (itemid == ITEM_WATCHLASER))
    {
        itemid = ITEM_WATCHMAGNETATTRACT;
    }

    sub_GAME_7F05DA8C(GUNRIGHT, itemid);

    if ((!Gun_hand_without_item(GUNRIGHT)) || (!get_itemtype_in_hand(GUNRIGHT)))
    {
        return gdl;
    }

    bodymodel = &g_CurrentPlayer->copy_of_body_obj_header[GUNRIGHT];

    if (!get_ptr_weapon_model_header_line(itemid))
    {
        goto earlyreturn;
    }

    if (bondwalkItemCheckBitflags(itemid, WEAPONSTATBITFLAG_HIDE_FIRST_PERSON_MENU))
    {
        goto earlyreturn;
    }

    matrices = dynAllocate(bodymodel->numMatrices << 6);
    
    for (i = 0; i < bodymodel->numMatrices; i++)
    {
        matrix_4x4_set_identity(&matrices[i]);
    }

    i = 0;
    ((Model *) &model)->render_pos = matrices;
    modelCalculateRwDataLen(bodymodel);
    modelInit((Model *) &model, bodymodel, spb8);
    sub_GAME_7F05E978((Model *) &model, 0);
    sub_GAME_7F05EA94((Model *) &model, 1);

    if (bodymodel->Switches[1] != NULL)
    {
        rwdata = modelGetNodeRwData((Model *) &model, bodymodel->Switches[1]);

        if (rwdata != 0)
        {
            rwdata->Raw.unk00 = 0;
        }
    }

    matrix_4x4_copy(mtx, matrices);
  
    if (bodymodel->Skeleton == (&skeleton_gun_revolver))
    {
        if (bodymodel->Switches[4] != NULL)
        {
            matrix_4x4_set_identity_and_position((coord3d *) bodymodel->Switches[4]->Data, &sp74);
            matrix_4x4_multiply(mtx, &sp74, &matrices[3]);
        }
        if (bodymodel->Switches[5] != NULL)
        {
            matrix_4x4_set_identity_and_position((coord3d *) bodymodel->Switches[5]->Data, &sp74);
            matrix_4x4_multiply(mtx, &sp74, &matrices[4]);
        }
    }

    if (bodymodel->Switches[6] != NULL)
    {
        coord3d *pos;
        s32 index;

        pos = (coord3d *) bodymodel->Switches[6]->Data;
        index = modelFindNodeMtxIndex(bodymodel->Switches[6], 0);
        matrix_4x4_set_identity_and_position(pos, &sp74);
        matrix_4x4_multiply(mtx, &sp74, &matrices[index]);
    }

    if (bodymodel->Switches[7] != NULL)
    {
        coord3d *pos;
        s32 index;
        u8 pad[8];

        pos = (coord3d *) bodymodel->Switches[7]->Data;
        index = modelFindNodeMtxIndex(bodymodel->Switches[7], 0);
        matrix_4x4_set_identity_and_position(pos, &sp74);
        matrix_4x4_multiply(mtx, &sp74, &matrices[index]);
    }

    if (bodymodel->numSwitches >= 19)
    {
        for (j = 0; j != 20; j += 4)
        {
            if ((*((ModelNode **) ((((u8 *) bodymodel->Switches) + j) + 0x48))) != NULL)
            {
                rwdata = modelGetNodeRwData((Model *) &model, *((ModelNode **) ((((u8 *) bodymodel->Switches) + j) + 0x48)));

                if (rwdata != NULL)
                {
                    rwdata->Raw.unk00 = 1;
                }
            }

            if ((*((ModelNode **) ((((u8 *) bodymodel->Switches) + j) + 0x5c))) != NULL)
            {
                rwdata = modelGetNodeRwData((Model *) &model, *((ModelNode **) ((((u8 *) bodymodel->Switches) + j) + 0x5c)));

                if (rwdata != NULL)
                {
                    rwdata->Raw.unk00 = 1;
                }
            }
        }
    }

    modelUpdateNodeRelations((Model *) &model);

    if ((((((itemid == ITEM_GOLDENGUN) || (itemid == ITEM_RUGER)) || (itemid == ITEM_KNIFE)) || (itemid == ITEM_THROWKNIFE)) || (itemid == ITEM_SILVERWPPK)) || (itemid == ITEM_GOLDWPPK))
    {
        gSPSetLights1(gdl++, g_WeaponEnvmapLight);
        gSPLookAt(gdl++, sub_GAME_7F078474());
    }

    if (bodymodel->numSwitches >= 17)
    {
        if (bodymodel->Switches[16] != NULL)
        {
            rwdata = modelGetNodeRwData((Model *) &model, bodymodel->Switches[17]);

            if (rwdata != 0)
            {
                rwdata->Raw.unk00 = 0;
            }
        }
    }

    renderdata.gdl = gdl;

    if (arg3 >= 0xff)
    {
        renderdata.PropType = PROP_TYPE_WEAPON;
        renderdata.envcolour.word = arg4;
    }
    else
    {
        renderdata.PropType = PROP_TYPE_PLAYER;
        renderdata.envcolour.word = arg3;
        renderdata.fogcolour.word = arg4;
    }

    renderdata.zbufferenabled = FALSE;
    subdraw(&renderdata, (Model *) &model);
    gdl = renderdata.gdl;
    matrix_4x4_7F058C64();
    j = 0;

    if (bodymodel->numMatrices > 0)
    {
        do
        {
            matrix_4x4_copy((Mtxf *) (((u8 *) ((Model *) &model)->render_pos) + j), &sp74);
            matrix_4x4_f32_to_s32(&sp74, (Mtxf *) ((i << 6) + (u8 *) ((Model *) &model)->render_pos));
            i++;
            j += 0x40;
        }
        while (i < bodymodel->numMatrices);
    }

    matrix_4x4_7F058C88();

earlyreturn:
    return gdl;

}


void sub_GAME_7F0634D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    set_enviro_fog_for_items_in_solo_watch_menu(arg0, arg1, arg2, arg3, -256);
}


// Unreferenced
void sub_GAME_7F0634FC(s32 arg0, s32 arg1, s32 arg2)
{
    sub_GAME_7F0634D8(arg0, arg1, arg2, 0xFF);
}


void sub_GAME_7F06351C(struct coord3d* arg0, Mtxf* arg1, Mtxf* arg2, Mtxf* arg3, struct coord3d* arg4, Mtxf* arg5, Mtxf* arg6)
{
    Mtxf sp20;

    matrix_4x4_set_identity_and_position(arg0, arg6);
    matrix_4x4_multiply_in_place(arg1, arg6);
    matrix_4x4_multiply_in_place(arg2, arg6);
    matrix_4x4_multiply_in_place(arg3, arg6);
    matrix_4x4_set_identity_and_position(arg4, &sp20);
    matrix_4x4_multiply_in_place(&sp20, arg6);
    matrix_4x4_multiply_in_place(arg5, arg6);
}

