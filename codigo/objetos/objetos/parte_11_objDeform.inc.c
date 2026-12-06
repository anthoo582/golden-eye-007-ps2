
/*
*   objDeform - Deform an object due to it being destroyed.
*   PD has a very similar function of the same name
*   Address: 7F04B610
*/
void objDeform(ObjectRecord *obj, E_EXPLOSIONTYPE explosiontype)
{
    ModelNode *node;
    ModelRoData_DisplayList_CollisionRecord *rodata;
    Model *model;
    Vertex **vtxslot;
    Vertex *newverts;
    s32 adjust_height;
    s32 ymid;
    s32 deformseed;
    f32 shrink;
    bool allow_blackening;
    ModelNode *nodeCopy;
    f32 yscale;
    s32 chance;
    s32 i;
    f32 modelscale;
    s32 offset;
    s32 ymin;
    s32 ymax;
    
    model = obj->model;

    // Keep on one line for matching.
    ymin = 99999; ymax = -99999;
    
    node = sub_GAME_7F04B478(obj);
    nodeCopy = node;
    
    if (nodeCopy == NULL)
    {
        return;
    }
    
    rodata = (ModelRoData_DisplayList_CollisionRecord *) nodeCopy->Data;
    
    if (rodata == NULL)
    {
        return;
    }
    
    if (!sub_GAME_7F04B590(obj->model->obj, nodeCopy))
    {
        return;
    }
    
    vtxslot = (Vertex **) (&model->datas[rodata->RwDataIndex]);
    
#ifdef VERSION_EU
    if (obj->obj < PROP_WINDOW)
    {
        if (randomGetNext() & 1)
        {
            deformseed = (u16) object_explosion_details.seeds[obj->obj].seed[explosiontype];
        }
        else
        {
            deformseed = (u16) object_explosion_details.seeds[obj->obj].seed[explosiontype + 3];
        }
    }
    else
    {
        deformseed = 0;
    }
#else
    if (randomGetNext() & 1)
    {
        deformseed = (u16) object_explosion_details[obj->obj].Seed[explosiontype];
    }
    else
    {
        deformseed = (u16) object_explosion_details[obj->obj].Seed[ymid = explosiontype + 3];
    }
#endif
    
    if (get_debug_explosioninfo_flag() || (deformseed == 0))
    {
        get_debug_explosioninfo_flag();
        deformseed = randomGetNext();
        
        if (get_debug_explosioninfo_flag())
        {
            deformseed &= 0xffff;
        }
    }
    
    explosionClearBulletImpactRoom(obj->prop);
    
    if (obj->obj == PROP_TV_HOLDER)
    {
        adjust_height = 0;
    }
    else
    {
        adjust_height = 1;
    }
    
    newverts = vtxstore_allocate(rodata->numVertices, 0x0b0b, model->obj, objGetDestroyedLevel(obj));
    
    if (newverts != NULL)
    {
        if ((*vtxslot) != rodata->Vertices)
        {
            for (i = 0, offset = 0; i < rodata->numVertices; i++, offset += sizeof(Vertex))
            {
                *((Word4 *) (((u8 *) newverts) + offset)) = *((Word4 *) (((u8 *) (*vtxslot)) + offset));
            }

            sub_GAME_7F09C044(*vtxslot);
        }
        else
        {
            for (i = 0, offset = 0; i < ((0, rodata))->numVertices; i++, offset += sizeof(Vertex))
            {
                *((Word4 *) (((u8 *) newverts) + offset)) = *((Word4 *) (((u8 *) rodata->Vertices) + offset));
            }
        }
        
        *vtxslot = newverts;
    }
    else
    {
        if ((*vtxslot) != rodata->Vertices)
        {
            sub_GAME_7F09C044(*vtxslot);
            *vtxslot = rodata->Vertices;
            obj->runtime_bitflags |= 4;
        }
        
        shrink = 0.85000002f;
        obj->mtx.m[1][0] *= shrink;
        obj->mtx.m[1][1] *= shrink;
        obj->mtx.m[1][2] *= shrink;
        
        if (!adjust_height)
        {
            return;
        }
        
        node = (ModelNode *) obj->model->obj;
        modelscale = obj->model->scale;
        node = (ModelNode *) chrobjGetBboxFromObjFile((ModelFileHeader *) node);
        obj->prop->pos.y += (modelscale * chrpropBBOXGetYmin((ModelRoData_BoundingBoxRecord *) node)) * 0.15000001f;
        obj->runtime_pos.y += (modelscale * chrpropBBOXGetYmin((ModelRoData_BoundingBoxRecord *) node)) * 0.15000001f;
        return;
    }
    
    // The gray desks and wood table are exempt from blackening. DESK2 is not used in the vanilla game.
    if (((obj->obj == PROP_DESK1) || (obj->obj == PROP_DESK2)) || (obj->obj == PROP_WOODEN_TABLE1))
    {
        allow_blackening = FALSE;
    }
    else
    {
        allow_blackening = TRUE;
    }
    
    if (rodata->numVertices > 0)
    {
        i = 0;
        offset = 0;
        
        do
        {
            if (((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y < ymin)
            {
                ymin = ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y;
            }
            
            if (ymax < ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y)
            {
                ymax = ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y;
            }
            
            i++;
            offset += sizeof(Vertex);
            
        } while (offset < (rodata->numVertices << 4));
    }
    
    i = 0;
    ymid = (ymin + ymax) >> 1;

#ifdef VERSION_EU
    if (explosiontype == EXPLOSION_MEDIUM2)
#else
    if ((explosiontype * 2) == EXPLOSION_SMALL)
#endif
    {
        if ((ymid - ymin) >= 41)
        {
            ymid = ymin + 40;
        }
    }

    if ((ymax - ymin) >= 61)
    {
#ifdef VERSION_EU
        if (explosiontype < EXPLOSION_MEDIUM2)
#else
        if ((explosiontype * 2) < EXPLOSION_SMALL)
#endif
        {
            yscale = 0.89999998f;
        }
        else
        {
            yscale = ((f32) ((ymax - ymin) - 60)) / ((f32) (ymax - ymin));
        }
    }
    else
    {
        yscale = 1.0f;
    }

    if (rodata->numVertices <= 0)
    {
        return;
    }
    
    offset = 0;
    
    do
    {
        chrObjRandomSetSeed(((((Vertex *) (((u8 *) rodata->Vertices) + offset))->coord.z + ((Vertex *) (((u8 *) rodata->Vertices) + offset))->coord.x) + ((Vertex *) (((u8 *) rodata->Vertices) + offset))->coord.y) + deformseed);
        chance = 0;
        
        if (allow_blackening)
        {
            if (obj->mtx.m[1][1] >= 0.0f)
            {
                if (((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y >= ymid)
                {
                    if (adjust_height)
                    {
                        chance = 90;
                    }
                    else
                    {
                        chance = 20;
                    }
                }
                else if (adjust_height)
                {
                    chance = 20;
                }
                else
                {
                    chance = 90;
                }
            }
            else if ((ymid ^ 0) >= ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y)
            {
                if (adjust_height)
                {
                    chance = 90;
                }
                else
                {
                    chance = 20;
                }
            }
            else if (adjust_height)
            {
                chance = 20;
            }
            else
            {
                chance = 90;
            }
        }
        else
        {
            chance = 0;
        }
            
        if (1)
        {
            if (((s32) (chrObjRandomGetNext() % 100)) < chance)
            {
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->r = 0;
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->g = 0;
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->b = 0;
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->a = 255;
            }
            else
#ifdef VERSION_EU
            if (explosiontype == EXPLOSION_BREAK_OBJECT2)
#else
            if ((explosiontype * 2) == EXPLOSION_MEDIUM)
#endif
            {
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->a = 0;
            }
            
            ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y = (((f32) (((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y - ymin)) * yscale) + ((f32) ymin);
            ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.x += (chrObjRandomGetNext() % 80) - 40;
            ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y += (chrObjRandomGetNext() % 80) - 40;
            ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.z += (chrObjRandomGetNext() % 80) - 40;
                
            if (((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y < ymin)
            {
                ((Vertex *) (((u8 *) (*vtxslot)) + offset))->coord.y = ymin;
            }

            i++;
            offset += sizeof(Vertex);
        }
    } while (i < rodata->numVertices);
}


void objBounce(ObjectRecord *obj, coord3d *arg1)
{
    coord3d dir;
    coord3d rot = {0, 0, 0};
    Projectile *projectile = NULL;

    sub_GAME_7F03FDA8(obj->prop);

    if (obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED) {
        projectile = obj->embedment->projectile;
    } else if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE) {
        projectile = obj->projectile;
    }

    if (projectile) {
        projectile->speed.x = (RANDOMFRAC() * 1.6666666f * 4.0f) - 3.3333333f;
        projectile->speed.y = (RANDOMFRAC() * 1.6666666f * 2.0f) + 3.3333333f;
        projectile->speed.z = (RANDOMFRAC() * 1.6666666f * 4.0f) - 3.3333333f;

#ifdef VERSION_EU
        rot.x = (RANDOMFRAC() * 7.53982257843f * 0.015625f) - 0.058904863894f;
        rot.y = (RANDOMFRAC() * 7.53982257843f * 0.015625f) - 0.058904863894f;
        rot.z = (RANDOMFRAC() * 7.53982257843f * 0.015625f) - 0.058904863894f;
#else
        rot.x = (RANDOMFRAC() * M_TAU_F * 0.015625f) - 0.049087387f;
        rot.y = (RANDOMFRAC() * M_TAU_F * 0.015625f) - 0.049087387f;
        rot.z = (RANDOMFRAC() * M_TAU_F * 0.015625f) - 0.049087387f;
#endif

        matrix_4x4_set_rotation_around_xyz((f32*)&rot, &projectile->mtx);

        projectile->flags |= PROJECTILEFLAG_AIRBORNE;

        dir.x = arg1->x;
        dir.y = arg1->y;
        dir.z = arg1->z;

        mtx4RotateVecInPlace(currentPlayerGetViewToWorldMtxf(), (f32*)&dir);

        projectile->speed.x += 3.3333333f * dir.x;
        projectile->speed.z += 3.3333333f * dir.z;
        projectile->ownerprop = getCurrentPlayerProp();
        projectile->unk90 = 1;
    }
}


void propobjSetDropped(PropRecord *prop, DROPTYPE droptype)
{
    PropRecord *parent = prop->parent;

    if (parent)
    {
        ObjectRecord *obj = prop->obj;

        sub_GAME_7F03FDA8(prop);

        if ((obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED) && obj->embedment->projectile)
        {
            obj->embedment->projectile->droptype = droptype;
        }
        else if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
        {
            obj->projectile->droptype = droptype;
        }
    }
}


void objDetach(PropRecord *prop)
{
    PropRecord *parent = prop->parent;

    if (parent)
    {
        ObjectRecord *obj = prop->obj;
        Model *model = obj->model;

        chrpropDetach(prop);

        model->attachedto_objinst = NULL;

        obj->runtime_bitflags &= ~RUNTIMEBITFLAG_HASOWNER;

        if (parent->type == PROP_TYPE_CHR || parent->type == PROP_TYPE_VIEWER)
        {
            ChrRecord *chr = parent->chr;

            if (chr)
            {
                if (prop == chr->handle_positiondata_hat)
                {
                    chr->handle_positiondata_hat = NULL;
                }
                else if (prop == chr->weapons_held[GUNRIGHT])
                {
                    chrSetFiring(chr, GUNRIGHT, FALSE);
                    chr->weapons_held[GUNRIGHT] = NULL;
                }
                else if (prop == chr->weapons_held[GUNLEFT])
                {
                    chrSetFiring(chr, GUNLEFT, FALSE);
                    chr->weapons_held[GUNLEFT] = NULL;
                }
            }
        }
    }
}


s32 objDrop(PropRecord *prop)
{
    PropRecord *parent = prop->parent;
    Projectile *projectile;
    ObjectRecord *obj = prop->obj;
    Model *model;
    Mtxf spB8;
    PropRecord *root;
    StandTile* rootstan;

    if ((obj->runtime_bitflags & RUNTIMEBITFLAG_EMBEDDED) && obj->embedment->projectile)
    {
        Projectile* projectile2 = obj->embedment->projectile;
        embedmentFree(obj->embedment);

        obj->projectile = projectile2;
        obj->runtime_bitflags &= ~RUNTIMEBITFLAG_EMBEDDED;
        obj->runtime_bitflags |= RUNTIMEBITFLAG_HASPROJECTILE;
    }

    if (parent && (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE))
    {
        model = obj->model;
        projectile = obj->projectile;
        root = parent;

        projectile->flags |= PROJECTILEFLAG_AIRBORNE;
        projectile->ownerprop = parent;

        if (projectile->droptype == DROPTYPE_SURRENDER && parent->type == PROP_TYPE_CHR)
        {
            ChrRecord* chr = parent->chr;
            Model *chrmodel = chr->model;
            coord3d rot = { 0.0f, 0.0f, 0.0f };
            f32 angle = getsubroty(chrmodel);

            projectile->speed.x = sinf(angle) * 1.6666666f;
            projectile->speed.y = -RANDOMFRAC() * 1.6666666f * 0.5f;
            projectile->speed.z = cosf(angle) *  1.6666666f;

#ifdef VERSION_EU
            rot.x = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
            rot.y = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
            rot.z = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
#else
            rot.x = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
            rot.y = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
            rot.z = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
#endif

            matrix_4x4_set_rotation_around_xyz(rot.f, &projectile->mtx);
        }
        else if (projectile->droptype == DROPTYPE_THROWGRENADE && parent->type == PROP_TYPE_CHR)
        {
            ChrRecord* chr = parent->chr;
            Model *chrmodel = chr->model;
            coord3d rot = { 0.0f, 0.0f, 0.0f };
            f32 angle = getsubroty(chrmodel);

            projectile->speed.x = sinf(angle) * 13.333333f;
            projectile->speed.y = 6.6666665f;
            projectile->speed.z = cosf(angle) * 13.333333f;

#ifdef VERSION_EU
            rot.x = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
            rot.y = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
            rot.z = (RANDOMFRAC() * 7.53982257843f * 0.0078125f) - 0.029452431947f;
#else
            rot.x = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
            rot.y = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
            rot.z = (RANDOMFRAC() * M_TAU_F * 0.0078125f) - 0.024543693f;
#endif

            matrix_4x4_set_rotation_around_xyz(rot.f, &projectile->mtx);
            projectile->flags |= 0x40;

        }
        else if (projectile->droptype == DROPTYPE_HAT)
        {
            coord3d rot = { 0.0f, 0.0f, 0.0f };
            PropRecord *playerprop = getCurrentPlayerProp();
            f32 x = parent->pos.x - playerprop->pos.x;
            f32 z = parent->pos.z - playerprop->pos.z;
            f32 angle = atan2f(x, z);

            projectile->speed.x = ((2.0f * (RANDOMFRAC() * 1.6666666f)) + 3.3333333f) * sinf(angle);
            projectile->speed.y = 2.0f * (RANDOMFRAC() * 1.6666666f);
            projectile->speed.z = ((2.0f * (RANDOMFRAC() * 1.6666666f)) + 3.3333333f) * cosf(angle);

#ifdef VERSION_EU
            rot.x = (RANDOMFRAC() * 7.53982257843f * 0.03125f) - 0.117809727788f;
            rot.y = (RANDOMFRAC() * 7.53982257843f * 0.03125f) - 0.117809727788f;
            rot.z = (RANDOMFRAC() * 7.53982257843f * 0.03125f) - 0.117809727788f;
#else
            rot.x = (RANDOMFRAC() * M_TAU_F * 0.03125f) - 0.09817477f;
            rot.y = (RANDOMFRAC() * M_TAU_F * 0.03125f) - 0.09817477f;
            rot.z = (RANDOMFRAC() * M_TAU_F * 0.03125f) - 0.09817477f;
#endif

            matrix_4x4_set_rotation_around_xyz(rot.f, &projectile->mtx);
        }
        else
        {
            // DROPTYPE_OWNERREAP ?
            sub_GAME_7F057C14(&projectile->speed, &projectile->mtx);
        }

        while (root->parent != NULL)
        {
            root = root->parent;
        }

        rootstan = root->stan;

        if (prop->flags & PROPFLAG_ONSCREEN)
        {
            // Do collision checks
            f32 objwidth = objGetWidth(obj);
            Mtxf *sp58 = getsubmatrix(model);
            s32 cdtypes = CDTYPE_OBJS | CDTYPE_DOORS | CDTYPE_PLAYERS | CDTYPE_CHRS | CDTYPE_PATHBLOCKER;

            matrix_4x4_multiply_homogeneous(currentPlayerGetViewToWorldMtxf(), sp58, &spB8);

            if (projectile->flags & 0x40)
            {
                cdtypes = CDTYPE_OBJS | CDTYPE_PLAYERS | CDTYPE_CHRS | CDTYPE_PATHBLOCKER;
            }

            sub_GAME_7F03D058(root, FALSE);

            if ((stanTestLineUnobstructed(&rootstan, root->pos.f[0], root->pos.f[2], spB8.m[3][0], spB8.m[3][2], cdtypes, 0.0f, 1.0f, 0.0f, 1.0f) != 0)
                && (stanTestVolume(&rootstan, spB8.m[3][0], spB8.m[3][2], objwidth, cdtypes, 0.0f, 1.0f) < 0))
            {
                prop->stan = rootstan;

            }
            else
            {
                prop->stan = root->stan;
                spB8.m[3][0] = root->pos.x;
                spB8.m[3][2] = root->pos.z;
            }

            sub_GAME_7F03D058(root, TRUE);
            prop->zDepth = -sp58->m[3][2];

        }
        else
        {
            // No collision checks
            // Helpful for throwing mines through doors during speedruns
            prop->stan = root->stan;
            matrix_4x4_set_identity(&spB8);
            matrix_scalar_multiply(model->scale, spB8.m[0]);
            matrix_4x4_set_position(&root->pos, &spB8);
        }

        objDetach(prop);
        chrpropActivate(prop);
        chrpropEnable(prop);

        obj->runtime_pos.x = prop->pos.x = spB8.m[3][0];
        obj->runtime_pos.y = prop->pos.y = spB8.m[3][1];
        obj->runtime_pos.z = prop->pos.z = spB8.m[3][2];

        spB8.m[3][0] = 0.0f;
        spB8.m[3][1] = 0.0f;
        spB8.m[3][2] = 0.0f;

        matrix_4x4_copy(&spB8, &obj->mtx);

        sub_GAME_7F0402B4(obj->prop, &obj->nextcol);

        obj->shadecol.r = obj->nextcol.r;
        obj->shadecol.g = obj->nextcol.g;
        obj->shadecol.b = obj->nextcol.b;
        obj->shadecol.a = obj->nextcol.a;

        setupUpdateObjectRoomPosition(obj);

        return TRUE;
    }

    return FALSE;
}


/**
 * Make an object fall. Eg. due to it sitting on a table which is now destroyed,
 * or because it was a chopper that is now destroyed.
 */
void objFall(ObjectRecord *obj, s32 playernum)
{
    obj->runtime_bitflags &= ~(RUNTIMEBITFLAG_OWNER);
    obj->runtime_bitflags |= (playernum << RUNTIMEBITSHIFT_OWNER);

    if ((obj->flags2 & PROPFLAG2_NOFALL) == 0
            && (obj->flags & PROPFLAG_RENDERPOSTBG)
            && (obj->runtime_bitflags & (RUNTIMEBITFLAG_EMBEDDED | RUNTIMEBITFLAG_HASPROJECTILE)) == 0)
    {

        coord3d rot = {0, 0, 0};
        Projectile *projectile = NULL;
        s32 unused;

        sub_GAME_7F03FDA8(obj->prop);

        if (obj->runtime_bitflags & RUNTIMEBITFLAG_HASPROJECTILE)
        {
            projectile = obj->projectile;
        }

        if (projectile)
        {
            projectile->speed.x = RANDOMFRAC() * 1.6666666f - 0.8333333f;
            projectile->speed.y = RANDOMFRAC() * 1.6666666f * 2.0f + 1.6666666f;
            projectile->speed.z = RANDOMFRAC() * 1.6666666f - 0.8333333f;

            if ((obj->flags2 & PROPFLAG2_FALLWITHOUTROTATION) == 0)
            {
#ifdef VERSION_EU
                rot.x = ((RANDOMFRAC() * 7.5398226f) / 320.0f) - 0.011780973f;
                rot.y = ((RANDOMFRAC() * 7.5398226f) / 320.0f) - 0.011780973f;
                rot.z = ((RANDOMFRAC() * 7.5398226f) / 320.0f) - 0.011780973f;
#else
                rot.x = ((RANDOMFRAC() * M_TAU_F) / 320.0f) - 0.009817477f;
                rot.y = ((RANDOMFRAC() * M_TAU_F) / 320.0f) - 0.009817477f;
                rot.z = ((RANDOMFRAC() * M_TAU_F) / 320.0f) - 0.009817477f;
#endif
            }

            matrix_4x4_set_rotation_around_xyz(rot.f, &projectile->mtx);

            projectile->flags |= PROJECTILEFLAG_AIRBORNE;

            obj->flags &= ~PROPFLAG_00000100;
            obj->runtime_bitflags &= ~RUNTIMEBITFLAG_00008000;
        }
    }
}


/**
 * Destroy the objects that the given prop is supporting.
 *
 * For example, destroying a table will also destroy all the props that are
 * sitting on that table.
 */
void objDestroySupportedObjects(PropRecord* tableprop, s32 playernum)
{
    ObjectRecord* obj;
    ObjectRecord* tableobj;
    PropRecord* prop;
    rect4f* rect;
    s32 edges;
    u8 room;

    tableobj = tableprop->obj;
    room = tableprop->stan->room;

    chraiGetCollisionBoundsWithoutY(tableprop, &rect, &edges);

    if (edges > 0)
    {
        prop = chrpropGetActiveTail();
        while (prop)
        {
            if (((prop->type == PROP_TYPE_OBJ) || (prop->type == PROP_TYPE_WEAPON)) && (prop->stan->room == room))
            {
                obj = prop->obj;
                if ((tableobj->runtime_pos.y < obj->runtime_pos.y)
                        && ((s32) obj->runtime_bitflags & RUNTIMEBITFLAG_00008000)
                        && (chrpropTestPointInPolygon(&obj->runtime_pos, rect, edges) != 0))
                {
                    objFall(obj, playernum);
                }
            }
            prop = prop->prev;
        }
    }
}


void objExplode(ObjectRecord *obj, coord3d *target_pos, s32 playernum)
{
    PropRecord *prop;
    PropRecord *tailprop;
    s16 explosion_type;
    StandTile *stan;
    s32 shots;

    if (!(obj->damage < obj->maxdamage))
    {
        if (objGetDestroyedLevel(obj) == 0)
        {
            return;
        }
    }

    prop = obj->prop;
#if defined(VERSION_EU)
    explosion_type = ((s8 *) object_explosion_details.typeids)[obj->obj];
#else
    explosion_type = object_explosion_details[obj->obj].TypeID;
#endif
    tailprop = prop;

    if (tailprop->parent != (NULL))
    {
        do
        {
            tailprop = tailprop->parent;
        }
        while (tailprop->parent != NULL);
    }

    stan = tailprop->stan;

    if (objGetDestroyedLevel(obj) == 0)
    {
        ((PropDefHeaderRecord *)obj)->state |= PROPSTATE_DESTROYED;
        obj->maxdamage = 0.0f;

        if (stan != NULL)
        {
            if ((!(tailprop->flags & PROPFLAG_00000008)) && walkTilesBetweenPoints_NoCallback(&stan, tailprop->pos.x, tailprop->pos.z, target_pos->x, target_pos->z))
            {
                explosionCreate(prop, target_pos, stan, explosion_type, (obj->flags & 0xe) == 0, playernum, tailprop->rooms, 0);
            }
            else
            {
                explosionCreate(prop, target_pos, tailprop->stan, explosion_type, 0, playernum, tailprop->rooms, 1);
            }
        }

        if (obj->flags2 & PROPFLAG2_00002000)
        {
            obj->runtime_bitflags |= RUNTIMEBITFLAG_REMOVE;
            return;
        }

        objDeform(obj, 1);

        if (tailprop != prop)
        {
            return;
        }

        objDestroySupportedObjects(prop, playernum);

        if (obj->runtime_bitflags & RUNTIMEBITFLAG_00008000)
        {
            if ((randomGetNext() % 3) != 0)
            {
                return;
            }
            if (tailprop && tailprop);
            if(1);
        }

        obj->runtime_bitflags |= RUNTIMEBITFLAG_00010000;
        objFall(obj, playernum);
        return;
    }

    shots = objGetShotsTaken(obj);

    if ((shots & 3) == 0)
    {
        objDeform(obj, (shots >> 2) + 1);

        if (stan != NULL)
        {
            if ((!(tailprop->flags & PROPFLAG_00000008)) && walkTilesBetweenPoints_NoCallback(&stan, tailprop->pos.x, tailprop->pos.z, target_pos->x, target_pos->z))
            {
                explosionCreate(prop, target_pos, stan, 0x10, (obj->flags & (PROPFLAG_ONSCREEN | PROPFLAG_ENABLED | PROPFLAG_00000008)) == 0, playernum, tailprop->rooms, 0);
            }
            else
            {
                explosionCreate(prop, target_pos, tailprop->stan, 0x10, 0, playernum, tailprop->rooms, 1);
            }
        }
    }

    if ((0 < objGetDestroyedLevel(obj)) && (((PropDefHeaderRecord *)obj)->state & PROPSTATE_RESPAWN))
    {
        if (obj->runtime_bitflags & RUNTIMEBITFLAG_00001000)
        {
            ((PropDefHeaderRecord *)obj)->state |= PROPSTATE_10;
        }
        else
        {
            ((PropDefHeaderRecord *)obj)->state &= ~PROPSTATE_10;
        }
#if defined(VERSION_EU)
        prop->timetoregen = 1000;
#else
        prop->timetoregen = 1200;
#endif
    }

    if (shots >= 12)
    {
        obj->runtime_bitflags |= RUNTIMEBITFLAG_00001000;
        if(1);
        obj->flags &= ~RUNTIMEBITFLAG_00000100;
    }
}


BoundVec D_8003204C = {0x7FFF, 0x7FFF, 0x7FFF};
BoundVec D_80032058 = {-0x8000, -0x8000, -0x8000};
coord3d  D_80032064 = {0, 0, 0};
BoundVec D_80032070 = {0x7FFF, 0x7FFF, 0x7FFF};
BoundVec D_8003207C = {-0x8000, -0x8000, -0x8000};
coord3d  D_80032088 = {0, 0, 0};

