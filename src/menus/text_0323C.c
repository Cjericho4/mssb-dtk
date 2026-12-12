#define SQRT2_LINKAGE static
#include "menus/text_0323C.h"
#include "game/challenge/star_mission_data.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/pad.h"
#include "menus/yd_step.h"
#include "game/challenge/challenge_state.h"
#include "PowerPC_EABI_Support/Runtime/__mem.h"
#include "musyx/musyx.h"
#include "Unknown/File_0x800203e0.h"
#include "Unknown/File_0x800204cc.h"
#include "Unknown/File_0x80035838.h"
#include "Unknown/File_0x800625a4.h"
#include "menus/css_work.h"
#include "Unknown/game_set_up_step.h"
#include "Unknown/roster_copy.h"
#include "Unknown/mb_subfunc.h"
#include "Unknown/File_0x8004e5b4.h"
#include "Unknown/orderchange.h"
#include "Unknown/File_0x8004ca6c.h"
#include "Unknown/File_0x80050760.h"
#include "Unknown/File_0x80062a50.h"
#include "Unknown/File_0x800628d4.h"
#include "Unknown/File_0x80050138.h"
#include "Unknown/File_0x800acf14.h"

void addOrRemoveCharacterToTeam(s32 team, s32 charID, BOOL add);
void captainSelect_setModelVisible(int idx, int flag);

void fn_8004D0F0(void);
void set803c5f77(void);
void loadDemoMatch(s32 arg0, s32 arg1, s32 arg2);
void cursorSndFx(s32 id);
s32 stadiumRandomizer(s32 min, s32 max);
void fn_2_1D54(s32 *cursor, u8 port, s32 count);
void fn_800216F8(s32 arg0, void (*func)(void));
void fn_8006285C(void);

void relatedToTeamSelection4(void);
void startMenuMusic(void);

typedef union {
    CharacterStats entry;
    struct {
        StatTable stats;
        u8 chemistry[NUM_CHOOSABLE_CHARACTERS];
    };
} MenuCharacter;

extern u8 superstarUnlocked[0x130];
extern u8 lbl_2_data_720[0x744];

extern u8 lbl_2_bss_3A0[0x8];
extern u8 lbl_2_bss_3A8[0x38];
extern CharacterStats lbl_2_bss_E8CC[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

extern E(u8, CHAR_ID) captainIDOrderedOnCapSS[];
extern E(u8, CHAR_ID) characterIconsOnCSS[];
extern GameSetUpStep gameSetUpStep;
extern u8 lbl_803CBD24[];
extern u8 lbl_803CB8D0[];

extern E(s16, CHAR_ID) variantPairs[][5];
typedef struct CharacterGridCursors {
    u8 _00[0x20];
    s32 grid[2];
    u8 _28[0x4C - 0x28];
    s32 _4C;
    u8 _50[0x58 - 0x50];
} CharacterGridCursors;
extern CharacterGridCursors menuCursors;
extern CssWork cssWork;
extern u8 lbl_2_bss_100B4;
extern CapSelectState capSelectState;
extern u8 lbl_2_data_3CE0[0x8];
extern SceneChangeState lbl_8037169C;

extern E(u8, CHAR_ID) lbl_80109038[10];
extern u8 unlockableCharacter_noDupeNoGapCharID[0x8];
extern menuControlStruct *menuControlVariables;
extern s8 lbl_2_bss_3E0[4];
extern u8 menuNumber[0x28];
extern u8 lbl_800EFBA4[0x10];
extern E(u8, CHAR_ID) mainCharArray[];
extern s16 lbl_2_bss_3E4[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
void css_initValues(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void cssCheckSomethingAboutCharacters(void);

s32 noActiveProcessInd(void);
s32 fn_80050F78(s32 arg0);
void fn_80021AC0(s32 arg0, s32 arg1);
void settingValuesTo0(void);
void fn_80062A74(void);
void fn_2_72630(void);
void maybeLoadsGameSoundFiles(void);
void unregisterObjectByID(s32 id);

/* A short variant row ends in CHAR_ID_NONE. Its flag is the byte before the grid. */
#define GRID_FLAG(id) (((u8 *)&Static_Stats_Tables)[OFFSET_OF(Static_MSSB_Data, charOnCharacterGridSelected) + (id)])

typedef struct {
    s8 rosterSlot;
    s8 battingOrder;
    E(s8, FIELDING_POSITION) fieldingPosition;
    E(s8, BOOL) inLineup;
} LineUpInfo;

extern LineUpInfo lbl_2_bss_DCE8[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
extern LineUpInfo lineUpInfoStruct[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

typedef struct {
    u8 _00[8];
    u8 _08[2];
    u8 _0A[2];
    s8 _0C[2];
    u8 _0E;
    u8 _0F[2];
    u8 _11;
    E(s16, CHAR_ID) rosterCharID[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
} MenuMatchInfo;

static inline void setLineupSlot(u8 slot, u8 team) {
    ((u8 (*)[9][4])lineUpInfoStruct)[team][slot][1] = slot;
    ((u8 (*)[9][4])lineUpInfoStruct)[team][slot][0] = slot;
    ((u8 (*)[9][4])lbl_80353B98)[team][slot][1] = slot;
    ((u8 (*)[9][4])lbl_80353B98)[team][slot][0] = slot;
    ((u8 (*)[9][4])lineUpInfoStruct)[team][slot][2] = slot;
    ((u8 (*)[9][4])lbl_80353B98)[team][slot][2] = slot;
}

static inline BOOL cssChallengeLocked(void) {
    BOOL locked = FALSE;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && cssWork.challengeRosterLocked != 0) {
        locked = TRUE;
    }
    return locked;
}

static inline void cssSkipTakenIcons(s32 *cursor) {
    do {
        *cursor = *cursor + 1;
        if (*cursor == NUM_CHOOSABLE_CHARACTERS) {
            *cursor = 0;
        }
    } while (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[*cursor]] != FALSE ||
             menuCursors.grid[0] == menuCursors.grid[1]);
}

// .text:0x000110B0 size:0x244 mapped:0x80650144
void teamSelectScreenMain(void) {
    switch (menuControlVariables->currentState) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE || menuControlVariables->previousScreen != 9) {
            menuControlVariables->currentState = 5;
        } else {
            g_TeamManagement.challengeLoadingNormalMatchInd = 0;
            menuControlVariables->currentState = 1;
        }
        break;
    case 1:
        fn_2_86EC();
        break;
    case 2:
        if ((g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE ? lbl_8037169C.done : 1) != 0) {
            characterSelectScreenControlable();
        }
        break;
    case 3:
        if (*(s8 *)&cssWork.exitDelayTimer < 0 && gameSetUpStep.currentCharacterSelectProcess[0] == 0 &&
            gameSetUpStep.currentCharacterSelectProcess[1] == 0) {
            fn_2_72630();
            cssWork.cpuDifficultyStep = 0;
            menuControlVariables->currentState = 4;
        } else {
            cssWork.exitDelayTimer--;
        }
        break;
    case 4:
        cssSelectCPUDifficulty();
        break;
    case 5:
        cssUnloadScreen();
        break;
    case 6:
        cssTransitionToNewScreen_maybe();
        break;
    case 7:
        if (*(s8 *)&cssWork.exitDelayTimer < 0) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
            cssWork._4F = 0;
            cssWork.returnToCaptainSelect = FALSE;
            lbl_2_bss_100B4 = 1;
            menuControlVariables->currentState = 8;
        } else {
            cssWork.exitDelayTimer--;
        }
        break;
    case 8:
        cssChangeScreens();
        break;
    }
}

// .text:0x000104FC size:0xBB4 mapped:0x8064F590
void characterSelectControls(u16 port) {
    u16 pad[3];
    s8 count = 0;
    s32 team = gameSetUpStep.portCaptainSlot[port];
    s8 slot;
    s32 i;
    s32 cursor;
    s32 g;
    s32 j;
    E(s8, CHAR_ID) id;

    if (gameSetUpStep.currentCharacterSelectProcess[team] != 0) {
        pad[0] = pad[1] = pad[2] = 0;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME && capSelectState.teamConfirmed[team] != 0) {
        pad[0] = Static_Stats_Tables.controllerInputs[port].currentHeldInput & PAD_BUTTON_B;
        pad[1] = Static_Stats_Tables.controllerInputs[port].newInput & PAD_BUTTON_B;
        pad[2] = Static_Stats_Tables.controllerInputs[port].processedInput & PAD_BUTTON_B;
    } else if (cssWork.rosterClearPending[team] != 0) {
        pad[0] = pad[1] = pad[2] = 0;
    } else {
        pad[0] = Static_Stats_Tables.controllerInputs[port].currentHeldInput;
        pad[1] = Static_Stats_Tables.controllerInputs[port].newInput;
        pad[2] = Static_Stats_Tables.controllerInputs[port].processedInput;
    }
    if (pad[1] & PAD_BUTTON_START) {
        return;
    }
    if (pad[1] & PAD_TRIGGER_L) {
        if (closeZMenu(team)) {
            return;
        }
        if (cssWork.onCharacterGrid[team] != 0) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                return;
            }
            if (Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[team]] != 0) {
                return;
            }
            menuCursors.grid[team] =
                charGrid_moveCursor(Static_Stats_Tables.portsActiveInMatch[Static_Stats_Tables.playerNumberByPort[team]] == 0 ? Static_Stats_Tables.playerNumberByPort[team]
                                                                                : Static_Stats_Tables.playerNumberByPort[0] == 0,
                            pad[0], pad[1], pad[2], 0);
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }
        cursor = cssWork.lineupCursor[team];
        for (i = 0; i < 9; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cursor) {
                slot = i;
                break;
            }
        }
        id = cursorPositions.roster.rosterCharID[team][slot];
        if (id == CHAR_ID_NONE || id == NUM_CHOOSABLE_CHARACTERS) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_RANDOM) {
            cssWork.variantChanged[team] = FALSE;
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == variantPairs[g][j]) {
                        cssWork.variantChanged[team] = TRUE;
                        goto found;
                    }
                }
            }
        found:
            if (cssWork.variantChanged[team] == 0) {
                return;
            }
            fn_2_A040(g, j, team, slot);
            fn_2_C698(slot, team);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad[1] & PAD_BUTTON_Y) {
        if (closeZMenu(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if (cursorPositions.roster.rosterCharID[team][i] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[team][i] != NUM_CHOOSABLE_CHARACTERS) {
                count++;
            }
        }
        if (count == 1) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }
        for (i = 1; i < 9; i++) {
            if (cursorPositions.roster.rosterCharID[team][i] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[team][i] != NUM_CHOOSABLE_CHARACTERS) {
                Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[team][i]] = FALSE;
                addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[team], cursorPositions.roster.rosterCharID[team][i], FALSE);
                addRemoveCharVariantRelated(team, cursorPositions.roster.rosterCharID[team][i], FALSE);
                cursorPositions.roster.rosterCharID[team][i] = CHAR_ID_NONE;
                cursorPositions.roster.rosterSpotFilledInd[team][i] = FALSE;
                cursorPositions.roster.chemWCaptain[team][i] = 0;
            }
        }
        cssWork.rosterComplete[team] = FALSE;
        cssWork.onCharacterGrid[team] = FALSE;
        cssWork.variantChanged[team] = FALSE;
        cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
        cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_RANDOM;
        cssWork._3D[team] = 0;
        cssWork.rosterClearPending[team] = TRUE;
    } else if (pad[1] & PAD_TRIGGER_Z) {
        if (closeZMenu(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cssWork.lineupCursor[team]) {
                slot = i;
                break;
            }
        }
        if (cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_RANDOM && cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_DONE && cursorPositions.roster.rosterCharID[team][slot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[team][slot] != NUM_CHOOSABLE_CHARACTERS && cssWork.onCharacterGrid[team] == 0) {
            cssWork.zMenuOpen[team] = TRUE;
            cssWork.zMenuActive[team] = TRUE;
            cssWork.zMenuPage[team] = Z_MENU_PAGE_MAIN;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        } else if (cssWork.onCharacterGrid[team] != 0 && Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[team]] == 0 &&
                   menuCursors.grid[team] != -1) {
            cssWork.zMenuOpen[team] = TRUE;
            cssWork.zMenuActive[team] = TRUE;
            cssWork.zMenuPage[team] = Z_MENU_PAGE_MAIN;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        }
    } else if (pad[1] & PAD_TRIGGER_R) {
        if (closeZMenu(team)) {
            return;
        }
        if (cssWork.lineupEditMode[team] != 0) {
            return;
        }
        cssWork.lineupEditMode[team] = TRUE;
        cssWork.swapSourceSlot[team] = FIELDING_POSITION_NONE;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        if (cssWork.onCharacterGrid[team] != 0) {
            cssWork.onCharacterGrid[team] = FALSE;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID);
        } else if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_RANDOM) {
            cssWork.enterLineupEditAfterMove[team] = TRUE;
            cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
            cssWork.lineupCursor[team] = 1;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
        } else {
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_ENTER);
        }
    } else {
        characterSelectABDirectionInputs(team, pad[0], pad[1], pad[2]);
    }
}

// .text:0x000102C8 size:0x234 mapped:0x8064F35C
void cssRandomFillRoster(u8 port) {
    s32 i;
    s32 empty = 0;

    for (i = 0; i < 9; i++) {
        if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
            empty++;
        }
    }
    if (cssWork.onCharacterGrid[port ^ 1] != 0 && Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[port ^ 1]] == 0) {
        Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[port ^ 1]] = TRUE;
        cssWork.reservedOtherGridChar[port] = TRUE;
    }
    if (empty != 0) {
        do {
            lbl_803CBD24[2] = randRange_FUN_80042bf0(0, 2);
        } while (lbl_803CBD24[3] == lbl_803CBD24[2]);
        cssSortCaptainChemistryOrder(port);
        switch (lbl_803CBD24[2]) {
        case 0:
            randCharAlgo2(port);
            break;
        case 1:
            randCharacter1(port);
            break;
        case 2:
            randCharBasedOnClass(port);
            break;
        }
        teamLogoDetermination(port);
        unsure_FillRosterPositions(port);
        updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_RANDOM_FILL);
        cssWork.rosterComplete[port] = TRUE;
        lbl_803CBD24[3] = lbl_803CBD24[2];
    } else {
        cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
        updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_READY);
    }
    if (cssWork.reservedOtherGridChar[port] != 0) {
        cssWork.reservedOtherGridChar[port] = FALSE;
        Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[port ^ 1]] = FALSE;
    }
}

// .text:0x0000FCB4 size:0x614 mapped:0x8064ED48
void randCharAlgo2(u8 port) {
    E(s8, CHAR_ID) pool[NUM_CHOOSABLE_CHARACTERS];
    s32 i;
    s32 j;
    s32 g;
    s32 m;
    s32 k;
    s8 r;
    E(s8, CHAR_ID) id;
    s8 tmp;
    s8 range;
    s16 member;
    s32 empty = 0;
    s32 cap = Static_Stats_Tables.captainSelectedID[port];

    memset(pool, CHAR_ID_NONE, sizeof(pool));
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        for (g = 0; g < 9; g++) {
            for (j = 1; j < 5; j++) {
                if (Static_Stats_Tables.captainChemistryOrder[port][i] == variantPairs[g][j]) {
                    Static_Stats_Tables.charOnCharacterGridSelected[Static_Stats_Tables.captainChemistryOrder[port][i]] = TRUE;
                }
            }
        }
        if (Static_Stats_Tables.charOnCharacterGridSelected[Static_Stats_Tables.captainChemistryOrder[port][i]] == 0) {
            pool[i] = Static_Stats_Tables.captainChemistryOrder[port][i];
        }
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        for (j = i; j < NUM_CHOOSABLE_CHARACTERS; j++) {
            if (pool[i] == CHAR_ID_NONE && pool[j] != CHAR_ID_NONE) {
                tmp = pool[i];
                pool[i] = pool[j];
                pool[j] = tmp;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
            empty++;
        }
    }
    for (i = 0; i < 9; i++) {
        if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
            range = 20 - (9 - empty);
            do {
                do {
                    r = stadiumRandomizer(0, range);
                    id = pool[r];
                } while (id == CHAR_ID_NONE);
            } while (Static_Stats_Tables.charOnCharacterGridSelected[id] == 1);
            pool[r] = CHAR_ID_NONE;
            Static_Stats_Tables.charOnCharacterGridSelected[id] = TRUE;
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                } else {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                }
            } else {
                addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[port], id, TRUE);
            }
            addRemoveCharVariantRelated(port, id, TRUE);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == variantPairs[g][j]) {
                        id = variantPairs[g][0];
                        for (k = 0; k < 5; k++) {
                            member = variantPairs[g][k];
                            if (member != CHAR_ID_NONE) {
                                for (m = 0; m < NUM_CHOOSABLE_CHARACTERS; m++) {
                                    if (pool[m] == member) {
                                        pool[m] = CHAR_ID_NONE;
                                    }
                                }
                            }
                        }
                        goto found;
                    }
                }
            }
        found:
            cursorPositions.roster.rosterCharID[port][i] = id;
            empty--;
            cursorPositions.roster.chemWCaptain[port][i] = ((MenuCharacter (*)[PLAYERS_PER_TEAM])Static_Stats_Tables.characterStats)[id / 9][id % 9].chemistry[cap];
        }
    }
    for (g = 0; g < 9; g++) {
        for (j = 0; j < 5; j++) {
            GRID_FLAG(variantPairs[g][j]) = FALSE;
        }
    }
    for (i = 0; i < 9; i++) {
        addRemoveCharVariantRelated(port ^ 1, cursorPositions.roster.rosterCharID[port ^ 1][i], TRUE);
        addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][i], TRUE);
    }
    if (g_d_GameSettings.characterUnlocked[5] == 0) {
        Static_Stats_Tables.charOnCharacterGridSelected[CHAR_ID_BRO_BOOMERANG] = TRUE;
        Static_Stats_Tables.charOnCharacterGridSelected[CHAR_ID_BRO_FIRE] = TRUE;
        Static_Stats_Tables.charOnCharacterGridSelected[CHAR_ID_BRO_HAMMER] = TRUE;
    }
}

// .text:0x0000FAA0 size:0x214 mapped:0x8064EB34
void randCharacter1(u8 port) {
    s32 i;
    s32 g;
    s32 j;
    E(s16, CHAR_ID) id;
    s32 cap = Static_Stats_Tables.captainSelectedID[port];

    for (i = 0; i < 9; i++) {
        if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
            do {
                id = randRange_FUN_80042bf0(CHAR_ID_MIN, CHAR_ID_MAX);
            } while (Static_Stats_Tables.charOnCharacterGridSelected[id] != 0);
            addRemoveCharVariantRelated(port, id, TRUE);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == variantPairs[g][j]) {
                        GRID_FLAG(variantPairs[g][1]) = TRUE;
                        GRID_FLAG(variantPairs[g][2]) = TRUE;
                        GRID_FLAG(variantPairs[g][3]) = TRUE;
                        GRID_FLAG(variantPairs[g][4]) = TRUE;
                        id = variantPairs[g][0];
                        goto found;
                    }
                }
            }
        found:
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                } else {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                }
            } else {
                addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[port], id, TRUE);
            }
            cursorPositions.roster.rosterCharID[port][i] = id;
            Static_Stats_Tables.charOnCharacterGridSelected[id] = TRUE;
            cursorPositions.roster.chemWCaptain[port][i] = ((MenuCharacter (*)[PLAYERS_PER_TEAM])Static_Stats_Tables.characterStats)[id / 9][id % 9].chemistry[cap];
        }
    }
}

// .text:0x0000F200 size:0x8A0 mapped:0x8064E294
void randCharBasedOnClass(u8 port) {
    E(s8, CHAR_ID) pool[8];
    E(s8, CHARACTER_CLASS) classes[PLAYERS_PER_TEAM];
    s32 i;
    s32 k;
    s32 g;
    s32 j;
    E(s16, CHAR_ID) id;
    s32 cur;
    s8 n;
    u8 powerCount = 0;
    u8 speedCount = 0;
    u8 techniqueCount = 0;
    u8 balancedCount = 0;
    E(u8, BOOL) powerFull = FALSE;
    E(u8, BOOL) speedFull = FALSE;
    E(u8, BOOL) techniqueFull = FALSE;
    E(u8, BOOL) balancedFull = FALSE;
    s32 cap = Static_Stats_Tables.captainSelectedID[port];

    memset(classes, -1, sizeof(classes));
    for (i = 0; i < 9; i++) {
        cur = cursorPositions.roster.rosterCharID[port][i];
        if (cur != -1 && cur != NUM_CHOOSABLE_CHARACTERS) {
            classes[i] = Static_Stats_Tables.characterStats[cur / 9][cur % 9].stats.CharacterClass;
            switch (classes[i]) {
            case CHARACTER_CLASS_BALANCED:
                balancedCount++;
                if (balancedCount >= 2) {
                    balancedFull = TRUE;
                }
                break;
            case CHARACTER_CLASS_POWER:
                powerCount++;
                if (powerCount >= 2) {
                    powerFull = TRUE;
                }
                break;
            case CHARACTER_CLASS_SPEED:
                speedCount++;
                if (speedCount >= 2) {
                    speedFull = TRUE;
                }
                break;
            case CHARACTER_CLASS_TECHNIQUE:
                techniqueCount++;
                if (techniqueCount >= 2) {
                    techniqueFull = TRUE;
                }
                break;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
            memset(pool, CHAR_ID_NONE, sizeof(pool));
            n = -1;
            if (!balancedFull) {
                for (k = 0; k < 32; k++) {
                    id = mainCharArray[k];
                    if (Static_Stats_Tables.characterStats[id / 9][id % 9].stats.CharacterClass == CHARACTER_CLASS_BALANCED && Static_Stats_Tables.charOnCharacterGridSelected[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == CHAR_ID_NONE) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                balancedCount++;
                if (balancedCount >= 2) {
                    balancedFull = TRUE;
                }
                goto found;
            } else if (!powerFull) {
                for (j = 0; j < 32; j++) {
                    id = mainCharArray[j];
                    if (Static_Stats_Tables.characterStats[id / 9][id % 9].stats.CharacterClass == CHARACTER_CLASS_POWER && Static_Stats_Tables.charOnCharacterGridSelected[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == CHAR_ID_NONE) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                powerCount++;
                if (powerCount >= 2) {
                    powerFull = TRUE;
                }
                goto found;
            } else if (!speedFull) {
                for (j = 0; j < 32; j++) {
                    id = mainCharArray[j];
                    if (Static_Stats_Tables.characterStats[id / 9][id % 9].stats.CharacterClass == CHARACTER_CLASS_SPEED && Static_Stats_Tables.charOnCharacterGridSelected[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == CHAR_ID_NONE) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                speedCount++;
                if (speedCount >= 2) {
                    speedFull = TRUE;
                }
                goto found;
            } else if (!techniqueFull) {
                for (j = 0; j < 32; j++) {
                    id = mainCharArray[j];
                    if (Static_Stats_Tables.characterStats[id / 9][id % 9].stats.CharacterClass == CHARACTER_CLASS_TECHNIQUE && Static_Stats_Tables.charOnCharacterGridSelected[id] == 0) {
                        n++;
                        pool[n] = id;
                    }
                }
                if (pool[0] == CHAR_ID_NONE) {
                    goto random;
                }
                id = pool[randRange_FUN_80042bf0(0, n)];
                techniqueCount++;
                if (techniqueCount >= 2) {
                    techniqueFull = TRUE;
                }
                goto found;
            }
        random:
            do {
                id = randRange_FUN_80042bf0(CHAR_ID_MIN, CHAR_ID_MAX);
            } while (Static_Stats_Tables.charOnCharacterGridSelected[id] != 0);
        found:
            addRemoveCharVariantRelated(port, id, TRUE);
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (id == variantPairs[g][j]) {
                        GRID_FLAG(variantPairs[g][1]) = TRUE;
                        GRID_FLAG(variantPairs[g][2]) = TRUE;
                        GRID_FLAG(variantPairs[g][3]) = TRUE;
                        GRID_FLAG(variantPairs[g][4]) = TRUE;
                        id = variantPairs[g][0];
                        goto done;
                    }
                }
            }
        done:
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                } else {
                    addOrRemoveCharacterToTeam(1, id, TRUE);
                }
            } else {
                addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[port], id, TRUE);
            }
            cursorPositions.roster.rosterCharID[port][i] = id;
            Static_Stats_Tables.charOnCharacterGridSelected[id] = TRUE;
            cursorPositions.roster.chemWCaptain[port][i] = ((MenuCharacter (*)[PLAYERS_PER_TEAM])Static_Stats_Tables.characterStats)[id / 9][id % 9].chemistry[cap];
        }
    }
}

// .text:0x0000ED94 size:0x46C mapped:0x8064DE28
s32 characterSelectABDirectionInputs(u8 port, u16 held, u16 trg, u16 rep) {
    s8 team;
    int pad;

    if (cssWork.onCharacterGrid[port] == 0) {
        if ((held & 8) || (held & 4) || (held & 1) || (held & 2)) {
            if (cssWork.zMenuOpen[port] != 0) {
                if (cssWork.zMenuPage[port] == Z_MENU_PAGE_MAIN && (held & 2)) {
                    cssWork.zMenuPage[port] = Z_MENU_PAGE_STAR_MOVES;
                    cssWork.zMenuPageDrawn[port] = FALSE;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                } else if (cssWork.zMenuPage[port] == Z_MENU_PAGE_STAR_MOVES && (held & 1)) {
                    cssWork.zMenuPage[port] = Z_MENU_PAGE_MAIN;
                    cssWork.zMenuPageDrawn[port] = FALSE;
                    sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
                }
                rep = 0;
                trg = 0;
                held = 0;
            }
            if (cssWork.lineupEditMode[port] != 0) {
                rep = 0;
                trg = 0;
                held = 0;
            }
            fn_2_57F0(port, held, trg, rep);
            return 1;
        }
    } else if (cssWork.lineupEditMode[port] != 0) {
        cssWork.onCharacterGrid[port] = FALSE;
        updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID);
        return 1;
    } else if (cssWork.lineupCursor[port] != CSS_LINEUP_CURSOR_DONE) {
        pad = port;
        cssWork.gridCursorPrev[port] = menuCursors.grid[pad];
        if (cssWork.zMenuOpen[port] != 0) {
            if (cssWork.zMenuPage[port] == Z_MENU_PAGE_MAIN && (held & 2)) {
                cssWork.zMenuPage[port] = Z_MENU_PAGE_STAR_MOVES;
                cssWork.zMenuPageDrawn[port] = FALSE;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            } else if (cssWork.zMenuPage[port] == Z_MENU_PAGE_STAR_MOVES && (held & 1)) {
                cssWork.zMenuPage[port] = Z_MENU_PAGE_MAIN;
                cssWork.zMenuPageDrawn[port] = FALSE;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                team = Static_Stats_Tables.playerNumberByPort[0] == 0;
                charSelectStruct.markerVariant[team] = 1;
                menuCursors.grid[pad] = charGrid_moveCursor(team, 0, 0, 0, 0);
            } else {
                menuCursors.grid[pad] = charGrid_moveCursor(Static_Stats_Tables.portsActiveInMatch[Static_Stats_Tables.playerNumberByPort[port]] == 0 ? Static_Stats_Tables.playerNumberByPort[port] : Static_Stats_Tables.playerNumberByPort[0] == 0, 0, 0, 0, 0);
            }
        } else {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
                team = Static_Stats_Tables.playerNumberByPort[0] == 0;
                charSelectStruct.markerVariant[team] = 1;
                menuCursors.grid[pad] = charGrid_moveCursor(team, held, trg, rep, 0);
            } else {
                menuCursors.grid[pad] = charGrid_moveCursor(Static_Stats_Tables.portsActiveInMatch[Static_Stats_Tables.playerNumberByPort[port]] == 0 ? Static_Stats_Tables.playerNumberByPort[port] : Static_Stats_Tables.playerNumberByPort[0] == 0, held, trg, rep, 0);
            }
        }
    }
    if (trg & PAD_BUTTON_A) {
        if (closeZMenu(port)) {
            return 1;
        }
        characterSelectAPress(port);
        return 1;
    }
    if (trg & PAD_BUTTON_B) {
        if (closeZMenu(port)) {
            return 1;
        }
        characterSelectBPress(port);
        return 1;
    }
    return 0;
}

// .text:0x0000EC54 size:0x140 mapped:0x8064DCE8
void fn_2_EC54(s32 port) {
    s32 t;
    s32 i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        return;
    }
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
        capSelectState.teamConfirmed[1] = FALSE;
        capSelectState.teamConfirmed[0] = FALSE;
    } else {
        capSelectState.teamConfirmed[port] = FALSE;
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            cursorPositions.roster.chemWCaptain[t][i] = 0;
        }
        if (cssWork.zMenuOpen[t] != 0) {
            cssWork.zMenuOpen[t] = FALSE;
        }
    }
    fn_2_EC34();
    cssWork.returnToCaptainSelect = TRUE;
    lbl_2_bss_100B4 = 1;
    menuControlVariables->currentState = 8;
}

// .text:0x0000EC34 size:0x20 mapped:0x8064DCC8
void fn_2_EC34(void) {
    if (cssWork.leavingScreen == 0) {
        cssWork.leavingScreen = 1;
    }
}

// .text:0x0000EAE0 size:0x154 mapped:0x8064DB74
void fn_2_EAE0(void) {
    s32 i;
    s32 port;
    s32 count = (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) + 1;

    for (i = 0; i < count; i++) {
        if (((u8 *)&g_MatchInfo)[i + 8] == 0) {
            continue;
        }

        if (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[menuCursors.grid[i]]] != FALSE) {
            cssSkipTakenIcons(&((s32 *)&menuCursors)[8 + i]);
        }

        // The second test compares a cursor with itself, so this loop never exits.
        do {
            port = Static_Stats_Tables.portsActiveInMatch[Static_Stats_Tables.playerNumberByPort[i]] == 0 ?
                       Static_Stats_Tables.playerNumberByPort[i] : Static_Stats_Tables.playerNumberByPort[0] == 0;
            fn_2_1D54(&((s32 *)&menuCursors)[8 + i], port, NUM_CHOOSABLE_CHARACTERS);
        } while (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[menuCursors.grid[i]]] != FALSE ||
                 menuCursors.grid[0] == menuCursors.grid[0]);
    }
}

// .text:0x0000DFAC size:0xB34 mapped:0x8064D040
void characterSelectAPress(s32 port) {
    s32 cap;
    s32 i;
    s32 g;
    s32 j;
    s32 c;
    s32 id;
    s8 cursor;
    char slot = 0;
    s8 group = -1;
    s8 used = 0;
    s8 freeCount = 0;
    BOOL locked;

    cursor = cssWork.lineupCursor[port];
    cap = fn_2_60D4(port);
    if (gameSetUpStep.currentCharacterSelectProcess[0] == CHAR_SELECT_PROCESS_CSS_EXIT) {
        return;
    }
    for (i = 0; i < 9; i++) {
        if (cursor == (s8)cursorPositions.roster.positionSwapMapping[port][i]) {
            slot = i;
            break;
        }
    }
    if (cssWork.onCharacterGrid[port] == 0) {
        if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
            teamReady1(port);
            cursorSndFx(0x100);
        } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
            locked = FALSE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && cssWork.challengeRosterLocked != 0) {
                locked = TRUE;
            }
            if (locked) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            fn_2_5184(port);
            cursorSndFx(0x100);
        } else if (cursorPositions.roster.rosterCharID[port][slot] == Static_Stats_Tables.captainSelectedID[port]) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        } else {
            locked = FALSE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && cssWork.challengeRosterLocked != 0) {
                locked = TRUE;
            }
            if (locked) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
            cssWork.onCharacterGrid[port] = TRUE;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID);
            cursorSndFx(0x100);
        }
        return;
    }
    if (Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[port]] != 0 || menuCursors.grid[port] == -1) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    locked = FALSE;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && cssWork.challengeRosterLocked != 0) {
        locked = TRUE;
    }
    if (locked) {
        return;
    }
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME && menuCursors.grid[port] != -1 &&
        menuCursors.grid[port] == menuCursors.grid[port ^ 1] && cssWork.onCharacterGrid[port ^ 1] != 0) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        if (cursorPositions.roster.rosterCharID[port][slot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[port][slot] != NUM_CHOOSABLE_CHARACTERS) {
            addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
            addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (cursorPositions.roster.rosterCharID[port][i] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[port][i] != NUM_CHOOSABLE_CHARACTERS && cursorPositions.roster.rosterCharID[port][i] != cap) {
                used++;
            }
        }
        for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
            if (Static_Stats_Tables.charOnCharacterGridSelected[c] == 0) {
                freeCount++;
            }
        }
        if (freeCount <= 8 - used && cursorPositions.roster.rosterCharID[port][slot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[port][slot] != NUM_CHOOSABLE_CHARACTERS) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (cursorPositions.roster.rosterCharID[port][slot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[port][slot] != NUM_CHOOSABLE_CHARACTERS) {
            if (addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], 2)) {
                for (g = 0; g < 9; g++) {
                    for (j = 0; j < 5; j++) {
                        if (cursorPositions.roster.rosterCharID[port][slot] == variantPairs[g][j]) {
                            group = g;
                            goto found;
                        }
                    }
                }
            found:
                if (group != -1) {
                    for (i = 0; i < 9; i++) {
                        for (j = 0; j < 5; j++) {
                            if (cursorPositions.roster.rosterCharID[port][i] == variantPairs[group][j] && i != slot && variantPairs[group][j] != CHAR_ID_NONE) {
                                goto done;
                            }
                        }
                    }
                    addOrRemoveCharacterToTeam(port, fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0), FALSE);
                    Static_Stats_Tables.charOnCharacterGridSelected[fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0)] = FALSE;
                }
            } else {
                addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
            }
        }
    }
done:
    id = menuCursors.grid[port];
    cursorPositions.roster.rosterCharID[port][slot] = id;
    cursorPositions.roster.rosterSpotFilledInd[port][slot] = TRUE;
    playPlayerSelectedSound(cursorPositions.roster.rosterCharID[port][slot]);
    teamLogoDetermination(port);
    fn_2_C698(slot, port);
    ((MenuMatchInfo *)&g_MatchInfo)->_0C[port] = slot;
    ((MenuMatchInfo *)&g_MatchInfo)->_0A[port] = 1;
    cursorPositions.roster.chemWCaptain[port][slot] = ((u8 *)&Static_Stats_Tables.characterStats[id / 9][id % 9].chemistry)[cap];
    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_SELECT_CHARACTER);
    if (cssWork.rosterComplete[port] != 0) {
        cssWork.onCharacterGrid[port] = FALSE;
    }
}

// .text:0x0000CE44 size:0x1168 mapped:0x8064BED8
void characterSelectBPress(s32 port) {
    s32 used = 0;
    int pad = port;
    s8 freeCount = 0;
    s32 cap;
    s32 i;
    s32 c;
    s32 t;
    s32 cursor;
    s8 slot;
    E(s8, CHAR_ID) id;

    if (cssChallengeLocked() & 1) {
        sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        return;
    }
    if (cssWork.onCharacterGrid[port] != 0) {
        cssWork.onCharacterGrid[port] = FALSE;
        updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_TOGGLE_GRID);
    } else {
        cap = Static_Stats_Tables.captainSelectedID[port];
        for (i = 0; i < 9; i++) {
            if (cursorPositions.roster.rosterCharID[port][i] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[port][i] != NUM_CHOOSABLE_CHARACTERS && cursorPositions.roster.rosterCharID[port][i] != cap) {
                used++;
            }
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
                if (Static_Stats_Tables.charOnCharacterGridSelected[c] == 0) {
                    freeCount++;
                }
            }
            if (freeCount <= 8 - used) {
                sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                return;
            }
        }
        cssWork.lineupCursorPrev[pad] = cssWork.lineupCursor[port];
        if (used == 0) {
            cssWork.rosterComplete[port] = FALSE;
            if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
                cssWork.lineupCursor[port] = 0;
                switch (port) {
                case 0:
                    if (cursorPositions.roster.rosterCharID[0][0] == Static_Stats_Tables.captainSelectedID[0]) {
                        cssWork.lineupCursor[0] = 1;
                    }
                    break;
                case 1:
                    if (cursorPositions.roster.rosterCharID[1][0] == Static_Stats_Tables.captainSelectedID[1]) {
                        cssWork.lineupCursor[1] = 1;
                    }
                    break;
                }
            }
        }
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
            if (cssWork.lineupCursor[port] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[port] != CSS_LINEUP_CURSOR_RANDOM && used != 0) {
                fn_2_4970(port, cap);
            } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
                cssWork.lineupCursorPrev[pad] = cssWork.lineupCursor[port];
                cssWork.lineupCursor[port]--;
                if (cap == cursorPositions.roster.rosterCharID[port][8]) {
                    cssWork.lineupCursor[port]--;
                }
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE);
            } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
                if (used == 0 && ((MenuMatchInfo *)&g_MatchInfo)->_0E != 0) {
                    capSelectState.teamConfirmed[1] = FALSE;
                    capSelectState.teamConfirmed[0] = FALSE;
                    ((MenuMatchInfo *)&g_MatchInfo)->_0E = 0;
                    gameSetUpStep.portCaptainSlot[1] = 0;
                    gameSetUpStep.portCaptainSlot[0] = 0;
                    cssWork.lineupCursor[1] = CSS_LINEUP_CURSOR_DONE;
                    cssWork.lineupCursor[0] = CSS_LINEUP_CURSOR_DONE;
                    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_UNREADY);
                } else if (used == 0 && ((MenuMatchInfo *)&g_MatchInfo)->_0E == 0) {
                    for (t = 0; t < 2; t++) {
                        if (gameSetUpStep.preventCursorMovement[t] != 0) {
                            return;
                        }
                    }
                    for (t = 0; t < 2; t++) {
                        for (i = 0; i < 9; i++) {
                            cursorPositions.roster.chemWCaptain[t][i] = 0;
                        }
                    }
                    fn_2_EC54(port);
                } else {
                    cssWork.lineupCursorPrev[pad] = cssWork.lineupCursor[port];
                    cssWork.lineupCursor[port] = 8;
                    if (cap == cursorPositions.roster.rosterCharID[port][8]) {
                        cssWork.lineupCursor[port]--;
                    }
                    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE);
                }
            } else if (cssWork.rosterComplete[0] != 0 && used == 0) {
                capSelectState.teamConfirmed[1] = FALSE;
                capSelectState.teamConfirmed[0] = FALSE;
                ((MenuMatchInfo *)&g_MatchInfo)->_0E = 0;
                gameSetUpStep.portCaptainSlot[1] = 0;
                gameSetUpStep.portCaptainSlot[0] = 0;
                cssWork.lineupCursor[1] = CSS_LINEUP_CURSOR_DONE;
                cssWork.lineupCursor[0] = CSS_LINEUP_CURSOR_DONE;
                updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_UNREADY);
            } else if (used == 0) {
                for (t = 0; t < 2; t++) {
                    if (gameSetUpStep.preventCursorMovement[t] != 0) {
                        return;
                    }
                }
                for (t = 0; t < 2; t++) {
                    for (i = 0; i < 9; i++) {
                        cursorPositions.roster.chemWCaptain[t][i] = 0;
                    }
                }
                fn_2_EC54(port);
            }
        } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
            if (cssWork.lineupCursor[port] != CSS_LINEUP_CURSOR_DONE && cssWork.lineupCursor[port] != CSS_LINEUP_CURSOR_RANDOM) {
                if (used == 0) {
                    for (t = 0; t < 2; t++) {
                        if (gameSetUpStep.preventCursorMovement[t] != 0) {
                            return;
                        }
                    }
                    cssWork.zMenuOpen[1] = FALSE;
                    cssWork.zMenuOpen[0] = FALSE;
                    cssWork.lineupCursor[1] = 0;
                    cssWork.lineupCursor[0] = 0;
                    cssWork.swapSourceSelected[1] = FALSE;
                    cssWork.swapSourceSelected[0] = FALSE;
                    fn_2_EC54(port);
                    return;
                }
                cursor = cssWork.lineupCursor[port];
                for (i = 0; i < 9; i++) {
                    if ((s8)cursorPositions.roster.positionSwapMapping[port][i] == cursor) {
                        slot = i;
                    }
                }
                cssWork.lineupCursor[port] = cursor;
                if (cursorPositions.roster.rosterCharID[port][slot] == cap) {
                    sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
                    return;
                }
                cssWork.lineupCursorPrev[pad] = cssWork.lineupCursor[port];
                cssWork.lineupCursor[port]--;
                if (cssWork.lineupCursor[port] < 0) {
                    cssWork.lineupCursor[port] = 8;
                }
                if (cursorPositions.roster.rosterCharID[port][cssWork.lineupCursor[port]] == cap) {
                    cssWork.lineupCursor[port]--;
                    if (cssWork.lineupCursor[port] < 0) {
                        cssWork.lineupCursor[port] = 8;
                    }
                }
                for (i = 0; i < 9; i++) {
                    if ((s8)cursorPositions.roster.positionSwapMapping[port][i] == cssWork.lineupCursorPrev[pad]) {
                        slot = i;
                    }
                }
                if (cursorPositions.roster.rosterCharID[port][slot] != CHAR_ID_NONE) {
                    fn_2_C698(slot, port);
                    addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                    addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                    id = cursorPositions.roster.rosterCharID[port][slot];
                    cursorPositions.roster.chemWCaptain[port][slot] = 0;
                    cursorPositions.roster.rosterCharID[port][slot] = CHAR_ID_NONE;
                    cssWork._3D[0] = 0;
                    Static_Stats_Tables.charOnCharacterGridSelected[id] = FALSE;
                    cursorPositions.roster.rosterSpotFilledInd[port][slot] = FALSE;
                    cssWork.rosterComplete[port] = FALSE;
                }
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER);
            } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE || cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
                if (capSelectState.teamConfirmed[port] != 0) {
                    capSelectState.teamConfirmed[port] = FALSE;
                    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_UNREADY);
                    cursorSndFx(0x200);
                    return;
                } else if (used != 0) {
                    cssWork.lineupCursorPrev[pad] = cssWork.lineupCursor[port];
                    cssWork.lineupCursor[port] = 8;
                    if (cap == cursorPositions.roster.rosterCharID[port][8]) {
                        cssWork.lineupCursor[port]--;
                    }
                    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_BACK_FROM_DONE);
                    cursorSndFx(0x200);
                    return;
                } else {
                    for (t = 0; t < 2; t++) {
                        if (gameSetUpStep.preventCursorMovement[t] != 0) {
                            return;
                        }
                    }
                    for (t = 0; t < 2; t++) {
                        for (i = 0; i < 9; i++) {
                            cursorPositions.roster.chemWCaptain[t][i] = 0;
                        }
                    }
                    cssWork.zMenuOpen[1] = FALSE;
                    cssWork.zMenuOpen[0] = FALSE;
                    cssWork.lineupCursor[1] = 0;
                    cssWork.lineupCursor[0] = 0;
                    cssWork.swapSourceSelected[1] = FALSE;
                    cssWork.swapSourceSelected[0] = FALSE;
                    for (t = 0; t < 2; t++) {
                        for (i = 1; i < 9; i++) {
                            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[t][i]] = FALSE;
                            addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[t], cursorPositions.roster.rosterCharID[t][i], FALSE);
                            addRemoveCharVariantRelated(t, cursorPositions.roster.rosterCharID[t][i], FALSE);
                            cursorPositions.roster.rosterCharID[t][i] = CHAR_ID_NONE;
                            cursorPositions.roster.rosterSpotFilledInd[t][i] = FALSE;
                            cursorPositions.roster.chemWCaptain[t][i] = 0;
                        }
                        cssWork.rosterComplete[t] = FALSE;
                        if (cssWork.lineupCursor[t] == CSS_LINEUP_CURSOR_DONE) {
                            cssWork.lineupCursor[t] = 0;
                            switch (t) {
                            case 0:
                                if (cursorPositions.roster.rosterCharID[0][0] == Static_Stats_Tables.captainSelectedID[0]) {
                                    cssWork.lineupCursor[0] = 1;
                                }
                                break;
                            case 1:
                                if (cursorPositions.roster.rosterCharID[1][0] == Static_Stats_Tables.captainSelectedID[1]) {
                                    cssWork.lineupCursor[1] = 11;
                                }
                                break;
                            }
                        }
                        cssWork._3D[t] = 0;
                    }
                    fn_2_EC54(port);
                }
            }
        }
    }
    cursorSndFx(0x200);
}

// .text:0x0000CCE0 size:0x164 mapped:0x8064BD74
void fn_2_CCE0(u8 port) {
    s32 i;

    if (cssWork.rosterComplete[port] == 0) {
        for (i = 0; i < 9; i++) {
            if (cursorPositions.roster.rosterCharID[port][i] == CHAR_ID_NONE || cursorPositions.roster.rosterCharID[port][i] == NUM_CHOOSABLE_CHARACTERS) {
                break;
            }
        }
        if (i == 9) {
            cssWork.rosterComplete[port] = TRUE;
            cssWork.lineupCursorPrev[port] = cssWork.lineupCursor[port];
            cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
            cssWork.onCharacterGrid[port] = FALSE;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_ROSTER_COMPLETE);
            cssLoadingRelated_1(1, -1, -1, -1, -1, 0);
        } else {
            cssWork.lineupCursorPrev[port] = cssWork.lineupCursor[port];
            cssWork.lineupCursor[port] = (s8)cursorPositions.roster.positionSwapMapping[port][i];
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
        }
    }
}

// .text:0x0000CCBC size:0x24 mapped:0x8064BD50
void fn_2_CCBC(void) {
    cssLoadingScreenRelated();
    cssResetRosterStruct();
}

// .text:0x0000CA60 size:0x25C mapped:0x8064BAF4
void fn_2_CA60(u8 slot, u8 team) {
    if (cursorPositions.roster.rosterCharID[team][slot] != CHAR_ID_NONE && cursorPositions.roster.rosterCharID[team][slot] != NUM_CHOOSABLE_CHARACTERS) {
        inMemRoster[team][slot].stats.CharID = cursorPositions.roster.rosterCharID[team][slot];
        lineUpInfoStruct[team][slot].rosterSlot = lineUpInfoStruct[team][slot].battingOrder = slot;
    } else {
        fn_2_A1A0(slot, team);
    }

    fn_2_C698(slot, team);
}

// .text:0x0000C7DC size:0x284 mapped:0x8064B870
void fn_2_C7DC(u8 slot, u8 team) {
    s32 pick;
    s32 j;

retry:
    if (slot == 0) {
        setLineupSlot(slot, team);
        inMemRoster[team][slot].stats.CharID = Static_Stats_Tables.captainSelectedID[team];
        return;
    }

    do {
        pick = stadiumRandomizer(0, CHAR_ID_MAX);
    } while (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[pick]] != FALSE);

    for (j = 0; j < slot; j++) {
        if (inMemRoster[0][j].stats.CharID == pick) {
            goto retry;
        }
        if (inMemRoster[1][j].stats.CharID == pick) {
            goto retry;
        }
    }

    setLineupSlot(slot, team);
    inMemRoster[team][slot].stats.CharID = pick;

    fn_2_C698(slot, team);
}

// .text:0x0000C698 size:0x144 mapped:0x8064B72C
void fn_2_C698(u8 idx, u8 port) {
    E(s32, CHAR_ID) charID;
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        charID = cursorPositions.roster.rosterCharID[port][idx];
        Static_Stats_Tables.charOnCharacterGridSelected[charID] = TRUE;
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && port != 0) {
            if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                addOrRemoveCharacterToTeam(1, charID, TRUE);
            } else {
                addOrRemoveCharacterToTeam(0, charID, TRUE);
            }
        } else {
            s8 player = Static_Stats_Tables.playerNumberByPort[port];
            addOrRemoveCharacterToTeam(player, charID, TRUE);
        }
        addRemoveCharVariantRelated(port, charID, TRUE);
    } else {
        charID = cursorPositions.roster.rosterCharID[0][idx];
        addOrRemoveCharacterToTeam(0, charID, TRUE);
        Static_Stats_Tables.charOnCharacterGridSelected[charID] = TRUE;
        addRemoveCharVariantRelated(port, charID, TRUE);
    }
}

// .text:0x0000C484 size:0x214 mapped:0x8064B518
void fn_2_C484(u8 team, s16 charID) {
    s32 c;

    for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
        if (c == charID) {
            Static_Stats_Tables.charOnCharacterGridSelected[c] = FALSE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                if (fn_2_C324(c) == CHAR_ID_NONE) {
                    addOrRemoveCharacterToTeam(team, c, FALSE);
                }
            } else {
                addOrRemoveCharacterToTeam(team, c, FALSE);
                addRemoveCharVariantRelated(team, c, FALSE);
            }
            return;
        }
    }
}

// .text:0x0000C324 size:0x160 mapped:0x8064B3B8
s8 fn_2_C324(s32 id) {
    s32 found = -1;
    s32 i, j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (id == variantPairs[i][j]) {
                found = i;
                goto done;
            }
        }
    }

done:
    if (found == -1) {
        return (s8)found;
    }

    {
        u8 *entry = (u8 *)inMemRoster;

        for (i = 0; i < 9; i++) {
            s16 charID = *(s16 *)(entry + 0x24);
            for (j = 0; j < 5; j++) {
                if (charID == variantPairs[found][j] && charID != id) {
                    return found;
                }
            }
            entry += 0xA0;
        }
    }

    return -1;
}

// .text:0x0000BF90 size:0x394 mapped:0x8064B024
void challengeSetRoster(void) {
    s32 i;
    s32 j;
    s32 grp = -1;

    memset(Static_Stats_Tables.charOnCharacterGridSelected, 0, sizeof(Static_Stats_Tables.charOnCharacterGridSelected));
    for (j = 0; j < 12; j++) {
        if (captainIDOrderedOnCapSS[j] == (s8)g_Challenge.opponentCaptainCharID) {
            Static_Stats_Tables._470B[1] = j;
            grp = Static_Stats_Tables._470B[1];
        }
    }
    cssWork.presetLineup[1] = 0;
    cssWork.presetLineup[0] = 0;
    for (i = 0; i < 9; i++) {
        cursorPositions.roster.rosterCharID[1][i] = ((u8 (*)[4][0x12])Static_Stats_Tables.challengeRosters)[grp][cssWork.presetLineup[1]][i];
    }
    for (i = 0; i < 9; i++) {
        fn_2_CA60(i, 1);
    }
}

// .text:0x0000B920 size:0x670 mapped:0x8064A9B4
void fn_2_B920(void) {
    s32 i;
    s32 r;
    s32 t;
    s8 mode;
    s32 grp[2];

    grp[0] = grp[1] = 0;
    memset(Static_Stats_Tables.charOnCharacterGridSelected, 0, sizeof(Static_Stats_Tables.charOnCharacterGridSelected));
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        for (i = 0; i < 12; i++) {
            if (captainIDOrderedOnCapSS[i] == Static_Stats_Tables.captainSelectedID[0]) {
                grp[0] = Static_Stats_Tables._470B[0] = i;
            } else if (captainIDOrderedOnCapSS[i] == Static_Stats_Tables.captainSelectedID[1]) {
                grp[1] = Static_Stats_Tables._470B[1] = i;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            if (captainIDOrderedOnCapSS[i] == g_Challenge.captainCharID) {
                Static_Stats_Tables._470B[0] = i;
            } else if (captainIDOrderedOnCapSS[i] == (s8)g_Challenge.opponentCaptainCharID) {
                Static_Stats_Tables._470B[1] = i;
            }
        }
    }
    fn_2_A288();
    if (lbl_2_bss_3E0[0] != -1) {
        do {
            r = stadiumRandomizer(1, 2);
        } while (lbl_2_bss_3E0[r] == 0);
        mode = r;
    } else {
        mode = -1;
    }
    if (mode != -1) {
        switch (mode) {
        case 0:
            cssWork.presetLineup[0] = 1;
            break;
        case 1:
            cssWork.presetLineup[0] = 2;
            break;
        }
    } else {
        cssWork.presetLineup[0] = 3;
    }
    cssWork.presetLineup[1] = 3;
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            cursorPositions.roster.rosterCharID[t][i] = ((u8 (*)[4][0x12])Static_Stats_Tables.challengeRosters)[grp[t]][cssWork.presetLineup[t]][i];
        }
    }
    cssSortCaptainChemistryOrder(0);
    Static_Stats_Tables.charOnCharacterGridSelected[Static_Stats_Tables.captainSelectedID[1]] = TRUE;
    for (i = 0; i < 9; i++) {
        fn_2_CA60(i, 0);
    }
    lineUpInfoStruct[1][0].fieldingPosition = 0;
    ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][0].fieldingPosition = 0;
    cursorPositions.roster.rosterCharID[1][0] = Static_Stats_Tables.captainSelectedID[1];
    cursorPositions.roster.rosterSpotFilledInd[1][0] = TRUE;
    for (i = 1; i < 9; i++) {
        lineUpInfoStruct[1][i].fieldingPosition = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].fieldingPosition = i;
        cursorPositions.roster.rosterCharID[1][i] = NUM_CHOOSABLE_CHARACTERS;
        cursorPositions.roster.rosterSpotFilledInd[1][i] = FALSE;
    }
}

// .text:0x0000B66C size:0x2B4 mapped:0x8064A700
void fn_2_B66C(void) {
    s32 i;
    s8 result;

    fn_2_A6E0();

    if ((s8)lbl_2_bss_3E0[0] != -1) {
        s32 r;
        do {
            r = stadiumRandomizer(1, 2);
        } while ((s8)lbl_2_bss_3E0[r] == 0);
        result = (s8)r;
    } else {
        result = -1;
    }

    if (result != -1) {
        switch (result) {
        case 0:
            cssWork.presetLineup[1] = 1;
            break;
        case 1:
            cssWork.presetLineup[1] = 2;
            break;
        }
    } else {
        cssWork.presetLineup[1] = 3;
    }

    cssSortCaptainChemistryOrder(1);

    for (i = 0; i < 9; i++) {
        fn_2_CA60(i, 1);
    }
}

// .text:0x0000B508 size:0x164 mapped:0x8064A59C
void fn_2_B508(void) {
    s32 i, j;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        for (j = 1; j < 9; j++) {
            E(s8, CHAR_ID) id = cursorPositions.roster.rosterCharID[1][j];
            if (id == i) {
                Static_Stats_Tables.charOnCharacterGridSelected[i] = FALSE;
                {
                    s8 player = Static_Stats_Tables.playerNumberByPort[1];
                    addOrRemoveCharacterToTeam(player, i, FALSE);
                }
                addRemoveCharVariantRelated(1, i, FALSE);
            }
        }
    }

    ((u8 *)lineUpInfoStruct)[0x2A] = 1;
    lbl_80353B98[0x2A] = 1;
    cursorPositions.roster.rosterCharID[1][1] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][1] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x2E] = 2;
    lbl_80353B98[0x2E] = 2;
    cursorPositions.roster.rosterCharID[1][2] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][2] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x32] = 3;
    lbl_80353B98[0x32] = 3;
    cursorPositions.roster.rosterCharID[1][3] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][3] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x36] = 4;
    lbl_80353B98[0x36] = 4;
    cursorPositions.roster.rosterCharID[1][4] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][4] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x3A] = 5;
    lbl_80353B98[0x3A] = 5;
    cursorPositions.roster.rosterCharID[1][5] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][5] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x3E] = 6;
    lbl_80353B98[0x3E] = 6;
    cursorPositions.roster.rosterCharID[1][6] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][6] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x42] = 7;
    lbl_80353B98[0x42] = 7;
    cursorPositions.roster.rosterCharID[1][7] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][7] = FALSE;

    ((u8 *)lineUpInfoStruct)[0x46] = 8;
    lbl_80353B98[0x46] = 8;
    cursorPositions.roster.rosterCharID[1][8] = NUM_CHOOSABLE_CHARACTERS;
    cursorPositions.roster.rosterSpotFilledInd[1][8] = FALSE;
}

// .text:0x0000B324 size:0x1E4 mapped:0x8064A3B8
void fn_2_B324(void) {
    s32 i;
    int a = Static_Stats_Tables.captainSelectedID[0];
    int b = Static_Stats_Tables.captainSelectedID[1];

    for (i = 0; i < 9; i++) {
        lineUpInfoStruct[1][i].rosterSlot = i;
        lineUpInfoStruct[0][i].rosterSlot = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].rosterSlot = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].rosterSlot = i;
        lineUpInfoStruct[1][i].battingOrder = i;
        lineUpInfoStruct[0][i].battingOrder = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].battingOrder = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].battingOrder = i;
        lineUpInfoStruct[1][i].fieldingPosition = i;
        lineUpInfoStruct[0][i].fieldingPosition = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].fieldingPosition = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].fieldingPosition = i;
        lineUpInfoStruct[1][i].inLineup = 1;
        lineUpInfoStruct[0][i].inLineup = 1;
        inMemRoster[0][i].stats.CharID = a + i;
        inMemRoster[1][i].stats.CharID = b + i;
    }
    for (; i < 9; i++) {
        lineUpInfoStruct[1][i].rosterSlot = i;
        lineUpInfoStruct[0][i].rosterSlot = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].rosterSlot = i;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].rosterSlot = i;
        lineUpInfoStruct[1][i].battingOrder = -1;
        lineUpInfoStruct[0][i].battingOrder = -1;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].battingOrder = -1;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].battingOrder = -1;
        lineUpInfoStruct[1][i].fieldingPosition = -1;
        lineUpInfoStruct[0][i].fieldingPosition = -1;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[1][i].fieldingPosition = -1;
        ((LineUpInfo (*)[PLAYERS_PER_TEAM])lbl_80353B98)[0][i].fieldingPosition = -1;
        lineUpInfoStruct[1][i].inLineup = -1;
        lineUpInfoStruct[0][i].inLineup = -1;
        inMemRoster[0][i].stats.CharID = 0;
        inMemRoster[1][i].stats.CharID = 0;
    }
}

// .text:0x0000AEE8 size:0x43C mapped:0x80649F7C
void fn_2_AEE8(void) {
    u8 order[2][NUM_CHOOSABLE_CHARACTERS];
    u8 value[NUM_CHOOSABLE_CHARACTERS];
    s32 t;
    s32 i;
    s32 j;
    int cap;
    int row;
    u8 max;
    u8 tmpOrder;
    u8 tmpValue;
    int col;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            order[t][i] = i;
        }
    }
    for (t = 0; t < 2; t++) {
        cap = Static_Stats_Tables.captainSelectedID[t];
        row = cap / 9;
        col = cap % 9;
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            value[i] = ((MenuCharacter (*)[PLAYERS_PER_TEAM])Static_Stats_Tables.characterStats)[row][col].chemistry[i];
        }
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            max = value[i];
            for (j = i + 1; j < NUM_CHOOSABLE_CHARACTERS; j++) {
                if (max < value[j]) {
                    tmpValue = value[i];
                    max = value[j];
                    tmpOrder = order[t][i];
                    value[i] = value[j];
                    order[t][i] = order[t][j];
                    value[j] = tmpValue;
                    order[t][j] = tmpOrder;
                }
            }
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            Static_Stats_Tables.captainChemistryOrder[t][i] = order[t][i];
        }
    }
}

// .text:0x0000ABC0 size:0x328 mapped:0x80649C54
// Sorts every CHAR_ID by chemistry with the team's captain (highest first) into
// captainChemistryOrder[port]; 0x3B is the chemistry table inside CharacterStats.
void cssSortCaptainChemistryOrder(u8 port) {
    u8 order[NUM_CHOOSABLE_CHARACTERS];
    u8 vals[NUM_CHOOSABLE_CHARACTERS];
    s32 i;
    s32 j;
    u8 best;
    u8 t2;
    u8 t;
    s32 captain;
    s32 row;
    s32 col;

    captain = Static_Stats_Tables.captainSelectedID[(u8)port];
    col = captain % 9;
    row = captain / 9;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        vals[i] = ((u8 *)&Static_Stats_Tables.characterStats[row][col])[i + 0x3B];
        order[i] = i;
    }

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        best = vals[i];
        for (j = i + 1; j < NUM_CHOOSABLE_CHARACTERS; j++) {
            if (best < vals[j]) {
                best = vals[j];
                t = vals[i];
                t2 = order[i];
                vals[i] = vals[j];
                order[i] = order[j];
                vals[j] = t;
                order[j] = t2;
            }
        }
    }

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        Static_Stats_Tables.captainChemistryOrder[(u8)port][i] = order[i];
    }
}

// .text:0x0000A6E0 size:0x4E0 mapped:0x80649774
void fn_2_A6E0(void) {
    s32 k;
    u8 count = 0;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        return;
    }
    if (capSelectState.teamConfirmed[0] != 0 && g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        lbl_2_bss_3E0[1] = fn_2_A50C() == 0;
        lbl_2_bss_3E0[2] = fn_2_A50C() == 0;
        if (lbl_2_bss_3E0[1] == 0 && lbl_2_bss_3E0[2] == 0) {
            lbl_2_bss_3E0[0] = -1;
        }
        return;
    }
    for (k = 1; k < 3; k++) {
        if (fn_2_A62C() == 0) {
            lbl_2_bss_3E0[k - 1] = 1;
        } else {
            lbl_2_bss_3E0[k - 1] = 0;
        }
        if (fn_2_A62C() == 0) {
            lbl_2_bss_3E0[k + 1] = 1;
        } else {
            lbl_2_bss_3E0[k + 1] = 0;
        }
    }
    for (k = 0; k < 4; k++) {
        if (lbl_2_bss_3E0[k] == 0) {
            count++;
        }
    }
    if (count == 4) {
        lbl_2_bss_3E0[0] = -1;
    }
}

// .text:0x0000A62C size:0xB4 mapped:0x806496C0
s32 fn_2_A62C(void) {
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < 9; i++) {
        id = cursorPositions.roster.rosterCharID[0][i];
        for (j = 0; j < 9; j++) {
            if (id == cursorPositions.roster.rosterCharID[1][j] && id != 0xFF) {
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x0000A50C size:0x120 mapped:0x806495A0
s32 fn_2_A50C(void) {
    s32 i;
    s32 j;
    int id;

    for (i = 0; i < 9; i++) {
        id = cursorPositions.roster.rosterCharID[0][i];
        for (j = 0; j < 9; j++) {
            if (id == cursorPositions.roster.rosterCharID[1][j]) {
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x0000A288 size:0x284 mapped:0x8064931C
void fn_2_A288(void) {
    s32 i;
    s32 m;
    s32 found;
    u8 count = 0;
    s32 target;

    for (i = 0; i < 12; i++) {
        u8 c = captainIDOrderedOnCapSS[i];
        if (c == Static_Stats_Tables.captainSelectedID[0]) {
            Static_Stats_Tables._470B[0] = i;
            found = (u8)i;
        } else if (c == Static_Stats_Tables.captainSelectedID[1]) {
            Static_Stats_Tables._470B[1] = i;
        }
    }

    target = Static_Stats_Tables.captainSelectedID[1];
    for (m = 1; m < 3; m++) {
        s32 j;

        for (j = 1; j < 9; j++) {
            s32 x = Static_Stats_Tables.challengeRosters[found].charID[m * 0x12 + j];
            if (x == target && x != (u8)CHAR_ID_NONE) {
                lbl_2_bss_3E0[m - 1] = -1;
            }
        }
        if ((s8)lbl_2_bss_3E0[m - 1] != -1) {
            lbl_2_bss_3E0[m - 1] = 1;
        } else {
            lbl_2_bss_3E0[m - 1] = 0;
        }
    }

    for (m = 1; m < 3; m++) {
        if ((s8)lbl_2_bss_3E0[m] == 0) {
            count++;
        }
    }
    if (count == 2) {
        lbl_2_bss_3E0[0] = -1;
    }
}

// .text:0x0000A1A0 size:0xE8 mapped:0x80649234
// Fills an empty roster slot. The only candidate ever tried is CHAR_ID_MARIO,
// so if he is already taken, or already sits in an earlier slot of either
// roster, this never returns.
void fn_2_A1A0(u8 slot, u8 team) {
    s32 j;
    s32 k;
    s32 id;

retry:
    while (Static_Stats_Tables.charOnCharacterGridSelected[CHAR_ID_MARIO] != FALSE) {
    }
    for (j = 0; j < slot; j++) {
        for (k = 0; k < 2; k++) {
            if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && capSelectState.teamConfirmed[0] != 0) {
                id = cursorPositions.roster.rosterCharID[k][j];
            } else {
                id = cursorPositions.roster.rosterCharID[team][j];
            }
            if (id == CHAR_ID_MARIO) {
                goto retry;
            }
        }
    }
    cursorPositions.roster.rosterCharID[team][slot] = CHAR_ID_MARIO;
}

// .text:0x0000A040 size:0x160 mapped:0x806490D4
void fn_2_A040(s32 group, s32 slot, u8 team, u8 idx) {
    s32 i;
    s32 j;

    if (variantPairs[group][slot] != CHAR_ID_NONE && slot < 4) {
        slot++;
        if (slot == 5 || variantPairs[group][slot] == CHAR_ID_NONE) {
            slot = 0;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 9; j++) {
                if (cursorPositions.roster.rosterCharID[i][j] == variantPairs[group][slot]) {
                    return;
                }
            }
        }
        cursorPositions.roster.rosterCharID[team][idx] = variantPairs[group][slot];
    } else {
        cursorPositions.roster.rosterCharID[team][idx] = variantPairs[group][0];
    }
}

// .text:0x00009F70 size:0xD0 mapped:0x80649004
s32 fn_2_9F70(s8 port) {
    s32 ret = port;
    s32 i;
    s32 j;
    u8 other = cssWork._2F[port ^ 1];
    s8 team = cssWork._2F[port];

    switch (cssWork.presetLineup[team]) {
    case 1:
        ret = 2;
        break;
    case 2:
        ret = 1;
        break;
    case 3:
        ret = 1;
        break;
    }
retry:
    for (i = 0; i < 9; i++) {
        u8 id = inMemRoster[(s8)other][i].stats.CharID;
        for (j = 0; j < 9; j++) {
            if (id == CHAR_ID_MARIO) {
                if (ret == 1 || ret == 2) {
                    return 3;
                }
                ret = 2;
                goto retry;
            }
        }
    }
    return ret;
}

// .text:0x00009ACC size:0x4A4 mapped:0x80648B60
void fn_2_9ACC(u16 team) {
    s32 i;
    s32 t;
    CharacterStats *dst;
    CharacterStats *src;

    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
        for (i = 0; i < 9; i++) {
            if (capSelectState._30[team] != 0) {
                src = &lbl_2_bss_E8CC[team][i];
                dst = &inMemRoster[team][i];
                copyCharacterStats(dst, src);
                inMemRoster[team][i].stats.CharID = Static_Stats_Tables.captainSelectedID[team];
                lineUpInfoStruct[team][i].rosterSlot = lbl_2_bss_DCE8[team][i].rosterSlot;
                lineUpInfoStruct[team][i].battingOrder = lbl_2_bss_DCE8[team][i].battingOrder;
                lineUpInfoStruct[team][i].fieldingPosition = lbl_2_bss_DCE8[team][i].fieldingPosition;
                lineUpInfoStruct[team][i].inLineup = lbl_2_bss_DCE8[team][i].inLineup;
            }
        }
    } else {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                if (capSelectState._30[t] != 0) {
                    src = &lbl_2_bss_E8CC[t][i];
                    dst = &inMemRoster[t][i];
                    copyCharacterStats(dst, src);
                    inMemRoster[t][i].stats.CharID = Static_Stats_Tables.captainSelectedID[t];
                    lineUpInfoStruct[t][i].rosterSlot = lbl_2_bss_DCE8[t][i].rosterSlot;
                    lineUpInfoStruct[t][i].battingOrder = lbl_2_bss_DCE8[t][i].battingOrder;
                    lineUpInfoStruct[t][i].fieldingPosition = lbl_2_bss_DCE8[t][i].fieldingPosition;
                    lineUpInfoStruct[t][i].inLineup = lbl_2_bss_DCE8[t][i].inLineup;
                }
            }
        }
    }
}

// .text:0x000095D8 size:0x4F4 mapped:0x8064866C
void fn_2_95D8(void) {
    s32 team;
    s32 j;
    s32 k;
    s32 lim;
    s32 base;
    s32 sel;
    u32 status[2];
    s8 picks[TEAMS_PER_GAME][PLAYERS_PER_TEAM];
    s8 taken[0x36];
    s32 r;
    u8 mode;
    s32 counter;
    s32 i;
    u16 state;

    if (menuControlVariables->currentState < 4) {
        for (team = 0; team < 2; team++) {
            if (team == 0) {
                lim = cssWork.lineupCursor[team];
            } else {
                lim = cssWork.lineupCursor[team] - 10;
            }
            if (team == 0) {
                status[team] = 0xFF0F;
            } else {
                status[team] = 0xF00F;
            }

            for (j = 0; j < 9; j++) {
                for (k = 0; k < 9; k++) {
                    if (j == (s8)((u8 *)lineUpInfoStruct)[team * 0x24 + k * 4 + 1]) {
                        break;
                    }
                }

                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    base = Static_Stats_Tables.captainSelectedID[team];
                } else if (team == 0) {
                    base = Static_Stats_Tables.captainSelectedID[team];
                } else {
                    base = (s8)g_Challenge.opponentCaptainCharID;
                }

                if (cursorPositions.roster.rosterCharID[team][j] == base) {
                    status[team] = 0x88FF;
                } else if (j == lim) {
                    status[team] = 0xFF0F;
                } else {
                    status[team] = 0xFFFF;
                }
            }
        }

        counter = 5;

        for (i = 0; i < 9; i++) {
            picks[0][i] = -1;
        }
        for (i = 0; i < 9; i++) {
            picks[1][i] = -1;
        }
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            taken[i] = -1;
        }

        mode = g_d_GameSettings.p2_CPU_match_code;

        for (r = 0; r < NUM_CHOOSABLE_CHARACTERS; r++) {
            if (r == ((s32 *)&menuCursors)[8]) {
                status[0] = 0xFFF;
            } else if (r == ((s32 *)&menuCursors)[9]) {
                status[1] = 0xF0FF;
            } else {
                status[0] = 0xFFFF;
                status[1] = 0xFFFF;
            }

            for (team = 0; team < 2; team++) {
                for (j = 0; j < 9; j++) {
                    sel = cursorPositions.roster.rosterCharID[team][j];
                    if (r == sel && team == 0 && status[0] != 0xFFF) {
                        taken[r] = r;
                        status[0] = 0x88F;
                        picks[team][j] = r;
                    } else if (r == sel && team != 0 && status[0] != 0xFFF) {
                        taken[r] = r;
                        status[0] = 0x808F;
                        picks[team][j] = r;
                    }
                }
            }

            if (Static_Stats_Tables.charOnCharacterGridSelected[r] != FALSE && taken[r] == -1) {
                status[0] = 0x888F;
            }

            if (mode != P2_CPU_CODE_2_PLAYER_GAME || r != ((s32 *)&menuCursors)[9]) {
                counter++;
            }
            if (counter == 0x1a) {
                counter = 6;
            }
        }
    }

    state = menuControlVariables->currentState;
    if (state < 2 || state >= 4) {
        if (state == 9 || state == 0x13 || state == 4) {
        }
    }
}

// .text:0x00008CF8 size:0x8E0 mapped:0x80647D8C
void fn_2_8CF8(u16 team) {
    CharacterStats *dst;
    CharacterStats *src;
    s32 t;
    s32 i;

    if (capSelectState._30[team] != 0) {
        if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_2_PLAYER_GAME) {
            for (t = 0; t < 2; t++) {
                for (i = 0; i < 9; i++) {
                    src = &inMemRoster[t][i];
                    dst = &lbl_2_bss_E8CC[t][i];
                    copyCharacterStats(dst, src);
                    lbl_2_bss_DCE8[t][i].rosterSlot = lineUpInfoStruct[t][i].rosterSlot;
                    lbl_2_bss_DCE8[t][i].battingOrder = lineUpInfoStruct[t][i].battingOrder;
                    lbl_2_bss_DCE8[t][i].fieldingPosition = lineUpInfoStruct[t][i].fieldingPosition;
                    lbl_2_bss_DCE8[t][i].inLineup = lineUpInfoStruct[t][i].inLineup;
                    lbl_2_bss_3E4[t][i] = inMemRoster[t][i].stats.CharID;
                }
            }
        } else {
            for (i = 0; i < 9; i++) {
                src = &inMemRoster[team][i];
                dst = &lbl_2_bss_E8CC[team][i];
                copyCharacterStats(dst, src);
                lbl_2_bss_DCE8[team][i].rosterSlot = lineUpInfoStruct[team][i].rosterSlot;
                lbl_2_bss_DCE8[team][i].battingOrder = lineUpInfoStruct[team][i].battingOrder;
                lbl_2_bss_DCE8[team][i].fieldingPosition = lineUpInfoStruct[team][i].fieldingPosition;
                lbl_2_bss_DCE8[team][i].inLineup = lineUpInfoStruct[team][i].inLineup;
                lbl_2_bss_3E4[team][i] = inMemRoster[team][i].stats.CharID;
            }
        }
        fn_2_9ACC(team);
    } else if (g_d_GameSettings.p2_CPU_match_code != P2_CPU_CODE_2_PLAYER_GAME) {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                src = &lbl_2_bss_E8CC[t][i];
                dst = &inMemRoster[t][i];
                copyCharacterStats(dst, src);
                lineUpInfoStruct[t][i].rosterSlot = lbl_2_bss_DCE8[t][i].rosterSlot;
                lineUpInfoStruct[t][i].battingOrder = lbl_2_bss_DCE8[t][i].battingOrder;
                lineUpInfoStruct[t][i].fieldingPosition = lbl_2_bss_DCE8[t][i].fieldingPosition;
                lineUpInfoStruct[t][i].inLineup = lbl_2_bss_DCE8[t][i].inLineup;
                inMemRoster[t][i].stats.CharID = lbl_2_bss_3E4[t][i];
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            src = &lbl_2_bss_E8CC[team][i];
            dst = &inMemRoster[team][i];
            copyCharacterStats(dst, src);
            lineUpInfoStruct[team][i].rosterSlot = lbl_2_bss_DCE8[team][i].rosterSlot;
            lineUpInfoStruct[team][i].battingOrder = lbl_2_bss_DCE8[team][i].battingOrder;
            lineUpInfoStruct[team][i].fieldingPosition = lbl_2_bss_DCE8[team][i].fieldingPosition;
            lineUpInfoStruct[team][i].inLineup = lbl_2_bss_DCE8[team][i].inLineup;
            inMemRoster[team][i].stats.CharID = lbl_2_bss_3E4[team][i];
        }
    }
}

// .text:0x00008940 size:0x3B8 mapped:0x806479D4
void copyInfoToInMemRoster(void) {
    CharacterStats *dst;
    CharacterStats *src;
    s32 t;
    s32 i;
    E(s8, CHAR_ID) id;
    u16 value;

    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            id = cursorPositions.roster.rosterCharID[t][i];
            src = &Static_Stats_Tables.characterStats[id / 9][id % 9];
            dst = &inMemRoster[t][i];
            copyCharacterStats(dst, src);
            lineUpInfoStruct[t][i].fieldingPosition = cursorPositions.roster.positionSwapMapping[t][i];
            if (t == 0 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                value = lbl_2_bss_3A8[g_Challenge.savedLineup[i].charID];
                dst->stats.FieldingArm = value / 2;
                dst->stats.BattingStance = value % 2;
            }
        }
    }
    for (t = 0; t < 2; t++) {
        for (i = 0; i < 9; i++) {
            ((MenuMatchInfo *)&g_MatchInfo)->rosterCharID[t][i] = cursorPositions.roster.rosterCharID[t][i];
        }
    }
    fn_80066EAC(0);
    fn_80066EAC(1);
}

// .text:0x0000893C size:0x4 mapped:0x806479D0
void fn_2_893C(void) {
    return;
}

// .text:0x000087A8 size:0x194 mapped:0x8064783C
void fn_2_87A8(void) {
    s32 v = *(s32 *)&((u8 *)&menuCursors)[0x4C];
    s32 port;

    if (gameSetUpStep.preventCursorMovement[0] != 0 || gameSetUpStep.preventCursorMovement[1] != 0) {
        return;
    }

    port = (s8)Static_Stats_Tables.playerNumberByPort[0];
    if (g_PadInput[port].rep & PAD_BUTTON_UP) {
        *(s32 *)&((u8 *)&menuCursors)[0x4C] = v - 1;
        if (*(s32 *)&((u8 *)&menuCursors)[0x4C] < 0) {
            *(s32 *)&((u8 *)&menuCursors)[0x4C] = 3;
        }
        if (v != *(s32 *)&((u8 *)&menuCursors)[0x4C]) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE);
        }
        cursorSndFx(PAD_BUTTON_UP);
    } else if (g_PadInput[port].rep & PAD_BUTTON_DOWN) {
        *(s32 *)&((u8 *)&menuCursors)[0x4C] = v + 1;
        if (*(s32 *)&((u8 *)&menuCursors)[0x4C] == 4) {
            *(s32 *)&((u8 *)&menuCursors)[0x4C] = 0;
        }
        if (v != *(s32 *)&((u8 *)&menuCursors)[0x4C]) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CURSOR_MOVE);
        }
        cursorSndFx(PAD_BUTTON_DOWN);
    } else if (g_PadInput[port].trg & PAD_BUTTON_B) {
        cssWork.cpuDifficultyStep = 2;
        cssWork.cpuDifficultyMenuOpened = 0;
        cssWork.cpuDifficultyCancelled = 1;
        ((u8 *)&g_MatchInfo)[0xE] = 1;
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CANCEL);
        cursorSndFx(PAD_BUTTON_B);
    } else if (g_PadInput[port].trg & PAD_BUTTON_A) {
        ((u8 *)&inningSetting)[3] = lbl_803CB8D0[v];
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CPU_DIFFICULTY_CONFIRM);
        cssWork.cpuDifficultyStep = 2;
        cssWork.cpuDifficultyMenuOpened = 0;
        cssWork.cpuDifficultyCancelled = 0;
        cursorSndFx(PAD_BUTTON_A);
    }
}

// .text:0x00008794 size:0x14 mapped:0x80647828
s32 fn_2_8794(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        arg1 += 10;
    }
    return arg1;
}

// .text:0x00008780 size:0x14 mapped:0x80647814
s32 fn_2_8780(s32 arg0) {
    if (arg0 != 0) {
        return 0x13;
    }
    return 9;
}

// .text:0x000086EC size:0x94 mapped:0x80647780
void fn_2_86EC(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE && lbl_8037169C.done == 0) {
        challenge_setTransitionScreenCharacterPortrait(10, (s8)lbl_2_data_3CE0[g_Challenge.opponentCaptain]);
    }
    cssLoadingScreenRelated();
    cssResetRosterStruct();
    cssWork.leavingScreen = 0;
    menuControlVariables->currentState = 2;
}

// .text:0x00007DDC size:0x910 mapped:0x80646E70
void cssLoadingScreenRelated(void) {
    u8 ports[4];
    s32 k;
    s32 j;
    s32 g;
    s32 i;
    s32 c;
    E(s16, CHAR_ID) id;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        memset(Static_Stats_Tables.charOnCharacterGridSelected, 0, sizeof(Static_Stats_Tables.charOnCharacterGridSelected));
    }
    Static_Stats_Tables._48AD = 0;
    gameSetUpStep.screen = 2;
    memset(ports, 0xFF, sizeof(ports));
    if (menuControlVariables->previousScreen == 9) {
        gameSetUpStep.portCaptainSlot[0] = 0;
        gameSetUpStep.portCaptainSlot[1] = 1;
    } else {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            gameSetUpStep.portCaptainSlot[0] = 1;
        } else {
            gameSetUpStep.portCaptainSlot[0] = 0;
        }
        gameSetUpStep.portCaptainSlot[1] = 1;
    }
    memset(ports, 0, sizeof(ports));
    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        ports[Static_Stats_Tables.playerNumberByPort[0]] = 1;
        if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
            ports[1] = 2;
        } else {
            ports[0] = 2;
        }
    } else {
        ports[Static_Stats_Tables.playerNumberByPort[1]] = 1;
        ports[Static_Stats_Tables.playerNumberByPort[0]] = 1;
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        css_initValues(ports[0], ports[1], ports[2], ports[3], 0, 1);
    } else {
        css_initValues(ports[0], ports[1], ports[2], ports[3], 0, 0);
    }
    cssCheckSomethingAboutCharacters();
    Static_Stats_Tables.sceneAlive = 0xFF;
    if (menuControlVariables->previousScreen != 11 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        cssWork.lineupCursor[0] = CSS_LINEUP_CURSOR_RANDOM;
        cssWork.lineupCursor[1] = CSS_LINEUP_CURSOR_RANDOM;
    } else {
        cssWork.lineupCursor[0] = CSS_LINEUP_CURSOR_DONE;
        cssWork.lineupCursor[1] = CSS_LINEUP_CURSOR_DONE;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        for (c = 0; c < NUM_CHOOSABLE_CHARACTERS; c++) {
            if ((s8)g_Challenge.characters[c].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                Static_Stats_Tables.charOnCharacterGridSelected[c] = FALSE;
                addOrRemoveCharacterToTeam(0, c, FALSE);
            } else {
                Static_Stats_Tables.charOnCharacterGridSelected[c] = TRUE;
                id = fn_80067AC8(c, 0);
                if (id != CHAR_ID_NONE && (s8)g_Challenge.characters[id].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                    addOrRemoveCharacterToTeam(0, c, FALSE);
                } else {
                    addOrRemoveCharacterToTeam(0, c, TRUE);
                }
            }
        }
        for (k = 0; k < 9; k++) {
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[0][k]] = TRUE;
            addOrRemoveCharacterToTeam(0, cursorPositions.roster.rosterCharID[0][k], TRUE);
            if (addRemoveCharVariantRelated(0, cursorPositions.roster.rosterCharID[0][k], 2)) {
                for (i = 0; i < 9; i++) {
                    for (g = 0; g < 5; g++) {
                        if (cursorPositions.roster.rosterCharID[0][k] == variantPairs[i][g]) {
                            for (c = 0; c < 5; c++) {
                                if (variantPairs[i][c] == CHAR_ID_NONE) {
                                    goto next;
                                }
                                Static_Stats_Tables.charOnCharacterGridSelected[variantPairs[i][c]] = TRUE;
                            }
                        }
                    }
                }
            }
        next:;
        }
        cssWork.rosterComplete[0] = TRUE;
    } else {
        fn_2_348C();
        for (g = 0; g < 2; g++) {
            for (j = 0; j < 9; j++) {
                if (cursorPositions.roster.rosterCharID[g][j] != CHAR_ID_NONE) {
                    Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[g][j]] = TRUE;
                    if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g != 0) {
                        if (Static_Stats_Tables.playerNumberByPort[0] == 0) {
                            addOrRemoveCharacterToTeam(1, cursorPositions.roster.rosterCharID[g][j], TRUE);
                        } else {
                            addOrRemoveCharacterToTeam(0, cursorPositions.roster.rosterCharID[g][j], TRUE);
                        }
                    } else {
                        addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[g], cursorPositions.roster.rosterCharID[g][j], TRUE);
                    }
                    addRemoveCharVariantRelated(g, cursorPositions.roster.rosterCharID[g][j], TRUE);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && i != 0) {
            charSelectStruct.markerVariant[Static_Stats_Tables.playerNumberByPort[i]] = 1;
        } else {
            charSelectStruct.markerVariant[Static_Stats_Tables.playerNumberByPort[i]] = 0;
        }
        if (i != 0) {
            menuCursors.grid[i] = 9;
        } else {
            menuCursors.grid[i] = 0;
        }
        if (Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[i]] != 0) {
            for (k = 0; k < 32; k++) {
                if (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[k]] == 0 && characterIconsOnCSS[k] != 0xFF) {
                    menuCursors.grid[i] = characterIconsOnCSS[k];
                    break;
                }
            }
        }
        switch (Static_Stats_Tables.playerNumberByPort[i]) {
        case 0:
            cssLoadingRelated_1(1, menuCursors.grid[i], -1, -1, -1, 0);
            break;
        case 1:
            cssLoadingRelated_1(1, -1, menuCursors.grid[i], -1, -1, 0);
            break;
        case 2:
            cssLoadingRelated_1(1, -1, -1, menuCursors.grid[i], -1, 0);
            break;
        case 3:
            cssLoadingRelated_1(1, -1, -1, -1, menuCursors.grid[i], 0);
            break;
        }
    }
    if (menuControlVariables->previousScreen == 9) {
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT);
    } else if (menuControlVariables->previousScreen != 11 && g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LOAD_FROM_CAPTAIN_SELECT);
    } else {
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LOAD);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LOAD);
    }
    gameSetUpStep.screen = 2;
}

// .text:0x00007D44 size:0x98 mapped:0x80646DD8
void fn_2_7D44(void) {
    if (menuControlVariables->previousScreen == 9) {
        memset(&capSelectState, 0, sizeof(capSelectState));
    }
    ((u8 *)&Static_Stats_Tables)[0x4755] = 1;
    capSelectState.modelSlotCount = 4;
    captainSelect_setModelVisible(0, 0);
    captainSelect_setModelVisible(1, 0);
    captainSelect_setModelVisible(2, 0);
    captainSelect_setModelVisible(3, 0);
}

// .text:0x00007504 size:0x840 mapped:0x80646598
void cssResetRosterStruct(void) {
    s32 free = 0;
    s32 i;
    s32 id;
    s32 t;
    s32 j;
    u8 keep = 0;
    u8 unique;
    s32 cap;

    lbl_803CBD24[2] = 0;
    lbl_803CBD24[3] = 0xFF;
    cssWork.swapSourceSlot[1] = FIELDING_POSITION_NONE;
    cssWork.swapSourceSlot[0] = FIELDING_POSITION_NONE;
    cssWork.readyAfterLineupEdit[1] = FALSE;
    cssWork.readyAfterLineupEdit[0] = FALSE;
    if (menuControlVariables->previousScreen != 9) {
        if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            capSelectState.teamConfirmed[0] = TRUE;
            capSelectState.teamConfirmed[1] = TRUE;
        } else {
            capSelectState.teamConfirmed[1] = FALSE;
            capSelectState.teamConfirmed[0] = FALSE;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            for (t = 0; t < 2; t++) {
                if (t == 0) {
                    cap = g_Challenge.captainCharID;
                    unique = 1;
                    for (i = 1; i < 9; i++) {
                        if ((s8)g_Challenge.savedLineup[0].fieldingPosition == (s8)g_Challenge.savedLineup[i].fieldingPosition) {
                            unique = 0;
                        }
                    }
                    keep = unique;
                } else {
                    cap = (s8)g_Challenge.opponentCaptainCharID;
                }
                for (j = 0; j < 9; j++) {
                    id = cursorPositions.roster.rosterCharID[t][j];
                    if (t == 0 && g_TeamManagement.challengeLoadingNormalMatchInd == 0) {
                        cursorPositions.roster.positionSwapMapping[t][j] = g_Challenge.savedLineup[j].fieldingPosition;
                    } else if (t == 0 && keep) {
                        cursorPositions.roster.positionSwapMapping[t][j] = g_Challenge.savedLineup[j].fieldingPosition;
                    } else {
                        cursorPositions.roster.positionSwapMapping[t][j] = j;
                    }
                    cursorPositions.roster.chemWCaptain[t][j] = ((u8 *)&Static_Stats_Tables.characterStats[id / 9][id % 9].chemistry)[cap];
                }
            }
            for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
                lbl_2_bss_3A8[i] = Static_Stats_Tables.characterStats[i / 9][i % 9].stats.BattingStance + Static_Stats_Tables.characterStats[i / 9][i % 9].stats.FieldingArm * 2;
            }
            if (menuControlVariables->previousScreen != 11 && g_TeamManagement.challengeLoadingNormalMatchInd == 0) {
                for (i = 0; i < 9; i++) {
                    lbl_2_bss_3A8[g_Challenge.savedLineup[i].charID] = g_Challenge.savedLineup[i].handedness;
                }
            }
        }
    } else {
        for (t = 0; t < 2; t++) {
            for (i = 0; i < 9; i++) {
                cursorPositions.roster.positionSwapMapping[t][i] = i;
                cursorPositions.roster.rosterSpotFilledInd[t][i] = FALSE;
                cursorPositions.roster.chemWCaptain[t][i] = 0;
                if (i != 0) {
                    cursorPositions.roster.rosterCharID[t][i] = CHAR_ID_NONE;
                }
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        for (t = 0; t < 2; t++) {
            teamLogoDetermination(t);
        }
    }
    Static_Stats_Tables._4700[2] = 1;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if (Static_Stats_Tables.charOnCharacterGridSelected[i] == 0) {
                free++;
            }
        }
        if (free == 0) {
            cssWork.challengeRosterLocked = TRUE;
            cssWork.rosterComplete[0] = TRUE;
            cssWork.lineupCursor[0] = CSS_LINEUP_CURSOR_DONE;
        } else {
            cssWork.challengeRosterLocked = FALSE;
        }
    }
}

// .text:0x00006D3C size:0x7C8 mapped:0x80645DD0
void cssUnloadScreen(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (((u8 *)&g_MatchInfo)[0x11] == 0) {
            if (cssWork.challengeMusicRestarted == 0) {
                if (cssWork.challengeMusicStep == 0) {
                    fn_800216F8(0x25, fn_8006285C);
                    cssWork.challengeMusicStep = 1;
                    goto END;
                } else if (cssWork.challengeMusicStep == 1) {
                    if (currentDrawingItem->state != 0) {
                        currentDrawingItem->state = 0;
                        initializeUnknown();
                        insertSceneTask(startMenuMusic, 0x1000);
                        cssWork.challengeMusicStep = 0;
                    } else {
                        goto END;
                    }
                }
            }
            cssWork.challengeMusicRestarted = 1;

            if (cssWork.challengeFileLoadDone[0] == 0) {
                if (fn_800697B0() != 0) {
                    goto END;
                }
            }
            cssWork.challengeFileLoadDone[0] = 1;

            if (cssWork.challengeFileLoadDone[1] == 0) {
                if (diskReadRelated(&lbl_2_data_720[0x5F4], 6) == 0) {
                    goto END;
                }
            }
            cssWork.challengeFileLoadDone[1] = 1;

            if (cssWork.challengeFileLoadDone[2] == 0) {
                if (diskReadRelated(&lbl_2_data_720[0x604], 9) == 0) {
                    goto END;
                }
            }
            cssWork.challengeFileLoadDone[2] = 1;

            if (cssWork.challengeFileLoadDone[3] == 0) {
                if (diskReadRelated(&lbl_2_data_720[0x624], 0xF) == 0) {
                    goto END;
                }
            }
            cssWork.challengeFileLoadDone[3] = 1;
        }
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (g_Challenge.resumeSavedTeams != 0) {
            g_Challenge.resumeSavedTeams = 0;
            g_TeamManagement.challengeLoadingNormalMatchInd = 1;
            if (((u8 *)&superstarUnlocked)[0xE4] != 0) {
                g_TeamManagement.unkCF70 = 0;
            } else {
                g_TeamManagement.unkCF70 = 1;
            }
            challengeSetRoster();
            unsure_FillRosterPositions(1);
            goto TAIL;
        }
    }

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (g_Challenge.resumeSavedTeams == 0) {
            s32 i;

            if (g_Challenge.captainCharID == CHAR_ID_BOWSER && g_Challenge._44EF != 0) {
                u8 *cur = (u8 *)&cursorPositions;
                u8 *info = (u8 *)lineUpInfoStruct;

                for (i = 0; i < 9; i++) {
                    if (i == 0) {
                        *(s32 *)&((u8 *)&Static_Stats_Tables)[0x46E4] = 0;
                        cur[0xB] = 0;
                        cur[0x53] = 1;
                        ((u8 *)&Static_Stats_Tables)[0x4757] = 1;
                    } else {
                        E(u8, CHAR_ID) *table = lbl_80109038;
                        E(u8, CHAR_ID) picked;
                        E(u8, BOOL) found;

                        do {
                            s32 k;

                            found = FALSE;
                            picked = table[(s16)randRange_FUN_80042bf0(0, 9)];
                            for (k = 0; k < i; k++) {
                                if ((s8)((u8 *)&cursorPositions)[0xB + k] == picked) {
                                    found = TRUE;
                                }
                            }
                        } while (found);

                        cur[0xB] = picked;
                        cur[0x53] = 1;
                        ((u8 *)&Static_Stats_Tables)[0x4757 + picked] = 1;
                    }

                    info[0x24] = i;
                    info[0x26] = i;
                    info[0x25] = i;
                    cur++;
                    info += 4;
                }
            } else {
                s32 j;
                E(u8, BOOL) found;
                s8 target = (s8)g_Challenge.opponentCaptainCharID;

                for (j = 0; j < 12; j++) {
                    if (target == captainIDOrderedOnCapSS[j]) {
                        found = j;
                        break;
                    }
                }

                for (j = 0; j < 9; j++) {
                    u8 x = ((u8 *)&Static_Stats_Tables)[found * 0x48 + 0x4380 + j];

                    ((u8 *)lineUpInfoStruct)[j * 4 + 0x24] = j;
                    ((u8 *)lineUpInfoStruct)[j * 4 + 0x26] = j;
                    ((u8 *)lineUpInfoStruct)[j * 4 + 0x25] = j;
                    ((u8 *)&cursorPositions)[j + 0xB] =
                        *(s16 *)&((u8 *)&Static_Stats_Tables)[(u8)(x / 9) * 0x5A0 + (u8)(x % 9) * 0xA0 + 0x24];
                    ((u8 *)&cursorPositions)[j + 0x53] = 1;
                }

                *(s32 *)&((u8 *)&Static_Stats_Tables)[0x46E0] = g_Challenge.captainCharID;
                *(s32 *)&((u8 *)&Static_Stats_Tables)[0x46E4] = (s8)g_Challenge.opponentCaptainCharID;

                for (j = 0; j < 9; j++) {
                    if ((s8)g_Challenge.characters[(s8)((u8 *)&cursorPositions)[j + 0xB]].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                        ((u8 *)&cursorPositions)[j + 0xB] = 0x36;
                    }
                }
            }

            for (i = 0; i < 9; i++) {
                s16 id = g_Challenge.savedLineup[i].charID;
                u8 byteB = g_Challenge.savedLineup[i].battingOrder;
                u8 key = (u8)id;
                s32 rec;
                s32 k;

                ((u8 *)lineUpInfoStruct)[i * 4 + 1] = byteB;
                ((u8 *)&cursorPositions)[i + 2] = (u8)id;
                ((u8 *)lineUpInfoStruct)[i * 4] = i;
                ((u8 *)&cursorPositions)[i + 0x4A] = 1;
                ((u8 *)lineUpInfoStruct)[i * 4 + 2] = i;
                ((u8 *)&Static_Stats_Tables)[0x4757 + key] = 1;

                rec = -1;
                for (k = 0; k < 9; k++) {
                    if (key == variantPairs[k][0]) { rec = k; goto found_row; }
                    if (key == variantPairs[k][1]) { rec = k; goto found_row; }
                    if (key == variantPairs[k][2]) { rec = k; goto found_row; }
                    if (key == variantPairs[k][3]) { rec = k; goto found_row; }
                    if (key == variantPairs[k][4]) { rec = k; goto found_row; }
                }
            found_row:
                if (rec == -1) {
                    goto mark_done;
                }

                for (k = 0; k < 9; k++) {
                    s16 v = *(s16 *)&((u8 *)inMemRoster)[k * 0xA0 + 0x24];
                    if (v == variantPairs[rec][0] && v != key) goto mark;
                    if (v == variantPairs[rec][1] && v != key) goto mark;
                    if (v == variantPairs[rec][2] && v != key) goto mark;
                    if (v == variantPairs[rec][3] && v != key) goto mark;
                    if (v == variantPairs[rec][4] && v != key) goto mark;
                }
                rec = -1;
                goto mark_done;
            mark:
                goto mark_done;
            mark_done:
                if (rec != -1) {
                    if (variantPairs[rec][0] != CHAR_ID_NONE) ((u8 *)&Static_Stats_Tables)[0x4757 + variantPairs[rec][0]] = 1;
                    if (variantPairs[rec][1] != CHAR_ID_NONE) ((u8 *)&Static_Stats_Tables)[0x4757 + variantPairs[rec][1]] = 1;
                    if (variantPairs[rec][2] != CHAR_ID_NONE) ((u8 *)&Static_Stats_Tables)[0x4757 + variantPairs[rec][2]] = 1;
                    if (variantPairs[rec][3] != CHAR_ID_NONE) ((u8 *)&Static_Stats_Tables)[0x4757 + variantPairs[rec][3]] = 1;
                    if (variantPairs[rec][4] != CHAR_ID_NONE) ((u8 *)&Static_Stats_Tables)[0x4757 + variantPairs[rec][4]] = 1;
                }
            }

            g_TeamManagement.challengeLoadingNormalMatchInd = 0;
        }
    }

TAIL:
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        setPortOfEachPlayer();
    }
    relatedToTeamSelection4();
    menuControlVariables->currentState = 1;

END:
    return;
}

// .text:0x00006AF4 size:0x248 mapped:0x80645B88
void fn_2_6AF4(void) {
    s32 i;
    u8 grp;
    u8 id;

    for (i = 0; i < 12; i++) {
        if ((s8)g_Challenge.opponentCaptainCharID == captainIDOrderedOnCapSS[i]) {
            grp = i;
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        id = Static_Stats_Tables.challengeRosters[grp].charID[i];
        cursorPositions.roster.rosterCharID[1][i] = Static_Stats_Tables.characterStats[(u8)(id / 9)][(u8)(id % 9)].stats.CharID;
        lineUpInfoStruct[1][i].rosterSlot = i;
        lineUpInfoStruct[1][i].fieldingPosition = i;
        lineUpInfoStruct[1][i].battingOrder = i;
        cursorPositions.roster.rosterSpotFilledInd[1][i] = TRUE;
    }
    Static_Stats_Tables.captainSelectedID[0] = g_Challenge.captainCharID;
    Static_Stats_Tables.captainSelectedID[1] = (s8)g_Challenge.opponentCaptainCharID;
    for (i = 0; i < 9; i++) {
        if ((s8)g_Challenge.characters[cursorPositions.roster.rosterCharID[1][i]].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            cursorPositions.roster.rosterCharID[1][i] = NUM_CHOOSABLE_CHARACTERS;
        }
    }
}

// .text:0x00006884 size:0x270 mapped:0x80645918
void fn_2_6884(void) {
    s32 i;
    s32 k;
    s8 result;
    E(s16, CHAR_ID) id;
    E(u8, CHAR_ID) key;

    for (i = 0; i < (s32)ARRAY_COUNT(g_Challenge.savedLineup); i++) {
        id = g_Challenge.savedLineup[i].charID;
        key = id;

        cursorPositions.roster.rosterCharID[0][i] = id;
        ((u8 *)lineUpInfoStruct)[i * 4 + 1] = g_Challenge.savedLineup[i].battingOrder;
        ((u8 *)lineUpInfoStruct)[i * 4] = i;
        cursorPositions.roster.rosterSpotFilledInd[0][i] = TRUE;
        ((u8 *)lineUpInfoStruct)[i * 4 + 2] = i;
        Static_Stats_Tables.charOnCharacterGridSelected[key] = TRUE;

        result = fn_2_C324(key);
        if (result != -1) {
            for (k = 0; k < (s32)ARRAY_COUNT(variantPairs[0]); k++) {
                if (variantPairs[result][k] != CHAR_ID_NONE) {
                    Static_Stats_Tables.charOnCharacterGridSelected[variantPairs[result][k]] = TRUE;
                }
            }
        }
    }
}

// .text:0x00006784 size:0x100 mapped:0x80645818
void fn_2_6784(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (i == 0) {
            Static_Stats_Tables.captainSelectedID[1] = CHAR_ID_MARIO;
            cursorPositions.roster.rosterCharID[1][0] = Static_Stats_Tables.captainSelectedID[1];
            cursorPositions.roster.rosterSpotFilledInd[1][0] = TRUE;
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[1][0]] = TRUE;
        } else {
            E(u8, CHAR_ID) picked;
            E(u8, BOOL) found;

            do {
                s32 k;

                found = FALSE;
                picked = lbl_80109038[(s16)randRange_FUN_80042bf0(0, 9)];
                for (k = 0; k < i; k++) {
                    if (cursorPositions.roster.rosterCharID[1][k] == picked) {
                        found = TRUE;
                    }
                }
            } while (found);

            cursorPositions.roster.rosterCharID[1][i] = picked;
            Static_Stats_Tables.charOnCharacterGridSelected[picked] = TRUE;
            cursorPositions.roster.rosterSpotFilledInd[1][i] = TRUE;
        }

        lineUpInfoStruct[1][i].rosterSlot = i;
        lineUpInfoStruct[1][i].fieldingPosition = i;
        lineUpInfoStruct[1][i].battingOrder = i;
    }
}

// .text:0x00006608 size:0x17C mapped:0x8064569C
void characterSelectScreenControlable(void) {
    s32 i;

    if (cssWork.lineupEditMode[0] != 0) {
        fn_2_3624(0);
    } else if (cssWork.lineupEditMode[1] != 0 && capSelectState.teamConfirmed[0] != 0 &&
               g_d_GameSettings.p2_CPU_match_code == 0) {
        fn_2_3624(0);
    } else {
        characterSelectControls(0);
    }

    if (g_d_GameSettings.p2_CPU_match_code == 1) {
        if (cssWork.lineupEditMode[1] != 0) {
            fn_2_3624(1);
        } else {
            characterSelectControls(1);
        }
    }

    if (cssWork.leavingScreen != 0) {
        ((u8 *)&g_MatchInfo)[0x9] = 0;
        ((u8 *)&g_MatchInfo)[0x8] = 0;
        capSelectState._30[1] = 0;
        capSelectState._30[0] = 0;

        if (g_d_GameSettings.p2_CPU_match_code == 0) {
            *(u32 *)&cssWork = 9;
            gameSetUpStep.portCaptainSlot[0] = 0;
        }

        for (i = 0; i < 2; i++) {
            if (cssWork.lineupEditMode[i] != 0) {
                updateCharacterSelectProcessCode(i, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT);
                cssWork.lineupEditMode[i] = FALSE;
            } else {
                updateCharacterSelectProcessCode(i, CHAR_SELECT_PROCESS_CSS_EXIT);
            }
        }
    }
}

// .text:0x00006484 size:0x184 mapped:0x80645518
void cssSelectCPUDifficulty(void) {
    switch (cssWork.cpuDifficultyStep) {
    case 0:
        if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 && gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
            return;
        }
        if (cssWork.cpuDifficultyMenuOpened == 0) {
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CPU_DIFFICULTY_OPEN);
            cssWork.cpuDifficultyMenuOpened = 1;
        }
        cssWork.cpuDifficultyStep = 1;
        break;
    case 1:
        if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 && gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
            return;
        }
        fn_2_87A8();
        break;
    case 2:
        if (gameSetUpStep.currentCharacterSelectProcess[0] != 0 && gameSetUpStep.currentCharacterSelectProcess[1] != 0) {
            return;
        }
        ((u8 *)&Static_Stats_Tables)[0x472A] = 1;
        if (cssWork.cpuDifficultyCancelled == 0) {
            cssWork.returnToCaptainSelect = FALSE;
            lbl_2_bss_100B4 = 1;
            menuControlVariables->currentState = 8;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
        } else {
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_UNREADY);
            menuControlVariables->currentState = 2;
        }
        cssWork.cpuDifficultyCancelled = 0;
        cssWork.cpuDifficultyStep = 0;
        break;
    }
}

// .text:0x000061A0 size:0x2E4 mapped:0x80645234
void cssChangeScreens(void) {
    s32 i;
    s32 t;
    s32 j;

    if (noActiveProcessInd() == 0) {
        return;
    }
    if (cssWork.returnToCaptainSelect == 0) {
        if (fn_80050F78(0) == 0) {
            gameSetUpStep.preventCursorMovement[1] = 1;
            gameSetUpStep.preventCursorMovement[0] = 1;
            return;
        }
    } else {
        if (fn_80050F78(2) == 0) {
            gameSetUpStep.preventCursorMovement[1] = 1;
            gameSetUpStep.preventCursorMovement[0] = 1;
            return;
        }
    }
    if ((s8)cssWork.exitDelayTimer > 0) {
        cssWork.exitDelayTimer--;
        return;
    }
    gameSetUpStep.preventCursorMovement[1] = 0;
    gameSetUpStep.preventCursorMovement[0] = 0;
    if (cssWork.returnToCaptainSelect == 0) {
        if (g_TeamManagement.loadMatchRelInd != 0) {
            settingValuesTo0();
            Static_Stats_Tables._48AD = 1;
            gameSetUpStep.screen = 0;
            memset(gameSetUpStep.stepFlags[0], 0, sizeof(gameSetUpStep.stepFlags[0]));
            Static_Stats_Tables._4744[0x11] = 3;
            fn_80062A74();
            maybeLoadsGameSoundFiles();
            unregisterObjectByID(15);
            unregisterObjectByID(18);
            unregisterObjectByID(9);
            unregisterObjectByID(6);
            Static_Stats_Tables._48AF[0] = 1;
            Static_Stats_Tables._48AF[2] = 1;
            menuNumber[0x26] = 1;
            g_TeamManagement.loadMatchRelInd = 0;
            changeScreenVariables(4);
        } else {
            for (i = 0; i < 4; i++) {
                cssWork.challengeFileLoadDone[i] = 0;
            }
            cssWork.challengeMusicRestarted = 0;
            copyInfoToInMemRoster();
            fn_2_AEE8();
            gameSetUpStep.screen = 0;
            memset(gameSetUpStep.stepFlags[0], 0, sizeof(gameSetUpStep.stepFlags[0]));
            Static_Stats_Tables._48AF[2] = 1;
            changeScreenVariables(11);
            for (i = 1; i < 9; i++) {
                fn_80021AC0(0, i);
                fn_80021AC0(1, i);
            }
        }
    } else {
        if (menuNumber[0x24] != 0) {
            return;
        }
        cssWork.onCharacterGrid[1] = FALSE;
        cssWork.onCharacterGrid[0] = FALSE;
        cssWork.rosterComplete[1] = FALSE;
        cssWork.rosterComplete[0] = FALSE;
        for (t = 0; t < 2; t++) {
            for (j = 0; j < 9; j++) {
                cursorPositions.roster.rosterSpotFilledInd[t][j] = FALSE;
            }
        }
        changeScreenVariables(9);
        menuControlVariables->currentScreen = 0;
    }
    fn_800AD038(Static_Stats_Tables._46E8[0]);
    Static_Stats_Tables._4744[0x11] = 3;
    Static_Stats_Tables.sceneAlive = 0;
    Static_Stats_Tables._48AD = 1;
}

// .text:0x00006138 size:0x68 mapped:0x806451CC
void fn_2_6138(void) {
    updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
    updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
    cssWork._4F = 0;
    cssWork.returnToCaptainSelect = FALSE;
    lbl_2_bss_100B4 = 1;
    menuControlVariables->currentState = 8;
}

// .text:0x000060D4 size:0x64 mapped:0x80645168
s32 fn_2_60D4(u8 port) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        return ((s32 *)&((u8 *)&Static_Stats_Tables)[0x46E0])[port];
    }
    if (port != 0) {
        return ((s32 *)&((u8 *)&Static_Stats_Tables)[0x46E0])[port];
    }
    return ((s32 *)&((u8 *)&Static_Stats_Tables)[0x46E0])[port];
}

// .text:0x00006098 size:0x3C mapped:0x8064512C
void fn_2_6098(u8 port) {
    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_TO_DONE);
}

// .text:0x00005F80 size:0x118 mapped:0x80645014
void fn_2_5F80(void) {
    s32 team;
    s32 player;
    s32 g;

    for (team = 0; team < 2; team++) {
        for (player = 0; player < 9; player++) {
            for (g = 0; g < 9; g++) {
                if ((s8)((u8 *)lineUpInfoStruct)[team * 0x24 + player * 4 + 2] == (s8)((u8 *)lineUpInfoStruct)[team * 0x24 + g * 4 + 2]) {
                    cursorPositions.roster.rosterCharID[team][player] = inMemRoster[team][g].stats.CharID;
                }
            }
            cursorPositions.roster.positionSwapMapping[team][player] = player;
        }
    }
}

// .text:0x000057F0 size:0x790 mapped:0x80644884
void fn_2_57F0(u8 port, u16 held, u16 trg, u16 rep) {
    cssWork.lineupCursorPrev[port] = cssWork.lineupCursor[port];
    if ((rep & 8) || (trg & 8)) {
        if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[port] = 2;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
            if (cssWork.rosterComplete[port] != 0) {
                cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
            } else {
                cssWork.lineupCursor[port] = 2;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (cssWork.lineupCursor[port]) {
            case 0:
                cssWork.lineupCursor[port] = 5;
                break;
            case 1:
                cssWork.lineupCursor[port] = 0;
                break;
            case 2:
                cssWork.lineupCursor[port] = 8;
                break;
            case 3:
                cssWork.lineupCursor[port] = 7;
                break;
            case 4:
                cssWork.lineupCursor[port] = 6;
                break;
            case 5:
                cssWork.lineupCursor[port] = 7;
                break;
            case 6:
                cssWork.lineupCursor[port] = 4;
                break;
            case 8:
                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_RANDOM;
                } else if (cssWork.rosterComplete[port] != 0) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                } else {
                    cssWork.lineupCursor[port] = 2;
                }
                break;
            case 7:
                cssWork.lineupCursor[port] = 1;
                break;
            }
            if (cssWork.lineupCursorPrev[port] != cssWork.lineupCursor[port]) {
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 4) || (trg & 4)) {
        if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_RANDOM;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
            } else {
                cssWork.lineupCursor[port] = 8;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
            cssWork.lineupCursor[port] = 8;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (cssWork.lineupCursor[port]) {
            case 0:
                cssWork.lineupCursor[port] = 1;
                break;
            case 2:
                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    if (cssWork.rosterComplete[port] != 0) {
                        cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                    } else {
                        cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_RANDOM;
                    }
                } else if (cssWork.rosterComplete[port] != 0) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                } else {
                    cssWork.lineupCursor[port] = 8;
                }
                break;
            case 4:
                cssWork.lineupCursor[port] = 6;
                break;
            case 3:
                cssWork.lineupCursor[port] = 0;
                break;
            case 5:
                cssWork.lineupCursor[port] = 0;
                break;
            case 7:
                cssWork.lineupCursor[port] = 5;
                break;
            case 6:
                cssWork.lineupCursor[port] = 4;
                break;
            case 8:
                cssWork.lineupCursor[port] = 2;
                break;
            case 1:
                cssWork.lineupCursor[port] = 7;
                break;
            }
            if (cssWork.lineupCursorPrev[port] != cssWork.lineupCursor[port]) {
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 1) || (trg & 1)) {
        if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[port] = 0;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
            cssWork.lineupCursor[port] = 1;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (cssWork.lineupCursor[port]) {
            case 0:
                cssWork.lineupCursor[port] = 4;
                break;
            case 1:
                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_RANDOM;
                } else if (cssWork.rosterComplete[port] == 0) {
                    return;
                } else {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                }
                break;
            case 2:
                cssWork.lineupCursor[port] = 3;
                break;
            case 3:
                cssWork.lineupCursor[port] = 5;
                break;
            case 7:
                cssWork.lineupCursor[port] = 6;
                break;
            case 8:
                cssWork.lineupCursor[port] = 7;
                break;
            case 4:
                cssWork.lineupCursor[port] = 2;
                break;
            case 10:
                cssWork.lineupCursor[port] = 1;
                break;
            case 5:
                cssWork.lineupCursor[port] = 4;
                break;
            case 6:
                cssWork.lineupCursor[port] = 8;
                break;
            }
            if (cssWork.lineupCursorPrev[port] != cssWork.lineupCursor[port]) {
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((rep & 2) || (trg & 2)) {
        if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[port] = 0;
            updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (cssWork.lineupCursor[port] == CSS_LINEUP_CURSOR_RANDOM) {
            if (cssWork.rosterComplete[port] != 0) {
                cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
            } else {
                cssWork.lineupCursor[port] = 1;
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            switch (cssWork.lineupCursor[port]) {
            case 0:
                if (cssWork.rosterComplete[port] != 0) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
                } else {
                    cssWork.lineupCursor[port] = 2;
                    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
                }
                break;
            case 1:
                if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_RANDOM;
                } else if (cssWork.rosterComplete[port] == 0) {
                    return;
                } else {
                    cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
                }
                break;
            case 4:
                cssWork.lineupCursor[port] = 5;
                break;
            case 5:
                cssWork.lineupCursor[port] = 3;
                break;
            case 6:
                cssWork.lineupCursor[port] = 7;
                break;
            case 7:
                cssWork.lineupCursor[port] = 8;
                break;
            case 2:
                cssWork.lineupCursor[port] = 4;
                break;
            case 8:
                cssWork.lineupCursor[port] = 6;
                break;
            case 3:
                cssWork.lineupCursor[port] = 2;
                break;
            }
            if (cssWork.lineupCursorPrev[port] != cssWork.lineupCursor[port]) {
                updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    }
}

// .text:0x000057E8 size:0x8 mapped:0x8064487C
s32 fn_2_57E8(s32 arg0, s32 arg1) {
    return (s8)arg1;
}

// .text:0x00005444 size:0x3A4 mapped:0x806444D8
void teamReady1(u8 port) {
    s32 i;

    cssWork._3D[port] = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        for (i = 0; i < 9; i++) {
            g_Challenge.savedLineup[i].charID = inMemRoster[0][i].stats.CharID = cursorPositions.roster.rosterCharID[0][i];
            g_Challenge.savedLineup[i].battingOrder = i;
            g_Challenge.savedLineup[i].fieldingPosition = lineUpInfoStruct[0][i].fieldingPosition = cursorPositions.roster.positionSwapMapping[0][i];
        }
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
        cssWork.returnToCaptainSelect = FALSE;
        lbl_2_bss_100B4 = 1;
        menuControlVariables->currentState = 8;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME && capSelectState.teamConfirmed[0] != 0) {
        updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_READY);
        Static_Stats_Tables.sceneAlive = 0xFF;
        cssWork.exitDelayTimer = 30;
        menuControlVariables->currentState = 3;
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
        fn_2_52CC();
        updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_READY);
    } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_2_PLAYER_GAME) {
        capSelectState.teamConfirmed[port] = TRUE;
        updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_READY);
        if (capSelectState.teamConfirmed[0] != 0 && capSelectState.teamConfirmed[1] != 0) {
            cssWork._4F = 1;
            cssWork.exitDelayTimer = 30;
            menuControlVariables->currentState = 7;
        }
    }
}

// .text:0x000052CC size:0x178 mapped:0x80644360
void fn_2_52CC(void) {
    s32 i;

    capSelectState.teamConfirmed[0] = TRUE;
    gameSetUpStep.portCaptainSlot[0] = 1;
    cssWork.lineupCursor[gameSetUpStep.portCaptainSlot[0]] = 10;
    ((MenuMatchInfo *)&g_MatchInfo)->_0E = 1;
    if (Static_Stats_Tables.charOnCharacterGridSelected[menuCursors.grid[1]] != 0) {
        for (i = 0; i < 32; i++) {
            if (Static_Stats_Tables.charOnCharacterGridSelected[characterIconsOnCSS[i]] == 0) {
                menuCursors.grid[1] = characterIconsOnCSS[i];
                break;
            }
        }
    }
    switch (Static_Stats_Tables.playerNumberByPort[1]) {
    case 0:
        cssLoadingRelated_1(1, menuCursors.grid[1], -1, -1, -1, 0);
        break;
    case 1:
        cssLoadingRelated_1(1, -1, menuCursors.grid[1], -1, -1, 0);
        break;
    case 2:
        cssLoadingRelated_1(1, -1, -1, menuCursors.grid[1], -1, 0);
        break;
    case 3:
        cssLoadingRelated_1(1, -1, -1, -1, menuCursors.grid[1], 0);
        break;
    }
}

// .text:0x00005184 size:0x148 mapped:0x80644218
void fn_2_5184(u8 port) {
    s32 i;

    cssWork._3D[port] = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        return;
    }
    if (cssWork.rosterComplete[port] == 0) {
        cssRandomFillRoster(port);
        cssWork.lineupCursor[port] = CSS_LINEUP_CURSOR_DONE;
        return;
    }
    for (i = 0; i < 9; i++) {
        if (Static_Stats_Tables.captainSelectedID[port] != cursorPositions.roster.rosterCharID[port][i]) {
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][i]] = FALSE;
            addOrRemoveCharacterToTeam(Static_Stats_Tables.playerNumberByPort[port], cursorPositions.roster.rosterCharID[port][i], FALSE);
            addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][i], FALSE);
            cursorPositions.roster.rosterCharID[port][i] = CHAR_ID_NONE;
            cursorPositions.roster.rosterSpotFilledInd[port][i] = FALSE;
            cursorPositions.roster.chemWCaptain[port][i] = 0;
        }
    }
    cssWork.rosterComplete[port] = FALSE;
    cssWork.randomFillAfterClear[port] = TRUE;
    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_CLEAR_ROSTER);
}

// .text:0x00004970 size:0x814 mapped:0x80643A04
void fn_2_4970(u8 port, s32 id) {
    s32 i;
    s32 g;
    s32 j;
    s32 k;
    s32 slot;
    s32 cursor;
    s8 cur;
    E(u8, BOOL) inUse = FALSE;
    s8 group = 0;

    cursor = cssWork.lineupCursor[port];
    for (i = 0; i < 9; i++) {
        if ((s8)cursorPositions.roster.positionSwapMapping[port][i] == cursor) {
            slot = i;
        }
    }
    cur = cursorPositions.roster.rosterCharID[port][slot];
    if (cur == id) {
        cssWork.lineupCursor[port]--;
        if (cssWork.lineupCursor[port] < 0) {
            cssWork.lineupCursor[port] = 8;
        }
    } else {
        if (cssWork.rosterComplete[port] == 0 && cssWork._3D[port] == 0) {
            cssWork.lineupCursorPrev[port] = cursor;
            cssWork.lineupCursor[port]--;
            if (cssWork.lineupCursor[port] < 0) {
                cssWork.lineupCursor[port] = 8;
            }
            if (cur != -1 && cur != NUM_CHOOSABLE_CHARACTERS) {
            fn_2_C698(slot, port);
            if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
                addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
            } else if (addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], 2)) {
                for (g = 0; g < 9; g++) {
                    for (j = 0; j < 5; j++) {
                        if (cursorPositions.roster.rosterCharID[port][slot] == variantPairs[g][j]) {
                            group = g;
                            goto found;
                        }
                    }
                }
            found:
                for (k = 0; k < 9; k++) {
                    for (j = 0; j < 5; j++) {
                        if (cursorPositions.roster.rosterCharID[port][k] == variantPairs[group][j] && variantPairs[group][j] != CHAR_ID_NONE &&
                            cursorPositions.roster.rosterCharID[port][k] != cursorPositions.roster.rosterCharID[port][slot]) {
                            inUse = TRUE;
                        }
                    }
                }
                if (!inUse) {
                    addOrRemoveCharacterToTeam(port, fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0), FALSE);
                    Static_Stats_Tables.charOnCharacterGridSelected[fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0)] = FALSE;
                }
            } else {
                addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
                Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
            }
                cursorPositions.roster.chemWCaptain[port][slot] = 0;
                cursorPositions.roster.rosterCharID[port][slot] = CHAR_ID_NONE;
                cursorPositions.roster.rosterSpotFilledInd[port][slot] = FALSE;
            }
        } else {
        fn_2_C698(slot, port);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
            addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
        } else if (addRemoveCharVariantRelated(port, cursorPositions.roster.rosterCharID[port][slot], 2)) {
            for (g = 0; g < 9; g++) {
                for (j = 0; j < 5; j++) {
                    if (cursorPositions.roster.rosterCharID[port][slot] == variantPairs[g][j]) {
                        group = g;
                        goto found2;
                    }
                }
            }
        found2:
            for (k = 0; k < 9; k++) {
                for (j = 0; j < 5; j++) {
                    if (cursorPositions.roster.rosterCharID[port][k] == variantPairs[group][j] && variantPairs[group][j] != CHAR_ID_NONE &&
                        cursorPositions.roster.rosterCharID[port][k] != cursorPositions.roster.rosterCharID[port][slot]) {
                        inUse = TRUE;
                    }
                }
            }
            if (!inUse) {
                addOrRemoveCharacterToTeam(port, fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0), FALSE);
                Static_Stats_Tables.charOnCharacterGridSelected[fn_80067AC8(cursorPositions.roster.rosterCharID[port][slot], 0)] = FALSE;
            }
        } else {
            addOrRemoveCharacterToTeam(port, cursorPositions.roster.rosterCharID[port][slot], FALSE);
            Static_Stats_Tables.charOnCharacterGridSelected[cursorPositions.roster.rosterCharID[port][slot]] = FALSE;
        }
            cursorPositions.roster.chemWCaptain[port][slot] = 0;
            cssWork._3D[port] = 0;
            cursorPositions.roster.rosterCharID[port][slot] = CHAR_ID_NONE;
            cursorPositions.roster.rosterSpotFilledInd[port][slot] = FALSE;
        }
        cssWork.rosterComplete[port] = FALSE;
    }
    updateCharacterSelectProcessCode(port, CHAR_SELECT_PROCESS_CSS_REMOVE_CHARACTER);
}

// .text:0x00003624 size:0x134C mapped:0x806426B8
void fn_2_3624(u8 port) {
    u16 pad[3];
    s32 team = gameSetUpStep.portCaptainSlot[port];
    s32 curSlot;
    s32 cur;
    s32 prevSlot;
    s32 prev;
    E(s8, CHAR_ID) id;
    s32 i;
    s32 j;
    s8 slot;
    s8 cursor;

    memset(pad, 0, sizeof(pad));
    if (gameSetUpStep.currentCharacterSelectProcess[team] != 0) {
        return;
    }
    pad[0] = Static_Stats_Tables.controllerInputs[port].currentHeldInput;
    pad[1] = Static_Stats_Tables.controllerInputs[port].newInput;
    pad[2] = Static_Stats_Tables.controllerInputs[port].processedInput;
    if (pad[2] & 8) {
        if (cssWork.zMenuOpen[team] != 0) {
            return;
        }
        if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[team] = 2;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_RANDOM) {
            if (cssWork.rosterComplete[team] != 0) {
                cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
            } else {
                cssWork.lineupCursor[team] = 2;
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
            switch (cssWork.lineupCursor[team]) {
            case 0:
                cssWork.lineupCursor[team] = 5;
                break;
            case 1:
                cssWork.lineupCursor[team] = 0;
                break;
            case 2:
                cssWork.lineupCursor[team] = 8;
                break;
            case 3:
                cssWork.lineupCursor[team] = 7;
                break;
            case 4:
                cssWork.lineupCursor[team] = 6;
                break;
            case 5:
                cssWork.lineupCursor[team] = 7;
                break;
            case 6:
                cssWork.lineupCursor[team] = 4;
                break;
            case 8:
                if (cssWork.rosterComplete[team] != 0 && cssWork.swapSourceSelected[team] == 0) {
                    cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                } else {
                    cssWork.lineupCursor[team] = 2;
                }
                break;
            case 7:
                cssWork.lineupCursor[team] = 1;
                break;
            }
            if (cssWork.lineupCursorPrev[team] != cssWork.lineupCursor[team]) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 4) {
        if (cssWork.zMenuOpen[team] != 0) {
            return;
        }
        if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[team] = 8;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
            switch (cssWork.lineupCursor[team]) {
            case 0:
                cssWork.lineupCursor[team] = 1;
                break;
            case 2:
                if (cssWork.rosterComplete[team] != 0 && cssWork.swapSourceSelected[team] == 0) {
                    cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                } else {
                    cssWork.lineupCursor[team] = 8;
                }
                break;
            case 4:
                cssWork.lineupCursor[team] = 6;
                break;
            case 3:
                cssWork.lineupCursor[team] = 0;
                break;
            case 5:
                cssWork.lineupCursor[team] = 0;
                break;
            case 7:
                cssWork.lineupCursor[team] = 5;
                break;
            case 6:
                cssWork.lineupCursor[team] = 4;
                break;
            case 8:
                cssWork.lineupCursor[team] = 2;
                break;
            case 1:
                cssWork.lineupCursor[team] = 7;
                break;
            }
            if (cssWork.lineupCursorPrev[team] != cssWork.lineupCursor[team]) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 1) {
        if (cssWork.zMenuOpen[team] != 0) {
            if (cssWork.zMenuPage[team] == Z_MENU_PAGE_STAR_MOVES) {
                cssWork.zMenuPage[team] = Z_MENU_PAGE_MAIN;
                cssWork.zMenuPageDrawn[team] = FALSE;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[team] = 0;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
            switch (cssWork.lineupCursor[team]) {
            case 0:
                cssWork.lineupCursor[team] = 4;
                break;
            case 1:
                if (cssWork.rosterComplete[team] == 0) {
                    return;
                } else if (cssWork.swapSourceSelected[team] != 0) {
                    return;
                } else {
                    cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                }
                break;
            case 2:
                cssWork.lineupCursor[team] = 3;
                break;
            case 3:
                cssWork.lineupCursor[team] = 5;
                break;
            case 7:
                cssWork.lineupCursor[team] = 6;
                break;
            case 8:
                cssWork.lineupCursor[team] = 7;
                break;
            case 4:
                cssWork.lineupCursor[team] = 2;
                break;
            case 10:
                cssWork.lineupCursor[team] = 1;
                break;
            case 5:
                cssWork.lineupCursor[team] = 4;
                break;
            case 6:
                cssWork.lineupCursor[team] = 8;
                break;
            }
            if (cssWork.lineupCursorPrev[team] != cssWork.lineupCursor[team]) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[2] & 2) {
        if (cssWork.zMenuOpen[team] != 0) {
            if (cssWork.zMenuPage[team] == Z_MENU_PAGE_MAIN) {
                cssWork.zMenuPage[team] = Z_MENU_PAGE_STAR_MOVES;
                cssWork.zMenuPageDrawn[team] = FALSE;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        } else if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupCursor[team] = 0;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            cssWork.lineupCursorPrev[team] = cssWork.lineupCursor[team];
            switch (cssWork.lineupCursor[team]) {
            case 0:
                if (cssWork.rosterComplete[team] != 0 && cssWork.swapSourceSelected[team] == 0) {
                    cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                    updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_DONE_RANDOM_SWITCH);
                } else {
                    cssWork.lineupCursor[team] = 2;
                    updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
                }
                break;
            case 1:
                if (cssWork.rosterComplete[team] == 0) {
                    return;
                } else if (cssWork.swapSourceSelected[team] != 0) {
                    return;
                } else {
                    cssWork.lineupCursor[team] = CSS_LINEUP_CURSOR_DONE;
                }
                break;
            case 4:
                cssWork.lineupCursor[team] = 5;
                break;
            case 5:
                cssWork.lineupCursor[team] = 3;
                break;
            case 6:
                cssWork.lineupCursor[team] = 7;
                break;
            case 7:
                cssWork.lineupCursor[team] = 8;
                break;
            case 2:
                cssWork.lineupCursor[team] = 4;
                break;
            case 8:
                cssWork.lineupCursor[team] = 6;
                break;
            case 3:
                cssWork.lineupCursor[team] = 2;
                break;
            }
            if (cssWork.lineupCursorPrev[team] != cssWork.lineupCursor[team]) {
                updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_CURSOR_MOVE);
            }
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (pad[1] & PAD_BUTTON_A) {
        if (closeZMenu(team)) {
            return;
        }
        if (cssWork.lineupCursor[team] == CSS_LINEUP_CURSOR_DONE) {
            cssWork.lineupEditMode[team] = FALSE;
            cssWork.swapSourceSlot[team] = FIELDING_POSITION_NONE;
            cssWork.readyAfterLineupEdit[team] = TRUE;
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
                for (i = 0; i < 9; i++) {
                    g_Challenge.savedLineup[i].charID = inMemRoster[0][i].stats.CharID = cursorPositions.roster.rosterCharID[0][i];
                    g_Challenge.savedLineup[i].battingOrder = i;
                    g_Challenge.savedLineup[i].fieldingPosition = lineUpInfoStruct[0][i].fieldingPosition = cursorPositions.roster.positionSwapMapping[0][i];
                }
                cssWork.returnToCaptainSelect = FALSE;
                lbl_2_bss_100B4 = 1;
                menuControlVariables->currentState = 8;
            } else if (g_d_GameSettings.p2_CPU_match_code == P2_CPU_CODE_1_PLAYER_GAME) {
                if (team != 0) {
                    cssWork.exitDelayTimer = 30;
                    menuControlVariables->currentState = 3;
                } else {
                    fn_2_52CC();
                }
            } else {
                capSelectState.teamConfirmed[team] = TRUE;
                if (capSelectState.teamConfirmed[0] != 0 && capSelectState.teamConfirmed[1] != 0) {
                    cssWork._4F = 1;
                    cssWork.exitDelayTimer = 30;
                    menuControlVariables->currentState = 7;
                }
            }
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT);
        } else if (cssWork.swapSourceSelected[team] == 0) {
            cssWork.swapSourceSlot[team] = cssWork.lineupCursor[team];
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK);
        } else {
            for (i = 0; i < 9; i++) {
                if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cssWork.swapSourceSlot[team]) {
                    prevSlot = i;
                    prev = cssWork.swapSourceSlot[team];
                }
                if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cssWork.lineupCursor[team]) {
                    curSlot = i;
                    cur = cssWork.lineupCursor[team];
                }
            }
            cursorPositions.roster.positionSwapMapping[team][prevSlot] = cur;
            cursorPositions.roster.positionSwapMapping[team][curSlot] = prev;
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_PICK);
        }
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    } else if (pad[1] & PAD_BUTTON_B) {
        if (closeZMenu(team)) {
            return;
        }
        if (cssWork.swapSourceSelected[team] != 0) {
            updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_CANCEL);
        }
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
    } else if (pad[1] & PAD_TRIGGER_R) {
        if (closeZMenu(team)) {
            return;
        }
        if (cssWork.swapSourceSelected[team] != 0) {
            cssWork.swapSourceSelected[team] = FALSE;
        }
        updateCharacterSelectProcessCode(team, CHAR_SELECT_PROCESS_CSS_LINEUP_EDIT_EXIT);
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        cssWork.lineupEditMode[team] = FALSE;
    } else if (pad[1] & PAD_TRIGGER_L) {
        if (closeZMenu(team)) {
            return;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            return;
        }
        cursor = cssWork.lineupCursor[team];
        for (i = 0; i < 9; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cursor) {
                slot = i;
                break;
            }
        }
        id = cursorPositions.roster.rosterCharID[team][slot];
        if (id == CHAR_ID_NONE || id == NUM_CHOOSABLE_CHARACTERS) {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
            return;
        }
        if (cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_DONE) {
            cssWork.variantChanged[team] = FALSE;
            for (i = 0; i < 9; i++) {
                for (j = 0; j < 5; j++) {
                    if (id == variantPairs[i][j]) {
                        cssWork.variantChanged[team] = TRUE;
                        goto found;
                    }
                }
            }
        found:
            if (cssWork.variantChanged[team] == 0) {
                return;
            }
            fn_2_A040(i, j, team, slot);
            fn_2_C698(slot, team);
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        } else {
            sndFXStartEx(0x1BA, lbl_800EFBA4[3], 0x3F, 0);
        }
    } else if (pad[1] & PAD_TRIGGER_Z) {
        if (closeZMenu(team)) {
            return;
        }
        for (i = 0; i < 9; i++) {
            if ((s8)cursorPositions.roster.positionSwapMapping[team][i] == cssWork.lineupCursor[team]) {
                slot = i;
                break;
            }
        }
        if (cssWork.lineupCursor[team] != CSS_LINEUP_CURSOR_DONE && cursorPositions.roster.rosterCharID[team][slot] != CHAR_ID_NONE &&
            cursorPositions.roster.rosterCharID[team][slot] != NUM_CHOOSABLE_CHARACTERS && cssWork.onCharacterGrid[team] == 0) {
            cssWork.zMenuOpen[team] = TRUE;
            cssWork.zMenuActive[team] = TRUE;
            cssWork.zMenuPage[team] = Z_MENU_PAGE_MAIN;
            sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
        }
    }
}

// .text:0x000035D0 size:0x54 mapped:0x80642664
E(u8, BOOL) closeZMenu(u8 port) {
    if (cssWork.zMenuOpen[port] != 0) {
        cssWork.zMenuOpen[port] = FALSE;
        sndFXRelated(0x200);
        return TRUE;
    }
    return FALSE;
}

// .text:0x0000348C size:0x144 mapped:0x80642520
void fn_2_348C(void) {
    s32 i;
    s32 j;
    BOOL locked;

    for (i = 0; i < 6; i++) {
        locked = g_d_GameSettings.characterUnlocked[i] == 0;
        for (j = 0; j < NUM_CHOOSABLE_CHARACTERS; j++) {
            if (unlockableCharacter_noDupeNoGapCharID[i] == characterStaticIndexes[j].requirementRow) {
                Static_Stats_Tables.charOnCharacterGridSelected[j] = locked;
            }
        }
    }
}

// .text:0x000033BC size:0xD0 mapped:0x80642450
s32 fn_2_33BC(void) {
    s32 ret = TRUE;
    s32 i;

    for (i = 1; i < 9; i++) {
        if (*(s8 *)&g_Challenge.savedLineup[0].fieldingPosition == *(s8 *)&g_Challenge.savedLineup[i].fieldingPosition) {
            ret = FALSE;
        }
    }
    return ret;
}

// .text:0x0000323C size:0x180 mapped:0x806422D0
#pragma dont_inline on
void cssTransitionToNewScreen_maybe(void) {
    switch (lbl_2_bss_3A0[0]) {
    case 0:
        insertSceneTask(fn_8004D0F0, 0x3000);
        lbl_2_bss_3A0[0]++;
        break;
    case 1:
        switch (exitMenu(Static_Stats_Tables.controllerInputs[lbl_803CBD24[4]].newInput)) {
        case 0:
            break;
        case 1:
            set803c5f77();
            break;
        case 3:
            loadDemoMatch(0xA, 1, 1);
            lbl_803CBD24[4] = 0;
            updateCharacterSelectProcessCode(0, CHAR_SELECT_PROCESS_CSS_LEAVE);
            updateCharacterSelectProcessCode(1, CHAR_SELECT_PROCESS_CSS_LEAVE);
            changeScene(0xF, 6);
            lbl_2_bss_3A0[0] = 0;
            cssWork.returnToCaptainSelect = FALSE;
            lbl_2_bss_100B4 = 1;
            menuControlVariables->currentState = 8;
            break;
        case 2:
            set803c5f77();
            break;
        case 4:
            lbl_2_bss_3A0[0] = 0;
            lbl_803CBD24[4] = 0;
            g_TeamManagement.loadMatchRelInd = 0;
            menuControlVariables->currentState = 2;
            break;
        }
        break;
    }
}
#pragma dont_inline reset
