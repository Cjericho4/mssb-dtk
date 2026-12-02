#include "game/gap_1E154.h"
#include "game/gap_B3B70.h"
#include "game/gap_AC9F8.h"
#include "game/gap_9CD90.h"
#include "game/rep_1838.h"
#include "UnknownHeaders.h"

/* Bunt chance by [character class][AI batter difficulty]. */
extern u8 lbl_3_data_1C10[8][4];

// .text:0x0001E154 size:0x24 mapped:0x8065D1E8
void fn_3_1E154(void) {
    fn_3_219A0();
    fn_3_20A60();
}

// .text:0x0001E178 size:0x1B0 mapped:0x8065D20C
void fn_3_1E178(void) {
    s32 side, slot;
    fn_3_20AB0();
    for (slot = 0; slot < 10; slot++) {
        lbl_3_common_bss_34C90.savedLineup[g_GameLogic.homeTeamBattingInd_fieldingTeam][slot][0] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][slot][0];
        lbl_3_common_bss_34C90.savedLineup[g_GameLogic.homeTeamBattingInd_fieldingTeam][slot][1] =
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][slot][1];
    }
    for (side = 0; side < TEAMS_PER_GAME; side++) {
        for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
            lbl_3_common_bss_34C90.savedSlotState[side][slot] = lbl_80354720[side][slot].slotState;
        }
    }
}

// .text:0x0001E328 size:0xC4 mapped:0x8065D3BC
void fn_3_1E328(void) {
    g_AiLogic._46 = (s32)(g_GameLogic.AIDifficulty0Special3Weak[0] * 255) / 4;
    g_AiLogic._47 = (s32)(g_GameLogic.AIDifficulty0Special3Weak[1] * 255) / 4;
    fn_3_20AE0();
    lbl_3_common_bss_34C90.field_0x202 = 0;
    lbl_3_common_bss_34C90.field_0x203 = 0;
    lbl_3_common_bss_34C90.field_0x21C = 0;
    lbl_3_common_bss_34C90.field_0x21D = 0;
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd] != 0) {
        g_GameLogic.runnerAIInd[0] = 1;
    }
    if (g_GameLogic._13E[g_GameLogic.homeTeamInd ^ 1] != 0) {
        g_GameLogic.runnerAIInd[1] = 1;
    }
    g_AiLogic.aIPitchDesiredEndingLocIndex = 0xFF;
}

// .text:0x0001E3EC size:0xCC mapped:0x8065D480
void fn_3_1E3EC(void) {
    g_AiLogic.batterAIBuntPossibility = 0;
    g_AiLogic.batterAIBuntInd = 0;
    if (g_Scores.unkA6 <= 2 && g_Scores.unkAC >= 2 && g_Strikes.outs <= 1 &&
        (g_RunningLogic.basesOccupied == 0x11 || g_RunningLogic.basesOccupied == 0x111)) {
        if (RandomInt_Game(100) < lbl_3_data_1C10[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.batterAIBuntInd = 1;
        }
    }
}

