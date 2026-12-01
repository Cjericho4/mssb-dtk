#include "game/rep_720.h"
#include "UnknownHeaders.h"
#include "game/rep_3090.h"
#include "header_rep_data.h"
#include "stl/math.h"
#include "Dolphin/GX/GXTransform.h"

// .text:0x00014BB4 size:0x268 mapped:0x80653C48
static inline f64 applyShakeSign(f64 amount, f64 sign) {
    return amount * sign;
}

void fn_3_14BB4(CameraView* view) {
    Mtx inverse;
    Vec offset;
    f64 sign;

    if ((u32)lbl_3_bss_44 == 0) {
        lbl_3_bss_44 = 0;
        fn_800528AC(NULL);
        return;
    }
    sign = -((rand() % 2) * 2) + 1;
    offset.x = applyShakeSign(0.02 * ((f32)rand() / 32767.0f) + 0.02, sign);
    sign = -((rand() % 2) * 2) + 1;
    offset.y = applyShakeSign(0.05 * ((f32)rand() / 32767.0f) + 0.05, sign);
    rand();
    offset.z = lbl_3_rodata_788 * (-((rand() % 2) * 2) + 1);
    PSMTXInverse(view->viewMtx, inverse);
    PSMTXMultVecSR(inverse, &offset, &offset);
    view->pos.x += offset.x;
    view->pos.y += offset.y;
    view->pos.z += offset.z;
    view->target.x += offset.x;
    view->target.y += offset.y;
    view->target.z += offset.z;
    lbl_3_bss_44--;
}

// .text:0x00014E1C size:0x34 mapped:0x80653EB0
void fn_3_14E1C(void) {
    // 1. lis r3, lbl_3_bss_44@ha
    // 2. addi r4, r3, lbl_3_bss_44@l
    // Anchoring the pointer to bssPtr ensures r4 is prepared.
    s32 *bssPtr = &lbl_3_bss_44;
    
    // 3. li r0, 0
    // 4. stw r0, 0(r4)
    *bssPtr = 0;

    // 5. li r3, 0 (passing NULL)
    // Overwrites r3 with 0, matching the assembly.
    fn_800528AC(NULL);

}

// .text:0x00014E50 size:0x34 mapped:0x80653EE4
// One register is STWU instead of STW
void fn_3_14E50(void) {
    void (*callback)(void) = (void (*)(void))fn_3_14BB4; // Anchors to r3
    s32 *bssPtr = &lbl_3_bss_44;        // Anchors to r4

    // stw r0, lbl_3_bss_44@l(r4)
    *bssPtr = 5;

    // Call using r3. r4 remains loaded with bssPtr from the store.
    fn_800528AC(callback); 
}

// .text:0x00014E84 size:0x3C mapped:0x80653F18

void fn_3_14E84(void) {
    /* lbz r0, 0x133(r3) -> cmplwi r0, 2 -> bnelr */
    if (g_FieldingLogic.unk133 != 2) {
        return;
    }

    /* lwz r4, g_pCamera(r3) -> lha r0, 0xaa4(r4) -> cmpwi r0, 0 -> bnelr */
    if (g_pCamera->unkAA4 != 0) {
        return;
    }

    /* lwz r0, 0x24(r3) -> sth r0, 0xaa4(r4) */
    /* Note: sth uses the lower 16 bits of the word loaded from g_Stats */
    g_pCamera->unkAA4 = g_Stats.unk24;
}

// .text:0x00014EC0 size:0x28 mapped:0x80653F54
void fn_3_14EC0(void) {
    if (g_pCamera->unk_A50 == -1) {
        g_pCamera->unk_A50 = g_Strikes.unk_C;
    }
}

// .text:0x00014EE8 size:0x3C mapped:0x80653F7C

/**
 * @address 00014EE8
 */
void fn_3_14EE8(void) {
    /* lbz r0, 0x91(r3) -> cmplwi r0, 0x1 -> bnelr */
    if (g_Batter.contactMadeInd != 1) {
        return;
    }

    /* lwz r4, g_pCamera@l(r3) -> lha r0, 0xaa6(r4) -> cmpwi r0, -1 -> bnelr */
    if (g_pCamera->unkAA6 != -1) {
        return;
    }

    /* lis r3, g_Ball@ha -> addi r3, r3, g_Ball@l -> lha r0, 0x1b9c(r3) */
    /* sth r0, 0xaa6(r4) */
    g_pCamera->unkAA6 = g_Ball.Hit_HorizontalAngle;
}

// .text:0x00014F24 size:0x44 mapped:0x80653FB8

void fn_3_14F24(void) {
    // lha r0, 0x2(r3) -> cmpwi r0, 0x24 -> bltlr
    if (lbl_3_common_bss_32A94.unk2 < 0x24) {
        return;
    }

    // cmpwi r0, 0x26 -> bgtlr
    if (lbl_3_common_bss_32A94.unk2 > 0x26) {
        return;
    }

    // lwz r4, g_pCamera@l(r3) -> lha r0, 0xa9c(r4) -> cmpwi r0, 0 -> bnelr
    if (g_pCamera->unkA9C != 0) {
        return;
    }

    // lwz r0, 0x24(r3) -> sth r0, 0xa9c(r4)
    g_pCamera->unkA9C = (s16)g_Stats.unk24;
}

// .text:0x00014F68 size:0x60 mapped:0x80653FFC
void fn_3_14F68(void) {
    if (g_FieldingLogic.unk133 != 2) return;
    if (g_pCamera->unkAC4 != 0) return;
    g_pCamera->unkAC4 = g_FieldingLogic.unk114;
    g_pCamera->unkA9A = g_Ball.fielderWBallIndex;
    g_pCamera->unkA98 = (s16)g_Stats.unk24;
}

// .text:0x00014FC8 size:0x3C mapped:0x8065405C

/**
 * @address 00014FC8
 */
void fn_3_14FC8(void) {
    /* lis r3, lbl@ha -> addi r3, r3, lbl@l -> lha r0, 0x4(r3) */
    /* cmpwi r0, 0xe -> bnelr */
    if (lbl_3_common_bss_32A94.unk4 != 0xE) {
        return;
    }

    /* lis r3, g_pCamera@ha -> lwz r4, g_pCamera@l(r3) -> lha r0, 0xa96(r4) */
    /* cmpwi r0, 0 -> bnelr */
    if (g_pCamera->unkA96 != 0) {
        return;
    }

    /* lis r3, g_Stats@ha -> addi r3, r3, g_Stats@l -> lwz r0, 0x24(r3) */
    /* sth r0, 0xa96(r4) */
    g_pCamera->unkA96 = (s16)g_Stats.unk24;
}

// .text:0x00015004 size:0xBC mapped:0x80654098
void fn_3_15004(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 3 && g_pCamera->unkAC0[i] == 0) {
            g_pCamera->unkABF = i;
            g_pCamera->unkAC0[i] = 1;
            g_pCamera->unkA94 = g_Stats.unk24;
        }
    }
}

// .text:0x000150C0 size:0x84 mapped:0x80654154
void fn_3_150C0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_Runners[i].baseStandingOn == 3) {
            g_pCamera->unkA8C[i] = g_Stats.unk24;
        }
    }
}

// .text:0x00015144 size:0xDC mapped:0x806541D8
#define REPLAY_RUNNER_INACTIVE(i) (g_Runners[i].runnerOnFieldOrOutOrScored != 1 && g_Runners[i].runnerOnFieldOrOutOrScored != 2 && \
            g_Runners[i].runnerOnFieldOrOutOrScored != 4)
#define REPLAY_RUNNER_CROSSED_BASE(i) (g_Runners[i].groundVelocity[0] > 0.0f && \
            (s32)g_Runners[i].fractionalBasesRan > (s32)g_Runners[i].fractionalBasesRan_stored)

void fn_3_15144(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (REPLAY_RUNNER_INACTIVE(i)) {
            return;
        }
        if (REPLAY_RUNNER_CROSSED_BASE(i)) {
            if (arg0 == 0) {
                g_pCamera->unkABB[i] = 1;
            } else if (g_pCamera->unkABB[i] == 0) {
                g_pCamera->unkA84[i] = g_Stats.unk24;
            }
        }
    }
}

static inline void trackRunnerAdvance(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (REPLAY_RUNNER_INACTIVE(i)) {
            return;
        }
        if (REPLAY_RUNNER_CROSSED_BASE(i)) {
            if (arg0 == 0) {
                g_pCamera->unkABB[i] = 1;
            } else if (g_pCamera->unkABB[i] == 0) {
                g_pCamera->unkA84[i] = g_Stats.unk24;
            }
        }
    }
}

#undef REPLAY_RUNNER_INACTIVE
#undef REPLAY_RUNNER_CROSSED_BASE

// .text:0x00015220 size:0x5C mapped:0x806542B4
static inline void trackFieldingFlag(s32 arg0) {
    if (g_FieldingLogic.unk13F == 0) {
        return;
    }
    if (arg0 == 0) {
        g_pCamera->unkABA = 1;
        return;
    }
    if (g_pCamera->unkA82 != 0) {
        return;
    }
    g_pCamera->unkA82 = g_Stats.unk24;
}

void fn_3_15220(s32 arg0) {
    trackFieldingFlag(arg0);
}

// .text:0x0001527C size:0x6C mapped:0x80654310
static inline void trackHeldBall(s32 arg0) {
    if (g_Ball.ballState != 1) {
        return;
    }
    if (arg0 == 0) {
        g_pCamera->unkAB9 = 1;
        return;
    }
    if (g_pCamera->unkA80 == 0) {
        g_pCamera->unkA9A = g_Ball.fielderWBallIndex;
        g_pCamera->unkA80 = g_Stats.unk24;
    }
}

void fn_3_1527C(s32 arg0) {
    trackHeldBall(arg0);
}

// .text:0x000152E8 size:0x94 mapped:0x8065437C
static inline void trackDeadBall(s32 arg0) {
    if (g_Ball.deadBallReason != 0) {
        g_pCamera->unkAB8 = 1;
        g_pCamera->unkAC6 = g_Ball.deadBallReason;
    }
    if (g_Ball.deadBallReason != 1) {
        return;
    }
    if (arg0 == 0) {
        g_pCamera->unkAB8 = 1;
        g_pCamera->unkAC6 = g_Ball.deadBallReason;
        return;
    }
    if (g_pCamera->unkA7E == 0) {
        g_pCamera->unkA7E = g_Stats.unk24;
    }
}

void fn_3_152E8(s32 arg0) {
    trackDeadBall(arg0);
}

// .text:0x0001537C size:0x74 mapped:0x80654410
static inline void trackHitDuration(s32 arg0) {
    s16* temp_r4;

    if (g_Batter.hitTrajectory != 0) {
        temp_r4 = &g_pCamera->unkA7C;
        *temp_r4 = *temp_r4 + 1;
    }
    temp_r4 = &g_pCamera->unkA7C;
    if (*temp_r4 <= 0x28) {
        return;
    }
    if (arg0 == 0) {
        g_pCamera->unkAB7 = 1;
        return;
    }
    temp_r4 = &g_pCamera->unkA7A;
    if (*temp_r4 == 0) {
        *temp_r4 = g_Stats.unk24;
    }
}

void fn_3_1537C(s32 arg0) {
    trackHitDuration(arg0);
}

// .text:0x000153F0 size:0x68 mapped:0x80654484
static inline void trackBatContact(s32 arg0) {
    if ((u8)g_Batter.swingInd == 0) return;
    if ((u8)g_Batter.contactMadeInd != 1) return;
    if (arg0 == 0) {
        g_pCamera->unkAB6 = 1;
        return;
    }
    if (g_pCamera->unkA78 == 0) {
        g_pCamera->unkA78 = (s16)g_Stats.unk24;
    }
}

void fn_3_153F0(s32 arg0) {
    trackBatContact(arg0);
}

// .text:0x00015458 size:0x6C mapped:0x806544EC
static inline void trackSwingStart(s32 arg0) {
    if (g_Batter.swingInd == 0) {
        return;
    }
    if (g_Batter.framesSinceStartOfSwing != 1) {
        return;
    }
    if (arg0 == 0) {
        g_pCamera->unkAB5 = 1;
        return;
    }
    if (g_Stats.unk36 == 0) {
        g_pCamera->unkA76 = g_Stats.unk24;
    }
}

void fn_3_15458(s32 arg0) {
    trackSwingStart(arg0);
}

// .text:0x000154C4 size:0x60 mapped:0x80654558
static inline void trackPitchRelease(s32 arg) {
    if (g_Pitcher.windupCountdownUntilBallReleased != 1) return;
    if (arg == 0) {
        g_pCamera->unkAB4 = 1;
        return;
    }
    if (g_Stats.unk36 != 0) return;
    g_pCamera->unkA74 = (s16)g_Stats.unk24;
}

void fn_3_154C4(s32 arg) {
    trackPitchRelease(arg);
}

// .text:0x00015524 size:0x574 mapped:0x806545B8
void fn_3_15524(void) {
    return;
}

// .text:0x00015A98 size:0x290 mapped:0x80654B2C
void fn_3_15A98(void) {
    trackPitchRelease(0);
    trackSwingStart(0);
    trackBatContact(0);
    trackHitDuration(0);
    trackDeadBall(0);
    trackHeldBall(0);
    trackFieldingFlag(0);
    trackRunnerAdvance(0);
}

// .text:0x00015D28 size:0x3C mapped:0x80654DBC

void fn_3_15D28(void) {
    /* * Target Sequence:
     * lis r3, g_pCamera@ha -> addi r3, r3, g_pCamera@l
     * lwz r3, 0(r3)        -> Load pointer
     * lbz r0, 0xad8(r3)    -> Load cameraFlag2
     * cmplwi r0, 1         -> Check if flag is 1
     * bne .L_00015D50      -> Skip next call if not 1
     */
    if (g_pCamera->cameraFlag2 == 1) {
        /* bl fn_3_FBE24 */
        fn_3_FBE24();
    }

    /* .L_00015D50:
     * bl fn_3_FD670
     */
    fn_3_FD670();
}

// .text:0x00015D64 size:0x18 mapped:0x80654DF8
void fn_3_15D64(void) {
    g_pCamera->cameraFlag2 = TRUE;
}

// .text:0x00015D7C size:0x14 mapped:0x80654E10
void fn_3_15D7C(u8 value) {
    g_pCamera->cameraFlag = value;
}

// .text:0x00015D90 size:0x188 mapped:0x80654E24
void fn_3_15D90(void) {
    s32 i;
    g_pCamera->unkAC8 = 0;
    g_pCamera->unkA74 = 0;
    g_pCamera->unkA76 = 0;
    g_pCamera->unkA78 = 0;
    g_pCamera->unkA7A = 0;
    g_pCamera->unkA7C = 0;
    g_pCamera->unkA7E = 0;
    g_pCamera->unkA80 = 0;
    g_pCamera->unkA82 = 0;
    for (i = 0; i < 4; i++) {
        g_pCamera->unkA84[i] = 0;
    }
    g_pCamera->unkAA6 = -1;
    g_pCamera->unk_A50 = -1;
    g_pCamera->unkAB5 = 0;
    g_pCamera->unkAB6 = 0;
    g_pCamera->unkAB7 = 0;
    g_pCamera->unkAB8 = 0;
    g_pCamera->unkAC6 = 0;
    g_pCamera->unkAB9 = 0;
    g_pCamera->unkABA = 0;
    g_pCamera->unkAC4 = 0;
    g_pCamera->unkACA = 0;
    for (i = 0; i < 4; i++) {
        g_pCamera->unkABB[i] = 0;
        g_pCamera->unkA8C[i] = 0;
        g_pCamera->unkAC0[i] = 0;
    }
    g_pCamera->unkA9E = -1;
    g_pCamera->unkAA0 = -1;
    g_pCamera->unkAA2 = -1;
    g_pCamera->cameraFlag2 = 0;
    g_pCamera->unkA94 = 0;
    g_pCamera->unkABF = 0;
    g_pCamera->unkA96 = 0;
    g_pCamera->unkA98 = 0;
    g_pCamera->unkA9C = 0;
    g_pCamera->unkAA4 = 0;
    g_pCamera->unkA9A = -1;
}

// .text:0x00015F18 size:0x20 mapped:0x80654FAC
void fn_3_15F18(void) {
    fn_3_FD670();
}

// .text:0x00015F38 size:0x3C mapped:0x80654FCC



void fn_3_15F38(void) {
    if ((u8) g_pCamera->cameraFlag2 == 1) {
        fn_3_FBE24();
    }
    fn_3_FD670();
}

// .text:0x00015F74 size:0x20 mapped:0x80655008
void fn_3_15F74(void) {
    fn_3_FD670();
}

// .text:0x00015F94 size:0x3C mapped:0x80655028

/**
 * @address 00015F94
 */
void fn_3_15F94(void) {
    u32 result;

    /* li r3, 0 -> bl fn_3_9EE24 */
    result = fn_3_9EE24(0);

    /* To match the assembly:
     * 1. result stays in r3.
     * 2. g_d_GameSettings address is loaded into r4.
     * 3. StadiumID is loaded into r0.
     * 4. result (r3) = result (r3) + StadiumID (r0).
     * 5. result (r3) = result (r3) + 0x1D.
     */
    
    result += g_d_GameSettings.StadiumID;
    fn_3_FBDAC(result + 0x1D);
}

// .text:0x00015FD0 size:0x20 mapped:0x80655064
void fn_3_15FD0(void) {
    fn_3_FD670();
}

// .text:0x00015FF0 size:0x24 mapped:0x80655084
void fn_3_15FF0(void) {
    fn_3_FBDAC(0x69);
}

// .text:0x00016014 size:0x20 mapped:0x806550A8
void fn_3_16014(void) {
    fn_3_FD670();
}

// .text:0x00016034 size:0x24 mapped:0x806550C8
void fn_3_16034(void) {
    fn_3_FBDAC(0x68);
}

static inline s32 miniGameIdx_16058(void) {
    switch ((u8)g_Minigame.GameMode_MiniGame) {
        case 0: return 6;
        case 1: return 0;
        case 2: return 4;
        case 3: return 5;
        case 4: return 2;
        case 5: return 3;
        case 6: return 1;
    }
}

// .text:0x00016058 size:0x168 mapped:0x806550EC
void fn_3_16058(void) {
    s32 idx;
    u32 result;
    if (g_GameLogic.FrameCountOfCurrentPitch <= 1) {
        if (g_d_GameSettings.GameModeSelected == 7) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x32);
        } else if (g_d_GameSettings.GameModeSelected == 6) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x32);
        } else {
            result = fn_3_9EE24(0);
            result += g_d_GameSettings.StadiumID;
            fn_3_FBDAC(result + 0x16);
        }
    }
    fn_3_FD670();
}

// .text:0x000161C0 size:0x168 mapped:0x80655254
void fn_3_161C0(void) {
    s32 idx;
    u32 result;
    if (g_GameLogic.FrameCountOfCurrentPitch == 0) {
        if (g_d_GameSettings.GameModeSelected == 7) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x2B);
        } else if (g_d_GameSettings.GameModeSelected == 6) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x2B);
        } else {
            result = fn_3_9EE24(0);
            result += g_d_GameSettings.StadiumID;
            fn_3_FBDAC(result + 0xF);
        }
    }
    fn_3_FD670();
}

// .text:0x00016328 size:0x180 mapped:0x806553BC
void fn_3_16328(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 idx;
    u32 result;
    if (g_GameLogic.FrameCountOfCurrentPitch <= 1) {
        if (settings->GameModeSelected == 5) {
            fn_3_FBDAC(settings->StadiumID + 0x39);
        } else if (settings->GameModeSelected == 7) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x24);
        } else if (settings->GameModeSelected == 6) {
            idx = miniGameIdx_16058();
            result = fn_3_9EE24(0);
            result += idx;
            fn_3_FBDAC(result + 0x24);
        } else {
            result = fn_3_9EE24(0);
            result += settings->StadiumID;
            fn_3_FBDAC(result + 0x8);
        }
    }
    fn_3_FD670();
}

// .text:0x000164A8 size:0x64 mapped:0x8065553C
s32 fn_3_164A8(void) {
    switch ((u8)g_Minigame.GameMode_MiniGame) {
        case 0: return 6;
        case 1: return 0;
        case 2: return 4;
        case 3: return 5;
        case 4: return 2;
        case 5: return 3;
        case 6: return 1;
    }
}

typedef struct Data3A40Entry {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10[2];
} Data3A40Entry; // size: 0x14

extern Data3A40Entry lbl_3_data_A40[];

typedef struct {
    u8 _pad0[0x40];
    Mtx mtx;         /* 0x40 */
    VecXYZ eye;      /* 0x70 */
    VecXYZ target;   /* 0x7C */
    u8 _pad88[0x1C];
    f32 unkA4;       /* 0xA4 */
} CameraRenderObj;
CameraRenderObj* fn_80052768(s32 arg0);

void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);

// .text:0x0001650C size:0x1E8 mapped:0x806555A0
s32 fn_3_1650C(s32* outX, s32* outY, s32 mode, f32 x, f32 y, f32 z) {
    Mtx44 m;
    f32 proj[7];
    f32 viewport[6];
    Vec v;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 scale;

    scale = 1.0f / fn_80052768(0)->unkA4;
    v.x = x;
    v.y = y;
    v.z = z;
    PSMTXMultVec(fn_80052768(0)->mtx, &v, &v);
    if (v.z >= 0.0f && mode == 0) {
        return 0;
    }
    C_MTXFrustum(m, -0.175f * scale, 0.175f * scale, 0.25f * scale, -0.25f * scale, 1.0f, 512.0f);
    proj[0] = 0.0f;
    proj[1] = m[0][0];
    proj[2] = m[2][0];
    proj[3] = m[1][1];
    proj[4] = m[2][1];
    proj[5] = m[2][2];
    proj[6] = m[3][2];
    GXGetViewportv(viewport);
    GXProject(x, y, z, fn_80052768(0)->mtx, proj, viewport, &sx, &sy, &sz);
    *outX = sx;
    *outY = sy;
    return 1;
}

// .text:0x000166F4 size:0x20C mapped:0x80655788
void fn_3_166F4(void) {
    f32 cosB;
    f32 dist;
    f32 angA;
    f32 sinA;
    f32 angB;
    f32 sinB;
    f32 dx;
    f32 dy;
    f32 dz;

    g_pCamera->unk2858 = lbl_3_data_A40[88].unk0;
    g_pCamera->unk285C = lbl_3_data_A40[88].unk4;
    g_pCamera->unk2860 = lbl_3_data_A40[88].unk8;
    g_pCamera->unk289C = lbl_3_data_A40[88].unk10[0];
    g_pCamera->unk289E = lbl_3_data_A40[88].unk10[1];
    g_pCamera->unk2878 = lbl_3_data_A40[88].unkC;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}

extern Data3A40Entry lbl_3_data_1594[];

// .text:0x00016900 size:0x2A0 mapped:0x80655994
void fn_3_16900(void) {
    Data3A40Entry *var_r5;
    f32 cosB, dist, angA, sinA, angB, sinB, dx, dy, dz;

    if (g_d_GameSettings.minigamesEnabled == 0) {
        if (g_GameLogic._125 == 3) {
            fn_3_FBDAC(0x68);
        }
        fn_3_FD670();
        return;
    }
    var_r5 = &lbl_3_data_1594[g_Minigame.GameMode_MiniGame];
    if (g_GameLogic.gameStatus == 0x27 && (s8)g_Minigame._1908 >= 0) {
        if (g_GameLogic._125 == 1 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0) {
            fn_3_FBDAC(0x69);
        }
        fn_3_FD670();
        return;
    }
    g_pCamera->unk2858 = var_r5->unk0;
    g_pCamera->unk285C = var_r5->unk4;
    g_pCamera->unk2860 = var_r5->unk8;
    g_pCamera->unk289C = var_r5->unk10[0];
    g_pCamera->unk289E = var_r5->unk10[1];
    g_pCamera->unk2878 = var_r5->unkC;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}



static inline void followHitDirection(f32* directionX, f32* directionZ) {
    f32 x, z;
    f32 distance;

    if (g_pCamera->unk2844 > 2.0f) {
        g_pCamera->unk2844 *= 0.995f;
    }
    fn_3_9F9C8(g_Ball.Hit_HorizontalAngle, directionX, directionZ);
    x = g_pCamera->unk2840;
    z = g_pCamera->unk2848;
    x *= x;
    z *= z;
    distance = -dolsqrtf2(x + z);
    *directionX *= distance;
    *directionZ *= distance;
    x = *directionX - g_pCamera->unk2840;
    z = *directionZ - g_pCamera->unk2848;
    x *= 0.005f;
    z *= 0.005f;
    g_pCamera->unk2840 += x;
    g_pCamera->unk2848 += z;
}

// .text:0x00016BA0 size:0x1CC mapped:0x80655C34
void fn_3_16BA0(void) {
    f32 directionX;
    f32 directionZ;
    followHitDirection(&directionX, &directionZ);
}

// .text:0x00016D6C size:0x198 mapped:0x80655E00
void fn_3_16D6C(void) {
    return;
}

// .text:0x00016F04 size:0x20C mapped:0x80655F98
void fn_3_16F04(void) {
    f32 directionZ;
    f32 directionX;
    if (g_GameLogic.bOD_framesInLiveBallScene < 0) {
        g_GameLogic.bOD_framesInLiveBallScene = 0;
    }
    if (g_GameLogic.bOD_framesInLiveBallScene < 0x7FFE) {
        g_GameLogic.bOD_framesInLiveBallScene++;
    } else {
        g_GameLogic.bOD_framesInLiveBallScene = 0x7FFF;
    }
    fn_3_16D6C();
    followHitDirection(&directionX, &directionZ);
}

// .text:0x00017110 size:0x20C mapped:0x806561A4
void fn_3_17110(void) {
    f32 cosB;
    f32 dist;
    f32 angA;
    f32 sinA;
    f32 angB;
    f32 sinB;
    f32 dx;
    f32 dy;
    f32 dz;

    g_pCamera->unk2858 = lbl_3_data_A40[87].unk0;
    g_pCamera->unk285C = lbl_3_data_A40[87].unk4;
    g_pCamera->unk2860 = lbl_3_data_A40[87].unk8;
    g_pCamera->unk289C = lbl_3_data_A40[87].unk10[0];
    g_pCamera->unk289E = lbl_3_data_A40[87].unk10[1];
    g_pCamera->unk2878 = lbl_3_data_A40[87].unkC;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}

// .text:0x0001731C size:0x444 mapped:0x806563B0
void fn_3_1731C(void) {
    return;
}

extern s16 lbl_3_data_16C0;
// .text:0x00017760 size:0xA4 mapped:0x806567F4
void fn_3_17760(void) {
    if (g_Camera.unk2819 == 1) {
        g_Camera.unk2819 = 0;
        g_Camera.unk2816 = lbl_3_data_16C0;
        g_Camera.unk2818 = 1;
        g_Camera.unk281A = 0;
        g_Camera.unk2812 = 0;
        g_Camera.unk2814 = 0;
    } else if (g_Camera.unk2819 == 2) {
        g_Camera.unk2819 = 0;
        g_Camera.unk2816 = lbl_3_data_16C0;
        g_Camera.unk281A = 2;
        g_Camera.unk2814 = 0;
    }
    if (g_Camera.unk2818 != 0) {
        fn_3_1731C();
    }
}

// .text:0x00017804 size:0x58 mapped:0x80656898
void fn_3_17804(void) {
    g_pCamera->unk2840 = 0.0f;
    g_pCamera->unk2844 = 0.0f;
    g_pCamera->unk2848 = 0.0f;
    g_pCamera->unk284C = 0.0f;
    g_pCamera->unk2850 = 0.0f;
    g_pCamera->unk2854 = 1.0f;
    g_pCamera->unk2878 = 1.0f;
}

// .text:0x0001785C size:0x294 mapped:0x806568F0
extern f32 lbl_3_rodata_7B0;

void fn_3_1785C(void) {
    Data3A40Entry *var_r5;
    f32 cosB, dist, angA, sinA, angB, sinB, dx, dy, dz;

    if (g_GameLogic.secondaryGameMode == 9) {
        var_r5 = &lbl_3_data_A40[81];
    } else if (g_GameLogic.secondaryGameMode == 6) {
        var_r5 = &lbl_3_data_A40[82];
    } else if (g_GameLogic.secondaryGameMode == 7) {
        var_r5 = &lbl_3_data_A40[83];
    } else if (g_GameLogic.secondaryGameMode == 8) {
        var_r5 = &lbl_3_data_A40[84];
    } else if (g_GameLogic.secondaryGameMode == 5) {
        var_r5 = &lbl_3_data_A40[85];
    } else {
        var_r5 = &lbl_3_data_A40[86];
    }
    g_pCamera->unk2858 = var_r5->unk0;
    g_pCamera->unk285C = var_r5->unk4;
    g_pCamera->unk2860 = var_r5->unk8;
    g_pCamera->unk289C = var_r5->unk10[0];
    g_pCamera->unk289E = var_r5->unk10[1];
    g_pCamera->unk2878 = var_r5->unkC;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}



// .text:0x00017AF0 size:0x3C mapped:0x80656B84



void fn_3_17AF0(void) {
    if ((u8) g_GameLogic.sceneID == 4) {
        fn_3_197E8();
        return;
    }
    fn_3_1C1B0();
}

static inline void loadReplayCameraPreset(void) {
    Data3A40Entry* e;
    e = &lbl_3_data_A40[g_pCamera->unk0];

    g_pCamera->unk2858 = e->unk0;
    g_pCamera->unk285C = e->unk4;
    g_pCamera->unk2860 = e->unk8;
    g_pCamera->unk289C = e->unk10[0];
    g_pCamera->unk289E = e->unk10[1];
    g_pCamera->unk2878 = e->unkC;
}

// .text:0x00017B2C size:0x274 mapped:0x80656BC0
void fn_3_17B2C(void) {
    f32 cosB;
    f32 dist;
    f32 angA;
    f32 sinA;
    f32 angB;
    f32 sinB;
    f32 dx;
    f32 dy;
    f32 dz;

    if (g_GameLogic.sceneID == SCENE_ID_REPLAY_AT_BAT) {
        if (*(s16*)g_pCamera->_pad28A0 == 0) {
            g_pCamera->unk0 = fn_3_9EE24(4) + 77;
        }
    } else {
        g_pCamera->unk0 = g_pCamera->unk28A7;
    }
    loadReplayCameraPreset();
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}

// .text:0x00017DA0 size:0x76C mapped:0x80656E34
void fn_3_17DA0(void) {
    return;
}

// .text:0x0001850C size:0xAEC mapped:0x806575A0
void fn_3_1850C(void) {
    return;
}

// .text:0x00018FF8 size:0x3F0 mapped:0x8065808C
void fn_3_18FF8(void) {
    return;
}

// .text:0x000193E8 size:0x1D4 mapped:0x8065847C
void fn_3_193E8(void) {
    return;
}

// .text:0x000195BC size:0x1B4 mapped:0x80658650
void fn_3_195BC(void) {
    return;
}

// .text:0x00019770 size:0x78 mapped:0x80658804
void fn_3_19770(void) {
    Data1348Entry* entry;
    Camera* cam;
    cam = g_pCamera;
    entry = &lbl_3_data_1348[cam->unk11C];
    cam->unkE4 = entry->unk00;
    cam->unkF0 = entry->unk0C;
    cam->unk108 = 0.0f;
    cam->unkE8 = entry->unk04;
    cam->unkF4 = entry->unk10;
    cam->unk10C = 0.0f;
    cam->unkEC = entry->unk08;
    cam->unkF8 = entry->unk14;
    cam->unk110 = 0.0f;
    cam->unk114 = entry->unk18;
    cam->unk11A = 1;
}

// .text:0x000197E8 size:0x354 mapped:0x8065887C
void fn_3_197E8(void) {
    return;
}


// .text:0x00019B3C size:0x174 mapped:0x80658BD0
void fn_3_19B3C(s32 arg0, f32* out) {
    s32 vals[4];
    s32 i;
    s32 acc;
    s32 d;

    for (i = 0; i < g_pCamera->unk12; i++) {
        vals[i] = lbl_3_data_A40[g_pCamera->unk4[i]].unk10[arg0];
    }
    if (arg0 != 0) {
        for (i = 0; i < g_pCamera->unk12; i++) {
            out[i] = vals[i];
        }
        return;
    }
    acc = vals[0];
    out[0] = acc;
    for (i = 1; i < g_pCamera->unk12; i++) {
        d = vals[i] - vals[i - 1];
        if (d > 0x800) {
            acc -= 0x1000 - d;
        } else if (d < -0x800) {
            acc = d + acc + 0x1000;
        } else {
            acc += d;
        }
        out[i] = acc;
    }
}

typedef struct {
    s16 values[5];
    u8 flags;
    u8 padding;
} CameraSequence;
extern CameraSequence lbl_3_data_1134[42];

static inline void selectCameraSequence(s16 sequence) {
    CameraSequence* seq;
    seq = &lbl_3_data_1134[sequence];
    *(s16*)g_pCamera->_pad2 = sequence;
    g_pCamera->unk4[0] = seq->values[0];
    g_pCamera->unk4[1] = seq->values[1];
    g_pCamera->unk4[2] = seq->values[2];
    g_pCamera->unk4[3] = seq->values[3];
    g_pCamera->unk4[4] = seq->values[4];
    if (seq->values[4] == 0) {
        g_pCamera->unk12 = 2;
        g_pCamera->_pad13[2] = 0;
    } else {
        g_pCamera->unk12 = 3;
        g_pCamera->_pad13[2] = seq->flags;
    }
}

// .text:0x00019CB0 size:0x2F4 mapped:0x80658D44
void fn_3_19CB0(s16 sequence) {
    f32 cosB;
    f32 dist;
    f32 angA;
    f32 sinA;
    f32 angB;
    f32 sinB;
    f32 dx;
    f32 dy;
    f32 dz;

    Data3A40Entry* e;

    selectCameraSequence(sequence);
    e = &lbl_3_data_A40[g_pCamera->unk4[0]];
    g_pCamera->unk2858 = e->unk0;
    g_pCamera->unk285C = e->unk4;
    g_pCamera->unk2860 = e->unk8;
    g_pCamera->unk289C = e->unk10[0];
    g_pCamera->unk289E = e->unk10[1];
    g_pCamera->unk2878 = e->unkC;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
    g_pCamera->unk4[5] = 0;
    g_pCamera->unk4[6] = 0;
    g_pCamera->_pad13[0] = 0;
    g_pCamera->_pad13[1] = 0;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}

// .text:0x00019FA4 size:0xEA0 mapped:0x80659038
void fn_3_19FA4(void) {
    return;
}

// .text:0x0001AE44 size:0x74 mapped:0x80659ED8
void fn_3_1AE44(u8 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    if (g_Stats.unk36 != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == 6) {
        return;
    }
    g_pCamera->unk2828 = arg2;
    g_pCamera->unk282C = arg3;
    g_pCamera->unk2830 = arg4;
    g_pCamera->unk2838 = 0;
    g_pCamera->unk283C = arg1;
    g_pCamera->unk283E = 1;
    g_pCamera->unk283F = arg0;
}

// .text:0x0001AEB8 size:0x2C4 mapped:0x80659F4C
void fn_3_1AEB8(void) {
    typedef struct {
        f32 minDistance;
        f32 maxDistance;
        f32 fieldOfView;
        s16 duration;
        u8 _pad[2];
    } CameraDistancePreset;
    extern CameraDistancePreset lbl_3_data_16C4[];
    /* Local view of the transition fields in Camera. */
    typedef union {
        Camera camera;
        struct {
            u8 _pad[0x281C];
            VecXYZ eye;
            VecXYZ focus;
            f32 fieldOfView;
            s16 elapsed;
            s16 duration;
        } transition;
    } TransitionCamera;
    CameraDistancePreset* preset = &lbl_3_data_16C4[g_pCamera->unk283F];
    f32 dx, dy, dz, distance, scale;

    if (g_pCamera->unk283C > 0) {
        g_pCamera->unk283C--;
        return;
    }
    if (g_pCamera->unk2838 == 0) {
        dx = g_pCamera->unk284C - g_pCamera->unk2840;
        dy = g_pCamera->unk2850 - g_pCamera->unk2844;
        dz = g_pCamera->unk2854 - g_pCamera->unk2848;
        distance = dolsqrtf2(dx * dx + dy * dy + dz * dz);
        scale = RandomF32_UNK_Range(preset->minDistance, preset->maxDistance) / distance;
        dx *= scale;
        dy *= scale;
        dz *= scale;
        ((TransitionCamera*)g_pCamera)->transition.eye.x = g_pCamera->unk2828 - dx;
        ((TransitionCamera*)g_pCamera)->transition.eye.y = g_pCamera->unk282C - dy;
        ((TransitionCamera*)g_pCamera)->transition.eye.z = g_pCamera->unk2830 - dz;
        ((TransitionCamera*)g_pCamera)->transition.fieldOfView = preset->fieldOfView;
        ((TransitionCamera*)g_pCamera)->transition.duration = preset->duration;
    }
    if (g_pCamera->unk2838 < 0x7FFE) {
        g_pCamera->unk2838++;
    } else {
        g_pCamera->unk2838 = 0x7FFF;
    }
    g_pCamera->unk284C = g_pCamera->unk2828;
    g_pCamera->unk2850 = g_pCamera->unk282C;
    g_pCamera->unk2854 = g_pCamera->unk2830;
    g_pCamera->unk2840 = ((TransitionCamera*)g_pCamera)->transition.eye.x;
    g_pCamera->unk2844 = ((TransitionCamera*)g_pCamera)->transition.eye.y;
    g_pCamera->unk2848 = ((TransitionCamera*)g_pCamera)->transition.eye.z;
    g_pCamera->unk2878 = ((TransitionCamera*)g_pCamera)->transition.fieldOfView;
    if (g_pCamera->unk2838 > ((TransitionCamera*)g_pCamera)->transition.duration) {
        g_pCamera->unk283E = 0;
    }
}

// .text:0x0001B17C size:0x1F4 mapped:0x8065A210
void fn_3_1B17C(void) {
    typedef struct {
        f32 speedScale;
        f32 maxZoom;
        f32 airborneMax;
        f32 minHeight;
        f32 heightRange;
        f32 heightScale;
        f32 heldZoom;
    } BallZoomSettings;
    extern BallZoomSettings lbl_3_data_132C;
    Camera* cam = g_pCamera;
    s32 trackHeight = 0;
    f32 zoom, height, heightZoom, delta;

    if (cam->unk_E2 != 0) {
        return;
    }
    if (g_Ball.ballState == 1) {
        zoom = lbl_3_data_132C.heldZoom;
    } else {
        zoom = g_Ball.ballVelocity * lbl_3_data_132C.speedScale + 1.0f;
        if (zoom > lbl_3_data_132C.maxZoom) {
            zoom = lbl_3_data_132C.maxZoom;
        }
        if ((g_Ball.ballState == 2 || g_Ball.ballState == 3) && zoom > lbl_3_data_132C.airborneMax) {
            zoom = lbl_3_data_132C.airborneMax;
        }
        height = g_Ball.AtBat_Contact_BallPos.y - lbl_3_data_132C.minHeight;
        if (height < 0.0f) height = 0.0f;
        if (height > lbl_3_data_132C.heightRange) height = lbl_3_data_132C.heightRange;
        heightZoom = height * lbl_3_data_132C.heightScale + 1.0f;
        if (heightZoom >= zoom) {
            zoom = heightZoom;
            trackHeight = 1;
        }
    }
    delta = zoom - cam->unk_D0;
    if (zoom == 1.0f && cam->unk_D0 > 1.0f && cam->unk_D0 < 1.2f && delta < -0.002f) {
        delta = 0.01f * (1.0f - cam->unk_D0);
    }
    if (zoom == 0.9f && cam->unk_D0 > 0.9f && cam->unk_D0 < 1.0f && delta < -0.002f) {
        delta = 0.01f * (0.9f - cam->unk_D0);
    }
    if (delta > 0.02f) delta = 0.02f;
    if (trackHeight) {
        if (delta < -0.001f) delta = -0.001f;
    } else {
        if (delta < -0.003f) delta = -0.003f;
    }
    cam->unk_D0 += delta;
}

// .text:0x0001B370 size:0x6A8 mapped:0x8065A404
void fn_3_1B370(void) {
    return;
}

// .text:0x0001BA18 size:0x698 mapped:0x8065AAAC
void fn_3_1BA18(void) {
    return;
}

// .text:0x0001C0B0 size:0x80 mapped:0x8065B144
void fn_3_1C0B0(void) {
    f32 f1 = 0.0f;
    f32 f0;


    g_pCamera->unk_30 = f1;
            f0 = 1.0f;

    g_pCamera->unk_34 = f1;
    g_pCamera->unk_38 = f1;
    g_pCamera->unk_C0 = f1;
    g_pCamera->unk_D0 = f0;
    
    g_pCamera->unk_E2 = 0;
    g_pCamera->unk_E0 = -1;
    g_pCamera->unk_D4 = f1;
    g_pCamera->unk_D8 = f1;
    g_pCamera->unk_DC = f1;
    g_pCamera->unk_E3 = 0;
}

// .text:0x0001C130 size:0x80 mapped:0x8065B1C4
void fn_3_1C130(void) {
    f32 f1 = 0.0f;
    f32 f0;

    g_pCamera->unk_30 = f1;
    f0 = 1.0f;
    
    g_pCamera->unk_34 = f1;
    g_pCamera->unk_38 = f1;
    g_pCamera->unk_C0 = f1;
    g_pCamera->unk_D0 = f0;
    
    g_pCamera->unk_E2 = 0;
    g_pCamera->unk_E0 = -1;
    g_pCamera->unk_D4 = f1;
    g_pCamera->unk_D8 = f1;
    g_pCamera->unk_DC = f1;
    g_pCamera->unk_E3 = 0;
}

// .text:0x0001C1B0 size:0x4D4 mapped:0x8065B244
void fn_3_1C1B0(void) {
    return;
}

// .text:0x0001C684 size:0x214 mapped:0x8065B718
void fn_3_1C684(void) {
    f32 cosB;
    f32 dist;
    f32 angA;
    f32 sinA;
    f32 angB;
    f32 sinB;
    f32 dx;
    f32 dy;
    f32 dz;
    Data3A40Entry* e;

    e = &lbl_3_data_A40[g_pCamera->unk0];

    g_pCamera->unk2858 = e->unk0;
    g_pCamera->unk285C = e->unk4;
    g_pCamera->unk2860 = e->unk8;
    g_pCamera->unk289C = e->unk10[0];
    g_pCamera->unk289E = e->unk10[1];
    g_pCamera->unk2878 = e->unkC;
    angA = shortAngleToRad_Capped(g_pCamera->unk289E);
    dist = 20.0f * (f32)cos(angA);
    sinA = sin(angA);
    angB = shortAngleToRad_Capped(g_pCamera->unk289C);
    cosB = cos(angB);
    sinB = sin(angB);
    dx = cosB * dist;
    dy = 20.0f * sinA;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}

// .text:0x0001C898 size:0x10 mapped:0x8065B92C
u8 getSceneID(void) {
    return g_GameLogic.sceneID;
}

// .text:0x0001C8A8 size:0x4 mapped:0x8065B93C
void fn_3_1C8A8(void) {
    return;
}

// .text:0x0001C8AC size:0x214 mapped:0x8065B940
void fn_3_1C8AC(s32 useRaw) {
    f32 cosB;
    f32 dy;
    f32 ang;
    f32 dist;
    f32 sinB;
    f32 dx;
    f32 dz;

    if (useRaw) {
        ang = fn_3_9FEA8(g_pCamera->unk2874);
    } else {
        ang = shortAngleToRad_Capped(g_pCamera->unk289E);
    }
    dist = 20.0f * (f32)cos(ang);
    dy = 20.0f * (f32)sin(ang);
    if (useRaw) {
        ang = fn_3_9FEA8(g_pCamera->unk2870);
    } else {
        ang = shortAngleToRad_Capped(g_pCamera->unk289C);
    }
    cosB = cos(ang);
    sinB = sin(ang);
    dx = cosB * dist;
    dz = sinB * dist;
    g_pCamera->unk2890 = g_pCamera->unk2840;
    g_pCamera->unk2894 = g_pCamera->unk2844;
    g_pCamera->unk2898 = g_pCamera->unk2848;
    g_pCamera->unk2858 += cosB * g_pCamera->unk287C;
    g_pCamera->unk2860 += sinB * g_pCamera->unk287C;
    g_pCamera->unk2858 += sinB * g_pCamera->unk2880;
    g_pCamera->unk2860 -= cosB * g_pCamera->unk2880;
    g_pCamera->unk284C = dx + g_pCamera->unk2858;
    g_pCamera->unk2850 = dy + g_pCamera->unk285C;
    g_pCamera->unk2854 = dz + g_pCamera->unk2860;
    g_pCamera->unk2840 = g_pCamera->unk2858;
    g_pCamera->unk2844 = g_pCamera->unk285C;
    g_pCamera->unk2848 = g_pCamera->unk2860;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
}


// .text:0x0001CAC0 size:0x10C mapped:0x8065BB54
void fn_3_1CAC0(void) {
    CameraRenderObj* obj;

    obj = fn_80052768(g_pCamera->unk28A8);
    obj->eye.x = g_pCamera->unk2840;
    obj->eye.y = -g_pCamera->unk2844;
    obj->eye.z = g_pCamera->unk2848;
    obj->target.x = g_pCamera->unk284C;
    obj->target.y = -g_pCamera->unk2850;
    obj->target.z = g_pCamera->unk2854;
    if (lbl_3_common_bss_DE94->field_0x9AC == 0) {
        obj->unkA4 = g_pCamera->unk2878;
    } else {
        obj->unkA4 = ((36.0 / tan((57.29578f * lbl_3_common_bss_DE94->fov) / 114.59155f)) / 2.0) / 74.0;
    }
}

// .text:0x0001CBCC size:0xFC mapped:0x8065BC60
extern s16 lbl_3_data_A38[2];

void fn_3_1CBCC(void) {
    g_GameLogic.sceneID = 1;
    if (g_d_GameSettings.GameModeSelected == 2 && g_Practice.instructionNumber >= 0) {
        g_pCamera->unk28A7 = lbl_3_data_A38[1];
    } else {
        g_pCamera->unk28A7 = lbl_3_data_A38[0];
    }
    g_pCamera->unk118 = 0;
    g_pCamera->unk11C = 0;
    g_pCamera->unk_30 = 0.0f;
    g_pCamera->unk_34 = 0.0f;
    g_pCamera->unk_38 = 0.0f;
    g_pCamera->unk_C0 = 0.0f;
    g_pCamera->unk_D0 = 1.0f;
    g_pCamera->unk_E2 = 0;
    g_pCamera->unk_E0 = -1;
    g_pCamera->unk_D4 = 0.0f;
    g_pCamera->unk_D8 = 0.0f;
    g_pCamera->unk_DC = 0.0f;
    g_pCamera->unk_E3 = 0;
}

static inline void resetCam_1C0B0(void) {
    f32 f1 = 0.0f;
    f32 f0;

    g_pCamera->unk_30 = f1;
    f0 = 1.0f;
    g_pCamera->unk_34 = f1;
    g_pCamera->unk_38 = f1;
    g_pCamera->unk_C0 = f1;
    g_pCamera->unk_D0 = f0;
    g_pCamera->unk_E2 = 0;
    g_pCamera->unk_E0 = -1;
    g_pCamera->unk_D4 = f1;
    g_pCamera->unk_D8 = f1;
    g_pCamera->unk_DC = f1;
    g_pCamera->unk_E3 = 0;
}

// .text:0x0001CCC8 size:0x1C8 mapped:0x8065BD5C
void fn_3_1CCC8(void) {
    g_pCamera = (Camera*)&g_Camera;
    g_pCamera->unk28A6 = 0;
    g_pCamera->unk0 = 0;
    g_pCamera->unk287C = 0.0f;
    g_pCamera->unk2880 = 0.0f;
    g_pCamera->unk283E = 0;
    g_GameLogic.sceneID = 1;
    if (g_d_GameSettings.GameModeSelected == 2 && g_Practice.instructionNumber >= 0) {
        g_pCamera->unk28A7 = lbl_3_data_A38[1];
    } else {
        g_pCamera->unk28A7 = lbl_3_data_A38[0];
    }
    g_pCamera->unk118 = 0;
    g_pCamera->unk11C = 0;
    resetCam_1C0B0();
    resetCam_1C0B0();
    g_Camera.unk2818 = 0;
    g_Camera.unk2819 = 0;
    fn_3_106BA0();
    fn_3_FC448();
}

// .text:0x0001CE90 size:0x9DC mapped:0x8065BF24
void fn_3_1CE90(void) {
    return;
}
