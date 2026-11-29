#include "menus/gap_5597C.h"
#include "menus/rep_10C0.h"
#include "menus/gap_4B1AC.h"
#include "menus/gap_1B1BC.h"
#include "UnknownHeaders.h"

extern s16 lbl_2_data_1FD84[];
extern void fn_8001F228(void);
extern void fn_80021410(void);
extern void fn_80035B50(s32);
#include "game/rep_3448.h"
/* Declared as in gap_33E70.c; Unknown/gap_80035DD4.h carries a conflicting view of lbl_80371C30. */
extern void fn_80036134(DrawingSceneStruct* scene, s32 index, s32 list, s32 target);
extern void fn_800363D8(DrawingSceneStruct* scene, s32 index, s32 enabled, s32 value, s32 order);
extern s32 fn_8000F988(DrawingSceneStruct* scene, s32 id, u16 unk6, s32 a, s32 b, s32 flag8);
extern void fn_8000FE08(s32 index, s32 table, s32 value);
extern s32 fn_80036214(DrawingSceneStruct* scene, s32 index, s32 a, s32 b);
extern s16 lbl_2_data_1FBB4[];

// .text:0x0005597C size:0xC4
s32 fn_2_5597C(void) {
    s32 value = lbl_2_bss_1A824C->unk1976FE + lbl_2_bss_1A824C->unk1976FA;
    s32 result;
    if (value < 26) result = 0;
    else if (value < 52) result = 1;
    else if (value < 106) result = 2;
    else if (value < 140) result = 3;
    else if (value < 145) result = 4;
    else if (value < 193) result = 5;
    else if (value < 195) result = 6;
    else if (value < 196) result = 7;
    else if (value < 210) result = 8;
    else if (value < 213) result = 9;
    else result = 10;
    return result;
}

// .text:0x00055A40 size:0x94
void fn_2_55A40(void) {
    lbl_2_bss_1A824C->flag1972BC = 1;
    fn_2_4E7EC();
    fn_8001F228();
    fn_80021410();
    fn_800ACFB0(lbl_800EF808.files[4]);
    fn_80035B50(10);
    if (lbl_80366B18.tables[2] != 0) {
        fn_800ACFB0(lbl_80366B18.tables[2]);
        lbl_80366B18.tables[2] = 0;
    }
    lbl_2_bss_1A823C->unk34 = 0;
}

// .text:0x00055AD4 size:0x188
// Slot state machine: hides the object (0); on 2, 8 or 17 shows it at frame unk_0x197822 when the current lbl_2_data_1FD84 count is above 1; from state 5 hides it after a 10-frame countdown.
void fn_2_55AD4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 8:
    case 17:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A824C->unk_0x197822 << 16;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 10;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00055C5C size:0x17C
/* Show the selected menu entry label when it has multiple choices, then hide it on command. */
void fn_2_55C5C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: case 8: case 0x11: {
        s32 value = lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE];
        if (value > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = (value - 1) << 16;
        }
        slot->state = 0x25;
        break;
    }
    case 5:
        slot->timer = 10;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00055DD8 size:0x200
// Slot state machine: hides the object (0); on 2, 8 or 17 plays it, rewound and shown when the current lbl_2_data_1FD84 count is above 1; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_55DD8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 8:
    case 17:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        }
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 7;
        }
        break;
    case 7:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x00055FD8 size:0x188
// Slot state machine: hides the object (0); on 2 or 8 shows it (both arms of the lbl_2_data_1FD84 count test do the same); from state 5 hides it after a 10-frame countdown.
void fn_2_55FD8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 8:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 10;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00056160 size:0x260
// Slot state machine: hides the object (0); on 2 or 8 plays it from frame 0 when the current lbl_2_data_1FD84 count is above 1, else sets it playing backwards; 5 plays it out (or just hides it when the count is 1 or less), 6 stops it at frame 0, 7 hides it.
void fn_2_56160(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 8:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        }
        slot->state = 0x25;
        break;
    case 5:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] > 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            slot->state = 6;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 7;
        }
        break;
    case 7:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x000563C0 size:0x2C8
// Slot state machine for a textured slot, as fn_2_5699C but showing entry unk_0x197822 + lbl_2_data_1FBB4[unk1976FE + unk1976FA]; always clears the entry's dirty flag, sets its unk_0x30 and copies unk_0x12 into the low byte of field_0x58.
void fn_2_563C0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s16 entry;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    entry = lbl_2_bss_1A824C->unk_0x197822 + lbl_2_data_1FBB4[lbl_2_bss_1A824C->unk1976FE + lbl_2_bss_1A824C->unk1976FA];
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, lbl_2_data_1FBB4[0], 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 3;
        break;
    case 3:
        slot->unk_0x12 += (0xFF - slot->unk_0x12) / 4;
        slot->unk_0x12++;
        if (slot->unk_0x12 > 0xFF) slot->unk_0x12 = 0xFF;
        if (slot->unk_0x12 >= 0xFF) slot->state = 0x25;
        break;
    case 0x25:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 0;
    lbl_80366B18.entries[slot->unk_0x14].unk_0x30 = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00056688 size:0x314
// Slot state machine for a textured list row, as fn_2_5699C but showing entry (unk1976FE + unkA) modulo unk_0x19772E; every frame it takes its colour (upper 24 bits of field_0x58) from fn_80036214, 0x25 for the row selected by unk1976FA and 0x26 for the others, clears the entry's dirty flag and copies unk_0x12 into the low byte.
void fn_2_56688(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s16 entry;
    s32 colour;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    entry = (lbl_2_bss_1A824C->unk1976FE + slot->unkA) % lbl_2_bss_1A824C->unk_0x19772E;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, 0, 1);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 3;
        break;
    case 3:
        slot->unk_0x12 += (0xFF - slot->unk_0x12) / 4;
        slot->unk_0x12++;
        if (slot->unk_0x12 > 0xFF) slot->unk_0x12 = 0xFF;
        if (slot->unk_0x12 >= 0xFF) slot->state = 0x25;
        break;
    case 0x25:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        break;
    }
    if (slot->unkA == lbl_2_bss_1A824C->unk1976FA) {
        colour = fn_80036214(scene, 0x25, 0, 1);
    } else {
        colour = fn_80036214(scene, 0x26, 0, 0);
    }
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & 0xFF) | (colour & ~0xFF);
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 0;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x0005699C size:0x298
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 2, entry 0); 2 and the idle state (0x25) point it at entry unk1976FE + unk1976FA; 3 eases alpha unk_0x12 up to 255; 5 hides it and 6 eases the alpha back to 0. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_5699C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s16 entry;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    entry = lbl_2_bss_1A824C->unk1976FE + lbl_2_bss_1A824C->unk1976FA;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, 0, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 3;
        break;
    case 3:
        slot->unk_0x12 += (0xFF - slot->unk_0x12) / 4;
        slot->unk_0x12++;
        if (slot->unk_0x12 > 0xFF) slot->unk_0x12 = 0xFF;
        if (slot->unk_0x12 >= 0xFF) slot->state = 0x25;
        break;
    case 0x25:
        fn_8000FE08(slot->unk_0x14, 2, entry);
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00056C34 size:0x258
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 2, entry 0x213); 2 points it at entry 0x213 + unkA and shows it; 3 eases alpha unk_0x12 up to 255; 5 hides it and 6 eases the alpha back to 0. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_56C34(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, 0x213, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, slot->unkA + 0x213);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 3;
        break;
    case 3:
        slot->unk_0x12 += (0xFF - slot->unk_0x12) / 4;
        slot->unk_0x12++;
        if (slot->unk_0x12 > 0xFF) slot->unk_0x12 = 0xFF;
        if (slot->unk_0x12 >= 0xFF) slot->state = 0x25;
        break;
    case 0x25:
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00056E8C size:0x258
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 2, entry 0x215); 2 points it at entry 0x215 + unkA and shows it; 3 eases alpha unk_0x12 up to 255; 5 hides it and 6 eases the alpha back to 0. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_56E8C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, 0x215, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, slot->unkA + 0x215);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 3;
        break;
    case 3:
        slot->unk_0x12 += (0xFF - slot->unk_0x12) / 4;
        slot->unk_0x12++;
        if (slot->unk_0x12 > 0xFF) slot->unk_0x12 = 0xFF;
        if (slot->unk_0x12 >= 0xFF) slot->state = 0x25;
        break;
    case 0x25:
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x000570E4 size:0x1B0
// Slot state machine: hides the object (0); 2 rewinds, shows and plays it and, like every idle frame (0x25), points list 0x1C at entry unk_0x1976F4 through fn_80036134; 5 hides it.
void fn_2_570E4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_80036134(scene, 0x1C, lbl_2_bss_1A824C->unk_0x1976F4, 0x1A);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x1C, lbl_2_bss_1A824C->unk_0x1976F4, 0x1A);
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    }
}

// .text:0x00057294 size:0x2B8
// Slot state machine: 0 hides the object, links list 0x1B entry unkA to unkA + 15, queues sound 0x15 for unkA and arms a delay of unkA frames; 2 plays it after the delay, 3 stops it at frame 5; while idle (0x25) the slot selected by unk_0x1976F4 plays up to frame 15 and the others back to 5; 5 rewinds it playing backwards.
void fn_2_57294(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        fn_80036134(scene, 0x1B, slot->unkA, slot->unkA + 15);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        fn_800363D8(scene, slot->index, 1, 0x15, slot->unkA);
        slot->timer = slot->unkA;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 3;
        }
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk_0x1976F4 == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 15) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 15 << 16;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            }
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        slot->state = 0x26;
        break;
    }
}

// .text:0x0005754C size:0x1D8
// Slot state machine: 0 hides the object with playback on; 2 shows it from frame 0 and, like every idle frame (0x25), points list 0x1D at entry unk1976FA through fn_80036134; 5 hides it.
void fn_2_5754C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_80036134(scene, 0x1D, lbl_2_bss_1A824C->unk1976FA, 0xE);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 3: break;
    case 0x25:
        fn_80036134(scene, 0x1D, lbl_2_bss_1A824C->unk1976FA, 0xE);
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    }
}

// .text:0x00057724 size:0x148
void fn_2_57724(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x0005786C size:0x148
void fn_2_5786C(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x000579B4 size:0x244
// Slot state machine: hides the object (0); 2 plays it; on 2 and every idle frame (0x25) it is visible only while the current lbl_2_data_1FD84 count is 2 or more; 5 hides it.
void fn_2_579B4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] >= 2) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_data_1FD84[lbl_2_bss_1A824C->unk1976FA + lbl_2_bss_1A824C->unk1976FE] >= 2) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    }
}

// .text:0x00057BF8 size:0x358
// Slot state machine: hides the object (0); 2 shows it from frame 0, links list 0x1E entry unkA to unkA + 5 and plays it; 3 stops it at frame 20 if unk1976FA selects slot unkA, else at 10; while idle (0x25) the selected slot plays up to 20 and the others back to 10; 5 plays it out and 6 rewinds it at frame 0.
void fn_2_57BF8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        fn_80036134(scene, 0x1E, slot->unkA, slot->unkA + 5);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 3;
        break;
    case 3:
        if (lbl_2_bss_1A824C->unk1976FA == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 20) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 20 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 0x25;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 0x25;
            }
        }
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk1976FA == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 20) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 20 << 16;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 10) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        break;
    }
}

// .text:0x00057F50 size:0x148
void fn_2_57F50(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00058098 size:0x148
void fn_2_58098(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x000581E0 size:0x148
void fn_2_581E0(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00058328 size:0x148
void fn_2_58328(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 1;
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 4;
        item->state = 0x26;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00058470 size:0xA0
void fn_2_58470(s32 unused, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0: slot->state = 0x26; break;
    case 1: break;
    case 2: slot->state = 0x25; break;
    case 5: break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00058510 size:0x2C
void fn_2_58510(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x0005853C size:0x2BC
void fn_2_5853C(void) {
    return;
}

// .text:0x000587F8 size:0xFA4
void fn_2_587F8(void) {
    return;
}
