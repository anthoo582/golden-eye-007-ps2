#include <ultra64.h>
//#include <bondtypes.h>
#include "depuracion/avisos.h"
#include "colisiones/tiles_colision.h"
#include "graficos/escenario.h"
#include "personajes/ia.h"
#include "personajes/personajes.h"
#include "colisiones/interseccion_tiles.h"
#include <assert.h>

void getTileMidPoint(StandTile *tile, coord3d *out);

// bss
struct StanPrefixRecord {
    //CODE.bss:8007B120
    s32 stanfile;
    //CODE.bss:8007B124
    StandTile *ptr_firstroom;    // read as offset 4, hence the struct
};

struct StanPrefixRecord *stan_prefix;
s32 dword_CODE_bss_8007B124;

//CODE.bss:8007B128
StandTile *firststaninroom[139];
//CODE.bss:8007B354
s32 dword_CODE_bss_8007B354;
//CODE.bss:8007B358 //stan list array
StanRoomBounds g_StanRoomBounds[139];
//CODE.bss:8007B9DC
s32 dword_CODE_bss_8007B9DC; //region?
//CODE.bss:8007B9E0
s32 dword_CODE_bss_8007B9E0;

// All relating to a saved collision, but not one struct
//CODE.bss:8007B9E4
StandTile *stanSavedColl_tile;
//CODE.bss:8007B9E8
s32 stanSavedColl_pointI;
//CODE.bss:8007B9EC
s32 stanSavedColl_unknown;
//CODE.bss:8007B9F0
struct coord2d stanSavedColl_pntA;
//CODE.bss:8007B9F8
struct coord2d stanSavedColl_pntB;
//CODE.bss:8007BA00
f32 stanSavedColl_someMin;

//CODE.bss:8007BA04
PropRecord * stanSavedColl_posData;

//CODE.bss:8007BA08
s32 dword_CODE_bss_8007BA08;
//CODE.bss:8007BA0C
StandTile * dword_CODE_bss_8007BA0C;
//CODE.bss:8007BA10
StandTile *bfsTileStack[352];


// data

//D:80040F30
// Indexed by StandTile.mid.headerMid.special.
u8 g_StanTileSpecialFlags[] = {
    0x8D, 0x86, 0x04, 0xC5,
    0x9D, 0xA4, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

s32 stan_c_debug_notice_list_entry = 0;

//D:80040F44
f32 level_scale = 1.0;
//D:80040F48
f32 inv_level_scale = 1.0;
//D:80040F4C
u8 list_of_tilesizes[] = {
    0x20,0x20,0x20,0x20,
    0x28,0x30,0x38,0x40,
    0x48,0x50,0x58,0x00
};
//D:80040F58
struct StandTile * standTileStart = NULL;
//D:80040F5C
s32 ptr_firstroom_0 = 0;
//D:80040F60
struct StandTile* stanTileEnd = NULL;
//D:80040F64
s32 D_80040F64[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//D:80040FAC
s32 D_80040FAC = 0;
//D:80040FB0
s32 m_stanRegion = 0;
//D:80040FB4
s32 stanlinelog_flag = 0;

#if defined(LEFTOVERDEBUG)

s32 D_80040FB8[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0
};
#endif
//D:800413BC
s32 D_800413BC =  0;
//D:800413C0
f32 D_800413C0 =  0.0;
//D:800413C4
f32 D_800413C4 =  0.0;
//D:800413C8
s32 D_800413C8 =  1;
//D:800413CC
s32 D_800413CC =  1;
//D:800413D0
s32 D_800413D0[] =  {0, 0, 0, 0, 0, 0, 0, 0};


// rodata
//D:800585A0
const char aCDCC[] = "%c%d%c%c";
//D:800585AC
const char aStan_c_debug[] = "stan_c_debug";
//D:800585BC
const char aStanlinelog[] = "-stanlinelog";

// forward declarations

s32 stanIsSpecialBit1Set(StandTile *arg0, struct StandTileLocusCallbackRecord* arg1);
s32 stanCheckLinkedSpecialTile(StandTile *tile, s32 pointIdx, s32 arg2, s32 arg3, s32 arg4, s32 *outFlags);
s32 sub_GAME_7F0B21B0(StandTile **tileStack, f32 target_x, f32 target_z, f32 radius, s32 *rooms, s32 *count_rtn, s32 bufMax);
f32 getShortest2dDispToInfTripleEdge(StandTile *tile, s32 start3index, f32 p_x, f32 p_z);
StanCollisionResult sub_GAME_7F0B1DDC(struct StandTile**, f32, f32, f32, standTileLocusCallback_A_t, standTileLocusCallback_B_t, standTileLocusCallback_C_t, struct StandTileLocusCallbackRecord*);
s32 stanLocusAddTileRoomIfNew(StandTile *tile, struct StandTileLocusCallbackRecord *rec);
s32 stanGetLocusField0(struct StandTileLocusCallbackRecord *arg0);
s32 stanGetLocusCount(struct StandTileLocusCallbackRecord *arg0);
bool stanLocusEdgeIsAboveY(StandTile *tile, s32 edgeIndex, f32 edgeDist, f32 distToPointA, f32 distToPointB, f32 *yThreshold);

// end forward declarations

s32 stanBitwiseCastF32(f32 arg0)
{
    // disgusting
    return *(s32*)&arg0;
}


// maybe getstanroomID and returns a string
char *sub_GAME_7F0AEF3C(StandTile *tile)
{
    char *buffer;
    s32 nextidx;
    s32 type;
    s32 letter;
    s32 digit_raw;
    s32 masked_number;
    s32 idpart1;
    u8 idpart2;
    s32 idx;
    
    idx = D_80040FAC;
    buffer = (char *)D_80040F64 + (idx * 9);
    
    /* Los 16 bits altos y el byte bajo del identificador de 24 bits. */
    idpart1 = (u16) (tile->id >> 8);
    digit_raw = tile->id & 0xFF;
    idpart2 = digit_raw;
    
    letter = idpart2 >> 3;
    idx = (idx + 1) & 7;
    masked_number = idpart1 & 0x7fff;
    type = (idpart1 >> 15) & 1;
    letter &= 0x1f;
    nextidx = idx;
    digit_raw = idpart2 & 7;
    
    if (digit_raw)
    {
        idpart1 = (u16) (tile->id >> 8);
    }
    
    D_80040FAC = nextidx;
    
    if (!digit_raw)
    {
        if (digit_raw && digit_raw);
        
        idpart1 = 0;
    }
    else 
    {
        idpart1 = digit_raw + '0';
    }
    
    sprintf(buffer, aCDCC, type + 'p', masked_number, letter + 'a', idpart1);
    
    return buffer;
}


/**
 * Unreferenced.
 */
void sub_GAME_7F0AEFE0(StandTile *tile)
{
    sub_GAME_7F0AEF3C(tile); //maybe getstanroomID
}


//stanChecksf
u32 stanRemovedAnimationRoutine(s32 arg0) 
{
#ifdef DEBUG
    if (arg0 < ptr_firstroom_0)
    {
        osSyncPrintf("checksf: ERROR line %d %08x<%08x", __LINE__, arg0, ptr_firstroom_0);
    }
    if (stanTileEnd < arg0)
    {
        osSyncPrintf("checksf: ERROR line %d %08x>%08x", __LINE__, arg0, stanTileEnd);
    }
#endif
    return 0;
}


void stanInit(void) 
{
    debTryAdd(&stan_c_debug_notice_list_entry, &aStan_c_debug); //"stan_c_debug");
}


/**
 * Address: 7F0AF038
 */
void stanBuildRoomData(void)
{
    StandTile *tile;
    u8 lastRoom;
    s32 i;
    s32 j;
    s32 k;

    lastRoom = 0xff;
    dword_CODE_bss_8007B9DC = 0;

    // Must remain on one line for matching.
    for (k = 0; k < 139; k++) firststaninroom[k] = NULL;

    tile = stan_prefix->ptr_firstroom;

    while (*(u32 *)tile)
    {
        if (tile->room != lastRoom)
        {
            lastRoom = tile->room;

            if (dword_CODE_bss_8007B9DC <= lastRoom)
            {
                dword_CODE_bss_8007B9DC = lastRoom + 1;
            }

            firststaninroom[lastRoom] = tile;

            g_StanRoomBounds[lastRoom].min[0] = g_StanRoomBounds[lastRoom].min[1] = g_StanRoomBounds[lastRoom].min[2] = 0x7fff;
            g_StanRoomBounds[lastRoom].max[0] = g_StanRoomBounds[lastRoom].max[1] = g_StanRoomBounds[lastRoom].max[2] = -0x8000;
        }

        for (i = 0; i < (tile->tail.hdrTail.pointCount & 0xf); i++)
        {
            for (j = 0; j < 3; j++)
            {
                if (tile->points[i].AsArray[j] < g_StanRoomBounds[lastRoom].min[j])
                {
                    g_StanRoomBounds[lastRoom].min[j] = tile->points[i].AsArray[j];
                }

                if (tile->points[i].AsArray[j] > g_StanRoomBounds[lastRoom].max[j])
                {
                    g_StanRoomBounds[lastRoom].max[j] = tile->points[i].AsArray[j];
                }
            }
        }

        tile = (StandTile *)(((u8 *)tile) + list_of_tilesizes[tile->tail.hdrTail.pointCount & 0xf]);
    }
}


/**
 * Address: 7F0AF20C
 * 
 * Finds the highest stan file beneath pos. If a tile is found, yRtn is set to the tile
 * height beneath pos.
 * @returns NULL if no suitable tile is found.
 */
StandTile *stanFindTileBelowPos(coord3d *pos, u8 *rooms, f32 *yRtn)
{
    StandTile *firstTile;
    f32 scaled[3];
    StandTile *tile;
    s16 scaledShort[3];
    coord3d *midPointPtr;
    u8 *tileSizes;
    StandTile *tileStack;
    StandTile *bestTile;
    f32 maxY;
    f32 bestY;
    f32 edgeDist;
    f32 tileY;
    s32 nearEdge;
    coord3d midPoint;
    s32 tailhalf;
    s32 room;
    StandTile **roomFirstTiles;
    s32 i;

    maxY = 32767.0f;
    bestY = -3.4028235e38f;
    bestTile = NULL;

    scaled[0] = pos->x * level_scale;
    scaled[1] = pos->y * level_scale;
    scaled[2] = pos->z * level_scale;

    if (maxY < scaled[1]) 
    {
        scaled[1] = maxY;
    }

    if (scaled[1] < -32767.0f) 
    {
        scaled[1] = -32767.0f;
    }

    scaledShort[0] = scaled[0];
    scaledShort[1] = scaled[1];
    scaledShort[2] = scaled[2];

    tileSizes = list_of_tilesizes;
    midPointPtr = &midPoint;
    room = 0; \
    if (dword_CODE_bss_8007B9DC > 0) \
    { \
        roomFirstTiles = (StandTile **) &firststaninroom; \
        do 
        {
            firstTile = *roomFirstTiles;
            
            if (firstTile != NULL)
            {
                if (scaledShort[0] < (&((StanRoomBounds *) g_StanRoomBounds)[room])->minX)
                {
                    goto next_room;
                }

                if ((&((StanRoomBounds *) g_StanRoomBounds)[room])->maxX < scaledShort[0])
                {
                    goto next_room;
                }

                if (scaledShort[2] < (&((StanRoomBounds *) g_StanRoomBounds)[room])->minZ)
                {
                    goto next_room;
                }

                if ((&((StanRoomBounds *) g_StanRoomBounds)[room])->maxZ < scaledShort[2])
                {
                    goto next_room;
                }

                if (scaledShort[1] < (&((StanRoomBounds *) g_StanRoomBounds)[room])->minY)
                {
                    goto next_room;
                }

                if (rooms != NULL)
                {
                    for (i = 0; (rooms[i] != 0xff) && (i != 4); i++)
                    {
                        if (room == rooms[i])
                        {
                            goto found_room;
                        }
                    }
                    goto next_room;
found_room:
                    ;
                }

                tile = firstTile;
                firstTile = *roomFirstTiles;

                while (((*((u32 *) tile)) != 0) && (tile->room == room))
                {
                    for (i = 0; i < 3; i++)
                    {
                        edgeDist = getShortest2dDispToInfTripleEdge(tile, i, scaled[0], scaled[2]);

                        if (edgeDist < -2.0f)
                        {
                            goto nexttile;
                        }
                        
                        if (edgeDist < 2.0f)
                        {
                            nearEdge = 1;
                        }
                    }
                    
                    if (stanTileHasZeroArea(tile))
                    {
                        goto nexttile;
                    }
                    
                    if (nearEdge)
                    {
                        getTileMidPoint(tile, midPointPtr);
                        tileStack = tile;
                        
                        if (!walkTilesBetweenPoints_NoCallback(&tileStack, midPointPtr->x, midPointPtr->z, pos->x, pos->z)) 
                        {
                            goto nexttile;
                        }
                        
                        if (tileStack != tile) 
                        {
                            goto nexttile;
                        }
                    }
                    
                    tileY = stanGetPositionYValue(tile, pos->x, pos->z);
                    
                    if (pos->y < tileY)
                    {
                        goto nexttile;
                    }
                    
                    if (bestY < tileY)
                    {
                        bestTile = tile;
                        bestY = tileY;
                    }
nexttile:
                    tailhalf = tile->tail.half;
                    tile = (StandTile *) (((u8 *) tile) + list_of_tilesizes[(tailhalf >> 12) & 0xf]); \
                } \
next_room:
                ;
            }
            
            room++;
            roomFirstTiles++;
        } while (room < dword_CODE_bss_8007B9DC);
    }
    
    if ((bestTile != NULL) && (yRtn != NULL))
    {
        *yRtn = bestY;
    }
        
    return bestTile;
}


void stanLoadFile(struct StanPrefixRecord *file)
{
    struct StanPrefixRecord *prefix = &stan_prefix;
    s32 tokenIndexMask;

    m_stanRegion = 1;
    tokenIndexMask = !file->ptr_firstroom;
    prefix->stanfile = file;
    tokenIndexMask = 1;

    /*
     * Matching artifacts.
     */
    if (prefix);
    if (prefix);
    if (prefix);

    standTileStart = (StandTile *)(((u8 *)file->ptr_firstroom) - 0x80);

    if (tokenFind(tokenIndexMask, aStanlinelog))
    {
        stanlinelog_flag = 1;
    }

    stanBuildRoomData();
    setLevelScale(1.0f);
}


//stanRegion()
void sub_GAME_7F0AF630(s32 arg0)
{
#ifdef DEBUG
    StandTile **rooms;

    rooms = &stan_prefix->ptr_firstroom;

    if (arg0 < 0)
    {
        if (rooms[m_stanRegion - 1] != NULL)
        {
            m_stanRegion--;
        }
    }
    else if (arg0 == 0)
    {
        m_stanRegion = 1;
    }
    else if (rooms[m_stanRegion] != NULL)
    {
        m_stanRegion++;
    }

    osSyncPrintf("stanRegion():  region=%d", m_stanRegion);
#endif
    return;
}


/**
 * Address: 7F0AF638
 * 
 * Unreferenced
 * 
 * Somewhere in this function a loop is checked for overflow
 * if (i < param4)
 * {
 *     printf("stanFillin: Stack overflow %d>%d",local_20,uStack);
 * }
 */
s32 stanFillin(StandTile *starttile, u8 targetbit, StandTile **stack) // Canonical function name
{
    StandTile *tile;
    StandTile *linkedtile;
    StandTilePoint *point;
    s32 pointcount;
    s32 link;
    s32 result;
    s32 count;
    s32 i;
    s32 stackcount;

    count = 0;
    stack[0] = starttile;
    stackcount = 1;

    for (stack += stackcount; stackcount != 0;)
    {
        tile = stack[-1];
        stackcount--;
        stack--;
        i = 0;

        if (targetbit != ((tile->id >> 23) & 1))
        {
            tile->id ^= 0x800000;
            result = stanTileHasZeroArea(tile);
            point = (StandTilePoint *) tile;

            if (stackcount);
            
            if (result == 0)
            {
                count++;
            }

            pointcount = ((&tile->tail)->half >> 12) & 0xf;

            if (pointcount > 0)
            {
                do
                {
                    link = point[1].link;
                    i++;

                    if (stackcount);
                    
                    if ((link >> 4) != 0)
                    {
                        linkedtile = (StandTile *) (((u8 *) standTileStart) + (((0, link)) << 3));

                        if (targetbit != ((linkedtile->id >> 23) & 1))
                        {
                            *stack = linkedtile;
                            pointcount = (tile->tail.half >> 12) & 0xf;
                            stackcount++;
                            stack++;
                        }
                    }

                    point++;

                    if (starttile);
                }
                while (i < pointcount);
            }
        }
    }

    return count;
}


/**
 * Address: 7F0AF760
 * 
 * Returns true if x/z coords from the three point indices out of tile->tail.half are colinear i.e. the triangle has zero horizontal area.
 */
bool stanTileHasZeroArea(StandTile *tile)
{
    s32 AB[3];
    s32 AC[3];
    u32 crossStore[2];
    s32 temp1, temp2, temp3;
    

    temp1 = (tile->tail.half >> 8) & 0xf;
    temp2 = (tile->tail.half >> 4) & 0xf;
    temp3 = (tile->tail.half) & 0xf;

    AB[0] = tile->points[temp2].x - tile->points[temp1].x;
    AB[2] = tile->points[temp2].z - tile->points[temp1].z;
    
    AC[0] = tile->points[temp3].x - tile->points[temp1].x;
    AC[2] = tile->points[temp3].z - tile->points[temp1].z;

    crossStore[0] = (AB[2] * AC[0]) - (AB[0] * AC[2]);

    return crossStore[0] == 0;
}


/**
 * Address: 7F0AF808
 * 
 * Unreferenced.
 */
StandTile *stanFindFloorTileBelowY(f32 x, f32 maxY, f32 z, f32 radius)
{
    StandTile *tileStack[2];
    StandTile *tile;
    s32 temp;

    tile = stan_prefix->ptr_firstroom;

    while (*(u32 *)tile != 0)
    {
        tileStack[0] = tile;

        if (stanTileHasZeroArea(tile) == 0)
        {
            if (isPointInsideTriStandTileUnscaled_Maybe(tile, x, z))
            {
                if (sub_GAME_7F0B20D0(tileStack, x, z, radius))
                {
                    if (tileStack[0] == tile)
                    {
                        if (stanGetPositionYValue(tile, x, z) < maxY)
                        {
                            return tile;
                        }
                    }
                }
            }
        }

        temp = tile->tail.hdrTail.pointCount;
        tile = (StandTile *)((u8 *)tile + list_of_tilesizes[temp & 0xf]);
    }

    return NULL;
}
void getTileMidPoint(StandTile *tile, coord3d *out)
{
    u16 tail;
    u8 indexA;
    u32 indexB;
    u32 indexC;
    StandTilePoint *pointA;
    StandTilePoint *pointB;
    unsigned int new_var2;
    StandTilePoint *pointC;
    s16 *new_var3;

    tail = (indexC = tile->tail.half);
    new_var2 = (tail & 0xFFFF) >> 4;
    indexA = (tail >> 8) & 0xf;
    indexB = new_var2 & 0xf;
    indexC = indexC & 0xf;
    new_var3 = &(&tile->points[indexC])->x;
    pointA = &tile->points[indexA];
    pointB = &tile->points[indexB];
    out->x = (((((f32) pointA->x) + ((f32) pointB->x)) + ((f32) (*new_var3))) / 3.0f) * inv_level_scale;
    out->y = (((((f32) (&tile->points[indexA])->y) + ((f32) pointB->y)) + ((f32) (&tile->points[indexC])->y)) / 3.0f) * inv_level_scale;
    out->z = (((((f32) (&tile->points[indexA])->z) + ((f32) pointB->z)) + ((f32) ((float) (&tile->points[indexC])->z))) / 3.0f) * inv_level_scale;
}


void getPointJustInsideOfTileTriple(StandTile *tile, s32 tripleIndex /*canonically c */, coord3d *out)
{
    coord3d midPoint;
    s32 pntIndex;

    #ifdef DEBUG
    assert(c<3);
    #endif

    pntIndex = (tile->tail.half >> (8 - (tripleIndex * 4))) & 0xf;
    
    if (1);
    if (&midPoint);
    
    out->x = ((f32) tile->points[pntIndex].x) * inv_level_scale;
    out->y = ((f32) tile->points[pntIndex].y) * inv_level_scale;
    out->z = ((f32) tile->points[pntIndex].z) * inv_level_scale;
    
    getTileMidPoint(tile, &midPoint);
    
    // 10% of the way from the actual tile point towards the tile's centre.
    out->x = (midPoint.x * 0.1f) + (0.9f * out->x);
    out->y = (midPoint.y * 0.1f) + (0.9f * out->y);
    out->z = (midPoint.z * 0.1f) + (0.9f * out->z);
}


/*
* Address: 0x7F0AFB1C
 */
f32 sub_GAME_7F0AFB1C(coord3d *p,coord3d *q)
{
    // Should be a coord3d or vec3d, but they used an array which
    // causes lots of data reads and writes to the stack.
    f32 components[3];

    components[0] = q->x - p->x;
    components[1] = q->y - p->y;
    components[2] = q->z - p->z;

    return components[0]*components[0] + components[1]*components[1] + components[2]*components[2];
}


StandTile *sub_GAME_7F0AFB78(f32 *x, f32 *y, f32 *z, f32 arg3)
{
    StandTile *tile;
    s32 tileTail;
    StandTile *stack[1];
    StandTile *bestTile;
    s32 i;
    s32 midpointIndex;
    coord3d original;
    coord3d candidate;
    f32 bestDist;
    f32 dist;

    bestTile = NULL;
    original.x = *x;
    original.y = *y;
    original.z = *z;
    midpointIndex = 3;
    bestDist = M_U32_MAX_VALUE_F;

    if (&original);

    tile = stan_prefix->ptr_firstroom;

    if (*((u32 *) tile))
    {
        do
        {
            if (((tile->id >> 23) & 1) != 1)
            {
                if (stanTileHasZeroArea(tile) == FALSE)
                {
                    for (i = 0; i != 4; i++)
                    {
                        if (i == midpointIndex)
                        {
                            getTileMidPoint(tile, &candidate);
                        }
                        else
                        {
                            getPointJustInsideOfTileTriple(tile, i, &candidate);
                        }

                        stack[0] = tile;

                        if (sub_GAME_7F0B20D0(stack, candidate.x, candidate.z, arg3) < 0)
                        {
                            if (x);
                            if (y);
                            if (z);

                            dist = sub_GAME_7F0AFB1C(&candidate, &original);

                            if (dist < bestDist)
                            {
                                bestTile = tile;
                                bestDist = dist;
                                *x = candidate.x;
                                *y = candidate.y;
                                *z = candidate.z;
                            }
                        }
                    }
                }
            }

            tileTail = tile->tail.half;
            tile = (StandTile *) (((u8 *) tile) + list_of_tilesizes[(tileTail >> 12) & 0xf]);
            
        } while (*((u32 *) tile));
    }

    return bestTile;
}


// Returns the shortest distance from (p_x,p_z) to the infinite extention of tile's index-th edge, projected into XZ.
// Where the edge is vertical (or degenerate) they just return the distance between the points.
// cannonically tile is sf and index is ei
f32 getShortest2dDispToInfTileEdge(StandTile *tile,s32 index,f32 p_x,f32 p_z)
{
    s32 nextIndex;
    f32 edge_x;
    f32 edge_z;
    f32 edge_len; //canonically d

    f32 v_x;
    f32 v_z;
    f32 crossProduct;

    // 3 unused. We use 2 for the points to make our code cleaner,
    //   though it seems much more likely that the variables were used in the else clause.
    struct StandTilePoint* currPnt;
    struct StandTilePoint* nextPnt;
    f32 UNUSED;

    #ifdef DEBUG
    assert(ei<getsides(sf));
    #endif

    // Omiting the '& 0xF' is equivalent, but keeping it is necessary to match.
    // Perhaps the structure isn't correct but this seems much cleaner than doing an explicit >> 0xC.
    nextIndex = (index + 1) % STAN_TAIL_E(tile);

    nextPnt = &tile->points[nextIndex];
    currPnt = &tile->points[index];
    edge_x = (f32)(nextPnt->x - currPnt->x);
    edge_z = (f32)(nextPnt->z - currPnt->z);

    edge_len = sqrtf(edge_x * edge_x + edge_z * edge_z);

    if (edge_len == 0) {
        // Degenerate case, edge is vertical
        // They just return the distance between the points, which is sensible and the correct value in 3 dimensions.
        v_x = p_x - (f32)tile->points[nextIndex].x;
        v_z = p_z - (f32)tile->points[nextIndex].z;
        return sqrtf(v_x * v_x + v_z * v_z);
    }
    else
    {
        #ifdef DEBUG
        assert(d>0.0f);
        #endif

        // | (AP x AB) / ||AB|| | = ||PA|| sin(a),
        // so we're returning the SIGNED displacement
        crossProduct = (
            edge_z * (p_x - (f32)tile->points[index].x)
            +
            -edge_x * (p_z - (f32)tile->points[index].z)
        );
        return crossProduct / edge_len;
    }

}


f32 getShortest2dDispToInfTripleEdge(StandTile *tile, s32 start3index, f32 p_x, f32 p_z)
{
    f32 dx;
    f32 edgeX;
    f32 edgeZ;
    f32 edgeLen;
    f32 dz;
    f32 crossProduct;
    s32 end3index;
    s32 currPntI;
    s32 nextPntI;
    s32 tail;

    #ifdef DEBUG
    assert(ei<getsides(sf));
    #endif

    nextPntI = 2;

    if (start3index != nextPntI) {
        end3index = start3index + 1;
    } else {
        end3index = 0;
    }

    start3index = (tile->tail.half >> (8 - (start3index << nextPntI))) & 0xf;
    end3index = (tile->tail.half >> (8 - (end3index << nextPntI))) & 0xf;

    edgeX = tile->points[end3index].x - tile->points[start3index].x;
    edgeZ = tile->points[end3index].z - tile->points[start3index].z;
    edgeLen = sqrtf((edgeX * edgeX) + (edgeZ * edgeZ));

    if (edgeLen == 0.0f) {
        dx = p_x - tile->points[end3index].x;
        dz = p_z - tile->points[end3index].z;
        return sqrtf((dx * dx) + (dz * dz));
    }

    #ifdef DEBUG
    assert(d>0.0f);
    #endif

    crossProduct = (edgeZ * (p_x - tile->points[start3index].x)) + (-edgeX * (p_z - tile->points[start3index].z));
    return crossProduct / edgeLen;
}


f32 getShortest2dDispToInfTileEdgeUnscaled(StandTile *tile, int index,f32 x,f32 z)
{
  f32 disp;

  disp = getShortest2dDispToInfTileEdge(tile, index, x * level_scale, z * level_scale);
  return disp * inv_level_scale;
}


f32 getShortest2dDispToInfTripleEdgeUnscaled(StandTile *tile,s32 start3index,f32 p_x,f32 p_z)
{
  f32 disp;

  disp = getShortest2dDispToInfTripleEdge(tile, start3index, p_x * level_scale, p_z * level_scale);
  return disp * inv_level_scale;
}

#include "tiles_colision/parte_02_distToTilePnt2D.inc.c"
#include "tiles_colision/parte_03_stanTestVolume.inc.c"
#include "tiles_colision/parte_04_stanRenderDebugStanView.inc.c"
