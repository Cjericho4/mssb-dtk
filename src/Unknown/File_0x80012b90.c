#include "Unknown/File_0x80012b90.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/File_0x80021ca4.h"
#include "Unknown/File_0x80025c58.h"
#include "Unknown/File_0x80025ddc.h"
#include "C3/actor/act.h"
#include "C3/geoPalette/geoPalette.h"

extern void fn_800238E0(void* entries, s32 slot, s32 slot2, void* layout);

extern u8 lbl_803CBC04;
extern u32 lbl_803CBC08;
extern u8 lbl_803CBC0C;
extern u8* lbl_803CBC1C;
extern u8 lbl_803CB7C4[4];
extern u8 hugeAnimStruct[0x3154];
extern u8 lbl_803716B8[0x578];

#define FIELD_U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define FIELD_S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define FIELD_U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FIELD_PTR(p, off) (*(u8**)((u8*)(p) + (off)))

#define RECORD_STRIDE 0xD4
#define RECORD(i) (hugeAnimStruct + (i) * RECORD_STRIDE)
#define SUB_OFFSET 0x140
#define ENTRY_TABLE_OFFSET 0x13C
#define ENTRY_STRIDE 0x90

static inline BOOL attachHandModelTail(u32 tex) {
    u8* p;
    u8* h;
    u8* table;
    u8* a;
    u8* b;
    u8* f;
    u32 off;
    s32 idx;

    if (FIELD_U8(lbl_803716B8, 0x1E8) != 0) {
        return FALSE;
    }
    p = lbl_803CBC1C;
    lbl_803CBC0C = 0;
    h = FIELD_PTR(p, 0);
    for (off = 0; off < 0x10; off += 4) {
        u32 v = FIELD_U32(h, off);
        if (v != 0) {
            FIELD_U32(h, off) = (u32)h + v;
        }
    }

    idx = FIELD_U8(p, 0x60);
    table = FIELD_PTR(hugeAnimStruct, ENTRY_TABLE_OFFSET);
    a = ((u8**)h)[lbl_803CB7C4[0]];
    b = ((u8**)h)[lbl_803CB7C4[1]];
    f = table + idx * ENTRY_STRIDE + 0x34;

    LoadActorLayout(a);
    convertGeometryAndSknHeader(b, NULL);
    haveActLayoutPointToGeoHeader(a, b);
    UpdateTexturePalettePointers((UnkTexPalGeo*)b, (void*)tex);
    fn_800238E0(table, idx, idx, a);
    if (FIELD_PTR(h, 0x8) != NULL) {
        adjustInternalPointers(((u8**)h)[lbl_803CB7C4[2]]);
        ACTActorRelated(((u8**)h)[lbl_803CB7C4[2]], f);
    }
    FIELD_PTR(p, 0x4) = ((u8**)h)[lbl_803CB7C4[3]];
    actRelated(((u8**)h)[lbl_803CB7C4[2]], p + 0x4);
    lbl_803CBC1C = NULL;
    return TRUE;
}

BOOL fn_80012B90(void* actorPtr) {
    u8* actor = actorPtr;
    s8 charSlot = FIELD_S8(actor, 0x252);
    s8 part = FIELD_S8(actor, 0x254);
    u8* sub;

    if (lbl_803CBC04 < 3) {
        sub = RECORD(part * 3) + SUB_OFFSET;
    } else if (lbl_803CBC04 < 6) {
        sub = RECORD(part * 3 + 1) + SUB_OFFSET;
    } else if (lbl_803CBC04 < 9) {
        sub = RECORD(part * 3 + 2) + SUB_OFFSET;
    }

    switch (lbl_803CBC04) {
    case 0:
    case 3:
    case 6: {
        s32 n;
        FIELD_U32(sub, 0xC8) = FIELD_U32(FIELD_PTR(actor, 0x8), 0);
        lbl_803CBC08 = FIELD_U32(sub, 0xC8);
        FIELD_S8(sub, 0xCF) = charSlot;
        if (lbl_803CBC04 == 0) {
            FIELD_U8(sub, 0xD1) = FIELD_U8(sub, 0xD0);
            FIELD_U8(sub, 0xD0) = FIELD_U8(actor, 0x254);
        } else {
            FIELD_U8(sub, 0xD0) = 9;
            FIELD_U8(sub, 0xD1) = 9;
        }
        FIELD_U8(sub, 0xCD) = FIELD_U8(actor, 0x25A);
        FIELD_U8(sub, 0xCE) = FIELD_U8(actor, 0x25B);
        FIELD_U8(sub, 0xCC) = 1;
        n = lbl_803CBC04 / 3 + part * 3;
        lbl_803CBC04 = lbl_803CBC04 + 1;
        FIELD_U8(sub, 0x60) = (u8)(n * 2);
        FIELD_U8(sub, 0xC4) = (u8)(n * 2 + 1);
        break;
    }
    case 1:
    case 2: {
        u32 tex = lbl_803CBC08;
        u32 z = FIELD_U8(sub, 0xCD) == 0;
        if (lbl_803CBC0C == 0 && FIELD_U8(&lbl_803C6CF8, 0x715) == 1) {
            s32 kind;
            u8* ptr;
            if (z == FIELD_U8(sub, 0xCD)) {
                kind = 1 - z;
            } else {
                kind = 3 - z;
            }
            if (z != 0) {
                ptr = sub;
            } else {
                ptr = sub + 0x64;
            }
            lbl_803CBC1C = ptr;
            lbl_803CBC0C = 1;
            loadCharacterHandItem(FIELD_S8(sub, 0xCF), kind, FIELD_PTR(ptr, 0));
        }
        if (attachHandModelTail(tex)) {
            FIELD_U8(sub, 0xCD) = FIELD_U8(sub, 0xCD) == 0;
            lbl_803CBC04 = lbl_803CBC04 + 1;
        }
        break;
    }
    case 4: {
        u32 tex = lbl_803CBC08;
        if (lbl_803CBC0C == 0 && FIELD_U8(&lbl_803C6CF8, 0x715) == 1) {
            lbl_803CBC1C = sub + 0x64;
            lbl_803CBC0C = 1;
            loadCharacterHandItem(FIELD_S8(sub, 0xCF), 1, FIELD_PTR(sub, 0x64));
        }
        if (attachHandModelTail(tex)) {
            lbl_803CBC04 = 5;
        }
        break;
    }
    case 5: {
        u32 tex = lbl_803CBC08;
        if (lbl_803CBC0C == 0 && FIELD_U8(&lbl_803C6CF8, 0x715) == 1) {
            lbl_803CBC1C = sub;
            lbl_803CBC0C = 1;
            loadCharacterHandItem(FIELD_S8(sub, 0xCF), 0, FIELD_PTR(sub, 0));
        }
        if (attachHandModelTail(tex)) {
            lbl_803CBC04 = 6;
        }
        break;
    }
    case 7: {
        u32 tex = lbl_803CBC08;
        if (lbl_803CBC0C == 0 && FIELD_U8(&lbl_803C6CF8, 0x715) == 1) {
            lbl_803CBC1C = sub + 0x64;
            lbl_803CBC0C = 1;
            loadCharacterHandItem(FIELD_S8(sub, 0xCF), 5, FIELD_PTR(sub, 0x64));
        }
        if (attachHandModelTail(tex)) {
            lbl_803CBC04 = 8;
        }
        break;
    }
    case 8: {
        u32 tex = lbl_803CBC08;
        if (lbl_803CBC0C == 0 && FIELD_U8(&lbl_803C6CF8, 0x715) == 1) {
            lbl_803CBC1C = sub;
            lbl_803CBC0C = 1;
            loadCharacterHandItem(FIELD_S8(sub, 0xCF), 4, FIELD_PTR(sub, 0));
        }
        if (attachHandModelTail(tex)) {
            FIELD_PTR(actor, 0x30) = RECORD(part * 3) + SUB_OFFSET;
            lbl_803CBC04 = 0;
            lbl_803CBC08 = 0;
            return TRUE;
        }
        break;
    }
    }
    return FALSE;
}
