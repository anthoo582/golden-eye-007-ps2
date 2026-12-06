#include <ultra64.h>
#include "sistema/orden_bytes.h"
#include "juego/constantes.h"
#include "graficos/imagenes.h"
#include "graficos/banco_imagenes.h"
#include "recursos/imagenes/image_externs.h"
#include <PR/R4300.h>
#include "sistema/lectura_rom.h"
#include "sistema/descompresion.h"


#define TEX_ALPHA_WEIGHT 961

// bss
//8008C720
/* En la N64 son cuatro palabras seguidas (inicio, fin, posicion izquierda y derecha) que el juego
 * usa como struct texpool a partir de la primera; separadas, el enlazador pone otras variables
 * detras y cada textura cargada las pisaba. */
struct texpool ptr_texture_alloc_start;
//8008C730
struct texcacheitem g_TexCacheItems[150];
//8008D090
s32 g_TexCacheCount;
//8008D094
s32 g_TexNumToLoad;

// data
//D:80049170
u32 bytes = 0x6DDD0;
//D:80049174
u32 D_80049174 = 0;

//D:80049178 #1	#bytes in pixel data for image
s32 g_TexFormatNumChannels[] = 
{
    4, 3, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1
};
//D:800491AC #2	1=alphagrab.  Grabs 1 bit of alpha data for each pixel
s32 g_TexFormatHas1BitAlpha[] = 
{
    0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0
};
//D:800491E0 #3	#bits in 'samples', *2	-1=bitmask
s32 g_TexFormatChannelSizes[] = 
{
    0x100, 0x20, 0x100, 0x20, 0x100, 0x10, 8, 0x100, 0x10, 0x100, 0x10, 0x100, 0x10
};
//D:80049214 #4	bitcount for pixel data
s32 g_TexFormatBitsPerPixel[] = 
{
     0x20, 0x10, 0x18, 0xF, 0x10, 8, 4, 8, 4, 0x10, 0x10, 0x10, 0x10, 
};
//D:80049248 #5	N64 image types (0=color, 1=YUV, 2=indexed, 3=IA, 4=I)
s32 g_TexFormatGbiMappings[] = 
{
    G_IM_FMT_RGBA, G_IM_FMT_RGBA, G_IM_FMT_RGBA, G_IM_FMT_RGBA,	
    G_IM_FMT_IA, G_IM_FMT_IA, G_IM_FMT_IA, 
    G_IM_FMT_I, G_IM_FMT_I, 
    G_IM_FMT_CI, G_IM_FMT_CI, G_IM_FMT_CI, G_IM_FMT_CI,
};
//D:8004927C #6	N64 pixel sizes (0=4bit, 1=8bit, 2=16bit, 3=32bit)
s32 g_TexFormatDepths[] = 
{
	G_IM_SIZ_32b,
    G_IM_SIZ_16b,
	G_IM_SIZ_32b,
	G_IM_SIZ_16b,
	G_IM_SIZ_16b,
	G_IM_SIZ_8b,
	G_IM_SIZ_4b,
	G_IM_SIZ_8b,
	G_IM_SIZ_4b,
	G_IM_SIZ_8b,
	G_IM_SIZ_4b,
	G_IM_SIZ_8b,
	G_IM_SIZ_4b,
};
//D:800492B0 #7	imageflip values for indexed types
s32 g_TexFormatLutModes[] = {
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_NONE,
	G_TT_RGBA16,
	G_TT_RGBA16,
	G_TT_IA16,
	G_TT_IA16,
};
//D:800492e4
s32 D_800492E4[] = 
{
    0, 0, 0, 0, 0, 0, 0
};
#define IMAGE(NAME, SZ, HS, HT, F3, F4, F5, F6) \
    {HS, HT, SZ, F3, F4, F5, F6 },

//D:80049300
//need way to calculate size at compile time from external data
struct image_entry g_Textures[] = {
    #include "recursos/imagenes/images.def"
    {HIT_DEFAULT, HIT_DEFAULT,0xFFFF,0,0,0,0}
};
#undef IMAGE


void nullsub_41(s32 arg0) {
    if (arg0);
}


/**
 * Inflate images (levels of detail) from a zlib-compressed texture.
 *
 * Zlib-compressed textures are always paletted and always use 16-bit colours.
 * The texture header contains palette information, then each image follows with
 * its own header and zlib compresed data.
 *
 * The texture header is:
 *
 * ffffffff nnnnnnnn [palette]
 *
 * f = pixel format (see TEXFORMAT constants)
 * n = number of colours in the palette minus 1
 * [palette] = 16 bits * number of colours
 *
 * Each images's header is:
 *
 * wwwwwwww hhhhhhhh [data]
 *
 * w = width in pixels
 * h = height in pixels
 * [data] = zlib compressed list of indices into the palette
 *
 * The zlib data is prefixed with the standard 5-byte rarezip header.
 */
s32 texInflateZlib(u8 *src, u8 *dst, s32 arg2, s32 forcenumimages, struct texpool *arg4)
{
    s32 i;
    s32 imagebytesout;
    s32 numimages;
    s32 totalbytesout;
    s32 format;
    bool foundthething;
    bool writetocache;
    s32 width;
    s32 height;
    u8 *end;
    u8 *start;
    s32 numcolours;
    s32 j;
    s32 unused;
    u8 scratch2[0x800];
    u8 scratch[0x2100];
    u16 palette[0x100];

    totalbytesout = 0;
    writetocache = FALSE;

    texSetBitstring(src);

    if (arg2 && forcenumimages)
    {
        numimages = forcenumimages;
    }
    else
    {
        numimages = 1;
    }

    arg4->rightpos->maxlod = forcenumimages;
    arg4->rightpos->hasExplicitLods = arg2;

    if (arg2)
    {
        writetocache = TRUE;

        for (i = 0; i < g_TexCacheCount; i++)
        {
            if (g_TexCacheItems[i].texturenum == arg4->rightpos->texturenum)
            {
                writetocache = FALSE;
            }
        }
    }

    format = texReadBits(8);
    numcolours = texReadBits(8) + 1;

    for (i = 0; i < numcolours; i++)
    {
        palette[i] = texReadBits(16);
    }

    foundthething = FALSE;

    for (j = 0; j < numimages; j++)
    {
        width = texReadBits(8);
        height = texReadBits(8);

        if (j == 0)
        {
            arg4->rightpos->width = width;
            arg4->rightpos->height = height;
            arg4->rightpos->unk0a = numcolours - 1;
            arg4->rightpos->gbiformat = g_TexFormatGbiMappings[format];
            arg4->rightpos->depth = g_TexFormatDepths[format];
            arg4->rightpos->lutmodeindex = g_TexFormatLutModes[format] >> G_MDSFT_TEXTLUT;
        }
        else if (writetocache)
        {
            g_TexCacheItems[g_TexCacheCount].widths[j - 1] = width;
            g_TexCacheItems[g_TexCacheCount].heights[j - 1] = height;
        }

        if ((width * height) >= 4097)
        {
            return j * 0;
        }

        decompressdata(img_curpos, &scratch2, (struct huft *)&scratch);
        imagebytesout = texAlignIndices(scratch2, width, height, format, &dst[totalbytesout]);
        texSetBitstring(rzipGetSomething());

        if ((arg2 == 1) && (forcenumimages > 0))
        {
            texSwapAltRowBytes(&dst[totalbytesout], width, height, format);
        }
        totalbytesout += imagebytesout;
    }

    if (writetocache)
    {
        g_TexCacheItems[g_TexCacheCount].texturenum = arg4->rightpos->texturenum;

        g_TexCacheCount++;

        if (g_TexCacheCount >= ARRAYCOUNT(g_TexCacheItems))
        {
            g_TexCacheCount = 0;
        }
    }

    if (!arg2)
    {
        if (forcenumimages >= 2)
        {
            s32 tmpwidth;
            s32 tmpheight;

            tmpwidth = width;
            tmpheight = height;

            start = dst;
            end = &dst[totalbytesout];

            for (j = 1; j < forcenumimages; j++)
            {
                imagebytesout = texShrinkPaletted(start, end, tmpwidth, tmpheight, format, palette, numcolours);

                if (totalbytesout + imagebytesout > 0x800)
                {
                    arg4->rightpos->maxlod = j;
                    break;
                }

                texSwapAltRowBytes(start, tmpwidth, tmpheight, format);

                totalbytesout += imagebytesout;

                tmpwidth = (tmpwidth + 1) >> 1;
                tmpheight = (tmpheight + 1) >> 1;

                start = end;
                end += imagebytesout;
                if (1);
            }

            texSwapAltRowBytes(start, tmpwidth, tmpheight, format);
        }
        else if (forcenumimages == 1)
        {
            texSwapAltRowBytes(dst, width, height, format);
        }
    }

    for (i = 0; i < numcolours; i++)
    {
        if ((!totalbytesout) && (!totalbytesout));
        dst[totalbytesout + 0] = palette[i] >> 8;
        dst[totalbytesout + 1] = palette[i] & 0xff;
        totalbytesout += 2;
    }

    totalbytesout = (totalbytesout + 7) & ~7;

    return totalbytesout;
}


/**
 * Copy a list of palette indices to the dst buffer, but ensure each row is
 * aligned to an 8 byte boundary.
 *
 * Return the number of output bytes.
 */
s32 texAlignIndices(u8 *src, s32 width, s32 height, s32 format, u8 *dst)
{
    s32 x;
    s32 y;
    u8 *outptr;
    s32 indicesperbyte;

    outptr = dst;

    if (format == TEXFORMAT_RGBA16_CI8 || format == TEXFORMAT_IA16_CI8)
    {
        indicesperbyte = 1;
    }
    else if (format == TEXFORMAT_RGBA16_CI4 || format == TEXFORMAT_IA16_CI4)
    {
        indicesperbyte = 2;
    }
    else
    {
        /* Solo hay indices de paleta en los formatos CI; IDO dejaba aqui un registro sin
         * inicializar. Con 0 el bucle no avanza y escribe hasta salirse de la memoria. */
        indicesperbyte = 1;
    }

    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x += indicesperbyte)
        {
            *outptr = *src;
            outptr++;
            src++;
        }

        outptr = (u8 *)(((u32)outptr + 7) & ~7);
    }

    return outptr - dst;
}


/**
 * Shrink a paletted texture to half its size by averaging each each 2x2 group
 * of pixels.
 *
 * Return the number of bytes written.
 */
s32 texShrinkPaletted(u8 *src, u8 *dst, s32 srcwidth, s32 srcheight, s32 format, u16 *palette, s32 numcolours)
{
    s32 j;
    s32 i;
    s32 alignedsrcwidth;
    s32 aligneddstwidth;
    s32 dstheight;
    s16 colour1;
    s16 colour2;
    s16 colour3;
    s16 colour4;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s32 nextrow;
    u8 *dst8;
    s32 nextcol;
    s32 c;
    u8 *src8;

    dst8 = dst;
    src8 = src;
    dstheight = (srcheight + 1) >> 1;

    switch (format)
    {
        case TEXFORMAT_RGBA16_CI8:
        case TEXFORMAT_IA16_CI8:
            aligneddstwidth = (((srcwidth + 1) >> 1) + 7) & 0xff8;
            alignedsrcwidth = (srcwidth + 7) & 0xff8;
            break;

        case TEXFORMAT_RGBA16_CI4:
        case TEXFORMAT_IA16_CI4:
            aligneddstwidth = (((srcwidth + 1) >> 1) + 15) & 0xff0;
            alignedsrcwidth = (srcwidth + 15) & 0xff0;
            break;
    }


    switch (format)
    {
        case TEXFORMAT_RGBA16_CI8:
            for (i = 0; i < srcheight; i += 2)
            {
                nextrow = i + 1 < srcheight ? alignedsrcwidth : 0;

                for (j = 0; j < alignedsrcwidth; j += 2)
                {
                    nextcol = j + 1 < srcwidth ? j + 1 : j;

                    colour1 = palette[src8[j]];
                    colour2 = palette[src8[nextcol]];
                    colour3 = palette[src8[nextrow + j]];
                    colour4 = palette[src8[nextrow + nextcol]];

                    r = ((((colour1 >> 0xB) & 0x1F) + ((colour2 >> 0xB) & 0x1F) + ((colour3 >> 0xB) & 0x1F) + ((colour4 >> 0xB) & 0x1F)) >> 2) & 0x1F;
                    g = ((((colour1 >> 6) & 0x1F) + ((colour2 >> 6) & 0x1F) + ((colour3 >> 6) & 0x1F) + ((colour4 >> 6) & 0x1F)) >> 2) & 0x1F;
                    b = ((((colour1 >> 1) & 0x1F) + ((colour2 >> 1) & 0x1F) + ((colour3 >> 1) & 0x1F) + ((colour4 >> 1) & 0x1F)) >> 2) & 0x1F;
                    a = (((colour1 & 1) + (colour2 & 1) + (colour3 & 1) + (colour4 & 1) + 2) >> 2) & 1;

                    dst8[j >> 1] = texFindClosestColourIndexRGBA(palette, numcolours, r, g, b, a);
                }

                dst8 += aligneddstwidth;
                src8 += alignedsrcwidth * 2;
            }

            return dstheight * aligneddstwidth;

        case TEXFORMAT_IA16_CI8:
            for (i = 0; i < srcheight; i += 2)
            {
                nextrow = i + 1 < srcheight ? alignedsrcwidth : 0;

                for (j = 0; j < alignedsrcwidth; j += 2)
                {
                    nextcol = j + 1 < srcwidth ? j + 1 : j;

                    colour1 = palette[src8[j]];
                    colour2 = palette[src8[nextcol]];
                    colour3 = palette[src8[nextrow + j]];
                    colour4 = palette[src8[nextrow + nextcol]];

                    c = ((((colour1 >> 8) & 0xff) + ((colour2 >> 8) & 0xff) + ((colour3 >> 8) & 0xff) + ((colour4 >> 8) & 0xff)) >> 2) & 0xff;
                    a = ((((colour1 >> 0) & 0xff) + ((colour2 >> 0) & 0xff) + ((colour3 >> 0) & 0xff) + ((colour4 >> 0) & 0xff) + 1) >> 2) & 0xff;

                    dst8[j >> 1] = texFindClosestColourIndexIA(palette, numcolours, c, a);
                }

                dst8 += aligneddstwidth;
                src8 += alignedsrcwidth * 2;
            }

            return dstheight * aligneddstwidth;

        case TEXFORMAT_RGBA16_CI4:
            for (i = 0; i < srcheight; i += 2)
            {
                nextrow = i + 1 < srcheight ? alignedsrcwidth >> 1 : 0;

                for (j = 0; j < alignedsrcwidth; j += 4)
                {
                    colour1 = palette[(src8[j >> 1] >> 4) & 0xf];
                    colour2 = palette[src8[j >> 1] >> ((j + 1 < srcwidth ? 0 : 4)) & 0xf];
                    colour3 = palette[(src8[nextrow + (j >> 1)] >> 4) & 0xf];
                    colour4 = palette[src8[nextrow + (j >> 1)] >> ((j + 1 < srcwidth ? 0 : 4)) & 0xf];

                    r = ((((colour1 >> 0xB) & 0x1F) + ((colour2 >> 0xB) & 0x1F) + ((colour3 >> 0xB) & 0x1F) + ((colour4 >> 0xB) & 0x1F)) >> 2) & 0x1F;
                    g = ((((colour1 >> 6) & 0x1F) + ((colour2 >> 6) & 0x1F) + ((colour3 >> 6) & 0x1F) + ((colour4 >> 6) & 0x1F)) >> 2) & 0x1F;
                    b = ((((colour1 >> 1) & 0x1F) + ((colour2 >> 1) & 0x1F) + ((colour3 >> 1) & 0x1F) + ((colour4 >> 1) & 0x1F)) >> 2) & 0x1F;
                    a = ((((colour1 & 1) + (colour2 & 1) + (colour3 & 1) + (colour4 & 1) + 2) >> 2) & 1);

                    dst8[j >> 2] = (texFindClosestColourIndexRGBA(palette, numcolours, r, g, b, a) * 0x10) & 0xFFFF;

                    colour1 = palette[(src8[(j + 2) >> 1] >> 4) & 0xf];
                    colour2 = palette[(src8[(j + 2) >> 1] >> (j + 3 < srcwidth ? 0 : 4)) & 0xf];
                    colour3 = palette[(src8[nextrow + ((j + 2) >> 1)] >> 4) & 0xf];
                    colour4 = palette[(src8[nextrow + ((j + 2) >> 1)] >> (j + 3 < srcwidth ? 0 : 4)) & 0xf];

                    r = ((((colour1 >> 0xB) & 0x1F) + ((colour2 >> 0xB) & 0x1F) + ((colour3 >> 0xB) & 0x1F) + ((colour4 >> 0xB) & 0x1F)) >> 2) & 0x1F;
                    g = ((((colour1 >> 6) & 0x1F) + ((colour2 >> 6) & 0x1F) + ((colour3 >> 6) & 0x1F) + ((colour4 >> 6) & 0x1F)) >> 2) & 0x1F;
                    b = ((((colour1 >> 1) & 0x1F) + ((colour2 >> 1) & 0x1F) + ((colour3 >> 1) & 0x1F) + ((colour4 >> 1) & 0x1F)) >> 2) & 0x1F;
                    a = ((((colour1 & 1) + (colour2 & 1) + (colour3 & 1) + (colour4 & 1) + 2) >> 2) & 1);

                    dst8[j >> 2] |= texFindClosestColourIndexRGBA(palette, numcolours, r, g, b, a) & 0xff;
                }

                dst8 += aligneddstwidth >> 1;
                src8 += alignedsrcwidth;
            }

            return (aligneddstwidth >> 1) * dstheight;

        case TEXFORMAT_IA16_CI4:
            for (i = 0; i < srcheight; i += 2)
            {
                nextrow = i + 1 < srcheight ? alignedsrcwidth >> 1 : 0;

                for (j = 0; j < alignedsrcwidth; j += 4)
                {
                    // @bug: The brackets are wrong in colour2 and colour4 which
                    // causes the index shift to be part of the ternary condition.
                    // It's done correctly in TEXFORMAT_RGBA16_CI4 (above).
                    // This buggy calculation is repeated further below.
                    colour1 = palette[(src8[j >> 1] >> 4) & 0xf];
                    colour2 = palette[(src8[j >> 1] >> (j + 1 < srcwidth) ? 0 : 4) & 0xf];
                    colour3 = palette[(src8[nextrow + (j >> 1)] >> 4) & 0xf];
                    colour4 = palette[(src8[nextrow + (j >> 1)] >> (j + 1 < srcwidth) ? 0 : 4) & 0xf];

                    c = ((((colour1 >> 8) & 0xff) + ((colour2 >> 8) & 0xff) + ((colour3 >> 8) & 0xff) + ((colour4 >> 8) & 0xff)) >> 2) & 0xff;
                    a = ((((colour1 >> 0) & 0xff) + ((colour2 >> 0) & 0xff) + ((colour3 >> 0) & 0xff) + ((colour4 >> 0) & 0xff) + 1) >> 2) & 0xff;

                    dst8[j >> 2] = (texFindClosestColourIndexIA(palette, numcolours, c, a) * 0x10) & 0xFFFF;

                    colour1 = palette[(src8[(j + 2) >> 1] >> 4) & 0xf];
                    colour2 = palette[(src8[(j + 2) >> 1] >> (j + 3 < srcwidth) ? 0 : 4) & 0xf];
                    colour3 = palette[(src8[nextrow + ((j + 2) >> 1)] >> 4) & 0xf];
                    colour4 = palette[(src8[nextrow + ((j + 2) >> 1)] >> (j + 3 < srcwidth) ? 0 : 4) & 0xf];

                    c = ((((colour1 >> 8) & 0xff) + ((colour2 >> 8) & 0xff) + ((colour3 >> 8) & 0xff) + ((colour4 >> 8) & 0xff)) >> 2) & 0xff;
                    a = ((((colour1 >> 0) & 0xff) + ((colour2 >> 0) & 0xff) + ((colour3 >> 0) & 0xff) + ((colour4 >> 0) & 0xff) + 1) >> 2) & 0xff;

                    dst8[j >> 2] |= texFindClosestColourIndexIA(palette, numcolours, c, a) & 0xff;
                }

                dst8 += aligneddstwidth >> 1;
                src8 += alignedsrcwidth;
            }

            return (aligneddstwidth >> 1) * dstheight;
    }

    return 0;
}


/**
 * Find the palette entry closest to the target colour and return its index.
 * Used for texture LOD generation/shrinking a colour-indexed texture (see texShrinkPaletted): the 2x2
 * box filter averages four palette entries, and the average may not be a colour
 * the palette already holds, so it has to be requantized to the nearest entry. This allows the LOD
 * textures to use existing palettes instead of creating new ones.
 * 
 * The design of the algorithm is to:
 * 1) Return an exact match in the palette for the target colour if there is one.
 * 2) Failing that, a binary search uses cheap scalar ordering to find a promising region in the palette.
 * 3) Perform a more meaningful RGBA comparison on only a small section of the palette.
 * 
 * Stage 2 is an approximation so this function isn't necessarily guaranteed to return the closest matching palette index for a target colour.
 * 
 * Used by TEXFORMAT_RGBA16_CI8, TEXFORMAT_RGBA16_CI4
 *
 * @param palette    Palette to search, RGBA5551, assumed ordered by the stage 2 key
 * @param numcolours Number of entries in palette
 * @param r          Target red, 0..31
 * @param g          Target green, 0..31
 * @param b          Target blue, 0..31
 * @param a          Target alpha, 0..1
 * @return Index of the closest entry, or 0 if numcolours is not positive
 */
s32 texFindClosestColourIndexRGBA(u16 *palette, s32 numcolours, s32 r, s32 g, s32 b, s32 a)
{
    s32 low;
    s32 high;
    s32 i;
    u16 targetcolour;
    s32 targetmagnitude;
 
    // Cursor into the palette: the midpoint in stage 2, the scan position in stage 3.
    s32 paletteidx;
 
    u16 colour;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 magnitude;
 
    s32 diffr;
    s32 diffg;
    s32 diffb;
    s32 alphapenalty;
    s32 distance;
 
    s32 bestindex;
    s32 bestvalue;
 
    // Stage 1: scan the whole palette for a matching colour and return its index if one is found.
    targetcolour = ((r << 11) | (g << 6) | (b << 1) | a);
 
    for (i = 0; i < numcolours; i++)
    {
        if (targetcolour == palette[i])
        {
            return i;
        }
    }
 
    /** 
     * Stage 2: Find a promising palette neighborhood.
     */
    low = 0;
    high = numcolours - 1;
    // TEX_ALPHA_WEIGHT = 31^2, the maximum possible squared difference in one five-bit color channel.
    targetmagnitude = (r * r) + (g * g) + (b * b) + (a * TEX_ALPHA_WEIGHT);
 
    while (high - low >= 2)
    {
        paletteidx = (high + low) >> 1;
 
        colour = palette[paletteidx];
        red = (colour >> 11) & 0x1F;
        green = (colour >> 6) & 0x1F;
        blue = (colour >> 1) & 0x1F;
        alpha = colour & 1;
 
        magnitude = (red * red) + (green * green) + (blue * blue) + (alpha * TEX_ALPHA_WEIGHT);
 
        if (magnitude < targetmagnitude)
        {
            low = paletteidx;
            continue;
        }
 
        if (targetmagnitude < magnitude)
        {
            high = paletteidx;
        }
        else
        {
            high = paletteidx;
            low = paletteidx;
        }
    }
 
    // Stage 3: Search the nearby palette entries accurately. 
    low = high - 4;
 
    if (low < 0)
    {
        low = 0;
    }
 
    high += 4;
 
    if (high >= numcolours)
    {
        high = numcolours - 1;
    }
 
    bestindex = 0;
    bestvalue = 999999;
 
    for (paletteidx = low; paletteidx <= high; paletteidx++)
    {
        colour = palette[paletteidx];
        diffr = ((colour >> 11) & 0x1F) - r;
        diffg = ((colour >> 6) & 0x1F) - g;
        diffb = ((colour >> 1) & 0x1F) - b;
 
        // An alpha mismatch costs 961, strongly discouraging a palette entry with the wrong transparency.
        alphapenalty = (a == (colour & 1)) ? 0 : TEX_ALPHA_WEIGHT;
 
        distance = alphapenalty;
        distance += diffr * diffr;
        distance += diffg * diffg;
        distance += diffb * diffb;
 
        if (distance < bestvalue)
        {
            bestindex = paletteidx;
            bestvalue = distance;
        }
    }
 
    return bestindex;
}


/**
 * Find the palette entry closest to the given intensity/alpha pair and return its index.
 *
 * Used by TEXFORMAT_IA16_CI8 and TEXFORMAT_IA16_CI4 to
 * requantize box-filtered averages back onto the palette.
 *
 * Colours are IA16, packed iiiiiiiiaaaaaaaa, intensity and alpha both 0..255.
 *
 * @param palette    Palette to search, IA16, assumed ordered by the stage 2 key
 * @param numcolours Number of entries in palette
 * @param intensity  Target intensity, 0..255
 * @param alpha      Target alpha, 0..255
 * @return Index of the closest entry, or 0 if numcolours is not positive
 */
s32 texFindClosestColourIndexIA(u16 *palette, s32 numcolours, s32 intensity, s32 alpha)
{
    s32 scanstart;
    s32 high;
    s32 i;
    s32 scanidx;
    s32 bestindex;
    s32 bestvalue;
    s32 low;
    s32 targetcolour;
    s32 targetmagnitude;
    s32 colour;
    s32 entryintensity;
    s32 entryalpha;
    s32 magnitude;
    s32 diffi;
    s32 diffa;
    s32 distance;
 
    // Stage 1: scan the whole palette for a matching intensity and return its index if one is found.
    targetcolour = (intensity << 8) | alpha;
 
    for (i = 0; i < numcolours; i++)
    {
        if ((u16)targetcolour == palette[i])
        {
            return i;
        }
    }
 
    // Stage 2: binary search by squared magnitude.
    low = 0;
    high = numcolours - 1;
    targetmagnitude = (intensity * intensity) + (alpha * alpha);
 
    while (high - low >= 2)
    {
        s32 mid;
 
        mid = (high + low) >> 1;
        colour = palette[mid];
 
        entryintensity = (colour >> 8) & 0xFF;
        entryalpha = colour & 0xFF;
        magnitude = (entryintensity * entryintensity) + (entryalpha * entryalpha);
 
        if (magnitude < targetmagnitude)
        {
            low = mid;
            continue;
        }
 
        if (targetmagnitude < magnitude)
        {
            high = mid;
        }
        else
        {
            // Equal magnitude. Collapse the window to end the search here.
            low = mid;
            high = mid;
        }
    }
 
    // Stage 3: widen the window by four entries either side and clamp it.
    scanstart = high - 4;
    scanidx = scanstart;
    high += 4;

    if (scanidx < 0)
    {
        scanstart = 0;
    }
 
    if (high >= numcolours)
    {
        high = numcolours - 1;
    }

    /* 999999 is an unreachable sentinel: the worst possible distance is
     * 2 * 255 * 255 = 130050. */
    bestindex = 0;
    bestvalue = 999999;

    scanidx = scanstart;
 
    if (scanidx <= high)
    {
        s32 scanend;

        for (;;)
        {
            colour = palette[scanidx];
 
            diffi = ((colour >> 8) & 0xff) - intensity;
            diffa = (colour & 0xff) - alpha;
            distance = (diffi * diffi) + (diffa * diffa);
            scanend = high + 1;
 
            if (distance < bestvalue)
            {
                bestindex = scanidx;
                bestvalue = distance;
            }

            scanidx++;

            if (scanend == scanidx)
            {
                break;
            }
        }
    }
 
    return bestindex;
}

#include "imagenes/parte_02_texInflateNonZlib.inc.c"
#include "imagenes/parte_03_texChannelsToPixels.inc.c"
