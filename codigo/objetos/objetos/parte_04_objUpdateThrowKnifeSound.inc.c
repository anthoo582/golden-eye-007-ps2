
/**
 * Address: 7F043650
 * 
 * Plays and maintains the sound of the whoosh of a throwing knife spinning through the air.
 */
void objUpdateThrowKnifeSound(ObjectRecord *obj) 
{
    if (!(obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)) 
    {
        return;
    }

    if ((obj->projectile->flags & PROJECTILEFLAG_AIRBORNE) && ((s32)obj->projectile->unk90 <= 0) && (obj->runtime_bitflags & RUNTIMEBITFLAG_THROWING_KNIFE_RELATED)) 
    {

        s16 Throwing_knife_SFX[] = {0x5F, 0x60, 0x61};
        s32 slot;
        s32 sfxindex;

        slot = obj->projectile->soundSlot;
        sfxindex = randomGetNext() % 3;

#if defined(LEFTOVERDEBUG)
        if ((s32)obj->projectile->lastSfxTimer < g_GlobalTimer - 6) {
#else
        if ((s32)obj->projectile->lastSfxTimer < g_GlobalTimer - 5) 
        {
#endif
            if (obj->projectile->sounds[slot] != NULL) 
            {
                if (sndGetPlayingState(obj->projectile->sounds[slot])) 
                {
                    sndDeactivate(obj->projectile->sounds[slot]);
                }
            }
        }

        if (obj->projectile->sounds[slot] != NULL) 
        {
            return;
        }

        if (!lvlGetControlsLockedFlag()) 
        {
            sndPlaySfx(g_musicSfxBufferPtr, Throwing_knife_SFX[sfxindex], &obj->projectile->sounds[slot]);

            chrobjSndCreatePostEventDefault(obj->projectile->sounds[slot], &obj->prop->pos);

            obj->projectile->lastSfxTimer = g_GlobalTimer;
            obj->projectile->soundSlot = 1 - slot;
        }
    } 
    else 
    {
        obj->runtime_bitflags &= ~PROJECTILEFLAG_00000020;

        if (obj->projectile->sounds[0] != NULL)
        {
            if (sndGetPlayingState(obj->projectile->sounds[0])) 
            {
                sndDeactivate(obj->projectile->sounds[0]);
            }
        }

        if (obj->projectile->sounds[1] != NULL) 
        {
            if (sndGetPlayingState(obj->projectile->sounds[1])) 
            {
                sndDeactivate(obj->projectile->sounds[1]);
            }
        }
    }
}


ModelRenderData D_80030B34 = {NULL,
                                      TRUE,
                                      0x00000003,
                                      NULL,
                                      NULL,
                                      0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      {0, 0, 0, 0},
                                      {0, 0, 0, 0},
                                      CULLMODE_BOTH};




//[80030B74	00	Bond]
u32 monAnim00Bond[] = {
    MONUSEIMAGE(IMGBOND),
    MONHORZSCROLL(0x400, 20),
    MONHOLDTIME(20),
    MONVERTSCROLL(0x400, 20),
    MONRGBA(COLOR_BLACK, 20),
    MONHOLDTIME(20),
    MONZOOMSQUARE(0x200, 20),
    MONRGBA(COLOR_WHITE, 20),
    MONHOLDTIME(20),
    MONZOOMSQUARE(0x400, 20),
    MONHOLDTIME(20),
    MONLOOP()
};

//[80030C00	01	Desktops, Satellite]
u32 monAnim01DesktopsSatellite[] = {
     MONUSEIMAGE(IMG2DMATH),
     MONHORZSCROLL(0x400, 20),
     MONHOLDTIME(20),
     MONVERTSCROLL(0x400, 20),
     MONRGBA(COLOR_BLACK, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x200, 20),
     MONRGBA(COLOR_WHITE, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x400, 20),
     MONHOLDTIME(20),
     MONUSEIMAGE(IMGSATELLITE),
     MONHORZSCROLL(0x400, 20),
     MONHOLDTIME(20),
     MONVERTSCROLL(0x400, 20),
     MONRGBA(COLOR_BLACK, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x200, 20),
     MONRGBA(COLOR_WHITE, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x400, 20),
     MONHOLDTIME(20),
     MONUSEIMAGE(IMGDESKTOP),
     MONHORZSCROLL(0x400, 20),
     MONHOLDTIME(20),
     MONVERTSCROLL(0x400, 20),
     MONRGBA(COLOR_BLACK, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x200, 20),
     MONRGBA(COLOR_WHITE, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x400, 20),
     MONHOLDTIME(20),
     MONUSEIMAGE(IMGDESKTOPSTAGGERED),
     MONHORZSCROLL(0x400, 20),
     MONHOLDTIME(20),
     MONVERTSCROLL(0x400, 20),
     MONRGBA(COLOR_BLACK, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x200, 20),
     MONRGBA(COLOR_WHITE, 20),
     MONHOLDTIME(20),
     MONZOOMSQUARE(0x400, 20),
     MONHOLDTIME(20),
     MONLOOP(),
};

//[80030E24	02	10 screens: astrological]
u32 monAnim02Astrological[] = {
     MONUSEIMAGE(IMGSHUTTLE1), MONHOLDTIME(80),
     MONUSEIMAGE(IMGSHUTTLE2), MONHOLDTIME(80),
     MONUSEIMAGE(IMGEARTHFULL1), MONHOLDTIME(80),
     MONUSEIMAGE(IMGEARTHFULL2), MONHOLDTIME(80),
     MONUSEIMAGE(IMGBLUESTARS), MONHOLDTIME(80),
     MONUSEIMAGE(IMGGALAXY1), MONHOLDTIME(80),
     MONUSEIMAGE(IMGGALAXY2), MONHOLDTIME(80),
     MONUSEIMAGE(IMGEARTHTEXT), MONHOLDTIME(80),
     MONUSEIMAGE(IMGTARGETEARTH), MONHOLDTIME(80),
     MONUSEIMAGE(IMGGALAXY3), MONHOLDTIME(80),
     MONLOOP(),
};

//[80030EC8	0F	7 screens: satellite, targetting, ]
u32 monAnim0FSatelliteTargeting[] = {
     MONUSEIMAGE(IMGEARTH), MONHOLDTIME(80),
     MONUSEIMAGE(IMGDESKTOPBANG), MONHOLDTIME(80),
     MONUSEIMAGE(IMGHEATMAP), MONHOLDTIME(80),
     MONUSEIMAGE(IMG2DMATH), MONHOLDTIME(80),
     MONUSEIMAGE(IMGSATELLITE), MONHOLDTIME(80),
                        MONHOLDTIME(80),
     MONUSEIMAGE(IMGTARGETEARTH), MONHOLDTIME(80),
     MONUSEIMAGE(IMGEARTHFULL2), MONHOLDTIME(80),
     MONLOOP()
};

//[80030F44	03	3 wave patterns]
u32 monAnim03ThreeWavePattern[] = {
     MONRGBA(COLOR_MINESHAFT3, 1),
     MONUSEIMAGE(IMGSINE),
     MONHORZSCROLL(0x800, 120),
     MONHOLDTIME(120),
     MONZOOMWIDTH(0x100, 1),
     MONZOOMHEIGHT(0x200, 60),
     MONHORZSCROLL(0xFFFFE000, 120),
     MONHOLDTIME(120),
     MONZOOMWIDTH(0x400, 1),
     MONZOOMHEIGHT(0x400, 60),
     MONZOOMHEIGHT(0x400, 60),
     MONHORZSCROLL(0x800, 120),
     MONHOLDTIME(120),
     MONZOOMWIDTH(0x80, 1),
     MONZOOMHEIGHT(0x800, 60),
     MONZOOMHEIGHT(0x400, 120),
     MONVERTSCROLL(0x400, 60),
     MONHORZSCROLL(0x200, 120),
     MONHOLDTIME(120),
     MONLOOP()
};

//[80031018	04	wave pattern]
u32 monAnim04WavePattern[] = {
     MONRGBA(COLOR_MINESHAFT3, 1),
     MONUSEIMAGE(IMGSINE),
     MONZOOMWIDTH(0x80, 1),
     MONZOOMHEIGHT(0x800, 60),
     MONZOOMHEIGHT(0x400, 120),
     MONVERTSCROLL(0x400, 10),
     MONHORZSCROLL(0x200, 40),
     MONHOLDTIME(120),
     MONLOOP()
};

//[80031074	05	green text up]
u32 monAnim05GreenTextUp[] = {
     MONUSEIMAGE(IMGTEXT),
     MONRGBA(COLOR_BARELYGREENOPAQUE, 1),
     MONVERTSCROLL(0xFFFFFE00, 80),
     MONHOLDTIME(120),
     MONVERTSCROLL(0xFFFFFF00, 20),
     MONHOLDTIME(120),
     MONVERTSCROLL(0xFFFFFF80, 10),
     MONHOLDTIME(40),
     MONVERTSCROLL(0xFFFFFE00, 40),
     MONHOLDTIME(60),
     MONVERTSCROLL(0xFFFFFFC0, 30),
     MONHOLDTIME(120),
     MONLOOP()
};

//[800310F0	06	red text down]
u32 monAnim06RedTextDown[] = {
     MONUSEIMAGE(IMGTEXT),
     MONRGBA(COLOR_DIESEL, 1),
     MONVERTSCROLL(0x200, 80),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x100, 20),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x80, 10),
     MONHOLDTIME(40),
     MONVERTSCROLL(0x200, 40),
     MONHOLDTIME(60),
     MONVERTSCROLL(0x40, 30),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x100, 20),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x80, 10),
     MONLOOP()
};

//[8003118C	07	d. green text down]
u32 monAnim07GreenTextDown[] = {
     MONUSEIMAGE(IMGTEXT),
     MONRGBA(COLOR_DEEPFIR, 1),
     MONVERTSCROLL(0x200, 80),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x80, 10),
     MONHOLDTIME(40),
     MONVERTSCROLL(0x100, 20),
     MONHOLDTIME(120),
     MONVERTSCROLL(0x80, 10),
     MONHOLDTIME(40),
     MONVERTSCROLL(0x200, 40),
     MONHOLDTIME(60),
     MONVERTSCROLL(0x40, 30),
     MONHOLDTIME(120),
     MONLOOP()
};

//[8003121C	08	red bar graph +]
u32 monAnim08RedBarGraph[] = {
     MONUSEIMAGE(IMGBARS),
     MONRGBA(COLOR_VERDUNGREEN, 1),
     MONHORZSCROLL(0x280, 1),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031248	09	blue bar graph +]
u32 monAnim09BlueBarGraph[] = {
     MONUSEIMAGE(IMGBARS),
     MONRGBA(COLOR_CYPRUS, 1),
     MONHORZSCROLL(0x280, 1),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031274	0A	green bar graph -]
u32 monAnim0AGreenBarGraph[] = {
     MONUSEIMAGE(IMGBARS),
     MONRGBA(COLOR_TOMTHUMB, 1),
     MONHORZSCROLL(0xFFFFFD80, 1),
     MONHOLDTIME(10),
     MONLOOP()
};

//[800312A0	subroutine	used by radar]
u32 monAnimRadarSub1[] = {
     MONRGBA(COLOR_GREEN, 20),
     MONJUMPTO(monAnimRadarSub3)
};

//[800312B4	subroutine	used by radar]
u32 monAnimRadarSub2[] = {
     MONRGBA(COLOR_SANFELIX, 20),
     MONJUMPTO(monAnimRadarSub3)
};

//[800312C8	subroutine	used by radar]
u32 monAnimRadarSub3[] = {
     MONROTATEIMAGE(0xB6),
     MONHOLDTIME(1),
     MONJUMPCHANCE(monAnimRadarSub1, TWO_PERCENT_CHANCE),
     MONJUMPCHANCE(monAnimRadarSub2, 0x147A),
     MONLOOP()
};

//[800312F4	0B	radar]
u32 monAnim0BRadar[] = {
     MONUSEIMAGE(IMGTRIANGLE),
     MONRGBA(COLOR_ALMOSTDARKGREEN, 1),
     MONJUMPTO(monAnimRadarSub2)
};

//[80031310	0C	spinning cube]
u32 monAnim0CSpinningCube[] = {
     MONUSEIMAGE(IMGCUBE1),
     MONRGBA(COLOR_MINSK, 30),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGCUBE2),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGCUBE3),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGCUBE4),
     MONHOLDTIME(5),
     MONLOOP()
};

//[80031360	10	global map]
u32 monAnim10GlobalMap[] = {
     MONUSEIMAGE(IMGWORLDMAP),
     MONRGBA(COLOR_SEAGREEN, 30),
     MONHORZSCROLL(0xFFFFFC00, 1024),
     MONHOLDTIME(1440),
     MONHORZSCROLLNA(0x288, 360),
     MONVERTSCROLLNA(0x3AA, 360),
     MONZOOMSQUARE(0x80, 300),
     MONRGBA(COLOR_BLACK, 60),
     MONHOLDTIME(60),
     MONRGBA(COLOR_GRAY, 10),
     MONHOLDTIME(90),
     MONRGBA(COLOR_APPLE2, 30),
     MONHOLDTIME(30),
     MONRGBA(COLOR_LOTUS, 60),
     MONHOLDTIME(60),
     MONRGBA(COLOR_GRAY, 60),
     MONHOLDTIME(60),
     MONHORZSCROLLNA(0x200, 360),
     MONVERTSCROLLNA(0x200, 360),
     MONZOOMSQUARE(0x400, 720),
     MONHOLDTIME(300),
     MONUSEIMAGE(IMGWORLDMAP),
     MONHOLDTIME(420),
     MONRGBA(COLOR_STRONGGREEN, 30),
     MONHOLDTIME(30),
     MONRGBA(COLOR_GREENKELP, 60),
     MONHOLDTIME(60),
     MONLOOP()
};

//[80031490	0D	3 screens: location, weapon armed, ]
u32 monAnim0DLocWeapArmed[] = {
     MONRGBA(COLOR_BLACK, 1),
     MONRGBA(COLOR_SILVER, 400),
     MONUSEIMAGE(1),
     MONHOLDTIME(680),
     MONUSEIMAGE(2),
     MONHOLDTIME(680),
     MONUSEIMAGE(4),
     MONHOLDTIME(180),
     MONRGBA(COLOR_PESTO, 1),
     MONUSEIMAGE(4),
     MONHOLDTIME(200),
     MONLOOP()
};

//[800314F8	0E	red target]
u32 monAnim0ERedTarget[] = {
     MONZOOMSQUARE(0x400, 1),
     MONRGBA(COLOR_THUNDERBIRD, 1),
     MONUSEIMAGE(6),
     MONHOLDTIME(600),
     MONRGBA(COLOR_SILVER, 5),
     MONHOLDTIME(5),
     MONRGBA(COLOR_MINESHAFT, 60),
     MONUSEIMAGE(IMGSTATIC),
     MONRGBA(COLOR_CODGRAY, 100),
     MONHOLDTIME(400),
     MONLOOP()
};

//[8003156C	11	Karl yelling]
u32 monAnim11KarlYelling[] = {
     MONRGBA(COLOR_DARKGREEN, 0),
     MONUSEIMAGE(IMGTALK1),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGTALK2),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGTALK3),
     MONHOLDTIME(5),
     MONUSEIMAGE(IMGTALK4),
     MONHOLDTIME(10),
     MONUSEIMAGE(IMGTALK2),
     MONHOLDTIME(5),
     MONLOOP()
};

//[800315CC	12	skateboard]
u32 monAnim12Skateboard[] = {
     MONUSEIMAGE(IMGSKATEBOARD4),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONHORZSCROLL(0x264, 30),
     MONUSEIMAGE(IMGSKATEBOARD1),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONUSEIMAGE(IMGSKATEBOARD2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONUSEIMAGE(IMGSKATEBOARD3),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONHORZSCROLL(0x19C, 40),
     MONUSEIMAGE(IMGSKATEBOARD2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONUSEIMAGE(IMGSKATEBOARD1),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONRGBA(COLOR_DARKGREEN, 0),
     MONHOLDTIME(3),
     MONRGBA(COLOR_DARKERGREEN, 0),
     MONHOLDTIME(2),
     MONLOOP()
};

//[80031848	13	police guy]
u32 monAnim13PoliceGuy[] = {
    MONRGBA(COLOR_DARKGREEN2, 0),
    MONUSEIMAGE(IMGFIST1),
    MONHOLDTIME(5),
    MONUSEIMAGE(IMGFIST2),
    MONHOLDTIME(5),
    MONUSEIMAGE(IMGFIST3),
    MONHOLDTIME(5),
    MONUSEIMAGE(IMGFIST4),
    MONHOLDTIME(5),
    MONLOOP()
};

//[80031898	14	'off']
u32 monAnim14Off[] = {
    MONUSEIMAGE(IMGSINE),
    MONRGBA(COLOR_BARELYGREEN, 1),
    MONHOLDTIME(5),
    MONLOOP()
};

//[800318B8	15	randomly select one of seven animations]
u32 monAnim15RandomSeven[] = {
    MONJUMPCHANCE(monAnim04WavePattern, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim11KarlYelling, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim08RedBarGraph, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim09BlueBarGraph, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim0AGreenBarGraph, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim06RedTextDown, TWENTY_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim07GreenTextDown, FOURTY_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim05GreenTextUp, HUNDRED_PERCENT_CHANCE),
    MONLOOP()
};

//[8003191C	16	randomly select random screens + random effects or boring]
u32 monAnim16RandomFour[] = {
    MONJUMPCHANCE(monAnim03ThreeWavePattern, TWO_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim08RedBarGraph, TWO_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim05GreenTextUp, TWO_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim17RandImageEffect, SIXTY_PERCENT_CHANCE),
    MONLOOP()
};

//[80031950	17	Base Function for random screens + random effects]
u32 monAnim17RandImageEffect[] = {
    MONJUMPCHANCE(monRandEffectChanceSHUTTLE1, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceSHUTTLE2, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceEARTHFULL1, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceEARTHFULL2, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceBLUESTARS, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceGALAXY1, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceGALAXY2, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceEARTHTEXT, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceTARGETEARTH, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandEffectChanceGALAXY3, TEN_PERCENT_CHANCE),
    MONHOLDTIME(100),
    MONLOOP()
};

//[800319D4	18	random screens + random effects - set image]
u32 monRandEffectChanceSHUTTLE1[] = {
    MONUSEIMAGE(IMGSHUTTLE1),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[800319F0	19	random screens + random effects - set image]
u32 monRandEffectChanceSHUTTLE2[] = {
    MONUSEIMAGE(IMGSHUTTLE2),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A0C	1A	random screens + random effects - set image]
u32 monRandEffectChanceEARTHFULL1[] = {
    MONUSEIMAGE(IMGEARTHFULL1),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A28	1B	random screens + random effects - set image]
u32 monRandEffectChanceEARTHFULL2[] = {
    MONUSEIMAGE(IMGEARTHFULL2),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A44	1C	random screens + random effects - set image]
u32 monRandEffectChanceBLUESTARS[] = {
    MONUSEIMAGE(IMGBLUESTARS),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A60	1D	random screens + random effects - set image]
u32 monRandEffectChanceGALAXY1[] = {
    MONUSEIMAGE(IMGGALAXY1),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A7C	1E	random screens + random effects - set image]
u32 monRandEffectChanceGALAXY2[] = {
    MONUSEIMAGE(IMGGALAXY2),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031A98	1F	random screens + random effects - set image]
u32 monRandEffectChanceEARTHTEXT[] = {
    MONUSEIMAGE(IMGEARTHTEXT),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031AB4	20	random screens + random effects - set image]
u32 monRandEffectChanceTARGETEARTH[] = {
    MONUSEIMAGE(IMGTARGETEARTH),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031AD0	21	random screens + random effects - set image]
u32 monRandEffectChanceGALAXY3[] = {
    MONUSEIMAGE(IMGGALAXY3),
    MONHOLDTIME(20),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, HUNDRED_PERCENT_CHANCE)
};

//[80031AEC	22	random screens + random effects - colourizer]
u32 monRandChanceScrollOrZoomRandRGBN[] = {
    MONJUMPCHANCE(monRandChanceScrollOrZoomRed, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandChanceScrollOrZoomGreen, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monRandChanceScrollOrZoomBlue, TEN_PERCENT_CHANCE),
    MONRGBA(COLOR_SILVER, 60),
    MONJUMPTO(monRandChanceScrollOrZoom)
};

//[80031B24	23	random screens + random effects - colourizer]
u32 monRandChanceScrollOrZoomRed[] = {
    MONRGBA(COLOR_PERSIANRED, 60),
    MONJUMPTO(monRandChanceScrollOrZoom)
};

u32 monRandChanceScrollOrZoomGreen[] = {
    MONRGBA(COLOR_APPLE, 60),
    MONJUMPTO(monRandChanceScrollOrZoom)
};

u32 monRandChanceScrollOrZoomBlue[] = {
    MONRGBA(COLOR_GOVERNORBAY, 60),
    MONJUMPTO(monRandChanceScrollOrZoom)
};

u32 monRandChanceScrollOrZoom[] = {
    MONHOLDTIME(50),
    MONJUMPCHANCE(monAnim27RandomEffectScrollRight, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim28RandomEffectScrollUpFast, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim29RandomEffectScrollUp, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim2ARandEffectScrollZoom1, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim2ARandEffectScrollZoom2, TEN_PERCENT_CHANCE),
    MONHOLDTIME(300),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};


//[80031BB4	27	random screens + random effects - scroll right]
u32 monAnim27RandomEffectScrollRight[] = {
    MONHORZSCROLL(0x800, 120),
    MONHOLDTIME(120),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};

//[80031BD0	28	random screens + random effects - scroll up fast]
u32 monAnim28RandomEffectScrollUpFast[] = {
    MONVERTSCROLL(0x2000, 50),
    MONHOLDTIME(200),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};

//[80031BEC	29	random screens + random effects - scroll up]
u32 monAnim29RandomEffectScrollUp[] = {
    MONVERTSCROLL(0x2000, 200),
    MONHOLDTIME(200),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};

//[80031C08	2A	random screens + random effects - scroll and zoom]
u32 monAnim2ARandEffectScrollZoom1[] = {
    MONHORZSCROLLNA(0x288, 300),
    MONVERTSCROLLNA(0x3AA, 300),
    MONZOOMSQUARE(0x80, 200),
    MONHOLDTIME(300),
    MONHORZSCROLLNA(0x200, 50),
    MONVERTSCROLLNA(0x200, 200),
    MONZOOMSQUARE(0x400, 720),
    MONHOLDTIME(600),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};

//[80031C80	2B	random screens + random effects - scroll and zoom]
u32 monAnim2ARandEffectScrollZoom2[] = {
    MONHORZSCROLLNA(0x320, 400),
    MONVERTSCROLLNA(0x190, 400),
    MONZOOMSQUARE(0x80, 200),
    MONHOLDTIME(300),
    MONHORZSCROLLNA(0xC8, 200),
    MONVERTSCROLLNA(0x190, 800),
    MONZOOMSQUARE(0x200, 720),
    MONHOLDTIME(800),
    MONZOOMSQUARE(0x400, 720),
    MONHORZSCROLLNA(0x200, 100),
    MONVERTSCROLLNA(0x200, 60),
    MONHOLDTIME(500),
    MONJUMPTO(monAnim2CRandEffectWaitRoute)
};

//[80031D30	2C	random screens + random effects - wait and route]
u32 monAnim2CRandEffectWaitRoute[] = {
    MONHOLDTIME(50),
    MONJUMPCHANCE(monRandChanceScrollOrZoomRandRGBN, TEN_PERCENT_CHANCE),
    MONJUMPCHANCE(monAnim2DRandEffectFlash, TWENTY_PERCENT_CHANCE),
    MONJUMPTO(monAnim17RandImageEffect)
};

//[80031D58	2D	random screens + random effects - flash]
u32 monAnim2DRandEffectFlash[] = {
    MONHOLDTIME(50),
    MONRGBA(COLOR_WHITE, 10),
    MONRGBA(COLOR_BLACK, 5),
    MONRGBA(COLOR_WHITE, 10),
    MONHOLDTIME(25),
    MONRGBA(COLOR_BLACK, 200),
    MONHOLDTIME(500),
    MONJUMPTO(monAnim17RandImageEffect)
};

//[80031DA8	2E	red brightening screen]
u32 monAnim2ERedBrightening[] = {
     MONUSEIMAGE(IMGKEYBOARDKEY),
     MONZOOMSQUARE(0x200, 0),
     MONRGBA(COLOR_ALIZARINCRIMSON, 60),
     MONHOLDTIME(60),
     MONRGBA(COLOR_MINESHAFT2, 10),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031DF4	2F	green brightening screen]
u32 monAnim2FGreenBrightening[] = {
     MONUSEIMAGE(IMGKEYBOARDKEY),
     MONZOOMSQUARE(0x200, 0),
     MONRGBA(COLOR_APPLE, 60),
     MONHOLDTIME(60),
     MONRGBA(COLOR_MINESHAFT2, 10),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031E40	30	grey solid]
u32 monAnim30GreySolid[] = {
     MONUSEIMAGE(IMGKEYBOARDKEY),
     MONZOOMSQUARE(0x200, 0),
     MONRGBA(COLOR_MINESHAFT2, 10),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031E78	31	red solid]
u32 monAnim31RedSolid[] = {
     MONUSEIMAGE(IMGKEYBOARDKEY),
     MONZOOMSQUARE(0x200, 0),
     MONRGBA(COLOR_ALIZARINCRIMSON, 10),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031EB0	32	green solid]
u32 monAnim32GreenSolid[] = {
     MONUSEIMAGE(IMGKEYBOARDKEY),
     MONZOOMSQUARE(0x200, 0),
     MONRGBA(COLOR_APPLE, 10),
     MONHOLDTIME(10),
     MONLOOP()
};

//[80031EE8	33	black solid]
u32 monAnim33BlackSolid[] = {
     MONUSEIMAGE(0),
     MONRGBA(COLOR_BLACK, 0),
     MONSTOPANIM()
};

//[80031F00	34	???	Not Included in Normal List - linked @ 0x9544]
u32 monAnim34[] = {
     MONZOOMSQUARE(0x400, 0),
     MONHOLDTIME(1),
     MONZOOMSQUARE(0x1000, 20),
     MONHOLDTIME(20),
     MONLOOP()
};

//[80031F44	35	Taser	Not Included in Normal List!]
u32 monAnim35Taser[] = {
     MONUSEIMAGE(IMGBOND),
     MONHORZSCROLL(0x400, 20), MONHOLDTIME(20),
     MONVERTSCROLL(0x400, 20), MONRGBA(COLOR_BLACK, 20), MONHOLDTIME(20),
     MONZOOMSQUARE(0x200, 20), MONRGBA(COLOR_WHITE, 20), MONHOLDTIME(20),
     MONZOOMSQUARE(0x400, 20), MONHOLDTIME(20),
     MONLOOP()
};

/**
 * Address 0x80031FD0.
*/
ModelRenderData D_80031FD0 = {  NULL,
                                TRUE,
                                0x00000003,
                                NULL,

                                NULL,
                                0,
                                0,
                                0,

                                0,
                                0,
                                0,
                                0,

                                0,
                                {0,0,0,0},
                                {0,0,0,0},
                                CULLMODE_BOTH};

void sub_GAME_7F043838(coord3d *arg0, Mtxf *arg1)
{
    f32 sp124;
    f32 sp120;
    f32 sp11c;
    f32 sp118;
    f32 sp114;
    f32 f0;
    f32 sp10c;
    f32 sp108;
    f32 sp104;
    f32 a;
    f32 b;
    f32 stack;
    f32 spf4;
    f32 spf0;
    Mtxf spb0;
    Mtxf sp70;
    Mtxf sp30;
    coord3d sp24;

    f0 = sqrtf(arg0->f[0] * arg0->f[0] + arg0->f[1] * arg0->f[1] + arg0->f[2] * arg0->f[2]);

    sp10c = arg0->x / f0;
    sp108 = arg0->y / f0;
    sp104 = arg0->z / f0;

    if (sp10c == 0.0f && sp104 == 0.0f)
    {
        sp124 = 0.0f;
        sp120 = 0.0f;
        sp11c = sp108;
        sp118 = 1.0f;
        sp114 = 0.0f;
    }
    else
    {
        a = sqrtf(sp10c * sp10c + sp104 * sp104);
        b = sp10c / a;

        sp118 = sp104 / a;
        sp114 = -b;

        sp124 = sp108 * b;
        sp120 = -a;
        sp11c = sp108 * sp118;
    }

    spf4 = atan2f(sp118, sp114);

    matrix_4x4_set_rotation_around_y(-spf4, &spb0);

    sp24.x = sp124;
    sp24.y = sp120;
    sp24.z = sp11c;

    mtx4RotateVecInPlace(&spb0, sp24.f);

    spf0 = atan2f(sp24.x, sp24.y);

    matrix_4x4_set_rotation_around_y(-1.5707964f + spf4, &sp70);
    matrix_4x4_set_rotation_around_x(-1.5707964f - spf0, &sp30);

    matrix_4x4_multiply(&sp70, &sp30, arg1);
}

void sub_GAME_7F0439B8(ObjectRecord* obj, coord3d* pos, StandTile* stan, coord3d* arg3)
{
    Mtxf matrix;
    f32 temp_f0;

    sub_GAME_7F043838(arg3, &matrix);
    matrix_scalar_multiply(obj->model->scale, matrix.m[0]);
    objChangeShading(obj, pos, &matrix, stan);

    temp_f0 = chrpropBBOXGetYmin(chrobjGetBboxFromObjFile(obj->model->obj));

    obj->runtime_pos.f[0] -= temp_f0 * obj->mtx.m[1][0];
    obj->runtime_pos.f[1] -= temp_f0 * obj->mtx.m[1][1];
    obj->runtime_pos.f[2] -= temp_f0 * obj->mtx.m[1][2];

    chrobjCollisionRelated(obj);
}


bool objEmbed(PropRecord *prop, PropRecord *parent, Model *model, ModelNode *node)
{
    if (parent->flags & PROPFLAG_ONSCREEN)
    {
        ObjectRecord *obj = prop->obj;

        Mtxf mtx1;
        Mtxf mtx2;
        Mtxf mtx3;
        Mtxf* nodemtx;

        obj->embedment = embedmentAllocate();

        if (obj->embedment)
        {
            nodemtx = modelFindNodeMtx(model, node, 0);

            obj->runtime_bitflags |= RUNTIMEBITFLAG_EMBEDDED;

            chrpropDeregisterRooms(prop);
            chrpropDelist(prop);
            chrpropDisable(prop);

            obj->model->attachedto = model;
            obj->model->attachedto_objinst = node;

            chrpropReparent(prop, parent);

            matrix_4x4_copy(&obj->mtx, &mtx1);
            matrix_4x4_set_position(&obj->runtime_pos, &mtx1);
            matrix_4x4_multiply_homogeneous(currentPlayerGetViewToWorldMtxf(), nodemtx, &mtx2);
            matrix_4x4_invert_affine((f32 (*)[4]) &mtx2.m, (f32 (*)[4]) &mtx3.m);
            matrix_4x4_multiply_homogeneous((Mtxf* ) &mtx3.m, &mtx1, &obj->embedment->matrix);

            return TRUE;
        }
    }

    return FALSE;
}


/**
 * Named same as Perfect Dark.
*/
#if defined(VERSION_JP) || defined(VERSION_EU)
s32 propExplode(PropRecord *prop, s32 /* enum EXPLOSION_DEF */ explosionType)
#else
void propExplode(PropRecord *prop, s32 /* enum EXPLOSION_DEF */ explosionType)
#endif
