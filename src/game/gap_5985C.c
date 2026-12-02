#include "game/gap_5985C.h"
#include "game/rep_60.h"
#include "game/gap_B3B70.h"
#include "game/gap_1665E4.h"
#include "game/rep_13B8.h"
#include "game/rep_A00.h"
#include "game/rep_1188.h"
#include "game/rep_1038.h"
#include "game/gap_6D4A0.h"
#include "game/m_sound.h"
#include "game/gap_DEB90.h"
#include "game/gap_157DB8.h"
#include "game/gap_6B4C8.h"
#include "game/gap_1658F0.h"

typedef struct {
    u8 highLevelSimulationFlag;
    u8 _1;
    u8 _2;
} HighLevelSimulation_5985C;
extern HighLevelSimulation_5985C lbl_803CBC3C;

typedef struct {
    s32 frameCount;   /* 0x00 */
    s32 tickCount;    /* 0x04 */
    s32 randomInt1;   /* 0x08 */
    s32 randomInt2;   /* 0x0C */
    u8 unk10;         /* 0x10 */
} Data228_5985C; /* size: 0x14 */
extern Data228_5985C lbl_3_data_228;
void fn_3_1CE90(void);
BOOL fn_3_10007C(void);
void fn_8003BF54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
#include "game/rep_1C0.h"
#include "game/rep_868.h"
#include "game/rep_540.h"
#include "game/game_batter.h"
#include "game/gap_E1964.h"
#include "game/gap_9CD90.h"
#include "game/gap_90754.h"
#include "game/rep_1D58.h"
#include "game/gap_97144.h"
#include "game/gap_FF4C.h"
#include "game/rep_10E8.h"
#include "game/gap_7CE90.h"
#include "game/rep_E08.h"
#include "game/rep_12D0.h"
#include "game/gap_AC9F8.h"
#include "game/rep_1200.h"
#include "game/rep_AC8.h"
#include "game/gap_1E154.h"
#include "game/gap_7976C.h"

void fn_3_BF1AC(void);
void fn_3_BC224(void);
void fn_8001E474(void);
void fn_8001F228(void);
void fn_3_BBF94(void);
void fn_3_BF158(void);
void fn_8006C9D8(void);
void fn_3_AFDA4(void);

typedef struct {
    /* 0x00 */ s16 coins[3];
    /* 0x06 */ s16 winMarginPct;
    /* 0x08 */ s16 loseMarginPct;
    /* 0x0A */ s16 starPct;
    /* 0x0C */ s16 _0C[3];
    /* 0x12 */ s16 bjCoins[3];
    /* 0x18 */ s16 bjOther[3];
    /* 0x1E */ s16 _1E;
} Data607C_5985C; /* size: 0x20 */
extern Data607C_5985C lbl_3_data_607C;
void fn_3_B482C(void);
void fn_3_10FDC8(void);

// .text:0x0005985C size:0x74 mapped:0x806988F0
void fn_3_5985C(s32 idx, s32 arg1) {
    s32 offset = idx * 0x268;
    s32 temp_r6;
    u8* temp_r7 = (u8*)g_Fielders + offset;

    if (idx == -1) {
        return;
    }
    ((Fielder*)temp_r7)->unk1D3 = arg1;
    temp_r6 = *(s32*)((u8*)&lbl_3_data_3C40 + (arg1 * 8));
    if (temp_r6 >= 0) {
        g_FieldingLogic.unk_F8[idx] = (u8)temp_r6;
    }
    ((Fielder*)temp_r7)->unk1D5 = 0;
    ((Fielder*)temp_r7)->unk1D6 = 0;
    ((Fielder*)temp_r7)->unk1A4 = 0;
    ((Fielder*)temp_r7)->unk1AC = 0;
    ((Fielder*)temp_r7)->unk1FF = 0;
    if (arg1 == 0x18) {
        g_FieldingLogic.unkBC = idx;
    }
}

// .text:0x000598D0 size:0x48 mapped:0x80698964
void fn_3_598D0(void) {
    fn_3_58688();
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
        fn_3_583B8();
        return;
    }
    fn_3_3B9E4();
}

// .text:0x00059918 size:0x178 mapped:0x806989AC
void fn_3_59918(s32 arg0, s32 arg1) {
    s32 i;

    if (g_Stats.unk36 != 0) {
        return;
    }
    if (g_Minigame.GameMode_MiniGame == 1 && g_Ball.deadBallReason != 2) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == 2 && (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6)) {
        if (arg0 == 5) {
            return;
        }
    } else if (g_d_GameSettings.GameModeSelected == 2 && g_Practice._186 != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == 6 && arg0 == 5) {
        if (lbl_3_common_bss_32724.unk_D3 != 0) {
            return;
        }
        lbl_3_common_bss_32724.unk_D3 = 1;
    }
    if (g_GameLogic.playOver != 0) {
        return;
    }
    if (g_Scores.unkC5 != 0) {
        return;
    }
    if (arg0 == 4) {
        if (g_Scores.unkC4 != 0) {
            return;
        }
        g_Scores.unkC4 = 1;
    }
    if (arg0 == 0xD || arg0 == 0x11) {
        if (g_Scores.unkC5 != 0) {
            return;
        }
        g_Scores.unkC5 = 1;
        g_GameLogic.gameOverInd = 1;
    }
    for (i = 0; i < 5; i++) {
        if ((&g_UnkSound_32718._02)[i] == 0) {
            (&g_UnkSound_32718._02)[i] = arg0;
            return;
        }
    }
}

// .text:0x00059A90 size:0x30 mapped:0x80698B24
void fn_3_59A90(void) {
    g_UnkSound_32718._02 = 0;
    g_UnkSound_32718._03 = 0;
    g_UnkSound_32718._04 = 0;
    g_UnkSound_32718._05 = 0;
    g_UnkSound_32718._06 = 0;
    g_UnkSound_32718._00 = 0;
    g_UnkSound_32718._07 = 0;
    g_UnkSound_32718._08 = 0;
}

// .text:0x00059AC0 size:0x24 mapped:0x80698B54
void fn_3_59AC0(s32 arg0, s32 arg1, s32 arg2) {
    fn_80017D28(arg2);
}

// .text:0x00059AE4 size:0x3C mapped:0x80698B78
s32 fn_3_59AE4(void) {
    if (g_d_GameSettings.GameModeSelected == 6) {
        return fn_80022B68();
    }
    return 1;
}

// .text:0x00059B20 size:0xAC mapped:0x80698BB4
void fn_3_59B20(void) {
    s32 i;
    if (g_d_GameSettings.GameModeSelected == 6) {
        for (i = 0; i < 4; i++) {
            AnimationStruct* anim = &g_hugeAnimStruct.fielderStructs[i];
            fn_80022CB4(&lbl_800F1D78[anim->unk252 * 19 + 1], anim->field3_0xc, 0, 0, fn_3_59AC0, anim);
        }
    }
}

// .text:0x00059BCC size:0x60 mapped:0x80698C60
s32 fn_3_59BCC(s32 arg0) {
    DrawingSceneStruct *r31 = lbl_803CC1B8;
    if (arg0 < 1) {
        return 0;
    }
    if (arg0 == 1) {
        fn_8001AAA4();
    }
    if (r31->loadingState != 0) {
        fn_3_6AEC0();
        return 1;
    }
    return 0;
}

extern CompressedDiskRead lbl_3_data_3D80[];
extern CompressedDiskRead lbl_3_data_3D70;
void fn_8001CE74(void);
void fn_8001A3FC(s32 mode);
void fn_80019A60(void);
void fn_3_106DFC(void);
s32 fn_3_106E50(void);
s32 fn_80035838(CompressedDiskRead* entry, s32 slot);

// .text:0x00059C2C size:0x314 mapped:0x80698CC0
void fn_3_59C2C(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    switch (g_UnkSimulation_31AC0.assetLoadStep) {
    case 0:
        scene->loadingState = 0;
        fn_800216F8(3, fn_3_91064);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 1:
        if (scene->loadingState != 0) {
            scene->loadingState = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 2:
        fn_800216F8(g_d_GameSettings.StadiumID + 0x27, fn_3_90798);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 3:
        if (scene->loadingState != 0) {
            scene->loadingState = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 4:
        lbl_3_data_228.unk10 = 0;
        fn_800B0A5C_insertQueue(manageLoadingState, 0);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 5:
        if (lbl_3_data_228.unk10 == 1) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 6:
        if (fn_80035838(&lbl_3_data_3D80[0], 2)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 7:
        if (fn_80035838(&lbl_3_data_3D80[14], 11)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 8:
        if (fn_80035838(&lbl_3_data_3D80[29], 9)) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 9:
        lbl_3_common_bss_34C58._00 = (u32)ARAMTransfer(&lbl_3_data_3D70, NULL, 0, NULL);
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 10:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_3_906FC();
            lbl_3_common_bss_34C58._2C = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 11:
        if (fn_3_90928()) {
            lbl_3_common_bss_34C58._2C = 0;
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 12:
        fn_8001CE74();
        fn_3_B42A8();
        fn_8001A3FC(2);
        g_hugeAnimStruct.field192_0x2d7d = 0;
        fn_80019A60();
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 13:
        if (g_hugeAnimStruct.field192_0x2d7d != 0) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 14:
        if (fn_3_1665E4()) {
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    case 15:
        fn_3_106E50();
        g_UnkSimulation_31AC0.assetLoadStep++;
        break;
    case 16:
        if (lbl_803C6CF8.allowLoad == 1) {
            fn_3_106DFC();
            g_UnkSimulation_31AC0.assetLoadStep++;
        }
        break;
    default:
        scene->aFunctionPointer = fn_3_5AE0C;
        break;
    }
}

// .text:0x00059F40 size:0x34C mapped:0x80698FD4
void fn_3_59F40(void) {
    return;
}

// .text:0x0005A28C size:0x3F8 mapped:0x80699320
void fn_3_5A28C(void) {
    return;
}

// .text:0x0005A684 size:0x1C mapped:0x80699718
void fn_3_5A684(void) {
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_Strikes.outs = 0;
    g_Strikes.unk_10 = 0;
}

// .text:0x0005A6A0 size:0x34 mapped:0x80699734
// Sets the fielding/batting/home team indices and two extra game-logic words.
void fn_3_5A6A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    g_GameLogic.homeTeamBattingInd_fieldingTeam = arg0;
    g_GameLogic.awayTeamBattingInd_battingTeam = arg0 ^ 1;
    g_GameLogic.homeTeamInd = arg1;
    g_GameLogic.teamBatting = arg1 ^ arg0;
    // FAKEMATCH: read the stored global back instead of a temp (keeps the xor result in r7).
    g_GameLogic.teamFielding = g_GameLogic.teamBatting ^ 1;
    g_GameLogic._1C = arg2;
    g_GameLogic._20 = arg3;
}

// .text:0x0005A6D4 size:0x28 mapped:0x80699768
void fn_3_5A6D4(u8 arg0) {
    g_GameLogic.gameStatus_prev = g_GameLogic.gameStatus;
    g_GameLogic.gameStatus = arg0;
    g_GameLogic.FrameCountOfCurrentPitch = 0;
    g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
    g_GameLogic._125 = 0;
}

// .text:0x0005A6FC size:0x180 mapped:0x80699790
void fn_3_5A6FC(void) {
    GameControlsStruct* gl = &g_GameLogic;

    switch (gl->framesOfExitingToMenu) {
    case 1: {
        GameInitVariables* gs = &g_d_GameSettings;
        if (gs->GameModeSelected == 5 && gs->bJMatchInd == 1) {
            gs->home_AwaySetting ^= 1;
        }
        fn_3_BF1AC();
        lbl_3_common_bss_32724.someStatusInd = 1;
        if (g_d_GameSettings.minigamesEnabled != 0) {
            fn_3_90CB0();
            if (gs->GameModeSelected != 6) {
                fn_3_B95EC();
            }
        } else {
            fn_3_B95EC();
        }
        fn_8001E474();
        fn_3_BC224();
        fn_3_972C8();
        fn_8001F228();
        fn_3_902FC();
        fn_3_8C07C();
        gl->framesOfExitingToMenu++;
        g_d_GameSettings._55 = 1;
        break;
    }
    case 2:
        gl->framesOfExitingToMenu++;
        break;
    case 29:
        fn_3_90434();
        gl->framesOfExitingToMenu++;
        break;
    case 30:
        if (gl->_128 != 0) {
            lbl_80366158._00[0x1C] = 2;
        } else {
            lbl_80366158._00[0x1C] = 1;
        }
        g_d_GameSettings.minigamesEnabled = 0;
        break;
    default:
        gl->framesOfExitingToMenu++;
        break;
    }
}

// .text:0x0005A87C size:0x424 mapped:0x80699910
void fn_3_5A87C(void) {
    return;
}

// .text:0x0005ACA0 size:0x16C mapped:0x80699D34
void fn_3_5ACA0(void) {
    GameInitVariables* gs;

    if (g_GameLogic.framesOfExitingToMenu != 0) {
        fn_3_5A6FC();
        return;
    }
    if (g_GameLogic.FrameCountOfCurrentPitch < 0xFFFE) {
        g_GameLogic.FrameCountOfCurrentPitch++;
    } else {
        g_GameLogic.FrameCountOfCurrentPitch = 0xFFFF;
    }
    if (g_GameLogic.FrameCountOfCurrentAtBat_Copy < 0xFFFE) {
        g_GameLogic.FrameCountOfCurrentAtBat_Copy++;
    } else {
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0xFFFF;
    }
    fn_3_FF4C();
    fn_3_6D304();
    gs = &g_d_GameSettings;
    if (gs->GameModeSelected != 6 && gs->GameModeSelected != 7) {
        fn_3_7D458();
    }
    fn_3_668BC();
    if (gs->GameModeSelected == 2) {
        fn_3_B482C();
    } else if (gs->GameModeSelected == 6) {
        fn_3_DFBAC();
    } else if (gs->GameModeSelected == 7) {
        fn_3_10FDC8();
    } else if (g_GameLogic.secondaryGameMode == 0) {
        fn_3_6011C();
    }
    if (g_d_GameSettings.minigamesEnabled != 0) {
        fn_3_66140();
    } else {
        fn_3_664FC();
    }
    fn_3_BBF94();
    if (g_hugeAnimStruct.displayObjects != 0) {
        fn_3_B93CC();
    }
    if (gs->GameModeSelected == 4 && lbl_80366158._2A == 0) {
        lbl_80366158._2A = 1;
    }
}

// .text:0x0005AE0C size:0x90 mapped:0x80699EA0
void fn_3_5AE0C(void) {
    fn_3_6D4A0();
    g_UnkSimulation_31AC0.unk8 = 0;
    g_UnkSimulation_31AC0.unk7 = 0;
    fn_3_5A87C();
    if (g_d_GameSettings.GameModeSelected == 6) {
        fn_3_DFA20();
    } else if (g_d_GameSettings.GameModeSelected == 7) {
        fn_3_10FBE4();
    }
    g_Minigame._19AB = 0;
    fn_3_6C150();
    fn_3_8F1C8();
    lbl_803CC1B8->unk_00 = fn_3_5B0C4;
}

// .text:0x0005AE9C size:0x228 mapped:0x80699F30
void fn_3_5AE9C(void) {
    return;
}

// .text:0x0005B0C4 size:0x15C mapped:0x8069A158
void fn_3_5B0C4(void) {
    g_d_GameSettings.FrameCountWhileNotAtMainMenu++;
    lbl_80366158._28 = 0;
    lbl_80366158._28 = 0;
    fn_3_10007C();
    if (g_UnkSimulation_31AC0.unk5 != 0) {
        if (g_UnkSimulation_31AC0.unk6 == 0) {
            g_UnkSimulation_31AC0.unk5 = 0;
        } else {
            g_UnkSimulation_31AC0.unk6--;
            lbl_803CBC3C.highLevelSimulationFlag = 1;
            goto end;
        }
    }
    if (g_GameLogic.PauseSimulationFrameCount != 0) {
        if (--g_GameLogic.PauseSimulationFrameCount != 0) {
            lbl_80366158._28 = 1;
        } else {
            lbl_80366158._28 = 0;
        }
    }
    if (lbl_80366158._28 == 0) {
        lbl_3_data_228.frameCount++;
        fn_3_5ACA0();
    }
end:
    if (g_d_GameSettings.minigamesEnabled) {
        fn_3_E19E8();
    } else {
        fn_3_6C1D8();
        if (g_d_GameSettings.GameModeSelected == 2) {
            fn_3_1663AC();
        }
    }
    fn_3_1CE90();
    fn_3_8DA80();
    lbl_3_data_228.randomInt1 = g_Ball.StaticRandomInt1;
    lbl_3_data_228.randomInt2 = g_Ball.StaticRandomInt2;
    lbl_3_data_228.tickCount++;
}

// .text:0x0005B220 size:0x148 mapped:0x8069A2B4
BOOL fn_3_5B220(s32 arg0) {
    s16 state;

    if (g_GameLogic.frames_memoryCardWriteOnMVP < 0x7FFE) {
        g_GameLogic.frames_memoryCardWriteOnMVP++;
    } else {
        g_GameLogic.frames_memoryCardWriteOnMVP = 0x7FFF;
    }
    switch (g_GameLogic.endGameStage) {
    case 0:
        if (arg0 == 1 && g_Minigame._1A3C == 0 && g_Minigame._1A44 == 0 && g_Minigame._1A45 == 0 && g_Minigame._1A43 == 0) {
            return TRUE;
        }
        fn_8003BF54(lbl_80366158._27, 0, 0, 1, 0, 4, 5, 0, 0);
        g_GameLogic.endGameStage++;
        break;
    case 1:
        state = lbl_803CC1B8->loadingState;
        if (state == 1 || (u16)(state - 11) <= 1 || state == 7) {
            g_GameLogic.endGameStage++;
        }
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// .text:0x0005B368 size:0x18 mapped:0x8069A3FC
void fn_3_5B368(void) {
    g_GameLogic.frames_memoryCardWriteOnMVP = 0;
    g_GameLogic.endGameStage = 0;
}

extern s32 fn_8004CA6C(s32 arg0);
extern void fn_8004CC2C(void);

// .text:0x0005B380 size:0x88 mapped:0x8069A414
s32 fn_3_5B380(s32 arg0) {
    s32 result;

    if (g_GameLogic.frame_exitMenuShowing < 0x7FFE) {
        g_GameLogic.frame_exitMenuShowing++;
    } else {
        g_GameLogic.frame_exitMenuShowing = 0x7FFF;
    }
    if (g_GameLogic.frame_exitMenuShowing > 20) {
        result = fn_8004CA6C(arg0);
        if (result == 1) {
            return 1;
        } else if (result == 2) {
            fn_8004CC2C();
        } else if (result == 4) {
            return 2;
        }
    }
    return 0;
}

// .text:0x0005B408 size:0x14 mapped:0x8069A49C
void fn_3_5B408(void) {
    g_GameLogic.frame_exitMenuShowing = 0;
}

// .text:0x0005B41C size:0x184 mapped:0x8069A4B0
void fn_3_5B41C(void) {
    s32 result = 2;
    s32 diff;

    if (g_Scores.unkA4 == 2) {
        result = 1;
    } else if (g_Scores.unkA4 == g_GameLogic.homeTeamInd) {
        result = 0;
    }
    if (g_d_GameSettings.bJMatchInd == 0) {
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += lbl_3_data_607C.coins[result];
        diff = __abs(g_Scores.team[g_GameLogic.homeTeamInd].score - g_Scores.team[g_GameLogic.homeTeamInd ^ 1].score);
        if (result == 0) {
            g_d_GameSettings.challengeMinigame_baseCoinsEarned += (diff * lbl_3_data_607C.winMarginPct) / 100;
        } else if (result == 2) {
            g_d_GameSettings.challengeMinigame_baseCoinsEarned += (diff * lbl_3_data_607C.loseMarginPct) / 100;
        }
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += (g_GameLogic.TeamStars[0] * lbl_3_data_607C.starPct) / 100;
    } else {
        g_d_GameSettings.challengeMinigame_baseCoinsEarned += lbl_3_data_607C.bjCoins[result];
        g_d_GameSettings.bJMatchRelated += lbl_3_data_607C.bjOther[result];
    }
}

// .text:0x0005B5A0 size:0x48C mapped:0x8069A634
void fn_3_5B5A0(void) {
    return;
}

// .text:0x0005BA2C size:0x314 mapped:0x8069AAC0
void fn_3_5BA2C(void) {
    return;
}

// .text:0x0005BD40 size:0x6D8 mapped:0x8069ADD4
void fn_3_5BD40(void) {
    return;
}

typedef struct {
    u16 _0;
    u16 newButtons; /* 0x2 */
    u8 _pad4[0xC];
} PadInput_803C77B8;
extern PadInput_803C77B8 lbl_803C77B8[8];

void fn_800A7568(void);

// .text:0x0005C418 size:0x118 mapped:0x8069B4AC
void fn_3_5C418(void) {
    BOOL flag = FALSE;
    u8 status = g_GameLogic.gameStatus;
    UnkSimulation31AC0* sim;

    if ((u32)status == 1 || (u32)status == 2 || (u8)(status - 0x13) <= 3 || status == 7) {
        flag = TRUE;
    }
    if (g_UnkSimulation_31AC0.unk8 == 0) {
        if (lbl_803C77B8[0].newButtons & 0x1000) {
            g_UnkSimulation_31AC0.unk8 = 1;
        }
        return;
    }
    if (flag) {
        changeScene(3, 6);
    }
    if (lbl_8037169C._13 != 0 && flag) {
        if (lbl_803C6CF8.allowLoad == 1) {
            lbl_3_common_bss_32724.someStatusInd = 1;
            g_GameLogic.framesOfExitingToMenu = 1;
        } else {
            sim = &g_UnkSimulation_31AC0;
            if (sim->unk9 == 0) {
                fn_800A7568();
                sim->unk9 = 1;
            }
        }
    }
}

// .text:0x0005C530 size:0x98 mapped:0x8069B5C4
u8 fn_3_5C530(s32 inning) {
    if (inning > g_Scores.threshold) {
        return 5;
    }
    if (g_Scores.threshold <= 3) {
        if (g_Scores.threshold == inning && g_Scores.unkAD != 0) {
            return 4;
        }
        return 0;
    }
    if (inning == g_Scores.threshold) {
        return 4;
    }
    if ((g_Scores.threshold == 9 && inning >= 7) || (g_Scores.threshold == 7 && inning >= 6)) {
        return 3;
    }
    if (inning >= 4) {
        return 2;
    }
    return 1;
}

// .text:0x0005C5C8 size:0xD4 mapped:0x8069B65C
void fn_3_5C5C8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_ON_FIELD ||
            g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DURING_PLAY ||
            g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_SCORED_DEAD_BALL) {
            g_Scores.field_0x9C++;
            g_Runners[i].runnerOnFieldOrOutOrScored = RUNNER_STATUS_SCORED_DURING_PLAY;
        }
    }
}

// .text:0x0005C69C size:0xB0 mapped:0x8069B730
void fn_3_5C69C(s32 arg0) {
    g_Ball.framesSinceHit = 100;
    g_Ball.framesSincePickOff = 0;
    g_FieldingLogic._107 = arg0 + 1;
    g_FieldingLogic.unk106 = 3;
    fn_3_5A6D4(2);
    g_FieldingLogic.unkAE = 0;
    g_Pitcher.peachDaisyStarAnimationOn = 0;
    fn_3_32090();
    fn_3_8911C();
    if (g_Strikes.balls >= 4) {
        g_Runners[0].runnerOnFieldOrOutOrScored = 5;
    } else {
        g_Runners[0].runnerOnFieldOrOutOrScored = 4;
    }
}

// .text:0x0005C74C size:0x5D8 mapped:0x8069B7E0
void fn_3_5C74C(s32 arg0) {
    return;
}

// .text:0x0005CD24 size:0x90 mapped:0x8069BDB8
void fn_3_5CD24(void) {
    if (g_GameLogic._125 == 0) {
        lbl_3_common_bss_32724.unk9A = 0;
        fn_3_8A1D8();
        fn_3_6C108();
        fn_3_6B870();
        g_GameLogic._125++;
    } else if (g_GameLogic._125 == 1) {
        if (fn_3_6BA64() != 0) {
            lbl_803CBC3C._2 = 0;
            fn_3_5A6D4(0);
        }
    }
}

// .text:0x0005CDB4 size:0x21C mapped:0x8069BE48
void fn_3_5CDB4(void) {
    return;
}

// .text:0x0005CFD0 size:0xC4 mapped:0x8069C064
void fn_3_5CFD0(void) {
    s16 val;
    ChallengeSaveData* tracker = &starMissionCompletionTracker;
    s32 captain = tracker->challengeCaptain;
    s32 opponent = tracker->opponentCaptain;

    if (g_d_GameSettings.exhibitionMatchInd == 0) {
        val = g_Scores.unkA4;
        if (val <= 1) {
            if (val ^ (g_GameLogic.homeTeamInd == lbl_3_common_bss_37400.playerIndex)) {
                if ((tracker->unk4422 >= 4 && opponent == 5) ||
                    (tracker->unk4422 >= 5 && (s32)tracker->unk44EF == 1 && captain == 5)) {
                    g_GameLogic.playOverFadeOutStarted = 0;
                }
                starMissionRelated2();
            }
        }
    }
}

// .text:0x0005D094 size:0x368 mapped:0x8069C128
void fn_3_5D094(s32 arg0) {
    return;
}

// .text:0x0005D3FC size:0x120 mapped:0x8069C490
static inline u8 fn_3_5D3FC_inningType(s32 inning) {
    if (inning > g_Scores.threshold) {
        return 5;
    }
    if (g_Scores.threshold <= 3) {
        if (g_Scores.threshold == inning && g_Scores.unkAD != 0) {
            return 4;
        }
        return 0;
    }
    if (inning == g_Scores.threshold) {
        return 4;
    }
    if ((g_Scores.threshold == 9 && inning >= 7) || (g_Scores.threshold == 7 && inning >= 6)) {
        return 3;
    }
    if (inning >= 4) {
        return 2;
    }
    return 1;
}

void fn_3_5D3FC(void) {
    GameInitVariables* settings = &g_d_GameSettings;

    g_GameLogic._135 = 0;
    g_GameLogic._136 = 0;
    g_RunningLogic.unk11 = 0;
    g_RunningLogic.unk13 = 0;
    g_RunningLogic.basesOccupied = 0;
    g_Scores.unkAC = fn_3_5D3FC_inningType(g_Scores.highscore);
    g_Scores.unkC1 = 0;
    g_Scores.unkC6 = 0;
    lbl_3_common_bss_37400.unk48 = 0;
    fn_3_6C13C();
    if (settings->exhibitionMatchInd == 0) {
        fn_3_16598C();
    }
}

// .text:0x0005D51C size:0xCC mapped:0x8069C5B0
void fn_3_5D51C(void) {
    if (g_Scores.unkAD == 0) {
        g_Scores.unkAD = 1;
    } else {
        g_Scores.unkAD = 0;
        g_Scores.highscore++;
    }
    g_GameLogic.homeTeamBattingInd_fieldingTeam ^= 1;
    g_GameLogic.awayTeamBattingInd_battingTeam ^= 1;
    g_GameLogic.teamBatting ^= 1;
    g_GameLogic.teamFielding ^= 1;
    g_GameLogic._131 = 0;
    g_GameLogic._132 = 0;
    g_Scores.prevScore = g_Scores.team[g_Scores.unkAD].score;
    fn_3_5A684();
    fn_3_8A350();
    fn_3_F7B8();
    fn_3_75434();
    fn_3_59338();
    fn_3_7B130();
    fn_3_22850();
}

// .text:0x0005D5E8 size:0x410 mapped:0x8069C67C
void fn_3_5D5E8(void) {
    return;
}

// .text:0x0005D9F8 size:0xA4 mapped:0x8069CA8C
void fn_3_5D9F8(void) {
    if (g_Stats.unk36 == 0) {
        g_Pitcher._15C = 0;
        if (g_d_GameSettings.GameModeSelected == 4 && g_Scores.unkAD == 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
        } else if (g_GameLogic.EventTriggers_EndOfGame != 0) {
            fn_3_5A6D4(9);
        } else {
            fn_3_5A6D4(3);
        }
    }
}

// .text:0x0005DA9C size:0x244 mapped:0x8069CB30
void fn_3_5DA9C(void) {
    return;
}

// .text:0x0005DCE0 size:0x50 mapped:0x8069CD74
s32 fn_3_5DCE0(void) {
    s32 result = 0;
    if (g_Pitcher.strikeOutOrWalk == 1) {
        fn_3_736CC();
        return 1;
    }
    if (g_Pitcher.strikeOutOrWalk == 2) {
        fn_3_735A8();
        result = 1;
    }
    return result;
}

// .text:0x0005DD30 size:0x224 mapped:0x8069CDC4
void fn_3_5DD30(void) {
    return;
}

// .text:0x0005DF54 size:0x370 mapped:0x8069CFE8
void fn_3_5DF54(void) {
    return;
}

// .text:0x0005E2C4 size:0xAD4 mapped:0x8069D358
void fn_3_5E2C4(void) {
    return;
}

// .text:0x0005ED98 size:0x40 mapped:0x8069DE2C
void fn_3_5ED98(void) {
    fn_3_5A6D4(2);
    g_FieldingLogic.unkAE = 0;
    g_Pitcher.peachDaisyStarAnimationOn = 0;
}

// .text:0x0005EDD8 size:0x80 mapped:0x8069DE6C
void fn_3_5EDD8(void) {
    ballPhysica();
    fn_3_598D0();
    fn_3_8A958();

    if (g_Ball.deadBallReason != 0) {
        fn_3_5DD30();
    }

    fn_3_5C74C(0);
    fn_3_5E2C4();

    if (g_GameLogic.freeFieldingPracticeInd == 0) {
        fn_3_79ACC();

        if (g_Strikes.outs >= 3) {
            fn_3_5D094(0);
        }
    }
}

// .text:0x0005EE58 size:0x194 mapped:0x8069DEEC
void fn_3_5EE58(void) {
    if (g_Stats.unk36 != 0) {
        return;
    }
    fn_3_7CE90();
    fn_3_77914();
    g_GameLogic.playOverInd = 0;
    if (g_GameLogic.freeFieldingPracticeInd != 0) {
        fn_3_899BC();
        fn_3_9E7D4(g_GameLogic.homeTeamBattingInd_fieldingTeam);
    } else if (g_GameLogic.EventTriggers_EndOfGame != 0) {
        if (g_d_GameSettings.exhibitionMatchInd == 0 &&
            (g_GameLogic.homeTeamInd ^ (g_Scores.unkA4 == g_d_GameSettings.humanTeamNumber)) != 0) {
            fn_8006C9D8();
        }
    } else if (g_Strikes.outs >= 3) {
        if (g_FieldingLogic._107 < 1 || g_FieldingLogic._107 > 3 || g_Strikes.balls >= 4) {
            fn_3_9E7D4(g_GameLogic.homeTeamBattingInd_fieldingTeam);
        }
        if (g_d_GameSettings.GameModeSelected == 2 && (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6)) {
            fn_3_899BC();
        }
    } else {
        fn_3_899BC();
        fn_3_9E7D4(g_GameLogic.homeTeamBattingInd_fieldingTeam);
    }
    fn_3_5A6D4(8);
    if (g_GameLogic.secondaryGameMode == 0 && g_Stats.unk39 == 1) {
        g_Stats.unk39 = 2;
    }
    fn_3_BF1AC();
    fn_3_BF158();
}

// .text:0x0005EFEC size:0x168 mapped:0x8069E080
void fn_3_5EFEC(void) {
    GameControlsStruct* gl = &g_GameLogic;

    if (gl->freeFieldingPracticeInd != 0) {
        if (fn_3_B32B8() != 0) {
            return;
        }
        if (g_Practice.pauseMenuLoading != 0) {
            return;
        }
    } else {
        fn_3_AFB64();
        if (lbl_3_common_bss_34C90.field_0x1D5 != 0) {
            fn_3_AFA64();
            return;
        }
    }
    if (g_GameLogic.frameCountdownAtBeginningOfAtBatLockout != 0) {
        g_GameLogic.frameCountdownAtBeginningOfAtBatLockout--;
    }
    fn_3_75560();
    atBat_batter();
    fn_3_31594();
    fn_3_8A958();
    fn_3_5C74C(0);
    if (gl->freeFieldingPracticeInd == 0 && (g_Strikes.outs >= 3 || (g_Strikes.unk_C == 2 && g_Pitcher.strikeOutOrWalk == 1))) {
        gl = &g_GameLogic;
        if (gl->EventTriggers_EndOfGame == 0) {
            fn_3_5D094(0);
            if (gl->EventTriggers_EndOfGame != 0) {
                fn_3_59918(0xD, 0);
            } else {
                Scores* sc = &g_Scores;
                if (sc->someFlag == 0) {
                    fn_3_59918(5, 0);
                    sc->someFlag = 1;
                }
            }
        }
    }
    if (g_Pitcher.pitcherActionState == 6) {
        fn_3_5EE58();
    }
}

// .text:0x0005F154 size:0x2A8 mapped:0x8069E1E8
void fn_3_5F154(void) {
    return;
}

// .text:0x0005F3FC size:0x324 mapped:0x8069E490
void fn_3_5F3FC(void) {
    return;
}

// .text:0x0005F720 size:0x88 mapped:0x8069E7B4
void fn_3_5F720(void) {
    fn_3_F1DC();
    fn_3_751B4();
    setDefaultInMemBatter();
    fn_3_8913C();
    fn_3_58870();
    fn_3_1DEB8();
    Set_803cb848(1);
    fn_3_6EBB4(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]);
    g_FieldingLogic.unkAE = 0;
    g_GameLogic.homeRunWordAnimationCompletedInd = 0;
    g_UnkSimulation_31AC0.unk5 = 0;
    g_UnkSimulation_31AC0.unk6 = 4;
}

// .text:0x0005F7A8 size:0x188 mapped:0x8069E83C
void fn_3_5F7A8(void) {
    GameInitVariables* gs = &g_d_GameSettings;
    Scores* sc;
    s32 hs;
    u8 th;
    u8 result;

    g_GameLogic._135 = 0;
    g_GameLogic._136 = 0;
    g_RunningLogic.unk11 = 0;
    g_RunningLogic.unk13 = 0;
    g_RunningLogic.basesOccupied = 0;
    sc = &g_Scores;
    hs = sc->highscore;
    th = sc->threshold;
    if (hs > th) {
        result = 5;
    } else if (th <= 3) {
        if (th == hs && sc->unkAD != 0) {
            result = 4;
        } else {
            result = 0;
        }
    } else if (hs == th) {
        result = 4;
    } else if ((th == 9 && hs >= 7) || (th == 7 && hs >= 6)) {
        result = 3;
    } else if (hs >= 4) {
        result = 2;
    } else {
        result = 1;
    }
    g_Scores.unkAC = result;
    g_Scores.unkC1 = 0;
    g_Scores.unkC6 = 0;
    lbl_3_common_bss_37400.unk48 = 0;
    fn_3_6C13C();
    if (gs->exhibitionMatchInd == 0) {
        fn_3_16598C();
    }
    fn_3_5A684();
    fn_3_75434();
    fn_3_59338();
    fn_3_8A350();
    fn_3_1E178();
    fn_3_AFDA4();
    fn_3_6C13C();
    fn_3_7B130();
    setBatterContactConstants();
    fn_3_8A1D8();
    fn_3_7AFE4();
    fn_3_1E154();
    fn_3_6C108();
    g_Strikes.strikes = 0;
    g_Strikes.balls = 0;
    g_Strikes.unk_1E = -1;
    g_Strikes.unk_21 = 0;
    g_GameLogic.frameCountdownAtBeginningOfAtBatLockout = 0x5A;
    g_GameLogic._13D = 0;
}

// .text:0x0005F930 size:0x558 mapped:0x8069E9C4
void fn_3_5F930(void) {
    return;
}

// .text:0x0005FE88 size:0x88 mapped:0x8069EF1C
void fn_3_5FE88(void) {
    switch (g_GameLogic._125) {
    case 0:
        fn_800B0A5C_insertQueue(possiblyTransitionBlackScreen, 2);
        g_GameLogic._125 = 1;
        break;
    case 1:
        fn_800B0A5C_insertQueue(fn_3_5BAC, 4);
        g_GameLogic._125 = 2;
        break;
    default:
        fn_3_5A6D4(5);
        break;
    }
}

// .text:0x0005FF10 size:0x20C mapped:0x8069EFA4
void fn_3_5FF10(void) {
    return;
}

// .text:0x0006011C size:0x64C mapped:0x8069F1B0
void fn_3_6011C(void) {
    return;
}
