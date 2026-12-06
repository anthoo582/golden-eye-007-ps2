
/**
 * Check if cradle has been completed in any folder
 *
 * @return bool
 */
bool fileIsCradleCompletedAnyFolder(void)
{
    s32 folder;

    for (folder = FOLDER1; folder < MAX_FOLDER_COUNT; folder++)
    {
        if ( fileIsCradleCompletedForFolder(folder))
        {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Check if aztec has been completed in any folder at secret or 00 difficulty
 *
 * @return bool
 */
bool check_aztec_completed_any_folder_secret_00(void)
{
    s32 folder;

    for (folder = FOLDER1; folder < MAX_FOLDER_COUNT; folder++)
    {
        if ( fileIsAztecCompletedOnSecretOr00ForFolder(folder))
        {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Check if Egypt has been completed in any folder at secret or 00 difficulty
 *
 * @return bool
 */
bool fileIsEgyptCompletedOn00AnyFolder(void)
{
    s32 folder;

    for (folder = FOLDER1; folder < MAX_FOLDER_COUNT; folder++)
    {
        if ( fileIsEgyptCompletedOn00ForFolder(folder))
        {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Get bond for folder
 *
 * @param folder
 * @return u8
 */
u8 fileGetBondForFolder(u32 folder)
{
#ifdef ALL_BONDS
    //likely code based on behavior
    if ((folder >= FOLDER1) && (folder < MAX_FOLDER_COUNT))
    {
        return save_selected_bond[folder];
    }
#endif

    return BOND_BROSNAN;
}

/**
 * Set the selected bond to folder object
 *
 * @param folder
 * @param bond
 */
void fileSetSelectedBondTofolder(s32 folder, s32 bond)
{
    if (folder < FOLDER1 || folder > FOLDER4)
    {
        return;
    }
#ifdef ALL_BONDS
    save_selected_bond[folder] = bond;
#else
    save_selected_bond[folder] = BOND_BROSNAN;
#endif
}

/**
 *
 *
 * @param unused
 */
void sub_GAME_7F01EBF4(u32 unused)
{
    return;
}

/**
 *
 *
 * @param unused
 */
void sub_GAME_7F01EBFC(u32 unused)
{
    return;
}

/**
 * Delete save at foldernum
 *
 * @param foldernum
 */
void fileDeleteSaveForFolder(s32 foldernum)
{
    save_data *save;
    LEVEL_SOLO_SEQUENCE levelid;
    DIFFICULTY difficulty;

    if (foldernum >= FOLDER1 && foldernum < MAX_FOLDER_COUNT)
    {
        save = fileGetSaveForFoldernum(foldernum);
        if (save)
        {
            fileGetHighestStageDifficultyCompletedForFolder(foldernum, &levelid, &difficulty);
            if ((levelid >= SP_LEVEL_DAM) && (difficulty >= DIFFICULTY_AGENT))
            {
                save_data new_save = BLANKSAVEDATA;
                *save = new_save;
                fileSetSaveFoldernum(save, foldernum);
                fileSetSaveFlagDoReset(save, FALSE);
                fileSetSelectedBond(save, foldernum);
                fileSetSelectedBondTofolder(foldernum, foldernum);
                fileWriteSave(save);
            }
        }
    }
}

/**
 *
 *
 * Resetting times??
 * @param folder
 */
void fileInitializeAllTimes(u32 folder)
{
    save_data *save;
    LEVEL_SOLO_SEQUENCE levelid;
    DIFFICULTY difficulty;

    save = fileGetSaveForFoldernum(folder);

    for (levelid = SP_LEVEL_DAM; levelid < SP_LEVEL_MAX; levelid++)
    {
        for(difficulty = DIFFICULTY_AGENT; difficulty < DIFFICULTY_007; difficulty++)
        {
            fileCheckSaveStageDifficultyTime(save, levelid, difficulty, 99999999);
        }
    }
}

/**
 * Copy save
 *
 * Copies selected save to the first free slot
 * if no free slot, do nothing
 * @param foldernum Current folder number
 */
void fileCopyFolderToFirstFree(s32 foldernum)
{
    save_data* save;
    LEVEL_SOLO_SEQUENCE levelid;
    DIFFICULTY difficulty;
    s32 other;

    if ((foldernum >= FOLDER1) && (foldernum < MAX_FOLDER_COUNT))
    {
        save = fileGetSaveForFoldernum(foldernum);
        if (save)
        {
            fileGetHighestStageDifficultyCompletedForFolder(foldernum, &levelid, &difficulty);
            if (levelid >= SP_LEVEL_DAM)
            {
                if (difficulty >= DIFFICULTY_AGENT) {
                    for(other = FOLDER1;other != MAX_FOLDER_COUNT; other++)
                    {
                            if (( fileGetSaveForFoldernum(other) == NULL) ||
                                ( fileGetHighestStageDifficultyCompletedForFolder(other, &levelid, &difficulty),
                                (levelid < SP_LEVEL_DAM) && (difficulty < DIFFICULTY_AGENT)))
                            {
                                break;
                            }
                    }

                    if ((s32)other < MAX_FOLDER_COUNT)
                    {
                        save_data new_save = BLANKSAVEDATA;
                        save_data *temp_s2 = fileGetSaveForFoldernum(other);
                        new_save = *save;
                        fileSetSaveFoldernum(&new_save, other);
                        fileSetSelectedBondTofolder(other, fileGetBondForFolder(foldernum));
                        fileOverwriteSaveSlotWithNewSave(temp_s2, &new_save);
                    }
                }
            }
        }
    }
}

/**
 *
 *
 * @param save
 */
void fileSaveSettingsForFolder(save_data *save)
{
    u32 temp;
    u16 bits;

    bits = 0;
    save->music_vol = get_mTrack2Vol() >> 7;
    save->sfx_vol = (call_sndGetSfxSlotFirstNaturalVolume() >> 7);

    if (get_cur_player_look_vertical_inverted())
    {
        bits = OPTION_INVERTLOOK;
    }

    if (cur_player_get_autoaim())
    {
        bits |= OPTION_AUTOAIM;
    }

    if (cur_player_get_aim_control())
    {
        bits |= OPTION_AIMCONTROL;
    }

    if (cur_player_get_sight_onscreen_control())
    {
        bits |= OPTION_SIGHTONSCREEN;
    }

    if (cur_player_get_lookahead())
    {
        bits |= OPTION_LOOKAHEAD;
    }

    if (cur_player_get_ammo_onscreen_setting())
    {
        bits |= OPTION_DISPLAYAMMO;
    }

    if (cur_player_get_screen_setting() == SCREEN_SIZE_WIDESCREEN)
    {
        bits |= OPTION_SCREENWIDE;
    }
    else if (cur_player_get_screen_setting() == SCREEN_SIZE_CINEMA)
    {
        bits |= OPTION_SCREENCINEMA;
    }

    if (get_screen_ratio() != SCREEN_RATIO_NORMAL)
    {
        bits |= OPTION_SCREENRATIO;
    }

    temp = ((u16) (cur_player_get_control_type() << 8)) & OPTION_CONTROLTYPE;
    save->options = bits | temp;
}

/**
 * Loads settings from save file
 *
 * @param folder
 */
void fileLoadSettingsForFolder(u32 folder)
{
    save_data *save;
    u16 padding;
    u16 options;

    save = fileGetSaveForFoldernum(folder);
    if (save)
    {
        set_mTrack2Vol((save->music_vol << 7) | (save->music_vol >> 1));
        sub_GAME_7F0A91A0((save->sfx_vol << 7) | (save->sfx_vol >> 1));

        options = save->options;

        if (getPlayerCount() == 1)
        {
            cur_player_set_control_type(((s32) (options & OPTION_CONTROLTYPE) >> 8) & 0xFFFF);
        }
        else
        {
            cur_player_set_control_type(CONTROLLER_CONFIG_HONEY);
        }

        set_cur_player_look_vertical_inverted((options & OPTION_INVERTLOOK) != FALSE);
        cur_player_set_autoaim((options & OPTION_AUTOAIM) != FALSE);
        cur_player_set_aim_control((options & OPTION_AIMCONTROL) != FALSE);
        cur_player_set_sight_onscreen_control((options & OPTION_SIGHTONSCREEN) != FALSE);
        cur_player_set_lookahead((options & OPTION_LOOKAHEAD) != FALSE);
        cur_player_set_ammo_onscreen_setting((options & OPTION_DISPLAYAMMO) != FALSE);

        if (options & OPTION_SCREENCINEMA)
        {
            cur_player_set_screen_setting(SCREEN_SIZE_CINEMA);
        }
        else if (options & OPTION_SCREENWIDE)
        {
            cur_player_set_screen_setting(SCREEN_SIZE_WIDESCREEN);
        }
        else
        {
            cur_player_set_screen_setting(SCREEN_SIZE_FULLSCREEN);
        }

        set_screen_ratio((options & OPTION_SCREENRATIO) != FALSE);
    }
}

/**
 * Resets the folder save to default
 *
 * @param folder
 */
void fileClearSavefileForFolder(s32 folder)
{
    if (folder >= FOLDER1 && folder < MAX_FOLDER_COUNT)
    {
        save_data *save = fileGetSaveForFoldernum(folder);

        save_data save_to_copy = BLANKSAVEDATA;
        save_data new_save;
        if (save)
        {
            save_to_copy = *save;
        }
        else
        {
            fileSetSaveFoldernum(&save_to_copy, folder);
        }

        new_save = save_to_copy;

        fileSaveSettingsForFolder(&new_save);

        if (memcmp(&new_save, &save_to_copy, sizeof(save_data)))
        {
            fileOverwriteSaveSlotWithNewSave(save, &new_save);
        }
    }
}

/**
 * Not confident in the naming of this one...
 *
 * @param folder
 */
void fileUpdateSelectedBondInSave(s32 folder)
{

    if (folder >= FOLDER1 && folder < MAX_FOLDER_COUNT)
    {
        save_data *save = fileGetSaveForFoldernum(folder);
        save_data new_save = BLANKSAVEDATA;

        if (save)
        {
            new_save = *save;
        }
        else
        {
            fileSetSaveFoldernum(&new_save, folder);
        }

        if (save_selected_bond[folder] != fileGetSelectedBond(&new_save))
        {
            fileSetSelectedBond(&new_save, save_selected_bond[folder]);
            fileOverwriteSaveSlotWithNewSave(save, &new_save);
        }
    }
}

/**
 * Copy folder save
 *
 * @param foldernum
 * @param out_save
 */
void fileCopySave(s32 folder, save_data *out_save)
{

    save_data *in_save = fileGetSaveForFoldernum(folder);

    if (in_save)
    {
        *out_save = *in_save;
    }
    else
    {
        save_data new_save = BLANKSAVEDATA;
        *out_save = new_save;
    }
}

/**
 * Copy save to RarRom replay save
 *
 * @param folder
 * @param save
 */
void fileCopyDemoSaveToRamRomSave(u32 folder, save_data *save)
{
    if (folder == RAMROM_FOLDERNUM)
    {
        saves[SAVESLOTRAMROM] = *save;
    }
}

/**
 * Check if 007 mode is unlocked
 *
 * @param folder
 * @return bool
 */
s32 fileIs007ModeUnlocked(u32 folder)
{
    LEVEL_SOLO_SEQUENCE levelid;
    save_data* save;

    save = fileGetSaveForFoldernum(folder);

    if (save != NULL)
    {
        if ((save->flag_007 & 1))
        {
            return TRUE;
        }

        for (levelid = SP_LEVEL_DAM; levelid < SP_LEVEL_MAX; levelid++)
        {
            if (! fileGetSaveStageCompletedForDifficulty(save, levelid, DIFFICULTY_00))
            {
                break;
            }
        }

        if (levelid == SP_LEVEL_MAX)
        {
            return TRUE;
        }
    }

    return FALSE;
}
