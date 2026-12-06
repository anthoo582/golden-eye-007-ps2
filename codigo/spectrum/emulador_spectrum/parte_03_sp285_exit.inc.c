
    while (sp28C_clock < sp280_unk_clock || sp285_exit == 0)
    {
        sp287_index_mode = sp286_next_index_mode;
        sp286_next_index_mode = 0;
        sp285_exit = 1;

        sp284_current_byte = ptr_spectrum_roms[sp298_PC];

        sp298_PC++;
        sp288_unk_R++;
