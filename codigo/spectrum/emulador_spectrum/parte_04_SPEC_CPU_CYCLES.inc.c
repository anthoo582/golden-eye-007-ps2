
        switch (sp284_current_byte)
        {
            case SPEC_HEX_OP_NOP: // 0x00
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                break;
            }

            //  "ld bc,NN" operation
            /**
             * The 16-bit integer value is loaded to the BC register pair.
            */
            case SPEC_HEX_OP_LD_BC_HHLL: // 0x01
            {
                sp28C_clock += SPEC_CPU_CYCLES(10);
                
                s3_reg_C = ptr_spectrum_roms[sp298_PC];
                sp298_PC = sp298_PC + 1;
                s2_reg_B = ptr_spectrum_roms[sp298_PC];
                sp298_PC = sp298_PC + 1;
                break;
            }

            //  "ld (bc),a" operation
            /**
             * The contents of the A are loaded to the memory location
             * specified by the contents of the register pair BC.
            */
            case SPEC_HEX_OP_LD_pBCp_A: //0x02
            {

                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_MEM_WRITE(SPEC_MK_16(s2_reg_B, s3_reg_C), s0_reg_A);
                
                break;
            }

            //  "inc bc" operation
            /**
             * The contents of register pair BC are incremented.
            */
            case SPEC_HEX_OP_INC_BC: // 0x03
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                s3_reg_C++;
                if (s3_reg_C == 0)
                {
                    s2_reg_B++;
                }
                
                break;
            }

            //  "inc b" operation
            /**
             * Register B is incremented.
             * S is set if result is negative; otherwise, it is reset.
             * Z is set if result is 0; otherwise, it is reset.
             * H is set if carry from bit 3; otherwise, it is reset.
             * P/V is set if r was 7Fh before operation; otherwise, it is reset.
             * N is reset.
             * C is not affected.
            */
            case SPEC_HEX_OP_INC_B: // 0x04
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_INC(s2_reg_B, s1_reg_F);
                
                break;
            }

            // "dec b" operation
            /**
             * Register B is decremented.
             * S is set if result is negative; otherwise, it is reset.
             * Z is set if result is 0; otherwise, it is reset.
             * H is set if borrow from bit 4, otherwise, it is reset.
             * P/V is set if m was 80h before operation; otherwise, it is reset.
             * N is set.
             * C is not affected.
            */
            case SPEC_HEX_OP_DEC_B: // 0x05
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_DEC(s2_reg_B, s1_reg_F);
                
                
                break;
            }

            // "ld b,N" operation
            /**
             * The 8-bit integer N is loaded to B.
            */
            case SPEC_HEX_OP_LD_B_NN: // 0x06
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s2_reg_B = ptr_spectrum_roms[sp298_PC];
                
                sp298_PC += 1;

                break;
            }

            // "rlca" operation
            /**
             * The contents of  A are rotated left 1 bit position. The
             * sign bit (bit 7) is copied to the Carry flag and also
             * to bit 0.
             * S, Z, P/V are not affected.
             * H, N are reset.
             * C is data from bit 7 of A.
            */
            case SPEC_HEX_OP_RLCA: // 0x07
            {                    
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                s0_reg_A = ((s0_reg_A << 1) | (s0_reg_A >> 7));
                s1_reg_F = ((s1_reg_F & 0xc4) | (s0_reg_A & 0x29));

                break;
            }

            // "ex af,af'" operation
            /**
             *  The 2-byte contents of the register pairs AF and AF' are exchanged.
            */
            case SPEC_HEX_OP_EX_AF_AF: // 0x8
            {                    
                u8 sp27F;
                u8 sp27E;
                
                sp27F = s0_reg_A;
                sp27E = s1_reg_F;
                s0_reg_A = sp2A6_alt_reg_A;
                s1_reg_F = sp2A5_alt_reg_F;
                sp28C_clock += SPEC_CPU_CYCLES(4);
                sp2A6_alt_reg_A = sp27F;
                sp2A5_alt_reg_F = sp27E;
                
                break;
            }

            // "add hl,bc" operation
            /***
            * The contents of BC are added to the contents of HL and
            * the result is stored in HL.
            * S, Z, P/V are not affected.
            * H is set if carry from bit 11; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 15; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_HL_BC: // 0x09
            {
                u16 sp27C;
                
                sp28C_clock += SPEC_CPU_CYCLES(0xb);
                
                if (sp287_index_mode == 0)
                {
                    SPEC_M_ED_ADD_16(sp27C, s6_reg_H, s7_reg_L, s2_reg_B, s3_reg_C, s1_reg_F);
                }
                else
                {
                    SPEC_M_ED_ADD_16_INDEXED(s2_reg_B, s3_reg_C, s1_reg_F);
                }
                
                break;
            }

            // LD A,(BC)
            // The contents of the memory location specified by BC are loaded to A.
            case SPEC_HEX_OP_LD_A_pBCp: // 0xa
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);
             
                s0_reg_A = ptr_spectrum_roms[SPEC_MK_16(s2_reg_B, s3_reg_C)];
                
                break;
            }

            // DEC BC
            // The contents of register pair BC are decremented.
            case SPEC_HEX_OP_DEC_BC: // 0xb
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);
                
                if (s3_reg_C-- == 0)
                {
                    s2_reg_B--;
                }

                break;
            }

            // INC C
            /***
            * Register C is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_C: // 0xc
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_INC(s3_reg_C, s1_reg_F);

                break;
            }

            // DEC C
            /***
            * Register C is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_C: // 0xd
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_DEC(s3_reg_C, s1_reg_F);
                
                break;
            }

            // LD C, nn
            // The 8-bit integer N is loaded to C.
            case SPEC_HEX_OP_LD_C_NN: // 0xe
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);
                
                s3_reg_C = ptr_spectrum_roms[sp298_PC];
                sp298_PC++;

                break;
            }

            // RR CA
            /***
            * The contents of A are rotated right 1 bit position. Bit 0 is
            * copied to the Carry flag and also to bit 7.
            * S, Z, P/V are not affected.
            * H, N are reset.
            * C is data from bit 0 of A.
            */
            case SPEC_HEX_OP_CA: // 0x0f
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);
                
                s1_reg_F = (s1_reg_F & 0xC4) | (s0_reg_A & 1);

                s0_reg_A = (( s0_reg_A >> 1) | (s0_reg_A << 7));
                s1_reg_F = s1_reg_F | (s0_reg_A & 0x28);

                break;
            }

            // DJNZ NN
            /**
            * This instruction is similar to the conditional jump
            * instructions except that value of B is used to determine
            * branching. B is decremented, and if a nonzero value remains,
            * the value of displacement E is added to PC. The next
            * instruction is fetched from the location designated by
            * the new contents of the PC. The jump is measured from the
            * address of the instruction op code and contains a range of
            * –126 to +129 bytes. The assembler automatically adjusts for
            * the twice incremented PC. If the result of decrementing leaves
            * B with a zero value, the next instruction executed is taken
            * from the location following this instruction.
            */
            case SPEC_HEX_OP_DJNZ_NN: //0x10
            {
                sp28C_clock += SPEC_CPU_CYCLES(8);
                
                s2_reg_B--;

                if (s2_reg_B == 0)
                {
                    sp298_PC += 1;
                }
                else
                {
                    s32 sp274;
                    
                    sp274 = (s8)ptr_spectrum_roms[sp298_PC];
                    sp298_PC += sp274 + 1;
                    
                    sp28C_clock += SPEC_CPU_CYCLES(5);
                }

                break;
            }

            // LD DE,HHLL
            //  The 16-bit integer value is loaded to the DE register pair.
            case SPEC_HEX_OP_LD_DE_HHLL: // 0x11
            {
                sp28C_clock += SPEC_CPU_CYCLES(10);

                s5_reg_E = ptr_spectrum_roms[sp298_PC];
                sp298_PC++;
                s4_reg_D = ptr_spectrum_roms[sp298_PC];
                sp298_PC++;

                break;
            }

            // LD (DE),A
            // The contents of the A are loaded to the memory location
            // specified by the contents of the register pair DE.
            case SPEC_HEX_OP_LD_pDEp_A: // 0x12
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                SPEC_M_MEM_WRITE(SPEC_MK_16(s4_reg_D, s5_reg_E), s0_reg_A);

                break;
            }

            // INC DE
            // The contents of register pair DE are incremented.
            case SPEC_HEX_OP_INC_DE: // 0x13
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);
                
                s5_reg_E++;

                if (s5_reg_E == 0)
                {
                    s4_reg_D++;
                }
                
                break;
            }

            // INC D
            /**
            * Register D is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_D: // 0x14
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_INC(s4_reg_D, s1_reg_F);

                break;
            }

            // DEC D
            /**
            * Register D is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_D: // 0x15
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_DEC(s4_reg_D, s1_reg_F);
                
                break;
            }

            // LD D, NN
            // The 8-bit integer N is loaded to D.
            case SPEC_HEX_OP_LD_D_NN: // 0x16
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);
                
                s4_reg_D = ptr_spectrum_roms[sp298_PC];
                sp298_PC += 1;
                
                break;
            }

            // RLA
            /**
            * The contents of A are rotated left 1 bit position through the
            * Carry flag. The previous contents of the Carry flag are copied
            * to bit 0.
            * S, Z, P/V are not affected.
            * H, N are reset.
            * C is data from bit 7 of A.
            */
            case SPEC_HEX_OP_RLA: // 0x17
            {
                s32 sp270;
                
                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp270 = (s32) s0_reg_A >> 7;
                s0_reg_A = ((s0_reg_A << 1) | (s1_reg_F & 1));
                s1_reg_F = ((s1_reg_F & 0xC4) | (s0_reg_A & 0x28) | sp270);
                
                break;
            }

            // JR NN
            /***
            * This instruction provides for unconditional branching
            * to other segments of a program. The value of displacement E is
            * added to PC and the next instruction is fetched from the location
            * designated by the new contents of the PC. This jump is measured
            * from the address of the instruction op code and contains a range
            * of –126 to +129 bytes. The assembler automatically adjusts for
            * the twice incremented PC.
            */
            case SPEC_HEX_OP_JR_NN: // 0x18
            {
                s32 sp26C;
                
                sp28C_clock += SPEC_CPU_CYCLES(7);
                sp26C = (s8)ptr_spectrum_roms[sp298_PC];
                sp298_PC += sp26C + 1;
                if(1);
                sp28C_clock += SPEC_CPU_CYCLES(5);
             
                break;
            }

            // ADD HL, DE
            /**
            * The contents of DE are added to the contents of HL and
            * the result is stored in HL.
            * S, Z, P/V are not affected.
            * H is set if carry from bit 11; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 15; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_HL_DE: // 0x19
            {               
                struct reg16_2 sp268;
                
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_ED_ADD_16_c_ALIGN32(sp268, s6_reg_H, s7_reg_L, s4_reg_D, s5_reg_E, s1_reg_F);
                }
                else
                {
                    SPEC_M_ED_ADD_16_INDEXED(s4_reg_D, s5_reg_E, s1_reg_F);
                }
                
                break;
            }

            // LD A, (DE)
            /***
            * The contents of the memory location specified by DE are loaded to A.
            */
            case SPEC_HEX_OP_LD_A_pDEp: // 0x1A
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s0_reg_A = ptr_spectrum_roms[SPEC_MK_16(s4_reg_D, s5_reg_E)];

                break;
            }

            // DEC DE
            /***
            * The contents of register pair DE are decremented.
            */
            case SPEC_HEX_OP_DEC_DE: // 0x1B
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                if (s5_reg_E-- == 0)
                {
                    s4_reg_D--;
                }

                break;
            }

            // INC E
            /***
            * Register E is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_E: // 0x1C
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_INC(s5_reg_E, s1_reg_F);

                break;
            }

            // DEC E
            /***
            * Register E is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_E: // 0x1D
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                SPEC_M_DEC(s5_reg_E, s1_reg_F);

                break;
            }

            // LD E, NN
            /***
            * The 8-bit integer N is loaded to E.
            */
            case SPEC_HEX_OP_LD_E_NN: // 0x1E
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                s5_reg_E = ptr_spectrum_roms[sp298_PC];
                sp298_PC += 1;

                break;
            }

            // RRA
            /***
            * The contents of A are rotated right 1 bit position through the
            * Carry flag. The previous contents of the Carry flag are copied
            * to bit 7.
            * S, Z, P/V are not affected.
            * H, N are reset.
            * C is data from bit 0 of A.
            */
            case SPEC_HEX_OP_RRA: // 0x1F
            {
                s32 sp260;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp260 = s0_reg_A & 1;

                s0_reg_A = (((s32) s0_reg_A >> 1) | (s1_reg_F << 7));
                s1_reg_F = ((s1_reg_F & 0xC4) | (s0_reg_A & 0x28) | sp260);

                break;
            }

            // JR NZ, NN
            /***
            * This instruction provides for conditional branching to
            * other segments of a program depending on the results of a test
            * (Z flag is not set). If the test evaluates to *true*, the value of displacement
            * E is added to PC and the next instruction is fetched from the
            * location designated by the new contents of the PC. The jump is
            * measured from the address of the instruction op code and contains
            * a range of –126 to +129 bytes. The assembler automatically adjusts
            * for the twice incremented PC.
            */
            case SPEC_HEX_OP_JR_NZ_NN: // 0x20
            {
                s32 sp25C;

                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (s1_reg_F & 0x40)
                {
                    sp298_PC += 1;
                }
                else
                {
                    sp25C = (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC += sp25C + 1;
                    sp28C_clock += SPEC_CPU_CYCLES(5);
                }

                break;
            }

            // LD HL, HHLL
            /***
             * The 16-bit integer value is loaded to the HL register pair.
            */
            case SPEC_HEX_OP_LD_HL_HHLL: // 0x21
            {
                sp28C_clock += SPEC_CPU_CYCLES(0xa);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L = ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                    s6_reg_H = ptr_spectrum_roms[sp298_PC];
                    sp298_PC++;
                }
                else
                {
                    if (sp287_index_mode == 1)
                    {
                        sp296_IX = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                    }
                    else
                    {
                        sp294_IY = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                    }

                    sp298_PC += 2;
                }

                break;
            }

            // LD (HHLL), HL
            /***
            * The contents of the low-order portion of HL (L) are loaded to memory
            * address (NN), and the contents of the high-order portion of HL (H)
            * are loaded to the next highest memory address(NN + 1).
            */
            case SPEC_HEX_OP_LD_pHHLLp_HL: // 0x22
            {
                u16 sp25A;

                sp28C_clock += SPEC_CPU_CYCLES(0x10);

                sp25A = SPEC_MK_16((ptr_spectrum_roms[sp298_PC + 1]), ptr_spectrum_roms[sp298_PC]);
                sp298_PC += 2;

                if (sp287_index_mode == 0)
                {
                    SPEC_M_MEM_WRITE(sp25A, s7_reg_L);
                    SPEC_M_MEM_WRITE(sp25A + 1, s6_reg_H);
                }
                else if (sp287_index_mode == 1)
                {
                    SPEC_M_MEM_WRITE(sp25A, sp296_IX);
                    SPEC_M_MEM_WRITE(sp25A + 1, ((s32) sp296_IX >> 8));
                }
                else
                {
                    SPEC_M_MEM_WRITE(sp25A, sp294_IY);
                    SPEC_M_MEM_WRITE(sp25A + 1, ((s32) sp294_IY >> 8));
                }

                break;
            }

            // INC HL
            /***
            * The contents of register pair HL are incremented.
            */
            case SPEC_HEX_OP_INC_HL: // 0x23
            {
                sp28C_clock += SPEC_CPU_CYCLES(6);

                if (sp287_index_mode == 0)
                {
                    s7_reg_L++;
                    if (s7_reg_L == 0)
                    {
                        s6_reg_H++;
                    }
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX += 1;
                }
                else
                {
                    sp294_IY += 1;
                }

                break;
            }

            // INC H
            /***
            * Register H is incremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if carry from bit 3; otherwise, it is reset.
            * P/V is set if r was 7Fh before operation; otherwise, it is reset.
            * N is reset.
            * C is not affected.
            */
            case SPEC_HEX_OP_INC_H: // 0x24
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_INC(s6_reg_H, s1_reg_F);
                }
                else
                {
                    u8 sp259;

                    sp259 = SPEC_XM_GET_INDEX_R() >> 8;

                    SPEC_M_INC(sp259, s1_reg_F);

                    if (sp287_index_mode == 1)
                    {
                        sp296_IX = SPEC_MK_16b(sp259, sp296_IX);
                    }
                    else
                    {
                        sp294_IY = SPEC_MK_16b(sp259, sp294_IY);
                    }
                }

                break;
            }

            // DEC H
            /***
            * Register H is decremented.
            * S is set if result is negative; otherwise, it is reset.
            * Z is set if result is 0; otherwise, it is reset.
            * H is set if borrow from bit 4, otherwise, it is reset.
            * P/V is set if m was 80h before operation; otherwise, it is reset.
            * N is set.
            * C is not affected.
            */
            case SPEC_HEX_OP_DEC_H: // 0x25
            {
                sp28C_clock += SPEC_CPU_CYCLES(4);

                if (sp287_index_mode == 0)
                {
                    SPEC_M_DEC(s6_reg_H, s1_reg_F);
                }
                else
                {
                    u8 sp258;

                    sp258 = SPEC_XM_GET_INDEX_R() >> 8;
                    
                    SPEC_M_DEC(sp258, s1_reg_F);

                    if (sp287_index_mode == 1)
                    {
                        sp296_IX = SPEC_MK_16b(sp258, sp296_IX);
                    }
                    else
                    {
                        sp294_IY = SPEC_MK_16b(sp258, sp294_IY);
                    }
                }

                break;
            }

            // LD H, NN
            /***
            * The 8-bit integer N is loaded to H.
            */
            case SPEC_HEX_OP_LD_H_NN: // 0x26
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (sp287_index_mode == 0)
                {
                    s6_reg_H = ptr_spectrum_roms[sp298_PC];
                }
                else if (sp287_index_mode == 1)
                {
                    sp296_IX = (ptr_spectrum_roms[sp298_PC] << 8) | (sp296_IX & 0xFF);
                }
                else
                {
                    sp294_IY = (ptr_spectrum_roms[sp298_PC] << 8) | (sp294_IY & 0xFF);
                }

                sp298_PC += 1;

                break;
            }

            // DAA
            /***
            * This instruction conditionally adjusts A for BCD addition
            * and subtraction operations. For addition(ADD, ADC, INC) or
            * subtraction(SUB, SBC, DEC, NEG), the following table indicates
            * the operation being performed:
            * ====================================================
            * |Oper.|C before|Upper|H before|Lower|Number|C after|
            * |     |DAA     |Digit|Daa     |Digit|Added |Daa    |
            * ====================================================
            * | ADD |   0    | 9-0 |   0    | 0-9 |  00  |   0   |
            * |     |   0    | 0-8 |   0    | A-F |  06  |   0   |
            * |     |   0    | 0-9 |   1    | 0-3 |  06  |   0   |
            * |     |   0    | A-F |   0    | 0-9 |  60  |   1   |
            * ----------------------------------------------------
            * | ADC |   0    | 9-F |   0    | A-F |  66  |   1   |
            * ----------------------------------------------------
            * | INC |   0    | A-F |   1    | 0-3 |  66  |   1   |
            * |     |   1    | 0-2 |   0    | 0-9 |  60  |   1   |
            * |     |   1    | 0-2 |   0    | A-F |  66  |   1   |
            * |     |   1    | 0-3 |   1    | 0-3 |  66  |   1   |
            * ----------------------------------------------------
            * | SUB |   0    | 0-9 |   0    | 0-9 |  00  |   0   |
            * ----------------------------------------------------
            * | SBC |   0    | 0-8 |   1    | 6-F |  FA  |   0   |
            * ----------------------------------------------------
            * | DEC |   1    | 7-F |   0    | 0-9 |  A0  |   1   |
            * ----------------------------------------------------
            * | NEG |   1    | 6-7 |   1    | 6-F |  9A  |   1   |
            * ====================================================
            * S is set if most-significant bit of the A is 1 after an
            * operation; otherwise, it is reset.
            * Z is set if A is 0 after an operation; otherwise, it is reset.
            * H: see the DAA instruction table.
            * P/V is set if A is at even parity after an operation;
            * otherwise, it is reset.
            * N is not affected.
            * C: see the DAA instruction table.
            */
            case SPEC_HEX_OP_DAA: // 0x27
            {
                u8 sp257;
                u8 sp256;

                sp28C_clock += SPEC_CPU_CYCLES(4);

                sp256 = s1_reg_F & 1;
                sp257 = 0;

                if ((s1_reg_F & 0x10) || ((s0_reg_A & 0xF) >= 0xA))
                {
                    sp257 = 6;
                }

                if ((s1_reg_F & 1) || (((s32) s0_reg_A >> 4) >= 0xA))
                {
                    sp257 |= 0x60;
                }

                if (s1_reg_F & 2)
                {
                    SPEC_M_SUB(s0_reg_A, sp257, s1_reg_F);
                }
                else
                {
                    if (((s32) s0_reg_A >= 0x91) && ((s0_reg_A & 0xF) >= 0xA))
                    {
                        sp257 |= 0x60;
                    }

                    SPEC_M_ADD(s0_reg_A, sp257, s1_reg_F);
                }

                s1_reg_F = (ptr_pc_keyboard_table_alloc[s0_reg_A] | ((s1_reg_F | sp256) & 0xFB));

                break;
            }

            // JR Z, NN
            /***
            * This instruction provides for conditional branching to
            * other segments of a program depending on the results of a test
            * (Z flag is set). If the test evaluates to *true*, the value of displacement
            * E is added to PC and the next instruction is fetched from the
            * location designated by the new contents of the PC. The jump is
            * measured from the address of the instruction op code and contains
            * a range of –126 to +129 bytes. The assembler automatically adjusts
            * for the twice incremented PC.
            */
            case SPEC_HEX_OP_JR_Z_NN: // 0x28
            {
                sp28C_clock += SPEC_CPU_CYCLES(7);

                if (s1_reg_F & 0x40)
                {
                    s32 sp248;

                    sp248 = (s8) ptr_spectrum_roms[sp298_PC];
                    sp298_PC += sp248 + 1;
                    if(1);

                    sp28C_clock += SPEC_CPU_CYCLES(5);
                }
                else
                {
                    sp298_PC += 1;
                }

                break;
            }

            // ADD HL, HL
            /***
            * The contents of HL are added to the contents of HL and
            * the result is stored in HL.
            * S, Z, P/V are not affected.
            * H is set if carry from bit 11; otherwise, it is reset.
            * N is reset.
            * C is set if carry from bit 15; otherwise, it is reset.
            */
            case SPEC_HEX_OP_ADD_HL_HL: // 0x29
            {
                u16 sp246;
                
                sp28C_clock += SPEC_CPU_CYCLES(0xb);

                if (sp287_index_mode == 0)
                {
                    if (!sp287_index_mode)
                    {
                        SPEC_M_ED_ADD_16(sp246, s6_reg_H, s7_reg_L, s6_reg_H, s7_reg_L, s1_reg_F);
                    }
                    else
                    {
                        SPEC_M_ED_ADD_16_INDEXED(s6_reg_H, s7_reg_L, s1_reg_F);
                    }
                }
                else if (sp287_index_mode == 1)
                {
                    if (!sp287_index_mode)
                    {
                        SPEC_M_ED_ADD_16_b_ALIGN32(s6_reg_H, s7_reg_L, (sp296_IX >> 8), (sp296_IX & 0xff) , s1_reg_F);
                    }
                    else
                    {
                        SPEC_M_ED_ADD_16_INDEXED( ((s32) sp296_IX >> 8), (sp296_IX & 0xff), s1_reg_F);
                    }
                }
                else
                {
                    if (!sp287_index_mode)
                    {
                        SPEC_M_ED_ADD_16_b_ALIGN32(s6_reg_H, s7_reg_L,  (sp294_IY >> 8), (sp294_IY & 0xff), s1_reg_F);
                    }
                    else
                    {
                        SPEC_M_ED_ADD_16_INDEXED(((s32) sp294_IY >> 8), (sp294_IY & 0xff), s1_reg_F);
                    }
                }

                break;
            }

            // LD HL, (HHLL)
            /***
            * The contents of memory address (NN) are loaded to the
            * low-order portion of HL (L), and the contents of the next
            * highest memory address (NN + 1) are loaded to the high-order
            * portion of HL (H).
            */
            case SPEC_HEX_OP_LD_HL_pHHLLp: // 0x2A
