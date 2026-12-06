
bool bgTestHitOnObj(coord3d *arg0, coord3d *arg1, coord3d *arg2, Gfx *gdl, Gfx *gdl2, Vertex *vertices, struct HitThing *hitthing)
{
    Vertex *vtxbase;
    HitThing hitbuf;
    Vertex *pt0;
    Vertex *pt1;
    s32 result[1];
    s32 padB[3];
    s32 idx[3];
    s32 padC;
    BoundVec bboxMin;
    BoundVec bboxMax;
    s32 padD[3];
    coord3d zero;
    f32 bestDist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    s32 idx2[3];
    Vertex *pt2;
    BoundVec bboxMin2;
    BoundVec bboxMax2;
    Gfx *cmdStart;
    Gfx *tcmd;
    Vertex *v;
    coord3d zero2;
    s32 s2;
    s32 i;
    s32 op;
    s32 texnum;
    
    bestDist = M_U32_MAX_VALUE_F;
    result[0] = 0;
    cmdStart = gdl;

    while (1)
    {
        op = GFX_COMANDO(gdl);
        if (op == (s8)G_ENDDL)
        {
            if (gdl2 == 0)
            {
                break;
            }

            cmdStart = gdl2;

            if (0);

            gdl = gdl2;
            gdl2 = 0;

            continue;
        }

        if (op == G_VTX)
        {
            op = GFX_BYTE(gdl, 1) & 0xf;
            padC = ((u32 *) gdl)[1] & 0x00ffffff;
            vtxbase = (Vertex *) ((((s32) vertices) + padC) - (op << 4));
            gdl++;

            continue;
        }

        if (op == (s8)G_TRI1)
        {
            bboxMin = D_8003204C;
            bboxMax = D_80032058;

            idx[0] = GFX_BYTE(gdl, 5) / 10;
            idx[1] = GFX_BYTE(gdl, 6) / 10;
            idx[2] = GFX_BYTE(gdl, 7) / 10;

            for (i = 0; i < 3; i++)
            {
                v = vtxbase;
                v += idx[i];

                if (v->coord.x < bboxMin.x)
                {
                    bboxMin.x = v->coord.x;
                }
                if (bboxMax.x < v->coord.x)
                {
                    bboxMax.x = v->coord.x;
                }
                if (v->coord.y < bboxMin.y)
                {
                    bboxMin.y = v->coord.y;
                }
                if (bboxMax.y < v->coord.y)
                {
                    bboxMax.y = v->coord.y;
                }
                if (v->coord.z < bboxMin.z)
                {
                    bboxMin.z = v->coord.z;
                }
                if (bboxMax.z < v->coord.z)
                {
                    bboxMax.z = v->coord.z;
                }
            }

            if (bgTestRayIntersectsBbox(arg0, arg2, (s32 *) (&bboxMin), (s32 *) (&bboxMax)))
            {
                zero = D_80032064;
                pt0 = vtxbase; pt0 += idx[0]; pt1 = vtxbase; pt1 += idx[1]; pt2 = vtxbase; pt2 += idx[2];

                if (intersectRayTriangle(pt0, pt1, pt2, &zero, arg0, arg1, arg2, &hitbuf))
                {
                    dx = (f32) (((s32) hitbuf.hitpos.x) - ((s32) arg0->x));
                    dy = (f32) (((s32) hitbuf.hitpos.y) - ((s32) arg0->y));
                    dz = (f32) (((s32) hitbuf.hitpos.z) - ((s32) arg0->z));
                    tcmd = gdl;
                    if ((GFX_BYTE(gdl, 0) != 253) && (cmdStart < gdl))
                    {
                        do
                        {
                            tcmd--;

                            if (GFX_BYTE(tcmd, 0) == 253)
                            {
                                break;
                            }
                        } while (cmdStart < tcmd);

                    }

                    if (tcmd == cmdStart)
                    {
                        texnum = -1;
                    }
                    else
                    {
                        padC = ((u32 *) tcmd)[1] - 8;
                        texnum = *((u16 *) PHYS_TO_K0(padC));
                    }

                    d = ((dx * dx) + (dy * dy)) + (dz * dz);

                    if (d < bestDist)
                    {
                        bestDist = d;
                        hitthing->hitpos.x = hitbuf.hitpos.x;
                        hitthing->hitpos.y = hitbuf.hitpos.y;
                        hitthing->hitpos.z = hitbuf.hitpos.z;
                        hitthing->normal.x = hitbuf.normal.x;
                        hitthing->normal.y = hitbuf.normal.y;
                        hitthing->normal.z = hitbuf.normal.z;
                        hitthing->vtx0 = &vtxbase[idx[0]];
                        hitthing->vtx1 = &vtxbase[idx[1]];
                        hitthing->vtx2 = &vtxbase[idx[2]];
                        hitthing->texturenum = texnum;
                        hitthing->tricmd = gdl;
                        hitthing->unk28 = 0;
                        result[0] = 1;
                    }
                }
            }
        }
        else if (op == (s8)G_TRI4)
        {
            s2 = 0;
            do
            {
                bboxMin2 = D_80032070;
                bboxMax2 = D_8003207C;

                if (s2 == 0)
                {
                    idx2[0] = ((u32 *) gdl)[1] & 0xf;
                    idx2[1] = ((u32) GFX_BYTE(gdl, 7)) >> 4;
                    idx2[2] = ((u32 *) gdl)[0] & 0xf;
                }
                else if (s2 == 1)
                {
                    idx2[0] = GFX_BYTE(gdl, 6) & 0xf;
                    idx2[1] = ((u32) GFX_MEDIA(gdl, 3)) >> 12;
                    idx2[2] = ((u32) GFX_BYTE(gdl, 3)) >> 4;
                }
                else if (s2 == 2)
                {
                    idx2[0] = GFX_MEDIA(gdl, 2) & 0xf;
                    idx2[1] = ((u32) GFX_BYTE(gdl, 5)) >> 4;
                    idx2[2] = GFX_BYTE(gdl, 2) & 0xf;
                }
                else
                {
                    idx2[0] = GFX_BYTE(gdl, 4) & 0xf;
                    idx2[1] = ((u32 *) gdl)[1] >> 28;
                    idx2[2] = ((u32) GFX_MEDIA(gdl, 1)) >> 12;
                }

                for (i = 0; i < 3; i++)
                {
                    v = vtxbase;
                    v += idx2[i];

                    if (v->coord.x < bboxMin2.x)
                    {
                        bboxMin2.x = v->coord.x;
                    }
                    if (bboxMax2.x < v->coord.x)
                    {
                        bboxMax2.x = v->coord.x;
                    }
                    if (v->coord.y < bboxMin2.y)
                    {
                        bboxMin2.y = v->coord.y;
                    }
                    if (bboxMax2.y < v->coord.y)
                    {
                        bboxMax2.y = v->coord.y;
                    }
                    if (v->coord.z < bboxMin2.z)
                    {
                        bboxMin2.z = v->coord.z;
                    }
                    if (bboxMax2.z < v->coord.z)
                    {
                        bboxMax2.z = v->coord.z;
                    }
                }

                if (bgTestRayIntersectsBbox(arg0, arg2, (s32 *) (&bboxMin2), (s32 *) (&bboxMax2)))
                {
                    zero2 = D_80032088;
                    pt0 = vtxbase; pt0 += idx2[0]; pt1 = vtxbase; pt1 += idx2[1]; pt2 = vtxbase; pt2 += idx2[2];

                    if (intersectRayTriangle(pt0, pt1, pt2, &zero2, arg0, arg1, arg2, &hitbuf))
                    {
                        dx = (f32) (((s32) hitbuf.hitpos.x) - ((s32) arg0->x));
                        dy = (f32) (((s32) hitbuf.hitpos.y) - ((s32) arg0->y));
                        dz = (f32) (((s32) hitbuf.hitpos.z) - ((s32) arg0->z));
                        tcmd = gdl;

                        if ((GFX_BYTE(gdl, 0) != G_SETTIMG) && (cmdStart < gdl))
                        {
                            do
                            {
                                tcmd--;
                                if (GFX_BYTE(tcmd, 0) == G_SETTIMG)
                                {
                                    break;
                                }
                            } while (cmdStart < tcmd);

                        }

                        if (tcmd == cmdStart)
                        {
                            texnum = -1;
                        }
                        else
                        {
                            padC = ((u32 *) tcmd)[1] - 8;
                            texnum = *((u16 *) PHYS_TO_K0(padC));
                        }

                        d = ((dx * dx) + (dy * dy)) + (dz * dz);

                        if (d < bestDist)
                        {
                            bestDist = d;
                            hitthing->hitpos.x = hitbuf.hitpos.x;
                            hitthing->hitpos.y = hitbuf.hitpos.y;
                            hitthing->hitpos.z = hitbuf.hitpos.z;
                            hitthing->normal.x = hitbuf.normal.x;
                            hitthing->normal.y = hitbuf.normal.y;
                            hitthing->normal.z = hitbuf.normal.z;
                            hitthing->vtx0 = &vtxbase[idx2[0]];
                            hitthing->vtx1 = &vtxbase[idx2[1]];
                            hitthing->vtx2 = &vtxbase[idx2[2]];
                            hitthing->texturenum = texnum;
                            hitthing->tricmd = gdl;
                            hitthing->unk28 = s2 + 1;
                            result[0] = 1;
                        }
                    }
                }
                s2++;
            } while (s2 != 4);
        }
        gdl++;
    }
 
    return result[0];
}


// PD: obj_find_hitthing_by_gfx_tris
bool propobjFindHit(Model *model, ModelNode *startNode, coord3d *rayPos, coord3d *rayDir, struct HitThing *hitthing, s32 *dstmtxindex, ModelNode **dstnode)
{
    coord3d spec;
    coord3d spe0;
    coord3d spd4;
    Mtxf *spd0;
    bool done;
    ModelNode *node;
    Vertex *vertices;

    spd0 = NULL;
    done = FALSE;
    node = startNode;
    vertices = NULL;

    while (node && !done)
    {
        u32 type = node->Opcode & 0xff;
        Gfx *s3 = NULL;
        void *s5 = NULL;

        switch (type)
        {
            case MODELNODE_OPCODE_DLCOLLISION:
                {
                    ModelRoData_DisplayList_CollisionRecord *rodata = &node->Data->DisplayListCollisions;
                    ModelRwData_DisplayList_CollisionRecord *rwdata = modelGetNodeRwData(model, node);

                    if (rwdata->gdl != NULL)
                    {
                        if (rwdata->gdl == rodata->Primary)
                        {
                            s3 = (Gfx *)((uintptr_t)rodata->BaseAddr + ((u32)rodata->Primary & 0xffffff));
                        }
                        else
                        {
                            s3 = rwdata->gdl;
                        }

                        if (rodata->Secondary != NULL)
                        {
                            s5 = (void *)((uintptr_t)rodata->BaseAddr + ((u32)rodata->Secondary & 0xffffff));
                        }

                        vertices = rwdata->Vertices;
                    }
                }
                break;

            case MODELNODE_OPCODE_DL:
                {
                    ModelRoData_DisplayListRecord *rodata = &node->Data->DisplayList;

                    if (rodata->Primary != NULL)
                    {
                        s3 = (Gfx *)((uintptr_t)rodata->BaseAddr + ((u32)rodata->Primary & 0xffffff));

                        if (rodata->Secondary != NULL)
                        {
                            s5 = (Gfx *)((uintptr_t)rodata->BaseAddr + ((u32)rodata->Secondary & 0xffffff));
                        }

                        vertices = (void *)(uintptr_t)rodata->BaseAddr;
                    }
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

        if (s3 != NULL)
        {
            s32 mtxindex = modelFindNodeMtxIndex(node, 0);
            Mtxf *mtx = NULL;
            Mtxf sp64;

            if (mtxindex >= 0)
            {
                mtx = (Mtxf *)&model->render_pos[mtxindex];
            }

            if (mtx && mtx != spd0)
            {
                spd0 = mtx;

                matrix_4x4_invert_affine(mtx->m, sp64.m);

                spec.x = rayPos->x;
                spec.y = rayPos->y;
                spec.z = rayPos->z;

                mtx4TransformVecInPlace(&sp64, &spec);

                spd4.x = rayDir->x;
                spd4.y = rayDir->y;
                spd4.z = rayDir->z;

                mtx4RotateVecInPlace(&sp64, &spd4);

                spe0.x = spd4.x * 32767.0f + spec.x;
                spe0.y = spd4.y * 32767.0f + spec.y;
                spe0.z = spd4.z * 32767.0f + spec.z;
            }

            if (bgTestHitOnObj(&spec, &spe0, &spd4, s3, s5, vertices, hitthing))
            {
                *dstmtxindex = mtxindex;
                *dstnode = node;
                done = TRUE;
            }
        }

        if (node->Child)
        {
            node = node->Child;
        } else {
            while (node)
            {
                if (node == startNode)
                {
                    node = NULL;
                    break;
                }

                if (node->Next)
                {
                    node = node->Next;
                    break;
                }

                node = node->Parent;
            }
        }
    }

    return done;
}


void sub_GAME_7F04DCB4(ObjectRecord* obj)
{
    PropRecord* prop;
    struct ModelRoData_BoundingBoxRecord *bbox;

    prop = obj->prop;
    bbox = chrobjGetBboxFromObjectRecord(obj);
    explosionClearBulletImpactRoomByFlag(prop, FALSE);
    explosionClearBulletImpactRoomByFlag(prop, TRUE);

    sub_GAME_7F0A1DA0(&obj->runtime_pos.f[0],
        &obj->mtx.m[0][0], &obj->mtx.m[1][0], &obj->mtx.m[2][0],
        bbox->Bounds.xmin, bbox->Bounds.xmax,
        bbox->Bounds.ymin, bbox->Bounds.ymax,
        bbox->Bounds.zmin, bbox->Bounds.zmax);

    obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
    obj->state |= PROPSTATE_DESTROYED;
    obj->maxdamage = 0.0f;
}


/**
 * Address: 7F04DD68
 */
void sub_GAME_7F04DD68(DoorRecord *door)
{
    PropRecord *prop;
    Model *model;
    struct ModelRoData_BoundingBoxRecord *bbox;
    struct ModelRwData_SwitchRecord *switchdata;
    Mtxf mtx;

    prop = door->prop;
    model = door->model;
    bbox = (struct ModelRoData_BoundingBoxRecord *) model->obj->Switches[2]->Data;

    door7F0526EC(door, &mtx);
    sub_GAME_7F0A1DA0(&mtx.m[3][0], &mtx.m[0][0], &mtx.m[1][0], &mtx.m[2][0], bbox->Bounds.xmin, bbox->Bounds.xmax, bbox->Bounds.ymin, bbox->Bounds.ymax, bbox->Bounds.zmin, bbox->Bounds.zmax);

    explosionClearBulletImpactRoomByFlag(prop, 1);

    switchdata = (struct ModelRwData_SwitchRecord *)modelGetNodeRwData(model, model->obj->Switches[1]);
    switchdata->visible = FALSE;
}


/**
 * Address: 7F04DE18
 */
void objBreakCCTVGlass(ObjectRecord *obj)
{
    PropRecord *prop;
    s32 unused[2];
    union ModelRoData *rodata;
    Mtxf *node_mtx;
    Mtxf glassNodeWorldMtx;
    Model *model;

    prop = obj->prop;
    model = obj->model;

    if (prop->flags & PROPFLAG_ONSCREEN)
    {
        rodata = model->obj->Switches[2]->Data;

        node_mtx = modelFindNodeMtx(model, model->obj->Switches[1], 0);

        matrix_4x4_multiply_homogeneous(currentPlayerGetViewToWorldMtxf(), node_mtx, &glassNodeWorldMtx);

        sub_GAME_7F0A1DA0(glassNodeWorldMtx.m[3], glassNodeWorldMtx.m[0], glassNodeWorldMtx.m[1], glassNodeWorldMtx.m[2], ((f32 *)rodata)[1], ((f32 *)rodata)[2], ((f32 *)rodata)[3], ((f32 *)rodata)[4], ((f32 *)rodata)[5], ((f32 *)rodata)[6]);
    }

    explosionClearBulletImpactRoomByFlag(prop, 1);

    *(s32 *)modelGetNodeRwData(model, model->obj->Switches[3]) = 0;
}


/**
 * Address 0x7F04DEFC.
*/
void maybe_detonate_object_and_its_children(PropRecord *prop, f32 damage, struct coord3d *pos, s32 arg3, s32 owner)
{
    PropRecord *node;
    ObjectRecord *prop_obj;

    prop_obj = prop->obj;

    prop_obj->runtime_bitflags &= ~(RUNTIMEBITFLAG_OWNER);
    prop_obj->runtime_bitflags |= (owner << RUNTIMEBITSHIFT_OWNER);

    if ((s32)(prop_obj->runtime_bitflags << 0xc) >= 0)
    {
        node = prop->child;
        while (node != NULL)
        {
            PropRecord *iter_next = node->prev;
            // recursive call:
            maybe_detonate_object_and_its_children(node, damage, pos, arg3, owner);
            node = iter_next;
        }

        objApplyDamage(prop->obj, damage, pos, arg3, owner);
    }
}





bool check_if_destroyable_object_type(PropDefHeaderRecord *obj)//#MATCH
{
    switch (obj->type)
    {
        case PROPDEF_DOOR:
        case PROPDEF_PROP:
        case PROPDEF_ALARM:
        case PROPDEF_CCTV:
        case PROPDEF_MONITOR:
        case PROPDEF_MULTI_MONITOR:
        case PROPDEF_RACK:
        case PROPDEF_AUTOGUN:
        case PROPDEF_GAS_RELEASING:
        case PROPDEF_VEHICHLE:
        case PROPDEF_AIRCRAFT:
        case PROPDEF_UNK41:
        case PROPDEF_GLASS:
        case PROPDEF_SAFE:
        case PROPDEF_TANK:
        case PROPDEF_TINTED_GLASS:
            return TRUE;
        default:
            return FALSE;
    }
}


bool objIsCollectable(PropDefHeaderRecord *obj)
{
    switch (obj->type)
    {
        case PROPDEF_KEY:
        case PROPDEF_MAGAZINE:
        case PROPDEF_COLLECTABLE:
        case PROPDEF_HAT:
        case PROPDEF_AMMO:
        case PROPDEF_ARMOUR:
            return TRUE;
        default:
            return FALSE;
    }
}


bool objIsMortal(ObjectRecord* obj)
{
    if (obj->type == PROPDEF_DOOR)
    {
        return FALSE;
    }
    if ((objIsCollectable((PropDefHeaderRecord* ) obj) != 0) && (obj->type != PROPDEF_ARMOUR))
    {
        if (!(obj->flags & PROPFLAG_FORCEMORTAL))
        {
            return FALSE;
        }
    }
    else if (obj->flags & PROPFLAG_INVINCIBLE)
    {
        return FALSE;
    }
    return TRUE;
}


/**
 * Address 0x7F04E0CC.
*/
void chrobjMaybeDetonateObjectIfFlags(ObjectRecord *obj, f32 damage, coord3d *pos, ITEM_IDS item, s32 owner)
{
    if ((obj->flags2 & 0x4000) == 0)
    {
        objApplyDamage(obj, damage, pos, item, owner);
    }
}


ObjectRecord blank_07_object = {
    0x0100, //extrascale
    0x0, //state
    0x07, //type
    0, //obj
    0xFFFF, //pad
    0x00000001, //flags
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
    {0xFF, 0xFF, 0xFF, 0x00}, //shadecol
    {0xFF, 0xFF, 0xFF, 0x00}, //nextcol
};


// Formerly maybe_detonate_object
void objApplyDamage(ObjectRecord *obj, f32 damage, coord3d *pos, ITEM_IDS itemnum, s32 playernum)
{
    s32 flags;
    s32 shotsmod;
    f32 maxdamage;
    PropRecord *child;
    MultiAmmoCrateRecord *slotview;
    s32 startslot;
    s32 slot;
    AmmoCrateRecord *crate;
    PropRecord *nextchild;
    ObjectRecord tmpobj;
    
    /**
     * Set the OWNER field (bits 17-18) to the player index; clear-then-set, equivalent to obj->owner = playernum.
     * Used to record which player is responsible for the damage.
     */ 
    obj->runtime_bitflags &= ~RUNTIMEBITFLAG_OWNER;
    obj->runtime_bitflags |= playernum << RUNTIMEBITSHIFT_OWNER;

    if (obj->type == PROPDEF_GAS_RELEASING)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            return;
        }
    }

    if (itemnum == ITEM_UNARMED)
    {
        if (objIsCollectable((PropDefHeaderRecord *)obj))
        {
            // Equivalent to: if (!(obj->flags & PROPFLAG_00800000)) keep like this for matching
            if ((s32)(obj->flags << 8) >= 0)
            {
                return;
            }
            goto apply_damage;
        }

        // Equivalent to: if (obj->flags & PROPFLAG_01000000) keep like this for matching
        if ((s32)(obj->flags << 7) < 0)
        {
            return;
        }

        goto apply_damage;
    }

    flags = obj->flags;

    if (flags & PROPFLAG_INVINCIBLE)
    {
        return;
    }

    if (obj->type == PROPDEF_COLLECTABLE)
    {
        s32 weaponnum = ((WeaponObjRecord *)obj)->weaponnum;

        // For these items, if they take damage, set their timers to 0, effectively causing them to immediately detonate.
        if (weaponnum == ITEM_GRENADE
                || weaponnum == ITEM_TIMEDMINE
                || weaponnum == ITEM_REMOTEMINE
                || weaponnum == ITEM_PROXIMITYMINE
                || weaponnum == ITEM_ROCKETROUND
                || weaponnum == ITEM_GRENADEROUND
                || weaponnum == ITEM_BOMBCASE
                || weaponnum == ITEM_PLASTIQUE)
        {
            ((WeaponObjRecord *)obj)->timer = 0;
        }

        return;
    }

    if (obj->type == PROPDEF_MAGAZINE)
    {
        s32 ammotype = ((AmmoCrateRecord *)obj)->ammoType;

        // slot and startslot are double purposed here for matching.
        slot = AMMO_REMOTEMINE;
        startslot = AMMO_PROXMINE;

        if (ammotype == AMMO_GRENADE
                || ammotype == AMMO_ROCKETS
                || slot == ammotype
                || startslot == ammotype
                || ammotype == AMMO_TIMEDMINE
                || ammotype == AMMO_GRENADEROUND
                || ammotype == AMMO_EXPLOSIVEPEN
                || ammotype == AMMO_BOMBCASE
                || ammotype == AMMO_DYNAMITE)
        {
            obj->flags = flags | 0x10000000;
        }

        return;
    }

    if (!objIsMortal(obj))
    {
        return;
    }

apply_damage:
    // If the object is not yet destroyed, accumulate damage into the object's maxdamage field.
    if (objGetDestroyedLevel(obj) == 0)
    {
        obj->maxdamage += damage * 250.0f; 
    }
    /**
     * If already destroyed, further damage is based on number of shots taken, not how much damage is taken.
     * maxdamage is repurposed to to hold the number of shots the object has taken since it reached the current destroyed level.
     * When 4 shots are taken the object moves to the next destroyed level.
     */
    else
    {
        shotsmod = objGetShotsTaken(obj) % 4;
        maxdamage = (f32)(4 - shotsmod);

        if (maxdamage < damage)
        {
            damage = maxdamage;
        }
        else if (damage < 1.0f)
        {
            damage = 1.0f;
        }

        obj->maxdamage += damage;
    }

    if (obj->type == PROPDEF_GLASS || obj->type == PROPDEF_TINTED_GLASS)
    {
        if (obj->damage <= obj->maxdamage)
        {
            sub_GAME_7F04DCB4(obj);
        }
    }
    else
    {
        propobjSetDropped(obj->prop, DROPTYPE_DEFAULT);
        objExplode(obj, pos, playernum);
    }

    // What is this?
    if (obj->type == PROPDEF_AMMO)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            startslot = randomGetNext() % AMMOTYPE_GLOBAL_MAX;
            slot = startslot;

            do
            {
                s32 off = slot * sizeof(struct multiammocrateslot);
                slotview = (MultiAmmoCrateRecord *)((u8 *)obj + off);

                if (slotview->slots[0].quantity > 0 && slotview->slots[0].modelnum != 0xffff)
                {
                    crate = ammocrateAllocate();

                    if (crate != NULL)
                    {
                        u16 modelnum = slotview->slots[0].modelnum;

                        tmpobj = blank_07_object;
                        *(ObjectRecord *)crate = tmpobj;

                        // Matching trick.
                        slotview++;
                        slotview--;

                        crate->obj = modelnum;
                        crate->ammoType = slot + 1;

                        if (crate->ammoType == AMMO_9MM_2)
                        {
                            crate->ammoType = AMMO_9MM;
                        }

                        if (objInitWithModelDef((ObjectRecord *)crate, PitemZ_entries[modelnum].header) != NULL)
                        {
                            modelSetScale(crate->model, crate->model->scale);
                            chrpropReparent(crate->prop, obj->prop);
                        }

                        break;
                    }
                }

                slot++;
                slot %= AMMOTYPE_GLOBAL_MAX;
            }
            while (slot != startslot);
        }
    }

    /**
     * For drone guns, CCTV cameras, and monitors, cease unique functionality when destroyed, set monitors to black.
     */
    if (obj->type == PROPDEF_AUTOGUN)
    {
        obj->flags |= PROPFLAG_NO_AMMO;

        if (objGetDestroyedLevel(obj) == 1)
        {
            obj->flags |= PROPFLAG_IS_DRONE_GUN;
        }
    }
    else if (obj->type == PROPDEF_CCTV)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            obj->flags |= PROPFLAG_CCTV_DISABLED;
        }
    }
    else if (obj->type == PROPDEF_MONITOR)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            save_ptr_monitor_ani_code_to_obj_ani_slot(&((MonitorObjRecord *)obj)->Monitor, monAnim33BlackSolid);
        }
    }
    else if (obj->type == PROPDEF_MULTI_MONITOR)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            save_ptr_monitor_ani_code_to_obj_ani_slot(&((MultiMonitorObjRecord *)obj)->Monitor[0], monAnim33BlackSolid);
            save_ptr_monitor_ani_code_to_obj_ani_slot(&((MultiMonitorObjRecord *)obj)->Monitor[1], monAnim33BlackSolid);
            save_ptr_monitor_ani_code_to_obj_ani_slot(&((MultiMonitorObjRecord *)obj)->Monitor[2], monAnim33BlackSolid);
            save_ptr_monitor_ani_code_to_obj_ani_slot(&((MultiMonitorObjRecord *)obj)->Monitor[3], monAnim33BlackSolid);
        }
    }
    else if (obj->type == PROPDEF_GAS_RELEASING)
    {
        if (objGetDestroyedLevel(obj) == 1)
        {
            init_trigger_toxic_gas_effect(&obj->runtime_pos);
        }
    }
    // Damage done to an armor gets subtracted from the amount of armor it provides when picked up.
    else if (obj->type == PROPDEF_ARMOUR)
    {
        if (objGetDestroyedLevel(obj) == 0)
        {
            ((BodyArmourRecord *)obj)->amount = ((BodyArmourRecord *)obj)->initialamount
                * (obj->damage - obj->maxdamage) / obj->damage;
        }
        else
        {
            ((BodyArmourRecord *)obj)->amount = 0.0f;
        }
    }

    // If an object is destroyed drop its children, for example the monitor holders in Bunker.
    if (objGetDestroyedLevel(obj) == 1)
    {
        child = obj->prop->child;

        while (child != NULL)
        {
            PropRecord *nextchild = child->prev;

            propobjSetDropped(child, DROPTYPE_DEFAULT);
            child = nextchild;
        }
    }
}


/**
 * This is the former non-matching block for sub_GAME_7F04E720. These asserts belong somewhere in sub_GAME_7F04E720
 *
 *   void sub_GAME_7F04E720(PropRecord* prop, struct ShotData* hitinfo) {
 *      mtx4TransformVecInPlace(?, hitinfo.hitpos);
 *  assert(!IsBadVec3d( (vec3d*)hitinfo.hitpos  );
 *  mtx4TransformVecInPlace(?, hitinfo.normal);
 *         assert(!IsBadVec3d( (vec3d*)hitinfo.normal  );
 * }
 */
