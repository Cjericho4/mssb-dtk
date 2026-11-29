#include "menus/rep_0788.h"
#include "menus/gap_4B1AC.h"
#include "menus/rep_10C0.h"
#include "menus/gap_0.h"
#include "UnknownHeaders.h"
#include "game/rep_3448.h"

extern s16 lbl_2_data_2E44[][4];
extern s16 lbl_2_data_3D30[][4];
extern MenusResourceEntry lbl_2_data_1073C[];
extern MenusResourceEntry lbl_2_data_105FC[];
extern MenusResourceEntry lbl_2_data_F0EC[];
extern MenusResourceEntry lbl_2_data_9FC8[];
extern MenusResourceEntry lbl_2_data_104EC[];

#include "menus/gap_71EC4.h"
extern MenusSceneScript lbl_2_data_4C68;
extern MenusSceneScript lbl_2_data_1048C;
extern MenusSceneScript lbl_2_data_1059C;
extern void fn_8000FE54(void);
extern void fn_8000F8F4(DrawingSceneStruct* scene);
extern MenusSceneScript lbl_2_data_1061C;
extern MenusSceneScript lbl_2_data_C96C;
#include "menus/rep_0F60.h"
#include "menus/rep_08E8.h"
#include "menus/rep_0B08.h"
#include "Dolphin/GX/GXPixel.h"
#include "menus/gap_1B1BC.h"
#include "menus/rep_0438.h"
/* Declared as in gap_71EC4.c. */
extern void fn_800363D8(DrawingSceneStruct* scene, s32 index, s32 enabled, s32 value, s32 order);

/* Declared as in gap_80069B08.h / rep_0F60.c; those headers carry conflicting views of shared globals. */
extern s32 determineIfMissionDescriptionIsShown(s32 charID);
extern BOOL fn_8006C79C(s32 index);
extern s32 fn_8006CDC0(s32 charID);
extern s16 lbl_8010B444[][11]; /* [variant classification][stars earned 0..10] */
extern s16 lbl_8010B3E8[];
/* Declared as in Unknown/gap_80062578.h. */
extern u32 fn_80062890(s32 index);
extern u8 lbl_800E869C[];

extern s16 lbl_2_data_3714[];

/* Declared as in gap_80069B08.h: character id of each challenge captain. */
extern u8 lbl_803CB8F0[6];

extern s16 lbl_2_data_107BC[];

/* Declared as in Unknown/gap_8000F8F4.h, whose views of lbl_80371C30 and lbl_80366B18 conflict with this unit's;
   the range argument is the scene and unk6 is passed as u16. */
extern s32 fn_8000F988(DrawingSceneStruct* scene, s32 id, u16 unk6, s32 a, s32 b, s32 flag8);
extern void fn_8000FD9C(s32 index, s32 flag, s32 state);
extern void fn_8000FE08(s32 index, s32 table, s32 value);

/* Declared as in gap_4B1AC.c. */
extern s16 lbl_2_data_373C[];

// TRUE while the current stage (unk4415, one of the first three) has not been visited yet.
static inline BOOL isUnvisitedEarlyStage(void) {
    BOOL result = FALSE;
    if (lbl_2_bss_1A8244->visited[lbl_2_bss_1A8248->unk4415] == 0 && lbl_2_bss_1A8248->unk4415 < 3) result = TRUE;
    return result;
}

/* Per stage (unk4415) and captain (unk441C): the slot's unk64, its hold frame and its exit start frame in fn_2_25A48. */
extern s16 lbl_2_data_1050C[][6];
extern s16 lbl_2_data_1053C[][6];
extern s16 lbl_2_data_1056C[][6];

// .text:0x0001D440 size:0x2ACC
void fn_2_1D440(void) {
    return;
}

// .text:0x0001FF0C size:0x4
void fn_2_1FF0C(void) {
    return;
}

// .text:0x0001FF10 size:0x4
void fn_2_1FF10(void) {
    return;
}

// .text:0x0001FF14 size:0xB0
// Moves the cursor unk_0x1976A4 back (held button 8) or forward (held button 4), wrapping within count.
void fn_2_1FF14(s32 count) {
    if (lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].held & 8) {
        lbl_2_bss_1A824C->unk_0x1976A4--;
        if (lbl_2_bss_1A824C->unk_0x1976A4 < 0) lbl_2_bss_1A824C->unk_0x1976A4 = count - 1;
    }
    if (lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].held & 4) {
        lbl_2_bss_1A824C->unk_0x1976A4++;
        if (lbl_2_bss_1A824C->unk_0x1976A4 >= count) lbl_2_bss_1A824C->unk_0x1976A4 = 0;
    }
}

// .text:0x0001FFC4 size:0xB0
// Moves the cursor unk_0x1976A0 back (held button 8) or forward (held button 4), wrapping within count.
void fn_2_1FFC4(s32 count) {
    if (lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].held & 8) {
        lbl_2_bss_1A824C->unk_0x1976A0--;
        if (lbl_2_bss_1A824C->unk_0x1976A0 < 0) lbl_2_bss_1A824C->unk_0x1976A0 = count - 1;
    }
    if (lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].held & 4) {
        lbl_2_bss_1A824C->unk_0x1976A0++;
        if (lbl_2_bss_1A824C->unk_0x1976A0 >= count) lbl_2_bss_1A824C->unk_0x1976A0 = 0;
    }
}

// .text:0x00020074 size:0x70
s32 fn_2_20074(void) {
    u16 buttons = lbl_803C77B8.controllers[lbl_2_bss_1A824C->inputIndex].buttons;
    if (buttons & 8) return 0;
    if (buttons & 4) return 1;
    if (buttons & 1) return 2;
    if (!(buttons & 2)) goto no_input;
    return 3;
no_input:
    return -1;
}

// .text:0x000200E4 size:0x100
s32 fn_2_200E4(void) {
    s32 count;
    if (lbl_2_bss_1A8248->choices[lbl_2_bss_1A8248->rep0B08Objects[0].unkB0].unk6 == 1) return 0;
    if (lbl_2_bss_1A8248->choices[lbl_2_bss_1A8248->rep0B08Objects[0].unkB0].id == 5) return 0;
    count = lbl_2_bss_1A8248->unk442B;
    if (count > 3) count = 3;
    if (lbl_2_data_2E44[lbl_2_bss_1A8248->unk4415][count] >= rand() % 100 && lbl_2_bss_1A8248->unk441C != 5) {
        if (lbl_2_bss_1A8248->unk4422 == 0) return 0;
        if (lbl_2_bss_1A8248->unk442B < 3) lbl_2_bss_1A8248->unk442B++;
        return 1;
    }
    return 0;
}

// .text:0x000201E4 size:0x34
s16 fn_2_201E4(s16 row, s16 column) {
    if (column < 0) return -1;
    return lbl_2_data_3D30[row][column];
}

// .text:0x00020218 size:0x40
void fn_2_20218(void) {
    lbl_2_bss_1A824C->unk19782B = 0;
    lbl_2_bss_1A824C->unk19782C = 0;
    lbl_2_bss_1A824C->unk19782A = 0;
    lbl_2_bss_1A824C->unk197832 = 0;
}

// .text:0x00020258 size:0x4
void fn_2_20258(void) {
    return;
}

// .text:0x0002025C size:0xCC
void fn_2_2025C(void) {
    MenusSceneState* scene = lbl_2_bss_1A8248;
    if (scene->unk44F2 == 2) g_hugeAnimStruct.field269_0x307a = 0;
    else if (lbl_2_bss_1A824C->unk1978F3 != 0) g_hugeAnimStruct.field269_0x307a = 4;
    if (g_hugeAnimStruct.field269_0x307a == 4 && scene->unk44F2 != 3) {
        if (scene->unk44F2 != 4) fn_2_68E68();
        fn_2_8FD14();
        fn_2_8AEE0();
        fn_2_47FF8();
        if (lbl_2_bss_1A8248->unk44F2 != 4) fn_2_47CFC();
    }
    GXSetZCompLoc(0);
}

// .text:0x00020328 size:0x4D4
void fn_2_20328(void) {
    return;
}

// .text:0x000207FC size:0x4B4
void fn_2_207FC(void) {
    return;
}

// .text:0x00020CB0 size:0x58
s32 fn_2_20CB0(u32 value) {
    s32 result = 0;
    switch (value) {
    case 0: result = 0; break;
    case 4: result = 1; break;
    case 10: result = 2; break;
    case 2: result = 3; break;
    case 6: result = 4; break;
    case 9: result = 5; break;
    }
    return result;
}

// .text:0x00020D08 size:0x3464
void fn_2_20D08(void) {
    return;
}

// .text:0x0002416C size:0xCC
void fn_2_2416C(void) {
    DrawingSceneStruct* scene;
    switch ((s32)(scene = lbl_803CC1B8)->eventID) {
    case 0:
        fn_2_4E878(scene, &lbl_2_data_1061C);
        scene->eventID = 1;
        scene->unk18 = 0;
        break;
    case 1: break;
    }
    fn_2_53F88((s32)scene);
    fn_2_54120();
    if (lbl_2_bss_1A8234->panels[1].pending) {
        fn_8000FE54();
        fn_2_53DF8(scene);
        fn_8000F8F4(scene);
        fn_2_4E858(scene);
        fn_800B0A14_removeQueue();
        scene->eventID = 0;
        lbl_2_bss_1A8234->panels[1].pending = 0;
    }
}

// .text:0x00024238 size:0xC4
void fn_2_24238(void) {
    DrawingSceneStruct* scene;
    switch ((s32)(scene = lbl_803CC1B8)->eventID) {
    case 0:
        fn_2_4E878(scene, &lbl_2_data_1059C);
        scene->eventID = 1;
        scene->unk18 = 0;
        break;
    case 1: break;
    }
    fn_2_53F88((s32)scene);
    fn_2_54120();
    if (lbl_2_bss_1A8234->panels[1].pending) {
        fn_8000FE54();
        fn_2_53DF8(scene);
        fn_2_4E858(scene);
        fn_800B0A14_removeQueue();
        scene->eventID = 0;
        lbl_2_bss_1A8234->panels[1].pending = 0;
    }
}

// .text:0x000242FC size:0xC0
void fn_2_242FC(void) {
    DrawingSceneStruct* scene;
    switch ((s32)(scene = lbl_803CC1B8)->fielderIndex) {
    case 0:
        fn_2_4E878(scene, &lbl_2_data_1048C);
        scene->fielderIndex = 1;
        scene->unk1a = 0;
        break;
    case 1: break;
    }
    fn_2_53F04((s32)scene);
    fn_2_5400C();
    if (lbl_2_bss_1A8230->pending) {
        fn_2_53CEC(scene);
        fn_2_4E858(scene);
        fn_800B0A14_removeQueue();
        scene->fielderIndex = 0;
        lbl_2_bss_1A8230->pending = 0;
    }
}

// .text:0x000243BC size:0xCC
void fn_2_243BC(void) {
    DrawingSceneStruct* scene;
    switch ((s32)(scene = lbl_803CC1B8)->eventID) {
    case 0:
        fn_2_4E878(scene, &lbl_2_data_C96C);
        scene->eventID = 1;
        scene->unk18 = 0;
        break;
    case 1: break;
    }
    fn_2_53F88((s32)scene);
    fn_2_54120();
    if (lbl_2_bss_1A8234->panels[1].pending) {
        fn_8000FE54();
        fn_2_53DF8(scene);
        fn_8000F8F4(scene);
        fn_2_4E858(scene);
        fn_800B0A14_removeQueue();
        scene->eventID = 0;
        lbl_2_bss_1A8234->panels[1].pending = 0;
    }
}

// .text:0x00024488 size:0x140
void fn_2_24488(void) {
    DrawingSceneStruct* scene;
    switch ((s32)*(u16*)&(scene = lbl_803CC1B8)->unk_1C) {
    case 0:
        fn_2_4E878(scene, &lbl_2_data_4C68);
        scene->unk_1C = 1;
        scene->unk18 = 0;
        break;
    case 1:
        if ((s32)lbl_2_bss_1A824C->displayMode == 1) {
            lbl_2_bss_1A8234->flags[1][64] = 1;
            lbl_2_bss_1A8234->flags[8][64] = 0;
        } else {
            lbl_2_bss_1A8234->flags[8][64] = 1;
            lbl_2_bss_1A8234->flags[1][64] = 0;
        }
        break;
    }
    fn_2_53F88((s32)scene);
    fn_2_54120();
    if (lbl_2_bss_1A8234->panels[1].pending != 0) {
        fn_8000FE54();
        fn_2_53DF8(scene);
        fn_8000F8F4(scene);
        fn_2_4E858(scene);
        fn_800B0A14_removeQueue();
        scene->unk_1C = 0;
        lbl_2_bss_1A8234->panels[1].pending = 0;
    }
}

// .text:0x000245C8 size:0x44
void fn_2_245C8(void) {
    QueueEntry* task = fn_800B0A5C_insertQueue(fn_2_2416C, 2);
    task->unk1C = 0;
    fn_2_54354(lbl_2_data_1073C, 8);
}

// .text:0x0002460C size:0x44
void fn_2_2460C(void) {
    QueueEntry* task = fn_800B0A5C_insertQueue(fn_2_24238, 2);
    task->unk1C = 0;
    fn_2_54354(lbl_2_data_105FC, 2);
}

// .text:0x00024650 size:0x4C
void fn_2_24650(void) {
    QueueEntry* task = fn_800B0A5C_insertQueue(fn_2_242FC, 2);
    task->unk1C = 0;
    task->unk1E = 0;
    fn_2_54234(lbl_2_data_104EC, 2);
}

// .text:0x0002469C size:0x44
void fn_2_2469C(void) {
    QueueEntry* task = fn_800B0A5C_insertQueue(fn_2_243BC, 2);
    task->unk1C = 0;
    fn_2_54354(lbl_2_data_F0EC, 314);
}

// .text:0x000246E0 size:0x44
void fn_2_246E0(void) {
    QueueEntry* task = fn_800B0A5C_insertQueue(fn_2_24488, 2);
    task->unk1C = 0;
    fn_2_54354(lbl_2_data_9FC8, 659);
}

// .text:0x00024724 size:0x4
void fn_2_24724(void) {
    return;
}

// .text:0x00024728 size:0xD8
BOOL fn_2_24728(s32 side) {
    MenusSceneState* scene = lbl_2_bss_1A8248;
    s32 i;
    for (i = 0; i < 51; i++) {
        if (scene->choices[i].state == 0 && scene->choices[i].flag == 1 && scene->choices[i].side == side && scene->readyFlags[side] == 1) return 1;
    }
    return 0;
}

// .text:0x00024800 size:0x69C
void fn_2_24800(void) {
    return;
}

// .text:0x00024E9C size:0x14
s16 fn_2_24E9C(void) {
    return lbl_803CC1B8->loadingState;
}

// .text:0x00024EB0 size:0x14
void fn_2_24EB0(s16 state) {
    lbl_803CC1B8->loadingState = state;
}

// .text:0x00024EC4 size:0x18C
// Slot state machine: hides the slot's object (state 0), shows it (state 2, clearing
// unk_0x19774E), and in state 5 stops it, then hides it on the next call.
void fn_2_24EC4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_2_bss_1A824C->unk_0x19774E = 0;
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

// .text:0x00025050 size:0x1B0
// Slot state machine for a textured slot: 0 makes its animation entry (table 4, entry 0x399) and hides the object; 2 points the entry at unk_0x19774C and shows it; 5 hides it.
void fn_2_25050(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x399, 0);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->unk_0x19774C);
        lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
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
}

// .text:0x00025200 size:0x1B0
// Slot state machine for a textured slot: 0 makes its animation entry (table 4, entry 0x399) and hides the object; 2 points the entry at unk_0x19774C and shows it; 5 hides it.
void fn_2_25200(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x399, 0);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->unk_0x19774C);
        lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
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
}

// .text:0x000253B0 size:0x174
/* Control a scripted pane and its playback flag during show and hide commands. */
void fn_2_253B0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        break;
    case 0x25: break;
    }
}

// .text:0x00025524 size:0x258
// Slot state machine: hides the object (0); on 2 plays it if unk_0x197857 selects this slot (else hides it); 3 counts frames in unk_0x19774E and flags unk_0x197859 once the animation reaches its lbl_2_data_107BC end frame; 5 stops it and 6 hides it.
void fn_2_25524(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_2_bss_1A824C->unk_0x19774E = 0;
        if (lbl_2_bss_1A824C->unk_0x197857 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 3;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        }
        break;
    case 3:
        lbl_2_bss_1A824C->unk_0x19774E++;
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= (u32)lbl_2_data_107BC[slot->unkA]) {
            lbl_2_bss_1A824C->unk_0x197859 = 1;
            slot->state = 0x25;
        }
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

// .text:0x0002577C size:0xD4
void fn_2_2577C(DrawingSceneStruct* scene, Rep0788Item* item) {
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

// .text:0x00025850 size:0x2C
void fn_2_25850(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x0002587C size:0x1A0
/* Challenge ending presentation, script lbl_2_data_1059C pane 1:
 * logical resource 0x17 / sequence 0x64 (ZZZZ+0x19135800).
 * Command 2 shows it, enables playback and starts the fixed timeline at zero.
 * Commands 5 -> 6 -> 7 stop playback and hide it. No character/unique index
 * is read: the long CI4 strips and character animations are embedded references
 * in this timeline, not the selected team's character-name banners. */
void fn_2_2587C(DrawingSceneStruct* scene, Rep0788Item* item) {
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
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x5C = 0;
        item->state = 0x25;
        break;
    case 3: break;
    case 4: break;
    case 5:
        item->state = 6;
        break;
    case 6:
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x68 = 0;
        item->state = 7;
        break;
    case 7:
        lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x00025A1C size:0x2C
void fn_2_25A1C(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x00025A48 size:0x324
// Slot state machine: 0 picks unk64 for the stage and captain and hides the object; 2 rewinds it and 3 plays it after a 30-frame countdown; 4 holds it at the table's frame; 5 jumps to the table's exit frame, 6 stops it at frame 161, 7 hides it.
void fn_2_25A48(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53AA4(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = lbl_2_data_1050C[lbl_2_bss_1A8248->unk4415][lbl_2_bss_1A8248->unk441C];
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        slot->timer = 30;
        slot->state = 3;
        break;
    case 3:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 4;
        }
        break;
    case 4:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= (u32)lbl_2_data_1053C[lbl_2_bss_1A8248->unk4415][lbl_2_bss_1A8248->unk441C]) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_data_1053C[lbl_2_bss_1A8248->unk4415][lbl_2_bss_1A8248->unk441C] << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_data_1056C[lbl_2_bss_1A8248->unk4415][lbl_2_bss_1A8248->unk441C] << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 161) {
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

// .text:0x00025D6C size:0x2C
void fn_2_25D6C(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x00025D98 size:0x118
void fn_2_25D98(DrawingSceneStruct* scene, Rep0788Item* item) {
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
        lbl_80371C30[scene->unkIndex + item->index].obj->field_0x5C = lbl_2_bss_1A8248->unk441C << 16;
        item->state = 0x25;
        break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00025EB0 size:0x160
void fn_2_25EB0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result=fn_2_53BC8(slot);
    if((s16)result!=-1) slot->state=result;
    switch(slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x26;
        break;
    case 1: break;
    case 2: {
        s32 value=lbl_2_bss_1A824C->labels19780E[slot->unkA];
        if(value!=-1) {
            lbl_80371C30[scene->unkIndex+slot->index].obj->flags |=2;
            lbl_80371C30[scene->unkIndex+slot->index].obj->field_0x5C=value<<16;
        }else lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x25;
        break;
    }
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00026010 size:0x160
void fn_2_26010(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result=fn_2_53BC8(slot);
    if((s16)result!=-1) slot->state=result;
    switch(slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x26;
        break;
    case 1: break;
    case 2: {
        s32 value=lbl_2_bss_1A824C->labels197818[slot->unkA];
        if(value!=-1) {
            lbl_80371C30[scene->unkIndex+slot->index].obj->flags |=2;
            lbl_80371C30[scene->unkIndex+slot->index].obj->field_0x5C=value<<16;
        }else lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x25;
        break;
    }
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00026170 size:0x160
void fn_2_26170(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result=fn_2_53BC8(slot);
    if((s16)result!=-1) slot->state=result;
    switch(slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x26;
        break;
    case 1: break;
    case 2: {
        s32 value=lbl_2_bss_1A824C->labels1977A2[slot->unkA];
        if(value!=-1) {
            lbl_80371C30[scene->unkIndex+slot->index].obj->flags |=2;
            lbl_80371C30[scene->unkIndex+slot->index].obj->field_0x5C=value<<16;
        }else lbl_80371C30[scene->unkIndex+slot->index].obj->flags &=~2;
        slot->state=0x25;
        break;
    }
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x000262D0 size:0x3B4
// Slot state machine: hides the object (0); 2 hides and rewinds it; 17 picks unk64 7 or 8 by whether the stage is an unvisited early one, 18 plays it after a 140-frame countdown, 19 loops frame 160 back to 65; 5 jumps to frame 160, 6 stops it at frame 180, 7 hides it.
void fn_2_262D0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        slot->state = 3;
        break;
    case 17:
        if (isUnvisitedEarlyStage()) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 7;
            slot->timer = 140;
            slot->state = 18;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 8;
            slot->timer = 140;
            slot->state = 18;
        }
        break;
    case 18:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 19;
        }
        break;
    case 19:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 160) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 65 << 16;
        break;
    case 5:
        if (isUnvisitedEarlyStage()) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 160 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 6;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 160 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 6;
        }
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 180) {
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

// .text:0x00026684 size:0xF0
void fn_2_26684(DrawingSceneStruct* scene, Rep0788Item* item) {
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
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00026774 size:0xF0
void fn_2_26774(DrawingSceneStruct* scene, Rep0788Item* item) {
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
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00026864 size:0x290
// Slot state machine: hides the object (0); 2 rewinds it and 3 plays it after a 250-frame countdown; while idle (0x25) it loops from frame 120 back to 50; 17 jumps to frame 120, 18 stops it at frame 130, 19 and 5 hide it.
void fn_2_26864(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        slot->timer = 250;
        slot->state = 3;
        break;
    case 3:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 0x25;
        }
        break;
    case 0x25:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 120) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 50 << 16;
        }
        break;
    case 17:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 120 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 18;
        break;
    case 18:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 130) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 19;
        }
        break;
    case 19:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    }
}

// .text:0x00026AF4 size:0x17C
// Slot state machine: hides the object (0), shows it from frame 0 (2), then after a 220-frame
// countdown (3) starts playback.
void fn_2_26AF4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->timer = 220;
        slot->state = 3;
        break;
    case 3:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 0x25;
        }
        break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00026C70 size:0x310
// Slot state machine: hides the object (0); 2 plays it from frame 0, 3 starts sound 13 at frame 220 and stops at 300; 17 and 18 play 300 to 350; 5 restarts at 350, 6 stops it once the frame is 320 or more, 7 hides it.
void fn_2_26C70(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 220) lbl_2_bss_1A824C->unk_0x1976A8 = fn_80062890(13);
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 300) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 300 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 17:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 300 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 18;
        break;
    case 18:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 350) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 350 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 350 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 320) {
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

// .text:0x00026F80 size:0x138
void fn_2_26F80(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A8248->unk441C << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 0x25;
        break;
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x000270B8 size:0x204
// Slot state machine: hides the object (0); 2 plays it from frame 0 and 3 stops it at frame 220; 5 restarts it at frame 330, 6 stops it once the frame is 320 or more, 7 hides it.
void fn_2_270B8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 220) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 330 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 320) {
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

// .text:0x000272BC size:0x2C
void fn_2_272BC(DrawingSceneStruct* scene, Rep0788Item* item) {
    lbl_80371C30[scene->unkIndex + item->index].obj->flags &= ~2;
}

// .text:0x000272E8 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_272E8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002749C size:0x1C4
// Slot state machine for a textured slot: 0 hides the object, makes its animation entry (table 4, entry 0x1C7) and records it in panel.unk_0x1E76; 2 shows it with entry value panel.unk_0x1B90; 5 hides it. Always copies unk_0x12 into the low byte of field_0x58.
void fn_2_2749C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x1C7, 0);
        fn_8000FD9C(slot->unk_0x14, 1, 0);
        lbl_2_bss_1A824C->panel.unk_0x1E76 = slot->unk_0x14;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->panel.unk_0x1B90);
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 0x25: break;
    }
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00027660 size:0x1C4
// Slot state machine for a textured slot: 0 hides the object, makes its animation entry (table 4, entry 0x1C7) and records it in panel.unk_0x1E74; 2 shows it with entry value panel.unk1B8C; 5 hides it. Always copies unk_0x12 into the low byte of field_0x58.
void fn_2_27660(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x1C7, 0);
        fn_8000FD9C(slot->unk_0x14, 1, 0);
        lbl_2_bss_1A824C->panel.unk_0x1E74 = slot->unk_0x14;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->panel.unk1B8C);
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 0x25: break;
    }
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x00027824 size:0x1D0
// Slot state machine: hides the object (0); on 2 queues sound 0x83 with the lbl_2_data_3714 entry of the current unk_0x1978DB choice and plays it; from state 5 stops and hides it after a 3-frame countdown.
void fn_2_27824(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x83,
                    lbl_2_data_3714[lbl_2_bss_1A824C->unk_0x1978DB[lbl_2_bss_1A824C->unk_0x1978F0]]);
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

// .text:0x000279F4 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and in state 5
// stops and hides it after a 3-frame countdown.
void fn_2_279F4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00027B7C size:0x210
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x35C + the current unk_0x1978DB choice); 2 refreshes the entry value and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_27B7C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x35C, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->unk_0x1978DB[lbl_2_bss_1A824C->unk_0x1978F0] + 0x35C);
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

// .text:0x00027D8C size:0x150
void fn_2_27D8C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 3; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00027EDC size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_27EDC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00028090 size:0x194
// Slot state machine: hides the object (0), on 2 or 8 queues one of two sounds by unk_0x1978F6 and shows frame 5, hides it on 5.
void fn_2_28090(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) fn_800363D8(scene, slot->index, 1, 0x41, 7);
        else fn_800363D8(scene, slot->index, 1, 0x41, 8);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x00028224 size:0x138
void fn_2_28224(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x0002835C size:0x154
void fn_2_2835C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x000284B0 size:0x2E4
// Slot state machine: hides the object (0); 2 shows it stopped at frame 0; 17 plays it when unk197706 selects slot unk10 and otherwise plays it out from frame 10 at most, 18 stops it at frame 0; 5 plays it out from frame 10, 6 stops it at frame 0, 7 hides it.
void fn_2_284B0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 17:
        if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 0x25;
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
            slot->state = 18;
        }
        break;
    case 18:
        if (lbl_2_bss_1A824C->unk197706 != slot->unk10 && (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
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

// .text:0x00028794 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_28794(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00028948 size:0x3DC
// Slot state machine: hides the object (0); on 2 and while idle (0x25) plays it only when unk_0x1978F6 is set and unk197706 selects slot unk10 (8 skips the unk_0x1978F6 test); from state 5 stops and hides it after a 40-frame countdown.
void fn_2_28948(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        } else if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 8:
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        } else if (lbl_2_bss_1A824C->unk197706 == slot->unk10) {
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
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    }
}

// .text:0x00028D24 size:0x17C
/* Show a scripted pane, or hide it after a 40-frame countdown. */
void fn_2_28D24(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x25:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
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

// Plays the slot's object if mission character unk10 has its resetFlags[2] entry at 1 and stars left to earn, else stops and hides it.
static inline void playIfStarsPending(DrawingSceneStruct* scene, MenusResourceSlot* slot, s32 charID) {
    s32 resetFlag = lbl_2_bss_1A8248->signedResetFlags[2][charID];
    s32 earned = fn_8006CDC0(charID);
    s32 total = fn_2_44E2C(charID);
    if (resetFlag == 1 && earned != total) {
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
    } else {
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
    }
}

// .text:0x00028EA0 size:0x3CC
// Slot state machine: hides the object (0); on 2 (when unk_0x1978F6 is set and fn_8006C79C accepts mission character unk10) and on 8, plays it if the character's resetFlags[2] entry is 1 and it has not earned all of its stars, else hides it; from state 5 stops and hides it after a 40-frame countdown.
/* Near-miss (registers only): in one of the two playIfStarsPending blocks charID/resetFlag come out as r27/r28 instead of r28/r27. */
void fn_2_28EA0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        } else if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
            playIfStarsPending(scene, slot, lbl_800E869C[slot->unk10]);
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 8: {
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        playIfStarsPending(scene, slot, lbl_800E869C[slot->unk10]);
        slot->state = 0x25;
        break;
    }
    case 5:
        slot->timer = 40;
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

// .text:0x0002926C size:0x618
// Slot state machine: hides the object (0); on 2 without unk_0x1978F6 uses unk64 0x2C and plays it if fn_8006C79C accepts mission character unk10 and its resetFlags[0] entry is 1; otherwise, and on 8, uses unk64 0x2F and shows it only when the character has earned all of its stars (playing if its resetFlags[2] entry is 1); from state 5 stops and hides it after a 40-frame countdown.
/* Near-miss (registers only, same as fn_2_28EA0): in one block charID/resetFlag come out as r27/r28 instead of r28/r27. */
void fn_2_2926C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 charID;
    s32 resetFlag;
    s32 earned;
    s32 total;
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2C;
            if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
                if ((s32)lbl_2_bss_1A8248->resetFlags[0][lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                }
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2F;
            if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
                charID = lbl_800E869C[slot->unk10];
            resetFlag = lbl_2_bss_1A8248->signedResetFlags[2][charID];
            earned = fn_8006CDC0(charID);
            total = fn_2_44E2C(charID);
            if (resetFlag == 1 && earned == total) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else if (resetFlag == 0 && earned == total) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        }
        slot->state = 0x25;
        break;
    case 8:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2F;
        if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
            charID = lbl_800E869C[slot->unk10];
            resetFlag = lbl_2_bss_1A8248->signedResetFlags[2][charID];
            earned = fn_8006CDC0(charID);
            total = fn_2_44E2C(charID);
            if (resetFlag == 1 && earned == total) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else if (resetFlag == 0 && earned == total) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 40;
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

// .text:0x00029884 size:0x694
// Slot state machine: hides the object (0); 2 shows it and, like 8, queues sound 0x43 for unk10 and picks unk64 0x2E (playing) when fn_8006C79C accepts the mission character and its resetFlags entry is 1 (row 0 without unk_0x1978F6, else row 2), otherwise unk64 0x2D stopped at frame 0 or 1; from state 5 hides it after a 40-frame countdown.
void fn_2_29884(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x1978F6 == 0) {
            if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
                if ((s32)lbl_2_bss_1A8248->resetFlags[0][lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
                    lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2E;
                    fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
                    fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                }
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
                fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
                if ((s32)lbl_2_bss_1A8248->resetFlags[2][lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
                    lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2E;
                    fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
                    fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                }
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
                fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        }
        slot->state = 0x25;
        break;
    case 8:
        if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
            if ((s32)lbl_2_bss_1A8248->resetFlags[2][lbl_800E869C[slot->unk10]] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
                lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2E;
                fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
                fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x2D;
            fn_800363D8(scene, slot->index, 1, 0x43, slot->unk10);
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 1 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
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

// .text:0x00029F18 size:0x150
void fn_2_29F18(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002A068 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2A068(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002A21C size:0x11C
void fn_2_2A21C(DrawingSceneStruct* scene, Rep0788Item* item) {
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

// .text:0x0002A338 size:0x444
// Slot state machine for the selected mission's textured slot: 0 hides the object and makes its animation entry (table 0); 2 and 8 point it at the mission's own entry, or at the locked (0x1C6) or unknown (0x1C5) entry by stage and the character's values, and show it; 3 eases alpha unk_0x12 up to 255; 5 and 6 ease it back to 0 (at most 9 frames) and hide it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
/* Near-miss (35 lines, cases 2/8 only): same instructions, but the target loads lbl_2_bss_1A824C with a single lwz
   and colours character/mission/state/type as r8/r9/r10/r8. */
void fn_2_2A338(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 0, lbl_8010A768[0][0].id, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 8: {
        Gap3C03CObj* obj;
        s32 id;
        s32 minimum;
        s32 level;
        s32 type;
        s16 mission;
        MenusSceneState* state;
        Rep10C0State* menu = lbl_2_bss_1A824C;
        s16 character = menu->unk197706;
        mission = menu->unk_0x197710;
        state = lbl_2_bss_1A8248;
        id = lbl_8010A768[character][mission].id;
        type = lbl_8010A768[character][mission].type;
        minimum = lbl_80109AE8[character][mission].minimum;
        level = lbl_80109AE8[character][mission].level;
        obj = &state->gap3C03CObjects[lbl_800E869C[character]];
        if (type != -1 && obj->signedValues[mission][1] == 0) {
                if (state->unk4415 < level) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 2) && state->unk4415 < 1) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 4) && state->unk4415 < 2) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 8) && state->unk4415 < 3) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
            else fn_8000FE08(slot->unk_0x14, 0, 0x1C5);
        } else if (type != -1 && (s32)obj->currentValues[mission][1] == 1 && obj->signedValues[mission][0] == 0) {
                if (state->unk4415 < level) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 2) && state->unk4415 < 1) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 4) && state->unk4415 < 2) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
                else if ((minimum & 8) && state->unk4415 < 3) fn_8000FE08(slot->unk_0x14, 0, 0x1C6);
            else fn_8000FE08(slot->unk_0x14, 0, id);
        } else {
            fn_8000FE08(slot->unk_0x14, 0, id);
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 3;
        break;
    }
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
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        if (slot->unk_0x12 <= 0 || slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 7;
        }
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 1;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x0002A77C size:0x310
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 0); 2 points it at the mission character's entry for its variant and stars earned and shows it; 3 eases alpha unk_0x12 up to 255; 5 and 6 ease it back to 0 (at most 9 frames) and hide it. Always clears the entry's dirty flag and copies unk_0x12 into the low byte of field_0x58.
/* Near-miss (19 lines, case 2 only): the target keeps stars in r8 and loads lbl_2_bss_1A824C through addi + lwz. */
void fn_2_2A77C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 0, lbl_8010B3E8[0], 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 stars;
        s32 variant;
        s32 charID = lbl_800E869C[lbl_2_bss_1A824C->unk197706];
        variant = fn_2_44F14(charID);
        stars = fn_8006CDC0(charID);
        fn_8000FE08(slot->unk_0x14, 0, lbl_8010B444[variant][stars] + lbl_8010B3E8[lbl_2_bss_1A824C->unk197706]);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 3;
        break;
    }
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
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        if (slot->unk_0x12 <= 0 || slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 7;
        }
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 0;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 = (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x0002AA8C size:0x2A4
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 0, entry 8); 2 points it at the mission character's entry and shows it; 3 eases alpha unk_0x12 up to 255; 5 and 6 ease it back to 0 (at most 9 frames) and hide it. Always clears the entry's dirty flag and copies unk_0x12 into the low byte of field_0x58.
void fn_2_2AA8C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 0, 8, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 0, lbl_800E869C[lbl_2_bss_1A824C->unk197706] + 8);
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
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        slot->unk_0x12 += -slot->unk_0x12 / 4;
        slot->unk_0x12--;
        if (slot->unk_0x12 < 0) slot->unk_0x12 = 0;
        if (slot->unk_0x12 <= 0 || slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 7;
        }
        break;
    }
    lbl_80366B18.entries[slot->unk_0x14].unk_0x2F = 0;
    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 =
        (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x58 & ~0xFF) | slot->unk_0x12;
}

// .text:0x0002AD30 size:0x1AC
// Slot state machine: hides the object (0), shows it at frame unk197706 after the mission-description check (2), and from state 5 hides it after a 9-frame countdown.
void fn_2_2AD30(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        determineIfMissionDescriptionIsShown(lbl_800E869C[lbl_2_bss_1A824C->unk197706]);
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A824C->unk197706 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 7;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0002AEDC size:0x188
// Slot state machine: hides the object (0), shows it at frame unk197706 (2), and from state 5
// hides it after a 9-frame countdown.
void fn_2_2AEDC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A824C->unk197706 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 7;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0002B064 size:0x1EC
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0 or 10 frames pass,
// then hides it.
void fn_2_2B064(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0 || slot->timer-- <= 0) {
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

// .text:0x0002B250 size:0x1EC
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0 or 10 frames pass,
// then hides it.
void fn_2_2B250(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->timer = 9;
        slot->state = 6;
        break;
    case 6:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0 || slot->timer-- <= 0) {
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

// .text:0x0002B43C size:0x218
// Slot state machine: hides the object (0); on 2 or 8, if the mission's lineup slot unkA exists, plays it from frame 0 when unk_0x197710 selects it and otherwise hides it; from state 5 hides it after a 9-frame countdown.
void fn_2_2B43C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_80109AE8[lbl_2_bss_1A824C->unk197706][slot->unkA].id != -1) {
            if (lbl_2_bss_1A824C->unk_0x197710 == slot->unkA) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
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

// .text:0x0002B654 size:0x230
// Slot state machine: hides the object (0); on 2 plays it only if the mission's lineup slot unkA exists and the character's signed value for it is negative; from state 5 hides it after a 9-frame countdown.
void fn_2_2B654(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_80109AE8[lbl_2_bss_1A824C->unk197706][slot->unkA].id != -1) {
            /* FAKEMATCH: the row-array pointer makes the compiler add the 9 before the slot index. */
            s8 (*values)[2] = lbl_2_bss_1A8248->gap3C03CObjects[lbl_800E869C[lbl_2_bss_1A824C->unk197706]].signedValues;
            if (values[slot->unkA][0] < 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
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

// .text:0x0002B884 size:0x2B0
// Slot state machine: hides the object (0); on 2 or 8 plays it from frame 0 only if the mission's lineup slot unkA exists, the character's signed value for it is negative and unk_0x197710 selects it, else stops and hides it; from state 5 hides it after a 9-frame countdown.
void fn_2_2B884(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_80109AE8[lbl_2_bss_1A824C->unk197706][slot->unkA].id != -1) {
            /* FAKEMATCH: the row-array pointer makes the compiler add the 9 before the slot index. */
            s8 (*values)[2] = lbl_2_bss_1A8248->gap3C03CObjects[lbl_800E869C[lbl_2_bss_1A824C->unk197706]].signedValues;
            if (values[slot->unkA][0] < 0) {
                if (lbl_2_bss_1A824C->unk_0x197710 == slot->unkA) {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                }
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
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

// .text:0x0002BB34 size:0x270
// Slot state machine: hides the object (0); on 2 queues sound 0x5A (variant 1 if the mission's lineup slot unkA exists and the character's signed value for it is negative) and plays it; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_2BB34(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_80109AE8[lbl_2_bss_1A824C->unk197706][slot->unkA].id != -1) {
            /* FAKEMATCH: the row-array pointer makes the compiler add the 9 before the slot index. */
            s8 (*values)[2] = lbl_2_bss_1A8248->gap3C03CObjects[lbl_800E869C[lbl_2_bss_1A824C->unk197706]].signedValues;
            if (values[slot->unkA][0] < 0) {
                fn_800363D8(scene, slot->index, 1, 0x5A, 1);
            } else {
                fn_800363D8(scene, slot->index, 1, 0x5A, 0);
            }
        } else {
            fn_800363D8(scene, slot->index, 1, 0x5A, 0);
        }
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

// .text:0x0002BDA4 size:0x17C
/* Set a scripted pane label and hide it after a nine-frame countdown. */
void fn_2_2BDA4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = lbl_2_bss_1A824C->unk_0x197714 << 16;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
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

// .text:0x0002BF20 size:0x288
// Slot state machine: hides the object (0); on 2 or 8, if the mission's lineup slot unkA exists, plays or hides it by the sign of the character's value for slot unk_0x197710 (left alone when that and slot unk_0x197712 are both negative and differ); from state 5 hides it after a 9-frame countdown.
void fn_2_2BF20(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_80109AE8[lbl_2_bss_1A824C->unk197706][slot->unkA].id != -1) {
            /* FAKEMATCH: declaration order (value, first, obj) sets r6, r7, r8. */
            s8 value;
            s16 first;
            Gap3C03CObj* obj = &lbl_2_bss_1A8248->gap3C03CObjects[lbl_800E869C[lbl_2_bss_1A824C->unk197706]];
            first = lbl_2_bss_1A824C->unk_0x197710;
            value = obj->signedValues[first][0];
            if (value >= 0 || obj->signedValues[lbl_2_bss_1A824C->unk_0x197712][0] >= 0 ||
                first == lbl_2_bss_1A824C->unk_0x197712) {
                if (value < 0) {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
                } else {
                    lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
                    lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                }
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 9;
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

// .text:0x0002C1A8 size:0x1D0
// Slot state machine: hides the object (0); on 2 shows the frame stored at stats byte 0x31 of the mission character lbl_800E869C[unk197706]; from state 5 hides it after a 9-frame countdown.
void fn_2_2C1A8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 charID = lbl_800E869C[lbl_2_bss_1A824C->unk197706];
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C =
            lbl_8034E9A0.stats[charID / 9][charID % 9].unk_0x31 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    }
    case 5:
        slot->timer = 9;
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

// .text:0x0002C378 size:0x16C
/* Show a scripted pane, or hide it after a nine-frame countdown. */
void fn_2_2C378(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->timer = 9;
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

// .text:0x0002C4E4 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2C4E4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002C698 size:0x1C8
// Slot state machine: hides the object (0); on 2 shows and plays it with sound 0x6C only if copiedFlags[unkA] is 1; from state 5 hides it after a 30-frame countdown.
void fn_2_2C698(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            fn_800363D8(scene, slot->index, 1, 0x6C, slot->unkA);
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 30;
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

// .text:0x0002C860 size:0x1D0
// Slot state machine: hides and stops the object (0); on 2 shows frame unkA only if copiedFlags[unkA] is 1; from state 5 hides it after a 30-frame countdown.
void fn_2_2C860(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = slot->unkA << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 30;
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

// .text:0x0002CA30 size:0x19C
// Slot state machine: hides the object (0), shows it only if copiedFlags[unkA] is 1 (2), and from state 5 hides it after a 30-frame countdown.
void fn_2_2CA30(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 30;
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

// .text:0x0002CBCC size:0x1D8
// Slot state machine: hides the object (0); on 2 picks unk64 0x68 or 0x67 by copiedFlags[unkA] and plays it; from state 5 hides it after a 30-frame countdown.
void fn_2_2CBCC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x68;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->unk64 = 0x67;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 30;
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

// .text:0x0002CDA4 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2CDA4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002CF58 size:0x17C
/* Show a scripted pane and support delayed show commands with a one-frame timer. */
void fn_2_2CF58(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 8: case 0x1E: case 0x21:
        slot->timer = 1;
        slot->state++;
        break;
    case 9: case 0x1F: case 0x22:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 6: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x0002D0D4 size:0x434
// Slot state machine: hides the object (0); 2 shows frame 5 and queues sound 0x41 for unk_0x197730; 30 to 32 play back to frame 0, requeue the sound and play 10 down to 5; 33 to 35 do the same forwards (5 to 10, then 0 to 5); 8 requeues the sound at frame 5; 5 hides it at frame 5.
void fn_2_2D0D4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x0002D508 size:0x138
void fn_2_2D508(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x0002D640 size:0x284
// Slot state machine: hides the slot's object (state 0); in states 2 and 0x25 shows and plays it
// only while the scene's unk197706 selects this slot (unk10); in state 5 hides it after a
// 40-frame countdown.
void fn_2_2D640(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002D8C4 size:0x1E4
// Slot state machine: hides the object (0); on 2 shows it unless fn_8006C79C accepts mission character unk10 and its rosterFlags entry is 1; from state 5 hides it after a 40-frame countdown.
void fn_2_2D8C4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 charID = lbl_800E869C[slot->unk10];
        s32 rosterFlag = lbl_2_bss_1A8248->rosterFlags[charID];
        if (fn_8006C79C(charID)) {
            if (rosterFlag == 1) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        }
        slot->state = 0x25;
        break;
    }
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

// .text:0x0002DAA8 size:0x200
// Slot state machine: hides the object (0); on 2 plays it only if fn_8006C79C accepts mission character unk10 and its rosterFlags entry is 1; from state 5 hides it after a 40-frame countdown.
void fn_2_2DAA8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 charID = lbl_800E869C[slot->unk10];
        s32 rosterFlag = lbl_2_bss_1A8248->rosterFlags[charID];
        if (fn_8006C79C(charID)) {
            if (rosterFlag == 1) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    }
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

// .text:0x0002DCA8 size:0x1D0
// Slot state machine: hides the object (0); on 2 queues sound 0x43 for unk10 and shows frame 0 if fn_8006C79C accepts that mission character, else frame 1; from state 5 hides it after a 40-frame countdown.
void fn_2_2DCA8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (fn_8006C79C(lbl_800E869C[slot->unk10]) == 1) {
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

// .text:0x0002DE78 size:0x150
void fn_2_2DE78(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002DFC8 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2DFC8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002E17C size:0x11C
void fn_2_2E17C(DrawingSceneStruct* scene, Rep0788Item* item) {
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

// .text:0x0002E298 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2E298(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x0002E44C size:0x17C
/* Position a scripted pane at screen center and control its playback visibility. */
void fn_2_2E44C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        lbl_80371C30[scene->unkIndex + slot->index].obj->pos.x = 320.0f;
        lbl_80371C30[scene->unkIndex + slot->index].obj->pos.y = 0.0f;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 0x25;
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 3: break;
    case 4: break;
    case 0x25: break;
    }
}

// .text:0x0002E5C8 size:0x208
// Slot state machine: hides the object (0), plays it (2); at frame 200 raises display flag [1][48] if unk_0x4446 is set (3), and at frame 260 stops and hides it (4); 5 hides it.
void fn_2_2E5C8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 200) {
            if (lbl_2_bss_1A8248->unk_0x4446 != 0) lbl_2_bss_1A8234->flags[1][48] = 1;
            slot->state = 4;
        }
        /* fallthrough */
    case 4:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 260) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        }
        break;
    case 5:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 0x25: break;
    }
}

// .text:0x0002E7D0 size:0x414
// Slot state machine: hides the object (0); 2 and 3 play frames 0 to 14 when unk_0x444B is -1; 8 and 9 play frames 15 to 25 when unk_0x444C is -1; 20 to 22 replay 0 to 14 after a 30-frame countdown; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_2E7D0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A8248->unk_0x444B == -1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 3;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            slot->state = 0x25;
        }
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 14) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 14 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 8:
        if (lbl_2_bss_1A8248->unk_0x444C == -1) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 15 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 9;
        } else {
            slot->state = 0x25;
        }
        break;
    case 9:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 25) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 25 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 20:
        slot->timer = 30;
        slot->state = 21;
        break;
    case 21:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 22;
        }
        break;
    case 22:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 14) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 14 << 16;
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

// .text:0x0002EBE4 size:0x3E8
// Slot state machine: hides the object (0); 2 and 3 queue sound 0x64 for unk_0x444B (unless it is -1) and play frames 0 to 10; 8 and 9 play 11 to 21 and return to 10; 20 to 22 play 22 to 45 and hide it; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_2EBE4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if (lbl_2_bss_1A8248->unk_0x444B == -1) {
            slot->state = 0x25;
        } else {
            fn_800363D8(scene, slot->index, 4, 0x64, lbl_2_bss_1A8248->unk_0x444B);
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            slot->state = 3;
        }
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 8:
        fn_800363D8(scene, slot->index, 4, 0x64, lbl_2_bss_1A8248->unk_0x444B);
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 11 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 9;
        break;
    case 9:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 21) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 20:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 22 << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        slot->state = 21;
        break;
    case 21:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 45) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 22;
        }
        break;
    case 22:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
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

// .text:0x0002EFCC size:0x578
// Slot state machine for one digit (unkA: hundreds, tens, ones) of the counter display: 2 latches the scene counter and plays the digit in; 17 and 20 redraw the latched digit when it differs from unk_0x19773C; 30 and 33 draw the live counter; 5 plays it out, 6 stops it at frame 0, 7 hides it.
void fn_2_2EFCC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 digit;
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->unkA) {
    case 0: digit = lbl_2_bss_1A824C->unk_0x197736 / 100; break;
    case 1: digit = (lbl_2_bss_1A824C->unk_0x197736 / 10) % 10; break;
    case 2: digit = lbl_2_bss_1A824C->unk_0x197736 % 10; break;
    }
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
        lbl_2_bss_1A824C->unk_0x197734 = lbl_2_bss_1A8248->counter;
        lbl_2_bss_1A824C->unk_0x197736 = lbl_2_bss_1A824C->unk_0x19773C = lbl_2_bss_1A8248->counter;
        switch (slot->unkA) {
        case 0: digit = lbl_2_bss_1A824C->unk_0x197736 / 100; break;
        case 1: digit = (lbl_2_bss_1A824C->unk_0x197736 / 10) % 10; break;
        case 2: digit = lbl_2_bss_1A824C->unk_0x197736 % 10; break;
        }
        fn_800363D8(scene, slot->index, 1, 13, digit);
        slot->state = 3;
        break;
    case 3:
        if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 21) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
            slot->state = 0x25;
        }
        break;
    case 17:
        if (lbl_2_bss_1A824C->unk_0x197736 != lbl_2_bss_1A824C->unk_0x19773C) {
            fn_800363D8(scene, slot->index, 1, 13, digit);
            slot->state = 18;
        } else {
            slot->state = 0x25;
        }
        break;
    case 18:
        slot->state = 0x25;
        break;
    case 20:
        if (lbl_2_bss_1A824C->unk_0x197736 != lbl_2_bss_1A824C->unk_0x19773C) {
            fn_800363D8(scene, slot->index, 1, 13, digit);
            slot->state = 21;
        } else {
            slot->state = 0x25;
        }
        break;
    case 21:
        slot->state = 0x25;
        break;
    case 30:
    case 33:
        switch (slot->unkA) {
        case 0: digit = lbl_2_bss_1A8248->counter / 100; break;
        case 1: digit = (lbl_2_bss_1A8248->counter / 10) % 10; break;
        case 2: digit = lbl_2_bss_1A8248->counter % 10; break;
        }
        fn_800363D8(scene, slot->index, 1, 13, digit);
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

// .text:0x0002F544 size:0x1CC
// Slot state machine: hides the object (0); on 2 lists the choiceGrid entries other than the current captain's character and shows the unkA-th as its frame; from state 5 hides it after a 25-frame countdown.
/* Near-miss: out and state come out in r6/r5 instead of r5/r6 (see unit notes). */
void fn_2_2F544(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s16 others[16];
        /* FAKEMATCH: declaration order sets the volatile registers (out, state, id, i = r5..r8). */
        s16* out = others;
        MenusSceneState* state = lbl_2_bss_1A8248;
        s16 id;
        s16 i;
        for (i = 0; i < 9; i++) {
            id = state->choiceGrid[i][0];
            if (id != lbl_803CB8F0[state->unk441C]) *out++ = id;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = others[slot->unkA] << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    }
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

// .text:0x0002F710 size:0x194
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_2F710(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x11:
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

// .text:0x0002F8A4 size:0x1D8
// Slot state machine: hides the slot's object (state 0), sets it up through fn_800363D8 and shows
// it (state 2), and from state 5 plays it out (mode 4), stops it once the upper half of
// field_0x5C reaches 0, then hides it.
void fn_2_2F8A4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 6, lbl_2_bss_1A8248->unk4415);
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

// .text:0x0002FA7C size:0x150
void fn_2_2FA7C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x11: slot->state = 0x25; break;
    case 5: slot->timer = 25; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0002FBCC size:0x134
void fn_2_2FBCC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 25; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0002FD00 size:0x150
void fn_2_2FD00(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 0x11: slot->state = 0x25; break;
    case 5: slot->timer = 14; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x0002FE50 size:0x26C
// Slot state machine: hides the object (0); on 2 or 17 rewinds it and plays it only when unk_0x197728 selects slot unkA (17 also stops the others); from state 5 hides it after a 14-frame countdown.
void fn_2_2FE50(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x197728 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 17:
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
        if (lbl_2_bss_1A824C->unk_0x197728 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 14;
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

// .text:0x000300BC size:0x2E0
// Slot state machine: hides the object (0); 2 rewinds and shows it, playing only when unk_0x197728 selects slot unkA; 17 and 18 play the selected slot and wind the others back to frame 0; 5 stops it and hides it after a 14-frame countdown.
void fn_2_300BC(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x197728 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    case 17:
        if (lbl_2_bss_1A824C->unk_0x197728 == slot->unkA) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 10) lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        }
        slot->state = 18;
        break;
    case 18:
        if (lbl_2_bss_1A824C->unk_0x197728 != slot->unkA && (lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
        }
        break;
    case 5:
        slot->timer = 14;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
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

// .text:0x0003039C size:0x33C
void fn_2_3039C(void) {
    return;
}

// .text:0x000306D8 size:0x1BC
// Slot state machine: hides the object (0); on 2 queues sound 0x65 for entry unkA + unk_0x19772A (20 if its flags19789F value is 2) and shows it; 8 and 17 only requeue the sound; from state 5 hides it after a 14-frame countdown.
void fn_2_306D8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2: {
        s32 entry = slot->unkA + lbl_2_bss_1A824C->unk_0x19772A;
        fn_800363D8(scene, slot->index, 1, 0x65, (s32)(u8)lbl_2_bss_1A824C->flags19789F[entry] == 2 ? 20 : entry); /* FAKEMATCH: casts force lbz + signed cmpwi */
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    }
    case 8:
    case 17: {
        s32 entry = slot->unkA + lbl_2_bss_1A824C->unk_0x19772A;
        fn_800363D8(scene, slot->index, 1, 0x65, (s32)(u8)lbl_2_bss_1A824C->flags19789F[entry] == 2 ? 20 : entry); /* FAKEMATCH: casts force lbz + signed cmpwi */
        slot->state = 0x25;
        break;
    }
    case 5:
        slot->timer = 14;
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

// .text:0x00030894 size:0x3B8
// Slot state machine: hides the object (0); on 2, 8 or 17 plays it if purchase unkA + unk_0x19772A is owned and either free (lbl_2_data_373C is 0) or the one selected by unk_0x444B, else hides it; 5 stops it and hides it after a 14-frame countdown.
void fn_2_30894(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA + lbl_2_bss_1A824C->unk_0x19772A] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            if (lbl_2_data_373C[slot->unkA + lbl_2_bss_1A824C->unk_0x19772A] == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else if (lbl_2_bss_1A8248->unk_0x444B == slot->unkA + lbl_2_bss_1A824C->unk_0x19772A) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 8:
    case 17:
        if ((s32)lbl_2_bss_1A8248->copiedFlags[slot->unkA + lbl_2_bss_1A824C->unk_0x19772A] == 1) { /* FAKEMATCH: cast forces the signed cmpwi */
            if (lbl_2_data_373C[slot->unkA + lbl_2_bss_1A824C->unk_0x19772A] == 0) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else if (lbl_2_bss_1A8248->unk_0x444B == slot->unkA + lbl_2_bss_1A824C->unk_0x19772A) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
            } else {
                lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
            }
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        slot->state = 0x25;
        break;
    case 5:
        slot->timer = 14;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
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

// .text:0x00030C4C size:0x134
void fn_2_30C4C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 14; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00030D80 size:0x178
/* Select a pane label from the active menu row and hide it after fourteen frames. */
void fn_2_30D80(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 0x11: {
        s32 row = lbl_2_bss_1A824C->unk_0x197726;
        s32 label = 20;
        if (lbl_2_bss_1A824C->flags19789F[slot->unkA + row] != 2) label = row;
        lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = label << 16;
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags |= 2;
        slot->state = 0x25;
        break;
    }
    case 5:
        slot->timer = 14;
        slot->state = 6;
        break;
    case 6:
        if (slot->timer-- <= 0) lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        break;
    case 8: break;
    case 0x24: break;
    case 0x25: break;
    }
}

// .text:0x00030EF8 size:0x1A4
// Slot state machine: hides the slot's object (state 0), shows it restarted (states 2 and 17),
// and from state 5 plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0,
// then hides it.
void fn_2_30EF8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
    case 0x11:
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

// .text:0x0003109C size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_3109C(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00031250 size:0x134
void fn_2_31250(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 14; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00031384 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_31384(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00031538 size:0x1C0
// Slot state machine: hides the slot's object (state 0), sets it up through fn_800363D8 and shows
// it (state 2), and in state 5 stops and hides it after a 3-frame countdown.
void fn_2_31538(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x83, lbl_2_bss_1A824C->unk_0x197868[lbl_2_bss_1A824C->unk_0x197867]);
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

// .text:0x000316F8 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and in state 5
// stops and hides it after a 3-frame countdown.
void fn_2_316F8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00031880 size:0x210
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x316 + the current unk_0x197868 choice); 2 refreshes the entry value and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_31880(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x316, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A824C->unk_0x197868[lbl_2_bss_1A824C->unk_0x197867] + 0x316);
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

// .text:0x00031A90 size:0x150
void fn_2_31A90(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 3; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00031BE0 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_31BE0(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00031D94 size:0x1BC
extern s16 lbl_2_data_38C0[6]; /* last argument of fn_800363D8, by lbl_2_bss_1A8248->unk441C */

// Slot state machine: hides the slot's object (state 0), sets it up through fn_800363D8 and shows
// it (state 2), and in state 5 stops and hides it after a 3-frame countdown.
void fn_2_31D94(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_800363D8(scene, slot->index, 1, 0x83, lbl_2_data_38C0[lbl_2_bss_1A8248->unk441C]);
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

// .text:0x00031F50 size:0x188
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and in state 5
// stops and hides it after a 3-frame countdown.
void fn_2_31F50(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000320D8 size:0x20C
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x30C + unk441C); 2 refreshes the entry value and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_320D8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, lbl_2_bss_1A8248->unk441C + 0x30C, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, lbl_2_bss_1A8248->unk441C + 0x30C);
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

// .text:0x000322E4 size:0x150
void fn_2_322E4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
    case 5: slot->timer = 3; slot->state = 6; break;
    case 6:
        if (slot->timer-- <= 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        }
        break;
    case 0x25: break;
    }
}

// .text:0x00032434 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_32434(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000325E8 size:0x1EC
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x30B); 2 refreshes the entry value and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_325E8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x30B, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, 0x30B);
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

// .text:0x000327D4 size:0xF0
void fn_2_327D4(DrawingSceneStruct* scene, Rep0788Item* item) {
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
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x000328C4 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_328C4(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00032A78 size:0x1EC
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x30A); 2 refreshes the entry value and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_32A78(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x30A, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        fn_8000FE08(slot->unk_0x14, 4, 0x30A);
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

// .text:0x00032C64 size:0xF0
void fn_2_32C64(DrawingSceneStruct* scene, Rep0788Item* item) {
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
    case 5: break;
    case 0x25: break;
    }
}

// .text:0x00032D54 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_32D54(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x00032F08 size:0x2C0
// Slot state machine for a textured slot: 0 hides the object and makes its animation entry (table 4, entry 0x2E0); 2 sets the entry value picked by panel.unk_0x1E88 and shows it; 5 hides it. Always marks the entry dirty and copies unk_0x12 into the low byte of field_0x58.
void fn_2_32F08(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
    s32 result = fn_2_53BC8(slot);
    if ((s16)result != -1) slot->state = result;
    switch (slot->state) {
    case 0:
        lbl_80371C30[scene->unkIndex + slot->index].obj->flags &= ~2;
        slot->unk_0x12 = 0xFF;
        slot->unk_0x14 = fn_8000F988(scene, slot->index, slot->unk10, 4, 0x2E0, 0);
        slot->state = 0x26;
        break;
    case 1: break;
    case 2:
        switch (lbl_2_bss_1A824C->panel.unk_0x1E88) {
        case 0: fn_8000FE08(slot->unk_0x14, 4, 0x2E0); break;
        case 1: fn_8000FE08(slot->unk_0x14, 4, 0x2E1); break;
        case 2: fn_8000FE08(slot->unk_0x14, 4, 0x2E2); break;
        case 3: fn_8000FE08(slot->unk_0x14, 4, 0x357); break;
        case 4: fn_8000FE08(slot->unk_0x14, 4, 0x2DE); break;
        case 5: fn_8000FE08(slot->unk_0x14, 4, 0x312); break;
        case 6: fn_8000FE08(slot->unk_0x14, 4, 0x313); break;
        case 7: fn_8000FE08(slot->unk_0x14, 4, 0x314); break;
        case 8: fn_8000FE08(slot->unk_0x14, 4, 0x315); break;
        }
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

// .text:0x000331C8 size:0x44C
// Slot state machine: hides the object (0); 2 shows it and, by unk_0x1976DE, plays forward from frame 0 or backward from 15; 3 and the idle state (0x25) hold it at frame 5 or 10; 5 reverses it, 6 stops it at frame 0 or 15, 7 hides it.
void fn_2_331C8(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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
        if (lbl_2_bss_1A824C->unk_0x1976DE == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 15 << 16;
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        }
        slot->state = 3;
        break;
    case 3:
        if (lbl_2_bss_1A824C->unk_0x1976DE == 0) {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) >= 5) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 5 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 0x25;
            }
        } else {
            if ((lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C >> 16) <= 10) {
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x5C = 10 << 16;
                lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 0;
                slot->state = 0x25;
            }
        }
        break;
    case 0x25:
        if (lbl_2_bss_1A824C->unk_0x1976DE == 0) {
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
        if (lbl_2_bss_1A824C->unk_0x1976DE == 0) {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 4;
        } else {
            lbl_80371C30[scene->unkIndex + slot->index].obj->field_0x68 = 1;
        }
        slot->state = 6;
        break;
    case 6:
        if (lbl_2_bss_1A824C->unk_0x1976DE == 0) {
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

// .text:0x00033614 size:0x10C
void fn_2_33614(DrawingSceneStruct* scene, Rep0788Item* item) {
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

// .text:0x00033720 size:0x1B4
// Slot state machine: hides the slot's object (state 0), shows it (state 2), and from state 5
// plays it out (mode 4), stops it once the upper half of field_0x5C reaches 0, then hides it.
void fn_2_33720(DrawingSceneStruct* scene, MenusResourceSlot* slot) {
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

// .text:0x000338D4 size:0x59C
void fn_2_338D4(void) {
    return;
}
