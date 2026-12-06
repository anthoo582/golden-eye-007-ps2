            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if(1);
                sp28C_clock += SPEC_CPU_CYCLES(7); \
                sp292_SP -= 2; \
                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC + 2);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC + 2) >> 8);
                
                sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);

                break;
            }

            // ADC A, NN
            /***
            *
            */
            case SPEC_HEX_OP_ADC_A_NN: // 0xCE
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_ADC(s0_reg_A, ptr_spectrum_roms[sp298_PC], s1_reg_F);
                
                if(1);
                sp298_PC = sp298_PC + 1;

                break;
            }

            // RST 08
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0008H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_08: // 0xCF
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xB);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                sp298_PC = 8;

                break;
            }

            // RET NC
            /***
            * If C flag is not set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_NC: // 0xD0
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if (!(s1_reg_F & 1))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(6);
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // POP DE
            /***
            * The top two bytes of the external memory last-in, first-out (LIFO)
            * stack are popped to register pair DE. SP holds the 16-bit address
            * of the current top of the stack. This instruction first loads to
            * the low-order portion of RR, the byte at the memory location
            * corresponding to the contents of SP; then SP is incremented and
            * the contents of the corresponding adjacent memory location are
            * loaded to the high-order portion of RR and the SP is now incremented
            * again.
            */
            case SPEC_HEX_OP_POP_DE: // 0xD1
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                s5_reg_E = ptr_spectrum_roms[sp292_SP + 0];
                s4_reg_D = ptr_spectrum_roms[sp292_SP + 1];
                sp292_SP += 2;

                break;
            }

            // JP NC, HHLL
            /***
            * If C flag is not set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_NC_HHLL: // 0xD2
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 1))
                {
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // OUT (NN) A
            /***
            * The operand N is placed on the bottom half (A0 through A7) of
            * the address bus to select the I/O device at one of 256 possible
            * ports. The contents of A also appear on the top half(A8 through
            * A15) of the address bus at this time. Then the byte contained
            * in A is placed on the data bus and written to the selected
            * peripheral device.
            */
            case SPEC_HEX_OP_OUT_pNNp_A: // 0xD3
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);
                
                sp28C_clock += sub_GAME_7F0D37DC(sp28C_clock, s0_reg_A, ptr_spectrum_roms[sp298_PC], s0_reg_A);
                sp298_PC++;

                break;
            }

            // CALL NC, HHLL
            /***
            * If flag C is not set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_NC_HHLL: // 0xD4
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 1))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(0x7);

                    sp292_SP = sp292_SP - 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp298_PC + 2);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC + 2) >> 8);

                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[1 + sp298_PC], ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;                    
                }

                break;
            }

            // PUSH DE
            /***
            * The contents of the register pair DE are pushed to the external
            * memory last-in, first-out (LIFO) stack. SP holds the 16-bit
            * address of the current top of the Stack. This instruction first
            * decrements SP and loads the high-order byte of register pair RR
            * to the memory address specified by SP. Then SP is decremented again
            * and loads the low-order byte of RR to the memory location
            * corresponding to this new address in SP.
            */
            case SPEC_HEX_OP_PUSH_DE: // 0xD5
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, s5_reg_E);

                SPEC_M_MEM_WRITE(sp292_SP + 1, s4_reg_D);

                break;
            }

            // SUB A, NN
            /***
            *
            */
            case SPEC_HEX_OP_SUB_A_NN: // 0xD6
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x7);

                SPEC_M_SUB(s0_reg_A, ptr_spectrum_roms[sp298_PC], s1_reg_F);
                if(1);

                sp298_PC += 1;

                break;
            }

            // RST 10
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0010H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_10: // 0xD7
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP -= 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                sp298_PC = 0x10;

                break;
            }

            // RET C
            /***
            * If C flag is set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_C: // 0xD8
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if(1);
                if (s1_reg_F & 1)
                {
                    sp28C_clock += SPEC_CPU_CYCLES(6);
                    
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // EXX
            /***
            * Each 2-byte value in register pairs BC, DE, and HL is exchanged
            * with the 2-byte value in BC', DE', and HL', respectively.
            */
            case SPEC_HEX_OP_EXX: // 0xD9
            {
                // <-- stack jump: from 0 to -1 -->

                u8 spF8 = s2_reg_B;
                u8 spF7 = s3_reg_C;
                u8 spF6 = s4_reg_D;
                u8 spF5 = s5_reg_E;
                u8 spF4 = s6_reg_H;
                u8 spF3 = s7_reg_L;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                s2_reg_B = sp2A4_alt_reg_B;
                s3_reg_C = sp2A3_alt_reg_C;
                s4_reg_D = sp2A2_alt_reg_D;
                s5_reg_E = sp2A1_alt_reg_E;
                s6_reg_H = sp2A0_alt_reg_H;
                s7_reg_L = sp29F_alt_reg_L;

                sp2A4_alt_reg_B = spF8;
                sp2A3_alt_reg_C = spF7;
                sp2A2_alt_reg_D = spF6;
                sp2A1_alt_reg_E = spF5;
                sp2A0_alt_reg_H = spF4;
                sp29F_alt_reg_L = spF3;

                break;
            }

            // JP C, HHLL
            /***
            * If C flag is not set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_C_HHLL: // 0xDA
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xA);
                sp298_PC = (s1_reg_F & 1)
                    ? SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC])
                    : sp298_PC + 2;

                break;
            }

            // IN A, (NN)
            /***
            * The operand N is placed on the bottom half (A0 through A7) of
            * the address bus to select the I/O device at one of 256 possible
            * ports. The contents of A also appear on the top half (A8 through
            * A15) of the address bus at this time. Then one byte from the
            * selected port is placed on the data bus and written to A
            * in the CPU.
            */
            case SPEC_HEX_OP_IN_A_pNNp: // 0xDB
            {
                u16 spF0;

                sp28C_clock += SPEC_CPU_CYCLES(0xB);

                spF0 = spectrum_input_handling(sp28C_clock, s0_reg_A, ptr_spectrum_roms[sp298_PC]);
                s0_reg_A = (u8)spF0;
                sp28C_clock += SPEC_CPU_CYCLES((s32) (spF0) >> 8);
                sp298_PC += 1;

                break;
            }

            // CALL C, HHLL
            /***
            * If flag C is set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_C_HHLL: // 0xDC
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 1)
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

            // DD Opcodes
            /***
            * The immplementation here sets a flag to evaluate the next instruction in the loop.
            */
            case SPEC_HEX_OP_DD_Opcodes: // 0xDD
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp286_next_index_mode = 1;
                sp285_exit = 0;

                break;
            }

            // SBC A, NN
            /***
            *
            */
            case SPEC_HEX_OP_SBC_A_NN: // 0xDE
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_SCB_ALIGN32(s0_reg_A, ptr_spectrum_roms[sp298_PC], s1_reg_F);
                if(1);
                
                sp298_PC += 1;

                break;
            }

            // RST 18
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0018H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_18: // 0xDF
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xB);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                sp298_PC = 0x18;

                break;
            }

            // RET PO
            /***
            * If PV flag is not set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_PO: // 0xE0
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x5);
                
                if(1);
                if (!(s1_reg_F & 4))
                {
                    sp28C_clock += SPEC_CPU_CYCLES(0x6);
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // POP HL
            /***
            * The top two bytes of the external memory last-in, first-out (LIFO)
            * stack are popped to register pair HL. SP holds the 16-bit address
            * of the current top of the stack. This instruction first loads to
            * the low-order portion of RR, the byte at the memory location
            * corresponding to the contents of SP; then SP is incremented and
            * the contents of the corresponding adjacent memory location are
            * loaded to the high-order portion of RR and the SP is now incremented
            * again.
            */
            case SPEC_HEX_OP_POP_HL: // 0xE1
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = ptr_spectrum_roms[sp292_SP + 0];
                    s6_reg_H = ptr_spectrum_roms[sp292_SP + 1];
                    
                    sp292_SP += 2;
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }
                else
                {
                    sp294_IY = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // JP PO, HHLL
            /***
            * If PV flag is not set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_PO_HHLL: // 0xE2
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 4))
                {
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp298_PC + 1], ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // EX (SP) HL
            /***
            * The low-order byte contained in HL is exchanged with the contents
            * of the memory address specified by the contents of SP, and the
            * high-order byte of HL is exchanged with the next highest memory
            * address (SP+1).
            */
            case SPEC_HEX_OP_EX_pSPp_HL: // 0xE3
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x13);

                if (sp287_index_mode == 0)
                {
                    u16 spEA;
                    spEA = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    
                    if(1);
                    SPEC_M_MEM_WRITE(sp292_SP, s7_reg_L);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, s6_reg_H);

                    s6_reg_H = (s32)spEA >> 8;
                    s7_reg_L = (u8)spEA;
                }
                else if (sp287_index_mode == 1)
                {
                    u16 spE8;
                    
                    spE8 = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);

                    SPEC_M_MEM_WRITE(sp292_SP, sp296_IX);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp296_IX) >> 8);

                    sp296_IX = spE8;
                }
                else
                {
                    u16 spE6;
                    spE6 = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);

                    SPEC_M_MEM_WRITE(sp292_SP, sp294_IY);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp294_IY) >> 8);

                    sp294_IY = spE6;
                }

                break;
            }

            // CALL PO HHLL
            /***
            * If flag PV is not set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_PO_HHLL: // 0xE4
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 4))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(0x7);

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

            // PUSH HL
            /***
            * The contents of the register pair HL are pushed to the external
            * memory last-in, first-out (LIFO) stack. SP holds the 16-bit
            * address of the current top of the Stack. This instruction first
            * decrements SP and loads the high-order byte of register pair RR
            * to the memory address specified by SP. Then SP is decremented again
            * and loads the low-order byte of RR to the memory location
            * corresponding to this new address in SP.
            */
            case SPEC_HEX_OP_PUSH_HL: // 0xE5
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    sp292_SP = sp292_SP - 2;

                    SPEC_M_MEM_WRITE(sp292_SP, s7_reg_L);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, s6_reg_H);
                }
                else if (sp287_index_mode == 1)
                {
                    sp292_SP = sp292_SP - 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp296_IX);
                    
                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp296_IX) >> 8);
                }
                else
                {
                    sp292_SP = sp292_SP - 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp294_IY);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp294_IY) >> 8);
                }

                break;
            }

            // AND NN
            /***
            *
            */
            case SPEC_HEX_OP_AND_NN: // 0xE6
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x7);

                if(1);
                s0_reg_A &= ptr_spectrum_roms[sp298_PC]; \
                s1_reg_F = (ptr_pc_keyboard_table_alloc[s0_reg_A] \
                    | ((s0_reg_A & 0xA8) \
                    | ((!s0_reg_A) << 6) \
                    | 0x10));
                if(1); \
                sp298_PC += 1;

                break;
            }

            // RST 20
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0020H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_20: // 0xE7
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) (sp298_PC) >> 8);

                sp298_PC = 0x20;

                break;
            }

            // RET PE
            /***
            * If PV flag is not set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_PE: // 0xE8
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x5);

                if(1);
                if (s1_reg_F & 4)
                {
                    sp28C_clock += SPEC_CPU_CYCLES(0x6);
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);
                    sp292_SP += 2;
                }

                break;
            }

            // JP (HL)
            /***
            * PC is loaded with the contents of HL. The next instruction is
            * fetched from the location designated by the new contents of PC.
            */
            case SPEC_HEX_OP_JP_pHLp: // 0xE9
            {
                sp28C_clock += SPEC_CPU_CYCLES(0x4);

                sp298_PC = ((sp287_index_mode == 0) ? (SPEC_MK_16(s6_reg_H, s7_reg_L)) : ((sp287_index_mode == 1) ? sp296_IX : sp294_IY));

                break;
            }

            // JP PE, HHLL
            /***
            * If PV flag is set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_PE_HHLL: // 0xEA
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xA);

                if (s1_reg_F & 4)
                {
                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp298_PC + 1], ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;                    
                }

                break;
            }

            // EX DE, HL
            /***
            * The 2-byte contents of register pairs DE and HL are exchanged.
            */
            case SPEC_HEX_OP_EX_DE_HL: // 0xEB
            {
                u8 spE5 = s6_reg_H;
                u8 spE4 = s5_reg_E;
                sp28C_clock += SPEC_CPU_CYCLES(0x4);
                s6_reg_H = s4_reg_D;
                s5_reg_E = s7_reg_L;
                s4_reg_D = spE5;
                s7_reg_L = spE4;

                break;
            }

            // CALL Pe, HHLL
            /***
            * If flag PV is set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_Pe_HHLL: // 0xEC
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 4)
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(0x7);
                    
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

            #define SPEC_HEX_OP_ED_LDI 0xA0
            #define SPEC_HEX_OP_ED_CPI 0xA1
            #define SPEC_HEX_OP_ED_INI 0xA2
            #define SPEC_HEX_OP_ED_OTI 0xA3
            #define SPEC_HEX_OP_ED_LDD 0xA8
            #define SPEC_HEX_OP_ED_CPD 0xA9
            #define SPEC_HEX_OP_ED_IND 0xAA
            #define SPEC_HEX_OP_ED_OTD 0xAB
            #define SPEC_HEX_OP_ED_LDIR 0xB0
            #define SPEC_HEX_OP_ED_CPIR 0xB1
            #define SPEC_HEX_OP_ED_INIR 0xB2
            #define SPEC_HEX_OP_ED_OTIR 0xB3
            #define SPEC_HEX_OP_ED_LDDR 0xB8
            #define SPEC_HEX_OP_ED_CPDR 0xB9
            #define SPEC_HEX_OP_ED_INDR 0xBA
            #define SPEC_HEX_OP_ED_OTDR 0xBB
                
            #define SPEC_HEX_OP_ED_IN_B_pCp 0x40
            #define SPEC_HEX_OP_ED_OUT_pCp_B 0x41
            #define SPEC_HEX_OP_ED_SBC_HL_BC 0x42
            #define SPEC_HEX_OP_ED_LD_pHHLLp_BC 0x43
            #define SPEC_HEX_OP_ED_NEG 0x44
            #define SPEC_HEX_OP_ED_RETN 0x45
            #define SPEC_HEX_OP_ED_IM_0 0x46
            #define SPEC_HEX_OP_ED_LD_I_A 0x47
            #define SPEC_HEX_OP_ED_IN_C_pCp 0x48
            #define SPEC_HEX_OP_ED_OUT_pCp_C 0x49
            #define SPEC_HEX_OP_ED_ADC_HL_BC 0x4A
            #define SPEC_HEX_OP_ED_LD_BC_pHHLLp 0x4B
            #define SPEC_HEX_OP_ED_4C 0x4C
            #define SPEC_HEX_OP_ED_RETI 0x4D
            #define SPEC_HEX_OP_ED_4E 0x4E
            #define SPEC_HEX_OP_ED_LD_R_A 0x4F
            #define SPEC_HEX_OP_ED_IN_D_pCp 0x50
            #define SPEC_HEX_OP_ED_OUT_pCp_D 0x51
            #define SPEC_HEX_OP_ED_SBC_HL_DE 0x52
            #define SPEC_HEX_OP_ED_LD_pHHLLp_DE 0x53
            #define SPEC_HEX_OP_ED_54 0x54
            #define SPEC_HEX_OP_ED_55 0x55
            #define SPEC_HEX_OP_ED_IM_1 0x56
            #define SPEC_HEX_OP_ED_LD_A_I 0x57
            #define SPEC_HEX_OP_ED_IN_E_pCp 0x58
            #define SPEC_HEX_OP_ED_OUT_pCp_E 0x59
            #define SPEC_HEX_OP_ED_ADC_HL_DE 0x5A
            #define SPEC_HEX_OP_ED_LD_DE_pHHLLp 0x5B
            #define SPEC_HEX_OP_ED_5C 0x5C
            #define SPEC_HEX_OP_ED_5D 0x5D
            #define SPEC_HEX_OP_ED_IM_2 0x5E
            #define SPEC_HEX_OP_ED_LD_A_R 0x5F
            #define SPEC_HEX_OP_ED_IN_H_pCp 0x60
            #define SPEC_HEX_OP_ED_OUT_pCp_H 0x61
            #define SPEC_HEX_OP_ED_SBC_HL_HL 0x62
            #define SPEC_HEX_OP_ED_LD_pHHLLp_HL 0x63
            #define SPEC_HEX_OP_ED_64 0x64
            #define SPEC_HEX_OP_ED_65 0x65
            #define SPEC_HEX_OP_ED_66 0x66
            #define SPEC_HEX_OP_ED_RRD 0x67
            #define SPEC_HEX_OP_ED_IN_L_pCp 0x68
            #define SPEC_HEX_OP_ED_OUT_pCp_L 0x69
            #define SPEC_HEX_OP_ED_ADC_HL_HL 0x6A
            #define SPEC_HEX_OP_ED_LD_HL_pHHLLp 0x6B
            #define SPEC_HEX_OP_ED_6C 0x6C
            #define SPEC_HEX_OP_ED_6D 0x6D
            #define SPEC_HEX_OP_ED_6E 0x6E
            #define SPEC_HEX_OP_ED_RLD 0x6F
            #define SPEC_HEX_OP_ED_IN_F_pCp 0x70
            #define SPEC_HEX_OP_ED_OUT_pCp_F 0x71
            #define SPEC_HEX_OP_ED_SBC_HL_SP 0x72
            #define SPEC_HEX_OP_ED_LD_pHHLLp_SP 0x73
            #define SPEC_HEX_OP_ED_74 0x74
            #define SPEC_HEX_OP_ED_75 0x75
            #define SPEC_HEX_OP_ED_76 0x76
            #define SPEC_HEX_OP_ED_77 0x77
            #define SPEC_HEX_OP_ED_IN_A_pCp 0x78
            #define SPEC_HEX_OP_ED_OUT_pCp_A 0x79
            #define SPEC_HEX_OP_ED_ADC_HL_SP 0x7A
            #define SPEC_HEX_OP_ED_LD_SP_pHHLLp 0x7B
            #define SPEC_HEX_OP_ED_OP_7C 0x7C
            #define SPEC_HEX_OP_ED_OP_7D 0x7D
            #define SPEC_HEX_OP_ED_OP_7E 0x7E

            // ED Opcodes
            /***
            *
            */
            case SPEC_HEX_OP_ED_Opcodes: // 0xED
