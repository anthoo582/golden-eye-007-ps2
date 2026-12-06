
/**
 * Address: 7F04E720
 */
void sub_GAME_7F04E720(PropRecord *prop, struct ShotData *hitinfo)
{
    ObjectRecord *obj = prop->obj;
    Model *model;
    PropRecord *child;
    PropRecord *next;
    s32 hitpart;
    ModelNode *node;
    HitThing hit;
    s32 mtxindex;
    coord3d pos;
    s8 g[4];
    ModelNode *hitnode;

    if (hit.hitpos.z);

    if (((obj->runtime_bitflags & RUNTIMEBITFLAG_00001000) == FALSE) && (prop->flags & PROPFLAG_ONSCREEN))
    {
        // Dummy goto is needed for matching.
        goto dummy_label_995911;

dummy_label_995911:
        child = prop->child;

        while (child != NULL)
        {
            next = child->prev;
            sub_GAME_7F04E720(child, hitinfo);
            child = next;
        }

        model = obj->model;
        node = NULL;

        if ((obj->type == PROPDEF_DOOR) && (((((DoorRecord *) obj)->doorFlags & DOORFLAG_CLIP_TO_BBOX) || (((DoorRecord *) obj)->doorType == DOORTYPE_EYE)) || (((DoorRecord *) obj)->doorType == DOORTYPE_IRIS)))
        {
            hitpart = modelTestRayIntersectsTransformedBBox(&((DoorRecord *) obj)->bbox, &model->render_pos->pos, &hitinfo->viewOrigin, &hitinfo->viewDir);
            node = model->obj->RootNode;

            if (hitpart > HIT_NULL_PART)
            {
                if (!propobjFindHit(model, node, &hitinfo->viewOrigin, &hitinfo->viewDir, &hit, &mtxindex, &hitnode))
                {
                    hitpart = HIT_NULL_PART;
                }
            }
        }
        else
        {
            do
            {
                hitpart = modelFindNextProjectileHitCandidate(model, &hitinfo->viewOrigin, &hitinfo->viewDir, &node);

                if (hitpart > HIT_NULL_PART)
                {
                    if (propobjFindHit(model, node, &hitinfo->viewOrigin, &hitinfo->viewDir, &hit, &mtxindex, &hitnode))
                    {
                        break;
                    }
                }
            }
            while (hitpart > HIT_NULL_PART);
        }

        if (hitpart > HIT_NULL_PART)
        {
            bool penetrates;
            Mtxf *mtx;

            mtx = &model->render_pos[mtxindex].pos;
            pos.x = hit.hitpos.x;
            pos.y = hit.hitpos.y;
            pos.z = hit.hitpos.z;

            mtx4TransformVecInPlace(mtx, &pos);

            if ((-pos.z) <= hitinfo->maxdist)
            {
                penetrates = TRUE;

                if ((obj->flags & PROPFLAG2_00020000) == FALSE)
                {
                    if ((obj->type == PROPDEF_GLASS) || (obj->type == PROPDEF_TINTED_GLASS))
                    {
                        penetrates = FALSE;
                    }
                    else if ((obj->model->obj->Skeleton == (&skeleton_door)) && (hitnode == obj->model->obj->Switches[3]))
                    {
                        penetrates = FALSE;
                    }
                }

                chrpropAddBulletHit(hitinfo, prop, -pos.z, hitpart, node, &hit, mtxindex, (s32) hitnode, model, penetrates, (obj->flags2 & PROPFLAG2_00100000) != FALSE);
            }
        }
    }
}


// PD: obj_test_hit
void sub_GAME_7F04E9BC(PropRecord* prop, struct ShotData* shotdata)
{
    ObjectRecord *obj;
    f32 tmp;
    Model *model;
    struct ModelRoData_BoundingBoxRecord *bbox;

    obj = prop->obj;
    model = obj->model;
    bbox = chrobjGetBboxFromObjectRecord(obj);

    if ((prop->flags & PROPFLAG_ONSCREEN)
            && (obj->runtime_bitflags & RUNTIMEBITFLAG_00001000) == 0
            && (obj->flags2 & PROPFLAG2_SHOOTTHROUGH) == 0) {
        tmp = -(model->render_pos->pos.m[3][2] + chrpropSumMatrixNegZ(bbox, (Mtxf*)model->render_pos));

        if (tmp <= shotdata->maxdist) {
            sub_GAME_7F04E720(prop, (void*)shotdata);
        }
    }
}


/**
 * Address: 7F04EA68
 */
void objHit(ShotData *shotdata, BulletHit *hit)
{
    ObjectRecord *obj;
    coord3d pos;
    PropRecord *rootprop;

    rootprop = hit->prop;

    while (rootprop->parent != NULL)
    {
        rootprop = rootprop->parent;
    }

    obj = hit->prop->obj;

    pos.x = shotdata->viewOrigin.x - ((hit->dist * shotdata->viewDir.x) / shotdata->viewDir.z);
    pos.y = shotdata->viewOrigin.y - ((hit->dist * shotdata->viewDir.y) / shotdata->viewDir.z);
    pos.z = shotdata->viewOrigin.z - hit->dist;

    pos.x -= 26.0f * shotdata->viewDir.x;
    pos.y -= 26.0f * shotdata->viewDir.y;
    pos.z -= 26.0f * shotdata->viewDir.z;

    mtx4TransformVecInPlace(currentPlayerGetViewToWorldMtxf(), &pos);

    if (hit->countsAsPenetration != 0)
    {
        gunSetTracerTarget(&pos);
    }

    bullet_spark_create(&pos, 1, 26.0f, rootprop->stan->room);

    if ((objIsHealthy(obj) && objIsMortal(obj)) && (hit->countsAsPenetration != 0))
    {
        inc_curplayer_hitcount_with_weapon(shotdata->weapon, SHOT_REGISTER_OBJECT);
    }

    if (hit->countsAsPenetration == 0)
    {
        sub_GAME_7F064720(&hit->prop->pos);
    }
    else
    {
        recall_joy2_hits_edit_detail_edit_flag(shotdata->weapon, hit->prop, hit->hit.texturenum);
    }

    if (shotdata->weapon != ITEM_WATCHLASER)
    {
        if (hit->countsAsPenetration == 0)
        {
            PropRecord *hitprop;
            s8 room_clear_flag;
            s16 impact_type;

            hitprop = hit->prop;
            room_clear_flag = 0;

            if (obj->model->obj->Skeleton == &skeleton_door)
            {
                room_clear_flag = 1;
            }

            impact_type = (randomGetNext() % 3) + 0x11;

            explosionCreateBulletImpact(&hit->hit.hitpos, &hit->hit.normal, impact_type, 1, hitprop, hit->room, room_clear_flag);
        }
        else
        {
            struct image_sound *impact_sounds;
            s32 thing2_index;
            s8 room_clear_flag;
            s16 texturenum;

            texturenum = hit->hit.texturenum;
            room_clear_flag = 0;

            if (texturenum < 0)
            {
                impact_sounds = g_HitTypeSounds[0];
            }
            else
            {
                impact_sounds = g_HitTypeSounds[g_Textures[texturenum].hitTexture];
            }

            thing2_index = randomGetNext() % impact_sounds->thing2_len;

            if (((obj->model->obj->Skeleton == &skeleton_door) && (hit->unk44 == obj->model->obj->Switches[3])) || ((obj->model->obj->Skeleton == &skeleton_cctv) && (hit->unk44 == obj->model->obj->Switches[1])))
            {
                room_clear_flag = 1;
            }

            explosionCreateBulletImpact(&hit->hit.hitpos, &hit->hit.normal, impact_sounds->thing2[thing2_index], 1, hit->prop, hit->room, room_clear_flag);
        }
    }

    {
        f32 damage;

        damage = gunItemGetDestructionAmount(shotdata->weapon);

        // On Agent player shots to drone guns do 2x normal damage.
        if (obj->type == PROPDEF_AUTOGUN)
        {
            damage *= F_80030B24;
        }
        // Shots to CCTV camera glass do 100x normal damage.
        else if (obj->type == PROPDEF_CCTV)
        {
            if (obj->model->obj->Skeleton == &skeleton_cctv)
            {
                if (hit->unk44 == obj->model->obj->Switches[1])
                {
                    damage *= 100.0f;
                    objBreakCCTVGlass(obj);
                }
            }

            damage *= F_80030B18;
        }

        chrobjMaybeDetonateObjectIfFlags(obj, damage, &pos, shotdata->weapon, get_cur_playernum());
    }

    if ((obj->model->obj->Skeleton == &skeleton_door) && (hit->countsAsPenetration == 0))
    {
        ((DoorRecord *)obj)->unkbd++;

        if (((DoorRecord *)obj)->unkbd >= 3)
        {
            sub_GAME_7F04DD68(obj);
        }
    }

    objDropRecursively(hit->prop);

    {
        bool do_bounce;

        do_bounce = FALSE;

        if (objIsCollectable(obj))
        {
            if (!(obj->flags & PROPFLAG_00400000))
            {
                do_bounce = TRUE;
            }
        }
        else if (obj->flags & PROPFLAG_00200000)
        {
            do_bounce = TRUE;
        }

        if (obj->flags2 & PROPFLAG2_00000002)
        {
            if (!objIsHealthy(obj))
            {
                do_bounce = TRUE;
            }
        }

        if (obj->flags2 & PROPFLAG2_LINKEDTOSAFE)
        {
            do_bounce = FALSE;
        }

        if (do_bounce)
        {
            objBounce(obj, &shotdata->viewDir);
        }
    }
}


bool objIsHealthy(ObjectRecord *self) //#MATCH
{
    return objGetDestroyedLevel(self) == 0;
}


bool objTestForInteract(PropRecord* prop)
{
    f32 xdiff;
    ObjectRecord *obj;
    PropRecord *player;
    f32 var_f2;
    f32 ydiff;
    f32 zdiff;
    f32 var_f0;
    f32 anglediff;
    f32 playerangle;
    f32 sp30;
    StandTile *stan;
    f32 xzdiff;
    f32 angle;

    obj = prop->obj;

    if (((obj->type == PROP_TYPE_PLAYER)
            || (obj->flags & PROPFLAG_00080000)
            || (obj->runtime_bitflags & (RUNTIMEBITFLAG_00000001 | RUNTIMEBITFLAG_00000002 | RUNTIMEBITFLAG_TAGGED))))
    {
        if ((prop->flags & PROPFLAG_ONSCREEN)
                && (objIsHealthy(obj) != 0)
                && !(obj->flags & PROPFLAG_CANNOT_ACTIVATE))
        {

            player = getCurrentPlayerProp();

            xdiff = obj->runtime_pos.x - player->pos.x;
            ydiff = obj->runtime_pos.y - player->pos.y;
            zdiff = obj->runtime_pos.z - player->pos.z;

            stan = player->stan;

            if ((obj->type == 0x28) && (obj->flags & PROPFLAG_DOOR_OPENTOFRONT))
            {
                var_f0 = 400.0f;
                var_f2 = 160000.0f;
                sp30 = 2.0943952f;
            }
            else
            {
                var_f0 = 200.0f;
                var_f2 = 40000.0f;
                sp30 = 0.3926991f;
            }

            xzdiff = ((xdiff * xdiff) + (zdiff * zdiff));

            if ((xzdiff < var_f2) && (ydiff < var_f0) && (-var_f0 < ydiff))
            {

                angle = atan2f(xdiff, zdiff);
                playerangle = bondviewGetPlayerYawRadians();
                anglediff = angle - playerangle;

                if (angle < playerangle)
                {
                    anglediff += M_TAU_F;
                }

                if (anglediff > M_PI_F)
                {
                    anglediff = M_TAU_F - anglediff;
                }

                if (anglediff <= sp30)
                {
                    if (!(obj->flags2 & PROPFLAG2_INTERACTCHECKLOS) || (walkTilesBetweenPoints_NoCallback(&stan, player->pos.x, player->pos.z, prop->pos.x, prop->pos.z) != 0))
                    {
                        g_InteractProp = prop;
                    }
                }
            }
        }
    }
    return TRUE;
}


/*
 * Return TYPE if Collected or Interacted (except for Alarm which always returns False)
 */
TICKOP propobjInteract(PropRecord *prop)
{
    ObjectRecord *obj        = prop->obj;
    TICKOP op = TICKOP_NONE;

    if (obj->type == PROPDEF_ALARM)
    {
        sndPlaySfx(g_musicSfxBufferPtr, ALARM_SWITCH_SFX, 0);
        if (alarmIsActive())
        {
            alarmDeactivate();
        }
        else
        {
            alarmActivate();
        }
    }

    if (obj->flags & PROPFLAG_00080000)
    {
        op = propPickupByPlayer(prop, TRUE);
    }

    obj->runtime_bitflags |= RUNTIMEBITFLAG_ACTIVATED;
    sub_GAME_7F03E6A0(prop);

    return op;
}


void sub_GAME_7F04F218(PropRecord* prop, s32 arg1) {
    ChrRecord* chr;
    chr = prop->chr;

    if (arg1 != 0)
    {
        chr->accuracyrating = (u8) chr->accuracyrating & ~0x20;
    }
    else
    {
        chr->accuracyrating = (u8) chr->accuracyrating | 0x20;
    }
}


void sub_GAME_7F04F244(PropRecord* prop, rect4f** polygon, s32* edges, f32* top, f32* bottom)
{
    ObjectRecord* obj;
    obj = prop->obj;

    if ((obj->ptr_allocated_collisiondata_block != NULL) && (obj->flags & PROPFLAG_00000100) && !(obj->state & PROPSTATE_20))
    {
        *edges = obj->ptr_allocated_collisiondata_block->edges;
        *polygon = &obj->ptr_allocated_collisiondata_block->polygon;
        *bottom = obj->ptr_allocated_collisiondata_block->bottom;
        *top = obj->ptr_allocated_collisiondata_block->top;
        return;
    }

    *edges = 0;
}


void append_text_picked_up(u8 *buffer,u8 * param2,u8 * param3)
{
  u8 *str;

  str = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_00_PICKEDUP)); //Picked up
  strcat(buffer,str);
  return;
}





void append_text_ammo_amount_word(u8 *buffer, AMMOTYPE ammotype,u32 amount)
{
    u8 *textfiletext;

    switch(ammotype) {
    case AMMO_9MM:
    case AMMO_9MM_2:
    case AMMO_RIFLE:
    case AMMO_PLASTIQUE:
        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_01_SOME)); //some
        strcat(buffer,textfiletext);
        break;
    case AMMO_SHOTGUN:
    case AMMO_GRENADE:
    case AMMO_ROCKETS:
    case AMMO_REMOTEMINE:
    case AMMO_PROXMINE:
    case AMMO_TIMEDMINE:
    case AMMO_KNIFE:
    case AMMO_GRENADEROUND:
    case AMMO_MAGNUM:
    case AMMO_GGUN:
    case AMMO_DARTS:
    case AMMO_FLARE:
    case AMMO_PITON:
    case AMMO_DYNAMITE:
    case AMMO_BUG:
    case AMMO_MICRO_CAMERA:
        if (amount == 1) {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_02_A)); //a
            strcat(buffer,textfiletext);
        }
        else {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_01_SOME)); //some
            strcat(buffer,textfiletext);
        }
        break;
    case AMMO_EXPLOSIVEPEN:
    case AMMO_BOMBCASE:
        if (amount == 1) {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_03_AN)); //an
            strcat(buffer,textfiletext);
        }
        else {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_01_SOME)); //some
            strcat(buffer,textfiletext);
        }
        break;
    case AMMO_GEKEY:
    case AMMO_TOKEN:
        if (amount == 1) {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_04_THE)); //the
            strcat(buffer,textfiletext);
        }
        else {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_01_SOME)); //some
            strcat(buffer,textfiletext);
        }
    }
    return;
}


void apped_text_ammotype(u8 *buffer, AMMOTYPE ammotype, s32 amount)
{
    u8 *textfiletext;
    if (((ammotype == AMMO_9MM) || (ammotype == AMMO_9MM_2)) || (ammotype == AMMO_RIFLE))
    {
        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_05_AMMO)); //ammo
        strcat(buffer,textfiletext);
    }
    else
    {
        if (ammotype == AMMO_KNIFE)
        {
            textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0F_THROWING)); //throwing
            strcat(buffer,textfiletext);
            if (amount == 1)
            {
                textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_10_KNIFE)); //knife
                strcat(buffer,textfiletext);
            }
            else
            {
                textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_11_KNIVES)); //knives
                strcat(buffer,textfiletext);
            }
        }
        else
        {
            if (ammotype == AMMO_DYNAMITE)
            {
                if (amount == 1)
                {
                    textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_19_STICK)); //stick
                    strcat(buffer,textfiletext);
                }
                else
                {
                    textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1A_STICKS)); //sticks
                    strcat(buffer,textfiletext);
                }
                textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_18_OFDYNAMITE)); //of dynamite
                strcat(buffer,textfiletext);
            }
            else
            {
                switch(ammotype)
                {
                    case AMMO_SHOTGUN:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_06_SHOTGUNCARTRIDGE)); //shotgun cartridge
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_MAGNUM:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_07_MAGNUMBULLET)); //magnum bullet
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_GGUN:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_08_GOLDENBULLET)); //golden bullet
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_GRENADE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_09_HANDGRENADE)); //hand grenade
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_GRENADEROUND:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0A_GRENADEROUND)); //grenade round
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_ROCKETS:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0B_ROCKET)); //rocket
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_REMOTEMINE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0C_REMOTEMINE)); //remote mine
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_PROXMINE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0D_PROXIMITYMINE)); //proximity mine
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_TIMEDMINE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_0E_TIMEDMINE)); //timed mine
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_DARTS:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_13_DART)); //dart
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_EXPLOSIVEPEN:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_14_EXPLOSIVEPEN)); //explosive pen
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_BOMBCASE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_15_EXPLOSIVECASE)); //explosive case
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_FLARE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_16_FLARE)); //flare
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_PITON:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_17_PITON)); //piton
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_BUG:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1B_BUG)); //bug
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_MICRO_CAMERA:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1C_MICROCAMERA)); //micro camera
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_GEKEY:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1D_GOLDENEYEKEY)); //GoldenEye key
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_TOKEN:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1E_TOKEN)); //token
                        strcat(buffer,textfiletext);
                        break;
                    case AMMO_PLASTIQUE:
                        textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_1F_PLASTIQUE)); //plastique
                        strcat(buffer,textfiletext);
                        break;
                }
                if (1 < amount)
                {
                    textfiletext = langGet(getStringID(LPROPOBJ,PROPOBJ_STR_12_S)); //s
                    strcat(buffer,textfiletext);
                }
            }
        }
    }
}


void set_sound_effect_for_ammo_collection(AMMOTYPE ammotype)
{
    switch(ammotype) {
        case AMMO_9MM:
        case AMMO_9MM_2:
        case AMMO_RIFLE:
        case AMMO_SHOTGUN:
        case AMMO_GRENADE:
        case AMMO_ROCKETS:
        case AMMO_GRENADEROUND:
        case AMMO_MAGNUM:
        case AMMO_GGUN:
        case AMMO_DARTS:
        case AMMO_EXPLOSIVEPEN:
        case AMMO_FLARE:
        case AMMO_PITON:
        case AMMO_DYNAMITE:
        case AMMO_GEKEY:
        case AMMO_TOKEN:
            sndPlaySfx(g_musicSfxBufferPtr,PICKUP_AMMO_SFX,0);
            break;
        case AMMO_REMOTEMINE:
        case AMMO_PROXMINE:
        case AMMO_TIMEDMINE:
        case AMMO_BOMBCASE:
        case AMMO_BUG:
        case AMMO_MICRO_CAMERA:
        case AMMO_PLASTIQUE:
            sndPlaySfx(g_musicSfxBufferPtr,PICKUP_MINE_SFX,0);
            break;
        case AMMO_KNIFE:
            sndPlaySfx(g_musicSfxBufferPtr,PICKUP_KNIFE_SFX,0);
    }
}


void set_sound_effect_for_weapontype_collection(ITEM_IDS weapontype)
{
    if ((weapontype == ITEM_KNIFE) || (weapontype == ITEM_THROWKNIFE))
    {
        sndPlaySfx(g_musicSfxBufferPtr,PICKUP_KNIFE_SFX,0);
    }
    else
    {
        if ((weapontype == ITEM_REMOTEMINE) || (weapontype == ITEM_PROXIMITYMINE) || (weapontype == ITEM_TIMEDMINE) ||
            (weapontype == ITEM_BOMBCASE) || (weapontype == ITEM_BUG) || (weapontype == ITEM_MICROCAMERA) ||
            (weapontype == ITEM_PLASTIQUE))
        {
            sndPlaySfx(g_musicSfxBufferPtr,PICKUP_MINE_SFX,0);
        }
        else
        {
            if ((weapontype == ITEM_GRENADE) || (weapontype == ITEM_GRENADEROUND ) || (weapontype == ITEM_ROCKETROUND))
            {
                sndPlaySfx(g_musicSfxBufferPtr,PICKUP_AMMO_SFX,0);
            }
            else
            {
                if (weapontype == ITEM_LASER)
                {
                    sndPlaySfx(g_musicSfxBufferPtr,PICKUP_LASER_SFX,0);
                }
                else
                {
                    sndPlaySfx(g_musicSfxBufferPtr,PICKUP_GUN_SFX,0);
                }
            }
        }
    }
}


void prepare_ammo_type_collection_text(u8 *finaltext, AMMOTYPE ammotype, u32 quantity)
{
    *finaltext = 0;
    if (j_text_trigger != 0)
    {
        apped_text_ammotype(finaltext,ammotype,quantity);
        if (getPlayerCount() < 3)
        {
            append_text_picked_up(finaltext, ammotype, quantity);
        }
        strcat(finaltext, "\n");
        return;
    }
    if (getPlayerCount() < 3)
    {
        append_text_picked_up(finaltext, ammotype, quantity);
        append_text_ammo_amount_word(finaltext, ammotype, quantity);
    }
    apped_text_ammotype(finaltext, ammotype, quantity);
    strcat(finaltext, ".\n");
}


void display_text_when_ammo_collected(s32 ammotype, s32 quantity)
{
    char buffer[100] = "";
    prepare_ammo_type_collection_text(buffer, ammotype, quantity);
#ifdef VERSION_US
    hudmsgBottomShow(buffer);
#else
    jp_hudmsgBottomShow(buffer);
#endif
}

void add_ammo_to_inventory(AMMOTYPE ammotype,int amount,int doplaysound,int dodisplaytext)
{
    int curammo;
    int maxammo;

    if (0 < amount)
    {
        curammo = check_cur_player_ammo_amount_in_inventory(ammotype);
        maxammo = get_max_ammo_for_type(ammotype);
        if (curammo < maxammo)
        {
            curammo = check_cur_player_ammo_amount_in_inventory(ammotype);
            give_cur_player_ammo(ammotype,curammo + amount);
#if defined(BUGFIX_R1)
        }
#endif
            if (dodisplaytext != 0)
            {
                display_text_when_ammo_collected(ammotype,amount);
            }

            if (doplaysound != 0)
            {
                set_sound_effect_for_ammo_collection(ammotype);
            }

            if (ammotype == AMMO_GRENADE)
            {
                bondinvAddInvItem(ITEM_GRENADE);
            }
            else if (ammotype == AMMO_REMOTEMINE)
            {
                bondinvAddInvItem(ITEM_REMOTEMINE);
                bondinvAddInvItem(ITEM_TRIGGER);
            }
            else if (ammotype == AMMO_PROXMINE)
            {
                bondinvAddInvItem(ITEM_PROXIMITYMINE);
            }
            else if (ammotype == AMMO_TIMEDMINE)
            {
                bondinvAddInvItem(ITEM_TIMEDMINE);
            }
            else if (ammotype == AMMO_KNIFE)
            {
                bondinvAddInvItem(ITEM_THROWKNIFE);
            }
            else if (ammotype == AMMO_BOMBCASE)
            {
                bondinvAddInvItem(ITEM_BOMBCASE);
            }
            else if (ammotype == AMMO_BUG)
            {
                bondinvAddInvItem(ITEM_BUG);
            }
            else if (ammotype == AMMO_MICRO_CAMERA)
            {
                bondinvAddInvItem(ITEM_MICROCAMERA);
            }
            else if (ammotype == AMMO_GEKEY)
            {
                bondinvAddInvItem(ITEM_GOLDENEYEKEY);
            }
            else if (ammotype == AMMO_TOKEN)
            {
                bondinvAddInvItem(ITEM_TOKEN);
            }
            else if (ammotype == AMMO_PLASTIQUE)
            {
                bondinvAddInvItem(ITEM_PLASTIQUE);
            }
#if !defined(BUGFIX_R1)
        }
#endif
    }
}


s32 get_ammo_in_magazine(AmmoCrateRecord *crate)
{
    s32 qty = 1;

    switch (crate->ammoType)
    {
        case AMMO_9MM:     qty = 10; break;
        case AMMO_9MM_2:   qty = 10; break;
        case AMMO_RIFLE:   qty = 10; break;
        case AMMO_SHOTGUN: qty =  5; break;
        case AMMO_MAGNUM:  qty =  5; break;
        case AMMO_GGUN:    qty =  3; break;
        case AMMO_DARTS:   qty =  4; break;
    }

    if (qty > 1 && getPlayerCount() == 1)
    {
        qty *= g_SoloAmmoMultiplier;
    }

    return qty;
}

s32 ammo_collected_from_weapon(WeaponObjRecord *weapon)
{
    s32 ammotype;
    s32 qty;

    ammotype = get_ammo_type_for_weapon(weapon->weaponnum);
    qty = 1;

    if (weapon->flags & PROPFLAG_NO_AMMO)
    {
        return 0;
    }

    switch (ammotype)
    {
        case AMMO_9MM:          qty = 10; break;
        case AMMO_9MM_2:        qty = 10; break;
        case AMMO_RIFLE:        qty = 10; break;
        case AMMO_SHOTGUN:      qty =  5; break;
        case AMMO_MAGNUM:       qty =  5; break;
        case AMMO_GGUN:         qty =  3; break;
        case AMMO_DARTS:        qty =  4; break;
        case AMMO_GRENADEROUND: qty =  3; break;
    }

    if (qty > 1 && getPlayerCount() == 1)
    {
        qty *= g_SoloAmmoMultiplier;
    }

    return qty;
}

