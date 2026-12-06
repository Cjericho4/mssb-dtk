# Unassigned gap 0x80040FE0-0x8004207C (save/roster code)

No unit owns this range yet; see the open lead in `docs/splits.md`. This file
keeps drafts of the gap's functions until a unit takes them, so they are not
lost. Move each draft into that unit's `.c` and delete this file once the gap
is split.

| function | status | pct |
|---|---|---|
| fn_800415A8 | pending | 95.8% (built as a one-function unit 0x800415A8-0x8004207C, commit 8b56df67) |

`fn_800415A8`: challenge CPU roster auto-fill. The 95.8% was measured with the
unit boundary at 0x800415A8, which is not evidence for that boundary; re-measure
once the real unit exists.

```c
#include "Unknown/File_0x80047ce0.h"
#include "Unknown/mb_subfunc.h"
#include "game/UnknownHomes_Game.h"
#include "game/challenge/challenge_state.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"

#define ROSTER_SLOT_EMPTY 0x36

extern s16 variantPairs[][5];
extern s8 lbl_80108FF8[][5];

void fn_800415A8(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 tableIdx;
    s16 col;
    s16 charID;
    u8 count;
    u8 hasEmpty;
    u8 start;
    u8* roster = (u8*)&cursorPositions;
    u8* p;
    u8* q;
    u8* r;
    CharacterStats* src;
    CharacterStats* dst;
    ChallengeTrackingStruct* ch;

    start = 0;
    count = 0;
    for (i = 0, p = roster; i < 9; i++, p++) {
        if ((s8)p[0xB] == ROSTER_SLOT_EMPTY) {
            hasEmpty = TRUE;
        }
    }
    if (hasEmpty) {
        for (i = 0, p = roster; i < 9; i++, p++) {
            for (col = 1; col < 5; col++) {
                charID = fn_80067AC8((s8)p[0xB], col);
                if (charID == -1) {
                    break;
                }
                for (j = 0, q = roster; j < 9; j++, q++) {
                    if ((s8)q[0xB] == ROSTER_SLOT_EMPTY && charID != -1) {
                        for (k = 0, r = roster; k < 9; k++, r++) {
                            if ((s8)r[0xB] == charID) {
                                count++;
                            }
                        }
                        if (count < 2) {
                            cursorPositions.roster.rosterCharID[1][j] = charID;
                            Static_Stats_Tables.charOnCharacterGridSelected[charID] = 1;
                        }
                        count = 0;
                        break;
                    }
                }
            }
        }

        hasEmpty = FALSE;
        for (i = 0, p = roster; i < 9; i++, p++) {
            if ((s8)p[0xB] == ROSTER_SLOT_EMPTY) {
                hasEmpty = TRUE;
                break;
            }
        }
        if (hasEmpty) {
            while (TRUE) {
                col = 1;
                i = start;
                ch = &g_Challenge.characters[i];
                for (; i < NUM_CHOOSABLE_CHARACTERS; i++, ch++) {
                    if ((s32)ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM) {
                        charID = fn_80067AC8(i, col);
                        for (j = 0, q = roster; j < 9; j++, q++) {
                            if (charID == (s8)q[0xB]) {
                                col++;
                                if (col > 5) {
                                    col = 1;
                                    goto next_char;
                                }
                                charID = fn_80067AC8(i, col);
                            }
                        }
                        if (charID != -1) {
                            for (k = 0; k < 9; k++) {
                                if (charID == variantPairs[k][0]) {
                                    charID = -1;
                                }
                            }
                        }
                        start = i;
                        if (charID != -1) {
                            break;
                        }
                    }
                next_char:;
                }
                if (i == NUM_CHOOSABLE_CHARACTERS) {
                    start = 0;
                    break;
                }
                for (j = 0, q = roster; j < 9; j++, q++) {
                    if ((s8)q[0xB] == ROSTER_SLOT_EMPTY) {
                        cursorPositions.roster.rosterCharID[1][j] = charID;
                        Static_Stats_Tables.charOnCharacterGridSelected[charID] = 1;
                        goto retry_bj;
                    }
                }
                hasEmpty = FALSE;
                for (j = 0, q = roster; j < 9; j++, q++) {
                    if ((s8)q[0xB] == ROSTER_SLOT_EMPTY) {
                        hasEmpty = TRUE;
                        break;
                    }
                }
                if (!hasEmpty) {
                    goto copy_roster;
                }
                break;
            retry_bj:;
            }

            while (TRUE) {
                i = start;
                ch = &g_Challenge.characters[i];
                for (; i < NUM_CHOOSABLE_CHARACTERS; i++, ch++) {
                    if (ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED &&
                        Static_Stats_Tables.charOnCharacterGridSelected[i] == 0) {
                        for (tableIdx = 0; tableIdx < 10; tableIdx++) {
                            if (i == lbl_80108FF8[tableIdx][0]) {
                                if (tableIdx < 7) {
                                    if (Static_Stats_Tables.charOnCharacterGridSelected[lbl_80108FF8[tableIdx][0]] == 0) {
                                        charID = fn_80067AC8(i, 0);
                                    } else {
                                        charID = -1;
                                    }
                                } else {
                                    charID = i;
                                }
                                break;
                            }
                        }
                        if (tableIdx == 10) {
                            charID = -1;
                        }
                        if (charID != -1) {
                            start = i;
                            break;
                        }
                    }
                }
                if (i == NUM_CHOOSABLE_CHARACTERS) {
                    break;
                }
                for (j = 0, q = roster; j < 9; j++, q++) {
                    if ((s8)q[0xB] == ROSTER_SLOT_EMPTY) {
                        cursorPositions.roster.rosterCharID[1][j] = charID;
                        Static_Stats_Tables.charOnCharacterGridSelected[charID] = 1;
                        goto retry_recruited;
                    }
                }
                hasEmpty = FALSE;
                for (j = 0, q = roster; j < 9; j++, q++) {
                    if ((s8)q[0xB] == ROSTER_SLOT_EMPTY) {
                        hasEmpty = TRUE;
                        break;
                    }
                }
                if (!hasEmpty) {
                    goto copy_roster;
                }
                break;
            retry_recruited:;
            }

            count = 0;
            for (i = 0, p = roster; i < 9; i++, p++) {
                for (col = 1; col < 5; col++) {
                    charID = fn_80067AC8((s8)p[0xB], col);
                    if (charID == -1) {
                        break;
                    }
                    for (j = 0, q = roster; j < 9; j++, q++) {
                        if ((s8)q[0xB] == ROSTER_SLOT_EMPTY && charID != -1) {
                            for (k = 0, r = roster; k < 9; k++, r++) {
                                if ((s8)r[0xB] == charID) {
                                    count++;
                                }
                            }
                            if (count < 4) {
                                cursorPositions.roster.rosterCharID[1][j] = charID;
                                Static_Stats_Tables.charOnCharacterGridSelected[charID] = 1;
                            }
                            count = 0;
                            break;
                        }
                    }
                }
            }
        }
    }

copy_roster:
    for (i = 0, p = roster; i < 9; i++, p++) {
        s32 id = (s8)p[0xB];
        src = &Static_Stats_Tables.characterStats[id / 9][id % 9];
        dst = &inMemRoster[1][i];

        memcpy(&dst->stats, &src->stats, 0x1E);
        dst->stats.CharID = src->stats.CharID;
        dst->stats.FieldingArm = src->stats.FieldingArm;
        dst->stats.BattingStance = src->stats.BattingStance;
        memcpy(&dst->stats.SlapContactSize, &src->stats.SlapContactSize, 2);
        memcpy(&dst->stats.SlapHitPower, &src->stats.SlapHitPower, 2);
        dst->stats.BuntingContactSize = src->stats.BuntingContactSize;
        dst->stats.HitTrajectoryPushPull = src->stats.HitTrajectoryPushPull;
        dst->stats.HitTrajectoryHighLow = src->stats.HitTrajectoryHighLow;
        dst->stats.Speed = src->stats.Speed;
        dst->stats.ThrowingArm = src->stats.ThrowingArm;
        dst->stats.CharacterClass = src->stats.CharacterClass;
        dst->stats.Weight = src->stats.Weight;
        dst->stats.Captain = src->stats.Captain;
        dst->stats.CaptainStarHitPitch = src->stats.CaptainStarHitPitch;
        memcpy(&dst->stats.NonCaptainStarSwing, &src->stats.NonCaptainStarSwing, 2);
        dst->stats.FieldingStats = src->stats.FieldingStats;
        memcpy(&dst->stats.BattingStatBar, &src->stats.BattingStatBar, 4);
        memcpy(&dst->chemistry, &src->chemistry, sizeof(ChemistryTable));
        dst->BytesAfterChemistry[0] = src->BytesAfterChemistry[0];
        dst->UnusedShorts[0] = src->UnusedShorts[0];
        dst->UnusedShorts[1] = src->UnusedShorts[1];
        dst->UnusedShorts[2] = src->UnusedShorts[2];
        dst->UnusedShorts[3] = src->UnusedShorts[3];
        dst->UnusedShorts[4] = src->UnusedShorts[4];
        dst->UnusedShorts[5] = src->UnusedShorts[5];
        dst->UnusedShorts[6] = src->UnusedShorts[6];
        dst->UnusedShorts[7] = src->UnusedShorts[7];
        dst->UnusedShorts[8] = src->UnusedShorts[8];
        dst->UnusedShorts[9] = src->UnusedShorts[9];
        dst->UnusedShorts[10] = src->UnusedShorts[10];
        dst->UnusedShorts[11] = src->UnusedShorts[11];
        dst->UnusedShorts[12] = src->UnusedShorts[12];
        dst->UnusedShorts[13] = src->UnusedShorts[13];
        dst->UnusedShorts[14] = src->UnusedShorts[14];
        dst->UnusedShorts[15] = src->UnusedShorts[15];
        dst->UnusedShorts[16] = src->UnusedShorts[16];
        dst->UnusedShorts[17] = src->UnusedShorts[17];
        dst->UnusedShorts[18] = src->UnusedShorts[18];
        dst->UnusedShorts[19] = src->UnusedShorts[19];
        dst->UnusedShorts[20] = src->UnusedShorts[20];
    }
}
```
