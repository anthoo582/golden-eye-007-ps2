

/**
 * Address: 7F06D2E4
 */
u16 sub_GAME_7F06D2E4(s32 jointnum, s32 flip, ModelSkeleton *skeleton, ModelAnimation *anim, s32 frame, coord16 *out)
{
    u32 scaled;
    s32 base;
    u32 angle_raw;
    u16 angle_ret;

    scaled = ((u32) anim->unk0C) * ((u32) frame);
    
    if (flip)
    {
        base = skeleton->Joints[jointnum].mtxB;
    }
    else
    {
        base = skeleton->Joints[jointnum].mtxA;
    }
    
    out->x = modelAnimReadRootMotionValue(anim, base, scaled);
    out->y = modelAnimReadRootMotionValue(anim, base + 1, scaled);
    out->z = modelAnimReadRootMotionValue(anim, base + 2, scaled);
    angle_raw = modelAnimReadRootMotionValue(anim, base + 3, scaled);
    angle_ret = angle_raw;
    
    if (flip)
    {
        out->x = -out->x;
        
        if (angle_raw != 0)
        {
            angle_ret = 0x10000 - (angle_raw & 0xFFFFFFFFu);
        }
    }
    
    return angle_ret;
}


f32 sub_GAME_7F06D3F4(s32 jointnum, s32 flip, ModelSkeleton *skeleton, ModelAnimation *anim, s32 frame, coord3d *pos)
{
    s16 tmp[3];
    u16 angle;

    angle = sub_GAME_7F06D2E4(jointnum, flip, skeleton, anim, frame, tmp);

    pos->x = (f32)tmp[0];
    pos->y = (f32)tmp[1];
    pos->z = (f32)tmp[2];

    return ((f32)angle * M_TAU_F) / M_U16_MAX_VALUE_F;
}


/**
 * Address: 7F06D490
 */
void sub_GAME_7F06D490(Model *model, ModelNode *modelNode)
{
    union ModelRwData *rw;
    coord3d sp38;
    coord3d sp2c;
    f32 y;

    rw = modelGetNodeRwData(model, modelNode);

    if (rw->Header.unk00 != 0)
    {
        return;
    }

    sp38.x = rw->Header.unk34.x;
    sp38.y = rw->Header.unk34.y;
    sp38.z = rw->Header.unk34.z;
    rw->Header.unk14 = rw->Header.unk30;

    if (model->unk2c != 0.0f)
    {
        if (rw->Header.unk01 != 0)
        {
            interpolate3dVectors(&sp38, &rw->Header.unk24, model->unk2c);

            // Weird do while loop but needed for matching.
            do
            {
                rw->Header.unk14 = sub_GAME_7F06D0CC(rw->Header.unk30, rw->Header.unk20, model->unk2c);
            }
            while (model->unka0 * 0);
        }
    }

    if ((model->anim2 != 0) || (model->unk84 != 0.0f))
    {
        if (rw->Header.unk02 != 0)
        {
            y = rw->Header.unk4c.y;

            if (model->unk5c != 0.0f)
            {
                y += (rw->Header.unk40.y - y) * model->unk5c;
            }

            sp38.y += (y - sp38.y) * model->unk84;
        }
    }

    sp2c.x = sp38.x;
    sp2c.y = sp38.y;
    sp2c.z = sp38.z;

    if (model->unka0 && !((s32 (*)(Model *, coord3d *, coord3d *, f32 *)) model->unka0)(model, &rw->Header.pos, &sp2c, &rw->Header.ground))
    {
        return;
    }

    sp38.x = sp2c.x - sp38.x;
    sp38.z = sp2c.z - sp38.z;

    rw->Header.pos.x = sp2c.x;
    rw->Header.pos.y = ((f32) sp2c.y) + rw->Header.ground;
    rw->Header.pos.z = sp2c.z;

    rw->Header.unk34.x += sp38.x;
    rw->Header.unk34.z += sp38.z;

    if (rw->Header.unk01 != 0)
    {
        rw->Header.unk24.x += sp38.x;
        rw->Header.unk24.z += sp38.z;
    }

    if (rw->Header.unk02 != 0)
    {
        rw->Header.unk4c.x += sp38.x;
        rw->Header.unk4c.z += sp38.z;
        rw->Header.unk40.x += sp38.x;
        rw->Header.unk40.z += sp38.z;
    }
}


void subcalcpos(Model *arg0)
{
    struct ModelNode *root;

#if defined(LEFTOVERDEBUG)
    if (arg0 == NULL)
    {
        osSyncPrintf("subcalcpos: no objanim!\n");
        return_null();
    }

    if (arg0->obj == 0)
    {
        osSyncPrintf("subcalcpos: no objdesc!\n");
        return_null();
    }
#endif

    root = arg0->obj->RootNode;
    if ((root != NULL) && ((root->Opcode & 0xFF) == 1))
    {
        sub_GAME_7F06D490(arg0, root);
    }
}

void process_01_group_heading(ModelRenderData* renderdata, Model* model, ModelNode* node)
{
    union ModelRoData* rodata;
    union ModelRwData* rwdata;
    f32 scale;
    f32* pos;
    f32 unk14;
    Mtxf* var_a3;
    s32 modeltype;
    RenderPosView* renderpos;
    Mtxf sp20;

    rodata = node->Data;
    rwdata = modelGetNodeRwData(model, node);

    scale = model->scale;
    pos = &rwdata->Header.pos.x;
    unk14 = rwdata->Header.unk14;
    modeltype = rodata->Header.MatrixIndex;
    renderpos = &model->render_pos[modeltype];

    if (node->Parent != NULL)
    {
        var_a3 = modelFindNodeMtx(model, node->Parent, 0);
    }
    else
    {
        var_a3 = renderdata->basemtx;
    }

    if (rwdata->Header.unk18 != 0.0f)
    {
        unk14 = sub_GAME_7F06D0CC(unk14, rwdata->Header.unk1c, rwdata->Header.unk18);
    }

    if (var_a3 != NULL)
    {
        matrix_4x4_set_position_and_rotation_around_y(pos, unk14, &sp20);

        if (scale != 1.0f)
        {
            matrix_scalar_multiply_2(scale, sp20.m[0]);
        }

        matrix_4x4_multiply_homogeneous(var_a3, &sp20, &renderpos->pos);
        return;
    }

    matrix_4x4_set_position_and_rotation_around_y(pos, unk14, &renderpos->pos);

    if (scale != 1.0f)
    {
        matrix_scalar_multiply_2(scale, renderpos->pos.m[0]);
    }
}


/**
 * Address: 7F06D8B0
 */
void modelBuildGroupMatrices(Mtxf **parentMtx, Model *model, ModelGroupMtxBuildArg *mgm, coord3d *rot)
{
    u32 flags;
    ModelRoData_GroupRecord *group;
    Mtxf *parent;
    Mtxf *matrix0_mtx;
    Mtxf tmp;
    s32 matrix0;
    s32 matrix1;
    s32 matrix2;
    RenderPosView *render_pos;
    Mtxf *parentNodeMtx;
    f32 *origin;
    s32 has_matrix2;
    quatf q;
    quatf q2;
    Mtxf *dst;
    f32 angle;
    Mtxf **parentMtxPtr;
    
    flags = mgm->flags;
    group = mgm->group;
    matrix0 = group->MatrixID0;
    matrix1 = group->MatrixID1;
    parentMtxPtr = parentMtx;
    origin = group->Origin.f;
    matrix2 = group->MatrixID2;
    render_pos = model->render_pos;
    
    if (((Mtxf *) mgm->parentnode) != NULL)
    {
        parentNodeMtx = modelFindNodeMtx(model, (ModelNode *) ((Mtxf *) mgm->parentnode), 0);
        parent = parentNodeMtx;
    }
    else
    {
        parent = parentMtxPtr[0];
    }
    
    has_matrix2 = flags & MODELGROUP_MTX_HAS_MATRIX2;
    matrix0_mtx = (Mtxf *) mgm->parentnode;
    
    if (parent != NULL)
    {
        matrix_4x4_set_position_and_rotation_around_xyz(&group->Origin, rot, &tmp);

        matrix0_mtx = &render_pos[matrix0].pos;
        matrix_4x4_multiply_homogeneous(parent, &tmp, matrix0_mtx);

        if (g_ModelJointPositionedFunc != NULL)
        {
            g_ModelJointPositionedFunc(matrix0, matrix0_mtx);
        }
    }
    else
    {
        matrix_4x4_set_position_and_rotation_around_xyz(&group->Origin, rot, &render_pos[matrix0].pos);
    }
    
    if (flags & MODELGROUP_MTX_HAS_MATRIX1)
    {
        quaternion_set_rotation_around_xyzf(rot->f, q);
        quaternion_7F05BC68(q, 0.5f, q2);
        
        if (parent != NULL)
        {
            quaternion_to_transform_matrix(origin, q2, tmp.m);
            matrix_4x4_multiply_homogeneous(parent, &tmp, &render_pos[matrix1].pos);
        }
        else
        {
            quaternion_to_transform_matrix(origin, q2, (render_pos + matrix1)->pos.m);
        }
    }

    if (has_matrix2)
    {
        if (parent != NULL)
        {
            dst = &tmp;
        }
        else
        {
            dst = &render_pos[matrix2].pos;
        }
        
        angle = rot->y;
        
        if (angle < M_PI_F)
        {
            angle = angle * 0.5f;
        }
        else
        {
            angle = M_TAU_F - ((M_TAU_F - angle) * 0.5f);
        }
        
        matrix_4x4_set_rotation_around_y(angle, dst);
        
        if (angle >= M_PI_F)
        {
            angle = M_TAU_F - angle;
        }
        if (angle < 0.890118f)
        {
            angle = modelGetBendStretchScale(angle);
        }
        else
        {
            angle = 1.5f;
        }
        
        matrix_column_3_scalar_multiply_2(angle, (f32 *) dst);
        matrix_4x4_set_position(&group->Origin, dst);
        
        if (parent != NULL)
        {
            matrix_4x4_multiply_homogeneous(parent, dst, &render_pos[matrix2].pos);
        }
    }
}


void sub_GAME_7F06DB5C(ModelRenderData *arg0, Model *arg1, ModelNode *arg2, quatf arg3)
{
    s32 spA4;
    ModelRoData_GroupRecord *spA0;
    Mtxf *sp9C;
    s32 _gap98;
    Mtxf sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    RenderPosView *sp48;
    s32 sp44;
    s32 *new_var;
    s32 sp40;
    quatf sp2C;
    Mtxf *sp28;
    f32 sp24;
    s32 _gap20;
    s32 sp1C;

    spA4 = arg2->Opcode;
    spA0 = (ModelRoData_GroupRecord *)arg2->Data;
    sp54 = spA0->MatrixID0;
    sp50 = spA0->MatrixID1;
    sp4C = spA0->MatrixID2;
    new_var = &sp1C;
    sp48 = arg1->render_pos;
    sp1C = (s32)arg2->Parent;

    if (*new_var != 0) {
        sp9C = arg0->basemtx;
        sp9C = modelFindNodeMtx(arg1, (ModelNode *)sp1C, 0);
    } else {
        sp9C = arg0->basemtx;
    }

    if (sp9C != 0) {
        quaternion_to_transform_matrix(&spA0->Origin, arg3, &sp58);
        sp1C = (s32)&sp48[sp54];
        matrix_4x4_multiply_homogeneous(sp9C, &sp58, (Mtxf *)sp1C);
        if (g_ModelJointPositionedFunc != NULL) {
            ((void (*)(s32, s32, s32)) g_ModelJointPositionedFunc)(sp54, sp1C, sp1C);
        }
    } else {
        quaternion_to_transform_matrix(&spA0->Origin, arg3, (Mtxf *)&sp48[sp54]);
    }

    if (spA4 & 0x100) {
        quaternion_7F05BC68(arg3, 0.5f, sp2C);
        if (sp9C != 0) {
            quaternion_to_transform_matrix(&spA0->Origin, sp2C, &sp58);
            matrix_4x4_multiply_homogeneous(sp9C, &sp58, (Mtxf *)&sp48[sp50]);
        } else {
            quaternion_to_transform_matrix(&spA0->Origin, sp2C, (Mtxf *)&sp48[sp50]);
        }
    }

    if (spA4 & 0x200) {
        if (sp9C != 0) {
            sp28 = &sp58;
        } else {
            sp28 = (Mtxf *)&sp48[sp4C];
        }
        sp24 = 2.0f * acosf(*arg3);
        if (sp24 < 3.1415927f) {
            sp24 = sp24 * 0.5f;
        } else {
            sp24 = 6.2831855f - ((6.2831855f - sp24) * 0.5f);
        }
        matrix_4x4_set_rotation_around_y(sp24, sp28);
        if (sp24 >= 3.1415927f) {
            sp24 = 6.2831855f - sp24;
        }
        if (sp24 < 0.890118f) {
            sp24 = modelGetBendStretchScale(sp24);
        } else {
            sp24 = 1.5f;
        }
        matrix_column_3_scalar_multiply_2(sp24, (f32 *)sp28);
        matrix_4x4_set_position(&spA0->Origin, sp28);
        if (sp9C != 0) {
            matrix_4x4_multiply_homogeneous(sp9C, sp28, (Mtxf *)&sp48[sp4C]);
        }
    }
}


/**
 * Address: 7F06DE04
 */
u32 modelAnimReadBitsAsU16Angle(u8 *bitstream, u8 width, u32 bitOffset)
{
    u32 value = 0;
    u32 mask;
    u8 numbitsthisbyte;
    u8 remainingbits;

    remainingbits = width;
    value *= bitOffset / 8;

    if(1);

    remainingbits = width;
    bitstream += bitOffset / 8;
    bitOffset %= 8;
    numbitsthisbyte = 8 - bitOffset;

    while (remainingbits >= numbitsthisbyte)
    {
        remainingbits -= numbitsthisbyte;
        mask = (1 << numbitsthisbyte) - 1;
        value |= ((u16)((*bitstream) & mask)) << remainingbits;
        value &= 0xffff;
        bitstream++;
        numbitsthisbyte = 8;
    }

    if (remainingbits > 0)
    {
        mask = (1 << remainingbits) - 1;
        value |= ((*bitstream) >> (numbitsthisbyte - remainingbits)) & mask;
        value &= 0xffff;
    }

    value <<= 16 - width;

    return value & 0xffff;
}


/**
 * Address: 7F06DEC0
 */
void sub_GAME_7F06DEC0(s32 jointnum, s32 flip, ModelSkeleton *skeleton, ModelAnimation *anim, u8 *bitstream, coord3d *rot)
{
    u32 bitoffset;
    u8 width;
    u16 rotation[3];

    width = anim->unk06;

    // Mirrored joint rotation?
    if (flip)
    {
        bitoffset = skeleton->Joints[jointnum].mtxB * width;
    }
    else
    {
        bitoffset = skeleton->Joints[jointnum].mtxA * width;
    }

    width = anim->unk06;

    rotation[0] = modelAnimReadBitsAsU16Angle(bitstream, width, bitoffset);
    bitoffset += (unsigned long) width;

    rotation[1] = modelAnimReadBitsAsU16Angle(bitstream, width, bitoffset);
    bitoffset += width;

    rotation[2] = modelAnimReadBitsAsU16Angle(bitstream, width, bitoffset);

    rot->x = (rotation[0] * M_TAU_F) / M_U16_MAX_VALUE_F;

    if (flip)
    {
        if (rotation[1] != 0)
        {
            rot->y = ((0x10000 - rotation[1]) * M_TAU_F) / M_U16_MAX_VALUE_F;
        }
        else
        {
            rot->y = 0.0f;
        }

        if (rotation[2] != 0)
        {
            rot->z = ((0x10000 - rotation[2]) * M_TAU_F) / M_U16_MAX_VALUE_F;
        }
        else
        {
            rot->z = 0.0f;
        }
    }
    else
    {
        rot->y = (rotation[1] * M_TAU_F) / M_U16_MAX_VALUE_F;
        rot->z = (rotation[2] * M_TAU_F) / M_U16_MAX_VALUE_F;
    }
}


void process_02_position(ModelRenderData *arg0, Model *model, ModelNode *node)
{
    union
    {
        s32 v;
        long long int force_structure_alignment;
    } jointnum;

    ModelSkeleton *skeleton;
    coord3d rot1;
    coord3d rot2;
    coord3d rot3;
    quatf q1;
    quatf q2;
    quatf result;
    coord3d rot4;
    ModelRoData_GroupRecord *group;

    group = &node->Data->Group;
    jointnum.v = group->JointID;
    skeleton = model->obj->Skeleton;

    rot1 = D_80036094;
    
    sub_GAME_7F06DEC0(jointnum.v, model->gunhand, skeleton, model->anim, model->unk34, &rot1);

    if (model->unk2c != 0.0f)
    {
        rot2 = D_800360A0;
        sub_GAME_7F06DEC0(jointnum.v, model->gunhand, skeleton, model->anim, model->unk38, &rot2);
        sub_GAME_7F06D160(&rot1, &rot2, model->unk2c);
    }

    if (model->unk84 != 0.0f)
    {
        rot3 = D_800360AC;
        sub_GAME_7F06DEC0(jointnum.v, model->unk25, skeleton, model->anim2, model->unk64, &rot3);

        if (model->unk5c != 0.0f)
        {
            rot4 = D_800360B8;
            sub_GAME_7F06DEC0(jointnum.v, model->unk25, skeleton, model->anim2, model->unk68, &rot4);
            sub_GAME_7F06D160(&rot3, &rot4, model->unk5c);
        }

        quaternion_set_rotation_around_xyzf(&rot1, q1);
        quaternion_set_rotation_around_xyzf(&rot3, q2);
        quaternion_ensure_shortest_path(q1, q2);
        quaternion_slerp(q1, q2, model->unk84, result);
        sub_GAME_7F06DB5C(arg0, model, node, result);
    }
    else
    {
        modelBuildGroupMatrices(arg0, model, node, &rot1);
    }
}


/**
 * Address: 7F06E2B8
 */
void sub_GAME_7F06E2B8(ModelRenderData *renderData, Model *model, ModelNode *node, f32 angle)
{
    s32 opcode;
    union ModelRoData *data;
    Mtxf *mtx;
    RenderPosView *render_pos;
    Mtxf localMtx;
    s32 m0;
    s32 m1;
    s32 m2;
    RenderPosView *renderPosBase;
    f32 *origin;
    s32 matrix2Flag;
    Mtxf *localMtxPtr;
    Mtxf *matrixPtr;
    f32 scalar;

    opcode = node->Opcode;
    data = node->Data;
    m0 = data->Group.MatrixID0;
    m1 = data->Group.MatrixID1;
    m2 = data->Group.MatrixID2;
    renderPosBase = model->render_pos;
    render_pos = renderPosBase;

    if (node->Parent != NULL)
    {
        mtx = modelFindNodeMtx(model, ((0, node))->Parent, 0);
    }
    else
    {
        mtx = renderData->basemtx;
    }

    localMtxPtr = &localMtx;

    if (mtx != NULL)
    {
        matrix_4x4_set_position_and_rotation_around_y((f32 *) &data->Group.Origin, angle, localMtxPtr);
        matrix_4x4_multiply_homogeneous(mtx, &localMtx, &render_pos[m0].pos);
    }
    else
    {
        origin = (f32 *) &data->Group.Origin;
        matrix_4x4_set_position_and_rotation_around_y(origin, angle, &render_pos[m0].pos);
    }

    matrix2Flag = 0x200;
    m0 = opcode & matrix2Flag;

    if ((opcode & 0x100) || m0)
    {
        if (matrixPtr);

        if (angle < M_PI_F)
        {
            angle = angle * 0.5f;
        }
        else
        {
            angle = M_TAU_F - ((M_TAU_F - angle) * 0.5f);
        }
    }

    if (opcode & 0x100)
    {
        if (mtx != NULL)
        {
            matrix_4x4_set_position_and_rotation_around_y((f32 *) &data->Group.Origin, angle, &localMtx);
            matrix_4x4_multiply_homogeneous(mtx, localMtxPtr, &render_pos[m1].pos);
        }
        else
        {
            matrix_4x4_set_position_and_rotation_around_y((f32 *) &data->Group.Origin, angle, &render_pos[m1].pos);
        }
    }

    if (m0)
    {
        if (mtx != NULL)
        {
            matrixPtr = &localMtx;
        }
        else
        {
            matrixPtr = &render_pos[m2].pos;
        }

        matrix_4x4_set_rotation_around_y(angle, matrixPtr);

        if (M_PI_F <= angle)
        {
            angle = M_TAU_F - angle;
        }

        if (angle < 0.890118f)
        {
            scalar = modelGetBendStretchScale(angle);
        }
        else
        {
            scalar = 1.5f;
        }

        matrix_column_3_scalar_multiply_2(scalar, (f32 *) matrixPtr);
        matrix_4x4_set_position(&data->Group.Origin, matrixPtr);

        if (mtx != NULL)
        {
            matrix_4x4_multiply_homogeneous(mtx, matrixPtr, &render_pos[m2].pos);
        }
    }
}


// Decodes a packed joint angle from the animation bitstream using either mtxA or mtxB.
f32 sub_GAME_7F06E540(s32 jointIndex, s32 useMtxB, ModelSkeleton *skeleton, ModelAnimation *anim, u8 *bitstream)
{    
    u32 bitOffset;
    u32 raw;
    u8 width;
    f32 angle;

    angle = 0.0f;
    width = anim->unk06;

    if (useMtxB != 0) {
        bitOffset = skeleton->Joints[jointIndex].mtxB * width;
    } else {
        bitOffset = skeleton->Joints[jointIndex].mtxA * width;
    }

    raw = modelAnimReadBitsAsU16Angle(bitstream, width, bitOffset);

    if (useMtxB != 0) {
        if (raw != 0) {
            angle = ((f32)(s32)(0x10000 - raw) * M_TAU_F) / M_U16_MAX_VALUE_F;
        }
    } else {
        angle = ((f32)raw * M_TAU_F) / M_U16_MAX_VALUE_F;
    }

    return angle;
}


void process_03_unknown(ModelRenderData *renderData, Model *model, ModelNode *node)
{    
    ModelSkeleton *skeleton;
    ModelRoData_GroupRecord *rodata;
    s32 jointIndex;
    f32 angle;
    f32 tmp2;
    f32 tmp;

    rodata = &node->Data->Group;
    jointIndex = rodata->JointID;
    skeleton = model->obj->Skeleton;

    angle = sub_GAME_7F06E540(jointIndex, model->gunhand, skeleton, model->anim, (u8 *)model->unk34);

    if (model->unk2c != 0.0f) {
        tmp = sub_GAME_7F06E540(jointIndex, model->gunhand, skeleton, model->anim, (u8 *)model->unk38);
        angle = sub_GAME_7F06D0CC(angle, tmp, model->unk2c);
    }

    if (model->unk84 != 0.0f) {
        tmp = sub_GAME_7F06E540(jointIndex, model->unk25, skeleton, model->anim2, (u8 *)model->unk64);

        if (model->unk5c != 0.0f) {
            tmp2 = sub_GAME_7F06E540(jointIndex, model->unk25, skeleton, model->anim2, (u8 *)model->unk68);
            tmp = sub_GAME_7F06D0CC(tmp, tmp2, model->unk5c);
        }

        angle = sub_GAME_7F06D0CC(angle, tmp, model->unk84);
    }

    sub_GAME_7F06E2B8(renderData, model, node, angle);
}


void process_15_subposition(ModelRenderData* arg0, Model *model, ModelNode *node)
{
    union ModelRoData *rodata = node->Data;
    Mtxf *sp68;
    Mtxf sp28;
    s32 mtxindex = rodata->GroupSimple.Group1;
    RenderPosView *matrices = model->render_pos;

    if (node->Parent)
    {
        sp68 = modelFindNodeMtx(model, node->Parent, 0);
    }
    else
    {
        sp68 = arg0->basemtx;
    }

    if (sp68)
    {
        matrix_4x4_set_identity_and_position(&rodata->GroupSimple.Origin, &sp28);
        matrix_4x4_multiply_homogeneous(sp68, &sp28, &matrices[mtxindex]);
    }
    else
    {
        matrix_4x4_set_identity_and_position(&rodata->GroupSimple.Origin, &matrices[mtxindex]);
    }
}

/*
* Address: 0x7F06E858
*/
void modelUpdateDistanceRelations(Model* model, ModelNode* node)
{
    union ModelRoData *rodata = node->Data;
    union ModelRwData *rwdata = modelGetNodeRwData(model, node);
    Mtxf *mtx = modelFindNodeMtx(model, node, 0);
    f32 distance;

    if (g_ModelDistanceDisabled)
    {
        distance = 0;
    }
    else
    {
        distance = -mtx->m[3][2] * getPlayer_c_lodscalez();

        if (g_ModelDistanceScale != 1)
        {
            distance *= g_ModelDistanceScale;
        }
    }

    if (distance > rodata->LOD.MinDistance * model->scale || rodata->LOD.MinDistance == 0)
    {
        if (distance <= rodata->LOD.MaxDistance * model->scale)
        {
            rwdata->LOD.visible = TRUE;
            node->Child = rodata->LOD.Affects;
            return;
        }
    }

    rwdata->LOD.visible = FALSE;
    node->Child = NULL;
}

/*
* Address: 0x7F06E970
*/
void modelApplyDistanceRelations(Model* model, ModelNode* node)
{
    ModelRoData_LODRecord *rodata = &node->Data->LOD;
    ModelRwData_LODRecord *rwdata = modelGetNodeRwData(model, node);

    if (rwdata->visible)
    {
        node->Child = rodata->Affects;
    }
    else
    {
        node->Child = NULL;
    }
}


void modelApplyToggleRelations(Model* model, ModelNode* node)
{
    ModelRoData_SwitchRecord *rodata = &node->Data->Switch;
    ModelRwData_SwitchRecord *rwdata = modelGetNodeRwData(model, node);

    if (rwdata->visible)
    {
        node->Child = rodata->Controls;
    }
    else
    {
        node->Child = NULL;
    }
}


void modelApplyHeadRelations(Model* model, ModelNode* bodynode)
{
    struct ModelRwData_HeadPlaceholderRecord *rwdata = modelGetNodeRwData(model, bodynode);

    if (rwdata->ModelFileHeader)
    {
        ModelNode *headnode = rwdata->ModelFileHeader->RootNode;

        bodynode->Child = headnode;

        while (headnode)
        {
            headnode->Parent = bodynode;
            headnode = headnode->Next;
        }
    }
}


void modelApplyReorderRelationsByArg(ModelNode *basenode, bool visible)
{
    union ModelRoData *rodata = basenode->Data;
    ModelNode *node1;
    ModelNode *node2;
    ModelNode *loopnode;

    if (visible)
    {
        node1 = rodata->BSP.leftChild;
        node2 = rodata->BSP.rightChild;
    }
    else
    {
        node1 = rodata->BSP.rightChild;
        node2 = rodata->BSP.leftChild;
    }

    if (node1)
    {
        // I think what's happening here is there's two groups of siblings,
        // where node1 and node2 are the head nodes. Either group can be first,
        // and this is ensuring the node1 group is first.
        // Note that node2 might be NULL.

        basenode->Child = node1;
        node1->Prev = NULL;

        // Skip through node1's siblings until node2 is found or the end is
        // reached
        loopnode = node1;

        while (loopnode->Next && loopnode->Next != node2)
        {
            loopnode = loopnode->Next;
        }

        loopnode->Next = node2;

        if (node2)
        {
            // Append node2 and its siblings to node1's siblings
            node2->Prev = loopnode;
            loopnode = node2;

            while (loopnode->Next && loopnode->Next != node1)
            {
                loopnode = loopnode->Next;
            }

            loopnode->Next = NULL;
        }
    }
    else
    {
        basenode->Child = node2;

        if (node2)
        {
            node2->Prev = NULL;
        }
    }
}


void modelApplyReorderRelations(Model* model, ModelNode* node)
{
    union ModelRwData *rwdata = modelGetNodeRwData(model, node);
    modelApplyReorderRelationsByArg(node, rwdata->BSP.visible);
}

