	if (isSimOwner)
	{
		if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
		{
			Rocket = obj->projectile;
			Rocket->age += g_ClockTimer;

			if (((s32) Rocket->age) > PROJECTILE_LIFETIME_FRAMES)
			{
				obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
			}

			if (Rocket->flags & PROJECTILEFLAG_00000100)
			{
				moveOnlyIfPathClear = TRUE;

				if (obj->type == PROPDEF_COLLECTABLE)
				{
					weaponObj = (struct WeaponObjRecord *) obj;
                    
					if (weaponObj->weaponnum == ITEM_ROCKETROUND)
					{
						moveOnlyIfPathClear = FALSE;
					}
				}

				if (Rocket->ownerprop != NULL)
				{
					sub_GAME_7F03D058(Rocket->ownerprop, 0);
				}

				moveResult = sub_GAME_7F042EB4(obj, &Rocket->unkd4, &sp64C, &sp658, 0, moveOnlyIfPathClear);

				if (Rocket->ownerprop != NULL)
				{
					sub_GAME_7F03D058(Rocket->ownerprop, 1);
				}

                /*
                * Fragile code: PROJECTILEFLAG_00000100 is only set by gunInitProjectileFromPlayer()
                * whose callers always pass a PROPDEF_COLLECTABLE WeaponObjRecord.
                * Therefore weaponObj is initialized above on every valid path reaching this point.
                * But if this flag is ever used with another object type, the NULL check
                * below would read an uninitialized pointer.
                */
				if (((moveResult != 1) && (weaponObj != NULL)) && (weaponObj->weaponnum == ITEM_ROCKETROUND))
				{
					weaponObj->timer = 0;
				}

				Rocket->flags &= ~PROJECTILEFLAG_00000100;
			}

			RocketCurrent.f[0] = obj->runtime_pos.f[0];
			RocketCurrent.f[1] = obj->runtime_pos.f[1];
			RocketCurrent.f[2] = obj->runtime_pos.f[2];

			if (Rocket->refreshrate > 0)
			{
				Rocket->refreshrate -= g_ClockTimer;
			}

			if (obj->projectile->flags & PROJECTILEFLAG_AIRBORNE)
			{
				airborneWeapon = (struct WeaponObjRecord *) obj;
				projectileBBox = chrobjGetBboxFromObjectRecord(obj);
				hitGround = 0;
				bounceCondition = 0;
				projectileStopped = 0;
				bboxBottomOffset = 1.0f;
				temp_f20 = obj->runtime_pos.f[1];
				canEmbed = FALSE;
				Rocket->unkA8 += g_ClockTimer;
				previousXAxis.f[0] = obj->mtx.m[0][0];
				previousXAxis.f[1] = obj->mtx.m[0][1];
				previousXAxis.f[2] = obj->mtx.m[0][2];

				if (Rocket->flags & PROJECTILEFLAG_00000020)
				{
					m_RocketGravity = ROCKET_INITIAL_GRAVITY_MODIFIER;
					if (Rocket->unk1C < m_RocketGravity)
					{
						Rocket->unkB4 += Rocket->unk10.f[1] * g_GlobalTimerDelta;
						Rocket->unkB0 += Rocket->unkB4 * g_GlobalTimerDelta;
                        // Gravity modifier increases at 1/90 per frame until reaching ROCKET_INITIAL_GRAVITY_MODIFIER
                        // I would have thought this is somehow related to turning 9.8m/s/s into per frame accel? 
						Rocket->unk1C += (1.0f / 90.0f) * g_GlobalTimerDelta;
						if (Rocket->unk1C > m_RocketGravity)
						{
							Rocket->unk1C = m_RocketGravity;
						}
					}
					else if (RocketCurrent.f[1] < Rocket->unkB0)
					{
						Rocket->unkB4 += Rocket->unk10.f[1] * g_GlobalTimerDelta;
						Rocket->unkB0 += Rocket->unkB4 * g_GlobalTimerDelta;
                        //Smooth vertical interpolation when rocket is rising toward its ballistic apex.
						RocketCurrent.f[1] += (0.07f * (Rocket->unkB0 - RocketCurrent.f[1])) * g_GlobalTimerDelta;
					}
					else
					{
						RocketCurrent.f[1] = Rocket->unkB0;
						Rocket->flags &= ~PROJECTILEFLAG_00000020;
						Rocket->unk1C = 0.0f;
						Rocket->flags |= PROJECTILEFLAG_POWERED;
						Rocket->speed.f[1] = Rocket->unkB4;
					}
				}

				m_PropGravity = PROP_PROJECTILE_GRAVITY_MODIFIER;

				if (!(Rocket->flags & PROJECTILEFLAG_POWERED))
				{
					Rocket->speed.f[1] += (Rocket->unk10.f[1] + Rocket->unk1C) * g_GlobalTimerDelta;
					temp_f12 = Rocket->speed.f[1];
					nextVerticalSpeed = temp_f12 - (m_PropGravity * g_GlobalTimerDelta);
                    //apparently Standard trapezoidal integrator. (y += (dt * (v + v_next)) * 0.5f)
					RocketCurrent.f[1] += (g_GlobalTimerDelta * (temp_f12 + nextVerticalSpeed)) * 0.5f;
					Rocket->speed.f[1] = nextVerticalSpeed;
				}
				else
				{
					Rocket->speed.f[1] += (Rocket->unk10.f[1] + Rocket->unk1C) * g_GlobalTimerDelta;
					RocketCurrent.f[1] += Rocket->speed.f[1] * g_GlobalTimerDelta;
				}

				objectMatrix = &obj->mtx;
				projectileMatrix = &Rocket->mtx;
				Rocket->speed.f[0] += Rocket->unk10.f[0] * g_GlobalTimerDelta;
				Rocket->speed.f[2] += Rocket->unk10.f[2] * g_GlobalTimerDelta;
				RocketCurrent.f[0] += Rocket->speed.f[0] * g_GlobalTimerDelta;
				RocketCurrent.f[2] += Rocket->speed.f[2] * g_GlobalTimerDelta;
				sub_GAME_7F057DF8(objectMatrix, projectileMatrix, g_ClockTimer);

                // Determine which projectiles can stick to surfaces.
				if ((obj->type == PROPDEF_COLLECTABLE) && (((((((airborneWeapon->weaponnum == ITEM_REMOTEMINE) || (airborneWeapon->weaponnum == ITEM_TIMEDMINE)) || (airborneWeapon->weaponnum == ITEM_PROXIMITYMINE)) || (airborneWeapon->weaponnum == ITEM_BOMBCASE)) || (airborneWeapon->weaponnum == ITEM_BUG)) || (airborneWeapon->weaponnum == ITEM_MICROCAMERA)) || (airborneWeapon->weaponnum == ITEM_PLASTIQUE)))
				{
					canEmbed = TRUE;
				}

				if (Rocket->ownerprop != NULL)
				{
					sub_GAME_7F03D058(Rocket->ownerprop, 0);
				}

				moveResult = sub_GAME_7F042EB4(obj, &RocketCurrent.f[0], &collisionPoint, &collisionNormal, canEmbed, 0);

				if (Rocket->ownerprop != NULL)
				{
					sub_GAME_7F03D058(Rocket->ownerprop, 1);
				}

				objMovedThisFrame = 1;

				if ((moveResult == 2) && (((temp_v1_11 = (struct coord3d *) D_80030B0C) == NULL) || ((((struct PropRecord *) temp_v1_11)->type != PROP_TYPE_CHR) && (((struct PropRecord *) temp_v1_11)->type != PROP_TYPE_VIEWER))))
				{
					sp548 = 0;
					if ((temp_v1_11 != NULL) && ((temp_v0_31 = ((struct PropRecord *) temp_v1_11)->obj)->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE))
					{
						sp548 = 1;
					}

					if (sp548 == 0)
					{
						projectileFree(Rocket);
						obj->projectile = NULL;
						obj->runtime_bitflags &= ~RUNTIMEBITFLAG_HASPROJECTILE;
						if (prop->flags & PROPFLAG_00000008)
						{
							prop->flags |= PROPFLAG_00000010;
						}

						chrobjSndCreatePostEventDefault(sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, ATTACH_MINE_SFX, NULL), &prop->pos);
						objectivestatusCheckDeposit(((struct WeaponObjRecord *) obj)->weaponnum, prop->stan->room);
						sub_GAME_7F0439B8(obj, &collisionPoint, prop->stan, &collisionNormal);
						if (D_80030B0C != NULL)
						{
							temp_s2 = prop->stan;
							if (objEmbed(prop, D_80030B0C, g_CurrentProjectileModel, dword_CODE_bss_80075B74) != 0)
							{
								prop->stan = temp_s2;
								tickop = TICKOP_CHANGEDLIST;
								projectileStopped = 1;
							}
						}
					}
				}

				if (projectileStopped == 0)
				{
					playerProp2 = D_80030B0C;

					if ((playerProp2 != NULL) && (obj->type == PROPDEF_COLLECTABLE))
					{
						temp_v1_10 = (struct WeaponObjRecord *) obj;

						if (temp_v1_10->weaponnum == ITEM_THROWKNIFE)
						{
							if ((playerProp2->type == PROP_TYPE_CHR) || (((playerProp2->type == PROP_TYPE_VIEWER) && (playerProp2->obj != NULL)) && (getPlayerPointerIndex(playerProp2) != get_cur_playernum())))
							{
								playerProp2 = D_80030B0C;
								temp_v0_40 = obj->projectile;
								temp_s0_13 = (struct coord3d *) playerProp2->chr;

								if ((((temp_v0_40->flags & PROJECTILEFLAG_AIRBORNE) && (((s32) temp_v0_40->unk90) <= 0)) && (obj->runtime_bitflags & RUNTIMEBITFLAG_THROWING_KNIFE_RELATED)) && (handles_shot_actors((struct ChrRecord *) temp_s0_13, bodypartshot, &flt_CODE_bss_80075B78, ((struct WeaponObjRecord *) obj)->weaponnum, 1) != 0))
								{
									projectileStopped = 1;

									if (Rocket->unk8C > 0.0f)
									{
										temp_f14_3 = ((Rocket->speed.f[0] * collisionNormal.f[0]) + (Rocket->speed.f[1] * collisionNormal.f[1])) + (Rocket->speed.f[2] * collisionNormal.f[2]);
										temp_f14_3 *= -(Rocket->unk8C + 1.0f);
										Rocket->speed.f[0] += temp_f14_3 * collisionNormal.f[0];
										Rocket->speed.f[1] += temp_f14_3 * collisionNormal.f[1];
										Rocket->speed.f[2] += temp_f14_3 * collisionNormal.f[2];
									}

									if (!(Rocket->flags & PROJECTILEFLAG_00000200))
									{
										mtxLoadRandomRotation(projectileMatrix);
									}

									Rocket->unk90 += 1;
									recall_joy2_hits_edit_detail_edit_flag(((struct WeaponObjRecord *) obj)->weaponnum, D_80030B0C, -1);

									if (((D_80030B0C->flags & PROPFLAG_ONSCREEN) && (bodypartshot != HIT_GUN)) && (bodypartshot != HIT_HAT))
									{
										playerProp2 = (struct PropRecord *) modelFindNodeMtx(g_CurrentProjectileModel, dword_CODE_bss_80075B74, 0);

										bloodStainPos.f[0] = collisionPoint.f[0];
										bloodStainPos.f[1] = collisionPoint.f[1];
										bloodStainPos.f[2] = collisionPoint.f[2];

										mtx4TransformVecInPlace(camGetWorldToScreenMtxf(), &bloodStainPos);

										bloodStainPos.f[0] += (bloodStainPos.f[0] - ((Mtxf *) playerProp2)->m[3][0]) * 0.5f;
										bloodStainPos.f[1] += (bloodStainPos.f[1] - ((Mtxf *) playerProp2)->m[3][1]) * 0.5f;
										bloodStainPos.f[2] += (bloodStainPos.f[2] - ((Mtxf *) playerProp2)->m[3][2]) * 0.5f;

										bloodStainPos.f[0] -= (getjointsize(g_CurrentProjectileModel, dword_CODE_bss_80075B74) * 0.5f) * flt_CODE_bss_80075B88.f[0];
										bloodStainPos.f[1] -= (getjointsize(g_CurrentProjectileModel, dword_CODE_bss_80075B74) * 0.5f) * flt_CODE_bss_80075B88.f[1];
										bloodStainPos.f[2] -= (getjointsize(g_CurrentProjectileModel, dword_CODE_bss_80075B74) * 0.5f) * flt_CODE_bss_80075B88.f[2];
    
										matrix_4x4_set_inverse_rotation_and_translation((Mtxf *) playerProp2, &inverseNodeMatrix);
										mtx4TransformVecInPlace(&inverseNodeMatrix, &bloodStainPos);
										chrCreateBloodStain(g_CurrentProjectileModel, bodypartshot, dword_CODE_bss_80075B74, &bloodStainPos);
									}
								}
							}
						}
						else if (temp_v1_10->weaponnum == ITEM_ROCKETROUND)
						{
							var_v0_3 = playerProp2->type;
							projectileStopped = 1;
							if (var_v0_3 == 3)
							{
								chrlvExplosionDamage((ChrRecord *) playerProp2->chr, &obj->runtime_pos, 2.0f, 1);
							}
							else if ((var_v0_3 == 1) || (var_v0_3 == 4))
							{
								var_a0 = obj->runtime_bitflags;
								objApplyDamage(playerProp2->obj, 100.0f, &obj->runtime_pos, ITEM_ROCKETROUND, (s32) (((u32) (var_a0 & RUNTIMEBITFLAG_OWNER)) >> RUNTIMEBITSHIFT_OWNER));
							}

							((struct WeaponObjRecord *) obj)->timer = 0;
						}
					}
				}

				if (projectileStopped == 0)
				{
					if (moveResult == 0)
					{
						if (Rocket->unk8C > 0.0f)
						{
							previousVerticalSpeed = Rocket->speed.f[1];
							temp_f14_3 = ((Rocket->speed.f[0] * collisionNormal.f[0]) + (Rocket->speed.f[1] * collisionNormal.f[1])) + (Rocket->speed.f[2] * collisionNormal.f[2]);
							temp_f14_3 *= -(Rocket->unk8C + 1.0f);
							Rocket->speed.f[0] += temp_f14_3 * collisionNormal.f[0];
							Rocket->speed.f[1] += temp_f14_3 * collisionNormal.f[1];
							Rocket->speed.f[2] += temp_f14_3 * collisionNormal.f[2];

							if ((previousVerticalSpeed <= 0.0f) && ((Rocket->speed.f[1] >= 0.0f) || (temp_f20 <= obj->runtime_pos.f[1])))
							{
								bounceCondition = 1;
							}
						}
					}

                    /** 
                     * sp63C is never written anywhere in this function, so this loads an uninitialised stack
					 * word albeit harmlessly. Either the block below overwrites temp_f20 with the stan floor
					 * height, or it does not run and hitGround stays 0, leaving temp_f20 unread. Likely the
					 * original had a separate uninitialised local for the floor height and the compiler
					 * materialised its home here.
					 * Note temp_f20 changes meaning at this point: above it is the Y at the start of the
					 * tick (used by the bounce test), below it's the stan floor height.
                     */
					temp_f20 = sp63C;

					if (!(Rocket->flags & PROJECTILEFLAG_00000008))
					{
						temp_f20 = stanGetPositionYValue(prop->stan, prop->pos.f[0], prop->pos.f[2]);
						bboxBottomOffset = chrpropSumMatrixPosY(projectileBBox, &objectMatrix[0]);
						hitGround = (prop->pos.f[1] < (temp_f20 - bboxBottomOffset));
					}
					else
					{
						if (Rocket && Rocket && Rocket);
					}

					if ((hitGround) || (moveResult == 0))
					{
						if (!(Rocket->flags & PROJECTILEFLAG_00000200))
						{
							mtxLoadRandomRotation(projectileMatrix);
						}

						Rocket->unk90 += 1;
					}

					if ((hitGround) || (bounceCondition))
					{
						if (hitGround)
						{
                            // The projectile has hit the ground so raise it 4 units above the ground.
							obj->runtime_pos.f[1] = (prop->pos.f[1] = (temp_f20 - bboxBottomOffset) + 4.0f);
						}
						else
						{
							var_f2 = (collisionPoint.f[1] - bboxBottomOffset) + 4.0f;
							obj->runtime_pos.f[1] = (prop->pos.f[1] = var_f2);
						}

						if (!(obj->runtime_bitflags & RUNTIMEBITFLAG_00010000))
						{
							obj->runtime_bitflags |= RUNTIMEBITFLAG_00000100;
						}

						if (Rocket->unk8C > 0.0f)
						{
							Rocket->speed.f[1] *= -Rocket->unk8C;

							if (Rocket->speed.f[1] < 2.2222223f)
							{
								if ((Rocket->flags & PROJECTILEFLAG_00000002) && (Rocket->unk90 == 1))
								{
									Rocket->speed.f[1] = 2.2222223f;
								}
								else
								{
									objSettle(obj, &previousXAxis);
								}
							}
						}
						else
						{
							objSettle(obj, &previousXAxis);
						}
					}

					if (obj->type == PROPDEF_COLLECTABLE)
					{
						if (airborneWeapon->weaponnum == ITEM_THROWKNIFE)
						{
							objUpdateThrowKnifeSound(airborneWeapon);
						}
						else if (airborneWeapon->weaponnum == ITEM_ROCKETROUND)
						{
							if ((moveResult == 0) || (hitGround))
							{
								airborneWeapon->timer = 0;
							}
							else
							{
								nextVerticalSpeed = ((Rocket->speed.f[0] * Rocket->speed.f[0]) + (Rocket->speed.f[1] * Rocket->speed.f[1])) + (Rocket->speed.f[2] * Rocket->speed.f[2]);

								if (nextVerticalSpeed > ROCKET_SPEED_BREAK_THRESHOLD)
								{
									Rocket->unk10.f[0] = 0.0f;
									Rocket->unk10.f[1] = 0.0f;
									Rocket->unk10.f[2] = 0.0f;
								}

								if (((s32) Rocket->unkA8) >= GRENADE_SMOKE_FRAMES)
								{
									Rocket->unk1C = 0.0f;
									Rocket->flags &= ~(PROJECTILEFLAG_POWERED | PROJECTILEFLAG_00000020);
								}
								else
								{
									explosionCreateSmoke(&airborneWeapon->runtime_pos, prop->stan, 8, prop->rooms, (prop->flags & PROPFLAG_00000008) != 0);
								}
							}
						}
						else if (airborneWeapon->weaponnum == ITEM_GRENADEROUND)
						{
							if ((hitGround != 0) || (bounceCondition != 0))
							{
								airborneWeapon->timer = 0;
							}
							else
							{
								explosionCreateSmoke(&obj->runtime_pos, prop->stan, 9, prop->rooms, (prop->flags & PROPFLAG_00000008) != 0);
							}
						}

						if ((moveResult == 0) || (hitGround != 0))
						{
							if (((s32) Rocket->unkAC) < (((s32) D_80048380) - 2))
							{
								if ((airborneWeapon->weaponnum == ITEM_THROWKNIFE) || (airborneWeapon->weaponnum == ITEM_KNIFE))
								{
									sfx_state = sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, KNIFE_HIT_WALL_SFX, NULL);
								}
								else
								{
									sfx_state = sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, DROP_GUN_SFX, NULL);
								}

								chrobjSndCreatePostEventDefault(sfx_state, &prop->pos);
							}

							Rocket->unkAC = D_80048380;
						}
					}
				}

				if (((airborneWeapon->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) && (Rocket->flags & PROJECTILEFLAG_FALLING)) && (!(D_80048380 & 7)))
				{
					sp564.f[0] = airborneWeapon->runtime_pos.f[0] + 400.0f;
					sp564.f[1] = airborneWeapon->runtime_pos.f[1] - 1800.0f;
					sp564.f[2] = airborneWeapon->runtime_pos.f[2];

					if (!(D_80048380 & 0xF))
					{
						sp564.f[2] += 400.0f;
					}
					else
					{
						sp564.f[2] -= 400.0f;
					}

					explosionCreate(NULL, &sp564, airborneWeapon->prop->stan, 0x14, 0, 0, airborneWeapon->prop->rooms, 0);
                    //Spawn smoke every 40 frames
					if ((((s32) D_80048380) % 40) == 0)
					{
						explosionCreateSmoke(&sp564, airborneWeapon->prop->stan, 0xA, airborneWeapon->prop->rooms, 1);
					}
				}
			}
			else
			{
				projectileAlive = 1;

				if (Rocket->unk60 < 1.0f)
				{
					Rocket->unk60 += Rocket->unk64 * g_GlobalTimerDelta;

					if (g_ClockTimer > 0)
					{
						Rocket->unk64 *= 1.1f;
					}

					if ((Rocket->unk60 > 1.0f) || (Rocket->flags & PROJECTILEFLAG_00000008))
					{
						Rocket->unk60 = 1.0f;
					}

					quaternion_slerp((f32 *) (&Rocket->unk68), (f32 *) (&Rocket->unk78), Rocket->unk60, (f32 *) (&sp550));
					objectMatrix = &obj->mtx;
					quaternion_to_matrix((f32 *) (&sp550), (f32 *) (&obj->mtx));
					matrix_column_1_scalar_multiply(Rocket->unkC0, (f32 *) objectMatrix);
					matrix_column_2_scalar_multiply(Rocket->unkC4, (f32 *) objectMatrix);
					matrix_column_3_scalar_multiply_2(Rocket->unkC8, (f32 *) objectMatrix);
					projectileAlive = 0;
				}

                // Apply horizontal slide and friction to a projectile that has landed.
				if ((((Rocket->speed.f[0] != 0.0f) || (Rocket->speed.f[2] != 0.0f)) || (Rocket->unk60 < 1.0f)) && (!(Rocket->flags & PROJECTILEFLAG_00000008)))
				{
					objectMatrix = &obj->mtx;
					objectBBox = chrobjGetBboxFromObjectRecord(obj);
					projectileAlive = 0;

					for (sp548 = 0; sp548 < g_ClockTimer; sp548++)
					{
						RocketCurrent.f[0] += Rocket->speed.f[0];
						RocketCurrent.f[2] += Rocket->speed.f[2];
						if (Rocket->unk60 >= 1.0f)
						{
							if (Rocket->unk94 > 0.0f)
							{
								temp_f12_5 = (Rocket->unk94 * g_GlobalTimerDelta) / sqrtf((Rocket->speed.f[0] * Rocket->speed.f[0]) + (Rocket->speed.f[2] * Rocket->speed.f[2]));
								if (temp_f12_5 >= 1.0f)
								{
									Rocket->speed.f[0] = 0.0f;
									Rocket->speed.f[2] = 0.0f;
								}
								else
								{
									Rocket->speed.f[0] -= Rocket->speed.f[0] * temp_f12_5;
									Rocket->speed.f[2] -= Rocket->speed.f[2] * temp_f12_5;
								}
							}
							else
							{
								Rocket->speed.f[0] *= PROJECTILE_FRICTION_FACTOR;
								Rocket->speed.f[2] *= PROJECTILE_FRICTION_FACTOR;
							}
						}
					}

					sub_GAME_7F042EB4(obj, &RocketCurrent.f[0], &sp530, &sp53C, 0, 0);
					objMovedThisFrame = 1;
					temp_f20 = stanGetPositionYValue(prop->stan, prop->pos.f[0], prop->pos.f[2]);
					angleDelta = (temp_f20 - chrpropSumMatrixPosY(objectBBox, objectMatrix)) + 4.0f;
					prop->pos.f[1] = angleDelta;
					obj->runtime_pos.f[1] = angleDelta;
					if ((Rocket->speed.f[0] < 0.1f) && (Rocket->speed.f[0] > (-0.1f)))
					{
						if ((Rocket->speed.f[2] < 0.1f) && (Rocket->speed.f[2] > (-0.1f)))
						{
							Rocket->speed.f[2] = 0.0f;
							Rocket->speed.f[0] = 0.0f;
						}
					}
				}

				if ((projectileAlive != 0) || (Rocket->flags & PROJECTILEFLAG_00000008))
				{
					projectileFree(Rocket);
					obj->projectile = NULL;
					obj->runtime_bitflags &= ~RUNTIMEBITFLAG_HASPROJECTILE;
					if (prop->flags & PROPFLAG_00000008)
					{
						prop->flags |= PROPFLAG_00000010;
					}

#if defined(VERSION_JP) || defined(VERSION_EU)
					if (obj->type == PROPDEF_COLLECTABLE)
					{
						objectivestatusCheckDeposit(((struct WeaponObjRecord *) obj)->weaponnum, prop->stan->room);
					}
#endif
				}
			}
		}

		if (objMovedThisFrame != 0)
		{
			objectMatrix = (Mtxf *) (&obj->runtime_pos);

			chrobjCollisionRelated(obj);
			setupUpdateObjectRoomPosition(obj);
#if defined(VERSION_EU)
			sub_GAME_7F0402B4(obj->prop, &obj->nextcol);
#else
			sub_GAME_7F0402B4(obj->prop, (rgba_u8 *) sp100);
#endif
			detonate_proxmine_In_range((struct coord3d *) objectMatrix);
		}

		if (obj->type == PROPDEF_DOOR)
		{
			door = (struct DoorRecord *) prop->obj;
			previousOpenPosition = door->openPosition;
#if defined(VERSION_EU)
			if ((((((s32) door->openedTime) > 0) && (door->openstate == DOORSTATE_STATIONARY)) && (!(door->flags & PROPFLAG_DOOR_KEEPOPEN))) && (((s32) door->openedTime) < (((s32) g_GlobalTimer) - ((((s32) door->autoCloseFrames) * 50) / 60))))
#elif defined(VERSION_JP)
			if ((((((s32) door->openedTime) > 0) && (door->openstate == DOORSTATE_STATIONARY)) && (!(door->flags & PROPFLAG_DOOR_KEEPOPEN))) && (((s32) door->openedTime) < (((s32) g_GlobalTimer) - ((s32) door->autoCloseFrames))))
#else
			if ((((((s32) door->openedTime) > 0) && (((s32) door->openedTime) < (((s32) g_GlobalTimer) - ((s32) door->autoCloseFrames)))) && (door->openstate == DOORSTATE_STATIONARY)) && (!(door->flags & PROPFLAG_DOOR_KEEPOPEN)))
#endif
			{
				doorActivate(door, DOORSTATE_CLOSING);
			}

			if (door->openstate == DOORSTATE_WAITING)
			{
				pad1AC = door->linkedDoor;
				var_v1_5 = 1;
				while ((pad1AC != NULL) && (pad1AC != door))
				{
					if ((pad1AC->openstate != DOORSTATE_STATIONARY) || (pad1AC->openPosition > 0.0f))
					{
						var_v1_5 = 0;
					}

					pad1AC = pad1AC->linkedDoor;
				}


				if (var_v1_5 != 0)
				{
					doorSetOpenState(door, 1);
				}
			}

			if (((door->doorType == DOORTYPE_FALLAWAY) && (doorIsClosed(door) != 0)) && (doorIsPadlockFree(door) != 0))
			{
				doorActivateWrapper(prop);
			}

			if ((door->lastcalc60i < g_GlobalTimer) || (g_ClockTimer == 0))
			{
				door7F054FB4(door);
			}
		}
		else if ((obj->type == PROPDEF_CCTV) && (!(obj->flags & PROPFLAG_IS_DRONE_GUN)))
		{
			bottom_pad = (struct CCTVRecord *) prop->obj;

			if (bottom_pad->unkD4 != 0)
			{
				m_RocketGravity = bottom_pad->unkCC;
			}
			else
			{
				m_RocketGravity = bottom_pad->unkD0;
			}

			playerProp = getCurrentPlayerProp();
			xdiff = playerProp->pos.f[0] - obj->runtime_pos.f[0];
			temp_f0_13 = bottom_pad->unkE8;
			ydiff = playerProp->pos.f[1] - obj->runtime_pos.f[1];
			temp_f14_3 = playerProp->pos.f[2] - obj->runtime_pos.f[2];
			cctvSeesPlayer = 1;

			if ((temp_f0_13 > 0.0f) && ((temp_f0_13 * temp_f0_13) < (((xdiff * xdiff) + (ydiff * ydiff)) + (temp_f14_3 * temp_f14_3))))
			{
				cctvSeesPlayer = 0;
			}

			if (obj->flags & PROPFLAG_INMOTION)
			{
				cctvSeesPlayer = 0;
			}

			if (cctvSeesPlayer != 0)
			{
				temp_f0_14 = atan2f(xdiff, temp_f14_3);
				var_f2 = bottom_pad->unkC8;

				if (var_f2 < 0.0f)
				{
					var_f2 += M_TAU_F;
				}
				else if (var_f2 >= M_TAU_F)
				{
					var_f2 -= M_TAU_F;
				}

				var_f2 += bottom_pad->unkC4;

				if (var_f2 >= M_TAU_F)
				{
					var_f2 -= M_TAU_F;
				}

				angleDelta = temp_f0_14 - var_f2;

				if (temp_f0_14 < var_f2)
				{
					angleDelta += M_TAU_F;
				}

				angleDelta -= M_PI_F;

				if (angleDelta < 0.0f)
				{
					angleDelta += M_TAU_F;
				}

				if (angleDelta > M_PI_F)
				{
					angleDelta -= M_TAU_F;
				}

				if ((angleDelta > DegToRad(45)) || (angleDelta < DegToRad(-45)))
				{
					cctvSeesPlayer = 0;
				}
			}

			if (cctvSeesPlayer != 0)
			{
				sp4F0 = prop->stan;
				bondviewUpdateGuardTankFlagsRelated(playerProp, 0);
				if (stanTestLineUnobstructed(&sp4F0, prop->pos.f[0], prop->pos.f[2], playerProp->pos.f[0], playerProp->pos.f[2], 0x1B, 100.0f, 100.0f, 0.0f, 1.0f) != 0)
				{
					bottom_pad->timer += g_ClockTimer;
					if (bottom_pad->timer >= ((s32) (CCTV_ALARM_FRAMES * F_80030B14)))
					{
						alarmActivate();
						bottom_pad->timer = 0;
					}
				}

				bondviewUpdateGuardTankFlagsRelated(playerProp, 1);
			}

			if (bottom_pad->unkC8 < m_RocketGravity)
			{
				var_f2_6 = ((bottom_pad->unkD8 * bottom_pad->unkD8) * 0.5f) / CAM_ACCEL; if ((m_RocketGravity - var_f2_6) <= bottom_pad->unkC8)
				{
					bottom_pad->unkD8 = (f32) (bottom_pad->unkD8 - (CAM_ACCEL * g_GlobalTimerDelta));
					if (bottom_pad->unkD8 < CAM_ACCEL)
					{
						bottom_pad->unkD8 = CAM_ACCEL;
					}
				}
				else if (bottom_pad->unkD8 < bottom_pad->unkDC)
				{
					var_f2_6 = bottom_pad->unkD8 + (CAM_ACCEL * g_GlobalTimerDelta);
					if (bottom_pad->unkDC < var_f2_6)
					{
						var_f2_6 = bottom_pad->unkDC;
					}

					if (bottom_pad->unkC8 < (m_RocketGravity - (((var_f2_6 * var_f2_6) * 0.5f) / CAM_ACCEL)))
					{
						bottom_pad->unkD8 = var_f2_6;
					}
				}

				bottom_pad->unkC8 += bottom_pad->unkD8 * g_GlobalTimerDelta;
				if (m_RocketGravity <= bottom_pad->unkC8)
				{
					bottom_pad->unkC8 = m_RocketGravity;
					bottom_pad->unkD8 = 0.0f;
					bottom_pad->unkD4 = 0;
				}
			}
			else
			{
				var_f2_6 = ((bottom_pad->unkD8 * bottom_pad->unkD8) * 0.5f) / CAM_ACCEL; if (bottom_pad->unkC8 <= (m_RocketGravity + var_f2_6))
				{
					bottom_pad->unkD8 = (f32) (bottom_pad->unkD8 - (CAM_ACCEL * g_GlobalTimerDelta));
					if (bottom_pad->unkD8 < CAM_ACCEL)
					{
						bottom_pad->unkD8 = CAM_ACCEL;
					}
				}
				else if (bottom_pad->unkD8 < bottom_pad->unkDC)
				{
					var_f2_6 = bottom_pad->unkD8 + (CAM_ACCEL * g_GlobalTimerDelta);
					if (bottom_pad->unkDC < var_f2_6)
					{
						var_f2_6 = bottom_pad->unkDC;
					}

					if (bottom_pad->unkC8 > (m_RocketGravity + (((var_f2_6 * var_f2_6) * 0.5f) / CAM_ACCEL)))
					{
						bottom_pad->unkD8 = var_f2_6;
					}
				}

				bottom_pad->unkC8 -= bottom_pad->unkD8 * g_GlobalTimerDelta;
				if (bottom_pad->unkC8 <= m_RocketGravity)
				{
					bottom_pad->unkC8 = m_RocketGravity;
					bottom_pad->unkD8 = 0.0f;
					bottom_pad->unkD4 = 1;
				}
			}
		}
