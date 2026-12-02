#include "game/rep_940.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"

#include "game/gap_9CD90.h"
#include "game/gap_1658F0.h"
#include "game/rep_1838.h"
#include "game/rep_1200.h"
#include "game/rep_720.h"

extern u8 lbl_3_data_190C[][6];
extern u8 lbl_3_data_1880[8];
extern u8 lbl_3_data_1888[2][4][4];
extern u8 lbl_3_data_18A8[3][4];
extern u8 lbl_3_data_18B4[4][4];
extern u8 lbl_3_data_18C4[5][4];
extern s8 lbl_3_data_18D8[];
extern u8 lbl_3_data_18DC[4];
extern u8 lbl_3_data_18E0[4][4];
extern f32 lbl_3_data_18F0[7];
extern u8 lbl_3_data_1924[4][4];
extern s16 lbl_3_data_1934[4];

static const f32 lbl_3_rodata_990 = 0.0f;

// .text:0x00020CEC size:0x164 mapped:0x8065FD80
s32 fn_3_20CEC(f32 rate) {
    f32 dx;
    s32 frames;

    if (g_Ball.pitchHangtimeCounter <= 1) {
        return 0;
    }
    if (lbl_3_rodata_990 == rate) {
        return 0;
    }
    dx = g_AiLogic.aiPitchCurveEndingX - g_Pitcher.pitchXPosition2;
    if (g_AiLogic.pitchAIDelayCurveStart != 0) {
        frames = g_Pitcher.frameWhenUnhittable - g_Ball.pitchHangtimeCounter;
        if (frames <= 0) {
            return 0;
        }
        rate *= frames / 2 * frames;
        if (dx < lbl_3_rodata_990) {
            if (-dx < rate) {
                return 0;
            }
        } else if (dx < rate) {
            return 0;
        }
        g_AiLogic.pitchAIDelayCurveStart = 0;
    }
    if (dx > 0.03f) {
        if (g_AiLogic.aiPitchDirectionInput == -1) {
            return 0;
        }
        g_AiLogic.aiPitchDirectionInput = 1;
        return 1;
    } else if (dx < -0.03f) {
        if (g_AiLogic.aiPitchDirectionInput == 1) {
            return 0;
        }
        g_AiLogic.aiPitchDirectionInput = -1;
        return -1;
    }
    return 0;
}

extern f32 lbl_3_data_4474[4];
// .text:0x00020E50 size:0x9C mapped:0x8065FEE4
/* The CPU update inlines this movement; the standalone copy uses a different register layout. */
static inline void approachPitchLocation(void) {
    f32 diff;

    if (g_Pitcher.currentStateFrameCounter < 30) {
        return;
    }
    if (g_AiLogic.aIMoundLocationX == g_Pitcher.pitcher.x) {
        return;
    }
    diff = g_AiLogic.aIMoundLocationX - g_Pitcher.pitcher.x;
    if (diff > 0.0f) {
        if (diff <= lbl_3_data_4474[2]) {
            g_Pitcher.pitcher.x = g_AiLogic.aIMoundLocationX;
        } else {
            g_Pitcher.pitcher.x += lbl_3_data_4474[2];
        }
    } else {
        if (diff >= -lbl_3_data_4474[2]) {
            g_Pitcher.pitcher.x = g_AiLogic.aIMoundLocationX;
        } else {
            g_Pitcher.pitcher.x -= lbl_3_data_4474[2];
        }
    }
}

void fn_3_20E50(void) {
    f32 diff;

    if (g_Pitcher.currentStateFrameCounter < 30) {
        return;
    }
    if (g_AiLogic.aIMoundLocationX == g_Pitcher.pitcher.x) {
        return;
    }
    diff = g_AiLogic.aIMoundLocationX - g_Pitcher.pitcher.x;
    if (diff > 0.0f) {
        if (diff <= lbl_3_data_4474[2]) {
            g_Pitcher.pitcher.x = g_AiLogic.aIMoundLocationX;
        } else {
            g_Pitcher.pitcher.x += lbl_3_data_4474[2];
        }
    } else {
        if (diff >= -lbl_3_data_4474[2]) {
            g_Pitcher.pitcher.x = g_AiLogic.aIMoundLocationX;
        } else {
            g_Pitcher.pitcher.x -= lbl_3_data_4474[2];
        }
    }
}

// .text:0x00020EEC size:0xC4 mapped:0x8065FF80
/* The position picker also has a separately compiled entry point below. */
static inline void chooseMoundLocation(void) {
    s32 pick;
    f32 left, right, step, index;

    if (g_AiLogic.pitcherAIPitchDownTheMiddleInd != 0) {
        g_AiLogic.aIMoundLocationX = 0.0f;
    } else {
        pick = fn_3_9E5A0(lbl_3_data_190C[g_Pitcher.charClass], 6);
        if (pick != 5) {
            left = lbl_3_data_4474[0];
            g_AiLogic.aIMoundLocationIndex = pick;
            right = lbl_3_data_4474[1];
            index = (f32)pick;
            step = right + -left;
            step /= 5.0f;
            g_AiLogic.aIMoundLocationX = step * index + left;
        }
    }
}

void fn_3_20EEC(void) {
    s32 pick;
    f32 left, right, step, index;

    if (g_AiLogic.pitcherAIPitchDownTheMiddleInd != 0) {
        g_AiLogic.aIMoundLocationX = 0.0f;
    } else {
        pick = fn_3_9E5A0(lbl_3_data_190C[g_Pitcher.charClass], 6);
        if (pick != 5) {
            left = lbl_3_data_4474[0];
            g_AiLogic.aIMoundLocationIndex = pick;
            right = lbl_3_data_4474[1];
            index = (f32)pick;
            step = right + -left;
            step /= 5.0f;
            g_AiLogic.aIMoundLocationX = step * index + left;
        }
    }
}

// .text:0x00020FB0 size:0x2F0 mapped:0x80660044
void fn_3_20FB0(void) {
    s32 zone;
    s32 tries;
    s32 choice;
    s32 i;
    s32 threshold;
    if (g_AiLogic.aiPitchCurveType == 0) {
        g_AiLogic.aiPitchCurveType = 3;
        if (g_AiLogic.pitcherAIPitchDownTheMiddleInd) {
            g_AiLogic.aiPitchCurveType = 1;
        }
    }
    if (g_AiLogic.aiPitchCurveType == 1) {
        g_AiLogic.aiPitchCurveEndingX = lbl_3_rodata_990;
    } else if (g_AiLogic.aiPitchCurveType == 2) {
        g_AiLogic.aiPitchCurveEndingX = 0.01f * RandomInt_Game_Range(-10, 10);
    } else if (g_AiLogic.aiPitchCurveType == 3) {
        tries = 0;
        if (RandomInt_Game(100) < lbl_3_data_18DC[g_AiLogic._49]) {
            for (;;) {
                zone = g_AiLogic.aIMoundLocationIndex + RandomInt_Game(3);
                if (g_AiLogic.aIPitchDesiredEndingLocIndex != zone || tries >= 2) {
                    break;
                }
                tries++;
            }
        } else {
            for (;;) {
                choice = RandomInt_Game(4);
                for (i = 0; i < 7; i++) {
                    if (i == g_AiLogic.aIMoundLocationIndex || i == g_AiLogic.aIMoundLocationIndex + 1 || i == g_AiLogic.aIMoundLocationIndex + 2) {
                        continue;
                    }
                    if (choice == 0) {
                        break;
                    }
                    choice--;
                }
                zone = i;
                if (g_AiLogic.aIPitchDesiredEndingLocIndex != zone || tries >= 2) {
                    break;
                }
                tries++;
            }
        }
        g_AiLogic.aIPitchDesiredEndingLocIndex = zone;
        g_AiLogic.aiPitchCurveEndingX = lbl_3_data_18F0[zone];
    }
    g_AiLogic.pitchAIDelayCurveStart = 0;
    threshold = lbl_3_data_18E0[g_Pitcher.charClass][g_AiLogic._49];
    if (threshold < RandomInt_Game(100)) {
        g_AiLogic.pitchAIDelayCurveStart = 1;
    }
}

// .text:0x000212A0 size:0x30C mapped:0x80660334
void fn_3_212A0(void) {
    s32 chance;
    s32 useStar;
    u8 stars;
    g_AiLogic.aIPitchType = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        return;
    }
    if (!g_d_GameSettings.minigamesEnabled && (stars = g_GameLogic.TeamStars[g_GameLogic.teamFielding]) != 0) {
        useStar = 0;
        /* The retail comparison uses the addresses of the two team records. */
        if (g_Scores.highscore >= g_Scores.threshold &&
            &g_Scores.team[g_GameLogic.awayTeamBattingInd_battingTeam] > &g_Scores.team[g_GameLogic.homeTeamBattingInd_fieldingTeam] &&
            g_Strikes.outs >= 2) {
            useStar = 1;
        } else if (g_Scores.highscore >= g_Scores._padAB && g_Scores.unkAD && g_Strikes.outs >= 2) {
            useStar = 1;
        } else if (g_RunningLogic.basesOccupied == 0x101 || g_RunningLogic.basesOccupied == 0x1101 || g_RunningLogic.basesOccupied == 0x1111) {
            useStar = 1;
        }
        if (useStar) {
            chance = lbl_3_data_18C4[stars - 1][g_AiLogic._49];
            if (g_AiLogic.nStarPitchesThrownThisAB != 0) {
                chance += lbl_3_data_18D8[0];
            } else if (g_Strikes.strikes != 0) {
                chance += g_Strikes.strikes * lbl_3_data_18D8[1];
            }
            if (RandomInt_Game(100) < chance) {
                g_AiLogic.aIPitchType = 2;
                g_Pitcher.starPitchInd = 1;
                return;
            }
        }
    }
    if (g_RunningLogic.unk0 == 1 || g_RunningLogic.unk0 == 0x1101 || g_RunningLogic.unk0 == 0x1111 || g_RunningLogic.unk0 == 0x1001) {
        chance = lbl_3_data_1888[0][g_Pitcher.charClass][g_AiLogic._49];
    } else {
        chance = lbl_3_data_1888[1][g_Pitcher.charClass][g_AiLogic._49];
    }
    if (RandomInt_Game(100) < chance) {
        g_AiLogic.aIPitchType = 1;
        if (RandomInt_Game(100) < lbl_3_data_18B4[g_Pitcher.charClass][g_AiLogic._49]) {
            g_AiLogic.aIPitchType = 3;
            g_Pitcher.TypeOfPitch = 2;
        } else {
            chance = lbl_3_data_18A8[g_Strikes.strikes][g_AiLogic._49];
            if (RandomInt_Game(100) < chance) {
                g_AiLogic.aIPerfectCharge = 1;
            }
        }
    }
}

// .text:0x000215AC size:0x1BC mapped:0x80660640
void fn_3_215AC(void) {
    if (g_Pitcher.currentStateFrameCounter == 1) {
        chooseMoundLocation();
    }
    approachPitchLocation();
    if (g_Pitcher.currentStateFrameCounter >= g_AiLogic.AIFrameToBeginPitch && g_Batter.beginningOfABAnimationOccuring == 0) {
        fn_3_212A0();
        fn_3_20FB0();
        fn_3_750C4(2);
        g_Stats.unk38 = 1;
    }
}

// .text:0x00021768 size:0x238 mapped:0x806607FC
void fn_3_21768(void) {
    s32 chance;
    g_AiLogic.pitcherAIPitchDownTheMiddleInd = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_BATTING) {
            g_AiLogic.pitcherAIPitchDownTheMiddleInd = 1;
        } else if (g_Practice.practiceType_2 == PRACTICE_TYPE_FIELDING) {
            g_AiLogic.pitcherAIPitchDownTheMiddleInd = 1;
        } else if (g_Practice.practiceType_2 == PRACTICE_TYPE_BASERUNNING) {
            g_AiLogic.pitcherAIPitchDownTheMiddleInd = 1;
        } else if (g_Practice.practiceLevel == 4) {
            g_AiLogic.pitcherAIPitchDownTheMiddleInd = 1;
        }
    }
    if (g_AiLogic.pitcherAIPitchDownTheMiddleInd) {
        g_AiLogic.aiPitchCurveEndingX = lbl_3_rodata_990;
    }
    g_AiLogic._49 = lbl_3_data_1880[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam]];
    if (g_AiLogic.pitcherAIPitchDownTheMiddleInd) {
        g_AiLogic.AIFrameToBeginPitch = lbl_3_data_1934[2];
    } else {
        g_AiLogic.AIFrameToBeginPitch = RandomInt_Game_Range(lbl_3_data_1934[0], lbl_3_data_1934[1]);
    }
    if (!g_d_GameSettings.exhibitionMatchInd && lbl_3_common_bss_37400.unk46 && g_Pitcher.nPitchesThisAB == 0) {
        g_AiLogic.AIFrameToBeginPitch = lbl_3_data_1934[1] + 60;
    }
    if (!g_AiLogic.pitcherAIPitchDownTheMiddleInd) {
        g_AiLogic.aIPitcherPickOffInd = 0;
        if (g_RunningLogic.basesOccupied != 1 && g_RunningLogic.basesOccupied != 0x1111) {
            if (g_AiLogic.always0_AIPickoffRelated) {
                chance = 5;
            } else {
                chance = lbl_3_data_1924[g_Pitcher.charClass][g_AiLogic._49];
            }
            if (RandomInt_Game(100) < chance) {
                g_AiLogic.aIPitcherPickOffInd = 1;
            }
        }
    }
    g_AiLogic.aiPitchCurveType = 0;
    g_AiLogic.aiPitchDirectionInput = 0;
    g_AiLogic.pitchAIDelayCurveStart = 0;
    g_AiLogic.aIPerfectCharge = 0;
}

// .text:0x000219A0 size:0x2C mapped:0x80660A34
void fn_3_219A0(void) {
    // The float reference must come first to trigger the lis r3, rodata@ha
    f32 val = lbl_3_rodata_990;

    g_AiLogic.nStarPitchesThrownThisAB = 0;
    g_AiLogic.aIMoundLocationX = val;
    g_AiLogic.aIMoundLocationIndex = 2;
    g_AiLogic.always0_AIPickoffRelated = 0;
}
