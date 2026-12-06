
/***
 * Spectrum main emulation function.
 * Should be compiled at O2, with low enough olimits that this is not optimized.
 * 
* and maybe we'll get lucky and we'll both live again
* well, I don't know, I don't know, I don't even think so.
* the more we move ahead the more we're stuck in rewind
* well, I don't mind, I don't mind, how the hell could I mind?
* - 3 weeks in October.
* Thanks Ryan
* - Bethany Burns
 * 
*/
void spectrum_hw_emulation(void)
{
// XM - macros defined with locally scoped variables
#define SPEC_XM_GET_INDEX_R() ((sp287_index_mode == 1) ? sp296_IX : sp294_IY) 
#define SPEC_XM_SET_INDEX_R(val) {if (sp287_index_mode == 1) { sp296_IX = (val); } else { sp294_IY = (val); }}
#define SPEC_XM_GET_INDEX_HI() ((sp287_index_mode == 0) ? s6_reg_H : ((sp287_index_mode == 1) ? sp296_IX >> 8 : sp294_IY >> 8))
#define SPEC_XM_GET_INDEX_LO() ((sp287_index_mode == 0) ? s7_reg_L : ((sp287_index_mode == 1) ? sp296_IX & 0xff : sp294_IY & 0xff))
#define SPEC_TICK(clock, n) do { clock += n; } while(0)

    register u8 s0_reg_A; // register A
    register u8 s1_reg_F; // register F
    register u8 s2_reg_B; // register B
    register u8 s3_reg_C; // register C
    register u8 s4_reg_D; // register D
    register u8 s5_reg_E; // register E
    register u8 s6_reg_H; // register H
    register u8 s7_reg_L; // register L

    u8 sp2A7_reg_R;
    u8 sp2A6_alt_reg_A;
    u8 sp2A5_alt_reg_F;
    u8 sp2A4_alt_reg_B;
    u8 sp2A3_alt_reg_C;
    u8 sp2A2_alt_reg_D;
    u8 sp2A1_alt_reg_E;
    u8 sp2A0_alt_reg_H;
    
    u8 sp29F_alt_reg_L;
    u8 sp29E_reg_I;
    u8 sp29D_IFF1;
    u8 sp29C_IFF2;
    u8 sp29B_IM;
    // u8 sp29a
    u16 sp298_PC; // program counter
    u16 sp296_IX;
    u16 sp294_IY;
    u16 sp292_SP; // stack pointer
    // u16 sp290

    u32 sp28C_clock; // clock
    s32 sp288_unk_R;
    u8 sp287_index_mode;
    u8 sp286_next_index_mode;
    u8 sp285_exit;
    u8 sp284_current_byte;
    u32 sp280_unk_clock;

    sp280_unk_clock = 0x11100;

    sp29B_IM = 0;
    sp29C_IFF2 = 0;
    sp29D_IFF1 = 0;
    sp2A7_reg_R = 0;
    sp29E_reg_I = 0;
    
    sp2A5_alt_reg_F = \
    sp2A6_alt_reg_A = \
    sp2A4_alt_reg_B = \
    sp2A3_alt_reg_C = \
    sp2A2_alt_reg_D = \
    sp2A1_alt_reg_E = \
    sp2A0_alt_reg_H = \
    sp29F_alt_reg_L = 0;

    sp296_IX = 
    sp294_IY = \
    sp292_SP = \
    sp298_PC = 0;
    sp287_index_mode = \
    sp286_next_index_mode = \
    sp288_unk_R = 0;
    sp28C_clock = 0;
    
    sp2A6_alt_reg_A = off_CODE_bss_8008E340;
    sp2A5_alt_reg_F = byte_CODE_bss_8008E341;
    sp2A4_alt_reg_B = byte_CODE_bss_8008E342;
    sp2A3_alt_reg_C = byte_CODE_bss_8008E343;
    sp2A2_alt_reg_D = off_CODE_bss_8008E344;
    sp2A1_alt_reg_E = byte_CODE_bss_8008E345;
    sp2A0_alt_reg_H = byte_CODE_bss_8008E346;
    sp29F_alt_reg_L = byte_CODE_bss_8008E347;
    
    sp29D_IFF1 = spec_IFF2_lower;
    sp29C_IFF2 = spec_IFF2_upper;
    sp29E_reg_I = spec_I;
    sp2A7_reg_R = spec_R;
    sp288_unk_R = sp2A7_reg_R;
    sp29B_IM = spec_IM;
    sp296_IX = spec_IX;
    sp294_IY = spec_IY;
    sp292_SP = spec_SP;
    sp298_PC = spec_PC;

    s0_reg_A = spectrum_header16_15;
    s1_reg_F = byte_CODE_bss_8008E339;
    s2_reg_B = byte_CODE_bss_8008E33A;
    s3_reg_C = byte_CODE_bss_8008E33B;
    s4_reg_D = off_CODE_bss_8008E33C;
    s5_reg_E = byte_CODE_bss_8008E33D;
    s6_reg_H = byte_CODE_bss_8008E33E;
    s7_reg_L = byte_CODE_bss_8008E33F;

