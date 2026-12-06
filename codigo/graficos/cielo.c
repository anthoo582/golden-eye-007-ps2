#include <ultra64.h>
#include "memoria/bancos_memoria.h"
#include "graficos/cielo.h"
#include "jugador/jugadores.h"
#include "graficos/mipmap_agua.h"
#include "jugador/vista_bond.h"
#include "niveles/nivel.h"
#include "graficos/niebla.h"
#include "graficos/escenario.h"
#include "graficos/modos_microcodigo.h"
#include "graficos/ajustes_video.h"
#include "graficos/banco_imagenes.h"

#define SKYABS(val) (val >= 0.0f ? (val) : -(val))

// bss
s32 g_SkyStageNum;

s32 dword_CODE_bss_80079E94;
Mtxf dword_CODE_bss_80079E98;
u32 dword_CODE_bss_80079ED8;



/*
* Address: 0x7F093880
*/
void skyGetWorldPosFromScreenPos(f32 offset_x, f32 offset_y, coord3d* out) {
    Mtxf* player_mtxf;
    coord2d coords;
    f32 screen_top;

    player_mtxf = currentPlayerGetViewToWorldMtxf();
    coords.x = getPlayer_c_screenleft() + offset_x;
    screen_top = getPlayer_c_screentop();
    coords.y = fogGetCurrentEnvironmentp()->WaterConcavity + (offset_y + screen_top);
    transformAndNormalizeByLength2Dto3D(&coords, out, 100.0f);
    mtx4RotateVecInPlace(player_mtxf, out->f);
}

/*
* Address: 0x7F0938FC
*/
bool skyIsScreenCornerInSky(coord3d *corner3dpos, coord3d *dstpos, f32 *dstfrac)
{
    coord3d *eye = bondviewGetCurrentPlayersPosition();
    f32 f12 = 2.0f * corner3dpos->y / sqrtf(corner3dpos->f[0] * corner3dpos->f[0] + corner3dpos->f[2] * corner3dpos->f[2] + 0.0001f);
    f32 sp2c;
    f32 f12_2;
    f32 sp24;
    u32 stack[2];
#ifdef DEBUG
    assert(eye[1] < fogGetCurrentEnvironmentp()->skyheight); //canonically bgFogGet()
#endif

    if (f12 > 1.0f)
    {
        f12 = 1.0f;
    }

    *dstfrac = 1.0f - f12;

    if (corner3dpos->y == 0.0f)
    {
        sp24 = 0.01f;
    }
    else
    {
        sp24 = corner3dpos->y;
    }

    if (sp24 > 0.0f)
    {
        sp2c = (fogGetCurrentEnvironmentp()->CloudRepeat - eye->y) / sp24;
        f12_2 = sqrtf(corner3dpos->f[0] * corner3dpos->f[0] + corner3dpos->f[2] * corner3dpos->f[2]) * sp2c;

        if (f12_2 > 300000)
        {
            sp2c *= 300000 / f12_2;
        }

        dstpos->x = eye->x + sp2c * corner3dpos->f[0];
        dstpos->y = eye->y + sp2c * sp24;
        dstpos->z = eye->z + sp2c * corner3dpos->f[2];

        return TRUE;
    }

    return FALSE;
}


/*
* Address: 0x7F093A78
*/
bool skyIsCornerInWater(coord3d *corner3dpos, coord3d *dstpos, f32 *dstfrac)
{
    coord3d *eye = bondviewGetCurrentPlayersPosition();
    f32 f12 = -2.0f * corner3dpos->y / sqrtf(corner3dpos->f[0] * corner3dpos->f[0] + corner3dpos->f[2] * corner3dpos->f[2] + 0.0001f);
    f32 sp2c;
    f32 f12_2;
    f32 sp24;
    u32 stack[2];
#ifdef DEBUG
    assert(eye[1] < fogGetCurrentEnvironmentp()->seaheight);
#endif

    if (f12 > 1.0f)
    {
        f12 = 1.0f;
    }

    *dstfrac = 1.0f - f12;

    if (corner3dpos->y == 0.0f)
    {
        sp24 = -0.01f;
    }
    else
    {
        sp24 = corner3dpos->y;
    }

    if (sp24 < 0.0f)
    {
        sp2c = (fogGetCurrentEnvironmentp()->WaterRepeat - eye->y) / sp24;
        f12_2 = sqrtf(corner3dpos->f[0] * corner3dpos->f[0] + corner3dpos->f[2] * corner3dpos->f[2]) * sp2c;

        if (f12_2 > 300000)
        {
            sp2c *= 300000 / f12_2;
        }

        dstpos->x = eye->x + sp2c * corner3dpos->f[0];
        dstpos->y = eye->y + sp2c * sp24;
        dstpos->z = eye->z + sp2c * corner3dpos->f[2];

        return TRUE;
    }

    return FALSE;
}

/*
* Address: 0x7F093BFC
*/
void skyCalculateEdgeVertex(coord3d *base, coord3d* ref, coord3d* out)
{
    f32 mult;

    mult = base->y / (base->y - ref->y);
    out->x = ((ref->x - base->x) * mult) + base->x;
    out->y = 0.0f;
    out->z = ((ref->z - base->z) * mult) + base->z;
}

f32 skyClamp(f32 a, f32 b, f32 c)
{
    if (a < b)
    {
        return b;
    }

    if (c < a)
    {
        return c;
    }

    return a;
}


f32 skyRound(f32 arg0)
{
    return (f32) (s32) (arg0 + 0.5f);
}


void skyChooseCloudVtxColour(SkyRelated18 *arg0, f32 arg1)
{
    f32 r = fogGetCurrentEnvironmentp()->Red;
    f32 g = fogGetCurrentEnvironmentp()->Green;
    f32 b = fogGetCurrentEnvironmentp()->Blue;
    u32 unused;

    arg0->r = r + fogGetCurrentEnvironmentp()->CloudRed   * (1.0f - r / 255.0f) * (1.0f - arg1);
    arg0->g = g + fogGetCurrentEnvironmentp()->CloudGreen * (1.0f - g / 255.0f) * (1.0f - arg1);
    arg0->b = b + fogGetCurrentEnvironmentp()->CloudBlue  * (1.0f - b / 255.0f) * (1.0f - arg1);

    arg0->a = 0xff;
}

/*
* Address: 0x7F093FA4
*/
void skyChooseWaterVtxColour(SkyRelated18 *arg0, f32 arg1)
{
    f32 r = fogGetCurrentEnvironmentp()->Red;
    f32 g = fogGetCurrentEnvironmentp()->Green;
    f32 b = fogGetCurrentEnvironmentp()->Blue;
    u32 unused;

    arg0->r = r + fogGetCurrentEnvironmentp()->WaterRed   * (1.0f - r / 255.0f) * (1.0f - arg1);
    arg0->g = g + fogGetCurrentEnvironmentp()->WaterGreen * (1.0f - g / 255.0f) * (1.0f - arg1);
    arg0->b = b + fogGetCurrentEnvironmentp()->WaterBlue  * (1.0f - b / 255.0f) * (1.0f - arg1);
    arg0->a = 0xff;
}

/*
* Address: 0x7F094298
* Has to do with converting a float to a 32-bits value that's later read in two 16-bits parts
* Possibly converting floats to fixed point
*/
u32 sub_GAME_7F094298(f32 arg0)
{
    u32 result;

    if (arg0 > 32767.9f) { arg0 = 32767.9f; }
    if (arg0 < -32767.9f) { arg0 = -32767.9f; }

    if (arg0 < 0)
    {
        result = arg0 * -65536;
        result = -result;
    }
    else
    {
        result = 65536 * arg0;
    }

    return result;
}


void skySetStageNum(s32 stagenum) {
  g_SkyStageNum = stagenum;
}


/*
* Address: 0x7F094438
*/
void skyTick(void)
{
    #if defined(VERSION_EU)
    g_SkyCloudOffset += g_GlobalTimerDelta;
    #else
    g_SkyCloudOffset += g_ClockTimer;
    #endif
    if ( g_SkyCloudOffset > 4096.0f)
    {
        g_SkyCloudOffset -= 4096.0f;
    }
}

Gfx* sub_GAME_7F09343C(Gfx*, s32);
#include "cielo/parte_02_skyRender.inc.c"
#include "cielo/parte_03_gdl.inc.c"
#include "cielo/parte_04_skyRenderTri.inc.c"
#include "cielo/parte_05_skyRenderFull.inc.c"
