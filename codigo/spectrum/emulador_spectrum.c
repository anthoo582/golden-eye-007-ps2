#include <ultra64.h>
#include <os_extension.h>
#include "memoria/bancos_memoria.h"
#include "spectrum/emulador_spectrum.h"
#include "spectrum/hardware_spectrum.h"
#include "juego/constantes.h"
#include "sistema/carga_archivos.h"
#include "sistema/orden_bytes.h"

// bss
u8* ptr_sectrum_monitor_data_temp_buf;
u8* ptr_sectrum_game_data_temp_buf;
u8* ptr_spectrum_roms;
u8* ptr_300alloc;
u8* ptr_6000alloc;
u8* ptr_pc_keyboard_table_alloc;
u8 spectrum_header16_15;
u8 byte_CODE_bss_8008E339;
u8 byte_CODE_bss_8008E33A;
u8 byte_CODE_bss_8008E33B;
u8 off_CODE_bss_8008E33C;
u8 byte_CODE_bss_8008E33D;
u8 byte_CODE_bss_8008E33E;
u8 byte_CODE_bss_8008E33F;
u8 off_CODE_bss_8008E340;
u8 byte_CODE_bss_8008E341;
u8 byte_CODE_bss_8008E342;
u8 byte_CODE_bss_8008E343;
u8 off_CODE_bss_8008E344;
u8 byte_CODE_bss_8008E345;
u8 byte_CODE_bss_8008E346;
u8 byte_CODE_bss_8008E347;
u8 spec_I;
u8 spec_R;
u8 spec_IFF2_lower;
u8 spec_IFF2_upper;
u8 spec_IM;
u8 spec_cur_rom_id;
u16 spec_IX;
u16 spec_IY;
u16 spec_SP;
u16 spec_PC;

void spectrum_hw_emulation(void);
s32 sub_GAME_7F0D37DC(u32 cycles, u8 specA, u8 port, u8 value);


// data
s8 D_8004EC30 = 0x0;
extern u8 spec_keyboard_row_caps_z_x_c_v;
#pragma weak spec_keyboard_row_caps_z_x_c_v = spec_keyboard_buffer
u8 spec_keyboard_buffer[] = 
{
    0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF,
    0xFF
};

u8 spec_kempston_joystick_state = 0;

s16 D_8004EC44[] = 
{
    0x7FE, 0x3FE, 0x3FD, 0x3FB, 0x3F7, 0x3EF, 0x4F7, 0x3FD,
    0x4FD, 0x4FE, 0x4FB, 0x6FB, 0x7F7, 0x6F7, 0x8FB,  0xEF,
    0x4FE, 0x3FE, 0x3FD, 0x3FB, 0x3F7, 0x3EF, 0x4EF, 0x4F7,
    0x4FB, 0x4FD,  0xFD, 0x5FD, 0x7F7, 0x6FB, 0x8FB,  0xEF,
    0x3FD, 0x1FE, 0x7EF,  0xF7, 0x1FB, 0x2FB, 0x1F7, 0x1EF,
    0x6EF, 0x5FB, 0x6F7, 0x6FB, 0x6FD, 0x7FB, 0x7F7, 0x5FD,
    0x5FE, 0x2FE, 0x2F7, 0x1FD, 0x2EF, 0x5F7,  0xEF, 0x2FD,
     0xFB, 0x5EF,  0xFD, 0x8FF, 0x8FF, 0x8FF, 0x4EF, 0x6F7,
    0x8FF, 0x1FE, 0x7EF,  0xF7, 0x1FB, 0x2FB, 0x1F7, 0x1EF,
    0x6EF, 0x5FB, 0x6F7, 0x6FB, 0x6FD, 0x7FB, 0x7F7, 0x5FD,
    0x5FE, 0x2FE, 0x2F7, 0x1FD, 0x2EF, 0x5F7,  0xEF, 0x2FD,
     0xFB, 0x5EF,  0xFD, 0x8FF, 0x8FF, 0x8FF, 0x8FF, 0x8FF
};

u8 D_8004ED04 = 0;
u8 D_8004ED08 = 0;

u16 spec_palette[] = {
    CONSTANTE_N64_16(0x0001), CONSTANTE_N64_16(0x0021), CONSTANTE_N64_16(0x8001), CONSTANTE_N64_16(0x8021),
    CONSTANTE_N64_16(0x0401), CONSTANTE_N64_16(0x0421), CONSTANTE_N64_16(0x8401), CONSTANTE_N64_16(0x8421),
    CONSTANTE_N64_16(0x0001), CONSTANTE_N64_16(0x003F), CONSTANTE_N64_16(0xF801), CONSTANTE_N64_16(0xF83F),
    CONSTANTE_N64_16(0x07C1), CONSTANTE_N64_16(0x07FF), CONSTANTE_N64_16(0xFFC1), CONSTANTE_N64_16(0xFFFF)
};
//
char* romnames[] = {
    "em/data/sabre.seg.rz",
    "em/data/atic.seg.rz",
    "em/data/jetpac.seg.rz",
    "em/data/jetman.seg.rz",
    "em/data/alien8.seg.rz",
    "em/data/gunfright.seg.rz",
    "em/data/under.seg.rz",
    "em/data/knightlore.seg.rz",
    "em/data/pssst.seg.rz",
    "em/data/cookie.seg.rz"
};

u8 spec_OUT_port[] = 
{
    0x07, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00
};





void sub_GAME_7F0D28E0(u8 *spec, s32 arg1, s32 arg2, u8* arg3)
{
    s32 i;
    u8 *var_v0;
    u8 temp_t1;

    u8 var_a0;
    u8 var_v1;

    var_v0 = &spec[
        ((arg2 << 5) & 0x1800)
        |
        ((arg2 << 8) & 0x700)
        |
        ((arg2 << 2) & 0xE0)
        |
        (arg1 >> 3)
        ];

    temp_t1 = spec [0x1800 + ((arg2 << 2) & 0x3E0) + (arg1 >> 3)];

    if ((temp_t1 & 0x80) && D_8004ED04 != 0)
    {
        var_v1 = temp_t1 & 7;
        var_a0 = (temp_t1 >> 3) & 7;
    }
    else
    {
        var_a0 = temp_t1 & 7;
        var_v1 = (temp_t1 >> 3) & 7;
    }

    if (!(temp_t1 & 0x40))
    {
        var_a0 = (var_a0 + 8);
        var_v1 = (var_v1 + 8);
    }

    for (i = 0; i < 8; i++)
    {
        u8 temp_a3 = *var_v0;

        arg3[0] =
            (((temp_a3 & 0x80) ? var_a0 : var_v1) << 4)
            |
            ((temp_a3 & 0x40) ? var_a0 : var_v1)
            ;

        arg3[1] =
            (((temp_a3 & 0x20) ? var_a0 : var_v1) << 4)
            |
            ((temp_a3 & 0x10) ? var_a0 : var_v1)
            ;

        arg3[2] =
            (((temp_a3 & 0x08) ? var_a0 : var_v1) << 4)
            |
            ((temp_a3 & 0x04) ? var_a0 : var_v1) 
            ;

        arg3[3] =
            (((temp_a3 & 0x02) ? var_a0 : var_v1) << 4)
            |
            ((temp_a3 & 0x01) ? var_a0 : var_v1)
            ;

        arg3 += 0x20;
        var_v0 += 0x100;
    }
}






void sub_GAME_7F0D2A84(u8 *spec, u8 *alloc_ptr)
{
    s32 i;
    s32 sp58;
    s32 var_s7;
    s32 var_s4;
    s32 var_s0;
    u8 *var_s1;
    s32 j;
    
    D_8004ED08++;

    if (D_8004ED08 % 25 == 0)
    {
        D_8004ED08 = 0;

        for (i = 0; i < 0x300; i++)
        {
            ptr_300alloc[i] = 1;
        }

        D_8004ED04 = 1 - D_8004ED04;
    }

    for (sp58 = 0; sp58 < 0xc0; sp58 += 0x40)
    {
        for (var_s7 = 0; var_s7 < 0x100; var_s7 += 0x40)
        {
            var_s1 = &alloc_ptr[(((sp58 >> 6) << 2) + (var_s7 >> 6)) << 0xB];
            
            for (var_s4 = sp58; var_s4 < sp58 + 0x40; var_s4 += 8)
            {
                for (var_s0 = var_s7; var_s0 < var_s7 + 0x40; var_s0 += 8)
                {
                    if (ptr_300alloc[(((var_s4 >> 3) << 5) | (var_s0 >> 3))])
                    {
                        sub_GAME_7F0D28E0(spec, var_s0, var_s4, var_s1);
                    }

                    var_s1 += 4;
                }
                
                var_s1 += 0xe0;
            }
        }
    }

    for (j = 0; j < 0x300; j++)
    {
        ptr_300alloc[j] = 0;
    }
}

void spectrum_p1controller_to_kempston(void)
{
    s32 kempston_up;
    s32 kempston_down;
    s32 kempston_left;
    s32 kempston_right;
    s32 kempston_fire;
    s32 buttons;
    s32 stick_x;
    s32 stick_y;

    s32 index;

    kempston_up = 0;
    kempston_down = 0;
    kempston_left = 0;
    kempston_right = 0;
    kempston_fire = 0;

    joyConsumeSamplesWrapper();
    buttons = joyGetButtons(PLAYER_1, ANY_BUTTON);
    stick_x = joyGetStickXInRange(PLAYER_1, -3, 3);
    stick_y = joyGetStickYInRange(PLAYER_1, -3, 3);

    for (index = 1; index != 9; index += 4)
    {
        spec_keyboard_row_caps_z_x_c_v  = 0xff;
        spec_keyboard_buffer[index + 1] = 0xff;
        spec_keyboard_buffer[index + 2] = 0xff;
        spec_keyboard_buffer[index + 3] = 0xff;
        spec_keyboard_buffer[index]     = 0xff;
    }

    if (buttons & Z_TRIG)
    {
        kempston_fire = 1;
    }
    if ((buttons & (L_JPAD | L_CBUTTONS)) || (stick_x < -1))
    {
        kempston_left = 1;
    }
    if ((buttons & (R_JPAD | R_CBUTTONS)) || (stick_x >= 2))
    {
        kempston_right = 1;
    }
    if ((buttons & (U_JPAD | U_CBUTTONS)) || (stick_y >= 2))
    {
        kempston_up = 1;
    }
    if ((buttons & (D_JPAD | D_CBUTTONS)) || (stick_y < -1))
    {
        kempston_down = 1;
    }
    if ((spec_cur_rom_id == ROM_JETPAC) && (buttons & (A_BUTTON | B_BUTTON)))
    {
        kempston_up = 1;
    }
    if (((spec_cur_rom_id == ROM_ALIEN8) || (spec_cur_rom_id == ROM_KNIGHTLORE)) && (buttons & (A_BUTTON | B_BUTTON)))
    {
        kempston_down = 1;
    }
    if (((spec_cur_rom_id == ROM_SABRE) || (spec_cur_rom_id == ROM_ATIC) || (spec_cur_rom_id == ROM_UNDER) || (spec_cur_rom_id == ROM_COOKIE) || (spec_cur_rom_id == ROM_ALIEN8) || (spec_cur_rom_id == ROM_KNIGHTLORE)) && (buttons & (A_BUTTON | B_BUTTON)))
    {
        spec_keyboard_buffer[4] = (u8)(spec_keyboard_buffer[4] & 0xFE);
    }
    if (((spec_cur_rom_id == ROM_JETPAC) || (spec_cur_rom_id == ROM_PSSST)) && (buttons & (A_BUTTON | B_BUTTON)))
    {
        spec_keyboard_buffer[3] = (u8)(spec_keyboard_buffer[3] & 0xEF);
    }
    if ((spec_cur_rom_id == ROM_GUNFRIGHT) && (buttons & (A_BUTTON | B_BUTTON)))
    {
        spec_keyboard_buffer[3] = (u8)(spec_keyboard_buffer[3] & 0xFB);
    }
    if (spec_cur_rom_id == ROM_JETMAN)
    {
        if (buttons & (A_BUTTON | B_BUTTON))
        {
            spec_keyboard_buffer[4] = (u8)(spec_keyboard_buffer[4] & 0xEF);
        }
        if (buttons & A_BUTTON)
        {
            spec_keyboard_buffer[0] = (u8)(spec_keyboard_buffer[0] & 0xFD);
        }
        if (buttons & B_BUTTON)
        {
            spec_keyboard_buffer[7] = (u8)(spec_keyboard_buffer[7] & 0xFE);
        }
    }
    if (spec_cur_rom_id == ROM_UNDER)
    {
        if (buttons & A_BUTTON)
        {
            kempston_up = 1;
        }
        if (buttons & B_BUTTON)
        {
            spec_keyboard_buffer[7] = (u8)(spec_keyboard_buffer[7] & 0xFE);
        }
    }
    if (spec_cur_rom_id == ROM_ATIC)
    {
        if (buttons & (A_BUTTON | B_BUTTON))
        {
            spec_keyboard_buffer[0] = (u8)(spec_keyboard_buffer[0] & 0xFD);
        }
        if (buttons & L_JPAD)
        {
            spec_keyboard_buffer[3] = (u8)(spec_keyboard_buffer[3] & 0xF7);
        }
        if (buttons & D_JPAD)
        {
            spec_keyboard_buffer[3] = (u8)(spec_keyboard_buffer[3] & 0xEF);
        }
        if (buttons & R_JPAD)
        {
            spec_keyboard_buffer[4] = (u8)(spec_keyboard_buffer[4] & 0xEF);
        }
    }

    if (buttons & L_TRIG)
    {
        for (index = 0; index < B_BUTTON; index++)
        {
            ptr_spectrum_roms[index] = 0;
        }
    }

    spec_kempston_joystick_state = (kempston_fire << 4) | (kempston_up << 3) | (kempston_down << 2) | (kempston_left << 1) | kempston_right;
}


void init_spectrum_game(s32 arg0)
{
    s32 i;
    s32 j;
    s32 var_v1;
    u8 temp_t5_3;
    
    ptr_pc_keyboard_table_alloc = mempAllocBytesInBank(0x100, MEMPOOL_STAGE);

    for (i = 0; i < 0x100; i++)
    {
        var_v1 = 0;
        for (j = 0; j < 8; j++)
        {
            if ((i >> j) & 1)
            {
                var_v1 += 1;
            }
        }

        if (var_v1 & 1)
        {
            ptr_pc_keyboard_table_alloc[i] = 0;
        }
        else
        {
            ptr_pc_keyboard_table_alloc[i] = 4;
        }
    }

    ptr_6000alloc = mempAllocBytesInBank(0x6000, MEMPOOL_STAGE);
    ptr_300alloc = mempAllocBytesInBank(0x300, MEMPOOL_STAGE);

    for (i = 0; i < 0x300; i++)
    {
        ptr_300alloc[i] = 1;
    }

    ptr_spectrum_roms = mempAllocBytesInBank(0x10000, MEMPOOL_STAGE);
    ptr_sectrum_monitor_data_temp_buf = _fileNameLoadToBank("em/data/spec_rom.seg.rz", FILELOADMETHOD_DEFAULT, 0x100, MEMPOOL_STAGE);

    for (i = 0; i < 0x4000; i++)
    {
        ptr_spectrum_roms[i] = ptr_sectrum_monitor_data_temp_buf[i];
    }

    spec_cur_rom_id = arg0;
    if (spec_cur_rom_id >= 5)
    {
        spec_cur_rom_id = 0;
    }

    ptr_sectrum_game_data_temp_buf = _fileNameLoadToBank(romnames[spec_cur_rom_id], FILELOADMETHOD_DEFAULT, 0x100, MEMPOOL_STAGE);

    for (i = 0; i < 0xC000; i++)
    {
        *(ptr_spectrum_roms + i + 0x4000 ) = *(i + 0x1b + ptr_sectrum_game_data_temp_buf);
    }

    spec_I = ptr_sectrum_game_data_temp_buf[0];
    
    byte_CODE_bss_8008E347 = ptr_sectrum_game_data_temp_buf[1];
    byte_CODE_bss_8008E346 = ptr_sectrum_game_data_temp_buf[2];
    byte_CODE_bss_8008E345 = ptr_sectrum_game_data_temp_buf[3];
    off_CODE_bss_8008E344  = ptr_sectrum_game_data_temp_buf[4];
    
    byte_CODE_bss_8008E343 = ptr_sectrum_game_data_temp_buf[5];
    byte_CODE_bss_8008E342 = ptr_sectrum_game_data_temp_buf[6];
    byte_CODE_bss_8008E341 = ptr_sectrum_game_data_temp_buf[7];
    off_CODE_bss_8008E340  = ptr_sectrum_game_data_temp_buf[8];
    
    byte_CODE_bss_8008E33F = ptr_sectrum_game_data_temp_buf[9];
    byte_CODE_bss_8008E33E = ptr_sectrum_game_data_temp_buf[0xA];
    byte_CODE_bss_8008E33D = ptr_sectrum_game_data_temp_buf[0xB];
    off_CODE_bss_8008E33C  = ptr_sectrum_game_data_temp_buf[0xC];
    
    byte_CODE_bss_8008E33B = ptr_sectrum_game_data_temp_buf[0xD];
    byte_CODE_bss_8008E33A = ptr_sectrum_game_data_temp_buf[0xE];
    
    spec_IY = ptr_sectrum_game_data_temp_buf[0xf] + (ptr_sectrum_game_data_temp_buf[0x10] << 8);
    spec_IX = ptr_sectrum_game_data_temp_buf[0x11] + (ptr_sectrum_game_data_temp_buf[0x12] << 8);

    spec_IFF2_lower = 
        spec_IFF2_upper = (ptr_sectrum_game_data_temp_buf[0x13] >> 2) & 1;
    
    spec_R = ptr_sectrum_game_data_temp_buf[0x14];
    byte_CODE_bss_8008E339 = ptr_sectrum_game_data_temp_buf[0x15];
    spectrum_header16_15 = ptr_sectrum_game_data_temp_buf[0x16];
    spec_SP = ptr_sectrum_game_data_temp_buf[0x17] + (ptr_sectrum_game_data_temp_buf[0x18] << 8);
    
    spec_IM = ptr_sectrum_game_data_temp_buf[0x19];
    if (spec_IM > 0)
    {
        spec_IM = spec_IM + 1;
    }
    
    spec_PC = ((ptr_spectrum_roms[spec_SP + 1]) << 8) | (ptr_spectrum_roms[spec_SP]);
    
    spec_SP += 2;
}






void run_spectrum_game(void)
{
    spectrum_p1controller_to_kempston();
    spectrum_hw_emulation();
    sub_GAME_7F0D2A84(ptr_spectrum_roms + 0x4000,ptr_6000alloc);
    return;
}






Gfx* spectrum_draw_screen(Gfx *gdl)
{
    s32 i;
    s32 j;

    gDPPipeSync(gdl++);
    gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, &spec_palette);
    gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 1, 0x0100, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(gdl++);
    gDPLoadTLUTCmd(gdl++, G_TX_LOADTILE, 15);
    gDPSetTexturePersp(gdl++, G_TP_NONE);
    gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetCombineMode(gdl++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetTextureFilter(gdl++, G_TF_POINT);
    gSPTexture(gdl++, -1, -1, 0, G_TX_RENDERTILE, G_ON);


    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 4; j ++)
        {
            gDPPipeSync(gdl++);
            gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, &ptr_6000alloc[(i * 4 + j) * 0x800]);
            gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadSync(gdl++);
            gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 1023, 512);
            gDPPipeSync(gdl++);
            gDPSetTextureLUT(gdl++, G_TT_RGBA16);
            gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
            gDPSetTileSize(gdl++, G_TX_RENDERTILE, 0, 0, 0x7e0, 0x7e0);
            gSPTextureRectangle(gdl++, 
                                (((j + 0) << 6) + 0x20) << 2,
                                (((i + 0) << 6) + 0x18) << 2,
                                (((j + 1) << 6) + 0x20) << 2,
                                (((i + 1) << 6) + 0x18) << 2,
                                G_TX_RENDERTILE,
                                0,
                                0,
                                0x400,
                                0x400);
        }
    }

    return gdl;
}






u8 spectrum_input_handling(s32 arg0, u8 arg1, u8 arg2)
{
    s32 i;
    u8 var_v1;

    if (arg2 == 0xFE)
    {
        var_v1 = 0xFF;
        
        for (i = 0; i < 8; i++)
        {
            if ((arg1 & 1) == 0)
            {
                var_v1 &= spec_keyboard_buffer[i];
            }

            arg1 >>= 1;
        }
        
        return var_v1;
    }
    
    if (arg2 == 0x1F)
    {
        return spec_kempston_joystick_state;
    }
    
    return 0xFFU;
}




void nullsub_50(void) {
    return;
}


s32 sub_GAME_7F0D37DC(u32 cycles, u8 specA, u8 port, u8 value)
{
    int temp_v0;
    if (port == 0xFE)
    {
        temp_v0 = value & 7;
        if (temp_v0 != spec_OUT_port[0])
        {
            spec_OUT_port[0] = temp_v0;
        }

        return 0;
    }

    return 0;
}




#include "emulador_spectrum/parte_02_spectrum_hw_emulation.inc.c"
#include "emulador_spectrum/parte_03_sp285_exit.inc.c"
#include "emulador_spectrum/parte_04_SPEC_CPU_CYCLES.inc.c"
#include "emulador_spectrum/parte_05_sp22E.inc.c"
#include "emulador_spectrum/parte_06_SPEC_CPU_CYCLES.inc.c"
#include "emulador_spectrum/parte_07_sp1B6.inc.c"
#include "emulador_spectrum/parte_08_SPEC_CPU_CYCLES.inc.c"
#include "emulador_spectrum/parte_09_sp13C.inc.c"
#include "emulador_spectrum/parte_10_SPEC_CPU_CYCLES.inc.c"
#include "emulador_spectrum/parte_11_spE3.inc.c"
#include "emulador_spectrum/parte_12_SPEC_CPU_CYCLES.inc.c"
#include "emulador_spectrum/parte_13_sp6B.inc.c"
