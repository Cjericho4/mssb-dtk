#include "menus/gap_33E70.h"
#include "menus/rep_1028.h"
#include "menus/gap_92394.h"
extern void fn_80062890(s32 id);
/* gap_80067AC8.h has conflicting shared-global views in this unit. */
extern u8 fn_8006862C(s32 id, s32 mode);
#include "menus/gap_3C03C.h"
#include "menus/gap_1B1BC.h"
#include "game/rep_3448.h"
#include "menus/gap_4B1AC.h"
#include "menus/rep_0B08.h"
#include "menus/rep_10C0.h"
/* Declared as in gap_71EC4.c / rep_0788.c; the owning headers (Unknown/gap_8000F8F4.h, gap_80035DD4.h) carry
   views of lbl_80371C30 and lbl_80366B18 that conflict with this unit's. */
extern void fn_800363D8(DrawingSceneStruct* scene, s32 index, s32 enabled, s32 value, s32 order);
extern s32 fn_8000F988(DrawingSceneStruct* scene, s32 id, u16 unk6, s32 a, s32 b, s32 flag8);
extern void fn_8000FE08(s32 index, s32 table, s32 value);
extern void fn_80036134(DrawingSceneStruct* scene, s32 index, s32 list, s32 target);
extern s16 lbl_2_data_C924[][12];
extern s16 lbl_2_data_C8F8[];
extern s16 lbl_2_data_C904[];

// .text:0x00033E70 size:0x1F0
// Slot state machine: hides the object (0); 2 plays it and queues sound 0x2E with the lbl_2_data_C924 entry for slot unkA and column unk_0x19785B (state unchanged); 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_33E70(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        fn_800363D8(scene, slot->index, 1, 0x2E, lbl_2_data_C924[slot->unkA][lbl_2_bss_1A824C->unk_0x19785B]);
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

// .text:0x00034060 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_34060(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00034214 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and in state 5
// stops and hides it after a 41-frame countdown.
void fn_2_34214(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 41;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0003439C size:0x188
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and in state 5
// stops and hides it after a 41-frame countdown.
void fn_2_3439C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 41;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00034524 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_34524(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000346D8 size:0x16C
/* Show a scripted pane, or hide it after a 41-frame countdown. */
void fn_2_346D8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 41;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00034844 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_34844(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000349F8 size:0x1D4
// Slot state machine: hides the object (0); 2 rewinds it, queues sound 0xCD for the previous stage (unk4415 - 1) and plays it; from state 5 stops and hides it after a 3-frame countdown.
void fn_2_349F8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        fn_800363D8(scene, slot->index, 1, 0xCD, lbl_2_bss_1A8248->unk4415 - 1);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 3;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00034BCC size:0x1A4
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in state 5
// stops and hides it after a 3-frame countdown.
void fn_2_34BCC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 3;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00034D70 size:0x1FC
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x306); 2 sets the entry value for the stage (0x305 + unk4415) and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_34D70(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x306, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A8248->unk4415 + 0x305);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
        slot->state = 3;
        break;
    case 3:
        slot->state = 0x25;
        break;
    case 0x25:
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00034F6C size:0x11C
void fn_2_34F6C(DrawingSceneStruct* scene, Rep0788Item* item) {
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
        item->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x00035088 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_35088(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0003523C size:0x1C0
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x312); 2 shows it and marks the entry dirty; 5 hides it. Always copies unk_0x12 into the low byte of field_0x58.
void fn_2_3523C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x312, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
        slot->state = 3;
        break;
    case 3:
        slot->state = 0x25;
        break;
    case 0x25:
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    }
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x000353FC size:0x358
// Slot state machine: hides the object (0); 2 plays it from frame 0 and 3 waits for frame 5; while idle (0x25) it settles at frame 5 or 10 by unk_0x1976DA; 5 reverses it, 6 stops it at frame 0 or 15, 7 hides it.
void fn_2_353FC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk_0x1976DA == 0) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            }
        }
        break;
    case 5:
        if (lbl_2_bss_1A824C->unk_0x1976DA == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        }
        slot->state = 6;
        break;
    case 6:
        if (lbl_2_bss_1A824C->unk_0x1976DA == 0) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 7;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 15) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 7;
            }
        }
        break;
    case 7:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00035754 size:0x10C
void fn_2_35754(DrawingSceneStruct* scene, Rep0788Item* item) {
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
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 0;
        item->state = 0x25;
        break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00035860 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_35860(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00035A14 size:0x3A0
// Slot state machine: hides the object (0); 2 queues sound 0xCF for unk10 and plays it from frame 0, 3 stops it at frame 3; while idle (0x25) the slot selected by unk_0x1976D8 plays up to frame 8 and the others back to 3; 5 continues that way, 6 stops it at frame 11 or 0, 7 hides it.
void fn_2_35A14(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0xCF, slot->unk10);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 3) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 3 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk_0x1976D8 == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 8) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 8 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 3) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 3 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            }
        }
        break;
    case 5:
        if (lbl_2_bss_1A824C->unk_0x1976D8 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        }
        slot->state = 6;
        break;
    case 6:
        if (lbl_2_bss_1A824C->unk_0x1976D8 == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 11) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 7;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 7;
            }
        }
        break;
    case 7:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00035DB4 size:0x10C
void fn_2_35DB4(DrawingSceneStruct* scene, Rep0788Item* item) {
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
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 0;
        item->state = 0x25;
        break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00035EC0 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_35EC0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00036074 size:0x190
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 stops it, then hides it on the next call.
void fn_2_36074(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x00036204 size:0x1C4
// Slot state machine: hides the object (0); 2 plays it and 5 stops it only when panel.unk_0x1E80[unkA] is 3; 6 hides it.
void fn_2_36204(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A824C->panel.unk_0x1E80[slot->unkA] == 3) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        }
        slot->state = 0x25;
        break;
    case 5:
        if (lbl_2_bss_1A824C->panel.unk_0x1E80[slot->unkA] == 3) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x000363C8 size:0x1C8
// Slot state machine: hides the object (0); 2 plays it and, like every idle frame (0x25), points list 0x293 at this slot through fn_80036134; 5 stops it, 6 hides it.
void fn_2_363C8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        fn_80036134(scene, 0x293, lbl_2_bss_1A824C->panel.unk_0x1E84 + 1, slot->index);
        slot->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x293, lbl_2_bss_1A824C->panel.unk_0x1E84 + 1, slot->index);
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00036590 size:0x1C0
// Slot state machine: hides the object (0); 2 plays it and, like every idle frame (0x25), points list 0x12 at this slot through fn_80036134; 5 stops it, 6 hides it.
void fn_2_36590(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        fn_80036134(scene, 0x12, lbl_2_bss_1A824C->panel.unk_0x1E84, slot->index);
        slot->state = 0x25;
        break;
    case 0x25:
        fn_80036134(scene, 0x12, lbl_2_bss_1A824C->panel.unk_0x1E84, slot->index);
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00036750 size:0x22C
// Slot state machine: hides the object (0); 2 queues sound 0x54 (panel.unk_0x1E7E for slot 0 unless it is 10, the captain unk441C for the others) and plays it, 3 stops it at frame 21; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_36750(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (slot->unkA == 0) {
            if (lbl_2_bss_1A824C->panel.unk_0x1E7E != 10) {
                fn_800363D8(scene, slot->index, 1, 0x54, lbl_2_bss_1A824C->panel.unk_0x1E7E);
            }
        } else {
            fn_800363D8(scene, slot->index, 1, 0x54, lbl_2_bss_1A8248->unk441C);
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 21) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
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

// .text:0x0003697C size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_3697C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00036B30 size:0x1D4
// Slot state machine: hides the object (0); 2 starts playback; while idle (0x25) it is visible only while panel.commandCounters[unkA + 2] is nonzero; 5 stops it, 6 hides it.
void fn_2_36B30(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->panel.commandCounters[slot->unkA + 2] != 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00036D04 size:0x240
// Slot state machine: hides the object (0); 2 plays it from frame 15 and 3 stops it at the lbl_2_data_C8F8 frame for unk10; 5 restarts there, 6 stops it at the lbl_2_data_C904 frame, 7 hides it.
void fn_2_36D04(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 15 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= (u32)lbl_2_data_C8F8[slot->unk10]) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_data_C8F8[slot->unk10] << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= (u32)lbl_2_data_C904[slot->unk10]) {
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

// .text:0x00036F44 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_36F44(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000370F8 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_370F8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000372AC size:0xB0
void fn_2_372AC(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 state = fn_2_53BC8(item);
    if ((s16)state != -1) item->state = state;
    switch (item->state) {
    case 0: item->state = 38; break;
    case 2:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 37;
        break;
    case 37: break;
    }
}

// .text:0x0003735C size:0xD4
void fn_2_3735C(DrawingSceneStruct* scene, Rep0788Item* item) {
    s32 result = fn_2_53BC8(item);
    if ((s16)result != -1) item->state = result;
    switch (item->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        item->state = 0x26;
        break;
    case 1: break;
    case 2: item->state = 0x25; break;
    case 5: break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00037430 size:0x2C
void fn_2_37430(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x0003745C size:0x4
void fn_2_3745C(void) {
    return;
}

// .text:0x00037460 size:0x1D0
void fn_2_37460(void) {
    return;
}

// .text:0x00037630 size:0x3A0
void fn_2_37630(void) {
    return;
}

// .text:0x000379D0 size:0x3A0
void fn_2_379D0(void) {
    return;
}

// .text:0x00037D70 size:0x4
void fn_2_37D70(void) {
    return;
}

// .text:0x00037D74 size:0x4
void fn_2_37D74(void) {
    return;
}

// .text:0x00037D78 size:0x4
void fn_2_37D78(void) {
    return;
}

// .text:0x00037D7C size:0x4
void fn_2_37D7C(void) {
    return;
}

// .text:0x00037D80 size:0x4
void fn_2_37D80(void) {
    return;
}

// .text:0x00037D84 size:0x4
void fn_2_37D84(void) {
    return;
}

// .text:0x00037D88 size:0x4
void fn_2_37D88(void) {
    return;
}

// .text:0x00037D8C size:0x4
void fn_2_37D8C(void) {
    return;
}

// .text:0x00037D90 size:0x4
void fn_2_37D90(void) {
    return;
}

// .text:0x00037D94 size:0x4
void fn_2_37D94(void) {
    return;
}

// .text:0x00037D98 size:0x16C
/* Run the timed scene transition and wait for the resource system to become ready. */
void fn_2_37D98(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        changeScene(1, 6);
        scene->unkIndex = 0x26AE;
        scene->unkIndex2 = 0;
        lbl_2_bss_1A8234->flags[1][1] = 1;
        scene->field15_0x28 = 1;
        break;
    case 1:
        if ((*(s16*)&scene->unkIndex)-- == 0) scene->field15_0x28 = 2;
        (*(s16*)&scene->unkIndex2)++;
        break;
    case 2:
        if (fn_8006862C(0x1A4, 0) == 0) scene->field15_0x28 = 3;
        break;
    case 3:
        changeScene(3, 6);
        scene->field15_0x28 = 4;
        break;
    case 4:
        if (lbl_8037169C._13 != 0) {
            scene->currentDrawingItem->loadingState = 1;
            fn_800B0A14_removeQueue();
            scene->field15_0x28 = 0;
        }
        break;
    }
    if (lbl_2_bss_1A824C->unk19783F == 1) {
        lbl_803CC1B8->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
    }
}

// .text:0x00037F04 size:0x1AC
void fn_2_37F04(void) {
    return;
}

// .text:0x000380B0 size:0xF8
void fn_2_380B0(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        scene->unkIndex = 21;
        lbl_2_bss_1A8234->flag16264E = 1;
        scene->field15_0x28 = 1;
        break;
    case 1:
        if ((*(s16*)&scene->unkIndex)-- == 0) scene->field15_0x28 = 2;
        break;
    case 2:
        scene->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
        break;
    }
    if (lbl_2_bss_1A824C->unk19783F == 1) {
        lbl_803CC1B8->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
    }
}

// .text:0x000381A8 size:0xF8
void fn_2_381A8(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        scene->unkIndex = 21;
        lbl_2_bss_1A8234->panels[0].flag1E1 = 1;
        scene->field15_0x28 = 1;
        break;
    case 1:
        if ((*(s16*)&scene->unkIndex)-- == 0) scene->field15_0x28 = 2;
        break;
    case 2:
        scene->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
        break;
    }
    if (lbl_2_bss_1A824C->unk19783F == 1) {
        lbl_803CC1B8->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
    }
}

// .text:0x000382A0 size:0x298
void fn_2_382A0(void) {
    return;
}

// .text:0x00038538 size:0x2EC
void fn_2_38538(void) {
    return;
}

// .text:0x00038824 size:0x21C
void fn_2_38824(void) {
    return;
}

// .text:0x00038A40 size:0x1D4
void fn_2_38A40(void) {
    return;
}

// .text:0x00038C14 size:0x130
void fn_2_38C14(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        scene->unkIndex = 20;
        scene->field15_0x28 = 2;
        break;
    case 1:
        if ((*(s16*)&scene->unkIndex)-- == 0) {
            lbl_2_bss_1A824C->unk19782C = 1;
            scene->unkIndex = 20;
            scene->field15_0x28 = 2;
        }
        break;
    case 2:
        if ((*(s16*)&scene->unkIndex)-- == 0) {
            scene->unkIndex = 20;
            scene->field15_0x28 = 3;
        }
        break;
    case 3:
        scene->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
        break;
    }
    if ((u8)lbl_2_bss_1A824C->unk19783F == 1) {
        lbl_803CC1B8->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
    }
}

// .text:0x00038D44 size:0x164
void fn_2_38D44(void) {
    DrawingSceneStruct* scene=lbl_803CC1B8;
    switch((s8)scene->field15_0x28) {
    case 0:
        if(fn_2_45A84()==1) {
            scene->unkIndex=1;
            scene->field15_0x28=1;
        }else scene->field15_0x28=4;
        break;
    case 1:
        if((*(s16*)&scene->unkIndex)--==0) scene->field15_0x28=2;
        break;
    case 2:
        lbl_2_bss_1A8234->panels[0].flag29=1;
        scene->unkIndex=90;
        scene->field15_0x28=3;
        break;
    case 3:
        if((*(s16*)&scene->unkIndex)--==0) {
            lbl_2_bss_1A8234->panels[1].flag29=1;
            scene->field15_0x28=4;
        }
        break;
    case 4:
        scene->currentDrawingItem->loadingState=1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28=0;
        break;
    }
    if(lbl_2_bss_1A824C->unk19783F==1) {
        lbl_803CC1B8->currentDrawingItem->loadingState=1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28=0;
    }
}

// .text:0x00038EA8 size:0xA0
void fn_2_38EA8(void) {
    lbl_2_bss_1A8248->unk4416 = lbl_2_bss_1A8248->unk4415;
    lbl_2_bss_1A8244->visited[lbl_2_bss_1A8248->unk4415] = 1;
    if (lbl_2_bss_1A8248->unk4415 < 3) {
        if (!lbl_2_bss_1A8244->chosen[lbl_2_bss_1A8248->unk441C]) {
            lbl_2_bss_1A8244->chosen[lbl_2_bss_1A8248->unk441C] = 1;
        }
        lbl_2_bss_1A8248->unk4415++;
        lbl_2_bss_1A8244->counts[lbl_2_bss_1A8248->unk441C]++;
    }
}

// .text:0x00038F48 size:0x26C
void fn_2_38F48(void) {
    return;
}

// .text:0x000391B4 size:0x254
void fn_2_391B4(void) {
    return;
}

// .text:0x00039408 size:0x3A4
void fn_2_39408(void) {
    return;
}

// .text:0x000397AC size:0x214
void fn_2_397AC(void) {
    return;
}

// .text:0x000399C0 size:0xF3C
void fn_2_399C0(void) {
    return;
}

// .text:0x0003A8FC size:0x60C
void fn_2_3A8FC(void) {
    return;
}

// .text:0x0003AF08 size:0xB38
void fn_2_3AF08(void) {
    return;
}

// .text:0x0003BA40 size:0x1E4
void fn_2_3BA40(void) {
    return;
}

// .text:0x0003BC24 size:0x164
void fn_2_3BC24(void) {
    DrawingSceneStruct* scene=lbl_803CC1B8;
    switch((s8)scene->field15_0x28) {
    case 0:
        lbl_2_bss_1A8248->unk442A=1;
        scene->unkIndex=60;
        scene->field15_0x28=1;
        break;
    case 1:
        if((*(s16*)&scene->unkIndex)--==0) {
            fn_2_90428(25);
            fn_2_92654(25,8);
            fn_2_90428(26);
            fn_2_92654(26,1);
            fn_2_90428(27);
            fn_2_92654(27,2);
            fn_80062890(66);
            scene->unkIndex=180;
            scene->field15_0x28=2;
        }
        break;
    case 2:
        if((*(s16*)&scene->unkIndex)--==0) scene->field15_0x28=3;
        break;
    case 3:
        scene->currentDrawingItem->loadingState=1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28=0;
        break;
    }
    if(lbl_2_bss_1A824C->unk19783F==1) {
        lbl_803CC1B8->currentDrawingItem->loadingState=1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28=0;
    }
}
