#include "game/rep_1188.h"
#include "header_rep_data.h"

#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/gap_B3B70.h"
#include "menus/rep_0438.h"

extern f32 lbl_3_data_5FC4[];

extern f32 lbl_3_data_4640[2][22];
extern s16 lbl_3_data_79B4[][8];
extern s16 lbl_3_data_7F10[];
extern f32 lbl_3_rodata_11F8;
extern f32 lbl_3_rodata_11FC;
extern u8 lbl_3_data_775C[];
extern s16 lbl_3_data_460C[6];
extern u8 lbl_3_data_1890C[4];
extern f32 lbl_3_data_4BC4[10];
extern f32 lbl_3_data_4BEC[22];
extern s16 lbl_3_data_4C54[12];
extern f32 lbl_3_rodata_11D8;
extern f32 lbl_3_rodata_11DC;
extern f32 lbl_3_rodata_11E0;

// .text:0x0006D6D4 size:0x290 mapped:0x806AC768
static inline void setRunnerVelocity(s32 runnerIndex) {
    InMemRunnerType* runner = &g_Runners[runnerIndex];
    u32 bucket = runner->speed / 10;
    s32 lower = bucket * 10;
    s32 upper = lower + 10;

    runner->maximumBaseVelocity = LinearInterpolateToNewRange(
        (f32)runner->speed, (f32)lower, (f32)upper,
        lbl_3_data_4BEC[(s32)(bucket * 10) / 10], lbl_3_data_4BEC[upper / 10]);
    runner->baseAcceleration = LinearInterpolateToNewRange(
        (f32)runner->speed, lbl_3_rodata_11D8, lbl_3_rodata_11DC,
        lbl_3_data_4BC4[0], lbl_3_data_4BC4[1]);
    runner->baseAccelerationWhileChaingingDirection = LinearInterpolateToNewRange(
        (f32)runner->speed, lbl_3_rodata_11D8, lbl_3_rodata_11DC,
        lbl_3_data_4BC4[2], lbl_3_data_4BC4[3]);
    runner->maxMashVeloAdjustment = LinearInterpolateToNewRange(
        (f32)runner->speed, lbl_3_rodata_11D8, lbl_3_rodata_11DC,
        lbl_3_data_4BC4[4], lbl_3_data_4BC4[5]);
    runner->percentAddedPerMash = lbl_3_rodata_11E0 / LinearInterpolateToNewRange(
        (f32)runner->speed, lbl_3_rodata_11D8, lbl_3_rodata_11DC,
        lbl_3_data_4BC4[6], lbl_3_data_4BC4[7]);
    runner->stamina_MashPercentTakenAwayPerFrame = lbl_3_rodata_11E0 /
        LinearInterpolateToNewRange((f32)runner->speed, lbl_3_rodata_11D8, lbl_3_rodata_11DC,
                                    lbl_3_data_4BC4[8], lbl_3_data_4BC4[9]);
    runner->FramesUntilNotSprinting = (u8)lbl_3_data_4C54[7];
}

void fn_3_6D6D4(s32 runnerIndex) {
    setRunnerVelocity(runnerIndex);
}

// .text:0x0006D964 size:0x4FC mapped:0x806AC9F8
void fn_3_6D964(s32 rosterIdx, s32 runnerIdx) {
    CharacterStats* row = &inMemRoster[g_GameLogic.teamBatting][rosterIdx];
    InMemRunnerType* runner = &g_Runners[runnerIdx];
    ChallengeTrackingStruct* missions = starMissionCompletionTracker.missions;
    s32 i;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 ||
            g_Practice.practiceType_2 == 2 || g_Practice.practiceType_2 == 3) {
            row = &inMemRoster[g_GameLogic.teamBatting][rosterIdx];
        }
    } else if (g_d_GameSettings.minigamesEnabled) {
        row = &inMemRoster[0][rosterIdx];
    }
    runner->rosterID = rosterIdx;
    runner->charID = row->stats.CharID;
    runner->speed = row->stats.Speed;
    runner->weight = row->stats.Weight;
    runner->delayBeforeStartingToRun = lbl_3_data_775C[0];
    runner->aIStrength0Special3Weak = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam];
    runner->characterClass = row->stats.CharacterClass;
    if (runner->speed > 200) runner->speed = 200;
    if (!g_d_GameSettings.exhibitionMatchInd) {
        runner->unused_starMissionCharID = -1;
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if (runner->charID == i && missions[i].variantClassification <= 3) {
                runner->unused_starMissionCharID = i;
                break;
            }
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        s8 id = g_Minigame.players.characterIndex[rosterIdx];
        if (g_Minigame.players.battingHandedness[id]) {
            runner->aIStrength0Special3Weak = lbl_3_data_1890C[g_Minigame.players.aIStrength[id]];
        }
    }
    setRunnerVelocity(runnerIdx);
}

// .text:0x0006DE60 size:0x374 mapped:0x806ACEF4
void setInMemBatterConstants(int rosterID) {
    int battingOrderCounter;
    int index;
    int batterID;

    CharacterStats* char_stats = &inMemRoster[g_GameLogic.teamBatting][rosterID];
    ChallengeTrackingStruct* starMissions = starMissionCompletionTracker.missions;
    g_Batter.easyBatting = 0;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 || g_Practice.practiceType_2 == 2 ||
            g_Practice.practiceType_2 == 3) {
            char_stats = inMemRoster[g_GameLogic.teamBatting];
        }
    } else if (g_d_GameSettings.minigamesEnabled) {
        rosterID = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.rosterID];
        char_stats = &inMemRoster[0][rosterID];
    } else {
        g_Batter.easyBatting =
            gameInitOptions.controlOptions[g_d_GameSettings.PlayerPorts[g_GameLogic.teamBatting] % 4].easyBatting;
    }

    g_Batter.rosterID = rosterID;
    g_Batter.charID = char_stats->stats.CharID;
    g_Batter.contactSize_raw[BAT_CONTACT_TYPE_SLAP] = char_stats->stats.SlapContactSize;
    g_Batter.contactSize_raw[BAT_CONTACT_TYPE_CHARGE] = char_stats->stats.ChargeContactSize;
    g_Batter.hitPower_raw[BAT_CONTACT_TYPE_SLAP] = char_stats->stats.SlapHitPower;
    g_Batter.hitPower_raw[BAT_CONTACT_TYPE_CHARGE] = char_stats->stats.ChargeHitPower;
    g_Batter.buntingContactSize = char_stats->stats.BuntingContactSize;
    g_Batter.trajectoryPushPull = char_stats->stats.HitTrajectoryPushPull;
    g_Batter.trajectoryHighLow = char_stats->stats.HitTrajectoryHighLow;
    g_Batter.batterHand = char_stats->stats.BattingStance;
    g_Batter.characterClass = char_stats->stats.CharacterClass;
    g_Batter.trimmedBat = BatterHitbox[g_Batter.charID].TrimmedBat;
    g_Batter.chemLinksOnBase = 0;
    g_Batter.aiLevel = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam];

    if (g_d_GameSettings.minigamesEnabled) {
        g_Batter.captainStarHitPitch = 0;
        g_Batter.noncaptainStarSwing = 0;
    } else {
        g_Batter.captainStarHitPitch = (char_stats->stats).CaptainStarHitPitch;
        g_Batter.noncaptainStarSwing = (char_stats->stats).NonCaptainStarSwing;
    }

    if (!g_d_GameSettings.exhibitionMatchInd) {
        g_Batter.charIDForScoutFlagMission = -1;
        for (index = 0; index < 54; index++) {
            if ((g_Batter.charID == index) && (starMissions[index].variantClassification <= 3)) {
                g_Batter.charIDForScoutFlagMission = index;
                break;
            }
        }
    }

    if (g_d_GameSettings.minigamesEnabled) {
        s8 bVar1;
        // This should match target's struct access pattern
        if (g_Minigame.battingHandedness[rosterID] & 1) {
            g_Batter.batterHand = 1;
        } else {
            g_Batter.batterHand = 0;
        }

        bVar1 = g_Minigame.minigameControlStruct[0].characterIndex[rosterID];

        if (g_Minigame.minigameControlStruct[0].battingHandedness[bVar1] != 0) {
            g_Pitcher.aiLevel = aILevel[g_Minigame.minigameControlStruct[0].aIStrength[bVar1]];
        }
    }
}

extern u8 lbl_3_data_4744[24];

// .text:0x0006E1D4 size:0x78 mapped:0x806AD268
static inline u8 scaleThrowingArm(u8 arg0) {
    s32 val = arg0;
    s32 minVal = (val / 10) * 10;
    s32 maxVal = minVal + 10;
    return LERPToNewRange_Float(val, minVal, maxVal, lbl_3_data_4744[minVal / 10], lbl_3_data_4744[maxVal / 10]);
}

u8 fn_3_6E1D4(u8 arg0) {
    return scaleThrowingArm(arg0);
}

static inline BOOL hasFielderAbility(int team, int slot, FIELDING_ABILITY ability) {
    if (g_d_GameSettings.minigamesEnabled) {
        team = 0;
    }
    if (inMemRoster[team][slot].stats.FieldingStats & (1U << ability)) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0006E24C size:0x968 mapped:0x806AD2E0
void setFielderValues(s32 rosterID, s32 fielderIndex) {
    Fielder* fielder = &g_Fielders[fielderIndex];
    CharacterStats* row = &inMemRoster[g_GameLogic.teamFielding][rosterID];
    ChallengeTrackingStruct* missions = starMissionCompletionTracker.missions;
    GameControlsStruct* logic = &g_GameLogic;
    s16 charID;
    s32 i, lower, upper;
    f32 radius, spread;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 ||
            g_Practice.practiceType_2 == 2 || g_Practice.practiceType_2 == 3) {
            row = &inMemRoster[g_GameLogic.teamFielding][fielderIndex];
        }
    } else if (g_d_GameSettings.minigamesEnabled) {
        row = &inMemRoster[0][g_Minigame.players.characterIndex[rosterID]];
    }
    fielder->unk178 = rosterID;
    charID = row->stats.CharID;
    fielder->unk_0x17A = charID;
    fielder->unk1C7 = row->stats.FieldingArm;
    fielder->unk1C9 = row->stats.Weight;
    fielder->unk1C4 = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam];
    if (hasFielderAbility(g_GameLogic.teamFielding, fielder->unk178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        fielder->unk1CA = 5;
    } else {
        fielder->unk1CA = fielder->unk1C9;
    }
    if (!g_d_GameSettings.exhibitionMatchInd) {
        fielder->scoutCharacter = -1;
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if (fielder->unk_0x17A == i && missions[i].variantClassification <= 3) {
                fielder->scoutCharacter = i;
                break;
            }
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        s8 id = g_Minigame.players.characterIndex[rosterID];
        if (g_Minigame.players.battingHandedness[id]) {
            fielder->unk1C4 = lbl_3_data_1890C[g_Minigame.players.aIStrength[id]];
        }
    }
    if (logic->Team_CaptainRosterLoc[logic->teamFielding] == fielder->unk178) {
        fielder->unk218 = 0;
    } else {
        fielder->unk218 = ++logic->rosterLoc_skippingCap;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.battingHandedness[rosterID] <= 1) {
            fielder->unk1C7 = 0;
        } else {
            fielder->unk1C7 = 1;
        }
    }
    fielder->speed = row->stats.Speed;
    if (fielder->speed > 200) fielder->speed = 200;
    lower = (fielder->speed / 10) * 10;
    upper = lower + 10;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        fielder->unk58 = LinearInterpolateToNewRange(fielder->speed, lower, upper,
            lbl_3_data_4640[1][lower / 10], lbl_3_data_4640[1][upper / 10]);
    } else {
        fielder->unk58 = LinearInterpolateToNewRange(fielder->speed, lower, upper,
            lbl_3_data_4640[0][lower / 10], lbl_3_data_4640[0][upper / 10]);
    }
    fielder->unk5C = fielder->unk58 / fielder->unk1D1;
    fielder->throwingArm = row->stats.ThrowingArm;
    fielder->unk1CD = scaleThrowingArm(fielder->throwingArm);
    if (fielder->unk1CD > 200) fielder->unk1CD = 200;
    fielder->characterClass = row->stats.CharacterClass;
    fielder->unk_0x1CB = 0;
    if (hasFielderAbility(g_GameLogic.teamFielding, fielder->unk178, FIELDING_ABILITY_WALL_SPLAT)) {
        fielder->unk_0x1CB = 1;
    } else if (hasFielderAbility(g_GameLogic.teamFielding, fielder->unk178, FIELDING_ABILITY_WALL_JUMP)) {
        fielder->unk_0x1CB = 2;
    } else if (hasFielderAbility(g_GameLogic.teamFielding, fielder->unk178, FIELDING_ABILITY_WALL_CLAMBER)) {
        fielder->unk_0x1CB = 3;
    }
    fielder->unk1CC = 0;
    if (hasFielderAbility(g_GameLogic.teamFielding, fielder->unk178, FIELDING_ABILITY_SUPER_JUMP)) {
        fielder->unk1CC = 1;
    }
    fielder->unkE8 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][0] * charSizeMultipliers[charID][0];
    fielder->unkEC = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][1] * charSizeMultipliers[charID][0];
    fielder->unkF0 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][2] * charSizeMultipliers[charID][0];
    fielder->unkF4 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][3] * charSizeMultipliers[charID][0];
    fielder->unk100 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][5] * charSizeMultipliers[charID][0];
    fielder->unk104 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][6] * charSizeMultipliers[charID][0];
    fielder->unk108 = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][7] * charSizeMultipliers[charID][0];
    radius = lbl_3_rodata_11F8 * lbl_3_data_79B4[charID][2] * charSizeMultipliers[charID][0];
    spread = radius / lbl_3_rodata_11FC;
    fielder->unk_0xF8 = radius + spread;
    fielder->unk_0xFC = radius - spread;
    if (fielder->unkE8 < lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][0]) {
        fielder->unkE8 = lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][0];
    }
    if (fielder->unkF4 < lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][1]) {
        fielder->unkF4 = lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][1];
    }
    if (fielder->unk100 < lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][3]) {
        fielder->unk100 = lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][3];
    }
    if (fielder->unk104 < lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][4]) {
        fielder->unk104 = lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][4];
    }
    if (fielder->unk108 < lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][5]) {
        fielder->unk108 = lbl_3_rodata_11F8 * lbl_3_data_79B4[NUM_CHOOSABLE_CHARACTERS][5];
    }
    fielder->unk16C = lbl_3_rodata_11F8 * lbl_3_data_7F10[charID] * charSizeMultipliers[charID][0];
}

// .text:0x0006EBB4 size:0x368 mapped:0x806ADC48
void fn_3_6EBB4(s32 rosterID) {
    CharacterStats* row = &inMemRoster[g_GameLogic.teamFielding][rosterID];
    ChallengeTrackingStruct* missions = starMissionCompletionTracker.missions;
    s32 i;
    if (rosterID < 0) {
        g_Pitcher.rosterID = 0;
        g_Pitcher.charID = 0;
        g_Pitcher.handedness = 0;
        g_Pitcher.curveBallSpeed = lbl_3_data_460C[0];
        g_Pitcher.fastBallSpeed = lbl_3_data_460C[1];
        g_Pitcher.cursedBallStat = lbl_3_data_460C[2];
        g_Pitcher.curveControlStat = lbl_3_data_460C[3];
        g_Pitcher.curveStat = lbl_3_data_460C[4];
        g_Pitcher.captainStarPitch = lbl_3_data_460C[5];
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 ||
            g_Practice.practiceType_2 == 2 || g_Practice.practiceType_2 == 3) {
            row = &inMemRoster[g_GameLogic.teamFielding][g_Minigame.minigamePlayerSelectedOrder];
            rosterID = 0;
        }
    } else if (g_d_GameSettings.minigamesEnabled) {
        rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        row = &inMemRoster[0][rosterID];
    }
    g_Pitcher.rosterID = rosterID;
    g_Pitcher.charID = (u8)row->stats.CharID;
    g_Pitcher.handedness = row->stats.FieldingArm;
    g_Pitcher.curveBallSpeed = row->stats.CurveBallSpeed;
    g_Pitcher.fastBallSpeed = row->stats.FastBallSpeed;
    g_Pitcher.cursedBallStat = row->stats.cursedBall;
    g_Pitcher.curveControlStat = row->stats.curveControl;
    g_Pitcher.curveStat = row->stats.Curve;
    g_Pitcher.charClass = row->stats.CharacterClass;
    g_Pitcher.aiLevel = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.awayTeamBattingInd_battingTeam];
    if (!g_d_GameSettings.exhibitionMatchInd) {
        g_Pitcher.scoutFlagRelated = -1;
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
            if (g_Pitcher.charID == i && missions[i].variantClassification <= 3) {
                g_Pitcher.scoutFlagRelated = i;
                break;
            }
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        s8 id;
        g_Pitcher.captainStarPitch = 0;
        g_Pitcher.nonCaptainStarPitch = 0;
        if (g_Minigame.battingHandedness[rosterID] <= 1) {
            g_Pitcher.handedness = 0;
        } else {
            g_Pitcher.handedness = 1;
        }
        id = g_Minigame.players.characterIndex[rosterID];
        if (g_Minigame.players.battingHandedness[id]) {
            g_Pitcher.aiLevel = lbl_3_data_1890C[g_Minigame.players.aIStrength[id]];
        }
    } else {
        g_Pitcher.captainStarPitch = row->stats.CaptainStarHitPitch;
        g_Pitcher.nonCaptainStarPitch = row->stats.NonCaptainStarPitch;
    }
}

#define CHALLENGE_PLAYER_STATS(slot) (inMemRoster[g_d_GameSettings.humanTeamNumber][(slot)].stats)
#define APPLY_CAPTAIN_PURCHASE(slot, captain, flag)                              \
    do {                                                                         \
        if (CHALLENGE_PLAYER_STATS(slot).CharID == CHAR_ID_##captain) {           \
            if (g_d_GameSettings.signedPurchaseFlags[flag] != 0) {                \
                CHALLENGE_PLAYER_STATS(slot).CaptainStarHitPitch =               \
                    CAPTAIN_STAR_TYPE_##captain;                                 \
            } else {                                                             \
                CHALLENGE_PLAYER_STATS(slot).CaptainStarHitPitch =               \
                    CAPTAIN_STAR_TYPE_NONE;                                      \
            }                                                                    \
        }                                                                        \
    } while (0)

// .text:0x0006EF1C size:0x5CC mapped:0x806ADFB0
void fn_3_6EF1C(void) {
    s32 side, i;
    for (side = 0; side < 2; side++) {
        s32 team = side ^ g_GameLogic.homeTeamInd;
        g_GameLogic.lineups[team].pitcher.fieldPosition = 0;
        for (i = 0; i < 9; i++) {
            LineUpEntry* entry = &lbl_80354720[side][i];
            if (entry->battingOrder == 9) {
                g_GameLogic.lineups[team].pitcher.rosterSlot = entry->rosterSlot;
            } else {
                s32 battingIndex = entry->battingOrder;
                g_GameLogic.lineups[team].batters[battingIndex].rosterSlot = entry->rosterSlot;
                g_GameLogic.lineups[team].batters[battingIndex].fieldPosition = entry->fieldPosition;
                if (entry->fieldPosition == 0) {
                    g_GameLogic.lineups[team].pitcher.rosterSlot = entry->rosterSlot;
                }
            }
        }
    }
    g_GameLogic.Team_CaptainRosterLoc[0] = lbl_8034E9A0.captainRosterSlot[0];
    g_GameLogic.Team_CaptainRosterLoc[1] = lbl_8034E9A0.captainRosterSlot[1];
    if (!g_d_GameSettings.exhibitionMatchInd) {
        for (i = 0; i < 9; i++) {
            if (g_d_GameSettings.signedPurchaseFlags[0] != 0 || g_d_GameSettings.signedPurchaseFlags[19] != 0) {
                CHALLENGE_PLAYER_STATS(i).SlapContactSize *= lbl_3_data_5FC4[0];
                CHALLENGE_PLAYER_STATS(i).ChargeContactSize *= lbl_3_data_5FC4[0];
            }
            if (g_d_GameSettings.signedPurchaseFlags[1] != 0 || g_d_GameSettings.signedPurchaseFlags[19] != 0) {
                CHALLENGE_PLAYER_STATS(i).SlapHitPower *= lbl_3_data_5FC4[2];
                CHALLENGE_PLAYER_STATS(i).ChargeHitPower *= lbl_3_data_5FC4[2];
            }
            /* Retail tests the pitching purchase twice here. */
            if (g_d_GameSettings.signedPurchaseFlags[2] != 0 || g_d_GameSettings.signedPurchaseFlags[2] != 0) {
                CHALLENGE_PLAYER_STATS(i).CurveBallSpeed += (u8)lbl_3_data_5FC4[4];
                CHALLENGE_PLAYER_STATS(i).FastBallSpeed += (u8)lbl_3_data_5FC4[4];
                CHALLENGE_PLAYER_STATS(i).Curve *= lbl_3_data_5FC4[5];
            }
            if (g_d_GameSettings.signedPurchaseFlags[3] != 0 || g_d_GameSettings.signedPurchaseFlags[19] != 0) {
                CHALLENGE_PLAYER_STATS(i).ThrowingArm *= lbl_3_data_5FC4[7];
            }
            if (g_d_GameSettings.signedPurchaseFlags[4] != 0 || g_d_GameSettings.signedPurchaseFlags[19] != 0) {
                CHALLENGE_PLAYER_STATS(i).Speed *= lbl_3_data_5FC4[8];
            }
            APPLY_CAPTAIN_PURCHASE(i, MARIO, 6);
            APPLY_CAPTAIN_PURCHASE(i, LUIGI, 7);
            APPLY_CAPTAIN_PURCHASE(i, DK, 14);
            APPLY_CAPTAIN_PURCHASE(i, DIDDY, 15);
            APPLY_CAPTAIN_PURCHASE(i, PEACH, 8);
            APPLY_CAPTAIN_PURCHASE(i, DAISY, 9);
            APPLY_CAPTAIN_PURCHASE(i, YOSHI, 12);
            APPLY_CAPTAIN_PURCHASE(i, BIRDO, 13);
            APPLY_CAPTAIN_PURCHASE(i, WARIO, 10);
            APPLY_CAPTAIN_PURCHASE(i, WALUIGI, 11);
            APPLY_CAPTAIN_PURCHASE(i, BOWSER, 16);
            APPLY_CAPTAIN_PURCHASE(i, BOWSERJR, 17);
        }
    }
}

#undef APPLY_CAPTAIN_PURCHASE
#undef CHALLENGE_PLAYER_STATS
