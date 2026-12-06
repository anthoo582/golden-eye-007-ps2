
s32 texLoadFromGdl(Gfx *src, s32 srcsize, Gfx *dst, void *texpool)
{
    s32         texnum;
    struct tex *tex;
    Gfx        *saved = NULL;
    s32         count;
    s32         valid = FALSE;
    s32         texnum2;
    s32         syncEmitted = FALSE;
    s32         smode;
    s32         tmode;
    s32         offset;
    s32         shifts;
    s32         shiftt;
    s32         min;
    s32         pad;
    s32         writeTexFlag = TRUE;
    s32         lightPending = FALSE;
    Gfx        *in           = src;
    Gfx        *out          = dst;

    count = srcsize >> 3;

    sub_GAME_7F0CC4C8();

    if (texpool == NULL)
    {
        texpool = &ptr_texture_alloc_start;
    }

    while (count > 0)
    {
        switch (GFX_BYTE(in, 0))
        {
            case G_NOOP:
                if (!syncEmitted)
                {
                    gDPPipeSync(out++);
                    syncEmitted = TRUE;
                }

                if (lightPending)
                {
                    lightFixtureEntryEnd(out);
                    lightPending = FALSE;
                }

                texnum = in->words.w1 & 0xfff;

                if ((texnum == D_800483C4) && (D_800483C8 != NULL))
                {
                    if (D_800483C8[texnum].unk_0_0 < 0xffU)
                    {
                        valid = TRUE;
                    }
                    else
                    {
                        valid = FALSE;
                    }
                }
                else
                {
                    valid = FALSE;
                }

                texLoadFromTextureNum(texnum, texpool);
                tex = texFindInPool(texnum, texpool);

                if (tex != NULL)
                {
                    out          = texWriteTextureCmd(out, saved, tex, writeTexFlag);
                    writeTexFlag = FALSE;

                    switch (in->words.w0 & 7)
                    {
                        case TEXTURETYPE_LOD:
                            min    = (in->words.w1 >> 24) & 0xff;
                            smode  = (in->words.w0 >> 22) & 3;
                            tmode  = (in->words.w0 >> 20) & 3;
                            offset = (in->words.w0 >> 18) & 3;
                            shifts = (in->words.w0 >> 14) & 0xf;
                            shiftt = (in->words.w0 >> 10) & 0xf;

                            if ((D_800483C8 != NULL) && (D_800483C8[texnum].unk_0_0 == 0xff))
                            {
                                do
                                {
                                    if (TRUE) {}
                                } while (FALSE);

                                D_800483C8[texnum].unk_0_0 = min;
                                D_800483C8[texnum].unk_1_3 = 15 - shifts;
                                D_800483C8[texnum].unk_1_0 = 15 - shiftt;
                            }

                            if (valid)
                            {
                                out = texHandleType0(
                                    out,
                                    tex,
                                    smode,
                                    tmode,
                                    offset,
                                    15 - D_800483C8[texnum].unk_1_3,
                                    15 - D_800483C8[texnum].unk_1_0,
                                    D_800483C8[texnum].unk_0_0);

                                gDPSetCycleType(out++, G_CYC_2CYCLE);
                                gDPSetTextureLOD(out++, G_TL_LOD);
                                gDPSetTextureDetail(out++, G_TD_DETAIL);
                            }
                            else
                            {
                                out = texHandleType0(out, tex, smode, tmode, offset, shifts, shiftt, min);
                            }
                            break;

                        case TEXTURETYPE_DETAIL:
                        {
                            struct tex *tex2;

                            texnum2 = (in->words.w1 >> 12) & 0xfff;

                            texLoadFromTextureNum(texnum2, texpool);
                            tex2 = texFindInPool(texnum2, texpool);

                            if (tex2 != NULL)
                            {
                                min    = ((*in).words.w1 >> 24) & 0xff;
                                smode  = (in->words.w0 >> 22) & 3;
                                tmode  = (in->words.w0 >> 20) & 3;
                                offset = (in->words.w0 >> 18) & 3;
                                shifts = (in->words.w0 >> 14) & 0xf;
                                shiftt = (in->words.w0 >> 10) & 0xf;

                                out = texHandleType1(out, tex, smode, tmode, offset, tex2, shifts, shiftt, min);
                            }
                            break;
                        }

                        case TEXTURETYPE_MIPMAP:
                            smode  = (in->words.w0 >> 22) & 3;
                            tmode  = (in->words.w0 >> 20) & 3;
                            offset = (in->words.w0 >> 18) & 3;

                            if (valid)
                            {
                                out = texHandleType0(
                                    out,
                                    tex,
                                    smode,
                                    tmode,
                                    offset,
                                    15 - D_800483C8[texnum].unk_1_3,
                                    15 - D_800483C8[texnum].unk_1_0,
                                    D_800483C8[texnum].unk_0_0);

                                gDPSetCycleType(out++, G_CYC_2CYCLE);
                                gDPSetTextureLOD(out++, G_TL_LOD);
                                gDPSetTextureDetail(out++, G_TD_DETAIL);
                            }
                            else
                            {
                                out = texHandleType2(out, tex, smode, tmode, offset);
                            }
                            break;

                        case TEXTURETYPE_TILE:
                            smode  = (in->words.w0 >> 22) & 3;
                            tmode  = (in->words.w0 >> 20) & 3;
                            offset = (in->words.w0 >> 18) & 3;
                            out    = texHandleType3(out, tex, smode, tmode, offset);
                            break;

                        case TEXTURETYPE_TILE_PRESWAPPED:
                            smode  = (in->words.w0 >> 22) & 3;
                            tmode  = (in->words.w0 >> 20) & 3;
                            offset = (in->words.w0 >> 18) & 3;
                            out    = texHandleType4(out, tex, smode, tmode, offset);
                            break;
                    }

                    // Caverns water
                    if (texnum == 1508)
                    {
                        out = sub_GAME_7F09343C(out, TRUE);
                        sub_GAME_7F0CC4C8();
                    }

                    /**
                     * This texture is used on the water in Dam and Complex. You can't actually
                     * see the texture in Complex because it's at the bottom of the pits and the
                     * vertex coloring is pitch black. You can still tell it's water by
                     * the splash sound it makes when shot.
                     */
                    if (texnum == 1511)
                    {
                        out = sub_GAME_7F09365C(out, TRUE);
                        sub_GAME_7F0CC4C8();
                    }

                    if (check_if_imageID_is_light(texnum))
                    {
                        lightFixtureEntryBegin(out);
                        lightPending = TRUE;
                    }
                }

                in++;
                break;

            case G_RDPPIPESYNC:
                syncEmitted = TRUE;
                *(out++)    = *(in++);
                break;

            case 0xb1:
            case 0xbf:
                writeTexFlag = TRUE;
                syncEmitted  = FALSE;
                *(out++)     = *(in++);
                break;

            case 0xbb:
                saved        = out;
                writeTexFlag = FALSE;
                *(out++)     = *(in++);
                break;

            case 0xba:
                if (valid)
                {
                    if (((((s8) GFX_BYTE(in, 2)) == 17) || (((s8) GFX_BYTE(in, 2)) == 20)) || (((s8) GFX_BYTE(in, 2)) == 16))
                    {
                        in++;
                    }
                    else
                    {
                        *(out++) = *(in++);
                    }
                }
                else
                {
                    *(out++) = *(in++);
                }
                break;

            default:
                *(out++) = *(in++);
                break;
        }

        count--;
    }

    if (lightPending)
    {
        lightFixtureEntryEnd(out);
    }

    return ((s32)out) - ((s32)dst);
}


/***
 * NTSC address 0x7F0CE794.
*/
void texCopyGdls(Gfx *arg0, Gfx *arg1, s32 arg2)
{
    arg2 = (arg2 >> 3);
    arg0 = arg0 + (arg2 - 1);
    arg1 = arg1 + (arg2 - 1);

    while (arg2--)
    {
        arg1->force_structure_alignment = arg0->force_structure_alignment;
        arg1--;
        arg0--;
    }
}
