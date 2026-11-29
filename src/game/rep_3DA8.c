#include "game/rep_3DA8.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/gap_1658F0.h"
#include "menus/gap_3C03C.h"

// .text:0x0016230C size:0xA48 mapped:0x807A13A0
void fn_3_16230C(void) {
    return;
}


// .text:0x001637EC size:0x15C mapped:0x807A2880
void fn_3_1637EC(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    u8 difficulty;
    u8 captain;
    s32 i;
    s8 flags;
    s32 j;
    ChallengeTrackingStruct* m;
    tracker = &starMissionCompletionTracker;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (j = 0; j < 9; j++) {
        if (ids[j] != -1) {
            m = &tracker->missions[ids[j]];
            flags = m->scoutFlagPointer->flags[difficulty][captain];
            if (flags != 0 && (s8)m->scoutFlagsAchieved < flags) {
                m->scoutFlagsAchieved = flags;
            }
        }
    }
}

// .text:0x00163948 size:0x134 mapped:0x807A29DC
BOOL fn_3_163948(void) {
    s16 ids[9];
    ScoutFlagPair* pairs;
    s32 i;
    BOOL ret;
    s32 j;
    pairs = lbl_3_common_bss_37400.scoutFlags;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    ret = FALSE;
    for (j = 0; j < 9; j++) {
        if (ids[j] != -1) {
            if (pairs[j].newFlags != 0 && pairs[j].oldFlags < pairs[j].newFlags) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

// .text:0x00163A7C size:0x158 mapped:0x807A2B10
BOOL fn_3_163A7C(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    Bss37400Item* bss;
    InMemBatterType* batter;
    InMemPitcherType* pitcher;
    u8 captain;
    u8 difficulty;
    s32 i;
    s32 charID;
    BOOL ret;
    s32 j;
    tracker = &starMissionCompletionTracker;
    bss = &lbl_3_common_bss_37400;
    batter = &g_Batter;
    pitcher = &g_Pitcher;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    if (bss->unk46 == 2) {
        charID = pitcher->charID;
    } else if (bss->unk46 == 1) {
        charID = batter->charID;
    }
    for (j = 0; j < 9; j++) {
        if (charID == ids[j]) {
            if (tracker->missions[ids[j]].scoutFlagPointer->flags[difficulty][captain] != 0) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

// .text:0x00163BD4 size:0x160 mapped:0x807A2C68
BOOL fn_3_163BD4(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    u8 captain;
    u8 difficulty;
    s32 i;
    s8 flags;
    BOOL ret;
    s32 j;
    ChallengeTrackingStruct* m;
    tracker = &starMissionCompletionTracker;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    ret = FALSE;
    for (j = 0; j < 9; j++) {
        if (ids[j] != -1) {
            m = &tracker->missions[ids[j]];
            flags = m->scoutFlagPointer->flags[difficulty][captain];
            if (flags != 0 && (s8)m->scoutFlagsAchieved < flags) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

// .text:0x00163D34 size:0x160 mapped:0x807A2DC8
void fn_3_163D34(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    ScoutFlagPair* pairs;
    u8 captain;
    u8 difficulty;
    s32 i;
    s32 j;
    ChallengeTrackingStruct* m;
    tracker = &starMissionCompletionTracker;
    pairs = lbl_3_common_bss_37400.scoutFlags;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (j = 0; j < 9; j++) {
        if (ids[j] != -1) {
            m = &tracker->missions[ids[j]];
            if (m->scoutFlagPointer->flags[difficulty][captain] != 0) {
                pairs[j].oldFlags = m->scoutFlagsAchieved;
                pairs[j].newFlags = m->scoutFlagPointer->flags[difficulty][captain];
            }
        }
    }
}

/* Records of 15 bytes in the DOL, indexed here by lbl_3_common_bss_37400.unk46. */
typedef struct Rep3DA8Entry {
    u8 _pad0[0x9];
    /* 0x9 */ s8 unk9;
    u8 _padA[0x5];
} Rep3DA8Entry;
extern Rep3DA8Entry lbl_80109420[];

// .text:0x0016440C size:0x148 mapped:0x807A34A0
// Fills the scout-flag record of the acting character (the pitcher when unk46 is 2, the batter
// when it is 1): the flags it holds, the flags on offer and its character id. Only the first
// record filled gets the table value; the following ones get 0.
void fn_3_16440C(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    Bss37400Item* bss;
    InMemBatterType* batter;
    InMemPitcherType* pitcher;
    u8 captain;
    u8 difficulty;
    s32 value;
    s32 i;
    s32 charID;
    s32 j;
    s8 flags;
    ChallengeTrackingStruct* m;
    tracker = &starMissionCompletionTracker;
    bss = &lbl_3_common_bss_37400;
    batter = &g_Batter;
    pitcher = &g_Pitcher;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    value = lbl_80109420[bss->unk46].unk9;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    if (bss->unk46 == 2) {
        charID = pitcher->charID;
    } else if (bss->unk46 == 1) {
        charID = batter->charID;
    }
    for (j = 0; j < 9; j++) {
        if (charID == ids[j]) {
            m = &tracker->missions[ids[j]];
            flags = m->scoutFlagPointer->flags[difficulty][captain];
            if (flags != 0) {
                bss->unk12[j].unk1 = flags;
                bss->unk12[j].unk0 = m->scoutFlagsAchieved;
                bss->unk12[j].unk2 = value;
                value = 0;
                bss->unk12[j].unk3 = 1;
                bss->unk12[j].unk4 = ids[j];
            }
        }
    }
}

// .text:0x00164554 size:0x110 mapped:0x807A35E8
// Adds each filled record's table value to its character's achieved scout flags, capped at the
// flags on offer for the current difficulty and captain.
void fn_3_164554(void) {
    s16 ids[9];
    ChallengeSaveData* tracker;
    Bss37400Item* bss;
    u8 captain;
    u8 difficulty;
    s32 i;
    s32 j;
    ChallengeTrackingStruct* m;
    tracker = &starMissionCompletionTracker;
    bss = &lbl_3_common_bss_37400;
    captain = tracker->challengeCaptain;
    difficulty = tracker->challengeDifficulty;
    for (i = 0; i < 9; i++) {
        ids[i] = inMemRoster[1][i].stats.CharID;
    }
    for (j = 0; j < 9; j++) {
        /* FAKEMATCH: the (s32) cast gives the target's `lbz; cmpwi` for this u8 compare */
        if (ids[j] != -1 && (s32)bss->unk12[j].unk3 == 1) {
            m = &tracker->missions[ids[j]];
            if (m->scoutFlagPointer->flags[difficulty][captain] != 0) {
                m->scoutFlagsAchieved += bss->unk12[j].unk2;
                if ((s8)m->scoutFlagsAchieved > m->scoutFlagPointer->flags[difficulty][captain]) {
                    m->scoutFlagsAchieved = m->scoutFlagPointer->flags[difficulty][captain];
                }
            }
        }
    }
}

// .text:0x00162080 size:0x28C mapped:0x807A1114
// Advances the in-game star missions of the scouting player's pitcher (when fielding) and batter
// (when batting): mission kinds 2, 11 and 12 count events up to the mission's threshold, kind 3
// collects one bit for a star pitch and one for a star swing; a finished mission is set to -1.
void fn_3_162080(void) {
    /* Non-matching (93 lines, same control flow). The target keeps `done` in r31 and reads
       starPitchType and ChargePitchType once before the kind loop (r9, r11); u8 locals for them
       take saved registers or add pointer temporaries. It also stores -1 with `li r0, -1`
       (here 0xFF: the status field may be s8), reads the threshold as 0x2(slot) without a
       second pointer, compares `cmpw id, kind`, and loads the lbl_800E8558 address first. */
    Bss37400Item* bss = &lbl_3_common_bss_37400;
    ChallengeTrackingStruct* m;
    MenusLineupSlot* slot;
    s32 i;
    s32 kind;
    BOOL done;

    if (bss->playerIndex == g_GameLogic.teamFielding) {
        m = &starMissionCompletionTracker.missions[lbl_800E8558[g_Pitcher.charID].baseCharID];
        slot = lbl_80109AE8[lbl_800E8558[g_Pitcher.charID].uniqueIdx];
        for (i = 0; i < 10; i++) {
            if ((s8)m->inGameMissionTracker[i].starMissionStatus >= 0) {
                done = FALSE;
                if (slot[i].id == 3) {
                    if (g_Pitcher.starPitchType != 0) {
                        m->inGameMissionTracker[i].starMissionStatus |= 1;
                        if ((s32)m->inGameMissionTracker[i].starMissionStatus == 0x11) {
                            m->inGameMissionTracker[i].starMissionStatus = -1;
                        }
                    }
                } else {
                    for (kind = 4; kind < 13; kind++) {
                        if (slot[i].id == kind) {
                            switch (kind) {
                            case 11:
                                if (g_Pitcher.starPitchType != 0) {
                                    m->inGameMissionTracker[i].starMissionStatus++;
                                    if ((s8)m->inGameMissionTracker[i].starMissionStatus >= slot[i].type) {
                                        done = TRUE;
                                    }
                                }
                                break;
                            case 12:
                                if (g_Pitcher.ChargePitchType == 3) {
                                    m->inGameMissionTracker[i].starMissionStatus++;
                                    if ((s8)m->inGameMissionTracker[i].starMissionStatus >= slot[i].type) {
                                        done = TRUE;
                                    }
                                }
                                break;
                            }
                            if (done) {
                                m->inGameMissionTracker[i].starMissionStatus = -1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bss->playerIndex == g_GameLogic.teamBatting) {
        m = &starMissionCompletionTracker.missions[lbl_800E8558[g_Batter.charID].baseCharID];
        slot = lbl_80109AE8[lbl_800E8558[g_Batter.charID].uniqueIdx];
        for (i = 0; i < 10; i++) {
            if ((s8)m->inGameMissionTracker[i].starMissionStatus >= 0) {
                if (slot[i].id == 3 && g_Ball.currentStarSwing2 != 0) {
                    m->inGameMissionTracker[i].starMissionStatus |= 0x10;
                    if ((s32)m->inGameMissionTracker[i].starMissionStatus == 0x11) {
                        m->inGameMissionTracker[i].starMissionStatus = -1;
                    }
                }
                if (slot[i].id == 2 && (g_GameLogic.IsStarChance == 3 || g_GameLogic.stadiumStarObtained != 0)) {
                    m->inGameMissionTracker[i].starMissionStatus++;
                    if ((s8)m->inGameMissionTracker[i].starMissionStatus >= slot[i].type) {
                        m->inGameMissionTracker[i].starMissionStatus = -1;
                    }
                }
            }
        }
    }
}
