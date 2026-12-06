
Gfx *process_monitor_animation_microcode(Model *model, ModelNode *node, MonitorRecord *screen, Gfx *gdl, s32 arg4, s32 arg5)
{
    if (node && (node->Opcode & 0xff) == MODELNODE_OPCODE_DLCOLLISION) 
    {
        Vertex *vertices = dynAllocateVertices(4);
        Gfx *savedgdl = gdl++;
        union ModelRoData *rodata = node->Data;
        union ModelRwData *rwdata = modelGetNodeRwData(model, node);
        sImageTableEntry *tconfig;
        bool yielding = FALSE;

        while (!yielding) 
        {
            struct tvcmd *m = (struct tvcmd *) &screen->cmdlist[screen->offset];

            switch (m->type) 
            {
            case TVCMD_STOPSCROLL:
                screen->xmidinc = 0.0f;
                screen->ymidinc = 0.0f;
                screen->offset++;
                break;
            case TVCMD_SCROLLRELX:
                screen->xmidfrac = 0.0f;
                screen->xmidinc = 1.0f / m->arg2;
                screen->xmidold = screen->xmid;
                screen->xmidnew = screen->xmid + m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SCROLLRELY:
                screen->ymidfrac = 0.0f;
                screen->ymidinc = 1.0f / m->arg2;
                screen->ymidold = screen->ymid;
                screen->ymidnew = screen->ymid + m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SCROLLABSX:
                screen->xmidfrac = 0.0f;
                screen->xmidinc = 1.0f / m->arg2;
                screen->xmidold = screen->xmid;
                screen->xmidnew = m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SCROLLABSY:
                screen->ymidfrac = 0.0f;
                screen->ymidinc = 1.0f / m->arg2;
                screen->ymidold = screen->ymid;
                screen->ymidnew = m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SCALEABSX:
                screen->xscalefrac = 0.0f;
                screen->xscaleinc = 1.0f / m->arg2;
                screen->xscaleold = screen->xscale;
                screen->xscalenew = m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SCALEABSY:
                screen->yscalefrac = 0.0f;
                screen->yscaleinc = 1.0f / m->arg2;
                screen->yscaleold = screen->yscale;
                screen->yscalenew = m->time * (1.0f / 1024.0f);
                screen->offset += 3;
                break;
            case TVCMD_SETTEXTURE:
                save_img_index_to_obj_ani_slot(screen, m->time);
                screen->offset += 2;
                break;
            case TVCMD_PAUSE:
                if (screen->pause60 >= 0) 
                {
                    screen->pause60 -= g_ClockTimer;

                    if (screen->pause60 >= 0) 
                    {
                        yielding = TRUE;
                    } 
                    else 
                    {
                        screen->offset += 2;
                    }
                } 
                else 
                {
                    #ifdef DEBUG
                    assert(m->time>0);
                    #endif

                    yielding = TRUE;
                    screen->pause60 = m->time;
                }
                break;
            case TVCMD_SETCMDLIST:
                save_ptr_monitor_ani_code_to_obj_ani_slot(screen, (u32 *) m->time);
                break;
            case TVCMD_RANDSETCMDLIST:
                if ((randomGetNext() >> 16) < m->arg2) 
                {
                    save_ptr_monitor_ani_code_to_obj_ani_slot(screen, (u32 *) m->time);
                } 
                else 
                {
                    screen->offset += 3;
                }
                break;
            case TVCMD_RESTART:
                screen->offset = 0;
                break;
            case TVCMD_YIELD:
                yielding = TRUE;
                break;
            case TVCMD_SETCOLOUR:
                screen->colfrac = 0.0f;
                screen->colinc = 1.0f / m->arg2;

                screen->redold = screen->red;
                screen->rednew = ((u32)m->time >> 24) & 0xff;

                screen->greenold = screen->green;
                screen->greennew = ((u32)m->time >> 16) & 0xff;

                screen->blueold = screen->blue;
                screen->bluenew = ((u32)m->time >> 8) & 0xff;

                screen->alphaold = screen->alpha;
                screen->alphanew = m->time & 0xff;

                screen->offset += 3;
                break;
            case TVCMD_ROTATEABS:
                screen->rot = m->time * M_TAU_F / M_U16_MAX_VALUE_F;
                screen->offset += 2;
                break;
            case TVCMD_ROTATEREL:
                screen->rot += MONITOR_TIMER_DELTA * m->time * M_TAU_F / M_U16_MAX_VALUE_F;

                if (screen->rot >= M_TAU_F) 
                {
                    screen->rot -= M_TAU_F;
                }

                if (screen->rot < 0.0f) 
                {
                    screen->rot += M_TAU_F;
                }

                screen->offset += 2;
                break;
            }
        }

        if (screen->rot == (1.0f / 1024.0f));

        // Increment X scale
        if (screen->xscaleinc > 0.0f) 
        {
            screen->xscalefrac += screen->xscaleinc * MONITOR_TIMER_DELTA;

            if (screen->xscalefrac < 1.0f) 
            {
                screen->xscale = screen->xscaleold + (screen->xscalenew - screen->xscaleold) * screen->xscalefrac;
            } 
            else 
            {
                screen->xscalefrac = 1.0f;
                screen->xscaleinc = 0.0f;
                screen->xscale = screen->xscalenew;
            }
        }

        // Increment Y scale
        if (screen->yscaleinc > 0.0f) 
        {
            screen->yscalefrac += screen->yscaleinc * MONITOR_TIMER_DELTA;

            if (screen->yscalefrac < 1.0f) 
            {
                screen->yscale = screen->yscaleold + (screen->yscalenew - screen->yscaleold) * screen->yscalefrac;
            } 
            else 
            {
                screen->yscalefrac = 1.0f;
                screen->yscaleinc = 0.0f;
                screen->yscale = screen->yscalenew;
            }
        }

        // Increment X scroll
        if (screen->xmidinc > 0.0f) 
        {
            screen->xmidfrac += screen->xmidinc * MONITOR_TIMER_DELTA;

            if (screen->xmidfrac < 1.0f) 
            {
                screen->xmid = screen->xmidold + (screen->xmidnew - screen->xmidold) * screen->xmidfrac;
            } 
            else 
            {
                screen->xmidfrac = 1.0f;
                screen->xmidinc = 0.0f;
                screen->xmid = screen->xmidnew;
            }
        }

        // Increment Y scroll
        if (screen->ymidinc > 0.0f) 
        {
            screen->ymidfrac += screen->ymidinc * MONITOR_TIMER_DELTA;

            if (screen->ymidfrac < 1.0f) 
            {
                screen->ymid = screen->ymidold + (screen->ymidnew - screen->ymidold) * screen->ymidfrac;
            } 
            else 
            {
                screen->ymidfrac = 1.0f;
                screen->ymidinc = 0.0f;
                screen->ymid = screen->ymidnew;
            }
        }

        // Increment colour change
        if (screen->colinc > 0.0f) 
        {
            screen->colfrac += screen->colinc * MONITOR_TIMER_DELTA;

            if (screen->colfrac < 1.0f) 
            {
                screen->red = screen->redold + (s32) ((screen->rednew - screen->redold) * screen->colfrac);
                screen->green = screen->greenold + (s32) ((screen->greennew - screen->greenold) * screen->colfrac);
                screen->blue = screen->blueold + (s32) ((screen->bluenew - screen->blueold) * screen->colfrac);
                screen->alpha = screen->alphaold + (s32) ((screen->alphanew - screen->alphaold) * screen->colfrac);
            } 
            else 
            {
                screen->colfrac = 1.0f;
                screen->colinc = 0.0f;
                screen->red = screen->rednew;
                screen->green = screen->greennew;
                screen->blue = screen->bluenew;
                screen->alpha = screen->alphanew;
            }
        }

        // Set up everything for rendering
        rwdata->DisplayListCollisions.gdl = gdl;
        rwdata->DisplayListCollisions.Vertices = vertices;

        vertices[0] = rodata->DisplayListCollisions.Vertices[0];
        vertices[1] = rodata->DisplayListCollisions.Vertices[1];
        vertices[2] = rodata->DisplayListCollisions.Vertices[2];
        vertices[3] = rodata->DisplayListCollisions.Vertices[3];

        if ((u32)screen->tconfig < 100) 
        {
            tconfig = &monitorimages[(s32)screen->tconfig];
        } 
        else 
        {
            tconfig = screen->tconfig;
        }

        {
            f32 tmp1;
            f32 tmp2;

            if (tconfig != NULL) 
            {
                u32 stack[11];
                f32 xfrac1;
                f32 yfrac1;
                f32 xfrac2;
                f32 yfrac2;
                f32 cosrot;
                f32 sinrot;
                f32 rotscale;

                xfrac1 = screen->xscale / 2.0f;
                yfrac1 = screen->yscale / 2.0f;
                xfrac2 = xfrac1;
                yfrac2 = yfrac1;

                if (xfrac1 || 1);
                if (yfrac1 || 1);

                tmp1 = 1.5707964f;
                if (tmp1 == tmp1);

                if (screen->rot != 0.0f) 
                {
                    cosrot = cosf(screen->rot);
                    rotscale = 1.4141999f;
                    cosrot *= rotscale;
                    sinrot = sinf(screen->rot);

                    if (rotscale == rotscale);
                    if (sinrot == sinrot);
                    if (sinrot == sinrot);

                    xfrac1 *= cosrot;
                    sinrot *= rotscale;
                    yfrac1 *= sinrot;
                    xfrac2 *= sinrot;
                    yfrac2 *= cosrot;
                }

                tmp1 = xfrac1 * yfrac1 * xfrac2;

                if (tmp1 * yfrac2);

                vertices[0].s = tconfig->width  * (screen->xmid + xfrac1) * 32.0f;
                vertices[0].t = tconfig->height * (screen->ymid + yfrac1) * 32.0f;

                vertices[1].s = tconfig->width  * (screen->xmid - xfrac2) * 32.0f;
                vertices[1].t = tconfig->height * (screen->ymid + yfrac2) * 32.0f;

                vertices[2].s = tconfig->width  * (screen->xmid - xfrac1) * 32.0f;
                vertices[2].t = tconfig->height * (screen->ymid - yfrac1) * 32.0f;

                vertices[3].s = tconfig->width  * (screen->xmid + xfrac2) * 32.0f;
                vertices[3].t = tconfig->height * (screen->ymid - yfrac2) * 32.0f;
            }

            tmp2 = tmp1;
        }

        if (1) 
        {
            u8 tmpc;
            u8 tmpc2;
            tmpc = screen->red;
            vertices[3].r = tmpc;
            vertices[2].r = tmpc;
            vertices[1].r = tmpc;
            vertices[0].r = tmpc;

            tmpc = screen->green;
            vertices[3].g = tmpc;
            vertices[2].g = tmpc;
            vertices[1].g = tmpc;
            vertices[0].g = tmpc;

            tmpc2 = screen->blue;
            vertices[3].b = tmpc2;
            vertices[2].b = tmpc2;
            vertices[1].b = tmpc2;
            vertices[0].b = tmpc2;

            tmpc = screen->alpha;
            vertices[3].a = tmpc;
            vertices[2].a = tmpc;
            vertices[1].a = tmpc;
            vertices[0].a = tmpc;
        }

        if (screen->alpha < 255) 
        {
            arg5 = 2;
        }

        // Render the image
        gSPSetGeometryMode(gdl++, G_CULL_BACK);

        texSelect(&gdl, tconfig, arg5, arg4, 2);

        gSPMatrix(gdl++, osVirtualToPhysical(model->render_pos), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(gdl++, SPSEGMENT_MODEL_VTX, osVirtualToPhysical(vertices));
        gSPVertex(gdl++, 0x04000000, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 0, 2, 3, 0);
        gSPEndDisplayList(gdl++);

        gSPBranchList(savedgdl++, gdl);
    }

    return gdl;
}


void sub_GAME_7F04AC20(PropRecord *prop, ModelRenderData *mrData, s32 arg2)
{
    if (prop->flags & PROPFLAG_ONSCREEN)
    {
        ObjectRecord *obj;
        Model *model;
        s32 alpha;
        PropRecord *child;
        Gfx *gdl;
        s32 mN;
        s32 m0;
        ObjectRecord *o;
        DoorRecord *door;
        s32 pad[4];
        s32 recolor;
        s32 v;
        ModelNode *node;
        Gfx *g3;
        Gfx *g;
        Gfx *g2;
        bool destroyed;
        union ModelRwData **rwdataSlot;

        obj = prop->obj;
        model = obj->model;
        destroyed = (obj->flags & PROPFLAG_00000200) != FALSE;

        if (destroyed)
        {
            destroyed = get_BONDdata_field_10E0();
            destroyed = destroyed != 0;
        }

        gdl = mrData->gdl;

        if (obj->type == PROPDEF_MONITOR)
        {
            if (mrData->flags & 1)
            {
                if (obj->flags2 & PROPFLAG2_00010000)
                {
                    mN = 0;
                }
                else if (obj->flags & PROPFLAG_FIXED_MONITOR)
                {
                    mN = 8;
                }
                else
                {
                    mN = 1;
                }

                gdl = process_monitor_animation_microcode(model, model->obj->Switches[0], &((MonitorObjRecord *)prop->obj)->Monitor, gdl, mN, 1);
            }
        }
        else if (obj->type == PROPDEF_MULTI_MONITOR)
        {
            if (mrData->flags & 1)
            {
                o = prop->obj;

                if (obj->flags2 & PROPFLAG2_00010000)
                {
                    mN = 0;
                }
                else if (obj->flags & PROPFLAG_FIXED_MONITOR)
                {
                    mN = 8;
                }
                else
                {
                    mN = 1;
                }

                gdl = process_monitor_animation_microcode(model, model->obj->Switches[0], &((MultiMonitorObjRecord *)o)->Monitor[0], gdl, mN, 1);

                if (obj->flags2 & PROPFLAG2_00010000)
                {
                    mN = 0;
                }
                else if (obj->flags & (PROPFLAG_FIXED_MONITOR | PROPFLAG_SPECIAL_FUNC))
                {
                    mN = 8;
                }
                else
                {
                    mN = 1;
                }

                gdl = process_monitor_animation_microcode(model, model->obj->Switches[1], &((MultiMonitorObjRecord *)o)->Monitor[1], gdl, mN, 1);

                gdl = process_monitor_animation_microcode(model, model->obj->Switches[2], &((MultiMonitorObjRecord *)o)->Monitor[2], gdl, mN, 1);

                gdl = process_monitor_animation_microcode(model, model->obj->Switches[3], &((MultiMonitorObjRecord *)o)->Monitor[3], gdl, mN, 1);
            }
        }

        if (obj->type == PROPDEF_DOOR)
        {
            door = prop->door;

            gSPClearGeometryMode(gdl++, G_CULL_BOTH);

            if (door->doorFlags & DOORFLAG_FLIP)
            {
                mrData->cullmode = CULLMODE_FRONT;
            }
            else
            {
                mrData->cullmode = CULLMODE_BACK;
            }

            if (mrData->PropType == PROP_TYPE_MAX)
            {
                mrData->envcolour.word &= 0xffffff00;
            }
        }
        else
        {
            node = sub_GAME_7F04B478(obj);
            recolor = 0;

            if (node != NULL)
            {
                union ModelRoData *nodedata;

                nodedata = node->Data;

                if (nodedata != NULL)
                {
                    rwdataSlot = &obj->model->datas[nodedata->DisplayListCollisions.RwDataIndex];

                    if (nodedata->DisplayListCollisions.Vertices != (Vertex *)*rwdataSlot)
                    {
                        recolor = 1;
                    }
                }
            }

            v = objGetDestroyedLevel(obj);

            if ((v == 0) || !recolor)
            {
                mrData->cullmode = CULLMODE_BACK;

                if (mrData->PropType == PROP_TYPE_MAX)
                {
                    mrData->envcolour.word &= 0xffffff00;
                }
            }
            else
            {
                v = objGetDestroyedLevel(obj);
                mrData->cullmode = CULLMODE_NONE;

                if (mrData->PropType == PROP_TYPE_MAX)
                {
                    alpha = v * 50 + 100;

                    if (alpha >= 256)
                    {
                        alpha = 255;
                    }

                    mrData->envcolour.word &= 0xffffff00;
                    mrData->envcolour.word |= alpha;
                }
                else if (v > 0)
                {
                    mrData->envcolour.word |= 0xff00;
                }
            }
        }

        if (destroyed)
        {
            // Keep on one line for matching.
            g3 = gdl++; gSPMatrix(g3, get_BONDdata_field_10E0(), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        }

        mrData->gdl = gdl;
        subdraw(mrData, model);
        gdl = mrData->gdl;

        if (obj->type == PROPDEF_DOOR)
        {
            gSPClearGeometryMode(gdl++, G_CULL_BOTH);
        }

        if (obj->state & (1 << arg2))
        {
            gdl = explosionRenderBulletImpactOnProp(gdl, prop, arg2);
        }

        if (destroyed)
        {
            // Keep on one line for matching.
            g2 = gdl++; gSPMatrix(g2, currentPlayerGetProjectionMatrix(), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        }

        mrData->gdl = gdl;

        for (child = prop->child; child != NULL; child = child->prev)
        {
            sub_GAME_7F04AC20(child, mrData, arg2);
        }

        if (arg2)
        {
            if (destroyed != FALSE)
            {
                sub_GAME_7F08BEEC((Mtxf *)model->render_pos, model->obj->numMatrices);
            }
            else
            {
                bondviewTransformManyPosToViewMatrix(model->render_pos, model->obj->numMatrices);
            }
        }
    }
}


/**
 * Address 0x7F04B150.
*/

Gfx *chrobjRenderProp(PropRecord *prop, Gfx *gdl, s32 arg2)
{
    struct rgba_f32 spB0;
    s32 spAC;
    s32 spA8;
    ModelRenderData mrData;
    struct view4f sp58;
    struct rgba_s32 sp48;
    s32 sp44;
    ObjectRecord *obj;
    s32 objAlpha;
    f32 temp_f0;
    s32 temp_v0_4;
    s32 phi_a0;

    obj = prop->obj;

    mrData = D_80031FD0;

    objAlpha = 0xFF;
    spAC = fogGetPropDistColor(prop, &spB0);

    if (spAC == 0)
    {
        return gdl;
    }

    if ((u8) obj->type != PROPDEF_TINTED_GLASS)
    {
        temp_f0 = chrobjFogVisRangeRelated(prop, getinstsize(obj->model));

        if (((s32) prop->timetoregen > 0) && ((s32) prop->timetoregen < CHROBJ_TIMETOREGEN))
        {
            temp_f0 *= ((CHROBJ_TIMETOREGEN_F - (f32) prop->timetoregen) / CHROBJ_TIMETOREGEN_F);
        }

        objAlpha = (s32) (temp_f0 * 255.0f);

        if (objAlpha <= 0)
        {
            return gdl;
        }
    }

    if ((objAlpha < 0xFF) || (obj->flags2 & 0x10000))
    {
        if (arg2 == 0)
        {
            return gdl;
        }

        sp44 = 3;
    }
    else
    {

        sp44 = (arg2 == 0) ? 1 : 2;
    }

    if ((getPropCombinedRoomsBBox2D(prop, &sp58) > 0) && (((s32)obj->flags2 << 5) >= 0))
    {
        gdl = bgScissorCurrentPlayerViewF(gdl, sp58.left, sp58.top, sp58.width, sp58.height);
    }
    else
    {
        gdl = bgScissorCurrentPlayerViewDefault(gdl);
    }

    mrData.flags = sp44;
    mrData.zbufferenabled = (obj->flags2 & 0x10000) == 0;

    mrData.gdl = gdl;

    if (objAlpha < 0xFF)
    {
        mrData.PropType = 5;
        mrData.envcolour.word = objAlpha;
    }
    else
    {
        mrData.PropType = 9;

        if (obj->type == PROPDEF_TINTED_GLASS)
        {
            mrData.envcolour.word = ((struct TintedGlassRecord*)obj)->calculatedopacity << 8;
        }
        else if ((obj->type == PROPDEF_DOOR) && (((struct DoorRecord*)obj)->doorFlags & DOORFLAG_WINDOWED))
        {
            mrData.envcolour.word = ((struct DoorRecord*)obj)->calculatedopacity << 8;
        }
        else
        {
            mrData.envcolour.word = 0;
        }
    }

    temp_v0_4 = objGetShotsTaken(obj);
    phi_a0 = 0xFF - (temp_v0_4 * 0x15);

    if (phi_a0 < 0)
    {
        phi_a0 = 0;
    }

    sp48.r = (s32) (obj->shadecol.rgba[0] * phi_a0) >> 8;
    sp48.g = (s32) (obj->shadecol.rgba[1] * phi_a0) >> 8;
    sp48.b = (s32) (obj->shadecol.rgba[2] * phi_a0) >> 8;
    sp48.a = obj->shadecol.rgba[3] + temp_v0_4 * 0xF;

    if (sp48.a >= 0x100)
    {
        sp48.a = 0xFF;
    }

    lerp_rgba_s32_with_rgba_f32(&sp48, spAC, &spB0);

    mrData.fogcolour.word = (sp48.rgba[0] << 0x18) | (sp48.rgba[1] << 0x10) | (sp48.rgba[2] << 0x08) | (sp48.rgba[3] << 0x00);

    sub_GAME_7F04AC20(prop, &mrData, arg2);

    return mrData.gdl;
}


ModelNode* sub_GAME_7F04B478(ObjectRecord* obj)
{
    ModelFileHeader* header = obj->model->obj;
    ModelNode *node = header->RootNode;

    while (node)
    {
        u32 type = node->Opcode & 0xff;

        switch (type)
        {
            case MODELNODE_OPCODE_DLCOLLISION:
                return node;
            case MODELNODE_OPCODE_LOD:
                modelApplyDistanceRelations(obj->model, node);
                break;
            case MODELNODE_OPCODE_SWITCH:
                modelApplyToggleRelations(obj->model, node);
                break;
            case MODELNODE_OPCODE_HEAD:
                modelApplyHeadRelations(obj->model, node);
                break;
        }

        if (node->Child)
        {
            node = node->Child;
        }
        else
        {
            while (node)
            {
                if (node->Next)
                {
                    node = node->Next;
                    break;
                }

                node = node->Parent;
            }
        }
    }

    return NULL;
}


bool sub_GAME_7F04B590(ModelFileHeader* arg0, ModelNode* arg1)
{
    ModelSkeleton* onescreen = &skeleton_console_one_screen;
    ModelSkeleton* fourscreen = &skeleton_console_four_screen;

    if ((onescreen == arg0->Skeleton))
    {
        if (arg1 == arg0->Switches[0])
        {
            return FALSE;
        }
    }

    if (fourscreen == arg0->Skeleton)
    {
        if ((arg1 == arg0->Switches[0]) || (arg1 == arg0->Switches[1]) || (arg1 == arg0->Switches[2]) || (arg1 == arg0->Switches[3]))
        {
            return FALSE;
        }
    }

    return TRUE;
}


typedef struct Word4 { u32 w0; u32 w1; u32 w2; u32 w3; } Word4;

