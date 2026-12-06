
/**
 * Address 0x7F091AAC.
 */
void cheatButtonTurnOnCheatForPlayers(CHEAT_ID cheatindex)
{
    u32 cheat_mask;
    s32 starting_player_number;
    s32 numplayers;
    s32 i;

    cheat_mask = g_CheatInfo[cheatindex - 1].maskfield;
    starting_player_number = get_cur_playernum();
    numplayers = getPlayerCount();

    if (numplayers == 1)
    {
        cheatButtonHandleCheatsTurnedOn(cheatindex);
    }
    else
    {
        if (cheat_mask & CHEAT_MASK_MPGAME)
        {
            if (cheat_mask & CHEAT_MASK_GLOBAL)
            {
                cheatButtonHandleCheatsTurnedOn(cheatindex);
            }
            else
            {
                for(i=0; i<numplayers; i++)
                {
                    set_cur_player(i);
                    cheatButtonHandleCheatsTurnedOn(cheatindex);
                }

                set_cur_player(starting_player_number);
            }
        }
    }

    return;
}



/**
 * Address 0x7F091B64 (VERSION_US)
 * Address 0x7F092644 (VERSION_JP)
 * Address 0x7F090FE4 (VERSION_EU)
 */
void cheatButtonHandleCheatsTurnedOn(CHEAT_ID cheat_id)
{
    s32 mask;
    s32 current_player_number;
    s32 player_count;

    mask = g_CheatInfo[cheat_id - 1].maskfield;
    current_player_number = get_cur_playernum();
    player_count = getPlayerCount();

    if ((mask & CHEAT_MASK_SHOW_TEXT) == 0)
    {
        if ((mask & CHEAT_MASK_GLOBAL) == 0)
        {
            g_CheatPlayerTextRelated[cheat_id] |= (1 << current_player_number);
        }
        else
        {
            g_CheatPlayerTextRelated[cheat_id] = (1 << player_count) - 1;
        }
    }

    switch (cheat_id)
    {
        case CHEAT_EXTRA_MP_CHARS:
            unlock_all_mp_chars();
            return;

        case CHEAT_INVINCIBILITY:
            if (!get_bondata_invincible_flag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_0F_INVINCIBILITYON_LF)));
                set_bondata_invincible_flag(TRUE);
                return;
            }
            return;

        case CHEAT_ALLGUNS:
            if (!bondinvGetAllGunsFlag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_10_ALLGUNSON_LF)));
                bondinvSetAllGunsFlag(TRUE);
                return;
            }
            return;

        case CHEAT_MAXAMMO:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_11_MAXIMUMAMMO_LF)));
            set_max_ammo_for_cur_player();
            return;

        case CHEAT_DEACTIVATE_INVINCIBILITY:
            {
                s32 i;
                s32 flag=0;
                if (player_count >= 2)
                {
                    i=0;
                    for (; i<player_count; i++)
                    {
                        if (i != current_player_number)
                        {
                            set_cur_player(i);
                            if (get_bondata_invincible_flag())
                            {
                                set_bondata_invincible_flag(FALSE);
                                flag = TRUE;
                            }
                        }

                        set_cur_player(current_player_number);
                    }

                    if (flag)
                    {
                        sndPlaySfx(g_musicSfxBufferPtr, CAMERA_BEEP1_SFX, 0); //cheat.c line 468
                        return;
                    }

                    return;
                }
            }
            return;

        case CHEAT_LINEMODE:
            set_debug_VisCVG_flag(TRUE);
            return;

        case CHEAT_2X_HEALTH:
            if ((g_CurrentPlayer->actual_health == 1.0f) || (g_CurrentPlayer->bondhealth < 1.0f))
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_12_SUPER2XHEALTH_LF)));
                g_CurrentPlayer->bondhealth = 1.0f;
                g_CurrentPlayer->actual_health = 2.0f;
            }
            return;

        case CHEAT_2X_ARMOR:
            if ((g_CurrentPlayer->actual_armor == 1.0f) || (g_CurrentPlayer->bondarmour < 1.0f))
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_13_SUPER2XARMOUR_LF)));
#if defined(BUGFIX_R1)
                if(TRUE)
                {
                    // removed
                }
#endif
                g_CurrentPlayer->bondarmour = 1.0f;
                g_CurrentPlayer->actual_armor = 2.0f;
            }
            return;

        case CHEAT_INVISIBILITY:
            if (bondviewGetVisibleToGuardsFlag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_14_INVISIBILITYON_LF)));
                bondviewSetVisibleToGuardsFlag(FALSE);
                return;
            }
            return;

        case CHEAT_INFINITE_AMMO:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_16_INFINITEAMMOON_LF)));
            /**
            * Note: the lvlRender in lvl.c checks if infinite ammo is on then calls set_max_ammo_for_cur_player
            */
            return;

        case CHEAT_DK_MODE:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_17_DKMODEON_LF)));
            cheatButtonSetDkMode(TRUE);
            return;

        case CHEAT_EXTRA_WEAPONS:
            if (player_count == 1)
            {
                s32 vvv;

                vvv = bondinvAddInvItem(ITEM_RUGER);
                vvv += bondinvAddInvItem(ITEM_LASER);
                vvv += bondinvAddInvItem(ITEM_GOLDENGUN);
                vvv += bondinvAddInvItem(ITEM_SILVERWPPK);
                vvv += bondinvAddInvItem(ITEM_GOLDWPPK);

                give_cur_player_ammo(AMMO_MAGNUM, get_max_ammo_for_type(AMMO_MAGNUM));
                give_cur_player_ammo(AMMO_GGUN, get_max_ammo_for_type(AMMO_GGUN));
                give_cur_player_ammo(AMMO_9MM, get_max_ammo_for_type(AMMO_9MM));

                if (vvv > 0)
                {
                    HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_18_EXTRAWEAPONS_LF)));
                }
                return;
            }
            return;

        case CHEAT_TINY_BOND:
            if ((player_count == 1) && (g_playerPerm->player_perspective_height == 1.0f))
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_19_TINYBONDON_LF)));
                g_playerPerm->player_perspective_height = 0.5f;

                if (g_CurrentPlayer->bodyModel != NULL)
                {
                    modelSetScale((struct Model *)g_CurrentPlayer->bodyModel, ((struct Model *)g_CurrentPlayer->bodyModel)->scale * 0.5f);
                }
                return;
            }
            return;

        case CHEAT_PAINTBALL:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1A_PAINTBALMODEON_LF)));
            return;

        case CHEAT_10X_HEALTH:
            if ((g_CurrentPlayer->actual_health == 1.0f) || (g_CurrentPlayer->bondhealth < 1.0f))
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1B_SUPER10XHEALTH_LF)));
#if defined(BUGFIX_R1)
                if(TRUE)
                {
                    // removed
                }
#endif
                g_CurrentPlayer->bondhealth = 1.0f;
                g_CurrentPlayer->actual_health = 10.0f;
                return;
            }
            return;

        case CHEAT_MAGNUM:
            if (player_count == 1)
            {
                bondinvAddInvItem(ITEM_RUGER);
                give_cur_player_ammo(AMMO_MAGNUM, get_max_ammo_for_type(AMMO_MAGNUM));
                return;
            }
            return;

        case CHEAT_LASER:
            if (player_count == 1)
            {
                bondinvAddInvItem(ITEM_LASER);
                return;
            }
            return;

        case CHEAT_GOLDEN_GUN:
            if (player_count == 1)
            {
                bondinvAddInvItem(ITEM_GOLDENGUN);
                give_cur_player_ammo(AMMO_GGUN, get_max_ammo_for_type(AMMO_GGUN));
                return;
            }
            return;

        case CHEAT_SILVER_PP7:
            if (player_count == 1)
            {
                bondinvAddInvItem(ITEM_SILVERWPPK);
                give_cur_player_ammo(AMMO_9MM, get_max_ammo_for_type(AMMO_9MM));
                return;
            }
            return;

        case CHEAT_GOLD_PP7:
            if (player_count == 1)
            {
                bondinvAddInvItem(ITEM_GOLDWPPK);
                give_cur_player_ammo(AMMO_9MM, get_max_ammo_for_type(AMMO_9MM));
                return;
            }
            return;

        case CHEAT_BONDPHASE:
            currentPlayerStartChrFade(300.0f, 0.05f);
            return;

        case CHEAT_TURBO_MODE:
            if (!get_debug_fast_bond_flag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1D_FASTMODEON_LF)));
                set_debug_fast_bond_flag(TRUE);
                return;
            }
            return;
        /* easter egg leftover, original usage of string mentioned in an interview
        case CHEAT_NO_RADAR_MP:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1C_HAPPYNOWKARL_LF)));
            return;
        //*/
        case CHEAT_DEBUG_POS:
            if (!get_debug_testingmanpos_flag())
            {
                set_debug_testingmanpos_flag(TRUE);
                return;
            }
            return;

        case CHEAT_FAST_ANIMATION:
            if (getAnimationRate() < 4.0f)
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_34_FASTMOTION_LF)));
                setAnimationRate(4.0f);
                return;
            }
            return;

        case CHEAT_SLOW_ANIMATION:
            if (getAnimationRate() > 0.25f)
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_32_SLOWMOTION_LF)));
                setAnimationRate(0.25);
                return;
            }
            return;

        case CHEAT_2X_ROCKET_LAUNCHER:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                bondinvAddInvItem(ITEM_ROCKETLAUNCH);
#endif
                bondinvAddDoublesInvItem(ITEM_ROCKETLAUNCH, ITEM_ROCKETLAUNCH);
                give_cur_player_ammo(AMMO_ROCKETS, get_max_ammo_for_type(AMMO_ROCKETS));
                return;
            }
            return;

        case CHEAT_2X_GRENADE_LAUNCHER:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                bondinvAddInvItem(ITEM_GRENADELAUNCH);
#endif
                bondinvAddDoublesInvItem(ITEM_GRENADELAUNCH, ITEM_GRENADELAUNCH);
                give_cur_player_ammo(AMMO_GRENADEROUND, get_max_ammo_for_type(AMMO_GRENADEROUND));
                return;
            }
            return;

        case CHEAT_2X_RCP90:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                bondinvAddInvItem(ITEM_FNP90);
#endif
                bondinvAddDoublesInvItem(ITEM_FNP90, ITEM_FNP90);
                give_cur_player_ammo(AMMO_9MM, get_max_ammo_for_type(AMMO_9MM));
                return;
            }
            return;

        case CHEAT_2X_THROWING_KNIFE:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                bondinvAddInvItem(ITEM_THROWKNIFE);
#endif
                bondinvAddDoublesInvItem(ITEM_THROWKNIFE, ITEM_THROWKNIFE);
                give_cur_player_ammo(AMMO_KNIFE, get_max_ammo_for_type(AMMO_KNIFE));
                return;
            }
            return;

        case CHEAT_2X_HUNTING_KNIFE:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                if (j_text_trigger)
                {
                    bondinvAddInvItem(ITEM_ROCKETLAUNCH);
                    bondinvAddInvItem(ITEM_SNIPERRIFLE);
                    bondinvAddDoublesInvItem(ITEM_SNIPERRIFLE, ITEM_ROCKETLAUNCH);
                    give_cur_player_ammo(AMMO_ROCKETS, get_max_ammo_for_type(AMMO_ROCKETS));
                    give_cur_player_ammo(ITEM_THROWKNIFE, get_max_ammo_for_type(ITEM_THROWKNIFE));
                    return;
                }
                bondinvAddInvItem(ITEM_KNIFE);
#endif
                bondinvAddDoublesInvItem(ITEM_KNIFE, ITEM_KNIFE);
                return;
            }
            return;

        case CHEAT_2X_LASER:
            if (player_count == 1)
            {
#if defined(BUGFIX_R1)
                bondinvAddInvItem(ITEM_LASER);
#endif
                bondinvAddDoublesInvItem(ITEM_LASER, ITEM_LASER);
                return;
            }
            return;

        case CHEAT_UNLOCK_PAINTBALL: /* fall through */
        case CHEAT_UNLOCK_INVINCIBLE:
        case CHEAT_UNLOCK_DKMODE:
        case CHEAT_UNLOCK_2XGL:
        case CHEAT_UNLOCK_2XRL:
        case CHEAT_UNLOCK_TURBO:
        case CHEAT_UNLOCK_NORADAR:
        case CHEAT_UNLOCK_TINY:
        case CHEAT_UNLOCK_2XTKNIFE:
        case CHEAT_UNLOCK_FAST:
        case CHEAT_UNLOCK_INVIS:
        case CHEAT_UNLOCK_ENEMYRL:
        case CHEAT_UNLOCK_SLOW:
        case CHEAT_UNLOCK_SILVERPPK:
        case CHEAT_UNLOCK_2XHKNIFE:
        case CHEAT_UNLOCK_INFAMMO:
        case CHEAT_UNLOCK_2XFNP0:
        case CHEAT_UNLOCK_GOLDPPK:
        case CHEAT_UNLOCK_2XLASER:
        case CHEAT_UNLOCK_ALLGUNS:
            {
                s32 val = cheat_id - CHEAT_UNLOCK_PAINTBALL;
                if ((selected_folder_num >= 0) && (selected_folder_num < 4))
                {
                    fileSaveFolderUnlockCheat(selected_folder_num, val);
                    sndPlaySfx(g_musicSfxBufferPtr, CAMERA_BEEP1_SFX, 0);
                    return;
                }
            }
            return;

        case CHEAT_UNLOCK_DAM:  /* fall through */
        case CHEAT_UNLOCK_FACILITY:
        case CHEAT_UNLOCK_RUNWAY:
        case CHEAT_UNLOCK_SURFACE:
        case CHEAT_UNLOCK_BUNKER:
        case CHEAT_UNLOCK_SILO:
        case CHEAT_UNLOCK_FRIGATE:
        case CHEAT_UNLOCK_SURFACE2:
        case CHEAT_UNLOCK_BUNKER2:
        case CHEAT_UNLOCK_STATUE:
        case CHEAT_UNLOCK_ARCHIVES:
        case CHEAT_UNLOCK_STREETS:
        case CHEAT_UNLOCK_DEPOT:
        case CHEAT_UNLOCK_TRAIN:
        case CHEAT_UNLOCK_JUNGLE:
        case CHEAT_UNLOCK_CONTROL:
        case CHEAT_UNLOCK_CAVERNS:
        case CHEAT_UNLOCK_CRADLE:
        case CHEAT_UNLOCK_AZTEK:
        case CHEAT_UNLOCK_EGYPT:
            {
                s32 max = cheat_id - CHEAT_UNLOCK_DAM;
                s32 stagenum;
                s32 unlock_count;
                if (selected_folder_num >= 0 && selected_folder_num < 4)
                {
                    unlock_count = 0;
                    stagenum = 0;
                    for (; stagenum < max; stagenum++)
                    {
                        if (fileIsStageUnlockedAtDifficulty(selected_folder_num, stagenum, DIFFICULTY_AGENT) == 3)
                        {
                            unlock_count++;
                        }
                    }

                    if (max - 1 == (unlock_count))
                    {
                        fileUnlockStageInFolderAtDifficulty(selected_folder_num, max - 1, DIFFICULTY_AGENT, 0x5F5E0FF);
                        sndPlaySfx(g_musicSfxBufferPtr, CAMERA_BEEP1_SFX, 0);
                    }
                }
            }
            return;

        default:
            #ifdef DEBUG
            osSyncPrintf("Dodgy Cheat Number\n");
            #endif
            return;
    }
}



/**
 * Address 0x7F092438 (all versions)
 */
void cheatButtonHandleCheatsTurnedOff(CHEAT_ID cheat_id)
{
    s32 mask;
    s32 current_player_number;
    s32 player_count;

    mask = g_CheatInfo[cheat_id - 1].maskfield;
    current_player_number = get_cur_playernum();
    player_count = getPlayerCount();

    if ((mask & CHEAT_MASK_SHOW_TEXT) == 0)
    {
        if ((mask & CHEAT_MASK_GLOBAL) == 0)
        {
            g_CheatPlayerTextRelated[cheat_id] &= ~(1 << current_player_number);
        }
        else
        {
            g_CheatPlayerTextRelated[cheat_id] = 0;
        }
    }

    switch (cheat_id)
    {
        case CHEAT_INVINCIBILITY:
            if (get_bondata_invincible_flag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1E_INVINCIBILITYOFF_LF)));
                set_bondata_invincible_flag(FALSE);
                return;
            }
            return;

        case CHEAT_ALLGUNS:
            if (bondinvGetAllGunsFlag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_1F_ALLGUNSOFF_LF)));
                bondinvSetAllGunsFlag(FALSE);
                return;
            }
            return;

        case CHEAT_LINEMODE:
            set_debug_VisCVG_flag(FALSE);
            return;

        case CHEAT_INVISIBILITY:
            if (!bondviewGetVisibleToGuardsFlag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_20_INVISIBILITYOFF_LF)));
                bondviewSetVisibleToGuardsFlag(TRUE);
                return;
            }
            return;

        case CHEAT_INFINITE_AMMO:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_22_INFINITEAMMOOFF_LF)));
            return;

        case CHEAT_DK_MODE:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_23_DKMODEOFF_LF)));
            cheatButtonSetDkMode(FALSE);
            return;

        case CHEAT_TINY_BOND:
            if ((player_count == 1) && (g_playerPerm->player_perspective_height != 1.0f))
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_24_TINYBONDOFF_LF)));
                g_playerPerm->player_perspective_height = 1.0f;
                if (g_CurrentPlayer->bodyModel)
                {
                    modelSetScale(g_CurrentPlayer->bodyModel, 2.0f * ((struct Model *)g_CurrentPlayer->bodyModel)->scale);
                }
                return;
            }
            return;

        case CHEAT_PAINTBALL:
            HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_25_PAINTBALLMODEOFF_LF)));
            return;

        case CHEAT_BONDPHASE:
            currentPlayerStartChrFade(300.0f, 1.0f);
            return;

        case CHEAT_TURBO_MODE:
            if (get_debug_fast_bond_flag())
            {
                HUDMESSAGEBOTTOM((char *)langGet(getStringID(LMISC, MISC_STR_27_FASTMODEOFF_LF)));
                set_debug_fast_bond_flag(FALSE);
                return;
            }
            return;

        case CHEAT_DEBUG_POS:
            if (get_debug_testingmanpos_flag())
            {
                set_debug_testingmanpos_flag(FALSE);
            }
            return;


        case CHEAT_EXTRA_MP_CHARS:
        case CHEAT_MAXAMMO:
        case CHEAT_DEBUG_UNK5:
        case CHEAT_DEACTIVATE_INVINCIBILITY:
        case CHEAT_2X_HEALTH:
        case CHEAT_2X_ARMOR:
        case CHEAT_EXTRA_WEAPONS:
        case CHEAT_10X_HEALTH:
        case CHEAT_MAGNUM:
        case CHEAT_LASER:
        case CHEAT_GOLDEN_GUN:
        case CHEAT_SILVER_PP7:
        case CHEAT_GOLD_PP7:
        case CHEAT_NO_RADAR_MP:
        case CHEAT_FAST_ANIMATION:
        case CHEAT_SLOW_ANIMATION:
        case CHEAT_ENEMY_ROCKETS:
        case CHEAT_2X_ROCKET_LAUNCHER:
        case CHEAT_2X_GRENADE_LAUNCHER:
        case CHEAT_2X_RCP90:
        case CHEAT_2X_THROWING_KNIFE:
        case CHEAT_2X_HUNTING_KNIFE:
        case CHEAT_2X_LASER:
        case CHEAT_UNLOCK_PAINTBALL:
        case CHEAT_UNLOCK_INVINCIBLE:
        case CHEAT_UNLOCK_DKMODE:
        case CHEAT_UNLOCK_2XGL:
        case CHEAT_UNLOCK_2XRL:
        case CHEAT_UNLOCK_TURBO:
        case CHEAT_UNLOCK_NORADAR:
        case CHEAT_UNLOCK_TINY:
        case CHEAT_UNLOCK_2XTKNIFE:
        case CHEAT_UNLOCK_FAST:
        case CHEAT_UNLOCK_INVIS:
        case CHEAT_UNLOCK_ENEMYRL:
        case CHEAT_UNLOCK_SLOW:
        case CHEAT_UNLOCK_SILVERPPK:
        case CHEAT_UNLOCK_2XHKNIFE:
        case CHEAT_UNLOCK_INFAMMO:
        case CHEAT_UNLOCK_2XFNP0:
        case CHEAT_UNLOCK_GOLDPPK:
        case CHEAT_UNLOCK_2XLASER:
        case CHEAT_UNLOCK_ALLGUNS:
        case CHEAT_UNLOCK_DAM:
        case CHEAT_UNLOCK_FACILITY:
        case CHEAT_UNLOCK_RUNWAY:
        case CHEAT_UNLOCK_SURFACE:
        case CHEAT_UNLOCK_BUNKER:
        case CHEAT_UNLOCK_SILO:
        case CHEAT_UNLOCK_FRIGATE:
        case CHEAT_UNLOCK_SURFACE2:
        case CHEAT_UNLOCK_BUNKER2:
        case CHEAT_UNLOCK_STATUE:
        case CHEAT_UNLOCK_ARCHIVES:
        case CHEAT_UNLOCK_STREETS:
        case CHEAT_UNLOCK_DEPOT:
        case CHEAT_UNLOCK_TRAIN:
        case CHEAT_UNLOCK_JUNGLE:
        case CHEAT_UNLOCK_CONTROL:
        case CHEAT_UNLOCK_CAVERNS:
        case CHEAT_UNLOCK_CRADLE:
        case CHEAT_UNLOCK_AZTEK:
        case CHEAT_UNLOCK_EGYPT:

        default:
#ifdef DEBUG
            osSyncPrintf("Dodgy Cheat Number\n");
#endif

        break;
    }

}




/**
 * Address 0x7F0926C0.
 */
void cheatDisableAllCheats(void)
{
    s32 numplayers;
    s32 starting_player_number;
    s32 i;
    s32 j;

    numplayers = getPlayerCount();
    starting_player_number = get_cur_playernum();

    for (i=0; i<numplayers; i++)
    {
        set_cur_player(i);

        for (j=1; j<CHEAT_INVALID; j++)
        {
            if ((g_CheatInfo[j - 1].maskfield & CHEAT_MASK_TOGGLE) && (cheatIsActive(j)))
            {
                cheatButtonHandleCheatsTurnedOff(j);
            }
        }
    }

    set_cur_player(starting_player_number);
}





/**
 * Address 0x7F092774.
 */
char *cheatGetMenuTextPointer(CHEAT_ID cheat_id)
{
    u16 strID;

    strID = g_CheatInfo[cheat_id - 1].text_bank_id;

    if (strID != 0)
    {
        return langGet((s32) strID);
    }

    return langGet(getStringID(LMISC, MISC_STR_28_NONAME));
}



/**
 * Address 0x7F0927BC.
 */
bool cheatIsActive(CHEAT_ID cheat)
{
    return ((bool) (u8) g_CheatPlayerTextRelated[cheat] >> get_cur_playernum()) & 1;
}




/**
 * Address 0x7F0927F4.
 */
void cheatButtonSetDkMode(CHEAT_ID cheat_id)
{
    s32 numslots;
    s32 i;
    f32 scale;
    Model *model;
    ChrRecord* guard = g_ChrSlots;

    numslots = get_numguards();

    if (cheat_id)
    {
        scale = 0.8f;
    }
    else
    {
        scale = 1.25f;
    }

    for (i=0; i<numslots; i++, guard++)
    {

#if defined(VERSION_US)
        model = (Model*)guard->model;
        if (model)
        {
            modelSetScale(model, model->scale * scale);
        }
#else
        if (guard->model && chrCanUseDKModeScaling(guard->bodynum, guard->headnum))
        {
            model = (Model*)guard->model;
            modelSetScale(model, model->scale * scale);
        }
#endif
    }
}
#ifdef DEBUG
void cheatResetText()
{
    int i;
    for (i = 0; i < CHEAT_MAX; i++)
    {
        g_CheatPlayerTextRelated[i] = 0;
    }
}

void cheatResetPlayerDisplay()
{
    g_CurrentPlayer->count_of_something     = 0;
    g_CurrentPlayer->can_display_cheat_text = 0;
}
#endif
