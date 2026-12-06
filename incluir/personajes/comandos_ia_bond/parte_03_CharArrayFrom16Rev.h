#if (1) /* continuacion */
#define if_room_containing_pad_is_on_screen(pad, label) \
        if_room_containing_pad_is_on_screen_ID, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_guard_is_targeted_by_bond
// command id: 45
// info: if bond is looking/aiming at guard, goto label
//=============================================================================
// note: also checks if crosshair is aiming at guard
//===========================================================================*/
#define if_guard_is_targeted_by_bond_ID 0x45
#define if_guard_is_targeted_by_bond_LENGTH 0x02
#define if_guard_is_targeted_by_bond(label) \
        if_guard_is_targeted_by_bond_ID, \
        label,

/*=============================================================================
// name: if_guard_shot_from_bond_missed
// command id: 46
// info: if bond's shot missed/landed near guard, goto label
//=============================================================================
// note: command will sometimes goto label if guard was shot - use command
//       3E instead to check if guard was shot recently (more consistent)
//===========================================================================*/
#define if_guard_shot_from_bond_missed_ID 0x46
#define if_guard_shot_from_bond_missed_LENGTH 0x02
#define if_guard_shot_from_bond_missed(label) \
        if_guard_shot_from_bond_missed_ID, \
        label,

/*=============================================================================
// name: if_guard_counter_clockwise_direction_to_bond_less_than
// command id: 47
// info: if guard's counter-clockwise direction to bond < direction argument, goto label
//=============================================================================
// note: direction input (hex):
// 00: no rotation, never goto label because degrees are always above 0
// 40: bond and guard within 9-to-12 o'clock (90 degrees)
// 80: bond is on guard's left-side (180 degrees)
// C0: bond and guard within 3-to-12 o'clock (270 degrees)
// FF: full rotation, always goto label except for a tiny degree (0-359 degrees)
//===========================================================================*/
#define if_guard_counter_clockwise_direction_to_bond_less_than_ID 0x47
#define if_guard_counter_clockwise_direction_to_bond_less_than_LENGTH 0x03
#define if_guard_counter_clockwise_direction_to_bond_less_than(direction, label) \
        if_guard_counter_clockwise_direction_to_bond_less_than_ID, \
        direction, \
        label,

/*=============================================================================
// name: if_guard_counter_clockwise_direction_to_bond_greater_than
// command id: 48
// info: if guard's counter-clockwise direction to bond > direction argument, goto label
//=============================================================================
// note: direction input (hex):
// FF: no rotation, never goto label except for a tiny degree (0-1 degrees)
// C0: bond and guard within 12-to-3 o'clock (90 degrees)
// 80: bond on guard's right-side (180 degrees)
// 40: bond and guard within 12-to-9 o'clock (270 degrees)
// 00: full rotation, always goto label
//===========================================================================*/
#define if_guard_counter_clockwise_direction_to_bond_greater_than_ID 0x48
#define if_guard_counter_clockwise_direction_to_bond_greater_than_LENGTH 0x03
#define if_guard_counter_clockwise_direction_to_bond_greater_than(direction, label) \
        if_guard_counter_clockwise_direction_to_bond_greater_than_ID, \
        direction, \
        label,

/*=============================================================================
// name: if_guard_counter_clockwise_direction_from_bond_less_than
// command id: 49
// info: if bond's counter-clockwise direction to guard < direction argument, goto label
//=============================================================================
// note: direction input (hex):
// 00: no rotation, never goto label because degrees are always above 0
// 40: guard and bond within 9-to-12 o'clock (90 degrees)
// 80: guard is on bond's left-side (180 degrees)
// C0: guard and bond within 3-to-12 o'clock (270 degrees)
// FF: full rotation, always goto label except for a tiny degree (0-359 degrees)
//===========================================================================*/
#define if_guard_counter_clockwise_direction_from_bond_less_than_ID 0x49
#define if_guard_counter_clockwise_direction_from_bond_less_than_LENGTH 0x03
#define if_guard_counter_clockwise_direction_from_bond_less_than(direction, label) \
        if_guard_counter_clockwise_direction_from_bond_less_than_ID, \
        direction, \
        label,

/*=============================================================================
// name: if_guard_counter_clockwise_direction_from_bond_greater_than
// command id: 4A
// info: if bond's counter-clockwise direction to guard > direction argument, goto label
//=============================================================================
// note: direction input (hex):
// FF: no rotation, never goto label except for a tiny degree (0-1 degrees)
// C0: guard and bond within 12-to-3 o'clock (90 degrees)
// 80: guard on bond's right-side (180 degrees)
// 40: guard and bond within 12-to-9 o'clock (270 degrees)
// 00: full rotation, always goto label
//===========================================================================*/
#define if_guard_counter_clockwise_direction_from_bond_greater_than_ID 0x4A
#define if_guard_counter_clockwise_direction_from_bond_greater_than_LENGTH 0x03
#define if_guard_counter_clockwise_direction_from_bond_greater_than(direction, label) \
        if_guard_counter_clockwise_direction_from_bond_greater_than_ID, \
        direction, \
        label,

/*=============================================================================
// name: if_guard_distance_to_bond_less_than
// command id: 4B
// info: if guard's distance to bond < distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_guard_distance_to_bond_less_than_ID 0x4B
#define if_guard_distance_to_bond_less_than_LENGTH 0x04
#define if_guard_distance_to_bond_less_than(distance, label) \
        if_guard_distance_to_bond_less_than_ID, \
        CharArrayFrom16Rev(distance), \
        label,

/*=============================================================================
// name: if_guard_distance_to_bond_greater_than
// command id: 4C
// info: if guard's distance to bond > distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_guard_distance_to_bond_greater_than_ID 0x4C
#define if_guard_distance_to_bond_greater_than_LENGTH 0x04
#define if_guard_distance_to_bond_greater_than(distance, label) \
        if_guard_distance_to_bond_greater_than_ID, \
        CharArrayFrom16Rev(distance), \
        label,

/*=============================================================================
// name: if_chr_distance_to_pad_less_than
// command id: 4D
// info: if chr's distance to pad < distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_chr_distance_to_pad_less_than_ID 0x4D
#define if_chr_distance_to_pad_less_than_LENGTH 0x07
#define if_chr_distance_to_pad_less_than(chr_num, distance, pad, label) \
        if_chr_distance_to_pad_less_than_ID, \
        chr_num, \
        CharArrayFrom16Rev(distance), \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_chr_distance_to_pad_greater_than
// command id: 4E
// info: if chr's distance to pad > distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_chr_distance_to_pad_greater_than_ID 0x4E
#define if_chr_distance_to_pad_greater_than_LENGTH 0x07
#define if_chr_distance_to_pad_greater_than(chr_num, distance, pad, label) \
        if_chr_distance_to_pad_greater_than_ID, \
        chr_num, \
        CharArrayFrom16Rev(distance), \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_guard_distance_to_chr_less_than
// command id: 4F
// info: if guard's distance to chr < distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_guard_distance_to_chr_less_than_ID 0x4F
#define if_guard_distance_to_chr_less_than_LENGTH 0x05
#define if_guard_distance_to_chr_less_than(distance, chr_num, label) \
        if_guard_distance_to_chr_less_than_ID, \
        CharArrayFrom16Rev(distance), \
        chr_num, \
        label,

/*=============================================================================
// name: if_guard_distance_to_chr_greater_than
// command id: 50
// info: if guard's distance to chr > distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_guard_distance_to_chr_greater_than_ID 0x50
#define if_guard_distance_to_chr_greater_than_LENGTH 0x05
#define if_guard_distance_to_chr_greater_than(distance, chr_num, label) \
        if_guard_distance_to_chr_greater_than_ID, \
        CharArrayFrom16Rev(distance), \
        chr_num, \
        label,

/*=============================================================================
// name: guard_try_setting_chr_preset_to_guard_within_distance
// command id: 51
// info: if guard's distance to any chr < distance argument, set chr->padpreset1
//       to found guard's chrnum and goto label
//=============================================================================
// note: argument scale is 10 units per meter. command does not pick the closest
// found chr, but whoever was first found within the distance argument. if no
// guards were found within distance range, do not goto label
//===========================================================================*/
#define guard_try_setting_chr_preset_to_guard_within_distance_ID 0x51
#define guard_try_setting_chr_preset_to_guard_within_distance_LENGTH 0x04
#define guard_try_setting_chr_preset_to_guard_within_distance(distance, label) \
        guard_try_setting_chr_preset_to_guard_within_distance_ID, \
        CharArrayFrom16Rev(distance), \
        label,

/*=============================================================================
// name: if_bond_distance_to_pad_less_than
// command id: 52
// info: if bond's distance to pad < distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_bond_distance_to_pad_less_than_ID 0x52
#define if_bond_distance_to_pad_less_than_LENGTH 0x06
#define if_bond_distance_to_pad_less_than(distance, pad, label) \
        if_bond_distance_to_pad_less_than_ID, \
        CharArrayFrom16Rev(distance), \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_bond_distance_to_pad_greater_than
// command id: 53
// info: if bond's distance to pad > distance argument, goto label
//=============================================================================
// note: argument scale is 10 units per meter
//===========================================================================*/
#define if_bond_distance_to_pad_greater_than_ID 0x53
#define if_bond_distance_to_pad_greater_than_LENGTH 0x06
#define if_bond_distance_to_pad_greater_than(distance, pad, label) \
        if_bond_distance_to_pad_greater_than_ID, \
        CharArrayFrom16Rev(distance), \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_chr_in_room_with_pad
// command id: 54
// info: if chr id in same room with pad, goto label
//===========================================================================*/
#define if_chr_in_room_with_pad_ID 0x54
#define if_chr_in_room_with_pad_LENGTH 0x05
#define if_chr_in_room_with_pad(chr_num, pad, label) \
        if_chr_in_room_with_pad_ID, \
        chr_num, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_bond_in_room_with_pad
// command id: 55
// info: if bond in same room with pad, goto label
//===========================================================================*/
#define if_bond_in_room_with_pad_ID 0x55
#define if_bond_in_room_with_pad_LENGTH 0x04
#define if_bond_in_room_with_pad(pad, label) \
        if_bond_in_room_with_pad_ID, \
        CharArrayFrom16Rev(pad), \
        label,

/*=============================================================================
// name: if_bond_collected_object
// command id: 56
// info: if bond collected tagged object, goto label
//===========================================================================*/
#define if_bond_collected_object_ID 0x56
#define if_bond_collected_object_LENGTH 0x03
#define if_bond_collected_object(object_tag, label) \
        if_bond_collected_object_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: if_item_is_stationary_within_level
// command id: 57
// info: if item exists in level and is stationary (not moving/in mid-air), goto label
//=============================================================================
// note: used to check if bond threw an item in level. also checks if item was
// attached to an object (item is stationary within level). so make sure command
// 58 takes priority over command 57 when using both commands
//===========================================================================*/
#define if_item_is_stationary_within_level_ID 0x57
#define if_item_is_stationary_within_level_LENGTH 0x03
#define if_item_is_stationary_within_level(item_num, label) \
        if_item_is_stationary_within_level_ID, \
        item_num, \
        label,

/*=============================================================================
// name: if_item_is_attached_to_object
// command id: 58
// info: if item was thrown onto tagged object, goto label
//=============================================================================
// note: used to check if bond threw an item onto a tagged object. if used with
// command 57, make sure command 58 take priority over command 57
//===========================================================================*/
#define if_item_is_attached_to_object_ID 0x58
#define if_item_is_attached_to_object_LENGTH 0x04
#define if_item_is_attached_to_object(item_num, object_tag, label) \
        if_item_is_attached_to_object_ID, \
        item_num, \
        object_tag, \
        label,

/*=============================================================================
// name: if_bond_has_item_equipped
// command id: 59
// info: if bond has an item equipped (currently held), goto label
//===========================================================================*/
#define if_bond_has_item_equipped_ID 0x59
#define if_bond_has_item_equipped_LENGTH 0x03
#define if_bond_has_item_equipped(item_num, label) \
        if_bond_has_item_equipped_ID, \
        item_num, \
        label,

/*=============================================================================
// name: if_object_exists
// command id: 5A
// info: if tagged object exists in level, goto label
//===========================================================================*/
#define if_object_exists_ID 0x5A
#define if_object_exists_LENGTH 0x03
#define if_object_exists(object_tag, label) \
        if_object_exists_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: if_object_not_destroyed
// command id: 5B
// info: if tagged object is not destroyed, goto label
//===========================================================================*/
#define if_object_not_destroyed_ID 0x5B
#define if_object_not_destroyed_LENGTH 0x03
#define if_object_not_destroyed(object_tag, label) \
        if_object_not_destroyed_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: if_object_was_activated
// command id: 5C
// info: if tagged object was activated since last check, goto label
//=============================================================================
// note: when executed, it will clear tagged object's activated flag. only bond
// and command 5E can activate tagged objects. bond cannot activate destroyed
// objects
//===========================================================================*/
#define if_object_was_activated_ID 0x5C
#define if_object_was_activated_LENGTH 0x03
#define if_object_was_activated(object_tag, label) \
        if_object_was_activated_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: if_bond_used_gadget_on_object
// command id: 5D
// info: if bond used a gadget item on a tagged object since last check, goto label
//=============================================================================
// note: gadgets are a pre-defined list of items set to gadget flag:
// ITEM_BOMBDEFUSER
// ITEM_DATATHIEF
// ITEM_DOORDECODER
// ITEM_EXPLOSIVEFLOPPY
// ITEM_DATTAPE
//===========================================================================*/
#define if_bond_used_gadget_on_object_ID 0x5D
#define if_bond_used_gadget_on_object_LENGTH 0x03
#define if_bond_used_gadget_on_object(object_tag, label) \
        if_bond_used_gadget_on_object_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: object_activate
// command id: 5E
// info: activate a tagged object
//=============================================================================
// note: command does not check if object has been destroyed
//===========================================================================*/
#define object_activate_ID 0x5E
#define object_activate_LENGTH 0x02
#define object_activate(object_tag) \
        object_activate_ID, \
        object_tag,

/*=============================================================================
// name: object_destroy
// command id: 5F
// info: destroy/explode a tagged object
//=============================================================================
// note: only works if object is not destroyed. cannot destroy invincible objects
//===========================================================================*/
#define object_destroy_ID 0x5F
#define object_destroy_LENGTH 0x02
#define object_destroy(object_tag) \
        object_destroy_ID, \
        object_tag,

/*=============================================================================
// name: object_drop_from_chr
// command id: 60
// info: drop tagged object held/attached to chr
//=============================================================================
// note: item must be held/attached to a chr. embedded objects will not drop,
//       only works with attached objects. props can be damaged on drop
//===========================================================================*/
#define object_drop_from_chr_ID 0x60
#define object_drop_from_chr_LENGTH 0x02
#define object_drop_from_chr(object_tag) \
        object_drop_from_chr_ID, \
        object_tag,

/*=============================================================================
// name: chr_drop_all_concealed_items
// command id: 61
// info: make chr drop all concealed attachments
//=============================================================================
// note: item must be attached to chr, to drop held items use command 62. embedded
// objects will not drop, only works with attached objects. props can be damaged
// on drop
//===========================================================================*/
#define chr_drop_all_concealed_items_ID 0x61
#define chr_drop_all_concealed_items_LENGTH 0x02
#define chr_drop_all_concealed_items(chr_num) \
        chr_drop_all_concealed_items_ID, \
        chr_num,

/*=============================================================================
// name: chr_drop_all_held_items
// command id: 62
// info: make chr drop all held items
//=============================================================================
// note: items must be held by chr, to drop concealed attachments use command 61.
// embedded objects will not drop, only works with attached objects
//===========================================================================*/
#define chr_drop_all_held_items_ID 0x62
#define chr_drop_all_held_items_LENGTH 0x02
#define chr_drop_all_held_items(chr_num) \
        chr_drop_all_held_items_ID, \
        chr_num,

/*=============================================================================
// name: bond_collect_object
// command id: 63
// info: force bond to instantly collect a tagged object
//=============================================================================
// note: does not trigger bottom text telling player they collected an item
//===========================================================================*/
#define bond_collect_object_ID 0x63
#define bond_collect_object_LENGTH 0x02
#define bond_collect_object(object_tag) \
        bond_collect_object_ID, \
        object_tag,

/*=============================================================================
// name: chr_equip_object
// command id: 64
// info: makes chr hold tagged object
//=============================================================================
// note: if chr's hands are occupied, object will be equipped as an concealed
// attachment. but if tagged object's GUNHAND flag is free on guard then
// guard will equip weapon. tagged object's prop must have a holding position
// command within the model file
//===========================================================================*/
#define chr_equip_object_ID 0x64
#define chr_equip_object_LENGTH 0x03
#define chr_equip_object(object_tag, chr_num) \
        chr_equip_object_ID, \
        object_tag, \
        chr_num,

/*=============================================================================
// name: object_move_to_pad
// command id: 65
// info: move object to pad
//=============================================================================
// note: if object is assigned to padextra type, then object scale will be lost
//       after moving to target pad. object will inherit rotation from target pad
//===========================================================================*/
#define object_move_to_pad_ID 0x65
#define object_move_to_pad_LENGTH 0x04
#define object_move_to_pad(object_tag, pad) \
        object_move_to_pad_ID, \
        object_tag, \
        CharArrayFrom16Rev(pad),

/*=============================================================================
// name: door_open
// command id: 66
// info: open tagged door
//=============================================================================
// note: open tagged door even if locked
//===========================================================================*/
#define door_open_ID 0x66
#define door_open_LENGTH 0x02
#define door_open(object_tag) \
        door_open_ID, \
        object_tag,

/*=============================================================================
// name: door_close
// command id: 67
// info: close tagged door
//===========================================================================*/
#define door_close_ID 0x67
#define door_close_LENGTH 0x02
#define door_close(object_tag) \
        door_close_ID, \
        object_tag,

/*=============================================================================
// name: if_door_state_equal
// command id: 68
// info: if tagged door state matches any of bitfield argument, goto label
//=============================================================================
// note: use DOOR_STATE_# flags for door state argument. flags can be combined
//===========================================================================*/
#define if_door_state_equal_ID 0x68
#define if_door_state_equal_LENGTH 0x04
#define if_door_state_equal(object_tag, door_state, label) \
        if_door_state_equal_ID, \
        object_tag, \
        door_state, \
        label,

/*=============================================================================
// name: if_door_has_been_opened_before
// command id: 69
// info: if tagged door has been opened before, goto label
//=============================================================================
// note: if tagged door is open by default in setup, then it must be closed before
//       it will check if opened again
//===========================================================================*/
#define if_door_has_been_opened_before_ID 0x69
#define if_door_has_been_opened_before_LENGTH 0x03
#define if_door_has_been_opened_before(object_tag, label) \
        if_door_has_been_opened_before_ID, \
        object_tag, \
        label,

/*=============================================================================
// name: door_set_lock
// command id: 6A
// info: set tagged door's lock with flags
//=============================================================================
// note: use DOOR_LOCK_# flags for lock argument. lock flags are same as used
//       within setup for doors and keys
//===========================================================================*/
#define door_set_lock_ID 0x6A
#define door_set_lock_LENGTH 0x03
#define door_set_lock(object_tag, lock_flag) \
        door_set_lock_ID, \
        object_tag, \
        lock_flag,

/*=============================================================================
// name: door_unset_lock
// command id: 6B
// info: unset tagged door's lock with flags
//=============================================================================
// note: use DOOR_LOCK_# flags for lock argument. lock flags are same as used
//       within setup for doors and keys
//===========================================================================*/
#define door_unset_lock_ID 0x6B
#define door_unset_lock_LENGTH 0x03
#define door_unset_lock(object_tag, lock_flag) \
        door_unset_lock_ID, \
        object_tag, \
        lock_flag,

/*=============================================================================
// name: if_door_lock_equal
// command id: 6C
// info: if tagged door's lock flags matches any lock flag argument, goto label
//=============================================================================
// note: use DOOR_LOCK_# flags for lock argument. lock flags are same as used
//       within setup for doors and keys
//===========================================================================*/
#define if_door_lock_equal_ID 0x6C
#define if_door_lock_equal_LENGTH 0x04
#define if_door_lock_equal(object_tag, lock_flag, label) \
        if_door_lock_equal_ID, \
        object_tag, \
        lock_flag, \
        label,

/*=============================================================================
// name: if_objective_num_complete
// command id: 6D
// info: if objective # completed, goto label
//=============================================================================
// note: ignores difficulty settings. for example - if game on agent and player
// completes an unlisted 00 agent objective, checking that objective num will
// goto label
//===========================================================================*/
#define if_objective_num_complete_ID 0x6D
#define if_objective_num_complete_LENGTH 0x03
#define if_objective_num_complete(obj_num, label) \
        if_objective_num_complete_ID, \
        obj_num, \
        label,

/*=============================================================================
// name: guard_try_unknown6E
// command id: 6E
// info: unknown command, goto label
//=============================================================================
// note: sets chr->padpreset1
// bitfield (hex):
// 0001: sets to nearest pad to path to bond
// 0004: ???
// 0008: ???
// 0010: ???
// 0020: ???
//===========================================================================*/
#define guard_try_unknown6E_ID 0x6E
#define guard_try_unknown6E_LENGTH 0x03
#define guard_try_unknown6E(unknown_flag, label) \
        guard_try_unknown6E_ID, \
        unknown_flag, \
        label,

/*=============================================================================
// name: guard_try_unknown6F
// command id: 6F
// info: unknown command, goto label
//=============================================================================
// note: sets chr->padpreset1
// bitfield (hex):
// 0001: set to nearest pad in direction of bond
// 0004: ???
// 0008: ???
// 0010: ???
// 0020: ???
//===========================================================================*/
#define guard_try_unknown6F_ID 0x6F
#define guard_try_unknown6F_LENGTH 0x03
#define guard_try_unknown6F(unknown_flag, label) \
        guard_try_unknown6F_ID, \
        unknown_flag, \
        label,

/*=============================================================================
// name: if_game_difficulty_less_than
// command id: 70
// info: if current difficulty < difficulty argument, goto label
//=============================================================================
// note: provided argument will compare the following difficult settings
// 01: agent only
// 02: agent/secret agent
// 03: agent/secret agent/00 agent
//===========================================================================*/
#define if_game_difficulty_less_than_ID 0x70
#define if_game_difficulty_less_than_LENGTH 0x03
#define if_game_difficulty_less_than(argument, label) \
        if_game_difficulty_less_than_ID, \
        argument, \
        label,

/*=============================================================================
// name: if_game_difficulty_greater_than
// command id: 71
// info: if current difficulty > difficulty argument, goto label
//=============================================================================
// note: provided argument will compare the following difficult settings
// 00: secret agent/00 agent/007
// 01: 00 agent/007
// 02: 007 only
//===========================================================================*/
#define if_game_difficulty_greater_than_ID 0x71
#define if_game_difficulty_greater_than_LENGTH 0x03
#define if_game_difficulty_greater_than(argument, label) \
        if_game_difficulty_greater_than_ID, \
        argument, \
        label,

/*=============================================================================
// name: if_mission_time_less_than
// command id: 72
// info: if current mission time (in seconds) < seconds argument, goto label
//=============================================================================
// note: converts (unsigned) seconds to float and compares against mission timer
//===========================================================================*/
#define if_mission_time_less_than_ID 0x72
#define if_mission_time_less_than_LENGTH 0x04
#define if_mission_time_less_than(seconds, label) \
        if_mission_time_less_than_ID, \
        CharArrayFrom16Rev(seconds), \
        label,

/*=============================================================================
// name: if_mission_time_greater_than
// command id: 73
// info: if current mission time (in seconds) > seconds argument, goto label
//=============================================================================
// note: converts (unsigned) seconds to float and compares against mission timer
//===========================================================================*/
#define if_mission_time_greater_than_ID 0x73
#define if_mission_time_greater_than_LENGTH 0x04
#define if_mission_time_greater_than(seconds, label) \
        if_mission_time_greater_than_ID, \
        CharArrayFrom16Rev(seconds), \
        label,

/*=============================================================================
// name: if_system_power_time_less_than
// command id: 74
// info: if system powered on time (in minutes) < minutes argument, goto label
//=============================================================================
// note: converts (unsigned) minutes to float and compares against system time
//===========================================================================*/
#define if_system_power_time_less_than_ID 0x74
#define if_system_power_time_less_than_LENGTH 0x04
#define if_system_power_time_less_than(minutes, label) \
        if_system_power_time_less_than_ID, \
        CharArrayFrom16Rev(minutes), \
        label,

/*=============================================================================
// name: if_system_power_time_greater_than
// command id: 75
// info: if system powered on time (in minutes) > minutes argument, goto label
//=============================================================================
// note: converts (unsigned) minutes to float and compares against system time
//===========================================================================*/
#define if_system_power_time_greater_than_ID 0x75
#define if_system_power_time_greater_than_LENGTH 0x04
#define if_system_power_time_greater_than(minutes, label) \
        if_system_power_time_greater_than_ID, \
        CharArrayFrom16Rev(minutes), \
        label,

/*=============================================================================
// name: if_level_id_less_than
// command id: 76
// info: if current level id < level id argument, goto label
//=============================================================================
// note: level id uses LEVELID enum values, not briefing menu stage number
//===========================================================================*/
#define if_level_id_less_than_ID 0x76
#define if_level_id_less_than_LENGTH 0x03
#define if_level_id_less_than(level_id, label) \
        if_level_id_less_than_ID, \
        level_id, \
        label,

/*=============================================================================
// name: if_level_id_greater_than
// command id: 77
// info: if current level id > level id argument, goto label
//=============================================================================
// note: level id uses LEVELID enum values, not briefing menu stage number
//===========================================================================*/
#define if_level_id_greater_than_ID 0x77
#define if_level_id_greater_than_LENGTH 0x03
#define if_level_id_greater_than(level_id, label) \
        if_level_id_greater_than_ID, \
        level_id, \
        label,

/*=============================================================================
// name: if_guard_hits_less_than
// command id: 78
// info: if guard's hits taken < hit_num, goto label
//=============================================================================
// note: compares signed byte against chr->numarghs. hits count even if guard
//       is invincible
//===========================================================================*/
#define if_guard_hits_less_than_ID 0x78
#define if_guard_hits_less_than_LENGTH 0x03
#define if_guard_hits_less_than(hit_num, label) \
        if_guard_hits_less_than_ID, \
        hit_num, \
        label,

/*=============================================================================
// name: if_guard_hits_greater_than
// command id: 79
// info: if guard's hits taken > hit_num, goto label
//=============================================================================
// note: compares signed byte against chr->numarghs. hits count even if guard
//       is invincible
//===========================================================================*/
#define if_guard_hits_greater_than_ID 0x79
#define if_guard_hits_greater_than_LENGTH 0x03
#define if_guard_hits_greater_than(hit_num, label) \
        if_guard_hits_greater_than_ID, \
        hit_num, \
        label,

/*=============================================================================
// name: if_guard_hits_missed_less_than
// command id: 7A
// info: if bond's shot missed/landed near guard total < missed_num, goto label
//=============================================================================
// note: compares signed byte against chr->numclosearghs
//===========================================================================*/
#define if_guard_hits_missed_less_than_ID 0x7A
#define if_guard_hits_missed_less_than_LENGTH 0x03
#define if_guard_hits_missed_less_than(missed_num, label) \
        if_guard_hits_missed_less_than_ID, \
        missed_num, \
        label,

/*=============================================================================
// name: if_guard_hits_missed_greater_than
// command id: 7B
// info: if bond's shot missed/landed near guard total > missed_num, goto label
//=============================================================================
// note: compares signed byte argument against chr->numclosearghs
//===========================================================================*/
#define if_guard_hits_missed_greater_than_ID 0x7B
#define if_guard_hits_missed_greater_than_LENGTH 0x03
#define if_guard_hits_missed_greater_than(missed_num, label) \
        if_guard_hits_missed_greater_than_ID, \
        missed_num, \
        label,

/*=============================================================================
// name: if_chr_health_less_than
// command id: 7C
// info: if chr's health < health argument, goto label
//=============================================================================
// note: argument is unsigned. converted to float and compares different between
// chr->maxdamage - chr->damage. default guard health is 40 (0x28), or after
// float conversion 4.0f. armour is tested
//===========================================================================*/
#define if_chr_health_less_than_ID 0x7C
#define if_chr_health_less_than_LENGTH 0x04
#define if_chr_health_less_than(chr_num, health, label) \
        if_chr_health_less_than_ID, \
        chr_num, \
        health, \
        label,

/*=============================================================================
// name: if_chr_health_greater_than
// command id: 7D
// info: if chr's health > health argument, goto label
//=============================================================================
// note: argument is unsigned. converted to float and compares different between
// chr->maxdamage - chr->damage. default guard health is 40 (0x28), or after
// float conversion 4.0f. armour is tested
//===========================================================================*/
#define if_chr_health_greater_than_ID 0x7D
#define if_chr_health_greater_than_LENGTH 0x04
#define if_chr_health_greater_than(chr_num, health, label) \
        if_chr_health_greater_than_ID, \
        chr_num, \
        health, \
        label,

/*=============================================================================
// name: if_chr_was_damaged_since_last_check
// command id: 7E
// info: if chr has taken damage since last check, goto label
//=============================================================================
// note: checks chr->chrflags if CHRFLAG_WAS_DAMAGED is set. if true, unset flag
// and goto label. CHRFLAG_WAS_DAMAGED is set if guard took damage (not invincible)
//===========================================================================*/
#define if_chr_was_damaged_since_last_check_ID 0x7E
#define if_chr_was_damaged_since_last_check_LENGTH 0x03
#define if_chr_was_damaged_since_last_check(chr_num, label) \
        if_chr_was_damaged_since_last_check_ID, \
        chr_num, \
        label,

/*=============================================================================
// name: if_bond_health_less_than
// command id: 7F
// info: if bond's health < health argument, goto label
//=============================================================================
// note: does not check armour. health argument is unsigned, argument range is
//       between 00 and FF, with FF equal to 100% health
//===========================================================================*/
#define if_bond_health_less_than_ID 0x7F
#define if_bond_health_less_than_LENGTH 0x03
#define if_bond_health_less_than(health, label) \
        if_bond_health_less_than_ID, \
        health, \
        label,

/*=============================================================================
// name: if_bond_health_greater_than
// command id: 80
// info: if bond's health > health argument, goto label
//=============================================================================
// note: does not check armour. health argument is unsigned, argument range is
//       between 00 and FF, with FF equal to 100% health
//===========================================================================*/
#define if_bond_health_greater_than_ID 0x80
#define if_bond_health_greater_than_LENGTH 0x03
#define if_bond_health_greater_than(health, label) \
        if_bond_health_greater_than_ID, \
        health, \
        label,

/*=============================================================================
// name: local_byte_1_set
// command id: 81
// info: set chr->flags byte value to byte argument
//=============================================================================
// note: argument is unsigned. this is a private byte that is stored in chr struct.
//       it can be used for anything. default value is 0
//===========================================================================*/
#define local_byte_1_set_ID 0x81
#define local_byte_1_set_LENGTH 0x02
#define local_byte_1_set(set_byte) \
        local_byte_1_set_ID, \
        set_byte,

/*=============================================================================
// name: local_byte_1_add
// command id: 82
// info: add byte argument to chr->flags byte value
//=============================================================================
// note: argument is unsigned, add value is clamped at 0xFF (255 dec). this is
// a private byte that is stored in chr struct. it can be used for anything.
// default value is 0
//===========================================================================*/
#define local_byte_1_add_ID 0x82
#define local_byte_1_add_LENGTH 0x02
#define local_byte_1_add(add_byte) \
        local_byte_1_add_ID, \
        add_byte,
#endif /* bloque partido */
