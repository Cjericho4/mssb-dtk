#define SQRT2_LINKAGE static
#include "static/UnknownHomes_Static.h"
#include "challenge/unlocks.h"
#include "game/UnknownHomes_Game.h"
#include "menus/text_71EC4.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "Unknown/File_0x800363d8.h"
#include "text/text.h"
#include "game/challenge/challenge_state.h"
#include "Unknown/game_set_up_step.h"
#include "Unknown/orderchange.h"
#include "Unknown/File_0x800625a4.h"
#include "Unknown/File_0x80062674.h"
#include "Unknown/File_0x80034cec.h"
#include "menus/debug_menu_text.h"
#include "game/match_setup/match_loading.h"

extern u8 *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
extern void (*lbl_2_data_2A1E8[3])(CssSlot *slot);
extern void (*lbl_2_data_2A2EC[21])(CssSlot *slot);
extern u8 lbl_803CBBC4[8];
extern void fn_2_82DE8(void);
extern void fn_80051D00(void);
extern u8 menuNumber[0x28];

typedef struct {
    u8 _00[8];
    u16 id;
    u8 _0A[6];
} MenuEntry;

extern MenuEntry lbl_800FEF70[0x5D0 / sizeof(MenuEntry)];
extern u8 lbl_803CB8D0[];
extern s32 menuCursors[0x16];
extern GameSetUpStep gameSetUpStep;
extern E(u8, CHAR_ID) challengeCaptainCharIDArray[][6];
extern E(u8, CHAR_ID) captainIDOrderedOnCapSS[6];
extern u8 lbl_803CBCD8[8];
extern s32 mainMenuCursorShown;
extern u8 *menuControlVariables;
extern void fn_80053FE8(void);
extern void fn_8004E2EC(void);
extern void fn_8004F964(void);
extern u8 lbl_2_data_2B3A4[];
extern u8 lbl_2_data_2AF08[];
extern UIRecordDescriptor lbl_2_data_2AF4C[];
extern s32 lbl_2_bss_A844[0x37C / sizeof(s32)];

DebugMenuText lbl_2_data_2A3C0 = {
    { "BAT FIRST", "BAT LAST" },
    "FL",
    "PC",
    { "RR", "RL", "LR", "LL" },
    { "OFF", "ON" },
    { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" },
    { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" },
    { 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F, 0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F },
    { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 },
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0, 0, 0 },
};

char lbl_2_data_2A684[8][0x20] = {
    "BATTING", "DEFENCE", "RUN", "FALL", "BATTING_2", "DEFENCE_2", "RUN_2", "FALL_2",
};

char lbl_2_data_2A784[5][0x20] = {
    "ONE   INNING", "THREE INNING", "FIVE  INNING", "SEVEN INNING", "NINE  INNING",
};

char lbl_2_data_2A824[2][0x20] = {
    "OFF", "ON",
};

char lbl_2_data_2A864[2][0x20] = {
    "MANUAL", "AUTO",
};

char lbl_2_data_2A8A4[2][0x20] = {
    "NO", "YES",
};

char lbl_2_data_2A8E4[2][0x20] = {
    "NORMAL", "EASY",
};

char lbl_2_data_2A924[2][0x8] = {
    "FIRST", "LAST",
};

char lbl_2_data_2A934[4][0x20] = {
    "EASY      MODE", "NORMAL    MODE", "HARD      MODE", "VERY HARD MODE",
};

/* Unreferenced; an identical copy is in teamselect.c. */
MatchFileDescriptor lbl_2_data_2A9B4[16] = {
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
};

/* Unreferenced; an identical copy is in teamselect.c. */
u8 lbl_2_data_2AAB4[0x28] = {
    2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
    4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
};

UIRecordDescriptor lbl_2_data_2AADC[12] = {
    { 0, 47, { 0 }, 0xFFFFFFFF, 0, 2, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 52, { 0 }, 0xFFFFFFFF, 1, 5, UI_NO_PARENT, 9, { 0 }, 1, 0 },
    { 0, 51, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 0 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 1 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 2 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 3 },
    { 0, 49, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 4 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 5 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 6 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 7 },
    { 0, 46, { 0 }, 0xFFFFFFFF, 0, 2, 0, 9, { 0 }, 1, 8 },
    { UI_DESC_END, 0, { 0 }, 0x00000000, 0, 0, 0, 0, { 0 }, 0, 0 },
};

// The CssSlot array sits at this offset inside the ChallengeState block.
#define CSS_SLOT_BASE 0x1610

typedef struct {
    u8 _00[CSS_SLOT_BASE];
    CssSlot slots[8];
} CssSlotTable;

#define SCENE_RECORD(scene, base) ((UIRecord *)graphicsRelatedArray[(scene)->firstHandle + (base)].object)
#define CHANNEL_RECORD(scene, channel, base) ((UIRecord *)graphicsRelatedArray[(base) + (scene)->firstHandle + (channel)].object)

static inline BOOL isAnimationDone(MenuScene *scene, s32 handle, s32 frame) {
    return !!maybeCheckAndResetGrapicsElement(scene, handle, frame);
}

static inline BOOL cursorLockStateIs(u8 state) {
    return (gameSetUpStep.stepFlags[1][0] == state) ? TRUE : FALSE;
}

static inline BOOL selectionFlagIs(int index, u8 value) {
    return (lbl_803CBBC4[index] == value) ? TRUE : FALSE;
}

void fn_2_73EFC(MenuScene *scene) {
    s32 i;
    int current;
    int previous;

    current = menuCursors[0];
    previous = menuCursors[1];
    if (cursorLockStateIs(SET_UP_STEP_START)) {
        for (i = 0; i < 7; i++) {
            if (Static_Stats_Tables.controllerInputs[0].newInput == 0 && Static_Stats_Tables.controllerInputs[0].processedInput != 0) {
                Static_Stats_Tables._4744[0xD] = 1;
                if (current == i) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = 14 << 16;
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_STOP;
                } else {
                    CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
                }
                SCENE_RECORD(scene, 0x20)->frame = 10 << 16;
                SCENE_RECORD(scene, 0x21)->frame = 0;
                load_Icon(scene, 0x20, 1, 0x32, current);
                load_Icon(scene, 0x21, 1, 0x32, previous);
                SCENE_RECORD(scene, 0x20)->playMode = UI_PLAY_STOP;
                SCENE_RECORD(scene, 0x21)->playMode = UI_PLAY_STOP;
            } else {
                s32 frame;
                s32 mode;

                Static_Stats_Tables._4744[0xD] = 0;
                frame = fn_2_73BF0(current);
                mode = fn_2_73B54(current);
                if (current == i) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = frame << 16;
                    CHANNEL_RECORD(scene, i, 3)->playMode = mode;
                } else {
                    CHANNEL_RECORD(scene, i, 3)->flags &= ~UI_FLAG_VISIBLE;
                }
                if (mainMenuCursorShown == 0 && current == 6 && i == mainMenuCursorShown) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = 8 << 16;
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_BACKWARD;
                } else if (mainMenuCursorShown == 6 && current == 0 && i == mainMenuCursorShown) {
                    CHANNEL_RECORD(scene, i, 3)->flags |= UI_FLAG_VISIBLE;
                    CHANNEL_RECORD(scene, i, 3)->frame = 45 << 16;
                    CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_FORWARD;
                }
                SCENE_RECORD(scene, 0x20)->frame = 0;
                SCENE_RECORD(scene, 0x21)->frame = 10 << 16;
                load_Icon(scene, 0x20, 1, 0x32, current);
                load_Icon(scene, 0x21, 1, 0x32, previous);
                SCENE_RECORD(scene, 0x20)->playMode = UI_PLAY_FORWARD;
                SCENE_RECORD(scene, 0x21)->playMode = UI_PLAY_FORWARD;
            }
        }
        CHANNEL_RECORD(scene, current, 0x18)->frame = 0;
        CHANNEL_RECORD(scene, current, 0x18)->playMode = UI_PLAY_FORWARD;
        CHANNEL_RECORD(scene, previous, 0x18)->frame = 0;
        CHANNEL_RECORD(scene, previous, 0x18)->playMode = UI_PLAY_STOP;
        if (Static_Stats_Tables._4744[0xD] == 0) {
            CHANNEL_RECORD(scene, current, 0x11)->frame = 0;
            CHANNEL_RECORD(scene, current, 0x11)->playMode = UI_PLAY_FORWARD;
        } else {
            CHANNEL_RECORD(scene, current, 0x11)->frame = 0;
            CHANNEL_RECORD(scene, current, 0x11)->playMode = UI_PLAY_STOP;
        }
        if (Static_Stats_Tables._4744[0xD] == 0) {
            makeCursorUnmovable(0);
        }
        gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_PLAYING;
    }
}

// .text:0x00073CBC size:0x240
void fn_2_73CBC(MenuScene *scene) {
    s32 i;
    s32 ready;
    s32 expected;
    s32 current;

    current = menuCursors[0];
    if (cursorLockStateIs(SET_UP_STEP_PLAYING)) {
        ready = 0;
        expected = 0;
        if (Static_Stats_Tables._4744[0xD] == 0) {
            for (i = 0; i < 7; i++) {
                s32 value = fn_2_73B94(current);

                if (menuCursors[0] == i) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, value);
                }
                if (mainMenuCursorShown == 0 && current == 6 && i == mainMenuCursorShown) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, 0);
                } else if (mainMenuCursorShown == 6 && current == 0 && i == mainMenuCursorShown) {
                    expected++;
                    ready += isAnimationDone(scene, i + 3, 0x36);
                }
            }
            ready += isAnimationDone(scene, current + 0x11, 14);
            expected += 2;
            ready += isAnimationDone(scene, 0x20, 10);
        }
        if (ready == expected) {
            if (Static_Stats_Tables._4744[0xD]) {
                lbl_2_bss_A844[0] = mainMenuCursorShown;
            }
            mainMenuCursorShown = current;
            Static_Stats_Tables._4744[0xE] = 0;
            if (Static_Stats_Tables._4744[0xD] == 0) {
                makeCursorMovable(0);
            }
            gameSetUpStep.stepFlags[1][0] = SET_UP_STEP_DONE;
            updateCharacterSelectProcessCode(0, 0x57);
        }
    }
}

// .text:0x00073BF0 size:0xCC
s32 fn_2_73BF0(s32 cursor) {
    s32 ret;

    if (mainMenuCursorShown == 0 && cursor == 6) {
        if (Static_Stats_Tables._4744[0xE]) {
            ret = 54;
        } else {
            ret = 54;
        }
    } else if (mainMenuCursorShown == 6 && cursor == 0) {
        if (Static_Stats_Tables._4744[0xE]) {
            ret = 8;
        } else {
            ret = 0;
        }
    } else if (mainMenuCursorShown <= cursor) {
        if (Static_Stats_Tables._4744[0xE]) {
            ret = 23;
        } else {
            ret = 15;
        }
    } else if (mainMenuCursorShown > cursor) {
        if (Static_Stats_Tables._4744[0xE]) {
            ret = 38;
        } else {
            ret = 30;
        }
    }
    return ret;
}

// .text:0x00073B94 size:0x5C
s32 fn_2_73B94(s32 cursor) {
    if (mainMenuCursorShown == 0 && cursor == 6) {
        return 45;
    }
    if (mainMenuCursorShown == 6 && cursor == 0) {
        return 14;
    }
    if (mainMenuCursorShown <= cursor) {
        return 29;
    }
    if (mainMenuCursorShown > cursor) {
        return 44;
    }
}

// .text:0x00073B54 size:0x40
s32 fn_2_73B54(s32 cursor) {
    if (mainMenuCursorShown == 0 && cursor == 6) {
        return 4;
    }
    if (mainMenuCursorShown == 6 && cursor == 0) {
        return 1;
    }
    return 1;
}

// .text:0x00073994 size:0x1C0
void fn_2_73994(MenuScene *scene, s32 channel) {
    E(s32, CHAR_ID) current;
    E(s32, CHAR_ID) previous;
    u8 currentStar;
    u8 previousStar;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        current = mapCaptainCursorPositionToCharID[menuCursors[channel + 4]];
        previous = mapCaptainCursorPositionToCharID[cursorPositions.cursor[channel]];
    } else if (channel != 0) {
        current = previous = *(s8 *)&g_Challenge.opponentCaptainCharID;
    } else {
        current = previous = g_Challenge.captainCharID;
    }
    currentStar = Static_Stats_Tables.characterStats[current / PLAYERS_PER_TEAM][current % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    previousStar = Static_Stats_Tables.characterStats[previous / PLAYERS_PER_TEAM][previous % PLAYERS_PER_TEAM].stats.CaptainStarHitPitch;
    CHANNEL_RECORD(scene, channel, 0x82)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    CHANNEL_RECORD(scene, channel, 0x7E)->frame = lbl_2_data_2B3A4[currentStar] << 16;
    load_Icon(scene, channel + 0x89, 1, 3, lbl_2_data_2B3A4[currentStar]);
    load_Icon(scene, channel + 0x8B, 1, 3, lbl_2_data_2B3A4[previousStar]);
}

// .text:0x000738C8 size:0xCC
void fn_2_738C8(void) {
    if (*(u16 *)((u8 *)menuControlVariables + 6) == 5) {
        insertSceneTask(fn_80053FE8, 0);
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        menuNumber[0] = 0xD;
        menuNumber[9] = menuNumber[8];
        menuNumber[8] = lbl_800FEF70[13].id;
        insertSceneTask(fn_8004E2EC, 0x3000);
    } else {
        menuNumber[0] = 0;
        menuNumber[9] = menuNumber[8];
        menuNumber[8] = lbl_800FEF70[0].id;
        insertSceneTask(fn_8004F964, 0x3000);
    }
}

// .text:0x00073758 size:0x170
void fn_2_73758(void) {
    DrawingSceneStruct *node = currentDrawingItem;
    MenuScene *scene = (MenuScene *)node;
    int i;

    addGraphicsElementToScene(node, lbl_2_data_2AF4C);
    for (i = 0; i < 8; i++) {
        SCENE_RECORD(scene, 4 + i)->frame = cursorPositions.roster.rosterCharID[0][1 + i] << 16;
    }
    lbl_803CBCD8[5] = 0;
    currentDrawingItem->func = fn_2_7308C;
}

// .text:0x0007308C size:0x6CC
void fn_2_7308C(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;

    switch (lbl_803CBBC4[0]) {
    case 1:
        fn_2_72E54(scene);
        fn_2_72DDC(scene);
        break;
    case 2:
        fn_2_72D60(scene);
        fn_2_72CB4(scene);
        break;
    case 3:
        fn_2_72A88(scene);
        fn_2_72A58();
        break;
    case 71:
        fn_2_728C0(scene);
        fn_2_72814(scene);
        break;
    }
    if (lbl_803CBCD8[5]) {
        lbl_803CBCD8[5] = 0;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x0007302C size:0x60
s32 fn_2_7302C(void) {
    s32 i;

    for (i = 0; i < (superstarUnlocked[0xF4] ? 6 : 5); i++) {
        if (Static_Stats_Tables.captainSelectedID[0] == challengeCaptainCharIDArray[superstarUnlocked[0xF4]][i]) {
            return i;
        }
    }
    return i;
}

// .text:0x00073028 size:0x4
void fn_2_73028(void) {
}

// .text:0x00072E54 size:0x1D4
void fn_2_72E54(MenuScene *scene) {
    s32 found = -1;
    s32 i;

    if (selectionFlagIs(2, 0)) {
        SCENE_RECORD(scene, 0)->frame = 0;
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 1)->frame = 0;
        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
        for (i = 0; i < 6; i++) {
            if (captainIDOrderedOnCapSS[i] == challengeCaptainCharIDArray[superstarUnlocked[0xF4]][menuCursors[4]]) {
                found = i;
                break;
            }
        }
        SCENE_RECORD(scene, 2)->frame = lbl_2_data_2AF08[found] << 18;
        for (i = 0; i < 6; i++) {
            if (captainIDOrderedOnCapSS[i] == mapCaptainCursorPositionToCharID[menuCursors[4]]) {
                break;
            }
        }
        lbl_803CBBC4[2] = 1;
        lbl_803CBBC4[3] = 1;
    }
}

// .text:0x00072DDC size:0x78
void fn_2_72DDC(MenuScene *scene) {
    if (selectionFlagIs(3, 1)) {
        if ((maybeCheckAndResetGrapicsElement(scene, 0, 25) ? TRUE : FALSE) == TRUE) {
            lbl_803CBBC4[3] = 0;
            lbl_803CBBC4[2] = 0;
            lbl_803CBBC4[0] = 0;
        }
    }
}

// .text:0x00072D60 size:0x7C
void fn_2_72D60(MenuScene *scene) {
    if (selectionFlagIs(2, 0)) {
        SCENE_RECORD(scene, 0)->frame = 25 << 16;
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 1)->frame = 25 << 16;
        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        lbl_803CBBC4[2] = 1;
        lbl_803CBBC4[3] = 1;
    }
}

// .text:0x00072CB4 size:0xAC
void fn_2_72CB4(MenuScene *scene) {
    if (selectionFlagIs(3, 1)) {
        s32 ready = isAnimationDone(scene, 0, 0);

        ready += isAnimationDone(scene, 1, 0);
        if (ready == 2) {
            lbl_803CBBC4[3] = 0;
            lbl_803CBBC4[2] = 0;
            lbl_803CBBC4[0] = 0;
            lbl_803CBBC4[4] = 1;
        }
    }
}

// .text:0x00072A88 size:0x22C
void fn_2_72A88(MenuScene *scene) {
    s32 found = -1;
    s32 i;

    if (selectionFlagIs(2, 0)) {
        for (i = 0; i < 6; i++) {
            if (captainIDOrderedOnCapSS[i] == challengeCaptainCharIDArray[superstarUnlocked[0xF4]][menuCursors[4]]) {
                found = i;
                break;
            }
        }
        SCENE_RECORD(scene, 2)->frame = lbl_2_data_2AF08[found] << 18;
        SCENE_RECORD(scene, 3)->frame = lbl_2_data_2AF08[found] << 18;
        for (i = 0; i < 8; i++) {
            SCENE_RECORD(scene, 4 + i)->frame = cursorPositions.roster.rosterCharID[0][1 + i] << 16;
        }
        lbl_803CBBC4[2] = 1;
        lbl_803CBBC4[3] = 1;
    }
}

// .text:0x00072A58 size:0x30
void fn_2_72A58(void) {
    if (selectionFlagIs(3, 1)) {
        lbl_803CBBC4[3] = 0;
        lbl_803CBBC4[2] = 0;
        lbl_803CBBC4[0] = 0;
    }
}

// .text:0x000729E0 size:0x78
void fn_2_729E0(MenuScene *scene) {
    if (selectionFlagIs(2, 0)) {
        SCENE_RECORD(scene, 0)->frame = 25 << 16;
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
        SCENE_RECORD(scene, 1)->frame = 25 << 16;
        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_FORWARD;
        lbl_803CBBC4[2] = 1;
        lbl_803CBBC4[3] = 1;
    }
}

// .text:0x0007293C size:0xA4
void fn_2_7293C(MenuScene *scene) {
    if (selectionFlagIs(3, 1)) {
        s32 ready = isAnimationDone(scene, 0, 25);

        ready += isAnimationDone(scene, 1, 25);
        if (ready == 2) {
            lbl_803CBBC4[3] = 0;
            lbl_803CBBC4[2] = 0;
            lbl_803CBBC4[0] = 0;
        }
    }
}

// .text:0x000728C0 size:0x7C
void fn_2_728C0(MenuScene *scene) {
    if (selectionFlagIs(2, 0)) {
        SCENE_RECORD(scene, 0)->frame = 25 << 16;
        SCENE_RECORD(scene, 0)->playMode = UI_PLAY_BACKWARD;
        SCENE_RECORD(scene, 1)->frame = 25 << 16;
        SCENE_RECORD(scene, 1)->playMode = UI_PLAY_BACKWARD;
        lbl_803CBBC4[2] = 1;
        lbl_803CBBC4[3] = 1;
    }
}

// .text:0x00072814 size:0xAC
void fn_2_72814(MenuScene *scene) {
    if (selectionFlagIs(3, 1)) {
        s32 ready = isAnimationDone(scene, 0, 0);

        ready += isAnimationDone(scene, 1, 0);
        if (ready == 2) {
            lbl_803CBBC4[3] = 0;
            lbl_803CBBC4[2] = 0;
            lbl_803CBBC4[0] = 0;
            lbl_803CBBC4[4] = 1;
        }
    }
}

// .text:0x0007265C size:0x1B8
void cssCheckSomethingAboutCharacters(void) {
    s32 mode;
    s32 i;
    s32 found = FALSE;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && g_MatchInfo._06[0xB] == 0) {
        g_MatchInfo._06[0xB] = 1;
        insertSceneTask(fn_80053FE8, 0x3000);
        insertSceneTask(fn_2_82DE8, 0x3000);
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if (superstarUnlocked[i]) {
            found = TRUE;
            break;
        }
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        if (found) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 19;
    }
    menuNumber[0] = mode;
    menuNumber[9] = menuNumber[8];
    menuNumber[8] = lbl_800FEF70[mode].id;
    insertSceneTask(fn_80051D00, 0x3000);
}

// .text:0x00072630 size:0x2C
void fn_2_72630(void) {
    insertSceneTask(fn_2_72594, 0x3000);
}

// .text:0x00072594 size:0x9C
void fn_2_72594(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 i;

    addGraphicsElementToScene((DrawingSceneStruct *)scene, lbl_2_data_2AADC);
    for (i = 0; i < 4; i++) {
        load_Icon(scene, i + 7, 1, 0x32, 3 - i);
    }
    load_Icon(scene, 2, 1, 0x35, 0);
    currentDrawingItem->func = fn_2_7207C;
}

static inline BOOL difficultyStepIsClear(void) {
    return gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_START ? TRUE : FALSE;
}

// .text:0x0007207C size:0x518
void fn_2_7207C(void) {
    MenuScene *scene = (MenuScene *)currentDrawingItem;
    s32 i;

    switch (gameSetUpStep.currentCharacterSelectProcess[0]) {
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_OPEN:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->frame = 0;
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            SCENE_RECORD(scene, 2)->playMode = UI_PLAY_FORWARD;
            for (i = 0; i < 4; i++) {
                CHANNEL_RECORD(scene, i, 3)->rgba &= ~0xFF;
            }
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->rgba = (CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->rgba & ~0xFF) | 0xFF;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 7)->frame = 0;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 7)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            s32 ready = isAnimationDone(scene, 0, 0x16);

            ready += isAnimationDone(scene, lbl_803CB8D0[menuCursors[19]] + 7, 5);
            if (ready == 2) {
                gameSetUpStep.currentCharacterSelectProcess[1] = 0;
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CANCEL:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            if (maybeCheckAndResetGrapicsElement(scene, 0, 0x1C)) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE:
        if (difficultyStepIsClear()) {
            for (i = 0; i < 4; i++) {
                CHANNEL_RECORD(scene, i, 3)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 7)->playMode = UI_PLAY_STOP;
                CHANNEL_RECORD(scene, i, 3)->frame = 0;
                CHANNEL_RECORD(scene, i, 7)->frame = 0;
                CHANNEL_RECORD(scene, i, 3)->rgba &= ~0xFF;
            }
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->playMode = UI_PLAY_FORWARD;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->rgba = (CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 3)->rgba & ~0xFF) | 0xFF;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 7)->frame = 0;
            CHANNEL_RECORD(scene, lbl_803CB8D0[menuCursors[19]], 7)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            if (maybeCheckAndResetGrapicsElement(scene, lbl_803CB8D0[menuCursors[19]] + 7, 5)) {
                makeCursorMovable(0);
                gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
            }
        }
        break;
    case CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CONFIRM:
        if (difficultyStepIsClear()) {
            SCENE_RECORD(scene, 0)->playMode = UI_PLAY_FORWARD;
            makeCursorUnmovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_PLAYING;
        }
        if (gameSetUpStep.stepFlags[5][0] == SET_UP_STEP_PLAYING) {
            makeCursorMovable(0);
            gameSetUpStep.stepFlags[5][0] = SET_UP_STEP_DONE;
        }
        break;
    }
    if (Static_Stats_Tables.sceneAlive == 1) {
        Static_Stats_Tables.sceneAlive = 0xFF;
        removeGraphicsElementFromScene((DrawingSceneStruct *)scene);
        removeCurrentDrawingItem();
    }
}

// .text:0x00072054 size:0x28
void fn_2_72054(int index, u8 state) {
    CssSlot *slot = (CssSlot *)(lbl_2_bss_1A8248 + index * sizeof(CssSlot) + CSS_SLOT_BASE);

    slot->state = state;
    slot->mode = 0;
}

// .text:0x00072038 size:0x1C
void fn_2_72038(int index, s16 value) {
    *(s16 *)(lbl_2_bss_1A8248 + index * sizeof(CssSlot) + 0x16C4) = value;
}

// .text:0x00071F60 size:0xD8
void fn_2_71F60(void) {
    s32 i;

    if (((ChallengeState *)lbl_2_bss_1A8248)->_44F2 == 1 ||
        ((ChallengeState *)lbl_2_bss_1A8248)->_44F2 == 2 ||
        ((ChallengeState *)lbl_2_bss_1A8248)->_44F2 == 3) {
        return;
    }
    for (i = 0; i < 8; i++) {
        fn_2_71F20(&((CssSlotTable *)lbl_2_bss_1A8248)->slots[i]);
    }
    if (lbl_2_bss_1A824C[0x1972BC] != 0) {
        lbl_2_bss_1A824C[0x1972BC] = 0;
        removeCurrentDrawingItem();
    }
}

// .text:0x00071F20 size:0x40
void fn_2_71F20(CssSlot *slot) {
    slot->handler = lbl_2_data_2A2EC[slot->state];
    slot->handler(slot);
}

// .text:0x00071EFC size:0x24
void fn_2_71EFC(CssSlot *slot) {
    *(u8 *)(lbl_2_bss_1A8248 + slot->index * sizeof(CssSlot) + 0x16D0) = 0;
}

// .text:0x00071EC4 size:0x38
void fn_2_71EC4(CssSlot *slot) {
    lbl_2_data_2A1E8[slot->mode](slot);
}
