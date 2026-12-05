#include "game/gap_106DFC.h"
#include "game/substitution_state.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_1C0.h"
#include "game/gap_5985C.h"
#include "game/gap_90754.h"
#include "game/m_sound.h"
#include "game/rep_1D58.h"
#include "game/gap_9CD90.h"
#include "game/gap_464.h"
#include "game/gap_6D4A0.h"
/* gap_6C854.h has a conflicting lbl_80366158 object view. */
s32 fn_3_6C938(s32 arg0, s32 arg1);

extern void fn_800246D4(s32 (*compareFn)(u8*, u8*), u8* out, u8* in, u32 elemSize, u8 count);
extern void fn_8001CA40(s32 arg0);
extern void fn_80011BE4(s32 arg0);
extern void fn_80035B50(s32 arg0);
extern void fn_80018B38(void);

extern u8 lbl_3_data_18910[];
extern u8 lbl_3_data_228[];

void fn_3_90064(s32 param);

// .text:0x00106DFC size:0x54 mapped:0x80745E90
void fn_3_106DFC(void) {
    g_Camera.unkAB0 = _OSAllocFromHeap(4, 0x8000);
    g_Camera.unk146C = _OSAllocFromHeap(4, 0x8000);
}

extern CompressedDiskRead lbl_3_data_20FDC;

// .text:0x00106E50 size:0x60 mapped:0x80745EE4
s32 fn_3_106E50(void) {
    if (lbl_803C6CF8.allowLoad == 1) {
        g_Camera.unk1B4 = ARAMTransfer(&lbl_3_data_20FDC, 0, 0, 0);
        return 1;
    }
    return 0;
}

// .text:0x00106EB0 size:0x24 mapped:0x80745F44
void fn_3_106EB0(void) {
    fn_3_90064(0x30B);
}

// .text:0x00106ED4 size:0x1A4 mapped:0x80745F68
void fn_3_106ED4(void) {
    return;
}

// .text:0x00107078 size:0x2C mapped:0x8074610C

void fn_3_107078(void) {
    if (*((u8*) &g_Minigame + (s8) g_Minigame._1908 + 0x18E8) == 1) {
        g_Minigame._1A3F = 1;
    }
}

extern s16 lbl_3_data_2137C[];
enum { MINIGAME_TRANSITION_STATUS_24 = 0x24 };

// .text:0x001070A4 size:0x188 mapped:0x80746138
// Advance the minigame result transition through its timed and input-driven phases.
void fn_3_1070A4(void) {
    GameControlsStruct* game = &g_GameLogic;
    switch (game->_125) {
    case TRANSITION_CALCULATION_TYPE_0:
        g_Minigame._1A3D = g_Minigame._1907;
        g_Minigame._1A3E = 1;
        lbl_3_common_bss_32724.unk_0xB8 = 0;
        if (g_Minigame._1907 == 1 && g_Minigame.players._18E8[g_Minigame._1908] == 1) {
            g_Minigame._1A3F = 1;
        }
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        game->_125 = TRANSITION_CALCULATION_TYPE_1;
        break;
    case TRANSITION_CALCULATION_TYPE_1:
        changeScene(SCENE_ID_AT_BAT, 6);
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == lbl_3_data_2137C[1]) {
            lbl_3_common_bss_32724.unk_0xB8 = 1;
        }
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 300) {
            game->_125 = TRANSITION_CALCULATION_TYPE_2;
        }
        break;
    case TRANSITION_CALCULATION_TYPE_2:
        if (fn_3_6C938(1, PAD_BUTTON_A | PAD_BUTTON_START)) {
            game->_125 = TRANSITION_CALCULATION_TYPE_6;
        }
        break;
    case TRANSITION_CALCULATION_TYPE_6:
        game->_125 = TRANSITION_CALCULATION_TYPE_7;
        break;
    case TRANSITION_CALCULATION_TYPE_7:
        if (game->FrameCountOfCurrentAtBat_Copy > 60) {
            game->_125 = TRANSITION_CALCULATION_TYPE_8;
        }
        break;
    case TRANSITION_CALCULATION_TYPE_8:
        lbl_3_common_bss_34C90.field_0x1D1 = 0;
        lbl_3_common_bss_34C90.field_0x1D2 = 0;
        if (g_Minigame._19E7 == 1) {
            fn_3_5A6D4(MINIGAME_TRANSITION_STATUS_24);
        } else {
            fn_3_5A6D4(GAME_STATUS_MINIGAME_POST_MENU);
        }
        break;
    }
}

// .text:0x0010722C size:0x320 mapped:0x807462C0
void fn_3_10722C(void) {
    return;
}

// .text:0x0010754C size:0x140 mapped:0x807465E0
void fn_3_10754C(Minigame10754COut* out) {
    MinigameStanding standings[4];
    u32 i;

    fn_8006C398(out);
    if (g_Minigame._1A3C != 0 && g_Minigame._1908 >= 0 && g_Minigame._1908 < 4) {
        i = 0;
        do {
            out->points[i] = g_Minigame.unk1E10[i];
            i++;
        } while (i < 6);
        i = 0;
        do {
            out->flags[i] = g_Minigame.unk1E1C[i];
            i++;
        } while (i < 6);
        fn_3_1079C8(standings, 1);
        i = 0;
        do {
            if ((u8)standings[i].id == g_Minigame._1908) {
                out->eliminated = standings[i].eliminated;
            }
            i++;
        } while (i < g_Minigame.miniGameNumberOfParticipants);
        out->unk13 = g_Minigame.field_1E22[g_Minigame._1908];
        out->charID = inMemRoster[0][g_Minigame.players.characterIndex[g_Minigame._1908]].stats.CharID;
    }
}

// .text:0x0010768C size:0xF8 mapped:0x80746720

typedef struct {
    u8 _pad0[0x1A];
    u16 unk1A; /* 0x1A */
} MinigameQueueView;

void fn_3_10768C(void) {
    switch (g_GameLogic._125) {
    case 0:
        g_Minigame.GameMode_MiniGame = g_Minigame.unk1E1C[g_Minigame.field_1E26[4]++];
        changeScene(1, 6);
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (((MinigameQueueView*)g_Minigame.unk1E04)->unk1A != 0) {
            changeScene(3, 6);
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        if (lbl_8037169C._13 != 0) {
            g_GameLogic._125 = 3;
        }
        break;
    case 3:
        g_GameLogic._125 = 4;
        break;
    case 4:
        fn_3_5A6D4(0x21);
        break;
    }
}

extern void fn_80062A94(void);
extern void fn_80062A74(void);

// .text:0x00107784 size:0x174 mapped:0x80746818
void fn_3_107784(void) {
    GameControlsStruct* gl = &g_GameLogic;

    switch (gl->_125) {
    case 0:
        gl->_125++;
        g_Minigame.battingHandedness[7] = 0;
        if (g_Minigame.battingHandedness[5] == 0) {
            fn_800B0A5C_insertQueue(fn_80062A94, 1);
        }
        break;
    case 1:
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        gl->_125++;
        break;
    case 2:
        fn_3_10B27C();
        if (g_Minigame.battingHandedness[6] == 2) {
            gl->_125 = 5;
        } else if (g_Minigame.battingHandedness[6] != 0) {
            gl->_125++;
        }
        break;
    case 3:
        changeScene(3, 6);
        if (lbl_8037169C._13 != 0) {
            gl->_125++;
        }
        break;
    case 4:
        fn_80062A74();
        g_Minigame.battingHandedness[5] = 0;
        fn_3_5A6D4(0x29);
        break;
    case 5:
        changeScene(3, 6);
        if (lbl_8037169C._13 != 0) {
            gl->_125 = 6;
        }
        break;
    case 6:
        fn_3_5A6D4(0x1E);
        break;
    }
}

// .text:0x001078F8 size:0x90 mapped:0x8074698C
void fn_3_1078F8(void) {
    u32 i;

    memset(&g_Minigame.unk1E04, 0, 0x28);
    g_Minigame._1A3D = 0;
    g_Minigame._1A3F = 0;
    g_hugeAnimStruct.renderStadiumFlag = 0;
    i = 0;
    do {
        g_Minigame.unk1E1C[i] = i + 1;
        i++;
    } while (i < 6);
    fn_3_9DC18(g_Minigame.unk1E1C, 6, 0);
    fn_3_5A6D4(0x28);
}

// .text:0x00107988 size:0x40 mapped:0x80746A1C
s32 fn_3_107988(u32 arg0) {
    u32 i;
    s32 count = g_Minigame.field_1E26[4] - 1;

    for (i = 0; i < count; i++) {
        if (g_Minigame.unk1E1C[i] == arg0) {
            return 1;
        }
    }
    return 0;
}

// .text:0x001079C8 size:0x1D4 mapped:0x80746A5C
void fn_3_1079C8(MinigameStanding* out, s32 arg1) {
    MiniGameStruct* mg = &g_Minigame;
    u8 order[4];
    s16 score[4];
    u32 i;

    i = 0;
    do {
        order[i] = i;
        i++;
    } while (i < g_Minigame.miniGameNumberOfParticipants);
    switch (arg1) {
    case 0:
    default:
        fn_800246D4(fn_3_107C04, order, order, 1, mg->miniGameNumberOfParticipants);
        i = 0;
        do {
            score[i] = g_Minigame.miniGameCurrentPoints[i];
            i++;
        } while (i < mg->miniGameNumberOfParticipants);
        break;
    case 1:
        fn_800246D4(fn_3_107BD0, order, order, 1, mg->miniGameNumberOfParticipants);
        i = 0;
        do {
            score[i] = g_Minigame.field_1E22[i];
            i++;
        } while (i < g_Minigame.miniGameNumberOfParticipants);
        break;
    case 2:
        fn_800246D4(fn_3_107B9C, order, order, 1, mg->miniGameNumberOfParticipants);
        i = 0;
        do {
            score[i] = g_Minigame.field_1E26[i];
            i++;
        } while (i < g_Minigame.miniGameNumberOfParticipants);
        break;
    }
    out[0].id = order[0];
    out[0].eliminated = 0;
    for (i = 1; i < mg->miniGameNumberOfParticipants; i++) {
        out[i].id = order[i];
        if (score[order[i]] == score[order[i - 1]]) {
            out[i].eliminated = out[i - 1].eliminated;
        } else {
            out[i].eliminated = i;
        }
    }
}

// .text:0x00107B9C size:0x34 mapped:0x80746C30
s32 fn_3_107B9C(u8* a, u8* b) {
    u8 ib = *b;
    u8 ia = *a;
    u8 keyB = g_Minigame.field_1E26[ib];
    if (keyB == g_Minigame.field_1E26[ia]) {
        goto same;
    }
    return keyB - g_Minigame.field_1E26[ia];
same:
    return ia - ib;
}

// .text:0x00107BD0 size:0x34 mapped:0x80746C64
s32 fn_3_107BD0(u8* a, u8* b) {
    u8 ib = *b;
    u8 ia = *a;
    u8 keyB = g_Minigame.field_1E22[ib];
    if (keyB == g_Minigame.field_1E22[ia]) {
        goto same;
    }
    return keyB - g_Minigame.field_1E22[ia];
same:
    return ia - ib;
}

// .text:0x00107C04 size:0x3C mapped:0x80746C98
s32 fn_3_107C04(u8* a, u8* b) {
    u8 ib = *b;
    u8 ia = *a;
    s16 keyB = g_Minigame.miniGameCurrentPoints[ib];
    s16 keyA = g_Minigame.miniGameCurrentPoints[ia];
    if (keyB == keyA) {
        goto same;
    }
    return keyB - keyA;
same:
    return ia - ib;
}

// .text:0x00107C40 size:0x48 mapped:0x80746CD4
s32 fn_3_107C40(void) {
    u32 i;

    for (i = 1; i < g_Minigame.miniGameNumberOfParticipants; i++) {
        if (g_Minigame.miniGameCurrentPoints[i] != g_Minigame.miniGameCurrentPoints[0]) {
            return 0;
        }
    }
    return 1;
}

// .text:0x00107C88 size:0x48 mapped:0x80746D1C
s32 fn_3_107C88(void) {
    u32 i;

    for (i = 1; i < g_Minigame.miniGameNumberOfParticipants; i++) {
        if (g_Minigame.minigamePointsPair[i].current != g_Minigame.minigamePointsPair[0].current) {
            return 0;
        }
    }
    return 1;
}

// .text:0x00107CD0 size:0x64 mapped:0x80746D64
u8 fn_3_107CD0(void) {
    u8 sp8;
    u8 *p = &sp8;
    u32 i = 0;
    do {
        *p = i;
        i++;
        p++;
    } while (i < (u8)g_Minigame.miniGameNumberOfParticipants);
    fn_800246D4(fn_3_107D34, &sp8, &sp8, 1, g_Minigame.miniGameNumberOfParticipants);
    return sp8;
}

// .text:0x00107D34 size:0x3C mapped:0x80746DC8
s32 fn_3_107D34(u8* a, u8* b) {
    u8 ib = *b;
    u8 ia = *a;
    s16 keyB = g_Minigame.minigamePointsPair[ib].current;
    if (keyB == g_Minigame.minigamePointsPair[ia].current) {
        goto same;
    }
    return keyB - g_Minigame.minigamePointsPair[ia].current;
same:
    return ia - ib;
}

// .text:0x00107D70 size:0x44 mapped:0x80746E04
u8 fn_3_107D70(s8 arg0) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES && arg0 >= 0 && arg0 < 4) {
        return g_Minigame.player_states[arg0];
    }
    return 0;
}

// .text:0x00107DB4 size:0x44 mapped:0x80746E48
u8 fn_3_107DB4(s8 arg0) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES && arg0 >= 0 && arg0 < 4) {
        return g_Minigame.field_1DC4[arg0];
    }
    return 0;
}

// .text:0x00107DF8 size:0x44 mapped:0x80746E8C
u32 fn_3_107DF8(s8 arg0) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES && arg0 >= 0 && arg0 < 4) {
        return g_Minigame.field_1DC0[arg0];
    }
    return 0;
}

// .text:0x00107E3C size:0x44 mapped:0x80746ED0
u32 minigame_checkIfAIInputIs_Algorithmic_Or_ControllerBased(s8 arg0) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES && arg0 >= 0 && arg0 < 4) {
        return g_Minigame._1DBC[arg0];
    }
    return 0;
}

// .text:0x00107E80 size:0x3B0 mapped:0x80746F14
void fn_3_107E80(void) {
    return;
}

// .text:0x00108230 size:0x284 mapped:0x807472C4
void fn_3_108230(void) {
    return;
}

// .text:0x001084B4 size:0x3A0 mapped:0x80747548
void fn_3_1084B4(void) {
    return;
}

// .text:0x00108854 size:0x194 mapped:0x807478E8
s32 fn_3_108854(void) {
    return 0;
}

// .text:0x001089E8 size:0x26C mapped:0x80747A7C
void fn_3_1089E8(void) {
    return;
}

// .text:0x00108C54 size:0x600 mapped:0x80747CE8
void fn_3_108C54(void) {
    return;
}

// .text:0x00109254 size:0x2D8 mapped:0x807482E8
void fn_3_109254(void) {
    return;
}

// .text:0x0010952C size:0x7BC mapped:0x807485C0
void fn_3_10952C(void) {
    return;
}

// .text:0x00109CE8 size:0xA0 mapped:0x80748D7C
static inline MinigameModeData* fn_3_109CE8_getModeData(void) {
    u8 mode;
    if (g_Minigame._1A3C != 0) {
        return &lbl_803616CC.modes[6];
    }
    mode = g_Minigame.GameMode_MiniGame;
    if (mode != 0) {
        return &lbl_803616CC.modes[mode - 1];
    }
    return &lbl_803616CC.base;
}

u32 fn_3_109CE8(MinigameScoreEntry* entry) {
    MinigameModeData* data;
    s32 score;
    u32 i;

    if (g_Minigame._1907 == 1) {
        data = fn_3_109CE8_getModeData();
        score = entry->score;
        i = 0;
        do {
            if (score > data->entries[i].score) {
                break;
            }
            if (score == data->entries[i].score && entry->sub > data->entries[i].sub) {
                break;
            }
            i++;
        } while (i < 5);
        return i;
    }
}

// .text:0x00109D88 size:0x58 mapped:0x80748E1C
MinigameModeData* fn_3_109D88(void) {
    u8 mode;
    if (g_Minigame._1A3C != 0) {
        return &lbl_803616CC.modes[6];
    }
    mode = g_Minigame.GameMode_MiniGame;
    if (mode != 0) {
        return &lbl_803616CC.modes[mode - 1];
    }
    return &lbl_803616CC.base;
}

// .text:0x00109DE0 size:0x23C mapped:0x80748E74
void fn_3_109DE0(void) {
    return;
}

// .text:0x0010A01C size:0x84 mapped:0x807490B0
void fn_3_10A01C(void) {
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
        fn_3_1128E8();
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL) {
        fn_3_1160B8();
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
        fn_3_1323CC();
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT) {
        fn_3_141A2C();
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
        fn_3_1471C0();
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        fn_3_13C464();
    }
}

// .text:0x0010A0A0 size:0xCA8 mapped:0x80749134
void fn_3_10A0A0(void) {
    return;
}

// .text:0x0010AD48 size:0xD0 mapped:0x80749DDC
void fn_3_10AD48(void) {
    s32 order[4];
    s32 i;

    order[0] = -1;
    order[1] = -1;
    order[2] = -1;
    order[3] = -1;
    for (i = 0; i < 4; i++) {
        if (g_Minigame.players.characterIndex[i] >= 0) {
            order[i] = i;
        }
    }
    fn_3_9E078(order, g_Minigame.miniGameNumberOfParticipants, 0);
    g_Minigame.players.battingOrder[0] = order[0];
    g_Minigame.players.battingOrder[1] = order[1];
    g_Minigame.players.battingOrder[2] = order[2];
    g_Minigame.players.battingOrder[3] = order[3];
}

// .text:0x0010AE18 size:0xD8 mapped:0x80749EAC
void fn_3_10AE18(void) {
    s32 order[4];
    s32 i;

    order[0] = -1;
    order[1] = -1;
    order[2] = -1;
    order[3] = -1;
    for (i = 0; i < 4; i++) {
        if (g_Minigame.players.characterIndex[i] >= 0) {
            order[i] = i;
        }
    }
    fn_3_9E078(order, g_Minigame.miniGameNumberOfParticipants, 0);
    g_Minigame.players.battingOrder[0] = order[0];
    g_Minigame.players.battingOrder[1] = order[1];
    g_Minigame.players.battingOrder[2] = order[2];
    g_Minigame.players.battingOrder[3] = order[3];
    fn_3_5A6D4(0x1A);
}

// .text:0x0010AEF0 size:0x310 mapped:0x80749F84
void fn_3_10AEF0(void) {
    return;
}

// .text:0x0010B200 size:0x7C mapped:0x8074A294
void fn_3_10B200(void) {
    if (g_d_GameSettings.GameModeSelected != 6) {
        g_hugeAnimStruct.field268_0x3078 = 0;
    }

    fn_80035B50(0xD);
    fn_3_B95EC();
    fn_3_5E60();
    fn_80018B38();
    fn_3_909B0();
    fn_3_9081C();
    fn_80035B50(0x11);

    g_Minigame._19DF = 0x1E;
    fn_3_5A6D4(0x1D);
}

// .text:0x0010B27C size:0x654 mapped:0x8074A310
void fn_3_10B27C(void) {
    return;
}

// .text:0x0010B8D0 size:0x5AC mapped:0x8074A964
void fn_3_10B8D0(void) {
    return;
}

// .text:0x0010BE7C size:0x5D4 mapped:0x8074AF10
void fn_3_10BE7C(void) {
    return;
}

extern u8 lbl_800E86F0[12];

static inline void loadMinigameStats(s32 slot, s32 charID) {
    CharacterStats* stats = &inMemRoster[0][slot];

    memcpy(stats, &lbl_8034E9A0[charID], sizeof(CharacterStats));
    if (g_Minigame.players._18D0[slot + 4] != 0) {
        stats->stats.SlapContactSize += lbl_800E86F0[0];
        stats->stats.ChargeContactSize += lbl_800E86F0[1];
        stats->stats.SlapHitPower += lbl_800E86F0[2];
        stats->stats.ChargeHitPower += lbl_800E86F0[3];
        stats->stats.BuntingContactSize += lbl_800E86F0[4];
        stats->stats.Speed += lbl_800E86F0[5];
        stats->stats.ThrowingArm += lbl_800E86F0[6];
        stats->stats.CurveBallSpeed += lbl_800E86F0[7];
        stats->stats.FastBallSpeed += lbl_800E86F0[8];
        stats->stats.cursedBall += lbl_800E86F0[9];
        stats->stats.Curve += lbl_800E86F0[10];
        stats->stats.curveControl += lbl_800E86F0[11];
    }
}

// .text:0x0010C450 size:0x13C mapped:0x8074B4E4
void fn_3_10C450(s32 slot, s32 charID) {
    loadMinigameStats(slot, charID);
}

// .text:0x0010C58C size:0x218 mapped:0x8074B620
void fn_3_10C58C(void) {
    MiniGameStruct* game = &g_Minigame;
    s32 i;

    for (i = 0; i < 4; i++) {
        game->players.characterIndex[i] = -1;
        game->players.battingHandedness[i] = 0;
        game->players._18D0[i] = 0xFF;
    }
    game->miniGameNumberOfParticipants = 0;
    game->_1907 = 0;
    fn_3_10BE7C();
    for (i = 0; i < 4; i++) {
        if (g_Minigame._19DA[i] >= 0) {
            g_Minigame.players.characterIndex[game->miniGameNumberOfParticipants] = i;
            g_Minigame.players.battingHandedness[game->miniGameNumberOfParticipants] = g_Minigame._19DA[i];
            if (g_Minigame.players.battingHandedness[game->miniGameNumberOfParticipants] == 0) {
                game->_1907++;
            }
            loadMinigameStats(i, g_Minigame.teamEntries[i].fieldA);
            g_Minigame.players._18D0[game->miniGameNumberOfParticipants] = inMemRoster[0][i].stats.CharID;
            game->miniGameNumberOfParticipants++;
        }
    }
}

// .text:0x0010C7A4 size:0x78 mapped:0x8074B838
void fn_3_10C7A4(void) {
    s32 i;

    fn_8001CA40(0);
    for (i = 0; i < 4; i++) {
        fn_80011BE4(i);
        g_Minigame.teamEntries[i]._1 = 0;
        g_Minigame.teamEntries[i].fieldB = -1;
    }
}

// .text:0x0010C81C size:0x404 mapped:0x8074B8B0
void fn_3_10C81C(void) {
    return;
}

// .text:0x0010CC20 size:0x19EC mapped:0x8074BCB4
void fn_3_10CC20(void) {
    return;
}

// .text:0x0010E60C size:0x9A0 mapped:0x8074D6A0
void fn_3_10E60C(void) {
    return;
}

// .text:0x0010EFAC size:0x228 mapped:0x8074E040
extern u8 lbl_3_data_21268[];

void fn_3_10EFAC(void) {
    InputStruct* in = &g_Controls[lbl_80366158._27];
    u8 id;

    if (lbl_3_common_bss_32724.unk_BB == 0) {
        if (in->newButtonInput & 0x100) {
            id = lbl_3_data_21268[(s8)g_Minigame._19E1];
            if (id == 6 && g_d_GameSettings._12 < 1) {
                sndFXStartEx(0x1BA, lbl_800EFBA4.unk3, 0x3F, 0);
            } else if (id == 7 && g_d_GameSettings._12 < 2) {
                sndFXStartEx(0x1BA, lbl_800EFBA4.unk3, 0x3F, 0);
            } else {
                g_GameLogic._125 = 3;
                sndFXStartEx(0x1B8, lbl_800EFBA4.confirmVolume, 0x3F, 0);
            }
        } else if (in->newButtonInput & 0x200) {
            fn_3_5B408();
            g_GameLogic._125 = 5;
            sndFXStartEx(0x1B9, lbl_800EFBA4.alertVolume, 0x3F, 0);
        } else if (in->_08 & 1) {
            if ((s8)g_Minigame._19E1 != 0) {
                g_Minigame._19E1--;
                sndFXStartEx(0x1B7, lbl_800EFBA4.menuVolume, 0x3F, 0);
            }
        } else if (in->_08 & 2) {
            if ((s8)g_Minigame._19E1 < 6) {
                g_Minigame._19E1++;
                sndFXStartEx(0x1B7, lbl_800EFBA4.menuVolume, 0x3F, 0);
            }
        }
    }
    g_Minigame.GameMode_MiniGame = lbl_3_data_21268[(s8)g_Minigame._19E1];
    if (g_Minigame.GameMode_MiniGame == 7) {
        g_Minigame._1A3C = 1;
    } else {
        g_Minigame._1A3C = 0;
    }
    lbl_3_common_bss_32724.unk_B9 = g_Minigame._19E1;
}

// .text:0x0010F1D4 size:0x204 mapped:0x8074E268
extern void fn_8004CC18(void);

void fn_3_10F1D4(void) {
    GameControlsStruct* gl = &g_GameLogic;

    switch (gl->_125) {
    case 0:
        changeScene(6, 6);
        gl->_125++;
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_hugeAnimStruct.renderStadiumFlag = 0;
        g_Minigame._19E4_u8 = 0;
        break;
    case 1:
        if (gl->FrameCountOfCurrentAtBat_Copy > 0x14) {
            gl->_125++;
        }
        break;
    case 2:
        fn_3_10EFAC();
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        break;
    case 3:
        if (lbl_3_common_bss_32724.unk_BB == 0) {
            gl->_125++;
        }
        break;
    case 4:
        if (g_Minigame.GameMode_MiniGame >= 1 && g_Minigame.GameMode_MiniGame <= 6) {
            if (g_Minigame._190A != 0) {
                g_Minigame._19E4_u8 = 0;
            } else {
                g_Minigame._19E4_u8 = g_d_GameSettings.miniGameLevels[g_Minigame.GameMode_MiniGame];
            }
        }
        fn_3_5A6D4(0x1E);
        break;
    case 5:
        switch (fn_3_5B380(g_Controls[lbl_80366158._27].newButtonInput)) {
        case 1:
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            gl->_125++;
            break;
        case 2:
            gl->_125 = 2;
            break;
        }
        break;
    case 6:
        if (gl->FrameCountOfCurrentAtBat_Copy > 0x2D) {
            changeScene(4, 6);
        }
        if (lbl_8037169C._13 != 0) {
            fn_80062A74();
            g_Minigame.battingHandedness[5] = 0;
            gl->_125++;
        }
        break;
    case 7:
        fn_8004CC18();
        g_GameLogic.framesOfExitingToMenu = 1;
        break;
    }
}

extern CompressedDiskRead lbl_3_data_21EC8[];
extern s32 fn_80035838(CompressedDiskRead* list, s32 count);
extern void fn_800189E4(void);

// .text:0x0010F3D8 size:0x178 mapped:0x8074E46C
static inline void resetTeamEntries_10F3D8(void) {
    s32 i;
    s32 zero = 0;
    s8 minusOne = -1;

    fn_8001CA40(0);
    i = 0;
    do {
        fn_80011BE4(i);
        g_Minigame.teamEntries[i]._1 = zero;
        g_Minigame.teamEntries[i].fieldB = minusOne;
        i++;
    } while (i < 4);
}

void fn_3_10F3D8(void) {
    switch (g_GameLogic._125) {
    case 0:
        fn_3_8B318(-1);
        resetTeamEntries_10F3D8();
        lbl_3_common_bss_34C58._2C = 0;
        g_GameLogic._125++;
    case 1:
        if (fn_3_90928() != 0) {
            g_GameLogic._125++;
        }
        break;
    case 2:
        if (fn_80035838(&lbl_3_data_21EC8[29], 9) != 0) {
            g_GameLogic._125++;
        }
        break;
    case 3:
        if (g_d_GameSettings.GameModeSelected == 7) {
            if (fn_80035838(&lbl_3_data_21EC8[13], 0x11) != 0) {
                g_GameLogic._125++;
            }
        } else {
            g_GameLogic._125++;
        }
        break;
    default:
        fn_800189E4();
        fn_800B0A5C_insertQueue(fn_80062A94, 1);
        g_Minigame.battingHandedness[5] = 1;
        fn_3_5A6D4(g_Minigame._19DF);
        break;
    }
}

// .text:0x0010F550 size:0x14 mapped:0x8074E5E4
void fn_3_10F550(u8 arg0, s16 arg1) {
    g_Minigame._1A41 = arg0;
    g_Minigame.someGraphicFrameCountdown = arg1;  /* stb then sth */
}

// .text:0x0010F564 size:0x58 mapped:0x8074E5F8
s32 fn_3_10F564(void) {
    if ((s8)g_Minigame._1A2C == -1) {
        if (lbl_3_data_228[0x10] != 0) {
            g_Minigame._1A2C = lbl_3_data_18910[g_Minigame.GameMode_MiniGame];
            return 0;
        }
        return 1;
    }
    return 0;
}

// .text:0x0010F5BC size:0xC8 mapped:0x8074E650
void fn_3_10F5BC(void) {
    if ((s8)g_Minigame._1A2C >= 0) {
        g_hugeAnimStruct.renderStadiumFlag = 0;
        fn_3_B95EC();
        fn_3_5E60();
    }
    g_Minigame._1A2C = -1;
    lbl_3_data_228[0x10] = 0;
    g_d_GameSettings.StadiumID = lbl_3_data_18910[g_Minigame.GameMode_MiniGame];
    g_d_GameSettings.miniGameStadiumIndicator = 0;
    if (g_d_GameSettings.StadiumID == 0 || g_d_GameSettings.StadiumID == 4 || g_d_GameSettings.StadiumID == 1 || g_d_GameSettings.StadiumID == 3) {
        g_d_GameSettings.miniGameStadiumIndicator = 1;
    }
    fn_800B0A5C_insertQueue(manageStadiumLoading, 0);
}

// .text:0x0010F684 size:0x298 mapped:0x8074E718
void fn_3_10F684(void) {
    return;
}

// .text:0x0010F91C size:0x258 mapped:0x8074E9B0
void fn_3_10F91C(void) {
    return;
}

// .text:0x0010FB74 size:0x70 mapped:0x8074EC08
void fn_3_10FB74(void) {
    switch (g_GameLogic._125) {
    case 0:
        lbl_3_common_bss_32724.unkD8 = 0;
        lbl_3_common_bss_34C58._2C = 0;
        g_GameLogic._125 += 1;
        break;
    }
    g_hugeAnimStruct.field269_0x307a = 0;
    fn_3_5A6D4(0x1D);
}

// .text:0x0010FBE4 size:0x1E4 mapped:0x8074EC78
void fn_3_10FBE4(void) {
    return;
}

// .text:0x0010FDC8 size:0x6E0 mapped:0x8074EE5C
void fn_3_10FDC8(void) {
    return;
}

// .text:0x001104A8 size:0x2C mapped:0x8074F53C
void fn_3_1104A8(void) {
    s8 i = 0;
    do {
        g_Minigame._1DBC[i] = 0;
        i++;
    } while (i < 4);
}

// .text:0x001104D4 size:0x160 mapped:0x8074F568
void fn_3_1104D4(void) {
    return;
}
