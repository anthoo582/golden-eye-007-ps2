            {
                u16 sp22E;

                sp28C_clock += SPEC_CPU_CYCLES(0x10);

                sp22E = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                sp298_PC += 2;
                
                if (sp287_index_mode == 0)
                {
                    s7_reg_L = ptr_spectrum_roms[sp22E + 0];
                    s6_reg_H = ptr_spectrum_roms[sp22E + 1];
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = SPEC_MK_16(ptr_spectrum_roms[sp22E + 1], ptr_spectrum_roms[sp22E]);
                }
                else
                {
                    sp294_IY = SPEC_MK_16(ptr_spectrum_roms[sp22E + 1], ptr_spectrum_roms[sp22E]);
                }

                break;
            }

            // DEC HL
            /***
            * The contents of register pair HL are decremented.
            */
            case SPEC_HEX_OP_DEC_HL: // 0x2B
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                if (sp287_index_mode == 0)
                {
                    if (s7_reg_L-- == 0)
                    {
                        s6_reg_H--;
                    }
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX -= 1;
                }
                else
                {
                    sp294_IY -= 1;
                }

                break;
            }

            // INC L
            /***
            * Register L is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_L: // 0x2C
            {
                u8 sp22D;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_INC(s7_reg_L, s1_reg_F);
                }
                else
                {
                    sp22D = SPEC_XM_GET_INDEX_R();

                    SPEC_M_INC(sp22D, s1_reg_F);

                    if (sp287_index_mode == 1)
                    {
                        sp296_IX = SPEC_MK_16c(sp296_IX, sp22D);
                    }
                    else
                    {
                        sp294_IY = SPEC_MK_16c(sp294_IY, sp22D);
                    }
                }

                break;
            }

            // DEC L
            /***
            * Register L is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_L: // 0x2D
            {
                u8 sp22C;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_DEC(s7_reg_L, s1_reg_F);
                }
                else
                {
                    sp22C = SPEC_XM_GET_INDEX_R();

                    SPEC_M_DEC(sp22C, s1_reg_F);

                    if (sp287_index_mode == 1)
                    {
                        sp296_IX = SPEC_MK_16c(sp296_IX, sp22C);
                    }
                    else
                    {
                        sp294_IY = SPEC_MK_16c(sp294_IY, sp22C);
                    }
                }

                break;
            }

            // LD L, NN
            /***
            * The 8-bit integer N is loaded to H.
            */
            case SPEC_HEX_OP_LD_L_NN: // 0x2E
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = ptr_spectrum_roms[sp298_PC];
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = ptr_spectrum_roms[sp298_PC] | (sp296_IX & 0xFF00);
                }
                else
                {
                    sp294_IY = ptr_spectrum_roms[sp298_PC] | (sp294_IY & 0xFF00);
                }

                sp298_PC += 1;

                break;
            }

            // CPL
            /***
            * The contents of A are inverted (one's complement).
            * S, Z, P/V, C are not affected.
            * H and N are set.
            */
            case SPEC_HEX_OP_CPL: // 0x2F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = ~s0_reg_A;
                s1_reg_F = (s1_reg_F & 0xC5) | (s0_reg_A & 0x28) | 0x12;

                break;
            }

            // JR NC, NN
            /***
            * This instruction provides for conditional branching to
            * other segments of a program depending on the results of a test
            * (C flag is not set). If the test evaluates to *true*, the value of displacement
            * E is added to PC and the next instruction is fetched from the
            * location designated by the new contents of the PC. The jump is
            * measured from the address of the instruction op code and contains
            * a range of –126 to +129 bytes. The assembler automatically adjusts
            * for the twice incremented PC.
            */
            case SPEC_HEX_OP_JR_NC_NN: // 0x30
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (s1_reg_F & 1)
                {
                    sp298_PC += 1;
                }
                else
                {
                    s32 sp228 = (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC += sp228 + 1;
                    sp28C_clock += SPEC_CPU_CYCLES(5);
                }

                break;
            }

            // LD SP, HHLL
            /***
            * The 16-bit integer value is loaded to the SP register pair.
            */
            case SPEC_HEX_OP_LD_SP_HHLL: // 0x31
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                sp292_SP = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                sp298_PC += 2;

                break;
            }

            // LD (HHLL), A
            /***
            * The contents of A are loaded to the memory address specified by
            * the operand NN
            */
            case SPEC_HEX_OP_LD_pHHLLp_A: // 0x32
            {
                u16 sp226;

                sp28C_clock += SPEC_CPU_CYCLES(0xd);

                sp226 = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                sp298_PC += 2;

                SPEC_M_MEM_WRITE(sp226, s0_reg_A);
                
                break;
            }

            // INC SP
            /***
            * The contents of register pair SP are incremented.
            */
            case SPEC_HEX_OP_INC_SP: // 0x33
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                sp292_SP += 1;

                break;
            }

            // INC (HL)
            /***
            * The byte contained in the address specified by the contents HL
            * is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if (HL) was 0x7F before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_pHLp: // 0x34
            {
                u16 sp224;
                u8 sp223;

                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    sp224 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp224 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                sp223 = ptr_spectrum_roms[sp224];
                
                SPEC_M_INC(sp223, s1_reg_F);

                SPEC_M_MEM_WRITE(sp224, sp223);

                break;
            }

            // DEC (HL)
            /***
            * The byte contained in the address specified by the contents HL
            * is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if (HL) was 0x80 before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_pHLp: // 0x35
            {
                u16 sp220;
                u8 sp21F;

                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    sp220 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp220 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_DEC_FROM_MEM(sp21F, ptr_spectrum_roms[sp220], s1_reg_F);

                SPEC_M_MEM_WRITE(sp220, sp21F);

                break;
            }

            // LD (HL), NN
            /***
            * The N 8-bit value is loaded to the memory address specified by HL.
            */
            case SPEC_HEX_OP_LD_pHLp_NN: // 0x36
            {
                u16 sp21C;

                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (sp287_index_mode == 0)
                {
                    sp21C = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(5);
                    
                    sp21C = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp21C, ptr_spectrum_roms[sp298_PC]);

                sp298_PC += 1;

                break;
            }

            // SCF
            /***
            * The Carry flag in F is set.
            * Other flags are not affected.
            */
            case SPEC_HEX_OP_SCF: // 0x37
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                s1_reg_F = ((s1_reg_F & 0xC4) | 1 | (s0_reg_A & 0x28));

                break;
            }

            // JR C, NN
            /***
            * This instruction provides for conditional branching to
            * other segments of a program depending on the results of a test
            * (C flag is set). If the test evaluates to *true*, the value of displacement
            * E is added to PC and the next instruction is fetched from the
            * location designated by the new contents of the PC. The jump is
            * measured from the address of the instruction op code and contains
            * a range of –126 to +129 bytes. The assembler automatically adjusts
            * for the twice incremented PC.
            */
            case SPEC_HEX_OP_JR_C_NN: // 0x38
            {
                s32 sp218;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (s1_reg_F & 1)
                {
                    sp218 = (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC += sp218 + 1;
                    
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(5);
                }
                else
                {
                    sp298_PC++;
                }

                break;
            }

            // ADD HL, SP
            /***
            * The contents of SP are added to the contents of HL and
            * the result is stored in HL.
            * S, Z, P/V are not affected.
            * H is set if carry from bit 11; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 15; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_HL_SP: // 0x39
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_ED_ADD_16_b_ALIGN32(s6_reg_H, s7_reg_L, (s32)sp292_SP >> 8, (sp292_SP & 0xff), s1_reg_F);
                }
                else
                {
                    SPEC_M_ED_ADD_16_INDEXED((s32) sp292_SP >> 8, (sp292_SP & 0xff), s1_reg_F);
                }

                break;
            }

            // LD A, (HHLL)
            /***
            * The contents of the memory location specified by the operands
            * NN are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_pHHLLp: // 0x3A
            {
                u16 sp20E;

                sp28C_clock += SPEC_CPU_CYCLES(0xd);

                sp20E = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                sp298_PC += 2;
                s0_reg_A = ptr_spectrum_roms[sp20E];

                break;
            }

            // DEC SP
            /***
            * The contents of register pair SP are decremented.
            */
            case SPEC_HEX_OP_DEC_SP: // 0x3B
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                sp292_SP -= 1;

                break;
            }

            // INC A
            /***
            * Register A is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_A: // 0x3C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_INC(s0_reg_A, s1_reg_F);

                break;
            }

            // DEC A
            /***
            * Register A is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_A: // 0x3D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_DEC(s0_reg_A, s1_reg_F);

                break;
            }

            // LD A, NN
            /***
            * The 8-bit integer N is loaded to A.
            */
            case SPEC_HEX_OP_LD_A_NN: // 0x3E
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s0_reg_A = ptr_spectrum_roms[sp298_PC];
                sp298_PC += 1;

                break;
            }

            // CCF
            /***
            * The Carry flag in F is inverted.
            * Other flags are not affected.
            */
            case SPEC_HEX_OP_CCF: // 0x3F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s1_reg_F = ((s1_reg_F & 0xC4)
                    | ((s1_reg_F & 1) ^ 1)
                    | ((s1_reg_F & 1) << 4)
                    | (s0_reg_A & 0x28)
                );

                break;
            }

            // LD B, B
            /***
            *
            */
            case SPEC_HEX_OP_LD_B_B: // 0x40
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD B, C
            /***
            * The contents of C are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_C: // 0x41
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = s3_reg_C;

                break;
            }

            // LD B, D
            /***
            * The contents of D are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_D: // 0x42
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = s4_reg_D;

                break;
            }

            // LD B, E
            /***
            *  The contents of E are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_E: // 0x43
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = s5_reg_E;

                break;
            }

            // LD B, H
            /***
            * The contents of H are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_H: // 0x44
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = SPEC_XM_GET_INDEX_HI();

                break;
            }

            // LD B, L
            /***
            * The contents of L are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_L: // 0x45
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = SPEC_XM_GET_INDEX_LO();
                
                break;
            }

            // LD B, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_pHLp: // 0x46
            {
                u16 sp20C;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp20C = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);
                    
                    sp20C = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s2_reg_B = ptr_spectrum_roms[sp20C];

                break;
            }

            // LD B, A
            /***
            * The contents of A are loaded to B.
            */
            case SPEC_HEX_OP_LD_B_A: // 0x47
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = s0_reg_A;

                break;
            }

            // LD C, B
            /***
            * The contents of B are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_B: // 0x48
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = s2_reg_B;

                break;
            }

            // LD C, C
            /***
            *
            */
            case SPEC_HEX_OP_LD_C_C: // 0x49
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD C, D
            /***
            * The contents of D are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_D: // 0x4A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = s4_reg_D;

                break;
            }

            // LD C, E
            /***
            * The contents of E are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_E: // 0x4B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = s5_reg_E;

                break;
            }

            // LD C, H
            /***
            * The contents of H are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_H: // 0x4C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = SPEC_XM_GET_INDEX_HI();

                break;
            }

            // LD C, L
            /***
            * The contents of L are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_L: // 0x4D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = SPEC_XM_GET_INDEX_LO();

                break;
            }

            // LD C, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_pHLp: // 0x4E
            {
                u16 sp20A;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp20A = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp20A = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s3_reg_C = ptr_spectrum_roms[sp20A];

                break;
            }

            // LD C, A
            /***
            * The contents of A are loaded to C.
            */
            case SPEC_HEX_OP_LD_C_A: // 0x4F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s3_reg_C = s0_reg_A;

                break;
            }

            // LD D, B
            /***
            * The contents of B are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_B: // 0x50
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = s2_reg_B;

                break;
            }

            // LD D, C
            /***
            * The contents of C are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_C: // 0x51
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = s3_reg_C;

                break;
            }

            // LD D, D
            /***
            * 
            */
            case SPEC_HEX_OP_LD_D_D: // 0x52
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD D, E
            /***
            * The contents of E are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_E: // 0x53
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = s5_reg_E;

                break;
            }

            // LD D, H
            /***
            * The contents of H are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_H: // 0x54
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = SPEC_XM_GET_INDEX_HI();

                break;
            }

            // LD D, L
            /***
            * The contents of L are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_L: // 0x55
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = SPEC_XM_GET_INDEX_LO();

                break;
            }

            // LD D, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_pHLp: // 0x56
            {
                u16 sp208;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp208 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp208 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s4_reg_D = ptr_spectrum_roms[sp208];

                break;
            }

            // LD D, A
            /***
            * The contents of A are loaded to D.
            */
            case SPEC_HEX_OP_LD_D_A: // 0x57
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s4_reg_D = s0_reg_A;

                break;
            }

            // LD E, B
            /***
            * The contents of B are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_B: // 0x58
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = s2_reg_B;

                break;
            }

            // LD E, C
            /***
            * The contents of C are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_C: // 0x59
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = s3_reg_C;

                break;
            }

            // LD E, D
            /***
            * The contents of D are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_D: // 0x5A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = s4_reg_D;

                break;
            }

            // LD E, E
            /***
            *
            */
            case SPEC_HEX_OP_LD_E_E: // 0x5B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD E, H
            /***
            * The contents of H are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_H: // 0x5C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = SPEC_XM_GET_INDEX_HI();

                break;
            }

            // LD E, L
            /***
            * The contents of L are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_L: // 0x5D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = SPEC_XM_GET_INDEX_LO();

                break;
            }

            // LD E, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_pHLp: // 0x5E
            {
                u16 sp206;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp206 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp206 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s5_reg_E = ptr_spectrum_roms[sp206];

                break;
            }

            // LD E, A
            /***
            * The contents of A are loaded to E.
            */
            case SPEC_HEX_OP_LD_E_A: // 0x5F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s5_reg_E = s0_reg_A;

                break;
            }

            // LD H, B
            /***
            * The contents of B are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_B: // 0x60
