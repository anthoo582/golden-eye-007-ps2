
void modelUpdateReorderRelations(Model *model, ModelNode *node)
{
    union ModelRoData *rodata = node->Data;
    union ModelRwData *rwdata = modelGetNodeRwData(model, node);
    Mtxf *mtx = modelFindNodeMtx(model, node, 0);
    coord3d sp38;
    coord3d sp2c;
    f32 tmp;

    if (rodata->BSP.reserved == 0)
    {
        sp38.x = rodata->BSP.Vector.f[0];
        sp38.y = rodata->BSP.Vector.f[1];
        sp38.z = rodata->BSP.Vector.f[2];
        mtx4RotateVecInPlace(mtx, sp38.f);
    }
    else if (rodata->BSP.reserved == 2)
    {
        sp38.x = mtx->m[1][0] * rodata->BSP.Vector.f[1];
        sp38.y = mtx->m[1][1] * rodata->BSP.Vector.f[1];
        sp38.z = mtx->m[1][2] * rodata->BSP.Vector.f[1];
    }
    else if (rodata->BSP.reserved == 3)
    {
        sp38.x = mtx->m[2][0] * rodata->BSP.Vector.f[2];
        sp38.y = mtx->m[2][1] * rodata->BSP.Vector.f[2];
        sp38.z = mtx->m[2][2] * rodata->BSP.Vector.f[2];
    }
    else if (rodata->BSP.reserved == 1)
    {
        sp38.x = mtx->m[0][0] * rodata->BSP.Vector.f[0];
        sp38.y = mtx->m[0][1] * rodata->BSP.Vector.f[0];
        sp38.z = mtx->m[0][2] * rodata->BSP.Vector.f[0];
    }

    sp2c.x = rodata->BSP.Point.f[0];
    sp2c.y = rodata->BSP.Point.f[1];
    sp2c.z = rodata->BSP.Point.f[2];

    mtx4TransformVecInPlace(mtx, &sp2c);

    tmp = sp38.f[0] * sp2c.f[0] + sp38.f[1] * sp2c.f[1] + sp38.f[2] * sp2c.f[2];

    if (tmp < 0)
    {
        rwdata->BSP.visible = TRUE;
    }
    else
    {
        rwdata->BSP.visible = FALSE;
    }

    modelApplyReorderRelations(model, node);
}


void process_07_unknown(Model *model, ModelNode *node)
{
    union ModelRoData *rodata = node->Data;
    union ModelRwData *rwdata = modelGetNodeRwData(model, node);
    Mtxf *mtx = modelFindNodeMtx(model, node, 0);
    f32 ratio;
    f32 coord_multiplied;
    coord3d coord;
    s32 index1;
    f32 theta;
    s32 index2;
    s32 index3;

    modelGetScaledRootToOriginDir(model, &coord);

    theta = acosf(((coord.x * mtx->m[1][0]) + (coord.y * mtx->m[1][1])) + (coord.z * mtx->m[1][2]));
    ratio = acosf((((coord.x * mtx->m[2][0]) + (coord.y * mtx->m[2][1])) + (coord.z * mtx->m[2][2])) / sinf(theta));
    coord_multiplied = ((coord.x * mtx->m[0][0]) + (coord.y * mtx->m[0][1])) + (coord.z * mtx->m[0][2]);

    if ((coord_multiplied < 0.0f) && (ratio > 0.0f))
    {
        ratio = M_TAU_F - ratio;
    }

    index1 = (theta * 64.0f) / M_TAU_F;

    index2 = (s32) ((ratio * M_U16_MAX_VALUE_F) / M_TAU_F);
    index2 += D_800360C4[index1].unk04;
    index2 = index2 >> D_800360C4[index1].unk0C;

    index3 = index2 + D_800360C4[index1].unk00;

    rwdata->Op07.index = rodata->Op07.Data[index3];
}


void modelUpdateRelationsQuick(Model *model, ModelNode *parent)
{
    ModelNode *node = parent->Child;
    ModelNode **unused_parent;

    while (node)
    {
        s32 type = node->Opcode & 0xff;
        bool dochildren = TRUE;

        switch (type)
        {
            case MODELNODE_OPCODE_HEADER:
            case MODELNODE_OPCODE_GROUP:
            case MODELNODE_OPCODE_OP03:
            case MODELNODE_OPCODE_OP11:
            case MODELNODE_OPCODE_GUNFIRE:
            case MODELNODE_OPCODE_SHADOW:
            case MODELNODE_OPCODE_OP14:
            case MODELNODE_OPCODE_INTERLINK:
            case MODELNODE_OPCODE_OP16:
            case MODELNODE_OPCODE_GROUPSIMPLE:
                dochildren = FALSE;
                break;
            case MODELNODE_OPCODE_LOD:
                modelUpdateDistanceRelations(model, node);
                break;
            case MODELNODE_OPCODE_BSP:
                modelUpdateReorderRelations(model, node);
                break;
            case MODELNODE_OPCODE_OP07:
                process_07_unknown(model, node);
                break;
            case MODELNODE_OPCODE_HEAD:
                modelApplyHeadRelations(model, node);
                break;
            case MODELNODE_OPCODE_DLCOLLISION:
                break;
        }

        if (dochildren && node->Child)
        {
            node = node->Child;
        }
        else
        {
            unused_parent = &parent;
            while (node)
            {
                if (node == parent->Parent)
                {
                    node = NULL;
                    break;
                }

                if (node->Next)
                {
                    node = node->Next;
                    break;
                }

                node = node->Parent;
            }
        }
    }
}


/*
 * Address: 0x7F06EFC4
*/
void modelUpdateNodeRelations(Model *model)
{
    ModelNode *node = model->obj->RootNode;

    while (node)
    {
        u32 type = node->Opcode & 0xff;

        switch (type)
        {
            case MODELNODE_OPCODE_LOD:
                modelUpdateDistanceRelations(model, node);
                break;

            case MODELNODE_OPCODE_BSP:
                modelUpdateReorderRelations(model, node);
                break;

            case MODELNODE_OPCODE_OP07:
                process_07_unknown(model, node);
                break;

            case MODELNODE_OPCODE_SWITCH:
                modelApplyToggleRelations(model, node);
                break;

            case MODELNODE_OPCODE_HEAD:
                modelApplyHeadRelations(model, node);
                break;

            case MODELNODE_OPCODE_HEADER:
            case MODELNODE_OPCODE_DLCOLLISION:
            default:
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
}


void modelUpdateMatrices(ModelRenderData *arg0, Model *model)
{
    ModelNode *node = model->obj->RootNode;

    while (node)
    {
        u32 type = node->Opcode & 0xff;

        switch (type)
        {
            case MODELNODE_OPCODE_HEADER:
                process_01_group_heading(arg0, model, node);
                break;

            case MODELNODE_OPCODE_GROUP:
                process_02_position(arg0, model, node);
                break;

            case MODELNODE_OPCODE_OP03:
                process_03_unknown(arg0, model, node);
                break;

            case MODELNODE_OPCODE_GROUPSIMPLE:
                process_15_subposition(arg0, model, node);
                break;

            case MODELNODE_OPCODE_LOD:
                modelUpdateDistanceRelations(model, node);
                break;

            case MODELNODE_OPCODE_BSP:
                modelUpdateReorderRelations(model, node);
                break;

            case MODELNODE_OPCODE_OP07:
                process_07_unknown(model, node);
                break;

            case MODELNODE_OPCODE_SWITCH:
                modelApplyToggleRelations(model, node);
                break;

            case MODELNODE_OPCODE_HEAD:
                modelApplyHeadRelations(model, node);
                break;

            case MODELNODE_OPCODE_DLCOLLISION:
            default:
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
}


void instcalcmatrices(ModelRenderData* arg0, Model* arg1)
{
#if defined(LEFTOVERDEBUG)
    if (arg1 == NULL)
    {
        osSyncPrintf("instcalcmatrices: no objinst!\n");
        return_null();
    }

    if (arg0->basemtx == NULL)
    {
        osSyncPrintf("instcalcmatrices: no basemtx!\n");
        return_null();
    }

    if (arg0->mtxlist == NULL)
    {
        osSyncPrintf("instcalcmatrices: no mtxlist!\n");
        return_null();
    }
#endif
    arg1->render_pos = (RenderPosView* ) arg0->mtxlist;
    arg0->mtxlist += arg1->obj->numMatrices;
    modelUpdateMatrices((ModelRenderData* ) arg0, arg1);
}


/**
 * Address 0x7F06F2F8 (VERSION_US, VERSION_JP)
 * Address 0x7F06F670 (VERSION_EU)
*/
void subcalcmatrices(ModelRenderData *arg0, struct Model *arg1)
{
#if defined(LEFTOVERDEBUG)
    if (arg1 == NULL)
    {
        osSyncPrintf("subcalcmatrices: no objanim!\n");
        return_null();
    }

    if (arg0->basemtx == NULL)
    {
        osSyncPrintf("subcalcmatrices: no basemtx!\n");
        return_null();
    }

    if (arg0->mtxlist == NULL)
    {
        osSyncPrintf("subcalcmatrices: no mtxlist!\n");
        return_null();
    }
#endif

    if (arg1->anim != NULL)
    {
#if defined(LEFTOVERDEBUG)
        if ((arg1->attachedto != NULL) && (arg1->attachedto_objinst == NULL))
        {
            osSyncPrintf("subcalcmatrices: no attach for objinst!\n");
            return_null();
        }

        if (((s32) arg1->framea < 0) || ((s32) arg1->framea >= (s32) arg1->anim->unk04))
        {
            osSyncPrintf("subcalcmatrices: framea out of range!\n");
            return_null();
        }

        if (((s32) arg1->frameb < 0) || ((s32) arg1->frameb >= (s32) arg1->anim->unk04))
        {
            osSyncPrintf("subcalcmatrices: frameb out of range!\n");
            return_null();
        }

        if ((arg1->unk84 == 0) || ((arg1->unk84 != 0) && (arg1->anim2 != NULL)))
        {
            //
        }
        else
        {
            osSyncPrintf("subcalcmatrices: no anim2!\n");
            return_null();
        }

        if (
            (arg1->anim2 != NULL)
            && (
                (arg1->anim2 == NULL)
                || (arg1->frame2a < 0)
                || ((s32) arg1->frame2a >= (s32) arg1->anim2->unk04)
                )
            )
        {
            osSyncPrintf("subcalcmatrices: frame2a out of range!\n");
            return_null();
        }

        if (
            (arg1->anim2 == NULL)
            || (
                (arg1->anim2 != NULL)
                 && (arg1->frame2b >= 0)
                 && ((s32) arg1->frame2b < (s32) arg1->anim2->unk04)
                )
            )
        {
            //
        }
        else
        {
            osSyncPrintf("subcalcmatrices: frame2b out of range!\n");
            return_null();
        }
#endif

        arg1->unk34 = loadAnimationFrame(arg1->anim, arg1->framea, arg1->obj->Skeleton);

        if (arg1->unk2c != 0.0f)
        {
            arg1->unk38 = loadAnimationFrame(arg1->anim, arg1->frameb, arg1->obj->Skeleton);
        }

        if (arg1->anim2 != NULL)
        {
            arg1->unk64 = loadAnimationFrame(arg1->anim2, arg1->frame2a, arg1->obj->Skeleton);

            if (arg1->unk5c != 0.0f)
            {
                arg1->unk68 = loadAnimationFrame(arg1->anim2, arg1->frame2b, arg1->obj->Skeleton);
            }
        }

        modelResetAnimationsScratchBuffer();
    }

    instcalcmatrices(arg0, arg1);
}

/**
 * Address 0x7F06F5AC.
*/
struct ModelAnimation * objecthandlerGetModelAnim(struct Model* model) {
    return model->anim;
}

s8 objecthandlerGetModelGunhand(Model *model) 
{
    return model->gunhand;
}


/**
 * Address 0x7F06F5BC.
*/
f32 modelGetAnimFrame(Model *model)
{
    return model->animframe1;
}


f32 modelGetAnimEndFrame(Model *model)
{
    f32 end;
    ModelAnimation *modelAnimation;

    end = model->endframe;

    if (end >= 0.0f)
    {
        return end;
    }

    modelAnimation = model->anim;

    if (modelAnimation != NULL)
    {
        return modelAnimation->unk04 - 1;
    }

    return 0.0f;
}


f32 modelGetAnimSpeed(Model *model)
{
    return model->speed;
}


/**
 * Address 0x7F06F618.
 * PD: modelGetAbsAnimSpeed
*/
f32 modelGetAbsAnimSpeed(Model *model)
{
    f32 speed;

    speed = model->speed;

    if (speed < 0.0f)
    {
        speed = -speed;
    }

    return speed;
}

/**
 * Unused Function
 * Unreferenced
*/
f32 modelGetEffectiveAnimSpeed(Model *model) {
    return modelGetAnimSpeed(model) * model->playspeed;
}


s32 modelConstrainOrWrapAnimFrame(s32 frame, ModelAnimation *anim, f32 endframe)
{
    if (frame < 0) {
        if (anim->unk07 & 1) {
            frame = anim->unk04 - ((-frame) % anim->unk04);
        } else {
            frame = 0;
        }
    }
    else if ((0.0f <= endframe) && ((s32)endframe < frame)) {
        frame = ceilFloatToInt(endframe);
    }
    else if (frame >= anim->unk04) {
        if (anim->unk07 & 1) {
            frame %= anim->unk04;
        } else {
            frame = anim->unk04 - 1;
        }
    }
    else {
    }

    return frame;
}


void modelCopyAnimForMerge(Model *model, f32 timemerge)
{
    ModelAnimation *anim;
    ModelNode *root;
    struct modeldata_root *rwdata;
    s32 opcode; 

    if (0.0f < timemerge) {
        anim = model->anim;

        if (anim != NULL) {
            root = model->obj->RootNode;
            opcode = root->Opcode & 0xff;

            model->anim2 = anim;
            model->animframe2 = model->animframe1;
            model->unk5c = model->unk2c;
            model->unk25 = model->gunhand;
            model->frame2a = model->framea;
            model->frame2b = model->frameb;
            model->speed2 = model->speed;
            model->unk74 = model->newspeed;
            model->unk78 = model->oldspeed;
            model->unk7c = model->timespeed;
            model->unk80 = model->elapsespeed;
            model->unk6c = model->endframe;

            if (opcode == MODELNODE_OPCODE_HEADER) {
                rwdata = (struct modeldata_root *)modelGetNodeRwData(model, root);
                rwdata->unk02 = 1;
                rwdata->unk4c.x = rwdata->unk34.x;
                rwdata->unk4c.y = rwdata->unk34.y;
                rwdata->unk4c.z = rwdata->unk34.z;
                rwdata->unk40.x = rwdata->unk24.x;
                rwdata->unk40.y = rwdata->unk24.y;
                rwdata->unk40.z = rwdata->unk24.z;
            }

            return;
        }
    }

    model->anim2 = NULL;
}


void modelSetAnimation2(Model *model, ModelAnimation *anim, s32 flip, f32 frame, f32 speed, f32 arg5)
{
    s32 hadNoAnim = !model->anim;
    s32 padding;
    s32 type;

    if (model->anim2 != NULL) {
        model->unk88 = arg5;
        model->unk8c = 0.0f;
        model->unk84 = 1.0f;
    } else {
        model->unk88 = 0.0f;
        model->unk84 = 0.0f;
    }

    model->anim = anim;
    model->gunhand = flip;
    model->endframe = -1.0f;
    model->speed = speed;
    model->timespeed = 0.0f;

    modelSetAnimFrame(model, frame);

    model->animlooping = 0;

    type = model->obj->RootNode->Opcode & 0xff;

    if (type == MODELNODE_OPCODE_HEADER) {
        ModelRoData_HeaderRecord *rodata = &model->obj->RootNode->Data->Header;
        ModelRwData_HeaderRecord *rwdata = modelGetNodeRwData(model, model->obj->RootNode);
        f32 temp_f14;
        f32 sinAngle;
        f32 scale;
        f32 cosAngle;
        s32 animPart;
        coord3d pos;
        f32 angleDelta;
        coord3d tmppos[2];
        ModelSkeleton *skeleton;

        animPart = rodata->AnimPart;
        skeleton = model->obj->Skeleton;
        scale = model->scale * model->anim_translation_scale;
        pos = D_80036244;

        angleDelta = sub_GAME_7F06D3F4(animPart, model->gunhand, skeleton, model->anim, model->frameb, &pos
        );

        if (scale != 1.0f) {
            pos.f[0] *= scale;
            pos.f[1] *= scale;
            pos.f[2] *= scale;
        }

        cosAngle = cosf(rwdata->unk14);
        sinAngle = sinf(rwdata->unk14);
        scale = model->unk2c;

        if (model->unk2c == 0.0f) {
            rwdata->unk34.x = rwdata->pos.f[0];
            rwdata->unk34.y = rwdata->pos.f[1] - rwdata->ground;
            rwdata->unk34.z = rwdata->pos.f[2];

            rwdata->unk30 = rwdata->unk14;

            tmppos[1].x = rwdata->unk34.f[0] + (pos.f[0] * cosAngle) + (pos.f[2] * sinAngle);
            tmppos[1].y = pos.f[1];
            tmppos[1].z = rwdata->unk34.f[2] - (pos.f[0] * sinAngle) + (pos.f[2] * cosAngle);

            rwdata->unk24.x = tmppos[1].f[0];
            rwdata->unk24.y = tmppos[1].f[1];
            rwdata->unk24.z = tmppos[1].f[2];

            if (rwdata->unk18 == 0.0f) {
                rwdata->unk20 = rwdata->unk30 + angleDelta;

                if (rwdata->unk20 >= M_TAU_F) {
                    rwdata->unk20 -= M_TAU_F;
                }
            }

            rwdata->unk01 = 1;
        } else {
            f32 x;
            f32 y;
            f32 z;

            x = pos.f[0] * cosAngle + pos.f[2] * sinAngle;
            y = pos.f[1];
            z = -pos.f[0] * sinAngle + pos.f[2] * cosAngle;

            tmppos[0].x = rwdata->pos.f[0] + x * (1.0f - model->unk2c);
            tmppos[0].y = y;
            tmppos[0].z = rwdata->pos.f[2] + z * (1.0f - model->unk2c);

            rwdata->unk24.x = tmppos[0].x;
            rwdata->unk24.y = tmppos[0].y;
            rwdata->unk24.z = tmppos[0].z;

            rwdata->unk34.f[0] = rwdata->unk24.f[0] - x;
            rwdata->unk34.f[1] = (rwdata->pos.f[1] - rwdata->ground) - (y - (rwdata->pos.f[1] - rwdata->ground)) * model->unk2c / (1.0f - model->unk2c);
            rwdata->unk34.f[2] = rwdata->unk24.f[2] - z;

            temp_f14 = rwdata->unk14 - angleDelta;

            if (temp_f14 < 0.0f) {
                temp_f14 += M_TAU_F;
            }

            rwdata->unk30 = sub_GAME_7F06D0CC(rwdata->unk14, temp_f14, model->unk2c);

            if (rwdata->unk18 == 0.0f) {
                rwdata->unk20 = rwdata->unk30 + angleDelta;

                if (rwdata->unk20 >= M_TAU_F) {
                    rwdata->unk20 -= M_TAU_F;
                }
            }

            rwdata->unk01 = 1;
        }

        if (hadNoAnim) {
            rwdata->unk34.y = rwdata->unk24.y;
        }
    }
}


void modelSetAnimationWithMerge(Model *model, ModelAnimation *modelAnimation, s32 flip, f32 startframe, f32 speed, f32 timemerge, s32 domerge) {
    if (domerge != 0) {
        modelCopyAnimForMerge(model, timemerge);
    }
    modelSetAnimation2(model, modelAnimation, flip, startframe, speed, timemerge);
}


void modelSetAnimation(Model *model, ModelAnimation *modelAnimation, s32 flip, f32 startframe, f32 speed, f32 merge) {
    modelCopyAnimForMerge(model, merge);
    modelSetAnimation2(model, modelAnimation, flip, startframe, speed, merge);
}


/*
 * Match-only overlay types for sub_GAME_7F06FCFC.
 */
typedef struct ModelCopyHead {
    u32 words[8];      // 0x00-0x1f
} ModelCopyHead;


typedef struct ModelCopyBc {
    u32 words[0x2f];   // 0x00-0xbb
} ModelCopyBc;


/**
 * Unreferenced.
 * 
 * The function copies the Model data through anim_translation_scale (0x00-0xbb),
 * then restores the destination's base/resource fields (0x00-0x1f).
 * Maybe some kind of old/abandoned anim copy function.
 */
void sub_GAME_7F06FCFC(Model *src, Model *dst)
{
    ModelCopyHead tmp;

    tmp = *(ModelCopyHead *)dst;
    *(ModelCopyBc *)dst = *(ModelCopyBc *)src;
    *(ModelCopyHead *)dst = tmp;
}


void modelSetAnimLooping(Model *model, f32 loopframe, f32 loopmerge) {
    model->animlooping = 1;
    model->animloopframe = loopframe;
    model->animloopmerge = loopmerge;
}


void modelSetAnimEndFrame(Model *model, f32 endframe) {
    ModelAnimation *modelAnimation = model->anim;

    if ((modelAnimation != NULL) && (endframe < (modelAnimation->unk04 - 1))) {
        model->endframe = endframe;
    } else {
        model->endframe = -1.0f;
    }
#ifdef DEBUG
    // not too sure why debug wants to call this - must have some significance when most debug has been stripped from this file in XBLA
    modelSetAnimFrame(model, (int)model->animframe1);
#endif
}

void modelSetAnimFlipFunction(Model *model, void *callback) {
    model->animflipfunc = callback;
}


/**
 * Unused Function
*/
void sub_GAME_7F06FE44(Model *model, s32 arg1) {
    model->unk9c = arg1;
}

void modelSetAnimSpeed(Model *model, f32 anim_speed, f32 startframe) {

    if (startframe > 0.0f) {
        model->timespeed = startframe;
        model->newspeed = anim_speed;
        model->elapsespeed = 0.0f;
        model->oldspeed = model->speed;
        return;
    }

    model->speed = anim_speed;
    model->timespeed = 0.0f;
}

/**
 * @param arg0:
 * @param arg1:
 * @param arg2: must be non-zero.
 *
 * Address 0x7F06FE90.
*/
void sub_GAME_7F06FE90(Model *model, f32 arg1, f32 arg2)
{
    f32 temp_f0;
    f32 phi_f2;
    f32 t;

    temp_f0 = model->animframe1;

    if (temp_f0 <= arg1)
    {
        phi_f2 = arg1 - temp_f0;
    }
    else
    {
        phi_f2 = ( (f32)model->anim->unk04 - temp_f0) + arg1;
    }

    t = model->speed + ((2.0f * phi_f2) / arg2);
    modelSetAnimSpeed(model, t, arg2);
}

void modelSetAnimPlaySpeed(Model *model, f32 animation_rate, f32 startframe) {
    if (startframe > 0.0f) {
        model->unkb0 = startframe;
        model->animrate = animation_rate;
        model->unkb4 = 0.0f;
        model->unkac = model->playspeed;
        return;
    }
    model->playspeed = animation_rate;
    model->unkb0 = 0.0f;
}


void sub_GAME_7F06FF5C(Model *model, s32 arg1) {
    model->unka0 = arg1;
}


void modelSetAnimFrame(Model* model, f32 frame)
{
    s32 framea;
    s32 frameb;
    bool forwards;

    framea = floorFloatToInt(frame);

    forwards = (model->speed >= 0);
    frameb = (forwards ? framea + 1 : framea - 1);

    model->framea = modelConstrainOrWrapAnimFrame(framea, model->anim, model->endframe);
    model->frameb = modelConstrainOrWrapAnimFrame(frameb, model->anim, model->endframe);

    if (model->framea == model->frameb)
    {
        model->unk2c = 0.0f;
        model->animframe1 = model->framea;
    }
    else if (forwards)
    {
        f32 tmp = frame - framea;
        model->unk2c = tmp;
        model->animframe1 = model->framea + tmp;
    }
    else
    {
        f32 tmp = 1.0f - (frame - (f32) frameb);
        model->unk2c = tmp;
        model->animframe1 = model->frameb + (1.0f - tmp);
    }
}


void modelSetAnimFrame2(Model* model, f32 frame1, f32 frame2)
{
    s32 framea;
    s32 frameb;
    bool forwards;

    modelSetAnimFrame(model, frame1);

    if (model->anim2 != NULL)
    {
        framea = floorFloatToInt(frame2);

        forwards = (model->speed2 >= 0.0f);
        frameb = forwards ? (framea + 1) : (framea - 1);

        model->frame2a = modelConstrainOrWrapAnimFrame(framea, model->anim2, model->unk6c);
        model->frame2b = modelConstrainOrWrapAnimFrame(frameb, model->anim2, model->unk6c);

        if (model->frame2a == model->frame2b)
        {
            model->unk5c = 0.0f;
            model->animframe2 = model->frame2a;
        }
        else if (forwards != 0)
        {
            f32 tmp = frame2 - framea;
            model->unk5c = tmp;
            model->animframe2 = model->frame2a + tmp;
        }
        else
        {
            f32 tmp = 1.0f - (frame2 - (f32) frameb);
            model->unk5c = tmp;
            model->animframe2 = model->frame2b + (1.0f - tmp);
        }
    }
}


/**
 * Address 0x7F0701D4.
*/
void modelSetAnimMergingEnabled(s32 arg0)
{
    g_ModelAnimMergingEnabled = arg0;
}


/**
 * Address 0x7F0701E0.
*/
u32 modelIsAnimMergingEnabled(void)
{
    return g_ModelAnimMergingEnabled;
}

