
void modelSetAnimFrame2WithChrStuff(Model *model, f32 framea, f32 frameb, f32 frame2a, f32 frame2b)
{
    Model *modelptr;
    ModelRwData_HeaderRecord *header;
    ModelNode *root;
    ModelNode *node;
    s32 jointnum;
    ModelSkeleton *skeleton;
    f32 scale;
    s32 curframe;
    f32 speed;
    coord3d pos;
    f32 anglecur;
    f32 cosangle;
    s32 vb;
    s32 endframe;
    coord3d pos34;
    s32 forward;
    coord3d pos24;
    f32 angle20;
    s32 flag;
    f32 angledelta;
    f32 sinangle;
    f32 speed2;
    f32 v[3];
    s32 framenum;
    s32 va;
    f32 inv;
    s32 end2;

    modelptr = model;
    root = modelptr->obj->RootNode;
    va = root->Opcode;

    if ((va & 0xff) == 1)
    {
        node = (ModelNode *) root->Data;
        header = (ModelRwData_HeaderRecord *) modelGetNodeRwData(modelptr, root);

        if (header->unk00 == 0)
        {
            jointnum = node->Opcode;
            skeleton = modelptr->obj->Skeleton;
            scale = modelptr->scale * modelptr->anim_translation_scale;
            pos = D_80036254;

            pos34.f[0] = header->unk34.x;
            pos34.f[1] = header->unk34.y;
            pos34.f[2] = header->unk34.z;
            anglecur = header->unk30;
            pos24.f[0] = header->unk24.x;
            pos24.f[1] = header->unk24.y;
            pos24.f[2] = header->unk24.z;
            angle20 = header->unk20;
            flag = header->unk01;

            speed = modelptr->speed;

            if (speed < 0.0f)
            {
                speed = -speed;
            }

            speed2 = modelptr->speed2;

            if (speed2 < 0.0f)
            {
                speed2 = -speed2;
            }

            forward = 0;

            if (framea <= frameb)
            {
                forward = 1;
            }

            if (forward)
            {
                curframe = floorFloatToInt(framea) + 1;
                endframe = floorFloatToInt(frameb);
            }
            else
            {
                curframe = ceilFloatToInt(framea) - 1;
                endframe = ceilFloatToInt(frameb);
            }

            while (1)
            {
                if (forward)
                {
                    if (endframe < curframe)
                    {
                        break;
                    }
                }
                else
                {
                    if (curframe < endframe)
                    {
                        break;
                    }
                }

                framenum = modelConstrainOrWrapAnimFrame(curframe, modelptr->anim, modelptr->endframe);
                modelptr->framea = framenum;

                if (flag)
                {
                    pos34.f[0] = pos24.f[0];
                    pos34.f[1] = pos24.f[1];
                    pos34.f[2] = pos24.f[2];

                    if (header->unk18 == 0.0f)
                    {
                        anglecur = angle20;
                    }
                }
                else
                {
                    angledelta = sub_GAME_7F06D3F4(jointnum, modelptr->gunhand, skeleton, modelptr->anim, framenum, &pos);

                    if (scale != 1.0f)
                    {
                        pos.x *= scale;
                        pos.y *= scale;
                        pos.z *= scale;
                    }

                    if (!forward)
                    {
                        pos.x = -pos.x;
                        pos.z = -pos.z;

                        if (0.0f < angledelta)
                        {
                            angledelta = M_TAU_F - angledelta;
                        }
                    }

                    cosangle = cosf(header->unk14);
                    sinangle = sinf(header->unk14);

                    pos34.f[0] += (pos.x * cosangle) + (pos.z * sinangle);
                    pos34.f[1] = pos.y;
                    pos34.f[2] += (-pos.x * sinangle) + (pos.z * cosangle);

                    if (header->unk18 == 0.0f)
                    {
                        anglecur += angledelta;

                        if (M_TAU_F <= anglecur)
                        {
                            anglecur -= M_TAU_F;
                        }
                    }
                }

                if (forward)
                {
                    curframe += 1;
                }
                else
                {
                    curframe -= 1;
                }

                framenum = modelConstrainOrWrapAnimFrame(curframe, modelptr->anim, modelptr->endframe);
                modelptr->frameb = framenum;

                if (modelptr->frameb != modelptr->framea)
                {
                    angledelta = sub_GAME_7F06D3F4(jointnum, modelptr->gunhand, skeleton, modelptr->anim, framenum, &pos);
                    flag = 1;

                    if (scale != 1.0f)
                    {
                        pos.x *= scale;
                        pos.y *= scale;
                        pos.z *= scale;
                    }

                    if (!forward)
                    {
                        pos.x = -pos.x;
                        pos.z = -pos.z;

                        if (0.0f < angledelta)
                        {
                            angledelta = M_TAU_F - angledelta;
                        }
                    }

                    cosangle = cosf(header->unk30);
                    sinangle = sinf(header->unk30);

                    if (g_ModelAnimMergingEnabled && modelptr->anim2 != NULL)
                    {
                        pos24.f[0] = (pos.z * sinangle) + (pos.x * cosangle);
                        pos24.f[2] = (pos.z * cosangle) + (-pos.x * sinangle);

                        if (0.0f < speed)
                        {
                            f32 t = modelptr->unk84 - (modelptr->playspeed / (speed * modelptr->unk88));

                            if (t < 0.0f)
                            {
                                t = 0.0f;
                            }

                            t = (modelptr->unk84 + t) * 0.5f;

                            v[0] = ((header->unk40.x - header->unk4c.x) * speed2) / speed;
                            v[2] = ((header->unk40.z - header->unk4c.z) * speed2) / speed;

                            pos24.f[0] += (v[0] - pos24.f[0]) * t;
                            pos24.f[2] += (v[2] - pos24.f[2]) * t;
                        }
                        else
                        {
                            pos24.f[0] += (header->unk40.x - header->unk4c.x) * modelptr->unk84;
                            pos24.f[2] += (header->unk40.z - header->unk4c.z) * modelptr->unk84;
                        }

                        pos24.f[0] += pos34.f[0];
                        pos24.f[2] += pos34.f[2];
                        pos24.f[1] = pos.y;
                    }
                    else
                    {
                        pos24.f[0] = (pos34.f[0] + (pos.f[0] * cosangle)) + (pos.f[2] * sinangle);
                        pos24.f[1] = pos.f[1];
                        pos24.f[2] = (pos34.f[2] - (pos.f[0] * sinangle)) + (pos.f[2] * cosangle);
                    }

                    if (0.0f < header->unk5c)
                    {
                        if (0.0f < speed)
                        {
                            inv = 1.0f / speed;

                            if (header->unk5c < inv)
                            {
                                inv = header->unk5c;
                                header->unk5c = 0.0f;
                            }
                            else
                            {
                                header->unk5c -= inv;
                            }

                            angledelta += header->unk58 * inv;

                            if (angledelta < 0.0f)
                            {
                                angledelta += M_TAU_F;
                            }
                            else if (M_TAU_F <= angledelta)
                            {
                                angledelta -= M_TAU_F;
                            }
                        }
                    }

                    if (header->unk18 == 0.0f)
                    {
                        angle20 = anglecur + angledelta;

                        if (M_TAU_F <= angle20)
                        {
                            angle20 -= M_TAU_F;
                        }
                    }
                }
            }

            header->unk34.x = pos34.f[0];
            header->unk34.y = pos34.f[1];
            header->unk34.z = pos34.f[2];
            header->unk30 = anglecur;
            header->unk24.x = pos24.f[0];
            header->unk24.y = pos24.f[1];
            header->unk24.z = pos24.f[2];
            header->unk20 = angle20;

            va = modelptr->framea;
            vb = modelptr->frameb;

            if (vb == va)
            {
                modelptr->unk2c = 0.0f;
                modelptr->animframe1 = va;
            }
            else if (forward)
            {
                modelptr->unk2c = frameb - (f32)endframe;
                modelptr->animframe1 = (f32)va + modelptr->unk2c;
            }
            else
            {
                modelptr->unk2c = (f32)endframe - frameb;
                modelptr->animframe1 = (f32)vb + (1.0f - modelptr->unk2c);
            }

            if (modelptr->anim2 != NULL)
            {
                curframe = floorFloatToInt(frame2a);
                end2 = floorFloatToInt(frame2b);

                if ((forward && (curframe < end2)) || (!forward && (end2 < curframe)))
                {
                    if (header->unk02)
                    {
                        header->unk4c.y = header->unk40.y;
                    }
                    else
                    {
                        header->unk4c.y = header->unk34.y;
                    }

                    modelptr->frame2a = modelConstrainOrWrapAnimFrame(end2, modelptr->anim2, modelptr->unk6c);
                    framenum = modelConstrainOrWrapAnimFrame(end2 + 1, modelptr->anim2, modelptr->unk6c);
                    modelptr->frame2b = framenum;

                    sub_GAME_7F06D3F4(jointnum, modelptr->unk25, skeleton, modelptr->anim2, framenum, &pos);

                    if (scale != 1.0f)
                    {
                        pos.y *= scale;
                    }

                    header->unk40.y = pos.y;
                    header->unk02 = 1;
                }

                if (forward)
                {
                    modelptr->unk5c = frame2b - (f32)end2;
                    modelptr->animframe2 = (f32)modelptr->frame2a + modelptr->unk5c;
                }
                else
                {
                    modelptr->unk5c = 1.0f - (frame2b - (f32)end2);
                    modelptr->animframe2 = (f32)modelptr->frame2b + (1.0f - modelptr->unk5c);
                }
            }
            else
            {
                header->unk02 = 0;
            }
        }
        else
        {
            modelSetAnimFrame2(modelptr, frameb, frame2b);
        }
    }
    else
    {
        modelSetAnimFrame2(modelptr, frameb, frame2b);
    }
}


void modelTickAnim(struct Model *model, s32 numticks, s32 update_chrstuff)
{
    f32 frame;
    f32 frame2;
    f32 animlast;

    frame = model->animframe1;
    frame2 = model->animframe2;

    if (numticks > 0) 
    {
        while (numticks > 0) 
        {
            f32 playspeed;
            f32 speed;
            f32 limit;
            f32 endframe;
            f32 saved_newspeed;
            f32 saved_oldspeed;
            f32 saved_timespeed;
            f32 saved_elapsespeed;
            f32 loopframe;
            
            if (model->unkb0 > 0.0f) 
            {
                model->unkb4 += 1.0f;

                if (model->unkb4 < model->unkb0) 
                {
                    model->playspeed = model->unkac + ((model->animrate - model->unkac) * model->unkb4) / model->unkb0;
                } 
                else 
                {
                    model->unkb0 = 0.0f;
                    model->playspeed = model->animrate;
                }
            }

            playspeed = model->playspeed;

            if (model->unk88 > 0.0f)
            {
                model->unk8c += playspeed;

                if (model->unk8c == 0.0f)
                {
                    model->unk84 = 1.0f;
                    playspeed = model->playspeed;
                } 
                else if (model->unk8c < model->unk88) 
                {
                    model->unk84 = (model->unk88 - model->unk8c) / model->unk88;
                    playspeed = model->playspeed;
                } 
                else 
                {
                    model->unk88 = 0.0f;
                    model->unk84 = 0.0f;
                    model->anim2 = NULL;
                    playspeed = model->playspeed;
                }
            }

            if (model->timespeed > 0.0f) 
            {
                model->elapsespeed += playspeed;

                if (model->elapsespeed < model->timespeed) 
                {
                    model->speed = model->oldspeed
                        + ((model->newspeed - model->oldspeed) * model->elapsespeed)
                        / model->timespeed;
                    playspeed = model->playspeed;
                } 
                else 
                {
                    model->timespeed = 0.0f;
                    playspeed = model->playspeed;
                    model->speed = model->newspeed;
                }
            }

            speed = model->speed;
            frame += playspeed * speed;

            if (model->anim2 != NULL) 
            {
                if (model->unk7c > 0.0f) 
                {
                    model->unk80 += playspeed;

                    if (model->unk80 < model->unk7c) 
                    {
                        model->speed2 = model->unk78 + ((model->unk74 - model->unk78) * model->unk80) / model->unk7c;
                        playspeed = model->playspeed;
                    } 
                    else 
                    {
                        model->unk7c = 0.0f;
                        playspeed = model->playspeed;
                        model->speed2 = model->unk74;
                    }
                }

                if (frame2);

                frame2 += playspeed * model->speed2;
            }

            if (model->animlooping) 
            {
                animlast = model->anim->unk04 - 1;
                endframe = model->endframe;

                if (endframe);

                if (speed >= 0.0f) 
                {
                    limit = animlast;
                    loopframe = model->animloopframe;

                    if (endframe >= 0.0f && endframe < animlast) 
                    {
                        limit = endframe;
                    }
                } 
                else 
                {
                    limit = model->animloopframe;
                    loopframe = animlast;

                    if (endframe >= 0.0f && endframe < animlast) 
                    {
                        loopframe = endframe;
                    }
                }

                if ((speed >= 0.0f && frame >= limit) || (speed < 0.0f && frame <= limit)) 
                {
                    saved_newspeed = model->newspeed;
                    saved_oldspeed = model->oldspeed;
                    saved_timespeed = model->timespeed;
                    saved_elapsespeed = model->elapsespeed;

                    if (update_chrstuff) 
                    {
                        modelSetAnimFrame2WithChrStuff(model, model->animframe1, limit, 0.0f, 0.0f);
                    } 
                    else 
                    {
                        modelSetAnimFrame2(model, limit, 0.0f);
                    }

                    modelSetAnimation(model, model->anim, model->gunhand, loopframe, model->speed, model->animloopmerge);

                    model->animlooping = 1;
                    model->endframe = endframe;
                    model->newspeed = saved_newspeed;
                    model->oldspeed = saved_oldspeed;
                    model->timespeed = saved_timespeed;
                    model->elapsespeed = saved_elapsespeed;

                    frame2 = frame;
                    frame = loopframe + frame - limit;

                    if (model->animflipfunc != 0) 
                    {
                        ((void (*)(void))model->animflipfunc)();
                    }
                }
            }

            numticks--;
        }

        if (update_chrstuff) 
        {
            if (model->anim2 != NULL) 
            {
                modelSetAnimFrame2WithChrStuff(model, model->animframe1, frame, model->animframe2, frame2);
            } 
            else 
            {
                modelSetAnimFrame2WithChrStuff(model, model->animframe1, frame, 0.0f, 0.0f);
            }
        } 
        else 
        {
            if (model->anim2 != NULL) 
            {
                modelSetAnimFrame2(model, frame, frame2);
            }
            else 
            {
                modelSetAnimFrame2(model, frame, 0.0f);
            }
        }
    }
}


/**
 * @brief Model Type 1: 1Cycle No Secondary
 * @param[in,out] renderdata append cycle, CC and RM to display List
 */
void modelApplyRenderModeType1(ModelRenderData *renderdata)
{
    gDPPipeSync(renderdata->gdl++);
    gDPSetCycleType(renderdata->gdl++, G_CYC_1CYCLE);

    if (renderdata->zbufferenabled)
    {
        gDPSetRenderMode(renderdata->gdl++, G_RM_AA_ZB_OPA_SURF2, G_RM_AA_ZB_OPA_SURF);
    }
    else
    {
        gDPSetRenderMode(renderdata->gdl++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    }

    gDPSetCombineMode(renderdata->gdl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
}

/**
 * @brief Model Type 3: GunLighting - Reduced Secondary Commands (guns)
    This Type Uses Vertex Alpha for Secondary Surfaces and uses the FOG Alpha value for applying Fog/"Lighting".
 * @param renderdata
 * @param isPrimary
 */
void modelApplyRenderModeType3(ModelRenderData *renderdata, bool isPrimary)
{
    if (renderdata->PropType == PROP_TYPE_VIEWER+1)
    {
        if (isPrimary)
        {
            u8 r, g, b, a;
            gDPPipeSync(renderdata->gdl++);
            gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);

            r = _SHIFTR(renderdata->fogcolour.word, 24, 8);
            g = _SHIFTR(renderdata->fogcolour.word, 16, 8);
            b = _SHIFTR(renderdata->fogcolour.word, 8, 8);
            a = _SHIFTR(renderdata->fogcolour.word, 0, 8);
            gDPSetFogColor(renderdata->gdl++, r, g, b, a);

            r = _SHIFTR(renderdata->envcolour.word, 24, 8);
            g = _SHIFTR(renderdata->envcolour.word, 16, 8);
            b = _SHIFTR(renderdata->envcolour.word, 8, 8);
            a = 0xFF;
            gDPSetEnvColor(renderdata->gdl++, r, g, b, a);

            gDPSetCombineLERP(renderdata->gdl++, TEXEL0, ENVIRONMENT, SHADE_ALPHA, ENVIRONMENT, TEXEL0, ENVIRONMENT, SHADE, ENVIRONMENT, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED);

            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_OPA_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_OPA_SURF2);
            }
        }
        else
        {
            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_XLU_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
            }
        }
    }
    else if (renderdata->PropType == PROP_TYPE_EXPLOSION+1)
    {
        if (isPrimary)
        {
            u8 r, g, b, a;
            gDPPipeSync(renderdata->gdl++);
            gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);

            r = _SHIFTR(renderdata->fogcolour.word, 24, 8);
            g = _SHIFTR(renderdata->fogcolour.word, 16, 8);
            b = _SHIFTR(renderdata->fogcolour.word, 8, 8);
            a = _SHIFTR(renderdata->fogcolour.word, 0, 8);
            gDPSetFogColor(renderdata->gdl++, r, g, b, a);

            r = _SHIFTR(renderdata->envcolour.word, 24, 8);
            g = _SHIFTR(renderdata->envcolour.word, 16, 8);
            b = _SHIFTR(renderdata->envcolour.word, 8, 8);
            a = _SHIFTR(renderdata->envcolour.word, 0, 8);
            gDPSetEnvColor(renderdata->gdl++, r, g, b, a);

            gDPSetCombineLERP(renderdata->gdl++, TEXEL0, ENVIRONMENT, SHADE_ALPHA, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED);

            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_XLU_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
            }
        }
    }
    else if (renderdata->PropType == PROP_TYPE_SMOKE+1)
    {
        if ((renderdata->envcolour.word & 0xFF) == 0)
        {
            if (isPrimary)
            {
                u8 r = _SHIFTR(renderdata->fogcolour.word, 24, 8);
                u8 g = _SHIFTR(renderdata->fogcolour.word, 16, 8);
                u8 b = _SHIFTR(renderdata->fogcolour.word, 8, 8);
                u8 a = _SHIFTR(renderdata->fogcolour.word, 0, 8);

                gDPPipeSync(renderdata->gdl++);
                gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);
                gDPSetFogColor(renderdata->gdl++, r, g, b, a);
                gDPSetEnvColor(renderdata->gdl++, 0xFF, 0xFF, 0xFF, 0xFF);
                gDPSetPrimColor(renderdata->gdl++, 0, 0, 0, 0, 0, (renderdata->envcolour.word >> 8) & 0xFF);

                gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, PRIMITIVE);

                if (renderdata->zbufferenabled)
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_OPA_SURF2);
                }
                else
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_OPA_SURF2);
                }
            }
            else
            {
                if (renderdata->zbufferenabled)
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_XLU_SURF2);
                }
                else
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
                }
            }
        }
        else
        {
            if (isPrimary)
            {
                u8 r = _SHIFTR(renderdata->fogcolour.word, 24, 8);
                u8 g = _SHIFTR(renderdata->fogcolour.word, 16, 8);
                u8 b = _SHIFTR(renderdata->fogcolour.word, 8, 8);
                u8 a = _SHIFTR(renderdata->fogcolour.word, 0, 8);

                gDPPipeSync(renderdata->gdl++);
                gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);
                gDPSetFogColor(renderdata->gdl++, r, g, b, a);
                gDPSetEnvColor(renderdata->gdl++, 0, 0, 0, renderdata->envcolour.word & 0xFF);

                gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, 1, 0, SHADE, ENVIRONMENT, COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED);

                if (renderdata->zbufferenabled)
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_TEX_EDGE2);
                }
                else
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_TEX_EDGE2);
                }
            }
            else
            {
                gDPSetPrimColor(renderdata->gdl++, 0, 0, 0, 0, 0, (renderdata->envcolour.word >> 8) & 0xFF);
                gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, SHADE, ENVIRONMENT, TEXEL0, 0, COMBINED, 0, SHADE, 0, 1, 0, PRIMITIVE, COMBINED);

                if (renderdata->zbufferenabled)
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_TEX_EDGE2);
                }
                else
                {
                    gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_TEX_EDGE2);
                }
            }
        }
    }
    else if (renderdata->PropType == PROP_TYPE_CHR+1)
    {
        if (isPrimary)
        {
            u8 r = _SHIFTR(renderdata->envcolour.word, 24, 8);
            u8 g = _SHIFTR(renderdata->envcolour.word, 16, 8);
            u8 b = _SHIFTR(renderdata->envcolour.word, 8, 8);
            u8 a = _SHIFTR(renderdata->envcolour.word, 0, 8);

            gDPPipeSync(renderdata->gdl++);
            gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);
            gDPSetFogColor(renderdata->gdl++, r, g, b, a);

            gDPSetCombineMode(renderdata->gdl++, G_CC_TRILERP, G_CC_MODULATEIA2);

            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_OPA_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_OPA_SURF2);
            }
        }
        else
        {
            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_XLU_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
            }
        }
    }
    else if (renderdata->PropType == PROP_TYPE_WEAPON+1)
    {
        u8 r, g, b, a;
        if (isPrimary)
        {
            gDPPipeSync(renderdata->gdl++);
            gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);

            r = _SHIFTR(renderdata->fogcolour.word, 24, 8);
            g = _SHIFTR(renderdata->fogcolour.word, 16, 8);
            b = _SHIFTR(renderdata->fogcolour.word, 8, 8);
            a = _SHIFTR(renderdata->fogcolour.word, 0, 8);
            gDPSetFogColor(renderdata->gdl++, r, g, b, a);

            a = renderdata->envcolour.word & 0xFF;

            if (a < 255)
            {
                gDPSetEnvColor(renderdata->gdl++, 0xFF, 0xFF, 0xFF, a);

                if (renderdata->envcolour.word & 0xFF00)
                {
                    gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, 1, SHADE, ENVIRONMENT, 0, COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, 0);
                }
                else
                {
                    gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, 1, 0, ENVIRONMENT, 0, COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, 0);
                }
            }
            else
            {
                gDPSetCombineMode(renderdata->gdl++, G_CC_TRILERP, G_CC_MODULATEIA2);
            }

            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_XLU_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_FOG_PRIM_A, G_RM_AA_XLU_SURF2);
            }
        }
        else
        {
            a = renderdata->envcolour.word & 0xFF;

            if (a < 255)
            {
                gDPSetCombineLERP(renderdata->gdl++, TEXEL1, TEXEL0, LOD_FRACTION, TEXEL0, TEXEL0, 0, ENVIRONMENT, 0, COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, 0);
            }
            else
            {
                gDPSetCombineMode(renderdata->gdl++, G_CC_TRILERP, G_CC_MODULATEIA2);
            }
        }
    }
    else
    {
        if (isPrimary)
        {
            gDPPipeSync(renderdata->gdl++);
            gDPSetCycleType(renderdata->gdl++, G_CYC_2CYCLE);
            gDPSetCombineMode(renderdata->gdl++, G_CC_TRILERP, G_CC_MODULATEIA2);

            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_PASS, G_RM_AA_ZB_OPA_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_PASS, G_RM_AA_OPA_SURF2);
            }
        }
        else
        {
            if (renderdata->zbufferenabled)
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_PASS, G_RM_AA_ZB_XLU_SURF2);
            }
            else
            {
                gDPSetRenderMode(renderdata->gdl++, G_RM_PASS, G_RM_AA_XLU_SURF2);
            }
        }
    }
}
