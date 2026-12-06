
/*
    Renders the on-screen countdown timer
    using minutes, seconds and milliseconds
    in the following format

    00 : 00 : 00

    Timer value is set using countdownTimerSetValue()
*/
Gfx *countdownTimerRender(Gfx *DL)
{
    s32 mins;
    s32 secs;
    s32 ms;
    s32 valign_offset;
    s32 unused;
    f32 time;

    if (clock_drawn_flag == 0) {

        time = clock_time;
        if (time < 0.0f) {
            time = -time;
        }

        mins = (s32) floorFloat(time / 3600.0f);
        secs = (s32) floorFloat(time / 60.0f) - (mins * 60);
        ms = ((s32) floorFloat((time * 100.0f) / 60.0f) - (mins * 6000)) - (secs * 100);

        DL = microcode_constructor(DL);

        #if defined(VERSION_US) || defined(VERSION_JP)
            valign_offset = 18;
        #else
            valign_offset = 28;
        #endif

        // Minutes
        DL = gunDrawHudInteger(DL, (mins % 100) / 10, 0x82, HUDHALIGN_MIDDLE, ( viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);
        DL = gunDrawHudInteger(DL, mins % 10, 0x8A, HUDHALIGN_MIDDLE, ( viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);

        // :
        DL = gunDrawHudString(DL, &D_80052A44, 0x93, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);

        // Seconds
        DL = gunDrawHudInteger(DL, (secs % 60) / 10, 0x9C, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);
        DL = gunDrawHudInteger(DL, secs % 10, 0xA4, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);

        // :
        DL = gunDrawHudString(DL, &D_80052A44, 0xAD, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);

        // Milliseconds
        DL = gunDrawHudInteger(DL, (ms % 100) / 10, 0xB6, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);
        DL = gunDrawHudInteger(DL, ms % 10, 0xBE, HUDHALIGN_MIDDLE, (viGetViewTop() + viGetViewHeight()) - valign_offset, HUDVALIGN_MIDDLE, 1);

        DL = combiner_bayer_lod_perspective(DL);
    }

    return DL;
}


void handle_alarm_gas_timer_calldamage(void)
{
    if (alarmIsActive() != 0)
    {
        if ((ptr_alarm_sfx == 0) && (lvlGetControlsLockedFlag() == 0))
        {
            sndPlaySfx(g_musicSfxBufferPtr, ALARM3_SFX, &ptr_alarm_sfx);
        }

        alarm_timer = alarm_timer + g_ClockTimer;

        if (CHROBJ_GAS_TIMER < alarm_timer)
        {
            alarmDeactivate();
        }
    }

    handle_gas_damage();
    if_enabled_reset_clock();
    check_guard_detonate_proxmine();
    g_RemoteMineOwnerTriggerFlag = 0;

    return;
}


void sub_GAME_7F056690(void)
{
    Model *s3;
    PropRecord *s2;
    ObjectRecord *s1;
    union ModelRwData **new_var;
    ModelNode *t0;
    ModelRoData_DisplayList_CollisionRecord *s0;

    s2 = chrpropGetActiveTail();
    for (; s2 != NULL; s2 = s2->prev)
    {
        if ((s2->type == 1) && ((s2->flags & 2) == 0))
        {
            s1 = s2->obj;
            if (s1->state & 0x80)
            {
                s3 = s1->model;
                t0 = sub_GAME_7F04B478(s1);
                if (t0 == NULL)
                {
                    return;
                    t0 = sub_GAME_7F04B478(s1);
                }
                s0 = (ModelRoData_DisplayList_CollisionRecord *)t0->Data;
                if (s0 == NULL)
                {
                    return;
                }
                if (sub_GAME_7F04B590(s1->model->obj, t0) != 0)
                {
                    new_var = &s3->datas[s0->RwDataIndex];
                    if ((s32)s0->Vertices != (s32)*new_var)
                    {
                        objFreePermanently(s1, 1);
                        return;
                    }
                }
            }
        }
    }
}


void drop_inventory(void)
{
    ChrRecord *playerchr;
    PropRecord *prop;
    enum ITEM_IDS item;
    enum PROP propid;

    playerchr = g_CurrentPlayer->prop->chr;

    chrSetWeaponFlag4(playerchr, GUNRIGHT);
    chrSetWeaponFlag4(playerchr, GUNLEFT);

    for (item = ITEM_FIST; item != ITEM_IDS_MAX; item++)
    {
        propid = getPropForHeldItem(item);

        if ((propid >= 0) && (bondinvHasInvItem(item) != 0))
        {
            prop = something_with_generating_object(playerchr, propid, item, 0x20000000, NULL, NULL);

            if (prop != NULL)
            {
                propobjSetDropped(prop, DROPTYPE_DEFAULT);
                objDrop(prop);
            }
        }
    }
}
