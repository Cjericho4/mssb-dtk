#define SQRT2_LINKAGE static
#define REP_HEADER_DATA_FN getRepHeaderData_menus_rep_0AB0
#include "menus/rep_0AB0.h"
#include "menus/records_work.h"
#include "menus/rep_0B08.h"
#include "menus/text_71EC4.h"
#include "menus/text_5E84C.h"
#include "menus/text_579B4.h"
#include "header_rep_data.h"
#include "Unknown/File_0x800b0a14.h"
#include "static/UnknownHomes_Static.h"
#include "menus/yd_step.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/gx.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"
#include <string.h>
#include "HugeAnimStruct.h"

typedef struct RecordCharacterFlags {
    u8 _0000[0xCF18];
    /* 0xCF18 */ u8 flags[NUM_CHOOSABLE_CHARACTERS];
    u8 _CF4E[0xCF64 - 0xCF4E];
} RecordCharacterFlags;

extern RecordCharacterFlags lbl_80354768;
extern u8 menuNumber[0x28];
extern u8 *lbl_2_bss_1A8234;
extern u8 *lbl_2_bss_1A823C;
extern u8 lbl_2_data_268A8[0x2E10];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} lbl_800FEF70[];
extern u8 lbl_800EFBA4[0x10];
extern u8 lbl_8037169C[0x1C];
extern u8 lbl_2_data_20C68[];
void fn_80053FE8(void);
void fn_2_54354(void *arg0, int count);
void fn_2_4E878(DrawingSceneStruct *item, void *data);
void fn_2_4E858(DrawingSceneStruct *item);
void fn_2_53F88(DrawingSceneStruct *item);
void fn_2_53DF8(DrawingSceneStruct *item);
void fn_2_54120(void);
void fn_8000F8F4(DrawingSceneStruct *item);
void text_freeAllBlocks(void);
void fn_2_8DFB0(void);
void fn_2_94854(int arg0);
void menuCamera_setFollowSlot(int arg0);
void menuCamera_setEyeFollowsSlot(int arg0);
void menuCamera_snapToPreset(void);
void fn_2_903A8(int arg0);
void fn_2_92654(int arg0, int arg1);
void fn_2_4E7EC(void);
void fn_2_8FD14(void);
void fn_2_8AEE0(void);
void fn_2_47FF8(void);
void fn_2_47CFC(void);
extern u8 lbl_2_bss_33FBF0[];
void fn_2_1FFC4(int arg0);
void fn_2_1FF10(int arg0);
void fn_2_1FF14(int arg0);
void fn_2_1FF0C(int arg0);
void fn_2_489DC(void);
extern u8 lbl_2_bss_A168;
extern u8 lbl_2_bss_A169;
extern u8 *lbl_2_bss_1A8248;
void changeScene(u8 scene, u16 arg1);
void resetGameStadiumStateOnExit(void);
void fn_8000F4B8(int arg0, int arg1, int arg2, int arg3);
void fn_2_54474(void);
void fn_2_904A8(void);
void fn_2_9257C(void);
void fn_80035B50(int arg0);
void fn_800ACFB0(void *arg0);
extern u8 lbl_803616CC[];
extern u8 *lbl_2_bss_340140;
extern u8 *lbl_2_bss_3401BC;
extern u8 lbl_2_bss_3401C0[];
extern u8 superstarUnlocked[];
extern u8 screenTextArray[];
extern u8 lbl_2_bss_1A8250[];
extern menuControlStruct *menuControlVariables;
extern u8 *lbl_2_bss_1A8230;
s32 sndFXStartEx(u16 soundId, u8 volume, u8 pan, u8 unk);
extern s32 lbl_2_data_35A0[];
extern s16 lbl_2_data_296B8[];
extern E(u8, CHAR_ID) lbl_800E869C[32];
void fn_2_8E6A4(void);
void fn_8006C2B4(void *dst, void *src);

#define RECORD_PAD (g_PadInput[lbl_2_bss_1A824C->activePort])
#define WA(off)   (lbl_2_bss_1A8234[(off)])
#define WAH(off)  (*(s16 *)&lbl_2_bss_1A8234[(off)])
#define WCH(off)  (*(s16 *)&lbl_2_bss_1A823C[(off)])
#define NODE_S16(n, off) (*(s16 *)((u8 *)(n) + (off)))
#define NODE_U16(n, off) (*(u16 *)((u8 *)(n) + (off)))
#define NODE_U8(n, off)  (*(u8 *)((u8 *)(n) + (off)))

#define SET_MENU(id)                                  \
    menuNumber[0] = (id);                             \
    menuNumber[9] = menuNumber[8];                    \
    menuNumber[8] = lbl_800FEF70[(id)].label

static inline void updateRecordGridCursor(void) {
    E(u16, INPUT_BUTTON) pad = RECORD_PAD.rep;

    if (pad & INPUT_BUTTON_LEFT) {
        lbl_2_bss_1A824C->cursorColumn--;
        if (lbl_2_bss_1A824C->cursorColumn == 0 &&
            (lbl_2_bss_1A824C->cursorRow == 0 || lbl_2_bss_1A824C->cursorRow == 5)) {
            lbl_2_bss_1A824C->cursorColumn = 4;
        } else if (lbl_2_bss_1A824C->cursorColumn < 0) {
            lbl_2_bss_1A824C->cursorColumn = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_RIGHT) {
        lbl_2_bss_1A824C->cursorColumn++;
        if (lbl_2_bss_1A824C->cursorColumn == 5 &&
            (lbl_2_bss_1A824C->cursorRow == 0 || lbl_2_bss_1A824C->cursorRow == 5)) {
            lbl_2_bss_1A824C->cursorColumn = 1;
        } else if (lbl_2_bss_1A824C->cursorColumn > 5) {
            lbl_2_bss_1A824C->cursorColumn = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    pad = RECORD_PAD.rep;
    if (pad & INPUT_BUTTON_UP) {
        lbl_2_bss_1A824C->cursorRow--;
        if (lbl_2_bss_1A824C->cursorRow == 0 &&
            (lbl_2_bss_1A824C->cursorColumn == 0 || lbl_2_bss_1A824C->cursorColumn == 5)) {
            lbl_2_bss_1A824C->cursorRow = 4;
        } else if (lbl_2_bss_1A824C->cursorRow < 0) {
            lbl_2_bss_1A824C->cursorRow = 5;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (pad & INPUT_BUTTON_DOWN) {
        lbl_2_bss_1A824C->cursorRow++;
        if (lbl_2_bss_1A824C->cursorRow == 5 &&
            (lbl_2_bss_1A824C->cursorColumn == 0 || lbl_2_bss_1A824C->cursorColumn == 5)) {
            lbl_2_bss_1A824C->cursorRow = 1;
        } else if (lbl_2_bss_1A824C->cursorRow > 5) {
            lbl_2_bss_1A824C->cursorRow = 0;
        }
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    lbl_2_bss_1A824C->selectedCharacter =
        lbl_2_data_296B8[lbl_2_bss_1A824C->cursorColumn + lbl_2_bss_1A824C->cursorRow * 6];
}

static inline void copySelectedRecord(void) {
    s32 index = lbl_2_bss_1A824C->selectedCharacter;
    s32 i;

    for (i = 0; i < 6; i++) {
        lbl_2_bss_1A824C->character.values[i] = lbl_2_bss_1A8240->characters[index].values[i];
        lbl_2_bss_1A824C->character.flags[i] = lbl_2_bss_1A8240->characters[index].flags[i];
    }
    lbl_2_bss_1A824C->character._13 = lbl_2_bss_1A8240->characters[index]._13;
    lbl_2_bss_1A824C->character._14 = lbl_2_bss_1A8240->characters[index]._14;
    lbl_2_bss_1A824C->character._12 = lbl_2_bss_1A8240->characters[index]._12;

    fn_8006C2B4(lbl_2_bss_1A824C->summary, &lbl_2_bss_1A824C->character);
    memcpy(&lbl_2_bss_1A824C->original, &lbl_2_bss_1A824C->character, sizeof(CharacterRecord));
    memcpy(lbl_2_bss_1A824C->originalSummary, lbl_2_bss_1A824C->summary, sizeof(lbl_2_bss_1A824C->summary));

    lbl_2_bss_1A824C->character.values[0] = lbl_2_bss_1A824C->original.values[0];
    lbl_2_bss_1A824C->character.values[1] = lbl_2_bss_1A824C->original.values[1];
    lbl_2_bss_1A824C->character.values[2] = lbl_2_bss_1A824C->original.values[3];
    lbl_2_bss_1A824C->character.values[3] = lbl_2_bss_1A824C->original.values[4];
    lbl_2_bss_1A824C->character.values[4] = lbl_2_bss_1A824C->original.values[2];
    lbl_2_bss_1A824C->character.values[5] = lbl_2_bss_1A824C->original.values[5];
    lbl_2_bss_1A824C->summary[0] = lbl_2_bss_1A824C->originalSummary[0];
    lbl_2_bss_1A824C->summary[1] = lbl_2_bss_1A824C->originalSummary[1];
    lbl_2_bss_1A824C->summary[2] = lbl_2_bss_1A824C->originalSummary[3];
    lbl_2_bss_1A824C->summary[3] = lbl_2_bss_1A824C->originalSummary[4];
    lbl_2_bss_1A824C->summary[4] = lbl_2_bss_1A824C->originalSummary[2];
    lbl_2_bss_1A824C->summary[5] = lbl_2_bss_1A824C->originalSummary[5];
}

static inline void loadRankings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        if (i == 6) {
            for (j = 0; j < 5; j++) {
                copyLastScore(i, j);
            }
        } else {
            for (j = 0; j < 5; j++) {
                copyMappedScore(i, j);
            }
        }
    }
    copyOverallRecords();
}

// .text:0x0005E104 size:0x748 mapped:0x8069D198
void recordsScreen(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *d;
    s32 i;
    Static_MSSB_Data *stats = &Static_Stats_Tables;

    lbl_2_bss_1A824C = (RecordsWork *)lbl_2_bss_1A8250;
    lbl_2_bss_1A8248 = (u8 *)&g_Challenge;
    lbl_2_bss_1A8244 = (void *)superstarUnlocked;
    lbl_2_bss_1A8240 = (SavedRecords *)lbl_803616CC;
    lbl_2_bss_1A823C = (u8 *)&g_MenuControl;
    lbl_2_bss_1A8234 = lbl_2_bss_1A8250;
    lbl_2_bss_1A8230 = lbl_2_bss_1A8250 + 0x162998;
    lbl_2_bss_340140 = HUGE_ANIM_BYTES;
    lbl_2_bss_3401BC = lbl_2_bss_3401C0;

    switch (menuControlVariables->currentState) {
    case 0:
        resetGameStadiumStateOnExit();
        memset(lbl_2_bss_1A8250, 0, 0x1978FC);
        fn_2_54474();
        menuControlVariables->currentState = 1;
        fn_2_5EB78();
        loadRankings();
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        lbl_2_bss_1A824C->activePort = stats->playerNumberByPort[0];
        fn_8000F4B8(0, -1, -1, -1);
        WCH(0x32) = 0;
        break;

    case 1:
        d = insertSceneTask(fn_2_5ED3C, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        menuControlVariables->currentState = 2;
        break;

    case 2:
        if (item->state == 1) {
            menuControlVariables->currentState = 3;
        }
        break;

    case 3:
        WA(0x162992) = 0;
        menuNumber[0] = 0x53;
        insertSceneTask(fn_80053FE8, 0);
        d = insertSceneTask(fn_2_5AE54, 0);
        NODE_U16(d, 0x1C) = 0;
        NODE_U16(d, 0x1E) = 0;
        fn_2_54354(lbl_2_data_268A8, 0x2E0);
        WA(0x162604) = 1;
        WA(0x162605) = 1;
        fn_2_6ACF4();
        insertSceneTask(fn_2_71F60, 2);
        {
            f32 zero = 0.0f;
            Vec v;
            v.z = zero;
            v.y = zero;
            v.x = zero;
            fn_2_6AB3C(0, &v, 0.0f);
        }
        fn_2_72054(0, 0);
        fn_2_904A8();
        insertSceneTask(fn_2_9257C, 2);
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_903A8(i);
            fn_2_92654(i, 0);
        }
        insertSceneTask(fn_2_5DC5C, 2);
        item->state = 0;
        lbl_2_bss_1A824C->_197730 = 0;
        lbl_2_bss_1A824C->_197732 = 0;
        menuControlVariables->currentState = 4;
        break;

    case 4:
        menuControlVariables->currentState = 5;
        break;

    case 5:
        changeScene(1, 6);
        menuControlVariables->currentState = 6;
        break;

    case 6:
        if (lbl_8037169C[0x12] != 0) {
            menuControlVariables->currentState = 7;
        }
        break;

    case 7:
        if (item->state == 1) {
            menuNumber[5] = 1;
            WA(0x162992) = 1;
            lbl_2_bss_1A8230[0x32A86] = 1;
            menuControlVariables->currentState = 8;
        }
        break;

    case 8:
        lbl_2_bss_1A824C->_1972BC = 1;
        lbl_2_bss_1A824C->_1972C0 = 1;
        resetGameStadiumStateOnExit();
        fn_80035B50(10);
        if (*(void **)((u8 *)screenTextArray + 0x7A0) != NULL) {
            fn_800ACFB0(*(void **)((u8 *)screenTextArray + 0x7A0));
            *(void **)((u8 *)screenTextArray + 0x7A0) = NULL;
        }
        lbl_2_bss_1A823C[0x34] = 0;
        menuControlVariables->currentState = 0;
        changeScreenVariables(5);
        WCH(0x32) = 0;
        break;
    }
}

// .text:0x0005DC5C size:0x4A8 mapped:0x8069CCF0
void fn_2_5DC5C(void) {
    DrawingSceneStruct *item = currentDrawingItem;

    switch (WCH(0x32)) {
    case 0:
        SET_MENU(0x53);
        WCH(0x32) = 1;
        break;

    case 1:
        WA(0x16264A) = 1;
        WA(0x16264B) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 2;
        break;

    case 2:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
        }
        break;

    case 3: {
        s16 cursor;

        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            cursor = lbl_2_bss_1A824C->_1976FE;
            lbl_2_bss_1A824C->_1976FE = (cursor + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            cursor = lbl_2_bss_1A824C->_1976FE;
            lbl_2_bss_1A824C->_1976FE = (cursor + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            WCH(0x32) = 4;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 6;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    }

    case 4:
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 5;
        break;

    case 5:
        if (WAH(0x162600)-- == 0) {
            WA(0x16264C) = 1;
            switch (lbl_2_bss_1A824C->_1976FE) {
            case 0:
                lbl_2_bss_1A824C->_197730 = 5;
                currentDrawingItem->func = fn_2_5A224;
                break;
            case 1:
                lbl_2_bss_1A824C->_197730 = 0;
                currentDrawingItem->func = fn_2_5D26C;
                break;
            case 2:
                lbl_2_bss_1A824C->_197730 = 2;
                currentDrawingItem->func = fn_2_5C5B8;
                break;
            case 3:
                lbl_2_bss_1A824C->_197730 = 3;
                currentDrawingItem->func = fn_2_5AFB0;
                break;
            }
            WCH(0x32) = 0;
        }
        break;

    case 6:
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 7;
        break;

    case 7:
        if (WAH(0x162600)-- == 0) {
            changeScene(3, 6);
            WCH(0x32) = 8;
        }
        break;

    case 8:
        if (lbl_8037169C[0x13] != 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        WCH(0x32) = 0;
        break;

    case 10: {
        DrawingSceneStruct *d = insertSceneTask(fn_2_587F8, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 11;
        break;
    }

    case 11:
        if (item->state == 1) {
            WCH(0x32) = 3;
        }
        break;
    }
}

// .text:0x0005D26C size:0x9F0 mapped:0x8069C300
void fn_2_5D26C(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *d;
    u16 count;
    s8 idx;
    E(u16, INPUT_BUTTON) pad;
    s16 v;
    s32 i;

    switch (WCH(0x32)) {
    case 0:
        resetGameStadiumStateOnExit();
        lbl_2_bss_1A824C->_197848 = 2;
        lbl_2_bss_1A824C->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        WCH(0x32) = 1;
        break;

    case 1:
        if (item->state == 1) {
            fn_2_94854(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            WCH(0x32) = 2;
        }
        break;

    case 2:
        WCH(0x32) = 3;
        break;

    case 3:
        WCH(0x32) = 4;
        break;

    case 4:
        WA(0x16264D) = 1;
        SET_MENU(0x55);
        WAH(0x162600) = 0x10;
        WCH(0x32) = 8;
        break;

    case 5:
        lbl_2_bss_1A824C->_197702 = 0;
        d = insertSceneTask(fn_2_8DFB0, 2);
        NODE_U8(d, 0x28) = 0;
        NODE_U16(d, 0x16) = 0;
        item->state = 0;
        WCH(0x32) = 6;
        break;

    case 6:
        if (item->state == 1) {
            fn_2_94854(1);
            menuCamera_setFollowSlot(-1);
            menuCamera_setEyeFollowsSlot(0);
            menuCamera_snapToPreset();
            WCH(0x32) = 7;
        }
        break;

    case 7:
        WA(0x16264D) = 1;
        SET_MENU(0x55);
        WAH(0x162600) = 0x12;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600) == 0xE) {
            for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
                if (lbl_2_bss_33FBF0[i] == 1) {
                    fn_2_903A8(i);
                    fn_2_92654(i, 0xD);
                }
            }
        }
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        idx = lbl_2_bss_1A824C->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            lbl_2_bss_1A824C->_197730 = 6;
            WCH(0x32) = 10;
            WA(0x162908) = 1;
            WA(0x162837) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            lbl_2_bss_1A824C->_197730 = 6;
            WCH(0x32) = 10;
            WA(0x16294E) = 1;
            WA(0x162837) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 12;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WCH(0x32) = 11;
        break;

    case 11:
        fn_2_4E7EC();
        currentDrawingItem->func = fn_2_5CB5C;
        WCH(0x32) = 1;
        break;

    case 12:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 13;
        break;

    case 13:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 14;
        }
        break;

    case 14:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 1) {
                WCH(0x32) = 18;
            } else {
                WCH(0x32) = 15;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 20;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 15:
        WA(0x162837) = 1;
        WA(0x162838) = 1;
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WAH(0x162600) = 0x10;
        WCH(0x32) = 16;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            fn_2_4E7EC();
            WCH(0x32) = 17;
        }
        break;

    case 17:
        WA(0x1626D8) = 1;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            currentDrawingItem->func = fn_2_5A224;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            currentDrawingItem->func = fn_2_5C5B8;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 3;
            currentDrawingItem->func = fn_2_5AFB0;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 18:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 19;
        break;

    case 19:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 20:
        changeScene(3, 6);
        for (i = 0; i < *(u16 *)(lbl_2_bss_340140 + 0x3078); i++) {
            fn_2_92654(i, 0);
        }
        WA(0x162836) = 1;
        WA(0x162837) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 21;
        break;

    case 21:
        if (WAH(0x162600)-- == 0) {
            fn_2_4E7EC();
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;

    case 22:
        d = insertSceneTask(fn_2_5979C, 2);
        NODE_U8(d, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 23;
        break;

    case 23:
        if (item->state == 1) {
            WCH(0x32) = 9;
        }
        break;
    }

    if (*(u8 *)(lbl_2_bss_340140 + 0x307A) == 3) {
        fn_2_8FD14();
        fn_2_8AEE0();
        fn_2_47FF8();
        fn_2_47CFC();
    }
}

// .text:0x0005CB5C size:0x710 mapped:0x8069BBF0
void fn_2_5CB5C(void) {
    s8 idx;
    E(u16, INPUT_BUTTON) pad;

    switch (WCH(0x32)) {
    case 0:
        WA(0x162655) = 1;
        SET_MENU(0x56);
        WCH(0x32) = 2;
        break;

    case 1:
        WA(0x162655) = 1;
        SET_MENU(0x56);
        WCH(0x32) = 2;
        break;

    case 2:
        lbl_2_bss_1A824C->_197702 = 0;
        WCH(0x32) = 3;
        break;

    case 3:
        idx = lbl_2_bss_1A824C->activePort;
        pad = g_PadInput[idx].trg;
        if (pad & INPUT_TRIGGER_L) {
            lbl_2_bss_1A824C->_197730 = 0;
            WCH(0x32) = 5;
            WA(0x16283F) = 1;
            WA(0x162908) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            WA(0x16283F) = 1;
            lbl_2_bss_1A824C->_197730 = 0;
            WCH(0x32) = 5;
            WA(0x16294E) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 4:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
        }
        break;

    case 5:
        WCH(0x32) = 6;
        break;

    case 6:
        currentDrawingItem->func = fn_2_5D26C;
        WCH(0x32) = 5;
        break;

    case 7:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 1) {
                WCH(0x32) = 13;
            } else {
                WCH(0x32) = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        WA(0x16283F) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 11;
        break;

    case 11:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 12;
        }
        break;

    case 12:
        WA(0x1626D8) = 1;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            currentDrawingItem->func = fn_2_5A224;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            currentDrawingItem->func = fn_2_5C5B8;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 3;
            currentDrawingItem->func = fn_2_5AFB0;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 13:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 3;
        }
        break;

    case 15:
        changeScene(3, 6);
        WA(0x16283F) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x32;
        WCH(0x32) = 16;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005C5B8 size:0x5A4 mapped:0x8069B64C
void fn_2_5C5B8(void) {

    switch (WCH(0x32)) {
    case 0:
        WA(0x162650) = 1;
        SET_MENU(0x57);
        WCH(0x32) = 1;
        break;

    case 1:
        lbl_2_bss_1A824C->selectedGroup = 0;
        WCH(0x32) = 2;
        break;

    case 2:
        if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 5:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;

    case 6:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 7;
        }
        break;

    case 7:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 2) {
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 13;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 8:
        WA(0x16283A) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 9;
        break;

    case 9:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 10;
        }
        break;

    case 10:
        WA(0x1626D8) = 1;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            currentDrawingItem->func = fn_2_5A224;
            break;
        case 1:
            lbl_2_bss_1A824C->_197730 = 0;
            currentDrawingItem->func = fn_2_5D26C;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            WCH(0x32) = 11;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 3;
            currentDrawingItem->func = fn_2_5AFB0;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 11:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;

    case 12:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 13:
        changeScene(3, 6);
        WA(0x16283A) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005B7DC size:0xDDC mapped:0x8069A870
void fn_2_5B7DC(void) {
    E(u16, INPUT_BUTTON) pad;

    switch (WCH(0x32)) {
    case 0:
        lbl_2_bss_1A824C->selectedCharacter = 0;
        lbl_2_bss_1A824C->cursorColumn = 1;
        lbl_2_bss_1A824C->cursorRow = 0;
        WA(0x16264F) = TRUE;
        SET_MENU(0x58);
        WCH(0x32) = 1;
        break;
    case 1:
        WCH(0x32) = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_TRIGGER_L) {
            lbl_2_bss_1A824C->_197730 = 3;
            WCH(0x32) = 3;
            WA(0x162908) = TRUE;
            WA(0x162839) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_TRIGGER_R) {
            lbl_2_bss_1A824C->_197730 = 3;
            WCH(0x32) = 3;
            WA(0x16294E) = TRUE;
            WA(0x162839) = TRUE;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_A) {
            if ((s32)lbl_2_bss_1A8240->characters[lbl_2_bss_1A824C->selectedCharacter]._13 > 0) {
                WAH(0x162600) = 10;
                WA(0x162656) = TRUE;
                copySelectedRecord();
                WCH(0x32) = 13;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 3:
        WCH(0x32) = 4;
        WAH(0x162600) = 0x24;
        break;
    case 4:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->func = fn_2_5AFB0;
            WCH(0x32) = 0;
        }
        break;
    case 5:
        WA(0x16264E) = TRUE;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;
    case 6:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 7;
        break;
    case 7:
        pad = RECORD_PAD.rep;
        if (pad & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 3) {
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WCH(0x32) = 17;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        WA(0x162838) = TRUE;
        WA(0x162839) = TRUE;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 9;
        break;
    case 9:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 10;
        break;
    case 10:
        WA(0x1626D8) = TRUE;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            currentDrawingItem->func = fn_2_5A224;
            break;
        case 1:
            lbl_2_bss_1A824C->_197730 = 0;
            currentDrawingItem->func = fn_2_5D26C;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            currentDrawingItem->func = fn_2_5C5B8;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 4;
            WCH(0x32) = 11;
            break;
        }
        WCH(0x32) = 0;
        break;
    case 11:
        WA(0x162838) = TRUE;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;
    case 12:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 13:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 14;
        break;
    case 14:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            WAH(0x162600) = 4;
            WA(0x162840) = TRUE;
            WCH(0x32) = 15;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WAH(0x162600) = 4;
            WA(0x162840) = TRUE;
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 15:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 16:
        break;
    case 17:
        changeScene(3, 6);
        WA(0x162839) = TRUE;
        WA(0x162836) = TRUE;
        WA(0x162838) = TRUE;
        WA(0x162834) = TRUE;
        WA(0x162835) = TRUE;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 18;
        break;
    case 18:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005AFB0 size:0x82C mapped:0x8069A044
void fn_2_5AFB0(void) {

    switch (WCH(0x32)) {
    case 0:
        WA(0x162651) = 1;
        SET_MENU(0x59);
        WAH(0x162600) = 0x10;
        lbl_2_bss_1A824C->selectedGroup = 0;
        WA(0x162652) = 1;
        lbl_2_bss_1A824C->_19772E = 7;
        WCH(0x32) = 1;
        break;

    case 1:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 2:
        if (RECORD_PAD.rep & INPUT_BUTTON_LEFT) {
            lbl_2_bss_1A824C->selectedGroup =
                (-1 + lbl_2_bss_1A824C->_19772E + lbl_2_bss_1A824C->selectedGroup) % lbl_2_bss_1A824C->_19772E;
            WA(0x1627AF) = 1;
            WA(0x1627B0) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WCH(0x32) = 3;
        } else if (RECORD_PAD.rep & INPUT_BUTTON_RIGHT) {
            lbl_2_bss_1A824C->selectedGroup = (lbl_2_bss_1A824C->selectedGroup + 1) % lbl_2_bss_1A824C->_19772E;
            WA(0x1627AF) = 1;
            WA(0x1627B0) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            WCH(0x32) = 3;
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_L) {
            lbl_2_bss_1A824C->_197730 = 4;
            WCH(0x32) = 5;
            WA(0x162908) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_TRIGGER_R) {
            lbl_2_bss_1A824C->_197730 = 4;
            WCH(0x32) = 5;
            WA(0x16294E) = 1;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 7;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 3:
        WCH(0x32) = 4;
        break;

    case 4:
        WCH(0x32) = 2;
        break;

    case 5:
        WA(0x16283B) = 1;
        WA(0x16283C) = 1;
        WCH(0x32) = 6;
        break;

    case 6:
        currentDrawingItem->func = fn_2_5B7DC;
        WCH(0x32) = 0;
        break;

    case 7:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 8;
        break;

    case 8:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 9;
        }
        break;

    case 9:
        if (RECORD_PAD.rep & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (RECORD_PAD.rep & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }

        if (RECORD_PAD.trg & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 3) {
                WCH(0x32) = 13;
            } else {
                WCH(0x32) = 10;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (RECORD_PAD.trg & INPUT_BUTTON_B) {
            WCH(0x32) = 15;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;

    case 10:
        WA(0x16283B) = 1;
        WA(0x162838) = 1;
        WA(0x16283C) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 11;
        break;

    case 11:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 12;
        }
        break;

    case 12:
        WA(0x1626D8) = 1;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            currentDrawingItem->func = fn_2_5A224;
            break;
        case 1:
            lbl_2_bss_1A824C->_197730 = 0;
            currentDrawingItem->func = fn_2_5D26C;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            currentDrawingItem->func = fn_2_5C5B8;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 4;
            WCH(0x32) = 13;
            break;
        }
        WCH(0x32) = 0;
        break;

    case 13:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 14;
        break;

    case 14:
        if (WAH(0x162600)-- == 0) {
            WCH(0x32) = 2;
        }
        break;

    case 15:
        changeScene(3, 6);
        WA(0x16283B) = 1;
        WA(0x16283C) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 0x10;
        break;

    case 16:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    }
}

// .text:0x0005AF24 size:0x8C mapped:0x80699FB8
void fn_2_5AF24(void) {
    DrawingSceneStruct *item;

    menuNumber[0] = 0x53;
    insertSceneTask(fn_80053FE8, 0);
    item = insertSceneTask(fn_2_5AE54, 0);
    NODE_U16(item, 0x1C) = 0;
    NODE_U16(item, 0x1E) = 0;
    fn_2_54354(lbl_2_data_268A8, 0x2E0);
    WA(0x162604) = 1;
    WA(0x162605) = 1;
}

// .text:0x0005AE54 size:0xD0 mapped:0x80699EE8
void fn_2_5AE54(void) {
    DrawingSceneStruct *item;

    switch (NODE_U16(item = currentDrawingItem, 0x1C)) {
    case 0:
        fn_2_4E878(item, lbl_2_data_20C68);
        NODE_U16(item, 0x1C) = 1;
        NODE_U16(item, 0x18) = 0;
        break;
    case 1:
        break;
    }
    fn_2_53F88(item);
    fn_2_54120();
    if (WA(0x162992) != 0) {
        fn_2_53DF8(item);
        fn_8000F8F4(item);
        text_freeAllBlocks();
        fn_2_4E858(item);
        removeCurrentDrawingItem();
        NODE_U16(item, 0x1C) = 0;
        NODE_U16(item, 0x1E) = 0;
        WA(0x162992) = 0;
    }
}

// .text:0x0005A224 size:0xC30 mapped:0x806992B8
void fn_2_5A224(void) {
    RecordCharacterFlags *status = &lbl_80354768;
    DrawingSceneStruct *item = currentDrawingItem;
    DrawingSceneStruct *child;
    E(u16, INPUT_BUTTON) pad;

    switch (WCH(0x32)) {
    case 0:
        lbl_2_bss_1A824C->_197848 = 2;
        WA(0x162653) = 1;
        SET_MENU(0x54);
        WCH(0x32) = 1;
        break;
    case 1:
        lbl_2_bss_1A824C->selectedCharacter = 0;
        lbl_2_bss_1A824C->cursorColumn = 1;
        lbl_2_bss_1A824C->cursorRow = 0;
        fn_2_94854(lbl_2_data_35A0[lbl_2_bss_1A824C->selectedCharacter] + 2);
        menuCamera_setFollowSlot(-1);
        menuCamera_setEyeFollowsSlot(0);
        menuCamera_snapToPreset();
        WCH(0x32) = 2;
        break;
    case 2:
        updateRecordGridCursor();
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (status->flags[lbl_800E869C[lbl_2_bss_1A824C->selectedCharacter]] != 0) {
                WAH(0x162600) = 0x10;
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                WCH(0x32) = 13;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if (pad & INPUT_BUTTON_B) {
            lbl_2_bss_1A824C->_1976FE = 0;
            WCH(0x32) = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 5:
        WA(0x16264E) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 6;
        break;
    case 6:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 7;
        break;
    case 7:
        pad = RECORD_PAD.rep;
        if (pad & INPUT_BUTTON_UP) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 3) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_DOWN) {
            lbl_2_bss_1A824C->_1976FE = (lbl_2_bss_1A824C->_1976FE + 1) % 4;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            if (lbl_2_bss_1A824C->_1976FE == 0) {
                WCH(0x32) = 11;
            } else {
                WCH(0x32) = 8;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WCH(0x32) = 22;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 8:
        WA(0x16283D) = 1;
        WA(0x162838) = 1;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 9;
        break;
    case 9:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 10;
        break;
    case 10:
        WA(0x1626D8) = 1;
        switch (lbl_2_bss_1A824C->_1976FE) {
        case 0:
            lbl_2_bss_1A824C->_197730 = 5;
            WCH(0x32) = 11;
            break;
        case 1:
            lbl_2_bss_1A824C->_197730 = 0;
            currentDrawingItem->func = fn_2_5D26C;
            break;
        case 2:
            lbl_2_bss_1A824C->_197730 = 2;
            currentDrawingItem->func = fn_2_5C5B8;
            break;
        case 3:
            lbl_2_bss_1A824C->_197730 = 3;
            currentDrawingItem->func = fn_2_5AFB0;
            break;
        }
        WCH(0x32) = 0;
        break;
    case 11:
        WA(0x162838) = 1;
        WAH(0x162600) = 0x10;
        WCH(0x32) = 12;
        break;
    case 12:
        if (WAH(0x162600)-- == 0) WCH(0x32) = 2;
        break;
    case 13:
        WCH(0x32) = 14;
        break;
    case 14:
        lbl_2_bss_1A824C->_197746 = 1;
        child = insertSceneTask(fn_2_8E6A4, 2);
        NODE_U8(child, 0x28) = 0;
        NODE_S16(child, 0x16) = lbl_2_bss_1A824C->selectedCharacter;
        item->state = 0;
        WCH(0x32) = 15;
        break;
    case 15:
        if (item->state == 1) WCH(0x32) = 16;
        break;
    case 16:
        WAH(0x162600) = 0x14;
        WA(0x162654) = 1;
        fn_2_94854(lbl_2_data_35A0[lbl_2_bss_1A824C->selectedCharacter] + 2);
        WCH(0x32) = 17;
        break;
    case 17:
        if (WAH(0x162600) == 0x10) fn_2_72054(0, 0x11);
        if (WAH(0x162600)-- == 0) WCH(0x32) = 18;
        break;
    case 18:
        pad = RECORD_PAD.trg;
        if (pad & INPUT_BUTTON_A) {
            WAH(0x162600) = 0x14;
            WA(0x16283E) = 1;
            fn_2_72054(0, 0x12);
            WCH(0x32) = 19;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (pad & INPUT_BUTTON_B) {
            WAH(0x162600) = 0x14;
            WA(0x16283E) = 1;
            fn_2_72054(0, 0x12);
            WCH(0x32) = 19;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 19:
        if (WAH(0x162600)-- == 0) {
            fn_2_4E7EC();
            WCH(0x32) = 20;
        }
        break;
    case 20:
        WCH(0x32) = 21;
        break;
    case 21:
        fn_2_4E7EC();
        WCH(0x32) = 2;
        break;
    case 22:
        changeScene(3, 6);
        WA(0x16283D) = 1;
        WA(0x162836) = 1;
        WA(0x162838) = 1;
        WA(0x162834) = 1;
        WA(0x162835) = 1;
        WAH(0x162600) = 0x24;
        WCH(0x32) = 23;
        break;
    case 23:
        if (WAH(0x162600)-- == 0) {
            currentDrawingItem->currentDrawingItem->state = 1;
            removeCurrentDrawingItem();
            WCH(0x32) = 0;
        }
        break;
    case 24:
        child = insertSceneTask(fn_2_59CF8, 2);
        NODE_U8(child, 0x28) = 0;
        item->state = 0;
        WCH(0x32) = 25;
        break;
    case 25:
        if (item->state == 1) WCH(0x32) = 18;
        break;
    }
    if (hugeAnimStruct._307A == 2) {
        fn_2_68E68();
        fn_2_47FF8();
        fn_2_47CFC();
    }
    GXSetZCompLoc(GX_FALSE);
}

// .text:0x00059CF8 size:0x52C mapped:0x80698D8C
void fn_2_59CF8(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 sub = (s8)NODE_U8(item, 0x28);
    s32 slot;
    E(u16, INPUT_BUTTON) pad;
    RecordCharacterFlags *buf = &lbl_80354768;
    s32 i;

    switch (sub) {
    case 0:
        lbl_2_bss_1A824C->_1976A4 = 0;
        lbl_2_bss_1A824C->debugSelection = 0;
        NODE_U8(item, 0x28) = 1;
        break;

    case 1:
        fn_2_1FFC4(3);
        for (slot = 0; slot < 3; slot++) {
            fn_2_1FF10(slot);
            switch (slot) {
            case 0:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 0x32) {
                        NODE_U8(item, 0x28) = 3;
                    }
                }
                break;

            case 1:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        lbl_2_bss_1A824C->_19784A = 1;
                        lbl_2_bss_1A824C->_197846 = 0;
                        lbl_2_bss_1A824C->_197845 = 1;
                        lbl_2_bss_A168 = 1;
                        NODE_U8(item, 0x28) = 2;
                    }
                }
                break;

            case 2:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_LEFT | INPUT_BUTTON_RIGHT)) {
                        if (buf->flags[0] == 0) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                buf->flags[i] = 1;
                            }
                        } else if (buf->flags[0] == 1) {
                            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                                buf->flags[i] = 0;
                            }
                        }
                    }
                }
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 0x32) {
            NODE_U8(item, 0x28) = 3;
        }
        break;

    case 2:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (lbl_2_bss_1A824C->_1976A4 == slot) {
                    pad = RECORD_PAD.trg;
                    if (pad & INPUT_BUTTON_B) {
                        lbl_2_bss_1A824C->_19784A = 0;
                        lbl_2_bss_1A824C->_197846 = 0;
                        lbl_2_bss_1A824C->_1976A4 = 0;
                        lbl_2_bss_1A824C->_197845 = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else {
                        if (pad & INPUT_BUTTON_A) {
                            lbl_2_bss_A168 ^= 1;
                        } else if (pad & INPUT_BUTTON_START) {
                            menuCamera_snapToPreset();
                        }
                    }
                    if ((s8)lbl_2_bss_A168 != 0) {
                        fn_2_489DC();
                    }
                }
                break;
            }
        }
        break;

    case 3:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        NODE_U8(item, 0x28) = 0;
        break;
    }
}

// .text:0x0005979C size:0x55C mapped:0x80698830
void fn_2_5979C(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s8 sub = (s8)NODE_U8(item, 0x28);
    s32 slot;

    switch (sub) {
    case 0:
        lbl_2_bss_1A824C->_1976A4 = 0;
        lbl_2_bss_1A824C->debugSelection = 0;
        NODE_U8(item, 0x28) = 1;
        break;

    case 1:
        fn_2_1FFC4(4);
        for (slot = 0; slot < 4; slot++) {
            fn_2_1FF10(slot);
            switch (slot) {
            case 0:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if ((RECORD_PAD.trg & INPUT_BUTTON_A) || g_PadInput[0].substickY > 0x32) {
                        NODE_U8(item, 0x28) = 4;
                    }
                }
                break;

            case 1:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        lbl_2_bss_1A824C->_19784A = 1;
                        lbl_2_bss_1A824C->_197846 = 0;
                        lbl_2_bss_1A824C->_197845 = 1;
                        lbl_2_bss_A169 = 1;
                        NODE_U8(item, 0x28) = 2;
                    }
                }
                break;

            case 2:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        lbl_2_bss_1A824C->_19784A = 1;
                        lbl_2_bss_1A824C->_197846 = 2;
                        NODE_U8(item, 0x28) = 3;
                    }
                }
                break;

            case 3:
                if (lbl_2_bss_1A824C->debugSelection == slot) {
                    if (RECORD_PAD.trg & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        lbl_2_bss_1A8244->_F4 ^= 1;
                        fn_2_5EB78();
                    }
                }
                break;
            case 4:
                break;
            }
        }

        if ((RECORD_PAD.trg & INPUT_BUTTON_B) || g_PadInput[0].substickY > 0x32) {
            NODE_U8(item, 0x28) = 4;
        }
        break;

    case 2:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (lbl_2_bss_1A824C->_1976A4 == slot) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        lbl_2_bss_1A824C->_19784A = 0;
                        lbl_2_bss_1A824C->_197846 = 0;
                        lbl_2_bss_1A824C->_1976A4 = 0;
                        lbl_2_bss_1A824C->_197845 = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_A) {
                        lbl_2_bss_A169 ^= 1;
                    } else if (RECORD_PAD.trg & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)lbl_2_bss_A169 != 0) {
                        fn_2_489DC();
                    }
                }
                break;
            }
        }
        break;

    case 3:
        fn_2_1FF14(1);
        for (slot = 0; slot < 1; slot++) {
            fn_2_1FF0C(slot);
            switch (slot) {
            case 0:
                if (lbl_2_bss_1A824C->_1976A4 == slot) {
                    if (RECORD_PAD.trg & INPUT_BUTTON_B) {
                        lbl_2_bss_1A824C->_19784A = 0;
                        lbl_2_bss_1A824C->_197846 = 0;
                        lbl_2_bss_1A824C->_1976A4 = 0;
                        NODE_U8(item, 0x28) = 1;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_L) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        lbl_2_bss_1A824C->_1972BE = (lbl_2_bss_1A824C->_1972BE + 28) % 29;
                    } else if ((RECORD_PAD.trg & INPUT_TRIGGER_R) && (RECORD_PAD.hold & INPUT_BUTTON_A)) {
                        lbl_2_bss_1A824C->_1972BE = (lbl_2_bss_1A824C->_1972BE + 1) % 29;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_Y) {
                        *(f32 *)(lbl_2_bss_1A8248 + lbl_2_bss_1A824C->_1972BE * 0xBC + 0x2208) -= 0.1f;
                    } else if (RECORD_PAD.rep & INPUT_BUTTON_X) {
                        *(f32 *)(lbl_2_bss_1A8248 + lbl_2_bss_1A824C->_1972BE * 0xBC + 0x2208) += 0.1f;
                    }
                }
                break;
            }
        }
        break;

    case 4:
        item->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        NODE_U8(item, 0x28) = 0;
        break;
    }
}
