#include "Unknown/File_0x80056120.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x800363d8.h"
#include "Unknown/File_0x8004a2bc.h"
#include "text/text.h"
#include "static/UnknownHomes_Static.h"
#include "game/challenge/challenge_state.h"
#include "Unknown/game_set_up_step.h"
#include "Unknown/File_0x80062674.h"
#include "Unknown/orderchange.h"

// 0x800542C4-0x800569C8: one translation unit by its .data order and call graph
// (docs/splits.md, 2026-11-21): the former File_0x80056120.c (newMenuRelated)
// plus fn_800542C4 ... fn_800559EC, which have no C yet.

#define SCENE_FIRST_HANDLE(s) (*(u16 *)((u8 *)(s) + 0x14))
#define GRA_OBJECT(idx) (graphicsRelatedArray[(idx)].object)
#define OBJ_U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define OBJ_U32(o, off) (*(u32 *)((u8 *)(o) + (off)))

extern GameSetUpStep gameSetUpStep;
extern u8 lbl_803C5EE0[0x18];
u8 lbl_802E4BB0[0x10];
UIRecordDescriptor lbl_800FF540[90] = {
    { 0, 0x10E, { 0 }, 0xFFFFFFFF, 1, 19, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x10D, { 0 }, 0xFFFFFFFF, 1, 7, 0, 1, { 0 }, 1, 0 },
    { 0, 0x10F, { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 4 },
    { 0, 0x10F, { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 3 },
    { 0, 0x10F, { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 2 },
    { 0, 0x10F, { 0 }, 0xFFFFFFFF, 0, 7, 0, 1, { 0 }, 1, 1 },
    { 0, 0x6, { 0 }, 0xFFFFFFFF, 0, 18, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x10A, { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 4 },
    { 0, 0x10A, { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 3 },
    { 0, 0x10B, { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 2 },
    { 0, 0x10A, { 0 }, 0xFFFFFFFF, 0, 18, 0, 1, { 0 }, 1, 1 },
    { 0, 0x15, { 0 }, 0xFFFFFFFF, 0, 7, 6, 1, { 0 }, 1, 0 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 7, 1, { 0 }, 1, 1 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 7, 1, { 0 }, 1, 0 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 8, 1, { 0 }, 1, 1 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 8, 1, { 0 }, 1, 0 },
    { 0, 0x108, { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 4 },
    { 0, 0x108, { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 3 },
    { 0, 0x108, { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 2 },
    { 0, 0x108, { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 1 },
    { 0, 0x108, { 0 }, 0xFFFFFFFF, 0, 7, 9, 1, { 0 }, 1, 0 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 10, 1, { 0 }, 1, 1 },
    { 0, 0x106, { 0 }, 0xFFFFFFFF, 0, 7, 10, 1, { 0 }, 1, 0 },
    { 0, 0x134, { 0 }, 0xFFFFFFFF, 1, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 7, 23, 15, { 0 }, 1, 1 },
    { 0, 0x1, { 0 }, 0xFFFFFFFF, 0, 7, 23, 15, { 0 }, 1, 0 },
    { 0, 0x10C, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x111, { 0 }, 0xFFFFFFFF, 0, 7, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xF7, { 0 }, 0xFFFFFFFF, 0, 8, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0xFA, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 2 },
    { 0, 0xFA, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 1 },
    { 0, 0xFA, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 0 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 5 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 4 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 3 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 5 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 4 },
    { 0, 0xF8, { 0 }, 0xFFFFFFFF, 0, 7, 28, 1, { 0 }, 1, 3 },
    { 0, 0x11D, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { 0, 0x11C, { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 1 },
    { 0, 0x11C, { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 0 },
    { 0, 0x114, { 0 }, 0xFFFFFFFF, 0, 7, 38, 1, { 0 }, 1, 1 },
    { 0, 0x114, { 0 }, 0xFFFFFFFF, 0, 7, 38, 1, { 0 }, 1, 0 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 3 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 2 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 1 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 0 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 3 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 2 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 1 },
    { 0, 0x113, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 0 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 3 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 2 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 1 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 41, 1, { 0 }, 1, 0 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 3 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 2 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 1 },
    { 0, 0x115, { 0 }, 0xFFFFFFFF, 0, 7, 42, 1, { 0 }, 1, 0 },
    { 0, 0x112, { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 1 },
    { 0, 0x112, { 0 }, 0xFFFFFFFF, 1, 7, 38, 1, { 0 }, 1, 0 },
    { 0, 0x83, { 0 }, 0xFFFFFFFF, 0, 7, 59, 1, { 0 }, 1, 0 },
    { 0, 0x83, { 0 }, 0xFFFFFFFF, 0, 7, 60, 1, { 0 }, 1, 0 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 3 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 3 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 2 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 2 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 1 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 1 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 41, 1, { 0 }, 1, 0 },
    { 0, 0x119, { 0 }, 0xFFFFFFFF, 0, 19, 42, 1, { 0 }, 1, 0 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 63, 1, { 0 }, 1, 1 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 64, 1, { 0 }, 1, 1 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 63, 1, { 0 }, 1, 0 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 64, 1, { 0 }, 1, 0 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 65, 1, { 0 }, 1, 1 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 66, 1, { 0 }, 1, 1 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 65, 1, { 0 }, 1, 0 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 66, 1, { 0 }, 1, 0 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 67, 1, { 0 }, 1, 1 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 68, 1, { 0 }, 1, 1 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 67, 1, { 0 }, 1, 0 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 68, 1, { 0 }, 1, 0 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 69, 1, { 0 }, 1, 1 },
    { 0, 0x117, { 0 }, 0xFFFFFFFF, 1, 7, 70, 1, { 0 }, 1, 1 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 69, 1, { 0 }, 1, 0 },
    { 0, 0x118, { 0 }, 0xFFFFFFFF, 1, 7, 70, 1, { 0 }, 1, 0 },
    { 0, 0x1F, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 6, { 0 }, 1, 0 },
    { 0, 0xB9, { 0 }, 0xFFFFFFFF, 0, 20, UI_NO_PARENT, 1, { 0 }, 1, 0 },
    { UI_DESC_END },
};

#define STEP_IS(flag, step) (((flag) != (step)) ? FALSE : TRUE)
/* Byte view of gameSettings (0x70 bytes) for the set-up screens' selection state. */
typedef struct SetUpSelection {
    /* 0x00 */ u8 _00[0x36];
    /* 0x36 */ u8 mode;           // 0 = single list, 1 = per-port lists
    /* 0x37 */ u8 portFlag[4];
    /* 0x3B */ u8 valueA[5];      // indexed by list (1..4)
    /* 0x40 */ u8 valueB[5];
    /* 0x45 */ u8 slotsA[4][4];   // [port][list]
    /* 0x55 */ u8 slotsB[4][4];
    /* 0x65 */ u8 selected[4];    // per port
    /* 0x69 */ u8 target[4];      // per port
    /* 0x6D */ u8 _6D[3];
} SetUpSelection;

#define SEL ((SetUpSelection *)&gameSettings)
#define GS ((u8 *)&gameSettings)
#define GI ((u8 *)&g_d_GameSettings)
#define MENU_REC2(scene, idx, off) ((UIRecord *)graphicsRelatedArray[(off) + ((MenuScene *)(scene))->firstHandle + (idx)].object)
#define MENU_REC(scene, n) ((UIRecord *)graphicsRelatedArray[((MenuScene *)(scene))->firstHandle + (n)].object)

void fn_800542C4(u8 a, u8 b, MenuScene *scene) {
    s32 i;
    s32 valB;
    s32 valA = GS[a + 0x3B];
    valB = GS[a + 0x40];

    switch (a) {
    case 1:
        for (i = 0; i < 2; i++) {
            MENU_REC2(scene, i, 0xC)->elementIndex = 0x106;
            if (i == (s8)valA) {
                MENU_REC2(scene, i, 0xC)->playMode = UI_PLAY_FORWARD;
            } else if (a == b) {
                MENU_REC2(scene, i, 0xC)->frame = 0xA0000;
                MENU_REC2(scene, i, 0xC)->playMode = UI_PLAY_BACKWARD;
            }
            if (a == b) {
                if ((s8)valA != 0) {
                    MENU_REC(scene, 0x1A)->frame = 0x190000;
                    MENU_REC(scene, 0x1A)->playMode = UI_PLAY_BACKWARD;
                } else {
                    MENU_REC(scene, 0x1A)->frame = 0x50000;
                    MENU_REC(scene, 0x1A)->playMode = UI_PLAY_FORWARD;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            MENU_REC2(scene, i, 0xE)->elementIndex = 0x106;
            if ((i == (s8)valA) ^ 1) {
                MENU_REC2(scene, i, 0xE)->playMode = UI_PLAY_FORWARD;
            } else if (a == b) {
                MENU_REC2(scene, i, 0xE)->frame = 0xA0000;
                MENU_REC2(scene, i, 0xE)->playMode = UI_PLAY_BACKWARD;
            }
        }
        MENU_REC(scene, 0x20)->frame = 0;
        MENU_REC(scene, 0x23)->frame = 0xA0000;
        load_Icon(scene, 0x20, 1, 0xF9, (s8)GS[0x3D] ^ 1);
        load_Icon(scene, 0x23, 1, 0xF9, (s8)GS[0x42] ^ 1);
        MENU_REC(scene, 0x20)->playMode = UI_PLAY_FORWARD;
        MENU_REC(scene, 0x23)->playMode = UI_PLAY_BACKWARD;
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (i == (s8)valA) {
                MENU_REC2(scene, i, 0x10)->elementIndex = 0x108;
                MENU_REC2(scene, i, 0x10)->playMode = UI_PLAY_FORWARD;
            } else if (i == (s8)valB && a == b) {
                MENU_REC2(scene, i, 0x10)->elementIndex = 0x108;
                MENU_REC2(scene, i, 0x10)->frame = 0xA0000;
                MENU_REC2(scene, i, 0x10)->playMode = UI_PLAY_BACKWARD;
            }
        }
        MENU_REC(scene, 0x21)->frame = 0;
        MENU_REC(scene, 0x24)->frame = 0xA0000;
        load_Icon(scene, 0x21, 1, 0xF9, (s8)GS[0x3E] + 2);
        load_Icon(scene, 0x24, 1, 0xF9, (s8)GS[0x43] + 2);
        MENU_REC(scene, 0x21)->playMode = UI_PLAY_FORWARD;
        MENU_REC(scene, 0x24)->playMode = UI_PLAY_BACKWARD;
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            MENU_REC2(scene, i, 0x15)->elementIndex = 0x106;
            if ((i == (s8)valA) ^ 1) {
                MENU_REC2(scene, i, 0x15)->playMode = UI_PLAY_FORWARD;
            } else if (a == b) {
                MENU_REC2(scene, i, 0x15)->frame = 0xA0000;
                MENU_REC2(scene, i, 0x15)->playMode = UI_PLAY_BACKWARD;
            }
        }
        MENU_REC(scene, 0x22)->frame = 0;
        MENU_REC(scene, 0x25)->frame = 0xA0000;
        load_Icon(scene, 0x22, 1, 0xF9, (s8)GS[0x3F] ^ 1);
        load_Icon(scene, 0x25, 1, 0xF9, (s8)GS[0x44] ^ 1);
        MENU_REC(scene, 0x22)->playMode = UI_PLAY_FORWARD;
        MENU_REC(scene, 0x25)->playMode = UI_PLAY_BACKWARD;
        break;
    }
}

void fn_80054910(MenuScene *scene, int port) {
    s8 sel;
    int other;
    s8 valueA;
    s8 valueB;
    BOOL result;
    BOOL expected;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_PLAYING)) {
        sel = ((u8 *)&gameSettings)[port + 0x65];
        other = (s8)((u8 *)&gameSettings)[port + 0x69];
        if (sel != 0) {
            if (((u8 *)&gameSettings)[0x36] == 0) {
                valueA = ((u8 *)&gameSettings)[sel + 0x3B];
                valueB = ((u8 *)&gameSettings)[other + 0x40];
            } else {
                valueA = ((u8 *)&gameSettings + port * 4)[sel + 0x45];
                valueB = ((u8 *)&gameSettings + port * 4)[other + 0x55];
            }
        }
        result = FALSE;
        expected = FALSE;
        if (other == sel && (s8)valueA != (s8)valueB) {
            if (((u8 *)&gameSettings)[0x36] == 0 && sel != 0) {
                if (sel == 1) {
                    if ((s8)valueA != 0) {
                        expected = TRUE;
                        result = maybeCheckAndResetGrapicsElement(scene, 0x1A, 5) != FALSE;
                    } else {
                        expected = TRUE;
                        result = maybeCheckAndResetGrapicsElement(scene, 0x1A, 0x19) != FALSE;
                    }
                }
            } else if (((u8 *)&gameSettings)[0x36] == 1) {
                if (((u8 *)&gameSettings)[port + 0x37] == 0) {
                    expected = TRUE;
                    result = maybeCheckAndResetGrapicsElement(scene, sel + port * 4 + 0x33, 0) != FALSE;
                } else {
                    expected = TRUE;
                    result = maybeCheckAndResetGrapicsElement(scene, sel + port * 4 + 0x33, 0xA) != FALSE;
                }
            }
        }
        if (result == expected) {
            makeCursorMovable(port);
            gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
        }
    }
}

extern u8 menuNumber[0x28];
extern struct {
    u8 _0[8];
    u16 label;
    u8 _A[6];
} lbl_800FEF70[];

void fn_80054B00(MenuScene *scene, int port) {
    u8 sel;
    u8 other;
    s32 valA;
    s32 valB;
    s32 t;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
        sel = SEL->selected[port];
        other = SEL->target[port];
        if ((s8)sel != 0) {
            if (SEL->mode == 0) {
                valA = SEL->valueA[(s8)sel];
                valB = SEL->valueB[(s8)other];
            } else {
                valA = SEL->slotsA[port][(s8)sel];
                valB = SEL->slotsB[port][(s8)other];
            }
        } else if (SEL->mode == 1) {
            valA = SEL->slotsA[port][(s8)sel];
            valB = SEL->slotsB[port][(s8)other];
        }
        if ((s8)sel != (s8)other) {
            if (SEL->mode == 0) {
                if ((s8)sel == 0) {
                    MENU_REC2(scene, (s8)other, 1)->frame = 0;
                    MENU_REC2(scene, (s8)other, 1)->playMode = UI_PLAY_STOP;
                    MENU_REC(scene, 11)->frame = 0;
                    MENU_REC(scene, 11)->playMode = UI_PLAY_FORWARD;
                    t = SEL->valueA[other];
            switch (other) {
            case 1:
                t = (s8)t;
                MENU_REC2(scene, t, 0xC)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0xC)->frame = 0xA0000;
                MENU_REC2(scene, t, 0xC)->playMode = UI_PLAY_BACKWARD;
                break;
            case 2:
                t = (s8)t ^ 1;
                MENU_REC2(scene, t, 0xE)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0xE)->frame = 0xA0000;
                MENU_REC2(scene, t, 0xE)->playMode = UI_PLAY_BACKWARD;
                break;
            case 3:
                t = (s8)t;
                MENU_REC2(scene, t, 0x10)->elementIndex = 0x109;
                MENU_REC2(scene, t, 0x10)->frame = 0xA0000;
                MENU_REC2(scene, t, 0x10)->playMode = UI_PLAY_BACKWARD;
                break;
            case 4:
                t = (s8)t ^ 1;
                MENU_REC2(scene, t, 0x15)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0x15)->frame = 0xA0000;
                MENU_REC2(scene, t, 0x15)->playMode = UI_PLAY_BACKWARD;
                break;
            }
                } else if ((s8)other == 0) {
                    MENU_REC2(scene, (s8)sel, 1)->playMode = UI_PLAY_FORWARD;
                    MENU_REC(scene, 11)->frame = 0xA0000;
                    MENU_REC(scene, 11)->playMode = UI_PLAY_BACKWARD;
                } else {
                    MENU_REC2(scene, (s8)sel, 1)->playMode = UI_PLAY_FORWARD;
                    MENU_REC2(scene, (s8)other, 1)->frame = 0;
                    MENU_REC2(scene, (s8)other, 1)->playMode = UI_PLAY_STOP;
                    t = SEL->valueA[other];
            switch (other) {
            case 1:
                t = (s8)t;
                MENU_REC2(scene, t, 0xC)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0xC)->frame = 0xA0000;
                MENU_REC2(scene, t, 0xC)->playMode = UI_PLAY_BACKWARD;
                break;
            case 2:
                t = (s8)t ^ 1;
                MENU_REC2(scene, t, 0xE)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0xE)->frame = 0xA0000;
                MENU_REC2(scene, t, 0xE)->playMode = UI_PLAY_BACKWARD;
                break;
            case 3:
                t = (s8)t;
                MENU_REC2(scene, t, 0x10)->elementIndex = 0x109;
                MENU_REC2(scene, t, 0x10)->frame = 0xA0000;
                MENU_REC2(scene, t, 0x10)->playMode = UI_PLAY_BACKWARD;
                break;
            case 4:
                t = (s8)t ^ 1;
                MENU_REC2(scene, t, 0x15)->elementIndex = 0x107;
                MENU_REC2(scene, t, 0x15)->frame = 0xA0000;
                MENU_REC2(scene, t, 0x15)->playMode = UI_PLAY_BACKWARD;
                break;
            }
                }
            } else {
                if (port == 0) {
                    MENU_REC(scene, 11)->frame = 0;
                    MENU_REC(scene, 11)->playMode = UI_PLAY_STOP;
                }
                MENU_REC(scene, (s8)sel + 0x2B + port * 4)->playMode = UI_PLAY_FORWARD;
                MENU_REC(scene, (s8)sel * 2 + 0x3F + port)->playMode = UI_PLAY_FORWARD;
                MENU_REC(scene, (s8)other + 0x2B + port * 4)->frame = 0;
                MENU_REC(scene, (s8)other + 0x2B + port * 4)->playMode = UI_PLAY_STOP;
                MENU_REC(scene, (s8)other * 2 + 0x3F + port)->playMode = UI_PLAY_BACKWARD;
            }
            if (SEL->mode == 0) {
                fn_800542C4(sel, other, scene);
            }
        } else if ((s8)other == (s8)sel) {
            if ((s8)valA != (s8)valB) {
                if (SEL->mode == 0 && (s8)sel != 0) {
                    fn_800542C4(sel, other, scene);
                } else if (SEL->mode == 1) {
                    if (SEL->portFlag[port] == 0) {
                        MENU_REC(scene, (s8)sel + port * 4 + 0x33)->playMode = UI_PLAY_BACKWARD;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x47)->flags &= ~UI_FLAG_VISIBLE;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x49)->flags |= UI_FLAG_VISIBLE;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x47)->playMode = UI_PLAY_STOP;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x49)->playMode = UI_PLAY_FORWARD;
                    } else {
                        MENU_REC(scene, (s8)sel + port * 4 + 0x33)->playMode = UI_PLAY_FORWARD;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x47)->flags |= UI_FLAG_VISIBLE;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x49)->flags &= ~UI_FLAG_VISIBLE;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x47)->playMode = UI_PLAY_FORWARD;
                        MENU_REC(scene, (s8)sel * 4 + port + 0x49)->playMode = UI_PLAY_STOP;
                    }
                }
            }
        }
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

void fn_80055374(MenuScene *scene, int port) {
    u8 slot;
    s8 id;
    s32 t;
    s32 k;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
    id = 0x15;
    if (GI[7] != 5) {
        id = 7;
    }
    menuNumber[0] = id;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = lbl_800FEF70[id].label;

    MENU_REC(scene, 38)->playMode = UI_PLAY_FORWARD;
    MENU_REC(scene, 41)->playMode = UI_PLAY_FORWARD;
    MENU_REC(scene, 42)->playMode = UI_PLAY_FORWARD;

    slot = GS[port + 0x69];
    GS[port + 0x69] = 0;
    MENU_REC2(scene, (s8)slot, 1)->frame = 0;
    MENU_REC2(scene, (s8)slot, 1)->playMode = UI_PLAY_STOP;
    t = GS[slot + 0x3B];
    switch (slot) {
    case 1:
        t = (s8)t;
        MENU_REC2(scene, t, 0xC)->elementIndex = 0x107;
        MENU_REC2(scene, t, 0xC)->frame = 0xA0000;
        MENU_REC2(scene, t, 0xC)->playMode = UI_PLAY_BACKWARD;
        break;
    case 2:
        t = (s8)t ^ 1;
        MENU_REC2(scene, t, 0xE)->elementIndex = 0x107;
        MENU_REC2(scene, t, 0xE)->frame = 0xA0000;
        MENU_REC2(scene, t, 0xE)->playMode = UI_PLAY_BACKWARD;
        break;
    case 3:
        t = (s8)t;
        MENU_REC2(scene, t, 0x10)->elementIndex = 0x109;
        MENU_REC2(scene, t, 0x10)->frame = 0xA0000;
        MENU_REC2(scene, t, 0x10)->playMode = UI_PLAY_BACKWARD;
        break;
    case 4:
        t = (s8)t ^ 1;
        MENU_REC2(scene, t, 0x15)->elementIndex = 0x107;
        MENU_REC2(scene, t, 0x15)->frame = 0xA0000;
        MENU_REC2(scene, t, 0x15)->playMode = UI_PLAY_BACKWARD;
        break;
    }
    MENU_REC(scene, 0)->frame = 0xA0000;
    MENU_REC(scene, 0)->playMode = UI_PLAY_BACKWARD;

    for (k = 0; k < 2; k++) {
        if (GI[0x10] == 0 && k != 0) {
        } else {
            MENU_REC(scene, (s8)GS[0x65 + k] + 0x2B + 4 * k)->playMode = UI_PLAY_FORWARD;
            MENU_REC2(scene, (s8)GS[0x65 + k] * 2, 0x3F + k)->playMode = UI_PLAY_FORWARD;
        }
    }
    MENU_REC(scene, 11)->flags &= ~UI_FLAG_VISIBLE;
    MENU_REC(scene, 88)->playMode = UI_PLAY_FORWARD;
    makeCursorUnmovable(port);
    gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}

#pragma dont_inline on
void fn_80055798(MenuScene *scene, int port) {
    s32 i;

    if (STEP_IS(gameSetUpStep.stepFlags[8][port], SET_UP_STEP_START)) {
        if (GS[0x36] == 0) {
            if ((s8)GS[0x3C] == 1) {
                MENU_REC(scene, 26)->playMode = UI_PLAY_FORWARD;
            } else {
                MENU_REC(scene, 26)->frame = 30 << 16;
                MENU_REC(scene, 26)->playMode = UI_PLAY_BACKWARD;
            }
            MENU_REC(scene, 6)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 11)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 27)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 28)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 3; i++) {
                MENU_REC(scene, i + 0x20)->playMode = UI_PLAY_FORWARD;
            }
            if (*(u8 *)((u8 *)&g_d_GameSettings + 6) != 2 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                MENU_REC(scene, 87)->frame = 30 << 16;
                MENU_REC(scene, 87)->playMode = UI_PLAY_BACKWARD;
            }
        } else {
            MENU_REC(scene, 38)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 41)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 42)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 6)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 11)->playMode = UI_PLAY_FORWARD;
            MENU_REC(scene, 27)->playMode = UI_PLAY_FORWARD;
        }
        MENU_REC(scene, 88)->playMode = UI_PLAY_FORWARD;
        makeCursorUnmovable(port);
        gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
    }
}
#pragma dont_inline reset

void fn_800559EC(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    s32 port;
    s32 done;
    s32 want;

    for (port = 0; port < 2; port++) {
        switch (gameSetUpStep.currentCharacterSelectProcess[port]) {
        case 0x29:
            fn_80055798((MenuScene *)item, port);
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
                done = 0;
                want = 0;
                if (GS[0x36] == 0) {
                    if ((s8)GS[0x3C] == 1) {
                        want = 1;
                        done = maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1A, 5) != FALSE;
                    } else {
                        want = 1;
                        done = maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1A, 0x19) != FALSE;
                    }
                    if (GI[6] != 2 && GI[7] == 5) {
                        want++;
                        done += maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x57, 0x14) != FALSE;
                    }
                }
                done += maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1B, 0x21) != FALSE;
                done += maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x58, 0xA) != FALSE;
                if (done == want + 2) {
                    makeCursorMovable(port);
                    gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
                }
            }
            break;
        case 0x2A:
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_START) {
                if (GS[0x36] == 0) {
                    MENU_REC(item, 0)->playMode = UI_PLAY_BACKWARD;
                    if ((s8)GS[0x3C] == 1) {
                        MENU_REC(item, 0x1A)->playMode = UI_PLAY_BACKWARD;
                    } else {
                        MENU_REC(item, 0x1A)->playMode = UI_PLAY_FORWARD;
                    }
                } else {
                    MENU_REC(item, 0x26)->playMode = UI_PLAY_BACKWARD;
                }
                MENU_REC(item, 6)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x1B)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x17)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x1C)->playMode = UI_PLAY_BACKWARD;
                if (GI[6] != 2 && GI[7] == 5) {
                    MENU_REC(item, 0x57)->frame = 0x140000;
                    MENU_REC(item, 0x57)->playMode = UI_PLAY_FORWARD;
                }
                makeCursorUnmovable(port);
                gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
            }
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
                want = 0;
                done = 0;
                if (GS[0x36] == 0) {
                    if ((s8)GS[0x3C] == 1) {
                        want = 1;
                        done = maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1A, 0) != FALSE;
                    } else {
                        want = 1;
                        done = maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1A, 0x1E) != FALSE;
                    }
                }
                want++;
                done += maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x1B, 0) != FALSE;
                if (GI[6] != 2 && GI[7] == 5) {
                    want++;
                    done += maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x57, 0x1E) != FALSE;
                }
                if (done == want) {
                    lbl_803C5EE0[0x15] = 1;
                    makeCursorMovable(port);
                    gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
                }
            }
            break;
        case 0x2B:
            fn_80055374((MenuScene *)item, port);
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
                if ((maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x58, 0x14) != FALSE) == TRUE) {
                    makeCursorMovable(port);
                    gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
                }
            }
            break;
        case 0x2C:
            if (gameSetUpStep.stepFlags[8][0] == SET_UP_STEP_START) {
                u8 sel = GS[0x65];
                u8 sel2 = GS[0x66];
                GS[0x6A] = 0;
                GS[0x66] = 0;
                GS[0x69] = 0;
                GS[0x65] = 0;
                MENU_REC(item, 0x26)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x29)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x2A)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 11)->flags |= UI_FLAG_VISIBLE;
                MENU_REC(item, 11)->playMode = UI_PLAY_FORWARD;
                MENU_REC(item, (s8)sel + 0x2B)->frame = 0xA0000;
                MENU_REC(item, (s8)sel + 0x2B)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, (s8)sel * 2 + 0x3F)->playMode = UI_PLAY_BACKWARD;
                if (GI[0x10] == 1) {
                    MENU_REC(item, (s8)sel2 + 0x2F)->frame = 0xA0000;
                    MENU_REC(item, (s8)sel2 + 0x2F)->playMode = UI_PLAY_BACKWARD;
                    MENU_REC(item, (s8)sel2 * 2 + 0x40)->playMode = UI_PLAY_BACKWARD;
                }
                MENU_REC(item, 0)->playMode = UI_PLAY_FORWARD;
                MENU_REC(item, 88)->playMode = UI_PLAY_BACKWARD;
                makeCursorUnmovable(0);
                gameSetUpStep.stepFlags[8][0] = SET_UP_STEP_PLAYING;
            }
            if (gameSetUpStep.stepFlags[8][0] == SET_UP_STEP_PLAYING) {
                if ((maybeCheckAndResetGrapicsElement((MenuScene *)item, 0x58, 0xA) != FALSE) == TRUE) {
                    makeCursorMovable(0);
                    gameSetUpStep.stepFlags[8][0] = SET_UP_STEP_DONE;
                }
            }
            break;
        case 0x30:
            fn_80054B00((MenuScene *)item, port);
            fn_80054910((MenuScene *)item, port);
            break;
        case 0x31:
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_START) {
                MENU_REC(item, 0)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 6)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 11)->frame = 0xA0000;
                MENU_REC(item, 11)->playMode = UI_PLAY_BACKWARD;
                MENU_REC(item, 0x1B)->playMode = UI_PLAY_FORWARD;
                if (GS[0x36] == 0) {
                    MENU_REC(item, 88)->playMode = UI_PLAY_BACKWARD;
                } else {
                    MENU_REC(item, 88)->playMode = UI_PLAY_FORWARD;
                }
                makeCursorUnmovable(port);
                gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_PLAYING;
            }
            if (gameSetUpStep.stepFlags[8][port] == SET_UP_STEP_PLAYING) {
                if (GI[7] != 0) {
                    makeCursorMovable(port);
                    gameSetUpStep.stepFlags[8][port] = SET_UP_STEP_DONE;
                }
            }
            break;
        }
    }
    if (lbl_803C5EE0[0x15] != 0) {
        lbl_803C5EE0[0x15] = 0;
        removeGraphicsElementFromScene(item);
        removeCurrentDrawingItem();
    }
}

void newMenuRelated(void) {
    DrawingSceneStruct *item = currentDrawingItem;
    u8 *gs = (u8 *)&gameSettings;
    u8 *gameInit = (u8 *)&g_d_GameSettings;
    u8 *statics = (u8 *)&Static_Stats_Tables;
    s16 *shorts = (s16 *)lbl_803C5EE0;
    u8 *icons = lbl_802E4BB0;
    s32 i;
    s32 k;
    s32 j;
    s32 t;
    s32 r29;
    s32 r31;
    s32 src;
    s32 v;
    s32 base;
    s32 frame;

    shorts[0] = (s8)gs[0x65];
    for (i = 0; i < 0x10; i++) {
        icons[i] = gs[0x45 + i];
    }
    icons[2] = gs[0x3D];
    icons[3] = gs[0x3E];
    icons[4] = gs[0x3F];
    shorts[1] = (s8)gs[0x66];
    shorts[2] = (s8)gs[0x67];
    shorts[3] = (s8)gs[0x68];

    addGraphicsElementToScene(item, lbl_800FF540);

    for (i = 1; i < 5; i++) {
        load_Icon(item, i + 1, 1, 0x110, i - 1);
        if (i > 1) {
            TextGraphicsObject *obj = GRA_OBJECT(SCENE_FIRST_HANDLE(item) + i + 0x1B);
            OBJ_U32(obj, 0x5C) = (u32)(i - 2) << 16;
            OBJ_U32(obj, 0x54) &= ~2;
        }
    }

    OBJ_U16(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + (s8)gs[0x3C] + 0xC), 0x64) = 0x107;
    OBJ_U16(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + ((s8)gs[0x3D] ^ 1) + 0xE), 0x64) = 0x107;
    load_Icon(item, 0x20, 1, 0xF9, (s8)gs[0x3D] ^ 1);
    OBJ_U16(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + (s8)gs[0x3E] + 0x10), 0x64) = 0x109;
    load_Icon(item, 0x21, 1, 0xF9, (s8)gs[0x3E] + 2);
    OBJ_U16(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + ((s8)gs[0x3F] ^ 1) + 0x15), 0x64) = 0x107;
    load_Icon(item, 0x22, 1, 0xF9, (s8)gs[0x3F] ^ 1);

    for (k = 0; k < 2; k++) {
        if (gameInit[0x10] == 0 && k != 0) {
            load_Icon(item, k + 0xC, 1, 0x116, 0xD);
        } else {
            load_Icon(item, k + 0xC, 1, 0x116, (s8)statics[0x46F8 + k] + 9);
        }
        load_Icon(item, k + 0xE, 1, 0x116, k + 2);
        load_Icon(item, k + 0x15, 1, 0x116, k + 2);
    }

    for (j = 0; j < 5; j++) {
        load_Icon(item, j + 0x10, 1, 0x116, j + 4);
    }

    OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + 0x18), 0x5C) = (u32)statics[0x470D] << 16;
    OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + 0x19), 0x5C) = (u32)statics[0x470E] << 16;

    for (r31 = 0; r31 < 2; r31++) {
        if (gameInit[0x10] == 0 && r31 != 0) {
            if ((s8)statics[0x46F8] != 0) {
                frame = 4;
            } else {
                frame = 5;
            }
            load_Icon(item, r31 + 0x27, 1, 0x46, frame);
        } else {
            load_Icon(item, r31 + 0x27, 1, 0x46, (s8)statics[0x46F8 + r31]);
        }

        if (gameInit[7] == 5 && r31 != 0) {
            v = (s8)((u8 *)&g_Challenge)[0x441F];
        } else {
            v = *(s32 *)(statics + 0x46E0 + 4 * r31);
        }
        OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + r31 + 0x3D), 0x5C) = (u32)v << 16;

        for (t = 0; t < 4; t++) {
            load_Icon(item, 0x2B + 4 * r31 + t, 1, 0x11A, t);
        }

        for (r29 = 0; r29 < 4; r29++) {
            s32 e = 0x33 + 4 * r31 + r29;
            src = (s8)gs[0x45 + 4 * r31 + r29];

            if (r29 == 0) {
                load_Icon(item, e, 1, 0x116, 1);
                load_Icon(item, e, 2, 0x116, 0);
                OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + e), 0x5C) = (u32)(src * 0xA0000);
            } else if (r29 == 3) {
                load_Icon(item, e, 1, 0x116, 2);
                load_Icon(item, e, 2, 0x116, 3);
                OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + e), 0x5C) = (u32)((src ^ 1) * 0xA0000);
            } else {
                load_Icon(item, e, 1, 0x116, 1);
                load_Icon(item, e, 2, 0x116, 0xE);
                OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + e), 0x5C) = (u32)(src * 0xA0000);
            }

            base = SCENE_FIRST_HANDLE(item) + 4 * r29 + r31;
            if (src != 0) {
                if (r29 == 3) {
                    OBJ_U32(GRA_OBJECT(base + 0x47), 0x54) &= ~2;
                    OBJ_U32(GRA_OBJECT(base + 0x49), 0x54) |= 2;
                } else {
                    OBJ_U32(GRA_OBJECT(base + 0x47), 0x54) |= 2;
                    OBJ_U32(GRA_OBJECT(base + 0x49), 0x54) &= ~2;
                }
            } else {
                if (r29 == 3) {
                    OBJ_U32(GRA_OBJECT(base + 0x47), 0x54) |= 2;
                    OBJ_U32(GRA_OBJECT(base + 0x49), 0x54) &= ~2;
                } else {
                    OBJ_U32(GRA_OBJECT(base + 0x47), 0x54) &= ~2;
                    OBJ_U32(GRA_OBJECT(base + 0x49), 0x54) |= 2;
                }
            }
        }
    }

    if (gameInit[7] == 5) {
        load_Icon(item, 0x57, 1, 0x20, gameInit[9]);
    } else {
        OBJ_U32(GRA_OBJECT(SCENE_FIRST_HANDLE(item) + 0x57), 0x54) &= ~2;
    }

    lbl_803C5EE0[0x15] = 0;
    currentDrawingItem->func = fn_800559EC;
}
