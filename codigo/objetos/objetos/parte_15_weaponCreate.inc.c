
// PD: weaponCreate
WeaponObjRecord* weaponCreate(bool musthaveprop, bool musthavemodel, ModelFileHeader *modeldef)
{
    s32 i;
    WeaponObjRecord *tmp;
    WeaponObjRecord *sp4c = NULL;
    WeaponObjRecord *sp48 = NULL;
    s32 sp44 = -1;
    s32 sp40 = -1;
    s32 sp3c = -1;

    for (i = g_NextWeaponSlot; TRUE; )
    {

        if (g_WeaponSlots[i].prop == NULL)
        {
            if (!musthaveprop && !musthavemodel)
            {
                sp44 = i;
                break;
            }
        }  else if ((g_WeaponSlots[i].runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) == 0 && (g_WeaponSlots[i].state & PROPSTATE_RESPAWN) == 0)
        {
            WeaponObjRecord* slot = &g_WeaponSlots[i];
            if (((slot->timer <= 0) && (slot->prop->parent == NULL))
                    || (((slot->weaponnum == ITEM_REMOTEMINE) || (slot->weaponnum == ITEM_PROXIMITYMINE) || (slot->weaponnum == ITEM_TIMEDMINE))
                            && ((slot->prop->parent == NULL) || (slot->prop->parent->type == PROP_TYPE_OBJ) || (slot->prop->parent->type == PROP_TYPE_DOOR) || (slot->prop->parent->type == PROP_TYPE_WEAPON))))
            {
                if (!musthavemodel || modelmgrCanSlotFitRwdata(slot->model, modeldef))
                {
                    if ((slot->prop->flags & PROPFLAG_ONSCREEN) == 0 && sp40 < 0)
                    {
                        sp40 = i;
                    }

                    if (sp3c < 0)
                    {
                        sp3c = i;
                    }
                }
            }
        }

        i = (i + 1) % MAX_WEAPON_SLOTS;

        if (i == g_NextWeaponSlot)
        {
            break;
        }
    }

    if (sp44 >= 0)
    {
        g_NextWeaponSlot = (sp44 + 1) % MAX_WEAPON_SLOTS;
        return &g_WeaponSlots[sp44];
    }

    tmp = (WeaponObjRecord *)setupFindObjForReuse(PROPDEF_COLLECTABLE, (ObjectRecord **)&sp4c, (ObjectRecord **)&sp48, musthaveprop, musthavemodel, modeldef);

    if (tmp)
    {
        return tmp;
    }

    if (sp40 >= 0)
    {
        if (g_WeaponSlots[sp40].prop)
        {
            objFreePermanently((ObjectRecord *)&g_WeaponSlots[sp40], TRUE);
        }

        g_NextWeaponSlot = (sp40 + 1) % MAX_WEAPON_SLOTS;
        return (g_WeaponSlots + sp40);
    }

    if (sp4c)
    {
        if (sp4c->prop)
        {
            objFreePermanently((ObjectRecord *)sp4c, TRUE);
        }

        return sp4c;
    }

    if (sp3c >= 0)
    {
        if (g_WeaponSlots[sp3c].prop)
        {
            objFreePermanently((ObjectRecord *)&g_WeaponSlots[sp3c], TRUE);
        }

        g_NextWeaponSlot = (sp3c + 1) % MAX_WEAPON_SLOTS;
        return (g_WeaponSlots + sp3c);
    }

    if (sp48)
    {
        if (sp48->prop)
        {
            objFreePermanently((ObjectRecord *)sp48, TRUE);
        }

        return sp48;
    }

    return NULL;
}


void sub_GAME_7F051588(void)
{
    weaponCreate(FALSE, FALSE, NULL);
}


HatRecord *hatCreate(bool musthaveprop, bool musthavemodel, ModelFileHeader *modeldef)
{
	s32 i;
	HatRecord *tmp;
	HatRecord *sp5c = NULL;
	HatRecord *sp58 = NULL;
	s32 sp54 = -1;
	s32 var_s1 = -1;
	s32 var_s3 = -1;

	for (i = g_NextHatSlot; TRUE; )
	{
		if (g_HatSlots[i].prop == NULL)
		{
			if (!musthaveprop && !musthavemodel)
			{
				sp54 = i;
				break;
			}
		}
		else if ((g_HatSlots[i].runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) == 0
				&& g_HatSlots[i].prop->parent == NULL
				&& (!musthavemodel || modelmgrCanSlotFitRwdata(g_HatSlots[i].model, modeldef)))
		{
			if ((g_HatSlots[i].prop->flags & PROPFLAG_ONSCREEN) == 0 && var_s1 < 0)
			{
				var_s1 = i;
			}

			if (var_s3 < 0)
			{
				var_s3 = i;
			}
		}

		i = (i + 1) % MAX_HAT_SLOTS;

		if (i == g_NextHatSlot)
		{
			break;
		}
	}

	if (sp54 >= 0)
	{
		g_NextHatSlot = (sp54 + 1) % MAX_HAT_SLOTS;
		return (g_HatSlots + sp54);
	}

	tmp = (HatRecord *)setupFindObjForReuse(PROPDEF_HAT, (ObjectRecord **)&sp5c, (ObjectRecord **)&sp58, musthaveprop, musthavemodel, modeldef);

	if (tmp)
	{
		return tmp;
	}

	if (var_s1 >= 0)
	{
		if (g_HatSlots[var_s1].prop)
		{
			objFreePermanently((ObjectRecord*)&g_HatSlots[var_s1], TRUE);
		}

		g_NextHatSlot = (var_s1 + 1) % MAX_HAT_SLOTS;
		return (g_HatSlots + var_s1);
	}

	if (sp5c)
	{
		if (sp5c->prop)
		{
			objFreePermanently((ObjectRecord*)sp5c, TRUE);
		}

		return sp5c;
	}

	if (var_s3 >= 0)
	{
		if (g_HatSlots[var_s3].prop)
		{
			objFreePermanently((ObjectRecord*)&g_HatSlots[var_s3], TRUE);
		}

		g_NextHatSlot = (var_s3 + 1) % MAX_HAT_SLOTS;
		return (g_HatSlots + var_s3);
	}

	if (sp58)
	{
		if (sp58->prop)
		{
			objFreePermanently((ObjectRecord*)sp58, TRUE);
		}

		return sp58;
	}

	return NULL;
}


HatRecord* sub_GAME_7F0518A8(void)
{
    return hatCreate(0, 0, NULL);
}


AmmoCrateRecord *ammocrateAllocate(void)
{
    s32 i;

    // Try to find a free one
    for (i = 0; i < MAX_AMMO_CRATES; i++)
    {
        if (g_AmmoCrates[i].prop == NULL)
        {
            return (g_AmmoCrates + i);
        }
    }

    // Find one that can be freed off-screen
    for (i = 0; i < MAX_AMMO_CRATES; i++)
    {
        if ((g_AmmoCrates[i].runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) == 0
                && (g_AmmoCrates[i].state & PROPSTATE_RESPAWN) == 0
                && g_AmmoCrates[i].prop->parent == NULL
                && (g_AmmoCrates[i].prop->flags & 0x02) == 0)
        {
            objFreePermanently(&g_AmmoCrates[i], TRUE);
            return (g_AmmoCrates + i);
        }
    }

    // Find one that can be freed on-screen
    for (i = 0; i < MAX_AMMO_CRATES; i++)
    {
        if ((g_AmmoCrates[i].runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) == 0
                && (g_AmmoCrates[i].state & PROPSTATE_RESPAWN) == 0
                && g_AmmoCrates[i].prop->parent == NULL)
        {
            objFreePermanently(&g_AmmoCrates[i], TRUE);
            return (g_AmmoCrates + i);
        }
    }

    return NULL;
}


void trigger_remote_mine_detonation(void)
{
    u32 uVar1 = 1 << (get_cur_playernum());
    g_RemoteMineOwnerTriggerFlag = uVar1 | g_RemoteMineOwnerTriggerFlag;
    sndPlaySfx(g_musicSfxBufferPtr, WATCH_DETONATE_MINE_SFX, NULL);
}


/**
 * Get Key with ID from Prop (or child of prop)
 * @param ID: ID of key
 * @param prop: Prop to search
 * @return: Key if found
 * @RenameTo: objGetKeyIfExist
*/
KeyRecord *check_if_entry_is_collectable(s32 ID, PropRecord *prop) //#MATCH
{
    KeyRecord * key;
    PropRecord *p;

    if (prop->type == PROPDEF_KEY)
    {
        key = prop->obj;
        if (ID == key->keyID)
        {
            return key;
        }
    }

    for (p = prop->child; p; p = p->prev)
    {
        key = check_if_entry_is_collectable(ID, p);
        if (key)
        {
            return key;
        }
    }
    return NULL;
}




/**
 * Get Key if has been "dropped"
 * @param KeyID: ID of Key to Find
 * @return: Key if found and "Dropped"
 * @RenameTo: objGetKeyIfDropped
*/
KeyRecord *weaponFindThrown(s32 KeyID) //MATCH
{
    KeyRecord  *obj;
    PropRecord *prop;

    for (prop = chrpropGetActiveTail(); prop; prop = prop->prev)
    {
        obj = check_if_entry_is_collectable(KeyID, prop);
        if (obj && (!(obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)))
        {
            return obj;
        }
    }

    return NULL;
}

void add_obj_to_temp_proxmine_table(WeaponObjRecord* proxy)
{
    s32 i = 0;

    while (1) {
        if (proxy_mine_table[i] == NULL)
        {
            proxy_mine_table[i] = proxy;
            #ifdef DEBUG
                assert(i<PROXIMITYARRMAX);
            #endif

            return;
        }
        i++;
        if (i == 30)
        {
            return;
        }
    }
}


void remove_obj_from_temp_proxmine_table(WeaponObjRecord* proxy)
{
    s32 i = 0;

    while (1)
    {
        if (proxy_mine_table[i] == proxy)
        {
            proxy_mine_table[i] = NULL;
            return;
        }
        i++;
        if (i == 30)
        {
            return;
        }
    }
}

/*
* Address: 0x7f051bcc
*/
void detonate_proxmine_In_range(coord3d* pos)
{
    s32 i;
    for (i = 0; i < 30; i++)
    {
        WeaponObjRecord* obj = proxy_mine_table[i];

        if (obj && (obj->timer == 1))
        {
            f32 diff_x;
            f32 diff_z;
            f32 diff_y;
            f32 dist_sqr;
            diff_x = pos->x - obj->runtime_pos.x;
            diff_y = pos->y - obj->runtime_pos.y;
            diff_z = pos->z - obj->runtime_pos.z;
            dist_sqr = (diff_x * diff_x) + (diff_y * diff_y) + (diff_z * diff_z);

            if (dist_sqr < PROXIMITY_MINE_TRIGGER_DISTANCE)
            {
                obj->timer = 0;
            }
        }
    }
}


void check_guard_detonate_proxmine(void)
{
    ChrRecord* guard;
    s32 numslots;
    s32 i;

    numslots = get_numguards();

    for (i = 0; i < numslots; i++)
    {
        guard = &g_ChrSlots[i];
        if ((guard->model != NULL) && (guard->hidden & CHRHIDDEN_BACKGROUND_AI))
        {
            coord3d pos;
            chrlvGetPatrolPercentOrPosition(guard, &pos);
            detonate_proxmine_In_range(&pos);
        }
    }
}


void propweaponSetDual(WeaponObjRecord *leftweapon, WeaponObjRecord *rightweapon) //#MATCH
{
    leftweapon->LinkedWeaponType  = rightweapon->weaponnum;
    leftweapon->dualweapon        = rightweapon;
    rightweapon->LinkedWeaponType = leftweapon->weaponnum;
    rightweapon->dualweapon       = leftweapon;
}


PropRecord* complete_object_data_block_return_position_entry(WeaponObjRecord* obj, ModelFileHeader* model_header, PropRecord* prop, Model* model)
{
    prop = objInit((ObjectRecord*)obj, model_header, prop, model);
    if (prop != NULL)
    {
        prop->type = 4;
        weaponSetGunfireVisible(prop, 0);
    }

    return prop;
}


PropRecord* sub_GAME_7F051DD8(struct ObjectRecord* arg0, ModelFileHeader* arg1)
{
    PropRecord* prop;

    prop = objInitWithModelDef(arg0, arg1);
    if (prop != NULL)
    {
        prop->type = PROP_TYPE_WEAPON;
        weaponSetGunfireVisible(prop, 0);
    }
    return prop;
}


bool chrEquipWeapon(WeaponObjRecord *wep, ChrRecord *chr)
{
    WeaponObjRecord *wep2;
    GUNHAND hand = wep->flags & PROPFLAG_WEAPON_LEFTHANDED;

    if (wep->flags & PROPFLAG_WEAPON_LEFTHANDED)
    {
        hand = GUNLEFT;
    }
    else
    {
        hand = GUNRIGHT;
    }

    wep2 = wep;
    if (wep2->prop && wep2->model)
    {
        if (!(wep2->flags & PROPFLAG_CONCEAL_GUN))
        {
            if (!chr->weapons_held[hand])
            {
                wep2->model->attachedto = chr->model;

                if (hand == GUNRIGHT)
                {
                    wep2->model->attachedto_objinst = chr->model->obj->Switches[3];
                }
                else
                {
                    wep2->model->attachedto_objinst = chr->model->obj->Switches[5];
                }

                chr->weapons_held[hand] = wep2->prop;

                if (wep2->flags & PROPFLAG_IS_DOUBLE && chr->weapons_held[1 - hand])
                {
                    propweaponSetDual(wep2, chr->weapons_held[1 - hand]->obj);
                }
            }
            else
            {
                 #ifdef DEBUG
                    osSyncPrintf("attempted multiple attach!!!\n");
                #endif
                return FALSE;
            }
        }
        chrpropReparent(wep2->prop, chr->prop);
    }
    return TRUE;
}


PropRecord *sub_GAME_7F051F30(WeaponObjRecord *weapon, ChrRecord *chr, ModelFileHeader *modeldef, PropRecord *prop, Model *model)
{
	prop = complete_object_data_block_return_position_entry(weapon, modeldef, prop, model);

	if (prop && weapon->model)
	{
		f32 scale = weapon->extrascale * (1.0f / 256.0f);

		modelSetScale(weapon->model, weapon->model->scale * scale);
        chrEquipWeapon(weapon, chr);
        if (weapon->model);
	}

	return prop;
}


void sub_GAME_7F051FD4(WeaponObjRecord *weapon, ChrRecord *chr)
{
	u32 stack;
	s32 modelnum = weapon->obj;

	modelLoad(modelnum);
	sub_GAME_7F051F30(weapon, chr, PitemZ_entries[modelnum].header, 0, 0);
}


void sub_GAME_7F052030(WeaponObjRecord* arg0, ChrRecord* arg1)
{
    arg0->damage = (*(s32*)&arg0->damage) / M_U16_MAX_VALUE_F;
    sub_GAME_7F051FD4(arg0, arg1);
}


WeaponObjRecord blank_08_object_preset_1 = {
    0x0100, //extrascale
    0x0, //state
    0x08, //type
    0, //obj
    1, //pad
    0x00000000, //flags
    0, //flags2
    NULL, // prop
    NULL, // model
    {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    }, //mtx
    { 0.0, 0.0, 0.0 }, //runtime_pos
    {0x00000000 }, //runtime_bitflags
    NULL, //ptr_allocated_collisiondata_block
    NULL, //projectile/embedment
    0.0f, //maxdamage
    1000.0f,//damage
    { 0xFF, 0xFF, 0xFF, 0x00 }, // shadecol
    { 0xFF, 0xFF, 0xFF, 0x00 }, // nextcol
    ITEM_UNARMED, //weaponnum
    -1, //LinkedWeaponType
    -1, //timer
    NULL //dualweapon
};


/**
 * Address: 7F05206C
 *
 * @param modelnum: index into PitemZ_entries, which is enum PROP
 * @param weaponid: object_weapon.gun_pickup value
 */
ObjectRecord *create_new_item_instance_of_model(PROP modelnum, s32 weaponid)
{
    ModelFileHeader *modeldef;
    PropRecord *prop;
    Model *model;
    WeaponObjRecord *obj;

    modeldef = PitemZ_entries[modelnum].header;

    modelLoad(modelnum);

    prop = chrpropAllocate();

    model = modelmgrInstantiateModel(modeldef);

    obj = weaponCreate(prop == NULL, model == NULL, modeldef);

    if (prop == NULL)
    {
        prop = chrpropAllocate();
    }

    if (model == NULL)
    {
        model = modelmgrInstantiateModel(modeldef);
    }

    if (obj != NULL && prop != NULL && model != NULL)
    {
        WeaponObjRecord tmp = blank_08_object_preset_1;

        *obj = tmp;

        obj->weaponnum = weaponid;
        obj->obj = modelnum;

        complete_object_data_block_return_position_entry(obj, modeldef, prop, model);
    }
    else
    {
        obj = NULL;

        if (model != NULL)
        {
            clear_model_obj(model);
        }

        if (prop != NULL)
        {
            chrpropFree(prop);
        }
    }

    return (ObjectRecord *)obj;
}


/**
 * Set removed flag on hand
 */
void chrSetWeaponFlag4(ChrRecord *chr, GUNHAND hand) //#MATCH
{
    if (chr->weapons_held[hand])
    {
        chr->weapons_held[hand]->weapon->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
    }
}

WeaponObjRecord blank_08_object_preset_4001 = {
    0x0100, //extrascale
    0x0, //state
    0x08, //type
    0, //obj
    0x4001, //pad
    0x00000000, //flags
    0, //flags2
    NULL, //prop
    NULL, //model
    {
       1.0f, 0.0f, 0.0f, 0.0f,
       0.0f, 1.0f, 0.0f, 0.0f,
       0.0f, 0.0f, 1.0f, 0.0f,
       0.0f, 0.0f, 0.0f, 1.0f
    }, //mtx
    {0.0, 0.0, 0.0},//runtime_pos
    {0x00000000}, //runtime_bitflags
    NULL, //ptr_allocated_collisiondata_block
    NULL, //projectile/embedment
    0.0f, //maxdamage
    1000.0f, //damage
    { 0xFF, 0xFF, 0xFF, 0x00 }, // shadecol
    { 0xFF, 0xFF, 0xFF, 0x00 }, // nextcol
    ITEM_UNARMED, //weaponnu
    -1, //LinkedWeaponType
    -1, //timer
    NULL //dualweapon
};

/**
 * NTSC address 0x7F052214.
*/
PropRecord *something_with_generating_object(ChrRecord *self, s32 propid, ITEM_IDS itemid, s32 flags, WeaponObjRecord *weapon, ItemModelFileRecord *prop_header)
{
    Model *objinst;
    PropRecord *lastobjentry;

    if (!prop_header)
    {
        prop_header = PitemZ_entries[propid].header;
        modelLoad(propid);
    }

    lastobjentry = chrpropAllocate();
    objinst = modelmgrInstantiateModel((ModelFileHeader *)prop_header);

    if (!weapon)
    {
        weapon = weaponCreate(lastobjentry == NULL, objinst == NULL, (ModelFileHeader *)prop_header);
    }

    if (!lastobjentry)
    {
        lastobjentry = chrpropAllocate();
    }

    if (!objinst)
    {
        objinst = modelmgrInstantiateModel((ModelFileHeader *)prop_header);
    }

    if (weapon && lastobjentry && objinst)
    {
        WeaponObjRecord new_weapon = blank_08_object_preset_4001;
        *weapon = new_weapon;

        weapon->weaponnum = itemid;
        weapon->obj = propid;
        weapon->flags = flags | 0x4000;

        // pad = chrnum ???
        weapon->pad = self->chrnum;

        lastobjentry = sub_GAME_7F051F30(weapon, self, (ModelFileHeader *)prop_header, lastobjentry, objinst);
    }
    else
    {
        if (objinst)
        {
            clear_model_obj(objinst);
        }

        if (lastobjentry)
        {
            chrpropFree(lastobjentry);
            lastobjentry = NULL;
        }
    }

    return lastobjentry; //should be new weapon
}


/**
 * Add New Weapon to chr
 */
PropRecord *chrGiveWeapon(ChrRecord *self, s32 PropID, ITEM_IDS ItemID, s32 flags) //#MATCH
{
    return something_with_generating_object(self, PropID, ItemID, flags, NULL, NULL);
}


/**
 * Must remain immediately above chrRenderHeldWeapon for matching.
*/
ModelRenderData D_800322A4 = {
    0,
    1,
    3,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    0
};


/**
 * Render the weapon(s) characters are holding including the muzzle flash.
 * Address: 0x7f0523f8
 */
void chrRenderHeldWeapon(void *renderContext, GUNHAND hand, Gfx **gdl)
{
    ChrRecord *chr;
    PropRecord *prop;
    ObjectRecord *weaponObj;
    Model *heldModel;
    ModelRenderData renderData;
    Model *chrModel;
    u32 pad; // stack alignment for matching
    Mtxf rotationMtx;

    chr = ((ChrRenderContext *)renderContext)->chr;
    prop = chrGetEquippedWeaponProp(chr, hand);

    if (prop != NULL) {

        weaponObj = prop->obj;

        if (!(weaponObj->runtime_bitflags & RUNTIMEBITFLAG_00000800))
        {
            if ((s32)(weaponObj->flags2 << 12) >= 0) 
            {
                heldModel = weaponObj->model;
                renderData = D_800322A4;

                chrModel = chr->model;
                prop->flags |= PROPFLAG_ONSCREEN;

                renderData.basemtx = modelFindNodeMtx(chrModel, heldModel->attachedto_objinst, 0);

                if (hand == GUNLEFT) 
                {
                    matrix_4x4_set_rotation_around_z(3.1415927f, &rotationMtx);
                    matrix_4x4_multiply_in_place(renderData.basemtx, &rotationMtx);
                    renderData.basemtx = &rotationMtx;
                }

                renderData.mtxlist = dynAllocate(heldModel->obj->numMatrices * sizeof(Mtxf));
                instcalcmatrices(&renderData, heldModel);

                if (gdl != NULL) 
                {
                    if (!(weaponObj->runtime_bitflags & RUNTIMEBITFLAG_00000080)) 
                    {
                        *gdl = sub_GAME_7F06B120(*gdl, heldModel);
                    }
                }

                return;
            }
        }

        prop->flags &= ~PROPFLAG_ONSCREEN;
    }
}


/*
* Address: 0x7f052554
*/
TICKOP weaponTickPlayer(struct PropRecord* arg0)
{
    return objTickPlayer(arg0);
}




/*
* Address: 0x7f052574
*/
void weaponSetGunfireVisible(PropRecord *prop, s32 firing)
{
    ObjectRecord *obj = prop->obj;
    Model *model = obj->model;
    ModelNode *node;

    if (model && model->obj->Skeleton == &skeleton_prop_weapon) {
        node = model->obj->Switches[0];
        if (node) {
            struct ModelRwData_GunfireRecord *rwdata = modelGetNodeRwData(model, node);
            rwdata->visible = firing;
        }

        node = model->obj->Switches[2];
        if (node) {
            struct ModelRwData_BSPRecord *rwdata = modelGetNodeRwData(model, node);
            rwdata->visible = firing;
        }
    }
}



/*
* Address: 0x7f052604
*/
s32 weaponIsGunfireVisible(PropRecord *prop)
{
    ObjectRecord *obj = prop->obj;
    Model *model = obj->model;
    ModelNode *node;

    if (model && model->obj->Skeleton == &skeleton_prop_weapon) {
        node = model->obj->Switches[0];
        if (node) {
            struct ModelRwData_GunfireRecord *rwdata = modelGetNodeRwData(model, node);
            return rwdata->visible;
        }

        node = model->obj->Switches[2];
        if (node) {
            struct ModelRwData_BSPRecord *rwdata = modelGetNodeRwData(model, node);
            return rwdata->visible;
        }
    }

    return FALSE;
}




/*
* Alternative name: getHatType
* Address: 0x7f052684
*/
HATTYPE get_hat_model(PropRecord *prop) //#MATCH
{
    ObjectRecord *objinst = prop->obj;
    switch (objinst->obj)
    {
        case PROP_HATFURRY:
        case PROP_HATFURRYBROWN:
        case PROP_HATFURRYBLACK:
        {
            return HATTYPE_FURRY;
        }

        case PROP_HATTBIRD:
        case PROP_HATTBIRDBROWN:
        {
            return HATTYPE_BIRD;
        }

        case PROP_HATHELMET:
        case PROP_HATHELMETGREY:
        {
            return HATTYPE_HELMATE;
        }

        case PROP_HATMOON:

        {
            return HATTYPE_MOON;
        }
        case PROP_HATBERET:
        case PROP_HATBERETBLUE:
        case PROP_HATBERETRED:
        {
            return HATTYPE_BERRET;
        }

        case PROP_HATPEAKED:
        {
            return HATTYPE_PEAKED;
        }

        default:
        {
            return HATTYPE_OTHER;
        }
    }
}




