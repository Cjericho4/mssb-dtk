#define SQRT2_LINKAGE static
#include <string.h>
#include "Unknown/spani_default.h"
#include "Unknown/File_0x800acf14.h"
#include "Unknown/File_0x8004cc18.h"
#include "text/text.h"
#include "Unknown/File_0x8000ba3c.h"
#include "Unknown/File_0x80009e94.h"
#include "Unknown/File_0x80052734.h"
#include "Unknown/sprt.h"
#include "text/text_draw_conditional.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/os.h"
#include "Unknown/dvdsys.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/File_0x800c0770.h"

typedef struct UIAnchorQuery {
    /* 0x00 */ u8 _00[0x64];
    /* 0x64 */ Mtx* matrix;
    /* 0x68 */ u8 rgba[4];
    /* 0x6C */ s16* key; // {parent element index, anchorSub}
} UIAnchorQuery;

extern Mtx44 lbl_801F8640;
extern Mtx44 lbl_801F8680;
extern u8 lbl_801F86C0[0x45000];

/* 2D projection matrices: identity, then x/y/z scaled by n / 1280 and z offset by -n, for n = 511, 2 and 256.5. */
Mtx lbl_800F78E0[4] = {
    { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } },
    { { 511.0f / 1280.0f, 0.0f, 0.0f, 0.0f },
      { 0.0f, 511.0f / 1280.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 511.0f / 1280.0f, -511.0f } },
    { { 2.0f / 1280.0f, 0.0f, 0.0f, 0.0f },
      { 0.0f, 2.0f / 1280.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 2.0f / 1280.0f, -2.0f } },
    { { 256.5f / 1280.0f, 0.0f, 0.0f, 0.0f },
      { 0.0f, 256.5f / 1280.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 256.5f / 1280.0f, -256.5f } },
};


s32 lbl_803CB810 = -1;
u32 uiDrawLoopEnd = TEXTURE_TAG_COUNT;

UIRecord* lbl_803CBC9C;
u32 uiDrawLoopStart;
void* lbl_803CBC94;
u8 lbl_803CBC91;
u8 diskReadState;

int fn_80034BCC(UIAnchorQuery* query) {
    UIRecord* child;

    for (child = lbl_803CBC9C->firstChild; child != NULL; child = child->next) {
        if (child->parent->elementIndex == query->key[0] && child->anchorSub == query->key[1]) {
            PSMTXCopy(*query->matrix, (MtxPtr)((u8*)child + 0x78));
            child->unk74[0] = query->rgba[0] * ((u8*)&child->rgba)[0] / 255;
            child->unk74[1] = query->rgba[1] * ((u8*)&child->rgba)[1] / 255;
            child->unk74[2] = query->rgba[2] * ((u8*)&child->rgba)[2] / 255;
            child->unk74[3] = query->rgba[3] * ((u8*)&child->rgba)[3] / 255;
            child->attachedThisFrame = 1;
        }
    }
    return 0;
}

void removeGraphicsElementFromScene(DrawingSceneStruct* node) {
    MenuScene* scene = (MenuScene*)node;
    UIRecord* rec;
    int first = scene->firstHandle;
    int i;
    int j;

    for (i = 0; i < scene->handleCount; i++) {
        rec = (UIRecord*)graphicsRelatedArray[first + i].object;
        if (rec != NULL) {
            rec->flags = 0;
        }
    }
    i += first;
    for (j = first; i < UI_RECORD_COUNT; i++, j++) {
        graphicsRelatedArray[j].object = graphicsRelatedArray[i].object;
        graphicsRelatedArray[j].unk4 = graphicsRelatedArray[i].unk4;
        if (graphicsRelatedArray[j].unk4 != 0) {
            ((MenuScene*)graphicsRelatedArray[j].unk4)->firstHandle = j;
        }
    }
    for (; j < UI_RECORD_COUNT; j++) {
        graphicsRelatedArray[j].object = NULL;
        graphicsRelatedArray[j].unk4 = 0;
    }
}

void addGraphicsElementToScene(DrawingSceneStruct* node, UIRecordDescriptor* descriptors) {
    MenuScene* scene = (MenuScene*)node;
    GraphicsArrayEntry* first;
    int count = 0;
    UIRecordDescriptor* desc;
    int i;
    s32 j;

    for (i = 0; i < UI_RECORD_COUNT; i++) {
        if (graphicsRelatedArray[i].object == NULL) {
            scene->firstHandle = i;
            first = &graphicsRelatedArray[i];
            first->unk4 = (u32)node;
            break;
        }
    }
    desc = descriptors;
    while (1) {
        int handle = count + i;
        UIRecord* rec;
        int parent;

        if (desc->type == UI_DESC_END) break;
        graphicsRelatedArray[handle].object = (TextGraphicsObject*)allocateGraphicsSlot(desc);
        parent = desc->parent;
        rec = (UIRecord*)graphicsRelatedArray[handle].object;
        if (parent == UI_NO_PARENT || count == 0) {
            rec->parent = NULL;
        } else {
            rec->parent = (UIRecord*)first[parent].object;
            rec->next = rec->parent->firstChild;
            rec->parent->firstChild = rec;
        }
        for (j = 0; j < 10; j++) {
            rec->textureOverride[j] = UI_NO_OVERRIDE;
        }
        desc++;
        count++;
    }
    scene->handleCount = count;
}


UIRecord* allocateGraphicsSlot(UIRecordDescriptor* desc) {
    UIRecord* rec;
    s32 i;
    s32 slot;

    for (i = 0; i < UI_RECORD_COUNT; i++) {
        if (menuGraphicsStructures[i].flags == 0) {
            for (slot = 0; slot < 0x360; slot++) {
                if (desc->tag == textureContainerTags[slot]) {
                    break;
                }
            }

            rec = &menuGraphicsStructures[i];
            rec->flags = 1;
            if (desc->type == 1) {
                rec->flags |= UI_FLAG_TEXT;
            }

            rec->rgba = desc->rgba;
            *(u32*)rec->unk74 = desc->rgba;
            rec->elementIndex = desc->elementIndex;
            rec->layer = desc->layer;
            rec->textureSlot = slot;
            rec->pos.x = *(const f32*)&desc->unk4[0];
            rec->pos.y = *(const f32*)&desc->unk4[4];
            rec->pos.z = 0.0f;
            *(f32*)&rec->unk69[3] = *(const f32*)&desc->unk15[3];
            rec->unk69[7] = ((const u8*)desc)[0x1C];
            rec->next = NULL;
            rec->firstChild = NULL;
            rec->anchorSub = desc->anchorSub;
            rec->unk69[8] = ((const u8*)desc)[0x1D];

            if (desc->mode == 2) {
                rec->playMode = UI_PLAY_STOP;
            } else if (desc->mode == 3) {
                rec->playMode = UI_PLAY_FORWARD;
            } else {
                rec->playMode = desc->mode;
                rec->flags |= UI_FLAG_VISIBLE;
            }

            rec->frame = 0;
            rec->rate = 0x10000;
            rec->attachedThisFrame = 0;
            PSMTXIdentity((void*)rec->unkC);

            return rec;
        }
    }

    return NULL;
}

extern f32 lbl_803CBBE0;
extern u8 lbl_803CBBE4;

void fn_8000F534(UIRecord* rec, s32 arg);
void fn_800B24D4(s32 arg);
void fn_800B27DC(void* proj, s32 arg);

void maybeProcessUIUpdates(void) {
    Mtx* mtxTable = lbl_800F78E0;
    UIRecord* rec;
    s32 i;
    s32 j;
    s32 k;
    u16 held;
    Mtx mtxB;
    u32 rgba;
    u8 result;
    LayoutFrameInfo* sub;
    Mtx* baseMtx;
    f32 scale;
    u32 arg6;
    Mtx mtxA;
    u8* part;

    if (g_PadInput[0].hold & INPUT_BUTTON_START) {
        held = *(u16*)((u8*)&g_PadInput + 0x64);
        if (held & 1) {
            if ((s32)uiDrawLoopEnd > (s32)uiDrawLoopStart) {
                uiDrawLoopEnd--;
            }
        } else if (held & 2) {
            if ((s32)uiDrawLoopEnd < 0x360) {
                uiDrawLoopEnd++;
            }
        }
        if (held & 4) {
            if ((s32)uiDrawLoopStart > 0) {
                uiDrawLoopStart--;
            }
        } else if (held & 8) {
            if ((s32)uiDrawLoopStart < (s32)uiDrawLoopEnd) {
                uiDrawLoopStart++;
            }
        }
    }

    fn_8000A094((u32)fn_80034BCC);

    rec = &menuGraphicsStructures[uiDrawLoopStart];
    i = (s32)uiDrawLoopStart;

    for (; i < (s32)uiDrawLoopEnd; rec++, i++) {
        if (rec->flags == 0) {
            continue;
        }
        if (!(rec->flags & UI_FLAG_VISIBLE)) {
            if (rec->flags & UI_FLAG_TEXT) {
                fn_8000F534(rec, 0);
            }
            continue;
        }
        if (rec->parent != NULL && rec->attachedThisFrame == 0) {
            if (rec->flags & UI_FLAG_TEXT) {
                fn_8000F534(rec, 0);
            }
            continue;
        }

        fn_800B24D4(rec->layer);

        if (rec->unk69[7] != 0) {
            fn_800B27DC(lbl_801F8640, 0);
            fn_800B21A8(rec->unk69[8]);
            baseMtx = &mtxTable[0];
        } else {
            fn_800B27DC(lbl_801F8680, 0);
            if (rec->layer == 0x15) {
                baseMtx = &mtxTable[3];
                lbl_803CBBE0 = 256.5f;
                fn_800B216C(GX_TRUE, GX_LEQUAL, GX_FALSE);
            } else {
                if (rec->layer >= 0xf && rec->layer <= 0x16) {
                    lbl_803CBBE0 = 511.0f;
                    baseMtx = &mtxTable[1];
                } else {
                    lbl_803CBBE0 = 2.0f;
                    baseMtx = &mtxTable[2];
                }
                fn_800B21A8(rec->unk69[8]);
            }
        }

        rec->trans.x = rec->pos.x;
        rec->trans.y = rec->pos.y;
        rec->trans.z = rec->pos.z;

        if (rec->unk69[7] != 0) {
            scale = *(f32*)&rec->unk69[3];
            PSMTXScale((void*)rec->unkC, -scale, scale, 1.0f);
            PSMTXInverse(returnFloatFromModeIndex(0)->view, mtxB);
            mtxB[2][3] = 0.0f;
            mtxB[1][3] = 0.0f;
            mtxB[0][3] = 0.0f;
            PSMTXConcat(mtxB, (void*)rec->unkC, (void*)rec->unkC);
            PSMTXTrans(mtxB, rec->trans.x, rec->trans.y, rec->trans.z);
            PSMTXConcat(mtxB, (void*)rec->unkC, (void*)rec->unkC);
            PSMTXConcat(returnFloatFromModeIndex(0)->view, (void*)rec->unkC, (void*)rec->unkC);
            *(u32*)rec->unk74 = rec->rgba;
        } else {
            if (rec->parent == NULL) {
                rec->trans.x = rec->trans.x - (f32)(s32)((u32)((u16*)textureContainerSlots[rec->textureSlot].layout)[0] >> 1);
                rec->trans.y = rec->trans.y - (f32)(s32)((u32)((u16*)textureContainerSlots[rec->textureSlot].layout)[1] >> 1);
                *(u32*)rec->unk74 = rec->rgba;
                PSMTXIdentity(rec->anchor);
            }
            rec->trans.z = 0.0f;
            PSMTXTrans((void*)rec->unkC, rec->trans.x, rec->trans.y, 0.0f);
            PSMTXConcat(rec->anchor, (void*)rec->unkC, (void*)rec->unkC);
        }

        lbl_803CBBE4 = rec->unk69[7];
        rgba = *(u32*)rec->unk74;

        for (j = 0; j < 10; j++) {
            if (rec->textureOverride[j] != UI_NO_OVERRIDE) {
                part = *(u8**)(*(u8**)(*(u8**)((u8*)textureContainerSlots[rec->textureSlot].layout + 8) + rec->elementIndex * 4 + 8) + j * 4 + 8);
                sub = (LayoutFrameInfo*)(part + 4);
                fn_8000CC4C(textureContainerSlots[rec->textureSlot].layout, part, &rec->textureOverride[j],
                            (u32)&sub->textureIndex - (u32)sub, sizeof(sub->textureIndex));
            }
        }

        if (rec->parent == NULL) {
            PSMTXConcat(*baseMtx, (void*)rec->unkC, mtxA);
        } else {
            PSMTXCopy((void*)rec->unkC, mtxA);
        }

        lbl_803CBC9C = rec;
        if (!(rec->flags & UI_FLAG_TEXT)) {
            result = handleUIAction(&rec->frame, textureContainerSlots[rec->textureSlot].layout, rec->elementIndex, mtxA, 0, rgba, &arg6,
                                    textureContainerSlots[rec->textureSlot].textures);
            rec->unk69[0] = result;
        }

        rec->attachedThisFrame = 0;
        if (rec->playMode == UI_PLAY_FORWARD) {
            switch (rec->unk69[0]) {
            case 0:
                rec->frame += rec->rate;
                break;
            case 1:
                rec->frame = 0;
                break;
            case 2:
            case 3:
                break;
            default:
                rec->frame += rec->rate;
                break;
            }
        } else if (rec->playMode == UI_PLAY_BACKWARD) {
            if (rec->frame > rec->rate) {
                rec->frame -= rec->rate;
            } else {
                rec->frame = 0;
            }
        }

        if (rec->flags & UI_FLAG_TEXT) {
            fn_8000F534(rec, 1);
        }
    }

    k = 1;
    do {
        fn_800B24D4(k);
        fn_800B21A8(0);
        DrawTextOnCondition(k);
        k++;
    } while (k < 9);
    fn_800B24D4(2);
}

void fn_80011140(void);
extern Unk803C5F74 lbl_803C5F74;

void fn_800356B8(void) {
    int i;

    for (i = 0; i < UI_RECORD_COUNT; i++) {
        menuGraphicsStructures[i].parent = NULL;
        menuGraphicsStructures[i].next = NULL;
        menuGraphicsStructures[i].firstChild = NULL;
        menuGraphicsStructures[i].flags = 0;
        PSMTXIdentity((MtxPtr)menuGraphicsStructures[i].unkC);
        graphicsRelatedArray[i].object = NULL;
        graphicsRelatedArray[i].unk4 = 0;
    }
    fn_80011140();
    lbl_803C5F74.unk00 = 0;
}

static inline s8 findEmptyTextureContainerSlot(void) {
    u8 i;

    i = 0;
    while (1) {
        if (textureContainerSlots[i].buffer == NULL) {
            return i;
        }
        i++;
        if (i >= TEXTURE_SLOT_COUNT) {
            return -1;
        }
    }
}

void fn_80035750(void* buffer, TextureHeader* textures, s32 id) {
    int slot = findEmptyTextureContainerSlot();

    if (slot == -1) {
        OSReport(" SabNo = %d not to add  \n", slot);
        OSPanic("spani_default.c", 0x49C, "gasSpani No Empty \n");
    }
    textureContainerTags[slot] = id;
    textureContainerSlots[slot].buffer = buffer;
    textureContainerSlots[slot].textures = textures;
    textureContainerSlots[slot].layout = buffer;
    convertTextureHeader(textureContainerSlots[slot].textures);
    fn_8000B9C8(textureContainerSlots[slot].layout);
}

s32 diskReadRelated(void *arg0, s32 arg1) {
    u8 loaded = 0;

    if (diskReadState == 2) {
        diskReadState = 0;
        lbl_803CBC94 = NULL;
        lbl_803CB810 = -1;
    }

    switch (diskReadState) {
    case 0:
        lbl_803CBC91 = findEmptyTextureContainerSlot();
        if (lbl_803CBC91 == -1) {
            OSReport(" SabNo = %d not to add  \n", lbl_803CBC91);
            OSPanic("spani_default.c", 0x45A, "gasSpani No Empty \n");
        }
        textureContainerTags[lbl_803CBC91] = (u8)arg1;
        textureContainerSlots[lbl_803CBC91].buffer = ARAMTransfer(arg0, 0, 0, 0);
        lbl_803CBC94 = arg0;
        lbl_803CB810 = (u8)arg1;
        diskReadState += 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] == 1) {
            TextureContainerSlot *cur = textureContainerSlots;
            u8 *buf;
            void **layout;

            cur += lbl_803CBC91;
            buf = cur->buffer;
            layout = &cur->layout;
            cur->textures = (TextureHeader *)(buf + *(u32 *)buf);
            *layout = buf + *((u32 *)buf + 1);
            convertTextureHeader(cur->textures);
            fn_8000B9C8(*layout);
            loaded = 1;
            diskReadState = diskReadState + 1;
        }
        break;
    }

    return loaded;
}

static inline int findTextureContainerSlot(int id) {
    int i;

    /* The scan bound is 0x360 entries, well past TEXTURE_SLOT_COUNT. */
    for (i = 0; i < 0x360; i++) {
        if (id == textureContainerTags[i]) {
            return i;
        }
    }
    return -1;
}

void fn_80035A00(void) {
    int id;
    int slot;

    for (id = 0; id < 0x19; id++) {
        if ((u32)id > 1) {
            slot = findTextureContainerSlot(id);
            if (slot != -1) {
                textureContainerTags[slot] = -1;
                textureContainerSlots[slot].buffer = NULL;
                textureContainerSlots[slot].textures = NULL;
                textureContainerSlots[slot].layout = NULL;
                PSMTXIdentity(textureContainerSlots[slot].mtx);
            }
        }
    }
}

void fn_80035B50(int id) {
    int slot = findTextureContainerSlot(id);

    if (slot != -1) {
        textureContainerTags[slot] = -1;
        fn_800ACFB0(textureContainerSlots[slot].buffer);
        textureContainerSlots[slot].buffer = NULL;
        textureContainerSlots[slot].textures = NULL;
        textureContainerSlots[slot].layout = NULL;
        PSMTXIdentity(textureContainerSlots[slot].mtx);
    }
}

void unregisterObjectByID(int id) {
    int slot = findTextureContainerSlot(id);

    if (slot != -1) {
        textureContainerTags[slot] = -1;
        textureContainerSlots[slot].buffer = NULL;
        textureContainerSlots[slot].textures = NULL;
        textureContainerSlots[slot].layout = NULL;
        PSMTXIdentity(textureContainerSlots[slot].mtx);
    }
}

#define ICON_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (i)].object)

int fn_80035DD4(int id) {
    int i;

    for (i = 0; i < 0x360; i++) {
        if (id == textureContainerTags[i]) {
            return i;
        }
    }
    return -1;
}

void fn_80035ED0(int handle) {
    menuGraphicsStructures[handle].flags = 0;
}

void fn_80035EEC(int frame, int handle) {
    if (menuGraphicsStructures[handle].frame > (u32)(frame << 16)) {
        menuGraphicsStructures[handle].frame = frame << 16;
        menuGraphicsStructures[handle].playMode = 0;
    }
}

u8* fn_80035F20(int id, int handle, u16 index, s16 partSel) {
    int slot = findTextureContainerSlot(id);
    u8* elem;
    u32* partPtr;
    u8* part;
    u8* rec;
    u32 n;
    s32 cnt;

    if (slot == -1) {
        OSPanic("spani_default.c", 0x31C, "It is a number not registered. \n");
    }
    elem = (u8*)(menuGraphicsStructures[handle].elementIndex * 4 + 8);
    elem = *(u8**)(*(u8**)((u8*)textureContainerSlots[slot].layout + 8) + (u32)elem);
    n = *(u32*)elem - 1;
    partPtr = (u32*)(elem + n * 4 + 8);
    if (partSel == -1) {
        part = (u8*)*partPtr;
        cnt = *(u16*)part;
        rec = part + cnt * 0x50 + 4;
        do {
            rec -= 0x50;
        } while (--cnt != 0);
        return rec + index * 0x50;
    }
    do {
        part = (u8*)*partPtr;
        partPtr--;
        cnt = *(u16*)part;
        rec = part + cnt * 0x50 + 4;
        do {
            if (n == partSel) {
                goto found;
            }
            rec -= 0x50;
        } while (--cnt != 0);
    } while (--n != 0);
found:
    if (cnt != 0) {
        do {
            rec -= 0x50;
        } while (--cnt != 0);
    }
    return rec;
}

void fn_80036134(void* scene, int handle, u32 part, int handle2) {
    LayoutFrameInfo info;
    UIRecord* rec = ICON_RECORD(scene, handle);

    fn_8000CEF0(textureContainerSlots[rec->textureSlot].layout, rec->elementIndex, part, rec->frame >> 16, &info);
    {
        s16 x = info.x;
        s16 y = info.y;
        ICON_RECORD(scene, handle2)->pos.x = x;
        ICON_RECORD(scene, handle2)->pos.y = y;
    }
}

u32 fn_80036214(void* scene, int handle, u32 part, int frame) {
    LayoutFrameInfo info;
    UIRecord* rec = ICON_RECORD(scene, handle);

    fn_8000CEF0(textureContainerSlots[rec->textureSlot].layout, rec->elementIndex, part, frame, &info);
    return info.color;
}

void fn_80036270(void* scene, int handle, u32 part, int frame, s16* outX, s16* outY) {
    LayoutFrameInfo info;
    UIRecord* rec = ICON_RECORD(scene, handle);

    fn_8000CEF0(textureContainerSlots[rec->textureSlot].layout, rec->elementIndex, part, frame, &info);
    *outX = info.x;
    *outY = info.y;
}

void fn_800362F0(void* scene, int handle) {
    s32 i;

    for (i = 0; i < 10; i++) {
        ICON_RECORD(scene, handle)->textureOverride[i] = UI_NO_OVERRIDE;
    }
}

#define ICON_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (i)].object)

void load_Icon(void* scene, int handle, u32 part, u32 element, int frame) {
    LayoutFrameInfo info;
    u16 texture;
    u16* overrides;

    if (part < 10) {
        if (fn_8000CEF0(textureContainerSlots[ICON_RECORD(scene, handle)->textureSlot].layout, element, 0, frame, &info)) {
            texture = info.textureIndex;
        } else {
            texture = 0;
        }
        overrides = ICON_RECORD(scene, handle)->textureOverride;
        overrides[part] = texture;
    }
}

#define ICON_RECORD(scene, i) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(scene))->firstHandle + (i)].object)

void setIndicatorSlotState(DrawingSceneStruct* node, int slot, int handle, int elementBase, int state) {
    u16 texture;
    LayoutFrameInfo info;
    UIRecord* record;
    u16 element;
    int slotIndex;
    u8* part;
    LayoutFrameInfo* sub;

    record = ICON_RECORD(node, slot);
    element = record->elementIndex;
    slotIndex = record->textureSlot;
    if (fn_8000CEF0(textureContainerSlots[slotIndex].layout, elementBase, 0, state, &info)) {
        texture = info.textureIndex;
    } else {
        texture = 0;
    }
    handle = handle * 4 + 8;
    part = *(u8**)(*(u8**)(*(u8**)((u8*)textureContainerSlots[slotIndex].layout + 8) + element * 4 + 8) + handle);
    sub = (LayoutFrameInfo*)(part + 4);
    fn_8000CC4C(textureContainerSlots[slotIndex].layout, part, &texture,
                (u32)&sub->textureIndex - (u32)sub, sizeof(sub->textureIndex));
}

void fn_8003656C(DrawingSceneStruct* node, int slot, int handle, int elementBase, int state) {
    void* layout;
    LayoutFrameInfo* sub;
    u8* part;
    int slotIndex;
    u16 element;
    UIRecord* record;
    LayoutFrameInfo info;
    u32 color;
    record = ICON_RECORD(node, slot);
    element = record->elementIndex;
    slotIndex = record->textureSlot;
    if (fn_8000CEF0(layout = textureContainerSlots[slotIndex].layout, elementBase, 0, state, &info)) {
        color = info.color;
    } else {
        color = 0;
    }
    handle = handle * 4 + 8;
    part = *(u8**)(*(u8**)(*(u8**)((u8*)textureContainerSlots[slotIndex].layout + 8) + element * 4 + 8) + handle);
    sub = (LayoutFrameInfo*)(part + 4);
    fn_8000CC4C(layout, part, &color, (u32)&sub->color - (u32)sub, sizeof(sub->color));
}

void fn_8003664C(int id, int handle, u16 value, s32 partSel) {
    u8* rec;
    u32 n;
    u32* partPtr;
    u8* elem;
    u8* part;
    int slot = findTextureContainerSlot(id);
    s32 cnt;

    if (slot == -1) {
        OSPanic("spani_default.c", 0x15E, "It is a number not registered. \n");
    }
    elem = (u8*)(menuGraphicsStructures[handle].elementIndex * 4 + 8);
    elem = *(u8**)(*(u8**)((u8*)textureContainerSlots[slot].layout + 8) + (u32)elem);
    n = *(u32*)elem - 1;
    partPtr = (u32*)(elem + n * 4 + 8);
    do {
        part = (u8*)*partPtr;
        partPtr--;
        cnt = *(u16*)part;
        rec = part + cnt * 0x50 + 4;
        do {
            rec -= 0x50;
            cnt--;
            if (rec[4] != 0 && n == partSel) {
                *(u16*)(rec + 6) = value;
            }
        } while (cnt != 0);
    } while (--n != 0);
}

u16 fn_80036824(int id, int handle, u16 index) {
    int slot = findTextureContainerSlot(id);
    s32 n;
    u32* partPtr;
    u8* rec;
    u8* elem;
    u8* part;
    s32 cnt;

    if (slot == -1) {
        OSPanic("spani_default.c", 0x12A, "It is a number not registered. \n");
    }
    elem = *(u8**)(*(u8**)((u8*)textureContainerSlots[slot].layout + 8) + handle * 4 + 8);
    n = *(u32*)elem;
    n--;
    partPtr = (u32*)(elem + n * 4 + 8);
    do {
        part = (u8*)*partPtr;
        partPtr--;
        cnt = *(u16*)part;
        rec = part + cnt * 0x50 + 4;
        do {
            cnt--;
            rec -= 0x50;
            if (cnt == index) {
                return *(u16*)(rec + 6);
            }
        } while (cnt != 0);
    } while (--n != 0);
    return 0;
}

extern u8 lbl_80366188[];

/* .bss of this unit; defined here so MWCC emits them in address order. */
Mtx44 lbl_801F8640;
Mtx44 lbl_801F8680;
u8 lbl_801F86C0[0x45000];
s16 textureContainerTags[TEXTURE_TAG_COUNT];

void fn_800369DC(f32 scale) {
    f32 inv;

    if (0.0f != scale) {
        inv = 1.0f / scale;
        C_MTXFrustum((f32(*)[4])lbl_801F8640, -0.175f * inv, 0.175f * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
    }
}

void fn_800B2854(void* a, s32 b, void* c, s32 d, s32 e, s32* f, s32 g);
void fn_800B27A4(s32 a);
void fn_800B0D38(s32 a, s32 b);
extern f32 lbl_803CBBDC;

void fn_80036A3C(void) {
    s32 arr[0x17];
    s32 i;

    C_MTXFrustum((f32(*)[4])lbl_801F8680, -0.175f, 0.175f, -0.25f, 0.25f, 1.0f, 512.0f);
    for (i = 0; i < 0x17; i++) {
        switch (i) {
        case 12:
            arr[i] = 9;
            break;
        case 11:
            arr[i] = 0xA;
            break;
        case 10:
        case 13:
        case 14:
            arr[i] = 0xB;
            break;
        case 0:
            arr[i] = 0xD;
            break;
        default:
            arr[i] = 0xC;
            break;
        }
    }
    fn_800B2854(lbl_801F86C0, 0x45000, lbl_801F8680, 0, 0x17, arr, 0);
    fn_800B27A4(10);
    for (i = 0xD; i < 0x17; i++) {
        fn_800B0D38(i, 2);
    }
    for (i = 0; i < UI_RECORD_COUNT; i++) {
        textureContainerTags[i] = -1;
    }
    lbl_803CBBE4 = 0;
    lbl_803CBBE0 = 2.0f;
    lbl_803CBBDC = 1280.0f;
    memset(menuGraphicsStructures, 0, sizeof(menuGraphicsStructures));
    *(u32*)(lbl_80366188 + 0x84) = 0;
    *(u32*)(lbl_80366188 + 0x88) = 0;
}

/* Copies the 0x17 per-pass sizes from src to dst and rebalances dst so the passes
 * total 0x22800. Over budget: shrinks the smallest non-zero passes first, falling
 * back to 0x1800 per pass, and returns TRUE. Under budget: spreads the spare space
 * in multiples of 32, with the remainder going to pass 0. */
BOOL fn_80036C88(s32* src, s32* dst) {
    s32 i;
    s32 sum;
    s32 diff;
    s32 over;
    s32 minVal;
    s32 minIdx;
    s32 take;

    memcpy(dst, src, 0x17 * sizeof(s32));
    sum = 0;
    for (i = 0; i < 0x17; i++) {
        sum += src[i];
    }
    diff = 0x22800 - sum;
    if (diff < 0) {
        over = -diff;
        do {
            minVal = 0x7FFFFFFF;
            for (i = 0; i < 0x17; i++) {
                if (dst[i] != 0 && minVal >= dst[i]) {
                    minIdx = i;
                    minVal = dst[i];
                }
            }
            take = dst[minIdx];
            if (over <= take) {
                take = over;
            }
            dst[minIdx] -= take;
            over -= take;
            if (over <= 0) {
                break;
            }
        } while (take != 0);
        if (over != 0) {
            for (i = 0; i < 0x17; i++) {
                dst[i] = 0x1800;
            }
        }
        return TRUE;
    }
    if (diff != 0) {
        sum = diff / 0x17 / 32 * 32;
        for (i = 0; i < 0x17; i++) {
            dst[i] += sum;
        }
        diff -= sum * 0x17;
        dst[0] += diff;
    }
    return FALSE;
}
