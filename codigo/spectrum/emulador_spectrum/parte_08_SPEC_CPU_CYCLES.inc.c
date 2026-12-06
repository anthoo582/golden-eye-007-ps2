
            // CP D
            /***
            * The contents of D are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_D: // 0xBA
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, s4_reg_D, s1_reg_F);

                break;
            }

            // CP E
            /***
            * The contents of E are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_E: // 0xBB
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, s5_reg_E, s1_reg_F);

                break;
            }

            // CP H
            /***
            * The contents of H are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_H: // 0xBC
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, SPEC_XM_GET_INDEX_HI(), s1_reg_F);

                break;
            }

            // CP L
            /***
            * The contents of L are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_L: // 0xBD
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, SPEC_XM_GET_INDEX_LO(), s1_reg_F);

                break;
            }

            // CP (HL)
            /***
            * The contents of the byte at the memory address specified by
            * the contents of HL are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_pHLp: // 0xBE
            {
                u16 sp14A;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    sp14A = SPEC_MK_16(s6_reg_H, s7_reg_L);
                }
                else
                {
                    sp28C_clock += SPEC_CPU_CYCLES(8);

                    sp14A = SPEC_XM_GET_INDEX_R() + (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }

                SPEC_M_COMPARE(s0_reg_A, ptr_spectrum_roms[sp14A], s1_reg_F);

                break;
            }

            // CP A
            /***
            * The contents of A are compared with the contents of A.
            * If there is a true compare, the Z flag is set. The execution of
            * this instruction does not affect A.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4; otherwise, it is reset.
            * P/V is set if overflow; otherwise, it is reset.
            * N is set.
            * C is set if borrow; otherwise, it is reset.
            */
            case SPEC_HEX_OP_CP_A: // 0xBF
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_COMPARE(s0_reg_A, s0_reg_A, s1_reg_F);

                break;
            }

            // RET NZ
            /***
            * If Z flag is not set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_NZ: // 0xC0
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if (!(s1_reg_F & 0x40))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(6);

                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);                    
                    sp292_SP += 2;
                }

                break;
            }

            // POP BC
            /***
            * The top two bytes of the external memory last-in, first-out (LIFO)
            * stack are popped to register pair BC. SP holds the 16-bit address
            * of the current top of the stack. This instruction first loads to
            * the low-order portion of RR, the byte at the memory location
            * corresponding to the contents of SP; then SP is incremented and
            * the contents of the corresponding adjacent memory location are
            * loaded to the high-order portion of RR and the SP is now incremented
            * again.
            */
            case SPEC_HEX_OP_POP_BC: // 0xC1
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                s3_reg_C = ptr_spectrum_roms[sp292_SP + 0];
                s2_reg_B = ptr_spectrum_roms[sp292_SP + 1];

                sp292_SP += 2;

                break;
            }

            // JP NZ, HHLL
            /***
            * If Z flag is not set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_NZ_HHLL: // 0xC2
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 0x40))
                {
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // JP HHLL
            /***
            * Operand NN is loaded to PC. The next instruction is fetched
            * from the location designated by the new contents of the PC.
            */
            case SPEC_HEX_OP_JP_HHLL: // 0xC3
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);

                break;
            }

            // CALL NZ, HHLL
            /***
            * If flag Z is not set, this instruction pushes the current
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
            case SPEC_HEX_OP_CALL_NZ_HHLL: // 0xC4
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (!(s1_reg_F & 0x40))
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(7);

                    sp292_SP -= 2;

                    SPEC_M_MEM_WRITE(sp292_SP, sp298_PC + 2);

                    SPEC_M_MEM_WRITE(sp292_SP + 1, (sp298_PC + 2) >> 8);

                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // PUSH BC
            /***
            * The contents of the register pair BC are pushed to the external
            * memory last-in, first-out (LIFO) stack. SP holds the 16-bit
            * address of the current top of the Stack. This instruction first
            * decrements SP and loads the high-order byte of register pair RR
            * to the memory address specified by SP. Then SP is decremented again
            * and loads the low-order byte of RR to the memory location
            * corresponding to this new address in SP.
            */
            case SPEC_HEX_OP_PUSH_BC: // 0xC5
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, s3_reg_C);

                SPEC_M_MEM_WRITE(sp292_SP + 1, s2_reg_B);

                break;
            }

            // ADD A, NN
            /***
            *
            */
            case SPEC_HEX_OP_ADD_A_NN: // 0xC6
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_ADD(s0_reg_A, ptr_spectrum_roms[sp298_PC], s1_reg_F);
                
                if(1);
                sp298_PC++;

                break;
            }

            // RST 00
            /***
            * The current PC contents are pushed onto the external memory stack,
            * and the Page 0 memory location assigned by operand N is loaded to
            * PC. Program execution then begins with the op code in the address
            * now pointed to by PC. The push is performed by first decrementing
            * the contents of SP, loading the high-order byte of PC to the
            * memory address now pointed to by SP, decrementing SP again, and
            * loading the low-order byte of PC to the address now pointed to by
            * SP. The Restart instruction allows for a jump to address 0000H.
            * Because all addresses are stored in Page 0 of memory, the high-order
            * byte of PC is loaded with 0x00.
            */
            case SPEC_HEX_OP_RST_00: // 0xC7
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                sp292_SP = sp292_SP - 2;

                SPEC_M_MEM_WRITE(sp292_SP, sp298_PC);

                SPEC_M_MEM_WRITE(sp292_SP + 1, (s32) sp298_PC >> 8);
                
                sp298_PC = 0;

                break;
            }

            // RET Z
            /***
            * If Z flag is set, the byte at the memory location specified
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
            case SPEC_HEX_OP_RET_Z: // 0xC8
            {
                sp28C_clock += SPEC_CPU_CYCLES(5);

                if (s1_reg_F & 0x40)
                {
                    if(1);
                    sp28C_clock += SPEC_CPU_CYCLES(6);

                    sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);

                    sp292_SP += 2;
                }

                break;
            }

            // RET
            /***
            * The byte at the memory location specified by the contents of SP
            * is moved to the low-order eight bits of PC. SP is now incremented
            * and the byte at the memory location specified by the new contents
            * of this instruction is fetched from the memory location specified
            * by PC.
            * This instruction is normally used to return to the main line
            * program at the completion of a routine entered by a CALL
            * instruction.
            */
            case SPEC_HEX_OP_RET: // 0xC9
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                if(1);
                sp28C_clock += SPEC_CPU_CYCLES(6);

                sp298_PC = SPEC_MK_16(ptr_spectrum_roms[sp292_SP + 1], ptr_spectrum_roms[sp292_SP]);

                sp292_SP += 2;

                break;
            }

            // JP Z, HHLL
            /***
            * If Z flag is set, the instruction loads operand NN
            * to PC, and the program continues with the instruction
            * beginning at address NN.
            * If condition X is false, PC is incremented as usual, and
            * the program continues with the next sequential instruction.
            */
            case SPEC_HEX_OP_JP_Z_HHLL: // 0xCA
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (s1_reg_F & 0x40)
                {
                    sp298_PC = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                }
                else
                {
                    sp298_PC += 2;
                }

                break;
            }

            // CB Opcodes
            /***
            *
            */
            case SPEC_HEX_OP_CB_Opcodes: // 0xCB
