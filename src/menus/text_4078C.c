#include "menus/text_4078C.h"
#include "text/text.h"
#include "game/match_setup/match_loading.h"
#include "Unknown/graphic.h"
#include "Dolphin/vec.h"
#include "Unknown/File_0x800b0a14.h"
#include "game/challenge/star_mission_data.h"
#include "game/UnknownHomes_Game.h"
#include "challenge/challenge_progress.h"
#include "menus/text_3A8FC.h"
#include "menus/text_3C03C.h"
#include "menus/text_3E38C.h"
#include "menus/text_37F04.h"
#include "menus/text_42BE8.h"
#include "menus/text_44F14.h"
#include "menus/text_50898.h"
#include "menus/menu_work.h"
#include "HugeAnimStruct.h"
#include "static/UnknownHomes_Static.h"

// Local prototypes and externs for symbols owned by other units.
void fn_2_399C0(void);
void fn_2_3BD88(void);
void fn_2_72054(s32 index, u8 state);
void fn_80062890(s32 arg);
void fn_800111B4(void *bank);
void fn_2_20218(void);
void fn_2_1BF50(void);
void fn_2_1BFD0(void);
void *ARAMTransfer(void *file, s32 arg1, s32 arg2, s32 arg3);
void *memcpy(void *dest, const void *src, u32 n);

typedef struct ChallengeScriptWork {
    /* 0x000000 */ u8 _000000[0x197684];
    /* 0x197684 */ s32 *script;
    /* 0x197688 */ s32 savedOpcode;
    /* 0x19768C */ s32 delay;
    /* 0x197690 */ s32 _197690;
    /* 0x197694 */ BOOL finished;
    /* 0x197698 */ u8 _197698[0x1976E4 - 0x197698];
    /* 0x1976E4 */ s16 _1976E4;
    /* 0x1976E6 */ u8 _1976E6[0x197740 - 0x1976E6];
    /* 0x197740 */ E(s16, BOOL) counterDone;
    /* 0x197742 */ u8 _197742[0x19774C - 0x197742];
    /* 0x19774C */ s16 _19774C;
    /* 0x19774E */ s16 _19774E;
    /* 0x197750 */ u8 _197750[0x19783D - 0x197750];
    /* 0x19783D */ u8 _19783D;
    /* 0x19783E */ E(u8, BOOL) confirmed;
    /* 0x19783F */ E(u8, BOOL) skip;
    /* 0x197840 */ u8 _197840[0x197844 - 0x197840];
    /* 0x197844 */ u8 _197844;
    /* 0x197845 */ u8 _197845[0x197857 - 0x197845];
    /* 0x197857 */ s8 _197857;
    /* 0x197858 */ u8 _197858;
    /* 0x197859 */ u8 _197859;
    /* 0x19785A */ u8 _19785A[0x197863 - 0x19785A];
    /* 0x197863 */ s8 activePort;
    /* 0x197864 */ u8 _197864[0x1978C7 - 0x197864];
    /* 0x1978C7 */ s8 previousFlags[20];
    /* 0x1978DB */ s8 newEntries[20];
    /* 0x1978EF */ s8 newEntryCount;
} ChallengeScriptWork;

extern ChallengeScriptWork *lbl_2_bss_1A824C;
extern ChallengeState *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A8234;
extern u8 *lbl_2_bss_1A8230;
extern u8 lbl_803C6CF8[];
extern u8 menuNumber[];
extern u8 challengeDialogueTextFileDescriptor[];
extern void *lbl_2_data_12C0C[];
extern void *lbl_2_data_12CE8[];
extern s16 lbl_2_data_36EC[];
extern u8 lbl_2_bss_15B8[];

void fn_2_38538(void);
void fn_2_38A40(void);
void fn_2_6AF80(s32 index, u8 value);
s32 fn_2_6AFD4(s32 index);
extern u8 *lbl_2_bss_1A823C;

extern u8 CharacterHandFiles[];
extern u8 HandPoseEventSetFiles[];
void fn_2_487A0(void);

Vec lbl_2_data_12EA8 = {0.8f, 0.8f, 0.8f};
Vec lbl_2_data_12EB4 = {0.8f, 0.8f, 0.8f};

struct {
    MatchFileDescriptor files[54];
    void *handFiles;
    void *handPoseEventSets;
} lbl_2_data_12EC0 = {
    {
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x400431B4, 0x0EB1D800, 0x0002B22C},
        {0x0000040B, 0x400396A0, 0x0EB49000, 0x00026ED4},
        {0x0000040B, 0x4003ED8C, 0x0EB70000, 0x00028C4C},
        {0x0000040B, 0x40036944, 0x0EB99000, 0x00022DF4},
        {0x0000040B, 0x40039B44, 0x0EBBC000, 0x00026618},
        {0x0000040B, 0x400320E4, 0x0EBE2800, 0x00021E2C},
        {0x0000040B, 0x40030878, 0x0EC04800, 0x0001DD80},
        {0x0000040B, 0x4002D3C4, 0x0EC22800, 0x0001B3EC},
        {0x0000040B, 0x40035258, 0x0EC3E000, 0x000238DC},
        {0x0000040B, 0x40041ED0, 0x0EC62000, 0x00029B84},
        {0x0000040B, 0x400414AC, 0x0EC8C000, 0x0002D160},
        {0x0000040B, 0x4002E988, 0x0ECB9800, 0x0001E0BC},
        {0x0000040B, 0x4002FED0, 0x0ECD8000, 0x0001C398},
        {0x0000040B, 0x4001FF28, 0x0ECF4800, 0x00015000},
        {0x0000040B, 0x40032CF4, 0x0ED09800, 0x0001F4E4},
        {0x0000040B, 0x40021EF4, 0x0ED29000, 0x00015114},
        {0x0000040B, 0x40038998, 0x0ED3E800, 0x00023948},
        {0x0000040B, 0x4001CE38, 0x0ED62800, 0x00011B30},
        {0x0000040B, 0x40032FDC, 0x0ED74800, 0x00021154},
        {0x0000040B, 0x4002ED24, 0x0ED96000, 0x0001E94C},
        {0x0000040B, 0x40031490, 0x0EDB5000, 0x0001F824},
        {0x0000040B, 0x40030370, 0x0EDD5000, 0x0001EB70},
        {0x0000040B, 0x40030370, 0x0EDF4000, 0x0001EB70},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x40032428, 0x0EE58000, 0x0001F020},
        {0x0000040B, 0x40036CD8, 0x0EE77800, 0x00023828},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4},
        {0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4},
        {0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4},
        {0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
        {0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8},
    },
    CharacterHandFiles,
    HandPoseEventSetFiles
};

DrawCallbackNode lbl_2_data_13228[2] = {{2, fn_2_487A0}, {2, fn_2_487A0}};
u16 lbl_2_data_13238[2] = {22, 11};

MatchFileDescriptor lbl_2_data_1323C =
    {0x0000040B, 0x400B2CB8, 0x18E3F000, 0x00053454};

MatchFileDescriptor menuBarsFileDescriptor =
    {0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8};

MatchFileDescriptor stadiumPreviewsFileDescriptor =
    {0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818};

MatchFileDescriptor ChallengeTexFiles[7] = {
    {0x0000040B, 0x40069DFC, 0x18E92800, 0x000408D0},
    {0x0000040B, 0x4009947C, 0x18FE7000, 0x0002F758},
    {0x0000040B, 0x4006DC60, 0x19016800, 0x00024F50},
    {0x0000040B, 0x400A2AB4, 0x1903B800, 0x000371F8},
    {0x0000040B, 0x400A97F4, 0x19073000, 0x00048EEC},
    {0x0000040B, 0x4007B2D0, 0x190BC000, 0x0002B520},
    {0x0000040B, 0x400AF4E8, 0x190E7800, 0x0004D804},
};

MatchFileDescriptor menuFontFileDescriptor =
    {0x0000040B, 0x4023491C, 0x19135800, 0x00082928};


Vec lbl_2_data_132EC = {0.0f, 0.0f, 0.0f};
Vec lbl_2_data_132F8 = {0.0f, 0.0f, 0.0f};
Vec lbl_2_data_13304 = {0.0f, 0.0f, 0.0f};

// Work area behind lbl_2_bss_1A824C (the 0x190000 window).
#define WORK_BASE() ((u8 *)lbl_2_bss_1A824C + 0x190000)
#define UI_1A8234() (lbl_2_bss_1A8234 + 0x160000)
#define UI_1A8230() (lbl_2_bss_1A8230 + 0x30000)

// Per-frame scene scratch: the linked parent is notified through its state;
// this node owns the signed timer, child completion flag and phase byte.
typedef struct MenuDrawItem {
    /* 0x00 */ u8 unk00[0x0C];
    /* 0x0C */ DrawingSceneStruct *node;
    /* 0x10 */ E(s16, BOOL) childDone;
    /* 0x12 */ u16 priority;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 frame;
    /* 0x18 */ u8 unk18[0x28 - 0x18];
    /* 0x28 */ s8 state;
} MenuDrawItem;

#define SCRIPT() (lbl_2_bss_1A824C->script)

static inline void advanceScript(s32 words) {
    SCRIPT() += words;
}

static inline void startScriptChild(MenuDrawItem *item, void (*callback)(void)) {
    MenuDrawItem *child = (MenuDrawItem *)insertSceneTask(callback, 2);
    child->state = 0;
    item->childDone = FALSE;
}

static inline void waitForScriptChild(MenuDrawItem *item) {
    if (item->childDone == TRUE) {
        advanceScript(1);
    }
}

static inline void startScriptDialogue(MenuDrawItem *item, s16 line, s32 words) {
    fn_2_50CC0(line);
    item->childDone = FALSE;
    advanceScript(words);
}

// .text:0x00042708 size:0x4E0 mapped:0x8068179C
void fn_2_42708(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    BOOL recruited;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minScoutRow;
    s16 difficulty;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < (s32)ARRAY_COUNT(characterStaticIndexes); charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minScoutRow = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    difficulty = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission]._8;
                    if (mode != -1 && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case 1:
                            if (fn_8006CDC0(charID) >= minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 3:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 1) && lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 4:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 2) && lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 5:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 4) && lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 6:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 8) && lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 7:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 0x10) && lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 8:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 1) && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 9:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 2) && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 10:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 4) && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 11:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 8) && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 12:
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 0x10) && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 13:
                            recruited = challenge_isCharRecruited(charID);
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 1) && recruited == TRUE &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 14:
                            recruited = challenge_isCharRecruited(charID);
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 2) && recruited == TRUE &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 15:
                            recruited = challenge_isCharRecruited(charID);
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 4) && recruited == TRUE &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 16:
                            recruited = challenge_isCharRecruited(charID);
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 8) && recruited == TRUE &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 17:
                            recruited = challenge_isCharRecruited(charID);
                            if ((lbl_2_bss_1A8248->_4423[0x4428 - 0x4423] & 0x10) && recruited == TRUE &&
                                lbl_2_bss_1A8248->difficulty >= minScoutRow) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 20:
                            if (lbl_2_bss_1A8248->captain == minStars && lbl_2_bss_1A8248->_43BC >= minScoutRow &&
                                lbl_2_bss_1A8248->difficulty >= difficulty) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        }
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < 0) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

// .text:0x00042638 size:0xD0 mapped:0x806816CC
void fn_2_42638(void) {
    s32 i;

    for (i = 0; i < (int)ARRAY_COUNT(lbl_2_bss_1A824C->previousFlags); i++) {
        lbl_2_bss_1A824C->previousFlags[i] = lbl_2_bss_1A8248->_43C2[i];
    }
}

// .text:0x00042490 size:0x1A8 mapped:0x80681524
void fn_2_42490(void) {
    s32 i;
    s32 count;

    for (i = 0; i < (int)ARRAY_COUNT(lbl_2_bss_1A824C->previousFlags); i++) {
        lbl_2_bss_1A824C->newEntries[i] = 0;
    }
    count = 0;
    for (i = 0; i < (int)ARRAY_COUNT(lbl_2_bss_1A824C->previousFlags); i++) {
        if (lbl_2_bss_1A824C->previousFlags[i] == FALSE &&
            lbl_2_bss_1A8248->_43C2[i] == TRUE && lbl_2_data_36EC[i] == TRUE) {
            lbl_2_bss_1A824C->newEntries[count++] = i;
        }
    }
    lbl_2_bss_1A824C->newEntryCount = count;
}

// .text:0x00042474 size:0x1C mapped:0x80681508
void fn_2_42474(void) {
    lbl_2_bss_1A824C->_1976E4 = 0x78;
}

// .text:0x00042388 size:0xEC mapped:0x8068141C
void fn_2_42388(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        lbl_2_bss_1A824C->_1976E4 = 0x78;
        item->state = 1;
        break;
    case 1:
        if (fn_2_40CB8() != FALSE) {
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (lbl_2_bss_1A824C->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}

// .text:0x000422FC size:0x8C mapped:0x80681390
void fn_2_422FC(s32 index) {
    lbl_2_bss_1A824C->finished = FALSE;
    lbl_2_bss_1A824C->delay = 0;
    lbl_2_bss_1A824C->_197690 = 0;
    memcpy(lbl_2_bss_15B8, lbl_2_data_12C0C[index], 0x4000);
    SCRIPT() = (s32 *)lbl_2_bss_15B8;
}

// .text:0x00042270 size:0x8C mapped:0x80681304
void fn_2_42270(s32 index) {
    lbl_2_bss_1A824C->finished = FALSE;
    lbl_2_bss_1A824C->delay = 0;
    lbl_2_bss_1A824C->_197690 = 0;
    memcpy(lbl_2_bss_15B8, lbl_2_data_12CE8[index], 0x4000);
    SCRIPT() = (s32 *)lbl_2_bss_15B8;
}

// .text:0x00040CB8 size:0x15B8 mapped:0x8067FD4C
s32 fn_2_40CB8(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;
    MenuDrawItem *child;
    s32 line;

    if (lbl_2_bss_1A824C->delay != 0) {
        lbl_2_bss_1A824C->delay--;
        return FALSE;
    }
    for (;;) {
        switch (*SCRIPT()) {
        case 1:
            lbl_2_bss_1A824C->finished = FALSE;
            advanceScript(1);
            continue;
        case 2:
            lbl_2_bss_1A824C->finished = TRUE;
            return TRUE;
        case 3:
            lbl_2_bss_1A824C->delay = SCRIPT()[1];
            advanceScript(2);
            break;
        case 5:
            startScriptDialogue(item, SCRIPT()[1], 2);
            continue;
        case 27:
            if (lbl_2_bss_1A8248->_44EF == 0) {
                if (!(lbl_2_bss_1A8248->_4423[0x4427 - 0x4423] & (1 << lbl_2_bss_1A8248->opponentCaptain))) {
                    line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 75;
                } else if (!(lbl_2_bss_1A8248->_4423[0x4426 - 0x4423] & (1 << lbl_2_bss_1A8248->opponentCaptain))) {
                    line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 147;
                } else if ((s8)lbl_2_bss_1A8248->_44F3[0x44FE - 0x44F3 + lbl_2_bss_1A8248->opponentCaptain] == 0) {
                    line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 3;
                } else {
                    line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 147;
                }
            } else if (lbl_2_bss_1A8248->_44F0 == 0) {
                line = 556;
            } else {
                line = 557;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case 28:
            if (fn_2_45938(lbl_2_bss_1A8248->_16C2) == TRUE) {
                line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 292;
            } else {
                line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 328;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case 72:
            if (lbl_2_bss_1A8248->_44EF == 0) {
                line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 400;
            } else {
                line = 562;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case 29:
            if (lbl_2_bss_1A8248->_44EF == 0) {
                line = lbl_2_bss_1A8248->opponentCaptain + lbl_2_bss_1A8248->captain * 6 + 364;
            } else {
                line = 561;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case 30:
            if ((s8)lbl_2_bss_1A8248->_44F3[0x4504 - 0x44F3] == 0) {
                line = lbl_2_bss_1A8248->captain + lbl_2_bss_1A8248->_4423[0x442C - 0x4423] * 6 + 436;
            } else {
                line = lbl_2_bss_1A8248->captain + lbl_2_bss_1A8248->_4423[0x442D - 0x4423] * 6 + 460;
            }
            startScriptDialogue(item, line, 1);
            continue;
        case 31:
            startScriptDialogue(item, (lbl_2_bss_1A8248->captain + lbl_2_bss_1A8248->_4423[0x442C - 0x4423] * 6 + 484), 1);
            continue;
        case 32:
            startScriptDialogue(item, (lbl_2_bss_1A8248->captain + lbl_2_bss_1A8248->_4423[0x442D - 0x4423] * 6 + 508), 1);
            continue;
        case 73:
            startScriptDialogue(item, (lbl_2_bss_1A8248->captain + lbl_2_bss_1A8248->_4423[0x442E - 0x4423] * 6 + 532), 1);
            continue;
        case 6:
            waitForScriptChild(item);
            break;
        case 7:
            lbl_2_bss_1A824C->_19783D = 1;
            if (*(s16 *)(lbl_2_bss_1A823C + 0x30) == 4) {
                fn_2_72054(0, 0xC);
                lbl_2_bss_1A8248->_16C0 = *(s16 *)&lbl_2_bss_1A8248->_1607[0x16BE - 0x1607];
            } else {
                fn_2_6AF80(0, 1);
            }
            advanceScript(1);
            continue;
        case 8:
            if (fn_2_6AFD4(0) == TRUE) {
                advanceScript(1);
            }
            break;
        case 9:
            startScriptChild(item, fn_2_405B4);
            advanceScript(1);
            continue;
        case 10:
            waitForScriptChild(item);
            break;
        case 15:
            startScriptChild(item, fn_2_4041C);
            advanceScript(1);
            continue;
        case 16:
            waitForScriptChild(item);
            break;
        case 11:
            advanceScript(1);
            continue;
        case 12:
            advanceScript(1);
            break;
        case 13:
            advanceScript(1);
            continue;
        case 14:
            advanceScript(1);
            break;
        case 33:
            if (*(s16 *)lbl_2_bss_1A8248->_43BE < 999) {
                startScriptChild(item, fn_2_3FA14);
            } else {
                lbl_2_bss_1A824C->counterDone = TRUE;
                item->childDone = TRUE;
            }
            advanceScript(1);
            continue;
        case 34:
            waitForScriptChild(item);
            break;
        case 35:
            if (*(s16 *)lbl_2_bss_1A8248->_43BE > 0) {
                startScriptChild(item, fn_2_3F66C);
            } else {
                lbl_2_bss_1A824C->counterDone = TRUE;
                item->childDone = TRUE;
            }
            advanceScript(1);
            continue;
        case 36:
            waitForScriptChild(item);
            break;
        case 37:
            startScriptChild(item, fn_2_3F55C);
            advanceScript(1);
            continue;
        case 38:
            waitForScriptChild(item);
            break;
        case 39:
            startScriptChild(item, fn_2_3F44C);
            advanceScript(1);
            continue;
        case 40:
            waitForScriptChild(item);
            break;
        case 17:
            startScriptChild(item, fn_2_3FDE0);
            advanceScript(1);
            continue;
        case 18:
            waitForScriptChild(item);
            break;
        case 19:
            fn_2_72054(1, 0xE);
            advanceScript(1);
            continue;
        case 20:
            if (fn_2_6AFD4(1) == 1) {
                advanceScript(1);
            }
            break;
        case 107:
            if (lbl_2_bss_1A824C->counterDone == TRUE) {
                lbl_2_bss_1A824C->counterDone = FALSE;
                advanceScript(1);
            }
            break;
        case 21:
            fn_2_72054(0, 2);
            advanceScript(1);
            continue;
        case 22:
            if (fn_2_6AFD4(0) == TRUE) {
                advanceScript(1);
            }
            break;
        case 23:
            startScriptChild(item, fn_2_38A40);
            lbl_2_bss_1A824C->savedOpcode = *SCRIPT();
            *SCRIPT() = 0x18;
            continue;
        case 24:
            if (item->childDone == TRUE) {
                *SCRIPT() = lbl_2_bss_1A824C->savedOpcode;
                advanceScript(1);
            }
            break;
        case 25:
            lbl_2_bss_1A824C->_197844 = 2;
            UI_1A8234()[0x2871] = 1;
            UI_1A8234()[0x2872] = 1;
            startScriptChild(item, fn_2_38538);
            lbl_2_bss_1A824C->savedOpcode = *SCRIPT();
            *SCRIPT() = 0x1A;
            continue;
        case 26:
            if (item->childDone == TRUE) {
                *SCRIPT() = lbl_2_bss_1A824C->savedOpcode;
                advanceScript(1);
            }
            break;
        case 41:
            startScriptChild(item, fn_2_3F29C);
            lbl_2_bss_1A824C->savedOpcode = *SCRIPT();
            advanceScript(1);
            continue;
        case 42:
            if (item->childDone == TRUE) {
                *SCRIPT() = lbl_2_bss_1A824C->savedOpcode;
                advanceScript(1);
            }
            break;
        case 43:
            startScriptChild(item, fn_2_3EA44);
            advanceScript(1);
            continue;
        case 44:
            waitForScriptChild(item);
            break;
        case 45:
            startScriptChild(item, fn_2_3E7EC);
            advanceScript(1);
            continue;
        case 46:
            waitForScriptChild(item);
            break;
        case 47:
            startScriptChild(item, fn_2_3E918);
            advanceScript(1);
            continue;
        case 48:
            waitForScriptChild(item);
            break;
        case 49:
            startScriptChild(item, fn_2_3F188);
            advanceScript(1);
            continue;
        case 50:
            waitForScriptChild(item);
            break;
        case 51:
            startScriptChild(item, fn_2_3F004);
            advanceScript(1);
            continue;
        case 52:
            waitForScriptChild(item);
            break;
        case 53:
            startScriptChild(item, fn_2_3EEF0);
            advanceScript(1);
            continue;
        case 54:
            waitForScriptChild(item);
            break;
        case 55:
            startScriptChild(item, fn_2_3EDD8);
            advanceScript(1);
            continue;
        case 56:
            waitForScriptChild(item);
            break;
        case 57:
            startScriptChild(item, fn_2_3ECC0);
            advanceScript(1);
            continue;
        case 58:
            waitForScriptChild(item);
            break;
        case 59:
            startScriptChild(item, fn_2_3EBA8);
            advanceScript(1);
            continue;
        case 60:
            waitForScriptChild(item);
            break;
        case 61:
            startScriptChild(item, fn_2_408BC);
            advanceScript(1);
            continue;
        case 62:
            waitForScriptChild(item);
            break;
        case 63:
            lbl_2_bss_1A824C->_19774C = SCRIPT()[1];
            UI_1A8234()[0x264E] = 1;
            advanceScript(2);
            continue;
        case 65:
            lbl_2_bss_1A824C->_19774C = SCRIPT()[1];
            UI_1A8234()[0x264F] = 1;
            advanceScript(2);
            continue;
        case 64:
            UI_1A8234()[0x2838] = 1;
            advanceScript(1);
            continue;
        case 85:
            UI_1A8234()[0x2839] = 1;
            advanceScript(1);
            continue;
        case 66:
            lbl_2_bss_1A824C->_197859 = 0;
            lbl_2_bss_1A824C->_197857 = SCRIPT()[1];
            UI_1A8234()[0x264B] = 1;
            item->childDone = FALSE;
            advanceScript(2);
            continue;
        case 67:
            if (lbl_2_bss_1A824C->_197859 == 1) {
                advanceScript(1);
            }
            break;
        case 68:
            if (lbl_2_bss_1A824C->_19774E == SCRIPT()[1]) {
                advanceScript(2);
            }
            break;
        case 69:
            UI_1A8234()[0x264D] = 1;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case 70:
            startScriptChild(item, fn_2_3BA40);
            advanceScript(1);
            continue;
        case 71:
            waitForScriptChild(item);
            break;
        case 74:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case 75:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case 76:
            fn_2_72054(0, 3);
            fn_2_72054(lbl_2_bss_1A8248->opponentCaptain, 7);
            advanceScript(1);
            continue;
        case 77:
            fn_2_72054(0, 3);
            advanceScript(1);
            continue;
        case 78:
            startScriptChild(item, fn_2_3C3EC);
            advanceScript(1);
            continue;
        case 79:
            waitForScriptChild(item);
            break;
        case 80:
            startScriptChild(item, fn_2_3C168);
            advanceScript(1);
            continue;
        case 81:
            waitForScriptChild(item);
            break;
        case 82:
            startScriptChild(item, fn_2_3C03C);
            advanceScript(1);
            continue;
        case 83:
            waitForScriptChild(item);
            break;
        case 84:
            startScriptDialogue(item,  (lbl_2_bss_1A8248->captain + 0x23A), 1);
            continue;
        case 86:
            child = (MenuDrawItem *)insertSceneTask(fn_2_3E38C, 2);
            child->state = 0;
            child->frame = 0;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case 87:
            waitForScriptChild(item);
            break;
        case 96:
            child = (MenuDrawItem *)insertSceneTask(fn_2_3E058, 2);
            child->state = 0;
            child->frame = 0;
            item->childDone = FALSE;
            advanceScript(1);
            continue;
        case 97:
            waitForScriptChild(item);
            break;
        case 88:
            startScriptChild(item, fn_2_3D5C4);
            advanceScript(1);
            continue;
        case 89:
            waitForScriptChild(item);
            break;
        case 90:
            startScriptChild(item, fn_2_3DF28);
            advanceScript(1);
            continue;
        case 91:
            waitForScriptChild(item);
            break;
        case 94:
            startScriptChild(item, fn_2_3CD34);
            advanceScript(1);
            continue;
        case 95:
            waitForScriptChild(item);
            break;
        case 98:
            startScriptChild(item, fn_2_3BD88);
            advanceScript(1);
            continue;
        case 99:
            waitForScriptChild(item);
            break;
        case 100:
            startScriptChild(item, fn_2_3BD88);
            advanceScript(1);
            continue;
        case 101:
            waitForScriptChild(item);
            break;
        case 102:
            startScriptChild(item, fn_2_3BC24);
            advanceScript(1);
            continue;
        case 103:
            waitForScriptChild(item);
            break;
        case 104:
            startScriptChild(item, fn_2_399C0);
            advanceScript(1);
            continue;
        case 105:
            waitForScriptChild(item);
            break;
        case 106:
            fn_2_43404();
            fn_2_42708();
            fn_2_432EC();
            advanceScript(1);
            continue;
        case 108:
            startScriptChild(item, fn_2_37F04);
            advanceScript(1);
            continue;
        case 109:
            waitForScriptChild(item);
            break;
        }
        return FALSE;
    }
}

// .text:0x00040B90 size:0x128 mapped:0x8067FC24
void fn_2_40B90(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        *(u8 *)(WORK_BASE() + 0x78F3) = 0;
        item->state = 1;
        break;
    case 1:
        hugeAnimStruct._307A = 0;
        fn_2_20218();
        *(u8 *)(UI_1A8234() + 0x2992) = 1;
        *(u8 *)(UI_1A8230() + 0x2A86) = 1;
        item->state = 2;
        break;
    case 2:
        item->state = 3;
        break;
    case 3:
        fn_2_1BFD0();
        item->state = 4;
        break;
    case 4:
        menuNumber[0x26] = 1;
        item->state = 5;
        break;
    case 5:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x00040A9C size:0xF4 mapped:0x8067FB30
void fn_2_40A9C(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        *(u8 *)(WORK_BASE() + 0x78F3) = 0;
        item->state = 1;
        break;
    case 1:
        hugeAnimStruct._307A = 0;
        fn_2_20218();
        *(u8 *)(UI_1A8234() + 0x2992) = 1;
        *(u8 *)(UI_1A8230() + 0x2A86) = 1;
        item->state = 2;
        break;
    case 2:
        fn_2_1BF50();
        item->state = 3;
        break;
    case 3:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x000409CC size:0xD0 mapped:0x8067FA60
void fn_2_409CC(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        screenTextArray.textBanks[4] =
            (TextBank *)ARAMTransfer(challengeDialogueTextFileDescriptor, 0, 1, 0);
        item->state = 1;
        break;
    case 1:
        if ((s8)lbl_803C6CF8[0x715] == TRUE) {
            fn_800111B4(screenTextArray.textBanks[4]);
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }
}

// .text:0x000408BC size:0x110 mapped:0x8067F950
void fn_2_408BC(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        item->timer = 0x3C;
        *(u8 *)(WORK_BASE() + 0x782C) = 1;
        fn_2_72054(1, 0xD);
        fn_80062890(9);
        item->state = 1;
        break;
    case 1:
        if (item->timer-- == 0) {
            item->state = 2;
        }
        break;
    case 2:
        item->node->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (lbl_2_bss_1A824C->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}

// .text:0x0004078C size:0x130 mapped:0x8067F820
void fn_2_4078C(void) {
    MenuDrawItem *item = (MenuDrawItem *)currentDrawingItem;

    switch (item->state) {
    case 0:
        lbl_2_bss_1A824C->confirmed = FALSE;
        item->state = 1;
        break;
    case 1:
        if (g_PadInput[lbl_2_bss_1A824C->activePort].trg & INPUT_BUTTON_A) {
            item->state = 2;
        }
        break;
    case 2:
        lbl_2_bss_1A824C->confirmed = TRUE;
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
        break;
    }

    if (lbl_2_bss_1A824C->skip == TRUE) {
        currentDrawingItem->currentDrawingItem->state = 1;
        removeCurrentDrawingItem();
        item->state = 0;
    }
}
