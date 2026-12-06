            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = s2_reg_B;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF) | (s2_reg_B << 8);
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF) | (s2_reg_B << 8);
                }

                break;
            }

            // LD H, C
            /***
            * The contents of C are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_C: // 0x61
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = s3_reg_C;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF) | (s3_reg_C << 8);
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF) | (s3_reg_C << 8);
                }

                break;
            }

            // LD H, D
            /***
            * The contents of D are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_D: // 0x62
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = s4_reg_D;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF) | (s4_reg_D << 8);
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF) | (s4_reg_D << 8);
                }

                break;
            }

            // LD H, E
            /***
            * The contents of E are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_E: // 0x63
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = s5_reg_E;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF) | (s5_reg_E << 8);
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF) | (s5_reg_E << 8);
                }

                break;
            }

            // LD H, H
            /***
            *
            */
            case SPEC_HEX_OP_LD_H_H: // 0x64
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD H, L
            /***
            * The contents of L are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_L: // 0x65
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                // crime against humanity here
                (sp287_index_mode == 0)
                    ? (s6_reg_H = SPEC_XM_GET_INDEX_LO())
                    : (
                    (sp287_index_mode == 1)
                        ? (sp296_IX = (SPEC_XM_GET_INDEX_LO() << 8) | (sp296_IX & 0xFF))
                        : (sp294_IY = (SPEC_XM_GET_INDEX_LO() << 8) | (sp294_IY & 0xFF)));

                break;
            }

            // LD H, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_pHLp: // 0x66
            {
                u16 sp204;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp204 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp204 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s6_reg_H = ptr_spectrum_roms[sp204];

                break;
            }

            // LD H, A
            /***
            * The contents of A are loaded to H.
            */
            case SPEC_HEX_OP_LD_H_A: // 0x67
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = s0_reg_A;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF) | (s0_reg_A << 8);
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF) | (s0_reg_A << 8);
                }

                break;
            }

            // LD L, B
            /***
            * The contents of B are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_B: // 0x68
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = s2_reg_B;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF00) | s2_reg_B;
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF00) | s2_reg_B;
                }

                break;
            }

            // LD L, C
            /***
            * The contents of C are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_C: // 0x69
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = s3_reg_C;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF00) | s3_reg_C;
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF00) | s3_reg_C;
                }

                break;
            }

            // LD L, D
            /***
            * The contents of D are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_D: // 0x6A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = s4_reg_D;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF00) | s4_reg_D;
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF00) | s4_reg_D;
                }

                break;
            }

            // LD L, E
            /***
            * The contents of E are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_E: // 0x6B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                
                if (sp287_index_mode == 0)
                {
                    s7_reg_L = s5_reg_E;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF00) | s5_reg_E;
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF00) | s5_reg_E;
                }

                break;
            }

            // LD L, H
            /***
            * The contents of H are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_H: // 0x6C
            {

                sp28C_clock += SPEC_CPU_CYCLES(4);

                // crime against humanity here
                (sp287_index_mode == 0)
                    ? (s7_reg_L = SPEC_XM_GET_INDEX_HI())
                    : (
                    (sp287_index_mode == 1)
                        ? (sp296_IX = SPEC_XM_GET_INDEX_HI() | (sp296_IX & 0xFF00))
                        : (sp294_IY = SPEC_XM_GET_INDEX_HI() | (sp294_IY & 0xFF00)));

                break;
            }

            // LD L, L
            /***
            *
            */
            case SPEC_HEX_OP_LD_L_L: // 0x6D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // LD L, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_pHLp: // 0x6E
            {
                u16 sp202;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp202 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp202 = SPEC_XM_GET_INDEX_R() + (s8)ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s7_reg_L = ptr_spectrum_roms[sp202];

                break;
            }

            // LD L, A
            /***
            * The contents of A are loaded to L.
            */
            case SPEC_HEX_OP_LD_L_A: // 0x6F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = s0_reg_A;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (sp296_IX & 0xFF00) | s0_reg_A;
                }
                else
                {
                    sp294_IY = (sp294_IY & 0xFF00) | s0_reg_A;
                }

                break;
            }

            // LD (HL), B
            /***
            * The contents of B are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_B: // 0x70
            {
                u16 sp200;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp200 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp200 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp200, s2_reg_B);

                break;
            }

            // LD (HL), C
            /***
            * The contents of C are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_C: // 0x71
            {
                u16 sp1FE;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1FE = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1FE = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1FE, s3_reg_C);

                break;
            }

            // LD (HL), D
            /***
            * The contents of D are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_D: // 0x72
            {
                u16 sp1FC;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1FC = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1FC = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1FC, s4_reg_D);

                break;
            }

            // LD (HL), E
            /***
            * The contents of E are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_E: // 0x73
            {
                u16 sp1FA;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1FA = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1FA = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1FA, s5_reg_E);

                break;
            }

            // LD (HL), H
            /***
            * The contents of H are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_H: // 0x74
            {
                u16 sp1F8;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1F8 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1F8 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1F8, s6_reg_H);

                break;
            }

            // LD (HL), L
            /***
            * The contents of L are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_L: // 0x75
            {
                u16 sp1F6;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1F6 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1F6 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1F6, s7_reg_L);

                break;
            }

            // HALT
            /***
            * The HALT instruction suspends CPU operation until a subsequent
            * interrupt or reset is received.While in the HALT state,
            * the processor executes NOPs to maintain memory refresh logic.
            */
            case SPEC_HEX_OP_HALT: // 0x76
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp28C_clock < sp280_unk_clock)
                {
                    sp28C_clock += (((sp280_unk_clock - sp28C_clock) + 3) & ~3);
                }

                sp298_PC -= 1;

                break;
            }

            // LD (HL), A
            /***
            * The contents of A are loaded to the memory location specified
            * by the contents of HL.
            */
            case SPEC_HEX_OP_LD_pHLp_A: // 0x77
            {
                u16 sp1F4;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1F4 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1F4 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_MEM_WRITE(sp1F4, s0_reg_A);

                break;
            }

            // LD A, B
            /***
            * The contents of B are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_B: // 0x78
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = s2_reg_B;

                break;
            }

            // LD A, C
            /***
            * The contents of C are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_C: // 0x79
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = s3_reg_C;

                break;
            }

            // LD A, D
            /***
            * The contents of D are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_D: // 0x7A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = s4_reg_D;

                break;
            }

            // LD A, E
            /***
            * The contents of E are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_E: // 0x7B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = s5_reg_E;

                break;
            }

            // LD A, H
            /***
            * The contents of H are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_H: // 0x7C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = SPEC_XM_GET_INDEX_HI();

                break;
            }

            // LD A, L
            /***
            * The contents of L are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_L: // 0x7D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = SPEC_XM_GET_INDEX_LO();

                break;
            }

            // LD A, (HL)
            /***
            * The 8-bit contents of memory location (HL) are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_pHLp: // 0x7E
            {
                u16 sp1F2;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1F2 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1F2 = SPEC_XM_GET_INDEX_R() +  (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s0_reg_A = ptr_spectrum_roms[sp1F2];

                break;
            }

            // LD A, A
            /***
            *
            */
            case SPEC_HEX_OP_LD_A_A: // 0x7F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                break;
            }

            // ADD A, B
            /***
            * The contents of B are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_B: // 0x80
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, s2_reg_B, s1_reg_F);

                break;
            }

            // ADD A, C
            /***
            * The contents of C are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_C: // 0x81
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, s3_reg_C, s1_reg_F);

                break;
            }

            // ADD A, D
            /***
            * The contents of D are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_D: // 0x82
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, s4_reg_D, s1_reg_F);

                break;
            }

            // ADD A, E
            /***
            * The contents of E are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_E: // 0x83
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, s5_reg_E, s1_reg_F);

                break;
            }

            // ADD A, H
            /***
            * The contents of H are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_H: // 0x84
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, SPEC_XM_GET_INDEX_HI(), s1_reg_F);

                break;
            }

            // ADD A, L
            /***
            * The contents of L are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_L: // 0x85
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, SPEC_XM_GET_INDEX_LO(), s1_reg_F);

                break;
            }

            // ADD A, (HL)
            /***
            * The byte at the memory address specified by the contents of HL
            * is added to the contents of A, and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_pHLp: // 0x86
            {
                u16 sp1D8;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1D8 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1D8 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_ADD(s0_reg_A, ptr_spectrum_roms[sp1D8], s1_reg_F);

                break;
            }

            // ADD A, A
            /***
            * The contents of A are added to the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_A_A: // 0x87
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADD(s0_reg_A, s0_reg_A, s1_reg_F);

                break;
            }

            // ADC A, B
            /***
            * The contents of B and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_B: // 0x88
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                SPEC_M_ADC(s0_reg_A, s2_reg_B, s1_reg_F);

                break;
            }

            // ADC A, C
            /***
            * The contents of C and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_C: // 0x89
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, s3_reg_C, s1_reg_F);

                break;
            }

            // ADC A, D
            /***
            * The contents of D and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_D: // 0x8A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, s4_reg_D, s1_reg_F);

                break;
            }

            // ADC A, E
            /***
            * The contents of E and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_E: // 0x8B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, s5_reg_E, s1_reg_F);

                break;
            }

            // ADC A, H
            /***
            * The contents of H and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_H: // 0x8C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, SPEC_XM_GET_INDEX_HI(), s1_reg_F);
                
                break;
            }

            // ADC A, L
            /***
            * The contents of L and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_L: // 0x8D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, SPEC_XM_GET_INDEX_LO(), s1_reg_F);

                break;
            }

            // ADC A, (HL)
            /***
            * The byte at the memory address specified by the contents of HL
            * and the C flag is added to the contents of A, and the
            * result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_pHLp: // 0x8E
