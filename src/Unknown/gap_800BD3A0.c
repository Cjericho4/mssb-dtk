#include "Unknown/gap_800BD3A0.h"
#include "game/rep_1D58.h"
#include "Dolphin/GX/GXPixel.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/GX/GXMisc.h"
#include "Dolphin/GX/GXTransform.h"
#include "Dolphin/OS/OSError.h"

// .text:0x800BD3A0 size:0xC
void LITInitColor(Gap800BD3A0Light* light, Gap800BD3A0Color* color) {
    light->color = *color;
}

// .text:0x800BD3AC size:0x10
void LITInitDir(Gap800BD3A0Light* light, f32 x, f32 y, f32 z) {
    light->dirX = x;
    light->dirY = y;
    light->dirZ = z;
}

// .text:0x800BD3BC size:0x10
void LITInitPos(Gap800BD3A0Light* light, f32 x, f32 y, f32 z) {
    light->posX = x;
    light->posY = y;
    light->posZ = z;
}

// .text:0x800BD3CC size:0x20
void LITInitAttn(Gap800BD3A0Light* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    GXInitLightAttn(light, a0, a1, a2, k0, k1, k2);
}

// .text:0x800BD3EC size:0x8C
void LITAlloc(Gap800BD3A0Light** out) {
    *out = _OSAllocFromHeap(32, sizeof(Gap800BD3A0Light));
    (*out)->posZ = 0.0f;
    (*out)->posY = 0.0f;
    (*out)->posX = 0.0f;
    (*out)->dirY = 0.0f;
    (*out)->dirX = 0.0f;
    (*out)->dirZ = 1.0f;
    (*out)->unkB8 = 0;
    (*out)->unkBC = 0;
    (*out)->unk74 = 0;
}

// .text:0x800BD478 size:0xD0
/* Applies the active render state to visible display objects referenced by the table. */
void fn_800BD478(GapBD478Source* source, GapBD478Table* table) {
    GapBD478Record* record;
    s32 j;
    s32 i;
    struct Gap800B993CObj* display;
    for (i = 0; i < table->count; i++) {
        record = &table->records[i];
        if (record->flags & GAPBD478_FLAGS_UNK_0x18) {
            for (j = 0; j < source->list->count; j++) {
                if (source->list->objects[j]->id == record->objectId) {
                    if (record->index == GAPBD478_INDEX_NONE) {
                        break;
                    }
                    display = source->list->objects[j]->display;
                    if (display != NULL) {
                        fn_800BC824(display, fn_800BF068()->unk_0x08);
                    }
                    break;
                }
            }
        }
    }
}

// .text:0x800BD548 size:0x128
/* Stores up to eight light pointers in the actor animation slot. */
void fn_800BD548(StadiumAnimEntry* slots, u8 count, ...) {
    va_list args;
    s32 i;
    Gap800BD3A0Light* light;

    slots->lightCount = count;
    va_start(args, count);
    for (i = 1; i <= count; i++) {
        light = va_arg(args, Gap800BD3A0Light*);
        switch (i) {
        case 1: slots->lights[0] = light; break;
        case 2: slots->lights[1] = light; break;
        case 3: slots->lights[2] = light; break;
        case 4: slots->lights[3] = light; break;
        case 5: slots->lights[4] = light; break;
        case 6: slots->lights[5] = light; break;
        case 7: slots->lights[6] = light; break;
        case 8: slots->lights[7] = light; break;
        }
    }
    va_end(args);
}

// .text:0x800BD670 size:0x254
/* Draws active stadium actors with their configured lights. */
void fn_800BD670(StadiumAnimTable* table, Mtx viewMtx) {
    u16 i;
    StadiumAnimTable* row;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);

    for (i = 0; i < table->count; i++) {
        GameActor* actor;
        StadiumAnimEntry* entry;
        /* FAKEMATCH: retain the table base while forming the slot pointer. */
        row = (StadiumAnimTable*)((StadiumAnimEntry*)table + i);
        entry = &row->entries[0];
        actor = entry->anim.actor;
        if (actor != NULL && row->entries[0].enabled) {
            if (entry->anim.onDraw != NULL) {
                entry->anim.onDraw(&entry->anim);
            }
            switch (entry->lightCount) {
            case 0: fn_800B3A78(actor, viewMtx, 0); break;
            case 1: fn_800B3A78(actor, viewMtx, 1, entry->lights[0]); break;
            case 2: fn_800B3A78(actor, viewMtx, 2, entry->lights[0], entry->lights[1]); break;
            case 3: fn_800B3A78(actor, viewMtx, 3, entry->lights[0], entry->lights[1], entry->lights[2]); break;
            case 4: fn_800B3A78(actor, viewMtx, 4, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3]); break;
            case 5: fn_800B3A78(actor, viewMtx, 5, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4]); break;
            case 6: fn_800B3A78(actor, viewMtx, 6, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5]); break;
            case 7: fn_800B3A78(actor, viewMtx, 7, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5], entry->lights[6]); break;
            case 8: fn_800B3A78(actor, viewMtx, 8, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5], entry->lights[6], entry->lights[7]); break;
            }
        }
    }
}

// .text:0x800BD8C4 size:0x160
/* Applies pending animation changes to each active stadium actor, then updates visibility. */
void fn_800BD8C4(struct HugeAnimCtrlObj* rawTable, Mtx viewMtx) {
    /* FAKEMATCH: declaration order steers registers; rows are addressed from the table base so
       the 0x34 header offset stays in each field displacement */
    GameActor* actor;
    StadiumAnimTable* row;
    StadiumAnimTable* table = (StadiumAnimTable*)rawTable;
    u16 i;

    for (i = 0; i < table->count; i++) {
        row = (StadiumAnimTable*)((StadiumAnimEntry*)table + i);
        if (row->entries[0].anim.actor != NULL) {
            u8 loopFlags;
            if (row->entries[0].anim.playAnim) {
                ACTSetAnimation(row->entries[0].anim.actor, row->entries[0].anim.bank, NULL, row->entries[0].anim.seqNum, 0.0f, row->entries[0].anim.startTime);
            }
            if (row->entries[0].anim.setTime) {
                fn_800B4CA0(row->entries[0].anim.actor, row->entries[0].anim.time);
            }
            if (row->entries[0].anim.setSpeed) {
                fn_800B4C04(row->entries[0].anim.actor, row->entries[0].anim.speed);
            }
            loopFlags = row->entries[0].anim.loopFlags;
            if (loopFlags & 2) {
                u8 loop = loopFlags & 1; /* FAKEMATCH: temp computes the loop bit before the actor load */
                fn_800B4AFC(row->entries[0].anim.actor, loop);
            }
            Set_FUN_800b2b6c(row->entries[0].anim.actor, row->entries[0].anim.unk68);

            if (row->entries[0].enabled) {
                actor = row->entries[0].anim.actor;
                memcpy(&((Gap800BD3A0ActorObj*)actor)->transform, &row->entries[0].anim.worldControl, sizeof(ControlExt));
                fn_800B2BFC((Gap800BD3A0ActorObj*)row->entries[0].anim.actor, row->entries[0].anim.unk64, row->entries[0].anim.unk66);
                AnimateActorBones((Gap800BD3A0ActorObj*)actor);
                fn_800B3F20((Gap800BD3A0ActorObj*)actor);
                fn_800B313C((Gap800BD3A0ActorObj*)actor);
            }

            actor = row->entries[0].anim.actor;
            actor->unk98 = (actor->unk98 & 0xFC) /* keep all but the two visibility bits */ | fn_800B3C04(0, actor, viewMtx);
            row->entries[0].anim.playAnim = 0;
            row->entries[0].anim.setTime = 0;
            row->entries[0].anim.setSpeed = 0;
            row->entries[0].anim.loopFlags &= 1;
        }
    }
}

// .text:0x800BDA24 size:0x70
void fn_800BDA24(Gap800BD3A0Instance* inst) {
    Gap800BD3A0ActorObj* obj = inst->obj;
    memcpy(&inst->obj->transform, &inst->transform, sizeof(Gap800BD3A0Transform));
    fn_800B2BFC(inst->obj, inst->unk64, inst->unk66);
    AnimateActorBones(obj);
    fn_800B3F20(obj);
    fn_800B313C(obj);
}

// .text:0x800BDA94 size:0x1F4
/* Draws one stadium actor with its configured lights. */
void fn_800BDA94(StadiumAnimEntry* entry, Mtx viewMtx) {
    GameActor* actor = entry->anim.actor;
    if (entry->anim.onDraw != NULL) {
        entry->anim.onDraw(&entry->anim);
    }
    switch (entry->lightCount) {
    case 0: fn_800B3A78(actor, viewMtx, 0); break;
    case 1: fn_800B3A78(actor, viewMtx, 1, entry->lights[0]); break;
    case 2: fn_800B3A78(actor, viewMtx, 2, entry->lights[0], entry->lights[1]); break;
    case 3: fn_800B3A78(actor, viewMtx, 3, entry->lights[0], entry->lights[1], entry->lights[2]); break;
    case 4: fn_800B3A78(actor, viewMtx, 4, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3]); break;
    case 5: fn_800B3A78(actor, viewMtx, 5, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4]); break;
    case 6: fn_800B3A78(actor, viewMtx, 6, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5]); break;
    case 7: fn_800B3A78(actor, viewMtx, 7, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5], entry->lights[6]); break;
    case 8: fn_800B3A78(actor, viewMtx, 8, entry->lights[0], entry->lights[1], entry->lights[2], entry->lights[3], entry->lights[4], entry->lights[5], entry->lights[6], entry->lights[7]); break;
    }
}

// .text:0x800BDC88 size:0xEC
/* Not matched: best attempt and the remaining copy issue are in .agent/attempts/fn_800BDC88.c. */
void fn_800BDC88(StadiumAnimTable* table, s32 slot, u16 index, struct Gap800B117CRequest* request, ANIMBank* bank, s32 actorValue) {
}

// .text:0x800BDD74 size:0x118
/* Allocates and initializes a table of stadium actor animation entries. */
StadiumAnimTable* ActorObjectInitTable(u16 count) {
    StadiumAnimTable* table;
    u16 i;

    if (count == 0) {
        OSReport(lbl_800E7FC8);
        return NULL;
    }

    table = (StadiumAnimTable*)_OSAllocFromHeap(0x20, count * sizeof(StadiumAnimEntry) + sizeof(StadiumAnimTable) - sizeof(StadiumAnimEntry));
    table->count = count;
    PSMTXIdentity(table->identity);

    for (i = 0; i < table->count; i++) {
        table->entries[i].anim.actor = NULL;
        table->entries[i].anim.bank = NULL;
        table->entries[i].anim.onDraw = NULL;
        table->entries[i].anim.seqNum = 0;
        table->entries[i].anim.speed = 1.0f;
        table->entries[i].anim.time = 0.0f;
        table->entries[i].anim.startTime = 0.0f;
        table->entries[i].anim.unk64 = 0;
        table->entries[i].anim.unk66 = 0;
        table->entries[i].anim.unk68 = 0;
        table->entries[i].lightCount = 0;
        table->entries[i].lights[0] = NULL;
        table->entries[i].lights[1] = NULL;
        table->entries[i].lights[2] = NULL;
        table->entries[i].lights[3] = NULL;
        table->entries[i].lights[4] = NULL;
        table->entries[i].lights[5] = NULL;
        table->entries[i].lights[6] = NULL;
        table->entries[i].lights[7] = NULL;
        table->entries[i].anim.index = 0;
        table->entries[i].enabled = 0;
        table->entries[i].anim.playAnim = 0;
        table->entries[i].anim.setSpeed = 0;
        table->entries[i].anim.setTime = 0;
        table->entries[i].anim.loopFlags = 1;
        table->entries[i].anim.worldControl.control.type = 0;
        table->entries[i].anim.index = i;
    }
    return table;
}

// .text:0x800BDE8C size:0x14
void fn_800BDE8C(u8 value) {
    lbl_803009F8.unk4C = (value & 7) << 5;
}

// .text:0x800BDEA0 size:0xD0
/* Copies the current frame into the shadow texture and resets its bounds. */
void fn_800BDEA0(void) {
    if (lbl_803009F8.drawShadows) {
        if (lbl_803009F8.preCopy != NULL) {
            lbl_803009F8.preCopy(&lbl_803009F8.entries->data, 0);
        }
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 480, GX_CTF_R4, GX_FALSE);
        GXCopyTex(*lbl_803009F8.texBuffer, GX_TRUE);
        GXPixModeSync();
        lbl_803009F8.boundCount = 0;
        lbl_803009F8.minX = lbl_803009F8.minY = lbl_803009F8.minZ = 100000000.0f;
        lbl_803009F8.maxX = lbl_803009F8.maxY = lbl_803009F8.maxZ = -100000000.0f;
        lbl_803009F8.x = lbl_803009F8.y = lbl_803009F8.z = 0.0f;
    }
}

// .text:0x800BDF70 size:0x70
void fn_800BDF70(Gap800BD3A0Model* model) {
    if (lbl_803009F8.drawShadows && lbl_803009F8.callback != NULL && model->unk6C) {
        u8 flags = model->actor->flags98;
        if ((flags & 0x24) && (flags & 0x12)) {
            lbl_803009F8.callback(model, &lbl_803009F8.entries->data);
        }
    }
}

// .text:0x800BDFE0 size:0xBC
// Shadow pass over an actor table: when shadows are on and a callback is installed, calls it
// for every enabled actor whose flags (GameActor +0x98) have one of 0x24 and one of 0x12 set.
void fn_800BDFE0(StadiumAnimTable* table) {
    /* Non-matching: registers only (the loop counter and the table pointer want r28 and r29). */
    StadiumAnimTable* row;
    s32 i;

    if (lbl_803009F8.drawShadows && lbl_803009F8.callback != NULL) {
        /* FAKEMATCH: walk the table base by one entry, as fn_800BD670 does. */
        row = table;
        for (i = 0; i < table->count; i++) {
            if (row->entries[0].enabled) {
                u8 flags = row->entries[0].anim.actor->unk98;

                if ((flags & 0x24) && (flags & 0x12)) {
                    lbl_803009F8.callback((Gap800BD3A0Model*)&row->entries[0].anim, &lbl_803009F8.entries->data);
                }
            }
            row = (StadiumAnimTable*)((StadiumAnimEntry*)row + 1);
        }
    }
}

// .text:0x800BE09C size:0xBC
// Shadow set-up for one entry (only when shadows are on): full-screen scissor and viewport, the
// optional hook at state +0x18 (given the address of `arg`), then fn_800BE498 on the entry's
// data and fn_800BE158 with the shared entry table.
void fn_800BE09C(void* arg, Gap800BD3A0Entry* entry) {
    /* Non-matching: one register (the state address for the hook load is formed in r3, not r4). */
    if (lbl_803009F8.drawShadows) {
        GXSetScissor(2, 2, 636, 476);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        if (lbl_803009F8.unk18 != NULL) {
            lbl_803009F8.unk18(&arg);
        }
        fn_800BE498(&entry->data, 640.0f, 448.0f, 1.0f, 512.0f, 1280.0f);
        fn_800BE158(lbl_803009F8.entries, entry);
    }
}

// .text:0x800BE158 size:0x340
void fn_800BE158(Gap800BD3A0Entry* entries, Gap800BD3A0Entry* entry) {
    return;
}

// .text:0x800BE498 size:0x56C
void fn_800BE498(Gap800BD3A0EntryData* data, f32 width, f32 height, f32 unk, f32 texWidth, f32 texHeight) {
    return;
}

// .text:0x800BEA04 size:0x138
// Adds a point to the shadow bounds: grows the min / max box, adds the point to the running sum
// and counts it.
void fn_800BEA04(Vec* point) {
    /* Non-matching: same instructions, different schedule. The target forms the state address
       again for every bound (alternating r6 / r5) and stores each bound after the next one's
       loads; here one address serves all six. Min / max inlines (with the state read at the call
       or inside), a value temporary, a re-assigned state pointer and if / else do not change it. */
    lbl_803009F8.minX = (lbl_803009F8.minX <= point->x) ? lbl_803009F8.minX : point->x;
    lbl_803009F8.maxX = (lbl_803009F8.maxX >= point->x) ? lbl_803009F8.maxX : point->x;
    lbl_803009F8.minY = (lbl_803009F8.minY <= point->y) ? lbl_803009F8.minY : point->y;
    lbl_803009F8.maxY = (lbl_803009F8.maxY >= point->y) ? lbl_803009F8.maxY : point->y;
    lbl_803009F8.minZ = (lbl_803009F8.minZ <= point->z) ? lbl_803009F8.minZ : point->z;
    lbl_803009F8.maxZ = (lbl_803009F8.maxZ >= point->z) ? lbl_803009F8.maxZ : point->z;
    PSVECAdd((Vec*)&lbl_803009F8.x, point, (Vec*)&lbl_803009F8.x);
    lbl_803009F8.boundCount++;
}

// .text:0x800BEB3C size:0x44
void fn_800BEB3C(void) {
    lbl_803009F8.boundCount = 0;
    lbl_803009F8.minX = lbl_803009F8.minY = lbl_803009F8.minZ = 100000000.0f;
    lbl_803009F8.maxX = lbl_803009F8.maxY = lbl_803009F8.maxZ = -100000000.0f;
    lbl_803009F8.x = lbl_803009F8.y = lbl_803009F8.z = 0.0f;
}

// .text:0x800BEB80 size:0x20
u8* fn_800BEB80(u8 index) {
    return &lbl_803009F8.entries[index].unkB0;
}

// .text:0x800BEBA0 size:0x10
u8 fn_800BEBA0(void) {
    return lbl_803009F8.drawShadows;
}

// .text:0x800BEBB0 size:0x10
u8 GetDrawShadows(void) {
    return lbl_803009F8.drawShadows;
}

// .text:0x800BEBC0 size:0xC
void DrawShadows(u8 enable) {
    lbl_803009F8.drawShadows = enable;
}

// .text:0x800BEBCC size:0x34
/* Sets the shadow direction vector of shadow entry index (rep_1FD8 passes the light direction). */
void fn_800BEBCC(u8 index, Vec direction) {
    lbl_803009F8.entries[index].direction = direction;
}

// .text:0x800BEC00 size:0x30
void fn_800BEC00(BOOL enable) {
    if (enable) lbl_803009F8.unk4D = -1;
    else lbl_803009F8.unk4D = 1;
}

// .text:0x800BEC30 size:0x3D8
void fn_800BEC30(void) {
    return;
}

// .text:0x800BF008 size:0x30
void fn_800BF008(void) {
    GXLoadTlut(lbl_803009F8.tlut, 15);
}

// .text:0x800BF038 size:0x10
void fn_800BF038(void (*preCopy)(Gap800BD3A0EntryData* data, s32 arg)) {
    lbl_803009F8.preCopy = preCopy;
}

// .text:0x800BF048 size:0x10
void fn_800BF048(s32 value) {
    lbl_803009F8.unk18 = (void (*)(void**))value;
}

// .text:0x800BF058 size:0x10
void fn_800BF058(Gap800BD3A0Callback value) {
    lbl_803009F8.callback = value;
}

// .text:0x800BF068 size:0xC
Gap800BD3A0State* fn_800BF068(void) {
    return &lbl_803009F8;
}

// .text:0x800BF074 size:0x130
/* File relocation: turns a .skn file offset into a pointer. */
#define SKN_RELOCATE(field) ((field) = (void*)((u32)(field) + (u32)skin))

// Relocates a loaded .skn file in place (its list pointers, then the pointers inside every
// record of the three lists) and initialises it. `geo` is not used.
void SKNLoadFile(Gap800BD3A0SknFile* skin, struct Gap800BD3A0SknGeo* geo) {
    /* FAKEMATCH: declared here, not in its loop like the other two record pointers; this gives
       the first loop its counter in r6 and its own `li` for the offset. */
    Gap800BD3A0SknList1* first;
    u32 i;

    if (skin->list1 != NULL) {
        SKN_RELOCATE(skin->list1);
    }
    if (skin->list2 != NULL) {
        SKN_RELOCATE(skin->list2);
    }
    if (skin->list3 != NULL) {
        SKN_RELOCATE(skin->list3);
    }
    if (skin->unk1C != NULL) {
        SKN_RELOCATE(skin->unk1C);
    }
    for (i = 0; i < skin->count1; i++) {
        first = &skin->list1[i];
        SKN_RELOCATE(first->unk30);
    }
    for (i = 0; i < skin->count2; i++) {
        Gap800BD3A0SknList2* entry = &skin->list2[i];

        SKN_RELOCATE(entry->unk60);
        SKN_RELOCATE(entry->unk64);
    }
    for (i = 0; i < skin->count3; i++) {
        Gap800BD3A0SknList3* entry = &skin->list3[i];

        SKN_RELOCATE(entry->unk30);
        SKN_RELOCATE(entry->unk3C);
        SKN_RELOCATE(entry->unk34);
    }
    SKNInit(skin);
}

// Flush cache lines containing the indexed skinned vertices and normals.
// .text:0x800BF1A4 size:0x1C
asm void SKNFlushByIndex1(register const u16* indices, register u32 count, register SkinVertex* vertices) {
    nofralloc
    mtctr count
    subi indices, indices, 2
flush_loop:
    lhzu r6, 2(indices)
    mulli r7, r6, 24
    dcbf r7, vertices
    bdnz flush_loop
    blr
}

// Flush cache lines containing the indexed 12-byte vertex stream.
// .text:0x800BF1C0 size:0x28
asm void SKNFlushByIndex2(register const u16* indices, register u32 count, register Vec* vertices) {
    nofralloc
    mtctr count
    subi indices, indices, 2
flush_loop:
    lhzu r6, 2(indices)
    add r7, r6, r6
    add r6, r7, r6
    add r6, r6, r6
    add r6, r6, r6
    dcbf r6, vertices
    bdnz flush_loop
    blr
}

// Zero an aligned skinning buffer in 32-byte cache blocks.
// .text:0x800BF1E8 size:0x1C
asm void SKNBzero32B(register u8* buffer, register u32 size) {
    nofralloc
    li r0, 0
    srwi size, size, 5
    mtctr size
zero_loop:
    dcbz r0, buffer
    addi buffer, buffer, 32
    bdnz zero_loop
    blr
}

// .text:0x800BF204 size:0xA4
// Skinning set-up: enables the locked cache at 0xE0000000 if it is not on yet, records the
// scratch areas the skinning loops use inside it, and sets GQR5 (scale 8, type 4 for loads and stores).
void SKNInit(Gap800BD3A0SknFile* skin) {
    if (!(PPCMfhid2() & 0x10000000)) {
        DCInvalidateRange((void*)0xE0000000, 0x4000);
        LCEnable();
    }
    lbl_803CB724[0] = (u8*)0xE0000000;
    lbl_803CB724[1] = (u8*)0xE0001000;
    lbl_803CB724[2] = (u8*)0xE0002000;
    lbl_803CB724[3] = (u8*)0xE0003000;
    lbl_803CB6FC[0] = (u8*)0xE0000000;
    lbl_803CB6FC[1] = (u8*)0xE0001000;
    lbl_803CB6FC[2] = (u8*)0xE0001800;
    lbl_803CB6FC[3] = (u8*)0xE0002000;
    lbl_803CB6FC[4] = (u8*)0xE0003000;
    lbl_803CB6FC[5] = (u8*)0xE0003800;
    GQRSetup5(8, 4, 8, 4);
}

// .text:0x800BF2A8 size:0x5F4
void fn_800BF2A8(void) {
    return;
}

// .text:0x800BF89C size:0x5F4
void SKNIt(void) {
    return;
}

// .text:0x800BFE90 size:0x10C
void SKN1Vecs16Norms16(void) {
    return;
}

// .text:0x800BFF9C size:0x10C
void fn_800BFF9C(void) {
    return;
}

// .text:0x800C00A8 size:0x220
void SKN2Vecs16Norms16NoTouch(void) {
    return;
}

// .text:0x800C02C8 size:0x220
void fn_800C02C8(void) {
    return;
}

// .text:0x800C04E8 size:0x148
void SKNAccVecs16Norms16Iu161(void) {
    return;
}

// .text:0x800C0630 size:0x140
void SKNAccVecs16Norms16Iu162(void) {
    return;
}

// .text:0x800C0770 size:0x4C
void convertTextureHeader(TextureArchiveHeader* hdr) {
    s32 i;

    for (i = 0; i < hdr->count; i++) {
        TextureHeader* t = &hdr->textures[i];
        if (t->dataOffset != 0) {
            t->dataOffset = (u32)hdr + t->dataOffset;
        }
        if (t->clutOffset != 0) {
            t->clutOffset = (u32)hdr + t->clutOffset;
        }
        t->texId = i;
    }
}

// .text:0x800C07BC size:0x2D0
void fn_800C07BC(void) {
    return;
}
