
/**
 * Address: 7F0876C4
 */
void bondviewUpdateCameraMatrices(coord3d* cam_pos, coord3d* cam_look_dir, coord3d* cam_up)
{
    Mtx sp108;
    LookAt *lookat;
    Mtxf spC4;
    coord3d clpos;
    coord3d scaledpos;
    f32 scale;
    Mtx *temp_s0;
    Mtxf *projmtx;
    Mtxf sp60;
    s32 j;
    s32 i;

    i = bondviewGetCurrentPlayersRoom();
    bondviewUpdateCurrentRoomPosition(i);

    g_CurrentPlayer->field_5C = dynAllocateMatrix();
    g_CurrentPlayer->field_60 = dynAllocateMatrix();
    g_CurrentPlayer->field_64 = dynAllocateMatrix();
    g_CurrentPlayer->field_68 = dynAllocateMatrix();

    lookat = dynAllocateLights(2);

    scale = D_800364CC;

    scaledpos.x = (cam_pos->x - g_CurrentPlayer->current_model_pos.x) * scale;
    scaledpos.y = (cam_pos->y - g_CurrentPlayer->current_model_pos.y) * scale;
    scaledpos.z = (cam_pos->z - g_CurrentPlayer->current_model_pos.z) * scale;

    clpos.f[0] = scaledpos.f[0] + cam_look_dir->f[0];
    clpos.f[1] = scaledpos.f[1] + cam_look_dir->f[1];
    clpos.f[2] = scaledpos.f[2] + cam_look_dir->f[2];

    matrix_4x4_set_lookat(&spC4,
        scaledpos.x, scaledpos.y, scaledpos.z,
        cam_look_dir->x, cam_look_dir->y, cam_look_dir->z,
        cam_up->x, cam_up->y, cam_up->z);

    guLookAtReflect(&sp108, lookat,
        scaledpos.x, scaledpos.y, scaledpos.z,
        clpos.x, clpos.y, clpos.z,
        cam_up->x, cam_up->y, cam_up->z);

    matrix_4x4_set_lookat((Mtxf*) g_CurrentPlayer->field_64,
        cam_pos->x, cam_pos->y, cam_pos->z,
        cam_look_dir->x, cam_look_dir->y, cam_look_dir->z,
        cam_up->x, cam_up->y, cam_up->z);

    matrix_4x4_set_basis_and_position((Mtxf*) g_CurrentPlayer->field_68,
        cam_pos->x, cam_pos->y, cam_pos->z,
        cam_look_dir->x, cam_look_dir->y, cam_look_dir->z,
        cam_up->x, cam_up->y, cam_up->z);

    temp_s0 = dynAllocateMatrix();

    projmtx = currentPlayerGetProjectionMatrixF();
    matrix_4x4_multiply(projmtx, &spC4, &sp60);

	for (i = 0; i < 4; i++)
    {
		for (j = 0; j < 4; j++)
        {
			if (sp60.m[i][j] > 32000.0f)
            {
				sp60.m[i][j] = 32000.0f;
			}
            else if (sp60.m[i][j] < -32000.0f)
            {
				sp60.m[i][j] = -32000.0f;
			}
		}
	}

    guMtxF2L((f32 (*)[4]) &sp60, temp_s0);
    set_BONDdata_field_10E0((s32) temp_s0);

    scale = bgGetLevelVisibilityScale();

    matrix_scalar_multiply(scale, spC4.m[0]);
    guMtxF2L((f32 (*)[4]) &spC4, (Mtx* ) g_CurrentPlayer->field_5C);
    sub_GAME_7F059334((s32* ) g_CurrentPlayer->field_5C, (s32* ) g_CurrentPlayer->field_60);

    currentPlayerSetMatrix10C8((Mtx* ) g_CurrentPlayer->field_5C);
    currentPlayerSetMatrix10C4((Mtx* ) g_CurrentPlayer->field_60);
    currentPlayerSetMatrix10CC((Mtxf* ) g_CurrentPlayer->field_64);
    currentPlayerSetViewToWorldMtxf((Mtxf* ) g_CurrentPlayer->field_68);

    sub_GAME_7F078464((s32) lookat);
    bondviewUpdateFrustumPlanes();
    store_BONDdata_curpos_to_previous();
}


/**
 * Address: 7F087A08
 */
Gfx *bondviewRenderDebugBondView(Gfx *gdl)
{
    coord3d cam_pos;
    coord3d cam_look;
    coord3d cam_up;
    struct collision434 *collision;
    coord3d shake;
    coord3d vec;
    coord3d zeropos;
    f32 vec_y;
    f32 horizontal_len;
    struct player *player;
    f32 angle;
    f32 vertical_rot;
    f32 ft4;

#if defined(VERSION_EU)
    if (bossGetStageNum() == LEVELID_CUBA)
    {
        if (cur_player_get_screen_setting() == SCREEN_SIZE_CINEMA)
        {
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
        }
        else if (cur_player_get_screen_setting() == SCREEN_SIZE_WIDESCREEN)
        {
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
        }
        else
        {
            gdl = clear_framebuffer_black(gdl);
            gdl = clear_framebuffer_black(gdl);
        }
    }
#endif

    if (g_CurrentPlayer->cameramode == 1) {
        cam_pos.x = g_CurrentPlayer->pos.x;
        cam_pos.y = g_CurrentPlayer->pos.y;
        cam_pos.z = g_CurrentPlayer->pos.z;

        cam_look.x = g_CurrentPlayer->pos2.x - g_CurrentPlayer->pos.x;
        cam_look.y = g_CurrentPlayer->pos2.y - g_CurrentPlayer->pos.y;
        cam_look.z = g_CurrentPlayer->pos2.z - g_CurrentPlayer->pos.z;

        cam_up.x = g_CurrentPlayer->offset.x;
        cam_up.y = g_CurrentPlayer->offset.y;
        cam_up.z = g_CurrentPlayer->offset.z;
    } else {
        collision = &g_CurrentPlayer->field_488;

        shake = ZeroCoordShake;

        if (!g_CurrentPlayer->bonddead) {
            explosionScreenShake(
                &collision->pos,
                &collision->applied_view,
                &shake
            );
        } else {
            viShake(0.0f);
        }

        cam_pos.x = collision->pos.x;
        cam_pos.y = collision->pos.y;
        cam_pos.z = collision->pos.z;

        cam_look.x = collision->applied_view.x;
        cam_look.y = collision->applied_view.y;
        cam_look.z = collision->applied_view.z;

        cam_up.x = collision->applied_view2.x;
        cam_up.y = collision->applied_view2.y;
        cam_up.z = collision->applied_view2.z;
    }

    bondviewUpdateCameraMatrices(&cam_pos, &cam_look, &cam_up);
    sub_GAME_7F068190(&zeropos, &vec);


    vec_y = vec.y;
    horizontal_len = sqrtf((vec.z * vec.z) + (vec.x * vec.x));
    vertical_rot = bondviewGetPlayerPitchRadians();
    ft4 = atan2f(vec_y, horizontal_len) + vertical_rot;

    if (ft4 >= M_PI_F) {
        ft4 -= M_TAU_F;
    }
    g_CurrentPlayer->field_2A08 = ft4;

    angle = atan2f(-vec.x, -vec.z);
    if (angle >= M_PI_F) {
        angle -= M_TAU_F;
    }
    g_CurrentPlayer->field_2A0C = angle;

    return gdl;
}


void bondviewSelectCuff(Model *model, ModelFileHeader *header, s32 switchindex)
{
    s32 pad;
    s32 local;
    ModelNode **switches;
    ModelNode **base;
    ModelNode *node;
    s32 offset;
    s32 *rwdata;
    s32 index;
    s32 visible;
    s32 pad2;

    local = fileGetBondForCurrentFolder();
    switches = header->Switches;
    offset = switchindex << 2;

    if (1);

    // byte-indexed on purpose: offset = switchindex * 4. &switches[i] won't match.
    base = (ModelNode **) (((u8 *) switches) + offset);

    if (base[0] != NULL)
    {
        rwdata = (s32 *) modelGetNodeRwData(model, base[0]);
        *rwdata = g_CurrentPlayer->bondtype == CUFF_BOILER;
        switches = header->Switches;
        base = (ModelNode **) (((u8 *) switches) + offset);
    }

    index = switchindex + 1;

    if (((void *) (index * 0)) != base[1])
    {
        node = switches[index];
        rwdata = (s32 *) modelGetNodeRwData(model, node);
        visible = g_CurrentPlayer->bondtype == CUFF_BROSNAN;
        if (visible == 0)
        {
            visible = g_CurrentPlayer->bondtype == CUFF_DALTON;
            if (visible == 0)
            {
                visible = g_CurrentPlayer->bondtype == CUFF_MOORE;
                if (visible == 0)
                {
                    visible = g_CurrentPlayer->bondtype == CUFF_FOLDER;
                    if (visible != 0)
                    {
                        visible = local != 1;
                    }
                }
            }
        }
        *rwdata = visible;
        switches = header->Switches;
        base = (ModelNode **) (((u8 *) switches) + offset);
    }

    index = switchindex + 2;

    if (base[2] != NULL)
    {
        rwdata = (s32 *) modelGetNodeRwData(model, switches[index]);
        visible = g_CurrentPlayer->bondtype == CUFF_CONNERY;

        if (visible == 0)
        {
            visible = g_CurrentPlayer->bondtype == CUFF_FOLDER;
            if (visible != 0)
            {
                visible = local == 1;
            }
        }

        *rwdata = visible;
        switches = header->Switches;
        base = (ModelNode **) (((u8 *) switches) + offset);
    }

    index = switchindex + 3;

    if (base[3] != NULL)
    {
        rwdata = (s32 *) modelGetNodeRwData(model, switches[index]);
        *rwdata = g_CurrentPlayer->bondtype == CUFF_BLUE;
        switches = header->Switches;
        base = (ModelNode **) (((u8 *) switches) + offset);
    }

    index = (switchindex + 4) ^ (((switchindex + 4) ^ 0) * 0);

    if (base[4])
    {
        rwdata = (s32 *) modelGetNodeRwData(model, switches[index]);
        *rwdata = g_CurrentPlayer->bondtype == CUFF_JUNGLE;
        switches = header->Switches;
        base = (ModelNode **) (((u8 *) switches) + offset);
    }

    index = switchindex + 5;

    if (base[5] != NULL)
    {
        rwdata = (s32 *) modelGetNodeRwData(model, switches[index]);
        *rwdata = g_CurrentPlayer->bondtype == CUFF_SNOW;
    }
}


/**
 * Address: 7F087E74
 */
Gfx *bondviewRenderWatch(Gfx *gdl)
{
    ModelRenderData renderdata;
    Mtxf watchmtx;
    coord3d watchpos;
    f32 t;
    Mtxf *matrices;
    ModelFileHeader *objheader;
    f32 *nodepos;
    union ModelRwData *rwdata;
    Mtx *perspmtx;
    u16 perspNorm;
 
    if (g_CurrentPlayer->watch_animation_state == 0)
    {
        goto end;
    }
 
    if (g_CurrentPlayer->pausing_flag == FALSE)
    {
        goto end;
    }
 
    renderdata = D_8003683C;
    watchpos = ZeroCoordWatchPos;
    objheader = get_ptr_itemheader_in_hand(GUNLEFT);
    nodepos = (f32 *) objheader->Switches[3];
    rwdata = modelGetNodeRwData((Model *) (&g_CurrentPlayer->something_with_watch_object_instance), (ModelNode *) nodepos);
    perspmtx = dynAllocateMatrix();
#if defined(VERSION_EU)
    guPerspective(perspmtx, &perspNorm, g_CurrentPlayer->zoominfovy, 1.4005603f, 10.0f, 300.0f, 1.0f);
#else
    guPerspective(perspmtx, &perspNorm, g_CurrentPlayer->zoominfovy, 1.4545455f, 10.0f, 300.0f, 1.0f);
#endif
 
    gSPMatrix(gdl++, OS_PHYSICAL_TO_K0((u32) perspmtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPPerspNormalize(gdl++, perspNorm);

    // Keep this nested block for matching.
    {
        Mtxf targetmtx;
        coord3d currot;
        coord3d targetrot;
        quatf quat1;
        quatf quat2;
        quatf quat3;
        coord3d targetpos;
        s32 total_seconds;
        s32 seconds;
        s32 total_minutes;
        s32 minutes;
        f32 framesfrac;
        f32 secondsAngle;
        f32 minutesAngle;
        f32 hoursAngle;
        s32 time;
        f32 *nodepos2;
        Mtxf handmtx;
        Mtx *finalmtx;
 
        rwdata->Switch.visible = g_CurrentPlayer->outside_watch_menu;
    
        watchpos.x = (g_CurrentPlayer->field_488.theta_transform.x * (g_CurrentPlayer->headbodyoffset.z + (-12.0f))) + (g_CurrentPlayer->field_488.collision_position.x + (g_CurrentPlayer->headbodyoffset.x * (-g_CurrentPlayer->field_488.theta_transform.z)));
        watchpos.y = g_CurrentPlayer->headbodyoffset.y + g_CurrentPlayer->field_488.collision_position.y;
        watchpos.z = (g_CurrentPlayer->field_488.theta_transform.z * (g_CurrentPlayer->headbodyoffset.z + (-12.0f))) + (g_CurrentPlayer->field_488.collision_position.z + (g_CurrentPlayer->headbodyoffset.x * g_CurrentPlayer->field_488.theta_transform.x));
    
        matrix_4x4_set_position_and_rotation_around_y(watchpos.f, (360.0f - g_CurrentPlayer->vv_theta) * 0.017453292f, &watchmtx);
        matrix_4x4_multiply_homogeneous_in_place(camGetWorldToScreenMtxf(), &watchmtx);
        matrices = dynAllocate(objheader->numMatrices << 6);
        bondviewSelectCuff((Model *) (&g_CurrentPlayer->something_with_watch_object_instance), objheader, 4);
        renderdata.basemtx = &watchmtx;
        renderdata.mtxlist = matrices;
        subcalcmatrices(&renderdata, (Model *) (&g_CurrentPlayer->something_with_watch_object_instance));
        nodepos = (f32 *) objheader->Switches[0]->Data;
        time = watch_time_0;
        t = g_CurrentPlayer->pause_watch_related_adjust / 20.0f;
    
        if (t > 1.0f)
        {
            t = 1.0f;
        }
    
        targetpos.x = matrices->m[3][0] + (((g_CurrentPlayer->field_1D4 - (nodepos[0] * g_CurrentPlayer->watch_scale_destination)) - matrices->m[3][0]) * t);
        targetpos.y = matrices->m[3][1] + (((g_CurrentPlayer->field_1D8 + (nodepos[2] * g_CurrentPlayer->watch_scale_destination)) - matrices->m[3][1]) * t);
        targetpos.z = matrices->m[3][2] + (((g_CurrentPlayer->pause_watch_position - (nodepos[1] * g_CurrentPlayer->watch_scale_destination)) - matrices->m[3][2]) * t);
    
        matrix_4x4_set_basis_and_position_target(&targetmtx, 0.0f, 0.0f, 0.0f, g_CurrentPlayer->field_1E0, g_CurrentPlayer->field_1E4, g_CurrentPlayer->field_1E8, g_CurrentPlayer->field_1EC, g_CurrentPlayer->field_1F0, g_CurrentPlayer->field_1F4);
        matrix_4x4_get_rotation_around_xyz(matrices, &currot);
        matrix_4x4_get_rotation_around_xyz(&targetmtx, &targetrot);
        quaternion_set_rotation_around_xyzf(currot.f, quat1);
        quaternion_set_rotation_around_xyzf(targetrot.f, quat2);
        quaternion_ensure_shortest_path(quat1, quat2);
        quaternion_slerp(quat1, quat2, t, quat3);
        quaternion_to_matrix(quat3, matrices->m);
        matrix_4x4_set_position(&targetpos, matrices);
        matrix_scalar_multiply(g_CurrentPlayer->watch_scale_destination, (f32 *) matrices);
        total_seconds = time / 60;
        seconds = total_seconds % 60;
        total_minutes = total_seconds / 60;
        minutes = total_minutes % 60;
        framesfrac = ((f32) (time % 60)) / 60.0f;
        secondsAngle = ((-(((f32) seconds) + framesfrac)) * M_TAU_F) / 60.0f;
        minutesAngle = ((((-((f32) minutes)) * M_TAU_F) / 60.0f) * 1.0f) + (secondsAngle / 60.0f);
        hoursAngle = ((((-((f32) ((total_seconds / 3600) % 12))) * M_TAU_F) / 12.0f) + (minutesAngle / 12.0f)) + (secondsAngle / 720.0f);
    
        while (secondsAngle < 0.0f)
        {
            secondsAngle += M_TAU_F;
        }
    
        while (minutesAngle < 0.0f)
        {
            minutesAngle += M_TAU_F;
        }
    
        while (hoursAngle < 0.0f)
        {
            hoursAngle += M_TAU_F;
        }
    
        matrix_4x4_set_position_and_rotation_around_y((f32 *) objheader->Switches[0]->Data, hoursAngle, &matrices[1]);
        matrix_4x4_multiply_in_place(matrices, &matrices[1]);
        matrix_4x4_set_position_and_rotation_around_y((f32 *) objheader->Switches[1]->Data, minutesAngle, &matrices[2]);
        matrix_4x4_multiply_in_place(matrices, &matrices[2]);
        matrix_4x4_set_position_and_rotation_around_y((f32 *) objheader->Switches[2]->Data, secondsAngle, &matrices[3]);
        matrix_4x4_multiply_in_place(matrices, &matrices[3]);
        
        renderdata.flags = 3;
        renderdata.zbufferenabled = 0;
        renderdata.gdl = gdl;
        renderdata.PropType = PROP_TYPE_WEAPON;
    
        if ((g_CurrentPlayer->watch_animation_state == 5) || (g_CurrentPlayer->watch_animation_state == 12))
        {
            renderdata.envcolour.word = 0xcd;
        }
        else
        {
            renderdata.envcolour.word = g_CurrentPlayer->tileColor.a | (((g_CurrentPlayer->tileColor.r << 24) | (g_CurrentPlayer->tileColor.g << 16)) | (g_CurrentPlayer->tileColor.b << 8));
        }
    
        subdraw(&renderdata, (Model *) (&g_CurrentPlayer->something_with_watch_object_instance));
        gdl = renderdata.gdl;
        nodepos2 = (f32 *) objheader->Switches[2]->Data;
        finalmtx = dynAllocateMatrix();
        matrix_4x4_set_identity_and_position((coord3d *) nodepos2, &handmtx);
        matrix_4x4_multiply_in_place(matrices, &handmtx);
        matrix_4x4_7F058C64();
        matrix_4x4_f32_to_s32(&handmtx, finalmtx);
        matrix_4x4_7F058C88();
        gdl = draw_watch_current_page(gdl, finalmtx, (g_CurrentPlayer->watch_animation_state == 5) || (g_CurrentPlayer->watch_animation_state == 12));
        matrix_4x4_7F058C64();
        bondviewTransformManyPosToViewMatrix(g_CurrentPlayer->field_23C, objheader->numMatrices);
        matrix_4x4_7F058C88();
    }
 
    end:
    return gdl;
}


/**
 * Address: 7F088618
 *
 * Renders the in-game health and armor gauges.
 * The watch menu gauges are handled by trigger_solo_watch_menu().
 */
Gfx *bondviewRenderGaugeBars(Gfx *gdl)
{
    Mtx *lookatmtx;
    Mtx *orthomtx;
    Mtxf lookatmtxf;

    //Set up armor bars.
    hudMakeDamageSegments(&g_CurrentPlayer->armor_display_values[0].items[0], 0x2e, 1, g_CurrentPlayer->apparentarmour);
    buildGaugeBarDL((Gfx *)&g_CurrentPlayer->watch_body_armor_bar_gdl, OS_PHYSICAL_TO_K0(&g_CurrentPlayer->armor_display_values[0].items[0]), 0x2e);

    // Set up health bars.
    hudMakeDamageSegments(&g_CurrentPlayer->health_display_values[0].items[0], 0x2e, -1, g_CurrentPlayer->apparenthealth);
    buildGaugeBarDL((Gfx *)&g_CurrentPlayer->watch_health_bar_gdl, OS_PHYSICAL_TO_K0(&g_CurrentPlayer->health_display_values[0].items[0]), 0x2e);

    // Create an orthographic render state for the gauge.
    lookatmtx = dynAllocateMatrix();
    orthomtx = dynAllocateMatrix();

    guOrtho(orthomtx, -800.0f * D_800364CC, 800.0f * D_800364CC, -600.0f * D_800364CC, 600.0f * D_800364CC, -100.0f, 1000.0f, 1.0f);

    gSPMatrix(gdl++, osVirtualToPhysical(orthomtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    matrix_4x4_set_lookat_target(
        &lookatmtxf,
        0.0f, 500.0f, 0.0f,
        0.0f, 0.0f,   0.0f,
        0.0f, 0.0f,  -1.0f
    );

    matrix_4x4_f32_to_s32(&lookatmtxf, (Mtxf *)lookatmtx);

    gSPMatrix(gdl++, osVirtualToPhysical(lookatmtx), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

    gDPPipeSync(gdl++);
    gDPSetCycleType(gdl++, G_CYC_1CYCLE);
    gDPSetRenderMode(gdl++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetAlphaCompare(gdl++, G_AC_NONE);
    gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
    gDPSetPrimColor(gdl++, 0, 0, 0xe6, 0xe6, 0xe6, 0x00);
    gSPClearGeometryMode(gdl++, G_CULL_BOTH);

    gSPDisplayList(gdl++, OS_PHYSICAL_TO_K0(&g_CurrentPlayer->watch_body_armor_bar_gdl));
    gSPDisplayList(gdl++, OS_PHYSICAL_TO_K0(&g_CurrentPlayer->watch_health_bar_gdl));

    gSPMatrix(gdl++, osVirtualToPhysical(currentPlayerGetProjectionMatrix()), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    return gdl;
}


void mp_respawn_handler(void) 
{
    coord3d start_pos = ZeroCoordSpawnPos;
    f32 start_look_angle;
    s32 start_stan;
    s32 pad;
    f32 stan_height;
    s32 var_v0;
    s32 var_v1;
    u32 var_v0_2;
    struct SetupIntroEmpty* intro_record;

    intro_record = g_CurrentSetup.intro;

    init_player_BONDdata();
    bondviewPlayerBeginLife();

    g_CurrentPlayer->bonddead = 0;
    g_CurrentPlayer->deathanimfinished = 0;
    g_CurrentPlayer->redbloodfinished = 0;
    g_CurrentPlayer->startnewbonddie = 1;
    g_CurrentPlayer->healthdamagetype = 7;
    g_CurrentPlayer->damagetype = 7;
    g_CurrentPlayer->gunammooff = 0;
    g_CurrentPlayer->gunsightmode = 2;

    hudmsgsSetOn(-1);
    bondviewClearUpperTextDisplayFlag(-1);


    if ((getPlayerCount() >= 2) && (startpadcount > 0))
    {
        var_v1 = bondviewGetRandomSpawnPadIndex();
    }
    else
    {
        var_v1 = 0;
    }

    #ifdef DEBUG
    assert(g_Startpad[var_v1]->stan);
    #endif

    start_pos.x = g_Startpad[var_v1]->pos.x;
    start_pos.z = g_Startpad[var_v1]->pos.z;
    start_stan = g_Startpad[var_v1]->stan;

    stan_height = bondviewYPositionRelated(start_stan, start_pos.x, start_pos.z);

    start_pos.y = g_CurrentPlayer->eyeheight + stan_height;
    g_CurrentPlayer->field_70 = stan_height;

    start_look_angle = randomGetNext() * 2.3283064e-10f * 6.2831855f;

    g_CurrentPlayer->vv_theta = (f32) ((start_look_angle * 360.0f) / 6.2831855f);
    g_CurrentPlayer->stanHeight = stan_height;
#if defined(VERSION_EU)
    g_CurrentPlayer->field_6C = (f32) (stan_height / 0.2004f);
#else
    g_CurrentPlayer->field_6C = (f32) (stan_height / 0.17000002f);
#endif

    change_player_pos_to_target(&g_CurrentPlayer->field_488, &start_pos, start_stan);

    g_CurrentPlayer->field_488.theta_transform.x = -sinf(start_look_angle);
    g_CurrentPlayer->field_488.theta_transform.y = 0.0f;
    g_CurrentPlayer->field_488.theta_transform.z = cosf(start_look_angle);
    g_CurrentPlayer->prop->pos.x = g_CurrentPlayer->bondprevpos.x = start_pos.f[0];
    g_CurrentPlayer->prop->pos.y = g_CurrentPlayer->bondprevpos.y = start_pos.f[1];
    g_CurrentPlayer->prop->pos.z = g_CurrentPlayer->bondprevpos.z = start_pos.f[2];
    g_CurrentPlayer->prop->stan = start_stan;
#if defined(VERSION_EU)
    g_CurrentPlayer->field_3B8.x = (f32) (g_CurrentPlayer->field_488.pos.x / 0.118799984f);
    g_CurrentPlayer->field_3B8.y = (f32) (g_CurrentPlayer->field_488.pos.y / 0.118799984f);
    g_CurrentPlayer->field_3B8.z = (f32) (g_CurrentPlayer->field_488.pos.z / 0.118799984f);
#else
    g_CurrentPlayer->field_3B8.x = (f32) (g_CurrentPlayer->field_488.pos.x / 0.100000024f);
    g_CurrentPlayer->field_3B8.y = (f32) (g_CurrentPlayer->field_488.pos.y / 0.100000024f);
    g_CurrentPlayer->field_3B8.z = (f32) (g_CurrentPlayer->field_488.pos.z / 0.100000024f);
#endif

    bondinvReinitInv();
    var_v0 = 0;

    while (var_v0 != 30)
    {
        g_CurrentPlayer->ammoheldarr[var_v0++] = 0;
    }

    if (intro_record != NULL) 
    {
        while (intro_record->type != 9) // INTROTYPE_END
        { 
            switch (intro_record->type) 
            {
                case 0: // INTROTYPE_SPAWN
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroSpawn));
                    break;
                case 1: // INTROTYPE_ITEM
                    if (check_ramrom_flags() == ((struct SetupIntroAmmo*)intro_record)->is_demo_playback) {
                        if ( ((struct SetupIntroItem*)intro_record)->item_left >= 0) {
                            bondinvAddDoublesInvItem(((struct SetupIntroItem*)intro_record)->item_right, ((struct SetupIntroItem*)intro_record)->item_left);
                        } else {
                            bondinvAddInvItem(((struct SetupIntroItem*)intro_record)->item_right);
                        }
                    }
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroItem));
                    break;
                case 2: // INTROTYPE_AMMO
                    if (check_ramrom_flags() == ((struct SetupIntroAmmo*)intro_record)->is_demo_playback) {
                        give_cur_player_ammo(((struct SetupIntroAmmo*)intro_record)->ammo_type, ((struct SetupIntroAmmo*)intro_record)->ammo_amount);
                    }
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroAmmo));
                    break;
                case 3: // INTROTYPE_SWIRL
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroSwirl));
                    break;
                case 4: // INTROTYPE_ANIM
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroAnim));
                    break;
                case 5: // INTROTYPE_CUFF
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroCuff));
                    break;
                case 6: // INTROTYPE_CAMERA
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroCamera));
                    break;
                default: // INTROTYPE_WATCH, INTROTYPE_CREDITS
                    intro_record = (struct SetupIntroEmpty*)((s32)intro_record + sizeof(struct SetupIntroEmpty));
                    break;
            }
    #ifdef DEBUG
            ossyncprintf("unknown bondstart type %d!\n", var_v0_2);
    #endif
        }
    }

    g_CurrentPlayer->field_78 = 0.0f;
    g_CurrentPlayer->field_7C = -0.0001f;
    g_CurrentPlayer->field_80 = 0.0f;
    currentPlayerStartChrFade(120.0f, 1.0f);
}


/**
 * Address: 7F088CD8
 */
Gfx *bondviewRenderCredits(Gfx *gdl)
{
    s32 frame;
    s32 start;
    s32 x;
    s32 y;
    s32 xpos1;
    s32 xpos2;
    s32 textheight;
    s32 textwidth;
    s32 i;
    s32 end;
    s32 x2;
    s32 entrysize;
    s32 align1;
    s32 align2;
    s16 viewheight;
    char *text;

    if (bossGetStageNum() == LEVELID_CUBA && credits_state == 1 && credits_pointer != NULL)
    {
        xpos1 = 0xdc;
        xpos2 = 0xdc;
        align1 = CREDITS_ALIGN_RIGHT;
        align2 = CREDITS_ALIGN_RIGHT;
        camera_80036438++;
        frame = camera_80036438;
        gdl = microcode_constructor(gdl);
        start = (frame - viGetViewHeight()) / 16;
        end = (frame / 16) + 1;

        if (start < 0)
        {
            start = 0;
        }

        for (i = 0; i < start; i++)
        {
            if (credits_pointer[i].TextId1 == 0 && credits_pointer[i].TextId2 == 0)
            {
                end = i;
                start = i;
                credits_state = 2;
                break;
            }

            if (credits_pointer[i].TextId1 != 0x5011)
            {
                if (credits_pointer[i].Position1 >= 0)
                {
                    xpos1 = credits_pointer[i].Position1;
                }

                if ((s16) credits_pointer[i].Alignment1 >= CREDITS_ALIGN_RIGHT)
                {
                    align1 = (s16) credits_pointer[i].Alignment1;
                }
            }

            if (credits_pointer[i].TextId2 != 0x5011)
            {
                if (credits_pointer[i].Position2 >= 0)
                {
                    xpos2 = credits_pointer[i].Position2;
                }

                if ((s16) credits_pointer[i].Alignment2
                    >= CREDITS_ALIGN_RIGHT)
                {
                    align2 = (s16) credits_pointer[i].Alignment2;
                }
            }
        }

        for (i = start; i < end && (credits_pointer[i].TextId1 || credits_pointer[i].TextId2); i++)
        {
            if ((u32) credits_pointer[i].TextId1 != 0x5011)
            {
                text = langGet(credits_pointer[i].TextId1);

                if (credits_pointer[i].Position1 >= 0)
                {
                    xpos1 = credits_pointer[i].Position1;
                }

                if ((s16) credits_pointer[i].Alignment1 >= CREDITS_ALIGN_RIGHT)
                {
                    align1 = (s16) credits_pointer[i].Alignment1;
                }

                viewheight = viGetViewHeight();
                y = ((viGetViewTop() + (i * 16)) - frame) + viewheight;
                textheight = 0;
                textwidth = 0;

                textMeasure(&textheight, &textwidth, text, ptrFontZurichBoldChars, ptrFontZurichBold, 0);

                entrysize = y + textheight;

                if (align1 == CREDITS_ALIGN_LEFT)
                {
                    x = xpos1 - textwidth;
                    x2 = xpos1;
                }
                else if (align1 == CREDITS_ALIGN_CENTER)
                {
                    x = xpos1 - (textwidth >> 1);
                    x2 = x + textwidth;
                }
                else
                {
                    x = xpos1;
                    x2 = xpos1 + textwidth;
                }

                gdl = microcode_constructor_related_to_menus(gdl, x, y - 1, x2 + 1, entrysize + 1, 0);

                gdl = textRender(gdl, &x, &y, text, ptrFontZurichBoldChars, ptrFontZurichBold, -1, viGetX(), viGetY(), 0, 0);
            }

            if (credits_pointer[i].TextId2 != 0x5011)
            {
                text = langGet(credits_pointer[i].TextId2);

                if (credits_pointer[i].Position2 >= 0)
                {
                    xpos2 = credits_pointer[i].Position2;
                }

                if ((s16) credits_pointer[i].Alignment2 >= CREDITS_ALIGN_RIGHT)
                {
                    align2 = (s16) credits_pointer[i].Alignment2;
                }

                viewheight = viGetViewHeight();
                y = ((viGetViewTop() + (i * 16)) - frame) + viewheight;
                textheight = 0;
                textwidth = 0;

                textMeasure(&textheight, &textwidth, text, ptrFontZurichBoldChars, ptrFontZurichBold, 0);

                entrysize = y + textheight;

                if (align2 == CREDITS_ALIGN_LEFT)
                {
                    x = xpos2 - textwidth;
                    x2 = xpos2;
                }
                else if (align2 == CREDITS_ALIGN_CENTER)
                {
                    x = xpos2 - (textwidth >> 1);
                    x2 = x + textwidth;
                }
                else
                {
                    x = xpos2;
                    x2 = xpos2 + textwidth;
                }

                gdl = microcode_constructor_related_to_menus(gdl, x, y - 1, x2 + 1, entrysize + 1, 0);

                gdl = textRender(gdl, &x, &y, text, ptrFontZurichBoldChars, ptrFontZurichBold, -1, viGetX(), viGetY(), 0, 0);
            }
        }

        gdl = combiner_bayer_lod_perspective(gdl);
    }

    return gdl;
}

