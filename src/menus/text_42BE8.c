#include "menus/text_42BE8.h"
#include "menus/rep_08E8.h"
#include "game/match_setup/match_loading.h"
#include "Unknown/graphic.h"
#include "Unknown/File_0x8004c094.h"
#include "game/challenge/challenge_state.h"
#include "game/challenge/star_mission_data.h"
#include "challenge/challenge_progress.h"
#include "static/UnknownHomes_Static.h"

extern ChallengeState *lbl_2_bss_1A8248;
extern u8 *lbl_2_bss_1A824C;
extern u8 *lbl_2_bss_1A823C;
extern u8 challengeCaptainCharIDs[];

extern u8 CharacterHandFiles[];
extern u8 HandPoseEventSetFiles[];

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
Vec lbl_2_data_13310 = {0.0f, 0.0f, 0.0f};
DrawCallbackNode lbl_2_data_1331C = {2, fn_2_481B8};
ParticleBurstParams lbl_2_data_13324 = {
    NULL, 4, 20, 80000, 30000,
    {78000, 60, 10, 109000, 101000, 0, 60, 0xC35000, 0, 0, 0},
    0xFFFFFF00, {0, 75000, 0}
};
ParticleBurstParams *lbl_2_data_13374 = &lbl_2_data_13324;

// Number of saved lineup slots whose charID equals the argument.
static inline s32 savedLineupCountOf(s32 charID) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
        if (lbl_2_bss_1A8248->savedLineup[k].charID == charID) {
            count++;
        }
    }
    return count;
}

#define STAR_SCRATCH_SENTINEL 0x2710

// Character lists and (key, charID) sort pairs in the menus work area behind lbl_2_bss_1A824C
// (full byte offsets). The sort pairs start at 0x197450; entry 0 is the insertion sort's scratch slot.
#define LIST_A(i) (((s16 *)lbl_2_bss_1A824C)[0x1977A2 / 2 + (i)])
#define LIST_B(i) (((s16 *)lbl_2_bss_1A824C)[0x19780E / 2 + (i)])
#define LIST_C(i) (((s16 *)lbl_2_bss_1A824C)[0x197818 / 2 + (i)])
#define PAIR_KEY(i) (((s32 *)lbl_2_bss_1A824C)[0x197450 / 4 + 2 * (i)])
#define PAIR_VALUE(i) (((s32 *)lbl_2_bss_1A824C)[0x197454 / 4 + 2 * (i)])
#define SORTED_KEY(i) (((s32 *)lbl_2_bss_1A824C)[0x197458 / 4 + 2 * (i)]) /* PAIR_KEY(i + 1) */
#define SORTED_VALUE(i) (((s32 *)lbl_2_bss_1A824C)[0x19745C / 4 + 2 * (i)])

int fn_2_44E2C(int charIdx) {
    CharStaticIndex *cs = &characterStaticIndexes[charIdx];
    if (cs->hasOwnStarMissions == TRUE) {
        u8 row;
        u8 *rowPtr = &cs->requirementRow;
        StarMissionRequirement *req;
        s32 count = 0;
        s32 j;

        row = *rowPtr;
        req = starMissionRequirementsTable[row];
        for (j = 0; j < STAR_MISSIONS_PER_CHARACTER; j++, req++) {
            if (req->type != STAR_MISSION_TYPE_NONE) {
                count++;
            }
        }
        *rowPtr = row; /* the original writes the row back unchanged */
        return count;
    }
    return 0;
}

void fn_2_44504(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 appended;

    // List A: every candidate character, STAR_SCRATCH_SENTINEL for an empty slot.
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        LIST_A(i) = STAR_SCRATCH_SENTINEL;
    }
    for (i = 0; i < 5; i++) {
        LIST_B(i) = CHAR_ID_NONE;
        LIST_C(i) = CHAR_ID_NONE;
    }
    // Recruited characters other than the captain's character.
    n = challenge_countRecruitedCharacters();
    k = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if ((s32)(&lbl_2_bss_1A8248->characters[i])->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED &&
            i != challengeCaptainCharIDs[lbl_2_bss_1A8248->captain]) {
            LIST_A(k) = i;
            k++;
        }
    }
    // Saved lineup characters that are secondary variants, while there is room.
    appended = 0;
    for (j = 0; j < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); j++) {
        if (n + appended < 0x20) {
            s16 charID = lbl_2_bss_1A8248->savedLineup[j].charID;
            if (lbl_2_bss_1A8248->characters[charID].variantClassification == CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT) {
                LIST_A(k) = charID;
                k++;
                appended++;
            }
        }
    }
    // Entries whose scout flag record has _2 == 4 move to list C.
    m = 0;
    for (i = 0; i < k; i++) {
        s16 v = LIST_A(i);
        if (v != STAR_SCRATCH_SENTINEL && (s32)lbl_2_bss_1A8248->characters[v].scoutFlagPointer->_2 == 4) {
            LIST_C(m) = v;
            m++;
            LIST_A(i) = STAR_SCRATCH_SENTINEL;
        }
    }
    // With at least 10 recruits, entries whose record has _3 == 1 move to list B.
    if (n >= 10) {
        m = 0;
        for (i = 0; i < k; i++) {
            s16 v = LIST_A(i);
            if (v != STAR_SCRATCH_SENTINEL && (s32)lbl_2_bss_1A8248->characters[v].scoutFlagPointer->_3 == 1) {
                LIST_B(m) = v;
                m++;
                LIST_A(i) = STAR_SCRATCH_SENTINEL;
            }
        }
    }
    // Sort pairs (scout _2, charID); slot 0 is the insertion sort's scratch slot.
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS + 1; i++) {
        PAIR_KEY(i) = STAR_SCRATCH_SENTINEL;
        PAIR_VALUE(i) = STAR_SCRATCH_SENTINEL;
    }
    m = 0;
    for (i = 0; i < k + 1; i++) {
        if (LIST_A(i) != STAR_SCRATCH_SENTINEL) {
            SORTED_KEY(m) = (s8)lbl_2_bss_1A8248->characters[LIST_A(i)].scoutFlagPointer->_2;
            SORTED_VALUE(m) = LIST_A(i);
        } else {
            SORTED_KEY(m) = STAR_SCRATCH_SENTINEL;
            SORTED_VALUE(m) = STAR_SCRATCH_SENTINEL;
        }
        m++;
    }
    fn_2_44414((SortEntry *)(lbl_2_bss_1A824C + 0x197450));
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        LIST_A(i) = CHAR_ID_NONE;
    }
    // List A = the sorted characters.
    k = 0;
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if (SORTED_VALUE(i) != STAR_SCRATCH_SENTINEL) {
            LIST_A(k) = SORTED_VALUE(i);
            k++;
        }
    }
    // Petey always takes slot 2 of list C.
    for (i = 0; i < 5; i++) {
        if (LIST_C(i) == CHAR_ID_PETEY) {
            s16 tmp = LIST_C(2);
            LIST_C(2) = LIST_C(i);
            LIST_C(i) = tmp;
        }
    }
}

void fn_2_44414(SortEntry *entries) {
    s32 i;
    for (i = 1; i <= NUM_CHOOSABLE_CHARACTERS; i++) {
        SortEntry tmp = entries[i];
        s32 j = i - 1;
        entries[0] = tmp;
        while (tmp.key < entries[j].key) {
            entries[j + 1] = entries[j];
            j--;
        }
        entries[j + 1] = tmp;
    }
}

BOOL fn_2_44368(void) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
        s32 id = lbl_2_bss_1A8248->savedLineup[k].charID;
        if (id == CHAR_ID_TOAD_RED || (u32)(id - CHAR_ID_TOAD_BLUE) <= CHAR_ID_TOAD_GREEN - CHAR_ID_TOAD_BLUE || id == CHAR_ID_TOAD_PURPLE) {
            count++;
        }
    }
    return (count >= 5) ? TRUE : FALSE;
}

BOOL fn_2_442E8(void) {
    s32 k;
    s32 count = 0;

    for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
        s32 id = lbl_2_bss_1A8248->savedLineup[k].charID;
        if (id == CHAR_ID_MARIO || id == CHAR_ID_LUIGI) {
            count++;
        }
    }
    return (count == 2) ? TRUE : FALSE;
}

BOOL fn_2_44238(int charID) {
    return (savedLineupCountOf(charID) != 0) ? TRUE : FALSE;
}

void fn_2_44184(void) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
        if (lbl_2_bss_1A8248->savedLineup[k].charID == CHAR_ID_KOOPA_GREEN) {
            count++;
        }
    }
    if (count == 0) {
        *((u8 *)lbl_2_bss_1A8248 + 0x44F7) = 1;
    }
}

void fn_2_44014(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s16, STAR_MISSION_TYPE) type;
    s16 entry;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    entry = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_UNK_58 && lbl_2_bss_1A8248->_43C2[entry] == TRUE &&
                        lbl_2_bss_1A8248->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void fn_2_43E8C(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_UNK_59 && lbl_2_bss_1A824C[0x1978F4] == TRUE &&
                        lbl_2_bss_1A8248->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
    lbl_2_bss_1A824C[0x1978F4] = FALSE;
}

void fn_2_439D0(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 target;
    E(s32, CHALLENGE_CAPTAIN) requiredCaptain;
    s32 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    requiredCaptain = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].flags;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type == STAR_MISSION_TYPE_NONE ||
                        character->inGameMissionTracker[mission].starMissionStatus != STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        continue;
                    }
                    switch (type) {
                    case 61:
                        if (lbl_2_bss_1A8248->captain == requiredCaptain && lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 60:
                        if (lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 69:
                        if (lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 66:
                        if ((s8)lbl_2_bss_1A8248->_44F3[0x44F7 - 0x44F3] == 0) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 62:
                        if (fn_2_44368() == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 63:
                        if (lbl_2_bss_1A8248->captain == target && (s8)lbl_2_bss_1A8248->_44F3[0x44F6 - 0x44F3] == 0 &&
                            lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 64:
                        if (fn_2_442E8() == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 67:
                        if (fn_2_44238(charID) == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    case 68:
                        if (fn_2_44238(charID) == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
                            character->inGameMissionTracker[mission].starMissionStatus =
                                STAR_MISSION_TRACKING_COMPLETED_SAVED;
                        }
                        break;
                    }
                }
            }
        }
    }
}

void fn_2_4358C(void) {
    GameInitVariables *settings = &g_d_GameSettings;
    ChallengeTrackingStruct *character;
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 k;
    s32 target;
    s32 count;
    s32 minLevel;
    E(s32, CHAR_ID) player;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    if (type == STAR_MISSION_TYPE_NONE ||
                        character->inGameMissionTracker[mission].starMissionStatus != STAR_MISSION_TRACKING_NOT_COMPLETED) {
                        continue;
                    }
                    if (*(s16 *)(lbl_2_bss_1A823C + 0x30) == 3) {
                        switch (type) {
                        case STAR_MISSION_TYPE_UNK_73:
                            if ((s8)lbl_2_bss_1A824C[0x197843] == 0 && lbl_2_bss_1A8248->opponentCaptain == target &&
                                lbl_2_bss_1A8248->difficulty >= minLevel) {
                                count = 0;
                                for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
                                    if (lbl_2_bss_1A8248->savedLineup[k].charID == charID) {
                                        count++;
                                    }
                                }
                                if (count > 0) {
                                    character->inGameMissionTracker[mission].starMissionStatus =
                                        STAR_MISSION_TRACKING_COMPLETED_SAVED;
                                }
                            }
                            break;
                        case 66:
                            count = 0;
                            for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
                                if (lbl_2_bss_1A8248->savedLineup[k].charID == CHAR_ID_KOOPA_GREEN &&
                                    lbl_2_bss_1A8248->difficulty >= minLevel) {
                                    count++;
                                }
                            }
                            if (count == 0) {
                                lbl_2_bss_1A8248->_44F3[0x44F7 - 0x44F3] = TRUE;
                            }
                            break;
                        }
                    } else if (*(s16 *)(lbl_2_bss_1A823C + 0x30) == 5) {
                        player = settings->_36;
                        if (type == STAR_MISSION_TYPE_UNK_65 && (s8)lbl_2_bss_1A824C[0x197843] == 0 && player == charID &&
                            lbl_2_bss_1A8248->difficulty >= minLevel) {
                            if (!(character->_8 & (1 << lbl_2_bss_1A8248->_4420[0]))) {
                                character->_8 |= 1 << lbl_2_bss_1A8248->_4420[0];
                            }
                            if (character->_8 == 0x1F) {
                                character->inGameMissionTracker[mission].starMissionStatus =
                                    STAR_MISSION_TRACKING_COMPLETED_SAVED;
                            }
                        }
                    } else if (*(s16 *)(lbl_2_bss_1A823C + 0x30) == 4) {
                        if (type == STAR_MISSION_TYPE_UNK_72 && (s8)lbl_2_bss_1A824C[0x197843] == 0 &&
                            lbl_2_bss_1A8248->difficulty >= minLevel &&
                            challenge_isCharRecruited(CHAR_ID_BOWSERJR) == FALSE) {
                            count = 0;
                            for (k = 0; k < (s32)ARRAY_COUNT(lbl_2_bss_1A8248->savedLineup); k++) {
                                if (lbl_2_bss_1A8248->savedLineup[k].charID == charID) {
                                    count++;
                                }
                            }
                            if (count > 0) {
                                character->inGameMissionTracker[mission].starMissionStatus =
                                    STAR_MISSION_TRACKING_COMPLETED_SAVED;
                            }
                        }
                    }
                    if (type == STAR_MISSION_TYPE_UNK_71 && challenge_hasRecruitedEnoughNonBowserCharacters() == TRUE &&
                        lbl_2_bss_1A8248->difficulty >= minLevel &&
                        target == lbl_2_bss_1A8248->captain) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void fn_2_43404(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 target;
    s32 minLevel;
    s32 coins;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    target = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].target;
                    minLevel = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[0];
                    coins = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission]._6[1];
                    if (type != STAR_MISSION_TYPE_NONE &&
                        character->inGameMissionTracker[mission].starMissionStatus == STAR_MISSION_TRACKING_NOT_COMPLETED &&
                        type == STAR_MISSION_TYPE_UNK_70 && lbl_2_bss_1A8248->captain == target &&
                        lbl_2_bss_1A8248->_43BC >= coins * 100 && lbl_2_bss_1A8248->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].starMissionStatus = STAR_MISSION_TRACKING_COMPLETED_SAVED;
                    }
                }
            }
        }
    }
}

void fn_2_432EC(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    E(s32, STAR_MISSION_TYPE) type;
    s32 mode;
    s32 minStars;
    s32 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < 0) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (mode == 1 && fn_8006CDC0(charID) >= minStars && lbl_2_bss_1A8248->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

void fn_2_430F4(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s16 minLevel;
    s16 minStars;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    if (mode != -1 && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case 2:
                            if (lbl_2_bss_1A8248->difficulty >= minStars) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 21:
                            if (fn_2_44238(minStars) == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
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

void fn_2_42FC8(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minLevel;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    if (mode != -1 && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE &&
                        mode == 1 && fn_8006CDC0(charID) >= minStars && lbl_2_bss_1A8248->difficulty >= minLevel) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < 0) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

void fn_2_42EB0(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s32 minStars;
    E(s32, STAR_MISSION_TYPE) type;
    s32 mode;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    if (mode != -1 && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE &&
                        mode == 18 && lbl_2_bss_1A8248->difficulty >= minStars &&
                        lbl_2_bss_1A8248->_4423[0x442A - 0x4423] == TRUE) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                    if (type != STAR_MISSION_TYPE_NONE && character->inGameMissionTracker[mission].starMissionStatus < 0) {
                        character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                    }
                }
            }
        }
    }
}

void fn_2_42BE8(void) {
    E(int, CHAR_ID) charID;
    s32 mission;
    s16 mode;
    E(s16, STAR_MISSION_TYPE) type;
    s16 minStars;
    s16 minLevel;
    s16 difficulty;
    ChallengeTrackingStruct *character;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (characterStaticIndexes[charID].hasOwnStarMissions == TRUE) {
            character = &lbl_2_bss_1A8248->characters[charID];
            if ((s8)character->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
                for (mission = 0; mission < STAR_MISSIONS_PER_CHARACTER; mission++) {
                    type = starMissionRequirementsTable[characterStaticIndexes[charID].requirementRow][mission].type;
                    mode = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].mode;
                    minStars = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minStars;
                    minLevel = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission].minScoutRow;
                    difficulty = starMissionDisplayRules[characterStaticIndexes[charID].requirementRow][mission]._8;
                    if (mode != -1 && (s8)character->inGameMissionTracker[mission].shownOnPauseMenu == FALSE) {
                        switch (mode) {
                        case 1:
                            if (fn_8006CDC0(charID) >= minStars && lbl_2_bss_1A8248->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 22:
                            if (challenge_isCharRecruited(minStars) == TRUE && lbl_2_bss_1A8248->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 24:
                            if (lbl_2_bss_1A8248->_4423[0x4426 - 0x4423] != 0 && lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= minLevel) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 25:
                            if ((lbl_2_bss_1A8248->_4423[0x4426 - 0x4423] & (1 << minLevel)) &&
                                lbl_2_bss_1A8248->captain == minStars &&
                                lbl_2_bss_1A8248->difficulty >= difficulty) {
                                character->inGameMissionTracker[mission].shownOnPauseMenu = TRUE;
                            }
                            break;
                        case 26:
                            if (fn_2_44238(minStars) == TRUE && lbl_2_bss_1A8248->opponentCaptain == minLevel &&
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
