#include "game/rep_8C8.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_1838.h"
#include "game/gap_9CD90.h"
#include "game/gap_AC9F8.h"
#include "game/gap_E587C.h"

extern u8 lbl_3_data_193C[8];
extern u8 lbl_3_data_1944[3][4][6];
extern u8 lbl_3_data_198C[4][5][2];
extern u8 lbl_3_data_19B4[4][4];
extern u8 lbl_3_data_1A14[4][3];
extern u8 lbl_3_data_1A20[4];
extern u8 lbl_3_data_1C08[][2];
extern u8 lbl_3_data_1C0C[];
extern u8 lbl_3_data_1C10[][4];
extern u8 lbl_3_data_1B50[4][2][9];
extern u8 lbl_3_data_1B98[4][4];
extern u8 lbl_3_data_1BA8[4];
extern s8 lbl_3_data_1BAC[2][4][2];
extern s8 lbl_3_data_1BBC[4][2];
extern s8 lbl_3_data_1BC4[4][2];
extern s8 lbl_3_data_1BCC[4][2];
extern u8 lbl_3_data_1BD4[4];
extern u8 lbl_3_data_1BD8[4][3];
extern u8 lbl_3_data_1BE4[4][3];
extern u8 lbl_3_data_1BF0[2][4][3];
extern u8 lbl_3_data_1A40[6][4];
extern u8 lbl_3_data_1A58[3][4][4];
extern f32 lbl_3_data_1A88[4][2];
extern f32 lbl_3_data_1AA8;
extern f32 lbl_3_data_5EB8[3];
extern f32 lbl_3_data_1A0C[2];
extern u8 lbl_3_data_1ADC[4][4];
extern u8 lbl_3_data_1AEC[2][3][4][4];
extern u8 lbl_3_data_1B4C[];
extern u8 lbl_3_data_19C4[8];
extern u8 lbl_3_data_1C90[8];
extern u8 lbl_3_data_1C98[2][5][3][4];
extern f32 lbl_3_data_1D10[6];
extern s16 lbl_3_data_4B90[4];
extern f32 lbl_3_data_19CC[4];
extern f32 lbl_3_data_4474[4];
extern u8 lbl_3_data_1AAC[4];
extern u8 lbl_3_data_1AB0[4][3];
extern f32 lbl_3_data_19DC[5][2];
extern f32 lbl_3_data_1A04[2];
extern u8 lbl_3_data_1A24[4];
extern u8 lbl_3_data_1A28[4][5];
extern u8 lbl_3_data_1A3C[4];
extern u8 lbl_3_data_1ABC[2][4][4];

// .text:0x0001E4B8 size:0x26C mapped:0x8065D54C
#define CHOOSE_STEAL() do { \
    s32 difficulty; \
    s32 roll; \
    s32 occupied; \
    s32 pitch; \
    s32 runner; \
    f32 chance; \
    g_AiLogic.batterAIStealIndicator = 0; \
    roll = RandomInt_Game(100); \
    difficulty = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]; \
    if (roll < lbl_3_data_1C90[difficulty]) { \
        g_AiLogic.batterAIStealingStartFrame = lbl_3_data_4B90[2] - 1; \
    } else { \
        g_AiLogic.batterAIStealingStartFrame = lbl_3_data_4B90[3] - 1; \
    } \
    pitch = g_Pitcher.nPitchesThisAB; \
    if (pitch > 2) { \
        pitch = 2; \
    } \
    occupied = g_RunningLogic.basesOccupied; \
    if (occupied & 0x100) { \
        if (occupied & 0x1000) { \
            return; \
        } \
        chance = lbl_3_data_1C98[1][difficulty][pitch][g_Runners[2].characterClass]; \
        runner = 2; \
    } else if (occupied & 0x10) { \
        chance = lbl_3_data_1C98[1][difficulty][pitch][g_Runners[1].characterClass]; \
        runner = 1; \
    } else { \
        return; \
    } \
    chance *= lbl_3_data_1D10[g_Batter.characterClass]; \
    if (g_Strikes.balls == 3) { \
        chance *= lbl_3_data_1D10[4]; \
    } \
    if (g_Runners[runner].speed >= 50) { \
        chance *= lbl_3_data_1D10[5] * ((g_Runners[runner].speed - 50) / 10) + 1.0f; \
    } \
    if (RandomInt_Game(100) < (s32)chance) { \
        g_AiLogic.batterAIStealIndicator = 1; \
    } \
} while (0)

static inline void chooseSteal(void) {
    CHOOSE_STEAL();
}

void fn_3_1E4B8(void) {
    CHOOSE_STEAL();
}

#undef CHOOSE_STEAL

// .text:0x0001E724 size:0xD0 mapped:0x8065D7B8
static inline BOOL shouldShowStandardBunt(void) {
    if (g_AiLogic.batterAIBuntInd != 1) {
        return FALSE;
    }
    if (g_AiLogic.aISwingDecisionRelated_noSwingOverride != 0) {
        return FALSE;
    }
    if (g_Ball.pitchHangtimeCounter <= 0) {
        return TRUE;
    }
    if (g_Pitcher.framesUntilBallReachesBatterZ == g_AiLogic.batterAIZPosition && fn_3_1E7F4() == FALSE) {
        g_AiLogic.aISwingDecisionRelated_noSwingOverride = 1;
        return FALSE;
    }
    return TRUE;
}

static inline BOOL shouldShowBunt(void) {
    if (g_GameLogic.secondaryGameMode == 13) {
        if (fn_3_B0CF4()) {
            return TRUE;
        }
        return FALSE;
    }
    return shouldShowStandardBunt();
}

BOOL fn_3_1E724(void) {
    if (g_GameLogic.secondaryGameMode == 13) {
        return fn_3_B0CF4() != 0;
    }
    return shouldShowStandardBunt();
}

// .text:0x0001E7F4 size:0x2B4 mapped:0x8065D888
BOOL fn_3_1E7F4(void) {
    s32 location;
    s32 zone;
    s32 chance;
    if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WALUIGI) {
        location = 0;
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_PEACH || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_DAISY) {
        location = 0;
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_MARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_LUIGI) {
        location = 0;
    } else {
        for (zone = 0; zone < 4; zone++) {
            if (g_Pitcher.pitchXPosition < lbl_3_data_19CC[zone]) {
                break;
            }
        }
        if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
            zone = 4 - zone;
        }
        if (zone == 1 || zone == 3) {
            location = 1;
        } else if (zone == 2) {
            location = 0;
        } else {
            location = 2;
        }
        if (g_AiLogic.batterAIBuntInd != 1) {
            if (g_AiLogic.aIBatterTrackingCode || location == 0 || g_AiLogic.lastPitchBallLocZone == zone) {
                if (!g_AiLogic.batterAISwingEarly1OrLate2) {
                    chance = lbl_3_data_1ADC[1][g_AiLogic.aIBatterDifficulty];
                } else {
                    chance = lbl_3_data_1ADC[3][g_AiLogic.aIBatterDifficulty];
                }
            } else {
                if (!g_AiLogic.batterAISwingEarly1OrLate2) {
                    chance = lbl_3_data_1ADC[0][g_AiLogic.aIBatterDifficulty];
                } else {
                    chance = lbl_3_data_1ADC[2][g_AiLogic.aIBatterDifficulty];
                }
            }
            if (RandomInt_Game(100) >= chance) {
                return FALSE;
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        chance = lbl_3_data_1AEC[1][location][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
    } else {
        chance = lbl_3_data_1AEC[0][location][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
    }
    if (g_AiLogic.batterAIBuntInd == 1) {
        chance += lbl_3_data_1B4C[0];
    } else if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_STAR) {
        chance += lbl_3_data_1B4C[1];
    }
    return RandomInt_Game(100) < chance;
}

// .text:0x0001EAA8 size:0x53C mapped:0x8065DB3C
void fn_3_1EAA8(void) {
    s32 offset, timing, swing, index;
    s32 first, second;
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_BUNT) {
        return;
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_SLAP) {
        offset = fn_3_9E5A0(lbl_3_data_1B50[g_AiLogic.aIBatterDifficulty][0], 9);
        swing = 0;
    } else {
        offset = fn_3_9E5A0(lbl_3_data_1B50[g_AiLogic.aIBatterDifficulty][1], 9);
        swing = 1;
    }
    g_AiLogic.frameToStartSwing = g_Pitcher.framesUntilBallReachesBatterZ + g_Ball.pitchHangtimeCounter - swingSoundFrame[swing][1];
    g_AiLogic.aIDesiredFrameToSwing = g_AiLogic.frameToStartSwing;
    offset += g_AiLogic.frameToStartSwing;
    g_AiLogic.frameToStartSwing = offset - 4;
    if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BOWSER || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BOWSERJR) {
        if (RandomInt_Game(100) >= lbl_3_data_1BD4[g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.frameToStartSwing += g_Pitcher.bulletPitchLoopFrames;
        }
    }
    if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_MARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_LUIGI) {
        timing = RandomInt_Game_Range(lbl_3_data_1BC4[g_AiLogic.aIBatterDifficulty][0], lbl_3_data_1BC4[g_AiLogic.aIBatterDifficulty][1]);
        if (timing > 5) {
            timing = 5;
        }
        g_AiLogic.frameToStartSwing += timing;
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_PEACH || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_DAISY) {
        g_AiLogic.frameToStartSwing += RandomInt_Game_Range(lbl_3_data_1BBC[g_AiLogic.aIBatterDifficulty][0], lbl_3_data_1BBC[g_AiLogic.aIBatterDifficulty][1]);
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_YOSHI || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BIRDO) {
        g_AiLogic.frameToStartSwing += RandomInt_Game_Range(lbl_3_data_1BCC[g_AiLogic.aIBatterDifficulty][0], lbl_3_data_1BCC[g_AiLogic.aIBatterDifficulty][1]);
    } else if (!g_AiLogic.batterAISwingEarly1OrLate2) {
        if (RandomInt_Game(100) < lbl_3_data_1B98[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.frameToStartSwing += lbl_3_data_1BA8[g_AiLogic.aIBatterDifficulty];
        }
    } else {
        s8 (*ranges)[2] = lbl_3_data_1BAC[g_AiLogic.batterAISwingEarly1OrLate2 != 1];
        timing = RandomInt_Game_Range(ranges[g_AiLogic.aIBatterDifficulty][0], ranges[g_AiLogic.aIBatterDifficulty][1]);
        g_AiLogic.frameToStartSwing += timing;
    }
    g_AiLogic.batterAILeftRightInput = fn_3_9E5A0(lbl_3_data_1BD8[g_Batter.characterClass], 3);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        first = g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[1]];
        second = g_Minigame.minigameFielderIndex[g_Minigame.players.fielderRosterIDs[2]];
        if (g_Fielders[first].pos[0] < 0.0f && g_Fielders[second].pos[0] < 0.0f) {
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAILeftRightInput = 0;
            } else {
                g_AiLogic.batterAILeftRightInput = 2;
            }
        } else if (g_Fielders[first].pos[0] > 0.0f && g_Fielders[second].pos[0] > 0.0f) {
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAILeftRightInput = 2;
            } else {
                g_AiLogic.batterAILeftRightInput = 0;
            }
        } else {
            index = fn_3_E587C();
            if (index >= 4) {
                if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                    g_AiLogic.batterAILeftRightInput = 0;
                } else {
                    g_AiLogic.batterAILeftRightInput = 2;
                }
            } else if (index != 3 && index >= 0) {
                if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                    g_AiLogic.batterAILeftRightInput = 2;
                } else {
                    g_AiLogic.batterAILeftRightInput = 0;
                }
            }
        }
    } else if (g_Strikes.outs <= 1 && (g_RunningLogic.basesOccupied & 0x1000) && g_AiLogic.aIBatterDifficulty >= 1) {
        if (g_Batter.characterClass == CHARACTER_CLASS_POWER) {
            g_AiLogic.batterAIUpDownInput = fn_3_9E5A0(lbl_3_data_1BF0[0][g_AiLogic.aIBatterDifficulty], 3);
        } else {
            g_AiLogic.batterAIUpDownInput = fn_3_9E5A0(lbl_3_data_1BF0[1][g_AiLogic.aIBatterDifficulty], 3);
        }
    } else {
        g_AiLogic.batterAIUpDownInput = fn_3_9E5A0(lbl_3_data_1BE4[g_Batter.characterClass], 3);
    }
}

// .text:0x0001EFE4 size:0x1E8 mapped:0x8065E078
BOOL fn_3_1EFE4(void) {
    s32 swingFrame;
    s32 remaining;
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_BUNT) {
        return FALSE;
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_CHARGE) {
        if (g_AiLogic._70 && g_AiLogic.lastPitchType != 0xFF) {
            s32 windup = g_Pitcher.windupFramesByPitchType[2 - g_AiLogic.lastPitchType];
            swingFrame = windup + g_AiLogic.lastPitchFramesUntilPitchGetsToBatter;
            swingFrame -= lbl_3_data_19C4[4];
        } else {
            swingFrame = g_Pitcher.curvePitchWindupFrames + 20;
        }
        remaining = swingFrame - g_Pitcher.pitchTotalTimeCounter;
        remaining -= g_Batter.frameFullyCharged;
        if (remaining <= 0 || g_Pitcher.windupCountdownUntilBallReleased < 8) {
            g_Batter.chargeStatus = CHARGE_SWING_STAGE_CHARGEUP;
            g_Batter.hitGeneralType = BAT_CONTACT_TYPE_CHARGE;
        }
    }
    if (g_Ball.pitchHangtimeCounter <= 0) {
        return FALSE;
    }
    if (g_AiLogic.batterAISwingInd) {
        return FALSE;
    }
    if (g_GameLogic.secondaryGameMode == 13) {
        fn_3_B0D2C();
    } else {
        if (g_AiLogic.aISwingDecisionRelated_noSwingOverride) {
            return FALSE;
        }
        if (g_Ball.pitchHangtimeCounter == 1) {
            fn_3_1EAA8();
        }
        if (g_Pitcher.framesUntilBallReachesBatterZ == g_AiLogic.batterAIZPosition && !fn_3_1E7F4()) {
            g_AiLogic.someNotAISwingInd = 1;
        }
        if (g_Ball.pitchHangtimeCounter == g_AiLogic.frameToStartSwing + 1 && g_AiLogic.frameToStartSwing && !g_AiLogic.someNotAISwingInd) {
            g_AiLogic.batterAISwingInd = 1;
        }
    }
    return g_AiLogic.batterAISwingInd != 0;
}

// .text:0x0001F1CC size:0x184 mapped:0x8065E260
void fn_3_1F1CC(void) {
    AIStruct* ai = &g_AiLogic;
    f32 offset;
    f32 x;

    if (ai->batterAIInd10_relatedToBoxPosPrePitch == 3) {
        ai->batterAIDesiredXPosInBox = ai->boxHorizontalPoint;
        return;
    }
    if (g_Batter.characterClass == 2) {
        if (ai->batterAIInd10_relatedToBoxPosPrePitch == 1) {
            return;
        }
        if (ai->batterAIInd10_relatedToBoxPosPrePitch == 2 && ai->_6B != 0) {
            ai->_6B--;
            return;
        }
        g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(lbl_3_data_19DC[0][0], lbl_3_data_19DC[4][1]);
        offset = RandomF32_Game_Range(lbl_3_data_1A04[1], lbl_3_data_1A04[0] + lbl_3_data_1A04[0]);
        if (RandomInt_Game(2) != 0) {
            g_AiLogic.batterAIDesiredXPosInBox += offset;
        } else {
            g_AiLogic.batterAIDesiredXPosInBox -= offset;
        }
        if (g_AiLogic.batterAIDesiredXPosInBox < -lbl_3_data_1A04[0]) {
            g_AiLogic.batterAIDesiredXPosInBox = -lbl_3_data_1A04[0];
        } else if (g_AiLogic.batterAIDesiredXPosInBox > lbl_3_data_1A04[0]) {
            g_AiLogic.batterAIDesiredXPosInBox = lbl_3_data_1A04[0];
        }
        ai->batterAIInd10_relatedToBoxPosPrePitch = 1;
        g_AiLogic._6B = RandomInt_Game(45) + 15;
    } else if (ai->batterAIInd10_relatedToBoxPosPrePitch == 0) {
        x = RandomF32_Game_Range(lbl_3_data_19DC[ai->batterAIInd9PrincessStarHit + 1][0], lbl_3_data_19DC[ai->batterAIInd9PrincessStarHit + 1][1]);
        ai->batterAIInd10_relatedToBoxPosPrePitch = 1;
        g_AiLogic.batterAIDesiredXPosInBox = x;
    }
}

// .text:0x0001F350 size:0x128 mapped:0x8065E3E4
static inline void guessPitchZone(void) {
    if (g_Pitcher.windupCountdownUntilBallReleased != lbl_3_data_1A3C[g_AiLogic.aIBatterDifficulty]) {
        return;
    }
    if (g_AiLogic.lastPitchBallLocZone != 0xFF &&
        RandomInt_Game(100) < lbl_3_data_1A24[g_Batter.characterClass]) {
        g_AiLogic.batterAI_GuessedPitchLocZone = g_AiLogic.lastPitchBallLocZone;
        if (g_AiLogic.batterAI_GuessedPitchLocZone == 0) {
            g_AiLogic.batterAI_GuessedPitchLocZone = 1;
        } else if (g_AiLogic.batterAI_GuessedPitchLocZone == 4) {
            g_AiLogic.batterAI_GuessedPitchLocZone = 3;
        }
    } else {
        g_AiLogic.batterAI_GuessedPitchLocZone = fn_3_9E5A0(lbl_3_data_1A28[g_Batter.characterClass], 5);
    }
    g_AiLogic.batterAIDesiredXPosInBox =
        RandomF32_Game_Range(lbl_3_data_19DC[g_AiLogic.batterAI_GuessedPitchLocZone][0],
                             lbl_3_data_19DC[g_AiLogic.batterAI_GuessedPitchLocZone][1]);
    g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 1;
}

void fn_3_1F350(void) {
    guessPitchZone();
}

// .text:0x0001F478 size:0x520 mapped:0x8065E50C
void fn_3_1F478(void) {
    s32 middle = 0;
    s32 chance;
    s32 zone;
    f32 step, edge, x;
    if (g_Ball.pitchHangtimeCounter < g_AiLogic.batterAIInd8_FrameBtwn10And16) {
        guessPitchZone();
    } else if (g_Ball.pitchHangtimeCounter == g_AiLogic.batterAIInd8_FrameBtwn10And16) {
        if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WALUIGI) {
            g_AiLogic._73 = RandomInt_Game(2);
            chance = lbl_3_data_1A40[5][g_AiLogic.aIBatterDifficulty];
        } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_PEACH || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_DAISY) {
            g_AiLogic.batterAITrackBallPoorlyOffset = RandomF32_Game_Range(-lbl_3_data_1AA8, lbl_3_data_1AA8);
            g_AiLogic.aIBatterTrackingCode = 2;
            return;
        } else if (g_Pitcher.pitchXPosition2 >= lbl_3_data_19CC[1] && g_Pitcher.pitchXPosition2 < lbl_3_data_19CC[2]) {
            chance = lbl_3_data_1A40[4][g_AiLogic.aIBatterDifficulty];
            middle = 1;
        } else {
            chance = lbl_3_data_1A40[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        }
        if (RandomInt_Game(100) >= chance) {
            return;
        }
        step = (lbl_3_data_4474[1] - lbl_3_data_4474[0]) / 5.0f;
        edge = lbl_3_data_4474[0] + step;
        for (zone = 0; zone < 4; zone++) {
            if (g_Pitcher.pitcher.x < edge) {
                break;
            }
            edge += step;
        }
        if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WALUIGI) {
            chance = lbl_3_data_1A58[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else if (middle) {
            chance = lbl_3_data_1A58[2][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else if (g_AiLogic.lastPitchMoundZone == zone) {
            chance = lbl_3_data_1A58[1][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else {
            chance = lbl_3_data_1A58[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        }
        if (RandomInt_Game(100) < chance) {
            g_AiLogic.batterAITrackBallPoorlyOffset = RandomF32_Game_Range(lbl_3_data_1A88[g_AiLogic.aIBatterDifficulty][0], lbl_3_data_1A88[g_AiLogic.aIBatterDifficulty][1]);
            if (RandomInt_Game(2)) {
                g_AiLogic.batterAITrackBallPoorlyOffset = -g_AiLogic.batterAITrackBallPoorlyOffset;
            }
            g_AiLogic.aIBatterTrackingCode = 1;
        } else {
            g_AiLogic.aIBatterTrackingCode = 2;
            g_AiLogic.batterAITrackBallPoorlyOffset = 0.0f;
        }
    } else if (g_AiLogic.aIBatterTrackingCode != 0) {
        if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_PEACH || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_DAISY) {
            g_AiLogic.batterAIDesiredXPosInBox = g_AiLogic.batterAITrackBallPoorlyOffset;
        } else {
            x = g_Pitcher.pitchXPosition;
            if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_WALUIGI) {
                if (g_Pitcher.warioWaluStarPitchRightLeft == 0) {
                    x += lbl_3_data_5EB8[0];
                } else {
                    x -= lbl_3_data_5EB8[0];
                }
                if (!g_AiLogic._73) {
                    x = -x;
                }
            }
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAIDesiredXPosInBox = -x - g_AiLogic.batterAITrackBallPoorlyOffset;
            } else {
                g_AiLogic.batterAIDesiredXPosInBox = x + g_AiLogic.batterAITrackBallPoorlyOffset;
            }
        }
    }
}

// .text:0x0001F998 size:0x3F4 mapped:0x8065EA2C
void fn_3_1F998(void) {
    BatterReachStruct* hitbox = &BatterHitbox[g_Batter.charID];
    f32* movement = lbl_3_data_1A0C;
    f32 spread;
    if (g_GameLogic.secondaryGameMode == 13) {
        return;
    }
    if (g_Pitcher.windupCountdownUntilBallReleased <= lbl_3_data_1A3C[g_AiLogic.aIBatterDifficulty]) {
        fn_3_1F478();
    } else if (g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch == 3) {
        g_AiLogic.batterAIDesiredXPosInBox = g_AiLogic.boxHorizontalPoint;
    } else if (g_Batter.characterClass == CHARACTER_CLASS_SPEED) {
        if (g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch != 1) {
            if (g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch == 2 && g_AiLogic._6B) {
                g_AiLogic._6B--;
            } else {
                g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(lbl_3_data_19DC[0][0], lbl_3_data_19DC[4][1]);
                spread = RandomF32_Game_Range(lbl_3_data_1A04[1], lbl_3_data_1A04[0] + lbl_3_data_1A04[0]);
                if (RandomInt_Game(2)) {
                    g_AiLogic.batterAIDesiredXPosInBox += spread;
                } else {
                    g_AiLogic.batterAIDesiredXPosInBox -= spread;
                }
                if (g_AiLogic.batterAIDesiredXPosInBox < -lbl_3_data_1A04[0]) {
                    g_AiLogic.batterAIDesiredXPosInBox = -lbl_3_data_1A04[0];
                } else if (g_AiLogic.batterAIDesiredXPosInBox > lbl_3_data_1A04[0]) {
                    g_AiLogic.batterAIDesiredXPosInBox = lbl_3_data_1A04[0];
                }
                g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 1;
                g_AiLogic._6B = RandomInt_Game(45) + 15;
            }
        }
    } else if (g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch == 0) {
        g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(lbl_3_data_19DC[g_AiLogic.batterAIInd9PrincessStarHit + 1][0],
            lbl_3_data_19DC[g_AiLogic.batterAIInd9PrincessStarHit + 1][1]);
        g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 1;
    }
    if (g_AiLogic.batterAIDesiredXPosInBox < g_AiLogic.boxHorizontalPoint) {
        g_AiLogic.batterAIBoxPosXVelo -= movement[1];
        if (g_AiLogic.batterAIBoxPosXVelo < -movement[0]) {
            g_AiLogic.batterAIBoxPosXVelo = -movement[0];
        }
        g_AiLogic.boxHorizontalPoint += g_AiLogic.batterAIBoxPosXVelo;
        if (g_AiLogic.batterAIDesiredXPosInBox > g_AiLogic.boxHorizontalPoint) {
            g_AiLogic.boxHorizontalPoint = g_AiLogic.batterAIDesiredXPosInBox;
        }
    } else if (g_AiLogic.batterAIDesiredXPosInBox > g_AiLogic.boxHorizontalPoint) {
        g_AiLogic.batterAIBoxPosXVelo += movement[1];
        if (g_AiLogic.batterAIBoxPosXVelo > movement[0]) {
            g_AiLogic.batterAIBoxPosXVelo = movement[0];
        }
        g_AiLogic.boxHorizontalPoint += g_AiLogic.batterAIBoxPosXVelo;
        if (g_AiLogic.batterAIDesiredXPosInBox < g_AiLogic.boxHorizontalPoint) {
            g_AiLogic.boxHorizontalPoint = g_AiLogic.batterAIDesiredXPosInBox;
        }
    } else {
        g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 2;
        g_AiLogic.batterAIBoxPosXVelo = 0.0f;
    }
    if (g_AiLogic.boxHorizontalPoint < hitbox->HorizontalRangeNear) {
        g_AiLogic.boxHorizontalPoint = hitbox->HorizontalRangeNear;
    }
    if (g_AiLogic.boxHorizontalPoint > hitbox->HorizontalRangeFar) {
        g_AiLogic.boxHorizontalPoint = hitbox->HorizontalRangeFar;
    }
    if (g_AiLogic.batterAIDesiredZPosInBox < g_AiLogic.boxVerticalPoint) {
        g_AiLogic.batterAIBoxPosZVelo -= movement[1];
        if (g_AiLogic.batterAIBoxPosZVelo < -movement[0]) {
            g_AiLogic.batterAIBoxPosZVelo = -movement[0];
        }
        g_AiLogic.boxVerticalPoint += g_AiLogic.batterAIBoxPosZVelo;
        if (g_AiLogic.batterAIDesiredZPosInBox > g_AiLogic.boxVerticalPoint) {
            g_AiLogic.boxVerticalPoint = g_AiLogic.batterAIDesiredZPosInBox;
        }
    } else if (g_AiLogic.batterAIDesiredZPosInBox > g_AiLogic.boxVerticalPoint) {
        g_AiLogic.batterAIBoxPosZVelo += movement[1];
        if (g_AiLogic.batterAIBoxPosZVelo > movement[0]) {
            g_AiLogic.batterAIBoxPosZVelo = movement[0];
        }
        g_AiLogic.boxVerticalPoint += g_AiLogic.batterAIBoxPosZVelo;
        if (g_AiLogic.batterAIDesiredZPosInBox < g_AiLogic.boxVerticalPoint) {
            g_AiLogic.boxVerticalPoint = g_AiLogic.batterAIDesiredZPosInBox;
        }
    } else {
        g_AiLogic.batterAIBoxPosZVelo = 0.0f;
    }
    if (g_AiLogic.boxVerticalPoint < hitbox->VerticalRangeFront) {
        g_AiLogic.boxVerticalPoint = hitbox->VerticalRangeFront;
    }
    if (g_AiLogic.boxVerticalPoint > hitbox->VerticalRangeBack) {
        g_AiLogic.boxVerticalPoint = hitbox->VerticalRangeBack;
    }
    g_Batter.batPosition2.x = g_AiLogic.boxHorizontalPoint;
    g_Batter.batPosition2.z = g_AiLogic.boxVerticalPoint;
    g_Batter.batterPos.x = g_Batter.batPosition2.x + hitbox->batOffsetFromBatterX;
    g_Batter.batterPos.z = g_Batter.batPosition2.z + hitbox->batOffsetFromBatterZ;
    if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
        g_Batter.batterPos.x = -g_Batter.batterPos.x;
    }
}

// .text:0x0001FD8C size:0x1BC mapped:0x8065EE20
void batterAIControlled(void) {
    if (!g_Batter.swingInd && g_Batter.buntStatus == BUNT_STATUS_NONE && fn_3_1EFE4()) {
        g_Batter.swingInd = 1;
        g_Batter.framesSinceStartOfSwing = 0;
    }
    if (!g_Batter.swingInd && g_Batter.buntStatus != BUNT_STATUS_STRIKE) {
        fn_3_1F998();
    }
    if (!g_Batter.swingInd && g_Batter.buntStatus != BUNT_STATUS_STRIKE && g_Batter.buntStatus != BUNT_STATUS_6) {
        if (shouldShowBunt()) {
            g_Batter.isBunting = 1;
            g_Batter.hitGeneralType = BAT_CONTACT_TYPE_BUNT;
            if (g_Batter.buntStatus == BUNT_STATUS_NONE) {
                g_Batter.buntStatus = BUNT_STATUS_STARTING;
                g_Batter.framesBuntHeld = 0;
            }
        } else {
            g_Batter.isBunting = 0;
        }
    }
}

// .text:0x0001FF48 size:0x11C mapped:0x8065EFDC
void fn_3_1FF48(void) {
    s32 zone;
    f32 step;
    f32 edge;

    if (g_Pitcher.starPitchType != 0) {
        return;
    }
    g_AiLogic.lastPitchFramesUntilPitchGetsToBatter = g_Pitcher.framesUntilPitchGetsToBatter;
    g_AiLogic.lastPitchType = g_Pitcher.TypeOfPitch;
    for (zone = 0; zone < 4; zone++) {
        if (g_Pitcher.pitchXPosition < lbl_3_data_19CC[zone]) {
            break;
        }
    }
    if (g_Batter.batterHand != 0) {
        zone = 4 - zone;
    }
    g_AiLogic.lastPitchBallLocZone = zone;
    step = (lbl_3_data_4474[1] - lbl_3_data_4474[0]) / 5.0f;
    edge = lbl_3_data_4474[0] + step;
    for (zone = 0; zone < 4; zone++) {
        if (g_Pitcher.pitcher.x < edge) {
            break;
        }
        edge += step;
    }
    g_AiLogic.lastPitchMoundZone = zone;
}

// .text:0x00020064 size:0x124 mapped:0x8065F0F8
void fn_3_20064(void) {
    u8 pitchType;

    g_AiLogic.batterAITrackBallPoorlyOffset = 0.0f;
    if (g_Pitcher.starPitchType != 0) {
        return;
    }
    pitchType = g_Pitcher.TypeOfPitch;
    if (pitchType == 0) {
        g_AiLogic.batterAISwingEarly1OrLate2 = 0;
    } else if (g_AiLogic.batterAIPitchGuessed != pitchType) {
        if (pitchType == 1) {
            if (RandomInt_Game(100) < lbl_3_data_1ABC[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic.batterAISwingEarly1OrLate2 = 0;
            } else {
                g_AiLogic.batterAISwingEarly1OrLate2 = 1;
            }
        } else {
            if (RandomInt_Game(100) < lbl_3_data_1ABC[1][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic.batterAISwingEarly1OrLate2 = 0;
            } else {
                g_AiLogic.batterAISwingEarly1OrLate2 = 2;
            }
        }
    } else {
        g_AiLogic.batterAISwingEarly1OrLate2 = 0;
    }
}

// .text:0x00020188 size:0x9C mapped:0x8065F21C
static inline void guessPitchType(void) {
    if (g_AiLogic.lastPitchType != 0xFF &&
        RandomInt_Game(100) < lbl_3_data_1AAC[g_AiLogic.aIBatterDifficulty]) {
        g_AiLogic.batterAIPitchGuessed = g_AiLogic.lastPitchType;
    } else {
        g_AiLogic.batterAIPitchGuessed = fn_3_9E5A0(lbl_3_data_1AB0[g_Pitcher.charClass], 3);
    }
}

void fn_3_20188(void) {
    guessPitchType();
}

static inline void resetBatterDecisions(AIStruct* ai, f32 zero) {
    ai->batterAIBoxPosXVelo = zero;
    ai->batterAIBoxPosZVelo = zero;
    ai->batterAISwingInd = 0;
    ai->someNotAISwingInd = 0;
    ai->aISwingDecisionRelated_noSwingOverride = 0;
    ai->aIBatterTrackingCode = 0;
    ai->batterAISwingEarly1OrLate2 = 0;
}

// .text:0x00020224 size:0x83C mapped:0x8065F2B8
void fn_3_20224(void) {
    s32 situation, phase, roll;
    s32 bunting;
    s32 low, high;
    s32 offset;
    if (!g_Batter.aiControlledInd) {
        goto reset;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceType_2 != PRACTICE_TYPE_FREEPLAY) {
        g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_SLAP;
        g_AiLogic.batterAIInd9PrincessStarHit = 1;
        g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 3;
        goto reset;
    }
    g_AiLogic.aIBatterDifficulty = lbl_3_data_193C[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
    g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_SLAP;
    if (!g_d_GameSettings.minigamesEnabled && !g_GameLogic.freeFieldingPracticeInd) {
        if (g_AiLogic.batterAIABStrat < 0) {
            g_AiLogic.batterAIABStrat = 0;
            if (g_GameLogic.TeamStars[g_GameLogic.teamBatting]) {
                situation = -1;
                if (g_Scores.highscore >= g_Scores.threshold && g_Strikes.outs == 2 && g_Scores.unkA6 != 0) {
                    situation = 0;
                } else if ((g_RunningLogic.unk0 & 0x1000) || g_RunningLogic.unk10 >= 3) {
                    situation = 1;
                } else if (g_Scores.unkAC >= 2 && g_Scores.unkA6 <= 1 && !g_AiLogic.starRelated[g_GameLogic.homeTeamBattingInd_fieldingTeam]) {
                    situation = 2;
                }
                if (situation >= 0 && RandomInt_Game(100) < lbl_3_data_1944[situation][g_AiLogic.aIBatterDifficulty][g_GameLogic.TeamStars[g_GameLogic.teamBatting]]) {
                    g_AiLogic.batterAIABStrat = 1;
                }
            }
        }
        if (g_AiLogic.batterAIABStrat != 0) {
            roll = RandomInt_Game(100);
            if (g_Pitcher.nPitchesThisAB == 0) {
                phase = 0;
            } else if (g_Pitcher.nPitchesThisAB >= 6) {
                phase = 4;
            } else if (g_Strikes.strikes == 0) {
                phase = 1;
            } else if (g_Strikes.strikes == 1) {
                phase = 2;
            } else {
                phase = 3;
            }
            if (roll < lbl_3_data_198C[g_AiLogic.aIBatterDifficulty][phase][0]) {
                g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_STAR;
            } else if (roll - lbl_3_data_198C[g_AiLogic.aIBatterDifficulty][phase][0] < lbl_3_data_198C[g_AiLogic.aIBatterDifficulty][phase][1]) {
                g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_SLAP;
            } else {
                g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_BUNT;
            }
        }
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_STAR) {
        g_Batter.isStarSwing = 1;
    } else {
        g_Batter.isStarSwing = 0;
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_SLAP) {
        g_AiLogic._70 = 0;
        if (RandomInt_Game(100) < lbl_3_data_19B4[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = BAT_CONTACT_TYPE_CHARGE;
            if (g_AiLogic.lastPitchFramesUntilPitchGetsToBatter && RandomInt_Game(100) < lbl_3_data_19C4[g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic._70 = 1;
            }
        }
    }
    if (g_AiLogic.batterAIBuntPossibility) {
        g_AiLogic.batterAIBuntPossibility = 0;
        g_AiLogic.batterAIBuntInd = 0;
        if (g_Scores.unkA6 <= 2 && g_Scores.unkAC >= 2 && g_Strikes.outs <= 1 &&
            (g_RunningLogic.basesOccupied == 0x11 || g_RunningLogic.basesOccupied == 0x111) &&
            RandomInt_Game(100) < lbl_3_data_1C10[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) g_AiLogic.batterAIBuntInd = 1;
    }
    chooseSteal();
    bunting = 0;
    if (g_AiLogic.batterAIBuntInd == 1) {
        bunting = 1;
    }
    low = lbl_3_data_1C08[bunting][0];
    high = lbl_3_data_1C08[bunting][1];
    offset = (s32)((high - low) * g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam]);
    g_AiLogic.batterAIZPosition = offset + low;
    low = lbl_3_data_1C0C[0];
    high = lbl_3_data_1C0C[1];
    offset = (s32)((high - low) * g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam]);
    g_AiLogic.batterAIInd8_FrameBtwn10And16 = low + offset;
    g_AiLogic.batterAIInd9PrincessStarHit = fn_3_9E5A0(lbl_3_data_1A14[g_Batter.characterClass], 3);
    g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 0;
    if (RandomInt_Game(100) < lbl_3_data_1A20[g_AiLogic.aIBatterDifficulty]) {
        g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 3;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        g_AiLogic.batterAIInd10_relatedToBoxPosPrePitch = 3;
    }
    guessPitchType();
reset:
    resetBatterDecisions(&g_AiLogic, 0.0f);
}

// .text:0x00020A60 size:0x50 mapped:0x8065FAF4
void fn_3_20A60(void) {
    g_AiLogic.boxHorizontalPoint = g_Batter.batPosition2.x;
    g_AiLogic.boxVerticalPoint = g_Batter.batPosition2.z;
    g_AiLogic.batterAIDesiredZPosInBox = maybeInitialBatPos.z;
    g_AiLogic.batterAIABStrat = -1;
    g_AiLogic._67 = 0;
    g_AiLogic.batterAIBuntPossibility = 1;
    g_AiLogic.batterAIBuntInd = 0;
}

// .text:0x00020AB0 size:0x30 mapped:0x8065FB44
void fn_3_20AB0(void) {
    g_AiLogic.lastPitchFramesUntilPitchGetsToBatter = 0;
    g_AiLogic.lastPitchType = 0xFF;
    g_AiLogic.starRelated[0] = 0;
    g_AiLogic.starRelated[1] = 0;
    g_AiLogic.lastPitchBallLocZone = 0xFF;
    g_AiLogic.lastPitchMoundZone = 0xFF;
    g_AiLogic.batterAIStealIndicator = 0;
}

// .text:0x00020AE0 size:0x50 mapped:0x8065FB74
void fn_3_20AE0(void) {
    f32 x = 0.0f;
    f32 z = maybeInitialBatPos.z;
    f32 a = 30.0f;
    f32 b = 40.0f;

    g_AiLogic.batterAIDesiredXPosInBox = x;
    g_AiLogic.batterAIDesiredZPosInBox = z;
    g_AiLogic._10 = a;
    g_AiLogic._14 = b;
    g_AiLogic._18 = a;
    g_AiLogic._1C = b;
    g_AiLogic.batterAIDesiredXPosInBox = x;
    g_AiLogic.batterAIDesiredZPosInBox = z;
}

// .text:0x00020B30 size:0x104 mapped:0x8065FBC4
s32 fn_3_20B30(void) {
    if (g_AiLogic.aIPitcherPickOffInd == 0) {
        return 0;
    }
    if (g_Pitcher.currentStateFrameCounter > g_AiLogic.AIFrameToBeginPitch - 10) {
        if (g_RunningLogic.basesOccupied == 0x1011) {
            if (RandomInt_Game(3) == 0) {
                g_Pitcher.pickOffLoc = 3;
            } else {
                g_Pitcher.pickOffLoc = 1;
            }
        } else if (g_RunningLogic.basesOccupied == 0x1101) {
            g_Pitcher.pickOffLoc = 3;
        } else if (g_RunningLogic.basesOccupied == 0x111) {
            g_Pitcher.pickOffLoc = 2;
        } else if (g_RunningLogic.basesOccupied == 0x1001) {
            g_Pitcher.pickOffLoc = 3;
        } else if (g_RunningLogic.basesOccupied == 0x101) {
            g_Pitcher.pickOffLoc = 2;
        } else {
            g_Pitcher.pickOffLoc = 1;
        }
        return 1;
    }
    return 0;
}

// .text:0x00020C34 size:0xB8 mapped:0x8065FCC8
extern u8 lbl_3_data_1924[4][4];

void fn_3_20C34(void) {
    s32 chance;
    if (g_AiLogic.pitcherAIPitchDownTheMiddleInd != 0) {
        return;
    }
    g_AiLogic.aIPitcherPickOffInd = 0;
    if (g_RunningLogic.basesOccupied == 1 || g_RunningLogic.basesOccupied == 0x1111) {
        return;
    }
    if (g_AiLogic.always0_AIPickoffRelated != 0) {
        chance = 5;
    } else {
        chance = lbl_3_data_1924[g_Pitcher.charClass][g_AiLogic._49];
    }
    if (RandomInt_Game(100) < chance) {
        g_AiLogic.aIPitcherPickOffInd = 1;
    }
}

