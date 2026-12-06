#if ((1)) /* continuacion */
#define sfx_emit_from_pad(channel_num, pad, vol_decay_time60) \
        sfx_emit_from_pad_ID, \
        channel_num, \
        CharArrayFrom16Rev(pad), \
        CharArrayFrom16Rev(vol_decay_time60),

/*=============================================================================
// name: sfx_set_channel_volume
// command id: C7
// info: set occupied sfx channel's volume
//=============================================================================
// note: time argument is number of ticks to fade between current volume to
// target volume. volume argument is signed. range is 0x0000-0x7FFF
//===========================================================================*/
#define sfx_set_channel_volume_ID 0xC7
#define sfx_set_channel_volume_LENGTH 0x06
#define sfx_set_channel_volume(channel_num, target_volume, transition_time60) \
        sfx_set_channel_volume_ID, \
        channel_num, \
        CharArrayFrom16Rev(target_volume), \
        CharArrayFrom16Rev(transition_time60),

/*=============================================================================
// name: sfx_fade_channel_volume
// command id: C8
// info: fade out occupied sfx channel's volume by volume percent
//=============================================================================
// note: time argument is number of ticks to fade between current volume to
// target volume. volume argument is signed. range is 0x0000-0x7FFF (0-100%)
//===========================================================================*/
#define sfx_fade_channel_volume_ID 0xC8
#define sfx_fade_channel_volume_LENGTH 0x06
#define sfx_fade_channel_volume(channel_num, fade_volume_percent, fade_time60) \
        sfx_fade_channel_volume_ID, \
        channel_num, \
        CharArrayFrom16Rev(fade_volume_percent), \
        CharArrayFrom16Rev(fade_time60),

/*=============================================================================
// name: sfx_stop_channel
// command id: C9
// info: stop playing sfx in occupied sfx channel
//===========================================================================*/
#define sfx_stop_channel_ID 0xC9
#define sfx_stop_channel_LENGTH 0x02
#define sfx_stop_channel(channel_num) \
        sfx_stop_channel_ID, \
        channel_num,

/*=============================================================================
// name: if_sfx_channel_volume_less_than
// command id: CA
// info: if sfx channel's volume is < volume argument, goto label
//=============================================================================
// note: if sfx channel is free (no audio playing), goto label. volume argument
// is signed. range is 0x0000-0x7FFF
//===========================================================================*/
#define if_sfx_channel_volume_less_than_ID 0xCA
#endif /* bloque partido */
#if (1) /* continuacion */
#define if_sfx_channel_volume_less_than_LENGTH 0x05
#define if_sfx_channel_volume_less_than(channel_num, volume, label) \
        if_sfx_channel_volume_less_than_ID, \
        channel_num, \
        CharArrayFrom16Rev(volume), \
        label,

/*=============================================================================
// name: vehicle_start_path
// command id: CB
// info: makes vehicle follow a predefined path within setup
//===========================================================================*/
#define vehicle_start_path_ID 0xCB
#define vehicle_start_path_LENGTH 0x02
#define vehicle_start_path(path_num) \
        vehicle_start_path_ID, \
        path_num,

/*=============================================================================
// name: vehicle_speed
// command id: CC
// info: sets vehicle speed, usually paired with command CB
//=============================================================================
// note: arguments are unsigned. 1000 units = 1 meter per second travel speed.
// acceleration_time60 is number of game ticks to reach top speed (lower = faster)
//===========================================================================*/
#define vehicle_speed_ID 0xCC
#define vehicle_speed_LENGTH 0x05
#define vehicle_speed(top_speed, acceleration_time60) \
        vehicle_speed_ID, \
        CharArrayFrom16Rev(top_speed), \
        CharArrayFrom16Rev(acceleration_time60),

/*=============================================================================
// name: aircraft_rotor_speed
// command id: CD
// info: sets aircraft's rotor speed
//=============================================================================
// note: arguments are unsigned. argument scale is 10 units per degree, per tick.
// acceleration_time60 is number of game ticks to reach top speed (lower = faster)
//===========================================================================*/
#define aircraft_rotor_speed_ID 0xCD
#define aircraft_rotor_speed_LENGTH 0x05
#define aircraft_rotor_speed(rotor_speed, acceleration_time60) \
        aircraft_rotor_speed_ID, \
        CharArrayFrom16Rev(rotor_speed), \
        CharArrayFrom16Rev(acceleration_time60),

/*=============================================================================
// name: if_camera_is_in_intro
// command id: CE
// info: if camera mode equal to INTRO_CAM/FADESWIRL_CAM (viewing mission intro),
//       goto label
//=============================================================================
// note: if setup lacks intro camera structs, intro will be skipped
//===========================================================================*/
#define if_camera_is_in_intro_ID 0xCE
#define if_camera_is_in_intro_LENGTH 0x02
#define if_camera_is_in_intro(label) \
        if_camera_is_in_intro_ID, \
        label,

/*=============================================================================
// name: if_camera_is_in_bond_swirl
// command id: CF
// info: if camera mode equal to SWIRL_CAM (moving to back of bond's head), goto label
//=============================================================================
// note: if setup lacks swirl points, intro swirl will be skipped
//===========================================================================*/
#define if_camera_is_in_bond_swirl_ID 0xCF
#define if_camera_is_in_bond_swirl_LENGTH 0x02
#define if_camera_is_in_bond_swirl(label) \
        if_camera_is_in_bond_swirl_ID, \
        label,

/*=============================================================================
// name: tv_change_screen_bank
// command id: D0
// info: change the screen bank of a tagged tv monitor
//=============================================================================
// note: if tagged object has multiple screens, use screen index argument to set.
//       if tagged object has one screen, screen index is ignored
//===========================================================================*/
#define tv_change_screen_bank_ID 0xD0
#define tv_change_screen_bank_LENGTH 0x04
#define tv_change_screen_bank(object_tag, screen_index, screen_bank) \
        tv_change_screen_bank_ID, \
        object_tag, \
        screen_index, \
        screen_bank,

/*=============================================================================
// name: if_bond_in_tank
// command id: D1
// info: if bond is controlling tank, goto label
//===========================================================================*/
#define if_bond_in_tank_ID 0xD1
#define if_bond_in_tank_LENGTH 0x02
#define if_bond_in_tank(label) \
        if_bond_in_tank_ID, \
        label,

/*=============================================================================
// name: exit_level
// command id: D2
// info: exits the level
//=============================================================================
// note: recommend not to use this command, instead goto GAILIST_END_LEVEL for
// exit cutscene list. retail game has a glitch with hires mode that needs to
// execute this command in a loop, check cuba's 1000 list
//===========================================================================*/
#define exit_level_ID 0xD2
#define exit_level_LENGTH 0x01
#define exit_level \
        exit_level_ID,

/*=============================================================================
// name: camera_return_to_bond
// command id: D3
// info: switch back to first person view
//=============================================================================
// note: unused command, never used in retail game. tagged items within inventory
// will become invalid after command - only weapons are safe. command must have
// 3 ai_sleep commands before executing this command or else engine will crash
// on console (use camera_transition_to_bond). mission time is resumed on return
// to first person view
//===========================================================================*/
#define camera_return_to_bond_ID 0xD3
#define camera_return_to_bond_LENGTH 0x01
#define camera_return_to_bond \
        camera_return_to_bond_ID,

/*=============================================================================
// name: camera_look_at_bond_from_pad
// command id: D4
// info: change view to pad and look at bond
//=============================================================================
// note: command must have a bond_hide_weapons command and 3 ai_sleep commands
// before executing this command or else engine will crash (use camera_transition_from_bond).
// if camera mode is already in third person then you don't need to do the above.
// mission time is paused while in third person
//===========================================================================*/
#define camera_look_at_bond_from_pad_ID 0xD4
#define camera_look_at_bond_from_pad_LENGTH 0x03
#define camera_look_at_bond_from_pad(pad) \
        camera_look_at_bond_from_pad_ID, \
        CharArrayFrom16Rev(pad),

/*=============================================================================
// name: camera_switch
// command id: D5
// info: change view to tagged camera's position and rotation
//=============================================================================
// note: command must have a bond_hide_weapons command and 3 ai_sleep commands
// before executing this command or else engine will crash (use camera_transition_from_bond).
// if camera mode is already in third person then you don't need to do the above.
// only look at bond if flag is set. unused flag may have separated look at bond
// as x/y flags instead of a single flag - for retail unused flag does nothing.
// mission time is paused while in third person
//===========================================================================*/
#define camera_switch_ID 0xD5
#define camera_switch_LENGTH 0x06
#define camera_switch(object_tag, look_at_bond_flag, unused_flag) \
        camera_switch_ID, \
        object_tag, \
        CharArrayFrom16Rev(look_at_bond_flag), \
        CharArrayFrom16Rev(unused_flag),

/*=============================================================================
// name: if_bond_y_pos_less_than
// command id: D6
// info: if bond's y axis position < position argument, goto label
//=============================================================================
// note: checks if bond's y axis is below the provided argument. command uses
// world units. argument is signed and scale is 1:1 to in-game position.
// bond's point of view is accounted for by command (like debug manpos)
//===========================================================================*/
#define if_bond_y_pos_less_than_ID 0xD6
#define if_bond_y_pos_less_than_LENGTH 0x04
#define if_bond_y_pos_less_than(y_pos, label) \
        if_bond_y_pos_less_than_ID, \
        CharArrayFrom16Rev(y_pos), \
        label,

/*=============================================================================
// name: hud_hide_and_lock_controls_and_pause_mission_time
// command id: D7
// info: hide hud elements, lock player control and stop mission time.
//       command is commonly used for exit mission lists
//=============================================================================
// note: argument flag will not hide element on command execution. this is
// needed for dialog/hud countdown while in cinema mode. flags can be combined
// together to show multiple elements. sequential executions of D7 can be used
// to hide more elements, but once an element has been hidden it cannot be shown
// again until command D8 is executed. bond can take damage while in locked state.
// use HUD_# flags for bitfield argument
//===========================================================================*/
#define hud_hide_and_lock_controls_and_pause_mission_time_ID 0xD7
#define hud_hide_and_lock_controls_and_pause_mission_time_LENGTH 0x02
#define hud_hide_and_lock_controls_and_pause_mission_time(bitfield) \
        hud_hide_and_lock_controls_and_pause_mission_time_ID, \
        bitfield,

/*=============================================================================
// name: hud_show_all_and_unlock_controls_and_resume_mission_time
// command id: D8
// info: show all hud elements, unlock player control and resume mission time
//=============================================================================
// note: should only be executed after D7 command
//===========================================================================*/
#define hud_show_all_and_unlock_controls_and_resume_mission_time_ID 0xD8
#define hud_show_all_and_unlock_controls_and_resume_mission_time_LENGTH 0x01
#define hud_show_all_and_unlock_controls_and_resume_mission_time \
        hud_show_all_and_unlock_controls_and_resume_mission_time_ID,

/*=============================================================================
// name: chr_try_teleporting_to_pad
// command id: D9
// info: teleport chr to pad, goto label if successful
//===========================================================================*/
#define chr_try_teleporting_to_pad_ID 0xD9
#define chr_try_teleporting_to_pad_LENGTH 0x05
#define chr_try_teleporting_to_pad(chr_num, pad, label) \
        chr_try_teleporting_to_pad_ID, \
        chr_num, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: screen_fade_to_black
// command id: DA
// info: fades the screen out to black
//=============================================================================
// note: fade duration is 1 second
//===========================================================================*/
#define screen_fade_to_black_ID 0xDA
#define screen_fade_to_black_LENGTH 0x01
#define screen_fade_to_black \
        screen_fade_to_black_ID,

/*=============================================================================
// name: screen_fade_from_black
// command id: DB
// info: fades the screen from black
//=============================================================================
// note: fade duration is 1 second
//===========================================================================*/
#define screen_fade_from_black_ID 0xDB
#define screen_fade_from_black_LENGTH 0x01
#define screen_fade_from_black \
        screen_fade_from_black_ID,

/*=============================================================================
// name: if_screen_fade_completed
// command id: DC
// info: when screen fade has completed (from/to black), goto label
//=============================================================================
// note: fade duration is 1 second
//===========================================================================*/
#define if_screen_fade_completed_ID 0xDC
#define if_screen_fade_completed_LENGTH 0x02
#define if_screen_fade_completed(label) \
        if_screen_fade_completed_ID, \
        label,

/*=============================================================================
// name: chr_hide_all
// command id: DD
// info: hide all characters in level - including bond's third person model.
//       execute this before switching to exit camera or bond will disappear
//=============================================================================
// note: hidden characters will halt their ai list execution until unhidden
//===========================================================================*/
#define chr_hide_all_ID 0xDD
#define chr_hide_all_LENGTH 0x01
#define chr_hide_all \
        chr_hide_all_ID,

/*=============================================================================
// name: chr_show_all
// command id: DE
// info: show all characters previously hidden by command DD
//===========================================================================*/
#define chr_show_all_ID 0xDE
#define chr_show_all_LENGTH 0x01
#define chr_show_all \
        chr_show_all_ID,

/*=============================================================================
// name: door_open_instant
// command id: DF
// info: instantly open tagged door
//=============================================================================
// note: mostly used for cutscenes, doesn't trigger door opening sfx. open tagged
//       door even if locked
//===========================================================================*/
#define door_open_instant_ID 0xDF
#define door_open_instant_LENGTH 0x02
#define door_open_instant(object_tag) \
        door_open_instant_ID, \
        object_tag,

/*=============================================================================
// name: chr_remove_item_in_hand
// command id: E0
// info: remove the item held by hand index
//=============================================================================
// note: does not drop item, instead clears holding item flag for hand index
//===========================================================================*/
#define chr_remove_item_in_hand_ID 0xE0
#define chr_remove_item_in_hand_LENGTH 0x03
#define chr_remove_item_in_hand(chr_num, hand_index) \
        chr_remove_item_in_hand_ID, \
        chr_num, \
        hand_index,

/*=============================================================================
// name: if_number_of_active_players_less_than
// command id: E1
// info: if the number of active players < argument, goto label
//=============================================================================
// note: single player always has a total of active players set to 1
//===========================================================================*/
#define if_number_of_active_players_less_than_ID 0xE1
#define if_number_of_active_players_less_than_LENGTH 0x03
#define if_number_of_active_players_less_than(number, label) \
        if_number_of_active_players_less_than_ID, \
        number, \
        label,

/*=============================================================================
// name: if_bond_item_total_ammo_less_than
// command id: E2
// info: if bond's total ammo for item < ammo_total argument, goto label
//=============================================================================
// note: ammo_total argument is signed. total ammo also accounts for loaded gun
//===========================================================================*/
#define if_bond_item_total_ammo_less_than_ID 0xE2
#define if_bond_item_total_ammo_less_than_LENGTH 0x04
#define if_bond_item_total_ammo_less_than(item_num, ammo_total, label) \
        if_bond_item_total_ammo_less_than_ID, \
        item_num, \
        ammo_total, \
        label,

/*=============================================================================
// name: bond_equip_item
// command id: E3
// info: forces bond to equip an item - only works in first person
//=============================================================================
// note: can be used for any item, even if bond doesn't have it in inventory
//===========================================================================*/
#define bond_equip_item_ID 0xE3
#define bond_equip_item_LENGTH 0x02
#define bond_equip_item(item_num) \
        bond_equip_item_ID, \
        item_num,

/*=============================================================================
// name: bond_equip_item_cinema
// command id: E4
// info: forces bond to equip an item - only works in third person (cinema)
//=============================================================================
// note: can be used for any item, even if bond doesn't have it in inventory
//===========================================================================*/
#define bond_equip_item_cinema_ID 0xE4
#define bond_equip_item_cinema_LENGTH 0x02
#define bond_equip_item_cinema(item_num) \
        bond_equip_item_cinema_ID, \
        item_num,

/*=============================================================================
// name: bond_set_locked_velocity
// command id: E5
// info: forces bond to move in X/Z direction
//=============================================================================
// note: only works when bond has been locked by command D7. used for dam jump.
// argument is signed and scale is 1:1 to in-game position. speed is number of
// world units per tick
//===========================================================================*/
#define bond_set_locked_velocity_ID 0xE5
#define bond_set_locked_velocity_LENGTH 0x03
#define bond_set_locked_velocity(x_speed60, z_speed60) \
        bond_set_locked_velocity_ID, \
        x_speed60, \
        z_speed60,

/*=============================================================================
// name: if_object_in_room_with_pad
// command id: E6
// info: if tagged object in the same room with pad, goto label
//===========================================================================*/
#define if_object_in_room_with_pad_ID 0xE6
#define if_object_in_room_with_pad_LENGTH 0x05
#define if_object_in_room_with_pad(object_tag, pad, label) \
        if_object_in_room_with_pad_ID, \
        object_tag, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_guard_is_firing_and_using_180_range_flag
// command id: E7
// info: if guard is in firing state (ACT_ATTACK) and TARGET_180_RANGE is set, goto label
//===========================================================================*/
#define if_guard_is_firing_and_using_180_range_flag_ID 0xE7
#define if_guard_is_firing_and_using_180_range_flag_LENGTH 0x02
#define if_guard_is_firing_and_using_180_range_flag(label) \
        if_guard_is_firing_and_using_180_range_flag_ID, \
        label,

/*=============================================================================
// name: if_guard_is_firing
// command id: E8
// info: if guard is in firing state (ACT_ATTACK), goto label
//===========================================================================*/
#define if_guard_is_firing_ID 0xE8
#define if_guard_is_firing_LENGTH 0x02
#define if_guard_is_firing(label) \
        if_guard_is_firing_ID, \
        label,

/*=============================================================================
// name: switch_fog_instantly
// command id: E9
// info: instantly switch fog to the next fog's slot
//=============================================================================
// note: this command can't be stopped after executing. level must have a fog
// assigned or will crash!
//===========================================================================*/
#define switch_fog_instantly_ID 0xE9
#define switch_fog_instantly_LENGTH 0x01
#define switch_fog_instantly \
        switch_fog_instantly_ID,

/*=============================================================================
// name: trigger_fade_and_exit_level_on_button_press
// command id: EA
// info: if player pressed any button, fade to black and exit level
//=============================================================================
// note: this command activates a state where game will fade to black when button
// input is detected from controller 1. command does not pause mission time
//===========================================================================*/
#define trigger_fade_and_exit_level_on_button_press_ID 0xEA
#define trigger_fade_and_exit_level_on_button_press_LENGTH 0x01
#define trigger_fade_and_exit_level_on_button_press \
        trigger_fade_and_exit_level_on_button_press_ID,

/*=============================================================================
// name: if_bond_is_dead
// command id: EB
// info: if bond has died/been killed, goto label
//===========================================================================*/
#define if_bond_is_dead_ID 0xEB
#define if_bond_is_dead_LENGTH 0x02
#define if_bond_is_dead(label) \
        if_bond_is_dead_ID, \
        label,

/*=============================================================================
// name: bond_disable_damage_and_pickups
// command id: EC
// info: disables bond damage and ability to pick up items
//=============================================================================
// note: commonly used for level exit ai lists - prevents bond dying after
//       triggering exit cutscene. use command F3 to check if flag is set on
//===========================================================================*/
#define bond_disable_damage_and_pickups_ID 0xEC
#define bond_disable_damage_and_pickups_LENGTH 0x01
#define bond_disable_damage_and_pickups \
        bond_disable_damage_and_pickups_ID,

/*=============================================================================
// name: bond_hide_weapons
// command id: ED
// info: set bond's left/right weapons to be invisible
//===========================================================================*/
#define bond_hide_weapons_ID 0xED
#define bond_hide_weapons_LENGTH 0x01
#define bond_hide_weapons \
        bond_hide_weapons_ID,

/*=============================================================================
// name: camera_orbit_pad
// command id: EE
// info: change view to orbit a pad with set speed
//=============================================================================
// note: command must have a bond_hide_weapons command and 3 ai_sleep commands
// before executing this command or else engine will crash (use camera_transition_from_bond).
// if camera mode is already in third person then you don't need to do the above.
// arguments:
// lat_distance: camera distance from pad, 100 units per meter. argument is unsigned
// vert_distance: camera distance from pad, 100 units per meter. argument is signed
// orbit_speed: speed to orbit around pad, argument is signed. unit format uses
//              compass direction like target commands (14-17). generally stick
//              to a low range as it is used for delta timing (0100-FF00)
// pad: pad for camera to target and orbit around
// y_pos_offset: offset the relative y position for pad (boom/jib), argument is signed
// initial_rotation: uses compass direction like target commands (14-17)
//                   but inverted - hex N: 0000 E: C000 S: 8000: W: 4000
// mission time is paused while in third person
//===========================================================================*/
#define camera_orbit_pad_ID 0xEE
#define camera_orbit_pad_LENGTH 0x0D
#define camera_orbit_pad(lat_distance, vert_distance, orbit_speed60, pad, y_pos_offset, initial_rotation) \
        camera_orbit_pad_ID, \
        CharArrayFrom16Rev(lat_distance), \
        CharArrayFrom16Rev(vert_distance), \
        CharArrayFrom16Rev(orbit_speed60), \
        CharArrayFrom16Rev(pad), \
        CharArrayFrom16Rev(y_pos_offset), \
        CharArrayFrom16Rev(initial_rotation),

/*=============================================================================
// name: credits_roll
// command id: EF
// info: trigger credits crawl
//=============================================================================
// note: credits text and positions are stored in setup intro struct
//===========================================================================*/
#define credits_roll_ID 0xEF
#define credits_roll_LENGTH 0x01
#define credits_roll \
        credits_roll_ID,

/*=============================================================================
// name: if_credits_has_completed
// command id: F0
// info: credits crawl has finished, goto label
//===========================================================================*/
#define if_credits_has_completed_ID 0xF0
#define if_credits_has_completed_LENGTH 0x02
#define if_credits_has_completed(label) \
        if_credits_has_completed_ID, \
        label,

/*=============================================================================
// name: if_objective_all_completed
// command id: F1
// info: if all objectives for current difficulty has been completed, goto label
//=============================================================================
// note: uses objective difficulty settings within setup, briefing file settings
//       are not referenced. ensure both setup and briefing files are consistent
//===========================================================================*/
#define if_objective_all_completed_ID 0xF1
#define if_objective_all_completed_LENGTH 0x02
#define if_objective_all_completed(label) \
        if_objective_all_completed_ID, \
        label,

/*=============================================================================
// name: if_folder_actor_is_equal
// command id: F2
// info: if current bond equal to folder actor index, goto label
//=============================================================================
// note: in retail release only index 0 works. originally this would have checked
// which bond (brosnan/connery/moore/dalton) is currently used, with each briefing
// folder using a different bond likeness in-game. however rare didn't have the
// license to use the other actor's faces so this feature was removed.
// command is only used for cuba (credits)
//===========================================================================*/
#define if_folder_actor_is_equal_ID 0xF2
#define if_folder_actor_is_equal_LENGTH 0x03
#define if_folder_actor_is_equal(bond_actor_index, label) \
        if_folder_actor_is_equal_ID, \
        bond_actor_index, \
        label,

/*=============================================================================
// name: if_bond_damage_and_pickups_disabled
// command id: F3
// info: if bond damage and ability to pick up items disabled, goto label
//=============================================================================
// note: used to check when bond has exited level, usually to stop guards from
//       spawning during mission cinema. use command EC to set state on
//===========================================================================*/
#define if_bond_damage_and_pickups_disabled_ID 0xF3
#define if_bond_damage_and_pickups_disabled_LENGTH 0x02
#define if_bond_damage_and_pickups_disabled(label) \
        if_bond_damage_and_pickups_disabled_ID, \
        label,

/*=============================================================================
// name: music_xtrack_play
// command id: F4
// info: play level's x track for duration
//=============================================================================
// note: seconds arguments are unsigned, available music slots range is 0-3.
// stopped duration argument is used by command F5. when using F5 to stop a music
// slot, the xtrack will continue to play until this or total time reaches 0.
// if you don't want this to happen, set the seconds stopped duration argument to 0
//===========================================================================*/
#define music_xtrack_play_ID 0xF4
#define music_xtrack_play_LENGTH 0x04
#define music_xtrack_play(music_slot, seconds_stopped_duration, seconds_total_duration) \
        music_xtrack_play_ID, \
        music_slot, \
        seconds_stopped_duration, \
        seconds_total_duration,

/*=============================================================================
// name: music_xtrack_stop
// command id: F5
// info: stop currently playing x track in slot
//=============================================================================
// note: music slots range is 0-3. use slot -1 to stop all xtrack slots instantly.
// when stopping a music slot, it will let the track continue to play until the
// seconds stopped duration time or total time (set by command F4) reaches zero.
// this is ignored when using music slot -1
//===========================================================================*/
#define music_xtrack_stop_ID 0xF5
#define music_xtrack_stop_LENGTH 0x02
#define music_xtrack_stop(music_slot) \
        music_xtrack_stop_ID, \
        music_slot,

/*=============================================================================
// name: trigger_explosions_around_bond
// command id: F6
// info: triggers explosions around the player, will continue forever
//=============================================================================
// note: does not trigger level exit or killed in action state
//===========================================================================*/
#define trigger_explosions_around_bond_ID 0xF6
#define trigger_explosions_around_bond_LENGTH 0x01
#define trigger_explosions_around_bond \
        trigger_explosions_around_bond_ID,

/*=============================================================================
// name: if_killed_civilians_greater_than
// command id: F7
// info: if total civilians killed > argument, goto label
//=============================================================================
// note: guards flagged with CHRFLAG_COUNT_DEATH_AS_CIVILIAN will count towards
//       total when killed. usually set for scientists/civilians/innocent NPCs
//===========================================================================*/
#define if_killed_civilians_greater_than_ID 0xF7
#define if_killed_civilians_greater_than_LENGTH 0x03
#define if_killed_civilians_greater_than(civilians_killed, label) \
        if_killed_civilians_greater_than_ID, \
        civilians_killed, \
        label,

/*=============================================================================
// name: if_chr_was_shot_since_last_check
// command id: F8
// info: if chr was shot since last check, goto label
//=============================================================================
// note: checks chr->chrflags if CHRFLAG_WAS_HIT is set. if true, unset flag and
//       goto label. CHRFLAG_WAS_HIT is set even if guard is invincible
//===========================================================================*/
#define if_chr_was_shot_since_last_check_ID 0xF8
#define if_chr_was_shot_since_last_check_LENGTH 0x03
#define if_chr_was_shot_since_last_check(chr_num, label) \
        if_chr_was_shot_since_last_check_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: bond_killed_in_action
// command id: F9
// info: sets briefing status to killed in action, automatic mission failure
//=============================================================================
// note: does not kill the player, only changes the mission status
//===========================================================================*/
#define bond_killed_in_action_ID 0xF9
#define bond_killed_in_action_LENGTH 0x01
#define bond_killed_in_action \
        bond_killed_in_action_ID,

/*=============================================================================
// name: guard_raises_arms
// command id: FA
// info: makes guard raise their arms for half a second
//===========================================================================*/
#define guard_raises_arms_ID 0xFA
#define guard_raises_arms_LENGTH 0x01
#define guard_raises_arms \
        guard_raises_arms_ID,

/*=============================================================================
// name: gas_leak_and_fade_fog
// command id: FB
// info: trigger gas leak event and slowly transition fog to the next fog's slot
//=============================================================================
// note: this command triggers a gas leak. for the level egypt, this command
// will not trigger a gas leak, but instead will only transition the fog.
// this command can't be stopped after executing. level must have a fog assigned
// or will crash!
//===========================================================================*/
#define gas_leak_and_fade_fog_ID 0xFB
#define gas_leak_and_fade_fog_LENGTH 0x01
#define gas_leak_and_fade_fog \
        gas_leak_and_fade_fog_ID,

/*=============================================================================
// name: object_rocket_launch
// command id: FC
// info: launch a tagged object like a rocket
//=============================================================================
// note: if tagged object can't be turned upright, object will be destroyed instead.
//       can be used to drop attached props
//===========================================================================*/
#define object_rocket_launch_ID 0xFC
#define object_rocket_launch_LENGTH 0x02
#define object_rocket_launch(object_tag) \
        object_rocket_launch_ID, \
        object_tag,

#endif
