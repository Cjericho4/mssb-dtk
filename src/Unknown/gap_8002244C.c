#include "Unknown/gap_8002244C.h"
#include "Dolphin/gx.h"

OSThread* GXGetCurrentGXThread(void);
extern const char lbl_803CC580[6];
extern const char lbl_800E6720[];
/* Partial view of hugeAnimStruct (other views: UnknownHeaders.h, gap_8001196C.h); reconcile with them. */
typedef struct Gap8002244CHugeAnim {
    u8 _pad0[0x60];
    struct HugeAnimEntry68* actorEntries;
} Gap8002244CHugeAnim;
extern Gap8002244CHugeAnim g_hugeAnimStruct;

/* inline copy of fn_80022CB4 (defined later in this unit, so -inline auto cannot pick it up) */
static inline BOOL queueLoadInline(Gap8002244CDiskDesc* desc, void* dest, s32 mode, void* aramAddr,
                                   Gap8002244CLoadCallback callback, s32 param) {
    Gap8002244CRecord* rec;
    s8 next = (lbl_803716B8.flag1C8 + 1) % LOAD_QUEUE_SIZE;
    if (next == lbl_803716B8.flag1C9 || (dest == NULL && callback == NULL)) {
        return FALSE;
    }
    lbl_803716B8.pending1CA = 1;
    rec = &lbl_803716B8.recs[lbl_803716B8.flag1C8];
    rec->desc = desc;
    rec->dest = dest;
    rec->mode = mode;
    rec->aramAddr = aramAddr;
    rec->callback = callback;
    rec->param = param;
    lbl_803716B8.flag1C8 = next;
    return TRUE;
}

// .text:0x8002244C size:0x100
void fn_8002244C(s32 arg0, Gap8002244CLoadBlock* block, s32 packedID) {
    s32 charID = packedID >> 16;
    u16 itemID = packedID;
    s32 sizeIdx = MASTER_DESC_SUBITEM_BASE + charID;
    Gap8002244CDiskDesc* sizeDesc = &lbl_800EFD38[sizeIdx];
    u32 size = ((sizeDesc->sizeFlags & 0x0FFFFFFF) + 0x1F) & ~0x1F;

    block->size = size;
    block = (Gap8002244CLoadBlock*)(size + (u32)block);
    queueLoadInline(&lbl_800EFD38[MASTER_DESC_SUBITEM_BASE + itemID], block, 3, lbl_803716B8.subItemAramAddrs[itemID],
                    fn_80022620, 0);
}

// .text:0x8002254C size:0xD4
/* A loaded body begins with its aligned byte size; queue the paired texture overlay after it. */
void fn_8002254C(s32 desc, void* bodyBuffer, s32 masterIndex) {
    u32 bodySize = *(u32*)bodyBuffer;
    u8* overlayDest = (u8*)bodyBuffer + bodySize;
    queueLoadInline(&lbl_800EFD38[masterIndex], overlayDest, 3,
                    lbl_803716B8.bodyAramAddrs[masterIndex], fn_80022620, 0);
}

// .text:0x80022620 size:0x14
void fn_80022620(s32 arg0, Gap8002244CLoadBlock* block, s32 packedID) {
    lbl_803716B8.unk1E8 = 0;
}

/* Conflicting views: gap_8001196C.h / gap_8001E460.h declare ARAMTransfer with their own descriptor types. */
extern void* ARAMTransfer(Gap8002244CDiskDesc* desc, void* dest, s32 mode, void* aramAddr);

// .text:0x80022634 size:0x16C
/* Advance the load queue: finish the active transfer (its callback), start the next queued one, or go idle. */
void fn_80022634(void) {
    s32 done;
    Gap8002244CRecord* rec;

    if (!lbl_803716B8.pending1CA) {
        done = TRUE;
    } else if (lbl_803C6CF8.complete != 1) {
        done = FALSE;
    } else {
        if (lbl_803716B8.active.callback != NULL) {
            lbl_803716B8.active.callback((s32)lbl_803716B8.active.desc,
                                            (Gap8002244CLoadBlock*)lbl_803716B8.active.dest,
                                            lbl_803716B8.active.param);
        }
        if (lbl_803716B8.flag1C9 != lbl_803716B8.flag1C8) {
            rec = &lbl_803716B8.recs[lbl_803716B8.flag1C9];
            rec->dest = ARAMTransfer(rec->desc, rec->dest, rec->mode, rec->aramAddr);
            lbl_803716B8.active = *rec;
            lbl_803716B8.flag1C9 = (lbl_803716B8.flag1C9 + 1) % LOAD_QUEUE_SIZE;
            goto queued;
        } else {
            lbl_803716B8.active.callback = NULL;
            lbl_803716B8.pending1CA = 0;
            done = TRUE;
            goto finished;
        }
queued:
        done = FALSE;
    }
finished:
    if (done && lbl_803716B8.unk1E8 == 0) {
        fn_800B0A14_removeQueue();
    }
}

// .text:0x800227A0 size:0x44
void fn_800227A0(void) {
    u8 flags = lbl_803716B8.flags;
    lbl_803716B8.unk1E9 = 0;
    lbl_803716B8.flags = flags | 1;
    lbl_803716B8.flags |= 2;
    lbl_803716B8.flags |= 4;
    lbl_803716B8.flags |= 8;
}

// .text:0x800227E4 size:0x1E8
// Reserves the model ARAM blob, partitions its address tables, and queues the boot-time transfer.
void fn_800227E4(void) {
    /* FAKEMATCH: local order assigns cursor/tier to r30/r31 and item to r12. */
    s32 descriptorIndex;
    s32 item;
    s32 tier;
    void** cursor;

    lbl_803716B8.modelAramBase = fn_800A6418(MODEL_ARAM_BLOB_SIZE);
    lbl_803716B8.unk1E9 = 1;
    cursor = lbl_8017E320;
    descriptorIndex = 0;
    for (tier = 0; tier < MODEL_ARAM_TIERS; tier++) {
        lbl_803716B8.tierAramAddrs[tier] = cursor;
        cursor += lbl_803CB7E0[tier];
        for (item = 0; item < lbl_803CB7E0[tier];) {
            lbl_803716B8.tierAramAddrs[tier][item] = (void*)(lbl_803716B8.modelAramBase + lbl_800EFD38[descriptorIndex].discOffset);
            /* FAKEMATCH: increment the item before the descriptor to preserve retail scheduling. */
            item++;
            descriptorIndex++;
        }
    }
    /* This callback ignores the queue's descriptor, destination and parameter arguments. */
    queueLoadInline(lbl_800F1D68, (void*)lbl_803716B8.modelAramBase, 2, NULL,
                    (Gap8002244CLoadCallback)fn_800227A0, 0);
}

// .text:0x800229CC size:0x58
void fn_800229CC(void) {
    if (lbl_803716B8.pending != 0) {
        fn_800A7568();
    } else if (lbl_803716B8.current != 0) {
        lbl_803716B8.current = 0;
    } else {
        return;
    }
    fn_800A6304();
}

// .text:0x80022A24 size:0xF0
// Starts loading stadium file `part` (0..2) of `stadium` into the stadium buffer (reused if one
// is kept, else 971,840 bytes are allocated) and queues fn_80022B14 to finish it. Returns FALSE
// while the loader is busy.
BOOL fn_80022A24(s32 stadium, s32 part) {
    if (lbl_803716B8.pending != 0) {
        fn_800A7568();
    } else {
        if (lbl_803C6CF8.complete != 1) {
            return FALSE;
        }
        if (lbl_803716B8.current != 0) {
            lbl_803716B8.pending = lbl_803716B8.current;
        } else {
            lbl_803716B8.pending = (u32)fn_800A6354(0xED440);
        }
    }
    lbl_803716B8.current = 0;
    ARAMTransfer(&lbl_800EFBE8[stadium * 3 + part], (void*)lbl_803716B8.pending, 2, NULL);
    fn_800B0A5C_insertQueue(fn_80022B14, (u16)(lbl_803CC1B8->priority + 1));
    return TRUE;
}

// .text:0x80022B14 size:0x54
void fn_80022B14(void) {
    s32 complete = lbl_803C6CF8.complete;
    if (complete == 1) {
        if (lbl_803716B8.pending != 0) {
            lbl_803716B8.current = lbl_803716B8.pending;
            lbl_803716B8.pending = 0;
        }
        fn_800B0A14_removeQueue();
    }
}

// .text:0x80022B68 size:0x14C
// Advances the load queue like fn_80022634 (which has this inlined): TRUE when the queue is
// idle, FALSE while a transfer is running or was just started.
BOOL fn_80022B68(void) {
    Gap8002244CRecord* rec;

    if (!lbl_803716B8.pending1CA) {
        return TRUE;
    }
    if (lbl_803C6CF8.complete != 1) {
        return FALSE;
    }
    if (lbl_803716B8.active.callback != NULL) {
        lbl_803716B8.active.callback((s32)lbl_803716B8.active.desc, (Gap8002244CLoadBlock*)lbl_803716B8.active.dest,
                                     lbl_803716B8.active.param);
    }
    if (lbl_803716B8.flag1C9 != lbl_803716B8.flag1C8) {
        rec = &lbl_803716B8.recs[lbl_803716B8.flag1C9];
        rec->dest = ARAMTransfer(rec->desc, rec->dest, rec->mode, rec->aramAddr);
        lbl_803716B8.active = *rec;
        lbl_803716B8.flag1C9 = (lbl_803716B8.flag1C9 + 1) % LOAD_QUEUE_SIZE;
    } else {
        lbl_803716B8.active.callback = NULL;
        lbl_803716B8.pending1CA = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80022CB4 size:0xA4
BOOL fn_80022CB4(Gap8002244CDiskDesc* desc, void* dest, s32 mode, void* aramAddr, Gap8002244CLoadCallback callback,
                 s32 param) {
    Gap8002244CRecord* rec;
    s8 next = (lbl_803716B8.flag1C8 + 1) % LOAD_QUEUE_SIZE;
    if (next == lbl_803716B8.flag1C9 || (dest == NULL && callback == NULL)) {
        return FALSE;
    }
    lbl_803716B8.pending1CA = 1;
    rec = &lbl_803716B8.recs[lbl_803716B8.flag1C8];
    rec->desc = desc;
    rec->dest = dest;
    rec->mode = mode;
    rec->aramAddr = aramAddr;
    rec->callback = callback;
    rec->param = param;
    lbl_803716B8.flag1C8 = next;
    return TRUE;
}

// .text:0x80022D58 size:0x54
void fn_80022D58(void) {
    lbl_803716B8.flag1C8 = lbl_803716B8.flag1C9 = 0;
    memset(lbl_803716B8.header, 0, 0x18);
    memset(lbl_803716B8.records, 0, 0x1B0);
}

#pragma dont_inline on
// .text:0x80022DAC size:0x2CC
// Builds runtime bones for `layout` and its siblings (recursing into children) in traversal order:
// each takes bones[*numBones], copies the rest-pose control / IDs, gets a display object and an
// ANIMPipe carved from `cursor` (speed 1, forward, looping) and identity matrices. Returns the cursor.
ActMemBlock* f_InitBone(ActBone* parent, ActBoneLayout* layout, GameActor* actor, u16* numBones, ActBone* bones,
                        ActMemBlock* cursor) {
    ActBone* bone;
    ActGeoPalette* pal;
    ActMemBlock* volatile next; /* FAKEMATCH: cursor copy written to the stack, never read back */
    ActMemBlock* result;
    ActDOLayout* geo;
    u16 geoFileID;

    while (layout != NULL) {
        bone = &bones[*numBones];
        bone->branch.Children = NULL;
        DSInsertBranchBelow(&actor->hierarchy, (Ptr)parent, (Ptr)bone);
        actor->boneArray[*numBones] = bone;
        bone->boneID = layout->boneID;
        bone->inheritanceFlag = layout->inheritanceFlag;
        bone->drawingPriority = layout->drawingPriority;
        bone->orientationCtrl.control.type = 0;
        if (layout->orientationCtrl != NULL) {
            bone->orientationCtrl = *layout->orientationCtrl;
        }
        bone->dispObj = NULL;
        geoFileID = layout->geoFileID;
        if (geoFileID != 0xFFFF) {
            pal = actor->pal;
            next = cursor;
            if (geoFileID >= pal->numDescriptors) {
                OSReport("Display object id %d is greater than number of objects %d", geoFileID, pal->numDescriptors);
                bone->dispObj = NULL;
                result = cursor;
            } else {
                geo = pal->descriptorArray[geoFileID].layout;
                next = cursor + 4;
                bone->dispObj = (ActDisplayObj*)cursor;
                result = fn_80023078(bone->dispObj, geo, cursor + 4);
                next = result;
            }
            cursor = result;
        }
        bone->unk18 = bone->dispObj;
        bone->animPipe = NULL;
        bone->animationCtrl.control.type = 0;
        bone->blendFromCtrl.control.type = 0;
        bone->animPipe = (ANIMPipe*)cursor;
        cursor += 1;
        bone->animPipe->time = 0.0f;
        bone->animPipe->previousTime = 0.0f;
        bone->animPipe->speed = 1.0f;
        bone->animPipe->currentTrack = NULL;
        bone->animPipe->control = NULL;
        bone->animPipe->replaceHierarchyCtrl = 0;
        bone->animPipe->forward = 1;
        bone->animPipe->loop = 1;
        bone->animPipe->keyIndex = 0;
        bone->animFlags = 1;
        bone->holdTranslation = 0;
        bone->unk137 = 0;
        bone->forwardMtx = actor->forwardMtxArray[*numBones];
        PSMTXIdentity(bone->forwardMtx);
        if (actor->skinObject != NULL) {
            bone->skinMtx = actor->skinMtxArray[*numBones];
            PSMTXIdentity(bone->skinMtx);
            bone->orientationInvMtx = actor->orientationInvMtxArray[*numBones];
            PSMTXIdentity(bone->orientationInvMtx);
            if (actor->skinObject->lightingData != NULL) {
                bone->skinInvTransposeMtx = actor->skinInvTransposeMtxArray[*numBones];
                PSMTXIdentity(bone->skinInvTransposeMtx);
            } else {
                bone->skinInvTransposeMtx = NULL;
            }
        } else {
            bone->skinMtx = NULL;
            bone->orientationInvMtx = NULL;
            bone->skinInvTransposeMtx = NULL;
        }
        (*numBones)++;
        if (layout->children != NULL) {
            cursor = f_InitBone(bone, layout->children, actor, numBones, bones, cursor);
        }
        layout = layout->next;
    }
    return cursor;
}
#pragma dont_inline off

#pragma dont_inline on
// .text:0x80023078 size:0x268
typedef struct { u32 words[2]; } Gap8002244CColorHeader;
typedef struct { u32 words[3]; } Gap8002244CGeometryHeader;
typedef struct { u32 words[4]; } Gap8002244CTexHeader;
typedef struct { u8 _pad0[0x1C]; u32 params[6]; } Gap8002244CLayoutExtras;
typedef struct {
    u8 _pad0[0x16];
    u8 enabled;
    u8 _pad17;
    Mtx matrix;
    u8 _pad48[0x54 - 0x48];
    u32 params[6];
} Gap8002244CDisplayExtras;

/* Build a display object's editable arrays inside the actor's 32-byte-aligned arena. */
ActMemBlock* fn_80023078(ActDisplayObj* obj, ActDOLayout* layout, ActMemBlock* arena) {
    /* FAKEMATCH: retain the addressable arena cursor used by the inlined array builders. */
    ActMemBlock* cursor;
    ActMemBlock* volatile* current = &cursor;
    u16 i;
    Gap8002244CDisplayExtras* output = (Gap8002244CDisplayExtras*)obj;
    Gap8002244CLayoutExtras* input = (Gap8002244CLayoutExtras*)layout;

    *current = arena;
    if (layout->positionData != NULL) {
        obj->positionData = (ActPositionData*)arena;
        *current = arena + 1;
        *obj->positionData = *layout->positionData;
    } else obj->positionData = NULL;
    if (layout->colorData) {
        obj->colorData = (u32)(*current)++;
        *(Gap8002244CColorHeader*)obj->colorData = *(Gap8002244CColorHeader*)layout->colorData;
    } else obj->colorData = 0;
    if (layout->textureData && layout->numTextureChannels) {
        ActMemBlock* textures = *current;
        u32 count;
        obj->textureData = (u32)textures;
        count = layout->numTextureChannels;
        obj->numTextureChannels = count;
        *current = (ActMemBlock*)((u8*)textures + ((count * 0x10 + 31) & ~31));
        for (i = 0; i < layout->numTextureChannels; ++i)
            ((Gap8002244CTexHeader*)obj->textureData)[i] = ((Gap8002244CTexHeader*)layout->textureData)[i];
    } else {
        obj->textureData = 0;
        obj->numTextureChannels = 0;
    }
    if (layout->lightingData != NULL) {
        obj->lightingData = (ActLightingData*)(*current)++;
        *(Gap8002244CGeometryHeader*)obj->lightingData = *(Gap8002244CGeometryHeader*)layout->lightingData;
    } else obj->lightingData = NULL;
    if (layout->displayData) {
        obj->displayData = (u32)(*current)++;
        *(Gap8002244CGeometryHeader*)obj->displayData = *(Gap8002244CGeometryHeader*)layout->displayData;
    } else obj->displayData = 0;
    output->enabled = 1;
    PSMTXIdentity(output->matrix);
    obj->shaderFunc = 0;
    obj->shaderData = 0;
    obj->pad8 = layout->pad8;
    memcpy(&output->params[1], &input->params[1], 4);
    memcpy(&output->params[0], &input->params[0], 4);
    memcpy(&output->params[3], &input->params[3], 4);
    memcpy(&output->params[2], &input->params[2], 4);
    memcpy(&output->params[5], &input->params[5], 4);
    memcpy(&output->params[4], &input->params[4], 4);
    return cursor;
}
#pragma dont_inline off

#pragma dont_inline on
/* f_InitActorWithLayout -- build a GameActor (charPipeline ACTActor + game fields) from a loaded
 * actor layout inside a 32-byte-granular memory block (Ghidra: objinit.c::InitActorWithLayout).
 *
 * layout: relocated ActLayout of the character .gpc (totalBones 0x06, hierarchyRoot 0x0C,
 * geoPalettePtr 0x10, skinFileID 0x14); mem: ActMemBlock cursor the actor is carved from
 * (lbl_8017EBB0[slot], see fn_8002399C).  Returns the actor.
 * Memory layout carved from mem: [optional skin ActDisplayObj (4 blocks) via fn_80023078]
 * GameActor (0xA0) | boneArray (totalBones*4, 32-aligned) | forwardMtxArray (totalBones*0x30) |
 * [skinMtxArray | orientationInvMtxArray | skinInvTransposeMtxArray (the last only when the skin
 * has lighting data), each totalBones*0x30] | per-bone data (totalBones*0x140) | bones (f_InitBone).
 * Skin lookup: layout->geoPalettePtr->descriptorArray[skinFileID] -- when skinFileID >=
 * numDescriptors it OSReports "Display object id %d is greater than number of objects %d" and then
 * dereferences the NULL skin at 0x800233A0 (the crash a wrong skeleton/palette pairing produces).
 * The descriptor whose position data has compCount == 6 provides the skinned position/normal
 * arrays (same rule as LoadGeoPalette).  Also: DSInitTree/DSInitList, worldControl.type = 0,
 * f_InitBone over the hierarchy (bone count must equal totalBones or OSPanic),
 * BuildBoneSkinOrientationMatrix, ACTSort, and the game fields 0x80..0x99 reset (unk8C = 1.0f).
 * Chain position: fn_80017814 -> fn_8002399C -> here; the actor is what the per-character
 * animation/bone code manipulates afterwards.
 * Variant hook: none (purely structural); a texture-only skin never reaches this function.
 * Match status: NOT matched -- 12 lines in the actor-header block: retail computes `act + 1` from
 * the act register (r30) while storing through mem (r24) and sums the sizes left to right; every
 * cast/copy form tried propagates act to mem. Frame (0x110), the skin block and the rest match;
 * semantics identical. */
// .text:0x800232E0 size:0x32C
GameActor* f_InitActorWithLayout(ActLayout* layout, ActMemBlock* mem) {
    GameActor* act;
    u32 boneArraySize;
    u32 mtxArraySize;
    u32 skinMtxSize;
    u32 skinInvSize;
    u32 orientInvSize;
    u16 numBones;
    ActMemBlock* volatile next; /* FAKEMATCH: cursor copy written to the stack, never read back */
    Mtx identity;
    GameActor volatile stackActor; /* FAKEMATCH: only its skinObject slot is used; it reproduces the retail frame */
    ActMemBlock* result;
    ActBone* bones;
    u32 boneDataSize;
    u32 i;
    u32 tmp;
    ActGeoDescriptor* desc;
    ActPositionData* pos;
    u32 base;
    u32 normalDelta;
    ActGeoPalette* pal;

    numBones = 0;
    skinMtxSize = 0;
    skinInvSize = 0;
    orientInvSize = 0;
    boneArraySize = (layout->totalBones * 4 + 0x1F) & ~0x1F;
    mtxArraySize = (layout->totalBones * 0x30 + 0x1F) & ~0x1F;
    if (layout->skinFileID != 0xFFFF) {
        pal = layout->geoPalettePtr;
        next = mem;
        if (layout->skinFileID >= pal->numDescriptors) {
            OSReport("Display object id %d is greater than number of objects %d", layout->skinFileID, pal->numDescriptors);
            stackActor.skinObject = NULL;
            result = mem;
        } else {
            stackActor.skinObject = (ActDisplayObj*)mem;
            next = mem + 4;
            result = fn_80023078((ActDisplayObj*)mem, pal->descriptorArray[layout->skinFileID].layout, mem + 4);
            next = result;
        }
        mem = result;
        tmp = (layout->totalBones * 0x30 + 0x1F) & ~0x1F;
        skinMtxSize = tmp;
        skinInvSize = tmp;
        if (stackActor.skinObject->lightingData != NULL) {
            orientInvSize = tmp;
        }
    }
    act = (GameActor*)mem;
    boneDataSize = (layout->totalBones * 0x140 + 0x1F) & ~0x1F;
    act->boneArray = (ActBone**)(act + 1);
    act->forwardMtxArray = (Mtx*)((u32)act->boneArray + boneArraySize);
    act->skinObject = stackActor.skinObject;
    act->skHeader = 0;
    mem = (ActMemBlock*)((u32)mem + ((boneArraySize + mtxArraySize + skinMtxSize + skinInvSize + orientInvSize +
                             boneDataSize + 0xBF) & ~0x1F));
    PSMTXIdentity(identity);
    act->actorID = layout->actorID;
    act->layout = layout;
    act->totalBones = layout->totalBones;
    DSInitTree(&act->hierarchy, NULL, (DSBranchPtr)4);
    DSInitList(&act->drawPriorityList, NULL, (DSLinkPtr)0xFC);
    act->pal = NULL;
    if (layout->geoPalettePtr != NULL) {
        act->pal = layout->geoPalettePtr;
    }
    if (layout->skinFileID != 0xFFFF) {
        DOSetWorldMatrix(act->skinObject, identity);
        act->skinMtxArray = (Mtx*)((u32)act->forwardMtxArray + mtxArraySize);
        act->orientationInvMtxArray = (Mtx*)((u32)act->skinMtxArray + skinMtxSize);
        normalDelta = act->skinObject->lightingData->normalArray - act->skinObject->positionData->positionArray;
        pal = layout->geoPalettePtr;
        desc = pal->descriptorArray;
        for (i = 0; i < pal->numDescriptors; i++) {
            pos = desc[i].layout->positionData;
            if (pos->compCount == 6) {
                base = pos->positionArray;
                act->skinObject->positionData->positionArray = base;
                act->skinObject->lightingData->normalArray = base + normalDelta;
                break;
            }
        }
        if (act->skinObject->lightingData != NULL) {
            act->skinInvTransposeMtxArray = (Mtx*)((u32)act->orientationInvMtxArray + skinInvSize);
        } else {
            act->skinInvTransposeMtxArray = NULL;
        }
    } else {
        act->skinObject = NULL;
        act->skinMtxArray = NULL;
        act->orientationInvMtxArray = NULL;
        act->skinInvTransposeMtxArray = NULL;
    }
    bones = (ActBone*)((u32)act->forwardMtxArray + mtxArraySize + skinMtxSize + skinInvSize + orientInvSize);
    act->worldControl.control.type = 0;
    if (layout->hierarchyRoot != NULL) {
        f_InitBone(NULL, layout->hierarchyRoot, act, &numBones, bones, mem);
    }
    if (numBones != act->totalBones) {
        OSPanic("objinit.c", 0x209, "Incorrect number of bones in actor");
    }
    if (act->skinObject != NULL) {
        BuildBoneSkinOrientationMatrix((ActBone*)act->hierarchy.Root, identity);
    }
    ACTSort(act);
    act->unk80 = 0;
    act->unk82 = 0;
    act->unk84 = 0;
    act->boneRemap = NULL;
    act->unk8C = 1.0f;
    act->unk90 = 0.0f;
    act->unk99 = 0;
    act->unk98 = 0;
    act->remapCallback = NULL;
    return act;
}
#pragma dont_inline off

// .text:0x8002360C size:0x2D4
/* Build the inverse bind pose for each bone in this sibling chain and its children. */
void BuildBoneSkinOrientationMatrix(ActBone* bone, Mtx parent) {
    Mtx local;
    Mtx world;

    for (; bone != NULL; bone = (ActBone*)bone->branch.Next) {
        if (bone->inheritanceFlag == 1) {
            CTRLBuildMatrix(&bone->orientationCtrl.control, local);
            PSMTXConcat(parent, local, world);
            PSMTXInverse(world, bone->orientationInvMtx);
        } else {
            CTRLBuildInverseMatrix(&bone->orientationCtrl.control, bone->orientationInvMtx);
        }
        if (bone->branch.Children != NULL) {
            BuildBoneSkinOrientationMatrix((ActBone*)bone->branch.Children, world);
        }
    }
}

// .text:0x800238E0 size:0xBC
/* Create the sub-item actor in its dedicated model pool and clear its render-slot state. */
void fn_800238E0(Gap8002244CSubItemTable* table, u16 index, u16 actorID, ActLayout* layout) {
    Gap8002244CSubItemTable* record;
    GameActor* actor;
    memset((u8*)lbl_8017EB40[index], 0, lbl_803CBC58);
    layout->actorID = actorID;
    actor = f_InitActorWithLayout(layout, (ActMemBlock*)lbl_8017EB40[index]);
    record = (Gap8002244CSubItemTable*)&((Gap8002244CActorSlot*)table)[index];
    record->slots[0].actor = actor;
    record->slots[0].unkE = 0;
    record->slots[0].unk54 = 1.0f;
    record->slots[0].unk64 = 0;
    record->slots[0].unk66 = 0;
    record->slots[0].unk68 = 0;
    record->slots[0].unk6D = 0;
    record->slots[0].unk70 = 0;
    record->slots[0].unk74 = 0;
    record->slots[0].unk78 = 0;
    record->slots[0].unk7C = 0;
    record->slots[0].unk80 = 0;
    record->slots[0].unk84 = 0;
    record->slots[0].unk88 = 0;
    record->slots[0].unk8C = 0;
    record->slots[0].actorID = actorID;
    record->slots[0].unk6C = 1;
    record->slots[0].unk8 = 0;
}

// .text:0x8002399C size:0x108
void fn_8002399C(Gap8002244CActorSlot* slot, u16 slotIdx, u16 actorID, ActLayout* layout, struct Gap8002244CSlotAux* aux,
                 s32 skHeader) {
    memset((u8*)lbl_8017EBB0[slotIdx], 0, lbl_803CBC5C);
    layout->actorID = actorID;
    slot->actor = f_InitActorWithLayout(layout, lbl_8017EBB0[slotIdx]);
    fn_800B4724(slot->actor, skHeader);
    slot->unkE = 0;
    slot->unk54 = 1.0f;
    slot->unk64 = 0;
    slot->unk66 = 0;
    slot->unk68 = 0;
    slot->unk6D = 0;
    slot->unk70 = 0;
    slot->unk74 = 0;
    slot->unk78 = 0;
    slot->unk7C = 0;
    slot->unk80 = 0;
    slot->unk84 = 0;
    slot->unk88 = 0;
    slot->unk8C = 0;
    slot->actorID = actorID;
    slot->unk6C = 1;
    if (aux != NULL) {
        slot->aux = aux;
        slot->unk58 = 1;
        slot->unk5A = 1;
        slot->unk59 = 1;
        slot->unk60 = 0.0f;
        if (slot->actor != NULL) {
            slot->actor->unk99 = 0;
        }
    }
    slot->unk8 = 0;
}

// .text:0x80023AA4 size:0x60
void fn_80023AA4(void) {
    u32 i;
    lbl_8017EB40[0] = _OSAllocFromHeap(32, 28 * sizeof(Gap8002244CActor));
    i = 1;
    do {
        lbl_8017EB40[i] = lbl_8017EB40[i - 1] + 1;
    } while (++i < 28);
    ActorObjectInitTable(28);
}

// .text:0x80023B04 size:0x8C
/* Carve `count` actor memory blocks from one allocation and create the 13-entry animation table. */
void fn_80023B04(s32 count) {
    s32 i;
    lbl_8017EBB0[0] = _OSAllocFromHeap(32, count * ACTOR_MEM_BLOCK_SIZE);
    i = 1;
    do {
        lbl_8017EBB0[i] = (ActMemBlock*)((u8*)lbl_8017EBB0[i - 1] + ACTOR_MEM_BLOCK_SIZE); /* do-while: assumes count >= 2 */
    } while (++i < count);
    lbl_803CBC5C = ACTOR_MEM_BLOCK_SIZE;
    g_hugeAnimStruct.actorEntries = ActorObjectInitTable(13);
}

// .text:0x80023B90 size:0x164
// Builds a light from its description: the position is `distance` along Y turned by the yaw
// (about Y, plus half a turn) and pitch (about X) angles; the colour is copied. The first
// concatenation reads `matrix` before it is set, as in the original; its result is overwritten.
void fn_80023B90(Gap8002244CLightSpec* spec, Gap8002244CLight* light) {
    Mtx matrix;
    Mtx rotation;
    Vec xAxis = { 1.0f, 0.0f, 0.0f };
    Vec position = { 0.0f, 1.0f, 0.0f };

    PSMTXRotAxisRad(rotation, &xAxis, 3.1415925f * spec->pitch / 2048.0f);
    PSMTXConcat(matrix, rotation, matrix);
    PSMTXRotAxisRad(matrix, &position, 3.1415925f * (spec->yaw + 0x800) / 2048.0f);
    PSMTXConcat(matrix, rotation, matrix);
    position.y = spec->distance;
    PSMTXMultVec(matrix, &position, &position);
    light->position.x = position.x;
    light->position.y = position.y;
    light->position.z = position.z;
    light->r = spec->r;
    light->g = spec->g;
    light->b = spec->b;
}

// .text:0x80023CF4 size:0x48
void fn_80023CF4(BOOL enabled) {
    if (enabled) {
        OSSetProgressiveMode(1);
        fn_800A7E00();
    } else {
        OSSetProgressiveMode(0);
    }
    lbl_803CBC60 = enabled;
}

// .text:0x80023D3C size:0x8
s32 fn_80023D3C(void) {
    return lbl_803CBC60;
}

// .text:0x80023D44 size:0x8
void fn_80023D44(s32 value) {
    lbl_803CBC60 = value;
}

// .text:0x80023D4C size:0x4C
BOOL fn_80023D4C(Gap8002244CObj* obj, Gap8002244CVector* out) {
    if (obj->unk8 != 0) {
        obj->current = obj->unk10;
        *out = obj->vectors[obj->current];
        return 1;
    }
    return 0;
}

// .text:0x80023D98 size:0x64
static inline s32 previousSlot(s32 count) { return count - 1; }
BOOL fn_80023D98(Gap8002244CObj* obj, Gap8002244CVector* out) {
    s32 current = obj->current;
    if (current == obj->unk10) return 0;
    obj->current = (current + previousSlot(obj->unk4)) % obj->unk4;
    *out = obj->vectors[obj->current];
    return 1;
}

// .text:0x80023DFC size:0x4C
BOOL fn_80023DFC(Gap8002244CObj* obj, Gap8002244CVector* out) {
    if (obj->unk8 != 0) {
        obj->current = obj->unkC;
        *out = obj->vectors[obj->current];
        return 1;
    }
    return 0;
}

// .text:0x80023E48 size:0xA4
void fn_80023E48(Gap8002244CObj* obj, Gap8002244CVector* v) {
    obj->unkC = (obj->unkC + obj->unk18) % obj->unk4;
    if (obj->unk10 == obj->unkC) {
        obj->unk10 = (obj->unk10 + obj->unk18) % obj->unk4;
    }
    obj->unk18 = 1;
    obj->vectors[obj->unkC] = *v;
    obj->unk8 += (obj->unk8 < obj->unk4);
}

// .text:0x80023EEC size:0x20
void fn_80023EEC(Gap8002244CObj* obj, s32 a, s32 b) {
    obj->unk0 = a;
    obj->unk4 = b;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk18 = 0;
}

// .text:0x80023F0C size:0x278
#define TEXTURE_TILES(H) srcStride = (src->width + 7) / 8; \
    dstStride = (dst->width + 7) / 8; \
    width = (width + 7) / 8 + ((srcX & 7) != 0); \
    srcX /= 8; \
    height = (height + (H - 1)) / H + ((srcY & (H - 1)) != 0); \
    srcY /= H; \
    dstX /= 8; \
    dstY /= H;

/* Copy whole 32-byte texture tiles between two regions in the same format. */
s32 fn_80023F0C(TextureHeader* src, TextureHeader* dst, s32 srcX, s32 srcY, s32 width, s32 height, s32 dstX, s32 dstY) {
    s32 srcStride, dstStride;
    u8* source;
    u8* destination;
    if (src->format != dst->format) return 1;
    if (src->clutOffset) {
        switch (src->format) {
        case GX_TF_C4:
            TEXTURE_TILES(8);
            break;
        case GX_TF_C8:
            TEXTURE_TILES(4);
            break;
        case GX_TF_C14X2: return 1;
        }
    } else {
        switch (src->format) {
        case GX_TF_CMPR:
            TEXTURE_TILES(8);
            break;
        default: return 1;
        }
    }
    source = (u8*)src->dataOffset + ((srcX + srcStride * srcY) << 5);
    destination = (u8*)dst->dataOffset + ((dstX + dstStride * dstY) << 5);
    while (height) {
        memcpy(destination, source, width << 5);
        source += srcStride << 5;
        destination += dstStride << 5;
        --height;
    }
    return 0;
}
#undef TEXTURE_TILES

// .text:0x80024184 size:0x20C
/* Configure vertex input and TEV for a colored, textured, or combined draw. */
void gOz_GXSetTexture(s32 mode, s32 fractionBits, s32 normals) {
    if (OSGetCurrentThread() != GXGetCurrentGXThread())
        OSPanic(lbl_803CC580, 0x2A2, lbl_800E6720);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (normals) {
        GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_NBT, GX_F32, 0);
    }
    switch (mode) {
    case GX_MODULATE:
    case GX_PASSCLR:
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        if (mode == GX_PASSCLR) break;
        /* fall through */
    case GX_REPLACE:
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        if (fractionBits < 0) GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        else GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, fractionBits);
        break;
    }
    GXSetTevOrder(GX_TEVSTAGE0, mode == GX_PASSCLR ? GX_TEXCOORD_NULL : GX_TEXCOORD0,
                  mode == GX_PASSCLR ? GX_TEXMAP_NULL : GX_TEXMAP0,
                  mode == GX_REPLACE ? GX_COLOR_NULL : GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, FALSE, GX_PTIDENTITY);
    GXSetNumChans(mode != GX_REPLACE);
    GXSetNumTexGens(mode != GX_PASSCLR);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, mode);
}

// .text:0x80024390 size:0x74
void fn_80024390(f32 m[3][4], Gap8002244CProjParams* out, s32 type) {
    s32 col = (type == 0) ? 2 : 3;
    out->type = type;
    out->m00 = m[0][0];
    out->m0x = m[0][col];
    out->m11 = m[1][1];
    out->m1x = m[1][col];
    out->m22 = m[2][2];
    out->m23 = m[2][3];
}

// .text:0x80024404 size:0x1E8
extern TextureHeader lbl_800F7700;

/* Load the image and its optional palette. Non-power-of-two dimensions require clamping. */
void SetDisplayStateTexture(struct TextureHeader* tex, s32 map, s32 tlut) {
    GXTexObj texture;
    GXTlutObj palette;
    GXTexWrapMode wrapS, wrapT;
    if (OSGetCurrentThread() != GXGetCurrentGXThread()) OSPanic(lbl_803CC580, 0x23E, lbl_800E6720);
    if (!tex) tex = &lbl_800F7700;
    wrapS = tex->wrapS;
    if (wrapS != GX_CLAMP) {
        u32 bits = 0;
        u16 width = tex->width;
        while (width) {
            bits += width & 1;
            width >>= 1;
        }
        if (bits > 1) wrapS = GX_CLAMP;
    }
    wrapT = tex->wrapT;
    if (wrapT != GX_CLAMP) {
        u16 height = tex->height;
        u32 bits = 0;
        while (height) {
            bits += height & 1;
            height >>= 1;
        }
        if (bits > 1) wrapT = GX_CLAMP;
    }
    if (tex->clutOffset) {
        GXInitTexObjCI(&texture, (void*)tex->dataOffset, tex->width, tex->height, tex->format,
                       wrapS, wrapT, tex->minLOD != tex->maxLOD, tlut);
        GXInitTlutObj(&palette, (void*)tex->clutOffset, tex->tlutFmt, tex->tlutNumEntries);
        GXLoadTlut(&palette, tlut);
    } else {
        GXInitTexObj(&texture, (void*)tex->dataOffset, tex->width, tex->height, tex->format,
                     wrapS, wrapT, tex->minLOD != tex->maxLOD);
    }
    GXInitTexObjLOD(&texture, tex->minFilt, tex->magFilt, tex->minLOD, tex->maxLOD, tex->lodBias,
                    FALSE, FALSE, GX_ANISO_1);
    GXLoadTexObj(&texture, map);
}

// .text:0x800245EC size:0xE8
/* Project model vertices to texture coordinates and apply the requested vertical direction. */
void fn_800245EC(Mtx44 projection, Mtx view, Vec* vertices, Gap8002244CProjectedUV* uv, s32 count, s32 direction) {
    Mtx44 transform;
    Vec point;
    PSMTX44Identity(transform);
    PSMTXCopy(view, transform);
    PSMTX44Concat(projection, transform, transform);
    while (count-- != 0) {
        PSMTX44MultVec(transform, vertices, &point);
        ++vertices;
        uv->s = 0.5f * point.x + 0.5f;
        uv->t = 0.5f * point.y * -direction + 0.5f;
        ++uv;
    }
}

// .text:0x800246D4 size:0x110
void fn_800246D4(void) {
    return;
}

// .text:0x800247E4 size:0x5C
// Byte offset of texel (x, y) in a texture stored as 4x4 blocks, `bpp` bytes per texel.
u32 fn_800247E4(s32 x, s32 y, s32 width, s32 bpp) {
    return bpp * (width * ((y / 4) * 4) + (x / 4) * 4 * 4 + (y % 4) * 4 + x % 4);
}

// .text:0x80024840 size:0x134
void challengeStarRelatedInd(void) {
    return;
}

// .text:0x80024974 size:0x64
void multBottomBits_asFloat(void) {
    return;
}

// .text:0x800249D8 size:0x128
void byteWiseMultiply(void) {
    return;
}

// .text:0x80024B00 size:0xB4
// Maps `value` from [min, max] onto [outMin, outMax], clamped to the ends (an empty input range
// gives outMax); the result is truncated toward outMin.
s32 LERPToNewRange_Float(s32 value, s32 min, s32 max, s32 outMin, s32 outMax) {
    f32 range = max - min;
    f32 t;

    if (0.0f == range) {
        t = 1.0f;
    } else {
        t = (f32)(value - min) / range;
        t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    }
    {
        f32 outRange = outMax - outMin;

        return outMin + (s32)(outRange * t);
    }
}

// .text:0x80024BB4 size:0x50
f32 LinearInterpolateToNewRange(f32 x, f32 inMin, f32 inMax, f32 outMin, f32 outMax) {
    f32 range = inMax - inMin;
    f32 outRange;
    f32 t;
    if (range == 0.0f) {
        t = 1.0f;
    } else {
        t = ((x - inMin) / range > 1.0f) ? 1.0f : (((x - inMin) / range < 0.0f) ? 0.0f : (x - inMin) / range);
    }
    outRange = outMax - outMin;
    return outRange * t + outMin;
}

// .text:0x80024C04 size:0x68
BOOL fn_80024C04(s32 index) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (lbl_803CB748[i] == lbl_800E8558[index].id) {
            if (g_d_GameSettings.unlocked[i] == 0) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}

// .text:0x80024C6C size:0xC0
// Sub-item index a fielder uses for `side` (0 or 1, compared with the slot's rosterUnk26), or
// -1 for none. Hard-coded per charID: Petey and the Goombas have none, Boo, King Boo and the
// Shy Guys use item 2 / 0, everyone else 2 / 1 (Monty has no same-side item).
s32 fn_80024C6C(Gap8002244CSlotRecord* slot, s32 side) {
    if (slot->unk274 == 0) {
        return -1;
    }
    if (slot->slotKind >= 9) {
        return -1;
    }
    if (slot->rosterUnk26 != side) {
        switch (slot->charID) {
        case CHAR_ID_PETEY:
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            return -1;
        case CHAR_ID_BOO:
        case CHAR_ID_SHYGUY_RED:
        case CHAR_ID_KINGBOO:
        case CHAR_ID_SHYGUY_BLUE:
        case CHAR_ID_SHYGUY_YELLOW:
        case CHAR_ID_SHYGUY_GREEN:
        case CHAR_ID_SHYGUY_BLACK:
            return 2;
        default:
            return 2;
        }
    }
    switch (slot->charID) {
    case CHAR_ID_MONTY:
    case CHAR_ID_PETEY:
    case CHAR_ID_GOOMBA:
    case CHAR_ID_PARAGOOMBA:
        return -1;
    case CHAR_ID_BOO:
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_KINGBOO:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        return 0;
    default:
        return 1;
    }
}

// .text:0x80024D2C size:0x84
u32 fn_80024D2C(Gap8002244CKeyAnimation* animation) {
    Gap8002244CKeyTrack* track = &animation->tracks[animation->trackIndex];
    s32 i = track->count;
    while (i-- != 0) {
        if ((f32)(u32)(track->keys[i].time & 0xFFF) <= animation->time) {
            return track->keys[i].word & 0xF0000000;
        }
    }
    return 0;
}

// .text:0x80024DB0 size:0x1F4
static inline void markKeyRepeat(Gap8002244CKeyAnimation* animation) {
    if (animation) animation->repeat = 3;
}
static inline void markKeyChange(Gap8002244CKeyAnimation* animation) {
    if (animation) animation->mode = 3;
}
BOOL fn_80024DB0(Gap8002244CKeyAnimation* animation) {
    Gap8002244CKeyTrack* track = &animation->tracks[animation->trackIndex];
    u32 first;
    u32 previous;
    BOOL ended;
    if (animation->repeatsLeft == 0) return FALSE;
    if (!animation->active) return FALSE;
    first = 0.0f == animation->time;
    previous = animation->keyIndex;
    animation->time += animation->rate;
    markKeyRepeat(animation);
    ended = animation->time >= (f32)(u32)track->duration;
    if (ended) {
        if (animation->repeatsLeft > 0) animation->repeatsLeft--;
        if (animation->repeatsLeft != 0) {
            animation->time -= (f32)(u32)track->duration;
            animation->keyIndex = track->count;
            do {
                animation->keyIndex--;
            } while ((f32)(u32)(track->keys[animation->keyIndex].time & 0xFFF) > animation->time);
        } else {
            animation->time = (f32)(u32)track->duration;
        }
    } else {
        if (animation->keyIndex < track->count - 1) {
            while (animation->time >= (f32)(u32)(track->keys[(u32)(animation->keyIndex + 1)].time & 0xFFF))
                animation->keyIndex++;
        }
    }
    if (first || previous != animation->keyIndex) markKeyChange(animation);
    return ended;
}

// .text:0x80024FA4 size:0xCB4
void fn_80024FA4(void) {
    return;
}

// .text:0x80025C58 size:0x184
void fn_80025C58(void) {
    return;
}
