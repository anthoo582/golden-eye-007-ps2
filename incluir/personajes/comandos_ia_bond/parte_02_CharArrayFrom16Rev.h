
#if 1


/*=============================================================================
// ai commands macros and information
//=============================================================================
// name and description per command, please read carefully when creating new
// ai lists. ensure that you don't cause loops without a ai_sleep command or else
// command parser will never release and game will softlock
//===========================================================================*/

/*=============================================================================
// name: goto_next
// command id: 00
// info: goto the next label (command 02) - skips all commands between command
//       and goto label - continues executing after found label
//===========================================================================*/
#define goto_next_ID 0x00
#define goto_next_LENGTH 0x02
#define goto_next(label) \
        goto_next_ID, \
        label,

/*=============================================================================
// name: goto_first
// command id: 01
// info: like goto_next, but it starts scanning label from start of list
//===========================================================================*/
#define goto_first_ID 0x01
#define goto_first_LENGTH 0x02
#define goto_first(label) \
        goto_first_ID, \
        label,

/*=============================================================================
// name: label
// command id: 02
// info: label marker for ai list - used for all commands that return true
//===========================================================================*/
#define label_ID 0x02
#define label_LENGTH 0x02
#define label(id) \
        label_ID, \
        id,

/*=============================================================================
// name: ai_sleep
// command id: 03
// info: halt the ai list - frees engine to start executing next ai list until
//       all lists have been executed for game tick.
//=============================================================================
// note: offscreen/idle guards will take 14 game ticks instead of 1 tick on ai_sleep
//===========================================================================*/
#define ai_sleep_ID 0x03
#define ai_sleep_LENGTH 0x01
#define ai_sleep \
        ai_sleep_ID,

/*=============================================================================
// name: ai_list_end
// command id: 04
// info: used for ai list parser to check when list ends
//=============================================================================
// note: not recommended to execute this command - to finish a list create an
// infinite loop (goto_loop_infinite) or jump to GAILIST_DEAD_AI when list has
// finished tasks
//===========================================================================*/
#define ai_list_end_ID 0x04
#define ai_list_end_LENGTH 0x01
#define ai_list_end \
        ai_list_end_ID,

/*=============================================================================
// name: jump_to_ai_list
// command id: 05
// info: set chr num's current ai list program counter to beginning of a list
//=============================================================================
// note: not recommended to goto an obj list (10XX)
//===========================================================================*/
#define jump_to_ai_list_ID 0x05
#define jump_to_ai_list_LENGTH 0x04
#define jump_to_ai_list(chr_num, ai_list) \
        jump_to_ai_list_ID, \
        chr_num, \
        CharArrayFrom16Rev(ai_list),

/*=============================================================================
// name: set_return_ai_list
// command id: 06
// info: store a list ptr in current chr struct - used for command 07 return
//=============================================================================
// note: not recommended to set stored list to an obj list (10XX)
//===========================================================================*/
#define set_return_ai_list_ID 0x06
#define set_return_ai_list_LENGTH 0x03
#define set_return_ai_list(ai_list) \
        set_return_ai_list_ID, \
        CharArrayFrom16Rev(ai_list),

/*=============================================================================
// name: jump_to_return_ai_list
// command id: 07
// info: jump the return ai list set in chr struct - pointer set by command 06.
//       used for subroutine lists. if list pointer isn't set, game will crash
//=============================================================================
// note: after return, set chr->aioffset to top of ai list
//===========================================================================*/
#define jump_to_return_ai_list_ID 0x07
#define jump_to_return_ai_list_LENGTH 0x01
#define jump_to_return_ai_list \
        jump_to_return_ai_list_ID,

/*=============================================================================
// name: guard_animation_stop
// command id: 08
// info: reset guard back to idle pose - can be used to stop guards in place
//===========================================================================*/
#define guard_animation_stop_ID 0x08
#define guard_animation_stop_LENGTH 0x01
#define guard_animation_stop \
        guard_animation_stop_ID,

/*=============================================================================
// name: guard_kneel
// command id: 09
// info: make guard kneel on one knee
//===========================================================================*/
#define guard_kneel_ID 0x09
#define guard_kneel_LENGTH 0x01
#define guard_kneel \
        guard_kneel_ID,

/*=============================================================================
// name: guard_play_animation
// command id: 0A
// info: set guard to playback animation
//=============================================================================
// arguments:
// start/end set to -1/-1 will playback the entire animation length.
// interpolation time will set how long it will take to transition from the previous state.
// if interpolation time is too low it may crash! - use 0x10 if unsure.
// start/end keyframe uses animation 30 tick units - interpolation use 60 tick units.
// use ANIM_# flags for bitfield argument
//===========================================================================*/
#define guard_play_animation_ID 0x0A
#define guard_play_animation_LENGTH 0x09
#define guard_play_animation(animation_id, start_time30, end_time30, bitfield, interpol_time60) \
        guard_play_animation_ID, \
        CharArrayFrom16Rev(animation_id), \
        CharArrayFrom16Rev(start_time30), \
        CharArrayFrom16Rev(end_time30), \
        bitfield, \
        interpol_time60,

/*=============================================================================
// name: if_guard_playing_animation
// command id: 0B
// info: if guard is in animation playback state (ACT_ANIM), goto label
//===========================================================================*/
#define if_guard_playing_animation_ID 0x0B
#define if_guard_playing_animation_LENGTH 0x02
#define if_guard_playing_animation(label) \
        if_guard_playing_animation_ID, \
        label,

/*=============================================================================
// name: guard_points_at_bond
// command id: 0C
// info: guard points if bond is directly in front of guard, else command is ignored
//=============================================================================
// note: global ai list GAILIST_ATTACK_BOND skips this command if
// bitfield flag FLAGS2_DONT_POINT_AT_BOND is on
//===========================================================================*/
#define guard_points_at_bond_ID 0x0C
#define guard_points_at_bond_LENGTH 0x01
#define guard_points_at_bond \
        guard_points_at_bond_ID,

/*=============================================================================
// name: guard_looks_around_self
// command id: 0D
// info: set guard to playback animation - used when shots land near guard
//===========================================================================*/
#define guard_looks_around_self_ID 0x0D
#define guard_looks_around_self_LENGTH 0x01
#define guard_looks_around_self \
        guard_looks_around_self_ID,

/*=============================================================================
// name: guard_try_sidestepping
// command id: 0E
// info: trigger guard to sidestep, goto label if successful
//=============================================================================
// note: direction is random
//===========================================================================*/
#define guard_try_sidestepping_ID 0x0E
#define guard_try_sidestepping_LENGTH 0x02
#define guard_try_sidestepping(label) \
        guard_try_sidestepping_ID, \
        label,

/*=============================================================================
// name: guard_try_hopping_sideways
// command id: 0F
// info: trigger guard to hop sideways, goto label if successful
//=============================================================================
// note: direction is random
//===========================================================================*/
#define guard_try_hopping_sideways_ID 0x0F
#define guard_try_hopping_sideways_LENGTH 0x02
#define guard_try_hopping_sideways(label) \
        guard_try_hopping_sideways_ID, \
        label,

/*=============================================================================
// name: guard_try_running_to_side
// command id: 10
// info: trigger guard to run sideways of bond, goto label if successful
//=============================================================================
// note: direction is random
//===========================================================================*/
#define guard_try_running_to_side_ID 0x10
#define guard_try_running_to_side_LENGTH 0x02
#define guard_try_running_to_side(label) \
        guard_try_running_to_side_ID, \
        label,

/*=============================================================================
// name: guard_try_firing_walk
// command id: 11
// info: trigger guard to walk and fire at bond, goto label if successful
//=============================================================================
// note: bond needs to be at long distance away from guard to work
//===========================================================================*/
#define guard_try_firing_walk_ID 0x11
#define guard_try_firing_walk_LENGTH 0x02
#define guard_try_firing_walk(label) \
        guard_try_firing_walk_ID, \
        label,

/*=============================================================================
// name: guard_try_firing_run
// command id: 12
// info: trigger guard to run and fire at bond, goto label if successful
//=============================================================================
// note: bond needs to be at long distance away from guard to work
//===========================================================================*/
#define guard_try_firing_run_ID 0x12
#define guard_try_firing_run_LENGTH 0x02
#define guard_try_firing_run(label) \
        guard_try_firing_run_ID, \
        label,

/*=============================================================================
// name: guard_try_firing_roll
// command id: 13
// info: trigger guard to roll on ground then fire at bond, goto label if successful
//=============================================================================
// note: bond cannot be too close to guard or it won't work
//===========================================================================*/
#define guard_try_firing_roll_ID 0x13
#define guard_try_firing_roll_LENGTH 0x02
#define guard_try_firing_roll(label) \
        guard_try_firing_roll_ID, \
        label,

/*=============================================================================
// name: guard_try_fire_or_aim_at_target
// command id: 14
// info: make guard aim/fire their weapon at target, goto label if successful
//=============================================================================
// note: bitfield argument is used to set the target type (pad/bond/chr).
//       use TARGET_# flags for bitfield argument
//===========================================================================*/
#define guard_try_fire_or_aim_at_target_ID 0x14
#define guard_try_fire_or_aim_at_target_LENGTH 0x06
#define guard_try_fire_or_aim_at_target(bitfield, target, label) \
        guard_try_fire_or_aim_at_target_ID, \
        CharArrayFrom16Rev(bitfield), \
        CharArrayFrom16Rev(target), \
        label,

/*=============================================================================
// name: guard_try_fire_or_aim_at_target_kneel
// command id: 15
// info: make guard kneel and aim/fire their weapon at target, goto label if successful
//=============================================================================
// note: bitfield argument is used to set the target type (pad/bond/chr).
//       use TARGET_# flags for bitfield argument
//===========================================================================*/
#define guard_try_fire_or_aim_at_target_kneel_ID 0x15
#define guard_try_fire_or_aim_at_target_kneel_LENGTH 0x06
#define guard_try_fire_or_aim_at_target_kneel(bitfield, target, label) \
        guard_try_fire_or_aim_at_target_kneel_ID, \
        CharArrayFrom16Rev(bitfield), \
        CharArrayFrom16Rev(target), \
        label,

/*=============================================================================
// name: guard_try_fire_or_aim_at_target_update
// command id: 16
// info: update guard's aim/fire target, goto label if successful
//=============================================================================
// note: this command only works if guard is currently aiming at a target.
//       bitfield argument is used to set the target type (pad/bond/chr).
//       use TARGET_# flags for bitfield argument
//===========================================================================*/
#define guard_try_fire_or_aim_at_target_update_ID 0x16
#define guard_try_fire_or_aim_at_target_update_LENGTH 0x06
#define guard_try_fire_or_aim_at_target_update(bitfield, target, label) \
        guard_try_fire_or_aim_at_target_update_ID, \
        CharArrayFrom16Rev(bitfield), \
        CharArrayFrom16Rev(target), \
        label,

/*=============================================================================
// name: guard_try_facing_target
// command id: 17
// info: make guard continuously face target, goto label if successful
//=============================================================================
// note: if guard was shot while facing target, guard will snap out of facing state.
// bitfield argument is used to set the target type (pad/bond/chr).
// use TARGET_# flags for bitfield argument. command can't use TARGET_AIM_ONLY flag
//===========================================================================*/
#define guard_try_facing_target_ID 0x17
#define guard_try_facing_target_LENGTH 0x06
#define guard_try_facing_target(bitfield, target, label) \
        guard_try_facing_target_ID, \
        CharArrayFrom16Rev(bitfield), \
        CharArrayFrom16Rev(target), \
        label,

/*=============================================================================
// name: chr_hit_body_part_with_item_damage
// command id: 18
// info: hit chr's body part with item's damage, play reaction to hit location
//=============================================================================
// note: command does not trigger item's fire sfx. item's damage uses body part
//       damage modifier. use HIT_# define for hit part number
//===========================================================================*/
#define chr_hit_body_part_with_item_damage_ID 0x18
#define chr_hit_body_part_with_item_damage_LENGTH 0x04
#define chr_hit_body_part_with_item_damage(chr_num, part_num, item_num) \
        chr_hit_body_part_with_item_damage_ID, \
        chr_num, \
        part_num, \
        item_num,

/*=============================================================================
// name: chr_hit_chr_body_part_with_held_item
// command id: 19
// info: chr hits chr's body part with held item, play reaction to hit location
//=============================================================================
// note: command does not trigger item's fire sfx or chr firing animation.
// item's damage uses body part damage modifier. use HIT_# define for hit part number
//===========================================================================*/
#define chr_hit_chr_body_part_with_held_item_ID 0x19
#define chr_hit_chr_body_part_with_held_item_LENGTH 0x04
#define chr_hit_chr_body_part_with_held_item(chr_num, chr_num_target, part_num) \
        chr_hit_chr_body_part_with_held_item_ID, \
        chr_num, \
        chr_num_target, \
        part_num,

/*=============================================================================
// name: guard_try_throwing_grenade
// command id: 1A
// info: trigger guard to throw a grenade at bond, goto label if successful
//=============================================================================
// note: a rng byte is generated and compared again chr->grenadeprob, if rng byte
// is less than grenadeprob throw grenade and goto label, else do nothing.
// chr->grenadeprob default is 0 - to change use setup object 12 or command 8D
//===========================================================================*/
#define guard_try_throwing_grenade_ID 0x1A
#define guard_try_throwing_grenade_LENGTH 0x02
#define guard_try_throwing_grenade(label) \
        guard_try_throwing_grenade_ID, \
        label,

/*=============================================================================
// name: guard_try_dropping_item
// command id: 1B
// info: spawn and drop item with prop model from guard, goto label if successful
//=============================================================================
// note: dropped item uses item type (08) with model number - they can be picked up.
// grenade/mines will be dropped live - this is used for cradle (list #0411)
//===========================================================================*/
#define guard_try_dropping_item_ID 0x1B
#define guard_try_dropping_item_LENGTH 0x05
#define guard_try_dropping_item(prop_num, item_num, label) \
        guard_try_dropping_item_ID, \
        CharArrayFrom16Rev(prop_num), \
        item_num, \
        label,

/*=============================================================================
// name: guard_runs_to_pad
// command id: 1C
// info: makes the guard run to pad
//===========================================================================*/
#define guard_runs_to_pad_ID 0x1C
#define guard_runs_to_pad_LENGTH 0x03
#define guard_runs_to_pad(pad) \
        guard_runs_to_pad_ID, \
        CharArrayFrom16Rev(pad),

/*=============================================================================
// name: guard_runs_to_pad_preset
// command id: 1D
// info: makes the guard run to guard->padpreset1 (PAD_PRESET - 9000)
//===========================================================================*/
#define guard_runs_to_pad_preset_ID 0x1D
#define guard_runs_to_pad_preset_LENGTH 0x01
#define guard_runs_to_pad_preset \
        guard_runs_to_pad_preset_ID,

/*=============================================================================
// name: guard_walks_to_pad
// command id: 1E
// info: makes the guard walk to pad
//===========================================================================*/
#define guard_walks_to_pad_ID 0x1E
#define guard_walks_to_pad_LENGTH 0x03
#define guard_walks_to_pad(pad) \
        guard_walks_to_pad_ID, \
        CharArrayFrom16Rev(pad),

/*=============================================================================
// name: guard_sprints_to_pad
// command id: 1F
// info: makes the guard sprint to pad
//===========================================================================*/
#define guard_sprints_to_pad_ID 0x1F
#define guard_sprints_to_pad_LENGTH 0x03
#define guard_sprints_to_pad(pad) \
        guard_sprints_to_pad_ID, \
        CharArrayFrom16Rev(pad),

/*=============================================================================
// name: guard_start_patrol
// command id: 20
// info: makes guard walk a predefined path within setup
//=============================================================================
// note: usually paired with goto GAILIST_SIMPLE_GUARD_DEAF
//       or GAILIST_SIMPLE_GUARD
//===========================================================================*/
#define guard_start_patrol_ID 0x20
#define guard_start_patrol_LENGTH 0x02
#define guard_start_patrol(path_num) \
        guard_start_patrol_ID, \
        path_num,

/*=============================================================================
// name: guard_surrenders
// command id: 21
// info: makes a guard surrender and drop all attached and held items
//=============================================================================
// note: will not drop items embedded within guard
//===========================================================================*/
#define guard_surrenders_ID 0x21
#define guard_surrenders_LENGTH 0x01
#define guard_surrenders \
        guard_surrenders_ID,

/*=============================================================================
// name: guard_remove_fade
// command id: 22
// info: sets guard to fade away - fade time is 90 ticks (1.5 seconds). when
//       the fade finishes, automatically remove guard
//=============================================================================
// note: guard collision is ignored during fade - will not drop items
//===========================================================================*/
#define guard_remove_fade_ID 0x22
#define guard_remove_fade_LENGTH 0x01
#define guard_remove_fade \
        guard_remove_fade_ID,

/*=============================================================================
// name: chr_remove_instant
// command id: 23
// info: instantly remove chr unlike above command
//=============================================================================
// note: will not drop items
//===========================================================================*/
#define chr_remove_instant_ID 0x23
#define chr_remove_instant_LENGTH 0x02
#define chr_remove_instant(chr_num) \
        chr_remove_instant_ID, \
        chr_num,

/*=============================================================================
// name: guard_try_triggering_alarm_at_pad
// command id: 24
// info: guard activates alarm assigned to pad, goto label if successful
//=============================================================================
// note: command doesn't care what object type is at pad, as long as the object
// isn't destroyed. command also checks if guard is alive before activating alarm.
// when triggering alarm, guard will be set to state ACT_STARTALARM and play animation
//===========================================================================*/
#define guard_try_triggering_alarm_at_pad_ID 0x24
#define guard_try_triggering_alarm_at_pad_LENGTH 0x04
#define guard_try_triggering_alarm_at_pad(pad, label) \
        guard_try_triggering_alarm_at_pad_ID, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: alarm_on
// command id: 25
// info: activates alarm
//===========================================================================*/
#define alarm_on_ID 0x25
#define alarm_on_LENGTH 0x01
#define alarm_on \
        alarm_on_ID,

/*=============================================================================
// name: alarm_off
// command id: 26
// info: deactivates alarm
//===========================================================================*/
#define alarm_off_ID 0x26
#define alarm_off_LENGTH 0x01
#define alarm_off \
        alarm_off_ID,

/*=============================================================================
// name: removed_command27
// command id: 27
// info: command no longer exists, never goto label
//===========================================================================*/
#define removed_command27_ID 0x27
#define removed_command27_LENGTH 0x02
#define removed_command27(label) \
        removed_command27_ID, \
        label,

/*=============================================================================
// name: guard_try_running_to_bond_position
// command id: 28
// info: if guard is able to run to bond, goto label
//=============================================================================
// note: don't goto label if guard can't run to bond (guard has died) or bond is
//       at an unreachable area (no navigation pads in area)
//===========================================================================*/
#define guard_try_running_to_bond_position_ID 0x28
#define guard_try_running_to_bond_position_LENGTH 0x02
#define guard_try_running_to_bond_position(label) \
        guard_try_running_to_bond_position_ID, \
        label,

/*=============================================================================
// name: guard_try_walking_to_bond_position
// command id: 29
// info: if guard is able to walk to bond, goto label
//=============================================================================
// note: don't goto label if guard can't walk to bond (guard has died) or bond is
//       at an unreachable area (no navigation pads in area)
//===========================================================================*/
#define guard_try_walking_to_bond_position_ID 0x29
#define guard_try_walking_to_bond_position_LENGTH 0x02
#define guard_try_walking_to_bond_position(label) \
        guard_try_walking_to_bond_position_ID, \
        label,

/*=============================================================================
// name: guard_try_sprinting_to_bond_position
// command id: 2A
// info: if guard is able to sprint to bond, goto label
//=============================================================================
// note: don't goto label if guard can't sprint to bond (guard has died) or bond
//       is at an unreachable area (no navigation pads in area)
//===========================================================================*/
#define guard_try_sprinting_to_bond_position_ID 0x2A
#define guard_try_sprinting_to_bond_position_LENGTH 0x02
#define guard_try_sprinting_to_bond_position(label) \
        guard_try_sprinting_to_bond_position_ID, \
        label,

/*=============================================================================
// name: removed_command2B
// command id: 2B
// info: command no longer exists, never goto label
//===========================================================================*/
#define removed_command2B_ID 0x2B
#define removed_command2B_LENGTH 0x02
#define removed_command2B(label) \
        removed_command2B_ID, \
        label,

/*=============================================================================
// name: guard_try_running_to_chr_position
// command id: 2C
// info: if guard is able to run to chr, goto label
//=============================================================================
// note: don't goto label if guard can't run to chr (guard has died) or chr is
// at an unreachable area (no navigation pads in area) or chr doesn't exist
//===========================================================================*/
#define guard_try_running_to_chr_position_ID 0x2C
#define guard_try_running_to_chr_position_LENGTH 0x03
#define guard_try_running_to_chr_position(chr_num, label) \
        guard_try_running_to_chr_position_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: guard_try_walking_to_chr_position
// command id: 2D
// info: if guard is able to walk to chr, goto label
//=============================================================================
// note: don't goto label if guard can't walk to chr (guard has died) or chr is
// at an unreachable area (no navigation pads in area) or chr doesn't exist
//===========================================================================*/
#define guard_try_walking_to_chr_position_ID 0x2D
#define guard_try_walking_to_chr_position_LENGTH 0x03
#define guard_try_walking_to_chr_position(chr_num, label) \
        guard_try_walking_to_chr_position_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: guard_try_sprinting_to_chr_position
// command id: 2E
// info: if guard is able to sprint to chr, goto label
//=============================================================================
// note: don't goto label if guard can't sprint to chr (guard has died) or chr
// is at an unreachable area (no navigation pads in area) or chr doesn't exist
//===========================================================================*/
#define guard_try_sprinting_to_chr_position_ID 0x2E
#define guard_try_sprinting_to_chr_position_LENGTH 0x03
#define guard_try_sprinting_to_chr_position(chr_num, label) \
        guard_try_sprinting_to_chr_position_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: if_guard_has_stopped_moving
// command id: 2F
// info: if guard has stopped moving, goto label
//=============================================================================
// note: check if guard isn't looking for bond or if guard has finished moving
//       to destination
//===========================================================================*/
#define if_guard_has_stopped_moving_ID 0x2F
#define if_guard_has_stopped_moving_LENGTH 0x02
#define if_guard_has_stopped_moving(label) \
        if_guard_has_stopped_moving_ID, \
        label,

/*=============================================================================
// name: if_chr_dying_or_dead
// command id: 30
// info: if chr has died (or in dying state), goto label
//===========================================================================*/
#define if_chr_dying_or_dead_ID 0x30
#define if_chr_dying_or_dead_LENGTH 0x03
#define if_chr_dying_or_dead(chr_num, label) \
        if_chr_dying_or_dead_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: if_chr_does_not_exist
// command id: 31
// info: if chr doesn't exist (died and faded/not spawned), goto label
//=============================================================================
// note: this command is used to check if chr has finished dying animation and
// faded away, or chr num is free
//===========================================================================*/
#define if_chr_does_not_exist_ID 0x31
#define if_chr_does_not_exist_LENGTH 0x03
#define if_chr_does_not_exist(chr_num, label) \
        if_chr_does_not_exist_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: if_guard_sees_bond
// command id: 32
// info: check vision for bond, goto label if spotted bond
//=============================================================================
// note: uses chr->visionrange while checking for bond. once bond has been spotted,
// check if bond and guard are within line of sight (ignores facing direction).
// injured guards will also set spotted Bond state (won't work with invincible/armored guards).
// if bond breaks line of sight, do not goto label. if bond has broken line of
// sight for more than 10 seconds, reset spotted bond state. when using with
// command 3E, make sure 32 takes priority over command 3E
//===========================================================================*/
#define if_guard_sees_bond_ID 0x32
#define if_guard_sees_bond_LENGTH 0x02
#define if_guard_sees_bond(label) \
        if_guard_sees_bond_ID, \
        label,

/*=============================================================================
// name: random_generate_seed
// command id: 33
// info: generate a random byte and store to chr->random
//=============================================================================
// note: random byte range is 00-FF (unsigned)
//===========================================================================*/
#define random_generate_seed_ID 0x33
#define random_generate_seed_LENGTH 0x01
#define random_generate_seed \
        random_generate_seed_ID,

/*=============================================================================
// name: if_random_seed_less_than
// command id: 34
// info: if chr->random < byte, goto label
//=============================================================================
// note: compare is unsigned
//===========================================================================*/
#define if_random_seed_less_than_ID 0x34
#define if_random_seed_less_than_LENGTH 0x03
#define if_random_seed_less_than(byte, label) \
        if_random_seed_less_than_ID, \
        byte, \
        label,

/*=============================================================================
// name: if_random_seed_greater_than
// command id: 35
// info: if chr->random > byte, goto label
//=============================================================================
// note: compare is unsigned
//===========================================================================*/
#define if_random_seed_greater_than_ID 0x35
#define if_random_seed_greater_than_LENGTH 0x03
#define if_random_seed_greater_than(byte, label) \
        if_random_seed_greater_than_ID, \
        byte, \
        label,

/*=============================================================================
// name: if_alarm_is_on_unused
// command id: 36
// info: if alarm is activated, goto label
//=============================================================================
// note: this command works but is unused in retail game, use command 37 instead
//===========================================================================*/
#define if_alarm_is_on_unused_ID 0x36
#define if_alarm_is_on_unused_LENGTH 0x02
#define if_alarm_is_on_unused(label) \
        if_alarm_is_on_unused_ID, \
        label,

/*=============================================================================
// name: if_alarm_is_on
// command id: 37
// info: if alarm is activated, goto label
//===========================================================================*/
#define if_alarm_is_on_ID 0x37
#define if_alarm_is_on_LENGTH 0x02
#define if_alarm_is_on(label) \
        if_alarm_is_on_ID, \
        label,

/*=============================================================================
// name: if_gas_is_leaking
// command id: 38
// info: if gas leak event triggered, goto label
//=============================================================================
// note: once gas leak event has started, always goto label
//===========================================================================*/
#define if_gas_is_leaking_ID 0x38
#define if_gas_is_leaking_LENGTH 0x02
#define if_gas_is_leaking(label) \
        if_gas_is_leaking_ID, \
        label,

/*=============================================================================
// name: if_guard_heard_bond
// command id: 39
// info: if guard heard bond fire weapon, goto label
//=============================================================================
// note: uses chr->hearingscale while listening for bond. to check if bond has
//       shot within the last 10 seconds, use command 3F
//===========================================================================*/
#define if_guard_heard_bond_ID 0x39
#define if_guard_heard_bond_LENGTH 0x02
#define if_guard_heard_bond(label) \
        if_guard_heard_bond_ID, \
        label,

/*=============================================================================
// name: if_guard_see_another_guard_shot
// command id: 3A
// info: if guard sees another guard shot (from anyone), goto label
//=============================================================================
// note: guard friendly fire (if flagged) will trigger this command to goto label.
// command checks if chr->chrseeshot is set to valid chrnum (not -1). does not
// work with shot invincible/armoured guards
//===========================================================================*/
#define if_guard_see_another_guard_shot_ID 0x3A
#define if_guard_see_another_guard_shot_LENGTH 0x02
#define if_guard_see_another_guard_shot(label) \
        if_guard_see_another_guard_shot_ID, \
        label,

/*=============================================================================
// name: if_guard_see_another_guard_die
// command id: 3B
// info: if guard sees another guard die (from anyone), goto label
//=============================================================================
// note: when a guard in sight switches to ACT_DIE/ACT_DEAD, goto label.
//       command checks if chr->chrseedie is set to valid chrnum (not -1)
//===========================================================================*/
#define if_guard_see_another_guard_die_ID 0x3B
#define if_guard_see_another_guard_die_LENGTH 0x02
#define if_guard_see_another_guard_die(label) \
        if_guard_see_another_guard_die_ID, \
        label,

/*=============================================================================
// name: if_guard_and_bond_within_line_of_sight
// command id: 3C
// info: if guard and bond are within line of sight, goto label
//=============================================================================
// note: line of sight uses clipping - ignores facing direction of bond/guard.
// if prop/guard is in the way do not goto label. does not use chr->visionrange
// for line of sight check. use command 32 to check using chr->visionrange and
// command 42 to account for bond's view
//===========================================================================*/
#define if_guard_and_bond_within_line_of_sight_ID 0x3C
#define if_guard_and_bond_within_line_of_sight_LENGTH 0x02
#define if_guard_and_bond_within_line_of_sight(label) \
        if_guard_and_bond_within_line_of_sight_ID, \
        label,

/*=============================================================================
// name: if_guard_and_bond_within_partial_line_of_sight
// command id: 3D
// info: if guard and bond are within partial line of sight, goto label
//=============================================================================
// note: unused command, functions like above but only goto label if bond is
//       half occluded by clipping (not blocked or within full view)
//===========================================================================*/
#define if_guard_and_bond_within_partial_line_of_sight_ID 0x3D
#define if_guard_and_bond_within_partial_line_of_sight_LENGTH 0x02
#define if_guard_and_bond_within_partial_line_of_sight(label) \
        if_guard_and_bond_within_partial_line_of_sight_ID, \
        label,

/*=============================================================================
// name: if_guard_was_shot_or_seen_bond_within_last_10_secs
// command id: 3E
// info: if guard was shot (from anyone) or saw Bond within the last 10 seconds, goto label
//=============================================================================
// note: command will not count guard as shot if they are invincible/have armour.
// if guard saw Bond (using command 32) in the last 10 seconds, goto label. when
// using with command 32, make sure 32 takes priority over command 3E. if guard
// was injured within the last 10 seconds, goto label when finished injury reaction
// animation (will not work with invincible/armored guards).
// to check if guard was hit/damaged use commands 7E/F8 instead, or check if
// guard flags CHRFLAG_WAS_DAMAGED/CHRFLAG_WAS_HIT are set using command 9F/A2
//===========================================================================*/
#define if_guard_was_shot_or_seen_bond_within_last_10_secs_ID 0x3E
#define if_guard_was_shot_or_seen_bond_within_last_10_secs_LENGTH 0x02
#define if_guard_was_shot_or_seen_bond_within_last_10_secs(label) \
        if_guard_was_shot_or_seen_bond_within_last_10_secs_ID, \
        label,

/*=============================================================================
// name: if_guard_heard_bond_within_last_10_secs
// command id: 3F
// info: if guard heard bond fire weapon within the last 10 seconds, goto label
//=============================================================================
// note: uses chr->hearingscale while listening for bond. to check if bond has
//       now fired weapon instead of within the last 10 seconds, use command 39
//===========================================================================*/
#define if_guard_heard_bond_within_last_10_secs_ID 0x3F
#define if_guard_heard_bond_within_last_10_secs_LENGTH 0x02
#define if_guard_heard_bond_within_last_10_secs(label) \
        if_guard_heard_bond_within_last_10_secs_ID, \
        label,

/*=============================================================================
// name: if_guard_in_room_with_chr
// command id: 40
// info: if guard is in same room with chr, goto label
//===========================================================================*/
#define if_guard_in_room_with_chr_ID 0x40
#define if_guard_in_room_with_chr_LENGTH 0x03
#define if_guard_in_room_with_chr(chr_num, label) \
        if_guard_in_room_with_chr_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: if_guard_has_not_been_seen
// command id: 41
// info: if guard has not been seen before on screen, goto label
//=============================================================================
// note: when bond has seen guard, it will add a flag to chr->chrflags.
//       the seen flag will be kept true for duration of level
//===========================================================================*/
#define if_guard_has_not_been_seen_ID 0x41
#define if_guard_has_not_been_seen_LENGTH 0x02
#define if_guard_has_not_been_seen(label) \
        if_guard_has_not_been_seen_ID, \
        label,

/*=============================================================================
// name: if_guard_is_on_screen
// command id: 42
// info: if guard is currently being rendered on screen, goto label
//=============================================================================
// note: portals will affect this command's output. if guard is being culled
//       off screen, command will not goto label
//===========================================================================*/
#define if_guard_is_on_screen_ID 0x42
#define if_guard_is_on_screen_LENGTH 0x02
#define if_guard_is_on_screen(label) \
        if_guard_is_on_screen_ID, \
        label,

/*=============================================================================
// name: if_guard_room_containing_self_is_on_screen
// command id: 43
// info: if the room containing guard is being rendered on screen, goto label
//=============================================================================
// note: only checks if room is being rendered, not if bond can see guard.
//       to check if guard is being rendered use command 42 instead.
//===========================================================================*/
#define if_guard_room_containing_self_is_on_screen_ID 0x43
#define if_guard_room_containing_self_is_on_screen_LENGTH 0x02
#define if_guard_room_containing_self_is_on_screen(label) \
        if_guard_room_containing_self_is_on_screen_ID, \
        label,

/*=============================================================================
// name: if_room_containing_pad_is_on_screen
// command id: 44
// info: if room containing pad is being rendered on screen, goto label
//=============================================================================
// note: only checks if room is being rendered, not if bond can see inside room
//===========================================================================*/
#define if_room_containing_pad_is_on_screen_ID 0x44
#define if_room_containing_pad_is_on_screen_LENGTH 0x04
#endif /* bloque partido */
