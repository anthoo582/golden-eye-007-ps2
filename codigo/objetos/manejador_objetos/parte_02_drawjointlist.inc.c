
#if defined(VERSION_US) || defined(VERSION_JP)
void drawjointlist(ModelRenderData *data, ModelHitEntry *entry)
{
    ModelNode *root;
    ModelNode *node;
    s32 descend;
    Gfx *gdl;
    s32 opcode;

    if (data->gdl == NULL)
    {
        osSyncPrintf("drawjointlist: no gfxlist!\n");
        return_null();
    }

    while (entry != NULL)
    {
        root = entry->rootnode;
        node = root;

        if (entry->model->obj == NULL)
        {
            osSyncPrintf("drawjointlist: no object! (0x%X)\n", entry->model);
            return_null();
        }

        if (!entry->model->obj->isLoaded)
        {
            osSyncPrintf("drawjointlist: object not initialised! (0x%X)\n", entry->model->obj);
            return_null();
        }

        if (data->unk18 != 0)
        {
            if (entry->sortvalue < getjointsize(entry->model, root))
            {
                node = NULL;
            }
        }
        else
        {
            gdl = data->gdl++;
            gSPSegment(gdl, SPSEGMENT_MODEL_MTX, osVirtualToPhysical(entry->model->render_pos));
        }

        if (node != NULL)
        {
            do
            {
                descend = 1;
                opcode = node->Opcode & 0xff;

                switch (opcode)
                {
                case MODELNODE_OPCODE_HEADER:
                case MODELNODE_OPCODE_GROUP:
                case MODELNODE_OPCODE_OP03:
                case MODELNODE_OPCODE_OP11:
                case MODELNODE_OPCODE_GUNFIRE:
                case MODELNODE_OPCODE_SHADOW:
                case MODELNODE_OPCODE_OP14:
                case MODELNODE_OPCODE_INTERLINK:
                case MODELNODE_OPCODE_OP16:
                case MODELNODE_OPCODE_GROUPSIMPLE:
                    if (node == root)
                    {
                        sub_GAME_7F074534(data, entry->model, node);
                    }
                    else
                    {
                        descend = 0;
                    }
                    break;

                case MODELNODE_OPCODE_DL:
                case MODELNODE_OPCODE_OP05:
                case MODELNODE_OPCODE_OP06:
                case MODELNODE_OPCODE_OP07:
                case MODELNODE_OPCODE_LOD:
                case MODELNODE_OPCODE_BSP:
                case MODELNODE_OPCODE_BBOX:
                case MODELNODE_OPCODE_OP17:
                case MODELNODE_OPCODE_SWITCH:
                case MODELNODE_OPCODE_OP19:
                case MODELNODE_OPCODE_OP20:
                case MODELNODE_OPCODE_DLPRIMARY:
                case MODELNODE_OPCODE_HEAD:
                case MODELNODE_OPCODE_DLCOLLISION:
                default:
                    sub_GAME_7F074534(data, entry->model, node);
                    break;
                }

                if (descend && node->Child != NULL)
                {
                    node = node->Child;
                }
                else if (node != NULL)
                {
                    do
                    {
                        if (node == root)
                        {
                            node = NULL;
                            break;
                        }

                        if (node->Next != NULL)
                        {
                            node = node->Next;
                            break;
                        }

                        node = node->Parent;
                    }
                    while (node != NULL);
                }
            }
            while (node != NULL);
        }

        entry = entry->next;
    }
}
#endif


#if defined(VERSION_EU)
void drawjointlist(ModelRenderData *data, ModelHitEntry *entry)
{
    ModelNode *root;
    ModelNode *node;
    s32 descend;
    Gfx *gdl;
    s32 opcode;

    while (entry != NULL)
    {
        root = entry->rootnode;
        node = root;

        if (data->unk18 != 0)
        {
            if (entry->sortvalue < getjointsize(entry->model, root))
            {
                node = NULL;
            }
        }
        else
        {
            gdl = data->gdl++;
            gSPSegment(gdl, SPSEGMENT_MODEL_MTX, osVirtualToPhysical(entry->model->render_pos));
        }

        if (node != NULL)
        {
            do
            {
                descend = 1;
                opcode = node->Opcode & 0xff;

                switch (opcode)
                {
                case MODELNODE_OPCODE_HEADER:
                case MODELNODE_OPCODE_GROUP:
                case MODELNODE_OPCODE_OP03:
                case MODELNODE_OPCODE_OP11:
                case MODELNODE_OPCODE_GUNFIRE:
                case MODELNODE_OPCODE_SHADOW:
                case MODELNODE_OPCODE_OP14:
                case MODELNODE_OPCODE_INTERLINK:
                case MODELNODE_OPCODE_OP16:
                case MODELNODE_OPCODE_GROUPSIMPLE:
                    if (node == root)
                    {
                        sub_GAME_7F074534(data, entry->model, node);
                    }
                    else
                    {
                        descend = 0;
                    }
                    break;

                case MODELNODE_OPCODE_DL:
                case MODELNODE_OPCODE_OP05:
                case MODELNODE_OPCODE_OP06:
                case MODELNODE_OPCODE_OP07:
                case MODELNODE_OPCODE_LOD:
                case MODELNODE_OPCODE_BSP:
                case MODELNODE_OPCODE_BBOX:
                case MODELNODE_OPCODE_OP17:
                case MODELNODE_OPCODE_SWITCH:
                case MODELNODE_OPCODE_OP19:
                case MODELNODE_OPCODE_OP20:
                case MODELNODE_OPCODE_DLPRIMARY:
                case MODELNODE_OPCODE_HEAD:
                case MODELNODE_OPCODE_DLCOLLISION:
                default:
                    sub_GAME_7F074534(data, entry->model, node);
                    break;
                }

                if (descend && node->Child != NULL)
                {
                    node = node->Child;
                }
                else if (node != NULL)
                {
                    do
                    {
                        if (node == root)
                        {
                            node = NULL;
                            break;
                        }

                        if (node->Next != NULL)
                        {
                            node = node->Next;
                            break;
                        }

                        node = node->Parent;
                    }
                    while (node != NULL);
                }
            }
            while (node != NULL);
        }

        entry = entry->next;
    }
}
#endif


s32 probably_damage_detail_blood_effect_related(ModelHitEntry **entryptr, coord3d *raypos, coord3d *raydir, Model **outModel, ModelNode **inoutNode)
{
    ModelHitEntry *entry = *entryptr;
    ModelNode *node;
    s32 descend;
    ModelNode *root;
    ModelNode *next;

    while (entry != NULL) {
        ModelNode *resume = *inoutNode;

        root = entry->rootnode;
        descend = TRUE;

        if (resume != NULL) {
            node = resume;
            *inoutNode = NULL;
        } else {
            node = root;
        }

        while (node != NULL) {
            if (descend && node->Child != NULL) {
                node = node->Child;
            } else {
                if (node != NULL) {
walk_node:
                    if (node == root) {
                        node = NULL;
                    } else {
                        next = node->Next;

                        if (next != NULL) {
                            node = next;
                        } else {
                            node = node->Parent;

                            if (node != NULL) {
                                goto walk_node;
                            }
                        }
                    }
                }

                if (node == NULL) {
                    break;
                }
            }

            descend = TRUE;
            
            {
                u16 opcode = node->Opcode;
            
                descend = TRUE;
            
                switch (opcode & 0xff) {
                case MODELNODE_OPCODE_HEADER:
                case MODELNODE_OPCODE_GROUP:
                case MODELNODE_OPCODE_OP03:
                case MODELNODE_OPCODE_GROUPSIMPLE:
                    descend = FALSE;
                    break;
            
                case MODELNODE_OPCODE_OP11:
                case MODELNODE_OPCODE_GUNFIRE:
                case MODELNODE_OPCODE_SHADOW:
                case MODELNODE_OPCODE_OP14:
                case MODELNODE_OPCODE_INTERLINK:
                case MODELNODE_OPCODE_OP16:
                    descend = FALSE;
                    break;
            
                case MODELNODE_OPCODE_BBOX:
                    if (modelTestRayIntersectsNodeBBox(entry->model, node, raypos, raydir)) {
                        *outModel = entry->model;
                        *inoutNode = node;
                        *entryptr = entry;
            
                        return *(s32 *)node->Data;
                    }
            
                    descend = FALSE;
                    break;
            
                case MODELNODE_OPCODE_OP17:
                    if (sub_GAME_7F074CAC(entry->model, node, raypos, raydir)) {
                        *outModel = entry->model;
                        *inoutNode = node;
                        *entryptr = entry;
            
                        return *(s32 *)node->Data;
                    }
            
                    descend = FALSE;
                    break;
            
                case MODELNODE_OPCODE_LOD:
                    modelApplyDistanceRelations(entry->model, node);
                    break;
            
                case MODELNODE_OPCODE_SWITCH:
                    modelApplyToggleRelations(entry->model, node);
                    break;
            
                case MODELNODE_OPCODE_HEAD:
                    modelApplyHeadRelations(entry->model, node);
                    break;
            
                case MODELNODE_OPCODE_DLCOLLISION:
                default:
                    break;
                }
            }
        }

        entry = entry->prev;
    }

    *entryptr = NULL;
    return 0;
}


/**
 * Address: 0x7F06C010
* https://decomp.me/scratch/IDiXU
 * #MATCH! Unlikley match, not sure why we are setting the root node to the last node.
 
f32 sub_GAME_7F06C010(ModelFileHeader *head, s32 unused, s32 unused2, s32 *arg3, s32 *arg4)
{
    ModelNode *lastnode = head->RootNode;

    while (lastnode->Next != NULL)
    {
        lastnode = lastnode->Next;
    }

    head->RootNode = lastnode;
    *arg3          = 0;
    *arg4          = 0;
    return probably_damage_detail_blood_effect_related(head, unused, unused2, arg3, arg4);
}*/


/**
 * Address: 7F06C010
 * 
 * Update: decompiling probably_damage_detail_blood_effect_related revealed that the first argument for this function is a ModelHitEntry.
 * The previous function matched because both ModelNode and ModelHitEntry happen to have a normal 32 bit field at offset 0x0c.
 */
s32 sub_GAME_7F06C010(ModelHitEntry **entryptr, coord3d *modelRayStart, coord3d *modelRayDir, Model **outModel, ModelNode **outNode)
{
    ModelHitEntry *entry = *entryptr;

    while (entry->next != NULL) 
    {
        entry = entry->next;
    }

    *entryptr = entry;
    *outModel = NULL;
    *outNode = NULL;

    return probably_damage_detail_blood_effect_related( entryptr, modelRayStart, modelRayDir, outModel, outNode);
}

