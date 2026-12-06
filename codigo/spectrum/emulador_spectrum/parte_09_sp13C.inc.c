            {
                u16 sp13C;
                u8 sp13B;
                u8 sp13A;
                u8 sp139;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode)
                {
                    sp13C = ((sp287_index_mode == 1) ? sp296_IX : sp294_IY) +
                        (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;

                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp13B = ptr_spectrum_roms[sp298_PC];
                    sp13A = sp13B & 7;
                    sp13B = (sp13B & 0xF8) | 6;
                }
                else
                {
                    sp13B = ptr_spectrum_roms[sp298_PC];
                    sp28C_clock += SPEC_CPU_CYCLES(4);
                    sp288_unk_R += 1;
                    sp13C = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }

                sp298_PC += 1;

                if (sp13B < 0x40) {
                switch (sp13B)
                {
                    #define SPEC_HEX_OP_CB_RLC_B 0x00
                    #define SPEC_HEX_OP_CB_RLC_C 0x01
                    #define SPEC_HEX_OP_CB_RLC_D 0x02
                    #define SPEC_HEX_OP_CB_RLC_E 0x03
                    #define SPEC_HEX_OP_CB_RLC_H 0x04
                    #define SPEC_HEX_OP_CB_RLC_L 0x05
                    #define SPEC_HEX_OP_CB_RLC_pHLp 0x06
                    #define SPEC_HEX_OP_CB_RLC_A 0x07
                    /**
                     * "RLC (IDR + D),Q" operation
                     * 
                     * 
                     * The contents of the indexed memory address are rotated left 1 bit position. The 
                     * contents of bit 7 are copied to the Carry flag and also to bit 0. The result is
                     * stored in register Q
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 7 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_RLC_B: // 0x00
                    {
                        SPEC_M_CB_RLC(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_C: // 0x01
                    {
                        SPEC_M_CB_RLC(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);
                        
                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_D: // 0x02
                    {
                        SPEC_M_CB_RLC(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);
                        
                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_E: // 0x03
                    {
                        SPEC_M_CB_RLC(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_H: // 0x04
                    {
                        SPEC_M_CB_RLC(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_L: // 0x05
                    {
                        SPEC_M_CB_RLC(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_pHLp: // 0x06
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        SPEC_M_CB_RLC(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RLC_A: // 0x07
                    {
                        SPEC_M_CB_RLC(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_RRC_B 0x08
                    #define SPEC_HEX_OP_CB_RRC_C 0x09
                    #define SPEC_HEX_OP_CB_RRC_D 0x0a
                    #define SPEC_HEX_OP_CB_RRC_E 0x0b
                    #define SPEC_HEX_OP_CB_RRC_H 0x0c
                    #define SPEC_HEX_OP_CB_RRC_L 0x0d
                    #define SPEC_HEX_OP_CB_RRC_pHLp 0x0e
                    #define SPEC_HEX_OP_CB_RRC_A 0x0f
                    /**
                     * "RRC (IDR + D),Q" operation
                     *
                     * The contents of the indexed memory address are rotated right 1 bit position. The 
                     * contents of bit 0 are copied to the Carry flag and also to bit 7. The result is
                     * stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 0 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_RRC_B: // 0x08
                    {
                        SPEC_M_CB_RRC(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_C: // 0x09
                    {
                        SPEC_M_CB_RRC(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_D: // 0x0a
                    {
                        SPEC_M_CB_RRC(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_E: // 0x0b
                    {
                        SPEC_M_CB_RRC(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_H: // 0x0c
                    {
                        SPEC_M_CB_RRC(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_L: // 0x0d
                    {
                        SPEC_M_CB_RRC(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_pHLp: // 0x0e
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);
                        SPEC_M_CB_RRC(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);
                        
                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RRC_A: // 0x0f
                    {
                        SPEC_M_CB_RRC(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_RL_B 0x10
                    #define SPEC_HEX_OP_CB_RL_C 0x11
                    #define SPEC_HEX_OP_CB_RL_D 0x12
                    #define SPEC_HEX_OP_CB_RL_E 0x13
                    #define SPEC_HEX_OP_CB_RL_H 0x14
                    #define SPEC_HEX_OP_CB_RL_L 0x15
                    #define SPEC_HEX_OP_CB_RL_pHLp 0x16
                    #define SPEC_HEX_OP_CB_RL_A 0x17
                    /**
                     * "RL (IDR + D),Q" operation
                     *
                     * The contents of the indexed memory address are rotated left 1 bit position. The 
                     * contents of bit 7 are copied to the Carry flag, and the previous contents of the
                     * Carry flag are copied to bit 0. The result is stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 7 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_RL_B: // 0x10
                    {
                        SPEC_M_CB_RL(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_C: // 0x11
                    {
                        SPEC_M_CB_RL(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_D: // 0x12
                    {
                        SPEC_M_CB_RL(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_E: // 0x13
                    {
                        SPEC_M_CB_RL(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_H: // 0x14
                    {
                        SPEC_M_CB_RL(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);
                            
                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_L: // 0x15
                    {
                        SPEC_M_CB_RL(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_pHLp: // 0x16
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];
                        if(1);
                        SPEC_M_CB_RL2(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);
                        
                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RL_A: // 0x17
                    {
                        SPEC_M_CB_RL(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_RR_B 0x18
                    #define SPEC_HEX_OP_CB_RR_C 0x19
                    #define SPEC_HEX_OP_CB_RR_D 0x1a
                    #define SPEC_HEX_OP_CB_RR_E 0x1b
                    #define SPEC_HEX_OP_CB_RR_H 0x1c
                    #define SPEC_HEX_OP_CB_RR_L 0x1d
                    #define SPEC_HEX_OP_CB_RR_pHLp 0x1e
                    #define SPEC_HEX_OP_CB_RR_A 0x1f
                    /**
                     * "RR (IDR + D),Q" operation
                     *
                     * The contents of the indexed memory address are rotated right 1 bit position. The 
                     * contents of bit 0 are copied to the Carry flag, and the previous contents of the
                     * Carry flag are copied to bit 7. The result is stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 0 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_RR_B: // 0x18
                    {
                        SPEC_M_CB_RR(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_C: // 0x19
                    {
                        SPEC_M_CB_RR(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_D: // 0x1a
                    {
                        SPEC_M_CB_RR(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_E: // 0x1b
                    {
                        SPEC_M_CB_RR(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_H: // 0x1c
                    {
                        SPEC_M_CB_RR(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_L: // 0x1d
                    {
                        SPEC_M_CB_RR(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_pHLp: // 0x1e
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);

                        SPEC_M_CB_RR2(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_RR_A: // 0x1f
                    {
                        SPEC_M_CB_RR(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }


                    #define SPEC_HEX_OP_CB_SLA_B 0x20
                    #define SPEC_HEX_OP_CB_SLA_C 0x21
                    #define SPEC_HEX_OP_CB_SLA_D 0x22
                    #define SPEC_HEX_OP_CB_SLA_E 0x23
                    #define SPEC_HEX_OP_CB_SLA_H 0x24
                    #define SPEC_HEX_OP_CB_SLA_L 0x25
                    #define SPEC_HEX_OP_CB_SLA_pHLp 0x26
                    #define SPEC_HEX_OP_CB_SLA_A 0x27
                    /**
                     * "SLA (IDR + D),Q" operation
                     *
                     * An arithmetic shift left 1 bit position is performed on the 
                     * contents of the indexed memory address. The contents of bit 7 
                     * are copied to the Carry flag. The result is stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 7 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_SLA_B: // 0x20
                    {
                        SPEC_M_CB_SLA(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_C: // 0x21
                    {
                        SPEC_M_CB_SLA(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_D: // 0x22
                    {
                        SPEC_M_CB_SLA(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_E: // 0x23
                    {
                        SPEC_M_CB_SLA(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_H: // 0x24
                    {
                        SPEC_M_CB_SLA(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_L: // 0x25
                    {
                        SPEC_M_CB_SLA(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_pHLp: // 0x26
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);
                        SPEC_M_CB_SLA(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLA_A: // 0x27
                    {
                        SPEC_M_CB_SLA(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_SRA_B 0x28
                    #define SPEC_HEX_OP_CB_SRA_C 0x29
                    #define SPEC_HEX_OP_CB_SRA_D 0x2a
                    #define SPEC_HEX_OP_CB_SRA_E 0x2b
                    #define SPEC_HEX_OP_CB_SRA_H 0x2c
                    #define SPEC_HEX_OP_CB_SRA_L 0x2d
                    #define SPEC_HEX_OP_CB_SRA_pHLp 0x2e
                    #define SPEC_HEX_OP_CB_SRA_A 0x2f
                    /**
                     * "SRA (IDR + D),Q" operation
                     *
                     * An arithmetic shift right 1 bit position is performed on the 
                     * contents of the indexed memory address. The contents of bit 0 are 
                     * copied to the Carry flag and the previous contents of bit 7 remain
                     * unchanged. The result is stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 7 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_SRA_B: // 0x28
                    {
                        SPEC_M_CB_SRA(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);
                        
                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_C: // 0x29
                    {
                        SPEC_M_CB_SRA(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_D: // 0x2a
                    {
                        SPEC_M_CB_SRA(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_E: // 0x2b
                    {
                        SPEC_M_CB_SRA(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_H: // 0x2c
                    {
                        SPEC_M_CB_SRA(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_L: // 0x2d
                    {
                        SPEC_M_CB_SRA(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_pHLp: // 0x2e
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);
                        SPEC_M_CB_SRA(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);
                        
                        break;
                    }
                    case SPEC_HEX_OP_CB_SRA_A: // 0x2f
                    {
                        SPEC_M_CB_SRA(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_SLS_B 0x30
                    #define SPEC_HEX_OP_CB_SLS_C 0x31
                    #define SPEC_HEX_OP_CB_SLS_D 0x32
                    #define SPEC_HEX_OP_CB_SLS_E 0x33
                    #define SPEC_HEX_OP_CB_SLS_H 0x34
                    #define SPEC_HEX_OP_CB_SLS_L 0x35
                    #define SPEC_HEX_OP_CB_SLS_pHLp 0x36
                    #define SPEC_HEX_OP_CB_SLS_A 0x37
                    /**
                     * "SLL (IDR + D),Q" operation
                     *
                     * A logic shift left 1 bit position is performed on the 
                     * contents of the indexed memory address. The contents of bit 7 
                     * are copied to the Carry flag and bit 0 is set. The result is 
                     * stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 7 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_SLS_B: // 0x30
                    {
                        SPEC_M_CB_SLS(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_C: // 0x31
                    {
                        SPEC_M_CB_SLS(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_D: // 0x32
                    {
                        SPEC_M_CB_SLS(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_E: // 0x33
                    {
                        SPEC_M_CB_SLS(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_H: // 0x34
                    {
                        SPEC_M_CB_SLS(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_L: // 0x35
                    {
                        SPEC_M_CB_SLS(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_pHLp: // 0x36
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);

                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);
                        SPEC_M_CB_SLS(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SLS_A: // 0x37
                    {
                        SPEC_M_CB_SLS(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    #define SPEC_HEX_OP_CB_SRL_B 0x38
                    #define SPEC_HEX_OP_CB_SRL_C 0x39
                    #define SPEC_HEX_OP_CB_SRL_D 0x3a
                    #define SPEC_HEX_OP_CB_SRL_E 0x3b
                    #define SPEC_HEX_OP_CB_SRL_H 0x3c
                    #define SPEC_HEX_OP_CB_SRL_L 0x3d
                    #define SPEC_HEX_OP_CB_SRL_pHLp 0x3e
                    #define SPEC_HEX_OP_CB_SRL_A 0x3f
                    /**
                     * "SRR (IDR + D),Q" operation
                     *
                     * The contents of the indexed memory address are shifted right 1 
                     * bit position. The contents of bit 0 are copied to the Carry flag, 
                     * and bit 7 is reset. The result is stored in register Q.
                     * 
                     * S is set if result is negative; otherwise, it is reset.
                     * Z is set if result is 0; otherwise, it is reset.
                     * P/V is set if parity even; otherwise, it is reset.
                     * H, N are reset.
                     * C is data from bit 0 of the source byte.
                     * 
                     * Q: 000=B, 001=C, 010=D, 011=E
                     * 100=H, 101=L, 110=N/A, 111=A
                    */
                    case SPEC_HEX_OP_CB_SRL_B: // 0x38
                    {
                        SPEC_M_CB_SRL(s2_reg_B, ptr_pc_keyboard_table_alloc[s2_reg_B], s1_reg_F);
                        
                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_C: // 0x39
                    {
                        SPEC_M_CB_SRL(s3_reg_C, ptr_pc_keyboard_table_alloc[s3_reg_C], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_D: // 0x3a
                    {
                        SPEC_M_CB_SRL(s4_reg_D, ptr_pc_keyboard_table_alloc[s4_reg_D], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_E: // 0x3b
                    {
                        SPEC_M_CB_SRL(s5_reg_E, ptr_pc_keyboard_table_alloc[s5_reg_E], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_H: // 0x3c
                    {
                        SPEC_M_CB_SRL(s6_reg_H, ptr_pc_keyboard_table_alloc[s6_reg_H], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_L: // 0x3d
                    {
                        SPEC_M_CB_SRL(s7_reg_L, ptr_pc_keyboard_table_alloc[s7_reg_L], s1_reg_F);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_pHLp: // 0x3e
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(7);
                        
                        sp139 = ptr_spectrum_roms[sp13C];

                        if(1);
                        SPEC_M_CB_SRL(sp139, ptr_pc_keyboard_table_alloc[sp139], s1_reg_F);

                        SPEC_M_MEM_WRITE(sp13C, sp139);

                        break;
                    }
                    case SPEC_HEX_OP_CB_SRL_A: // 0x3f
                    {
                        SPEC_M_CB_SRL(s0_reg_A, ptr_pc_keyboard_table_alloc[s0_reg_A], s1_reg_F);

                        break;
                    }

                    }
                    } else {
                    // 8654
                    
                        u8 sp100 = (sp13B >> 3) & 7;

                        switch (sp13B & 0xC7)
                        {
                            #define SPEC_HEX_OP_CB_BIT_B 0x40
                            #define SPEC_HEX_OP_CB_BIT_C 0x41
                            #define SPEC_HEX_OP_CB_BIT_D 0x42
                            #define SPEC_HEX_OP_CB_BIT_E 0x43
                            #define SPEC_HEX_OP_CB_BIT_H 0x44
                            #define SPEC_HEX_OP_CB_BIT_L 0x45
                            #define SPEC_HEX_OP_CB_BIT_pHLp 0x46
                            #define SPEC_HEX_OP_CB_BIT_A 0x47
                            /***
                             * "BIT N,(IX+D)" operation
                             * 
                             * This instruction tests bit N in the indexed memory location and 
                             * sets the Z flag accordingly.
                             * 
                             * S Set if N = 7 and tested bit is set.
                             * Z is set if specified bit is 0; otherwise, it is reset.
                             * H is set.
                             * P/V is Set just like ZF flag.
                             * N is reset.
                             * C is not affected.
                            */
                            case SPEC_HEX_OP_CB_BIT_B: // 0x40
                            {
                                s1_reg_F = (((s2_reg_B & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s2_reg_B & 0x28));

                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_C: // 0x41
                            {
                                s1_reg_F = (((s3_reg_C & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s3_reg_C & 0x28));

                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_D: // 0x42
                            {
                                s1_reg_F = (((s4_reg_D & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s4_reg_D & 0x28));

                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_E: // 0x43
                            {
                                s1_reg_F = (((s5_reg_E & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s5_reg_E & 0x28));
                                
                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_H: // 0x44
                            {
                                s1_reg_F = (((s6_reg_H & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s6_reg_H & 0x28));
                                
                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_L: // 0x45
                            {
                                s1_reg_F = (((s7_reg_L & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s7_reg_L & 0x28));
                                
                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_pHLp: // 0x46
                            {

                                sp28C_clock += SPEC_CPU_CYCLES(4);

                                sp139 = ptr_spectrum_roms[sp13C];

                                s1_reg_F = (((sp139 & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (sp139 & 0x28));

                                SPEC_M_MEM_WRITE(sp13C, sp139);
                                
                                break;
                            }
                            case SPEC_HEX_OP_CB_BIT_A: // 0x47
                            {
                                s1_reg_F = (((s0_reg_A & (1 << sp100)) ? 0x10 : 0x54) | (s1_reg_F & 1) | (s0_reg_A & 0x28));
                                
                                break;
                            }

                            #define SPEC_HEX_OP_CB_RES_B 0x80
                            #define SPEC_HEX_OP_CB_RES_C 0x81
                            #define SPEC_HEX_OP_CB_RES_D 0x82
                            #define SPEC_HEX_OP_CB_RES_E 0x83
                            #define SPEC_HEX_OP_CB_RES_H 0x84
                            #define SPEC_HEX_OP_CB_RES_L 0x85
                            #define SPEC_HEX_OP_CB_RES_pHLp 0x86
                            #define SPEC_HEX_OP_CB_RES_A 0x87
                            /***
                             * "RES N,(IX+D),Q" operation
                             * 
                             * Bit N of the indexed memory location addressed is reset.
                             * The result is autocopied to register Q.
                             *  Q: 000=B, 001=C, 010=D, 011=E
                             *     100=H, 101=L, 110=N/A, 111=A
                            */
                            case SPEC_HEX_OP_CB_RES_B: // 0x80
                            {
                                s2_reg_B &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_C: // 0x81
                            {
                                s3_reg_C &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_D: // 0x82
                            {
                                s4_reg_D &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_E: // 0x83
                            {
                                s5_reg_E &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_H: // 0x84
                            {
                                s6_reg_H &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_L: // 0x85
                            {
                                s7_reg_L &= ~(1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_pHLp: // 0x86
                            {
                                sp28C_clock += SPEC_CPU_CYCLES(4);

                                sp139 = ptr_spectrum_roms[sp13C]; \
                                        sp139 = sp139 & ~(1 << sp100);

                                SPEC_M_MEM_WRITE(sp13C, sp139);
                                
                                break;
                            }
                            case SPEC_HEX_OP_CB_RES_A: // 0x87
                            {
                                s0_reg_A &= ~(1 << sp100);

                                break;
                            }
                            
                            #define SPEC_HEX_OP_CB_SET_B 0xC0
                            #define SPEC_HEX_OP_CB_SET_C 0xC1
                            #define SPEC_HEX_OP_CB_SET_D 0xC2
                            #define SPEC_HEX_OP_CB_SET_E 0xC3
                            #define SPEC_HEX_OP_CB_SET_H 0xC4
                            #define SPEC_HEX_OP_CB_SET_L 0xC5
                            #define SPEC_HEX_OP_CB_SET_pHLp 0xC6
                            #define SPEC_HEX_OP_CB_SET_A 0xC7
                            /***
                             * "SET N,(IX+D),Q" operation
                             * 
                             * Bit N of the indexed memory location addressed is set.
                             * The result is autocopied to register Q.
                             *  Q: 000=B, 001=C, 010=D, 011=E
                             *     100=H, 101=L, 110=N/A, 111=A
                            */
                            case SPEC_HEX_OP_CB_SET_B: // 0xc0
                            {
                                s2_reg_B |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_C: // 0xc1
                            {
                                s3_reg_C |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_D: // 0xc2
                            {
                                s4_reg_D |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_E: // 0xc3
                            {
                                s5_reg_E |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_H: // 0xc4
                            {
                                s6_reg_H |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_L: // 0xc5
                            {
                                s7_reg_L |= (1 << sp100);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_pHLp: // 0xc6
                            {
                                sp28C_clock += SPEC_CPU_CYCLES(4);

                                sp139 = ptr_spectrum_roms[sp13C]; \
                                        sp139 |= (1 << sp100); 

                                SPEC_M_MEM_WRITE(sp13C, sp139);

                                break;
                            }
                            case SPEC_HEX_OP_CB_SET_A: // 0xc7
                            {
                                s0_reg_A |= (1 << sp100);

                                break;
                            }
                    } // end switch 
                } // end else sp13B < 0x40
                
                if (sp287_index_mode)
                {
                    switch (sp13A)              /* switch 6 */
                    {
                    case 0:                     /* switch 6 */
                        s2_reg_B = sp139;
                        break;
                    case 1:                     /* switch 6 */
                        s3_reg_C = sp139;
                        break;
                    case 2:                     /* switch 6 */
                        s4_reg_D = sp139;
                        break;
                    case 3:                     /* switch 6 */
                        s5_reg_E = sp139;
                        break;
                    case 4:                     /* switch 6 */
                        s6_reg_H = sp139;
                        break;
                    case 5:                     /* switch 6 */
                        s7_reg_L = sp139;
                        break;
                    case 7:                     /* switch 6 */
                        s0_reg_A = sp139;
                        break;
                    }
                }

                break;
            } // end 0xcb

            // CALL Z, HHLL
            /***
            * If flag Z is set, this instruction pushes the current
            * contents of PC onto the top of the external memory stack, then
            * loads the operands NN to PC to point to the address in memory
            * at which the first op code of a subroutine is to be fetched.
            * At the end of the subroutine, a RET instruction can be used to
            * return to the original program flow by popping the top of the
            * stack back to PC. If condition X is false, PC is incremented as
            * usual, and the program continues with the next sequential
            * instruction. The stack push is accomplished by first decrementing
            * the current contents of SP, loading the high-order byte of the PC
            * contents to the memory address now pointed to by SP; then
            * decrementing SP again, and loading the low-order byte of the PC
            * contents to the top of the stack.
            */
            case SPEC_HEX_OP_CALL_Z_HHLL: // 0xCC
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 0x40)
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(7);

                    sp292_SP -= 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp298_PC + 2);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC + 2) >> 8);

                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // CALL HHLL
            /***
            * The current contents of PC are pushed onto the top of the
            * external memory stack. The operands NN are then loaded to PC to
            * point to the address in memory at which the first op code of a
            * subroutine is to be fetched. At the end of the subroutine, a RET
            * instruction can be used to return to the original program flow by
            * popping the top of the stack back to PC. The push is accomplished
            * by first decrementing the current contents of SP, loading the
            * high-order byte of the PC contents to the memory address now pointed
            * to by SP; then decrementing SP again, and loading the low-order
            * byte of the PC contents to the top of stack.
            */
            case SPEC_HEX_OP_CALL_HHLL: // 0xCD
