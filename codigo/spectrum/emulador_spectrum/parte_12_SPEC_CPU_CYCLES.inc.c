                
                switch (spE3)
                {
                    // IN B,(C)
                    case SPEC_HEX_OP_ED_IN_B_pCp: // 0x40
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s2_reg_B, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),B
                    case SPEC_HEX_OP_ED_OUT_pCp_B: // 0x41
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s2_reg_B);

                        break;
                    }

                    // SBC HL,BC
                    case SPEC_HEX_OP_ED_SBC_HL_BC: // 0x42
                    {
                        u16 spDE;
                        // <-- stack jump: from 0 to -2 -->
                        struct reg16_2 spD8;                        
                        
                        sp28C_clock += SPEC_CPU_CYCLES(0xb);
                        SPEC_M_ED_SBC(spDE, spD8, s6_reg_H, s7_reg_L, s2_reg_B, s3_reg_C, s1_reg_F);
                        
                        break;
                    }

                    // LD (HHLL),BC
                    case SPEC_HEX_OP_ED_LD_pHHLLp_BC: // 0x43
                    {
                        u16 spD6; // 0xce ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        spD6 = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;

                        SPEC_M_MEM_WRITE(spD6, s3_reg_C);
                        
                        SPEC_M_MEM_WRITE(spD6 + 1, s2_reg_B);
                        
                        break;
                    }

                    // NEG
                    case SPEC_HEX_OP_ED_NEG: // 0x44
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        
                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // RETN
                    /**
                    * This instruction is used at the end of a nonmaskable interrupts 
                    * service routine to restore the contents of PC. The state of IFF2
                    * is copied back to IFF1 so that maskable interrupts are enabled 
                    * immediately following the RETN if they were enabled before the 
                    * nonmaskable interrupt.
                    */
                    case SPEC_HEX_OP_ED_RETN: // 0x45
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);

                        if(1);
                        sp29D_IFF1 = sp29C_IFF2;
                        sp28C_clock += SPEC_CPU_CYCLES(0x6);
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // IM 0
                    case SPEC_HEX_OP_ED_IM_0: // 0x46
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        
                        sp29B_IM = 0;

                        break;
                    }

                    // LD I,A
                    case SPEC_HEX_OP_ED_LD_I_A: // 0x47
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x5);
                        
                        sp29E_reg_I = s0_reg_A;

                        break;
                    }

                    // IN C,(C)
                    case SPEC_HEX_OP_ED_IN_C_pCp: // 0x48
                    {
                        //struct reg16 spD4;
                        //u8 tt;

                        sp28C_clock += SPEC_CPU_CYCLES(0x8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s3_reg_C, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),C
                    case SPEC_HEX_OP_ED_OUT_pCp_C: // 0x49
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x8);

                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s3_reg_C);
                        
                        break;
                    }

                    // ADC HL,BC
                    case SPEC_HEX_OP_ED_ADC_HL_BC: // 0x4A
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_ADC(s6_reg_H, s7_reg_L, s2_reg_B, s3_reg_C, s1_reg_F);

                        break;
                    }

                    // LD BC,(HHLL)
                    case SPEC_HEX_OP_ED_LD_BC_pHHLLp: // 0x4B
                    {
                        u16 spCA;

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        spCA = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;
                        s3_reg_C = ptr_spectrum_roms[spCA + 0];
                        s2_reg_B = ptr_spectrum_roms[spCA + 1];

                        break;
                    }

                    // 4C
                    case SPEC_HEX_OP_ED_4C: // 0x4C
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // RETI
                    case SPEC_HEX_OP_ED_RETI: // 0x4D
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(6);
                        
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // 4E
                    case SPEC_HEX_OP_ED_4E: // 0x4E
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        
                        sp29B_IM = 1;

                        break;
                    }

                    // LD R,A
                    case SPEC_HEX_OP_ED_LD_R_A: // 0x4F
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(5);

                        sp2A7_reg_R = s0_reg_A;
                        sp288_unk_R = s0_reg_A & 0xFF;

                        break;
                    }

                    // IN D,(C)
                    case SPEC_HEX_OP_ED_IN_D_pCp: // 0x50
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s4_reg_D, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),D
                    case SPEC_HEX_OP_ED_OUT_pCp_D: // 0x51
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s4_reg_D);

                        break;
                    }

                    // SBC HL,DE
                    case SPEC_HEX_OP_ED_SBC_HL_DE: // 0x52
                    {
                        u16 spC6;
                        struct reg16_2 spC0;

                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_SBC(spC6, spC0, s6_reg_H, s7_reg_L, s4_reg_D, s5_reg_E, s1_reg_F);

                        break;
                    }

                    // LD (HHLL),DE
                    case SPEC_HEX_OP_ED_LD_pHHLLp_DE: // 0x53
                    {
                        u16 spBE;

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        spBE = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;

                        SPEC_M_MEM_WRITE(spBE, s5_reg_E);
                        
                        SPEC_M_MEM_WRITE(spBE + 1, s4_reg_D);

                        break;
                    }

                    // 54
                    case SPEC_HEX_OP_ED_54: // 0x54
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // 55
                    case SPEC_HEX_OP_ED_55: // 0x55
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(6);

                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // IM 1
                    case SPEC_HEX_OP_ED_IM_1: // 0x56
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        
                        sp29B_IM = 2;

                        break;
                    }

                    // LD A,I
                    case SPEC_HEX_OP_ED_LD_A_I: // 0x57
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(5);
                        
                        s0_reg_A = sp29E_reg_I;
                        s1_reg_F = ((s1_reg_F & 1)
                            | (s0_reg_A & 0xA8)
                            | ((!s0_reg_A) << 6)
                            | (sp29C_IFF2 << 2)
                        );

                        break;
                    }

                    // IN E,(C)
                    case SPEC_HEX_OP_ED_IN_E_pCp: // 0x58
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s5_reg_E, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),E
                    case SPEC_HEX_OP_ED_OUT_pCp_E: // 0x59
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s5_reg_E);

                        break;
                    }

                    // ADC HL,DE
                    case SPEC_HEX_OP_ED_ADC_HL_DE: // 0x5A
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_ADC(s6_reg_H, s7_reg_L, s4_reg_D, s5_reg_E, s1_reg_F);

                        break;
                    }

                    // LD DE,(HHLL)
                    case SPEC_HEX_OP_ED_LD_DE_pHHLLp: // 0x5B
                    {
                        u16 spB2;

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        spB2 = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;
                        s5_reg_E = ptr_spectrum_roms[spB2 + 0];
                        s4_reg_D = ptr_spectrum_roms[spB2 + 1];

                        break;
                    }

                    // 5C
                    case SPEC_HEX_OP_ED_5C: // 0x5C
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // 5D
                    case SPEC_HEX_OP_ED_5D: // 0x5D
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(6);
                        
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // IM 2
                    case SPEC_HEX_OP_ED_IM_2: // 0x5E
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        
                        sp29B_IM = 3;

                        break;
                    }

                    // LD A,R
                    case SPEC_HEX_OP_ED_LD_A_R: // 0x5F
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(5);

                        if(1);
                        
                        sp2A7_reg_R = (sp2A7_reg_R & 0x80) | (sp288_unk_R & 0x7F); 
                        s0_reg_A = sp2A7_reg_R; 
                        s1_reg_F = (s1_reg_F & 1) 
                            | (s0_reg_A & 0xA8) 
                            | (((!s0_reg_A)) << 6) 
                            | (sp29C_IFF2 << 2) 
                        ;

                        break;
                    }

                    // IN H,(C)
                    case SPEC_HEX_OP_ED_IN_H_pCp: // 0x60
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s6_reg_H, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),H
                    case SPEC_HEX_OP_ED_OUT_pCp_H: // 0x61
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s6_reg_H);

                        break;
                    }

                    // SBC HL,HL
                    case SPEC_HEX_OP_ED_SBC_HL_HL: // 0x62
                    {
                        u16 spAE;
                        struct reg16_2 spA8;

                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_SBC(spAE, spA8, s6_reg_H, s7_reg_L, s6_reg_H, s7_reg_L, s1_reg_F);

                        break;
                    }

                    // LD (HHLL),HL
                    case SPEC_HEX_OP_ED_LD_pHHLLp_HL: // 0x63
                    {
                        u16 spA6;

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        spA6 = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);

                        sp298_PC += 2;
                        
                        SPEC_M_MEM_WRITE(spA6, s7_reg_L);

                        SPEC_M_MEM_WRITE(spA6 + 1, s6_reg_H);
                        
                        break;
                    }

                    // 64
                    case SPEC_HEX_OP_ED_64: // 0x64
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        
                        s0_reg_A = -s0_reg_A;
                        s1_reg_F = ((s0_reg_A & 0xA8) | ((!s0_reg_A) << 6) | (((s0_reg_A & 0xF) > 0) << 4) 
                            | ((s0_reg_A == 0x80) << 2) | 2 | (s0_reg_A > 0));

                        break;
                    }

                    // 65
                    case SPEC_HEX_OP_ED_65: // 0x65
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(6);
                        
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // 66
                    case SPEC_HEX_OP_ED_66: // 0x66
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        sp29B_IM = 0;

                        break;
                    }

                    // RRD
                    case SPEC_HEX_OP_ED_RRD: // 0x67
                    {
                        u8 spA5;
                        u8 spA4;

                        sp28C_clock += SPEC_CPU_CYCLES(0xe);
                        
                        spA5 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        spA4 = (s0_reg_A << 4) | (spA5 >> 4);
                        s0_reg_A = ((s0_reg_A & 0xF0) | (spA5 & 0xF));

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), spA4);

                        s1_reg_F = (ptr_pc_keyboard_table_alloc[s0_reg_A]
                            | ((s1_reg_F & 1)
                            | (s0_reg_A & 0xA8)
                            | ((!s0_reg_A) << 6))
                        );

                        break;
                    }

                    // IN L,(C)
                    case SPEC_HEX_OP_ED_IN_L_pCp: // 0x68
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s7_reg_L, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),L
                    case SPEC_HEX_OP_ED_OUT_pCp_L: // 0x69
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s7_reg_L);

                        break;
                    }

                    // ADC HL,HL
                    case SPEC_HEX_OP_ED_ADC_HL_HL: // 0x6A
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_ADC(s6_reg_H, s7_reg_L, s6_reg_H, s7_reg_L, s1_reg_F);

                        break;
                    }

                    // LD HL,(HHLL)
                    case SPEC_HEX_OP_ED_LD_HL_pHHLLp: // 0x6B
                    {
                        u16 sp9A; // 0x92 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        sp9A = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;
                        s7_reg_L = ptr_spectrum_roms[sp9A + 0];
                        s6_reg_H = ptr_spectrum_roms[sp9A + 1];

                        break;
                    }

                    // 6C
                    case SPEC_HEX_OP_ED_6C: // 0x6C
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // 6D
                    case SPEC_HEX_OP_ED_6D: // 0x6D
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(0x6);

                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // 6E
                    case SPEC_HEX_OP_ED_6E: // 0x6E
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        
                        sp29B_IM = 1;

                        break;
                    }

                    // RLD
                    case SPEC_HEX_OP_ED_RLD: // 0x6F
                    {
                        u8 sp99;
                        u8 sp98;

                        sp28C_clock += SPEC_CPU_CYCLES(0x5);

                        sp99 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        sp98 = (s0_reg_A & 0xF) | (sp99 << 4);
                        s0_reg_A = ((s0_reg_A & 0xF0) | ((s32) sp99 >> 4));

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), sp98);

                        s1_reg_F = (ptr_pc_keyboard_table_alloc[s0_reg_A]
                            | ((s1_reg_F & 1)
                            | (s0_reg_A & 0xA8)
                            | ((!s0_reg_A) << 6))
                        );

                        break;
                    }

                    // IN F,(C)
                    case SPEC_HEX_OP_ED_IN_F_pCp: // 0x70
                    {
                        u8 sp97;

                        sp28C_clock += SPEC_CPU_CYCLES(8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, sp97, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),F
                    case SPEC_HEX_OP_ED_OUT_pCp_F: // 0x71
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, 0U);

                        break;
                    }

                    // SBC HL,SP
                    case SPEC_HEX_OP_ED_SBC_HL_SP: // 0x72
                    {
                        u16 sp92;
                        struct reg16_2 sp8C;

                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_SBC(sp92, sp8C, s6_reg_H, s7_reg_L, 0, sp292_SP, s1_reg_F);

                        break;
                    }

                    // LD (HHLL),SP
                    case SPEC_HEX_OP_ED_LD_pHHLLp_SP: // 0x73
                    {
                        u16 sp8A;

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        sp8A = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;

                        SPEC_M_MEM_WRITE(sp8A, sp292_SP);

                        SPEC_M_MEM_WRITE(sp8A + 1, (s32) sp292_SP >> 8);

                        break;
                    }

                    // 74
                    case SPEC_HEX_OP_ED_74: // 0x74
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);
                        
                        s0_reg_A = -(s32) s0_reg_A;
                        s1_reg_F = ((s0_reg_A & 0xA8) | ((!s0_reg_A) << 6) | (((s0_reg_A & 0xF) > 0) << 4) 
                            | ((s0_reg_A == 0x80) << 2) | 2 | ((s32) s0_reg_A > 0));

                        break;
                    }

                    // 75
                    case SPEC_HEX_OP_ED_75: // 0x75
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(0x6);
                        
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // 76
                    case SPEC_HEX_OP_ED_76: // 0x76
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        sp29B_IM = 2;

                        break;
                    }

                    // no 0x77

                    // IN A,(C)
                    case SPEC_HEX_OP_ED_IN_A_pCp: // 0x78
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x8);

                        SPEC_M_ED_IN(s2_reg_B, s3_reg_C, s0_reg_A, sp28C_clock, s1_reg_F);

                        break;
                    }

                    // OUT (C),A
                    case SPEC_HEX_OP_ED_OUT_pCp_A: // 0x79
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(8);
                        
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, s0_reg_A);

                        break;
                    }

                    // ADC HL,SP
                    case SPEC_HEX_OP_ED_ADC_HL_SP: // 0x7A
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0xb);

                        SPEC_M_ED_ADC(s6_reg_H, s7_reg_L, 0, sp292_SP, s1_reg_F);

                        break;
                    }

                    // LD SP,(HHLL)
                    case SPEC_HEX_OP_ED_LD_SP_pHHLLp: // 0x7B
                    {
                        u16 sp7E; // 0x76 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0x10);
                        
                        sp7E = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                        sp298_PC += 2;
                        sp292_SP = SPEC_MK_16(ptr_spectrum_roms[sp7E + 1], ptr_spectrum_roms[sp7E]);

                        break;
                    }

                    // OP_7C
                    case SPEC_HEX_OP_ED_OP_7C: // 0x7C
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(4);

                        SPEC_M_NEG(s0_reg_A, s1_reg_F);

                        break;
                    }

                    // OP_7D
                    case SPEC_HEX_OP_ED_OP_7D: // 0x7D
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);

                        if(1);
                        sp28C_clock += SPEC_CPU_CYCLES(0x6);
                        
                        sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                        sp292_SP += 2;

                        break;
                    }

                    // OP_7E
                    case SPEC_HEX_OP_ED_OP_7E: // 0x7E
                    {
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        
                        sp29B_IM = 3;

                        break;
                    }

                    // LDI
                    case SPEC_HEX_OP_ED_LDI: // 0xA0
                    {
                        u8 sp7D;

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);

                        sp7D = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s4_reg_D, s5_reg_E), sp7D);

                        s7_reg_L = (s7_reg_L + 1);
                        if (s7_reg_L == 0)
                        {
                            s6_reg_H++;
                        }

                        s5_reg_E++;
                        if (s5_reg_E == 0)
                        {
                            s4_reg_D++;
                        }

                        if (s3_reg_C-- == 0)
                        {
                            s2_reg_B--;
                        }

                        s1_reg_F = ((s1_reg_F & 0xC1)
                            | (sp7D & 0x28)
                            | (((s2_reg_B | s3_reg_C) > 0) << 2)
                        );

                        break;
                    }

                    // CPI
                    case SPEC_HEX_OP_ED_CPI: // 0xA1
                    {
                        u8 sp7C;
                        u16 sp7A;
                        u8 sp79;

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);

                        sp7C = s1_reg_F & 1;
                        sp79 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        
                        sp7A = (s0_reg_A - sp79) & 0x1FF;  \
                        s1_reg_F = \
                            (sp7A & (SPEC_FLAG_SIGN | SPEC_FLAG_UNUSED_5 | SPEC_FLAG_UNUSED_3)) \
                            | (sp7A >> 8) \
                            | (((s0_reg_A & 0xF) < (sp79 & 0xF)) << 4) \
                            | (((s0_reg_A ^ sp79) & 0x80 & (sp7A ^ s0_reg_A)) >> 5) \
                            | SPEC_FLAG_ADD_SUB \
                            | ((!(sp7A)) << 6) \
                        ;
                        
                        if (++s7_reg_L == 0) { s6_reg_H++; }
                        if (s3_reg_C-- == 0) { s2_reg_B--; }
                        
                        s1_reg_F = (s1_reg_F & 0xFA) \
                            | sp7C \
                            | (((s2_reg_B | s3_reg_C) > 0) << 2) \
                        ;

                        break;
                    }

                    // INI
                    case SPEC_HEX_OP_ED_INI: // 0xA2
                    {
                        u16 sp76;

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp76 = spectrum_input_handling(sp28C_clock, s2_reg_B, s3_reg_C);

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), sp76);

                        sp28C_clock += (s32) sp76 >> 8;
                        if (++s7_reg_L == 0)
                        {
                            s6_reg_H++;
                        }

                        s2_reg_B--;
                        s1_reg_F = (((ptr_pc_keyboard_table_alloc[s2_reg_B] ^ s3_reg_C) & 4)
                            | (s2_reg_B & 0xA8
                            | ((s2_reg_B > 0) << 6)
                            | 2)
                        );

                        break;
                    }

                    // OTI
                    case SPEC_HEX_OP_ED_OTI: // 0xA3
                    {
                        u8 sp75;

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp75 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, sp75);
                        s7_reg_L = (s7_reg_L + 1);

                        if (s7_reg_L == 0)
                        {
                            s6_reg_H++;
                        }

                        s2_reg_B--;
                        s1_reg_F = ((s1_reg_F & 1)
                            | 0x12
                            | (s2_reg_B & 0xA8)
                            | ((s2_reg_B == 0) << 6)
                        );

                        break;
                    }

                    // LDD
                    case SPEC_HEX_OP_ED_LDD: // 0xA8
                    {
                        u8 sp74;

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp74 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s4_reg_D, s5_reg_E), sp74);

                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }

                        if (s5_reg_E-- == 0)
                        {
                            s4_reg_D--;
                        }

                        if (s3_reg_C-- == 0)
                        {
                            s2_reg_B--;
                        }

                        s1_reg_F = ((s1_reg_F & 0xC1)
                            | (sp74 & 0x28)
                            | (((s2_reg_B | s3_reg_C) > 0) << 2)
                        );

                        break;
                    }

                    // CPD
                    case SPEC_HEX_OP_ED_CPD: // 0xA9
                    {
                        u8 sp73; // 0x6b ( -8)
                        u16 sp70; // 0x68 ( -8)
                        u8 sp6F; // 0x67 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp73 = s1_reg_F & 1;
                        sp6F = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        sp70 = (s0_reg_A - sp6F) & 0x1FF;  \
                        s1_reg_F = \
                            (sp70 & (SPEC_FLAG_SIGN | SPEC_FLAG_UNUSED_5 | SPEC_FLAG_UNUSED_3)) \
                            | (sp70 >> 8) \
                            | (((s0_reg_A & 0xF) < (sp6F & 0xF)) << 4) \
                            | (((s0_reg_A ^ sp6F) & 0x80 & (sp70 ^ s0_reg_A)) >> 5) \
                            | SPEC_FLAG_ADD_SUB \
                            | ((!(sp70)) << 6) \
                        ;
                        
                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }
                        
                        if (s3_reg_C-- == 0)
                        {
                            s2_reg_B--;
                        }
                        
                        s1_reg_F = (s1_reg_F & 0xFA)
                            | sp73 \
                            | (((s2_reg_B | s3_reg_C) > 0) << 2) \
                        ;

                        break;
                    }

                    // IND
                    case SPEC_HEX_OP_ED_IND: // 0xAA
                    {
                        u16 sp6C; // 0x64 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp6C = spectrum_input_handling(sp28C_clock, s2_reg_B, s3_reg_C);

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), sp6C);

                        sp28C_clock += SPEC_CPU_CYCLES(sp6C >> 8);
                        
                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }

                        s2_reg_B--;
                        s1_reg_F = (((ptr_pc_keyboard_table_alloc[(s2_reg_B)] ^ s3_reg_C ^ 4) & 4)
                            | ((s2_reg_B & 0xa8)
                            | (((s2_reg_B) > 0) << 6)
                            | 2));

                        break;
                    }

                    // OTD
                    case SPEC_HEX_OP_ED_OTD: // 0xAB
