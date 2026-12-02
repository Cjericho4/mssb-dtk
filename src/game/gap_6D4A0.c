#include "game/gap_6D4A0.h"
#include "game/UnknownHomes_Game.h"

void fn_800A97D0(s32 arg0, s32 arg1);

// .text:0x0006D4A0 size:0xC4 mapped:0x806AC534
void fn_3_6D4A0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        g_Controls[i].controlStickAngle = 0;
        g_Controls[i].controlStickMagnitude = 0;
        g_Controls[i].buttonInput = 0;
        g_Controls[i].newButtonInput = 0;
        g_Controls[i]._08 = 0;
        g_Controls[i].right_left = 0;
        g_Controls[i].up_down = 0;
        g_Controls[i].rightTriggerDistance = 0;
        g_Controls[i].leftTriggerDistance = 0;
    }
    fn_800A97D0(0x10, 0x1E);
}

// .text:0x0006D564 size:0xA0 mapped:0x806AC5F8
s32 fn_3_6D564(s32 team, s32 slot, s32 delta) {
    if (g_d_GameSettings.GameModeSelected == 0 || g_d_GameSettings.GameModeSelected == 5) {
        if (delta < 0 && lbl_803535C8[team][slot].unk10 < -delta) {
            lbl_803535C8[team][slot].unk10 = 0;
        } else {
            lbl_803535C8[team][slot].unk10 += delta;
        }
    }
    return lbl_803535C8[team][slot].unk10;
}

// .text:0x0006D604 size:0x54 mapped:0x806AC698
BOOL checkFieldingStat(int teamIdx, int playerIdx, int statBit) {
    if (g_d_GameSettings.minigamesEnabled) {
        teamIdx = 0;
    }
    if (inMemRoster[teamIdx][playerIdx].stats.FieldingStats & (1U << statBit)) {
        return 1;
    }
    return 0;
}

// .text:0x0006D658 size:0x7C mapped:0x806AC6EC
s32 fn_3_6D658(s32 team, s32 character, s32 teammate) {
    s32 val;

    val = lbl_8034E9A0[character].chemistryByCharacter[teammate];
    if (g_d_GameSettings.exhibitionMatchInd == 0 &&
        g_d_GameSettings.humanTeamNumber == team &&
        (s8)g_d_GameSettings.challengeCaptainStarBought[5] != 0) {
        val += (s32)lbl_3_data_5FC4.unk_28;
    }
    if (val > 100) {
        val = 100;
    }
    return val;
}

