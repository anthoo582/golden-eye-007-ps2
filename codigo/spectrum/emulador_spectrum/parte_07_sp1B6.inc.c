            {
                u16 sp1B6;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp1B6 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp1B6 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_ADC(s0_reg_A, ptr_spectrum_roms[sp1B6], s1_reg_F);

                break;
            }

            // ADC A, A
            /***
            * The contents of A and the C flag are added to the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 7; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADC_A_A: // 0x8F
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_ADC(s0_reg_A, s0_reg_A, s1_reg_F);

                break;
            }

            // SUB A, B
            /***
            * The contents of B are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_B: // 0x90
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, s2_reg_B, s1_reg_F);

                break;
            }

            // SUB A, C
            /***
            * The contents of C are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_C: // 0x91
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, s3_reg_C, s1_reg_F);

                break;
            }

            // SUB A, D
            /***
            * The contents of D are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_D: // 0x92
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, s4_reg_D, s1_reg_F);

                break;
            }

            // SUB A, E
            /***
            * The contents of E are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_E: // 0x93
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, s5_reg_E, s1_reg_F);

                break;
            }

            // SUB A, H
            /***
            * The contents of H are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_H: // 0x94
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, SPEC_XM_GET_INDEX_HI(), s1_reg_F);

                break;
            }

            // SUB A, L
            /***
            * The contents of L are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_L: // 0x95
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, SPEC_XM_GET_INDEX_LO(), s1_reg_F);

                break;
            }

            // SUB A, (HL)
            /***
            * The byte at the memory address specified by the contents of HL
            * is subtracted from the contents of A, and the
            * result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_pHLp: // 0x96
            {
                u16 sp194;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp194 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp194 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }
                
                SPEC_M_SUB(s0_reg_A, ptr_spectrum_roms[sp194], s1_reg_F);

                break;
            }

            // SUB A, A
            /***
            * The contents of A are subtracted from the contents of A, and the result is
            * stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SUB_A_A: // 0x97
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SUB(s0_reg_A, s0_reg_A, s1_reg_F);

                break;
            }

            // SBC A, B
            /***
            * The contents of B and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_B: // 0x98
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, s2_reg_B, s1_reg_F);

                break;
            }

            // SBC A, C
            /***
            * The contents of C and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_C: // 0x99
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, s3_reg_C, s1_reg_F);
                
                break;
            }

            // SBC A, D
            /***
            * The contents of D and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_D: // 0x9A
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, s4_reg_D, s1_reg_F);

                break;
            }

            // SBC A, E
            /***
            * The contents of E and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_E: // 0x9B
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, s5_reg_E, s1_reg_F);

                break;
            }

            // SBC A, H
            /***
            * The contents of H and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_H: // 0x9C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, SPEC_XM_GET_INDEX_HI(), s1_reg_F);

                break;
            }

            // SBC A, L
            /***
            * The contents of L and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_L: // 0x9D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB_ALIGN32(s0_reg_A, SPEC_XM_GET_INDEX_LO(), s1_reg_F);

                break;
            }

            // SBC A, (HL)
            /***
            * The byte at the memory address specified by the contents of HL
            * and the C flag is subtracted from the contents of A, and the
            * result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_pHLp: // 0x9E
            {
                u16 sp172;
                u16 sp170;
                u8 sp16F;

                sp28C_clock += SPEC_CPU_CYCLES(7);
                
                if (sp287_index_mode == 0)
                {
                    sp172 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp172 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_SCB(sp16F, sp170, s0_reg_A, ptr_spectrum_roms[sp172], s1_reg_F); 

                break;
            }

            // SBC A, A
            /***
            * The contents of A and the C flag are subtracted from the contents of A,
            * and the result is stored in A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_SBC_A_A: // 0x9F
            {
                u16 sp16C;
                u8 sp16B;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_SCB(sp16B, sp16C, s0_reg_A, s0_reg_A, s1_reg_F);

                break;
            }

            // AND B
            /***
            * A logical AND operation is performed between B and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_B: // 0xA0
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                s0_reg_A &= s2_reg_B;
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND C
            /***
            * A logical AND operation is performed between C and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_C: // 0xA1
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A &= s3_reg_C;
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND D
            /***
            * A logical AND operation is performed between D and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_D: // 0xA2
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A &= s4_reg_D;
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND E
            /***
            * A logical AND operation is performed between E and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_E: // 0xA3
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A &= s5_reg_E;
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND H
            /***
            * A logical AND operation is performed between H and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_H: // 0xA4
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A &= SPEC_XM_GET_INDEX_HI();
                
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND L
            /***
            * A logical AND operation is performed between L and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_L: // 0xA5
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A &= SPEC_XM_GET_INDEX_LO();
                
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND (HL)
            /***
            * A logical AND operation is performed between the byte at the
            * memory address specified by the contents of HL and the byte
            * contained in A; the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_pHLp: // 0xA6
            {
                u16 sp168;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp168 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp168 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                s0_reg_A &= ptr_spectrum_roms[sp168];
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // AND A
            /***
            * A logical AND operation is performed between A and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_AND_A: // 0xA7
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                s0_reg_A = s0_reg_A & s0_reg_A;
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6)
                    | 0x10);

                break;
            }

            // XOR B
            /***
            * A logical XOR operation is performed between B and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_B: // 0xA8
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, s2_reg_B, ptr_pc_keyboard_table_alloc, s1_reg_F);
                
                break;
            }

            // XOR C
            /***
            * A logical XOR operation is performed between C and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_C: // 0xA9
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, s3_reg_C, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // XOR D
            /***
            * A logical XOR operation is performed between D and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_D: // 0xAA
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, s4_reg_D, ptr_pc_keyboard_table_alloc, s1_reg_F);               

                break;
            }

            // XOR E
            /***
            * A logical XOR operation is performed between E and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_E: // 0xAB
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, s5_reg_E, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // XOR H
            /***
            * A logical XOR operation is performed between H and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_H: // 0xAC
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, SPEC_XM_GET_INDEX_HI(), ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // XOR L
            /***
            * A logical XOR operation is performed between L and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_L: // 0xAD
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, SPEC_XM_GET_INDEX_LO(), ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // XOR (HL)
            /***
            * A logical XOR operation is performed between the byte at the
            * memory address specified by the contents of HL and the byte
            * contained in A; the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_pHLp: // 0xAE
            {
                u16 sp166;
                
                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp166 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp166 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_XOR(s0_reg_A, ptr_spectrum_roms[sp166], ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // XOR A
            /***
            * A logical XOR operation is performed between A and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_XOR_A: // 0xAF
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_XOR(s0_reg_A, s0_reg_A, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR B
            /***
            * A logical OR operation is performed between B and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_B: // 0xB0
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, s2_reg_B, ptr_pc_keyboard_table_alloc, s1_reg_F);
                
                break;
            }

            // OR C
            /***
            * A logical OR operation is performed between C and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_C: // 0xB1
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, s3_reg_C, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR D
            /***
            * A logical OR operation is performed between D and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_D: // 0xB2
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, s4_reg_D, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR E
            /***
            * A logical OR operation is performed between E and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_E: // 0xB3
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, s5_reg_E, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR H
            /***
            * A logical OR operation is performed between H and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_H: // 0xB4
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, SPEC_XM_GET_INDEX_HI(), ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR L
            /***
            * A logical OR operation is performed between L and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_L: // 0xB5
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, SPEC_XM_GET_INDEX_LO(), ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR (HL)
            /***
            * A logical OR operation is performed between the byte at the
            * memory address specified by the contents of HL and the byte
            * contained in A; the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_pHLp: // 0xB6
            {
                u16 sp164;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp164 = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp164 = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_OR(s0_reg_A, ptr_spectrum_roms[sp164], ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // OR A
            /***
            * A logical OR operation is performed between A and the byte contained in A;
            * the result is stored in the Accumulator.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is reset.
            * P/V is reset if overflow; otherwise, it is reset.
            * N is reset.
            * C is reset.
            */
            case SPEC_HEX_OP_OR_A: // 0xB7
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_OR(s0_reg_A, s0_reg_A, ptr_pc_keyboard_table_alloc, s1_reg_F);

                break;
            }

            // CP B
            /***
            * The contents of B are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_B: // 0xB8
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, s2_reg_B, s1_reg_F);

                break;
            }

            // CP C
            /***
            * The contents of C are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_C: // 0xB9
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                SPEC_M_COMPARE(s0_reg_A, s3_reg_C, s1_reg_F);

                break;
            }
