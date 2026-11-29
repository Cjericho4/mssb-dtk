#include "menus/gap_5E84C.h"
#include "game/rep_1C0.h"
#include "menus/rep_0B08.h"
#include "menus/rep_10C0.h"
#include "menus/gap_4B1AC.h"
#include "menus/gap_1B1BC.h"

extern CompressedDiskRead lbl_2_data_20C00;
extern CompressedDiskRead lbl_2_data_20BF0[];
extern s32 fn_80035838(CompressedDiskRead* list, s32 count);
extern void fn_800111B4(struct MenusSceneArchive* archive);

extern void fn_8001F228(void);
extern void fn_80035B50(s32);
#include "game/rep_3448.h"

#include "UnknownHeaders.h"
extern s16 lbl_2_data_2E80[][3];
extern void fn_80062890(s32 value);
/* Declared as in gap_71EC4.c. */
extern void fn_800363D8(DrawingSceneStruct* scene, s32 index, s32 enabled, s32 value, s32 order);
/* Declared as in rep_0F60.c / rep_0788.c. */
extern u8 lbl_800E869C[];
extern u8 lbl_2_bss_33FBF0[];
extern s16 lbl_2_data_20C58[];
/* Partial view of the object behind lbl_2_bss_1A8240; only the bytes the slot callbacks of this unit read. */
typedef struct Gap5E84CMissionRow {
    u8 unk_0x0; /* above 0: fn_2_66AEC shows frame 0 */
    u8 _pad1[0x15];
} Gap5E84CMissionRow;
typedef struct Gap5E84CMissionState {
    u8 _pad0[0x153];
    Gap5E84CMissionRow unk_0x153[31]; /* indexed by slot unk10; extent unknown */
    u8 _pad3FD[3];
    s8 unk_0x400[32]; /* indexed by slot unk10: 0..3 picks visibility and frame (fn_2_66884); extent unknown */
} Gap5E84CMissionState;
extern Gap5E84CMissionState* lbl_2_bss_1A8240;
/* Declared as in Unknown/gap_80069B08.h. */
extern u8 fn_8006C100(s16 value);
/* Unknown/gap_80069B08.h declares an s16 result; fn_2_607DC sign-extends it again, so it is s32 for this caller. */
extern s32 fn_8006C268(s16* values);
extern s16 lbl_2_data_20C38[];
/* Declared as in rep_0788.c; Unknown/gap_8000F8F4.h carries conflicting views of lbl_80371C30 / lbl_80366B18. */
extern s32 fn_8000F988(DrawingSceneStruct* scene, s32 id, u16 unk6, s32 a, s32 b, s32 flag8);
extern void fn_8000FE08(s32 index, s32 table, s32 value);

// .text:0x0005E84C size:0x32C
void fn_2_5E84C(void) {
    return;
}

// .text:0x0005EB78 size:0x1C4
void fn_2_5EB78(void) {
    return;
}

// .text:0x0005ED3C size:0xF8
void fn_2_5ED3C(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    switch ((s8)scene->field15_0x28) {
    case 0:
        lbl_80366B18.archives[2] = ARAMTransfer(&lbl_2_data_20C00, NULL, 1, NULL);
        scene->field15_0x28 = 1;
        break;
    case 1:
        if ((s32)(u8)lbl_803C6CF8.allowLoad == 1) {
            fn_800111B4(lbl_80366B18.archives[2]);
            scene->field15_0x28 = 2;
        }
        break;
    case 2:
        if (fn_80035838(lbl_2_data_20BF0, 10) != 0) scene->field15_0x28 = 3;
        break;
    case 3:
        scene->currentDrawingItem->loadingState = 1;
        fn_800B0A14_removeQueue();
        scene->field15_0x28 = 0;
        break;
    }
}

// .text:0x0005EE34 size:0x88
void fn_2_5EE34(void) {
    lbl_2_bss_1A824C->flag1972BC = 1;
    lbl_2_bss_1A824C->flag1972C0 = 1;
    fn_8001F228();
    fn_80035B50(10);
    if (lbl_80366B18.tables[2] != 0) {
        fn_800ACFB0(lbl_80366B18.tables[2]);
        lbl_80366B18.tables[2] = 0;
    }
    lbl_2_bss_1A823C->unk34 = 0;
}

// .text:0x0005EEBC size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it stopped at its start (state 2),
// and from state 5 plays it (mode 1) until the upper half of field_0x5C reaches 10, stops it,
// then hides it.
void fn_2_5EEBC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) {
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

// .text:0x0005F08C size:0x21C
// Slot state machine: hides the object (0); 2 queues sound 6 for the ones and tens digits of unk_0x197417 and plays it from frame 0; from state 5 hides it after a 10-frame countdown.
void fn_2_5F08C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 value = lbl_2_bss_1A824C->unk_0x197417;
        fn_800363D8(scene, slot->index, 1, 6, value % 10);
        fn_800363D8(scene, slot->index, 2, 6, (value / 10) % 10);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    }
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

// .text:0x0005F2A8 size:0x1B0
// Slot state machine: hides the slot's object (state 0), sets it up through fn_800363D8 and shows
// it restarted (state 2), and in state 5 hides it again after a 10-frame countdown.
void fn_2_5F2A8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x71, lbl_2_bss_1A824C->unk_0x197416);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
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

// .text:0x0005F458 size:0x96C
void fn_2_5F458(void) {
    return;
}

// .text:0x0005FDC4 size:0x2C0
// Slot state machine: hides the object (0); on 2 queues sound 0x74 for the ones, tens and hundreds digits of unk_0x197430[unkA] (10 for a leading blank) and plays it from frame 0; from state 5 hides it after a 10-frame countdown.
void fn_2_5FDC4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 value;
    s32 hundreds;
    s32 tens;
    s32 ones;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (slot->unkA >= 0 && slot->unkA <= 5) {
            value = lbl_2_bss_1A824C->unk_0x197430[slot->unkA];
        } else if (slot->unkA == 6) {
            value = lbl_2_bss_1A824C->unk_0x197430[6];
        } else if (slot->unkA == 7) {
            value = lbl_2_bss_1A824C->unk_0x197430[7];
        }
        hundreds = (value / 100) % 10;
        tens = (value / 10) % 10;
        ones = value % 10;
        if (value < 100) hundreds = 10;
        if (value < 10) tens = 10;
        fn_800363D8(scene, slot->index, 1, 0x74, ones);
        fn_800363D8(scene, slot->index, 2, 0x74, tens);
        fn_800363D8(scene, slot->index, 3, 0x74, hundreds);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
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

// .text:0x00060084 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60084(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0006020C size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_6020C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00060394 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60394(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0006051C size:0x2C0
// Slot state machine: hides the object (0); on 2 queues sound 0x74 for the four digits (ones first, 10 for a leading blank) of the fn_8006C268 result over unk_0x197430 and plays it from frame 0; from state 5 hides it after a 10-frame countdown.
void fn_2_6051C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 value;
    s32 thousands;
    s32 hundreds;
    s32 tens;
    s32 ones;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        value = (s16)fn_8006C268(lbl_2_bss_1A824C->unk_0x197430);
        thousands = (value / 1000) % 10;
        hundreds = (value / 100) % 10;
        tens = (value / 10) % 10;
        ones = value % 10;
        if (value < 1000) thousands = 10;
        if (value < 100) hundreds = 10;
        if (value < 10) tens = 10;
        fn_800363D8(scene, slot->index, 1, 0x74, ones);
        fn_800363D8(scene, slot->index, 2, 0x74, tens);
        fn_800363D8(scene, slot->index, 3, 0x74, hundreds);
        fn_800363D8(scene, slot->index, 4, 0x74, thousands);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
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

// .text:0x000607DC size:0x18C
// Slot state machine: hides the object (0); on 2 shows the frame fn_8006C100 gives for the fn_8006C268 result over unk_0x197430; from state 5 hides it after a 10-frame countdown.
void fn_2_607DC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = fn_8006C100((s16)fn_8006C268(lbl_2_bss_1A824C->unk_0x197430)) << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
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

// .text:0x00060968 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60968(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00060AF0 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60AF0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00060C78 size:0x17C
/* Set a scripted pane label and hide it after a ten-frame countdown. */
void fn_2_60C78(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A824C->unk_0x197418 << 16;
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

// .text:0x00060DF4 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60DF4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00060F7C size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 10-frame countdown.
void fn_2_60F7C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00061104 size:0x1A4
// Slot state machine: hides the object (0); on 2 shows it unless the completion rosterFlags entry of mission character unk10 is 1; from state 5 hides it after a 40-frame countdown.
void fn_2_61104(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8244->rosterFlags[lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x000612A8 size:0x1C0
// Slot state machine: hides the object (0); on 2 plays it only if the completion rosterFlags entry of mission character unk10 is 1; from state 5 hides it after a 40-frame countdown.
void fn_2_612A8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8244->rosterFlags[lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00061468 size:0x1DC
// Slot state machine: hides the object (0); on 2 queues sound 0x43 for unk10 and shows frame 0 if the completion rosterFlags entry of that mission character is 1, else frame 1; from state 5 hides it after a 40-frame countdown.
void fn_2_61468(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
        if ((s32)lbl_2_bss_1A8244->rosterFlags[lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00061644 size:0x150
void fn_2_61644(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 40; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00061794 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_61794(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00061948 size:0x224
// Slot state machine: hides the object (0); 2 plays it unless lbl_2_bss_33FBF0[unkA] is 1 (then it stays hidden); 5 plays it out (or goes straight to 7 when that flag is 1), 6 stops it at frame 0, 7 hides it.
void fn_2_61948(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_33FBF0[slot->unkA] == 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 0x25;
        }
        break;
    case 5:
        if (lbl_2_bss_33FBF0[slot->unkA] == 1) {
            slot->state = 7;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            slot->state = 6;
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

// .text:0x00061B6C size:0x224
// Slot state machine: hides the object (0); 2 plays it only if lbl_2_bss_33FBF0[unkA] is 1; 5 plays it out (or goes straight to 7 when that flag is not 1), 6 stops it at frame 0, 7 hides it.
void fn_2_61B6C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_33FBF0[slot->unkA] == 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 0x25;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        }
        break;
    case 5:
        if (lbl_2_bss_33FBF0[slot->unkA] == 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            slot->state = 6;
        } else {
            slot->state = 7;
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

// .text:0x00061D90 size:0x1CC
// Slot state machine: hides the slot's object (state 0), sets it up through fn_800363D8 and shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_61D90(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x5F, slot->unkA);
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

// .text:0x00061F5C size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_61F5C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00062110 size:0x29C
// Slot state machine: hides the object (0); on 2 or 17 plays it from frame 0 when unk1976FA is 5 with game setting _12 at 0, or 6 with _12 at most 1; 5 plays it out from frame 10, 6 stops it at frame 0, 7 hides it.
void fn_2_62110(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 17:
        if (lbl_2_bss_1A824C->unk1976FA == 5 && settings->_12 == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else if (lbl_2_bss_1A824C->unk1976FA == 6 && settings->_12 <= 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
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

// .text:0x000623AC size:0x204
void fn_2_623AC(void) {
    return;
}

// .text:0x000625B0 size:0x244
// Slot state machine: hides the object (0); on 2 or 17 plays it from frame 0 only when unk1976FA is 6 and game setting _12 is above 1; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_625B0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 17:
        if (lbl_2_bss_1A824C->unk1976FA == 6 && settings->_12 <= 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        } else {
            if (lbl_2_bss_1A824C->unk1976FA == 6) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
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

// .text:0x000627F4 size:0x244
// Slot state machine: hides the object (0); on 2 or 17 plays it from frame 0 only when unk1976FA is 6 and game setting _12 is above 1; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_627F4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 17:
        if (lbl_2_bss_1A824C->unk1976FA == 6 && settings->_12 <= 1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        } else {
            if (lbl_2_bss_1A824C->unk1976FA == 6) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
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

// .text:0x00062A38 size:0x2E0
void fn_2_62A38(void) {
    return;
}

// .text:0x00062D18 size:0x858
void fn_2_62D18(void) {
    return;
}

// .text:0x00063570 size:0x134
void fn_2_63570(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x11: slot->state = 0x25; break;
    case 5: slot->timer = 26; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x000636A4 size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_636A4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00063874 size:0x1F0
// Slot state machine: hides the slot's object (state 0), restarts it, sets it up through
// fn_800363D8 and shows it (state 2), and from state 5 plays it out (mode 4), stops it once the
// upper half of field_0x5C reaches 0, then hides it.
void fn_2_63874(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        fn_800363D8(scene, slot->index, 1, 0x12, slot->unkA);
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

// .text:0x00063A64 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and in
// state 5 hides it again after a 25-frame countdown.
void fn_2_63A64(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->timer = 25;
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

// .text:0x00063BEC size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_63BEC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00063DBC size:0x19C
// Slot state machine: hides the object (0); 2 plays it from frame 0; 17 returns to idle; 5 and 6 stop it after a 26-frame countdown, 7 hides it.
void fn_2_63DBC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 17:
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 26;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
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

// .text:0x00063F58 size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_63F58(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00064128 size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_64128(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000642F8 size:0x234
void fn_2_642F8(void) {
    return;
}

// .text:0x0006452C size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_6452C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000646FC size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_646FC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000648CC size:0x384
// Slot state machine: hides the object (0); on 2 or 17 shows frame 6 for bank 6, otherwise the lbl_2_data_20C38 frame of row unk1976FA, hiding it when row 5 or 6 is locked by game setting _12; from state 5 hides it after a 26-frame countdown.
void fn_2_648CC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (slot->bank == 6) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 6 << 16;
        } else {
            s16 row = lbl_2_bss_1A824C->unk1976FA;
            if (row == 5 && settings->_12 == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                slot->state = 0x25;
                break;
            }
            if (row == 6 && settings->_12 <= 1) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                slot->state = 0x25;
                break;
            }
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_data_20C38[row] << 16;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 17:
        if (slot->bank == 6) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 6 << 16;
        } else {
            s16 row = lbl_2_bss_1A824C->unk1976FA;
            if (row == 5 && settings->_12 == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                slot->state = 0x25;
                break;
            }
            if (row == 6 && settings->_12 <= 1) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                slot->state = 0x25;
                break;
            }
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_data_20C38[row] << 16;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 26;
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

// .text:0x00064C50 size:0x1D0
// Slot state machine: hides the slot's object (state 0), shows it restarted (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_64C50(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00064E20 size:0x284
// Slot state machine: hides the object (0); 2 queues sound 0x1D with the lbl_2_data_20C58 entry of row unkA (7 when rows 5 or 6 are locked by game setting _12), shows it and plays it if unk1976FA selects the row; 17 plays the selected row forwards and the others backwards; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_64E20(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 value = lbl_2_data_20C58[slot->unkA];
        if (slot->unkA == 5 && settings->_12 == 0) {
            value = 7;
        } else if (slot->unkA == 6 && settings->_12 <= 1) {
            value = 7;
        }
        fn_800363D8(scene, slot->index, 1, 0x1D, value);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        if (lbl_2_bss_1A824C->unk1976FA == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        }
        slot->state = 0x25;
        break;
    }
    case 17:
        if (lbl_2_bss_1A824C->unk1976FA == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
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

// .text:0x000650A4 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_650A4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00065258 size:0x17C
/* Control a scripted pane and its playback flag during show and hide commands. */
void fn_2_65258(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 7;
        break;
    case 0x25: break;
    }
}

// .text:0x000653D4 size:0x274
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 2, entry 0x217); 2 points it at entry 0x217 + unk197706, 3 shows it after an 8-frame countdown, 4 eases alpha unk_0x12 up to 255; 5 hides it and 6 eases the alpha back to 0. Always copies unk_0x12 into the low byte of field_0x58.
void fn_2_653D4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 2, 0x217, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 2, lbl_2_bss_1A824C->unk197706 + 0x217);
        slot->timer = 8;
        slot->state = 3;
        break;
    case 3:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            slot->state = 4;
        }
        break;
    case 4:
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
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00065648 size:0x208
// Slot state machine: hides the object (0); 2 plays it; while idle (0x25) it loops from frame 120 back to 13; 5 plays it out from frame 12, 6 stops it at frame 0, 7 hides it.
void fn_2_65648(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x25:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 120) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 13 << 16;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 12 << 16;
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
    }
}

// .text:0x00065850 size:0x1B0
// Slot state machine: hides the object (0); on 2 shows it only while the save's unk_0xCF18 entry of mission character unk10 is 0; from state 5 hides it after a 40-frame countdown.
void fn_2_65850(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    SaveData_80354768* save = &lbl_80354768;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)save->unk_0xCF18[lbl_800E869C[slot->unk10]] != 0) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00065A00 size:0x284
// Slot state machine: hides the slot's object (state 0); in states 2 and 0x25 shows and plays it
// only while the scene's unk197706 selects this slot (unk10); in state 5 hides it after a
// 40-frame countdown.
void fn_2_65A00(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        break;
    case 5:
        slot->timer = 40;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    }
}

// .text:0x00065C84 size:0x1CC
// Slot state machine: hides the object (0); on 2 shows it at frame 3 only if the save's unk_0xCF18 entry of mission character unk10 is 1; from state 5 hides it after a 40-frame countdown.
void fn_2_65C84(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    SaveData_80354768* save = &lbl_80354768;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)save->unk_0xCF18[lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 3 << 16;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00065E50 size:0x1E8
// Slot state machine: hides the object (0); on 2 queues sound 0x43 for unk10 and shows frame 0 if the save's unk_0xCF18 entry of that mission character is 1, else frame 1; from state 5 hides it after a 40-frame countdown.
void fn_2_65E50(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    SaveData_80354768* save = &lbl_80354768;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
        if ((s32)save->unk_0xCF18[lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00066038 size:0x150
void fn_2_66038(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 40; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00066188 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_66188(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0006633C size:0x284
// Slot state machine: hides the slot's object (state 0); in states 2 and 0x25 shows and plays it
// only while the scene's unk197706 selects this slot (unk10); in state 5 hides it after a
// 40-frame countdown.
void fn_2_6633C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        break;
    case 5:
        slot->timer = 40;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    }
}

// .text:0x000665C0 size:0x19C
// Slot state machine: hides the object (0); on 2 shows it unless unk_0x400[unk10] is 3; from state 5 hides it after a 40-frame countdown.
void fn_2_665C0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)(u8)lbl_2_bss_1A8240->unk_0x400[slot->unk10] == 3) { /* FAKEMATCH: casts force lbz + signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x0006675C size:0x128
void fn_2_6675C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: slot->state = 0x25; break;
    case 5: slot->timer = 40; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00066884 size:0x268
// Slot state machine: hides the object (0); on 2 picks by unk_0x400[unk10]: 0 hidden, 1 frame 2, 2 frame 1, 3 frame 0; from state 5 hides it after a 40-frame countdown.
void fn_2_66884(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        switch (lbl_2_bss_1A8240->unk_0x400[slot->unk10]) {
        case 3:
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            break;
        case 2:
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
            break;
        case 1:
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 2 << 16;
            break;
        case 0:
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            break;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00066AEC size:0x1D8
// Slot state machine: hides the object (0); on 2 queues sound 0x43 for unk10 and shows frame 0 if the row's unk_0x0 is above 0, else frame 1; from state 5 hides it after a 40-frame countdown.
void fn_2_66AEC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
        if ((s32)lbl_2_bss_1A8240->unk_0x153[slot->unk10].unk_0x0 > 0) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00066CC4 size:0x150
void fn_2_66CC4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 40; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00066E14 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_66E14(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00066FC8 size:0x214
// Slot state machine: hides the object (0); 2 queues sound 0x3A for unkA and shows frame 0; every idle frame (0x25) the row selected by unk1976FE plays up to frame 5 and the others back to 0, then the sound is requeued.
void fn_2_66FC8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 2, 0x3A, slot->unkA);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk1976FE == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            }
        }
        fn_800363D8(scene, slot->index, 2, 0x3A, slot->unkA);
        break;
    case 5: break;
    }
}

// .text:0x000671DC size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_671DC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00067390 size:0x1F8
// Slot state machine: hides the object (0); 2 plays it, visible only while unk_0x197730 is 2 or 5; 8, 30 and 33 wait one frame and the following state (9, 31, 34) redoes the visibility test.
void fn_2_67390(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A824C->unk_0x197730 == 2 || lbl_2_bss_1A824C->unk_0x197730 == 5) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 8:
    case 30:
    case 33:
        slot->timer = 1;
        slot->state++;
        break;
    case 9:
    case 31:
    case 34:
        if (slot->timer-- <= 0) {
            if (lbl_2_bss_1A824C->unk_0x197730 == 2 || lbl_2_bss_1A824C->unk_0x197730 == 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
            slot->state = 0x25;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00067588 size:0x1F8
// Slot state machine: hides the object (0); 2 plays it, hidden while unk_0x197730 is 2 or 5; 8, 30 and 33 wait one frame and the following state (9, 31, 34) redoes the visibility test.
void fn_2_67588(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A824C->unk_0x197730 == 2 || lbl_2_bss_1A824C->unk_0x197730 == 5) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 8:
    case 30:
    case 33:
        slot->timer = 1;
        slot->state++;
        break;
    case 9:
    case 31:
    case 34:
        if (slot->timer-- <= 0) {
            if (lbl_2_bss_1A824C->unk_0x197730 == 2 || lbl_2_bss_1A824C->unk_0x197730 == 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            }
            slot->state = 0x25;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00067780 size:0x414
// Slot state machine, as fn_2_2D0D4 in rep_0788.c: 2 shows frame 5 and queues sound 0x41 for unk_0x197730; 30 to 32 play back to frame 0, requeue the sound and play 10 down to 5; 33 to 35 do the same forwards; 8 requeues the sound at frame 5; 5 only resets the frame to 5.
void fn_2_67780(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        fn_800363D8(scene, slot->index, 1, 0x41, lbl_2_bss_1A824C->unk_0x197730);
        slot->state = 0x25;
        break;
    case 30:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        slot->state = 31;
        break;
    case 31:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
            fn_800363D8(scene, slot->index, 1, 0x41, lbl_2_bss_1A824C->unk_0x197730);
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            slot->state = 32;
        }
        break;
    case 32:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 5) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x26;
        }
        break;
    case 33:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 34;
        break;
    case 34:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) {
            fn_800363D8(scene, slot->index, 1, 0x41, lbl_2_bss_1A824C->unk_0x197730);
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 35;
        }
        break;
    case 35:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x26;
        }
        break;
    case 8:
        fn_800363D8(scene, slot->index, 1, 0x41, lbl_2_bss_1A824C->unk_0x197730);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        slot->state = 0x26;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        break;
    case 0x25: break;
    }
}

// .text:0x00067B94 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_67B94(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00067D48 size:0x2A4
// Slot state machine: hides the object (0); 2 shows frame 0; while idle (0x25) the row selected by unk1976FE plays up to frame 5 and the others back to 0; 5 plays it out, 6 stops it at frame 0, 7 hides it. Every frame it requeues sound 0x3A for unkA.
void fn_2_67D48(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 0x25;
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk1976FE == slot->unkA) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            }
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
    }
    fn_800363D8(scene, slot->index, 2, 0x3A, slot->unkA);
}

// .text:0x00067FEC size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_67FEC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000681A0 size:0x94
void fn_2_681A0(s32 unused, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0: slot->state = 0x26; break;
    case 1: break;
    case 2: slot->state = 0x25; break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00068234 size:0x2C
void fn_2_68234(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x00068260 size:0xA8
void fn_2_68260(Rep0B08Obj* obj) {
    u32 mode = lbl_2_bss_1A8248->unk441C;
    s32 full = lbl_2_data_2E80[mode][0] * 2;
    s32 end = full - lbl_2_data_2E80[mode][2] * 2;
    s32 start = full - lbl_2_data_2E80[mode][1] * 2;
    if (obj->index == 0) {
        AnimationStruct* anim = &g_hugeAnimStruct.fielderStructs[0];
        if (anim && (anim->unk68 == end || anim->unk68 == start)) {
            if (mode == 5) fn_80062890(1);
            else fn_80062890(0);
        }
    }
}

// .text:0x00068308 size:0x24
void fn_2_68308(void) {
    Rep0B08Obj* obj = &lbl_2_bss_1A8248->rep0B08Objects[1];
    obj->variant = 0;
    obj->state = 0;
    lbl_2_bss_1A8248->unk442F = 0;
}
