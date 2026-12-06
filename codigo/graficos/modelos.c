#include <ultra64.h>
#include "memoria/bancos_memoria.h"
#include "graficos/modelos.h"
#include "depuracion/monitor_remoto.h" /*<PR/rmon.h>*/
#include "jugador/vista_bond.h"
#include "personajes/personajes.h"
#include "datos/datos_objetos_personajes.h"
#include <gbi_extension.h>
#include "personajes/ranuras_modelos.h"
#include "sistema/matematicas/asinf_acosf.h"
#include "sistema/matematicas/suelo.h"
#include "sistema/matematicas/techo.h"
#include "sistema/matematicas/escala_flexion.h"
#include "objetos/manejador_objetos.h"
#include "sistema/matematicas/cuaterniones.h"
#include "sistema/aleatorio.h"


typedef struct ModelGroupMtxBuildArg {
    u16 flags;
    u16 pad;
    ModelRoData_GroupRecord *group;
    ModelNode *parentnode;
} ModelGroupMtxBuildArg;

// forward declarations
void modelSetAnimFrame2WithChrStuff(struct Model *model, f32 framea, f32 frameb, f32 frame2a, f32 frame2b);



//newfile per EU
bool modelmgrCanSlotFitRwdata(Model *modelslot, ModelFileHeader *modeldef)
{
    return modeldef->numRecords <= 0
        || (modelslot->datas != NULL && modelslot->rwdatalen >= modeldef->numRecords);
}


/**
 * Address: 7F06C094
 * 
 * Allocates 0x20 bytes for a new model without animations.
 * Models that need animations use modelmgrInstantiateModelWithAnim.
 */
Model *modelmgrInstantiateModel(ModelFileHeader *header)
{
    Model *model;
    u32 *rwdata;
    s16 rwdatalen;

    model = NULL;
    rwdata = NULL;
    rwdatalen = -1;

    if (g_ModelIsLvResetting) 
    {
        s32 i;

        for (i = 0; i < (g_MaxModelSlots - 30); i++) 
        {
            if (g_ModelSlots[i].unk08 == 0) 
            {
                model = (Model *)&g_ModelSlots[i];
                break;
            }
        }

        if (model == NULL) 
        {
            model = mempAllocBytesInBank(0x20, MEMPOOL_STAGE);
        }

        if (header->numRecords > 0) 
        {
            rwdata = mempAllocBytesInBank((((header->numRecords * 4) + 0xf) | 0xf) ^ 0xf, MEMPOOL_STAGE);
            rwdatalen = header->numRecords;
        }
    } 
    else 
    {
        s32 i;

        for (i = 0; i < g_MaxModelSlots; i++) 
        {
            if (g_ModelSlots[i].unk08 == 0 && modelmgrCanSlotFitRwdata((Model *)&g_ModelSlots[i], header)) 
            {
                rwdata = g_ModelSlots[i].unk10;
                rwdatalen = g_ModelSlots[i].unk02;
                model = (Model *)&g_ModelSlots[i];
                break;
            }
        }
    }

    if (model != NULL) 
    {
        modelInit(model, header, rwdata);
        ((struct ModelSlot *)model)->unk02 = rwdatalen;
    }

    return model;
}


void clear_model_obj(Model* model)
{
    model->obj = NULL;
}


/**
 * Allocates 0xc0 bytes for a new model to allow enough memory for animations.
 */
Model *modelmgrInstantiateModelWithAnim(ModelFileHeader *modelFileHeader)
{
    Model *newModel;
    void *rwdatas;
    s16 rwdatalen;
    s32 i;
    s16 requiredRwdatalen;
    s32 i2;

    newModel = NULL;
    rwdatas = NULL;
    rwdatalen = -1;

    if (g_ModelIsLvResetting) 
    {
        for (i = 0; i < (g_MaxAnimModelSlots - 10); i++) 
        {
            if (g_AnimModelSlots[i].unk08 == 0)
            {
                newModel = (Model *)&g_AnimModelSlots[i];
                break;
            }
        }

        if (newModel == NULL) 
        {
            newModel = mempAllocBytesInBank(0xc0, MEMPOOL_STAGE);
        }

        requiredRwdatalen = modelFileHeader->numRecords;

#ifdef DEBUG
        if (modelFileHeader->numRecords > 140) osSyncPrintf("WARNING: increase OISAVESIZE to %d!\n", *(modelFileHeader->numRecords));
#endif

        if (requiredRwdatalen > 0) 
        {
            i = requiredRwdatalen;
            rwdatas = mempAllocBytesInBank((((i * 4) + 0xf) | 0xf) ^ 0xf, MEMPOOL_STAGE);
            rwdatalen = modelFileHeader->numRecords;
        }
    } 
    else 
    {
        requiredRwdatalen = modelFileHeader->numRecords;

        for (i2 = 0; i2 < g_MaxAnimModelSlots; i2++) 
        {
            if ((g_AnimModelSlots[i2].unk08 == 0) && ((requiredRwdatalen <= 0) || ((g_AnimModelSlots[i2].unk10 != NULL) &&(g_AnimModelSlots[i2].unk02 >= requiredRwdatalen)))) 
            {
                newModel = (Model *)&g_AnimModelSlots[i2];
                rwdatas = g_AnimModelSlots[i2].unk10;
                rwdatalen = g_AnimModelSlots[i2].unk02;
                break;
            }
        }
    }

    if (newModel != NULL) 
    {
        animInit(newModel, modelFileHeader, rwdatas);
        newModel->rwdatalen = rwdatalen;
    }

    return newModel;
}


void modelAttachHead(Model *model, ModelNode *node,  ModelFileHeader *head)
{
    modelAttachPart(model,model->obj,node,head);
#ifdef DEBUG
    if (model->numRecords > 140 && g_ModelDistanceScale == 0) osSyncPrintf("WARNING: increase OASAVESIZE to %d!\n", *(model + 0x14));
#endif

    modelInitRwData(model,head->RootNode);
}


void clear_aircraft_model_obj(Model *objinstance)
{
    objinstance->obj = NULL;
    return;
}


void modelSetDistanceDisabled(s32 param_1) {
  g_ModelDistanceDisabled = param_1;
}


// PD: modelSetDistanceScale
void modelSetDistanceScale(f32 param_1) {
  g_ModelDistanceScale = param_1;
}


void sub_GAME_7F06C418(Vew4s32 *src, Vew4s32 *dst) {
    s32 i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst[i].v[j] = src[i].v[j];
        }
    }
}


void set_vtxallocator(s32 param_1) {
  vtxallocator = param_1;
}


#if defined(LEFTOVERDEBUG)
// called after a debug print during failed model operation possible "exit()" function in debug
void return_null(void)
{
    // dump something 8 bytes long?

    return;
}
#endif


/**
 * Address: 7F06C474
 */
void modelCalculateScaledRootToOriginDir(Model* model, coord3d* coord)
{
    Mtxf* mtx;
    f32 dist;
    f32 neg_x;
    f32 neg_y;
    f32 neg_z;
    f32 inv_dist;

    mtx = getsubmatrix(model);
    neg_x = -mtx->m[3][0];
    neg_y = -mtx->m[3][1];
    neg_z = -mtx->m[3][2];

    dist = sqrtf((neg_x * neg_x) + (neg_y * neg_y) + (neg_z * neg_z));
    if (dist > 0.0f)
    {
        inv_dist = 1.0f / (model->scale * dist);
        coord->f[0] = neg_x * inv_dist;
        coord->f[1] = neg_y * inv_dist;
        coord->f[2] = neg_z * inv_dist;
        return;
    }

    coord->f[0] = 0.0f;
    coord->f[1] = 0.0f;
    coord->f[2] = 1.0f / model->scale;
}


/**
 * Address: 7F06C550
 */
void modelGetScaledRootToOriginDir(Model* model, coord3d* coord)
{
  modelCalculateScaledRootToOriginDir(model, coord);
}


// PD: model0001a524
s32 modelFindNodeMtxIndex(ModelNode *node, s32 arg1)
{
    s32 index;
    union ModelRoData *rodata1;
    union ModelRoData *rodata2;
    union ModelRoData *rodata3;
    union ModelRoData *rodata4;

    while (node)
    {
        switch (node->Opcode & 0xff)
        {
            case MODELNODE_OPCODE_HEADER:
                rodata1 = node->Data;
                return rodata1->Header.MatrixIndex;

            case MODELNODE_OPCODE_GROUP:
                rodata2 = node->Data;
                return rodata2->Group.MatrixIDs[arg1 == 0x200 ? 2 : (arg1 == 0x100 ? 1 : 0)];

            case MODELNODE_OPCODE_OP03:
                rodata3 = node->Data;
                return rodata3->Group.MatrixIDs[arg1 == 0x200 ? 2 : (arg1 == 0x100 ? 1 : 0)];

            case MODELNODE_OPCODE_GROUPSIMPLE:
                rodata4 = node->Data;
                return rodata4->GroupSimple.Group1;
                break;
        }

        node = node->Parent;
    }

    return -1;
}


// PD: model0001a5cc
Mtxf *modelFindNodeMtx(struct Model *model, struct ModelNode *node, s32 arg2) {
    s32 index = modelFindNodeMtxIndex(node, arg2);

    if (index >= 0) {
        return &model->render_pos[index].pos;
    }

    return NULL;
}


//rejoined per EU
// PD: model0001a60c
Mtxf *getsubmatrix(Model *objinst)
{
    #if defined(LEFTOVERDEBUG)
    if (!objinst)
    {
        osSyncPrintf("getsubmatrix: no objinst!\n");
        return_null();
    }
    if (!objinst->obj)
    {
        osSyncPrintf("getsubmatrix: objinst has no object!\n");
        return_null();
    }
    #endif
    return modelFindNodeMtx(objinst, objinst->obj->RootNode, 0);
}


// unreferenced
void sub_GAME_7F06C710(Model* model, coord3d* pos)
{
    Mtxf* mtx;

    mtx = getsubmatrix(model);
    if (mtx != NULL)
    {
        pos->f[0] = (f32) mtx->m[3][0];
        pos->f[1] = (f32) mtx->m[3][1];
        pos->f[2] = (f32) mtx->m[3][2];
        return;
    }

    pos->f[0] = 0.0f;
    pos->f[1] = 0.0f;
    pos->f[2] = 0.0f;
}


f32 sub_GAME_7F06C768(Model *objinst)
{
    Mtxf *mtx = getsubmatrix(objinst);
    if (mtx != 0)
    {
        return -mtx->m[3][2];
    }
    return 0.0f;
}


/**
 * Address 0x7F06C79C.
*/
union ModelRwData* modelGetNodeRwData(Model *Objinst, ModelNode *root)
{
    s32 index  = 0;
    union ModelRwData **data = Objinst->datas;

    switch (root->Opcode & 0xff)
    {
        case MODELNODE_OPCODE_HEADER:
        {
            index = root->Data->Header.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_DLCOLLISION:
        {
            index = root->Data->DisplayListCollisions.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_OP07:
        {
            index = root->Data->Op07.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_LOD:
        {
            index = root->Data->LOD.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_SWITCH:
        {
            index = root->Data->Switch.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_BSP:
        {
            index = root->Data->BSP.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_OP11:
        {
            index = root->Data->Op11.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_GUNFIRE:
        {
            index = root->Data->Gunfire.RwDataIndex;
            break;
        }
        case MODELNODE_OPCODE_HEAD:
        {
            index = root->Data->HeadPlaceholder.RwDataIndex;
            break;
        }
    }

    while (root->Parent)
    {
        root = root->Parent;
        if ((root->Opcode & 0xFF) == MODELNODE_OPCODE_HEAD)
        {
            ModelRwData_HeadPlaceholderRecord *tmp = modelGetNodeRwData(Objinst, root);
            data = tmp->RwDatas;
            break;
        }
    }

    return &data[index];
}



void getpartoffset(Model *objinst, ModelNode *part, coord3d *offset) //#MATCH - however OPCODE 3 needs defining
{
    #if defined(LEFTOVERDEBUG)
    if (!objinst)
    {
        osSyncPrintf("getpartoffset: no objinst!");
        return_null();
    }
    if (!part)
    {
        osSyncPrintf("getpartoffset: no partdesc!");
        return_null();
    }
    #endif
    switch (part->Opcode & 0xFF)
    {
        case MODELNODE_OPCODE_HEADER:
        {
            struct modeldata_root *root = modelGetNodeRwData(objinst, part);
            offset->x                   = root->pos.x;
            offset->y                   = root->pos.y;
            offset->z                   = root->pos.z;
            break;
        }
        case MODELNODE_OPCODE_GROUP:
        {
            ModelRoData_GroupRecord *prt = &part->Data->Group;
            offset->x                  = prt->Origin.x;
            offset->y                  = prt->Origin.y;
            offset->z                  = prt->Origin.z;
            break;
        }
        case MODELNODE_OPCODE_OP03:
        {
            ModelRoData_GroupSimpleRecord *prt = &part->Data->GroupSimple; //UNUSED at this time
            offset->x                        = prt->Origin.x;
            offset->y                        = prt->Origin.y;
            offset->z                        = prt->Origin.z;
            break;
        }
        case MODELNODE_OPCODE_GROUPSIMPLE:
        {
            ModelRoData_GroupSimpleRecord *prt = &part->Data->GroupSimple;
            offset->x                        = prt->Origin.x;
            offset->y                        = prt->Origin.y;
            offset->z                        = prt->Origin.z;
            break;
        }
        default:
        {
            offset->x = 0.0f;
            offset->y = 0.0f;
            offset->z = 0.0f;
            break;
        }
    }
}


void setpartoffset(Model *model, ModelNode *node, coord3d *pos)
{
#if defined(LEFTOVERDEBUG)
    if (!model) {
        osSyncPrintf("setpartoffset: no objinst!");
        return_null();
    }

    if (!node) {
        osSyncPrintf("setpartoffset: no partdesc!");
        return_null();
    }
    else
    {
        // huh?
    }
#endif
    switch (node->Opcode & 0xff)
    {
        case MODELNODE_OPCODE_HEADER:
            {
                ModelRwData_HeaderRecord *rwdata = modelGetNodeRwData(model, node);
                coord3d diff[1];

                diff[0].x = pos->x - rwdata->pos.x;
                diff[0].z = pos->z - rwdata->pos.z;

                rwdata->pos.x = pos->x;
                rwdata->pos.y = pos->y;
                rwdata->pos.z = pos->z;

                rwdata->unk24.x += diff[0].x; rwdata->unk24.z += diff[0].z;
                rwdata->unk34.x += diff[0].x; rwdata->unk34.z += diff[0].z;
                rwdata->unk40.x += diff[0].x; rwdata->unk40.z += diff[0].z;
                rwdata->unk4c.x += diff[0].x; rwdata->unk4c.z += diff[0].z;
            }
            break;
        case MODELNODE_OPCODE_GROUP:
            {
                ModelRoData_GroupRecord *rodata = &node->Data->Group;
                rodata->Origin.x = pos->x;
                rodata->Origin.y = pos->y;
                rodata->Origin.z = pos->z;
            }
            break;
        case MODELNODE_OPCODE_OP03:
            {
                ModelRoData_GroupRecord *rodata = &node->Data->Group;
                rodata->Origin.x = pos->x;
                rodata->Origin.y = pos->y;
                rodata->Origin.z = pos->z;
            }
            break;
        case MODELNODE_OPCODE_GROUPSIMPLE:
            {
                ModelRoData_GroupSimpleRecord *rodata = &node->Data->GroupSimple;
                rodata->Origin.x = pos->x;
                rodata->Origin.y = pos->y;
                rodata->Origin.z = pos->z;
            }
            break;
    }
}


void getsuboffset(Model *objinst, coord3d *offset) //#MATCH
{
    #if defined(LEFTOVERDEBUG )
    if (!objinst)
    {
        osSyncPrintf("getsuboffset: no objinst!");
        return_null();
    }

    if (!objinst->obj)
    {
        osSyncPrintf("getsuboffset: objinst has no object!");
        return_null();
    }
    #endif
    getpartoffset(objinst, objinst->obj->RootNode, offset);
}




void setsuboffset(Model *objinst, coord3d *offset) //#MATCH
{
    #if defined(LEFTOVERDEBUG )
    if (!objinst)
    {
        osSyncPrintf("setsuboffset: no objinst!");
        return_null();
    }
    if (!objinst->obj)
    {
        osSyncPrintf("setsuboffset: objinst has no object!");
        return_null();
    }
    #endif
    setpartoffset(objinst, objinst->obj->RootNode, offset);
}





/**
 * Address 0x7F06CC80.
 */
f32 getsubroty(Model *objinst)
{
    ModelNode *root;

    #if defined(LEFTOVERDEBUG)
    if(0)
    {
        // removed
    }

    if (objinst == NULL)
    {
        osSyncPrintf("getsubroty: no objinst!");
        return_null();
    }

    if(0)
    {
        // removed
    }

    if (objinst->obj == NULL)
    {
        osSyncPrintf("getsubroty: objinst has no object!");
        return_null();
    }

    if(0)
    {
        // removed
    }

    if (objinst->obj->RootNode == NULL)
    {
        osSyncPrintf("getsubroty: objinst has no root part!");
        return_null();
    }

    if(0)
    {
        // removed
    }
    #endif

    root = objinst->obj->RootNode;
    if ((root->Opcode & 0xFF) == MODELNODE_OPCODE_HEADER)
    {
        return ((struct modeldata_root *)modelGetNodeRwData(objinst, root))->subroty;
    }

    return 0.0f;
}


void setsubroty(Model *model, f32 angle)
{
    ModelNode* node;
#if defined(LEFTOVERDEBUG)
    if (!model)
    {
        osSyncPrintf("setsubroty: no objinst!");
        return_null();
    }

    if (!model->obj) //< needs to be v1 not a1
    {
        osSyncPrintf("setsubroty: objinst has no object!");
        return_null();
    }

    if (!model->obj->RootNode)
    {
        osSyncPrintf("setsubroty: objinst has no root part!");
        return_null();
    }
#endif
    node = model->obj->RootNode;
    if ((node->Opcode & 0xff) == MODELNODE_OPCODE_HEADER)
    {
        ModelRwData_HeaderRecord *rwdata = modelGetNodeRwData(model, node);
        f32 diff = angle - rwdata->unk14;

        if (diff < 0) { diff += M_TAU_F; }

        rwdata->unk30 += diff;

        if (rwdata->unk30 >= M_TAU_F) { rwdata->unk30 -= M_TAU_F; }

        rwdata->unk20 += diff;

        if (rwdata->unk20 >= M_TAU_F) { rwdata->unk20 -= M_TAU_F; }

        rwdata->unk14 = angle;
    }
}


void modelSetScale(Model *objinst, f32 scale)
{
    objinst->scale = scale;
}


/**
 * Address: 7F06CE84
 * 
 * Scales only the translation component of the root node of an animation.
 * For example, the animation for the plane flight in Runway's outro doesn't
 * actually move the plane very far. This function is used to scale up the translation
 * ~10x to allow it to fly near the camera.
 */
void modelSetAnimTranslationScale(Model* model, f32 scale)
{
    model->anim_translation_scale = scale;
}


f32 getjointsize(Model *model, ModelNode *node)
{
    Model     *temp_a2;
    ModelNode *temp_a1;
    s32        temp_t7;

#if defined(LEFTOVERDEBUG)
    if (!model)
    {
        osSyncPrintf("getjointsize: no objinst!\n");
        return_null();
    }
#endif

    if (node)
    {
        do
        {
            switch (node->Opcode & 0xFF)
            {
                case MODELNODE_OPCODE_HEADER:
                {
                    ModelRoData_HeaderRecord *rodata = &node->Data->Header;
                    return rodata->GroupsAsF32 * model->scale;
                }
                case MODELNODE_OPCODE_GROUP:
                {
                    ModelRoData_GroupRecord *rodata = &node->Data->Group;
                    return rodata->BoundingVolumeRadius * model->scale;
                }
                case MODELNODE_OPCODE_OP03:
                {
                    ModelRoData_GroupRecord *rodata = &node->Data->Group;
                    return rodata->BoundingVolumeRadius * model->scale;
                }
                case MODELNODE_OPCODE_GROUPSIMPLE:
                {
                    ModelRoData_GroupSimpleRecord *rodata = &node->Data->GroupSimple;
                    return rodata->BoundingVolumeRadius * model->scale;
                }
                case MODELNODE_OPCODE_OP11:
                {
                    ModelRoData_Op11Record *rodata = &node->Data->Op11;
                    return rodata->BoundingVolumeRadius * model->scale;
                }
                case MODELNODE_OPCODE_GUNFIRE:
                {
                    ModelRoData_GunfireRecord *rodata = &node->Data->Gunfire;
                    return rodata->Scale * model->scale;
                }
                case MODELNODE_OPCODE_SHADOW:
                {
                    ModelRoData_ShadowRecord *rodata = &node->Data->Shadow;
                    return rodata->Scale * model->scale;
                }
                case MODELNODE_OPCODE_OP14:
                {
                    ModelRoData_Op14Record *rodata = &node->Data->Op14;
                    return rodata->Scale * model->scale;
                }
                case MODELNODE_OPCODE_INTERLINK:
                {
                    ModelRoData_InterlinkageRecord *rodata = &node->Data->Interlinkage;
                    return rodata->Scale * model->scale;
                }
                case MODELNODE_OPCODE_OP16:
                {
                    ModelNode_Op16Record *rodata = &node->Data->Op16;
                    return rodata->Scale * model->scale;
                }
                default:
                    node = node->Parent;
            }
        } while (node);
    }

    return 0.0f;
}


/**
 * Address 0x7F06D00C.
 * PD: model0001af80
*/
f32 getinstsize(Model *arg0)
{
    #if defined(LEFTOVERDEBUG)
    if (arg0 == NULL)
    {
        osSyncPrintf("getinstsize: no objinst!\n");
        return_null();
    }

    if (arg0->obj == NULL)
    {
        osSyncPrintf("getinstsize: no objdesc!\n");
        return_null();
    }
    #endif

    return arg0->obj->BoundingVolumeRadius * arg0->scale;
}



// PD: model0001af98
void interpolate3dVectors(vec3d *v, vec3d *w, float frac)
{
    v->x += (w->x - v->x) * frac;
    v->y += (w->y - v->y) * frac;
    v->z += (w->z - v->z) * frac;
  return;
}


// PD: model0001afe8
f32 sub_GAME_7F06D0CC(f32 arg0, f32 angle, f32 mult)
{
    f32 value = angle - arg0;

    if (angle < arg0)
    {
        value += M_TAU_F;
    }

    if (value < M_PI_F)
    {
        arg0 += value * mult;

        if (arg0 >= M_TAU_F)
        {
            arg0 -= M_TAU_F;
        }
    }
    else
    {
        arg0 -= (M_TAU_F - value) * mult;

        if (arg0 < 0)
        {
            arg0 += M_TAU_F;
        }
    }

    return arg0;
}


// PD: model0001b07c
void sub_GAME_7F06D160(coord3d *arg0, coord3d *arg1, f32 mult)
{
    arg0->x = sub_GAME_7F06D0CC(arg0->x, arg1->x, mult);
    arg0->y = sub_GAME_7F06D0CC(arg0->y, arg1->y, mult);
    arg0->z = sub_GAME_7F06D0CC(arg0->z, arg1->z, mult);
}


/**
 * Address: 7F06D1CC
 */
u16 modelAnimReadRootMotionValue(ModelAnimation *anim, s32 fieldIndex, s32 extraBitOffset)
{
    u32 result;
    u32 new_var2;
    u32 oldResult;
    struct ModelAnimBitField *desc;
    u8 *byteptr;
    u32 totalBitOffset;
    u32 byteIndex;
    u32 mask;
    u8 bitsRemaining;
    u8 bitsThisRead;

    result = 0;
    desc = anim->bitDescriptors + fieldIndex;
    bitsRemaining = desc->bitCount;

    if (bitsRemaining > 0)
    {
        totalBitOffset = extraBitOffset + desc->bitOffset;
        byteIndex = totalBitOffset >> 3;
        totalBitOffset &= 7;
        byteptr = anim->bitStream + byteIndex;
        bitsThisRead = 8 - totalBitOffset;

        if (bitsRemaining >= bitsThisRead)
        {
            do
            {
                mask = (1 << bitsThisRead) - 1;
                bitsRemaining -= bitsThisRead;
                result |= ((*byteptr) & mask) << bitsRemaining;
                result &= 0xffff;
                byteptr++;
                bitsThisRead = 8;
            }
            while (bitsRemaining >= 8);
        }

        if (bitsRemaining > 0)
        {
            result |= ((*byteptr) >> (bitsThisRead - bitsRemaining)) & ((1 << bitsRemaining) - 1);
            result &= 0xffff;
        }

        bitsRemaining = desc->bitCount;

        if (bitsRemaining < 16)
        {
            oldResult = result;
            mask = 1 << (bitsRemaining - 1);

            if (result & mask)
            {
                result = ((new_var2 = oldResult) | (((1 << (16 - bitsRemaining)) - 1) << bitsRemaining)) & 0xffff;
            }
        }
    }

    result = desc->valueOffset + ((0, result));
    return result;
}
#include "modelos/parte_02_sub_GAME_7F06D2E4.inc.c"
#include "modelos/parte_03_modelUpdateReorderRelations.inc.c"
#include "modelos/parte_04_modelSetAnimFrame2WithChrStuff.inc.c"
#include "modelos/parte_05_modelApplyRenderModeType4.inc.c"
#include "modelos/parte_06_dogfnegx.inc.c"
#include "modelos/parte_07_modelPromoteNodeOffsetsToPointers.inc.c"
