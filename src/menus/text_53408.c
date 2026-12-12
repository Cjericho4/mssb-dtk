#include "menus/text_53408.h"
#include "game/UnknownHomes_Game.h"
#include "static/menu_control.h"
#include "static/UnknownHomes_Static.h"
#include "text/text.h"
#include "menus/text_35EC0.h"
#include "Dolphin/GX/GXPixel.h"
#include "Unknown/File_0x80035838.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/dvdsys.h"
#include "menus/menu_work.h"
#include "HugeAnimStruct.h"

// Local prototypes and externs for symbols owned by other units.
extern u8 *menuControlVariables;
extern u8 *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
extern u8 lbl_2_bss_33FBCC[];
extern u8 lbl_2_bss_9E08[];
extern u8 challengeMapTexturesFileDescriptor[];
extern u8 skyPanoramaFileDescriptorChallengeMap[];
extern u8 cardCheck[];
extern int menuCursors[];
extern u8 menuNumber[];
extern u8 lbl_800FEF70[];
extern u8 lbl_2_data_205D4[];
extern u8 RecordsBookFiles[];
extern u8 recordsBookTexturesFileDescriptor[];
extern u8 lbl_803C6CF8[];
extern u8 lbl_2_data_1FFB4[];
extern u8 lbl_2_bss_9E10[];

void fn_2_52690(void);
void fn_80035B50(int arg0);
void fn_80042D38(u16 screen);
void changeScene(u8 scene, u16 arg1);
void fn_2_68E68(void);
void fn_2_47FF8(void);
void fn_2_47CFC(void);
void fn_2_54474(void);
void fn_80053FE8(void);
void fn_2_8E8A4(void);
void fn_800111B4(void *bank);
void fn_800216F8(s32 id, void (*callback)(void));
void pushDictionaryAudioGroup(void);
void fn_2_5389C(void);
void fn_2_1FFC4(s32 arg);
void fn_2_1FF10(s32 arg);
void fn_2_1FF14(s32 arg);
void fn_2_1FF0C(s32 arg);
void menuCamera_snapToPreset(void);
void fn_2_489DC(void);
void fn_2_4E878(void *item, void *data);
void fn_2_4E858(void *item);
void fn_8000F8F4(void *item);

typedef struct MenuTableTask {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ DrawingSceneStruct *parent;
    /* 0x10 */ s16 childState;
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ u16 firstHandle;
    /* 0x16 */ s16 _16;
    /* 0x18 */ s16 _18;
    /* 0x1A */ u8 _1A[2];
    /* 0x1C */ u16 state;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u8 _20[8];
    /* 0x28 */ s8 phase;
} MenuTableTask;

typedef struct MenuEntry MenuEntry;
typedef void (*MenuEntryUpdate)(void *scene, void *entry);

// One 0x10-byte record of a source table that fills the 0x18-byte entries
// of lbl_2_bss_1A8230 / lbl_2_bss_1A8234.
typedef struct MenuEntryDescriptor {
    /* 0x00 */ MenuEntryUpdate update;
    /* 0x04 */ s16 slot;
    /* 0x06 */ s16 row;
    /* 0x08 */ s16 group;
    /* 0x0A */ s16 handle;
    /* 0x0C */ s16 index;
    /* 0x0E */ u8 _0E[2];
} MenuEntryDescriptor;

// The 0x18-byte entry that MenuEntryDescriptor is copied into.
struct MenuEntry {
    /* 0x00 */ MenuEntryUpdate update;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 slot;
    /* 0x0A */ s16 row;
    /* 0x0C */ s16 group;
    /* 0x0E */ s16 handle;
    /* 0x10 */ s16 index;
    /* 0x12 */ s16 _12;
    /* 0x14 */ s16 _14;
    /* 0x16 */ u8 _16[2];
};

enum {
    SMALL_MENU_GROUPS = 10,
    LARGE_MENU_GROUPS = 70,
    MENU_GROUP_CAPACITY = 0x360,
    MENU_FLAG_ROWS = 13
};

typedef struct SmallMenuTable {
    /* 0x00000 */ MenuEntry entries[SMALL_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x32A00 */ u8 _32A00[4];
    /* 0x32A04 */ u8 flags[MENU_FLAG_ROWS][SMALL_MENU_GROUPS];
} SmallMenuTable;

typedef struct LargeMenuTable {
    /* 0x000000 */ MenuEntry entries[LARGE_MENU_GROUPS][MENU_GROUP_CAPACITY];
    /* 0x162600 */ u8 _162600[4];
    /* 0x162604 */ u8 flags[MENU_FLAG_ROWS][LARGE_MENU_GROUPS];
    /* 0x162992 */ E(u8, BOOL) closeRequested;
} LargeMenuTable;

extern SmallMenuTable *lbl_2_bss_1A8230;
extern LargeMenuTable *lbl_2_bss_1A8234;

// .text:0x00054BAC size:0x4 mapped:0x80693C40
void fn_2_54BAC(void) {
    return;
}

// .text:0x00054B38 size:0x74 mapped:0x80693BCC
void fn_2_54B38(void) {
    if (hugeAnimStruct._307A == 2) {
        if (*(u8 *)(lbl_2_bss_1A8248 + 0x44F2) != 4) {
            fn_2_68E68();
        }
        fn_2_47FF8();
        if (*(u8 *)(lbl_2_bss_1A8248 + 0x44F2) != 4) {
            fn_2_47CFC();
        }
    }
    GXSetZCompLoc(FALSE);
}

// .text:0x000549B4 size:0x184 mapped:0x80693A48
void fn_2_549B4(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;

    switch (item->phase) {
    case 0:
        screenTextArray.textBanks[2] = ARAMTransfer(RecordsBookFiles, 0, 1, 0);
        item->phase = 1;
        break;
    case 1:
        if ((s8)lbl_803C6CF8[0x715] == TRUE) {
            fn_800111B4(screenTextArray.textBanks[2]);
            item->phase = 2;
        }
        break;
    case 2:
        if (diskReadRelated(recordsBookTexturesFileDescriptor, 0xA) != 0) {
            item->phase = 3;
        }
        break;
    case 3:
        item->childState = 0;
        fn_800216F8(4, pushDictionaryAudioGroup);
        item->phase = 4;
        break;
    case 4:
        if (item->childState != 0) {
            item->childState = 0;
            item->phase = 5;
        }
        break;
    case 5: {
        MenuTableTask *inserted;

        *(s16 *)(lbl_2_bss_1A824C + 0x197746) = 1;
        inserted = (MenuTableTask *)insertSceneTask(fn_2_8E8A4, 2);
        inserted->phase = 0;
        inserted->_16 = 0xC;
        item->childState = 0;
        item->phase = 6;
        break;
    }
    case 6:
        if (item->childState == 1) {
            item->parent->state = 1;
            removeCurrentDrawingItem();
            item->phase = 0;
        }
        break;
    }
}

// .text:0x00054890 size:0x124 mapped:0x80693924
void fn_2_54890(void) {
    MenuTableTask *item;

    menuNumber[0] = 0x5C;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = *(u16 *)(lbl_800FEF70 + 0x5C8);
    insertSceneTask(fn_80053FE8, 0);
    item = (MenuTableTask *)insertSceneTask(fn_2_5389C, 0);
    item->state = 0;
    item->_1E = 0;

    fn_2_54354(lbl_2_data_205D4, 43);

    lbl_2_bss_1A8234->flags[0][0] = 1;
    lbl_2_bss_1A8234->flags[0][1] = 1;
    lbl_2_bss_1A8234->flags[0][2] = 1;
    lbl_2_bss_1A8234->flags[0][3] = 1;
    lbl_2_bss_1A8234->flags[0][6] = 1;
}

// .text:0x00054874 size:0x1C mapped:0x80693908
void fn_2_54874(void) {
    *(s16 *)(lbl_2_bss_1A824C + 0x197754) = 0;
}

// .text:0x00054848 size:0x2C mapped:0x806938DC
void fn_2_54848(void) {
    *(s16 *)(lbl_2_bss_1A824C + 0x197754) = 1;
    *(s16 *)(lbl_2_bss_1A824C + 0x197752) = 10;
}

// .text:0x00054844 size:0x4 mapped:0x806938D8
void fn_2_54844(void) {
    return;
}

static inline void clearTableEntry(MenuEntry *entry) {
    entry->update = NULL;
    entry->state = 0;
    entry->timer = 0;
    entry->index = 0;
    entry->slot = 0;
    entry->row = 0;
    entry->group = 0;
    entry->handle = 0;
    entry->_12 = 0;
    entry->_14 = 0;
}

// .text:0x00054474 size:0x3D0 mapped:0x80693508
void fn_2_54474(void) {
    MenuEntry *dst;
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            dst = &lbl_2_bss_1A8234->entries[i][j];
            clearTableEntry(dst);
        }
    }
    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            dst = &lbl_2_bss_1A8230->entries[i][j];
            clearTableEntry(dst);
        }
    }
}

// .text:0x00054354 size:0x120 mapped:0x806933E8
void fn_2_54354(void *srcv, s32 count) {
    MenuEntryDescriptor *src = (MenuEntryDescriptor *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        MenuEntry *dst = &lbl_2_bss_1A8234->entries[src[k].group][src[k].slot];
        dst->update = src[k].update;
        dst->slot = src[k].slot;
        dst->row = src[k].row;
        dst->group = src[k].group;
        dst->handle = src[k].handle;
        dst->index = src[k].index;
    }
}

// .text:0x00054234 size:0x120 mapped:0x806932C8
void fn_2_54234(void *srcv, s32 count) {
    MenuEntryDescriptor *src = (MenuEntryDescriptor *)srcv;
    s32 k;

    for (k = 0; k < count; k++) {
        MenuEntry *dst = &lbl_2_bss_1A8230->entries[src[k].group][src[k].slot];
        dst->update = src[k].update;
        dst->slot = src[k].slot;
        dst->row = src[k].row;
        dst->group = src[k].group;
        dst->handle = src[k].handle;
        dst->index = src[k].index;
    }
}

// .text:0x00054120 size:0x114 mapped:0x806931B4
void fn_2_54120(void) {
    s32 i;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        lbl_2_bss_1A8234->flags[0][i] = 0;
        lbl_2_bss_1A8234->flags[1][i] = 0;
        lbl_2_bss_1A8234->flags[2][i] = 0;
        lbl_2_bss_1A8234->flags[3][i] = 0;
        lbl_2_bss_1A8234->flags[4][i] = 0;
        lbl_2_bss_1A8234->flags[5][i] = 0;
        lbl_2_bss_1A8234->flags[6][i] = 0;
        lbl_2_bss_1A8234->flags[7][i] = 0;
        lbl_2_bss_1A8234->flags[8][i] = 0;
        lbl_2_bss_1A8234->flags[9][i] = 0;
        lbl_2_bss_1A8234->flags[10][i] = 0;
        lbl_2_bss_1A8234->flags[11][i] = 0;
        lbl_2_bss_1A8234->flags[12][i] = 0;
    }
}

// .text:0x0005400C size:0x114 mapped:0x806930A0
void fn_2_5400C(void) {
    s32 i;

    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        lbl_2_bss_1A8230->flags[0][i] = 0;
        lbl_2_bss_1A8230->flags[1][i] = 0;
        lbl_2_bss_1A8230->flags[2][i] = 0;
        lbl_2_bss_1A8230->flags[3][i] = 0;
        lbl_2_bss_1A8230->flags[4][i] = 0;
        lbl_2_bss_1A8230->flags[5][i] = 0;
        lbl_2_bss_1A8230->flags[6][i] = 0;
        lbl_2_bss_1A8230->flags[7][i] = 0;
        lbl_2_bss_1A8230->flags[8][i] = 0;
        lbl_2_bss_1A8230->flags[9][i] = 0;
        lbl_2_bss_1A8230->flags[10][i] = 0;
        lbl_2_bss_1A8230->flags[11][i] = 0;
        lbl_2_bss_1A8230->flags[12][i] = 0;
    }
}

// .text:0x00053F88 size:0x84 mapped:0x8069301C
void fn_2_53F88(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            MenuEntry *entry = &lbl_2_bss_1A8234->entries[i][j];
            if (entry->update != NULL) {
                entry->update(arg, entry);
            }
        }
    }
}

// .text:0x00053F04 size:0x84 mapped:0x80692F98
void fn_2_53F04(void *arg) {
    s32 i;
    s32 j;

    for (i = 0; i < SMALL_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            MenuEntry *entry = &lbl_2_bss_1A8230->entries[i][j];
            if (entry->update != NULL) {
                entry->update(arg, entry);
            }
        }
    }
}

#define ENTRY_OBJECT(scene, entry) \
    ((UIRecord *)graphicsRelatedArray[((MenuTableTask *)(scene))->firstHandle + (entry)->handle].object)

// .text:0x00053DF8 size:0x10C mapped:0x80692E8C
void fn_2_53DF8(void *arg) {
    MenuEntry *entry;
    s32 i;
    s32 j;

    for (i = 0; i < LARGE_MENU_GROUPS; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &lbl_2_bss_1A8234->entries[i][j];
            if (entry->update != NULL) {
                ENTRY_OBJECT(arg, entry)->playMode = UI_PLAY_STOP;
                ENTRY_OBJECT(arg, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053CEC size:0x10C mapped:0x80692D80
void fn_2_53CEC(void *arg) {
    MenuEntry *entry;
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < MENU_GROUP_CAPACITY; j++) {
            entry = &lbl_2_bss_1A8230->entries[i][j];
            if (entry->update != NULL) {
                ENTRY_OBJECT(arg, entry)->playMode = UI_PLAY_STOP;
                ENTRY_OBJECT(arg, entry)->flags &= ~UI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053BC8 size:0x124 mapped:0x80692C5C
s16 fn_2_53BC8(void *arg) {
    s32 result = -1;
    MenuEntry *entry = arg;

    if (lbl_2_bss_1A8234->flags[0][entry->group] != 0) {
        result = 0;
    } else if (lbl_2_bss_1A8234->flags[1][entry->group] != 0) {
        result = 2;
    } else if (lbl_2_bss_1A8234->flags[8][entry->group] != 0) {
        result = 5;
    } else if (lbl_2_bss_1A8234->flags[2][entry->group] != 0) {
        result = 0x17;
    } else if (lbl_2_bss_1A8234->flags[3][entry->group] != 0) {
        result = 8;
    } else if (lbl_2_bss_1A8234->flags[4][entry->group] != 0) {
        result = 0xB;
    } else if (lbl_2_bss_1A8234->flags[5][entry->group] != 0) {
        result = 0xE;
    } else if (lbl_2_bss_1A8234->flags[6][entry->group] != 0) {
        result = 0x11;
    } else if (lbl_2_bss_1A8234->flags[7][entry->group] != 0) {
        result = 0x14;
    } else if (lbl_2_bss_1A8234->flags[9][entry->group] != 0) {
        result = 0x18;
    } else if (lbl_2_bss_1A8234->flags[10][entry->group] != 0) {
        result = 0x1B;
    } else if (lbl_2_bss_1A8234->flags[11][entry->group] != 0) {
        result = 0x1E;
    } else if (lbl_2_bss_1A8234->flags[12][entry->group] != 0) {
        result = 0x21;
    }
    return result;
}

// .text:0x00053AA4 size:0x124 mapped:0x80692B38
s16 fn_2_53AA4(void *arg) {
    s32 result = -1;
    MenuEntry *entry = arg;

    if (lbl_2_bss_1A8230->flags[0][entry->group] != 0) {
        result = 0;
    } else if (lbl_2_bss_1A8230->flags[1][entry->group] != 0) {
        result = 2;
    } else if (lbl_2_bss_1A8230->flags[8][entry->group] != 0) {
        result = 5;
    } else if (lbl_2_bss_1A8230->flags[2][entry->group] != 0) {
        result = 0x17;
    } else if (lbl_2_bss_1A8230->flags[3][entry->group] != 0) {
        result = 8;
    } else if (lbl_2_bss_1A8230->flags[4][entry->group] != 0) {
        result = 0xB;
    } else if (lbl_2_bss_1A8230->flags[5][entry->group] != 0) {
        result = 0xE;
    } else if (lbl_2_bss_1A8230->flags[6][entry->group] != 0) {
        result = 0x11;
    } else if (lbl_2_bss_1A8230->flags[7][entry->group] != 0) {
        result = 0x14;
    } else if (lbl_2_bss_1A8230->flags[9][entry->group] != 0) {
        result = 0x18;
    } else if (lbl_2_bss_1A8230->flags[10][entry->group] != 0) {
        result = 0x1B;
    } else if (lbl_2_bss_1A8230->flags[11][entry->group] != 0) {
        result = 0x1E;
    } else if (lbl_2_bss_1A8230->flags[12][entry->group] != 0) {
        result = 0x21;
    }
    return result;
}

// .text:0x0005389C size:0x208 mapped:0x80692930
void fn_2_5389C(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;

    switch (item->state) {
    case 0:
        fn_2_4E878(item, lbl_2_data_1FFB4);
        item->state = 1;
        item->_18 = 0;
        break;
    case 1:
        break;
    }

    fn_2_53F88(item);

    fn_2_54120();

    if (lbl_2_bss_1A8234->closeRequested != FALSE) {
        fn_8000F8F4(item);
        text_freeAllBlocks();
        fn_2_4E858(item);
        removeCurrentDrawingItem();
        item->state = 0;
        item->_1E = 0;
        lbl_2_bss_1A8234->closeRequested = FALSE;
    }
}

#define ACTIVE_BUTTONS (g_PadInput[(s8)lbl_2_bss_1A824C[0x190000 + MENU_WORK_ACTIVE_PORT]].trg)
#define WORK_S32(offset) (*(s32 *)&lbl_2_bss_1A824C[0x190000 + (offset)])

// .text:0x000535B0 size:0x2EC mapped:0x80692644
void fn_2_535B0(void) {
    MenuTableTask *item = (MenuTableTask *)currentDrawingItem;
    s32 i;

    switch (item->phase) {
    case 0:
        WORK_S32(0x76A4) = 0;
        WORK_S32(0x76A0) = 0;
        item->phase = 1;
        break;
    case 1:
        fn_2_1FFC4(2);
        for (i = 0; i < 2; i++) {
            fn_2_1FF10(i);
            switch (i) {
            case 0:
                if (WORK_S32(0x76A0) == i) {
                    if ((ACTIVE_BUTTONS & INPUT_BUTTON_A) || g_PadInput[0].substickY > 50) {
                        item->phase = 3;
                    }
                }
                break;
            case 1:
                if (WORK_S32(0x76A0) == i) {
                    if (ACTIVE_BUTTONS & (INPUT_BUTTON_A | INPUT_BUTTON_RIGHT)) {
                        lbl_2_bss_1A824C[0x190000 + 0x784A] = 1;
                        lbl_2_bss_1A824C[0x190000 + 0x7846] = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7845] = 1;
                        lbl_2_bss_9E10[0] = 1;
                        item->phase = 2;
                    }
                }
                break;
            }
        }
        if ((ACTIVE_BUTTONS & INPUT_BUTTON_B) || g_PadInput[0].substickY > 50) {
            item->phase = 3;
        }
        break;
    case 2:
        fn_2_1FF14(1);
        for (i = 0; i < 1; i++) {
            fn_2_1FF0C(i);
            switch (i) {
            case 0:
                if (WORK_S32(0x76A4) == i) {
                    E(u16, INPUT_BUTTON) flags = ACTIVE_BUTTONS;

                    if (flags & INPUT_BUTTON_B) {
                        lbl_2_bss_1A824C[0x190000 + 0x784A] = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7846] = 0;
                        WORK_S32(0x76A4) = 0;
                        lbl_2_bss_1A824C[0x190000 + 0x7845] = 0;
                        item->phase = 1;
                    } else if (flags & INPUT_BUTTON_A) {
                        lbl_2_bss_9E10[0] ^= 1;
                    } else if (flags & INPUT_BUTTON_START) {
                        menuCamera_snapToPreset();
                    }
                    if ((s8)lbl_2_bss_9E10[0] != 0) {
                        fn_2_489DC();
                    }
                }
                break;
            }
        }
        break;
    case 3:
        item->parent->state = 1;
        removeCurrentDrawingItem();
        item->phase = 0;
        break;
    }
}

// .text:0x00053408 size:0x1A8 mapped:0x8069249C
void challengeMap(void) {
    switch (*(u16 *)lbl_2_bss_33FBCC) {
    case 0:
        if (diskReadRelated(challengeMapTexturesFileDescriptor, 8) != 0) {
            lbl_2_bss_33FBCC[0xD] = 0;
            if (*(u16 *)(menuControlVariables + 0x6) == 0x10) {
                *(u16 *)lbl_2_bss_33FBCC = 1;
                Static_Stats_Tables._4744[0x4756 - 0x4744] = 1;
            } else {
                *(u16 *)lbl_2_bss_33FBCC = 2;
            }
            if (g_MenuControl.sceneMode == 0xA && cardCheck[0x47] != 0) {
                changeScene(6, 6);
                changeScene(3, 6);
                fn_80035B50(8);
                g_MenuControl.sceneMode = 9;
                g_MenuControl.sceneState = 0;
                fn_80042D38(5);
                *(u16 *)lbl_2_bss_33FBCC = 0;
                menuCursors[0x14] = 0;
                *(s16 *)lbl_2_bss_9E08 = 0;
                cardCheck[0x52] = 0;
            }
        }
        break;
    case 1:
        if (diskReadRelated(skyPanoramaFileDescriptorChallengeMap, 6) != 0) {
            *(u16 *)lbl_2_bss_33FBCC = 2;
        }
        break;
    case 2:
        insertSceneTask(fn_2_52690, 0x2000);
        Static_Stats_Tables._472B = g_d_GameSettings._06;
        *(u16 *)lbl_2_bss_33FBCC = (*(u16 *)lbl_2_bss_33FBCC) + 1;
        break;
    case 3:
        break;
    }
}
