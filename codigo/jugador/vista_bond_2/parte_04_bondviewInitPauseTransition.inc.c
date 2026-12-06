
/**
 * Address: 7F07DEFC
 */
void bondviewInitPauseTransition(void)
{
    g_CurrentPlayer->pause_starting_angle = g_CurrentPlayer->vv_verta;
    g_CurrentPlayer->pause_transition_time = 0.0f;
    g_CurrentPlayer->pause_state = 0;
}


/**
 * Set the pause tilt's start and end pitch. Also calculates how long the transition should take.
 * The greater the angular distance between the player's camera pitch and the pause pitch of -40 degrees,
 * the longer it takes to pause.
 *
 * @param topause: When set, pause_target_verta will be -40.0f, otherwise g_CurrentPlayer->vv_verta.
 * @return: How long the tilt should take.
 *
 * Address 0x7F07DF28.
 */
f32 bondviewSetupPauseTransition(bool topause)
{
    f32 anglediff;
    f32 duration;

    if (topause)
    {
        g_CurrentPlayer->pause_saved_verta = g_CurrentPlayer->vv_verta;
        g_CurrentPlayer->pause_target_verta = -40.0f;
    }
    else
    {
        g_CurrentPlayer->pause_saved_verta = g_CurrentPlayer->pause_starting_angle;
        g_CurrentPlayer->pause_target_verta = g_CurrentPlayer->vv_verta;
    }

    anglediff = g_CurrentPlayer->pause_saved_verta - g_CurrentPlayer->pause_target_verta;

    if (anglediff < 0.0f)
    {
        anglediff = -anglediff;
    }

    /**
     * If the delta between pause_saved_verta and pause_target_verta is large,
     * the time penalty per degree above 60 is cut in half.
     */
    if (anglediff >= 60.0f)
    {
        duration = (((anglediff - 60.0f) * 60.0f * 0.5f) / 60.0f) + 60.0f;
    }
    else if (anglediff <= 0.0f)
    {
        duration = 0.0f;
    }
    else
    {
        // this is a different `60` than the other values above!
        duration = (anglediff * 60.f) / 60.f;
    }

    return duration;
}


void bondviewStartPauseTransition(f32 duration) {
    g_CurrentPlayer->pause_transition_time = 0.0f;
    g_CurrentPlayer->pause_transition_duration = duration;
    g_CurrentPlayer->pause_state = 1;
}


void bondviewStartUnpauseTransition(f32 duration) {
    g_CurrentPlayer->pause_transition_time = 0.0f;
    g_CurrentPlayer->pause_transition_duration = duration;
    g_CurrentPlayer->pause_state = 2;
}


bool bondViewIsPauseTransitioning(void) {
    return (g_CurrentPlayer->pause_state != 0 && g_CurrentPlayer->pause_state != 3);
}


/**
 * Transition camera pitch from playing to watch menu (-40.0f degrees).
 * Then when the game is unpaused, transition the camera pitch back to its pitch before pausing began.
 */
void bondviewUpdatePauseTransition(void) {
    f32 prevverta;
    f32 frac;
    f32 weight;

    prevverta = g_CurrentPlayer->vv_verta;

    // Entering pause.
    if (g_CurrentPlayer->pause_state == 1) {
        g_CurrentPlayer->pause_transition_time += g_GlobalTimerDelta * watch_transition_time;

        if (g_CurrentPlayer->pause_transition_time < g_CurrentPlayer->pause_transition_duration) {
            // Cosine ease-in-out
            frac = g_CurrentPlayer->pause_transition_time / g_CurrentPlayer->pause_transition_duration;
            weight = (1.0f - cosf((frac * M_TAU_F) * 0.5f)) * 0.5f;

            g_CurrentPlayer->vv_verta = g_CurrentPlayer->pause_saved_verta
                + ((g_CurrentPlayer->pause_target_verta - g_CurrentPlayer->pause_saved_verta) * weight);
        } else {
            g_CurrentPlayer->vv_verta = g_CurrentPlayer->pause_target_verta;
            // Set pause state to paused.
            g_CurrentPlayer->pause_state = 3;
        }
    // Leaving pause.
    } else if (g_CurrentPlayer->pause_state == 2) {
        g_CurrentPlayer->pause_transition_time += g_GlobalTimerDelta * watch_transition_time;

        if (g_CurrentPlayer->pause_transition_time < g_CurrentPlayer->pause_transition_duration) {
            // Cosine ease-in-out
            frac = g_CurrentPlayer->pause_transition_time / g_CurrentPlayer->pause_transition_duration;
            weight = (1.0f - cosf((frac * M_TAU_F) * 0.5f)) * 0.5f;

            g_CurrentPlayer->vv_verta = g_CurrentPlayer->pause_target_verta
                + ((g_CurrentPlayer->pause_saved_verta - g_CurrentPlayer->pause_target_verta) * weight);
        } else {
            g_CurrentPlayer->vv_verta = g_CurrentPlayer->pause_saved_verta;
            // Set pause state to unpaused.
            g_CurrentPlayer->pause_state = 0;
        }
    }

    // Wrap vv_verta into [-180, 180)
    if (g_CurrentPlayer->vv_verta < -180.0f) {
        g_CurrentPlayer->vv_verta += 360.0f;
    } else if (g_CurrentPlayer->vv_verta >= 180.0f) {
        g_CurrentPlayer->vv_verta -= 360.0f;
    }

    /**
     * Calculate shortest angular velocity from previous frame,
     * scale it by g_GlobalTimerDelta,
     * clamp it to [-0.7, 0.7] so the pitch change is never too fast.
     */
    if (g_ClockTimer > 0) {
        g_CurrentPlayer->speedverta = g_CurrentPlayer->vv_verta - prevverta;

        if (g_CurrentPlayer->speedverta < 0.0f) {
            g_CurrentPlayer->speedverta += 360.0f;
        }

        if (g_CurrentPlayer->speedverta > 180.0f) {
            g_CurrentPlayer->speedverta -= 360.0f;
        }

        g_CurrentPlayer->speedverta /= g_GlobalTimerDelta + g_GlobalTimerDelta;

        if (g_CurrentPlayer->speedverta < -0.7f) {
            g_CurrentPlayer->speedverta = -0.7f;
        } else if (g_CurrentPlayer->speedverta > 0.7f) {
            g_CurrentPlayer->speedverta = 0.7f;
        }
    }
}


f32 bondViewGetPauseTransitionFrac(void) {

    // Entering pause
    if (g_CurrentPlayer->pause_state == 1) {
        return g_CurrentPlayer->pause_transition_time / g_CurrentPlayer->pause_transition_duration;
    }
    // Leaving pause
    if (g_CurrentPlayer->pause_state == 2) {
        return 1.0f - (g_CurrentPlayer->pause_transition_time / g_CurrentPlayer->pause_transition_duration);
    }
    // Fully paused
    if (g_CurrentPlayer->pause_state == 3) {
        return 1.0f;
    }
    // Unpaused
    return 0.0f;
}

void trigger_watch_zoom(f32 final,f32 time)
{
  g_CurrentPlayer->zoomintime = 0.00000000;
  g_CurrentPlayer->zoomintimemax = time;
  g_CurrentPlayer->zoominfovyold = g_CurrentPlayer->zoominfovy;
  g_CurrentPlayer->zoominfovynew = final;
}


f32 bondviewGetWatchZoomFovy(void) {

    if (g_CurrentPlayer->zoomintime < g_CurrentPlayer->zoomintimemax)
    {
        return g_CurrentPlayer->zoominfovynew;
    }

    return g_CurrentPlayer->zoominfovy;
}

/**
 * Triggers watch zoom if new value.
 *
 * @param zoominfovy: watch zoom fovy.
 *
 * Address 0x7F07E46C.
 */
void bondviewTriggerWatchZoom(f32 zoominfovy)
{
    if (bondviewGetWatchZoomFovy() != zoominfovy)
    {
        if (zoominfovy < g_CurrentPlayer->zoominfovy)
        {
            trigger_watch_zoom(zoominfovy, ((g_CurrentPlayer->zoominfovy - zoominfovy) * 15.0f) / 30.0f);

            return;
        }

        trigger_watch_zoom(zoominfovy, ((zoominfovy - g_CurrentPlayer->zoominfovy) * 15.0f) / 30.0f);
    }
}


/**
 * Trigger watch zoom with default angle.
 *
 * Address 0x7F07E504.
 */
void bondviewTriggerWatchZoomDefault(void)
{
    bondviewTriggerWatchZoom(60.0f);
}


/**
 * Address 0x7F07E52C.
 */
void bondviewZoomToWatchOnOpen(void)
{
    f32 f;

#if defined(VERSION_EU)
    f = ((6.09999990463f - g_CurrentPlayer->zoominfovy) * 45.0f) / -53.9000015259f;
#else
    f = ((5.9f - g_CurrentPlayer->zoominfovy) * 45.0f) / -54.1f;
#endif

    if (f < 0.0f)
    {
        f = -f;
    }

#if defined(VERSION_EU)
    trigger_watch_zoom(6.09999990463f, f);
#else
    trigger_watch_zoom(5.9f, f);
#endif

}



/**
 * Address 0x7F07E594.
 */
void bondviewZoomFromWatchOnExit(void)
{
    f32 f;

#if defined(VERSION_EU)
    f = ((60.0f - g_CurrentPlayer->zoominfovy) * 45.0f) / -53.9000015259f;
#else
    f = ((60.0f - g_CurrentPlayer->zoominfovy) * 45.0f) / -54.1f;
#endif

    if (f < 0.0f)
    {
        f = -f;
    }

    trigger_watch_zoom(60.0f, f);
}



s32 check_watch_page_transistion_running(void)
{
    return (g_CurrentPlayer->zoomintime < g_CurrentPlayer->zoomintimemax);
}


/**
 * Address 0x7F07E62C.
 */
void bondviewUpdateWatchZoomIn(void)
{
    if (g_CurrentPlayer->zoomintime < g_CurrentPlayer->zoomintimemax)
    {
        if ((g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x5) || (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xc))
        {
#if defined(BUGFIX_R1)
            g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintime + (f32) jpD_800484D0;
#else
            g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintime + (f32) speedgraphframes;
#endif
        }
        else
        {
#if defined(BUGFIX_R1)
            g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintime + (jpD_800484D0 * watch_transition_time);
#else
            g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintime + (speedgraphframes * watch_transition_time);
#endif
        }

        if (g_CurrentPlayer->zoomintimemax < g_CurrentPlayer->zoomintime)
        {
            g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintimemax;
        }

        g_CurrentPlayer->zoominfovy =
            g_CurrentPlayer->zoominfovyold +
            (
                (g_CurrentPlayer->zoomintime *
                    (g_CurrentPlayer->zoominfovynew - g_CurrentPlayer->zoominfovyold)
                )
                / g_CurrentPlayer->zoomintimemax
            );
    }
    else
    {
        g_CurrentPlayer->zoomintime = g_CurrentPlayer->zoomintimemax;
        g_CurrentPlayer->zoominfovy = g_CurrentPlayer->zoominfovynew;
    }

    set_cur_player_fovy(g_CurrentPlayer->zoominfovy);
    viSetFovY(g_CurrentPlayer->zoominfovy);
}




/**
 * Address 0x7F07E740.
 */
f32 bondviewWatchAnimationRelated(void)
{
    if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x4)
    {
        return ((45.0f - g_CurrentPlayer->zoomintimemax) + g_CurrentPlayer->zoomintime) / 45.0f;
    }

    if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x6)
    {
        return (g_CurrentPlayer->zoomintimemax - g_CurrentPlayer->zoomintime) / 45.0f;
    }

    if ((g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x5) || (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xc))
    {
        return 1.0f;
    }

    return 0.0f;
}





void sub_GAME_7F07E7CC(void) {
    ModelFileHeader *itemheader;

    itemheader = get_ptr_itemheader_in_hand(1);
    modelCalculateRwDataLen(itemheader);
#ifndef VERSION_EU
    if (0x32 < itemheader->numRecords) {
        return_null();
    }
#endif
    animInit((Model *)((u8 *)g_CurrentPlayer + 0x230), itemheader, (u32 *)((u8 *)g_CurrentPlayer + 0x2ec));
    modelSetScale((Model *)((u8 *)g_CurrentPlayer + 0x230), c_item_entries[41].scale * 0.10000001f);
    modelSetAnimation((Model *)((u8 *)g_CurrentPlayer + 0x230), (ModelAnimation *)&ptr_animation_table->data[(s32)&ANIM_DATA_bond_watch], 0, 0.0f, 0.5f * watch_transition_time, 0.0f);
    *(s32 *)((u8 *)g_CurrentPlayer + 0x220) = 0;
}





/**
 * Address 0x7F07E8B0.
 */
void bondviewSetPauseWatchRelated(f32 arg0)
{
    if (g_CurrentPlayer->step_in_view_watch_animation == 0)
    {
        g_CurrentPlayer->pause_watch_related_scaled = 20.0f / arg0;
    }
    else
    {
        g_CurrentPlayer->pause_watch_related_scaled = (20.0f - g_CurrentPlayer->pause_watch_related_adjust) / arg0;
    }

    g_CurrentPlayer->step_in_view_watch_animation = 1;
    g_CurrentPlayer->pause_watch_related = arg0;
}




/**
 * Address 0x7F07E910.
 */
void bondviewSetPauseWatchRelatedAlt(f32 arg0)
{
    if (g_CurrentPlayer->step_in_view_watch_animation == 3)
    {
        g_CurrentPlayer->pause_watch_related_scaled = 20.0f / arg0;
    }
    else
    {
        g_CurrentPlayer->pause_watch_related_scaled = g_CurrentPlayer->pause_watch_related_adjust / arg0;
    }

    g_CurrentPlayer->step_in_view_watch_animation = 2;
    g_CurrentPlayer->pause_watch_related = arg0;
}





/**
 * Address 0x7F07E964.
 */
void bondviewStepWatchAnimation(void)
{
    if ((g_CurrentPlayer->step_in_view_watch_animation != 0) && (g_CurrentPlayer->step_in_view_watch_animation != 3))
    {
        if (g_CurrentPlayer->step_in_view_watch_animation == 1)
        {
            g_CurrentPlayer->pause_animation_counter += g_GlobalTimerDelta * watch_transition_time * g_CurrentPlayer->pause_watch_related_scaled;

            if (g_CurrentPlayer->pause_animation_counter > 20.0f)
            {
                g_CurrentPlayer->pause_animation_counter = 20.0f;
                g_CurrentPlayer->step_in_view_watch_animation = 3;
            }
        }
        else if (g_CurrentPlayer->step_in_view_watch_animation == 2)
        {
            g_CurrentPlayer->pause_animation_counter -= g_GlobalTimerDelta * watch_transition_time * g_CurrentPlayer->pause_watch_related_scaled;

            if (g_CurrentPlayer->pause_animation_counter < 0.0f)
            {
                g_CurrentPlayer->pause_animation_counter = 0.0f;
                g_CurrentPlayer->step_in_view_watch_animation = 0;
            }
        }

        modelSetAnimFrame2((void*)&g_CurrentPlayer->something_with_watch_object_instance, g_CurrentPlayer->pause_animation_counter, 0.0f);
    }
}






/**
 * Address 0x7F07EA78.
 */
f32 bondviewGetPauseAnimationPercent(void)
{
    if ((g_CurrentPlayer->step_in_view_watch_animation == 1) || (g_CurrentPlayer->step_in_view_watch_animation == 2))
    {
        return g_CurrentPlayer->pause_animation_counter / 20.0f;
    }

    if (g_CurrentPlayer->step_in_view_watch_animation == 3)
    {
        return 1.0f;
    }

    return 0.0f;
}




void set_BONDdata_outside_watch_menu_flag(s32 arg0) {
    g_CurrentPlayer->outside_watch_menu = arg0;
}

s32 get_BONDdata_outside_watch_menu_flag(void) {
    return g_CurrentPlayer->outside_watch_menu;
}





void bondviewPlayerStopAudioForPause(void)
{
    struct hand *hand;
	s32 i;
    ObjectRecord *obj;
    PropRecord *prop;

    deactivate_alarm_sound_effect();
    check_deactivate_gas_sound();

    for (i = 0; i < 2; i++)
    {
        hand = &g_CurrentPlayer->hands[i];

        if (hand->audioHandle && sndGetPlayingState(hand->audioHandle) != AL_STOPPED) {
			sndDeactivate(hand->audioHandle);
		}
    }

    for (i = 0; i < 2; i++)
    {
        if (g_TankSfxState[i] && sndGetPlayingState(g_TankSfxState[i]) != AL_STOPPED) {
			sndDeactivate(g_TankSfxState[i]);
		}
    }

    for (prop = chrpropGetActiveTail(); prop; prop = prop->prev)
    {
        if (prop->type != PROP_TYPE_DOOR && prop->type == PROP_TYPE_OBJ)
        {
            obj = prop->obj;

            if (obj->type == PROPDEF_VEHICHLE)
            {
                VehichleRecord *vehicle = (VehichleRecord *)prop->obj;
                if (vehicle->Sound && sndGetPlayingState(vehicle->Sound) != AL_STOPPED) {
                    sndDeactivate(vehicle->Sound);
                }
            }
            else if (obj->type == PROPDEF_AIRCRAFT)
            {
                AircraftRecord *aircraft = (AircraftRecord *)prop->obj;
                if (aircraft->Sound && sndGetPlayingState(aircraft->Sound) != AL_STOPPED) {
                    sndDeactivate(aircraft->Sound);
                }
            }

            if(1);
        }
    }
}





/**
 * US address 7F07EC54.
 * JP address 7F07F260.
 * EU address 7F07ECF4.
*/
void bondviewWatchAnimationTick(void)
{
#if defined(VERSION_EU)
    #define WATCH_VAR_LOWER 14
    #define WATCH_VAR_UPPER 29
#else
    #define WATCH_VAR_LOWER 17
    #define WATCH_VAR_UPPER 35
#endif

    s32 sp3c;
    s32 sp38;
    s32 sp34;
    f32 sp30;
    f32 sp2c;
    f32 sp28;
    f32 sp24;
    f32 sp20;

    if (g_CurrentPlayer->watch_animation_state)
    {
        sp34 = getCurrentPlayerWeaponId(GUNRIGHT) == ITEM_TRIGGER || getCurrentPlayerWeaponId(GUNRIGHT) == ITEM_WATCHLASER;
        sp3c = sp34;

#if defined (VERSION_US)
        sp38 = WATCH_VAR_LOWER;

        if (sp34)
        {
            sp38 = WATCH_VAR_UPPER;
        }
#else
        sp38 = (sp34) ? WATCH_VAR_UPPER : WATCH_VAR_LOWER;
#endif

        g_CurrentPlayer->timer_1C4 += g_ClockTimer;
        g_CurrentPlayer->watch_pause_time += 1;
        g_CurrentPlayer->pausing_flag = FALSE;

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x1)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                draw_item_in_hand(GUNLEFT, ITEM_SUIT_LF_HAND);
            }
            else if (g_CurrentPlayer->watch_pause_time == 2)
            {
                if (sp34)
                {
                    draw_item_in_hand(GUNRIGHT, ITEM_UNARMED);
                }
            }
            else
            {
                if (
                    (get_item_in_hand_or_watch_menu(1) == ITEM_SUIT_LF_HAND)
                    && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED)
                    && (
                        (sp34 == 0)
                        || (
                            (get_item_in_hand_or_watch_menu(0) == ITEM_UNARMED)
                            && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED)))
                    && (g_CurrentPlayer->timer_1C4 >= sp38))
                {
                    g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x2;
                    g_CurrentPlayer->watch_pause_time = 1;
                    g_CurrentPlayer->timer_1C4 = 0;
                }
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x2)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                gunSetSightVisible(GUNAMMOREASON_DAMAGE, FALSE);
                gunSetGunAmmoVisible(GUNSIGHTREASON_NOCONTROL, FALSE);
                hudmsgsSetOff(PLAYERFLAG_LOCKCONTROLS);
                bondviewSetUpperTextDisplayFlag(PLAYERFLAG_LOCKCONTROLS);
                countdownTimerSetVisible(4, 0);

                if ((g_CurrentPlayer->pause_state == 0) || (g_CurrentPlayer->pause_state == 2) || (g_CurrentPlayer->pause_state == 3))
                {
                    sp20 = bondviewSetupPauseTransition(TRUE);

                    if (sp20 < 30.0f)
                    {
                        sp20 = 30.0f;
                    }

                    bondviewStartPauseTransition(sp20);
                }
            }

            if ((g_CurrentPlayer->pause_transition_duration - g_CurrentPlayer->pause_transition_time) < 30.0f)
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x3;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;

                sub_GAME_7F07E7CC();
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x3)
        {
            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                sp30 = 40.0f;

                if ((g_CurrentPlayer->step_in_view_watch_animation != 0) && (g_CurrentPlayer->step_in_view_watch_animation != 3))
                {
                    sp30 = ((20.0f - g_CurrentPlayer->pause_watch_related_adjust) * 40.0f) / 20.0f;
                }

                if ((g_CurrentPlayer->pause_state == 0) || (g_CurrentPlayer->pause_state == 2) || (g_CurrentPlayer->pause_state == 3))
                {
                    sp2c = bondviewSetupPauseTransition(TRUE);
                    sp20 = sp30 - 10.0f;

                    if (sp2c < sp20)
                    {
                        sp2c = sp20;
                    }

                    bondviewStartPauseTransition(sp2c);

                    sp20 = sp2c + 10.0f;

                    if (sp30 < sp20)
                    {
                        sp30 = sp20;
                    }
                }

                bondviewSetPauseWatchRelated(sp30);
            }

            if (
                ((g_CurrentPlayer->step_in_view_watch_animation != 0) && (g_CurrentPlayer->step_in_view_watch_animation != 3))
                ||
                bondViewIsPauseTransitioning()
                )
            {
                g_CurrentPlayer->pausing_flag = TRUE;
            }
            else
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x4;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x4)
        {
            if ((g_CurrentPlayer->watch_pause_time == 1) && (g_CurrentPlayer->field_21C != 0))
            {
                sndPlaySfx(g_musicSfxBufferPtr, WATCH_ON_SFX, NULL);
                g_CurrentPlayer->field_21C = 0;
            }

            bondviewZoomToWatchOnOpen();

            if (check_watch_page_transistion_running() != 0)
            {
                g_CurrentPlayer->pausing_flag = TRUE;
            }
            else
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x5;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;
                g_CurrentPlayer->field_21C = 1;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x5)
        {
            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                sub_GAME_7F0C1310();
            }

            g_CurrentPlayer->pausing_flag = TRUE;
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xc)
        {
            g_CurrentPlayer->pausing_flag = TRUE;

            if (g_CurrentPlayer->watch_pause_time >= 3)
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x6;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;
                sndPlaySfx(g_musicSfxBufferPtr, WATCH_OFF_SFX, NULL);
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x6)
        {
            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                bondviewZoomFromWatchOnExit();
                if (sp34)
                {
                    draw_item_in_hand(GUNRIGHT, ITEM_UNARMED);
                }
                else
                {
                    sub_GAME_7F05DAE4(0);
                }
            }
            if (check_watch_page_transistion_running())
            {
                g_CurrentPlayer->pausing_flag = TRUE;
            }
            else
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x7;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;
                g_CurrentPlayer->field_21C = 1;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x7)
        {
            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                sp28 = 40.0f;
                sp24 = bondviewSetupPauseTransition(FALSE);

                if ((g_CurrentPlayer->step_in_view_watch_animation != 0) && (g_CurrentPlayer->step_in_view_watch_animation != 3))
                {
                    sp28 = (g_CurrentPlayer->pause_watch_related_adjust * 40.0f) / 20.0f;
                }

                sp20 = sp28 + 20.0f;

                if (sp24 < sp20)
                {
                    sp24 = sp20;
                }

                bondviewStartUnpauseTransition(sp24);
                bondviewSetPauseWatchRelatedAlt(sp28);
            }

            if ((g_CurrentPlayer->step_in_view_watch_animation != 0) && (g_CurrentPlayer->step_in_view_watch_animation != 3))
            {
                g_CurrentPlayer->pausing_flag = TRUE;
            }
            else
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x8;
                g_CurrentPlayer->watch_pause_time = 1;
                g_CurrentPlayer->timer_1C4 = 0;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x8)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (g_CurrentPlayer->watch_pause_time == 1)
            {

                if ((get_item_in_hand_or_watch_menu(GUNLEFT) != getCurrentPlayerWeaponId(GUNLEFT)) && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED))
                {
                    draw_item_in_hand(GUNLEFT, getCurrentPlayerWeaponId(GUNLEFT));
                }

                if (sp3c)
                {
                    if ((get_item_in_hand_or_watch_menu(GUNRIGHT) != getCurrentPlayerWeaponId(GUNRIGHT)) && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED))
                    {
                        draw_item_in_hand(GUNRIGHT, getCurrentPlayerWeaponId(GUNRIGHT));
                    }
                }
            }
            else if (!bondViewIsPauseTransitioning())
            {
                if (
                    (get_item_in_hand_or_watch_menu(GUNLEFT) == getCurrentPlayerWeaponId(GUNLEFT))
                    && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED)
                    && (
                        (sp3c == 0)
                        || (((get_item_in_hand_or_watch_menu(GUNRIGHT) == getCurrentPlayerWeaponId(GUNRIGHT))) && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED))))
                {
                    sub_GAME_7F05DAE4(1);

                    if (sp3c)
                    {
                        sub_GAME_7F05DAE4(0);
                    }

                    gunSetSightVisible(GUNAMMOREASON_DAMAGE, TRUE);
                    gunSetGunAmmoVisible(GUNSIGHTREASON_NOCONTROL, TRUE);
                    hudmsgsSetOn(1);
                    bondviewClearUpperTextDisplayFlag(1);
                    countdownTimerSetVisible(4, 1);

                    g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x0;
                    g_CurrentPlayer->watch_pause_time = 0;
                    g_CurrentPlayer->timer_1C4 = 0;
                }
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x9)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (
                (getCurrentPlayerWeaponId(GUNLEFT) != get_item_in_hand_or_watch_menu(GUNLEFT))
                && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED)
                && (
                    (sp3c == 0)
                    || (((getCurrentPlayerWeaponId(GUNRIGHT) != get_item_in_hand_or_watch_menu(GUNRIGHT))) && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED))))
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x8;
                g_CurrentPlayer->watch_pause_time = 0;
                g_CurrentPlayer->timer_1C4 = 0;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xa)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (g_CurrentPlayer->watch_pause_time == 1)
            {
                bondviewStartUnpauseTransition(bondviewSetupPauseTransition(FALSE));
            }

            if (
                (getCurrentPlayerWeaponId(GUNLEFT) != get_item_in_hand_or_watch_menu(GUNLEFT))
                && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED)
                && (
                    (sp3c == 0)
                    || (((getCurrentPlayerWeaponId(GUNRIGHT) != get_item_in_hand_or_watch_menu(GUNRIGHT))) && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED))))
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x8;
                g_CurrentPlayer->watch_pause_time = 0;
                g_CurrentPlayer->timer_1C4 = 0;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xb)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (
                (getCurrentPlayerWeaponId(GUNLEFT) == get_item_in_hand_or_watch_menu(GUNLEFT))
                && (Gun_hand_without_item(GUNLEFT) != ITEM_UNARMED)
                && (
                    (sp3c == 0)
                    || (
                        ( (getCurrentPlayerWeaponId(GUNRIGHT) == get_item_in_hand_or_watch_menu(GUNRIGHT)))
                        && (Gun_hand_without_item(GUNRIGHT) != ITEM_UNARMED))))
            {
                g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x1;
                g_CurrentPlayer->watch_pause_time = 0;
                g_CurrentPlayer->timer_1C4 = 0;
            }
        }

        if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xd)
        {
            g_CurrentPlayer->pausing_flag = FALSE;

            if (Gun_hand_without_item(GUNLEFT)
                && Gun_hand_without_item(GUNRIGHT))
            {
                if ((g_CurrentPlayer->hands[GUNLEFT].weapon_action_state != GUN_ANIM_STATE_SWITCH_LOWER)
                    && (g_CurrentPlayer->hands[GUNLEFT].weapon_action_state != GUN_ANIM_STATE_SWITCH_SWAP)
                    && (g_CurrentPlayer->hands[GUNLEFT].weapon_action_state != GUN_ANIM_STATE_SWITCH_HOLD)
                    && (g_CurrentPlayer->hands[GUNLEFT].weapon_action_state != GUN_ANIM_STATE_SWITCH_RAISE))
                {
                    g_CurrentPlayer->watch_animation_state = WATCH_ANIMATION_0x1;
                    g_CurrentPlayer->watch_pause_time = 0;
                    g_CurrentPlayer->timer_1C4 = 0;
                }
            }
        }

        bondviewUpdatePauseTransition();
        bondviewStepWatchAnimation();
        bondviewUpdateWatchZoomIn();
    }

    if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0x5)
    {
        lvlSetControlsLockedFlag(TRUE);
        sub_GAME_7F0A6A80();
    }
    else if (g_CurrentPlayer->watch_animation_state == WATCH_ANIMATION_0xc)
    {
        lvlSetControlsLockedFlag(TRUE);
    }
    else
    {
        lvlSetControlsLockedFlag(FALSE);
    }

#undef WATCH_VAR_LOWER
#undef WATCH_VAR_UPPER
}


void set_open_close_solo_watch_menu_to1(void) 
{
    g_CurrentPlayer->open_close_solo_watch_menu = TRUE;
}

