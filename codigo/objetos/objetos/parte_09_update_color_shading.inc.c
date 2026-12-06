
	if (var_v1_5 != 0)
	{
		if (isSimOwner)
		{
			update_color_shading(&obj->shadecol, &obj->nextcol);
		}

		prop->flags |= PROPFLAG_ONSCREEN;
		mtxs = dynAllocate(model->obj->numMatrices << 6);
		model->render_pos = (RenderPosView *) mtxs;

		if (obj->type == PROPDEF_DOOR)
		{
			sp39C = (struct DoorRecord *) prop->obj;
			door7F0526EC(sp39C, mtxs);
			matrix_4x4_multiply_homogeneous_in_place(camGetWorldToScreenMtxf(), mtxs);

			if (model->obj->Skeleton == (&skeleton_eyelid_door))
			{
				sp394 = M_TAU_F - ((sp39C->openPosition * M_TAU_F) / 360.0f);
				render_pad388 = &mtxs[1];
				temp_s0_10 = (Mtxf *) model->obj->Switches[1]->Data;
				matrix_4x4_set_rotation_around_x(sp394, render_pad388);
				matrix_4x4_set_position((struct coord3d *) temp_s0_10, render_pad388);
				matrix_4x4_multiply_in_place(mtxs, render_pad388);
				render_pad388 = &mtxs[2];
				temp_s0_10 = (Mtxf *) model->obj->Switches[2]->Data;
				matrix_4x4_set_rotation_around_x(M_TAU_F - sp394, render_pad388);
				matrix_4x4_set_position((struct coord3d *) temp_s0_10, render_pad388);
				matrix_4x4_multiply_in_place(mtxs, render_pad388);
			}
			else if (model->obj->Skeleton == (&skeleton_iris_door))
			{
				sp380 = 0.0f;
				sp384 = (sp39C->openPosition * M_TAU_F) / 360.0f;
				temp_f0_31 = sp39C->maxFrac * 0.3f;
				if (temp_f0_31 < sp39C->openPosition)
				{
					sp380 = (((sp39C->maxFrac * (sp39C->openPosition - temp_f0_31)) / (sp39C->maxFrac - temp_f0_31)) * M_TAU_F) / 360.0f;
					if (isSimOwner)
					{
						if (previousOpenPosition <= temp_f0_31)
						{
							chrobjSndCreatePostEventDefault(sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, METAL_SLIDE_OPEN_SFX, NULL), &prop->pos);
						}
					}
				}
				else if (isSimOwner)
				{
					if (temp_f0_31 < previousOpenPosition)
					{
						chrobjSndCreatePostEventDefault(sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, METAL_SLIDE_CLOSE_SFX, NULL), &prop->pos);
					}
				}

				sp38C = 0;
				do
				{
					temp_v0_32 = sp38C << 1;
					var_v1_5 = temp_v0_32 + 2;
					sp390 = (Mtxf *) model->obj->Switches[temp_v0_32 + 1]->Data;
					matrix_4x4_set_rotation_around_z(sp380, (Mtxf *) ((((u8 *) mtxs) + (temp_v0_32 * (sizeof(Mtxf)))) + (sizeof(Mtxf))));
					matrix_4x4_set_position((struct coord3d *) sp390, (Mtxf *) ((((u8 *) mtxs) + (temp_v0_32 * (sizeof(Mtxf)))) + (sizeof(Mtxf))));
					matrix_4x4_multiply_in_place(mtxs, (Mtxf *) ((((u8 *) mtxs) + (temp_v0_32 * (sizeof(Mtxf)))) + (sizeof(Mtxf))));
					sp390 = (Mtxf *) model->obj->Switches[var_v1_5]->Data;
					matrix_4x4_set_rotation_around_z(sp384, (Mtxf *) (((u8 *) mtxs) + (var_v1_5 << 6)));
					matrix_4x4_set_position((struct coord3d *) sp390, &mtxs[var_v1_5]);
					matrix_4x4_multiply_in_place((Mtxf *) ((((u8 *) mtxs) + (temp_v0_32 * (sizeof(Mtxf)))) + (sizeof(Mtxf))), &mtxs[var_v1_5]);
					sp38C++;
				}

				while (sp38C != 6);
			}
		}
		else
		{
			matrix_4x4_copy(&obj->mtx, &tempMatrix2);
			matrix_4x4_set_position(&obj->runtime_pos, &tempMatrix2);
			matrix_4x4_multiply_homogeneous(camGetWorldToScreenMtxf(), &tempMatrix2, mtxs);

			if (obj->type == PROPDEF_CCTV)
			{
				sp370 = (struct CCTVRecord *) prop->obj;
				angleDelta_7 = sp370->unkC8;
				temp_s0_13 = (struct coord3d *) model->obj->Switches[0]->Data;

				if (angleDelta_7 < 0.0f)
				{
					angleDelta_7 += M_TAU_F;
				}
				else if (angleDelta_7 >= M_TAU_F)
				{
					angleDelta_7 -= M_TAU_F;
				}

				matrix_4x4_set_rotation_around_y(angleDelta_7, &tempMatrix);
				matrix_4x4_multiply(&tempMatrix, &sp370->unk84, &mtxs[1]);
				sp360.f[0] = temp_s0_13->f[0];
				sp360.f[1] = temp_s0_13->f[1];
				sp360.f[2] = temp_s0_13->f[2];
				mtx4TransformVecInPlace(&tempMatrix2, &sp360);
				matrix_4x4_set_position(&sp360, &mtxs[1]);
				matrix_4x4_multiply_homogeneous_in_place(camGetWorldToScreenMtxf(), &mtxs[1]);
			}
			else if (obj->type == PROPDEF_AUTOGUN)
			{
				sp318 = (struct AutogunRecord *) prop->obj;
				sp304 = sp318->unk90 + M_PI_2F;
				sp300 = -sp318->unk9C;

				if (sp304 >= M_TAU_F)
				{
					sp304 -= M_TAU_F;
				}

				temp_s0_13 = model->obj->Switches[1]->Data;
				sp308.f[0] = temp_s0_13->f[0];
				sp308.f[1] = temp_s0_13->f[1];
				sp308.f[2] = temp_s0_13->f[2];

				mtx4TransformVecInPlace(&tempMatrix2, &sp308);
				matrix_4x4_set_rotation_around_y(sp304, &mtxs[1]);
				matrix_4x4_set_position(&sp308, &mtxs[1]);
				matrix_scalar_multiply(sp318->model->scale, mtxs[1].m[0]);
				matrix_4x4_multiply_homogeneous_in_place(camGetWorldToScreenMtxf(), &mtxs[1]);
				temp_s0_13 = (struct coord3d *) model->obj->Switches[2]->Data;
				matrix_4x4_set_rotation_around_z(sp300, &mtxs[2]);
				matrix_4x4_set_position(temp_s0_13, &mtxs[2]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], &mtxs[2]);

				if (model->obj->Switches[3] != NULL)
				{
					sp2FC = modelFindNodeMtx(model, model->obj->Switches[3], 0);
					temp_s0_13 = (struct coord3d *) model->obj->Switches[3]->Data;
					matrix_4x4_set_rotation_around_x(sp318->unkB4, sp2FC);
					matrix_4x4_set_position(temp_s0_13, sp2FC);
					matrix_4x4_multiply_homogeneous_in_place(&mtxs[2], sp2FC);
				}

				if (model->obj->Switches[4] != NULL)
				{
					sp2FC = modelFindNodeMtx(model, model->obj->Switches[4], 0);
					temp_s0_13 = (struct coord3d *) model->obj->Switches[4]->Data;
					matrix_4x4_set_identity_and_position(temp_s0_13, sp2FC);
					matrix_4x4_multiply_homogeneous_in_place(&mtxs[2], sp2FC);
				}

				if (model->obj->Switches[6] != NULL)
				{
					sp2FC = modelFindNodeMtx(model, model->obj->Switches[6], 0);
					temp_s0_13 = (struct coord3d *) model->obj->Switches[6]->Data;
					matrix_4x4_set_rotation_around_x(sp318->unkB4, sp2FC);
					matrix_4x4_set_position(temp_s0_13, sp2FC);
					matrix_4x4_multiply_homogeneous_in_place(&mtxs[2], sp2FC);
				}
			}
			else if (obj->type == PROPDEF_COLLECTABLE)
			{
				Mtxf *temp_a1_4;
				sp2F8 = 1;

				if (sp2F8 < model->obj->numMatrices)
				{
					do
					{
						matrix_4x4_set_identity((Mtxf *) (((u8 *) mtxs) + (sp2F8 * 64)));
						sp2F8++;
					}

					while (sp2F8 < model->obj->numMatrices);
				}
			}
			else if (obj->type == PROPDEF_RACK)
			{
				matrix_4x4_set_identity_and_position(model->obj->Switches[0]->Data, &mtxs[1]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[1]);
				matrix_4x4_set_identity_and_position(model->obj->Switches[1]->Data, &mtxs[2]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[2]);
				matrix_4x4_set_identity_and_position(model->obj->Switches[2]->Data, &mtxs[3]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[3]);
				matrix_4x4_set_identity_and_position(model->obj->Switches[3]->Data, &mtxs[4]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[4]);
			}
			else if (obj->type == PROPDEF_VEHICHLE)
			{
				struct VehichleRecord *vehicle_render = (struct VehichleRecord *) obj;

				var_f0_3 = 0.0f;
				temp_v1_7 = model->obj->Switches;
				sp260 = temp_v1_7[1]->Data;
				sp25C = temp_v1_7[2]->Data;
				sp258 = temp_v1_7[3]->Data;
				sp254 = temp_v1_7[4]->Data;
				temp_v0_25 = temp_v1_7[6]->Data;
				sp250 = (temp_v0_25[4] - temp_v0_25[3]) * model->scale;

				if (isSimOwner)
				{
					var_f0_3 = ((vehicle_render->speed * g_GlobalTimerDelta) * M_TAU_F) / ((sp250 * M_TAU_F) * 0.5f);
					vehicle_render->wheelxrot += var_f0_3;
					while (vehicle_render->wheelxrot >= M_TAU_F)
					{
						vehicle_render->wheelxrot -= M_TAU_F;
					}


					while (vehicle_render->wheelxrot < 0.0f)
					{
						vehicle_render->wheelxrot += M_TAU_F;
					}

				}

				vehicle_render->wheelxrot += var_f0_3;
				while (vehicle_render->wheelxrot >= M_TAU_F)
				{
					vehicle_render->wheelxrot -= M_TAU_F;
				}


				while (vehicle_render->wheelxrot < 0.0f)
				{
					vehicle_render->wheelxrot += M_TAU_F;
				}


				matrix_4x4_set_rotation_around_x(vehicle_render->wheelxrot, &sp2AC);
				if (vehicle_render->speed > 0.0f)
				{
					sp24C = vehicle_render->turnrot60;
					sp250 = (sp258->f[2] - sp260->f[2]) * model->scale;
					if (sp24C < 0.0f)
					{
						sp24C = -sp24C;
					}

					sp248 = sinf(sp24C) * sp250;
					vehicle_render->wheelyrot = atan2f(sp248, (cosf(sp24C) * sp250) - (sp250 - vehicle_render->speed));
					if (vehicle_render->wheelyrot < sp24C)
					{
						vehicle_render->wheelyrot = sp24C;
					}

					if (vehicle_render->turnrot60 > 0.0f)
					{
						vehicle_render->wheelyrot = M_TAU_F - vehicle_render->wheelyrot;
					}
				}

				matrix_4x4_set_rotation_around_y(vehicle_render->wheelyrot, &sp26C);
				matrix_4x4_copy(&sp2AC, &mtxs[3]);
				matrix_4x4_set_position(sp258, &mtxs[3]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[3]);
				matrix_4x4_copy(&sp2AC, &mtxs[4]);
				matrix_4x4_set_position(sp254, &mtxs[4]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[4]);
				matrix_4x4_multiply_homogeneous_in_place(&sp26C, &sp2AC);
				matrix_4x4_copy(&sp2AC, &mtxs[1]);
				matrix_4x4_set_position(sp260, &mtxs[1]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[1]);
				matrix_4x4_copy(&sp2AC, &mtxs[2]);
				matrix_4x4_set_position(sp25C, &mtxs[2]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[2]);
			}
			else if (obj->type == PROPDEF_AIRCRAFT)
			{
				struct AircraftRecord *aircraft_render = (struct AircraftRecord *) obj;

				sp1FC = model->obj->Switches[2]->Data;

				if ((g_ClockTimer > 0) && (isSimOwner))
				{
					aircraft_render->rotoryrot += aircraft_render->rotaryspeed;

					while (aircraft_render->rotoryrot >= M_TAU_F)
					{
						aircraft_render->rotoryrot -= M_TAU_F;
					}

					while (aircraft_render->rotoryrot < 0.0f)
					{
						aircraft_render->rotoryrot += M_TAU_F;
					}
				}

				if (aircraft_render->model->anim != NULL)
				{
					sp1B0 = D_80030B34;
					sp1B0.basemtx = camGetWorldToScreenMtxf();
					sp1B0.mtxlist = &mtxs[0];
					subcalcmatrices(&sp1B0, aircraft_render->model);
				}
				else
				{
					matrix_4x4_copy(&mtxs[0], &mtxs[1]);
				}

				if (aircraft_render->flags & PROPFLAG_INMOTION)
				{
					matrix_4x4_set_rotation_around_z(aircraft_render->rotoryrot, &sp200);
				}
				else
				{
					matrix_4x4_set_rotation_around_y(aircraft_render->rotoryrot, &sp200);
				}

				matrix_4x4_copy(&sp200, &mtxs[2]);
				matrix_4x4_set_position(sp1FC, &mtxs[2]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], &mtxs[2]);

				if (model->obj->Switches[3] != NULL)
				{
					temp_s0_14 = (struct coord3d *) model->obj->Switches[3]->Data;
					temp_s0_21 = modelFindNodeMtx(model, model->obj->Switches[3], 0);
					matrix_4x4_set_rotation_around_x(aircraft_render->rotoryrot, &sp200);
					matrix_4x4_copy(&sp200, temp_s0_21);
					matrix_4x4_set_position(temp_s0_14, temp_s0_21);
					matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], temp_s0_21);
				}

				if (model->obj->Switches[4] != NULL)
				{
					temp_s0_14 = (struct coord3d *) model->obj->Switches[4]->Data;
					temp_s0_21 = modelFindNodeMtx(model, model->obj->Switches[4], 0);
					matrix_4x4_set_identity_and_position(temp_s0_14, temp_s0_21);
					matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], temp_s0_21);
				}
			}
			else if (obj->type == PROPDEF_TANK)
			{
				struct TankRecord *tank_render = (struct TankRecord *) obj;

				temp_v1_7 = model->obj->Switches;
				sp168 = temp_v1_7[1]->Data;
				sp164 = temp_v1_7[3]->Data;
				sp160 = temp_v1_7[4]->Data;
				sp15C = temp_v1_7[2]->Data;
				sp158 = temp_v1_7[6]->Data;
				sp154 = -tank_render->turret_vertical_angle;

				if (sp154 < 0.0f)
				{
					sp154 += M_TAU_F;
				}

				angleDelta_9 = -tank_render->turret_orientation_angle;

				if (angleDelta_9 < 0.0f)
				{
					angleDelta_9 += M_TAU_F;
				}

				matrix_4x4_set_rotation_around_y(angleDelta_9, &mtxs[1]);
				matrix_4x4_set_position(sp168, &mtxs[1]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[0], &mtxs[1]);
				matrix_4x4_set_rotation_around_x(sp154, &mtxs[3]);
				matrix_4x4_set_position(sp164, &mtxs[3]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], &mtxs[3]);
				matrix_4x4_set_rotation_around_y(M_PI_2F, &mtxs[4]);
				matrix_4x4_set_position(sp160, &mtxs[4]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[3], &mtxs[4]);
				matrix_4x4_set_identity_and_position(sp15C, &mtxs[2]);
				matrix_4x4_multiply_homogeneous_in_place(&mtxs[1], &mtxs[2]);
				matrix_4x4_multiply_homogeneous(currentPlayerGetViewToWorldMtxf(), &mtxs[1], &sp16C);
				sub_GAME_7F03F540(sp158, &sp16C, &tank_render->rect, (struct collision_data *) (&tank_render->collision));

				if (model->obj->Switches[7] != NULL)
				{
					modelGetNodeRwData(model, model->obj->Switches[7])->Gunfire.visible = (s16) tank_render->is_firing_tank;
				}

				if (model->obj->Switches[8] != NULL)
				{
					modelGetNodeRwData(model, model->obj->Switches[8])->Switch.visible = 0;
				}
			}
		}

		modelUpdateRelationsQuick(model, model->obj->RootNode);

		prop->zDepth = -((Mtxf *) model->render_pos)[0].m[3][2];

		chrobjWeaponTick(prop);

		{
			struct PropRecord *current = prop->child;
			while (current != NULL)
			{
				sp684 = current->prev;
				sub_GAME_7F0442DC(current);
				current = sp684;
			}

		}
	}
	else
	{
		prop->flags &= ~PROPFLAG_ONSCREEN;
		chrobjWeaponTick(prop);
		{
			struct PropRecord *current = prop->child;
			while (current != NULL)
			{
				sp684 = current->prev;
				sub_GAME_7F04424C(current);
				current = sp684;
			}

		}
	}

	if (obj->runtime_bitflags & RUNTIMEBITFLAG_00000100)
	{
		obj->runtime_bitflags &= ~RUNTIMEBITFLAG_00000100;
		objApplyDamage(obj, (U32_TO_F32(randomGetNext()) * 4.0f) + 2.0f, &prop->pos, 0, (s32) (((u32) (obj->runtime_bitflags & RUNTIMEBITFLAG_OWNER)) >> RUNTIMEBITSHIFT_OWNER));
	}

	if (isSimOwner)
	{
		if (obj->type == PROPDEF_DOOR)
		{
			sub_GAME_7F053A3C((struct DoorRecord *) prop->obj);
		}
		else if ((obj->type == PROPDEF_AUTOGUN) && (lvlGetControlsLockedFlag() == 0))
		{
			struct AutogunRecord *autogun = (struct AutogunRecord *) prop->obj;
			f32 beam_xdiff;
			f32 dist_local;
			struct beam *beam_local;
			f32 beam_ydiff;
			f32 beam_collisionTile;
			u32 beam_pad[2];

			sp13C = 0;
			sp138 = 0;

			if ((autogun->is_active != 0) && (!(obj->flags & PROPFLAG_IS_DRONE_GUN)))
			{
				autogun->unkAC = autogun->unkAC + 1;
				sp13C = (autogun->unkAC & 1) == 0;

				if (model->obj->Switches[5] != 0)
				{
					sp138 = (autogun->unkAC & 1) == 1;
				}

				if (autogun->unkC0 < g_GlobalTimer)
				{
					if ((autogun->unkC4 != NULL) && (sndGetPlayingState(autogun->unkC4) != 0))
					{
						sndDeactivate(autogun->unkC4);
					}

					if ((autogun->unkC8 != NULL) && (sndGetPlayingState(autogun->unkC8) != 0))
					{
						sndDeactivate(autogun->unkC8);
					}

					if (autogun->unkC4 == NULL)
					{
						sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, GUN_B9_CANNON_SHORT_SFX, &autogun->unkC4);
						chrobjSndCreatePostEventDefault(autogun->unkC4, &prop->pos);
					}
					else if (autogun->unkC8 == NULL)
					{
						sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, GUN_B9_CANNON_SHORT_SFX, &autogun->unkC8);
						chrobjSndCreatePostEventDefault(autogun->unkC8, &prop->pos);
					}

					autogun->unkC0 = (s32) (g_GlobalTimer + 2);
				}

				if ((sp13C != 0) || (sp138 != 0))
				{
					sp11C = 1;
					sp10C = NULL;
					sp108 = prop->stan;
					sp104 = (autogun->unkAC & 3) == 0;
					sp100 = getCurrentPlayerProp();
					var_a0_6 = 5;

					if ((model->obj->Switches[7] != 0) && (!(autogun->unkAC & 7)))
					{
						var_a0_6 = 7;
					}

					if ((prop->flags & PROPFLAG_ONSCREEN) && (model->obj->Switches[var_a0_6] != NULL))
					{
						temp_s2_7 = modelFindNodeMtx(model, model->obj->Switches[var_a0_6], 0);
						temp_v1_11 = model->obj->Switches[var_a0_6]->Data;
						sp12C.f[0] = temp_v1_11->f[0];
						sp12C.f[1] = temp_v1_11->f[1];
						sp12C.f[2] = temp_v1_11->f[2];
						matrix_4x4_multiply_homogeneous(currentPlayerGetViewToWorldMtxf(), temp_s2_7, &spB8);
						mtx4TransformVecInPlace(&spB8, &sp12C);
						if (walkTilesBetweenPoints_NoCallback(&sp108, prop->pos.f[0], prop->pos.f[2], sp12C.f[0], sp12C.f[2]) == 0)
						{
							sp12C.f[0] = prop->pos.f[0];
							sp12C.f[1] = prop->pos.f[1];
							sp12C.f[2] = prop->pos.f[2];
						}
					}
					else
					{
						sp12C.f[0] = prop->pos.f[0];
						sp12C.f[1] = prop->pos.f[1];
						sp12C.f[2] = prop->pos.f[2];
					}

					sp120.f[0] = cosf(autogun->unk9C) * sinf(autogun->unk90);
					sp120.f[1] = sinf(autogun->unk9C);
					sp120.f[2] = cosf(autogun->unk9C) * cosf(autogun->unk90);
					sp110.f[0] = sp12C.f[0] + (sp120.f[0] * 65536.0f);
					sp110.f[1] = sp12C.f[1] + (sp120.f[1] * 65536.0f);
					sp110.f[2] = sp12C.f[2] + (sp120.f[2] * 65536.0f);

					stanResetHits();

					if (stanTestLineUnobstructed(&sp108, sp12C.f[0], sp12C.f[2], sp110.f[0], sp110.f[2], 2, 100.0f, 100.0f, 0.0f, 1.0f) == 0)
					{
						chrlvStanLineDirIntersection(&sp12C, &sp120, &sp110);
						sp10C = sp108;
						sp110.f[0] -= 26.0f * sp120.f[0];
						sp110.f[1] -= 26.0f * sp120.f[1];
						sp110.f[2] -= 26.0f * sp120.f[2];
					}

					if (g_GlobalTimer == ((s32) autogun->unkBC))
					{
						beam_xdiff = sp100->pos.f[0] - sp12C.f[0];
						beam_ydiff = sp100->pos.f[1] - sp12C.f[1];
						beam_collisionTile = sp100->pos.f[2] - sp12C.f[2];
						temp_f20_4 = ((beam_xdiff * beam_xdiff) + (beam_ydiff * beam_ydiff)) + (beam_collisionTile * beam_collisionTile);
						beam_xdiff = sp110.f[0] - sp12C.f[0];
						beam_ydiff = sp110.f[1] - sp12C.f[1];
						beam_collisionTile = sp110.f[2] - sp12C.f[2];
						if ((temp_f20_4 <= (((beam_xdiff * beam_xdiff) + (beam_ydiff * beam_ydiff)) + (beam_collisionTile * beam_collisionTile))) && (bondviewGetIfCurrentPlayerDamageShowTime() == 0))
						{
							temp_f0_35 = sqrtf(temp_f20_4);
							var_f2_7 = (0.16f * OBJECT_INTERACTION_TIMER_DELTA) * g_AutogunPendingDamageTick;
							if (temp_f0_35 > 200.0f)
							{
								var_f2_7 *= 200.0f / temp_f0_35;
							}

							autogun->unkD4 += var_f2_7;
							if (autogun->unkD4 >= 1.0f)
							{
								bondviewCallRecordDamageKills((gunItemGetDestructionAmount(14) * 0.125f) * g_AutogunDamageScalar, autogun->unk90, -1, 1);
								autogun->unkD4 = 0.0f;
								if (bondviewGetIfCurrentPlayerDamageShowTime() != 0)
								{
									sp11C = 0;
								}
							}
						}
					}

					if (sp11C != 0)
					{
						if (sp10C != NULL)
						{
							bullet_spark_create(&sp110, 1, 26.0f, (s16) sp10C->room);
						}

						recall_joy2_hits_edit_flag(14, &sp110, -1);
					}
					else
					{
						sp110.f[0] = sp100->pos.f[0];
						sp110.f[1] = sp100->pos.f[1];
						sp110.f[2] = sp100->pos.f[2];
						recall_joy2_hits_edit_detail_edit_flag(14, sp100, -1);
					}

					if (sp104 != 0)
					{
						beam_local = autogun->beam;
						beam_local->from.f[0] = sp12C.f[0];
						beam_local->from.f[1] = sp12C.f[1];
						beam_local->from.f[2] = sp12C.f[2];
						beam_local->dir.f[0] = sp110.f[0] - beam_local->from.f[0];
						beam_local->dir.f[1] = sp110.f[1] - beam_local->from.f[1];
						beam_local->dir.f[2] = sp110.f[2] - beam_local->from.f[2];
						dist_local = sqrtf(((beam_local->dir.f[0] * beam_local->dir.f[0]) + (beam_local->dir.f[1] * beam_local->dir.f[1])) + (beam_local->dir.f[2] * beam_local->dir.f[2]));
						temp_f2_23 = 1.0f / dist_local;
						beam_local->dir.f[0] = (f32) (beam_local->dir.f[0] * temp_f2_23);
						beam_local->dir.f[1] = (f32) (beam_local->dir.f[1] * temp_f2_23);
						beam_local->dir.f[2] = (f32) (beam_local->dir.f[2] * temp_f2_23);

						if (dist_local > 10000.0f)
						{
							dist_local = 10000.0f;
						}

						beam_local->age = 0;
						beam_local->weaponnum = ITEM_FNP90;
						beam_local->maxdist = dist_local;

						if (dist_local < 500.0f)
						{
							dist_local = 500.0f;
						}

						if (beam_local->weaponnum == ITEM_LASER)
						{
							beam_local->speed = 0.25f * dist_local;
							beam_local->mindist = 0.6f * dist_local;

							if (beam_local->mindist > 3000.0f)
							{
								beam_local->mindist = 3000.0f;
							}

							beam_local->dist = ((-0.1f) - (U32_TO_F32(randomGetNext()) * 0.3f)) * dist_local;
						}
						else
						{
							beam_local->speed = 0.2f * dist_local;
							beam_local->mindist = 0.2f * dist_local;

							if (beam_local->mindist > 3000.0f)
							{
								beam_local->mindist = 3000.0f;
							}

							beam_local->dist = ((2.0f * U32_TO_F32(randomGetNext())) - 1.0f) * beam_local->speed;
						}
					}
				}
			}

			if (model->obj->Switches[5] != NULL)
			{
				modelGetNodeRwData(model, model->obj->Switches[5])->Gunfire.visible = (s16) sp13C;
			}

			if (model->obj->Switches[7] != NULL)
			{
				modelGetNodeRwData(model, model->obj->Switches[7])->Gunfire.visible = (s16) sp138;
			}
		}

		objDropRecursively(prop);
	}

	if (tickop == TICKOP_CHANGEDLIST)
	{
		prop->stan = NULL;
	}

	return tickop;
}


/**
 * Address: 7F049B58
 *
 * Draws tracers for characters other than the player, and draws tracers for drone guns as well.
 */
Gfx *weaponRenderTracers(Gfx *gdl)
{
    ChrRecord *chr;
    ChrRecord *chr2;
    PropRecord *prop;
    ObjectRecord *obj;
    s32 playernum;
    s32 type;
    s32 type_viewer;
    s32 obj_type_0d;
    s32 match;
    s32 one;
    s32 type_chr;

    prop = chrpropGetActiveTail();
    if (prop != NULL)
    {
        type_viewer = PROP_TYPE_VIEWER;
        obj_type_0d = 0x0d;
        one = 1;
        type_chr = PROP_TYPE_CHR;

        do
        {
            type = prop->type;
            if (type_chr == type)
            {
                chr = prop->chr;
                gdl = sub_GAME_7F061E18(gdl, &chr->beams[0], one);
                gdl = sub_GAME_7F061E18(gdl, &chr->beams[1], one);
            }
            else if (one == type)
            {
                obj = prop->obj;
                match = obj_type_0d == obj->type;
                if (match)
                {
                    gdl = sub_GAME_7F061E18(gdl, (BeamRecord *)((AutogunRecord *)obj)->beam, one);
                }
            }
            else if (type_viewer == type)
            {
                if (prop->voidp != NULL)
                {
                    playernum = getPlayerPointerIndex(prop);
                    if (get_cur_playernum() != playernum)
                    {
                        chr2 = prop->chr;
                        gdl = sub_GAME_7F061E18(gdl, &chr2->beams[0], one);
                        gdl = sub_GAME_7F061E18(gdl, &chr2->beams[1], one);
                    }
                }
            }
            prop = prop->prev;
        }
        while (prop != NULL);
    }
    return gdl;
}


void save_ptr_monitor_ani_code_to_obj_ani_slot(MonitorRecord *mon, void *image)
{
    mon->cmdlist  = image;
    mon->offset = 0;
}


void monitorSetImageByNum(MonitorRecord *mon, s32 monAnimID)
{
    s32 *image = &monAnim00Bond;
    switch (monAnimID)
    {
         default:
         case 0:
            break;
         case 1:
            image = &monAnim01DesktopsSatellite;
            break;
        case 2:
            image = &monAnim02Astrological;
            break;
        case 3:
            image = &monAnim03ThreeWavePattern;
            break;
        case 4:
            image = &monAnim04WavePattern;
            break;
        case 5:
            image = &monAnim05GreenTextUp;
            break;
        case 6:
            image = &monAnim06RedTextDown;
            break;
        case 7:
            image = &monAnim07GreenTextDown;
            break;
        case 8:
            image = &monAnim08RedBarGraph;
            break;
        case 9:
            image = &monAnim09BlueBarGraph;
            break;
        case 10:
            image = &monAnim0AGreenBarGraph;
            break;
        case 11:
            image = &monAnim0BRadar;
            break;
        case 12:
            image = &monAnim0CSpinningCube;
            break;
        case 13:
            image = &monAnim0DLocWeapArmed;
            break;
        case 14:
            image = &monAnim0ERedTarget;
            break;
        case 15:
            image = &monAnim0FSatelliteTargeting;
            break;
        case 16:
            image = &monAnim10GlobalMap;
            break;
        case 17:
            image = &monAnim11KarlYelling;
            break;
        case 18:
            image = &monAnim12Skateboard;
            break;
        case 19:
            image = &monAnim13PoliceGuy;
            break;
        case 20:
            image = &monAnim14Off;
            break;
        case 21:
            image = &monAnim15RandomSeven;
            break;
        case 22:
            image = &monAnim16RandomFour;
            break;
        case 23:
            image = &monAnim17RandImageEffect;
            break;
        case 24:
            image = &monRandEffectChanceSHUTTLE1;
            break;
        case 25:
            image = &monRandEffectChanceSHUTTLE2;
            break;
        case 26:
            image = &monRandEffectChanceEARTHFULL1;
            break;
        case 27:
            image = &monRandEffectChanceEARTHFULL2;
            break;
        case 28:
            image = &monRandEffectChanceBLUESTARS;
            break;
        case 29:
            image = &monRandEffectChanceGALAXY1;
            break;
        case 30:
            image = &monRandEffectChanceGALAXY2;
            break;
        case 31:
            image = &monRandEffectChanceEARTHTEXT;
            break;
        case 32:
            image = &monRandEffectChanceTARGETEARTH;
            break;
        case 33:
            image = &monRandEffectChanceGALAXY3;
            break;
        case 34:
            image = &monRandChanceScrollOrZoomRandRGBN;
            break;
        case 35:
            image = &monRandChanceScrollOrZoomRed;
            break;
        case 36:
            image = &monRandChanceScrollOrZoomGreen;
            break;
        case 37:
            image = &monRandChanceScrollOrZoomBlue;
            break;
        case 38:
            image = &monRandChanceScrollOrZoom;
            break;
        case 39:
            image = &monAnim27RandomEffectScrollRight;
            break;
        case 40:
            image = &monAnim28RandomEffectScrollUpFast;
            break;
        case 41:
            image = &monAnim29RandomEffectScrollUp;
            break;
        case 42:
            image = &monAnim2ARandEffectScrollZoom1;
            break;
        case 43:
            image = &monAnim2ARandEffectScrollZoom2;
            break;
        case 44:
            image = &monAnim2CRandEffectWaitRoute;
            break;
        case 45:
            image = &monAnim2DRandEffectFlash;
            break;
        case 46:
            image = &monAnim2ERedBrightening;
            break;
        case 47:
            image = &monAnim2FGreenBrightening;
            break;
        case 48:
            image = &monAnim30GreySolid;
            break;
        case 49:
            image = &monAnim31RedSolid;
            break;
        case 50:
            image = &monAnim32GreenSolid;
            break;
        case 51:
            image = &monAnim33BlackSolid;
            break;
    }
    save_ptr_monitor_ani_code_to_obj_ani_slot(mon,  image);
}


void save_img_index_to_obj_ani_slot(MonitorRecord *mon, void *unk88)
{
    mon->tconfig = unk88;
}

