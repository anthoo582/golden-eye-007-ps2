
/**
 * Address: 7F064B28
 */
void gunTickHandState(enum GUNHAND hand, s32 triggerOn)
{
#if defined(VERSION_US)
    s32 stack1;
    s32 stack2;
    s32 sp1C4;
    s32 stack3;
    struct hand *sp1BC;
    s32 stack4;
    s32 sp1B4;
    struct sfx2 sp1B0;
    s32 stack5;
    struct WeaponStats *weapon_stats;
    s32 sp1A4;
    s32 sp1A0;
    f32 sp19C;
    f32 sp198;
    s32 stack7;
    f32 sp190;
    f32 sp18C;
    s32 sp188;
    f32 sp184;
    s32 stack8;
    s32 stack9;
    s32 sp178;
    f32 sp174;
    s32 stack10;
    s32 stack11;
    Mtxf sp12C;
    f32 sp128;
    s32 stack12;
    Mtxf spE4;
    f32 tempf;
    struct hand *handptr;
    Mtxf sp9C;
    f32 sp98;
    f32 sp94;
    enum ITEM_IDS temp_v0_3;
    f32 sp8C;
    f32 sp88;
    enum ITEM_IDS var_s1;
    struct sfx3 sp7C;
    struct PropRecord *temp_v0_8;
    Weapon1PTransformKeyframe *sp74;
    f32 temp_f0_2;
    u32 var_a0_2;
    f32 temp_v1_9;
    struct hand *temp_v1_5;
    f32 un_f32_num = 0.0f;
    f32 un_f32_div_1 = 16.0f;
    f32 un_f32_div_2 = 23.0f;
    s32 stack14;
    s32 stack15;
#endif
#if defined(VERSION_JP)
    s32 stack1;
    s32 stack2;
    s32 sp1C4;
    s32 stack3;
    struct hand *sp1BC;
    s32 stack4;
    s32 sp1B4;
    struct sfx2 sp1B0;
    s32 stack5;
    struct WeaponStats *weapon_stats;
    s32 sp1A4;
    s32 sp1A0;
    f32 sp19C;
    s32 stat_2;
    s32 stat_3;
    s32 stat_4;
    f32 sp198;
    s32 stack14;
    f32 sp190;
    f32 sp18C;
    s32 sp188;
    f32 sp184;
    s32 stack7;
    s32 stack8;
    s32 sp178;
    f32 sp174;
    s32 stack9;
    s32 stack10;
    Mtxf sp12C;
    f32 sp128;
    s32 stack11;
    Mtxf spE4;
    s32 stack12;
    f32 tempf;
    Mtxf sp9C;
    f32 sp98;
    f32 sp94;
    struct hand *handptr;
    f32 sp8C;
    f32 sp88;
    enum ITEM_IDS temp_v0_3;
    struct sfx3 sp7C;
    enum ITEM_IDS var_s1;
    Weapon1PTransformKeyframe *sp74;
    struct PropRecord *temp_v0_8;
    f32 temp_f0_2;
    u32 var_a0_2;
    f32 temp_v1_9;
    struct hand *temp_v1_5;
    f32 un_f32_num = 0.0f;
    f32 un_f32_div_1 = 16.0f;
    f32 un_f32_div_2 = 23.0f;
    s32 stack15;
#endif
#if defined(VERSION_EU)
    s32 stack1;
    s32 stack2;
    s32 sp1C4;
    s32 stack3;
    struct hand *sp1BC;
    s32 stack4;
    s32 sp1B4;
    struct sfx2 sp1B0;
    s32 stack5;
    struct WeaponStats *weapon_stats;
    s32 sp1A4;
    s32 sp1A0;
    f32 sp19C;
    s32 stat_2;
    s32 stat_3;
    s32 stat_4;
    f32 sp198;
    s32 stack14;
    f32 sp190;
    f32 sp18C;
    s32 sp188;
    f32 sp184;
    s32 stack7;
    s32 stack8;
    s32 sp178;
    f32 sp174;
    s32 stack9;
    s32 stack10;
    Mtxf sp12C;
    f32 sp128;
    s32 stack11;
    Mtxf spE4;
    s32 stack12;
    f32 tempf;
    Mtxf sp9C;
    f32 sp98;
    f32 sp94;
    struct hand *handptr;
    f32 sp8C;
    f32 sp88;
    enum ITEM_IDS temp_v0_3;
    struct sfx3 sp7C;
    enum ITEM_IDS var_s1;
    Weapon1PTransformKeyframe *sp74;
    struct PropRecord *temp_v0_8;
    f32 temp_f0_2;
    u32 var_a0_2;
    f32 temp_v1_9;
    struct hand *temp_v1_5;
    f32 un_f32_num = 0.0f;
    f32 un_f32_div_1 = 13.0f;
    f32 un_f32_div_2 = 19.0f;
    s32 stack15;
#endif

    handptr = &g_CurrentPlayer->hands[hand];
    var_s1 = get_item_in_hand_or_watch_menu(hand);
    sp1C4 = get_ammo_type_for_weapon(var_s1);

    handptr->field_884 = handptr->weapon_hold_time;
    handptr->weapon_hold_time = triggerOn;

    if (triggerOn == 0)
    {
        handptr->field_888 = 1;
    }

    handptr->weapon_firing_status = 0;
    handptr->field_87D = 0;

    if (g_ClockTimer > 0)
    {
        handptr->field_890 += g_ClockTimer;
        handptr->field_88C += 1;
    }

    handptr->field_92C = 0;

    if (handptr->weapon_action_state == GUN_ANIM_STATE_IDLE)
    {
#if defined(VERSION_JP) || defined(VERSION_EU)
        if ((var_s1 == ITEM_LASER) && (handptr->field_888 != 0))
        {
            handptr->field_8A0 = 0;
        }
#endif
        if (
            (handptr->weapon_hold_time != 0)
            && (var_s1 != ITEM_UNARMED)
            && (((bondwalkItemCheckBitflags(var_s1, WEAPONSTATBITFLAG_CLICKY) != 0)) || (handptr->weapon_ammo_in_magazine > 0))
#if defined(VERSION_JP) || defined(VERSION_EU)
            && ((var_s1 != ITEM_LASER) || (handptr->field_8A0 < 0xC8))
#endif
        )
        {
            handptr->weapon_action_state = GUN_ANIM_STATE_TRIGGER_PRESS;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            handptr->field_888 = 0;
        }
        else
        {
            if (handptr->weapon_current_animation != 0)
            {
                handptr->weapon_action_state = handptr->weapon_current_animation;
                handptr->field_890 = 0;
                handptr->field_88C = 0;
            }
        }

        handptr->weapon_current_animation = 0;

        if ((handptr->weapon_action_state == GUN_ANIM_STATE_IDLE)
            && (handptr->weapon_ammo_in_magazine == 0)
            && (sp1C4 != 0))
        {
            if ((lvlGetControlsLockedFlag() == 0) && (g_CurrentPlayer->mpmenuon == 0))
            {
                /**
                 * D_80032458 is always 0 so this branch can never execute.
                 */
                if ((D_80032458 != 0) && (sp1C4 == 1) && (g_CurrentPlayer->ammoheldarr[sp1C4] <= 0))
                {
                    g_CurrentPlayer->ammoheldarr[sp1C4] = 1;
                }

                if (get_ammo_in_hands_weapon(hand) > 0)
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RELOAD_START;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                else
                {
                    if (g_CurrentPlayer->trigger_released != 0)
                    {
                        temp_v0_3 = get_item_in_hand_or_watch_menu(1 - hand);

                        sp1BC = (g_CurrentPlayer->hands - hand) + 1;

                        if ((sp1BC->weapon_action_state == GUN_ANIM_STATE_IDLE)
                            && (sp1BC->weapon_current_animation == 0)
                            && (
                                (temp_v0_3 == ITEM_UNARMED)
                                || ((sp1BC->weapon_ammo_in_magazine == 0)
                                    && ((get_ammo_type_for_weapon(temp_v0_3) != 0))
                                    && ((get_ammo_in_hands_weapon(1 - hand) <= 0)))))
                        {
                            autoadvance_on_deplete_all_ammo();

                            handptr->field_88C = 0;
                            handptr->field_890 = 0;
                            handptr->weapon_action_state = handptr->weapon_current_animation;
                            handptr->weapon_current_animation = 0;

                            sp1BC->field_88C = 0;
                            sp1BC->field_890 = 0;
                            sp1BC->weapon_action_state = sp1BC->weapon_current_animation;
                            sp1BC->weapon_current_animation = 0;
                        }
                    }
                }
            }
        }
    }

    if (handptr->weapon_action_state == GUN_ANIM_STATE_TRIGGER_PRESS)
    {
        switch (var_s1)
        {
        case ITEM_RUGER:
        case ITEM_GRENADELAUNCH:
            if (handptr->field_890 >= WHEN_1_CASE_GRENADELAUNCH_FLD890)
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_FIRE;
                handptr->field_890 = 0;
                handptr->field_88C = 0;
            }
            break;
        case ITEM_CAMERA:
            if (handptr->field_88C == 0)
            {
                currentPlayerSetFadeColour(0, 0, 0, 1.0f);
            }
            else if (handptr->field_890 > 0)
            {
                currentPlayerAdjustFade(8.0f, 0, 0, 0, 0.0f);
                handptr->weapon_action_state = GUN_ANIM_STATE_FIRE;
                handptr->field_890 = 0;
                handptr->field_88C = 0;
            }
            break;
        case ITEM_WPPK:
        case ITEM_WPPKSIL:
        case ITEM_TT33:
        case ITEM_SKORPION:
        case ITEM_AK47:
        case ITEM_UZI:
        case ITEM_MP5K:
        case ITEM_MP5KSIL:
        case ITEM_SPECTRE:
        case ITEM_M16:
        case ITEM_FNP90:
        case ITEM_SHOTGUN:
        case ITEM_AUTOSHOT:
        case ITEM_SNIPERRIFLE:
        case ITEM_GOLDENGUN:
        case ITEM_SILVERWPPK:
        case ITEM_GOLDWPPK:
        case ITEM_LASER:
        case ITEM_WATCHLASER:
        case ITEM_ROCKETLAUNCH:
        case ITEM_TRIGGER:
        case ITEM_TANKSHELLS:
        case ITEM_FLAREPISTOL:
        case ITEM_PITONGUN:
        case ITEM_WATCHMAGNETATTRACT:
            handptr->weapon_action_state = GUN_ANIM_STATE_FIRE;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_TIMEDMINE:
        case ITEM_PROXIMITYMINE:
        case ITEM_REMOTEMINE:
        case ITEM_BOMBCASE:
        case ITEM_PLASTIQUE:
        case ITEM_BUG:
        case ITEM_MICROCAMERA:
        case ITEM_GOLDENEYEKEY:
            handptr->weapon_action_state = GUN_ANIM_STATE_MINE_PLACE;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_KNIFE:
            if (!(randomGetNext() & 1))
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_KNIFE_SLASH1_BEGIN;
            }
            else
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_KNIFE_SLASH2_BEGIN;
            }
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_GRENADE:
            if ((handptr->field_888 != 0) || (handptr->field_890 >= WHEN_1_CASE_GRENADE_FLD890))
            {
                g_CurrentPlayer->last_z_trigger_timer = handptr->field_890;
                handptr->weapon_action_state = GUN_ANIM_STATE_GRENADE_THROW;
                handptr->field_88C = 0;
                handptr->field_890 = 0;
            }
            break;
        case ITEM_FIST:
            if (!(randomGetNext() & 1))
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_PUNCH1_STRIKE;
            }
            else
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_PUNCH2_STRIKE;
            }
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_THROWKNIFE:
            handptr->weapon_action_state = GUN_ANIM_STATE_THROWKNIFE_DRAW;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_TASER:
            tempf = WEAPON_1P_ANIM_TIME(handptr->field_890);
            if (gunSample1PTransform(taserFireKeyFrames, tempf, &handptr->field_8EC, hand) != 0)
            {
                handptr->field_92C = 1;
            }
            else
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_FIRE;
                handptr->field_890 = 0;
                handptr->field_88C = 0;
            }
            break;
        case ITEM_BUNGEE:
        case ITEM_DOORDECODER:
        case ITEM_BOMBDEFUSER:
        case ITEM_LOCKEXPLODER:
        case ITEM_DOOREXPLODER:
        case ITEM_WEAPONCASE:
        case ITEM_SAFECRACKERCASE:
        case ITEM_KEYANALYSERCASE:
        case ITEM_BUGDETECTOR:
        case ITEM_EXPLOSIVEFLOPPY:
        case ITEM_POLARIZEDGLASSES:
        case ITEM_DARKGLASSES:
        case ITEM_CREDITCARD:
        case ITEM_GASKEYRING:
        case ITEM_DATATHIEF:
        case ITEM_WATCHIDENTIFIER:
        case ITEM_WATCHCOMMUNICATOR:
        case ITEM_WATCHGEIGERCOUNTER:
        case ITEM_WATCHMAGNETREPEL:
        case ITEM_DATTAPE:
        case ITEM_KEYCARD:
        case ITEM_KEYYALE:
        case ITEM_KEYBOLT:
            handptr->weapon_action_state = GUN_ANIM_STATE_USE_ITEM;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        case ITEM_SUIT_LF_HAND:
        case ITEM_JOYPAD:
        case ITEM_ROCKETROUND:
        case ITEM_GRENADEROUND:
        case ITEM_TOKEN:
        default:
            handptr->weapon_action_state = GUN_ANIM_STATE_IDLE;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
            break;
        }

        handptr->volley = 0;
    }

    if (handptr->weapon_action_state == GUN_ANIM_STATE_FIRE)
    {
        if ((get_ammo_type_for_weapon(var_s1) == 0) || (handptr->weapon_ammo_in_magazine > 0))
        {
            switch (var_s1)
            {
            case ITEM_CAMERA:
            case ITEM_WATCHMAGNETATTRACT:
                if (handptr->field_88C == 0)
                {
                    handptr->weapon_firing_status = (lvlGetControlsLockedFlag() == 0) && (g_CurrentPlayer->mpmenuon == 0);
                }
                else
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                break;
            case ITEM_WPPK:
            case ITEM_WPPKSIL:
            case ITEM_TT33:
            case ITEM_SHOTGUN:
            case ITEM_AUTOSHOT:
            case ITEM_SNIPERRIFLE:
            case ITEM_RUGER:
            case ITEM_GOLDENGUN:
            case ITEM_SILVERWPPK:
            case ITEM_GOLDWPPK:
            case ITEM_LASER:
            case ITEM_WATCHLASER:
            case ITEM_GRENADELAUNCH:
            case ITEM_ROCKETLAUNCH:
            case ITEM_TRIGGER:
            case ITEM_TANKSHELLS:
            case ITEM_FLAREPISTOL:
            case ITEM_PITONGUN:
                if (handptr->field_88C == 0)
                {
                    if ((getPlayerCount() == 1) || ((checkGamePaused() == 0) && (g_CurrentPlayer->mpmenuon == 0)))
                    {
                        handptr->field_87D = 1;
                    }

                    handptr->weapon_firing_status = (lvlGetControlsLockedFlag() == 0) && (g_CurrentPlayer->mpmenuon == 0);

                    sub_GAME_7F05E808(hand);
                }
                else
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                break;
            case ITEM_SKORPION:
            case ITEM_AK47:
            case ITEM_UZI:
            case ITEM_MP5K:
            case ITEM_MP5KSIL:
            case ITEM_SPECTRE:
            case ITEM_M16:
            case ITEM_FNP90:
                if ((handptr->field_88C == 0)
                    || (handptr->weapon_hold_time != 0)
                    || ((bondwalkItemCheckBitflags(var_s1, WEAPONSTATBITFLAG_BURST_FIRE) != 0)
                        && (currentPlayerGetIsAiming() == 0)
                        && (((s32) handptr->volley % 3) != 0)))
                {
                    if (((s32) handptr->field_88C % bondwalkItemGetAutomaticFiringRate(var_s1)) == 0)
                    {
                        if ((getPlayerCount() == 1) || ((checkGamePaused() == 0) && (g_CurrentPlayer->mpmenuon == 0)))
                        {
                            handptr->field_87D = 1;
                        }

                        handptr->weapon_firing_status = (lvlGetControlsLockedFlag() == 0)
                            && (g_CurrentPlayer->mpmenuon == 0);
                    }
                }
                else
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                break;
            case ITEM_KNIFE:
                if ((handptr->field_88C == 0) || (handptr->weapon_hold_time != 0))
                {
                    handptr->weapon_firing_status = 0;
                    handptr->field_87D = handptr->weapon_firing_status;
                }
                else
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                break;
            case ITEM_TASER:
                if ((handptr->field_88C == 0) || (handptr->weapon_hold_time != 0))
                {
                    gunSample1PTransform(taserRaiseKeyframes, 0.0f, &handptr->field_8EC, hand);

                    handptr->weapon_firing_status = 0;
                    handptr->field_92C = 1;
                    handptr->field_87D = handptr->weapon_firing_status;

                    if (handptr->field_88C == 0)
                    {
                        handptr->weapon_firing_status = (lvlGetControlsLockedFlag() == 0)
                            && (g_CurrentPlayer->mpmenuon == 0);
                    }
                }
                else
                {
                    handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
                    handptr->field_890 = 0;
                    handptr->field_88C = 0;
                }
                break;
            }

            if (handptr->weapon_firing_status != 0)
            {
                if (var_s1 != ITEM_CAMERA)
                {
                    joyRumblePakStart(get_cur_playernum(), 0.1f);

                    if (cur_player_get_control_type() >= 4)
                    {
                        joyRumblePakStart(get_cur_playernum() + getPlayerCount(), 0.1f);
                    }
                }

                handptr->weapon_ammo_in_magazine -= 1;
                handptr->volley += 1;
            }

            if (handptr->weapon_action_state == GUN_ANIM_STATE_FIRE)
            {
                sp1B4 = 0;

                if (bondwalkItemGetSoundTriggerRate(var_s1) > 0)
                {
                    if ((g_CurrentPlayer->hands[1 - hand].field_A50 != g_GlobalTimer)
                        && (handptr->field_A4C < g_GlobalTimer))
                    {
                        handptr->field_A4C = bondwalkItemGetSoundTriggerRate(var_s1) + g_GlobalTimer;
                        sp1B4 = 1;
                    }
                }
                else if (handptr->weapon_firing_status != 0)
                {
                    sp1B4 = 1;
                }

                if ((getPlayerCount() == 1) || ((checkGamePaused() == 0) && (g_CurrentPlayer->mpmenuon == 0)))
                {
                    if (sp1B4 != 0)
                    {
                        if ((handptr->audioHandle != NULL) && (sndGetPlayingState(handptr->audioHandle) != 0))
                        {
                            sndDeactivate(handptr->audioHandle);
                        }

                        if (((struct ALSoundState *)handptr->field_A48 != 0)
                            && (sndGetPlayingState((struct ALSoundState *) handptr->field_A48) != 0))
                        {
                            sndDeactivate((struct ALSoundState *) handptr->field_A48);
                        }

                        if (bondwalkItemGetSound(var_s1) != 0)
                        {
                            if (handptr->audioHandle == NULL)
                            {
                                sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, bondwalkItemGetSound(var_s1), (struct ALSoundState *) &handptr->audioHandle);
                            }
                            else if ((struct ALSoundState *)handptr->field_A48 == 0)
                            {
                                sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, bondwalkItemGetSound(var_s1), (struct ALSoundState *) &handptr->field_A48);
                            }

                            handptr->field_A50 = g_GlobalTimer;
                        }
                    }

                    if (var_s1 == ITEM_WATCHLASER)
                    {
                        sp1B0 = watchlaser_fire_sounds;
                        sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, sp1B0.half[randomGetNext() & 1], NULL);
                    }
                }
            }
        }
        else if (handptr->field_88C > 0)
        {
            handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL1;
            handptr->field_890 = 0;
            handptr->field_88C = 0;
        }
        else
        {
            handptr->weapon_action_state = GUN_ANIM_STATE_DRY_FIRE;
            handptr->field_890 = 0;
            handptr->field_88C = 0;

            if ((getPlayerCount() == 1)
#if defined(VERSION_JP) || defined(VERSION_EU)
                || ((checkGamePaused() == 0) && (g_CurrentPlayer->mpmenuon == 0))
#else
                || (checkGamePaused() == 0)
#endif
               )
            {
                sndPlaySfx((struct ALBankAlt_s *) g_musicSfxBufferPtr, EMPTY_GUN_FIRE_SFX, NULL);
            }
        }
    }

    if (handptr->weapon_action_state == GUN_ANIM_STATE_RECOIL1)
    {
        if (var_s1 == ITEM_TASER)
        {
            tempf = WEAPON_1P_ANIM_TIME(handptr->field_890);
            if (gunSample1PTransform(taserRaiseKeyframes, tempf, &handptr->field_8EC, hand) != 0)
            {
                handptr->field_92C = 1;
            }
            else
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_IDLE;
                handptr->field_890 = 0.0f;
                handptr->field_88C = 0;
            }
        }
        else
        {
            weapon_stats = get_ptr_item_statistics(var_s1);

#if defined(VERSION_US)
            sp1A4 = weapon_stats->b44[0];
            sp1A0 = weapon_stats->b44[1];
#endif
#if defined(VERSION_JP)
            sp1A4 = weapon_stats->b44[0];
            sp1A0 = weapon_stats->b44[1];
            stat_2 = weapon_stats->b44[2];
            stat_3 = weapon_stats->b44[3];
            stat_4 = weapon_stats->SingleFiringRate;
#endif
#if defined(VERSION_EU)
            sp1A4 = ((s32)weapon_stats->b44[0] * 50) / 60;
            sp1A0 = ((s32)weapon_stats->b44[1] * 50) / 60;
            stat_2 = ((s32)weapon_stats->b44[2] * 50) / 60;
            stat_3 = ((s32)weapon_stats->b44[3] * 50) / 60;
            stat_4 = weapon_stats->SingleFiringRate * 50 / 60;
#endif

            if ((
                    (handptr->field_888 != 0)
                    && (handptr->field_890 >= (sp1A4 + sp1A0))
                )
                ||
                (
                    ((weapon_stats->SingleFiringRate >= 0))
                    && (handptr->field_888 == 0)
#if defined(VERSION_US)
                    && (handptr->field_890 >= (sp1A4 + sp1A0 + weapon_stats->SingleFiringRate))
#endif
#if defined(VERSION_JP) ||  defined(VERSION_EU)
                    && (handptr->field_890 >= (sp1A4 + sp1A0 + stat_4))
#endif
                )
               )
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_IDLE;
                handptr->field_890 = 0.0f;
                handptr->field_88C = 0;
            }
            else if (
                (handptr->field_888 != 0)
                && (handptr->weapon_hold_time != 0)

#if defined(VERSION_US)
                && (handptr->field_890 >= weapon_stats->b44[2])
#endif
#if defined(VERSION_JP) ||  defined(VERSION_EU)
                && (handptr->field_890 >= stat_2)
#endif

                && (weapon_stats->b44[3] >= 0)

#if defined(VERSION_US)
                // HACK: registers are swapped
                // addu a1, v1, a0
                && (handptr->field_890 + weapon_stats->b44[3] < (0,sp1A4) + sp1A0)
                && (handptr->field_890 + weapon_stats->b44[3] >= (s32)weapon_stats->b44[2])
#endif
#if defined(VERSION_JP) ||  defined(VERSION_EU)
                && (handptr->field_890 + stat_3 < sp1A4 + sp1A0)
                && (handptr->field_890 + stat_3 >= (s32)stat_2)
#endif
            )
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_RECOIL2;
                handptr->field_890 = 0;
                handptr->field_88C = 0;
#if defined(VERSION_US)
                handptr->field_8A8 = weapon_stats->b44[3];
#endif
#if defined(VERSION_JP) ||  defined(VERSION_EU)
                handptr->field_8A8 = stat_3;
#endif
            }
            else if (handptr->field_890 < sp1A4 + sp1A0)
            {
                sp198 = weapon_stats->RecoilBack;
                sp19C = weapon_stats->RecoilUp;

                if (handptr->field_890 == 0)
                {
                    handptr->field_8C8 = handptr->field_8E8;
                    handptr->field_8BC = handptr->field_8DC;
                    handptr->field_8C0 = handptr->field_8E0;
                    handptr->field_8C4 = handptr->field_8E4;
                }

                if (handptr->field_890 < sp1A4)
                {
                    handptr->field_8D8 = M_TAU_F - ((sp19C * M_TAU_F) / 360.0f);

                    handptr->field_8CC = ((gunSetHorizontalOffset(hand) - handptr->field_A38) * sp198) / 1000.0f;
                    handptr->field_8D0 = 0;
                    handptr->field_8D4 = ((weapon_stats->PosZ - handptr->field_A40) * sp198) / 1000.0f;

                    sp190 = sinf(((f32) handptr->field_890 * M_PI_2F) / (f32) sp1A4);
                }
                else
                {
                    handptr->field_8D8 = M_TAU_F - ((sp19C * M_TAU_F) / 360.0f);

                    handptr->field_8CC = ((gunSetHorizontalOffset(hand) - handptr->field_A38) * sp198) / 1000.0f;
                    handptr->field_8D0 = 0;
                    handptr->field_8D4 = ((weapon_stats->PosZ - handptr->field_A40) * sp198) / 1000.0f;

                    sp190 = (cosf(((f32) (handptr->field_890 - sp1A4) * M_PI_F) / (f32) sp1A0) * 0.5f) + 0.5f;
                }

                temp_f0_2 = sub_GAME_7F06D0CC(handptr->field_8C8, handptr->field_8D8, sp190);

                handptr->field_8E8 = temp_f0_2;
                handptr->field_92C = 1;
                handptr->field_8DC = ((handptr->field_8CC - handptr->field_8BC) * sp190) + handptr->field_8BC;
                handptr->field_8E0 = ((handptr->field_8D0 - handptr->field_8C0) * sp190) + handptr->field_8C0;
                handptr->field_8E4 = ((handptr->field_8D4 - handptr->field_8C4) * sp190) + handptr->field_8C4;

                matrix_4x4_set_rotation_around_x(temp_f0_2, &handptr->field_8EC);
                matrix_4x4_set_position((struct coord3d *)&handptr->field_8DC, &handptr->field_8EC);
            }
        }
    }

    if (handptr->weapon_action_state == GUN_ANIM_STATE_RECOIL2)
    {
        if (handptr->field_890 == 0)
        {
            handptr->field_8C8 = handptr->field_8E8;
            handptr->field_8BC = handptr->field_8DC;
            handptr->field_8C0 = handptr->field_8E0;
            handptr->field_8C4 = handptr->field_8E4;
            handptr->field_8D8 = 0.0f;
            handptr->field_8CC = 0.0f;
            handptr->field_8D0 = 0.0f;
            handptr->field_8D4 = 0.0f;
        }

        if (handptr->field_890 < handptr->field_8A8)
        {
            sp18C = (cosf(((f32) (handptr->field_8A8 - handptr->field_890) * M_PI_2F) / (f32) handptr->field_8A8) * 0.5f) + 0.5f;

            temp_f0_2 = sub_GAME_7F06D0CC(handptr->field_8C8, handptr->field_8D8, sp18C);

            handptr->field_8E8 = temp_f0_2;
            handptr->field_92C = 1;
            handptr->field_8DC = ((handptr->field_8CC - handptr->field_8BC) * sp18C) + handptr->field_8BC;
            handptr->field_8E0 = ((handptr->field_8D0 - handptr->field_8C0) * sp18C) + handptr->field_8C0;
            handptr->field_8E4 = ((handptr->field_8D4 - handptr->field_8C4) * sp18C) + handptr->field_8C4;

            matrix_4x4_set_rotation_around_x(temp_f0_2, &handptr->field_8EC);
            matrix_4x4_set_position((struct coord3d *)&handptr->field_8DC, &handptr->field_8EC);
        }
        else
        {
            handptr->weapon_action_state = GUN_ANIM_STATE_IDLE;
            handptr->field_890 = 0.0f;
            handptr->field_88C = 0;
        }
    }

    if (handptr->weapon_action_state == GUN_ANIM_STATE_DRY_FIRE)
    {
        if (handptr->field_88C == 0)
        {
            sub_GAME_7F05E808(hand);
        }

        if ((handptr->field_888 != 0) || ((handptr->field_888 == 0) && (handptr->field_890 >= WHEN_D_FLD890)))
        {
            handptr->weapon_action_state = GUN_ANIM_STATE_IDLE;
            handptr->field_890 = 0.0f;
            handptr->field_88C = 0;
        }
    }

    sp188 = WHEN_5_SP188_INIT;
    if (handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_LOWER)
    {
        if (getPlayerCount() >= 2)
        {
            sp188 = WHEN_5_SP188_MULTI;
        }

        if (handptr->field_88C == 0)
        {
            if (getPlayerCount() == 1)
            {
                handptr->field_8B0 = WHEN_5_FLD8B0_SP;
            }
            else
            {
                handptr->field_8B0 = WHEN_5_FLD8B0_MULTI;
            }
        }

        if (handptr->field_890 >= sp188)
        {
            g_CurrentPlayer->ammoheldarr[get_ammo_type_for_weapon(var_s1)] += handptr->weapon_ammo_in_magazine;
            handptr->weapon_ammo_in_magazine = 0;

            if (getPlayerCount() >= 2)
            {
                sub_GAME_7F09B368(hand);
            }

            sub_GAME_7F05FB00(hand);

            handptr->weapon_action_state = GUN_ANIM_STATE_SWITCH_SWAP;

            if (bondinvItemAvailable(ITEM_SNIPERRIFLE) != 0)
            {
                g_CurrentPlayer->cur_item_weapon_getname = ITEM_SNIPERRIFLE;
            }
            else
            {
                g_CurrentPlayer->cur_item_weapon_getname = ITEM_FIST;
            }
        }
        else
        {
            sp184 = ((f32) handptr->field_890 * M_LN2F) / (f32) sp188;
            handptr->field_92C = 1;

            matrix_4x4_set_rotation_around_x(sp184, &handptr->field_8EC);

            handptr->field_8EC.m[3][0] = 0.0f;
            handptr->field_8EC.m[3][1] = (1.0f - cosf(sp184)) * -60.0f;
            handptr->field_8EC.m[3][2] = sinf(sp184) * 15.0f;
        }
    }

    if ((handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_SWAP) || (handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_HOLD))
    {
        if ((handptr->weapon_animation_trigger == 0) || (handptr->field_890 >= handptr->field_8B0))
        {
            if (handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_SWAP)
            {
                temp_v1_5 = (g_CurrentPlayer->hands - hand) + 1;

                if ((temp_v1_5->weapon_action_state != GUN_ANIM_STATE_SWITCH_SWAP) && (temp_v1_5->weapon_action_state != GUN_ANIM_STATE_SWITCH_LOWER))
                {
                    if (
                        (temp_v1_5->weapon_current_animation != 5)
                        && (temp_v1_5->weapon_action_state != GUN_ANIM_STATE_WATCH_LOWER)
                        && (temp_v1_5->weapon_action_state != GUN_ANIM_STATE_WATCH_SWAP)
                        && (temp_v1_5->weapon_action_state != GUN_ANIM_STATE_WATCH_RAISE)
                        && (temp_v1_5->weapon_current_animation != 0xE))
                    {
                        if (hand == GUNRIGHT)
                        {
                            if (bondinvItemAvailableForHand(handptr->weapon_next_weapon, getCurrentPlayerWeaponId(GUNLEFT)) == 0)
                            {
                                currentPlayerEquipWeaponWrapper(GUNLEFT, 0);
                            }
                        }
                        else if (bondinvItemAvailableForHand(getCurrentPlayerWeaponId(GUNRIGHT), handptr->weapon_next_weapon) == 0)
                        {
                            handptr->weapon_next_weapon = ITEM_UNARMED;
                        }
                    }
                }
                currentPlayerUnEquipWeaponWrapper(hand, handptr->weapon_next_weapon);
                var_s1 = get_item_in_hand_or_watch_menu(hand);
                handptr->weapon_action_state = GUN_ANIM_STATE_SWITCH_HOLD;
            }
            else if (Gun_hand_without_item(hand) != 0)
            {
                handptr->weapon_action_state = GUN_ANIM_STATE_SWITCH_RAISE;
                handptr->field_890 = 0.0f;
                handptr->field_88C = 0;
            }
        }

        if ((handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_SWAP) || (handptr->weapon_action_state == GUN_ANIM_STATE_SWITCH_HOLD))
        {
            handptr->field_92C = 1;
            matrix_4x4_set_rotation_around_x(M_LN2F, &handptr->field_8EC);
            handptr->field_8EC.m[3][0] = 0.0f;
            handptr->field_8EC.m[3][1] = (1.0f - cosf(M_LN2F)) * -60.0f;
            handptr->field_8EC.m[3][2] = sinf(M_LN2F) * 15.0f;
        }
    }
