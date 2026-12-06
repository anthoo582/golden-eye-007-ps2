
s32 texChannelsToPixels(u8 *src, s32 width, s32 height, u8 *dst, s32 format)
{
    u32 *dst32;
    u16 *dst16;
    u8 *dst8;
    s32 x;
    s32 y;
    s32 pos;
    s32 mult;
    s32 rgb_width;

    dst32 = (u32 *)dst;
    dst16 = (u16 *)dst;
    dst8  = (u8 *)dst;

    pos = 0;
    mult = width * height;
    rgb_width = (width + 3) & 0xffc;

    switch (format)
    {
        case TEXFORMAT_RGBA32:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    escribir_be32(&dst32[x], src[pos] << 24 | src[pos + mult] << 16 | src[pos + mult * 2] << 8 | src[pos + mult * 3]);
                    pos++;
                }

                dst32 += rgb_width;
            }

            return (rgb_width) * height * 4;

        case TEXFORMAT_RGB24:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    escribir_be32(&dst32[x], src[pos] << 24 | src[pos + mult] << 16 | src[pos + mult * 2] << 8 | 0xff);
                    pos++;
                }

                dst32 += rgb_width;
            }

            return (rgb_width) * height * 4;

        case TEXFORMAT_RGBA16:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    escribir_be16(&dst16[x], src[pos] << 11 | src[pos + mult] << 6 | src[pos + mult * 2] << 1 | src[pos + mult * 3]);
                    pos++;
                }

                dst16 += rgb_width;
            }

            return (rgb_width) * height * 2;

        case TEXFORMAT_IA16:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    escribir_be16(&dst16[x], src[pos] << 8 | src[pos + mult]);
                    pos++;
                }

                dst16 += rgb_width;
            }

            return (rgb_width) * height * 2;

        case TEXFORMAT_RGB15:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    escribir_be16(&dst16[x], src[pos] << 11 | src[pos + mult] << 6 | src[pos + mult * 2] << 1 | 1);
                    pos++;
                }

                dst16 += rgb_width;
            }

            return (rgb_width) * height * 2;

        case TEXFORMAT_IA8:
            for (y = 0; y < height; y++)
            {
                if ((width + 7) & 0xff8);

                for (x = 0; x < width; x++)
                {
                    dst8[x] = src[pos] << 4 | src[pos + mult];
                    pos++;
                }

                dst8 += (width + 7) & 0xff8;
            }

            return ((width + 7) & 0xff8) * height;

        case TEXFORMAT_I8:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    dst8[x] = src[pos];
                    pos++;
                }

                dst8 += (width + 7) & 0xff8;
            }

            return ((width + 7) & 0xff8) * height;

        case TEXFORMAT_IA4:
            for (y = 0; y < height; y++)
            {
                if ((width + 15) & 0xff0);

                for (x = 0; x < width; x += 2)
                {
                    dst8[x >> 1] = src[pos] << 5 | src[pos + mult * 3] << 4 | src[pos + 1] << 1 | src[pos + mult * 3 + 1];
                    pos += 2;
                }

                if (width & 1) { pos--; }

                dst8 += (width + 15) & 0xff0;
            }

            return (((width + 15) & 0xff0) >> 1) * height;

        case TEXFORMAT_I4:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x += 2)
                {
                    dst8[x >> 1] = src[pos] << 4 | src[pos + 1];
                    pos += 2;
                }

                if (width & 1) { pos--; }

                dst8 += ((width + 15) & 0xff0) >> 1;
            }

            return (((width + 15) & 0xff0) >> 1) * height;
    }

    return 0;
}


/**
 * Inflate a texture using the provided lookup table.
 *
 * The lookup table is a bitstring of colours in the pixel format described by
 * the format argument. The number of colours in the lookup table is given by
 * the numcolours argument.
 *
 * The data in the global source bitstring is expected to be a tightly packed
 * list of indices into the lookup table. The number of bits for each index
 * is calculated based on the number of colours in the lookup table. For
 * example, if the lookup table contains 8 colours then the indices will be 0-7,
 * which requires 3 bits per index.
 *
 * Return the number of bytes written to dst.
 */
s32 texInflateLookup(s32 width, s32 height, u8 *dst, u8 *lookup, s32 numcolours, s32 format)
{
	u32 *lookup32 = (u32 *)lookup;
	u16 *lookup16 = (u16 *)lookup;
	u32 *dst32 = (u32 *)dst;
	u16 *dst16 = (u16 *)dst;
	u8 *dst8 = (u8 *)dst;
	s32 x;
	s32 y;
	s32 bitspercolour = texGetBitSize(numcolours);

	switch (format) {
	case TEXFORMAT_RGBA32:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x++) {
				escribir_be32(&dst32[x], lookup32[texReadBits(bitspercolour)]);
			}

			dst32 += (width + 3) & 0xffc;
		}

		return ((width + 3) & 0xffc) * height * 4;
	case TEXFORMAT_RGB24:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x++) {
				escribir_be32(&dst32[x], lookup32[texReadBits(bitspercolour)] << 8);
			}

			dst32 += (width + 3) & 0xffc;
		}

		return ((width + 3) & 0xffc) * height * 4;
	case TEXFORMAT_RGBA16:
	case TEXFORMAT_IA16:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x++) {
				escribir_be16(&dst16[x], lookup16[texReadBits(bitspercolour)]);
			}

			dst16 += (width + 3) & 0xffc;
		}

		return ((width + 3) & 0xffc) * height * 2;
	case TEXFORMAT_RGB15:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x++) {
				escribir_be16(&dst16[x], lookup16[texReadBits(bitspercolour)] << 1 | 1);
			}

			dst16 += (width + 3) & 0xffc;
		}

		return ((width + 3) & 0xffc) * height * 2;
	case TEXFORMAT_IA8:
	case TEXFORMAT_I8:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x++) {
				dst8[x] = lookup16[texReadBits(bitspercolour)];
			}

			dst8 += (width + 7) & 0xff8;
		}

		return ((width + 7) & 0xff8) * height;
	case TEXFORMAT_IA4:
	case TEXFORMAT_I4:
		for (y = 0; y < height; y++) {
			for (x = 0; x < width; x += 2) {
				dst8[x >> 1] = lookup16[texReadBits(bitspercolour)] << 4;

				if (x + 1 < width) {
					dst8[x >> 1] |= (u8) lookup16[texReadBits(bitspercolour)];
				}
			}

			dst8 += ((width + 15) & 0xff0) >> 1;
		}

		return (((width + 15) & 0xff0) >> 1) * height;
	}

	return 0;
}


/**
 * Like texInflateLookup, but the indices are provided in the src argument
 * as u8s or u16s rather than read from the global bitstring as tightly packed
 * bits.
 *
 * Whether u8s or u16s are expected depends on whether the number of colours
 * in the lookup table. If there are more than 256 colours then it must use
 * u16s, otherwise it expects u8s.
 */

s32 texInflateLookupFromBuffer(u8 *src, s32 width, s32 height, u8 *dst, u8 *lookup, s32 numcolours, s32 format)
{
    s32 x;
    s32 y;
    u32 *lookup32;
    u16 *lookup16;
    u8 *src8;
    u16 *src16;
    u32 *dst32;
    u16 *dst16;
    u8 *dst8;
    u32 basic_and_val;

    lookup32 = (u32 *)lookup;
    lookup16 = (u16 *)lookup;

    basic_and_val = 0xffc;

    dst32 = (u32 *)dst;
    dst16 = (u16 *)dst;
    dst8 = (u8 *)dst;

    if (numcolours <= 256)
    {
        src8 = (u8 *)src;
    }
    else
    {
        src16 = (u16 *)src;
    }

    switch (format)
    {
        case TEXFORMAT_RGBA32:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    if (numcolours <= 256)
                    {
                        escribir_be32(&dst32[x], lookup32[src8[x]]);
                    }
                    else
                    {
                        escribir_be32(&dst32[x], lookup32[src16[x]]);
                    }
                }

                dst32 += (width + 3) & basic_and_val;
                src8 += width;
                src16 += width;
            }

            return ((width + 3) & basic_and_val) * height * 4;

        case TEXFORMAT_RGB24:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    if (numcolours <= 256)
                    {
                        escribir_be32(&dst32[x], lookup32[src8[x]] << 8 | 0xff);
                    }
                    else
                    {
                        escribir_be32(&dst32[x], lookup32[src16[x]] << 8 | 0xff);
                    }
                }

                dst32 += (width + 3) & basic_and_val;
                src8 += width;
                src16 += width;
            }

            return ((width + 3) & basic_and_val) * height * 4;

        case TEXFORMAT_RGBA16:
        case TEXFORMAT_IA16:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    if (numcolours <= 256)
                    {
                        escribir_be16(&dst16[x], lookup16[src8[x]]);
                    }
                    else
                    {
                        escribir_be16(&dst16[x], lookup16[src16[x]]);
                    }
                }

                dst16 += (width + 3) & basic_and_val;
                src8 += width;
                src16 += width;
            }

            return ((width + 3) & basic_and_val) * height * 2;

        case TEXFORMAT_RGB15:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x++)
                {
                    if (numcolours <= 256)
                    {
                        escribir_be16(&dst16[x], lookup16[src8[x]] << 1 | 1);
                    }
                    else
                    {
                        escribir_be16(&dst16[x], lookup16[src16[x]] << 1 | 1);
                    }
                }

                dst16 += (width + 3) & basic_and_val;
                src8 += width;
                src16 += width;
            }

            return ((width + 3) & basic_and_val) * height * 2;

        case TEXFORMAT_IA8:
        case TEXFORMAT_I8:
            for (y = 0; y < height; y++)
            {
                if ((width + 7) & 0xff8);

                for (x = 0; x < width; x++)
                {
                    if (numcolours <= 256)
                    {
                        dst8[x] = lookup16[src8[x]];
                    }
                    else
                    {
                        dst8[x] = lookup16[src16[x]];
                    }
                }

                dst8 += (width + 7) & 0xff8;
                src8 += width;
                src16 += width;
            }

            return ((width + 7) & 0xff8) * height;

        case TEXFORMAT_IA4:
        case TEXFORMAT_I4:
            for (y = 0; y < height; y++)
            {
                for (x = 0; x < width; x += 2)
                {
                    if (numcolours <= 256)
                    {
                        dst8[x >> 1] = lookup16[src8[x]] << 4 | lookup16[src8[x + 1]];
                    }
                    else
                    {
                        dst8[x >> 1] = lookup16[src16[x]] << 4 | lookup16[src16[x + 1]];
                    }
                }

                dst8 += ((width + 15) & 0xff0) >> 1;
                src8 += width;
                src16 += width;
            }

            return (((width + 15) & 0xff0) >> 1) * height;
    }

    return 0;
}


/**
 * For every second row, swap the bytes within that row.
 *
 * For textures with 32-bit colour values (in GBI format), swap every pair
 * within each word. For all other textures, swap every byte within each pair.
 */
void texSwapAltRowBytes(u8 *dst, s32 width, s32 height, s32 format)
{
	s32 x;
	s32 y;
	s32 alignedwidth;
	u32 *row = (u32 *)dst;
	s32 tmp;

	switch (format) {
	case TEXFORMAT_RGBA32:
	case TEXFORMAT_RGB24:
		alignedwidth = (width + 3) & 0xffc;
		break;
	case TEXFORMAT_RGBA16:
	case TEXFORMAT_RGB15:
	case TEXFORMAT_IA16:
		alignedwidth = ((width + 3) & 0xffc) >> 1;
		break;
	case TEXFORMAT_IA8:
	case TEXFORMAT_I8:
	case TEXFORMAT_RGBA16_CI8:
	case TEXFORMAT_IA16_CI8:
		alignedwidth = ((width + 7) & 0xff8) >> 2;
		break;
	case TEXFORMAT_IA4:
	case TEXFORMAT_I4:
	case TEXFORMAT_RGBA16_CI4:
	case TEXFORMAT_IA16_CI4:
		alignedwidth = ((width + 0xf) & 0xff0) >> 3;
		break;
	}

	row += alignedwidth;

	if (format == TEXFORMAT_RGBA32 || format == TEXFORMAT_RGB24) {
		for (y = 1; y < height; y += 2) {
			for (x = 0; x < alignedwidth; x += 4) {
				tmp = row[x + 0];
				row[x + 0] = row[x + 2];
				row[x + 2] = tmp;

				tmp = row[x + 1];
				row[x + 1] = row[x + 3];
				row[x + 3] = tmp;
			}

			row += alignedwidth * 2;
		}
	} else {
		for (y = 1; y < height; y += 2) {
			for (x = 0; x < alignedwidth; x += 2) {
				tmp = row[x + 0];
				row[x + 0] = row[x + 1];
				row[x + 1] = tmp;
			}

			row += alignedwidth * 2;
		}
	}
}






/**
 * Blur the pixels in the image with the surrounding pixels.
 */
void texBlur(u8 *pixels, s32 width, s32 height, s32 method, s32 chansize)
{
	s32 x;
	s32 y;

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			s32 cur = pixels[y * width + x] + chansize * 2;
			s32 left = x > 0 ? pixels[y * width + x - 1] : 0;
			s32 above = y > 0 ? pixels[(y - 1) * width + x] : 0;
			s32 aboveleft = x > 0 && y > 0 ? pixels[(y - 1) * width + x - 1] : 0;

			switch (method) {
			case 0:
				pixels[y * width + x] = (cur + left) % chansize;
				break;
			case 1:
				pixels[y * width + x] = (cur + above) % chansize;
				break;
			case 2:
				pixels[y * width + x] = (cur + aboveleft) % chansize;
				break;
			case 3:
				pixels[y * width + x] = (cur + (left + above - aboveleft)) % chansize;
				break;
			case 4:
				pixels[y * width + x] = (cur + ((above - aboveleft) / 2 + left)) % chansize;
				break;
			case 5:
				pixels[y * width + x] = (cur + ((left - aboveleft) / 2 + above)) % chansize;
				break;
			case 6:
				pixels[y * width + x] = (cur + ((left + above) / 2)) % chansize;
				break;
			}
		}
	}
}


void texInitPool(struct texpool *arg0, u8 *arg1, s32 arg2)
{
    arg0->start = arg1;
	arg0->end = (struct tex *)(arg1 + arg2);
    arg0->leftpos = arg1;
    arg0->rightpos = (struct tex *)(arg1 + arg2);
}


struct tex *texFindInPool(s32 texturenum, struct texpool *arg1)
{
    struct tex *end;
    struct tex *cur;
    s32 i;

    if (arg1 == NULL)
    {
        arg1 = &ptr_texture_alloc_start;
    }

    end = arg1->end;
    cur = arg1->rightpos;

    while (cur < end)
    {
        if (cur->texturenum == texturenum)
        {
            return cur;
        }

        cur++;
    }

    return NULL;
}


s32 texFreeBytesInBuffer(struct texpool *arg0)
{
	return (u32)arg0->rightpos - (u32)arg0->leftpos;
}


void texLoadFromDisplayList(Gfx *gdl, struct texpool *arg1)
{
    while (GFX_BYTE(gdl, 0) != (u8)G_ENDDL)
    {
        // Look for GBI sequence: fd...... abcd....
        if (GFX_BYTE(gdl, 0) == G_SETTIMG && GFX_BYTE(gdl, 4) == 0xab && GFX_BYTE(gdl, 5) == 0xcd)
        {
            texLoad((u32 *)&gdl->words.w1, arg1);
        }

        gdl++;
    }
}


extern u8 _imagesSegmentRomStart;

/**
 * Load and decompress a texture from ROM.
 *
 * The given pointer points to a word which determines what to load.
 * The formats of the word are:
 *
 *     abcdxxxx -> load texture number xxxx
 *     0000xxxx -> load texture number xxxx
 *     (memory address) -> the texture is already loaded, so do nothing
 *
 * After loading and decompressing the texture, the value that's pointed to is
 * changed to be a pointer to... something.
 *
 * There are two types of textures:
 *
 * - Zlib-compressed textures, which are always paletted
 * - Non-zlib textures, which use a variety of (non-zlib) compression methods
 *   and are sometimes paletted
 *
 * Both types have support for multiple levels of detail (ie. multiple images
 * of varying size) within each texture. There are enough bits in the header
 * byte to support 64 levels of detail, but this function caps it to 5. Some
 * textures actually specify up to 7 levels of detail. However testing suggests
 * that the additional levels of detail are not even read.
 *
 * This function reads the above information from the first byte of texture data,
 * then calls the texInflateZlib or texInflateNonZlib to inflate the images.
 *
 * The format of the first byte is:
 * uzllllll
 *
 * u = unknown
 * z = texture is compressed with zlib
 * l = number of levels of detail within the texture
 */
void texLoad(s32 *updateword, struct texpool *pool)
{
    u8 compbuffer[4000];
    u8 *compptr;
    s32 sp14a8;
    s32 iszlib;
    s32 lod;
    struct tex *tex;
    u8 *alignedcompbuffer;
    s32 thisoffset;
    s32 nextoffset;
    s16 *texnumptr;
    s32 bytesout;

    if (pool == NULL)
    {
        pool = (struct texpool*) &ptr_texture_alloc_start;
    }

    g_TexNumToLoad = *updateword & 0xffff;
    tex = texFindInPool(g_TexNumToLoad, pool);

    if (tex == NULL)
    {
        alignedcompbuffer = (u8 *) (((u32)compbuffer + 0xF) >> 4 << 4);

        if (alignedcompbuffer);
        if (tex);

        osWritebackDCacheAll();
        osInvalDCache(alignedcompbuffer, DCACHE_SIZE);

        thisoffset = g_Textures[g_TexNumToLoad].dataoffset;
        nextoffset = g_Textures[g_TexNumToLoad + 1].dataoffset;

        if (TRUE)
        {
            // Copy the compressed texture to RAM
            romCopy(alignedcompbuffer,
                    (u32) &_imagesSegmentRomStart + (thisoffset & 0xfffffff8),
                    ((u32) (nextoffset - thisoffset) + 0x1f) >> 4 << 4);

            compptr = (u8 *) alignedcompbuffer + (thisoffset & 7);
            thisoffset = 0;
            sp14a8 = (*compptr & 0x80) >> 7;
            iszlib = (*compptr & 0x40) >> 6;
            lod = *compptr & 0x3f;
            compptr++;

            // If there's not enough memory to load the texture, set the texture
            // pointer to the start of the pool. It'll be garbage data but the
            // only other option is a crash. GBI commands contain texture IDs
            // instead of pointers, and they must be replaced with pointers.
            if ((!iszlib && (texFreeBytesInBuffer(pool) < 0x10CC)) || (iszlib && texFreeBytesInBuffer(pool) < 0xA28)) {
                *updateword = osVirtualToPhysical(pool->start);
                return;
            }

            // Write the texturenum into the allocation
            texnumptr = (s16 *) pool->leftpos;
            *texnumptr = g_TexNumToLoad;
            pool->leftpos += 8;

            // Write a tex into the allocation
            pool->rightpos--;
            tex = pool->rightpos;
            tex->texturenum = g_TexNumToLoad;
            tex->data = pool->leftpos;

            // Extract the texture data to the allocation (pool->leftpos)
            if (iszlib) {
                bytesout = texInflateZlib(compptr, pool->leftpos, sp14a8, lod, pool);
            } else {
                bytesout = texInflateNonZlib(compptr, pool->leftpos, sp14a8, lod, pool);
            }

            pool->leftpos += bytesout;
        }

        texFreeBytesInBuffer(pool);
    }

    *updateword = osVirtualToPhysical(tex->data);
}


void texLoadFromModelFileHeader(ModelFileHeader* arg0, struct texpool* arg1)
{
    s32 i;
    ModelFileTextures* textures;

    textures = arg0->Textures;

    for (i = 0; i < arg0->numtextures; i++)
    {
        if ((s32)textures[i].TextureID < (s32)MAX_TEXTURES)
        {
            texLoad(&textures[i], arg1);
        }
    }
}


void texLoadFromTextureNum(s32 texturenum, struct texpool *arg1)
{
    u32 texturenumcopy;
    texturenumcopy = texturenum;
    texLoad(&texturenumcopy, arg1);
}
