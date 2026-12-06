
void generate_language_specific_text_for_weapon(u8 *finalstring, ITEM_IDS itemtype)
{
    u32 morethan2players;

    morethan2players = FALSE;

    if (j_text_trigger != 0)
    {
          strcpy(finalstring,"");
          if (2 < getPlayerCount())
          {
              morethan2players = TRUE;
          }
    }
    else
    {
          if (getPlayerCount() < 3)
          {
             //Picked up
            strcpy(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_00_PICKEDUP)));
          }
    }

    switch(itemtype)
    {
        case ITEM_THROWKNIFE:
        case ITEM_GRENADE:
        case ITEM_TIMEDMINE:
        case ITEM_PROXIMITYMINE:
        case ITEM_REMOTEMINE:
        case ITEM_BOMBCASE:
        case ITEM_PLASTIQUE:
        case ITEM_BUG:
        case ITEM_MICROCAMERA:
        case ITEM_GOLDENEYEKEY:
        case ITEM_ROCKETROUND:
        case ITEM_GRENADEROUND :
        case ITEM_TOKEN:
            prepare_ammo_type_collection_text(finalstring,get_ammo_type_for_weapon(itemtype),1);
            return;
        case ITEM_KNIFE:
            //a hunting knife.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_20_AHUNTINGKNIFE)));
            break;
        case ITEM_WPPK:
            //a PP7.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_21_APPK)));
            break;
        case ITEM_WPPKSIL:
            //a silenced PP7.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_22_ASILENCEDPPK)));
            break;
        case ITEM_TT33:
            //a DD44 Dostovei.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_23_ATT33)));
            break;
        case ITEM_SKORPION:
            //a Klobb.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_24_ASPKORPION)));
            break;
        case ITEM_AK47:
            //a KF7 Soviet.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_25_ANAK47)));
            break;
        case ITEM_UZI:
            //a ZMG (9mm).
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_26_ANUZI)));
            break;
        case ITEM_MP5K:
            //a D5K Deutsche.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_27_ANMP5K)));
            break;
        case ITEM_MP5KSIL:
            //a silenced D5K.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_28_ASILENCEDMP5)));
            break;
        case ITEM_SPECTRE:
            //a Phantom.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_29_ASPECTRE)));
            break;
        case ITEM_M16:
            //an AR33 assault rifle.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2A_ANM16)));
            break;
        case ITEM_FNP90:
            //an RC-P90.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2B_ANFNP90)));
            break;
        case ITEM_SHOTGUN:
            //a shotgun.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2C_ASHOTGUN)));
            break;
        case ITEM_AUTOSHOT:
            //an automatic shotgun.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2D_ANAUTOSHOTGUN)));
            break;
        case ITEM_SNIPERRIFLE:
            //a sniper rifle.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2E_ASNIPERRIFLE)));
            break;
        case ITEM_GRENADELAUNCH:
            //a grenade launcher.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_2F_AGRENADELAUNCHER)));
            break;
        case ITEM_ROCKETLAUNCH:
            //a rocket launcher.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_30_AROCKETLAUNCHER)));
            break;
        case ITEM_RUGER:
            //a Cougar Magnum.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_31_ARUGERMAGNUM)));
            break;
        case ITEM_GOLDENGUN:
            //the Golden Gun.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_32_THEGOLDENGUN)));
            break;
        case ITEM_LASER:
            //a Moonraker laser.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_33_AMOOKRAKERLASER)));
            break;
        case ITEM_FLAREPISTOL:
            //a flare pistol.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_34_AFLAREPISTOL)));
            break;
        case ITEM_PITONGUN:
            //a piton gun.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_35_APITONGUN)));
            break;
        case ITEM_SILVERWPPK:
            //a silver PP7.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_36_ASILVERPPK)));
            break;
        case ITEM_GOLDWPPK:
            //a gold PP7.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_37_AGOLDPPK)));
            break;
        case ITEM_KEYCARD:
            //a keycard.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_38_AKEYCARD)));
            break;
        case ITEM_KEYYALE:
            //a yale key.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_39_AYALEKEY)));
            break;
        case ITEM_KEYBOLT:
            //a bolt key.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_3A_ABOLTKEY)));
            break;
        default:
            //a new weapon.
            strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_3B_ANEWWEAPON)));
            break;
    }

    if ((j_text_trigger != 0) && (!morethan2players))
    {
        if (finalstring[strlen(finalstring) - 1] == '\n')
        {
            finalstring[strlen(finalstring) - 1] = '\0';
        }
        //Picked up
        strcat(finalstring, langGet(getStringID(LPROPOBJ,PROPOBJ_STR_00_PICKEDUP)));
        strcat(finalstring,"\n");
    }

}


void display_text_for_weapon_in_lower_left_corner(ITEM_IDS weaponid)
{
    char acStack100 [100];

    generate_language_specific_text_for_weapon(acStack100,weaponid);
    HUDMESSAGEBOTTOM(acStack100);
    return;
}





// Perfect Dark propobj.c: s32 propPickupByPlayer(struct prop *prop, bool showhudmsg)
TICKOP propPickupByPlayer(PropRecord *prop, bool showstring)
{
    ObjectRecord *obj;
    TICKOP op;

    op = TICKOP_NONE;
    obj = prop->obj;

    if (g_CurrentPlayer->bonddead || g_ClockTimer == 0)
    {
        return TICKOP_NONE;
    }

    switch (obj->type)
    {
        case PROPDEF_KEY:
        {
            sndPlaySfx((struct ALBankAlt_s *)g_musicSfxBufferPtr, KEYCARD_SFX, 0);

            if (showstring)
            {
                char *text = bondinvGetActivatedTextObject(obj);

                if (text == NULL)
                {
                    text = langGet(getStringID(LPROPOBJ, PROPOBJ_STR_3C_PICKEDUPAKEY)); // "Picked up a key.\n",
                }

#if defined(VERSION_JP) || defined(VERSION_EU)
                jp_hudmsgBottomShow(text);
#else
                hudmsgBottomShow(text);
#endif
            }

            op = INV_ITEM_PICKUP;

            break;
        }

        case PROPDEF_MAGAZINE:
        {
            struct AmmoCrateRecord *crate;
            s32 amount;

            crate = (struct AmmoCrateRecord *)prop->obj;

            amount = get_ammo_in_magazine(crate);
            add_ammo_to_inventory(crate->ammoType, amount, 1, showstring);

            op = TICKOP_FREE;

            break;
        }

        case PROPDEF_AMMO:
        {
            struct MultiAmmoCrateRecord *multicrate;
            s32 i;
            s32 ammoquantity;
            AMMOTYPE ammotype;

            multicrate = (struct MultiAmmoCrateRecord *)prop->obj;

            for (i = AMMO_NONE; i < AMMOTYPE_GLOBAL_MAX; i++)
            {
                ammotype = i + 1;

                if (ammotype == AMMO_9MM_2)
                {
                    ammotype = AMMO_9MM;
                }

                ammoquantity = multicrate->slots[i].quantity;

                if (getPlayerCount() == 1)
                {
                    ammoquantity *= g_SoloAmmoMultiplier;
                }

                add_ammo_to_inventory(ammotype, ammoquantity, 0, showstring);
            }

            sndPlaySfx((struct ALBankAlt_s *)g_musicSfxBufferPtr, PICKUP_AMMO_SFX, 0);

            op = TICKOP_FREE;

            break;
        }

        case PROPDEF_COLLECTABLE: // weapon
        {
            WeaponObjRecord* wep;
            bool collected;
            s32 ammo_type;

            collected = 0;
            wep = (WeaponObjRecord *)prop->obj;

            set_sound_effect_for_weapontype_collection(wep->weaponnum);

            if (wep->weaponnum == ITEM_REMOTEMINE)
            {
                bondinvAddInvItem(ITEM_TRIGGER);
            }
            else if (wep->weaponnum == ITEM_TOKEN)
            {
                currentPlayerEquipWeaponWrapper(GUNRIGHT, ITEM_TOKEN);
            }

            if (obj->runtime_bitflags & RUNTIMEBITFLAG_DESTROYED)
            {
                if (wep->weaponnum < ITEM_BOMBCASE)
                {
                    bondinvAddWeaponByProp(prop);
                }

                if (showstring)
                {
                    char *text = bondinvGetActivatedTextObject(obj);

                    if (text)
                    {
#if defined(VERSION_JP) || defined(VERSION_EU)
                        jp_hudmsgBottomShow(text);
#else
                        hudmsgBottomShow(text);
#endif
                    }
                    else
                    {
                        display_text_for_weapon_in_lower_left_corner(wep->weaponnum);
                    }

                    collected = 1;
                }

                op = TICKOP_GIVETOPLAYER;
            }
            else
            {
                if (bondinvAddWeaponByProp(prop) != 0)
                {
                    collected = 1;
                }

                if (showstring)
                {
                    char *text = bondinvGetActivatedTextWeapon(wep->weaponnum);

                    if (text)
                    {
                        collected = 1;

#if defined(VERSION_JP) || defined(VERSION_EU)
                        jp_hudmsgBottomShow(text);
#else
                        hudmsgBottomShow(text);
#endif
                    }
                    else if (collected)
                    {
                        display_text_for_weapon_in_lower_left_corner(wep->weaponnum);
                    }
                }

                op = TICKOP_FREE;
            }

            ammo_type = get_ammo_type_for_weapon(wep->weaponnum);

            if (ammo_type)
            {
                s32 pickupqty = ammo_collected_from_weapon(wep);

                if (pickupqty > 0)
                {
                    if (check_cur_player_ammo_amount_in_inventory(ammo_type) < get_max_ammo_for_type(ammo_type))
                    {
                        s32 heldqty = check_cur_player_ammo_amount_in_inventory(ammo_type);

                        give_cur_player_ammo(ammo_type, heldqty + pickupqty);

                        if ((collected == 0) && showstring)
                        {
                            display_text_when_ammo_collected(ammo_type, pickupqty);
                        }
                    }
                }
            }

            break;
        }

        case PROPDEF_ARMOUR: // Body armor
        {
            bondviewAddCurrentPlayerArmor(((struct BodyArmourRecord *)prop->obj)->amount);
            sndPlaySfx((struct ALBankAlt_s *)g_musicSfxBufferPtr, ARMOUR_COLLECT_SFX, 0);

            if (showstring)
            {
                char *text = bondinvGetActivatedTextObject(obj);

                if (text == NULL)
                {
                    if (getPlayerCount() < 3)
                    {
                        text = langGet(getStringID(LPROPOBJ, PROPOBJ_STR_3D_PICKEDUPSOMEBODEYARMOUR)); // "Picked up some body armor.\n",
                    }
                    else
                    {
                        text = langGet(getStringID(LPROPOBJ, PROPOBJ_STR_3E_BODYARMOUR)); // "body armor.\n",
                    }

                }

#if defined(VERSION_JP) || defined(VERSION_EU)
                jp_hudmsgBottomShow(text);
#else
                hudmsgBottomShow(text);
#endif
            }

            op = TICKOP_FREE;

            break;
        }

        case PROPDEF_PROP:
        //case PROPDEF_ALARM:
        //case PROPDEF_CCTV:
        //case PROPDEF_GUARD:
        //case PROPDEF_MONITOR:
        //case PROPDEF_MULTI_MONITOR:
        //case PROPDEF_RACK:
        //case PROPDEF_AUTOGUN:
        //case PROPDEF_LINK:
        //case PROPDEF_DEBRIS:
        //case PROPDEF_UNK16:
        //case PROPDEF_HAT:
        //case PROPDEF_GUARD_ATTRIBUTE:
        //case PROPDEF_SWITCH:
        case PROPDEF_TAG:
        //case PROPDEF_OBJECTIVE_START:
        //case PROPDEF_OBJECTIVE_END:
        //case PROPDEF_OBJECTIVE_DESTROY_OBJECT:
        //case PROPDEF_OBJECTIVE_COMPLETE_CONDITION:
        //case PROPDEF_OBJECTIVE_FAIL_CONDITION:
        //case PROPDEF_OBJECTIVE_COLLECT_OBJECT:
        //case PROPDEF_OBJECTIVE_DEPOSIT_OBJECT:
        //case PROPDEF_OBJECTIVE_PHOTOGRAPH:
        //case PROPDEF_OBJECTIVE_NULL:
        //case PROPDEF_OBJECTIVE_ENTER_ROOM:
        //case PROPDEF_OBJECTIVE_DEPOSIT_OBJECT_IN_ROOM:
        //case PROPDEF_OBJECTIVE_COPY_ITEM:
        //case PROPDEF_WATCH_MENU_OBJECTIVE_TEXT:
        //case PROPDEF_GAS_RELEASING:
        //case PROPDEF_RENAME:
        //case PROPDEF_LOCK_DOOR:
        //case PROPDEF_VEHICHLE:
        //case PROPDEF_AIRCRAFT:
        //case PROPDEF_UNK41:
        //case PROPDEF_GLASS:
        //case PROPDEF_SAFE:
        //case PROPDEF_SAFE_ITEM:
        //case PROPDEF_TANK:
        //case PROPDEF_CAMERAPOS:
        case PROPDEF_TINTED_GLASS:
        default:
        {
            sndPlaySfx((struct ALBankAlt_s *)g_musicSfxBufferPtr, KEYCARD_SFX, 0);

            if (showstring)
            {
                char *text = bondinvGetActivatedTextObject(obj);
                if (text == NULL)
                {
                    text = langGet(getStringID(LPROPOBJ, PROPOBJ_STR_3F_PICKEDUPSOMETHING)); // "Picked up something.\n",
                }

#if defined(VERSION_JP) || defined(VERSION_EU)
                jp_hudmsgBottomShow(text);
#else
                hudmsgBottomShow(text);
#endif
            }

            op = TICKOP_GIVETOPLAYER;

            break;
        }
    }

    if ((op == TICKOP_FREE) && ((obj->runtime_bitflags & RUNTIMEBITFLAG_TAGGED) == 0))
    {
        objFree(obj, 0, (obj->state & RUNTIMEBITFLAG_REMOVE));

        return INV_ITEM_WEAPON;
    }

    if (op != TICKOP_NONE)
    {
        bondinvAddPropToInv(prop);

        return TICKOP_GIVETOPLAYER;
    }

    return TICKOP_NONE;
}


// They're missing from .h associated with them, meaning they're only found in the .c file.
// Move them to a .h to fix the issue. This will also fix the issue with other functions
// which couldn't be brought from decomp.me

extern bool objCanPickupFromSafe(ObjectRecord *obj);
extern s32 bondinvHasInvItem(ITEM_IDS weapon);
extern s32 get_ammo_type_for_weapon(ITEM_IDS weapon);
extern s32 get_max_ammo_for_weapon(ITEM_IDS weapon);
extern s32 get_ammo_count_for_weapon(ITEM_IDS weapon);
extern bool bondinvHasDualWeapon(ITEM_IDS right, ITEM_IDS left);
extern s32 check_cur_player_ammo_amount_in_inventory(AMMOTYPE type);

TICKOP objTickPlayer(struct PropRecord* prop)
{
    struct ObjectRecord* obj;

    obj = prop->obj;

    if ((objIsCollectable(obj) != 0) && (obj->type != PROPDEF_HAT))
    {
        if (obj->flags & PROPFLAG_UNCOLLECTABLE)
        {
            return TICKOP_NONE;
        }
    } 
    else 
    {
        if (!(obj->flags & PROPFLAG_00040000))
        {
            return TICKOP_NONE;
        }
    }

    if (obj->flags & PROPFLAG_00080000)
    {
        return TICKOP_NONE;
    }

    if (obj->runtime_bitflags & 0x80) 
    {
        if (((s32)obj->projectile->refreshrate > 0) && (obj->projectile->unk90 == 0)) 
        {
            return TICKOP_NONE;
        }
    }

    if (objCanPickupFromSafe(obj) == 0) 
    {
        return TICKOP_NONE;
    }

    if (obj->type == PROPDEF_COLLECTABLE) 
    {
        struct WeaponObjRecord* weaponObj;
        s32 var_a1;
        s32 obj_2;

        weaponObj = (WeaponObjRecord*)prop->obj;

        if (((weaponObj->weaponnum == ITEM_GRENADE) || (weaponObj->weaponnum == ITEM_GRENADEROUND))
            && ((weaponObj->timer >= 0) || (obj->runtime_bitflags & 4)))
        {
            return TICKOP_NONE;
        }

        if (((weaponObj->weaponnum == ITEM_REMOTEMINE)
                || (weaponObj->weaponnum == ITEM_PROXIMITYMINE)
                || (weaponObj->weaponnum == ITEM_TIMEDMINE)
                || (weaponObj->weaponnum == ITEM_BOMBCASE)
                || (weaponObj->weaponnum == ITEM_BUG)
                || (weaponObj->weaponnum == ITEM_MICROCAMERA)
                || (weaponObj->weaponnum == ITEM_PLASTIQUE))
            && ((weaponObj->timer >= 0) || (obj->runtime_bitflags & 4)))
        {
            return TICKOP_NONE;
        }

        if ((weaponObj->weaponnum == ITEM_ROCKETROUND) && (obj->runtime_bitflags & 0x80))
        {
            return TICKOP_NONE;
        }

        if (bondinvHasInvItem(weaponObj->weaponnum) != 0) 
        {
            if (get_ammo_type_for_weapon(weaponObj->weaponnum) != 0) 
            {
                if (get_ammo_count_for_weapon(weaponObj->weaponnum) >= get_max_ammo_for_weapon(weaponObj->weaponnum)) 
                {
                    if ((weaponObj->dualweapon != NULL) || (weaponObj->LinkedWeaponType >= 0)) 
                    {
                        if (weaponObj->dualweapon != NULL) 
                        {
                            var_a1 = weaponObj->dualweapon->weaponnum;
                            obj_2 = var_a1;
                        } 
                        else 
                        {
                            var_a1 = weaponObj->LinkedWeaponType;
                            obj_2 = var_a1;
                        }

                        if (weaponObj->flags & 0x10000000) 
                        {
                            var_a1 = weaponObj->weaponnum;
                        } 
                        else 
                        {
                            obj_2 = weaponObj->weaponnum;
                        }

                        if (bondinvHasDualWeapon(obj_2, var_a1) != 0) 
                        {
                            return TICKOP_NONE;
                        }
                    } 
                    else 
                    {
                        return TICKOP_NONE;
                    }
                }
            }
        }
    }
    else if (obj->type == PROPDEF_MAGAZINE)
    {
        struct AmmoCrateRecord* ammoCrateObj;

        ammoCrateObj = (AmmoCrateRecord*)prop->obj;

#if defined(VERSION_JP) || defined(VERSION_EU)
        if (check_cur_player_ammo_amount_in_inventory(ammoCrateObj->ammoType) >= get_max_ammo_for_type(ammoCrateObj->ammoType)
            && !(
                ((ammoCrateObj->ammoType == AMMO_GRENADE) && (!bondinvHasInvItem(ITEM_GRENADE)))
                || ((ammoCrateObj->ammoType == AMMO_REMOTEMINE) && (!bondinvHasInvItem(ITEM_REMOTEMINE)))
                || ((ammoCrateObj->ammoType == AMMO_PROXMINE) && (!bondinvHasInvItem(ITEM_PROXIMITYMINE)))
                || ((ammoCrateObj->ammoType == AMMO_TIMEDMINE) && (!bondinvHasInvItem(ITEM_TIMEDMINE)))
                || ((ammoCrateObj->ammoType == AMMO_KNIFE) && (!bondinvHasInvItem(ITEM_THROWKNIFE)))
            )
        ) {
            return TICKOP_NONE;
        }
#else
        if (check_cur_player_ammo_amount_in_inventory(ammoCrateObj->ammoType) >= get_max_ammo_for_type(ammoCrateObj->ammoType)) {
            return TICKOP_NONE;
        }
#endif
    } 
    else if (obj->type == PROPDEF_AMMO) 
    {
        struct MultiAmmoCrateRecord* multiAmmoCrateObj;
        s32 sp6C;
        s32 i;

        multiAmmoCrateObj = (MultiAmmoCrateRecord*)prop->obj;
        sp6C = 1;

        if (objGetDestroyedLevel(obj) != 0)
        {
            return 0;
        }

        for (i = 0; i < AMMOTYPE_GLOBAL_MAX; i++)
        {
            s32 sp64;

            sp64 = i + 1;

            if (i == 1) {
                sp64 = 1;
            }

            if (multiAmmoCrateObj->slots[i].quantity > 0) {
                if (check_cur_player_ammo_amount_in_inventory(sp64) < get_max_ammo_for_type(sp64)) {
                    sp6C = 0;
                    break;
                }

#if defined(VERSION_JP) || defined(VERSION_EU)
                if (((sp64 == AMMO_GRENADE) && (!bondinvHasInvItem(ITEM_GRENADE)))
                    || ((sp64 == AMMO_REMOTEMINE) && (!bondinvHasInvItem(ITEM_REMOTEMINE)))
                    || ((sp64 == AMMO_PROXMINE) && (!bondinvHasInvItem(ITEM_PROXIMITYMINE)))
                    || ((sp64 == AMMO_TIMEDMINE) && (!bondinvHasInvItem(ITEM_TIMEDMINE)))
                    || ((sp64 == AMMO_KNIFE) && (!bondinvHasInvItem(ITEM_THROWKNIFE))))
                {
                    sp6C = 0;
                    break;
                }
#endif
            }
        }

        if (sp6C) 
        {
            return TICKOP_NONE;
        }
    } 
    else if (obj->type == PROPDEF_ARMOUR) 
    {
        struct BodyArmourRecord* armorObj;
        s32 ignore;
        s32 sp58;

        armorObj = (BodyArmourRecord*)prop->obj;
        ignore = 0;

        if (armorObj->amount <= currentPlayerGetArmor()) 
        {
            ignore = 1;
        } 
        else if (getPlayerCount() >= 2) 
        {
            sp58 = get_scenario();

            if ((sp58 == 2) && (bondinvIsAliveWithFlag() != 0)) 
            {
                ignore = 1;
            } 
            else if ((sp58 == 3) && (bondinvHasGoldenGun() != 0)) 
            {
                ignore = 1;
            }
        }

        if (ignore != 0) 
        {
            return TICKOP_NONE;
        }
    }

    if ((bondviewGetPlayerPitchRadians() < -0.7853982f) && (g_CurrentPlayer->magnetattracttime < 0))
    {
        return TICKOP_NONE;
    }

    {
        f32 temp_f0;
        f32 temp_f12;
        f32 temp_f2;
#if defined(VERSION_US)
        s32 var_v0;
#endif
        struct PropRecord* temp_v0_5;
#if defined(VERSION_JP) || defined(VERSION_EU)
        s32 pad;
#endif
        s32 pickup;

        temp_v0_5 = getCurrentPlayerProp();

        temp_f0 = obj->runtime_pos.x - temp_v0_5->pos.x;
        temp_f12 = obj->runtime_pos.y - temp_v0_5->pos.y;
        temp_f2 = obj->runtime_pos.z - temp_v0_5->pos.z;

        if (g_CurrentPlayer->magnetattracttime >= 0x3C) 
        {
            pickup = (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) <= 122500.0f)
                && (temp_f12 >= -500.0f)
                && (temp_f12 <= 500.0f);
        } 
        else 
        {
            pickup = (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) <= 10000.0f)
                && (temp_f12 >= -200.0f)
                && (temp_f12 <= 200.0f);
        }

        if ((pickup != 0) && !(obj->flags2 & 0x1000)) 
        {
            struct StandTile* stan = temp_v0_5->stan;

            if ((stanTestLineUnobstructed(&stan, temp_v0_5->pos.x, temp_v0_5->pos.z, prop->pos.x, prop->pos.z, 2, 30.0f, 30.0f, 0.0f, 1.0f) == 0) || (stan != prop->stan))
            {
                pickup = 0;
            }
        }

        if (pickup != 0) 
        {
            return propPickupByPlayer(prop, TRUE);
        }

        return TICKOP_NONE;
    }
}


/*
* Address: 7F050D30
*/
bool objGetOnscreenRenderBounds(PropRecord *prop, coord3d *arg1, struct coord2d *arg2, struct coord2d *arg3)
{
    if (prop->flags & PROPFLAG_ONSCREEN)
    {
        ObjectRecord *obj = prop->obj;
        Mtxf *matrix = getsubmatrix(obj->model);

        arg1->z = matrix->m[3][2];

        if (arg1->z < 0)
        {
            arg1->x = matrix->m[3][0];
            arg1->y = matrix->m[3][1];

            arg3->f[0] = 0;
            arg3->f[1] = 0;

            arg2->f[0] = 0;
            arg2->f[1] = 0;

            modelGetXYExtents(obj->model, &arg2->f[1], &arg2->f[0], &arg3->f[1], &arg3->f[0]);

            return TRUE;
        }
    }

    return FALSE;
}


void sub_GAME_7F050DE8(Model* model)
{
    ModelNode* node;
    ModelFileHeader* header;
    union ModelRoData* rodata;
    union ModelRwData* rwdata;

    header = model->obj;
    node = header->RootNode;

    while (node != NULL)
    {
        switch (node->Opcode & 0xFF)
        {
            case MODELNODE_OPCODE_DLCOLLISION:
                rodata = node->Data;
                rwdata = modelGetNodeRwData(model, node);

                if ((rwdata->DisplayListCollisions.Vertices != rodata->DisplayListCollisions.Vertices) && (sub_GAME_7F04B590(header, node) != 0))
                {
                    sub_GAME_7F09C044(rwdata->DisplayListCollisions.Vertices);
                    rwdata->DisplayListCollisions.Vertices = rodata->DisplayListCollisions.Vertices;
                }
                break;
            case MODELNODE_OPCODE_LOD:
                modelApplyDistanceRelations(model, node);
                break;
            case MODELNODE_OPCODE_SWITCH:
                modelApplyToggleRelations(model, node);
                break;
            case MODELNODE_OPCODE_HEAD:
                modelApplyHeadRelations(model, node);
                break;
        }

        if (node->Child)
        {
            node = node->Child;
        }
        else
        {
            while (node)
            {
                if (node->Next)
                {
                    node = node->Next;
                    break;
                }

                node = node->Parent;
            }
        }
    }
}


PropRecord *hatApplyToChr(HatRecord *hat, ChrRecord *chr, ModelFileHeader *filedata, PropRecord *prop, Model *model)
{
    prop = objInit((ObjectRecord*)hat, filedata, prop, model);

    if (prop && hat->model)
    {
        f32 scale = hat->extrascale * (1.0f / 256.0f);

        modelSetScale(hat->model, hat->model->scale * scale);
        hat->model->attachedto = chr->model;
        hat->model->attachedto_objinst = chr->model->obj->Switches[6];

        chrpropReparent(prop, chr->prop);
        chr->handle_positiondata_hat = prop;
    }

    return prop;
}


void hatLoadAndApplyToChr(HatRecord *hat, PropRecord *arg1)
{
    s32 unused;
    s32 obj_idx;
    obj_idx = (u32) hat->obj;
    modelLoad(obj_idx);
    hatApplyToChr(hat, arg1, PitemZ_entries[obj_idx].header, NULL, 0);
}


void hatAssignToChr(HatRecord* hat, ChrRecord* chr)
{
    hat->damage = (*(s32*)&hat->damage / M_U16_MAX_VALUE_F);
    hatLoadAndApplyToChr(hat, chr);
}


PropRecord *hatCreateForChr(ChrRecord *chr, s32 modelnum, u32 flags)
{
    ModelFileHeader *modeldef;
    PropRecord *prop;
    Model *model;
    HatRecord *hat;

    modeldef = PitemZ_entries[modelnum].header;

    modelLoad(modelnum);
    prop = chrpropAllocate();
    model = modelmgrInstantiateModel(modeldef);
    hat = hatCreate(prop == NULL, model == NULL, modeldef);

    if (prop == NULL)
    {
        prop = chrpropAllocate();
    }

    if (model == NULL)
    {
        model = modelmgrInstantiateModel(modeldef);
    }

    if (hat && prop && model)
    {
        HatRecord tmp = {
            0x0100, // extrascale
            0x0,    // state
            0x11,   // type
            0,      // obj
            0,      // pad
            0x00004000, // flags
            0,      // flags2
            NULL,   // prop
            NULL,   // model

            { 1.0f, 0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f, 0.0f,
              0.0f, 0.0f, 1.0f, 0.0f,
              0.0f, 0.0f, 0.0f, 1.0f
            }, // mtx

            { 0.0f, 0.0f, 0.0f }, // runtime_pos

            { 0x00000000 }, // runtime_bitflags
            NULL, // ptr_allocated_collisiondata_block
            NULL, // projectile/embedment
            0.0f, // maxdamage
            1000.0f, // damage
            { 0xFF, 0xFF, 0xFF, 0x00 }, // shadecol
            { 0xFF, 0xFF, 0xFF, 0x00 }, // nextcol
        };

        *hat = tmp;

        hat->obj = modelnum;
        hat->flags = flags | PROPFLAG_ASSIGNEDTOCHR;
        hat->pad = chr->chrnum;

        prop = hatApplyToChr(hat, chr, modeldef, prop, model);
    }
    else
    {
        if (model)
        {
            clear_model_obj(model);
        }

        if (prop)
        {
            chrpropFree(prop);
            prop = NULL;
        }
    }

    return prop;
}

