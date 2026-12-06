
s32 get_debug_do_draw_bg(void) {
#if defined(LEFTOVERDEBUG)
    return debug_do_draw_bg;
#else
    return 1;
#endif
}

s32 get_debug_do_draw_obj(void) {
#if defined(LEFTOVERDEBUG)
    return debug_do_draw_obj;
#else
    return 1;
#endif
}

s32 get_debug_stanhit_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_stanhit_flag;
#else
    return 0;
#endif
}

s32 get_debug_stanregion_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_stanregion_flag;
#else
    return 0;
#endif
}

s32 get_debug_stan_problems_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_stan_problems_flag;
#else
    return 0;
#endif
}

s32 get_debug_man_pos_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_man_pos_flag;
#else
    return 0;
#endif
}

s32 get_debug_testingmanpos_flag(void) {
#if defined(LEFTOVERDEBUG)
    return g_DebugManPos;
#else
    return 0;
#endif
}

void set_debug_testingmanpos_flag(s32 flag) {
#if defined(LEFTOVERDEBUG)
    g_DebugManPos = flag;
#endif
}

s32 get_debug_joy2skyedit_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_joy2skyedit_flag;
#else
    return 0;
#endif
}

s32 get_debug_joy2hitsedit_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_joy2hitsedit_flag;
#else
    return 0;
#endif
}

s32 get_debug_joy2detailedit_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_joy2detailedit_flag;
#else
    return 0;
#endif
}

s32 get_debug_explosioninfo_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_explosioninfo_flag;
#else
    return 0;
#endif
}

s32 debugIsRoomStateDebugEnabled(void) {
#if defined(LEFTOVERDEBUG)
    return debug_prroomloads_flag;
#else
    return 0;
#endif
}

// Get Current Status of VisCVG (True/False)
s32 get_debug_VisCVG_flag(void) {
    return debug_VisCVG_flag;
}

// Set VisCVG (True/False)
void set_debug_VisCVG_flag(s32 flag) {
    debug_VisCVG_flag = flag;
}


s32 get_debug_007_unlock_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_007_unlock_flag;
#else
    return 0;
#endif
}

s32 get_debug_enable_agent_levels_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_enable_agent_levels_flag;
#else
    return 0;
#endif
}

s32 get_debug_enable_all_levels_flag(void) {
#if defined(LEFTOVERDEBUG)
    return debug_enable_all_levels_flag;
#else
    return 0;
#endif
}





#if !defined(LEFTOVERDEBUG)
s32 get_debug_chrnum_flag(void) {
    return 0;
}
s32 get_debug_gunwatchpos_flag(void) {
    return 0;
}
s32  get_debug_profile_flag(void) {
    return 0;
}
s32 get_debug_taskgrab_val(void) {
    return 0;
}
void func_7F0904C0(void)
{
    // removed
}
void func_7F0904C8(void)
{
    // removed
}
s32 get_debug_fast_bond_flag(void) {
    return debug_fast_bond_flag;
}
void set_debug_fast_bond_flag(s32 flag) {
    debug_fast_bond_flag = flag;
}
s32 get_debug_all_obj_complete_flag(void) {
    return 0;
}
s32 get_debug_portal_flag(void) {
    return 0;
}
void func_7F0904F8(s32 arg0)
{
    // removed
}
#endif


#if defined(LEFTOVERDEBUG)
s32 get_debug_fast_bond_flag(void) {
    return debug_fast_bond_flag;
}
#endif

#if defined(LEFTOVERDEBUG)
void set_debug_fast_bond_flag(s32 flag) {
    debug_fast_bond_flag = flag;
}
#endif

#if defined(LEFTOVERDEBUG)
s32 get_debug_all_obj_complete_flag(void) {
    return debug_all_obj_complete_flag;
}
#endif

#if defined(LEFTOVERDEBUG)
s32 get_debug_portal_flag(void) {
    return debug_portal_flag;
}
#endif

#if defined(LEFTOVERDEBUG)
s32 get_debug_chrnum_flag(void) {
    return debug_chrnum_flag;
}
#endif

#if defined(LEFTOVERDEBUG)
s32 get_debug_gunwatchpos_flag(void) {
    return debug_gunwatchpos_flags;
}
#endif

#if defined(LEFTOVERDEBUG)
s32  get_debug_profile_flag(void) {
    return debug_profile_flag;
}
#endif

#if defined(LEFTOVERDEBUG)
s32 get_debug_taskgrab_val(void) {
    return debug_enable_taskgrab_flag;
}
#endif



