		else if ((obj->type == PROPDEF_AUTOGUN) && (!(obj->flags & PROPFLAG_IS_DRONE_GUN)))
		{
			poAGun = (struct AutogunRecord *) prop->obj;
			playerProp2 = getCurrentPlayerProp();
			AutogunSeesPlayer = 0;
			isTracking = 0;
			hasLineOfSight = 0;
			if (obj->flags2 & PROPFLAG_IS_DOUBLE)
			{
				if (obj->flags2 & PROPFLAG2_40000000)
				{
					poAGun->unk98 = poAGun->unk9C;
					poAGun->rot_related = poAGun->unk90;
				}
				else if ((poAGun->unk90 == poAGun->rot_related) && (poAGun->unk9C == poAGun->unk98))
				{
					poAGun->unk98 = (((U32_TO_F32(randomGetNext()) * 39.0f) + 1.0f) * M_TAU_F) / 360.0f; //degtorad 
					poAGun->rot_related = U32_TO_F32(randomGetNext()) * M_TAU_F;
				}

				chrobjCallsApplySpeed(&poAGun->unk90, poAGun->rot_related, &poAGun->unk94, AUTOGUN_YAW_ACCEL_PER_FRAME, AUTOGUN_YAW_ACCEL_PER_FRAME, AUTOGUN_YAW_MAX_SPEED);
				chrobjCallsApplySpeed(&poAGun->unk9C, poAGun->unk98, &poAGun->unkA0, AUTOGUN_PITCH_ACCEL_PER_FRAME, AUTOGUN_PITCH_ACCEL_PER_FRAME, AUTOGUN_PITCH_MAX_SPEED);
			}
			else
			{
				var_f0_2 = playerProp2->pos.f[0] - obj->runtime_pos.f[0];
				playerDirVec.f[1] = (playerProp2->pos.f[1] - obj->runtime_pos.f[1]) - 20.0f;//Aim 20 units below player’s head
				temp_f2_23 = playerProp2->pos.f[2] - obj->runtime_pos.f[2];
				horizontalDistSq = (var_f0_2 * var_f0_2) + (temp_f2_23 * temp_f2_23);
				playerDirVec.f[2] = var_f0_2;
				playerDirVec.f[0] = temp_f2_23;
				horizontalDist = sqrtf(horizontalDistSq);
				distanceToPlayer = horizontalDist;
				if (obj->flags & PROPFLAG_DOOR_TWOWAY)
				{
					horizontalDistSq += playerDirVec.f[1] * playerDirVec.f[1];
					distanceToPlayer = sqrtf(horizontalDistSq);
				}

				sp4A0 = chrlvGetAimLimitAngle(horizontalDistSq);
				sp4D8 = poAGun->rot_related;
				targetPitch = poAGun->unk98;
				if (distanceToPlayer <= poAGun->aimdist)
				{
					if (sp4A0);
					playerYaw = atan2f(playerDirVec.f[2], playerDirVec.f[0]);
					playerPitch = atan2f(playerDirVec.f[1], horizontalDist);
					if ((obj->flags & PROPFLAG_NO_AMMO) || (obj->flags & PROPFLAG_INMOTION))
					{
						AutogunSeesPlayer = 1;
					}
					else
					{
						yawError = playerYaw - poAGun->unk90;
						if (yawError < 0.0f)
						{
							yawError += M_TAU_F;
						}

						if (yawError > M_PI_F)
						{
							yawError -= M_TAU_F;
						}

						var_f2_6 = playerPitch - poAGun->unk9C;
						if (var_f2_6 < 0.0f)
						{
							if (horizontalDist)
							{
								horizontalDist = (horizontalDist) ? (horizontalDist) : (horizontalDist);
							}
						}

						if ((yawError < DegToRad(70)) && (yawError > DegToRad(-70)))
						{
							AutogunSeesPlayer = 1;
						}
					}

					if (AutogunSeesPlayer != 0)
					{
						sp494 = playerYaw - poAGun->rot_related;
						collisionTile = prop->stan;
						if (sp494 < (-M_PI_F))
						{
							sp494 += M_TAU_F;
						}
						else if (sp494 >= M_PI_F)
						{
							sp494 -= M_TAU_F;
						}

						bondviewUpdateGuardTankFlagsRelated(playerProp2, 0);
						if ((((sp494 <= poAGun->unk88) && (poAGun->unk8C <= sp494)) && (stanTestLineUnobstructed(&collisionTile, prop->pos.f[0], prop->pos.f[2], playerProp2->pos.f[0], playerProp2->pos.f[2], 0x1B, prop->pos.f[1], prop->pos.f[1], playerProp2->pos.f[1], playerProp2->pos.f[1]) != 0)) && ((collisionTile) == playerProp2->stan))
						{
							obj->flags |= PROPFLAG_INMOTION;
							hasLineOfSight = 1;
							sp4D8 = playerYaw;
							targetPitch = playerPitch;
						}
						else if ((poAGun->unkB8 >= 0) && ((g_GlobalTimer - AUTOGUN_TRACKING_FRAMES) < poAGun->unkB8)) //cooldown 2 seconds
						{
							sp4D8 = poAGun->unk90;
							targetPitch = poAGun->unk9C;
						}
						else
						{
							AutogunSeesPlayer = 0;
						}

						bondviewUpdateGuardTankFlagsRelated(playerProp2, 1);
					}
				}

				if (AutogunSeesPlayer != 0)
				{
					sp4A0 = chrlvGetAimLimitAngle(horizontalDistSq);
				}

				if (poAGun->is_active != 0)
				{
                    //Sway once every 2 seconds while firing
					sp4D8 += (sp4A0 * 0.8f) * sinf((((f32) (((s32) g_GlobalTimer) % AUTOGUN_TRACKING_FRAMES)) * M_TAU_F) / (f32) AUTOGUN_TRACKING_FRAMES);
					if (sp4D8 < 0.0f)
					{
						sp4D8 += M_TAU_F;
					}

					if (sp4D8 >= M_TAU_F)
					{
						sp4D8 -= M_TAU_F;
					}
				}

				var_f0_2 = sp4D8 - poAGun->rot_related;
				if (var_f0_2 < (-M_PI_F))
				{
					var_f0_2 += M_TAU_F;
				}
				else if (var_f0_2 >= M_PI_F)
				{
					var_f0_2 -= M_TAU_F;
				}

				if (poAGun->unk88 < var_f0_2)
				{
					sp4D8 = poAGun->rot_related + poAGun->unk88;
				}
				else if (var_f0_2 < poAGun->unk8C)
				{
					sp4D8 = poAGun->rot_related + poAGun->unk8C;
				}

				if (sp4D8 < 0.0f)
				{
					sp4D8 += M_TAU_F;
				}

				if (sp4D8 >= M_TAU_F)
				{
					sp4D8 -= M_TAU_F;
				}

				chrobjCallsApplySpeed(&poAGun->unk90, sp4D8, &poAGun->unk94, AUTOGUN_ALERT_ACCEL_PER_FRAME  , AUTOGUN_ALERT_ACCEL_PER_FRAME  , poAGun->speed);
				chrobjCallsApplySpeed(&poAGun->unk9C, targetPitch, &poAGun->unkA0, AUTOGUN_ALERT_ACCEL_PER_FRAME  , AUTOGUN_ALERT_ACCEL_PER_FRAME  , poAGun->speed);
				temp_f12_5 = sp4D8 - poAGun->unk90;
				if (temp_f12_5 < 0.0f)
				{
					temp_f12_5 += M_TAU_F;
				}

				if (temp_f12_5 > M_PI_F)
				{
					temp_f12_5 -= M_TAU_F;
				}

				var_f2_6 = targetPitch - poAGun->unk9C; yawError = targetPitch;
				if (var_f2_6 < 0.0f)
				{
					var_f2_6 += M_TAU_F;
				}

				if (var_f2_6 > M_PI_F)
				{
					var_f2_6 -= M_TAU_F;
				}

				poAGun->is_active = 0;
				if (AutogunSeesPlayer != 0)
				{
					if ((((temp_f12_5 < sp4A0) && ((-sp4A0) < temp_f12_5)) && (var_f2_6 < sp4A0)) && ((-sp4A0) < var_f2_6))
					{
						poAGun->is_active = 1;
						isTracking = 1;
						if (hasLineOfSight != 0)
						{
							poAGun->unkB8 = (s32) g_GlobalTimer;
							poAGun->unkBC = (s32) g_GlobalTimer;
						}
					}
					else
					{
						angleDelta_6 = 2.0f * sp4A0;
						if ((((temp_f12_5 < angleDelta_6) && ((-angleDelta_6) < temp_f12_5)) && (var_f2_6 < angleDelta_6)) && ((-angleDelta_6) < var_f2_6))
						{
							poAGun->is_active = 1;
							isTracking = 1;
							if (hasLineOfSight != 0)
							{
								poAGun->unkB8 = (s32) g_GlobalTimer;
							}
						}
						else if ((poAGun->unkB8 >= 0) && ((g_GlobalTimer - AUTOGUN_TRACKING_FRAMES) < poAGun->unkB8))
						{
							poAGun->is_active = 1;
							isTracking = 1;
						}
					}
				}

				if (isTracking != 0) //firing
				{
					poAGun->unkB0 += AUTOGUN_SPIN_ACCEL_PER_FRAME * g_GlobalTimerDelta;
					if (poAGun->unkB0 > AUTOGUN_SPIN_MAX_SPEED)
					{
						poAGun->unkB0 = AUTOGUN_SPIN_MAX_SPEED;
					}
				}
				else if (poAGun->unkB0 > 0.0f)
				{
					for (var_v0_3 = 0; var_v0_3 < g_ClockTimer; var_v0_3++)
					{
						poAGun->unkB0 *= 0.99f; //barrel loses 45% of its spin per second when idle
					}


					if (poAGun->unkB0 <= 0.0001f)
					{
						poAGun->unkB0 = 0.0f;
					}
				}

				if (poAGun->unkB0 > 0.0f)
				{
					poAGun->unkB4 += poAGun->unkB0 * g_GlobalTimerDelta;
					while (poAGun->unkB4 >= M_TAU_F)
					{
						poAGun->unkB4 -= M_TAU_F;
					}

				}
			}
		}
		else if (obj->type == PROPDEF_VEHICHLE)
		{
			poTruck = (struct VehichleRecord *) obj;
			targetYaw = poTruck->roty;
			waypointPosition = NULL;

			ai((PropDefHeaderRecord *) poTruck, 1);

			if (poTruck->speedtime60 >= 0.0f)
			{
				if (poTruck->speedtime60 <= g_GlobalTimerDelta)
				{
					poTruck->speed = poTruck->speedaim;
				}
				else
				{
					poTruck->speed += ((poTruck->speedaim - poTruck->speed) * g_GlobalTimerDelta) / poTruck->speedtime60;
				}

				poTruck->speedtime60 -= g_GlobalTimerDelta;
			}

			truckShouldPlayEngineSound = 0;

			if (((!(obj->flags2 & PROPFLAG2_00080000)) && (objIsHealthy(obj) != 0)) && ((poTruck->speed > 0.0f) || (poTruck->speedaim > 0.0f)))
			{
				truckShouldPlayEngineSound = sub_GAME_7F053894(&poTruck->runtime_pos, 2000.0f, 3000.0f);
			}

			if (truckShouldPlayEngineSound > 0)
			{
				if (((poTruck->Sound == NULL) || (sndGetPlayingState(poTruck->Sound) == 0)) && (lvlGetControlsLockedFlag() == 0))
				{
					sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, TRUCK_RUN_SFX, &poTruck->Sound);
				}

				if (poTruck->Sound != NULL)
				{
					sndCreatePostEvent(poTruck->Sound, 8, truckShouldPlayEngineSound);
				}
			}
			else if ((poTruck->Sound != NULL) && (sndGetPlayingState(poTruck->Sound) != 0))
			{
				sndDeactivate(poTruck->Sound);
			}

			if (poTruck->path != NULL)
			{
				temp_a1_6 = &poTruck->path->waypoints[poTruck->nextstep];
				currentWaypoint = &g_CurrentSetup.pathwaypoints[*temp_a1_6];
				waypointPosition = &g_CurrentSetup.pads[currentWaypoint->padID].pos;
				targetYaw = atan2f(waypointPosition->f[0] - poTruck->runtime_pos.f[0], waypointPosition->f[2] - poTruck->runtime_pos.f[2]);
				if (poTruck->flags & PROPFLAG_INMOTION)
				{
					poTruck->roty = targetYaw;
					obj->flags &= ~PROPFLAG_INMOTION;
					sub_GAME_7F044B38(poTruck);
				}
			}
			else if (poTruck->flags & PROPFLAG_INMOTION) 
			{
				poTruck->roty = atan2f(poTruck->mtx.m[2][0], poTruck->mtx.m[2][2]);
				poTruck->flags &= ~PROPFLAG_INMOTION;
				sub_GAME_7F044B38(poTruck);
			}

			if (poTruck->speed > 0.0f)
			{
				truckAngularVelocity = 0.0f;
				currentTile = prop->stan;
				previousYaw = poTruck->roty;
				sp434 = poTruck->turnrot60;
				if (waypointPosition != NULL)
				{
					truckAngularVelocity = 0.0f;
					forwardDir.f[0] = sinf(poTruck->roty);
					forwardDir.f[1] = 0.0f;
					forwardDir.f[2] = cosf(poTruck->roty);
					if (chrlvGeometryRelated7F02FC34(&poTruck->runtime_pos, &forwardDir, waypointPosition, 10.0f) != 0)
					{
						targetYaw = poTruck->roty;
					}
				}

				chrobjCallsApplySpeed(&poTruck->roty, targetYaw, &poTruck->turnrot60, TRUCK_TURN_ACCEL_PER_FRAME, TRUCK_TURN_DECEL_PER_FRAME, TRUCK_TURN_MAX_SPEED);
				while (poTruck->roty >= M_TAU_F)
				{
					poTruck->roty -= M_TAU_F;
				}


				while (poTruck->roty < 0.0f)
				{
					poTruck->roty += M_TAU_F;
				}


				if (targetYaw == poTruck->roty)
				{
					if ((poTruck->turnrot60 <= TRUCK_TURN_DECEL_PER_FRAME) && (poTruck->turnrot60 >= (-TRUCK_TURN_DECEL_PER_FRAME)))
					{
						poTruck->turnrot60 = 0.0f;
					}
				}

				temp_s0_5 = (f32 *) model->obj->Switches[3]->Data;
				if (g_GlobalTimerDelta > 0.0f)
				{
					truckAngularVelocity = (poTruck->roty - previousYaw) / g_GlobalTimerDelta;
				}

				if (truckAngularVelocity < 0.0f)
				{
					truckAngularVelocity += M_TAU_F;
				}

				sp460 = ((temp_s0_5[2] * model->scale) * sinf(truckAngularVelocity)) * g_GlobalTimerDelta;
				forwardDir.f[0] = sinf(poTruck->roty);
				forwardDir.f[1] = 0.0f;
				forwardDir.f[2] = cosf(poTruck->roty);
				RocketCurrent.f[0] = (poTruck->runtime_pos.f[0] + ((poTruck->speed * g_GlobalTimerDelta) * forwardDir.f[0])) - (forwardDir.f[2] * sp460);
				RocketCurrent.f[1] = poTruck->runtime_pos.f[1];
				RocketCurrent.f[2] = (poTruck->runtime_pos.f[2] + ((poTruck->speed * g_GlobalTimerDelta) * forwardDir.f[2])) + (forwardDir.f[0] * sp460);
				if ((stanTestLineUnobstructed(&currentTile, prop->pos.f[0], prop->pos.f[2], RocketCurrent.f[0], RocketCurrent.f[2], 0x1F, 0.0f, 1.0f, 0.0f, 1.0f) != 0) && (stanTestVolume(&currentTile, RocketCurrent.f[0], RocketCurrent.f[2], 10.0f, 0x1F, 0.0f, 1.0f) < 0))
				{
					nextTile = prop->stan;
					sp450.f[0] = prop->pos.f[0];
					sp450.f[1] = prop->pos.f[1];
					sp450.f[2] = prop->pos.f[2];
					prop->stan = currentTile;
					poTruck->runtime_pos.f[0] = (prop->pos.f[0] = RocketCurrent.f[0]);
					poTruck->runtime_pos.f[2] = (prop->pos.f[2] = RocketCurrent.f[2]);
					chrobjCollisionRelated(obj);
					setupUpdateObjectRoomPosition(obj);
					var_s2_5 = sub_GAME_7F0448A8(prop);
					if (var_s2_5 != 0)
					{
						temp_v0_25 = (f32 *) model->obj->Switches[10]->Data;
						vec424.f[0] = temp_v0_25[1] * poTruck->mtx.m[0][0];
						vec424.f[2] = temp_v0_25[1] * poTruck->mtx.m[0][2];
						vec418.f[0] = temp_v0_25[2] * poTruck->mtx.m[0][0];
						vec418.f[2] = temp_v0_25[2] * poTruck->mtx.m[0][2];
						vec40C.f[0] = temp_v0_25[5] * poTruck->mtx.m[2][0];
						vec40C.f[2] = temp_v0_25[5] * poTruck->mtx.m[2][2];
						vec400.f[0] = temp_v0_25[6] * poTruck->mtx.m[2][0];
						vec400.f[2] = temp_v0_25[6] * poTruck->mtx.m[2][2];
						currentTile = prop->stan;
						if (((((walkTilesBetweenPoints_NoCallback(&currentTile, prop->pos.f[0], prop->pos.f[2], (prop->pos.f[0] + vec424.f[0]) + vec40C.f[0], (prop->pos.f[2] + vec424.f[2]) + vec40C.f[2]) == 0) || (walkTilesBetweenPoints_NoCallback(&currentTile, (prop->pos.f[0] + vec424.f[0]) + vec40C.f[0], (prop->pos.f[2] + vec424.f[2]) + vec40C.f[2], (prop->pos.f[0] + vec418.f[0]) + vec40C.f[0], (prop->pos.f[2] + vec418.f[2]) + vec40C.f[2]) == 0)) || (walkTilesBetweenPoints_NoCallback(&currentTile, (prop->pos.f[0] + vec418.f[0]) + vec40C.f[0], (prop->pos.f[2] + vec418.f[2]) + vec40C.f[2], (prop->pos.f[0] + vec418.f[0]) + vec400.f[0], (prop->pos.f[2] + vec418.f[2]) + vec400.f[2]) == 0)) || (walkTilesBetweenPoints_NoCallback(&currentTile, (prop->pos.f[0] + vec418.f[0]) + vec400.f[0], (prop->pos.f[2] + vec418.f[2]) + vec400.f[2], (prop->pos.f[0] + vec424.f[0]) + vec400.f[0], (prop->pos.f[2] + vec424.f[2]) + vec400.f[2]) == 0)) || (walkTilesBetweenPoints_NoCallback(&currentTile, (prop->pos.f[0] + vec424.f[0]) + vec400.f[0], (prop->pos.f[2] + vec424.f[2]) + vec400.f[2], (prop->pos.f[0] + vec424.f[0]) + vec40C.f[0], (prop->pos.f[2] + vec424.f[2]) + vec40C.f[2]) == 0))
						{
							var_s2_5 = 0;
						}
					}

					if (var_s2_5 != 0)
					{
						sub_GAME_7F044B38(poTruck);
						sub_GAME_7F0402B4(prop, &poTruck->nextcol);
						detonate_proxmine_In_range(&poTruck->runtime_pos);
						if ((waypointPosition != NULL) && (chrlvIsArrivingLaterallyAtPos(&sp450, &RocketCurrent, waypointPosition, 100.0f) != 0))
						{
							poTruck->nextstep++;
							if (poTruck->path->waypoints[poTruck->nextstep] < 0)
							{
								poTruck->path = NULL;
								poTruck->speedaim = 0.0f;
								poTruck->speedtime60 = 60.0f;
							}
						}
					}
					else
					{
						if (poTruck->speedtime60 < 0.0f)
						{
							poTruck->speedaim = (f32) poTruck->speed;
							poTruck->speedtime60 = 60.0f;
						}

						poTruck->speed = 0.0f;
						poTruck->roty = previousYaw;
						poTruck->turnrot60 = sp434;
						prop->stan = nextTile;
						obj->runtime_pos.f[0] = (prop->pos.f[0] = sp450.f[0]);
						obj->runtime_pos.f[1] = (prop->pos.f[1] = sp450.f[1]);
						obj->runtime_pos.f[2] = (prop->pos.f[2] = sp450.f[2]);
						chrobjCollisionRelated(obj);
						setupUpdateObjectRoomPosition(obj);
					}
				}
				else
				{
					if (poTruck->speedtime60 < 0.0f)
					{
						poTruck->speedaim = (f32) poTruck->speed;
						poTruck->speedtime60 = 60.0f;
					}

					poTruck->speed = 0.0f;
					poTruck->roty = previousYaw;
					poTruck->turnrot60 = sp434;
				}
			}
			else if (poTruck->flags & PROPFLAG_INMOTION)
			{
				poTruck->roty = atan2f(poTruck->mtx.m[2][0], poTruck->mtx.m[2][2]);
				poTruck->flags &= ~PROPFLAG_INMOTION;
				sub_GAME_7F044B38(poTruck);
			}
		}
		else if (obj->type == PROPDEF_AIRCRAFT)
		{
			render_pad2F4 = (struct AircraftRecord *) obj;

			ai((PropDefHeaderRecord *) render_pad2F4, 1);

			temp_s0_6 = render_pad2F4->model;

			if (temp_s0_6->anim != NULL)
			{
				setsuboffset(temp_s0_6, &render_pad2F4->runtime_pos);
#if defined(VERSION_EU)
				modelSetAnimPlaySpeed(render_pad2F4->model, 1.2f, 0.0f);
#endif
				temp_s0_6 = render_pad2F4->model;

				if (temp_s0_6->anim == animation_table_ptrs2[1])
				{
					modelSetAnimTranslationScale(temp_s0_6, 10.438f);
					setsubroty(render_pad2F4->model, M_PI_F);
				}
				else if (bossGetStageNum() == 22)
				{
					modelSetAnimTranslationScale(render_pad2F4->model, 1.0438f);
					setsubroty(render_pad2F4->model, 2.3561945f);
				}
				else if (bossGetStageNum() == 26)
				{
					modelSetAnimTranslationScale(render_pad2F4->model, 1.0438f);
					setsubroty(render_pad2F4->model, 3.9269907f);
				}
				else
				{
					modelSetAnimTranslationScale(render_pad2F4->model, 1.0438f);
					setsubroty(render_pad2F4->model, 0.0f);
				}

				modelTickAnim(render_pad2F4->model, g_ClockTimer, 1);
				subcalcpos(render_pad2F4->model);
				getsuboffset(render_pad2F4->model, &render_pad2F4->runtime_pos);
				prop->pos.f[0] = render_pad2F4->runtime_pos.f[0];
				prop->pos.f[2] = render_pad2F4->runtime_pos.f[2];
				if (render_pad2F4->pad < 10000)
				{
					var_v1_4 = &g_CurrentSetup.pads[render_pad2F4->pad];
				}
				else
				{
					var_v1_4 = (PadRecord *) (&g_CurrentSetup.boundpads[render_pad2F4->pad - 10000]);
				}

				prop->pos.f[1] = var_v1_4->pos.f[1] + render_pad2F4->runtime_pos.f[1];
				render_pad2F4->runtime_pos.f[1] = prop->pos.f[1];
				setsuboffset(render_pad2F4->model, &render_pad2F4->runtime_pos);
			}

			angleDelta = render_pad2F4->speedtime60;
			if (angleDelta >= 0.0f)
			{
				if (angleDelta <= g_GlobalTimerDelta)
				{
					render_pad2F4->speed = (f32) render_pad2F4->speedaim;
					angleDelta = *((volatile f32 *) (&render_pad2F4->speedtime60));
				}
				else
				{
					render_pad2F4->speed += ((render_pad2F4->speedaim - render_pad2F4->speed) * g_GlobalTimerDelta) / angleDelta;
				}

				render_pad2F4->speedtime60 = (f32) (angleDelta - g_GlobalTimerDelta);
			}

			if (render_pad2F4->rotaryspeedtime >= 0.0f)
			{
				if (render_pad2F4->rotaryspeedtime <= g_GlobalTimerDelta)
				{
					render_pad2F4->rotaryspeed = (f32) render_pad2F4->rotaryspeedaim;
				}
				else
				{
					angleDelta = render_pad2F4->rotaryspeed;
					render_pad2F4->rotaryspeed += ((render_pad2F4->rotaryspeedaim - render_pad2F4->rotaryspeed) * g_GlobalTimerDelta) / render_pad2F4->rotaryspeedtime;
				}

				render_pad2F4->rotaryspeedtime -= g_GlobalTimerDelta;
			}

			truckShouldPlayEngineSound = 0;
			if ((((!(render_pad2F4->flags2 & PROPFLAG2_00080000)) && (objIsHealthy(obj) != 0)) && (render_pad2F4->rotaryspeed != 0.0f)) && (!(render_pad2F4->flags & PROPFLAG_INMOTION)))
			{
				truckShouldPlayEngineSound = sub_GAME_7F053894(&render_pad2F4->runtime_pos, 5000.0f, 6000.0f);
			}

			if (truckShouldPlayEngineSound > 0)
			{
				if (((render_pad2F4->Sound == NULL) || (sndGetPlayingState(render_pad2F4->Sound) == 0)) && (lvlGetControlsLockedFlag() == 0))
				{
					sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, HELI_RUN_SFX, &render_pad2F4->Sound);
				}

				if (render_pad2F4->Sound != NULL)
				{
					sndCreatePostEvent(render_pad2F4->Sound, 8, truckShouldPlayEngineSound);
				}
			}
			else if ((render_pad2F4->Sound != NULL) && (sndGetPlayingState(render_pad2F4->Sound) != 0))
			{
				sndDeactivate(render_pad2F4->Sound);
			}
		}
	}

	if (obj->type == PROPDEF_TINTED_GLASS)
	{
		pad268 = (struct TintedGlassRecord *) prop->obj;
		pad268->calculatedopacity = glassCalculateOpacity(&obj->runtime_pos, pad268->TintDist, pad268->CullDist, pad268->unk90);
		if ((pad268->portalnum >= 0) && (playerCount == 1))
		{
			if (pad268->calculatedopacity == 0xFF)
			{
				bgToggleDataPortalsContrlBytes1Bit1(pad268->portalnum, 0);
			}
			else
			{
				bgToggleDataPortalsContrlBytes1Bit1(pad268->portalnum, 1);
			}
		}

		applyFogCull = FALSE;
	}
	else if ((obj->type == PROPDEF_DOOR) && (((struct DoorRecord *) obj)->doorFlags & DOORFLAG_WINDOWED))
	{
		pad36C = (struct DoorRecord *) prop->obj;
		var_s2_6 = 1;
		pad36C->calculatedopacity = glassCalculateOpacity(&obj->runtime_pos, pad36C->TintDist, *((s32 *) (((u8 *) pad36C) + 0xC4)), 0.0f);
		if (playerCount == 1)
		{
			if ((pad36C->calculatedopacity != 0xFF) || (pad36C->openPosition > 0.0f))
			{
				var_s2_6 = 0;
			}

			temp_v0_29 = model->obj;
			if ((temp_v0_29->Skeleton == (&skeleton_door)) && (modelGetNodeRwData(model, temp_v0_29->Switches[1])->Switch.visible == 0))
			{
				var_s2_6 = 0;
			}

			if (var_s2_6 != 0)
			{
				doorDeactivatePortal(pad36C);
			}
			else
			{
				doorActivatePortal(pad36C);
			}
		}
	}

	if ((obj->type == PROPDEF_TANK) && (get_ptr_for_players_tank() == prop))
	{
		var_v1_5 = 1;
	}
	else if (obj->flags2 & PROPFLAG2_04000000)
	{
		var_v1_5 = 1;
	}
	else
	{
		var_v1_5 = ((!(obj->runtime_bitflags & RUNTIMEBITFLAG_00000800)) && (!(obj->flags2 & PROPFLAG2_00080000))) ? (posIsOnScreen(prop, &obj->runtime_pos, getinstsize(model), applyFogCull)) : (0);
	}
