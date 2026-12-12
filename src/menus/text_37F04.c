#define SQRT2_LINKAGE static
#include "menus/text_37F04.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x800204cc.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "menus/text_3A8FC.h"
#include "menus/text_44F14.h"
#include "menus/text_71EC4.h"
#include "challenge/challenge_progress.h"
#include "game/challenge/star_mission_data.h"
#include "menus/menu_work.h"

// Per-scene flow node: the DrawingSceneStruct fields that these functions use
// are read at different offsets, so this local view names them directly.
typedef struct FlowNode {
    /* 0x00 */ void (*func)(void);
    /* 0x04 */ struct FlowNode *prev;
    /* 0x08 */ struct FlowNode *next;
    /* 0x0C */ struct FlowNode *child;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 sub;
    /* 0x18 */ s16 sub18;
    /* 0x1A */ s16 sub1A;
    /* 0x1C */ u8 _1C[0x28 - 0x1C];
    /* 0x28 */ s8 state;
} FlowNode;

typedef struct ChallengeClearRecords {
    u8 _00[0xDE];
    /*0xDE*/ u8 clearsByCaptain[6];
    /*0xE4*/ E(u8, BOOL) clearedDifficulty[4];
    /*0xE8*/ E(u8, BOOL) clearedCaptain[6];
} ChallengeClearRecords;

extern u8 *lbl_2_bss_1A8234;
extern ChallengeClearRecords *lbl_2_bss_1A8244;
extern ChallengeState *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
s32 fn_80062890(int sfx);
int initializeTextParameters(int, int, int, int, u8, int, int);
extern u8 lbl_800EFBA4[];
u32 sndFXStartEx(u16, u8, u8, u8);
extern u8 menuNumber[];
extern struct {
    u8 unk0[8];
    u16 label;
    u8 unkA[6];
} lbl_800FEF70[];
extern E(u8, CHAR_ID) lbl_800E869C[];
extern s16 lbl_2_data_29700[];
extern SceneChangeState lbl_8037169C;
void fn_80053FE8(void);

#define CURRENT_SHOP_ITEM (*(s8 *)&lbl_2_bss_1A8248->_4446[5])
#define PREVIOUS_SHOP_ITEM (*(s8 *)&lbl_2_bss_1A8248->_4446[6])
#define CUR_NODE() ((FlowNode *)currentDrawingItem)
#define BSS_1A8234_U8(off) (lbl_2_bss_1A8234[0x160000 + (off)])
#define BSS_1A824C_U8(off) (lbl_2_bss_1A824C[0x190000 + (off)])
#define BSS_1A824C_S8(off) (*(s8 *)&BSS_1A824C_U8(off))
#define BSS_1A824C_S16(off) (*(s16 *)&lbl_2_bss_1A824C[0x190000 + (off)])

#define RECORD_SELECTED BSS_1A824C_S16(0x7706)
#define RECORD_COLUMN BSS_1A824C_S16(0x7708)
#define RECORD_ROW BSS_1A824C_S16(0x770A)
#define RECORD_MENU_SIZE BSS_1A824C_S16(0x7714)

static inline void setMenu(u8 menu) {
    menuNumber[0] = menu;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = lbl_800FEF70[menu].label;
}

static inline u16 pressedButtons(void) {
    return g_PadInput[(s8)BSS_1A824C_U8(MENU_WORK_ACTIVE_PORT)].trg;
}

static inline u16 repeatButtons(void) {
    return g_PadInput[(s8)BSS_1A824C_U8(MENU_WORK_ACTIVE_PORT)].rep;
}

// .text:0x000399C0 size:0xF3C mapped:0x80678A54
void fn_2_399C0(void) {
    FlowNode *cur = CUR_NODE();
    GameInitVariables *settings = &g_d_GameSettings;
    FlowNode *child;
    s32 i;

    switch (cur->state) {
    case 0:
        fn_2_45204();
        fn_2_45A84();
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if ((s8)lbl_2_bss_1A8248->recruitedChar[i] == TRUE) {
                BSS_1A824C_U8(0x78F8) = TRUE;
            }
            if (lbl_2_bss_1A8248->_44B9[i] == TRUE) {
                BSS_1A824C_U8(0x78F9) = TRUE;
            }
        }
        if (BSS_1A824C_U8(0x78F7) == 2) {
            cur->state = 17;
        } else {
            changeScene(3, 6);
            cur->state = 1;
        }
        break;
    case 1:
        if (lbl_8037169C.covered) {
            cur->state = 2;
        }
        break;
    case 2:
        lbl_2_bss_1A8248->_44F2 = 2;
        BSS_1A824C_U8(0x78F6) = FALSE;
        RECORD_SELECTED = 0;
        RECORD_COLUMN = 1;
        RECORD_ROW = 0;
        if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
            BSS_1A8234_U8(0x2681) = TRUE;
            BSS_1A8234_U8(0x2682) = TRUE;
        } else {
            BSS_1A8234_U8(0x2652) = TRUE;
            BSS_1A8234_U8(0x2653) = TRUE;
        }
        if (BSS_1A824C_U8(0x78F7) == 0) {
            BSS_1A824C_U8(0x78F6) = FALSE;
        } else {
            BSS_1A824C_U8(0x78F6) = TRUE;
        }
        changeScene(1, 6);
        cur->state = 3;
        break;
    case 3:
        cur->timer--;
        if (lbl_8037169C.done) {
            cur->state = 4;
        }
        break;
    case 4:
        cur->timer = 40;
        if (BSS_1A824C_U8(0x78F7) == 0) {
            menuNumber[3] = lbl_2_bss_1A8248->difficulty;
            insertSceneTask(fn_80053FE8, 0);
            if (BSS_1A824C_U8(0x78F8) == TRUE) {
                if (BSS_1A824C_S8(0x7843) == 0) {
                    if (settings->someChallengeModeFlag == TRUE) {
                        setMenu(40);
                    } else {
                        setMenu(39);
                    }
                }
                fn_80062890(57);
            } else if (BSS_1A824C_S8(0x7843) == 0) {
                setMenu(41);
            } else if (BSS_1A824C_S8(0x7843) == 1) {
                setMenu(42);
            } else {
                setMenu(42);
            }
            BSS_1A824C_U8(0x78F6) = FALSE;
        } else {
            menuNumber[3] = lbl_2_bss_1A8248->difficulty;
            insertSceneTask(fn_80053FE8, 0);
            if (BSS_1A824C_U8(0x78F9) == TRUE) {
                setMenu(43);
                fn_80062890(63);
            } else {
                setMenu(44);
            }
            if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
                BSS_1A8234_U8(0x2685) = TRUE;
                BSS_1A8234_U8(0x270E) = TRUE;
            } else {
                BSS_1A8234_U8(0x2656) = TRUE;
                BSS_1A8234_U8(0x26DF) = TRUE;
            }
            BSS_1A824C_U8(0x78F6) = TRUE;
        }
        if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
            BSS_1A8234_U8(0x2684) = TRUE;
        } else {
            BSS_1A8234_U8(0x2655) = TRUE;
        }
        cur->state = 5;
        break;
    case 5:
        if (cur->timer-- <= 0) {
            if (BSS_1A824C_U8(0x78F7) == 0) {
                cur->state = 6;
            } else {
                cur->state = 8;
            }
        }
        break;
    case 6:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 10;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            cur->state = 7;
        }
        break;
    case 7:
        if (cur->timer-- == 0) {
            BSS_1A824C_U8(0x78F6) = TRUE;
            if (BSS_1A824C_U8(0x78F9) == TRUE) {
                setMenu(43);
                fn_80062890(63);
            } else {
                setMenu(44);
            }
            if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
                BSS_1A8234_U8(0x2685) = TRUE;
                BSS_1A8234_U8(0x270E) = TRUE;
                BSS_1A8234_U8(0x2710) = TRUE;
            } else {
                BSS_1A8234_U8(0x2656) = TRUE;
                BSS_1A8234_U8(0x26DF) = TRUE;
                BSS_1A8234_U8(0x26E1) = TRUE;
            }
            cur->state = 8;
        }
        break;
    case 8:
        if (repeatButtons() & INPUT_BUTTON_LEFT) {
            RECORD_COLUMN--;
            if (RECORD_COLUMN == 0 && RECORD_ROW == 0) {
                RECORD_COLUMN = 5;
            } else if (RECORD_COLUMN == 0 && RECORD_ROW == 5) {
                RECORD_COLUMN = 4;
            } else if (RECORD_COLUMN < 0) {
                RECORD_COLUMN = 5;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_RIGHT) {
            RECORD_COLUMN++;
            if (RECORD_COLUMN == 6 && RECORD_ROW == 0) {
                RECORD_COLUMN = 1;
            } else if (RECORD_COLUMN == 5 && RECORD_ROW == 5) {
                RECORD_COLUMN = 1;
            } else if (RECORD_COLUMN > 5) {
                RECORD_COLUMN = 0;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        if (repeatButtons() & INPUT_BUTTON_UP) {
            RECORD_ROW--;
            if (RECORD_ROW == 0 && RECORD_COLUMN == 0) {
                RECORD_ROW = 4;
            } else if (RECORD_ROW < 0 && RECORD_COLUMN == 5) {
                RECORD_ROW = 4;
            } else if (RECORD_ROW < 0) {
                RECORD_ROW = 5;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (repeatButtons() & INPUT_BUTTON_DOWN) {
            RECORD_ROW++;
            if (RECORD_ROW == 5 && RECORD_COLUMN == 0) {
                RECORD_ROW = 1;
            } else if (RECORD_ROW == 5 && RECORD_COLUMN == 5) {
                RECORD_ROW = 0;
            } else if (RECORD_ROW > 5) {
                RECORD_ROW = 0;
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        RECORD_SELECTED = lbl_2_data_29700[RECORD_COLUMN + RECORD_ROW * 6];
        if ((repeatButtons() & INPUT_BUTTON_UP) || (repeatButtons() & INPUT_BUTTON_DOWN) ||
            (repeatButtons() & INPUT_BUTTON_LEFT) || (repeatButtons() & INPUT_BUTTON_RIGHT)) {
            if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
                BSS_1A8234_U8(0x27E3) = TRUE;
            } else {
                BSS_1A8234_U8(0x27B4) = TRUE;
            }
            cur->state = 9;
        } else if (pressedButtons() & INPUT_BUTTON_A) {
            if (RECORD_ROW == 0 && RECORD_COLUMN == 5) {
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                cur->state = 12;
            } else if (challenge_isCharRecruited(lbl_800E869C[RECORD_SELECTED]) == TRUE) {
                BSS_1A824C_S16(0x7712) = 0;
                BSS_1A824C_S16(0x7710) = 0;
                BSS_1A824C_S16(0x770C) = 0;
                BSS_1A824C_S16(0x770E) = 0;
                RECORD_MENU_SIZE = starRecordMenuSizes[fn_2_44F14(lbl_800E869C[RECORD_SELECTED])];
                sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                cur->state = 10;
            } else {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            }
        } else if ((pressedButtons() & INPUT_BUTTON_B) && (RECORD_ROW != 0 || RECORD_COLUMN != 5)) {
            RECORD_ROW = 0;
            RECORD_COLUMN = 5;
            RECORD_SELECTED = lbl_2_data_29700[RECORD_COLUMN + RECORD_ROW * 6];
            if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
                BSS_1A8234_U8(0x27E3) = TRUE;
            } else {
                BSS_1A8234_U8(0x27B4) = TRUE;
            }
            cur->state = 9;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 9:
        cur->state = 8;
        break;
    case 10:
        child = (FlowNode *)insertSceneTask(fn_2_3A8FC, 2);
        child->state = 0;
        cur->_10 = 0;
        cur->state = 11;
        break;
    case 11:
        if (cur->_10 == 1) {
            cur->state = 8;
        }
        break;
    case 12:
        if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
            BSS_1A8234_U8(0x286F) = TRUE;
            BSS_1A8234_U8(0x286E) = TRUE;
            cur->timer = 40;
            cur->state = 13;
        } else {
            cur->timer = 10;
            cur->state = 18;
        }
        break;
    case 13:
        if (cur->timer-- == 0) {
            changeScene(3, 6);
            cur->state = 14;
        }
        break;
    case 14:
        if (lbl_8037169C.covered) {
            cur->state = 15;
        }
        break;
    case 15:
        menuNumber[0x26] = TRUE;
        lbl_2_bss_1A8248->_44F2 = 0;
        if ((s8)lbl_2_bss_1A8248->_44F3[1] == 0) {
            BSS_1A8234_U8(0x286B) = TRUE;
            BSS_1A8234_U8(0x286C) = TRUE;
            cur->timer = 50;
        } else {
            cur->timer = 1;
        }
        changeScene(1, 6);
        fn_2_72054(0, 4);
        cur->state = 16;
        break;
    case 16:
        cur->timer--;
        if (lbl_8037169C.done) {
            cur->state = 17;
        }
        break;
    case 17:
        cur->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    case 18:
        if (cur->timer-- == 0) {
            cur->state = 17;
        }
        break;
    }
    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000397AC size:0x214 mapped:0x80678840
void fn_2_397AC(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        BSS_1A824C_S16(0x76DC) = 0;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76DC) == 1) {
            BSS_1A824C_S16(0x76DC) = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76DC) == 0) {
            BSS_1A824C_S16(0x76DC) = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76DC) == 0) {
                BSS_1A824C_S16(0x76DC) = 1;
            } else {
                cur->state = 3;
            }
        }
        initializeTextParameters(4, 0x2DF, 100, 200, 9, -1, 0);
        break;
    case 3:
        cur->timer = 16;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76DC) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else {
                CUR_NODE()->child->_10 = 2;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x00039408 size:0x3A4 mapped:0x8067849C
void fn_2_39408(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        switch (BSS_1A824C_U8(0x72B6)) {
        case 0:
            BSS_1A8234_U8(0x266E) = TRUE;
            break;
        case 1:
            BSS_1A8234_U8(0x266F) = TRUE;
            break;
        case 2:
            BSS_1A8234_U8(0x2670) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->sub = 0;
        BSS_1A824C_S16(0x76DE) = BSS_1A824C_U8(0x72B7);
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76DE) == 1) {
            BSS_1A824C_S16(0x76DE) = 0;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76DE) == 0) {
            BSS_1A824C_S16(0x76DE) = 1;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76DE) == 0) {
                BSS_1A824C_S16(0x76DE) = 1;
            } else {
                cur->sub = 1;
                cur->state = 3;
            }
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        break;
    case 3:
        switch (BSS_1A824C_U8(0x72B6)) {
        case 0:
            BSS_1A8234_U8(0x2858) = TRUE;
            break;
        case 1:
            BSS_1A8234_U8(0x2859) = TRUE;
            break;
        case 2:
            BSS_1A8234_U8(0x285A) = TRUE;
            break;
        }
        cur->timer = 10;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76DE) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else if (cur->sub == 0) {
                CUR_NODE()->child->_10 = 2;
            } else {
                CUR_NODE()->child->_10 = 3;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x000391B4 size:0x254 mapped:0x80678248
void fn_2_391B4(void) {
    FlowNode *cur = CUR_NODE();
    u16 input;

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        BSS_1A824C_S16(0x76E0) = 0;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        input = repeatButtons();
        if ((input & INPUT_BUTTON_LEFT) && BSS_1A824C_S16(0x76E0) == 1) {
            BSS_1A824C_S16(0x76E0) = 0;
        } else if ((input & INPUT_BUTTON_RIGHT) && BSS_1A824C_S16(0x76E0) == 0) {
            BSS_1A824C_S16(0x76E0) = 1;
        }
        input = pressedButtons();
        if (input & INPUT_BUTTON_A) {
            cur->state = 3;
        } else if (input & INPUT_BUTTON_B) {
            if (BSS_1A824C_S16(0x76E0) == 0) {
                BSS_1A824C_S16(0x76E0) = 1;
            } else {
                cur->state = 3;
            }
        }
        if (cur->sub == 0) {
            initializeTextParameters(4, 0x2E0, 100, 200, 9, -1, 0);
        } else {
            initializeTextParameters(4, lbl_2_bss_1A8248->_4420[0] + 0x2ED, 100, 200, 9, -1, 0);
        }
        break;
    case 3:
        cur->timer = 16;
        cur->state = 4;
        break;
    case 4:
        if (cur->timer-- == 0) {
            if (BSS_1A824C_S16(0x76E0) == 0) {
                CUR_NODE()->child->_10 = 1;
            } else {
                CUR_NODE()->child->_10 = 2;
            }
            removeCurrentDrawingItem();
            cur->state = 0;
        }
        break;
    }
}

// .text:0x00038F48 size:0x26C mapped:0x80677FDC
void fn_2_38F48(void) {
    FlowNode *cur = CUR_NODE();
    BOOL activate;

    switch (cur->state) {
    case 0:
        activate = FALSE;
        if (!lbl_2_bss_1A8244->clearedDifficulty[lbl_2_bss_1A8248->difficulty] &&
            lbl_2_bss_1A8248->difficulty < 3) {
            activate = TRUE;
        }
        fn_2_38EA8();
        if (activate) {
            cur->timer = 18;
            BSS_1A8234_U8(0x264F) = TRUE;
            fn_80062890(0x38);
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        if (pressedButtons() & INPUT_BUTTON_A) {
            cur->timer = 18;
            BSS_1A8234_U8(0x2839) = TRUE;
            cur->state = 3;
        }
        break;
    case 3:
        if (cur->timer-- == 0) {
            cur->state = 4;
        }
        break;
    case 4:
        cur->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038EA8 size:0xA0 mapped:0x80677F3C
void fn_2_38EA8(void) {
    lbl_2_bss_1A8248->_4416[0] = lbl_2_bss_1A8248->difficulty;
    lbl_2_bss_1A8244->clearedDifficulty[lbl_2_bss_1A8248->difficulty] = TRUE;
    if (lbl_2_bss_1A8248->difficulty < 3) {
        if (!lbl_2_bss_1A8244->clearedCaptain[lbl_2_bss_1A8248->captain]) {
            lbl_2_bss_1A8244->clearedCaptain[lbl_2_bss_1A8248->captain] = TRUE;
        }
        lbl_2_bss_1A8248->difficulty++;
        lbl_2_bss_1A8244->clearsByCaptain[lbl_2_bss_1A8248->captain]++;
    }
}

// .text:0x00038D44 size:0x164 mapped:0x80677DD8
void fn_2_38D44(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        if (fn_2_45A84() == TRUE) {
            cur->timer = 1;
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        BSS_1A8234_U8(0x2680) = TRUE;
        cur->timer = 0x5A;
        cur->state = 3;
        break;
    case 3:
        if (cur->timer-- == 0) {
            BSS_1A8234_U8(0x286A) = TRUE;
            cur->state = 4;
        }
        break;
    case 4:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038C14 size:0x130 mapped:0x80677CA8
void fn_2_38C14(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x14;
        cur->state = 2;
        break;
    case 1:
        if (cur->timer-- == 0) {
            BSS_1A824C_U8(0x782C) = 1;
            cur->timer = 0x14;
            cur->state = 2;
        }
        break;
    case 2:
        if (cur->timer-- == 0) {
            cur->timer = 0x14;
            cur->state = 3;
        }
        break;
    case 3:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038A40 size:0x1D4 mapped:0x80677AD4
void fn_2_38A40(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        lbl_2_bss_1A8248->_44F2 = 3;
        cur->timer = 0xF;
        if (BSS_1A824C_S16(0x729C) != 0) {
            BSS_1A8234_U8(0x264C) = TRUE;
            BSS_1A8234_U8(0x264D) = TRUE;
            BSS_1A8234_U8(0x264E) = TRUE;
        }
        if (BSS_1A824C_S16(0x729E) != 0) {
            BSS_1A8234_U8(0x2652) = TRUE;
            BSS_1A8234_U8(0x2653) = TRUE;
        }
        if ((s8)BSS_1A824C_U8(0x78FA) == 0) {
            *(s32 *)&lbl_2_bss_1A824C[0x190000 + 0x76A8] = fn_80062890(0x11);
        }
        BSS_1A824C_U8(0x78FA) = FALSE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038824 size:0x21C mapped:0x806778B8
void fn_2_38824(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0xA;
        if (cur->sub18 == 1) {
            cur->sub18 = 0;
            switch (BSS_1A824C_S16(0x72AC)) {
            case 0:
                BSS_1A8234_U8(0x264F) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x2650) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2651) = TRUE;
                break;
            }
        }
        if (cur->sub1A == 1) {
            cur->sub1A = 0;
            switch (BSS_1A824C_S16(0x72AE)) {
            case 0:
                BSS_1A8234_U8(0x2654) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x2655) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2656) = TRUE;
                break;
            }
        }
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00038538 size:0x2EC mapped:0x806775CC
void fn_2_38538(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 30;
        if (BSS_1A824C_S16(0x729C) != 0) {
            BSS_1A8234_U8(0x2836) = TRUE;
            BSS_1A8234_U8(0x2837) = TRUE;
            BSS_1A8234_U8(0x2838) = TRUE;
        }
        if (BSS_1A824C_S16(0x72A4) != 0) {
            switch (BSS_1A824C_S16(0x72AC)) {
            case 0:
                BSS_1A8234_U8(0x2839) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x283A) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x283B) = TRUE;
                break;
            }
        }
        if (BSS_1A824C_S16(0x729E) != 0) {
            BSS_1A8234_U8(0x283C) = TRUE;
            BSS_1A8234_U8(0x283D) = TRUE;
        }
        if (BSS_1A824C_S16(0x72A6) != 0) {
            switch (BSS_1A824C_S16(0x72AE)) {
            case 0:
                BSS_1A8234_U8(0x283E) = TRUE;
                break;
            case 1:
                BSS_1A8234_U8(0x283F) = TRUE;
                break;
            case 2:
            case 3:
                BSS_1A8234_U8(0x2840) = TRUE;
                break;
            }
        }
        *(s32 *)&lbl_2_bss_1A824C[0x190000 + 0x76A8] = fn_80062890(0x11);
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        lbl_2_bss_1A8248->_44F2 = 0;
        BSS_1A824C_S16(0x72A6) = 0;
        BSS_1A824C_S16(0x72A4) = 0;
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000382A0 size:0x298 mapped:0x80677334
void fn_2_382A0(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 5;
        if (cur->sub == 0 || cur->sub == 2) {
            if (BSS_1A824C_S16(0x72A4) != 0) {
                switch (BSS_1A824C_S16(0x72AC)) {
                case 0:
                    BSS_1A8234_U8(0x2839) = TRUE;
                    break;
                case 1:
                    BSS_1A8234_U8(0x283A) = TRUE;
                    break;
                case 2:
                case 3:
                    BSS_1A8234_U8(0x283B) = TRUE;
                    break;
                }
            }
        }
        if (cur->sub == 1 || cur->sub == 2) {
            if (BSS_1A824C_S16(0x72A6) != 0) {
                switch (BSS_1A824C_S16(0x72AE)) {
                case 0:
                    BSS_1A8234_U8(0x283E) = TRUE;
                    break;
                case 1:
                    BSS_1A8234_U8(0x283F) = TRUE;
                    break;
                case 2:
                case 3:
                    BSS_1A8234_U8(0x2840) = TRUE;
                    break;
                }
            }
        }
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        if (cur->sub == 0 || cur->sub == 2) {
            BSS_1A824C_S16(0x72A4) = 0;
        }
        if (cur->sub == 1 || cur->sub == 2) {
            BSS_1A824C_S16(0x72A6) = 0;
        }
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000381A8 size:0xF8 mapped:0x8067723C
void fn_2_381A8(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x15;
        BSS_1A8234_U8(0x2838) = TRUE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x000380B0 size:0xF8 mapped:0x80677144
void fn_2_380B0(void) {
    FlowNode *cur = CUR_NODE();

    switch (cur->state) {
    case 0:
        cur->timer = 0x15;
        BSS_1A8234_U8(0x264E) = TRUE;
        cur->state = 1;
        break;
    case 1:
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}

// .text:0x00037F04 size:0x1AC mapped:0x80676F98
void fn_2_37F04(void) {
    FlowNode *cur = CUR_NODE();
    GameInitVariables *settings = &g_d_GameSettings;

    switch (cur->state) {
    case 0:
        if (CURRENT_SHOP_ITEM != -1) {
            cur->timer = 20;
            cur->state = 1;
        } else {
            cur->state = 4;
        }
        break;
    case 1:
        if (cur->timer == 4) {
            fn_80062890(0x43);
        }
        if (cur->timer-- == 0) {
            cur->state = 2;
        }
        break;
    case 2: {
        s8 idx = CURRENT_SHOP_ITEM;

        settings->challengeShopItemActive[idx] = FALSE;
        PREVIOUS_SHOP_ITEM = -1;
        CURRENT_SHOP_ITEM = -1;
        BSS_1A8234_U8(0x281C) = TRUE;
        cur->timer = 0x3C;
        cur->state = 3;
        break;
    }
    case 3:
        if (cur->timer-- == 0) {
            cur->state = 4;
        }
        break;
    case 4:
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
        break;
    }

    if (BSS_1A824C_U8(0x783F) == TRUE) {
        CUR_NODE()->child->_10 = 1;
        removeCurrentDrawingItem();
        cur->state = 0;
    }
}
