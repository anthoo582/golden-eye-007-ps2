
/**
 * Address: 7F0B2D48
 */
Gfx * stanRenderDebugStanView(Gfx *arg0) {
    return arg0;
}


 /**
 * Get 24bit id stanIdHi from id string
 * @param stanIdHi: 1bit Type, 15bit Integer ID.
 * @param stanIdLo: 5bit stanIdLo File (a-z) and 3bit subtri 0-7
 * canonically Named
 */
void stanPackId(char *id, u16 *stanIdHi, u8 *stanIdLo)
{
    u32   bitsnumber; // sp3c
    char *str_end;    // sp38
    s32   y;          // sp34
    s32   bitsletter; // sp30
    s32   bitsfile;   // sp2c
    s32   bitssubtri; // sp28
    s32   var1;       // sp24

    var1 = id[0] - 'p';

    if (var1 < 0 || var1 > 1) // is p or q the first char (q never used?)
    {
        #ifdef ENABLE_LOG
            osSyncPrintf("stanPackId(): Bad letter chr \'%c\' in \"%s\"\n", id[0], id);
        #endif
    }
    else
    {
        bitsletter = id[0] - 'p'; // yes this is right, Im duplicated.
        bitsnumber = strtol(id + 1, &str_end, 10);

        if (id == str_end - 1)
        {
            #ifdef ENABLE_LOG
                osSyncPrintf("stanPackId(): Bad integer in \"%s\"\n", id);
            #endif
        }
        else if (bitsnumber <= 32767)
        {
            if (str_end[0] - 'a' < 0 || str_end[0] - 'a' >= 26)
            {
                #ifdef ENABLE_LOG
                    osSyncPrintf("stanPackId(): Bad file chr \'%c\' in \"%s\"\n", str_end[0], id);
                #endif
            }
            else
            {
                bitsfile = str_end[0] - 'a';
                if (1)
                    ;
                bitssubtri = str_end[1];

                if (bitssubtri != 0 && bitssubtri != '0')
                {
                    bitssubtri -= '0';
                }

                if (bitssubtri < 0 || bitssubtri >= 8)
                {
                    #ifdef ENABLE_LOG
                        osSyncPrintf("stanPackId(): Bad subtri chr \'%c\' in \"%s\"\n", str_end[1], id);
                    #endif
                }
                else
                {
                    if (str_end[1] == 0 || str_end[2] == 0)
                    {
                        #ifdef DEBUG
                        assert(bitsletter>=0&&bitsletter<=1);     // # 1094 "stan.c"
                        assert(bitsnumber>=0&&bitsnumber<=32767); // # 1095 "stan.c"
                        assert(bitsfile >=0&&bitsfile <=31);      // # 1096 "stan.c"
                        assert(bitssubtri>=0&&bitssubtri<=7);     // # 1097 "stan.c"
                        #endif
                        *stanIdHi = bitsletter << 0xf | bitsnumber;
                        *stanIdLo = bitsfile << 3 | bitssubtri;
                        return;
                    }
                    else
                    {
                        #ifdef ENABLE_LOG
                            osSyncPrintf("stanPackId(): Stan id too long \"%s\"\n", id);
                        #endif
                    }
                }
            }
        }
        else
        {
            #ifdef ENABLE_LOG
                osSyncPrintf("stanPackId(): Integer %d out of range in \"%s\"\n", bitsnumber, id);
            #endif
        }
    }
    *stanIdHi = -1;
    *stanIdLo = -1;
    return;
}


struct StandTilePoint *stanMatchTileName(char *id)
{
    StandTilePoint *tile;
    u16 stanIdHi;
    u8 stanIdLo;
    s16 tmp;

    if (*id == '\0') {
        return NULL;
    }

    stanPackId(id, &stanIdHi, &stanIdLo);

    tile = stan_prefix->ptr_firstroom;

    while (*(u32 *)tile != 0) {
#ifdef TARGET_PS2
        /* El nombre es el id de 24 bits de la casilla: en la N64 sus bytes 0-1 son stanIdHi y el 2
         * stanIdLo, que es lo que se comparaba byte a byte; en el EE el campo de bits guarda esos
         * bytes en el orden contrario y ninguna casilla coincidia, asi que todos los pads caian en
         * la busqueda por posicion y algunos (casi todos los de Frigate) quedaban sin casilla. */
        if (((StandTile *) tile)->id == (((u32) stanIdHi << 8) | stanIdLo)) {
            return tile;
        }
#else
        if ((u16)tile->x == stanIdHi) {
            if (*((u8 *)&tile->y) == stanIdLo) {
                return tile;
            }
        }
#endif

        tmp = tile->link;
        tile = (StandTilePoint *)((u8 *)tile +
            list_of_tilesizes[(tmp >> 12) & 0xf]);
    }

    return NULL;
}


#ifdef XBLADEBUG
StandTile RemovedDebugFunctionOrXBLAUnique_7F0B2EFC()
{
    lVar1 = param_2;
    local_10 = *(stanPrefix + 4);
    cStack00000017 = param_1;
    sStack0000001e = param_2;
    while( true ) {
    if (*local_10 == 0) {
        return NULL;
    }
    cVar2 = sStack0000001e;
    if ((*local_10 == sStack0000001e) && (cVar2 = cStack00000017, *(local_10 + 2) == cStack00000017)
        ) break;
    local_10 = Function_8238ED08(local_10,lVar1,in_r5,in_r6,in_r7,in_r8,in_r9,cVar2,
                                    in_stack_ffffffab,in_stack_ffffffaf,in_stack_ffffffb4);
    }
    return local_10;
}
#endif


void sub_GAME_7F0B2F00(StandTilePoint** arg0) {
    *arg0 = stanMatchTileName(*arg0);
}


void stanDetermineEOF(struct StanPrefixRecord *file /* canonically r */, s32 origBase, u8 *newBase)
{
    s32 delta;
    void **roomPtr;
    StandTile *tile;
    u8 *tileSizes;
    
    delta = ((s32) newBase) - origBase;
    stan_prefix = file;
    
    #ifdef DEBUG
    assert(*r==0);
    #endif
  
    standTileStart = (StandTile *)(((s32)file->ptr_firstroom + delta) - 0x80);
    ptr_firstroom_0 = (s32)file->ptr_firstroom + delta;
    
    newBase = list_of_tilesizes;
    roomPtr = (void **)&file->ptr_firstroom;
    
    if (file->ptr_firstroom != NULL)
    {
        do
        {
            *roomPtr = (void *) ((s32) (*roomPtr) + delta);
            roomPtr++;
        }
        while (*roomPtr != NULL);
    }
    
    tile = (StandTile *) (roomPtr + ((0, 1)));
    
    if ((*(s32 *) tile) != 0)
    {
        do
        {
            stanTileEnd = tile;

            // Fake but required for matching.
            if (tile->tail.half);
            
            tile = (StandTile *)((s32)tile
                + (tileSizes = newBase)[(tile->tail.half >> 0xc) & 0xf]);
        } 
        while (*(s32 *) tile != 0);
    }
    
    stan_prefix = file;
}


/**
 Get the room the tile belongs to
 @param tile: Tile to quiry
 @return the room number the tile is located in
 @exception Although room is u8, this needs to be s32 for matching ai.
 */
s32 getTileRoom(StandTile *tile)
{
    return tile->room;
}


/* sub_GAME_7F0B4F9C devuelve f32 (registro $f0); declararla como s32, como hacia la
 * decompilacion para coincidir con la N64, haria leer el resultado de $v0. */
extern f32 sub_GAME_7F0B4F9C(s32 arg0);

f32 sub_GAME_7F0B2FE0(StandTile *tile)
{
    // u8 -> s32 -> u8 causes the odd asm

    s32 room = tile->room;

    return sub_GAME_7F0B4F9C(room);
}

/**
 * Address: 7F0B3004
 * 
 * Unused.
 */
f32 stanGetTileHeaderCMinYWrapper(StandTile *tile) {
    return stanGetTileHeaderCMinY(tile);
}

Gfx * sub_GAME_7F0B3024(Gfx *ptrdl, StandTilePoint *tile_point, u32 RGBAColor) {
    return ptrdl;
}

Gfx * sub_GAME_7F0B3034(Gfx *arg0) {
    return arg0;
}

Gfx * sub_GAME_7F0B303C(Gfx * arg0) {
    return arg0;
}

s32 sub_GAME_7F0B3044(void) {
    s32 sp1C;
    f32 temp_f0;

    sp1C = 0;
    if (((dynGetFreeGfx() < 0x1000) || (dynGetFreeVtx() < 0x1000)) && (*D_800413D0 == 0)) {
        D_800413C0 = 0.0f;
        D_800413C4 = 0.0f;
        D_800413C8 = D_800413CC;
        *D_800413D0 = 1;
    }
    if (*D_800413D0 == 0) {
        D_800413C0 += D_800413C4;
        temp_f0 = D_800413C0;
        if (temp_f0 > 1.0f) {
            sp1C = 1;
            D_800413C0 = temp_f0 - 1.0f;
        }
    }
    D_800413CC += 1;
    return sp1C;
}

Gfx * sub_GAME_7F0B312C(Gfx *arg0, s32 arg1)
{
    #ifdef DEBUG
      qword *pqVar1;
      qword *pqVar2;
      int iVar3;
      char cVar4;
      ulonglong uVar5;
      ulonglong uVar6;
      uint uStack00000014;
      stanRecord *psStack0000001c;
      char cStack00000027;
      ushort **ppuStack0000002c;
      uint uStack00000034;
      dword local_80;
      char *local_30;
      dword local_2c;
      uint local_28;
      dword local_24;
      dword local_20;
      qword local_10;
      dword local_8;

      uStack00000034 = param_5;
      ppuStack0000002c = param_4;
      uVar6 = ZEXT48(param_2);
      *ppuStack0000002c = param_2;
      local_30 = &DAT_00000001;
      uStack00000014 = param_1;
      psStack0000001c = param_2;
      cStack00000027 = param_3;
      pqVar1 = Function_8237F158();
      pqVar2 = Function_8237F058();
      uVar5 = 0;
      Function_82278968(pqVar2,pqVar1,0,param_4,param_5,param_6,uVar6);
      do {
        do {
          if (local_30 == NULL) {
            Function_82279088();
            return;
          }
          local_30 = local_30 + -1;
          psStack0000001c = ppuStack0000002c[local_30];
        } while (*psStack0000001c >> 0xf == cStack00000027);
        *psStack0000001c = *psStack0000001c ^ 0x8000;
        stanTileHasZeroArea(psStack0000001c);
        iVar3 = sub_GAME_7F0B3044();
        if (iVar3 != 0) {
          Function_8238AC90(psStack0000001c,uStack00000014,uVar5,param_4,param_5,param_6,uVar6);
        }
        for (local_28 = 0; cVar4 = getsides(psStack0000001c), local_28 < cVar4; local_28 = local_28 + 1)
        {
          if (psStack0000001c[local_28 + 1].tail >> 4 == 0) {
            iVar3 = sub_GAME_7F0B3044();
            if (iVar3 != 0) {
              uVar5 = local_28 + 1;
              cVar4 = getsides(psStack0000001c);
              trapWord(6,cVar4,0);
              trapWord(5,cVar4 & ~(((uVar5 & 0x7fffffff) << 1 | (uVar5 << 0x20) >> 0x3f) - 1),0xffff);
              uVar5 = uVar5 - (uVar5 / cVar4) * cVar4;
              param_4 = 0xffffffffffffffc0;
              Function_8238B8F0(psStack0000001c,local_28,uVar5,0xffffffffffffffc0,param_5,param_6,uVar6)
              ;
            }
          }
          else if (*(stanTileStart + psStack0000001c[local_28 + 1].tail) >> 0xf != cStack00000027) {
            uVar6 = ZEXT48(ppuStack0000002c);
            ppuStack0000002c[local_30] = stanTileStart + psStack0000001c[local_28 + 1].tail;
            local_30 = local_30 + 1;
            if (uStack00000034 < local_30) {
              osSyncPrintf("stanFillinVis: Stack overflow %d>%d",local_30,uStack00000034);
              return;
            }
          }
        }
      } while( TRUE );
    #endif
    return arg0;
}


/**
 * Unreferenced.
 */
s32 sub_GAME_7F0B3138(StandTile *tile, StandTile **pTile, f32 p_x, f32 p_z, f32 dest_x, f32 dest_z, s32 cdtypes, f32 unkHeight, f32 unkA)
{
    // Fake but needed for matching.
    if (pTile);

    return stanTestLineUnobstructed(pTile, p_x, p_z, dest_x, dest_z, cdtypes, unkHeight, unkA, 0.0f, 1.0f);
}


void sub_GAME_7F0B31A4(s32 arg0, StandTile *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, f32 arg6, f32 arg7) {
    stanTestVolume(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}



