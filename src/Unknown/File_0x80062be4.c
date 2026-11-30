#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "HugeAnimStruct.h"
#include "Unknown/File_0x8004c094.h"

// 0x80062BE4-0x80062F38: one translation unit by its .data run (docs/splits.md,
// 2026-11-21): small particle-effect front ends that skip when the stadium flag is set.

extern ParticleBurstParams lbl_80108B90;
extern u16 lbl_80108BE0[];
extern u8 lbl_80108BF0[][0x36];
extern struct {
    u8 _00[0x28];
    u8 _28;
} lbl_80366158;

extern void fn_80032064(Vec* pos);
extern void fn_80032284(Vec* pos);
extern void fn_800324EC(u16 id, s32 kind, s32 kind2, void* params);
extern void fn_8004B1C0(s32 type, void* obj, s32 a, s32 b);
extern void fn_8006C3F8(u8* obj, s32 a, s32 b, f32 frame);

void fn_80062BE4(Vec* pos) {
    if (lbl_80366158._28 != 1) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_80032064(pos);
    }
}

void fn_80062C24(Vec* pos) {
    if (lbl_80366158._28 != 1 && pos != NULL) {
        fn_80032284(pos);
    }
}

// Finds the first effect id of lbl_80108BE0 that the actor's bone table (+0x162) has a slot for.
static inline void spawnSlotBurst(u8* obj) {
    u16* ptr = lbl_80108BE0;
    int i = 0;
    u8* table;

    while (*ptr != 0xFFFF &&
           (u16)((table = (u8*)hugeAnimStruct.objects[(s8)obj[0x254]]) != NULL
                     ? *(u16*)(table + 0x162 + *ptr * 2)
                     : 0xFFFF) == 0xFFFF) {
        ptr++;
        i++;
    }
    if (lbl_80108BE0[i] != 0xFFFF) {
        lbl_80108B90.texture = lbl_803CBD0C;
        fn_800324EC(lbl_80108BE0[i], (s8)obj[0x254], -1, &lbl_80108B90);
    }
}

void fn_80062C60(u8* obj, s32 a, s32 b, f32 frame) {
    if (lbl_80366158._28 != 1) {
        if (frame == 0.5f && lbl_80366158._28 != 1) {
            spawnSlotBurst(obj);
        }
        fn_8006C3F8(obj, a, b, frame);
    }
}

void fn_80062D94(u8* obj) {
    if (lbl_80366158._28 != 1) {
        spawnSlotBurst(obj);
    }
}

void fn_80062E6C(u8* obj, s32 a, s32 b) {
    s32 row = a - 0x28;

    if (lbl_80366158._28 != 1) {
        u8* base = lbl_80108BF0[row];

        fn_8004B1C0((s8)base[(s8)obj[0x252]], obj, a, b);
    }
}

typedef struct SlotEntryList {
    /* 0x00 */ u8 _00[6];
    /* 0x06 */ u16 count;
    /* 0x08 */ u8 _08[0x10];
    /* 0x18 */ u16** items;
} SlotEntryList;

int fn_80062ED4(void* obj, SlotEntryList** list) {
    SlotEntryList* l = *list;
    int i;

    for (i = 0; i < l->count; i++) {
        u8* item = (u8*)l->items[i];

        switch (*(u16*)item) {
        case 'A':
        case 'C':
        case 'E':
        case 'G':
        case 'I':
        case 'K':
            item[0x137] = 2;
            break;
        }
    }
    return 0;
}
