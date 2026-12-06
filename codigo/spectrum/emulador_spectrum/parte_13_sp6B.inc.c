                    {
                        u8 sp6B; // 0x63 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp6B = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, sp6B);

                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }

                        s2_reg_B--;
                        s1_reg_F = (s1_reg_F & 1)
                            | 0x12 
                            | ((s2_reg_B) & 0xA8)
                            | (((s2_reg_B == 0)) << 6) ; // don't use ! here

                        break;
                    }

                    // LDIR
                    case SPEC_HEX_OP_ED_LDIR: // 0xB0
                    {
                        u8 sp6A; // 0x62 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp6A = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s4_reg_D, s5_reg_E), sp6A);

                        s7_reg_L++;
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
                            | (sp6A & 0x28)
                            | (((s2_reg_B | s3_reg_C) > 0) << 2)
                        );

                        if ((s2_reg_B | s3_reg_C))
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // CPIR
                    case SPEC_HEX_OP_ED_CPIR: // 0xB1
                    {
                        u8 sp69; // 0x61 ( -8)
                        u16 sp66; // 0x5e ( -8)
                        u8 sp65; // 0x5d (-8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);

                        sp69 = s1_reg_F & 1;
                        sp65 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        
                        
                        sp66 = (s0_reg_A - sp65) & 0x1FF;  \
                        s1_reg_F = \
                            (sp66 & (SPEC_FLAG_SIGN | SPEC_FLAG_UNUSED_5 | SPEC_FLAG_UNUSED_3)) \
                            | (sp66 >> 8) \
                            | (((s0_reg_A & 0xF) < (sp65 & 0xF)) << 4) \
                            | (((s0_reg_A ^ sp65) & 0x80 & (sp66 ^ s0_reg_A)) >> 5) \
                            | SPEC_FLAG_ADD_SUB \
                            | ((!(sp66)) << 6) \
                        ;

                        if (++s7_reg_L == 0)
                        {
                            s6_reg_H++;
                        }
                        
                        if (s3_reg_C-- == 0)
                        {
                            s2_reg_B--;
                        }
                        
                        s1_reg_F = (s1_reg_F & 0xFA)
                            | sp69 \
                            | (((s2_reg_B | s3_reg_C) > 0) << 2) \
                        ;

                        if ((s1_reg_F & 0x44) == 4)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }


                        break;
                    }

                    // INIR
                    case SPEC_HEX_OP_ED_INIR: // 0xB2
                    {
                        u16 sp62; // 0x5a ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp62 = spectrum_input_handling(sp28C_clock, s2_reg_B, s3_reg_C);

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), sp62);

                        sp28C_clock += SPEC_CPU_CYCLES(sp62 >> 8);
                        
                        if (++s7_reg_L == 0)
                        {
                            s6_reg_H++;
                        }

                        s2_reg_B--;

                        s1_reg_F = (((ptr_pc_keyboard_table_alloc[s2_reg_B] ^ s3_reg_C) & 4)
                            | ((s2_reg_B & 0xA8)
                            | ((s2_reg_B > 0) << 6)
                            | 2)
                        );

                        if (s2_reg_B != 0)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // OTIR
                    case SPEC_HEX_OP_ED_OTIR: // 0xB3
                    {
                        u8 sp61; // 0x59 (-8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp61 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, sp61);

                        s7_reg_L++;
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

                        if (s2_reg_B != 0)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // LDDR
                    case SPEC_HEX_OP_ED_LDDR: // 0xB8
                    {
                        u8 sp60; // 0x58 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp60 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s4_reg_D, s5_reg_E), sp60);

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
                            | (sp60 & 0x28)
                            | (((s2_reg_B | s3_reg_C) > 0) << 2)
                        );

                        if ((s2_reg_B | s3_reg_C) != 0)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // CPDR
                    case SPEC_HEX_OP_ED_CPDR: // 0xB9
                    {
                        u8 sp5F; // 0x57 ( -8)
                        u16 sp5C; // 0x54 ( -8)
                        u8 sp5B; // 0x53 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);

                        sp5F = s1_reg_F & 1;
                        sp5B = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];

                        sp5C = (s0_reg_A - sp5B) & 0x1FF;  \
                        s1_reg_F = \
                            (sp5C & (SPEC_FLAG_SIGN | SPEC_FLAG_UNUSED_5 | SPEC_FLAG_UNUSED_3)) \
                            | (sp5C >> 8) \
                            | (((s0_reg_A & 0xF) < (sp5B & 0xF)) << 4) \
                            | (((s0_reg_A ^ sp5B) & 0x80 & (sp5C ^ s0_reg_A)) >> 5) \
                            | SPEC_FLAG_ADD_SUB \
                            | ((!(sp5C)) << 6) \
                        ;

                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }
                        
                        if (s3_reg_C-- == 0)
                        {
                            s2_reg_B--;
                        }
                        
                        s1_reg_F = (s1_reg_F & 0xFA) \
                            | sp5F \
                            | (((s2_reg_B | s3_reg_C) > 0) << 2) \
                        ;

                        if ((s1_reg_F & 0x44) == 4)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // INDR
                    case SPEC_HEX_OP_ED_INDR: // 0xBA
                    {
                        u16 sp58; // 0x50 ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp58 = spectrum_input_handling(sp28C_clock, s2_reg_B, s3_reg_C);

                        SPEC_M_MEM_WRITE(SPEC_MK_16(s6_reg_H, s7_reg_L), sp58);

                        sp28C_clock += (s32) sp58 >> 8;
                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }

                        s2_reg_B--;
                        s1_reg_F = (((ptr_pc_keyboard_table_alloc[s2_reg_B] ^ s3_reg_C ^ 4) & 4)
                            | ((s2_reg_B & 0xA8)
                            | ((s2_reg_B > 0) << 6)
                            | 2)
                        );

                        if (s2_reg_B != 0)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    // OTDR
                    case SPEC_HEX_OP_ED_OTDR: // 0xBB
                    {
                        u8 sp57; // --> 0x4f ( -8)

                        sp28C_clock += SPEC_CPU_CYCLES(0xc);
                        
                        sp57 = ptr_spectrum_roms[SPEC_MK_16(s6_reg_H, s7_reg_L)];
                        sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s2_reg_B, s3_reg_C, sp57);

                        if (s7_reg_L-- == 0)
                        {
                            s6_reg_H--;
                        }

                        s2_reg_B--;
                        s1_reg_F = ((s1_reg_F & 1)
                            | 0x12
                            | (s2_reg_B & 0xA8)
                            | ((s2_reg_B == 0) << 6)
                        );

                        if (s2_reg_B != 0)
                        {
                            sp298_PC -= 2; \
                            sp28C_clock += SPEC_CPU_CYCLES(5);
                        }

                        break;
                    }

                    default:
                        sp28C_clock += SPEC_CPU_CYCLES(0x4);
                        break;

                } // end switch spE3 = ptr_spectrum_roms[sp298_PC]

                break;

            } // end ED opcode

            // XOR NN
            /***
            *
            */
            case SPEC_HEX_OP_XOR_NN: // 0xEE
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s0_reg_A ^= ptr_spectrum_roms[sp298_PC];
                if(1);
                s1_reg_F = ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6));
                sp298_PC += 1;

                break;
            }

            // RST 28
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0028H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_28: // 0xEF
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) sp298_PC >> 8);

                sp298_PC = 0x28;

                break;
            }

            // RET P
            /***
            * If S flag is not set, the byte at the memory location specified
            * by the contents of SP is moved to the low-order 8 bits of PC.
            * SP is incremented and the byte at the memory location specified by
            * the new contents of the SP are moved to the high-order eight bits of
            * PC.The SP is incremented again. The next op code following this
            * instruction is fetched from the memory location specified by the PC.
            * This instruction is normally used to return to the main line program at
            * the completion of a routine entered by a CALL instruction.
            * If condition X is false, PC is simply incremented as usual, and the
            * program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_RET_P: // 0xF0
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if(1);
                if (!(s1_reg_F & 0x80))
                {
                    sp28C_clock += SPEC_CPU_CYCLES(6);

                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // POP AF
            /***
            * The top two bytes of the external memory last-in, first-out (LIFO)
            * stack are popped to register pair AF. SP holds the 16-bit address
            * of the current top of the stack. This instruction first loads to
            * the low-order portion of RR, the byte at the memory location
            * corresponding to the contents of SP; then SP is incremented and
            * the contents of the corresponding adjacent memory location are
            * loaded to the high-order portion of RR and the SP is now incremented
            * again.
            */
            case SPEC_HEX_OP_POP_AF: // 0xF1
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                s1_reg_F = ptr_spectrum_roms[sp292_SP + 0];
                s0_reg_A = ptr_spectrum_roms[sp292_SP + 1];
                sp292_SP += 2;

                break;
            }

            // JP P, HHLL
            /***
            * If S flag is not set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_P_HHLL: // 0xF2
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 0x80))
                {
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // DI
            /***
            * Disables the maskable interrupt by resetting the interrupt
            * enable flip-flops (IFF1 and IFF2).
            */
            case SPEC_HEX_OP_DI: // 0xF3
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp29C_IFF2 = 0;
                sp29D_IFF1 = 0;
                sp285_exit = 0;

                break;
            }

            // CALL P, HHLL
            /***
            * If flag S is not set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_P_HHLL: // 0xF4
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 0x80))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(7);
                    
                    sp292_SP = sp292_SP - 2;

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

            // PUSH AF
            /***
            * The contents of the register pair BC are pushed to the external
            * memory last-in, first-out (LIFO) stack. SP holds the 16-bit
            * address of the current top of the Stack. This instruction first
            * decrements SP and loads the high-order byte of register pair RR
            * to the memory address specified by SP. Then SP is decremented again
            * and loads the low-order byte of RR to the memory location
            * corresponding to this new address in SP.
            */
            case SPEC_HEX_OP_PUSH_AF: // 0xF5
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, s1_reg_F);
                
                SPEC_M_MEM_WRITE(sp292_SP + 1, s0_reg_A);
                
                break;
            }

            // OR NN
            /***
            *
            */
            case SPEC_HEX_OP_OR_NN: // 0xF6
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s0_reg_A |= ptr_spectrum_roms[sp298_PC];
                if(1);
                s1_reg_F = 
                    ptr_pc_keyboard_table_alloc[s0_reg_A]
                    | ((s0_reg_A & 0xA8)
                    | ((!s0_reg_A) << 6));
                
                sp298_PC += 1;

                break;
            }

            // RST 30
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0030H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_30: // 0xF7
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);
                
                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) sp298_PC >> 8);

                sp298_PC = 0x30;

                break;
            }

            // RET M
            /***
            * If S flag is set, the byte at the memory location specified
            * by the contents of SP is moved to the low-order 8 bits of PC.
            * SP is incremented and the byte at the memory location specified by
            * the new contents of the SP are moved to the high-order eight bits of
            * PC.The SP is incremented again. The next op code following this
            * instruction is fetched from the memory location specified by the PC.
            * This instruction is normally used to return to the main line program at
            * the completion of a routine entered by a CALL instruction.
            * If condition X is false, PC is simply incremented as usual, and the
            * program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_RET_M: // 0xF8
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if(1);
                if (s1_reg_F & 0x80)
                {
                    sp28C_clock += SPEC_CPU_CYCLES(6);
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // LD SP, HL
            /***
            * The contents of HL are loaded to SP.
            */
            case SPEC_HEX_OP_LD_SP_HL: // 0xF9
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                sp292_SP = ((sp287_index_mode == 0) ? (SPEC_MK_16(s6_reg_H, s7_reg_L)) : ((sp287_index_mode == 1) ? sp296_IX : sp294_IY));

                break;
            }

            // JP M, HHLL
            /***
            * If S flag is set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_M_HHLL: // 0xFA
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 0x80)
                {
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // EI
            /***
            * Sets both interrupt enable flip flops (IFFI and IFF2) to a
            * logic 1 value, allowing recognition of any maskable interrupt.
            */
            case SPEC_HEX_OP_EI: // 0xFB
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp29D_IFF1 =  sp29C_IFF2 = 1;
                sp285_exit = 0;

                break;
            }

            // CALL M, HHLL
            /***
            * If flag S is set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_M_HHLL: // 0xFC
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 0x80)
                {
                    if(1);
                    
                    sp28C_clock += SPEC_CPU_CYCLES(7);

                    sp292_SP = sp292_SP - 2;

                    SPEC_M_MEM_WRITE(sp292_SP, (sp298_PC + 2));
                    
                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC + 2) >> 8);
                    
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // FD Opcodes
            /***
            *
            */
            case SPEC_HEX_OP_FD_Opcodes: // 0xFD
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp286_next_index_mode = 2;
                sp285_exit = 0;

                break;
            }

            // CP NN
            /***
            *
            */
            case SPEC_HEX_OP_CP_NN: // 0xFE
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_COMPARE(s0_reg_A, ptr_spectrum_roms[sp298_PC], s1_reg_F);

                if(1);
                sp298_PC += 1;

                break;
            }

            // RST 38
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0038H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_38: // 0xFF
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;
                
                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);
                
                sp298_PC = 0x38;

                break;
            }
        }
    }

    if (sp28C_clock >= sp280_unk_clock && sp285_exit != 0)
    {
        sp28C_clock -= sp280_unk_clock;
        
        if (sp29D_IFF1 != 0)
        {
            if (ptr_spectrum_roms[sp298_PC] == 0x76)
            {
                sp298_PC += 1;
            }

            sp29C_IFF2 = 0;
            sp29D_IFF1 = 0;
            
            sp28C_clock += SPEC_CPU_CYCLES(5);
            
            switch (sp29B_IM)
            {
                case 0:
                case 1:
                case 2:
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);
                    sp292_SP -= 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                    sp298_PC = 0x38;

                    break;
                }

                case 3:
                {
                    s32 sp4C;
        
                    sp28C_clock += SPEC_CPU_CYCLES(0xe);
                    
                    sp4C = (ptr_spectrum_roms[SPEC_MK_16(sp29E_reg_I, 0xFF) + 1] << 8) | ptr_spectrum_roms[SPEC_MK_16(sp29E_reg_I, 0xFF)];
                    sp292_SP -= 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                    sp298_PC = sp4C;
                    
                    break;
                }
            }
        }
    }

    spectrum_header16_15 = s0_reg_A;
    byte_CODE_bss_8008E339 = s1_reg_F;
    byte_CODE_bss_8008E33A = s2_reg_B;
    byte_CODE_bss_8008E33B = s3_reg_C;
    off_CODE_bss_8008E33C = s4_reg_D;
    byte_CODE_bss_8008E33D = s5_reg_E;
    byte_CODE_bss_8008E33E = s6_reg_H;
    byte_CODE_bss_8008E33F = s7_reg_L;
    off_CODE_bss_8008E340 = sp2A6_alt_reg_A;
    byte_CODE_bss_8008E341 = sp2A5_alt_reg_F;
    byte_CODE_bss_8008E342 = sp2A4_alt_reg_B;
    byte_CODE_bss_8008E343 = sp2A3_alt_reg_C;
    off_CODE_bss_8008E344 = sp2A2_alt_reg_D;
    byte_CODE_bss_8008E345 = sp2A1_alt_reg_E;
    byte_CODE_bss_8008E346 = sp2A0_alt_reg_H;
    byte_CODE_bss_8008E347 = sp29F_alt_reg_L;
    spec_IFF2_lower = sp29D_IFF1;
    spec_IFF2_upper = sp29C_IFF2;
    spec_I = sp29E_reg_I;
    spec_R = sp2A7_reg_R;
    sp2A7_reg_R = sp288_unk_R;
    spec_IM = sp29B_IM;
    spec_IX = sp296_IX;
    spec_IY = sp294_IY;
    spec_SP = sp292_SP;
    spec_PC = sp298_PC;

#undef SPEC_XM_SET_INDEX_R
#undef SPEC_XM_GET_INDEX_R
}
