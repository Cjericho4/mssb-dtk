#include "game/stadium/stadium_framework.h"
#include "Dolphin/OS/OSCache.h"
#include "stl/mem.h"

extern u8 drawStadiumRelated;
extern f32 lbl_803CC5B0;
extern f32 lbl_803CC5B4;
extern f32 lbl_803CC5B8;
extern f32 lbl_803CC5BC;
extern f32 lbl_803CC5C0;
extern s32 lbl_803CBC68;

typedef struct ShapeKey {
    union {
        u16 head;
        u8 flags;
    } u;
    u8 weight;
    u8 index;
} ShapeKey;

#define KEY_AT(keys, off) ((ShapeKey*)((u8*)(keys) + (off)))
#define KEY_FRAME(k) ((u32)((k)->u.head & 0xFFF))
#define KEY_HAS_WEIGHT(k) ((k)->u.flags & 0x80)
#define KEY_IS_END(k) ((k)->u.flags & 0x40)
#define KEY_USE_OVERRIDE(k) ((k)->u.flags & 0x20)

typedef struct ShapeTrack {
    u8 _00[2];
    u16 keyCount;
    ShapeKey* keys;
} ShapeTrack;

typedef struct ShapeAnimState {
    f32 frame;
    u8 _04[6];
    u16 trackSet;
    u16 keyIndex;
    u8 _0E[3];
    u8 _11_7 : 1;
    u8 modeA : 2;
    u8 modeB : 2;
    u8 _11_rest : 3;
} ShapeAnimState;

typedef struct ShapeRange {
    u16 start;
    u16 count;
} ShapeRange;

typedef struct ShapeEntry {
    u8 _00[4];
    u8 binding;
    u8 flags;
    u8 elemCount;
    u8 elemSize;
    ShapeRange* ranges;
    void* sources[1];
} ShapeEntry;

typedef struct ShapeGroup {
    u8 _00[2];
    u16 entryCount;
    u32 stride;
    ShapeEntry* entries;
} ShapeGroup;

typedef struct ShapeBinding {
    u16 target;
    u8 flags;
    u8 dims;
    u8 _04[4];
    void* buffers[2];
} ShapeBinding;

typedef struct ShapeHandle {
    u8 _00[2];
    u16 groupCount;
    s16 bindingCount;
    u8 _06[2];
    ShapeGroup* groups;
    ShapeBinding* bindings;
} ShapeHandle;

typedef struct VertexArray {
    void* data;
    u16 count;
} VertexArray;

typedef struct VertexSet {
    VertexArray* a0;
    VertexArray* a4;
    VertexArray* a8;
    VertexArray* aC;
} VertexSet;

typedef struct VertexSetRef {
    VertexSet* set;
    void* unused;
} VertexSetRef;

typedef struct SkinBlock {
    u8 _00[0x30];
    void* data;
    u8 _34[0xE];
    u16 count;
} SkinBlock;

typedef struct SkinSub8 {
    u8 _00[0x30];
    void* data;
} SkinSub8;

typedef struct SkinSubC {
    u8 _00[0x60];
    void* data;
} SkinSubC;

typedef struct SkinInfo {
    u8 _00[8];
    SkinSub8* sub8;
    SkinSubC* subC;
    u8* blocks;
} SkinInfo;

typedef struct ModelData {
    u8 _00[0x10];
    VertexSetRef* sets;
} ModelData;

typedef struct ModelRoot {
    u8 _00[0x10];
    ModelData* data;
    u8 _14[0x68];
    SkinInfo* skin;
} ModelRoot;

#define SET_OF(b) (data->sets[(b)->target].set)
#define MODE_A_ACTIVE(s) ((s) ? ((s)->modeA & (1 << (drawStadiumRelated != 0))) : 0)
#define MODE_B_ACTIVE(s) ((s) ? ((s)->modeB & (1 << (drawStadiumRelated != 0))) : 0)

void fn_80024FA4(StadiumModel* model, void* handleArg, u8* stateArg, int arg) {
    ShapeHandle* handle = handleArg;
    ShapeAnimState* state = (ShapeAnimState*)stateArg;
    ShapeTrack* track = (ShapeTrack*)((u8*)state + 0x18 + state->trackSet * 8);
    ShapeKey* keys;
    ModelRoot* root;
    ModelData* data;
    SkinInfo* skin;
    void* skinMainData;
    u8* skinBlocks;
    u8 lastKey = 0;
    int mode;
    f32 f30;
    f32 f31;
    f32 frameA;
    f32 frameB;
    f32 weightA;
    f32 weightB;
    s32 w24A;
    s32 w24B;
    s32 w16A;
    s32 w16B;
    int idxA;
    int idxB;
    int i;
    int j;
    int groupOff;
    int srcOff;
    int cnt;
    int esz;
    int bindOff;
    int bindIdx;
    int keyIdx;
    int keyCount;
    ShapeGroup* group;
    ShapeEntry* entry;
    ShapeBinding* bind;
    u8* srcA;
    u8* srcB;
    u8* dst;
    void* flushAddr;
    int flushSize;

    if (handle == NULL) {
        return;
    }
    if (handle->bindings == NULL) {
        return;
    }
    if (!MODE_A_ACTIVE(state) && !MODE_B_ACTIVE(state)) {
        return;
    }
    keyIdx = state->keyIndex;
    keyCount = track->keyCount;
    if (keyIdx == keyCount || (lastKey = KEY_IS_END(KEY_AT(track->keys, (keyIdx + 1) * 4)) != 0)) {
        if (!MODE_B_ACTIVE(state)) {
            return;
        }
    }

    root = (ModelRoot*)model->root;
    data = root->data;
    skin = root->skin;
    if (skin == NULL) {
        skinMainData = NULL;
        skinBlocks = NULL;
    } else {
        if (skin->sub8 != NULL) {
            skinMainData = skin->sub8->data;
        } else if (skin->subC != NULL) {
            skinMainData = skin->subC->data;
        } else {
            skinMainData = NULL;
        }
        skinBlocks = skin->blocks;
    }

    keys = track->keys;
    frameA = (f32)KEY_FRAME(KEY_AT(keys, keyIdx * 4));
    if (keyIdx + 1 == keyCount) {
        lastKey = 1;
        frameB = lbl_803CC5B0;
    } else {
        frameB = (f32)KEY_FRAME(KEY_AT(keys, (keyIdx + 1) * 4));
    }

    if (lastKey) {
        mode = 0;
    } else {
        if (KEY_HAS_WEIGHT(KEY_AT(keys, keyIdx * 4))) {
            weightA = lbl_803CC5B4 - (f32)(u32)KEY_AT(keys, keyIdx * 4)->weight / lbl_803CC5B8;
        } else {
            weightA = lbl_803CC5B0;
        }
        if (KEY_HAS_WEIGHT(KEY_AT(keys, (keyIdx + 1) * 4))) {
            weightB = (f32)(u32)KEY_AT(keys, (keyIdx + 1) * 4)->weight / lbl_803CC5B8;
        } else {
            weightB = lbl_803CC5B4;
        }
        if (state->frame == frameA) {
            mode = 0;
            f30 = weightA;
        } else if (state->frame == frameB) {
            mode = 1;
            f30 = weightB;
        } else {
            mode = 2;
            f30 = weightA + (state->frame - frameA) / (frameB - frameA) * (weightB - weightA);
        }
        if (lbl_803CC5B4 != f30 && lbl_803CC5B0 != f30) {
            mode = 2;
        }
        w24A = (s32)(lbl_803CC5BC * (lbl_803CC5B4 - f30));
        w16A = (s32)(lbl_803CC5C0 * (lbl_803CC5B4 - f30));
        w24B = 0x1000000 - w24A;
        w16B = 0x10000 - w16A;
    }

    if (KEY_USE_OVERRIDE(KEY_AT(keys, keyIdx * 4)) && arg != -1) {
        idxA = arg;
    } else {
        idxA = KEY_AT(keys, keyIdx * 4)->index;
    }
    if (lastKey) {
        arg = idxA;
    } else if (KEY_USE_OVERRIDE(KEY_AT(keys, (keyIdx + 1) * 4)) && arg != -1) {
    } else {
        arg = KEY_AT(keys, (keyIdx + 1) * 4)->index;
    }
    idxB = arg;
    f31 = lbl_803CC5B4 - f30;

    groupOff = 0;
    for (i = 0; i < handle->groupCount; i++, groupOff += sizeof(ShapeGroup)) {
        group = (ShapeGroup*)((u8*)handle->groups + groupOff);
        j = 0;
        bindIdx = 0;
        bindOff = 0;
        entry = group->entries;
        for (; j < group->entryCount; j++) {
            ShapeBinding* found;
            if (!MODE_A_ACTIVE(state) || (((entry->flags & 0x80)) && !MODE_B_ACTIVE(state))) {
                entry = (ShapeEntry*)((u8*)entry + group->stride);
                continue;
            }
            found = NULL;
            do {
                bind = (ShapeBinding*)((u8*)handle->bindings + bindOff);
                if (entry->binding == bind->target && (entry->flags & 0x7F) == (bind->flags & 0x7F)) {
                    found = bind;
                    break;
                }
                bindIdx++;
                bindOff += sizeof(ShapeBinding);
            } while (bindIdx < handle->bindingCount);
            if (found == NULL) {
                break;
            }
            bind = found;
            cnt = entry->elemCount;
            esz = entry->elemSize;
            dst = bind->buffers[(bind->flags >> 7) & 1];
            srcA = entry->sources[idxA];
            srcB = entry->sources[idxB];
            srcOff = 0;
            {
                int elemSize = cnt * esz;
                int r;
                int size;
                if ((entry->flags & 0x80) || lastKey || mode == 0) {
                    for (r = 0; entry->ranges[r].count != 0; r++) {
                        size = entry->ranges[r].count * elemSize;
                        memcpy(dst + entry->ranges[r].start * elemSize, srcA + srcOff, size);
                        srcOff += size;
                    }
                } else {
                  switch (mode) {
                  case 1:
                    for (r = 0; entry->ranges[r].count != 0; r++) {
                        size = entry->ranges[r].count * elemSize;
                        memcpy(dst + entry->ranges[r].start * elemSize, srcB + srcOff, size);
                        srcOff += size;
                    }
                    break;
                  case 2: {
                    int k;
                    int n;
                    if ((entry->flags & 0x7F) == 3) {
                        for (r = 0; entry->ranges[r].count != 0; r++) {
                            for (k = 0; k < entry->ranges[r].count; k++) {
                                u16* d = (u16*)dst + (entry->ranges[r].start + k) * cnt;
                                u16 a = *(u16*)(srcB + srcOff);
                                u16 b = *(u16*)(srcA + srcOff);
                                *d = (s32)((f32)(a & 0xF) * f30 + (f32)(b & 0xF) * f31) & 0xF;
                                *d |= (s32)((f32)(*(u16*)(srcB + srcOff) & 0xF0) * f30 + (f32)(*(u16*)(srcA + srcOff) & 0xF0) * f31) & 0xF0;
                                *d |= (s32)((f32)(*(u16*)(srcB + srcOff) & 0xF00) * f30 + (f32)(*(u16*)(srcA + srcOff) & 0xF00) * f31) & 0xF00;
                                *d |= (s32)((f32)(*(u16*)(srcB + srcOff) & 0xF000) * f30 + (f32)(*(u16*)(srcA + srcOff) & 0xF000) * f31) & 0xF000;
                                srcOff += elemSize;
                            }
                        }
                    } else if (esz == 1) {
                        for (r = 0; entry->ranges[r].count != 0; r++) {
                            for (k = 0; k < entry->ranges[r].count; k++) {
                                u8* d = dst + (entry->ranges[r].start + k) * elemSize;
                                for (n = 0; n < cnt; n++) {
                                    *d++ = (w24B * srcB[srcOff] + w24A * srcA[srcOff] + (lbl_803CBC68 << 24)) / (1 << 24);
                                    srcOff += esz;
                                }
                            }
                        }
                    } else if (esz == 2) {
                        for (r = 0; entry->ranges[r].count != 0; r++) {
                            for (k = 0; k < entry->ranges[r].count; k++) {
                                s16* d = (s16*)dst + (entry->ranges[r].start + k) * cnt;
                                s16* pb = (s16*)(srcB + srcOff);
                                s16* pa = (s16*)(srcA + srcOff);
                                for (n = 0; n < cnt; n++) {
                                    *d++ = (w16B * *pb++ + w16A * *pa++ + (lbl_803CBC68 << 16)) / (1 << 16);
                                    srcOff += esz;
                                }
                            }
                        }
                    }
                    break;
                  }
                  }
                }
            }

            {
                int lo = bind->dims & 0xF;
                int hi = (bind->dims >> 4) & 0xF;
                int type = bind->flags & 0x7F;
                int count = hi * lo;
                VertexArray* va;

                entry = (ShapeEntry*)((u8*)entry + group->stride);
                switch (type) {
                case 0: {
                    u8* blk = skinBlocks + bind->target * 0x44;
                    flushAddr = ((SkinBlock*)blk)->data;
                    flushSize = count * ((SkinBlock*)blk)->count;
                    break;
                }
                case 1:
                    if (hi == 6) {
                        flushAddr = skinMainData;
                    } else {
                        flushAddr = SET_OF(bind)->a0->data;
                    }
                    flushSize = count * SET_OF(bind)->a0->count;
                    break;
                case 2:
                    va = SET_OF(bind)->aC;
                    flushAddr = va->data;
                    flushSize = count * va->count;
                    break;
                case 3:
                    va = SET_OF(bind)->a4;
                    flushAddr = va->data;
                    flushSize = count * va->count;
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    va = (VertexArray*)((u8*)SET_OF(bind)->a8 + (type - 4) * 16);
                    flushAddr = va->data;
                    flushSize = count * va->count;
                    break;
                }
                DCFlushRangeNoSync(flushAddr, flushSize);
            }
        }
    }

    if (state != NULL) {
        state->modeA = state->modeA & (1 << (drawStadiumRelated == 0));
    }
    if (state != NULL) {
        state->modeB = state->modeB & (1 << (drawStadiumRelated == 0));
    }
}
