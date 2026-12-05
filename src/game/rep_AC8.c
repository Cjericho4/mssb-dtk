#include "game/rep_AC8.h"
#include "game/gap_9CD90.h"
#include "game/rep_1CB8.h"
#include "UnknownHeaders.h"
#include "header_rep_data.h"
#include "game/rep_1188.h"
#include "game/rep_1838.h"
#include "game/rep_18E8.h"
#include "game/gap_AC9F8.h"
#include "game/gap_167CC4.h"
#include "game/rep_540.h"
#include "game/m_sound.h"
#include "game/rep_720.h"
#include "game/gap_6D4A0.h"
#include "game/rep_3520.h"

extern s16 lbl_3_bss_16C;
extern f32 lbl_3_data_46F0;
extern f32 lbl_3_data_46F4;
extern f32 lbl_3_data_21A14[];
extern u8 lbl_3_data_4714[2][4][6];
extern f32 lbl_3_data_476C[5];

typedef struct {
    u8 _pad0[0x18];
    f32 catchChanceMultiplier;
} CatchChanceView;

typedef struct {
    u8 _pad0000[0x1D4C];
    f32* speedMultiplier;
} StarDashSpeedView;

typedef struct {
    u8 _pad0000[0x1C9A];
    u8 fielders[4];
} PiranhaFielderView;

typedef struct {
    u8 _pad0[0x1CB8];
    VecXYZ displacement[4];
} StarDashContactView;

static inline s32 angleGap(s32 a, s32 b) {
    return __abs(a - b);
}

static inline void setFielderReadyAction(s32 idx, s32 action) {
    Fielder* f = &g_Fielders[idx];
    f->unk1D3 = action;
    if (lbl_3_data_3C40.actions[action].unk0 >= 0) {
        g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.actions[action].unk0;
    }
    f->unk1D5 = 0;
    f->unk1D6 = 0;
    f->unk1A4 = 0;
    f->unk1AC = 0;
    f->unk1FF = 0;
}

static inline void setFielderTargetIdx(s32 fielderIdx, f32 x, f32 z) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 dx;
    f32 dz;

    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
    } else {
        f->unk64 = atan2(dz, dx);
        f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    }
    f->unk1D9 = 1;
}

static inline void setFielderTarget(Fielder* f, f32 x, f32 z) {
    f32 dx;
    f32 dz;

    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
    } else {
        f->unk64 = atan2(dz, dx);
        f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    }
    f->unk1D9 = 1;
}

static inline void aimFielderAt(Fielder* f, f32 x, f32 z) {
    f32 dx;
    f32 dz;

    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
        return;
    }
    f->unk64 = atan2(dz, dx);
    f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    f->unk1D9 = 1;
}

static inline s32 fielderFramesToReach(Fielder* f, f32 x, f32 z) {
    f32 dist;
    f32 speed;
    u32 delay;

    if (x == f->pos[0] && z == f->pos[2]) {
        return 1;
    }
    dist = dolsqrtf2((x - f->pos[0]) * (x - f->pos[0]) + (z - f->pos[2]) * (z - f->pos[2]));
    delay = f->unk1D1 / 2;
    speed = f->unk58;
    if (speed == 0.0f) {
        speed = 1.0f;
    }
    return delay + (s32)(dist / speed);
}

static inline void startFielderChase(s32 idx) {
    if (g_FieldingLogic.unk_F8[idx] == 9) {
        return;
    }
    g_Fielders[idx].unk18C = 7;
    if (idx != -1) {
        setFielderReadyAction(idx, 0xE);
    }
    g_Fielders[idx].unk1D6 = 0;
    g_Fielders[idx].unk190 = -1;
}

static inline void sendFielderToHome(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    f->unk18C = 0xE;
    f->unk1D7 = 2;
    if (idx != -1) {
        setFielderReadyAction(idx, 0xE);
    }
    f->unk1D6 = 0xB;
    setFielderTarget(f, lbl_3_data_4444[4].x, lbl_3_data_4444[4].z);
}

static inline void stopFielder(s32 idx) {
    Fielder* g = &g_Fielders[idx];

    g_Fielders[idx].prevPos[0] = g->pos[0];
    g_Fielders[idx].prevPos[1] = g->pos[1];
    g_Fielders[idx].prevPos[2] = g->pos[2];
    g_Fielders[idx].unk30 = 0.0f;
    g_Fielders[idx].unk34 = 0.0f;
    g_Fielders[idx].unk50 = 0.0f;
    g_Fielders[idx].unk68 = 0.0f;
}

static inline void aimPitcherAtBase(void) {
    f32 x;
    f32 z;
    f32 d;

    if (g_Fielders[0].unk18C == 1) {
        x = lbl_3_data_4444[1].x;
        d = x - g_Fielders[0].pos[0];
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        z = lbl_3_data_4444[1].z - d;
    } else if (g_Fielders[0].unk18C == 3) {
        x = lbl_3_data_4444[3].x;
        d = g_Fielders[0].pos[0] - x;
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        z = lbl_3_data_4444[3].z - d;
    } else {
        x = lbl_3_data_4444[g_Fielders[0].unk18C].x;
        z = lbl_3_data_4444[g_Fielders[0].unk18C].z;
    }
    setFielderTargetIdx(0, x, z);
}

static inline s32 tryCoverNearBase(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];

    if (f->unkA8[0] < 5.0f) {
        f->unk18C = 9;
    } else if (f->unkA8[1] < 5.0f) {
        f->unk18C = fn_3_3D7D4(fielderIdx);
    } else if (f->unkA8[2] < 5.0f) {
        f->unk18C = fn_3_3D7D4(fielderIdx);
    } else if (f->unkA8[3] < 5.0f) {
        f->unk18C = fn_3_3D7D4(fielderIdx);
    } else {
        return 0;
    }
    f->unk1D7 = 2;
    if (fielderIdx != -1) {
        setFielderReadyAction(fielderIdx, 0xE);
    }
    f->unk1D6 = 0xB;
    return 1;
}

static inline void releaseFielderBase(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s16 base = f->unk18C;

    if (base < 0) {
        return;
    }
    if (base <= 3) {
        if (g_FieldingLogic.unkD0[base] == idx) {
            g_FieldingLogic.unkD0[base] = -1;
            g_FieldingLogic.unk101[base] = 0;
        }
        f->unk18C = -1;
        f->unk1D7 = 0;
        if (f->unk1D3 == 1 && idx != -1) {
            setFielderReadyAction(idx, 0xC);
        }
    } else if (base == 5) {
        g_FieldingLogic.unkD0[4] = -1;
        g_FieldingLogic.unk101[4] = 0;
        f->unk18C = -1;
        f->unk1D7 = 0;
        if (f->unk1D3 == 0xE && idx != -1) {
            setFielderReadyAction(idx, 0xC);
        }
    }
}

static inline s32 getRunnerChaseBase(s32 i) {
    f32 frac = g_Runners[i].fractionalBasesRan;

    if (frac >= 3.0f) {
        return 0;
    }
    if (g_Runners[i].tagUpInd == 2 && g_Runners[i].percentTowardsNextBase >= 0.7f) {
        return g_Runners[i].startingBase_baseAchieved;
    }
    if (frac >= 2.0f) {
        if (frac >= 2.7f && g_Runners[i].runningDirectionCode == 1) {
            return 0;
        }
        return 3;
    }
    if (frac >= 1.7f && g_Runners[i].runningDirectionCode == 1) {
        return 3;
    }
    return 2;
}

static inline s32 getLeadRunnerChaseBase(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
            if (!(g_Runners[i].fractionalBasesRan >= 3.7f) || g_Runners[i].runningDirectionCode != 1 ||
                g_Runners[i].tagUpInd == 2) {
                return getRunnerChaseBase(i);
            }
        }
    }
    return 4;
}

static inline void readyFielderIfValid(s32 idx, s32 action) {
    Fielder* f = &g_Fielders[idx];

    if (idx != -1) {
        f->unk1D3 = action;
        if (lbl_3_data_3C40.actions[action].unk0 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.actions[action].unk0;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
}

static inline void updateFielderHeading(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 dx;
    f32 dz;
    f32 dist;

    f->unk19E = -1;
    dz = f->prevPos[2] - f->pos[2];
    dx = f->prevPos[0] - f->pos[0];
    dist = dolsqrtf2(dx * dx + dz * dz);
    if (dist < 0.5f) {
        f->unk68 = dist;
        f->unk209 = 0;
    } else {
        f->unk19E = fn_3_9FB8C(dx, dz);
        f->unk209 = 0;
    }
}

static inline void beginFielderCatchAnim(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 type = f->unk1CC;
    s32 rosterID = idx;
    s32 k;
    f32 scale = 0.1f;
    s32 n;

    f->unk203 = 1;
    f->unk15C = 0.0f;
    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    f->unk164 = lbl_3_data_4884[type].unk0;
    f->unk160 = f->unk38 * scale * lbl_3_data_4884[type].unk8;
    k = lbl_3_data_4884[type].unkC;
    f->unk168 = f->unk3C * scale * lbl_3_data_4884[type].unk8;
    n = f->unk164 / lbl_3_data_4884[type].unk4;
    f->unk1B0 = n + 1;
    f->unk1AE = (n + n) + (k + 2);
    f->unk204 = 0;
    if (type != 0) {
        fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 6);
    }
}

static inline void startFielderCatch(s32 idx, s32 type, s32 frames, u8 arg3, u8 arg4) {
    Fielder* f = &g_Fielders[idx];

    f->unk24C = frames;
    f->unk24E = 0;
    f->unk252 = type;
    f->unk253 = 0;
    f->unk254 = 0;
    f->unk255 = arg4;
    f->unk_25B = arg3;
    f->unk259 = 0;
    f->unk25C = 0;
    f->unk25D = 0;
    f->unk25E = 0;
    f->unk25F = 0;
    f->unk264 = 0;
    f->unk260 = 0;
    if (type == 7) {
        f->unk260 = 1;
    }
    if (frames < g_Ball.framesUntilBallHitsGround) {
        f->unk264 = 1;
    }
    switch (type) {
    case 3:
        f->unk259 = 2;
        break;
    case 4:
        f->unk259 = 3;
        break;
    }
    g_Ball.catchAnimationTotalFrames = 0;
}

// .text:0x000251E4 size:0x1C0 mapped:0x80664278
void fn_3_251E4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecXYZ out;
    s32 r;

    if (f->unk1BE < 0x7FFE) {
        f->unk1BE++;
    } else {
        f->unk1BE = 0x7FFF;
    }
    f->unk1C0--;
    if (f->unk210 == 1) {
        if (f->unk1C0 <= 0) {
            f->unk210 = 2;
            f->unk1BE = 0;
            f->unk1C0 = lbl_3_data_49DC[34];
            return;
        }
        f->unk174 *= lbl_3_data_4930[35];
        f->unk50 = f->unk174;
        fn_3_9F9C8(f->unk1C2, &f->unk38, &f->unk3C);
        f->unk30 = f->unk38 * f->unk50;
        f->unk34 = f->unk3C * f->unk50;
        r = fn_3_51798(idx, &out);
        if (r != 0) {
            if (r == 2 && !(out.x > 55.0f) && !(out.x < -55.0f)) {
                f->unk30 = out.x - f->pos[0];
                f->unk34 = out.z - f->pos[2];
                f->pos[0] = out.x;
                f->pos[2] = out.z;
            } else {
                f->unk50 = 0.0f;
                f->unk30 = 0.0f;
                f->unk34 = 0.0f;
            }
        } else {
            f->pos[0] += f->unk30;
            f->pos[2] += f->unk34;
        }
        f->prevPos[0] = f->pos[0];
        f->prevPos[2] = f->pos[2];
    } else if (f->unk1C0 <= 0) {
        f->unk210 = 0;
    }
}

// .text:0x000253A4 size:0x2A4 mapped:0x80664438
void fn_3_253A4(s8 arg0, s32 arg1) {
    return;
}

// .text:0x00025648 size:0x1FC mapped:0x806646DC
void fn_3_25648(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecXYZ out;
    s32 r;

    f->unk1BA--;
    if (f->unk1BA <= 0) {
        f->unk20F = 0;
        f->unk50 = 0.0f;
        f->unk30 = 0.0f;
        f->unk34 = 0.0f;
        return;
    }
    f->unk1B8++;
    f->unk1BC = fn_3_9FE6C_normalizeAngle(f->unk1BC + lbl_3_data_49DC[32]);
    f->unk50 = lbl_3_data_4930[33];
    fn_3_9F9C8(f->unk1BC, &f->unk38, &f->unk3C);
    f->unk30 = f->unk38 * f->unk50;
    f->unk34 = f->unk3C * f->unk50;
    r = fn_3_51798(idx, &out);
    if (r != 0) {
        if (r == 2 && !(out.x > 55.0f) && !(out.x < -55.0f)) {
            f->unk30 = out.x - f->pos[0];
            f->unk34 = out.z - f->pos[2];
            f->pos[0] = out.x;
            f->pos[2] = out.z;
        } else {
            f->unk50 = 0.0f;
            f->unk30 = 0.0f;
            f->unk34 = 0.0f;
        }
    } else {
        f->pos[0] += f->unk30;
        f->pos[2] += f->unk34;
    }
    f->prevPos[0] = f->pos[0];
    f->prevPos[2] = f->pos[2];
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.players.battingHandedness[f->unk20D] == 0) {
            fn_3_6C854(g_Minigame.players.characterIndex[f->unk20D], 0);
        }
    } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
        fn_3_6C854(g_GameLogic.teamFielding, 0);
    }
}

// .text:0x00025844 size:0x94 mapped:0x806648D8
void fn_3_25844(s32 fielderIdx, s32 arg1) {
    Fielder* f = &g_Fielders[fielderIdx];

    if (f->unk20F == 0) {
        f->unk1BC = radToShortAngle(f->unk48);
        f->unk20F = 1;
        f->unk1B8 = 0;
        f->unk1BA = lbl_3_data_49DC[arg1 + 29];
        f->unk252 = 0;
        f->unk203 = 0;
        f->unk205 = 0;
        f->unk207 = 0;
        f->unk1EE = 0;
    }
}

// .text:0x000258D8 size:0x190 mapped:0x8066496C
// Starts the catch hop requested through the fielding target (unk2), unless the fielder is
// locked (unk25A). Returns 1 when the hop started.
static inline s32 tryBeginFielderCatch(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_FieldingLogic.unk8C->unk2 == 0) {
        return 0;
    }
    if (f->unk25A != 0) {
        return 0;
    }
    beginFielderCatchAnim(idx);
    g_FieldingLogic.unk8C->unk2 = 0;
    return 1;
}

s32 fn_3_258D8(s32 idx) {
    return tryBeginFielderCatch(idx);
}

// .text:0x00025A68 size:0x1D8 mapped:0x80664AFC
static inline void slideAfterCatch(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecXYZ out;

    f->unk228 *= 0.95f;
    f->unk230 *= 0.95f;
    f->unk30 = f->unk228;
    f->unk34 = f->unk230;
    f->unk50 = dolsqrtf2(f->unk30 * f->unk30 + f->unk34 * f->unk34);
    if (fn_3_51798(idx, &out) != 0) {
        f->pos[0] = f->unkD4;
        f->pos[2] = f->unkD8;
        f->unk50 = 0.0f;
        f->unk30 = 0.0f;
        f->unk34 = 0.0f;
    } else {
        f->pos[0] += f->unk30;
        f->pos[2] += f->unk34;
    }
    f->prevPos[0] = f->pos[0];
    f->prevPos[2] = f->pos[2];
    f->unk1F0 = 1;
}

void fn_3_25A68(s32 idx) {
    slideAfterCatch(idx);
}

// .text:0x00025C40 size:0x5A8 mapped:0x80664CD4
void fn_3_25C40(s32 idx) {
    return;
}

// .text:0x000261E8 size:0x47C mapped:0x8066527C
// Moves a fielder through a catch motion: sets the per-frame step toward the catch point (wall
// catches use the wall point and its height, dives and jumps the landing point over the frames
// left), applies it (fielders with the magical-catch ability use fn_3_25C40 instead), and stops
// him at obstacles.
void fn_3_261E8(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 frames = f->unk24C;
    VecXYZ out;
    f32 steps;
    f32 rise;
    s32 blocked;

    if (f->unk252 == 4) {
        if (f->unk25C != 0) {
            steps = f->unk25C;
            f->unk228 = (f->unk128 - f->pos[0]) / steps;
            f->unk230 = (f->unk130 - f->pos[2]) / steps;
            /* FAKEMATCH: three statements (here and below) load the target height before unk148;
             * as one expression unk148 is loaded first. */
            rise = f->unk_0x12C;
            rise -= f->unk148;
            rise /= steps;
            f->unk148 += rise;
            f->unk25C--;
            if (f->unk25C == 0) {
                fn_3_90220(f->unk_0x17A, 0);
            }
        } else {
            steps = frames;
            f->unk228 = (f->unk_0x134 - f->pos[0]) / steps;
            f->unk230 = (f->unk_0x13C - f->pos[2]) / steps;
            rise = f->unk_0x138;
            rise -= f->unk148;
            rise /= steps;
            f->unk164 = rise;
            f->unk148 += rise;
        }
    } else if (f->unk24E <= 1) {
        f->unk228 = 0.0f;
        f->unk_0x22C = 0.0f;
        f->unk230 = 0.0f;
        if (f->unk252 == 3 || f->unk252 == 7 || f->unk252 == 8) {
            if (checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_MAGICAL_CATCH) && f->unk252 == 3 && f->unk_25B == 0) {
                f->unk228 = 0.0f;
                f->unk230 = 0.0f;
            } else {
                out.x = f->unk21C - f->pos[0];
                out.z = f->unk224 - f->pos[2];
                f->unk228 = out.x / f->unk24C;
                f->unk230 = out.z / f->unk24C;
                if (f->unk252 == 7 || f->unk252 == 8) {
                    f->unk_0x262 = lbl_3_data_49DC[21];
                }
            }
        }
    }
    if (checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_MAGICAL_CATCH) || f->unk_0x265 != 0) {
        if (f->unk_25B == 0) {
            fn_3_25C40(fielderIdx);
        }
    } else {
        f->pos[0] += f->unk228;
        f->pos[1] += f->unk_0x22C;
        f->pos[2] += f->unk230;
        f->unk30 = f->unk228;
        f->unk34 = f->unk230;
        f->unk50 = dolsqrtf2(f->unk30 * f->unk30 + f->unk34 * f->unk34);
    }
    blocked = fn_3_51798(fielderIdx, &out);
    if (blocked == 1) {
        f->unk_25B = 1;
        g_Ball.catchAnimationTotalFrames = 0;
    }
    if (blocked != 0) {
        f->pos[0] = f->unkD4;
        f->pos[2] = f->unkD8;
        f->unk50 = 0.0f;
        f->unk30 = 0.0f;
        f->unk34 = 0.0f;
    }
    if (f->unk50 > 0.0f) {
        f->unk38 = f->unk30 / f->unk50;
        f->unk3C = f->unk34 / f->unk50;
    } else {
        f->unk3C = 0.0f;
        f->unk38 = 0.0f;
    }
}

// .text:0x00026664 size:0x410 mapped:0x806656F8
void fn_3_26664(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 rosterID = idx;
    s32 mode;
    s32 chance;

    f->unk_0x258 = 0;
    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    if (ACTIVE_TUTORIAL) {
        return;
    }
    if (g_Ball.numFieldersWhoHandledBallDuringPlay != 0 || g_Ball.hitWallInd != 0 || g_Ball.framesOnGroundUntilPickedUp >= 5) {
        return;
    }
    if (checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_SUPER_CATCH)) {
        fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 10);
        playSoundEffect(0x1A8);
        return;
    }
    mode = 0;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        mode = 1;
    }
    if (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy) {
        if (f->unk259 != 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][5];
        } else if (f->unk260 != 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][4];
        } else if (f->unk254 == 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][3];
        } else {
            chance = lbl_3_data_4714[mode][f->_pad1C8][4];
        }
        if (idx == 0) {
            chance *= 2;
        }
        chance *= 10;
        if (g_d_GameSettings.exhibitionMatchInd == 0 && g_d_GameSettings.humanTeamNumber == g_GameLogic.teamFielding &&
            ((s8)g_d_GameSettings.challengePurchaseFlags[3] != 0 || (s8)g_d_GameSettings.challengePurchaseFlags[19] != 0)) {
            chance *= ((CatchChanceView*)&lbl_3_data_5FC4)->catchChanceMultiplier;
        }
        if (RandomInt_Game(1000) < chance) {
            f->unk_0x258 = 3;
        } else {
            f->unk_0x258 = 1;
        }
    } else {
        if (f->unk259 != 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][2];
        } else if (f->unk260 != 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][1];
        } else if (f->unk254 == 0) {
            chance = lbl_3_data_4714[mode][f->_pad1C8][0];
        } else {
            chance = lbl_3_data_4714[mode][f->_pad1C8][1];
        }
        chance *= 10;
        if (g_d_GameSettings.exhibitionMatchInd == 0 && g_d_GameSettings.humanTeamNumber == g_GameLogic.teamFielding &&
            ((s8)g_d_GameSettings.challengePurchaseFlags[3] != 0 || (s8)g_d_GameSettings.challengePurchaseFlags[19] != 0)) {
            chance *= ((CatchChanceView*)&lbl_3_data_5FC4)->catchChanceMultiplier;
        }
        if (RandomInt_Game(1000) < chance) {
            f->unk_0x258 = 2;
        } else {
            f->unk_0x258 = 0;
        }
    }
    g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy = 0;
}

// .text:0x00026A74 size:0xBD4 mapped:0x80665B08
void fn_3_26A74(s32 idx) {
    return;
}

// .text:0x00027648 size:0xF0 mapped:0x806666DC
void fn_3_27648(void) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk252) {
            g_Fielders[i].unk_25B = 1;
            g_Ball.catchAnimationTotalFrames = 0;
        }
    }
}

// .text:0x00027738 size:0x2C mapped:0x806667CC
void fn_3_27738(s32 fielderIndex) {
    // Creating this local pointer anchors the index calculation to r5
    // and the base address calculation to r4/r0.
    Fielder* fielder = &g_Fielders[fielderIndex];
    
    fielder->unk_25B = 1;
    g_Ball.catchAnimationTotalFrames = 0;
}

// .text:0x00027764 size:0xFC mapped:0x806667F8
static inline void endFielderCatch(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_d_GameSettings.GameModeSelected != 6 && idx != g_FieldingLogic.unkB0 && idx != -1) {
        f->unk1D3 = 0xC;
        if (lbl_3_data_3C40.unk60 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unk60;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
    f->unk252 = 0;
    f->unk50 = 0.0f;
    f->unk194 = 0;
    f->unk1E9 = 0;
    f->unk1DF = 0;
    f->unk205 = 0;
    f->unk25E = 0;
    if (f->unk1E8 != 0) {
        f->unk1E8 = 2;
    }
    if (g_Ball.fielderWBallIndex >= 0 && g_Ball.catchAnimationTotalFrames != 0) {
        g_Ball.catchAnimationTotalFrames = 0;
        g_Ball.AtBat_Contact_BallPos.x = g_Ball.fielderActionCatchCoords.x;
        g_Ball.AtBat_Contact_BallPos.y = g_Ball.fielderActionCatchCoords.y;
        g_Ball.AtBat_Contact_BallPos.z = g_Ball.fielderActionCatchCoords.z;
    }
}

void fn_3_27764(s32 idx) {
    endFielderCatch(idx);
}

static inline void notifyCatchController(Fielder* f) {
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_Minigame.players.battingHandedness[f->unk20D] == 0) {
            fn_3_6C854(g_Minigame.players.characterIndex[f->unk20D], 0);
        }
    } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
        fn_3_6C854(g_GameLogic.teamFielding, 0);
    }
}

// .text:0x00027860 size:0x508 mapped:0x806668F4
void fn_3_27860(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 dx, dz, xSquared, zSquared;
    f->unk24C--;
    f->unk24E++;
    if (f->unk_25B != 0) {
        if (f->unk24C <= 0) {
            f->unk252 = 0;
        }
        return;
    }
    if (g_Ball.fielderWBallIndex >= 0) {
        endFielderCatch(idx);
        return;
    }
    if (g_Ball.deadBallReason != 0) {
        endFielderCatch(idx);
        return;
    }
    if (f->unk24C > 0) {
        if (f->unk264 != 0) {
            dx = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x - f->pos[0];
            dz = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z - f->pos[2];
            xSquared = dx * dx;
            zSquared = dz * dz;
            if (dolsqrtf2(xSquared + zSquared) < 5.0f) {
                g_FieldingLogic.unk144 = 1;
            }
        }
        return;
    }
    g_FieldingLogic.unk70->unk1A = 0;
    g_FieldingLogic.unk70->unk_0x14 = -1;
    g_FieldingLogic.unk70->unkC = -1;
    g_FieldingLogic.unk70->unk_0xE = -1;
    if (g_Ball.currentStarSwing == 1 || g_Ball.currentStarSwing == 2) {
        f->unk_0x258 = 4;
        fn_3_4DC14(idx);
        return;
    }
    if (f->unk_0x258 == 2 || f->unk_0x258 == 3) {
        fn_3_4DC14(idx);
        notifyCatchController(f);
    } else {
        fn_3_26A74(idx);
        if (f->unk_0x258 == 0 || f->unk_0x258 == 1) {
            notifyCatchController(f);
        }
    }
}

// .text:0x00027D68 size:0x28C mapped:0x80666DFC
// Looks up to 10 frames ahead for a ball-path sample this fielder can reach while standing
// (in reach, between its low and high catch heights); if found, starts catch type 5 timed to it.
s32 fn_3_27D68(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 low = f->unk_0xFC + f->unk148;
    f32 high = 1.0f + (f->unkF4 + f->unk148);
    s32 i;

    for (i = 1; i < 11; i++) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist < f->unk70 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > low && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < high &&
            dolsqrtf2((f->pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) * (f->pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x) +
                      (f->pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z) * (f->pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z)) < f->unkE8) {
            /* FAKEMATCH: the goto puts the catch setup after the loop's `return 0`, as in the
             * target; written inside the loop it is emitted before the loop tail. */
            goto reachable;
        }
    }
    return 0;

reachable:
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 1].dist < f->unk70) {
        i -= 2;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i + 2].dist < f->unk70) {
        i -= 1;
    }
    if (i < 0) {
        i = 0;
    }
    startFielderCatch(idx, 5, i, 0, 0);
    fn_3_1AE44(3, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
    return 1;
}

// .text:0x00027FF4 size:0x230 mapped:0x80667088
// Casts a ray ahead of a moving fielder; on hitting a wall, records the hit point and the
// horizontal wall normal on the fielder and starts its wall-contact timer. Returns 1 on a hit.
s32 fn_3_27FF4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecSrcDst ray;
    CollisionStruct hit;
    f32 len;

    if ((0.0f == f->unk38 && 0.0f == f->unk3C) || f->unk19A < 0) {
        return 0;
    }
    ray.src.x = f->pos[0];
    ray.dst.y = -lbl_3_data_4930[29];
    ray.src.y = -lbl_3_data_4930[29];
    ray.src.z = f->pos[2];
    ray.dst.x = f->unk38 * lbl_3_data_4930[28] + f->pos[0];
    ray.dst.z = f->unk3C * lbl_3_data_4930[28] + f->pos[2];
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) != BALL_COLLISION_TYPE_WALL) {
        return 0;
    }
    f->unk207 = 1;
    f->unk_0x1B4 = lbl_3_data_49DC[7];
    f->unk128 = hit.position.x;
    f->unk_0x12C = lbl_3_data_4930[29];
    f->unk130 = hit.position.z;
    f->unk148 = 0.0f;
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    f->unk140 = hit.normal.x / len;
    f->unk144 = hit.normal.z / len;
    f->unk50 = 0.0f;
    return 1;
}

/* FAKEMATCH: fn_3_27FF4's body again, as an inline for fn_3_2A288. As a wrapper of this inline
 * fn_3_27FF4 gets its ray and hit stack slots in the other order, so both copies stay. */
static inline s32 beginWallContact(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecSrcDst ray;
    CollisionStruct hit;
    f32 len;

    if ((0.0f == f->unk38 && 0.0f == f->unk3C) || f->unk19A < 0) {
        return 0;
    }
    ray.src.x = f->pos[0];
    ray.dst.y = -lbl_3_data_4930[29];
    ray.src.y = -lbl_3_data_4930[29];
    ray.src.z = f->pos[2];
    ray.dst.x = f->unk38 * lbl_3_data_4930[28] + f->pos[0];
    ray.dst.z = f->unk3C * lbl_3_data_4930[28] + f->pos[2];
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) != BALL_COLLISION_TYPE_WALL) {
        return 0;
    }
    f->unk207 = 1;
    f->unk_0x1B4 = lbl_3_data_49DC[7];
    f->unk128 = hit.position.x;
    f->unk_0x12C = lbl_3_data_4930[29];
    f->unk130 = hit.position.z;
    f->unk148 = 0.0f;
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    f->unk140 = hit.normal.x / len;
    f->unk144 = hit.normal.z / len;
    f->unk50 = 0.0f;
    return 1;
}

// .text:0x00028224 size:0xA84 mapped:0x806672B8
s32 fn_3_28224(s32 idx) {
    return 0;
}

// .text:0x00028CA8 size:0x14BC mapped:0x80667D3C
s32 fn_3_28CA8(s32 idx) {
    return 0;
}

typedef struct Data47D0 {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Data47D0; // size: 0x14
extern Data47D0 lbl_3_data_47D0[6];

// .text:0x0002A164 size:0x124 mapped:0x806691F8
// Starts a standing catch (type 6) when the ball is within the fielder's reach and height band.
static inline BOOL tryStandingCatch(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk74 > lbl_3_data_47D0[f->unk1CA].unk8) {
        return FALSE;
    }
    if (g_Ball.AtBat_Contact_BallPos.y < f->unk15C) {
        return FALSE;
    }
    if (g_Ball.AtBat_Contact_BallPos.y > f->unk15C + f->unkF4) {
        return FALSE;
    }
    if (fn_3_B7CDC(g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z) != 0) {
        return FALSE;
    }
    startFielderCatch(idx, 6, 1, 0, 0);
    return TRUE;
}

BOOL fn_3_2A164(s32 idx) {
    return tryStandingCatch(idx);
}

// .text:0x0002A288 size:0x414 mapped:0x8066931C
// Wall interaction check for the controlled (or chasing) fielder once his reaction delay plus
// 5 frames has passed: by wall-play type (unk_0x1CB) tries the wall catch, the wall contact or
// the wall jump, then the generic check, and consumes the pending jump request on success.
s32 fn_3_2A288(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 rosterID = idx;

    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    } else if (idx != g_FieldingLogic.unkB0) {
        return 0;
    }
    if (f->unk1C5 != 0 && g_FieldingLogic.unk8C->unk_0x4 == 0) {
        return 0;
    }
    if (g_Ball.AtBat_ContactResult == -1) {
        return 0;
    }
    if (g_Ball.framesSinceHit >= f->unk1D2 + 5) {
        if (f->unk1C5 == 0) {
            if (f->unk_0x1CB == 2) {
                if (fn_3_28224(idx) != 0) {
                    g_FieldingLogic.unk8C->unk2 = 0;
                    fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 1);
                    return 1;
                }
            } else if (f->unk_0x1CB == 1) {
                if (beginWallContact(idx) != 0) {
                    g_FieldingLogic.unk8C->unk2 = 0;
                    return 1;
                }
            } else if (f->unk_0x1CB == 3) {
                if (fn_3_30214(idx) != 0) {
                    g_FieldingLogic.unk8C->unk2 = 0;
                    fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 2);
                    return 1;
                }
            }
        }
        if (fn_3_28CA8(idx) != 0) {
            g_FieldingLogic.unk8C->unk2 = 0;
            return 1;
        }
    }
    return 0;
}

// .text:0x0002A69C size:0x63C mapped:0x80669730
void fn_3_2A69C(s32 idx) {
    return;
}

// .text:0x0002ACD8 size:0x90 mapped:0x80669D6C
BOOL fn_3_2ACD8(s32 fielderIdx, s32 frame) {
    Fielder* f = &g_Fielders[fielderIdx];
    if (frame < 1) {
        return FALSE;
    }
    if (fn_3_2BB04(fielderIdx)) {
        return TRUE;
    }
    f->prevPos[0] = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    f->prevPos[2] = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    f->unk216 = 1;
    return FALSE;
}

// .text:0x0002AD68 size:0x858 mapped:0x80669DFC
s32 fn_3_2AD68(s32 idx) {
    return 0;
}

// .text:0x0002B5C0 size:0xD4 mapped:0x8066A654
void fn_3_2B5C0(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 a;
    s32 b;
    s16 d;

    f->unk261 = 0;
    a = fn_3_9FB8C(g_Ball.AtBat_Contact_BallPos.x - f->pos[0], g_Ball.AtBat_Contact_BallPos.z - f->pos[2]);
    b = fn_3_9FB8C(f->unk21C - f->pos[0], f->unk224 - f->pos[2]);
    d = fn_3_9FCA4((s16)a, (s16)b);
    if (d < -0x500 || d > 0x500) {
        f->unk261 = 3;
    } else if (d < -0x200) {
        f->unk261 = 1;
    } else if (d > 0x200) {
        f->unk261 = 2;
    }
}

// .text:0x0002B694 size:0x470 mapped:0x8066A728
// Dive check for a running fielder: looks through the path frames lbl_3_data_49DC[17..16] for a
// low ball roughly ahead of him that he can reach in time with a dive (type 7 catch), sets the
// dive landing point and which way he rolls (unk261). Returns 1 when the dive was started.
s32 fn_3_2B694(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    /* FAKEMATCH: view local; the cast per access keeps the address of 0xF8 in a register. */
    f32 speed;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 reach;
    s32 frame;
    s32 angle;
    s32 toBall;
    s32 toSpot;
    s16 turn;

    if (0.0f == f->unk50 || f->unk19A < 0) {
        return 0;
    }
    if (g_Ball.hitWallInd != 0) {
        return 0;
    }
    if (g_Ball.numFieldersWhoHandledBallDuringPlay != 0) {
        return 0;
    }
    if (g_Ball.AtBat_ContactResult == 1) {
        if (fn_3_9FCF8(f->unk180, f->unk19A) > 0x500) {
            return 0;
        }
    } else if (g_Ball.AtBat_ContactResult == 0) {
        if (fn_3_9FCF8(f->unk180, f->unk19A) > 0x500 &&
            1.0f + f->unk70 < g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) {
            return 0;
        }
    }
    speed = f->unk58;
    if (idx == g_FieldingLogic.unk70->unk_0x14) {
        speed *= g_FieldingLogic.unk70->unk8;
    }
    for (frame = lbl_3_data_49DC[17]; frame <= lbl_3_data_49DC[16]; frame++) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y > f->unk_0xF8) {
            continue;
        }
        dx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - f->pos[0];
        dz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - f->pos[2];
        angle = fn_3_9FB8C(dx, dz);
        if (fn_3_9FCF8(angle, f->unk19A) > lbl_3_data_49DC[18]) {
            continue;
        }
        dist = dolsqrtf2(dx * dx + dz * dz);
        reach = dist - lbl_3_data_4794[f->unk1C9];
        if ((s32)(reach / (speed * lbl_3_data_4930[30])) + 1 > frame) {
            continue;
        }
        if (reach < f->unkE8) {
            continue;
        }
        if (fn_3_B7CDC(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) != 0) {
            continue;
        }
        startFielderCatch(idx, 7, frame, 0, 0);
        f->unk21C = dx * (reach / dist) + f->pos[0];
        f->unk224 = dz * (reach / dist) + f->pos[2];
        f->unk261 = 0;
        toBall = fn_3_9FB8C(g_Ball.AtBat_Contact_BallPos.x - f->pos[0], g_Ball.AtBat_Contact_BallPos.z - f->pos[2]);
        toSpot = fn_3_9FB8C(f->unk21C - f->pos[0], f->unk224 - f->pos[2]);
        turn = fn_3_9FCA4(toBall, toSpot);
        if (turn < -0x500 || turn > 0x500) {
            f->unk261 = 3;
        } else if (turn < -0x200) {
            f->unk261 = 1;
        } else if (turn > 0x200) {
            f->unk261 = 2;
        }
        return 1;
    }
    return 0;
}

// .text:0x0002BB04 size:0x734 mapped:0x8066AB98
/* Fielder fields used to predict the next glove contact. */
typedef union {
    Fielder fielder;
    struct {
        u8 _pad000[0x40];
        VecXZ velocity;
        u8 _pad048[0xEC - 0x48];
        f32 pickupRadius;
        f32 sideCatchThreshold;
        u8 _pad0F4[0x240 - 0xF4];
        VecXZ ballDirection;
    } contact;
} PredictedCatch;

extern f32 lbl_3_rodata_B20;

BOOL fn_3_2BB04(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    PredictedCatch* predicted = (PredictedCatch*)f;
    f32 vx = predicted->contact.velocity.x;
    f32 vz = predicted->contact.velocity.z;
    f32 magnitude;
    f32 dx, dz;
    BOOL checkDirection = TRUE;
    BOOL hasAngle = FALSE;
    s32 i;
    s32 impactAngle;
    VecXYZ points[4];

    magnitude = dolsqrtf2(vx * vx + vz * vz);
    if (magnitude != lbl_3_rodata_B20) {
        vx = 0.1f * (vx / magnitude);
        vz = 0.1f * (vz / magnitude);
    }
    if (g_Ball.ballState == 3 || g_Ball.hitWallInd != 0 || fielderIdx == 1) {
        checkDirection = FALSE;
    }
    if (g_Ball.framesOnGroundUntilPickedUp != 0) {
        if (g_Ball.hitClassification1 == 2) {
            if (g_Ball.ballVelocity < 0.1f) {
                checkDirection = FALSE;
            }
        } else if (g_Ball.ballVelocity < 0.05f) {
            checkDirection = FALSE;
        }
    }
    if (checkDirection) {
        for (i = 1; i < lbl_3_data_49DC[11]; i++) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->unkF4) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - (i * vx + f->pos[0]);
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - (i * vz + f->pos[2]);
                if (dolsqrtf2(dx * dx + dz * dz) < f->unkE8) {
                    s32 incoming = fn_3_9FE6C_normalizeAngle(g_Ball.ballTravelAngle + 0x800);
                    s32 fromFielder = fn_3_9FB8C(dx, dz);
                    impactAngle = fn_3_9FCA4(incoming, fromFielder);
                    hasAngle = TRUE;
                    if (impactAngle <= 0x400 && impactAngle >= -0x400) {
                        goto catchBall;
                    }
                }
            }
        }
    } else {
        for (i = 1; i < lbl_3_data_49DC[11]; i++) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->unkF4) {
                dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - (i * vx + f->pos[0]);
                dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - (i * vz + f->pos[2]);
                if (dolsqrtf2(dx * dx + dz * dz) < predicted->contact.pickupRadius) {
                    goto catchBall;
                }
            }
        }
    }
    return FALSE;

catchBall:
    startFielderCatch(fielderIdx, 1, i, 0, checkDirection);
    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->unk_0xFC) {
        f->unk253 = 0;
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->unk_0xF8) {
        f->unk253 = 1;
    } else {
        f->unk253 = 2;
    }
    if (checkDirection && hasAngle) {
        f32 x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        f32 z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
        points[0].x = f->pos[0];
        points[0].y = f->pos[1];
        points[0].z = f->pos[2];
        points[1].x = 0.0f;
        points[1].y = 0.0f;
        points[1].z = 0.0f;
        points[2].x = x;
        points[2].z = z;
        points[2].y = 0.0f;
        if (fn_3_9EFD0(points, &points[1], &points[2], &points[3]) > predicted->contact.sideCatchThreshold) {
            if (impactAngle > 0) {
                f->unk254 = 2;
            } else if (impactAngle <= 0) {
                f->unk254 = 1;
            }
        }
    }
    dx = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x - g_Ball.AtBat_Contact_BallPos.x;
    dz = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z - g_Ball.AtBat_Contact_BallPos.z;
    if (0.0f == dx && 0.0f == dz) {
        predicted->contact.ballDirection.x = g_Ball.AtBat_Contact_BallPos.x;
        predicted->contact.ballDirection.z = g_Ball.AtBat_Contact_BallPos.z;
    } else {
        predicted->contact.ballDirection.x = dx;
        predicted->contact.ballDirection.z = dz;
    }
    return TRUE;
}

// .text:0x0002C238 size:0xB8 mapped:0x8066B2CC
void fn_3_2C238(s32 idx, s32 type, s32 frames, u8 arg3, u8 arg4) {
    Fielder* f = &g_Fielders[idx];

    f->unk24C = frames;
    f->unk24E = 0;
    f->unk252 = type;
    f->unk253 = 0;
    f->unk254 = 0;
    f->unk255 = arg4;
    f->unk_25B = arg3;
    f->unk259 = 0;
    f->unk25C = 0;
    f->unk25D = 0;
    f->unk25E = 0;
    f->unk25F = 0;
    f->unk264 = 0;
    f->unk260 = 0;
    if (type == 7) {
        f->unk260 = 1;
    }
    if (frames < g_Ball.framesUntilBallHitsGround) {
        f->unk264 = 1;
    }
    switch (type) {
    case 3:
        f->unk259 = 2;
        break;
    case 4:
        f->unk259 = 3;
        break;
    }
    g_Ball.catchAnimationTotalFrames = 0;
}

// .text:0x0002C2F0 size:0x3A8 mapped:0x8066B384
// Fly-ball jump check for a fielder who is not sprinting: finds, within the last 20 frames of
// the ball's flight, where it drops below half the fielder's reach height, and flags a jump
// (unk256) when the fielder will be within 3 to 5 units of that spot.
void fn_3_2C2F0(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 i;
    s32 frame;
    f32 height;

    if (idx == g_FieldingLogic.unk70->unk_0x14) {
        return;
    }
    if (g_Ball.warioWaluGarlicIsActive != 0) {
        return;
    }
    if (g_Ball.AtBat_ContactResult != 0) {
        return;
    }
    height = 0.5f * f->unkF4;
    for (i = 0; i < 20; i++) {
        frame = g_Ball.framesUntilBallHitsGround - i;
        if (height < g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y) {
            i--;
            break;
        }
    }
    if (i >= 20) {
        return;
    }
    f->unk248 = dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - f->pos[0]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - f->pos[0]) +
                          (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - f->pos[2]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - f->pos[2]));
    if (!(f->unk248 < 5.0f)) {
        return;
    }
    if (f->unk_0x250 == 0 && g_Ball.framesUntilBallHitsGround < 45) {
        if (g_Ball.framesUntilBallHitsGround > 30) {
            if (f->unk257 != 0) {
                if (f->unk248 < 4.0f) {
                    f->unk256 = 1;
                }
            } else if (f->unk248 < 3.0f) {
                f->unk256 = 1;
            }
        }
    } else {
        f->unk256 = 1;
    }
    if (f->unk248 < f->unkE8) {
        g_FieldingLogic.unk144 = 1;
    }
}

// .text:0x0002C698 size:0x548 mapped:0x8066B72C
// Per-frame catch decision for one fielder. After the mode / state guards it picks the check
// that applies (receiving a throw, already airborne, at a wall, diving, wall play, jump), then
// rolls the catch outcome and sets the bobble length (unk1EE, frames) from the ball's energy.
void fn_3_2C698(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    /* FAKEMATCH: view local; with the cast per access the address of 0x258 stays in a register. */
    s32 rosterID = idx;

    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PIRANHA_PANIC ||
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_STAR_DASH) {
        return;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_Minigame.TF_ballDespawnedInd) {
        return;
    }
    if (g_GameLogic.secondaryGameMode <= SECONDARY_GAME_MODE_TOY_FIELD ||
        (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceType_2 == PRACTICE_TYPE_FIELDING) ||
        g_GameLogic.freeFieldingPracticeInd != 0) {
        if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
            return;
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && idx >= 1) {
        if (g_Practice.practiceType_2 == PRACTICE_TYPE_PITCHING || g_Practice.practiceType_2 == PRACTICE_TYPE_BATTING ||
            g_Practice.practiceLevel == 4 || g_Practice.practiceLevel == 5) {
            return;
        }
    }
    if (g_Ball.catchAnimationTotalFrames != 0) {
        return;
    }
    if (g_Ball.deadBallReason != 0) {
        return;
    }
    if (g_Ball.framesSinceHit < 20 && idx == 1) {
        return;
    }
    if (f->unk1EE != 0) {
        return;
    }
    if (f->unk1EF != 0) {
        return;
    }
    if (f->unk20F != 0) {
        return;
    }
    if (f->unk207 != 0) {
        return;
    }
    if (idx == 0 && f->unk1D2 + 5 > g_Ball.framesSinceHit) {
        return;
    }
    if (g_Ball.groundRuleDoubleInd != 0) {
        return;
    }
    if (g_Ball.ballState == 1) {
        return;
    }
    if (f->unk210 != 0) {
        return;
    }
    if (g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow != 0) {
        if (g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow < 30 ||
            (f->unk19C == 0 && g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow < 20)) {
            return;
        }
    }
    if (f->unk1ED != 0) {
        return;
    }
    if (f->unk25A != 0) {
        return;
    }
    if (f->unk211 != 0 && f->unk212 == 3) {
        return;
    }
    if (g_Ball.pauseBallMovementWhenInPlant != 0) {
        return;
    }
    if ((g_Ball.collisionCode & 0x7F) == BALL_COLLISION_TYPE_PIT_WALL ||
        (g_Ball.collisionCode & 0x7F) == BALL_COLLISION_TYPE_PIT) {
        return;
    }
    f->unk_0x258 = 0;
    if (g_Ball.ballState == 2) {
        if (fn_3_2AD68(idx) == 0) {
            fn_3_2A69C(idx);
        }
        return;
    }
    if (f->unk203 != 0) {
        tryStandingCatch(idx);
        return;
    }
    if (f->unk205 != 0) {
        fn_3_27D68(idx);
        return;
    }
    if (fn_3_2BB04(idx) == 0 && fn_3_2B694(idx) == 0) {
        if (g_FieldingLogic.unk8C->unk2 != 0) {
            /* FAKEMATCH: `else { return; }` rather than `if (!...) return;` leaves the target's
             * unreachable `b` after this block. */
            if (fn_3_2A288(idx) != 0) {
                g_FieldingLogic.unk8C->unk_0x4 = 0;
            } else {
                return;
            }
        } else {
            fn_3_2C2F0(idx);
            return;
        }
    }
    if (f->unk_0x265 == 0 &&
        !checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        fn_3_26664(idx);
    }
    if (f->unk_0x258 == 1) {
        if (f->unk259 != 0) {
            f->unk1EE = 0;
        } else {
            f->unk1EE = g_Ball.ballEnergy * lbl_3_data_5CDC[3] * lbl_3_data_5D08[f->unk1C9];
            if (f->unk1EE < 3) {
                f->unk1EE = 3;
            }
            f->unk1EE += f->unk24C;
        }
    } else {
        f->unk1EE = 0;
    }
    if (f->unk_0x258 <= 1 &&
        checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_MAGICAL_CATCH)) {
        fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 7);
        playSoundEffect(0x1A8);
    }
}

/* FAKEMATCH: same body as fn_3_55370, repeated as an inline for fn_3_2CBE0 and
 * fn_3_583B8. One shared inline cannot serve all three: inlined, the loop counter and fielder pointer take r29 / r28, while the
 * stand-alone fn_3_55370 has them the other way round (an inline's locals allocate in reverse). */
static inline void updateFielders(void) {
    s32 i;
    Fielder* f;
    s16 holder;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (!g_d_GameSettings.minigamesEnabled || g_Minigame.minigameRelatedIndex == i) {
            fn_3_54B58(i);
            f->unk7C = fn_3_9CE0(f->pos[0], f->pos[2]);
            if (0.0f == f->unk50) {
                f->unk38 = 0.0f;
                f->unk3C = 0.0f;
            } else {
                f->unk38 = f->unk30 / f->unk50;
                f->unk3C = f->unk34 / f->unk50;
            }
            f->unk_0x1EA = 0;
            f->unk_0x217 = 0;
        }
    }
    fn_3_544B8();
    if (g_d_GameSettings.minigamesEnabled) {
        fn_3_53F48();
        return;
    }
    holder = g_Ball.fielderWBallIndex;
    if (holder >= 0) {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[holder].pos[0];
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[holder].pos[1];
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[holder].pos[2];
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x = g_Ball.AtBat_Contact_BallPos.x;
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z = g_Ball.AtBat_Contact_BallPos.z;
        g_Ball.ballDistanceFromHome = dolsqrtf2(g_Ball.AtBat_Contact_BallPos.x * g_Ball.AtBat_Contact_BallPos.x +
                                                g_Ball.AtBat_Contact_BallPos.z * g_Ball.AtBat_Contact_BallPos.z);
    }
}

// .text:0x0002CBE0 size:0x314 mapped:0x8066BC74
// Minigame turn step for the player in the given slot: runs that player's fielder control and,
// once the fielder has gone 25 units out (mode 1) or is free, turns it around and updates it.
BOOL fn_3_2CBE0(s32 slot) {
    s32 idx = g_Minigame.minigameFielderIndex[slot];
    Fielder* f;

    g_Minigame._1922 = slot;
    g_Minigame.minigameRelatedIndex = idx;
    f = &g_Fielders[idx];
    fn_3_55EEC(idx);
    if (g_Minigame._19BC == 1 && f->unk70 > 25.0f) {
        g_Minigame.unk_0x19D0 = 1;
    }
    if (fn_3_53130(idx) != 0) {
        if (g_Minigame.unk_0x19D0 == 0) {
            return FALSE;
        }
    } else {
        if (g_Minigame.unk_0x19D0 == 0) {
            return FALSE;
        }
        f->unk19E = fn_3_9FE6C_normalizeAngle(f->unk180 + 0x800);
        f->unk48 = shortAngleToRad_Capped(f->unk19E);
        fn_3_3A584(idx);
    }
    fn_3_55CC4(idx);
    updateFielders();
    return TRUE;
}

// .text:0x0002CEF4 size:0x18C mapped:0x8066BF88
void fn_3_2CEF4(s32 idx) {
    fn_3_2D47C(idx);
    updateFielderHeading(idx);
    fn_3_3A584(idx);
}

// .text:0x0002D080 size:0x288 mapped:0x8066C114
// Scans the ball's predicted path (3 frames at a time once it is low enough) for the frame at
// which this fielder can be under it in time, preferring the lowest reachable point.
s32 fn_3_2D080(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 bestY = 99.0f;
    s32 prevFrames = 9999;
    s32 bestFrame = 0;
    s32 found = 0;
    s32 lead = lbl_3_data_1C3C[1];
    s32 i;
    s32 frames;

    /* Non-matching: registers only (r4 / r5). The target has the fielder pointer in r4 and the
     * address of the sample's y in r5; this gives them swapped. Tried: fielder declared first or
     * last, an explicit y pointer, direct g_Fielders[idx] accesses, the loop in a static inline. */
    i = 0;
    while (i < 360) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 4.5f) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 20.0f) {
                i += 10;
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 10.0f) {
                i += 5;
            } else {
                i += 2;
            }
        } else {
            frames = fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                          g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
            if (frames < i - lead) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y < f->unkF4) {
                    break;
                }
                if (found && bestY < g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y) {
                    i = bestFrame;
                    break;
                }
                bestY = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y;
                bestFrame = i;
                found = 1;
            } else if (found) {
                i = bestFrame;
                break;
            }
            if (frames > prevFrames && !found) {
                break;
            }
            prevFrames = frames;
            i += 3;
        }
    }
    if (i >= 360) {
        i = 359;
    }
    return i;
}

// .text:0x0002D308 size:0x174 mapped:0x8066C39C
void fn_3_2D308(s32 idx) {
    updateFielderHeading(idx);
}

// .text:0x0002D47C size:0x2EC mapped:0x8066C510
// Sets a diving fielder's target by dive mode (unk208): 1 landing spot, 2 the ball itself,
// 3 the reachable point on the ball's path, 4 (coin minigame) the nearest visible coin.
void fn_3_2D47C(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 ballDead = 0;
    s32 frame;
    s32 nearest;
    s32 i;
    f32 nearestDist;
    f32 dist;

    if (g_Minigame.TF_ballDespawnedInd || g_Ball.fielderWBallIndex >= 0 || g_Ball.deadBallReason != 0) {
        ballDead = 1;
    }
    if (g_Minigame._1939 != 0 && ballDead) {
        f->unk208 = 4;
    } else if (ballDead) {
        f->prevPos[0] = f->pos[0];
        f->prevPos[2] = f->pos[2];
        return;
    } else if (g_Ball.hitWallInd != 0) {
        f->unk208 = 2;
    }
    if (f->unk208 == 1) {
        if (g_Ball.AtBat_ContactResult == 1) {
            f->unk208 = 2;
        } else {
            f->prevPos[0] = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            f->prevPos[2] = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        }
    }
    if (f->unk208 == 2) {
        f->prevPos[0] = g_Ball.AtBat_Contact_BallPos.x;
        f->prevPos[2] = g_Ball.AtBat_Contact_BallPos.z;
    }
    if (f->unk208 == 3) {
        frame = fn_3_2D080(idx);
        f->prevPos[0] = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
        f->prevPos[2] = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    }
    if (f->unk208 == 4) {
        nearest = -1;
        nearestDist = 999.9f;
        for (i = 0; i < 100; i++) {
            if (g_Minigame.wallBall_coinsVisibleInd[i] != 0) {
                dist = dolsqrtf2((f->pos[0] - g_Minigame.wallBall_coinCoordinates[i].x) *
                                     (f->pos[0] - g_Minigame.wallBall_coinCoordinates[i].x) +
                                 (f->pos[2] - g_Minigame.wallBall_coinCoordinates[i].z) *
                                     (f->pos[2] - g_Minigame.wallBall_coinCoordinates[i].z));
                if (dist < nearestDist) {
                    nearest = i;
                    nearestDist = dist;
                }
            }
        }
        if (nearest >= 0) {
            f->prevPos[0] = g_Minigame.wallBall_coinCoordinates[nearest].x;
            f->prevPos[2] = g_Minigame.wallBall_coinCoordinates[nearest].z;
        }
    }
}

// .text:0x0002D768 size:0x1C4 mapped:0x8066C7FC
void fn_3_2D768(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk208 == 0) {
        if (f->unk1DB == 0) {
            f->unk208 = 1;
        } else {
            f->unk208 = 3;
        }
    }
    f->unk1D6 = 0;
    fn_3_2D47C(idx);
    updateFielderHeading(idx);
    fn_3_3A584(idx);
}

// .text:0x0002D92C size:0x198 mapped:0x8066C9C0
void fn_3_2D92C(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk1EC != 0) {
        return;
    }
    fn_3_2D47C(idx);
    updateFielderHeading(idx);
    fn_3_3A584(idx);
}

// .text:0x0002DAC4 size:0x230 mapped:0x8066CB58
// Starts a fielder's dive/slide step (unless already locked), re-aims it at its target, and
// during a panel-hit minigame pause puts it in action 0x1C.
void fn_3_2DAC4(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk1ED == 0) {
        if (f->unk208 == 0) {
            if (f->unk1DB == 0) {
                f->unk208 = 1;
            } else {
                f->unk208 = 3;
            }
        }
        f->unk1D6 = 0;
        fn_3_2D47C(idx);
        updateFielderHeading(idx);
        fn_3_3A584(idx);
    }
    if (g_Minigame.framesSincePanelHit != 0) {
        readyFielderIfValid(idx, 0x1C);
    }
}

// .text:0x0002DCF4 size:0xC0 mapped:0x8066CD88
void fn_3_2DCF4(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Ball.framesSinceHit > 0 && g_Ball.framesSinceHit >= f->unk1D2 && fn_3_53130(idx) == 0) {
        fn_3_447C4(idx);
        if (idx != -1) {
            f->unk1D3 = 0x1B;
            if (lbl_3_data_3C40.unkD8 >= 0) {
                g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unkD8;
            }
            f->unk1D5 = 0;
            f->unk1D6 = 0;
            f->unk1A4 = 0;
            f->unk1AC = 0;
            f->unk1FF = 0;
        }
    }
}

// .text:0x0002DDB4 size:0x668 mapped:0x8066CE48
void fn_3_2DDB4(void) {
    return;
}

// .text:0x0002E41C size:0x460 mapped:0x8066D4B0
void fn_3_2E41C(void) {
    return;
}

// .text:0x0002E87C size:0x1A8 mapped:0x8066D910
void fn_3_2E87C(void) {
    s32 i;
    f32 x;
    f32 z;
    u8 n;

    fn_3_58F58(0, &x, &z);
    g_Fielders[0].pos[0] = x;
    g_Fielders[0].pos[2] = z;
    g_Fielders[0].prevPos[0] = 0.0f;
    g_Fielders[0].prevPos[1] = 0.0f;
    g_Fielders[0].prevPos[2] = 0.0f;
    g_Fielders[0].unk30 = 0.0f;
    g_Fielders[0].unk34 = 0.0f;
    g_Fielders[0].unk38 = 0.0f;
    n = g_Minigame.miniGameNumberOfParticipants;
    if (n >= 4) {
        g_Fielders[3].pos[0] = lbl_3_data_18984[1].x;
        g_Fielders[3].pos[2] = lbl_3_data_18984[1].z;
    } else if (n >= 3) {
        g_Fielders[3].pos[0] = lbl_3_data_18984[0].x;
        g_Fielders[3].pos[2] = lbl_3_data_18984[0].z;
    }
    if (n >= 4) {
        g_Fielders[4].pos[0] = lbl_3_data_18984[2].x;
        g_Fielders[4].pos[2] = lbl_3_data_18984[2].z;
    }
    for (i = 0; i < 9; i++) {
        g_Fielders[i].prevPos[0] = 0.0f;
        g_Fielders[i].prevPos[1] = 0.0f;
        g_Fielders[i].prevPos[2] = 0.0f;
        g_Fielders[i].unk30 = 0.0f;
        g_Fielders[i].unk34 = 0.0f;
        g_Fielders[i].unkD4 = g_Fielders[i].pos[0];
        g_Fielders[i].unkD8 = g_Fielders[i].pos[2];
        g_Fielders[i].unk50 = 0.0f;
        g_Fielders[i].unk1D9 = 0;
        g_Fielders[i].unk1F5 = -1;
        x = -g_Fielders[i].pos[0];
        z = -g_Fielders[i].pos[2];
        g_Fielders[i].unk48 = atan2(z, x);
    }
    for (i = 0; i < 4; i++) {
        g_AiLogic._B4[i] = 0;
        g_AiLogic._B8[i] = 0;
    }
}

// .text:0x0002EA24 size:0x64 mapped:0x8066DAB8
void fn_3_2EA24(void) {
    s32 i = 0;
    do {
        s8 idx = g_Minigame.minigameFielderIndex[i];
        if (idx >= 0) {
            fn_3_55EEC(idx);
        }
        i++;
    } while (i < 4);
    fn_3_2E41C();
    fn_3_313B0();
}

// .text:0x0002EA88 size:0x43C mapped:0x8066DB1C
// Per-frame minigame fielding for the player in the given slot: clears the stick history and
// inputs, starts or runs that player's fielder action, then steps the fielders.
void fn_3_2EA88(s32 slot) {
    s32 idx = g_Minigame.minigameFielderIndex[slot];
    Fielder* f = &g_Fielders[idx];
    s32 i;

    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = -1;
    }
    g_FieldingLogic.unk148 = 0;
    g_FieldingLogic.unk14A = 0;
    g_FieldingLogic.unk14C = 0;
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
        if (f->unk1D3 == 0 || f->unk1D3 == 9) {
            readyFielderIfValid(idx, 0xF);
        }
    } else {
        if (g_Ball.framesSinceHit <= 0) {
            return;
        }
        g_Minigame.minigameRelatedIndex = idx;
        g_Minigame._1922 = slot;
        if (g_Ball.framesSinceHit == 1) {
            fn_3_4FB34(idx);
            fn_3_447C4(idx);
            readyFielderIfValid(idx, 0x1A);
            /* FAKEMATCH: goto keeps one copy of the fielder step shared by both paths. */
            goto step;
        }
    }
    fn_3_57BB4();
    fn_3_55EEC(idx);
    lbl_3_data_3C40.actions[g_Fielders[idx].unk1D3].update(idx);
    fn_3_55CC4(idx);
    if (g_Minigame.framesSincePanelHit != 0) {
        readyFielderIfValid(idx, 0x1C);
    }
step:
    updateFielders();
}

// .text:0x0002EEC4 size:0x5C0 mapped:0x8066DF58
void fn_3_2EEC4(s32 idx) {
    return;
}

// .text:0x0002F484 size:0xF0 mapped:0x8066E518
void fn_3_2F484(void) {
    s32 i;

    fn_3_58688();
    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        g_FieldingLogic.unk70 = &g_FieldingLogic.entries[i];
        g_FieldingLogic.unk8C = &g_FieldingLogic.targets[i];
        if (g_d_GameSettings.GameModeSelected == 6 && g_Minigame._19BC != 0 &&
            i == (s8)g_Minigame._19C6 && fn_3_2CBE0(i)) {
            continue;
        }
        if (g_Minigame.players.battingHandedness[i] == 0) {
            fn_3_2EEC4(i);
        } else if (g_Minigame.GameMode_MiniGame == 6) {
            fn_3_2EEC4(i);
        } else {
            fn_3_2EA88(i);
        }
    }
}

// .text:0x0002F574 size:0x260 mapped:0x8066E608
// Advances a fielder's catch hop by one frame: decays the vertical speed, slides the fielder
// along its hop velocity unless that is blocked, and ends the hop when its frames run out.
void fn_3_2F574(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 type = f->unk1CC;
    VecXYZ out;

    f->unk204++;
    f->unk164 -= lbl_3_data_4884[type].unk4;
    if (f->unk1AE >= f->unk1B0 && f->unk164 < 0.0f) {
        f->unk164 = 0.0f;
    }
    f->unk15C += f->unk164;
    f->unk1AE--;
    if (0.0f != f->unk160 || 0.0f != f->unk168) {
        f->unk30 = f->unk160;
        f->unk34 = f->unk168;
        f->unk50 = dolsqrtf2(f->unk30 * f->unk30 + f->unk34 * f->unk34);
        if (fn_3_51798(fielderIdx, &out) != 0) {
            f->unk160 = 0.0f;
            f->unk168 = 0.0f;
            f->unk30 = 0.0f;
            f->unk34 = 0.0f;
            f->unk50 = 0.0f;
        } else {
            f->pos[0] += f->unk30;
            f->pos[2] += f->unk34;
        }
    }
    f->prevPos[0] = f->pos[0];
    f->prevPos[2] = f->pos[2];
    f->unk1F0 = 1;
    if (f->unk1AE <= 0) {
        f->unk203 = 0;
        f->unk15C = 0.0f;
        f->unk1A0 = 0;
    }
}

// .text:0x0002F7D4 size:0x150 mapped:0x8066E868
void fn_3_2F7D4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 type = f->unk1CC;
    s32 rosterID = idx;
    s32 k;
    f32 scale = 0.1f;
    s32 n;

    f->unk203 = 1;
    f->unk15C = 0.0f;
    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    f->unk164 = lbl_3_data_4884[type].unk0;
    f->unk160 = f->unk38 * scale * lbl_3_data_4884[type].unk8;
    k = lbl_3_data_4884[type].unkC;
    f->unk168 = f->unk3C * scale * lbl_3_data_4884[type].unk8;
    n = f->unk164 / lbl_3_data_4884[type].unk4;
    f->unk1B0 = n + 1;
    f->unk1AE = (n + n) + (k + 2);
    f->unk204 = 0;
    if (type != 0) {
        fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 6);
    }
}

// .text:0x0002F924 size:0x278 mapped:0x8066E9B8
// Steps a fielder's wall-contact sequence: glide to the contact point over the remaining
// frames, hold, sink back to the ground, then recover. Timers are in frames.
void fn_3_2F924(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    /* FAKEMATCH: view of the same fielder for fields the shared struct pads; a local is needed, the
     * cast repeated per access makes the compiler keep the address of 0x1B4 in a register. */
    f32 dx;
    f32 dz;
    f32 dy;
    f32 step;

    if (f->unk207 == 1) {
        dx = f->unk128 - f->pos[0];
        dz = f->unk130 - f->pos[2];
        dy = f->unk_0x12C - f->unk148;
        if (f->unk_0x1B4 > 1) {
            step = 1.0f / f->unk_0x1B4;
        } else {
            step = 1.0f;
        }
        dx *= step;
        dz *= step;
        dy *= step;
        f->unk30 = dx;
        f->unk34 = dz;
        f->pos[0] += f->unk30;
        f->pos[2] += f->unk34;
        f->unk148 += dy;
        f->unk_0x1B4--;
        if (f->unk_0x1B4 == 0) {
            f->unk207 = 2;
            f->unk_0x1B4 = lbl_3_data_49DC[8];
            if (g_d_GameSettings.minigamesEnabled) {
                if (g_Minigame.players.battingHandedness[f->unk20D] == 0) {
                    fn_3_6C854(g_Minigame.players.characterIndex[f->unk20D], 2);
                }
            } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                fn_3_6C854(g_GameLogic.teamFielding, 2);
            }
            fn_3_90220(f->unk_0x17A, 0xB);
        }
    } else if (f->unk207 == 2) {
        f->unk_0x1B4--;
        if (f->unk_0x1B4 == 0) {
            f->unk207 = 3;
            f->unk_0x1B4 = lbl_3_data_49DC[9];
        }
    } else if (f->unk207 == 3) {
        f->unk148 -= f->unk148 / f->unk_0x1B4;
        f->unk_0x1B4--;
        if (f->unk_0x1B4 == 0) {
            f->unk148 = 0.0f;
            f->unk207 = 4;
            f->unk_0x1B4 = lbl_3_data_49DC[10];
        }
    } else if (f->unk207 == 4) {
        f->unk_0x1B4--;
        if (f->unk_0x1B4 == 0) {
            f->unk207 = 0;
        }
    }
}

// .text:0x0002FB9C size:0x390 mapped:0x8066EC30
void fn_3_2FB9C(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 height = f->unk148;
    s32 moved = 0;
    s32 direction;
    f32 nextAngle;
    VecSrcDst ray;
    CollisionStruct hit;
    f32 x, z, length;
    f32 outerRadius, innerRadius;

    if (g_Ball.ballState == 1 || g_Ball.ballState == 2) {
        f->unk205 = 3;
        return;
    }
    if (g_FieldingLogic.unk14A & 0x100) {
        f->unk205 = 3;
        return;
    }
    if (g_FieldingLogic.unk148 & 8) {
        height += lbl_3_data_4930[25];
        direction = 1;
    } else if (g_FieldingLogic.unk148 & 4) {
        height -= lbl_3_data_4930[25];
        direction = 2;
    } else {
        goto alongWall;
    }
    if (height <= 0.0f) {
        f->unk205 = 3;
        return;
    }
    ray.dst.y = -(height + f->unkF4);
    ray.src.y = -(height + f->unkF4);
    ray.src.x = 5.0f * f->unk140 + f->pos[0];
    ray.src.z = 5.0f * f->unk144 + f->pos[2];
    ray.dst.x = f->pos[0] - 5.0f * f->unk140;
    ray.dst.z = f->pos[2] - 5.0f * f->unk144;
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) == BALL_COLLISION_TYPE_WALL) {
        f->unk148 = height;
        f->unk206 = direction;
        moved = 1;
        goto alongWall;
    } else {
        return;
    }
alongWall:
    if (g_FieldingLogic.unk148 & 2) {
        nextAngle = *((f32*)f->_pad1) - lbl_3_data_4930[26];
        direction = 3;
    } else if (g_FieldingLogic.unk148 & 1) {
        nextAngle = *((f32*)f->_pad1) + lbl_3_data_4930[26];
        direction = 4;
    } else {
        goto updateNormal;
    }
    getComponentsFromRad(nextAngle, &x, &z);
    innerRadius = f->unk70 - 5.0f;
    outerRadius = 5.0f + f->unk70;
    ray.src.x = x * innerRadius;
    ray.src.z = z * innerRadius;
    ray.dst.x = x * outerRadius;
    ray.dst.z = z * outerRadius;
    ray.dst.y = -(f->unk148 + f->unk_0xF8);
    ray.src.y = -(f->unk148 + f->unk_0xF8);
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) == BALL_COLLISION_TYPE_WALL) {
        f->pos[0] = hit.position.x;
        f->pos[2] = hit.position.z;
        if (direction) {
            f->unk206 = direction;
        }
        moved = 1;
    } else {
        moved = 0;
    }
updateNormal:
    if (moved) {
        length = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
        f->unk140 = hit.normal.x / length;
        f->unk144 = hit.normal.z / length;
    }
}

// .text:0x0002FF2C size:0x18C mapped:0x8066EFC0
void fn_3_2FF2C(s32 idx) {
    u8 state;
    Fielder* f = &g_Fielders[idx];

    if (f->unk1B2 < 0x7FFE) {
        f->unk1B2++;
    } else {
        f->unk1B2 = 0x7FFF;
    }
    state = f->unk205;
    if (state == 5 && f->unk1B2 < lbl_3_data_49DC[6]) {
        return;
    }
    if (state == 3 || state == 5) {
        if (state == 3) {
            f->unk150 = f->unk140 * lbl_3_data_4930[19];
            f->unk158 = f->unk144 * lbl_3_data_4930[19];
            f->unk154 = lbl_3_data_4930[21];
        } else {
            f->unk150 = f->unk140 * lbl_3_data_4930[20];
            f->unk158 = f->unk144 * lbl_3_data_4930[20];
            f->unk154 = lbl_3_data_4930[22];
        }
        f->unk205++;
    } else {
        f->unk150 *= lbl_3_data_4930[23];
        f->unk158 *= lbl_3_data_4930[23];
        f->unk154 += lbl_3_data_4930[24];
    }
    f->pos[0] += f->unk150;
    f->pos[2] += f->unk158;
    f->unk148 += f->unk154;
    if (f->unk148 <= 0.0f) {
        f->unk148 = 0.0f;
        f->unk205 = 0;
        f->unk1FC = 1;
    }
    f->unk30 = f->pos[0] - f->unkD4;
    f->unk34 = f->pos[2] - f->unkD8;
}

// .text:0x000300B8 size:0x15C mapped:0x8066F14C
void fn_3_300B8(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    u8 state;
    f32 dx;
    f32 dz;

    f->unk206 = 0;
    state = f->unk205;
    if (state == 1) {
        dx = (f->unk128 - f->pos[0]) / f->unk1B2;
        dz = (f->unk130 - f->pos[2]) / f->unk1B2;
        f->pos[0] += dx;
        f->pos[2] += dz;
        f->unk154 -= lbl_3_data_4930[18];
        f->unk148 += f->unk154;
        if (f->unk148 < 0.0f) {
            f->unk148 = 0.0f;
        }
        f->unk1B2--;
        if (f->unk1B2 <= 0) {
            f->unk205 = 2;
        }
    } else if (state == 2) {
        fn_3_2FB9C(idx);
        f->unk1B2 = 0;
    } else if (state >= 3) {
        fn_3_2FF2C(idx);
        return;
    }
    f->unk30 = f->pos[0] - f->unkD4;
    f->unk34 = f->pos[2] - f->unkD8;
}

// .text:0x00030214 size:0x350 mapped:0x8066F2A8
// Casts a ray ahead of a moving fielder at wall height; on hitting a wall, starts its wall
// jump: frames to reach the wall, the take-off point just off the wall and the wall normal.
s32 fn_3_30214(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    VecSrcDst ray;
    CollisionStruct hit;
    f32 dx;
    f32 dz;
    f32 len;

    if ((0.0f == f->unk38 && 0.0f == f->unk3C) || f->unk19A < 0) {
        return 0;
    }
    /* FAKEMATCH: statement order found by permutation; it decides which float registers hold
     * pos[0] and the ray height. */
    ray.dst.y = -0.5f;
    ray.src.x = f->pos[0];
    ray.src.y = -0.5f;
    ray.src.z = f->pos[2];
    ray.dst.x = f->unk38 * lbl_3_data_4930[15] + f->pos[0];
    ray.dst.z = f->unk3C * lbl_3_data_4930[15] + f->pos[2];
    if ((checkCollision(&ray, &hit, 0, 0) & 0x7F) != BALL_COLLISION_TYPE_WALL) {
        return 0;
    }
    f->unk205 = 1;
    dz = ray.dst.z - f->pos[2];
    dx = ray.dst.x - f->pos[0];
    f->unk1B2 = (s32)(dolsqrtf2(dx * dx + dz * dz) / lbl_3_data_4930[16]) + 1;
    f->unk128 = hit.normal.x * lbl_3_data_4930[27] + hit.position.x;
    f->unk130 = hit.normal.z * lbl_3_data_4930[27] + hit.position.z;
    f->unk154 = lbl_3_data_4930[17];
    f->unk148 = 0.0f;
    len = dolsqrtf2(hit.normal.x * hit.normal.x + hit.normal.z * hit.normal.z);
    f->unk140 = hit.normal.x / len;
    f->unk144 = hit.normal.z / len;
    f->unk50 = 0.0f;
    return 1;
}

// .text:0x00030564 size:0xB8 mapped:0x8066F5F8
BOOL fn_3_30564(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk25E == 3) {
        f->unk150 *= lbl_3_data_4930[14];
        f->unk158 *= lbl_3_data_4930[14];
        f->pos[0] += f->unk150;
        f->pos[2] += f->unk158;
        f->prevPos[0] = f->pos[0];
        f->prevPos[2] = f->pos[2];
        f->unk1F0 = 1;
    } else if (f->unk25E == 4) {
        f->unk50 = 0.0f;
        f->unk25F--;
        if (f->unk25F == 0) {
            f->unk25E = 0;
        }
    }
    return TRUE;
}

// .text:0x0003061C size:0x29C mapped:0x8066F6B0
// Between-innings walk: places each fielder at the dugout spot once, then moves it at 0.25
// per frame toward its per-fielder mark after a random delay of up to 30 frames.
void fn_3_3061C(void) {
    s32 i;
    Fielder* f;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 stepX;
    f32 stepZ;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (f->unk1F1 == 0) {
            f->unk1F1 = 1;
            f->pos[0] = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam ^ 1].x;
            f->pos[1] = 0.0f;
            f->pos[2] = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam ^ 1].z;
            f->prevPos[0] = lbl_3_data_450C[i].x;
            f->prevPos[2] = lbl_3_data_450C[i].z;
            f->unk_0x1A6 = RandomInt_Game(30);
        }
        dx = f->prevPos[0] - f->pos[0];
        dz = f->prevPos[2] - f->pos[2];
        dist = dolsqrtf2(dx * dx + dz * dz);
        if (dist < 0.3f || f->unk_0x1A6 > g_GameLogic.FrameCountOfCurrentPitch) {
            f->unk30 = 0.0f;
            f->unk34 = 0.0f;
            f->unk50 = 0.0f;
        } else {
            stepX = 0.25f * (dx / dist) - 0.01f;
            stepZ = 0.25f * (dz / dist) - 0.01f;
            f->unk30 = stepX;
            f->pos[0] += f->unk30;
            f->unk34 = stepZ;
            f->pos[2] += f->unk34;
            f->unk50 = 0.25f;
        }
    }
    fn_3_313B0();
    g_FieldingLogic.unk118 = 0;
    g_Ball.framesSinceHit = 100;
}

// .text:0x000308B8 size:0x1A0 mapped:0x8066F94C
void fn_3_308B8(s32 fielderIdx, f32 x, f32 z) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 dx;
    f32 dz;

    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
        return;
    }
    f->unk64 = atan2(dz, dx);
    f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    f->unk1D9 = 1;
}

// .text:0x00030A58 size:0x31C mapped:0x8066FAEC

void fn_3_30A58(void) {
    Fielder* f;
    s32 i;
    f32 x;
    f32 z;

    for (i = 2, f = &g_Fielders[2]; i < 9; i++, f++) {
        fn_3_58F58(i, &x, &z);
        if (dolsqrtf2((f->pos[0] - x) * (f->pos[0] - x) + (f->pos[2] - z) * (f->pos[2] - z)) < 0.1f) {
            x = f->pos[0];
            z = f->pos[2];
        }
        aimFielderAt(f, x, z);
    }
}

// .text:0x00030D74 size:0x63C mapped:0x8066FE08
void fn_3_30D74(void) {
    s32 i;
    Fielder* f;
    Fielder* g;
    s32 j;
    f32 z;
    f32 x;
    s32 moving;
    s16 t;

    if (lbl_3_common_bss_34C90.field_0x1D5 != 0) {
        return;
    }
    g = &g_Fielders[2];
    for (i = 2, f = g; i < 9; i++, f++) {
        fn_3_58F58(i, &x, &z);
        if (dolsqrtf2((f->pos[0] - x) * (f->pos[0] - x) + (f->pos[2] - z) * (f->pos[2] - z)) < 0.1f) {
            x = f->pos[0];
            z = f->pos[2];
        }
        aimFielderAt(f, x, z);
    }
    for (j = 2; j < 9; j++, g++) {
        moving = 0;
        if (g->unk68 > 0.2f) {
            moving = 1;
        } else if (g->unk50 >= 0.1f && g->unk68 > 0.05f) {
            moving = 1;
        }
        if (moving) {
            t = g_Pitcher.pitchTotalTimeCounter;
            if (t <= 0) {
                g->unk50 = 0.1f;
            } else if (g_Batter.buntStatus >= 1 && g_Batter.buntStatus <= 3 && (j == 2 || j == 4)) {
                g->unk50 += g->unk5C;
                if (g->unk50 > g->unk58) {
                    g->unk50 = g->unk58;
                }
            } else if (((j == 3 && g_Batter.batterHand == 0) || (j == 5 && g_Batter.batterHand != 0)) &&
                       g_Runners[1].runnerOnFieldOrOutOrScored != 0 && g_Runners[1].furthestBaseForcedToGoToOnWalk != 0) {
                g->unk50 += g->unk5C;
                if (g->unk50 > g->unk58) {
                    g->unk50 = g->unk58;
                }
            } else if (t < 60) {
                g->unk17E = 60 - t;
                g->unk50 = g->unk68 / g->unk17E;
            } else {
                g->unk17E = 0;
                g->unk50 = 0.0f;
            }
            g->unk68 -= g->unk50;
            if (g->unk50 <= 0.0f) {
                g->unk50 = 0.0f;
                g->unk17E = -1;
            } else if (g->unk68 < 0.0f) {
                g->unk30 = g->prevPos[0] - g->pos[0];
                g->unk34 = g->prevPos[2] - g->pos[2];
                g->pos[0] = g->prevPos[0];
                g->pos[2] = g->prevPos[2];
                g->unk68 = 0.0f;
                g->unk17E = 0;
            } else {
                g->unk30 = g->unk50 * (f32)cos(g->unk64);
                g->unk34 = g->unk50 * (f32)sin(g->unk64);
                g->pos[0] += g->unk30;
                g->pos[2] += g->unk34;
                g->unk17E = g->unk68 / g->unk50;
            }
            g->unk1E3 = 0;
        } else {
            g->unk30 = g->prevPos[0] - g->pos[0];
            g->unk34 = g->prevPos[2] - g->pos[2];
            g->pos[0] = g->prevPos[0];
            g->pos[2] = g->prevPos[2];
            g->unk68 = 0.0f;
            g->unk50 = 0.0f;
            g->unk1E3 = 1;
            g->unk17E = -1;
        }
    }
    g_Fielders[0].pos[0] = g_Pitcher.pitcher.x;
    g_Fielders[0].pos[2] = g_Pitcher.pitcher.z;
}

// .text:0x000313B0 size:0x1E4 mapped:0x80670444
void fn_3_313B0(void) {
    s32 i;
    u8 mg;
    s32 k;

    for (i = 0; i < 9; i++) {
        mg = g_d_GameSettings.minigamesEnabled;
        if (mg) {
            for (k = 0; k < 4; k++) {
                if (g_Minigame.minigameFielderIndex[k] == i) {
                    break;
                }
            }
            if (k >= 4) {
                continue;
            }
        }
        if (g_Fielders[i].unk50 > 0.0f) {
            if (lbl_3_common_bss_34C90.field_0x1D5 == 0) {
                g_Fielders[i].unk48 = atan2(g_Fielders[i].unk34, g_Fielders[i].unk30);
            }
        } else if (g_Pitcher.pitchTotalTimeCounter <= 0 && g_Runners[1].runnerOnFieldOrOutOrScored == 1 && i == 2 &&
                   mg == 0) {
            g_Fielders[i].unk48 = -3.1415927f;
        } else {
            g_Fielders[i].unk48 = atan2(-g_Fielders[i].pos[2], -g_Fielders[i].pos[0]);
        }
        if (g_Fielders[i].unk30 != 0.0f || g_Fielders[i].unk34 != 0.0f) {
            g_Fielders[i].unk64 = atan2(g_Fielders[i].unk34, g_Fielders[i].unk30);
            g_Fielders[i].unk19A = radToShortAngle(g_Fielders[i].unk64);
        } else {
            g_Fielders[i].unk64 = 0.0f;
            g_Fielders[i].unk19A = -1;
        }
        if (g_d_GameSettings.minigamesEnabled) {
            g_Minigame.minigameRelatedIndex = i;
            fn_3_544B8();
        }
    }
    if (g_d_GameSettings.minigamesEnabled) {
        fn_3_53F48();
    } else {
        fn_3_544B8();
    }
}

// .text:0x00031594 size:0xE4 mapped:0x80670628
void fn_3_31594(void) {
    InputStruct* inputs;
    s32 i;

    inputs = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = lbl_3_bss_170[i - 1];
    }
    if (ACTIVE_TUTORIAL) {
        inputs = &g_Practice.inputs[g_GameLogic.teamFielding];
    }
    g_FieldingLogic.unk148 = inputs->buttonInput;
    g_FieldingLogic.unk14A = inputs->newButtonInput;
    g_FieldingLogic.unk14C = inputs->_08;
    for (i = 0; i < 9; i++) {
        fn_3_55EEC(i);
    }
    fn_3_30D74();
    fn_3_313B0();
}

// .text:0x00031678 size:0x3C4 mapped:0x8067070C
static inline void coverBase(s32 idx, s32 base) {
    g_Fielders[idx].unk18C = base;
    readyFielderIfValid(idx, 1);
    g_FieldingLogic.unkD0[base] = idx;
}

// Puts the infield on its bases (pitcher home, 1B, 3B, and whichever middle infielder stands
// nearer second), parks the other one and the catcher, and sends the outfielders to back up.
void fn_3_31678(void) {
    s32 i;

    coverBase(0, 0);
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
        readyFielderIfValid(1, 0x12);
    } else {
        readyFielderIfValid(1, 0xF);
    }
    coverBase(2, 1);
    coverBase(4, 3);
    if ((f32)__abs(g_Fielders[3].unk182 - 0x400) < (f32)__abs(g_Fielders[5].unk182 - 0x400)) {
        coverBase(3, 2);
        readyFielderIfValid(5, 0);
    } else {
        coverBase(5, 2);
        readyFielderIfValid(3, 0);
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk18C >= 0 && g_Fielders[i].unk18C <= 3) {
            g_Fielders[i].unk1D7 = 1;
        }
    }
    fn_3_49F40(6, 5);
    fn_3_49F40(7, 1);
    fn_3_49F40(8, 4);
}

// .text:0x00031A3C size:0x214 mapped:0x80670AD0
void fn_3_31A3C(void) {
    s32 i;
    s32 a;

    for (i = 0; i < 9; i++) {
        if (i == 1) {
            g_Fielders[i].unk182 = 0x400;
        } else if (g_Fielders[i].pos[0] == 0.0f) {
            g_Fielders[i].unk182 = 0x400;
        } else {
            a = 2048.0f * (f32)atan2(g_Fielders[i].pos[2], g_Fielders[i].pos[0]) / 3.1415927f;
            if (a < 0) {
                a += 0x800;
            }
            g_Fielders[i].unk182 = a;
        }
        g_Fielders[i].unk70 = dolsqrtf2(g_Fielders[i].pos[0] * g_Fielders[i].pos[0] +
                                        g_Fielders[i].pos[2] * g_Fielders[i].pos[2]);
    }
    fn_3_31678();
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    g_Ball.ballState = 3;
    g_Ball.AtBat_ContactResult = 2;
    g_Ball.fielderAboutToGetBall_hasBall = -1;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
}

// .text:0x00031C50 size:0x440 mapped:0x80670CE4
// Base coverage for a pickoff / steal play: on a steal (pickOffLoc 5) the pitcher backs up
// behind home and the catcher takes home in action 0xA; otherwise the catcher covers home
// normally. The rest of the infield and the outfield are placed as in fn_3_31678.
void fn_3_31C50(void) {
    s32 i;

    if (g_Pitcher.pickOffLoc == 5) {
        g_Fielders[0].unk18C = 5;
        g_FieldingLogic.unkD0[4] = 0;
        readyFielderIfValid(0, 0xE);
        g_Fielders[1].unk18C = 0;
        readyFielderIfValid(1, 0xA);
        g_FieldingLogic.unkD0[0] = 1;
    } else {
        readyFielderIfValid(0, 0xA);
        coverBase(1, 0);
    }
    coverBase(2, 1);
    coverBase(4, 3);
    if ((f32)__abs(g_Fielders[3].unk182 - 0x400) < (f32)__abs(g_Fielders[5].unk182 - 0x400)) {
        coverBase(3, 2);
        readyFielderIfValid(5, 0);
    } else {
        coverBase(5, 2);
        readyFielderIfValid(3, 0);
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk18C >= 0 && g_Fielders[i].unk18C <= 3) {
            g_Fielders[i].unk1D7 = 1;
        }
    }
    fn_3_49F40(6, 5);
    fn_3_49F40(7, 1);
    fn_3_49F40(8, 4);
}

// .text:0x00032090 size:0x314 mapped:0x80671124
// Sets up a pickoff / steal play: refreshes each fielder's angle and distance from home, stops
// the ball, and gives it to the catcher (pickOffLoc 5) or the pitcher, who throws to that base.
void fn_3_32090(void) {
    s32 i;
    s32 a;
    BOOL quick;

    for (i = 0; i < 9; i++) {
        if (i == 1) {
            g_Fielders[i].unk182 = 0x400;
        } else if (g_Fielders[i].pos[0] == 0.0f) {
            g_Fielders[i].unk182 = 0x400;
        } else {
            a = 2048.0f * (f32)atan2(g_Fielders[i].pos[2], g_Fielders[i].pos[0]) / 3.1415927f;
            if (a < 0) {
                a += 0x800;
            }
            g_Fielders[i].unk182 = a;
        }
        g_Fielders[i].unk70 = dolsqrtf2(g_Fielders[i].pos[0] * g_Fielders[i].pos[0] +
                                        g_Fielders[i].pos[2] * g_Fielders[i].pos[2]);
    }
    fn_3_31C50();
    g_Ball.physicsSubstruct.velocity.x = 0.0f;
    g_Ball.physicsSubstruct.velocity.y = 0.0f;
    g_Ball.physicsSubstruct.velocity.z = 0.0f;
    g_Ball.physicsSubstruct.acceleration.x = 0.0f;
    g_Ball.physicsSubstruct.acceleration.y = 0.0f;
    g_Ball.physicsSubstruct.acceleration.z = 0.0f;
    g_Ball.ballState = 1;
    g_Ball.AtBat_ContactResult = 2;
    g_Ball.fielderAboutToGetBall_hasBall = 0;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
    if (g_FieldingLogic._107 == 1 || g_FieldingLogic._107 == 2) {
        g_Ball.numberOfThrowsDuringPlay = 1;
    }
    if (g_Pitcher.pickOffLoc == 5) {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[1].pos[0];
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[1].pos[1];
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[1].pos[2];
        g_Ball.fielderWBallIndex = 1;
    } else {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[0].pos[0];
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[0].pos[1];
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[0].pos[2];
        g_Ball.fielderWBallIndex = 0;
        if (g_Pitcher.pickOffLoc >= 1 && g_Pitcher.pickOffLoc <= 3) {
            g_FieldingLogic.unkC4 = g_Pitcher.pickOffLoc;
        }
        quick = checkFieldingStat(g_GameLogic.teamFielding, g_Fielders[0].unk178, FIELDING_ABILITY_QUICK_THROW);
        g_Fielders[0].unk215 = lbl_3_data_4900[quick].unk2;
    }
}

// .text:0x000323A4 size:0x450 mapped:0x80671438
// Fielder assignment for a bunt: the catcher (or the pitcher, when a runner is nearly home and
// the catcher's catch point is not within 5 units of the plate) chases, and a corner or middle
// infielder on the ball's side is second, chosen by who reaches the ball's path first.
void fn_3_323A4(void) {
    s16 middle;
    s16 corner;

    if (g_Fielders[1].unk_0x1DA == 0) {
        if (g_Runners[3].runnerOnFieldOrOutOrScored == 1 && g_Runners[3].runningDirectionCode == 1 &&
            g_Runners[3].fractionalBasesRan >= 3.25f && g_Fielders[1].unk186 > 0) {
            if (dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.x * g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.x +
                          g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.z * g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.z) < 5.0f) {
                g_FieldingLogic.unkB0 = 1;
                g_FieldingLogic.unkB2 = 0;
            } else {
                g_FieldingLogic.unkB0 = 0;
            }
        } else {
            g_FieldingLogic.unkB0 = 1;
            g_FieldingLogic.unkB2 = 0;
        }
    } else {
        g_FieldingLogic.unkB0 = 0;
    }
    /* FAKEMATCH: do { } while (0) with breaks gives each side one shared default store. */
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        do {
            middle = g_Fielders[3].unk186;
            corner = g_Fielders[2].unk186;
            if (middle - 15 < corner) {
                if (g_Fielders[0].unk186 - middle < 120) {
                    g_FieldingLogic.unkB2 = 3;
                    break;
                }
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[corner].pos.z < lbl_3_data_4444[1].z) {
                if (g_Fielders[0].unk186 - corner < 80) {
                    g_FieldingLogic.unkB2 = 2;
                    break;
                }
            } else if (g_Fielders[0].unk186 - middle < 120) {
                g_FieldingLogic.unkB2 = 3;
                break;
            }
            g_FieldingLogic.unkB2 = 2;
        } while (0);
    } else {
        do {
            middle = g_Fielders[5].unk186;
            corner = g_Fielders[4].unk186;
            if (middle - 15 < corner) {
                if (g_Fielders[0].unk186 - middle < 120) {
                    g_FieldingLogic.unkB2 = 5;
                    break;
                }
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[corner].pos.z < lbl_3_data_4444[1].z) {
                if (!(g_Runners[2].runnerOnFieldOrOutOrScored == 1 && corner > 0) &&
                    g_Fielders[0].unk186 - corner < 80) {
                    g_FieldingLogic.unkB2 = 4;
                    break;
                }
            } else if (g_Fielders[0].unk186 - middle < 120) {
                g_FieldingLogic.unkB2 = 5;
                break;
            }
            g_FieldingLogic.unkB2 = 4;
        } while (0);
    }
    readyFielderIfValid(g_FieldingLogic.unkB0, 0x15);
    if (g_FieldingLogic.unkB2 >= 0) {
        readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
    }
}

// .text:0x000327F4 size:0x1C mapped:0x80671888
BOOL fn_3_327F4(void) {
    return g_Ball.hitClassification2 == 1;
}

// .text:0x00032810 size:0x194 mapped:0x806718A4
void fn_3_32810(void) {
    setFielderReadyAction(0, 0x15);
    g_FieldingLogic.unkB0 = 0;
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        g_FieldingLogic.unkB2 = 3;
    } else {
        g_FieldingLogic.unkB2 = 5;
    }
    setFielderReadyAction(3, 0x16);
    setFielderReadyAction(5, 0x16);
    g_FieldingLogic.unk13A = 1;
    setFielderReadyAction(7, 0x17);
    g_FieldingLogic.unkB4 = 7;
    g_FieldingLogic.unk139 = 1;
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x000329A4 size:0x6E4 mapped:0x80671A38
// Fielder assignment for a ball hit on the ground: picks the chaser (action 0x15) from the
// ball's horizontal angle (mirrored for a ball hit backwards) and landing depth, and puts the
// neighbouring infielders or the outfielder behind him in action 0x10.
void fn_3_329A4(void) {
    s16 vertical = g_Ball.Hit_VerticalAngle;
    s16 angle = g_Ball.Hit_HorizontalAngle;

    if (vertical >= 0x400 && vertical <= 0xC00) {
        angle += 0x800;
        if (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    if (angle >= 0xE00) {
        g_FieldingLogic.unkB0 = 1;
        readyFielderIfValid(2, 0x10);
    } else if (angle >= 0xA00) {
        g_FieldingLogic.unkB0 = 1;
    } else if (angle >= 0x800) {
        g_FieldingLogic.unkB0 = 1;
        readyFielderIfValid(4, 0x10);
    } else if (angle >= 0x400) {
        if (vertical < 0x40) {
            g_FieldingLogic.unkB0 = 4;
            readyFielderIfValid(6, 0x10);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
            g_FieldingLogic.unkB0 = 1;
            readyFielderIfValid(4, 0x10);
            readyFielderIfValid(6, 0x10);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
            g_FieldingLogic.unkB0 = 4;
            readyFielderIfValid(5, 0x10);
            readyFielderIfValid(6, 0x10);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 40.0f) {
            g_FieldingLogic.unkB0 = 5;
            readyFielderIfValid(4, 0x10);
            readyFielderIfValid(6, 0x10);
        } else {
            g_FieldingLogic.unkB0 = 6;
            readyFielderIfValid(5, 0x10);
        }
    } else if (vertical < 0x40) {
        g_FieldingLogic.unkB0 = 2;
        readyFielderIfValid(8, 0x10);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
        g_FieldingLogic.unkB0 = 1;
        readyFielderIfValid(2, 0x10);
        readyFielderIfValid(8, 0x10);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
        g_FieldingLogic.unkB0 = 2;
        readyFielderIfValid(3, 0x10);
        readyFielderIfValid(8, 0x10);
    } else {
        if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 40.0f) {
            g_FieldingLogic.unkB0 = 3;
            readyFielderIfValid(2, 0x10);
            readyFielderIfValid(8, 0x10);
        }
        /* As in the target: this is not an `else` (the mirrored branch above has one), so on this
         * side the right fielder always ends up as the chaser for a ball landing past 20. */
        g_FieldingLogic.unkB0 = 8;
        readyFielderIfValid(3, 0x10);
    }
    readyFielderIfValid(g_FieldingLogic.unkB0, 0x15);
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x00033088 size:0x3D0 mapped:0x8067211C
// Chooses the second chaser for a ball hit to the outfield: the centre fielder (7) or the
// corner outfielder on the ball's side, whichever can reach the ball's path and gets there
// first; with neither able to, the one closer in angle (the corner needs a 0x60 margin).
void fn_3_33088(void) {
    /* FAKEMATCH: base pointer local, gives the target's saved register for fielders[7]. */
    Fielder* fielders = g_Fielders;
    s32 angle = fn_3_9FB8C(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    s32 corner = 6;
    Fielder* c;
    s32 centerGap;

    if (angle < g_Fielders[7].unk182) {
        corner = 8;
    }
    c = &g_Fielders[corner];
    if (fielders[7].unk1DD == 1 && c->unk1DD == 1) {
        if (fielders[7].unk1DB == 0 && c->unk1DB == 0 && fielders[7].unk186 == c->unk186) {
            if (dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[fielders[7].unk186].pos.x - fielders[7].pos[0]) *
                              (g_Ball.physicsSubstruct.futureCoordsAndDist[fielders[7].unk186].pos.x - fielders[7].pos[0]) +
                          (g_Ball.physicsSubstruct.futureCoordsAndDist[fielders[7].unk186].pos.z - fielders[7].pos[2]) *
                              (g_Ball.physicsSubstruct.futureCoordsAndDist[fielders[7].unk186].pos.z - fielders[7].pos[2])) <
                dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[c->unk186].pos.x - c->pos[0]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[c->unk186].pos.x - c->pos[0]) +
                          (g_Ball.physicsSubstruct.futureCoordsAndDist[c->unk186].pos.z - c->pos[2]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[c->unk186].pos.z - c->pos[2]))) {
                g_FieldingLogic.unkB2 = 7;
            } else {
                g_FieldingLogic.unkB2 = corner;
            }
        } else if (fielders[7].unk186 <= c->unk186) {
            g_FieldingLogic.unkB2 = 7;
        } else {
            g_FieldingLogic.unkB2 = corner;
        }
    } else if (fielders[7].unk1DD == 1) {
        g_FieldingLogic.unkB2 = 7;
    } else if (c->unk1DD == 1) {
        g_FieldingLogic.unkB2 = corner;
    } else {
        /* FAKEMATCH: first gap through the inline, second written out (temporary registers). */
        centerGap = angleGap(angle, fielders[7].unk182);
        if (centerGap < __abs(angle - c->unk182) + 0x60) {
            g_FieldingLogic.unkB2 = 7;
        } else {
            g_FieldingLogic.unkB2 = corner;
        }
    }
}

// .text:0x00033458 size:0x94 mapped:0x806724EC
void fn_3_33458(void) {
    Fielder* f;
    s32 idx;

    fn_3_334EC(1);
    fn_3_33088();
    idx = g_FieldingLogic.unkB2;
    f = &g_Fielders[idx];
    if (idx != -1) {
        f->unk1D3 = 0x16;
        if (lbl_3_data_3C40.unkB0 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unkB0;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x000334EC size:0x8B0 mapped:0x80672580
// Picks the fielder who goes for a ball in play (unkB0, action 0x15) and his backup (unkB2,
// action 0x16): the bunt routine, the infielder nearest the landing spot of a pop-up, the
// pitcher up the middle on a weak hit, or the infielder whose sector the hit angle falls in.
// With skipBackup set only the first pick is readied.
void fn_3_334EC(s32 skipBackup) {
    s32 i;
    s32 nearest;
    f32 best;
    f32 dist;
    f32 pitcherPenalty = 3.0f;
    s32 margin;
    s16 angle;
    s16 left;
    s16 right;
    s32 gap;
    s16 backup;

    if (g_Ball.hitClassification2 == 1) {
        fn_3_323A4();
    } else if (g_Ball.maxYOfHit >= 5.0f && skipBackup == 0) {
        dist = dolsqrtf2((g_Fielders[0].pos[0] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) *
                             (g_Fielders[0].pos[0] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) +
                         (g_Fielders[0].pos[2] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z) *
                             (g_Fielders[0].pos[2] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z));
        best = dist + pitcherPenalty;
        nearest = 0;
        for (i = 1; i < 6; i++) {
            dist = dolsqrtf2((g_Fielders[i].pos[0] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) *
                                 (g_Fielders[i].pos[0] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) +
                             (g_Fielders[i].pos[2] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z) *
                                 (g_Fielders[i].pos[2] - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z));
            if (i == 3 || i == 5) {
                dist -= 3.0f;
            }
            if (dist < best) {
                best = dist;
                nearest = i;
            }
        }
        g_FieldingLogic.unkB0 = nearest;
        readyFielderIfValid(nearest, 0x15);
        if (g_FieldingLogic.unkB0 == 3 || g_FieldingLogic.unkB0 == 5) {
            if (g_Ball.landingSpotAngle >= 0x3B8 && g_Ball.landingSpotAngle <= 0x448) {
                if (g_FieldingLogic.unkB0 == 3) {
                    g_FieldingLogic.unkB2 = 5;
                } else {
                    g_FieldingLogic.unkB2 = 3;
                }
                g_FieldingLogic.unk13A = 1;
            }
        }
    } else {
        margin = 0x8C - g_Ball.Hit_HorizontalPower;
        if (margin < 0) {
            margin = 0;
        }
        if (margin > 0x40) {
            margin = 0x40;
        }
        angle = g_Ball.Hit_HorizontalAngle;
        if (angle >= 0x3A8 - margin && angle < margin + 0x458 && skipBackup == 0) {
            g_FieldingLogic.unkB0 = 0;
            left = g_Fielders[3].unk182;
            right = g_Fielders[5].unk182;
            gap = right - left;
            if (angle < left + gap / 2) {
                g_FieldingLogic.unkB2 = 3;
            } else {
                g_FieldingLogic.unkB2 = 5;
            }
            if (g_Ball.landingSpotAngle >= 0x3B8 && g_Ball.landingSpotAngle <= 0x448) {
                g_FieldingLogic.unk13A = 1;
                if (g_FieldingLogic.unkB2 == 3) {
                    readyFielderIfValid(5, 0x16);
                } else {
                    readyFielderIfValid(3, 0x16);
                }
            }
        } else {
            left = g_Fielders[2].unk182;
            right = g_Fielders[3].unk182;
            if (angle < left + (right - left) / 7) {
                g_FieldingLogic.unkB0 = 2;
            } else if (angle < left + (right - left) * 2 / 5) {
                g_FieldingLogic.unkB0 = 2;
                g_FieldingLogic.unkB2 = 3;
                readyFielderIfValid(3, 0x16);
            } else {
                left = g_Fielders[5].unk182;
                if (angle < right + (left - right) / 2) {
                    g_FieldingLogic.unkB0 = 3;
                } else {
                    right = g_Fielders[4].unk182;
                    gap = right - left;
                    if (angle < left + gap * 3 / 5) {
                        g_FieldingLogic.unkB0 = 5;
                    } else if (angle < right - gap / 5) {
                        g_FieldingLogic.unkB0 = 4;
                        g_FieldingLogic.unkB2 = 5;
                        readyFielderIfValid(5, 0x16);
                    } else {
                        g_FieldingLogic.unkB0 = 4;
                    }
                }
            }
        }
    }
    readyFielderIfValid(g_FieldingLogic.unkB0, 0x15);
    if (skipBackup == 0) {
        backup = g_FieldingLogic.unkB2;
        if (backup < 0) {
            fn_3_33088();
            readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
        } else {
            fn_3_33088();
            g_FieldingLogic.unkB4 = g_FieldingLogic.unkB2;
            g_FieldingLogic.unkB2 = backup;
            readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
            readyFielderIfValid(g_FieldingLogic.unkB4, 0x17);
            g_FieldingLogic.unk139 = 1;
        }
        fn_3_4C9C8();
        fn_3_47778();
        fn_3_4A124();
    }
}

// .text:0x00033D9C size:0x34 mapped:0x80672E30

void fn_3_33D9C(void) {
    fn_3_49F40(6,7);
    fn_3_49F40(8,6);
}

// .text:0x00033DD0 size:0x418 mapped:0x80672E64
// Picks the outfielder who chases a ball hit past the infield and, when the two candidates are
// about equally placed, a second one to back him up. Outside the corner outfielders' angles the
// corner goes alone; otherwise centre (7) and the corner on the ball's side are ranked by how
// they can field it (0 = under the landing spot, 1 to 3 = on the path, 10 = neither).
void fn_3_33DD0(s32* chaser, s32* backup) {
    /* FAKEMATCH: base pointer local, as in fn_3_33088. */
    Fielder* fielders = g_Fielders;
    s32 corner = 6;
    s32 angle;
    Fielder* c;
    s32 centerRank;
    s32 cornerRank;
    s32 close;
    f32 gap;

    *backup = -1;
    angle = fn_3_9FB8C(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                       g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    if (angle > g_Fielders[6].unk182) {
        *chaser = 6;
        return;
    }
    if (angle < g_Fielders[8].unk182) {
        *chaser = 8;
        return;
    }
    if (angle < g_Fielders[7].unk182) {
        corner = 8;
    }
    c = &g_Fielders[corner];
    cornerRank = 10;
    centerRank = 10;
    if (fielders[7].unk1DB == 0) {
        centerRank = 0;
    } else if (fielders[7].unk1DD == 1) {
        centerRank = 1;
    } else if (fielders[7].unk1DD == 2) {
        centerRank = 2;
    } else if (fielders[7].unk1DD == 3) {
        centerRank = 3;
    }
    if (c->unk1DB == 0) {
        cornerRank = 0;
    } else if (c->unk1DD == 1) {
        cornerRank = 1;
    } else if (c->unk1DD == 2) {
        cornerRank = 2;
    } else if (c->unk1DD == 3) {
        cornerRank = 3;
    }
    close = 0;
    if (g_Ball.wallAndBallIntersectionDistFromHome > 40.0f) {
        gap = fielders[7].unk80 - c->unk80;
        if (gap < 0.0f) {
            gap = -gap;
        }
        if (gap < 10.0f) {
            close = 1;
        }
    }
    if ((centerRank == cornerRank && centerRank < 10) || close) {
        if (centerRank == 0) {
            if (fielders[7].unk80 <= c->unk80) {
                *chaser = 7;
                if (c->unk80 - fielders[7].unk80 < 10.0f) {
                    *backup = corner;
                }
            } else {
                *chaser = corner;
                if (fielders[7].unk80 - c->unk80 < 10.0f) {
                    *backup = 7;
                }
            }
            return;
        }
        if (centerRank == 1) {
            if (fielders[7].unk186 <= c->unk186) {
                *chaser = 7;
                if (c->unk186 - fielders[7].unk186 < 45) {
                    *backup = corner;
                }
            } else {
                *chaser = corner;
                if (fielders[7].unk186 - c->unk186 < 45) {
                    *backup = 7;
                }
            }
            return;
        }
    } else if (centerRank < cornerRank) {
        if (centerRank == 0) {
            *chaser = 7;
            if (cornerRank == 1 && c->unk186 - fielders[7].unk186 < 30) {
                *backup = corner;
            }
            return;
        }
        if (centerRank == 1) {
            *chaser = 7;
            return;
        }
        if (cornerRank == 10) {
            *chaser = 7;
            return;
        }
    } else if (cornerRank < centerRank) {
        if (cornerRank == 0) {
            *chaser = corner;
            if (centerRank == 1 && fielders[7].unk186 - c->unk186 < 30) {
                *backup = 7;
            }
            return;
        }
        if (cornerRank == 1) {
            *chaser = corner;
            return;
        }
        if (centerRank == 10) {
            *chaser = corner;
            return;
        }
    }
    if (g_Ball.landingSpotZoneAwayFromHome >= 3) {
        gap = fielders[7].unk80 - c->unk80;
        if (gap < 0.0f) {
            *chaser = 7;
            if (gap > -10.0f) {
                *backup = corner;
            }
        } else {
            *chaser = corner;
            if (gap < 10.0f) {
                *backup = 7;
            }
        }
    /* FAKEMATCH: inline gap against written-out gap, as in fn_3_33088. */
    } else if (angleGap(angle, fielders[7].unk182) < __abs(angle - c->unk182) + 0x40) {
        *chaser = 7;
        *backup = corner;
    } else {
        *chaser = corner;
        *backup = 7;
    }
}

// .text:0x000341E8 size:0x268 mapped:0x8067327C
// Picks the fielder(s) that chase the ball and readies them; with no second chaser, sends the
// outfielder on the ball's side (by landing angle) to back up the play.
void fn_3_341E8(void) {
    s32 chaser;
    s32 backup;
    s32 angle;

    fn_3_33DD0(&chaser, &backup);
    g_FieldingLogic.unkB0 = chaser;
    g_FieldingLogic.unkB2 = backup;
    readyFielderIfValid(g_FieldingLogic.unkB0, 0x16);
    readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
    if (g_FieldingLogic.unkB2 >= 0) {
        g_FieldingLogic.unk139 = 1;
    } else {
        angle = fn_3_9FB8C(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        if (g_FieldingLogic.unkB0 == 7) {
            if (angle < 0x400) {
                readyFielderIfValid(8, 0x18);
                g_FieldingLogic.unkBC = 8;
            } else {
                readyFielderIfValid(6, 0x18);
                g_FieldingLogic.unkBC = 6;
            }
        } else {
            readyFielderIfValid(7, 0x18);
            g_FieldingLogic.unkBC = 7;
        }
    }
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_33D9C();
}

// .text:0x00034450 size:0x5F0 mapped:0x806734E4
// Start of a ball in play (chase-assignment variant of fn_3_411AC): refreshes every fielder's
// angle, distance from home and distance to the landing spot, runs the per-fielder set-up, then
// picks the assignment routine from the ball's class and from which fielders are in states 1
// to 3 (three mask bits per fielder). Batting practice only readies the pitcher.
void fn_3_34450(void) {
    s32 i;
    s32 a;
    Fielder* f;
    u64 mask = 0;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (i == 1) {
            f->unk182 = 0x400;
        } else if (f->pos[0] == 0.0f) {
            f->unk182 = 0x400;
        } else {
            a = 2048.0f * (f32)atan2(f->pos[2], f->pos[0]) / 3.1415927f;
            if (a < 0) {
                a += 0x800;
            }
            f->unk182 = a;
        }
        f->unk70 = dolsqrtf2(f->pos[0] * f->pos[0] + f->pos[2] * f->pos[2]);
        f->unk80 = dolsqrtf2((g_Ball.landingSpotLocation.x - f->pos[0]) * (g_Ball.landingSpotLocation.x - f->pos[0]) +
                             (g_Ball.landingSpotLocation.z - f->pos[2]) * (g_Ball.landingSpotLocation.z - f->pos[2]));
        if (i == 1) {
            fn_3_4F504(1);
        } else {
            fn_3_4FB34(i);
        }
        if (f->unk1DD == 1) {
            mask |= 4 << (i * 3);
        } else if (f->unk1DD == 2) {
            mask |= 2 << (i * 3);
        } else if (f->unk1DD == 3) {
            mask |= 1 << (i * 3);
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        setFielderReadyAction(0, 0x15);
        return;
    }
    if (g_Ball.lineDriveThroughPitcherInd != 0) {
        fn_3_32810();
    } else if (g_Ball.hitClassification3 == 7 || g_Ball.hitClassification3 == 8) {
        fn_3_329A4();
    } else if ((mask & 0x3FFFF) == 0 || (g_Ball.landingSpotZoneAwayFromHome == 4 && g_Ball.maxYOfHit > 8.0f)) {
        if (g_Ball.maxYOfHit < 5.0f) {
            fn_3_334EC(1);
            fn_3_33088();
            readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
            fn_3_4C9C8();
            fn_3_47778();
            fn_3_4A124();
        } else {
            fn_3_341E8();
        }
    } else if ((mask & 0x2DB6D) != 0) {
        fn_3_334EC(0);
    } else if ((mask & 0x12480) != 0) {
        fn_3_334EC(1);
        fn_3_33088();
        readyFielderIfValid(g_FieldingLogic.unkB2, 0x16);
        fn_3_4C9C8();
        fn_3_47778();
        fn_3_4A124();
    } else if ((mask & 2) != 0) {
        fn_3_334EC(0);
    }
    g_FieldingLogic.unkB8 = g_FieldingLogic.unkB2;
    g_FieldingLogic.unkBA = g_FieldingLogic.unkB4;
}

// .text:0x00034A40 size:0x12E8 mapped:0x80673AD4

void fn_3_34A40(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 dist;
    f32 t;
    f32 a;
    f32 x;
    f32 z;
    s32 frames;
    s32 n;
    s32 i;

    if (g_Ball.fielderWBallIndex >= 0 && g_Ball.fielderWBallIndex != idx) {
        if (f->unk50 == 0.0f) {
            f->unk68 = 0.0f;
            f->prevPos[0] = f->pos[0];
            f->prevPos[1] = f->pos[1];
            f->prevPos[2] = f->pos[2];
            f->unk30 = 0.0f;
            f->unk34 = 0.0f;
        }
        goto tail;
    }
    f->unk1D6 = 0;
    f->unk1EB = 0;
    f->unk1A4 = 0;
    if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        if (g_Ball.AtBat_ContactResult != 0 || g_Ball.hitClassification1 != 2) {
            goto chase;
        }
        dist = dolsqrtf2((g_Ball.ballWillHitBallPos.x - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) *
                             (g_Ball.ballWillHitBallPos.x - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x) +
                         (g_Ball.ballWillHitBallPos.z - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z) *
                             (g_Ball.ballWillHitBallPos.z - g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z));
        if (g_Ball.ballVelocity > 0.0f || dist > 20.0f) {
            if (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 3.0f) {
                if (f->unk70 < 15.0f) {
                    setFielderTarget(f, f->pos[0], f->pos[2]);
                } else {
                    x = 15.0f * (f->pos[0] / f->unk70);
                    z = 15.0f * (f->pos[2] / f->unk70);
                    setFielderTargetIdx(idx, x, z);
                }
            } else {
                x = 15.0f * (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x /
                             g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) +
                    g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
                z = 15.0f * (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z /
                             g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) +
                    g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
                setFielderTargetIdx(idx, x, z);
            }
        } else {
            setFielderTargetIdx(idx, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        }
        if (f->unk68 < 10.0f) {
            f->unk1D6 = 8;
        }
        goto tail;
    }
    if (g_Ball.AtBat_ContactResult != 0) {
        goto chase;
    }
    frames = fielderFramesToReach(f, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                  g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    if (g_Ball.framesUntilBallHitsGround - frames > 10) {
        setFielderTargetIdx(idx, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                            g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    } else {
        for (i = 10; i < 70; i += 10) {
            if (i == 60) {
                setFielderTargetIdx(idx,
                                    g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + i].pos.x,
                                    g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + i].pos.z);
                break;
            }
            n = g_Ball.framesUntilBallHitsGround + i;
            if (n - fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.x,
                                         g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.z) > 5) {
                setFielderTargetIdx(idx, g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.x,
                                    g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.z);
                break;
            }
        }
    }
    if (idx <= 5) {
        if (f->unk80 < 10.0f) {
            f->unk1D6 = 8;
        }
    } else if (g_FieldingLogic.unkB0 <= 5 &&
               g_Ball.ballDistanceFromHome < g_Fielders[g_FieldingLogic.unkB0].unk70) {
        if (f->unk80 < 5.0f) {
            f->unk1D6 = 8;
        }
    } else if (f->unk80 < 10.0f) {
        f->unk1D6 = 8;
    }
    goto tail;

chase:
    a = f->unk7C;
    t = 1.0f + ((a - 15.0f) / 100.0f + (g_Ball.ballVelocity - 0.6f));
    x = t * (f->unk74 * g_Ball.ballVelocityPercent.x) + g_Ball.AtBat_Contact_BallPos.x;
    z = t * (f->unk74 * g_Ball.ballVelocityPercent.z) + g_Ball.AtBat_Contact_BallPos.z;
    if (idx >= 6 && f->unk70 < 50.0f) {
        x = f->pos[0];
        z = f->pos[2];
    }
    setFielderTarget(f, x, z);
    if (f->unk74 < 20.0f && a < 5.0f) {
        if (lbl_3_bss_170[0] >= 0) {
            if (angleGap(lbl_3_bss_170[0], radToShortAngle(atan2(g_Ball.AtBat_Contact_BallPos.z - f->pos[2],
                                                                g_Ball.AtBat_Contact_BallPos.x - f->pos[0]))) > 0x80) {
                f->unk1D6 = 8;
            }
        } else {
            f->unk1D6 = 8;
        }
    }

tail:
    if (f->unk50 < 0.01f && f->unk1D6 == 8) {
        f->unk68 = 0.0f;
        f->unk50 = 0.0f;
        f->prevPos[0] = f->pos[0];
        f->prevPos[2] = f->pos[2];
        f->unk1A0 = 0;
        f->unk1D6 = 0;
    }
    fn_3_526DC(idx);
    if (f->unk50 != 0.0f) {
        f->unk17E = f->unk68 / f->unk50;
    }
}

// .text:0x00035D28 size:0xF4 mapped:0x80674DBC
void fn_3_35D28(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (fn_3_53130(idx) != 0) {
        return;
    }
    fn_3_34A40(idx);
    fn_3_4207C(idx);
    if (g_Ball.ballState == 0) {
        return;
    }
    if (g_Ball.ballState == 3) {
        return;
    }
    if (idx != -1) {
        f->unk1D3 = 0xC;
        if (lbl_3_data_3C40.unk60 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unk60;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
    if (idx <= 5) {
        f->unk1D5 = 3;
    } else {
        f->unk1D5 = 2;
    }
}

// .text:0x00035E1C size:0x3BC mapped:0x80674EB0
void fn_3_35E1C(void) {
    return;
}

// .text:0x000361D8 size:0x3F8 mapped:0x8067526C
s32 fn_3_361D8(f32 x, f32 z) {
    return 0;
}

// .text:0x000365D0 size:0xA8 mapped:0x80675664
s32 fn_3_365D0(s32 arg0, s32 arg1, s32 arg2, f32 x, f32 z) {
    s32 result = fn_3_36678(arg1, arg2, 1, x, z);
    if (result == -1) {
        return arg0;
    }
    if (g_FieldingLogic.unkB0 < 0) {
        return fn_3_36678(arg0, result, 1, x, z);
    }
    return fn_3_36678(arg0, result, 0, x, z);
}

// .text:0x00036678 size:0xA9C mapped:0x8067570C
s32 fn_3_36678(s32 arg0, s32 arg1, s32 arg2, f32 x, f32 z) {
    return 0;
}

// .text:0x00037114 size:0x2F8 mapped:0x806761A8
// Angle from a fielder to a point. The distance is computed and not used, as in the target.
static inline s32 angleFromFielder(Fielder* f, f32 x, f32 z) {
    f32 dz = z - f->pos[2];
    f32 dx = x - f->pos[0];
    f32 dist;

    /* FAKEMATCH: the result is not used, but the target still has the compare this leaves. */
    dist = dolsqrtf2(dx * dx + dz * dz);
    return fn_3_9FB8C(dx, dz);
}

// Lets the stick choose between two fielders for a ball at (x, z): the one whose direction to
// the ball lies in the same window as the stick angle (both in the window: the smaller angle).
// With arg2 set the windows are 0x580..0xA80 / outside 0x280..0xD80 and no match returns -1;
// otherwise 0x400..0xC00, falling back to which fielder's direction is nearer the stick.
s32 fn_3_37114(s32 fielderA, s32 fielderB, s32 arg2, f32 x, f32 z) {
    s32 stick = lbl_3_bss_16C;
    Fielder* a = &g_Fielders[fielderA];
    Fielder* b = &g_Fielders[fielderB];
    s32 angleB;
    s32 angleA;
    s32 gapA;
    s32 gapB;

    /* Non-matching: registers only (34 lines, one permutation). The target has the second fielder
     * pointer and then angleA in r29, the stick angle (later gapA) in r28 and angleB in r27; here
     * angleA takes r29, the pointer and angleB r28, the stick r27. Three declaration orders gave
     * the same allocation. Control flow, the unused distance and the gotos all line up. */
    if (stick < 0) {
        return -1;
    }
    angleA = angleFromFielder(a, x, z);
    angleB = angleFromFielder(b, x, z);
    if (arg2 != 0) {
        if (stick >= 0x580 && stick < 0xA80) {
            if (angleA >= 0x580 && angleA < 0xA80 && angleB >= 0x580 && angleB < 0xA80) {
                goto smaller;
            }
            if (angleA >= 0x580 && angleA < 0xA80) {
                return fielderA;
            }
            if (angleB >= 0x580 && angleB < 0xA80) {
                return fielderB;
            }
        } else if (stick <= 0x280 && stick >= 0xD80) {
            if ((angleA < 0x280 || angleA >= 0xD80) && (angleB < 0x280 || angleB >= 0xD80)) {
                goto smaller;
            }
            if (angleA < 0x280 || angleA >= 0xD80) {
                return fielderA;
            }
            if (angleB < 0x280 || angleB >= 0xD80) {
                return fielderB;
            }
        }
    } else if (stick >= 0x400 && stick < 0xC00) {
        if (!(angleA >= 0x400 && angleA < 0xC00 && angleB >= 0x400 && angleB < 0xC00)) {
            if (angleA >= 0x400 && angleA < 0xC00) {
                return fielderA;
            }
            if (angleB >= 0x400 && angleB < 0xC00) {
                return fielderB;
            }
        }
    } else if (!((angleA < 0x400 || angleA >= 0xC00) && (angleB < 0x400 || angleB >= 0xC00))) {
        if (angleA < 0x400 || angleA >= 0xC00) {
            return fielderA;
        }
        if (angleB < 0x400 || angleB >= 0xC00) {
            return fielderB;
        }
    }
    if (arg2 != 0) {
        return -1;
    }
    gapA = fn_3_9FCF8(lbl_3_bss_16C, angleA);
    gapB = fn_3_9FCF8(lbl_3_bss_16C, angleB);
    if (__abs(gapA - gapB) > 0x100) {
        if (gapA > 0x400) {
            return gapB > 0x400 ? -1 : fielderB;
        }
        if (gapB > 0x400) {
            return gapA > 0x400 ? -1 : fielderA;
        }
    }
smaller:
    return angleA < angleB ? fielderA : fielderB;
}

// .text:0x0003740C size:0x17C mapped:0x806764A0
void fn_3_3740C(void) {
    s16 ang;
    f32 maxV = 0.0f;
    s32 minDiff = 0x1000;
    s32 best = -1;
    s32 i;
    s32 diff;

    if (g_Ball.ballState == 0 && g_FieldingLogic.unkB0 <= 5) {
        for (i = 0; i < 6; i++) {
            if (g_Fielders[i].unk70 > maxV) {
                maxV = g_Fielders[i].unk70;
            }
        }
        if (5.0f + maxV < g_Ball.ballDistanceFromHome) {
            ang = g_Ball.ballAngleFromHome;
            for (i = 6; i < 9; i++) {
                diff = __abs(ang - g_Fielders[i].unk180);
                if (minDiff > diff) {
                    minDiff = diff;
                    best = i;
                }
            }
            g_Ball.ballAngleFromHome = ang;
            if (i >= 0) {
                fn_3_38790(best, 0);
            }
        }
    }
}

// .text:0x00037588 size:0x88 mapped:0x8067661C
void fn_3_37588(void) {
    if (g_Ball.ballVelocity > 0.17f) {
        fn_3_38790(fn_3_378B4(), 0);
    } else if (g_Ball.AtBat_ContactResult == 0 && g_Ball.hitClassification1 != 0) {
        fn_3_37610(g_Ball.framesUntilBallHitsGround);
    } else if (g_Ball.AtBat_ContactResult == 0) {
        fn_3_37610(30);
    } else {
        fn_3_37610(30);
    }
}

// .text:0x00037610 size:0x2A4 mapped:0x806766A4
// Chooses who takes a ball arriving at the given path frame: the nearest free fielder within
// 5 units (counting 0.05 per frame of a busy fielder's remaining recovery), else the fielder
// picked by position; a chaser already within 8 units keeps the play.
void fn_3_37610(s32 frame) {
    s32 best = -1;
    f32 bestDist = 1000.0f;
    s32 i;
    Fielder* f;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (f->unk74 < 5.0f && f->unk20F == 0 && f->unk74 < bestDist) {
            if (f->unk210 != 0 && 0.05f * f->unk1C0 + f->unk74 > bestDist) {
                continue;
            }
            bestDist = f->unk74;
            best = i;
        }
    }
    if (best >= 0 && !(g_Fielders[best].unk74 < 5.0f) &&
        dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - g_Fielders[best].pos[0]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x - g_Fielders[best].pos[0]) +
                  (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - g_Fielders[best].pos[2]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z - g_Fielders[best].pos[2])) > 5.0f) {
        best = -1;
    }
    if (best >= 0 && best != g_FieldingLogic.unkB0 && g_FieldingLogic.unkB0 >= 0 &&
        g_Fielders[g_FieldingLogic.unkB0].unk74 < 8.0f && g_Fielders[g_FieldingLogic.unkB0].unk20F == 0) {
        best = -1;
    }
    if (best >= 0) {
        i = best;
    } else {
        i = fn_3_361D8(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
    }
    fn_3_38790(i, 0);
}

// .text:0x000378B4 size:0x74C mapped:0x80676948
s32 fn_3_378B4(void) {
    return 0;
}

// .text:0x00038000 size:0x234 mapped:0x80677094
// Assigns the fielder for a ball hit toward the outfield from its angle around home: the corner
// outfielder on that side, or whoever is positioned for the ball's path a little ahead
// (further ahead and with less depth margin the faster the ball travels).
void fn_3_38000(void) {
    s32 angle = g_Ball.ballAngleFromHome;
    f32 margin = 5.0f;
    s32 frame = 30;
    s32 corner = 0;
    s32 fielder;
    f32 excess;
    f32 depth;

    if (angle >= 0x800) {
        fielder = 1;
    } else {
        if (angle < 0x300 && (angle < g_Fielders[2].unk180 || fn_3_9FCF8(angle, g_Fielders[3].unk180) >= 0x100)) {
            corner = 8;
            depth = g_Fielders[2].unk70;
        } else if (angle > 0x500 &&
                   (angle >= g_Fielders[4].unk180 || fn_3_9FCF8(angle, g_Fielders[5].unk180) >= 0x100)) {
            corner = 6;
            depth = g_Fielders[4].unk70;
        } else if (angle < g_Fielders[3].unk180) {
            if (g_Fielders[3].unk70 >= g_Fielders[2].unk70) {
                depth = g_Fielders[3].unk70;
            } else {
                depth = g_Fielders[2].unk70;
            }
        } else if (angle >= g_Fielders[5].unk180) {
            if (g_Fielders[5].unk70 >= g_Fielders[4].unk70) {
                depth = g_Fielders[5].unk70;
            } else {
                depth = g_Fielders[4].unk70;
            }
        } else {
            if (g_Fielders[3].unk70 >= g_Fielders[5].unk70) {
                depth = g_Fielders[3].unk70;
            } else {
                depth = g_Fielders[5].unk70;
            }
        }
        if (g_Ball.ballVelocity > 0.3f) {
            excess = g_Ball.ballVelocity - 0.3f;
            margin -= 10.0f * excess;
            frame = 30 + (s32)(100.0f * excess);
        }
        if (depth + margin > g_Ball.ballDistanceFromHome) {
            fielder = fn_3_378B4();
        } else {
            fielder = fn_3_361D8(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                 g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
            if (corner == 8 && fielder == 3) {
                fielder = 8;
            }
            if (corner == 6 && fielder == 5) {
                fielder = 6;
            }
        }
    }
    fn_3_38790(fielder, 0);
}

// .text:0x00038234 size:0xD0 mapped:0x806772C8
void fn_3_38234(void) {
    if (g_Ball.hitClassification2 <= 4 || g_Ball.hitClassification2 == 7) {
        fn_3_38000();
    } else if (g_Ball.maxYOfHit > 7.0f) {
        fn_3_38304();
    } else if (g_Ball.maxYOfHit < 4.0f) {
        fn_3_38000();
    } else if (g_Ball.someYCoord > 5.0f) {
        fn_3_38304();
    } else if (g_Ball.ballDistanceFromHome < 60.0f) {
        if (lbl_3_bss_170[0] >= 0x900 && lbl_3_bss_170[0] < 0xF00) {
            fn_3_38304();
        } else {
            fn_3_38000();
        }
    } else {
        fn_3_38304();
    }
}

// .text:0x00038304 size:0x48C mapped:0x80677398
void fn_3_38304(void) {
    return;
}

// .text:0x00038790 size:0x580 mapped:0x80677824
// Makes a fielder the chaser (action 0xF, or 0x15 when arg1 is set), releasing his base, and
// demotes the previous chaser: outfielders back up (0x10), infielders back up when clearly
// deeper, otherwise return (0xB / 0xC). Also restarts the reassignment countdown (frames).
void fn_3_38790(s32 arg0, s32 arg1) {
    Fielder* f = &g_Fielders[arg0];
    s32 prev = g_FieldingLogic.unkB0;
    Fielder* p;

    if (arg0 < 0) {
        return;
    }
    if (arg0 == prev) {
        return;
    }
    if (g_Ball.ballState == 0 && g_Ball.ballAngleFromHome >= 0x3D8 && g_Ball.ballAngleFromHome < 0x428) {
        if (prev == 3 && arg0 == 5 && f->unk18C == 2 && f->unk84[3] < 8.0f) {
            return;
        }
        if (prev == 5 && arg0 == 3 && f->unk18C == 2 && f->unk84[5] < 8.0f) {
            return;
        }
    }
    if (g_Ball.ballState == 0 && g_Ball.hitClassification2 <= 6 && arg0 == 1) {
        if (lbl_3_bss_170[0] >= 0x800 || lbl_3_bss_170[0] == 0) {
            return;
        }
    }
    g_FieldingLogic.unkB0 = arg0;
    if (arg1 == 0) {
        readyFielderIfValid(g_FieldingLogic.unkB0, 0xF);
    } else {
        readyFielderIfValid(g_FieldingLogic.unkB0, 0x15);
    }
    if (f->unk18C >= 0 && f->unk18C <= 5) {
        releaseFielderBase(arg0);
    }
    if (g_FieldingLogic.unkB0 == g_FieldingLogic.unkBE) {
        g_FieldingLogic.unkBE = -1;
    }
    if (prev >= 0) {
        if (prev >= 6) {
            readyFielderIfValid(prev, 0x10);
        } else if (g_Ball.ballState == 0) {
            p = &g_Fielders[prev];
            if (p->unk70 > 3.0f + f->unk70) {
                readyFielderIfValid(prev, 0x10);
            } else if (p->unk18C == 6) {
                readyFielderIfValid(prev, 0xB);
            } else {
                readyFielderIfValid(prev, 0xC);
                g_Fielders[prev].unk1D5 = 4;
            }
        } else {
            readyFielderIfValid(prev, 0xC);
            g_Fielders[prev].unk1D5 = 4;
        }
    }
    if (g_Ball.framesSinceHit < 30) {
        g_FieldingLogic.unk_0xDA = 20;
    } else {
        g_FieldingLogic.unk_0xDA = 45;
    }
}

// .text:0x00038D10 size:0x2E8 mapped:0x80677DA4
// Decides which of fielders 3 and 5 takes the ball (judged at the landing spot, or where the
// path passes their average depth) and puts the other one in action 0xC.
void fn_3_38D10(void) {
    s32 taker;
    s32 i;
    f32 x;
    f32 z;
    f32 depth;

    if (g_Ball.AtBat_ContactResult == 0 && (g_FieldingLogic.unkB0 == 3 || g_FieldingLogic.unkB0 == 5) &&
        g_Fielders[g_FieldingLogic.unkB0].unk80 < g_Fielders[g_FieldingLogic.unkB0].unkE8) {
        taker = g_FieldingLogic.unkB0;
    } else {
        if ((g_Fielders[3].unk1DB == 0 || g_Fielders[5].unk1DB == 0) && g_Ball.AtBat_ContactResult == 0) {
            x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        } else {
            depth = 0.5f * (g_Fielders[3].unk70 + g_Fielders[5].unk70);
            for (i = 1; i < 121; i += 3) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > depth) {
                    break;
                }
            }
            x = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
            z = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
        }
        taker = fn_3_37114(3, 5, 1, x, z);
        if (taker < 0) {
            if (g_Ball.ballZoneAwayFromHome >= 2 && lbl_3_bss_16C > 0xA00 && lbl_3_bss_16C < 0xE00) {
                g_FieldingLogic.unk13A = 0;
            }
            return;
        }
    }
    if (taker == 3) {
        fn_3_38790(3, 1);
        readyFielderIfValid(5, 0xC);
    } else {
        fn_3_38790(5, 1);
        readyFielderIfValid(3, 0xC);
    }
    g_FieldingLogic.unk13A = 0;
}

// .text:0x00038FF8 size:0x3B8 mapped:0x8067808C
void fn_3_38FF8(void) {
    Fielder* current = &g_Fielders[g_FieldingLogic.unkB0];
    s32 frame, selected;
    f32 depth = current->unk70;
    for (frame = 1; frame < 61; frame += 3) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > depth) {
            break;
        }
    }
    if (g_FieldingLogic.unkB0 != 1) {
        if (frame <= 1) {
            goto switchFielder;
        }
        if (current->unk7C < 2.5f) {
            if (lbl_3_bss_16C >= 0) {
                s32 ballAngle = fn_3_9FB8C(g_Ball.AtBat_Contact_BallPos.x - current->pos[0], g_Ball.AtBat_Contact_BallPos.z - current->pos[2]);
                if (fn_3_9FCF8(lbl_3_bss_16C, ballAngle) < 0x100) {
                    goto keepFielder;
                }
            }
            if (g_FieldingLogic.unkB0 >= 2 && g_FieldingLogic.unkB0 <= 5 &&
                (g_Ball.hitClassification2 == 2 || g_Ball.hitClassification2 == 3)) {
                goto keepFielder;
            }
        }
    }
    if (g_Fielders[g_FieldingLogic.unkB0].unk1DB == 0 || g_Fielders[g_FieldingLogic.unkB2].unk1DB == 0) {
        selected = fn_3_36678(g_FieldingLogic.unkB0, g_FieldingLogic.unkB2, 3,
                              g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
    } else {
        selected = fn_3_36678(g_FieldingLogic.unkB0, g_FieldingLogic.unkB2, 3,
                              g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
    }
    if (selected >= 0) {
        if (selected == g_FieldingLogic.unkB2) {
            goto switchFielder;
        }
        if (selected == g_FieldingLogic.unkB0) {
            goto keepFielder;
        }
    }
    if (g_Ball.framesSinceHit > 90) {
        if (g_Ball.framesSinceBallHitGroundOrWasCaught >= 0) {
            goto keepFielder;
        }
        if (g_Fielders[g_FieldingLogic.unkB0].unk80 <= g_Fielders[g_FieldingLogic.unkB2].unk80) {
            goto keepFielder;
        }
        goto switchFielder;
    }
    return;
keepFielder:
    g_FieldingLogic.unk139 = 0;
    if (g_FieldingLogic.unkB0 != 0) {
        goto advance;
    }
    return;
switchFielder:
    if (g_FieldingLogic.unk13A && (g_FieldingLogic.unkB2 == 3 || g_FieldingLogic.unkB2 == 5)) {
        fn_3_38D10();
        if (g_FieldingLogic.unk13A) {
            if (g_Ball.ballDistanceFromHome - 3.0f > g_Fielders[g_FieldingLogic.unkB0].unk70) {
                fn_3_38790(g_FieldingLogic.unkB2, 1);
                goto advance;
            }
            return;
        }
    } else {
        fn_3_38790(g_FieldingLogic.unkB2, 1);
    }
advance:
    g_FieldingLogic.unkB2 = g_FieldingLogic.unkB4;
    g_FieldingLogic.unkB4 = -1;
    g_FieldingLogic.unk139 = 0;
}

// .text:0x000393B0 size:0x4A8 mapped:0x80678444
// Reassignment check once the ball is down: lets the corner infielder (2 or 4) cut off a slow
// ball in front of the middle infielder, hands the play to the backing-up outfielder when the
// ball gets past the chaser, or re-picks a fielder for a slow loose ball out of reach.
void fn_3_393B0(void) {
    Fielder* f = &g_Fielders[g_FieldingLogic.unkB0];
    s32 i;
    s32 taker;
    f32 x;
    f32 z;
    f32 limit;

    /* Non-matching (about 45 differing lines, all in the two cut-off blocks; the rest lines up).
     * The target keeps the g_Fielders base in r5 for the [2] / [4] accesses, holds the loop limit
     * in f0 and reloads unk70 for the `> 1.0f + distance` test; here the limit stays in f2 and is
     * reused, and the unk180 read re-forms the base. Tried: direct field in the loop, a `limit`
     * local, the scan as a static inline taking the limit. */
    if (g_Ball.framesSinceHit < 60) {
        if (g_FieldingLogic.unkB0 == 3) {
            limit = g_Fielders[2].unk70;
            for (i = 2; i < 30; i += 2) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > limit) {
                    break;
                }
            }
            if (i < 30 && g_Ball.ballAngleFromHome > g_Fielders[2].unk180 && g_Ball.ballAngleFromHome < f->unk180 &&
                g_Fielders[2].unk70 > 1.0f + g_Ball.ballDistanceFromHome &&
                fn_3_36678(2, 3, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z) == 2) {
                fn_3_38790(2, 0);
                return;
            }
        } else if (g_FieldingLogic.unkB0 == 5) {
            limit = g_Fielders[4].unk70;
            for (i = 2; i < 30; i += 2) {
                if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > limit) {
                    break;
                }
            }
            if (i < 30 && g_Ball.ballAngleFromHome < g_Fielders[4].unk180 && g_Ball.ballAngleFromHome > f->unk180 &&
                g_Fielders[4].unk70 > 1.0f + g_Ball.ballDistanceFromHome &&
                fn_3_36678(4, 5, 0, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z) == 4) {
                fn_3_38790(4, 0);
                return;
            }
        }
    }
    if (g_FieldingLogic.unkB2 >= 0) {
        if (g_FieldingLogic.unkB0 > 5) {
            return;
        }
        if (g_FieldingLogic.unkB2 < 6) {
            return;
        }
        taker = -1;
        x = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x;
        z = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z;
        if (g_Ball.ballVelocity < 0.2f || g_Ball.ballState == 3) {
            if (g_Ball.ballVelocity < 0.1f && g_Ball.ballState == 0 && g_Ball.ballZoneAwayFromHome <= 1 &&
                f->unk70 > g_Ball.ballDistanceFromHome && f->unk7C < 5.0f) {
                readyFielderIfValid(g_FieldingLogic.unkB2, 0xC);
                g_FieldingLogic.unkB2 = -1;
            }
            taker = fn_3_36678(g_FieldingLogic.unkB0, g_FieldingLogic.unkB2, 0, x, z);
        } else if (3.0f + f->unk70 < g_Ball.ballDistanceFromHome) {
            taker = fn_3_36678(g_FieldingLogic.unkB0, g_FieldingLogic.unkB2, 0, x, z);
        }
        if (g_FieldingLogic.unkB2 != taker) {
            return;
        }
    } else {
        if (g_Ball.AtBat_ContactResult == 1 || g_Ball.AtBat_ContactResult == -1 || g_Ball.ballState == 3) {
            if (g_Ball.ballVelocity < 0.25f && g_Fielders[g_FieldingLogic.unkB0].unk74 > 8.0f) {
                fn_3_37610(30);
            }
        }
        return;
    }
    fn_3_38790(g_FieldingLogic.unkB2, 1);
    g_FieldingLogic.unkB2 = -1;
}

// .text:0x00039858 size:0x56C mapped:0x806788EC
void fn_3_39858(void) {
    return;
}

// .text:0x00039DC4 size:0xEC mapped:0x80678E58
static inline void clearFielderAction(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (idx != -1) {
        f->unk1D3 = 0;
        if (lbl_3_data_3C40.unk0 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unk0;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
}

// Drops every fielder back to action 0, forgets the chasers and base assignments, and picks a
// new fielder for the ball 120 frames ahead.
void fn_3_39DC4(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_FieldingLogic.unk_F8[i] = 0;
        clearFielderAction(i);
        g_Fielders[i].unk20 = 10000.0f;
        g_Fielders[i].unk24 = 0.0f;
    }
    g_FieldingLogic.unkB0 = -1;
    g_FieldingLogic.unkB2 = -1;
    g_FieldingLogic.unkB4 = -1;
    g_FieldingLogic.unkBE = -1;
    g_FieldingLogic.unk139 = 0;
    for (i = 0; i < 4; i++) {
        g_FieldingLogic.unkD0[i] = -1;
        g_FieldingLogic.unk101[i] = 0;
    }
    fn_3_37610(120);
}

/* FAKEMATCH: fn_3_39DC4's body again, as an inline for fn_3_39EB0. As a wrapper of this inline
 * fn_3_39DC4 no longer matches (its zeros come out as `li; mr; mr`), so both copies stay. */
static inline void reassignFielders(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_FieldingLogic.unk_F8[i] = 0;
        clearFielderAction(i);
        g_Fielders[i].unk20 = 10000.0f;
        g_Fielders[i].unk24 = 0.0f;
    }
    g_FieldingLogic.unkB0 = -1;
    g_FieldingLogic.unkB2 = -1;
    g_FieldingLogic.unkB4 = -1;
    g_FieldingLogic.unkBE = -1;
    g_FieldingLogic.unk139 = 0;
    for (i = 0; i < 4; i++) {
        g_FieldingLogic.unkD0[i] = -1;
        g_FieldingLogic.unk101[i] = 0;
    }
    fn_3_37610(120);
}

// .text:0x00039EB0 size:0x34C mapped:0x80678F44
// Decides, once the ball has been in play long enough, how the fielding side reacts this
// frame: relay handling for a throw in flight, a full reassignment, or the per-situation
// assignment routines. Skipped while the human fielder holds the 0x40 input or is mid-action.
void fn_3_39EB0(void) {
    u8 state;
    s16 contact;
    s32 ready = 1;
    s16 chaser;
    s32 lostBall;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        return;
    }
    if (g_Ball.deadBallReason != 0) {
        return;
    }
    state = g_Ball.ballState;
    if (state == 1) {
        return;
    }
    contact = g_Ball.AtBat_ContactResult;
    if (contact == 0 && g_Ball.maxYOfHit > 7.0f) {
        if (g_Ball.framesSinceHit < lbl_3_data_49DC[41]) {
            return;
        }
    } else if (g_Ball.framesSinceHit < lbl_3_data_49DC[42]) {
        return;
    }
    if (state == 2 && g_Ball.framesUntilThrowReachesDest > 0 && g_Ball.fielderBeingThrownTo >= 0) {
        if (g_Ball.framesSinceThrowStarted == 2 && g_FieldingLogic.unkC4 != 6) {
            fn_3_35E1C();
        }
        return;
    }
    if (--g_FieldingLogic.unk_0xDA > 0) {
        ready = 0;
    } else {
        g_FieldingLogic.unk_0xDA = 0;
    }
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] == 0 && (g_FieldingLogic.unk148 & 0x40)) {
        return;
    }
    chaser = g_FieldingLogic.unkB0;
    if (chaser >= 0 && g_Fielders[chaser].unk205 != 0) {
        return;
    }
    if (!ready) {
        return;
    }
    if (g_FieldingLogic.unk137 != 0) {
        return;
    }
    if (g_Ball.catchAnimationTotalFrames != 0) {
        return;
    }
    lostBall = 0;
    if (chaser < 0 && state == 3) {
        lostBall = 1;
    }
    if (g_FieldingLogic.unk_13B != 0 || lostBall) {
        reassignFielders();
        if (g_FieldingLogic.unkB0 >= 0) {
            g_FieldingLogic.unk_13B = 0;
        }
        return;
    }
    if (g_FieldingLogic.unkB4 >= 0) {
        fn_3_38FF8();
        return;
    }
    if (g_FieldingLogic.unk13A != 0 && (chaser == 3 || chaser == 5)) {
        fn_3_38D10();
        return;
    }
    if (contact == 0) {
        fn_3_39858();
    } else {
        fn_3_393B0();
    }
}

// .text:0x0003A1FC size:0x38 mapped:0x80679290

#include "game/UnknownHomes_Game.h"

void fn_3_3A1FC(s32 index) {
    /* mulli r4, r3, 0x268 triggers from indexing the global array */
    Fielder *fielder = &g_Fielders[index];

    /* lha r0, 0x1b6(r4) loads a signed halfword */
    if (fielder->unk1B6 != 0) {
        /* Branch taken: copy unk54 to unk50 and exit */
        fielder->unk50 = fielder->unk54;
        return;
    }

    /* Branch not taken: load from rodata and exit */
    fielder->unk50 = lbl_3_rodata_B20;
}

// .text:0x0003A234 size:0x350 mapped:0x806792C8
void fn_3_3A234(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 rosterID = idx;
    f32 maxSpeed = f->unk58;
    s32 i;

    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    if (f->unk1A0 == 0) {
        s32 targetAngle = radToShortAngle(f->unk64);
        s32 facingAngle = radToShortAngle(f->unk48);
        s32 angle = fn_3_9FE6C_normalizeAngle(targetAngle - facingAngle);
        if (angle < 0x200) {
            f->_pad1F3[0] = 0;
        } else if (angle < 0x600) {
            f->_pad1F3[0] = 3;
        } else if (angle < 0xA00) {
            f->_pad1F3[0] = 1;
        } else if (angle < 0xE00) {
            f->_pad1F3[0] = 2;
        } else {
            f->_pad1F3[0] = 0;
        }
        if (f->unk1E3 != 1) {
            if (f->_pad1F3[0] == 1) {
                f->_pad1F3[0] = 5;
            } else {
                f->_pad1F3[0] = 4;
            }
        }
    }
    if (f->_pad1F3[0] == 4 || f->_pad1F3[0] == 5) {
        f->unk50 += 0.5f * f->unk5C;
    } else {
        f->unk50 += f->unk5C;
    }
    for (i = 0; i < f->unk_0x217; i++) {
        maxSpeed *= lbl_3_data_46F4;
    }
    if (f->unk50 > maxSpeed) {
        f->unk50 = maxSpeed;
    }
    if (g_FieldingLogic.unk70->unk_0x14 == idx) {
        f->unk50 = g_FieldingLogic.unk70->unk8 * maxSpeed;
    }
    if (g_Ball.fielderWBallIndex == idx && checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_BALL_DASH)) {
        f->unk50 *= lbl_3_data_46F0;
        g_hugeAnimStruct.AnimationStructPtrs[rosterID]->_rest27A[0] = 1;
        if (f->unk1A0 == 1) {
            fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 11);
        }
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        if ((s8)g_Minigame._1D6D == f->unk20D) {
            f->unk50 *= lbl_3_data_21A14[6];
        }
        if (g_Minigame.playerIDWithPowerup[0] == f->unk20D) {
            f->unk50 *= *((StarDashSpeedView*)&g_Minigame)->speedMultiplier;
        }
    }
}

// .text:0x0003A584 size:0x574 mapped:0x80679618
void fn_3_3A584(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 rosterID = idx;
    s32 blocked = 0;
    s32 direction, collision;
    f32 speed;
    VecXYZ hit;

    if (g_d_GameSettings.minigamesEnabled) {
        if (idx == 0) {
            rosterID = g_Minigame.players.characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            rosterID = g_Minigame.players.fielderRosterIDs[idx - 2];
        }
    }
    if (f->unk252 != 0) {
        fn_3_261E8(idx);
        f->unk1A2 = 0;
        goto finish;
    }
    direction = f->unk19E;
    if (tryBeginFielderCatch(idx)) {
        goto finish;
    }
    if (g_FieldingLogic.unk70->unk1A == 4 && g_FieldingLogic.unk70->unk_0x14 == idx) {
        f->unk50 = g_FieldingLogic.unk70->unk8 * f->unk58;
        f->unk30 = g_FieldingLogic.unk70->unk_0x0 * f->unk50;
        f->unk34 = g_FieldingLogic.unk70->unk_0x4 * f->unk50;
    } else {
        if (direction < 0) {
            if (g_FieldingLogic.unk70->unk_0x14 == idx) {
                f->unk50 = g_FieldingLogic.unk70->unk8 * f->unk58;
                if (f->unk1A2 < 0x7FFE) {
                    f->unk1A2++;
                } else {
                    f->unk1A2 = 0x7FFF;
                }
            } else {
                if (f->unk1B6 != 0) {
                    f->unk50 = f->unk54;
                } else {
                    f->unk50 = 0.0f;
                }
                if (!(f->unk50 > 0.0f)) {
                    f->unk1E3 = 1;
                    goto finish;
                }
            }
        } else {
            if (f->unk1A2 < 0x7FFE) {
                f->unk1A2++;
            } else {
                f->unk1A2 = 0x7FFF;
            }
            if (g_Ball.fielderWBallIndex == idx && f->unk1A2 <= lbl_3_data_49DC[0]) {
                f->unk50 = 0.0f;
                f->unk1E3 = 1;
            } else {
                f->unk64 = shortAngleToRad_Capped(direction);
                if (f->unk1E3 == 4 || f->unk1E3 == 1) {
                    f32* history = (f32*)f->_padBC;
                    history[0] = f->unk64;
                    history[1] = f->unk64;
                    history[2] = f->unk64;
                    history[3] = f->unk64;
                    history[4] = f->unk64;
                }
                fn_3_3A234(idx);
                f->unk1E3 = 0;
                f->_pad3e = 0;
            }
            if (!(f->unk50 > 0.0f)) {
                goto finish;
            }
        }
        speed = f->unk50;
        if (g_Ball.fielderWBallIndex == idx && checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_BALL_DASH)) {
            speed *= lbl_3_data_46F0;
            g_hugeAnimStruct.AnimationStructPtrs[rosterID]->_rest27A[0] = 1;
            if (f->unk1A0 == 1) {
                fn_3_1682AC(g_hugeAnimStruct.AnimationStructPtrs[rosterID], 11);
            }
        }
        f->unk30 = speed * (f32)cos(f->unk64);
        f->unk34 = speed * (f32)sin(f->unk64);
    }
    collision = fn_3_51798(idx, &hit);
    if (collision == 1) {
        blocked = 1;
        f->unk50 = 0.0f;
        f->unk30 = 0.0f;
        f->unk34 = 0.0f;
    } else if (collision == 2) {
        if (hit.x > 55.0f || hit.x < -55.0f) {
            f->unk50 = 0.0f;
        } else {
            f->unk30 = 0.0f;
            f->unk34 = 0.0f;
            f->pos[0] = hit.x;
            f->pos[2] = hit.z;
        }
        blocked = 1;
    } else {
        f->pos[0] += f->unk30;
        f->pos[2] += f->unk34;
    }
    if (blocked) {
        g_FieldingLogic.unk70->unk_0xE = 0;
        g_FieldingLogic.unk70->unk_0x10 = 0;
        g_FieldingLogic.unk70->unk_0x14 = -1;
        g_FieldingLogic.unk70->unk_0x16 = 0;
    }
finish:
    f->prevPos[0] = f->pos[0];
    f->prevPos[2] = f->pos[2];
    f->unk1F0 = 1;
}

// .text:0x0003AAF8 size:0xF8 mapped:0x80679B8C
void fn_3_3AAF8(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 v = lbl_3_bss_170[0];

    if (g_FieldingLogic.unk10E) {
        v = -1;
    }
    f->unk19E = v;
    if (!g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] && v >= 0 && f->unk1A0 > 10) {
        g_FieldingLogic.unkCC = -1;
    }
    if (v < 0) {
        return;
    }
    if (g_FieldingLogic.unk70->unk1A == 3) {
        return;
    }
    if (g_FieldingLogic.unk70->unk1A == 4) {
        return;
    }
    if (g_FieldingLogic.unk14A & 0x200) {
        g_FieldingLogic.unk70->unkC = 0;
    }
    if (ACTIVE_TUTORIAL && g_Practice.practice_fielding_enableSprinting) {
        g_FieldingLogic.unk70->unkC = 0;
    }
}

typedef struct Data484C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Data484C;
extern Data484C lbl_3_data_484C;

// .text:0x0003ABF0 size:0xD0 mapped:0x80679C84
void fn_3_3ABF0(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 b = g_FieldingLogic.unkB0;
    Fielder* other = &g_Fielders[b];

    if (g_Ball.framesSinceHit < lbl_3_data_484C.unk0) {
        return;
    }
    if (g_FieldingLogic.unk139 != 0) {
        return;
    }
    if (!((other->unk256 == 1 && f->unk84[b] < 15.0f) || (other->unk252 != 0 && other->unk_25B == 0))) {
        return;
    }
    stopFielder(idx);
}

// .text:0x0003ACC0 size:0x174 mapped:0x80679D54

void fn_3_3ACC0(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Ball.fielderWithBallIndexStored >= 0) {
        goto set;
    }
    if (idx != g_FieldingLogic.unkB0) {
        return;
    }
    if (g_FieldingLogic.unk139 != 0) {
        return;
    }
    if (g_Ball.framesSinceHit < lbl_3_data_484C.unk0) {
        return;
    }
    if (g_Ball.framesSinceHit >= lbl_3_data_484C.unk2) {
        goto set;
    }
    if (lbl_3_bss_170[0] >= 0 && (g_FieldingLogic.unk148 & 0x200)) {
        goto set;
    }
    if (ACTIVE_TUTORIAL && g_Practice.practice_fielding_enableSprinting != 0) {
        goto set;
    }
    if (f->unk201 != 0 && idx >= 6 && idx <= 8 && g_Ball.ballZoneAwayFromHome == 0) {
        return;
    }
    if (lbl_3_bss_16C < 0) {
        return;
    }
    if (f->unk19A < 0) {
        if (g_Ball.framesSinceHit > f->unk1D2 + 3) {
            goto set;
        }
    } else {
        if (fn_3_9FCF8(lbl_3_bss_16C, f->unk19A) < lbl_3_data_484C.unk4) {
            goto set;
        }
    }
    return;
set:
    f->unk1FF = 2;
    f->unk201 = 0;
}

// Points a manually controlled fielder where the stick points (-1 = no input while the stick
// is locked) and cancels the sprint charge on the 0x200 input or in the sprint tutorial.
static inline void steerFielderWithStick(Fielder* f) {
    s32 stick = lbl_3_bss_170[0];

    if (g_FieldingLogic.unk10E != 0) {
        stick = -1;
    }
    f->unk19E = stick;
    if (g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] == 0 && stick >= 0 && f->unk1A0 > 10) {
        g_FieldingLogic.unkCC = -1;
    }
    if (stick >= 0 && g_FieldingLogic.unk70->unk1A != 3 && g_FieldingLogic.unk70->unk1A != 4) {
        if (g_FieldingLogic.unk14A & 0x200) {
            g_FieldingLogic.unk70->unkC = 0;
        }
        if (ACTIVE_TUTORIAL && g_Practice.practice_fielding_enableSprinting != 0) {
            g_FieldingLogic.unk70->unkC = 0;
        }
    }
}

// Once the ball has been thrown or is dead, takes the fielder off the chase (action 0xB when he
// was heading for spot 6, else 0xC) and clears the chaser.
static inline void dropChaseAfterThrow(s32 idx, Fielder* f) {
    if (g_Ball.ballState != 0 && g_Ball.ballState != 3) {
        if (f->unk18C == 6) {
            readyFielderIfValid(idx, 0xB);
        } else {
            readyFielderIfValid(idx, 0xC);
        }
        if (idx <= 5) {
            f->unk1D5 = 3;
        } else {
            f->unk1D5 = 2;
        }
        g_FieldingLogic.unkB0 = -1;
    }
}

// Frees the base a fielder was covering once he is more than 3 units away from it.
static inline void releaseBaseIfFar(s32 idx, Fielder* f) {
    if (f->unk18C >= 0 && f->unk18C <= 3 && f->unkA8[f->unk18C] > 3.0f) {
        releaseFielderBase(idx);
    }
}

// .text:0x0003AE34 size:0x53C mapped:0x80679EC8
// Action handler for the fielder running to the ball: starts him on his route once his
// reaction delay is over, hands him to manual stick control after that, and stops a fielder
// who is not the chaser when the chaser is about to make the play.
void fn_3_3AE34(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 chaser;
    Fielder* c;

    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (f->unk1FF == 0) {
        f->unk201 = 0;
        if (g_FieldingLogic.unkB6 == idx && idx >= 6 && idx <= 8) {
            f->unk201 = 1;
        }
        f->unk1FF = 1;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) {
        return;
    }
    switch (fn_3_53130(idx)) {
    case 1:
        break;
    case 2:
        return;
    default:
        if (f->unk1FF == 1) {
            if (g_Ball.framesSinceHit == f->unk1D2) {
                fn_3_447C4(idx);
            }
            if (f->unk252 != 0) {
                fn_3_261E8(idx);
                f->unk1A2 = 0;
                f->unk1FF = 2;
            } else {
                fn_3_433E0(idx);
            }
            fn_3_3ACC0(idx);
        } else {
            if (f->unk1FF == 2) {
                g_FieldingLogic.unk139 = 0;
            }
            steerFielderWithStick(f);
            fn_3_3A584(idx);
        }
        break;
    }
    dropChaseAfterThrow(idx, f);
    releaseBaseIfFar(idx, f);
    chaser = g_FieldingLogic.unkB0;
    if (chaser == idx) {
        return;
    }
    c = &g_Fielders[chaser];
    if (g_Ball.framesSinceHit < lbl_3_data_484C.unk0) {
        return;
    }
    if (g_FieldingLogic.unk139 != 0) {
        return;
    }
    if ((c->unk256 == 1 && f->unk84[chaser] < 15.0f) || (c->unk252 != 0 && c->unk_25B == 0)) {
        stopFielder(idx);
    }
}

// .text:0x0003B370 size:0x3F4 mapped:0x8067A404
// Action handler for a fielder under manual control: steers it with the stick (unless the
// stick is locked), drops the chase once the ball is thrown or dead, and frees its base when
// it has moved more than 3 units away from it.
void fn_3_3B370(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_PIRANHA_PANIC && g_Minigame.GameMode_MiniGame != MINI_GAME_ID_STAR_DASH &&
        g_Ball.framesSinceHit <= 0) {
        return;
    }
    switch (fn_3_53130(idx)) {
    case 1:
        break;
    case 2:
        return;
    default:
        steerFielderWithStick(f);
        fn_3_3A584(idx);
        break;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        return;
    }
    dropChaseAfterThrow(idx, f);
    releaseBaseIfFar(idx, f);
}

// .text:0x0003B764 size:0x238 mapped:0x8067A7F8
// Decides whether the chasing fielder is about to take the ball (close enough to its next
// position and nearer home than its limit) and, if so, clears the loose-ball state.
static inline void updateBallTaker(void) {
    Fielder* f = &g_Fielders[g_FieldingLogic.unkB0];

    if (g_FieldingLogic.unkC4 >= 0) {
        g_Ball.fielderAboutToGetBall_hasBall = -1;
        return;
    }
    if (g_FieldingLogic.unkB0 < 0) {
        return;
    }
    if (g_Ball.looseBall_5FrameCountdown != 0) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == 0) {
        if (f->unk80 < 5.0f) {
            g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic.unkB0;
        } else {
            g_Ball.fielderAboutToGetBall_hasBall = -1;
        }
    } else if (dolsqrtf2((f->pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.x) *
                             (f->pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.x) +
                         (f->pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.z) *
                             (f->pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[1].pos.z)) <= f->unk74) {
        if (fn_3_9CE0(f->pos[0], f->pos[2]) < f->unkE8) {
            g_Ball.fielderAboutToGetBall_hasBall = g_FieldingLogic.unkB0;
        } else {
            g_Ball.fielderAboutToGetBall_hasBall = -1;
        }
    }
    if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        g_Ball.ballIsLooseInd_unused = 0;
        g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
        g_Ball.fielderBeingThrownTo = -1;
    }
}

void fn_3_3B764(void) {
    updateBallTaker();
}

// .text:0x0003B99C size:0x48 mapped:0x8067AA30

void fn_3_3B99C(void) {
    // Check MiniGame Mode (lbz r0, 0x1a2a(r3))
    if (g_Minigame.GameMode_MiniGame == 5) {
        return;
    }

    // Check Fielding Flags (lhz r0, 0x14a(r5))
    // rlwinm. r0, r0, 0, 23, 23 checks bit 0x100
    if (!(g_FieldingLogic.unk14A & 0x100)) {
        return;
    }

    // Update target values
    g_FieldingLogic.unk8C->unk2 = 2;
    g_FieldingLogic.unk8C->unk0 = lbl_3_bss_170[0];
}

// .text:0x0003B9E4 size:0x46C mapped:0x8067AA78
// Per-frame fielding entry point for a human-readable play: records the fielding side's stick
// angle history (20 frames) and buttons, runs the play set-up (frame 1) or the reaction and
// fielder AI, steps the fielders and keeps the chaser in sync with who holds the ball.
void fn_3_3B9E4(void) {
    InputStruct* inputs;
    s32 i;

    inputs = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    g_FieldingLogic.unkB6 = g_FieldingLogic.unkB0;
    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = lbl_3_bss_170[i - 1];
    }
    fn_3_A7EF8();
    if (ACTIVE_TUTORIAL) {
        inputs = &g_Practice.inputs[g_GameLogic.teamFielding];
    }
    lbl_3_bss_170[0] = inputs->controlStickAngle;
    if (lbl_3_bss_170[0] == -1) {
        for (i = 1; i < 20; i++) {
            lbl_3_bss_170[i] = -1;
        }
    }
    if (lbl_3_bss_170[1] >= 0 && lbl_3_bss_170[2] >= 0) {
        lbl_3_bss_16C = lbl_3_bss_170[0];
    } else {
        lbl_3_bss_16C = -1;
    }
    g_FieldingLogic.unk148 = inputs->buttonInput;
    g_FieldingLogic.unk14A = inputs->newButtonInput;
    g_FieldingLogic.unk14C = inputs->_08;
    if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_PIRANHA_PANIC && (g_FieldingLogic.unk14A & 0x100)) {
        g_FieldingLogic.unk8C->unk2 = 2;
        g_FieldingLogic.unk8C->unk0 = lbl_3_bss_170[0];
    }
    if (g_Ball.framesSinceHit > 0) {
        if (g_Ball.framesSinceHit == 1) {
            fn_3_34450();
        } else {
            if (g_Ball.framesSinceHit > 3) {
                fn_3_39EB0();
            }
            fn_3_57144();
        }
        updateFielders();
        if (g_Ball.ballState == 1) {
            g_FieldingLogic.unkB0 = g_Ball.fielderWBallIndex;
            g_FieldingLogic.unk139 = 0;
        } else if (g_Ball.ballState == 2 && g_FieldingLogic.unkC2 < 0) {
            g_FieldingLogic.unkB0 = -1;
        }
    }
}

// .text:0x0003BE50 size:0x358 mapped:0x8067AEE4
void fn_3_3BE50(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 t;
    f32 x;
    f32 z;

    if (f->unk1EC != 0) {
        return;
    }
    if (g_Ball.framesSinceThrowStarted == 5 && g_Ball.ballVelocity != 0.0f) {
        t = f->unk74 / g_Ball.ballVelocity;
        x = g_Ball.physicsSubstruct.velocity.x * t + g_Ball.AtBat_Contact_BallPos.x;
        z = g_Ball.physicsSubstruct.velocity.z * t + g_Ball.AtBat_Contact_BallPos.z;
        if (dolsqrtf2((f->pos[0] - x) * (f->pos[0] - x) + (f->pos[2] - z) * (f->pos[2] - z)) > f->unkE8) {
            f->unk1E9 = 1;
            setFielderTarget(f, x, z);
        }
    }
    fn_3_526DC(fielderIdx);
    if (f->unk1E9 != 0 && f->unk50 == 0.0f) {
        f->unk1E9 = 0;
    }
    if (g_Ball.fielderBeingThrownTo == fielderIdx) {
        fn_3_4E638();
    }
}

// .text:0x0003C1A8 size:0x78 mapped:0x8067B23C
void fn_3_3C1A8(s32 index) {
    Fielder* fielder = &g_Fielders[index];

    if (fielder->unk1EC != 0) {
        return;
    }
    if (fn_3_53130(index) != 0) {
        return;
    }

    fielder->unk50 = lbl_3_rodata_B20;
    fielder->unk1E3 = 1;
    fielder->unk1D5 = 0;
    fielder->prevPos[0] = fielder->pos[0];
    fielder->prevPos[2] = fielder->pos[2];
}

// .text:0x0003C220 size:0x50 mapped:0x8067B2B4


void fn_3_3C220(s32 index) {
    // 1. Force mulli r5, r3, 0x268 by calculating the offset first
    s32 offset = index * 0x268; 
    
    // 2. Define r31 as the base address + the pre-calculated offset
    // This anchors r31 and forces the lis r4 / addi r0 sequence for g_Fielders
    Fielder* fielder = (Fielder*)((u8*)g_Fielders + offset);
    
    // fn_3_53130 returns an int in r3, which is then used by cmpwi
    if (fn_3_53130(index) == 0) {
        // Use a local to ensure a single lfs f0 is used for both stores
        f32 val = lbl_3_rodata_B20;
        fielder->unk50 = val;
        fielder->unk68 = val;
    }
}




// .text:0x0003C270 size:0x214 mapped:0x8067B304
s32 fn_3_3C270(s32 idx) {
    sendFielderToHome(idx);
    return 1;
}

// .text:0x0003C484 size:0x110 mapped:0x8067B518
s32 fn_3_3C484(s32 fielderIdx) {
    return tryCoverNearBase(fielderIdx);
}

// .text:0x0003C594 size:0x5F8 mapped:0x8067B628
s32 fn_3_3C594(s32 fielderIdx) {
    return 0;
}

// .text:0x0003CB8C size:0x124 mapped:0x8067BC20
BOOL fn_3_3CB8C(s32 idx) {
    Fielder* f;

    if (g_Ball.AtBat_ContactResult > 1) {
        return FALSE;
    }
    if (g_Ball.hitWallInd != 0) {
        return FALSE;
    }
    if (g_FieldingLogic.unkBC >= 0) {
        return FALSE;
    }
    if (g_Ball.AtBat_ContactResult == 0) {
        if (g_Ball.landingSpotZoneAwayFromHome >= 1 && idx >= 6) {
            if (g_Ball.landingSpotAngle < 0x380 && idx == 6) {
                return FALSE;
            }
            if (g_Ball.landingSpotAngle > 0x480 && idx == 8) {
                return FALSE;
            }
            goto set;
        }
    } else if (idx >= 6 && idx == g_FieldingLogic.unkB8) {
        goto set;
    }
    return FALSE;
set:
    f = &g_Fielders[idx];
    if (idx != -1) {
        f->unk1D3 = 0x18;
        if (lbl_3_data_3C40.actions[0x18].unk0 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.actions[0x18].unk0;
        }
        g_FieldingLogic.unkBC = idx;
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
    g_FieldingLogic.unkBC = idx;
    return TRUE;
}

// .text:0x0003CCB0 size:0x654 mapped:0x8067BD44

static inline s32 tryOutfieldBackup(s32 fielderIdx) {
    if (g_Ball.AtBat_ContactResult > 1) {
        return 0;
    }
    if (g_Ball.hitWallInd != 0) {
        return 0;
    }
    if (g_FieldingLogic.unkBC >= 0) {
        return 0;
    }
    if (g_Ball.AtBat_ContactResult == 0) {
        if (g_Ball.landingSpotZoneAwayFromHome >= 1 && fielderIdx >= 6) {
            if (g_Ball.landingSpotAngle < 0x380 && fielderIdx == 6) {
                return 0;
            }
            if (g_Ball.landingSpotAngle > 0x480 && fielderIdx == 8) {
                return 0;
            }
            goto backup;
        }
    } else if (fielderIdx >= 6 && fielderIdx == g_FieldingLogic.unkB8) {
        goto backup;
    }
    return 0;
backup:
    if (fielderIdx != -1) {
        setFielderReadyAction(fielderIdx, 0x18);
        g_FieldingLogic.unkBC = fielderIdx;
    }
    g_FieldingLogic.unkBC = fielderIdx;
    return 1;
}

void fn_3_3CCB0(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 i;

    if (f->unk1EC != 0) {
        return;
    }
    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (g_Ball.deadBallReason != 0) {
        return;
    }
    if (g_FieldingLogic.unkC4 == 5 && f->unk18C == 5) {
        fn_3_3BE50(fielderIdx);
        return;
    }
    if (fielderIdx <= 5) {
        if (fn_3_3C594(fielderIdx) != 0) {
            return;
        }
        if (tryCoverNearBase(fielderIdx) != 0) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (fielderIdx == g_FieldingLogic.unkD0[i]) {
            f->unk18C = i;
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 1);
            }
            return;
        }
    }
    if (fielderIdx >= 6) {
        if (tryOutfieldBackup(fielderIdx) != 0) {
            return;
        }
        if (f->unk18C != 7) {
            startFielderChase(fielderIdx);
            return;
        }
    } else if (f->unk70 > 45.0f) {
        f->unk18C = fn_3_3D7D4(fielderIdx);
        f->unk1D7 = 2;
        if (fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0xE);
        }
        f->unk1D6 = 0xB;
        return;
    }
    if (f->unk1DE != 0) {
        sendFielderToHome(fielderIdx);
    } else {
        f->unk30 = 0.0f;
        f->unk34 = 0.0f;
        f->unk50 = 0.0f;
    }
}

// .text:0x0003D304 size:0x3A8 mapped:0x8067C398
void fn_3_3D304(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 x;
    f32 z;
    f32 offX;
    f32 offZ;

    if (f->unk20F != 0) {
        g_FieldingLogic.unk111 = 0;
        return;
    }
    if (f->unk210 != 0) {
        fn_3_251E4(fielderIdx);
        f->unk1EE = 0;
        return;
    }
    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (f->unk211 != 0) {
        fn_3_A96FC(fielderIdx);
        return;
    }
    if (f->unk1EE != 0) {
        fn_3_A9984(fielderIdx);
        return;
    }
    if (f->unk1EF != 0) {
        return;
    }
    if (f->unk203 != 0) {
        fn_3_2F574(fielderIdx);
        return;
    }
    if (g_Ball.fielderWBallIndex == fielderIdx && f->unk1EC == 0) {
        g_Ball.fielderWBallIndex = -1;
    }
    x = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].x;
    z = lbl_3_data_4290[g_d_GameSettings.StadiumID][g_GameLogic.awayTeamBattingInd_battingTeam].z;
    if (f->unk178 != g_GameLogic.Team_CaptainRosterLoc[g_GameLogic.teamFielding]) {
        fn_3_9F79C(lbl_3_data_4348[g_d_GameSettings.StadiumID][g_GameLogic.teamFielding], lbl_3_data_4300[fielderIdx].x,
                   lbl_3_data_4300[fielderIdx].z, &offX, &offZ);
        x += offX;
        z += offZ;
    }
    f->unk1D6 = 0xD;
    setFielderTarget(f, x, z);
    fn_3_526DC(fielderIdx);
    if (f->unk68 <= 0.5f) {
        if (fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0);
        }
        f->unk1FA = 1;
    }
    if (fielderIdx == g_Ball.fielderWBallIndex) {
        g_FieldingLogic.unkC4 = -1;
    }
}

// .text:0x0003D6AC size:0x128 mapped:0x8067C740
void fn_3_3D6AC(s32 idx) {
    Fielder *temp_r31;
    s32 temp_r30;

    temp_r30 = idx;
    temp_r31 = &g_Fielders[temp_r30];
    if ((fn_3_53130(idx) == 0) && ((u8) temp_r31->unk1EC == 0)) {
        temp_r31->unk50 = 0.0f;
        temp_r31->unk1E3 = 1;
        temp_r31->unk1D5 = 0;
        temp_r31->prevPos[0] = temp_r31->pos[0];
        temp_r31->prevPos[2] = temp_r31->pos[2];
        if (g_Ball.ballState == 0) {
            if (temp_r30 == 6) {
                if (g_Ball.ballAngleFromHome < 0x400) goto finish;
                if (g_Ball.ballAngleFromHome < 0xC00) goto action;
                goto finish;
            }
            if (temp_r30 == 8) {
                if (g_Ball.ballAngleFromHome < 0x400) goto action;
                if (g_Ball.ballAngleFromHome < 0xC00) goto finish;
            }
        }
        {
        action:
            if (temp_r30 != -1) {
                temp_r31->unk1D3 = 9;
                if ((s32) lbl_3_data_3C40.actions[9].unk0 >= 0) {
                    g_FieldingLogic.unk_F8[temp_r30] = (s8) lbl_3_data_3C40.actions[9].unk0;
                }
                temp_r31->unk1D5 = 0;
                temp_r31->unk1D6 = 0;
                temp_r31->unk1A4 = 0;
                temp_r31->unk1AC = 0;
                temp_r31->unk1FF = 0;
            }
        }
finish:
        temp_r31->unk1F0 = 1;
    }
}

// .text:0x0003D7D4 size:0x3A4 mapped:0x8067C868
// Picks a backup spot (10 to 13) for a fielder from the side of the field it is on and which
// base it is nearer to, moving to the neighbouring spot when another infielder holds spot 10.
s32 fn_3_3D7D4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 spot;
    s32 i;

    if (f->pos[0] > 0.0f) {
        if (f->unkA8[2] > f->unkA8[1]) {
            spot = 10;
        } else {
            spot = 11;
        }
    } else if (f->unkA8[2] > f->unkA8[3]) {
        spot = 13;
    } else {
        spot = 12;
    }
    if (spot == 10) {
        for (i = 0; i < 6; i++) {
            if (i != idx && g_Fielders[i].unk18C == 10) {
                spot = 11;
            }
        }
    } else if (spot == 11) {
        for (i = 0; i < 6; i++) {
            if (i != idx && g_Fielders[i].unk18C == 10) {
                spot = 12;
            }
        }
    } else if (spot == 12) {
        for (i = 0; i < 6; i++) {
            if (i != idx && g_Fielders[i].unk18C == 10) {
                spot = 11;
            }
        }
    } else if (spot == 13) {
        for (i = 0; i < 6; i++) {
            if (i != idx && g_Fielders[i].unk18C == 10) {
                spot = 12;
            }
        }
    }
    return spot;
}

// .text:0x0003DB78 size:0x7D4 mapped:0x8067CC0C

void fn_3_3DB78(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s16 state;
    f32 ox;
    f32 oz;

    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (g_Ball.homeRunClassification != 0 && fielderIdx <= 1) {
        return;
    }
    state = f->unk18C;
    if (state == 5) {
        if (g_FieldingLogic.unkC4 == 5) {
            fn_3_3BE50(fielderIdx);
            fn_3_A7C88();
            if (g_Ball.fielderBeingThrownTo == fielderIdx) {
                fn_3_4E638();
            }
            return;
        }
        ox = oz = 2.0f;
        if (f->pos[0] < 0.0f) {
            ox = -2.0f;
        }
        if (f->pos[2] < lbl_3_data_4444[4].z) {
            oz = -2.0f;
        }
        if (g_FieldingLogic.unk101[4] != 0 && f->unk50 <= 0.03f) {
            stopFielder(fielderIdx);
            return;
        }
        setFielderTarget(f, lbl_3_data_4444[4].x + ox, lbl_3_data_4444[4].z + oz);
        fn_3_526DC(fielderIdx);
        if (f->unk68 < 3.0f) {
            g_FieldingLogic.unk101[4] = 1;
            f->unk68 = 0.0f;
            f->unk1D6 = 8;
        } else {
            g_FieldingLogic.unk101[4] = 0;
            f->unk1D6 = 0xB;
        }
    } else if (state == 7) {
        setFielderTargetIdx(fielderIdx, lbl_3_data_44B4[fielderIdx + 2].x, lbl_3_data_44B4[fielderIdx + 2].z);
        fn_3_526DC(fielderIdx);
        if (f->unk68 == 0.0f && fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0);
        }
    } else if (state >= 8 && state <= 13) {
        setFielderTargetIdx(fielderIdx, lbl_3_data_4484[state - 8].x, lbl_3_data_4484[state - 8].z);
        fn_3_526DC(fielderIdx);
        if (f->unk68 == 0.0f && fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0);
        }
    } else if (state == 14) {
        if (f->unk1DE == 0) {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0);
            }
            f->unk18C = -1;
        } else {
            fn_3_526DC(fielderIdx);
        }
    } else if (state == 15) {
        fn_3_526DC(fielderIdx);
        if (f->unk68 == 0.0f && fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0);
        }
    }
}

// .text:0x0003E34C size:0x11C mapped:0x8067D3E0
void fn_3_3E34C(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (f->unk19C >= 1) {
        if (f->unk1C5 != 0) {
            if (idx != -1) {
                f->unk1D3 = 0x12;
                if (lbl_3_data_3C40.unk90 >= 0) {
                    g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unk90;
                }
                f->unk1D5 = 0;
                f->unk1D6 = 0;
                f->unk1A4 = 0;
                f->unk1AC = 0;
                f->unk1FF = 0;
            }
        } else {
            clearFielderAction(idx);
        }
    } else if (g_FieldingLogic.unk11C != 0) {
        clearFielderAction(idx);
    }
}

// Clears every fielder's base assignment, then gives each of the four bases to the nearest
// unassigned infielder (action 1).
static inline void assignBaseCovers(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    f32 min;

    for (i = 0; i < 9; i++) {
        g_Fielders[i].unk18C = -1;
        g_Fielders[i].unk1D7 = 0;
    }
    for (i = 0; i < 5; i++) {
        g_FieldingLogic.unkD0[i] = -1;
        g_FieldingLogic.unk101[i] = 0;
    }
    for (j = 0; j < 4; j++) {
        min = 9999.9f;
        for (k = 0; k < 6; k++) {
            if (g_FieldingLogic.unk_F8[k] == 0 && g_Fielders[k].unkA8[j] < min) {
                min = g_Fielders[k].unkA8[j];
                best = k;
            }
        }
        g_Fielders[best].unk18C = j;
        g_Fielders[best].unk1D7 = 1;
        if (best != -1) {
            setFielderReadyAction(best, 1);
        }
        g_FieldingLogic.unkD0[j] = best;
    }
}

// .text:0x0003E468 size:0x228 mapped:0x8067D4FC
/* FAKEMATCH: same body as assignBaseCovers; as a wrapper of the inline it does not match
 * (twin problem, see the unit notes). */
void fn_3_3E468(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    f32 min;

    for (i = 0; i < 9; i++) {
        g_Fielders[i].unk18C = -1;
        g_Fielders[i].unk1D7 = 0;
    }
    for (i = 0; i < 5; i++) {
        g_FieldingLogic.unkD0[i] = -1;
        g_FieldingLogic.unk101[i] = 0;
    }
    for (j = 0; j < 4; j++) {
        min = 9999.9f;
        for (k = 0; k < 6; k++) {
            if (g_FieldingLogic.unk_F8[k] == 0 && g_Fielders[k].unkA8[j] < min) {
                min = g_Fielders[k].unkA8[j];
                best = k;
            }
        }
        g_Fielders[best].unk18C = j;
        g_Fielders[best].unk1D7 = 1;
        if (best != -1) {
            setFielderReadyAction(best, 1);
        }
        g_FieldingLogic.unkD0[j] = best;
    }
}

// .text:0x0003E690 size:0x4DC mapped:0x8067D724
// Fielder assignment for a ball already in flight: the fielder who reaches where the ball will
// be in 60 frames soonest (frames, with penalties for covering a base, throwing or recovering)
// chases it; the rest are given bases to cover. The pick is not initialised (original bug).
void fn_3_3E690(void) {
    s32 chaser;
    s32 i;
    s32 best = 9999;
    Fielder* f;
    s32 frames;
    s32 cost;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        frames = fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x,
                                      g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z);
        cost = frames;
        if (f->unk1D3 == 2) {
            cost = frames - 15;
        }
        if (f->unk18C >= 0 && f->unk18C <= 3) {
            cost += 30;
        }
        if (f->unk210 != 0) {
            cost += f->unk1C0;
        } else if (f->unk212 == 3) {
            cost += 90;
        }
        if (f->unk20F != 0) {
            cost += f->unk1BA;
        }
        if (g_Ball.ballZoneAwayFromHome >= 3 && i <= 5) {
            cost += 30;
        }
        if (cost < best) {
            chaser = i;
            best = cost;
        }
    }
    readyFielderIfValid(chaser, 3);
    fn_3_4EFC8(chaser, 0);
    g_Fielders[chaser].unk1DC = 4;
    assignBaseCovers();
    g_FieldingLogic.unkBE = -1;
}

// .text:0x0003EB6C size:0x4C8 mapped:0x8067DC00
// Fielder assignment for a fly ball: the fielder who reaches the landing spot soonest (frames,
// with penalties for covering a base, standing short of the landing distance, or being an
// infielder on a deep ball) chases it; the rest are given bases to cover. The pick is not
// initialised (original bug).
void fn_3_3EB6C(void) {
    s32 chaser;
    s32 i;
    s32 best = 9999;
    Fielder* f;
    s32 frames;
    s32 cost;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        frames = fielderFramesToReach(f, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                      g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z);
        cost = frames;
        if (f->unk1D3 == 2) {
            cost = frames - 15;
        }
        if (f->unk18C >= 0 && f->unk18C <= 3) {
            cost += 30;
        }
        if (g_Ball.someCollisionInd == 0 && 5.0f + f->unk70 < g_Ball.physicsSubstruct.hitLandingSpotDistFromHome) {
            cost += 30;
        }
        if (g_Ball.ballZoneAwayFromHome >= 3 && i <= 5) {
            cost += 15;
        }
        if (cost < best) {
            chaser = i;
            best = cost;
        }
    }
    readyFielderIfValid(chaser, 3);
    fn_3_4EFC8(chaser, 0);
    g_Fielders[chaser].unk1DC = 0;
    assignBaseCovers();
    g_FieldingLogic.unkBE = -1;
}

// .text:0x0003F034 size:0xF0 mapped:0x8067E0C8
void fn_3_3F034(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_FieldingLogic.unk_F8[i] = 0;
        clearFielderAction(i);
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic.unkD0[i] = -1;
        g_FieldingLogic.unk101[i] = 0;
    }
    g_FieldingLogic.unkBC = -1;
    g_FieldingLogic.unkBE = -1;
    g_FieldingLogic.unkC2 = -1;
    if (g_Ball.AtBat_ContactResult == 0 && g_Ball.hangtimeOfHit > 45) {
        fn_3_3EB6C();
    } else {
        fn_3_3E690();
    }
}

static inline void readyForLineDriveAtPitcher(void) {
    setFielderReadyAction(0, 0x14);
    if ((g_Fielders[3].unk182 + g_Fielders[5].unk182) / 2 > g_Ball.Hit_HorizontalAngle) {
        setFielderReadyAction(3, 3);
    } else {
        setFielderReadyAction(5, 3);
    }
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x0003F124 size:0x128 mapped:0x8067E1B8
void fn_3_3F124(void) {
    readyForLineDriveAtPitcher();
}

// .text:0x0003F24C size:0x514 mapped:0x8067E2E0
// Readies the fielders (action 3) for a ball put in play on the ground, from its horizontal
// angle (mirrored for a ball hit backwards) and how deep it lands: the catcher straight ahead,
// otherwise the infielders on that side, moving outward as the landing spot gets deeper.
void fn_3_3F24C(void) {
    s16 vertical = g_Ball.Hit_VerticalAngle;
    s16 angle = g_Ball.Hit_HorizontalAngle;

    if (vertical >= 0x400 && vertical <= 0xC00) {
        angle += 0x800;
        if (angle > 0x1000) {
            angle -= 0x1000;
        }
    }
    if (angle > 0xA00 && angle < 0xE00) {
        readyFielderIfValid(1, 3);
    } else if (angle >= 0xE00 || angle < 0x200) {
        if (vertical > 0x800) {
            readyFielderIfValid(2, 3);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
            readyFielderIfValid(1, 3);
            readyFielderIfValid(2, 3);
        } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
            readyFielderIfValid(2, 3);
            readyFielderIfValid(3, 3);
        } else {
            readyFielderIfValid(3, 3);
            readyFielderIfValid(8, 3);
        }
    } else if (vertical > 0x800) {
        readyFielderIfValid(4, 3);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 10.0f) {
        readyFielderIfValid(1, 3);
        readyFielderIfValid(4, 3);
    } else if (g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z < 20.0f) {
        readyFielderIfValid(4, 3);
        readyFielderIfValid(5, 3);
    } else {
        readyFielderIfValid(5, 3);
        readyFielderIfValid(6, 3);
    }
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x0003F760 size:0x590 mapped:0x8067E7F4
// Readies the fielders (action 3) for a bunt-like ball near the plate: the pitcher, the catcher
// (unless a runner is nearly home and the catcher's catch point is over 5 units from the plate)
// and the corner or middle infielder on the ball's side who reaches its path in time (frames).
// Non-matching: registers only (g_Ball base r6 for r7, middle / corner r7 / r8 for r8 / r9, the
// right side's g_Fielders base r3 for r6).
void fn_3_3F760(void) {
    readyFielderIfValid(0, 3);
    if (g_Fielders[1].unk_0x1DA == 0) {
        if (g_Runners[3].runnerOnFieldOrOutOrScored == 1 && g_Runners[3].runningDirectionCode == 1 &&
            g_Runners[3].fractionalBasesRan >= 3.25f && g_Fielders[1].unk186 > 0) {
            if (dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.x * g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.x +
                          g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.z * g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[1].unk186].pos.z) < 5.0f) {
                readyFielderIfValid(1, 3);
            }
        } else {
            readyFielderIfValid(1, 3);
        }
    }
    if (g_Ball.Hit_HorizontalAngle < 0x400) {
        if (g_Fielders[2].unk_0x1DA == 0) {
            s16 middle = g_Fielders[3].unk186;
            s16 corner = g_Fielders[2].unk186;


            if (middle - 15 < corner) {
                if (g_Fielders[0].unk186 - middle < 120) {
                    readyFielderIfValid(3, 3);
                }
            } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[corner].pos.z < lbl_3_data_4444[1].z) {
                if (g_Fielders[0].unk186 - corner < 80) {
                    readyFielderIfValid(2, 3);
                }
            } else if (g_Fielders[0].unk186 - middle < 120) {
                readyFielderIfValid(3, 3);
            }
        } else if (g_Fielders[3].unk_0x1DA == 0) {
            if (g_Fielders[0].unk186 - g_Fielders[3].unk186 < 120) {
                readyFielderIfValid(3, 3);
            }
        }
    } else if (g_Fielders[4].unk_0x1DA == 0) {
        s16 middle = g_Fielders[5].unk186;
        s16 corner = g_Fielders[4].unk186;


        if (middle - 15 < corner) {
            if (g_Fielders[0].unk186 - middle < 120) {
                readyFielderIfValid(5, 3);
            }
        } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[corner].pos.z < lbl_3_data_4444[1].z) {
            if (!(g_Runners[2].runnerOnFieldOrOutOrScored == 1 && corner > 0) &&
                g_Fielders[0].unk186 - corner < 80) {
                readyFielderIfValid(4, 3);
            }
        } else if (g_Fielders[0].unk186 - middle < 120) {
            readyFielderIfValid(5, 3);
        }
    } else if (g_Fielders[5].unk_0x1DA == 0) {
        if (g_Fielders[0].unk186 - g_Fielders[5].unk186 < 120) {
            readyFielderIfValid(5, 3);
        }
    }
}

/* FAKEMATCH: the Fielder pointer local keeps this g_Fielders base apart from the caller's. */
static inline s32 fielderAngleGap(s32 idx, s32 angle) {
    Fielder* f = &g_Fielders[idx];

    return __abs(angle - f->unk182);
}

// .text:0x0003FCF0 size:0x5B8 mapped:0x8067ED84
// Readies the infielders (action 3) for a ground ball from its horizontal angle (or, with
// useLandingSpot set, the angle of its landing spot): the pair whose sector between the
// infielders' own angles it falls in, plus the pitcher (action 4) up the middle. A low, short
// ball in front of a free pitcher is handled as a bunt.
void fn_3_3FCF0(s32 useLandingSpot) {
    s16 third;
    s16 shortstop;
    s16 second;
    s16 first;
    s32 angle = g_Ball.Hit_HorizontalAngle;

    if (useLandingSpot != 0) {
        angle = fn_3_9FB8C(g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                           g_Ball.physicsSubstruct.hitLandingSpotDistFromHome);
    }
    third = g_Fielders[2].unk182;
    shortstop = g_Fielders[3].unk182;
    second = g_Fielders[4].unk182;
    first = g_Fielders[5].unk182;
    if (g_Fielders[0].unk_0x1DA == 0 && g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 25.0f &&
        g_Ball.maxYOfHit < 8.0f) {
        fn_3_3F760();
    } else if (angle < third + (shortstop - third) / 5) {
        readyFielderIfValid(2, 3);
        readyFielderIfValid(3, 3);
    } else if (angle < (third + shortstop) / 2) {
        readyFielderIfValid(2, 3);
        readyFielderIfValid(3, 3);
    } else if (angle < shortstop + (first - shortstop) / 3) {
        readyFielderIfValid(3, 3);
        if (angle > g_Fielders[0].unk182 - 0x40) {
            readyFielderIfValid(0, 4);
        }
    } else if (angle < shortstop + (first - shortstop) / 3 * 2) {
        s32 shortstopGap;
        s32 firstGap;

        readyFielderIfValid(0, 4);
        shortstopGap = fielderAngleGap(3, angle);
        firstGap = fielderAngleGap(5, angle);
        if (shortstopGap < firstGap) {
            readyFielderIfValid(3, 3);
        } else {
            readyFielderIfValid(5, 3);
        }
    } else if (angle < first + (second - first) / 3) {
        readyFielderIfValid(5, 3);
        if (angle < g_Fielders[0].unk182 + 0x40) {
            readyFielderIfValid(0, 4);
        }
    } else if (angle < first + (second - first) / 3 * 2) {
        readyFielderIfValid(4, 3);
        readyFielderIfValid(5, 3);
    } else {
        readyFielderIfValid(4, 3);
        readyFielderIfValid(5, 3);
    }
}

// .text:0x000402A8 size:0x95C mapped:0x8067F33C
// Readies the fielders (action 3) for a low ball in play. A short or high ball with an infielder
// free goes to the catcher, the pitcher or one infielder by the landing spot's angle; otherwise
// two outfielders and the infielder on that side when an outfielder is free, else the infield
// routine. freeMask has bit 3 * i set for each fielder i who is free.
void fn_3_402A8(void) {
    s32 i;
    s32 angle;
    s32 infieldFree;
    u32 freeMask;
    f32 shortstopDist;
    f32 firstDist;

    /* FAKEMATCH: the gotos below let a ball past every infield sector fall through to the
     * outfield choice while each infield pick jumps to the shared tail. */
    freeMask = 0;
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk1DB == 0) {
            freeMask |= 1 << (i * 3);
        }
    }
    infieldFree = freeMask & 0x9249;
    if ((infieldFree != 0 && g_Ball.landingSpotZoneAwayFromHome <= 1 && g_Ball.maxYOfHit >= 8.0f) ||
        ((g_Fielders[0].unk1DB == 0 || g_Fielders[1].unk1DB == 0) &&
         g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 16.0f)) {
        angle = fn_3_9FB8C(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
        if (g_Fielders[1].unk1DB == 0 &&
            (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 7.0f || (angle > 0xA00 && angle < 0xE00))) {
            readyFielderIfValid(1, 3);
            goto done;
        } else if ((g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 22.0f && angle > 0x300 && angle < 0x500) ||
                   (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 24.0f && angle > 0x300 && angle < 0x500 &&
                    (freeMask & 1)) ||
                   (g_Ball.physicsSubstruct.hitLandingSpotDistFromHome < 15.5f && angle > 0x200 && angle < 0x600)) {
            readyFielderIfValid(0, 3);
            goto done;
        } else if (angle < 0x2C0) {
            readyFielderIfValid(2, 3);
            goto done;
        } else if (angle < 0x400) {
            readyFielderIfValid(3, 3);
            goto done;
        } else if (angle < 0x540) {
            readyFielderIfValid(5, 3);
            goto done;
        } else if (angle < 0x800) {
            readyFielderIfValid(4, 3);
            goto done;
        }
    }
    if (freeMask & 0x1240000) {
        fn_3_9FB8C(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z);
        if (g_Ball.Hit_HorizontalAngle < 0x3C0) {
            readyFielderIfValid(8, 3);
            readyFielderIfValid(7, 3);
            readyFielderIfValid(3, 3);
        } else if (g_Ball.Hit_HorizontalAngle > 0x440) {
            readyFielderIfValid(6, 3);
            readyFielderIfValid(7, 3);
            readyFielderIfValid(5, 3);
        } else {
            readyFielderIfValid(6, 3);
            readyFielderIfValid(7, 3);
            readyFielderIfValid(8, 3);
            shortstopDist = dolsqrtf2((g_Fielders[3].pos[0] - g_Ball.landingSpotLocation.x) * (g_Fielders[3].pos[0] - g_Ball.landingSpotLocation.x) +
                                      (g_Fielders[3].pos[2] - g_Ball.landingSpotLocation.z) * (g_Fielders[3].pos[2] - g_Ball.landingSpotLocation.z));
            firstDist = dolsqrtf2((g_Fielders[5].pos[0] - g_Ball.landingSpotLocation.x) * (g_Fielders[5].pos[0] - g_Ball.landingSpotLocation.x) +
                                  (g_Fielders[5].pos[2] - g_Ball.landingSpotLocation.z) * (g_Fielders[5].pos[2] - g_Ball.landingSpotLocation.z));
            if (g_Ball.landingSpotZoneAwayFromHome < 3 || !(g_Ball.maxYOfHit >= 8.0f)) {
                if (shortstopDist < firstDist) {
                    readyFielderIfValid(3, 3);
                } else {
                    readyFielderIfValid(5, 3);
                }
            }
        }
    } else {
        fn_3_3FCF0(infieldFree);
    }
done:
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_4A124();
}

// .text:0x00040C04 size:0x150 mapped:0x8067FC98

void fn_3_40C04(void) {
    s32 i;

    for (i = 2; i < 6; i++) {
        if (g_Fielders[i].unk1DD == 2) {
            readyFielderIfValid(i, 3);
            break;
        }
    }
    if (i == 2) {
        readyFielderIfValid(3, 3);
    }
    if (i == 4) {
        readyFielderIfValid(5, 3);
    }
    fn_3_40D88();
}

// .text:0x00040D54 size:0x34 mapped:0x8067FDE8

void fn_3_40D54(void) {
    fn_3_49F40(6, 7);
    fn_3_49F40(8, 6);
}

// .text:0x00040D88 size:0x424 mapped:0x8067FE1C
// Readies the outfielders (action 3) for a ball in play: all three when both corner
// outfielders (or the centre fielder) are free, otherwise the centre fielder plus the free
// corner, or the corner on the ball's side of the centre fielder.
void fn_3_40D88(void) {
    if (g_Fielders[8].unk1DB == 0 && g_Fielders[6].unk1DB == 0) {
        readyFielderIfValid(6, 3);
        readyFielderIfValid(7, 3);
        readyFielderIfValid(8, 3);
    } else if (g_Fielders[8].unk1DB == 0) {
        readyFielderIfValid(8, 3);
        readyFielderIfValid(7, 3);
    } else if (g_Fielders[6].unk1DB == 0) {
        readyFielderIfValid(6, 3);
        readyFielderIfValid(7, 3);
    } else if (g_Fielders[7].unk1DB == 0) {
        readyFielderIfValid(6, 3);
        readyFielderIfValid(7, 3);
        readyFielderIfValid(8, 3);
    } else if (g_Fielders[7].unk182 > g_Ball.Hit_HorizontalAngle) {
        readyFielderIfValid(8, 3);
        readyFielderIfValid(7, 3);
    } else {
        readyFielderIfValid(6, 3);
        readyFielderIfValid(7, 3);
    }
    fn_3_4C9C8();
    fn_3_47778();
    fn_3_40D54();
}

// .text:0x000411AC size:0x628 mapped:0x80680240
// Start of a ball in play: refreshes every fielder's angle, distance from home and distance to
// the landing spot, runs the per-fielder set-up, then picks the ready routine from the ball's
// class and from which fielders are in states 1 to 3 (three mask bits per fielder).
void fn_3_411AC(void) {
    s32 i;
    s32 a;
    Fielder* f;
    u64 mask = 0;

    g_FieldingLogic.unk123 = 0;
    if (g_Scores.threshold <= g_Scores.highscore && g_Scores.unkAD != 0 &&
        g_Scores.team[0].score == g_Scores.team[1].score &&
        g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0 && g_Strikes.unk_C <= 1 &&
        (g_RunningLogic.basesOccupied & 0x1000) &&
        fn_3_B7E10(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z) != 0 &&
        fn_3_B7D6C(g_Ball.landingSpotLocation.x, g_Ball.landingSpotLocation.z) == 0 &&
        g_Ball.physicsSubstruct.hitLandingSpotDistFromHome > 60.0f) {
        g_FieldingLogic.unk123 = 1;
    }
    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (i == 1) {
            f->unk182 = 0x400;
        } else if (f->pos[0] == 0.0f) {
            f->unk182 = 0x400;
        } else {
            a = 2048.0f * (f32)atan2(f->pos[2], f->pos[0]) / 3.1415927f;
            if (a < 0) {
                a += 0x800;
            }
            f->unk182 = a;
        }
        f->unk70 = dolsqrtf2(f->pos[0] * f->pos[0] + f->pos[2] * f->pos[2]);
        f->unk80 = dolsqrtf2((g_Ball.landingSpotLocation.x - f->pos[0]) * (g_Ball.landingSpotLocation.x - f->pos[0]) +
                             (g_Ball.landingSpotLocation.z - f->pos[2]) * (g_Ball.landingSpotLocation.z - f->pos[2]));
        if (i == 1) {
            fn_3_4F504(1);
        } else {
            fn_3_4FB34(i);
        }
        if (f->unk1DD == 1) {
            mask |= 4 << (i * 3);
        } else if (f->unk1DD == 2) {
            mask |= 2 << (i * 3);
        } else if (f->unk1DD == 3) {
            mask |= 1 << (i * 3);
        }
    }
    if (g_Ball.lineDriveThroughPitcherInd != 0) {
        readyForLineDriveAtPitcher();
    } else if (g_Ball.hitClassification3 == 7 || g_Ball.hitClassification3 == 8) {
        fn_3_3F24C();
    } else if ((mask & 0x3FFFF) == 0) {
        if (g_Ball.maxYOfHit < 4.0f) {
            fn_3_402A8();
        } else {
            fn_3_40D88();
        }
    } else if ((mask & 0x2DB6D) != 0) {
        fn_3_402A8();
    } else if ((mask & 0x12480) != 0) {
        fn_3_40C04();
    } else if ((mask & 2) != 0) {
        fn_3_402A8();
    }
}

// .text:0x000417D4 size:0x1A8 mapped:0x80680868
void fn_3_417D4(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.x - f->pos[0]) *
                      (g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.x - f->pos[0]) +
                  (g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.z - f->pos[2]) *
                      (g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.z - f->pos[2])) < 0.7f &&
        f->unk1DD == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[10].pos.y > f->unkF4) {
        f->unk198 = 0;
        stopFielder(idx);
    }
}

// .text:0x0004197C size:0x3FC mapped:0x80680A10
// Sends the fielder nearest to where the ball will be in 90 frames after it (action 0x12),
// releasing any base he was covering. With arg0 == 1 a fielder already moving within 3 units
// of that spot takes it at once. Chasers get a 5-unit preference, state-4 fielders 3 units.
void fn_3_4197C(s32 arg0) {
    f32 best = 999.9f;
    s32 bestIdx;
    s32 i;
    Fielder* f;
    f32 dist;
    f32 score;

    /* Non-matching: registers only in effect (133 lines, one rename). The target keeps bestIdx
     * in r7 and uses r0 for temporaries; here the never-initialised bestIdx takes r0. The target
     * also loads 999.9f straight from its literal while this build goes through `addi`. Tried:
     * three declaration orders, locals for the 90-frame position. */
    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        dist = dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.x - f->pos[0]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.x - f->pos[0]) +
                         (g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.z - f->pos[2]) * (g_Ball.physicsSubstruct.futureCoordsAndDist[90].pos.z - f->pos[2]));
        score = dist;
        if (arg0 == 1 && f->unk19C != 0 && f->unk_0x1E0 != 1 && f->unk_0x1E0 != 2 &&
            dist < 3.0f) {
            readyFielderIfValid(i, 0x12);
            fn_3_43038(i);
            return;
        }
        if (g_FieldingLogic.unk_F8[i] == 4) {
            score -= 3.0f;
        }
        if (g_FieldingLogic.unk_F8[i] == 1) {
            if (best > score - 5.0f) {
                best = score;
                bestIdx = i;
            }
        } else if (best > score) {
            bestIdx = i;
            best = score;
        }
    }
    f = &g_Fielders[bestIdx];
    if (f->unk18C != 0) {
        releaseFielderBase(bestIdx);
    }
    readyFielderIfValid(bestIdx, 0x12);
    fn_3_43038(bestIdx);
}

// .text:0x00041D78 size:0x304 mapped:0x80680E0C
// TRUE when one of the nine fielders is in action 2, 3, 4 or 0x12.
static inline s32 anyFielderThrowing(void) {
    s32 i;
    s32 result = 0;
    u8 action;
    Fielder* f = g_Fielders;

    for (i = 0; i < 9; f++, i++) {
        action = f->unk1D3;
        /* FAKEMATCH: (u8)(action - 3) <= 1 is `action == 3 || action == 4`; written with ==, the
         * compiler folds 2 into the same range test, which the target keeps separate. */
        if (action == 2 || (u8)(action - 3) <= 1 || action == 0x12) {
            result = 1;
            break;
        }
    }
    return result;
}

// While the ball is live (and, on a throw, more than 5 units past its planned distance with
// nobody receiving), calls fn_3_4197C(0) unless a fielder is chasing or throwing.
void fn_3_41D78(void) {
    s32 chasing = 0;
    s32 i;

    if (g_Ball.deadBallReason != 0) {
        return;
    }
    if (g_Ball.AtBat_ContactResult == -1) {
        return;
    }
    if (g_Ball.ballState == 1) {
        return;
    }
    if (g_FieldingLogic.unk13F != 0) {
        return;
    }
    if (g_Ball.ballState == 2) {
        if (g_Ball.framesUntilThrowReachesDest > 0 && g_Ball.fielderBeingThrownTo >= 0) {
            return;
        }
        if (!(dolsqrtf2((g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) *
                          (g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                      (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z) *
                          (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z)) >
              5.0f + g_Ball.throwDistance)) {
            return;
        }
    }
    for (i = 0; i < 9; i++) {
        if (g_FieldingLogic.unk_F8[i] == 1 || g_FieldingLogic.unk_F8[i] == 7) {
            chasing = 1;
            break;
        }
    }
    if (!chasing) {
        fn_3_4197C(0);
        return;
    }
    if (!anyFielderThrowing()) {
        fn_3_4197C(0);
    }
}

// .text:0x0004207C size:0x7D4 mapped:0x80681110
void fn_3_4207C(s32 idx) {
    return;
}

// .text:0x00042850 size:0x1B0 mapped:0x806818E4
void fn_3_42850(s32 fielderIdx) {
    setFielderTargetIdx(fielderIdx, g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z);
}

// .text:0x00042A00 size:0x1D0 mapped:0x80681A94

void fn_3_42A00(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 x;
    f32 z;
    f32 dz;
    f32 dx;

    x = g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x;
    z = g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z;
    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
    } else {
        f->unk64 = atan2(dz, dx);
        f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    }
    f->unk1D9 = 1;
    if (f->unk184 <= 1) {
        f->unk1DC = 5;
    }
}

// .text:0x00042BD0 size:0x10C mapped:0x80681C64
void fn_3_42BD0(s32 fielderIndex) {
    Fielder* self = &g_Fielders[fielderIndex];
    s32 i;

    if (fielderIndex >= 6 && g_Ball.ballState == 0) {
        if (self->unk70 < g_Ball.ballDistanceFromHome) {
            fn_3_43038(fielderIndex);
            return;
        }
        for (i = 6; i < 9; i++) {
            if (i != fielderIndex && g_Fielders[i].unk1DC == 3 && g_Fielders[i].unk17E <= self->unk17E && g_Fielders[i].unk17E < 90) {
                fn_3_43038(fielderIndex);
                return;
            }
        }
    }
}

// .text:0x00042CDC size:0x35C mapped:0x80681D70
void fn_3_42CDC(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 x;
    f32 z;

    f->unk28 = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
    f->unk2C = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
    if (f->unk18A != 0) {
        fn_3_50DD8(fielderIdx, &x, &z, 1);
        setFielderTarget(f, x, z);
        f->unk20 = x;
        f->unk24 = z;
    } else {
        setFielderTargetIdx(fielderIdx, f->unk28, f->unk2C);
    }
}

// .text:0x00043038 size:0x3A8 mapped:0x806820CC

void fn_3_43038(s32 fielderIndex) {
    Fielder* f = &g_Fielders[fielderIndex];
    s32 frames;
    s32 i;

    f->unk1DC = 4;
    frames = 0;
    i = 5;
    while (i <= 120) {
        if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > 2.5f) {
            i++;
            continue;
        }
        frames = fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x,
                                      g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z);
        if (frames < i) {
            f->unk184 = i;
            goto found;
        }
        i += 5;
    }
    f->unk184 = 120;
found:
    setFielderTarget(f, g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x,
                     g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z);
    if (f->unk184 >= 120) {
        f->unk17E = 120;
    } else {
        f->unk17E = frames;
    }
}

// .text:0x000433E0 size:0x13E4 mapped:0x80682474
static inline void aimAtBallFuture(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    setFielderTargetIdx(idx, g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x,
                        g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z);
    if (f->unk184 <= 1) {
        f->unk1DC = 5;
    }
}

static inline void aimAtBall(s32 idx) {
    setFielderTargetIdx(idx, g_Ball.AtBat_Contact_BallPos.x, g_Ball.AtBat_Contact_BallPos.z);
}

void fn_3_433E0(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 x;
    f32 z;
    f32 dist;
    f32 step;
    f32 v;

    if (g_Ball.ballBounceState == 3) {
        fn_3_43038(fielderIdx);
    }
    v = g_Ball.ballVelocity;
    if (v < 0.05f && g_Ball.ballState != 0 && g_Ball.ballState != 1) {
        if (g_Ball.AtBat_ContactResult != 0) {
            f->unk1DC = 5;
        }
    } else if (v < 0.1f && g_Ball.ballZoneAwayFromHome >= 3 && g_Ball.AtBat_ContactResult >= 1 &&
               g_Ball.AtBat_ContactResult <= 3 && f->unk1DC != 4 && f->unk1DC != 5) {
        fn_3_43038(fielderIdx);
    } else if (g_FieldingLogic._107 == 3 && g_Ball.framesSinceHit <= 180 && fielderIdx == 1 && f->unk1DC != 4) {
        fn_3_43038(fielderIdx);
    }
    if (g_Ball.pauseBallMovementWhenInPlant != 0) {
        x = g_Ball.AtBat_Contact_BallPos.x - f->pos[0];
        z = g_Ball.AtBat_Contact_BallPos.z - f->pos[2];
        dist = dolsqrtf2(x * x + z * z);
        if (dist < lbl_3_data_4930[36]) {
            setFielderTarget(f, f->pos[0], f->pos[2]);
        } else {
            step = lbl_3_data_4930[36] - 1.0f;
            x = step * (x / dist) + f->pos[0];
            z = step * (z / dist) + f->pos[2];
            setFielderTargetIdx(fielderIdx, x, z);
        }
    } else if (g_FieldingLogic.unk123 != 0) {
        if (f->unk184 <= 1) {
            goto end;
        }
        dist = dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x *
                             g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x +
                         g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z *
                             g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z);
        x = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x / dist) +
            g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x;
        z = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z / dist) +
            g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z;
        if (x < 0.0f) {
            x += 10.0f;
        } else {
            x -= 10.0f;
        }
        z += 8.0f;
        setFielderTargetIdx(fielderIdx, x, z);
    } else if (f->unk1DC == 0) {
        if (f->unk184 > 1) {
            if (f->unk18A != 0) {
                fn_3_50DD8(fielderIdx, &x, &z, 1);
                f->unk20 = x;
                f->unk24 = z;
            } else {
                dist = dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x *
                                     g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x +
                                 g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z *
                                     g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z);
                x = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x / dist) +
                    g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.x;
                z = 0.5f * (g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z / dist) +
                    g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.z;
                if (g_Ball.warioWaluGarlicIsActive != 0) {
                    if (g_AiLogic._79[0] != 0) {
                        x = g_Ball.peachDaisyStarHitFielderLoc.x;
                        z = g_Ball.peachDaisyStarHitFielderLoc.z;
                    } else {
                        x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
                        z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
                    }
                } else if (g_Ball.autoFielderAvoidDropSpotForPeachesStarHit != 0) {
                    x = g_Ball.peachDaisyStarHitFielderLoc.x;
                    z = g_Ball.peachDaisyStarHitFielderLoc.z;
                }
            }
            setFielderTargetIdx(fielderIdx, x, z);
        } else {
            f->unk1DC = 5;
        }
        if (fielderIdx >= 6 && g_Ball.ballState == 0 && f->unk184 < -5) {
            fn_3_43038(fielderIdx);
        }
    } else if (f->unk1DC == 1) {
        f->unk28 = g_Ball.ballWillHitBallPos.x;
        f->unk2C = g_Ball.ballWillHitBallPos.z;
        if (f->unk18A != 0) {
            fn_3_50DD8(fielderIdx, &x, &z, 1);
            setFielderTargetIdx(fielderIdx, x, z);
            f->unk20 = x;
            f->unk24 = z;
        } else {
            setFielderTargetIdx(fielderIdx, f->unk28, f->unk2C);
        }
    } else if (f->unk1DC == 2) {
        fn_3_42CDC(fielderIdx);
    } else if (f->unk1DC == 3) {
        fn_3_42BD0(fielderIdx);
    } else if (f->unk1DC == 4) {
        aimAtBallFuture(fielderIdx);
    } else if (f->unk1DC == 5) {
        aimAtBall(fielderIdx);
    }
end:
    f->unk184--;
    fn_3_526DC(fielderIdx);
    if (f->unk50 != 0.0f) {
        f->unk17E = f->unk68 / f->unk50;
    }
    if ((f->unk1DC == 1 || f->unk1DC == 2 || f->unk1DC == 3) && g_Ball.AtBat_ContactResult == 0) {
        if (g_Ball.framesUntilBallHitsGround >
            fielderFramesToReach(f, g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x,
                                 g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z)) {
            f->unk1DC = 0;
            f->unk184 = g_Ball.framesUntilBallHitsGround - 2;
        }
    }
}

// .text:0x000447C4 size:0xBD0 mapped:0x80683858
void fn_3_447C4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 frame;
    s32 minigame;
    f32 x;
    f32 z;
    f32 r;
    f32 w;
    f32 d;
    f32 k;
    f32 tx;
    f32 tz;

    frame = f->unk186 - g_Ball.framesSinceHit + 1;
    minigame = 0;
    if (frame < 0) {
        frame *= -1;
    }
    if (frame >= 360) {
        frame = 359;
    }
    x = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
    z = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    if (g_Ball.warioWaluGarlicIsActive != 0) {
        if (g_AiLogic._79[0] != 0) {
            x = g_Ball.peachDaisyStarHitFielderLoc.x;
            z = g_Ball.peachDaisyStarHitFielderLoc.z;
        } else {
            x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        }
    } else if (g_Ball.autoFielderAvoidDropSpotForPeachesStarHit != 0) {
        x = g_Ball.peachDaisyStarHitFielderLoc.x;
        z = g_Ball.peachDaisyStarHitFielderLoc.z;
    }
    if (g_d_GameSettings.minigamesEnabled && idx >= 2) {
        minigame = 1;
    }
    if (idx >= 6 || minigame != 0) {
        r = dolsqrtf2(x * x + z * z);
        if (g_Ball._1BC0 != 0 && g_Ball.someCollisionInd == 0) {
            w = dolsqrtf2(g_Ball.ballWillHitBallPos.x * g_Ball.ballWillHitBallPos.x +
                          g_Ball.ballWillHitBallPos.z * g_Ball.ballWillHitBallPos.z);
            if (g_Ball.someCollisionVariable >= 2) {
                tx = f->pos[0] - g_Ball.ballWillHitBallPos.x;
                tz = f->pos[2] - g_Ball.ballWillHitBallPos.z;
                d = dolsqrtf2(tx * tx + tz * tz);
                k = 5.0f / d;
                tx = tx * k + g_Ball.ballWillHitBallPos.x;
                tz = tz * k + g_Ball.ballWillHitBallPos.z;
                f->unk28 = tx;
                f->unk2C = tz;
                fn_3_50C20(idx, &tx, &tz);
                f->unk1DC = 2;
                goto end;
            }
            if (r > w) {
                if (f->unk1DD != 1 || (f->unk1C5 != 0 && f->unk1C4 >= 3)) {
                    tx = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
                    tz = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
                    f->unk28 = tx;
                    f->unk2C = tz;
                    fn_3_50C20(idx, &tx, &tz);
                    f->unk1DC = 2;
                } else {
                    tx = g_Ball.ballWillHitBallPos.x;
                    tz = g_Ball.ballWillHitBallPos.z;
                    f->unk28 = tx;
                    f->unk2C = tz;
                    fn_3_50C20(idx, &tx, &tz);
                    f->unk1DC = 1;
                }
                setFielderTarget(f, tx, tz);
                goto end;
            }
        }
        if (f->unk1DD == 3 || f->unk1DD == 4) {
            if (fn_3_B7E44(r, g_Ball.ballAngleFromHome) != 0) {
                tx = 5.0f * g_Ball._19E4 + g_Ball.ballWillHitBallPos.x;
                tz = 5.0f * g_Ball._19E8 + g_Ball.ballWillHitBallPos.z;
                f->unk28 = tx;
                f->unk2C = tz;
                fn_3_50C20(idx, &tx, &tz);
                f->unk1DC = 2;
            } else {
                tx = g_Ball.physicsSubstruct.futureCoordsAndDist[frame + 30].pos.x;
                tz = g_Ball.physicsSubstruct.futureCoordsAndDist[frame + 30].pos.z;
                f->unk28 = tx;
                f->unk2C = tz;
                fn_3_50C20(idx, &tx, &tz);
                f->unk1DC = 3;
            }
            setFielderTargetIdx(idx, tx, tz);
            goto end;
        }
    }
    d = dolsqrtf2(x * x + z * z);
    if (d <= 0.1f) {
        tx = x;
        tz = z;
    } else {
        tx = 0.5f * (x / d) + x;
        tz = 0.5f * (z / d) + z;
    }
    if (g_Ball.warioWaluGarlicIsActive == 0 && g_Ball.currentStarSwing != 9 && g_Ball.currentStarSwing != 10 &&
        g_Ball.someCollisionInd == 0 && g_Ball.numFieldersWhoHandledBallDuringPlay == 0) {
        fn_3_50DD8(idx, &tx, &tz, 0);
    }
    setFielderTargetIdx(idx, tx, tz);
    f->unk1DC = 0;
end:
    f->unk20 = f->prevPos[0];
    f->unk24 = f->prevPos[2];
    fn_3_526DC(idx);
    f->unk184 = frame;
}

// .text:0x00045394 size:0x220 mapped:0x80684428
void fn_3_45394(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_FieldingLogic._107 == 3 && g_Ball.framesSinceHit < 145 && idx == 1) {
        return;
    }
    if (g_Ball.framesSinceHit <= 0) {
        return;
    }
    if (f->unk1DF != 0) {
        if (f->unk194 < 0x7FFE) {
            f->unk194++;
        } else {
            f->unk194 = 0x7FFF;
        }
        if (f->unk194 < f->unk196) {
            if (g_Ball.ballState == 1) {
                f->unk194 = f->unk196;
            }
            return;
        }
        f->unk194 = 0;
        f->unk1DF = 0;
    }
    switch (fn_3_53130(idx)) {
    case 2:
        return;
    default:
        if (f->unk1ED == 0) {
            fn_3_433E0(idx);
        }
        if (!g_d_GameSettings.minigamesEnabled) {
            fn_3_4207C(idx);
        }
        if (g_d_GameSettings.minigamesEnabled) {
            if (g_Ball.deadBallReason != 0 && idx != -1) {
                setFielderReadyAction(idx, 0xC);
            }
            return;
        }
    case 1:
        if (g_Ball.deadBallReason != 0) {
            if (idx != -1) {
                setFielderReadyAction(idx, 0xC);
            }
        } else {
            fn_3_5372C(idx);
        }
    }
}

// .text:0x000455B4 size:0x2AC mapped:0x80684648
// Once its reaction delay has passed, sends a free fielder after its target: if the target is
// more than 20 units from home it stops the pitcher and takes action 9, else action 2 or 0x10.
void fn_3_455B4(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Ball.framesSinceHit < f->unk1D2) {
        return;
    }
    if (fn_3_53130(idx) != 0) {
        return;
    }
    fn_3_447C4(idx);
    if (dolsqrtf2(f->prevPos[0] * f->prevPos[0] + f->prevPos[2] * f->prevPos[2]) > 20.0f) {
        stopFielder(0);
        readyFielderIfValid(idx, 9);
    } else {
        fn_3_45394(idx);
        if (f->unk1C5 != 0) {
            readyFielderIfValid(idx, 2);
        } else {
            readyFielderIfValid(idx, 0x10);
        }
    }
}

// .text:0x00045860 size:0x11C mapped:0x806848F4
void fn_3_45860(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    if (g_Ball.framesSinceHit < f->unk1D2) {
        return;
    }
    if (fn_3_53130(idx) != 0) {
        return;
    }
    fn_3_447C4(idx);
    fn_3_45394(idx);
    if (f->unk1C5 != 0) {
        if (idx != -1) {
            f->unk1D3 = 2;
            if (lbl_3_data_3C40.actions[2].unk0 >= 0) {
                g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.actions[2].unk0;
            }
            f->unk1D5 = 0;
            f->unk1D6 = 0;
            f->unk1A4 = 0;
            f->unk1AC = 0;
            f->unk1FF = 0;
        }
    } else if (idx != -1) {
        f->unk1D3 = 0x10;
        if (lbl_3_data_3C40.actions[0x10].unk0 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.actions[0x10].unk0;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
}

// .text:0x0004597C size:0x20C mapped:0x80684A10
void fn_3_4597C(s32 fielderIdx) {
    VecXZ out;
    VecXZ path[2];
    VecXZ perp[2];
    Fielder* f = &g_Fielders[fielderIdx];
    f32 nx;
    f32 nz;

    path[0].x = g_Ball.AtBat_Contact_BallPos.x;
    path[0].z = g_Ball.AtBat_Contact_BallPos.z;
    path[1].x = g_Ball.throwTarget.x;
    path[1].z = g_Ball.throwTarget.z;
    nx = -(path[1].z - path[0].z);
    nz = path[1].x - path[0].x;
    perp[0].x = f->pos[0];
    perp[0].z = f->pos[2];
    perp[1].x = f->pos[0] + nx;
    perp[1].z = f->pos[2] + nz;
    calculateLineIntersection(&out, path, perp);
    {
        f32 x = out.x;
        f32 z = out.z;
        setFielderTargetIdx(fielderIdx, x, z);
    }
}

// .text:0x00045B88 size:0x310 mapped:0x80684C1C
void fn_3_45B88(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    VecXZ out;
    VecXZ perp[2];
    VecXZ path[2];
    f32 nx;
    f32 nz;

    g_FieldingLogic.unk13C = 0;
    if (f->unk1FF == 0) {
        f->unk1FF = 1;
        f->unk202 = 1;
        g_FieldingLogic.unkB0 = fielderIdx;
        path[0].x = g_Ball.AtBat_Contact_BallPos.x;
        path[0].z = g_Ball.AtBat_Contact_BallPos.z;
        path[1].x = g_Ball.throwTarget.x;
        path[1].z = g_Ball.throwTarget.z;
        nx = -(path[1].z - path[0].z);
        nz = path[1].x - path[0].x;
        perp[0].x = f->pos[0];
        perp[0].z = f->pos[2];
        perp[1].x = f->pos[0] + nx;
        perp[1].z = f->pos[2] + nz;
        calculateLineIntersection(&out, path, perp);
        setFielderTarget(f, out.x, out.z);
    }
    switch (fn_3_53130(fielderIdx)) {
    case 2:
        return;
    default:
        if (f->unk202 != 0) {
            fn_3_526DC(fielderIdx);
            if (g_FieldingLogic.unk14A & 0x100) {
                g_FieldingLogic.unk13C = 1;
            }
        }
    case 1:
        if (g_Ball.ballState != 2) {
            g_FieldingLogic.unkC2 = -1;
            f->unk202 = 0;
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 9);
            }
        }
        break;
    }
}

// .text:0x00045E98 size:0x7F0 mapped:0x80684F2C
void fn_3_45E98(void) {
    return;
}

// .text:0x00046688 size:0x254 mapped:0x8068571C
// Writes the spot the chasing fielder should run to: the held ball, the throw start, the
// fielder about to take the ball, the landing spot, or the ball led by its travel time.
s32 fn_3_46688(f32* outX, f32* outZ) {
    Fielder* f = &g_Fielders[g_FieldingLogic.unkB0];
    f32 dist;

    if (g_Ball.fielderWBallIndex >= 0) {
        *outX = g_Ball.AtBat_Contact_BallPos.x;
        *outZ = g_Ball.AtBat_Contact_BallPos.z;
    } else if (g_Ball.ballState == 2) {
        /* As in the target: x of the throw start (0x1A34) paired with the x of the last dead-ball
         * spot (0x1A3C), not throwStartingLocation.z (0x1A38, which fn_3_41D78 uses). */
        *outX = g_Ball.throwStartingLocation.x;
        *outZ = g_Ball.deadballLastLoc.x;
    } else if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        *outX = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall].pos[0];
        *outZ = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall].pos[2];
    } else if (g_Ball.AtBat_ContactResult == 0) {
        *outX = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
        *outZ = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    } else {
        dist = dolsqrtf2((g_Ball.AtBat_Contact_BallPos.x - f->pos[0]) * (g_Ball.AtBat_Contact_BallPos.x - f->pos[0]) +
                         (g_Ball.AtBat_Contact_BallPos.z - f->pos[2]) * (g_Ball.AtBat_Contact_BallPos.z - f->pos[2]));
        if (0.0f == dist) {
            *outX = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            *outZ = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
        } else if (g_Ball.ballVelocity <= 0.01f) {
            *outX = g_Ball.AtBat_Contact_BallPos.x;
            *outZ = g_Ball.AtBat_Contact_BallPos.z;
        } else {
            dist /= g_Ball.ballVelocity;
            *outX = g_Ball.physicsSubstruct.velocity.x * dist + g_Ball.AtBat_Contact_BallPos.x;
            *outZ = g_Ball.physicsSubstruct.velocity.z * dist + g_Ball.AtBat_Contact_BallPos.z;
        }
    }
    return 1;
}

// .text:0x000468DC size:0x1E0 mapped:0x80685970
s32 fn_3_468DC(f32* x, f32* z) {
    if (g_Ball.fielderWBallIndex >= 0) {
        *x = g_Ball.AtBat_Contact_BallPos.x;
        *z = g_Ball.AtBat_Contact_BallPos.z;
    } else if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        *x = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall].prevPos[0];
        *z = g_Fielders[g_Ball.fielderAboutToGetBall_hasBall].prevPos[2];
    } else if (g_FieldingLogic.unk_F8[7] == 1) {
        if (g_FieldingLogic.unk_F8[8] == 1) {
            if (g_Fielders[7].unk17E == -1 || g_Fielders[8].unk17E == -1) {
                return 0;
            }
            if (g_Fielders[7].unk17E < g_Fielders[8].unk17E) {
                *x = g_Fielders[7].prevPos[0];
                *z = g_Fielders[7].prevPos[2];
            } else {
                *x = g_Fielders[8].prevPos[0];
                *z = g_Fielders[8].prevPos[2];
            }
        } else if (g_FieldingLogic.unk_F8[6] == 1) {
            if (g_Fielders[7].unk17E == -1 || g_Fielders[6].unk17E == -1) {
                return 0;
            }
            if (g_Fielders[7].unk17E < g_Fielders[6].unk17E) {
                *x = g_Fielders[7].prevPos[0];
                *z = g_Fielders[7].prevPos[2];
            } else {
                *x = g_Fielders[6].prevPos[0];
                *z = g_Fielders[6].prevPos[2];
            }
        } else {
            if (g_Fielders[7].unk17E == -1) {
                return 0;
            }
            *x = g_Fielders[7].prevPos[0];
            *z = g_Fielders[7].prevPos[2];
        }
    } else if (g_FieldingLogic.unk_F8[8] == 1) {
        if (g_Fielders[8].unk17E == -1) {
            return 0;
        }
        *x = g_Fielders[8].prevPos[0];
        *z = g_Fielders[8].prevPos[2];
    } else {
        if (g_Fielders[6].unk17E == -1) {
            return 0;
        }
        *x = g_Fielders[6].prevPos[0];
        *z = g_Fielders[6].prevPos[2];
    }
    return 1;
}

// .text:0x00046ABC size:0x34C mapped:0x80685B50
void fn_3_46ABC(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 t;
    f32 x;
    f32 z;

    if (g_Ball.framesSinceThrowStarted == 5 && g_Ball.ballVelocity != 0.0f) {
        t = f->unk74 / g_Ball.ballVelocity;
        x = g_Ball.physicsSubstruct.velocity.x * t + g_Ball.AtBat_Contact_BallPos.x;
        z = g_Ball.physicsSubstruct.velocity.z * t + g_Ball.AtBat_Contact_BallPos.z;
        if (dolsqrtf2((f->pos[0] - x) * (f->pos[0] - x) + (f->pos[2] - z) * (f->pos[2] - z)) > f->unkE8) {
            f->unk1E9 = 1;
            setFielderTarget(f, x, z);
        }
    }
    fn_3_526DC(fielderIdx);
    if (f->unk1E9 != 0 && f->unk50 == 0.0f) {
        f->unk1E9 = 0;
    }
    if (g_Ball.fielderBeingThrownTo == fielderIdx) {
        fn_3_4E638();
    }
}

// .text:0x00046E08 size:0x820 mapped:0x80685E9C
s32 fn_3_46E08(s32 fielderIdx, f32* x, f32* z) {
    return 0;
}

// .text:0x00047628 size:0x150 mapped:0x806866BC
s32 fn_3_47628(void) {
    return getLeadRunnerChaseBase();
}

// .text:0x00047778 size:0x940 mapped:0x8068680C
void fn_3_47778(void) {
    u8 hit = g_Ball.hitClassification2;
    Fielder* f;

    if (hit != 5 && hit != 6 && hit != 8) {
        return;
    }
    if (g_FieldingLogic.unk_F8[3] == 1 || g_FieldingLogic.unk_F8[3] == 10 || g_FieldingLogic.unk_F8[3] == 11) {
        if (g_Fielders[5].unk18C != -1) {
            g_Fielders[3].unk18C = 6;
            g_Fielders[3].unk1D7 = 2;
        } else {
            g_Fielders[5].unk18C = 6;
            g_Fielders[5].unk1D7 = 2;
            if (g_FieldingLogic.unk_F8[5] == 0) {
                setFielderReadyAction(5, 0xB);
            }
        }
    } else if (g_FieldingLogic.unk_F8[5] == 1 || g_FieldingLogic.unk_F8[5] == 10 ||
               g_FieldingLogic.unk_F8[5] == 11) {
        if (g_Fielders[3].unk18C != -1) {
            g_Fielders[5].unk18C = 6;
            g_Fielders[5].unk1D7 = 2;
        } else {
            g_Fielders[3].unk18C = 6;
            g_Fielders[3].unk1D7 = 2;
            if (g_FieldingLogic.unk_F8[3] == 0) {
                setFielderReadyAction(3, 0xB);
            }
        }
    } else if (g_Ball.Hit_HorizontalAngle < 0x400) {
        if (g_Fielders[3].unk18C == 1 && (g_FieldingLogic.unk_F8[2] == 1 || g_FieldingLogic.unk_F8[2] == 10 ||
                                          g_FieldingLogic.unk_F8[2] == 11)) {
            g_Fielders[2].unk18C = 6;
            g_Fielders[2].unk1D7 = 2;
        } else {
            g_Fielders[3].unk18C = 6;
            g_Fielders[3].unk1D7 = 2;
            if (g_FieldingLogic.unk_F8[3] == 0) {
                setFielderReadyAction(3, 0xB);
            }
        }
    } else {
        if (g_Fielders[5].unk18C == 3 && (g_FieldingLogic.unk_F8[4] == 1 || g_FieldingLogic.unk_F8[4] == 10 ||
                                          g_FieldingLogic.unk_F8[4] == 11)) {
            g_Fielders[4].unk18C = 6;
            g_Fielders[4].unk1D7 = 2;
        } else {
            g_Fielders[5].unk18C = 6;
            g_Fielders[5].unk1D7 = 2;
            if (g_FieldingLogic.unk_F8[5] == 0) {
                setFielderReadyAction(5, 0xB);
            }
        }
    }
    if (g_FieldingLogic.unk_F8[0] == 0) {
        f = &g_Fielders[0];
        f->unk18C = 0xF;
        if (g_Ball.Hit_HorizontalAngle < 0x320) {
            setFielderTarget(f, 6.0f, 16.0f);
        } else if (g_Ball.Hit_HorizontalAngle < 0x400) {
            setFielderTargetIdx(0, 3.0f, 21.0f);
        } else if (g_Ball.Hit_HorizontalAngle < 0x4E0) {
            setFielderTargetIdx(0, -3.0f, 21.0f);
        } else {
            setFielderTargetIdx(0, -6.0f, 16.0f);
        }
        setFielderReadyAction(0, 0xE);
    }
}

// .text:0x000480B8 size:0x314 mapped:0x8068714C


void fn_3_480B8(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 base;
    f32 x;
    f32 z;

    base = getLeadRunnerChaseBase();
    if (base != -1) {
        f->unk18E = base;
        if (fn_3_46E08(fielderIdx, &x, &z) != 0) {
            setFielderTarget(f, x, z);
        }
    }
}

// .text:0x000483CC size:0xB4 mapped:0x80687460
void fn_3_483CC(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    f->unk18C = fn_3_3D7D4(idx);
    f->unk1D7 = 2;
    if (idx != -1) {
        f->unk1D3 = 0xE;
        if (lbl_3_data_3C40.unk70 >= 0) {
            g_FieldingLogic.unk_F8[idx] = lbl_3_data_3C40.unk70;
        }
        f->unk1D5 = 0;
        f->unk1D6 = 0;
        f->unk1A4 = 0;
        f->unk1AC = 0;
        f->unk1FF = 0;
    }
    f->unk1D6 = 0;
    g_FieldingLogic.unkBE = -1;
}

// .text:0x00048480 size:0x5D4 mapped:0x80687514
void fn_3_48480(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 base;
    f32 z;
    f32 x;
    u8 state;

    switch (fn_3_53130(fielderIdx)) {
    case 2:
        return;
    default:
        if (g_FieldingLogic.unkC4 == 6) {
            fn_3_46ABC(fielderIdx);
            fn_3_A7C88();
        } else if (g_Strikes.outs < 3) {
            base = getLeadRunnerChaseBase();
            if (base != -1) {
                f->unk18E = base;
                if (fn_3_46E08(fielderIdx, &x, &z) != 0) {
                    setFielderTarget(f, x, z);
                }
            }
            fn_3_526DC(fielderIdx);
        }
        if (f->unk50 != 0.0f) {
            f->unk17E = f->unk68 / f->unk50;
        }
    case 1:
        state = g_Ball.ballState;
        if (state != 0 && g_FieldingLogic.unkC4 != 6 && g_Ball.ballZoneAwayFromHome <= 1) {
            f->unk18C = -1;
            f->unk1D7 = 0;
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
            g_FieldingLogic.unkBE = -1;
        } else if (state == 1 && g_Fielders[g_Ball.fielderWBallIndex].unkA8[f->unk18E] < 15.0f &&
                   g_FieldingLogic.unkC4 != 6) {
            f->unk18C = fn_3_3D7D4(fielderIdx);
            f->unk1D7 = 2;
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xE);
            }
            f->unk1D6 = 0;
            g_FieldingLogic.unkBE = -1;
            g_FieldingLogic.unkC0 = 0x5A;
        } else if (state == 2 && g_FieldingLogic.unkC4 != 6) {
            f->unk18C = fn_3_3D7D4(fielderIdx);
            f->unk1D7 = 2;
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xE);
            }
            f->unk1D6 = 0;
            g_FieldingLogic.unkBE = -1;
        }
        if (g_Ball.fielderBeingThrownTo == fielderIdx) {
            fn_3_4E638();
        }
    }
}

// .text:0x00048A54 size:0xAA0 mapped:0x80687AE8
static inline void claimRunnerChase(s32 idx) {
    Fielder* f = &g_Fielders[idx];

    g_FieldingLogic.unkBE = idx;
    if (idx != -1) {
        setFielderReadyAction(idx, 5);
    }
    fn_3_48480(idx);
    if (g_FieldingLogic.unkD0[4] != idx && f->unk18C < 0) {
        return;
    }
    releaseFielderBase(idx);
}

void fn_3_48A54(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 x;
    f32 z;
    s16 other;
    f32 dist;

    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (f->unk252 != 0) {
        return;
    }
    f->unk18E = getLeadRunnerChaseBase();
    if (g_FieldingLogic.unkBE < 0) {
        if (fn_3_46E08(fielderIdx, &x, &z) == 0) {
            return;
        }
        setFielderTarget(f, x, z);
        claimRunnerChase(fielderIdx);
    } else if (g_FieldingLogic.unkC4 == 6) {
        if (fielderIdx != -1) {
            setFielderReadyAction(fielderIdx, 0xC);
        }
        g_Fielders[fielderIdx].unk1D5 = 4;
    } else {
        if (fn_3_46E08(fielderIdx, &x, &z) == 0) {
            return;
        }
        dist = dolsqrtf2((x - f->pos[0]) * (x - f->pos[0]) + (z - f->pos[2]) * (z - f->pos[2]));
        other = g_FieldingLogic.unkBE;
        if (dist < g_Fielders[g_FieldingLogic.unkBE].unk68) {
            if (g_Ball.fielderWBallIndex != other) {
                if (other != -1) {
                    setFielderReadyAction(other, 0xC);
                }
                g_Fielders[g_FieldingLogic.unkBE].unk1D5 = 4;
            }
            g_Fielders[g_FieldingLogic.unkBE].unk18C = -1;
            g_Fielders[g_FieldingLogic.unkBE].unk1D7 = 0;
            setFielderTargetIdx(fielderIdx, x, z);
            claimRunnerChase(fielderIdx);
        } else {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
            g_Fielders[fielderIdx].unk1D5 = 4;
        }
    }
}

// .text:0x000494F4 size:0x4D0 mapped:0x80688588
void fn_3_494F4(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 dz;
    f32 dx;
    f32 dist;
    f32 step;

    if (g_Ball.pauseBallMovementWhenInPlant != 0) {
        dz = g_Ball.AtBat_Contact_BallPos.z - f->pos[2];
        dx = g_Ball.AtBat_Contact_BallPos.x - f->pos[0];
        dist = dolsqrtf2(dx * dx + dz * dz);
        if (dist < lbl_3_data_4930[37]) {
            goto stop;
        }
        {
            f32 x = (lbl_3_data_4930[36] - 1.0f) * (dx / dist) + f->pos[0];
            f32 z = (lbl_3_data_4930[36] - 1.0f) * (dz / dist) + f->pos[2];
            setFielderTarget(f, x, z);
        }
    }
    if (g_Ball.hitWallInd != 0) {
        if (f->unk74 < lbl_3_data_4930[1]) {
            goto stop;
        }
    } else if (dolsqrtf2((g_Ball.AtBat_Contact_BallPos.x - g_Ball.ballWillHitBallPos.x) *
                             (g_Ball.AtBat_Contact_BallPos.x - g_Ball.ballWillHitBallPos.x) +
                         (g_Ball.AtBat_Contact_BallPos.z - g_Ball.ballWillHitBallPos.z) *
                             (g_Ball.AtBat_Contact_BallPos.z - g_Ball.ballWillHitBallPos.z)) < lbl_3_data_4930[2] &&
               f->unk7C < lbl_3_data_4930[3]) {
        goto stop;
    }
    if (g_Ball.hitClassification1 == 2 && f->unk7C < lbl_3_data_4930[3]) {
        goto stop;
    }
    return;

stop:
    stopFielder(fielderIdx);
}

// .text:0x000499C4 size:0x254 mapped:0x80688A58
// Picks the point a backing-up fielder runs to: a later ball-path sample once the path passes
// the chaser's catch point, otherwise the fielder's own path sample pushed outward from home.
void fn_3_499C4(s32 fielderIdx, VecXYZ* out) {
    s32 frame;
    Fielder* f;
    Fielder* chaser;
    s32 n;
    s32 i;
    f32 limit;
    f32 dist;
    f32 dirX;
    f32 dirZ;

    /* Non-matching: registers only (9 lines). The target keeps the fielder pointer in r8 and the
     * chaser index / frame variable in r9; this gives them swapped. Tried: both declaration
     * orders with and without initialisers, separate chaser and frame variables. The chaser
     * pointer local and the reused index variable are needed for the rest to line up. */
    f = &g_Fielders[fielderIdx];
    frame = g_FieldingLogic.unkB0;
    out->y = 0.0f;
    if (g_FieldingLogic.unkB2 >= 0) {
        frame = g_FieldingLogic.unkB2;
    }
    chaser = &g_Fielders[frame];
    n = chaser->unk186 - g_Ball.framesSinceHit;
    frame = 0;
    if (n > 0) {
        limit = g_Ball.physicsSubstruct.futureCoordsAndDist[n].dist + lbl_3_data_4930[0];
        for (i = n + 1; i < 360; i += 3) {
            if (limit < g_Ball.physicsSubstruct.futureCoordsAndDist[n].dist) {
                break;
            }
        }
        if (i < 360) {
            frame = i;
        }
    }
    if (frame == 0) {
        n = f->unk186 - g_Ball.framesSinceHit;
        if (n <= 0) {
            n = 90;
        } else if (n >= 360) {
            n = 359;
        }
        dist = dolsqrtf2(g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.x *
                             g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.x +
                         g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.z *
                             g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.z);
        dirX = g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.x / dist;
        dirZ = g_Ball.physicsSubstruct.futureCoordsAndDist[n].pos.z / dist;
        dist += lbl_3_data_4930[0];
        out->x = dirX * dist;
        out->z = dirZ * dist;
    } else {
        out->x = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
        out->z = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
    }
}

// .text:0x00049C18 size:0x290 mapped:0x80688CAC
void fn_3_49C18(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    VecXYZ target;

    switch (fn_3_53130(fielderIdx)) {
    case 2:
        return;
    default:
        if (f->unk1FF == 0) {
            fn_3_499C4(fielderIdx, &target);
            {
                f32 x = target.x;
                f32 z = target.z;
                setFielderTargetIdx(fielderIdx, x, z);
            }
            f->unk1FF = 1;
        }
        if (f->unk1FF == 1) {
            fn_3_526DC(fielderIdx);
            fn_3_494F4(fielderIdx);
        }
    case 1:
        if (g_Ball.ballState != 0 && g_Ball.ballState != 3) {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
            if (fielderIdx <= 5) {
                f->unk1D6 = 7;
            } else {
                f->unk1D6 = 6;
            }
        }
        break;
    }
}

// .text:0x00049EA8 size:0x94 mapped:0x80688F3C
void fn_3_49EA8(s32 idx) {
    startFielderChase(idx);
}

// .text:0x00049F3C size:0x4 mapped:0x80688FD0
void fn_3_49F3C(void) {
    return;
}

// .text:0x00049F40 size:0x1E4 mapped:0x80688FD4
void fn_3_49F40(s32 arg0, s32 arg1) {
    Fielder* f;

    if (g_FieldingLogic.unk_F8[arg0] != 0) {
        return;
    }
    f = &g_Fielders[arg0];
    f->unk1D4 = arg1;
    if (arg1 == 0) {
        if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
            if (arg0 != -1) {
                setFielderReadyAction(arg0, 3);
            }
        } else if (arg0 != -1) {
            setFielderReadyAction(arg0, 0x18);
            g_FieldingLogic.unkBC = arg0;
        }
    } else if (arg1 == 1) {
        if (arg0 != -1) {
            setFielderReadyAction(arg0, 8);
        }
    } else {
        if (arg0 != -1) {
            setFielderReadyAction(arg0, 7);
        }
        if (arg1 == 2 || arg1 == 4) {
            g_Fielders[arg0].unk190 = 1;
        }
        if (arg1 == 3 || arg1 == 5) {
            g_Fielders[arg0].unk190 = 3;
        }
        if (arg1 == 6 || arg1 == 7) {
            g_Fielders[arg0].unk190 = 2;
        }
    }
}

// .text:0x0004A124 size:0x2E4 mapped:0x806891B8
void fn_3_4A124(void) {
    s32 var_r31;

    if (g_Ball.hitClassification3 == 5) {
        if ((g_FieldingLogic.unk_F8[2] == 1) || (g_FieldingLogic.unk_F8[2] == 0xA) || (g_FieldingLogic.unk_F8[2] == 0xB)) {
            fn_3_49F40(8, 0);
            fn_3_49F40(6, 7);
            fn_3_49F40(7, 1);
            return;
        }
        if ((g_FieldingLogic.unk_F8[4] == 1) || (g_FieldingLogic.unk_F8[4] == 0xA) || (g_FieldingLogic.unk_F8[4] == 0xB)) {
            fn_3_49F40(6, 0);
            fn_3_49F40(7, 1);
            fn_3_49F40(8, 4);
            return;
        }
        fn_3_49F40(7, 0);
        if (g_Ball.Hit_HorizontalAngle < 0x400) {
            fn_3_49F40(8, 0);
            fn_3_49F40(6, 7);
            return;
        }
        fn_3_49F40(6, 0);
        fn_3_49F40(8, 4);
        return;
    } else if (g_Ball.hitClassification3 == 6) {
        fn_3_49F40(7, 0);
        if ((g_Ball.Hit_HorizontalAngle >= 0x3E0) && (g_Ball.Hit_HorizontalAngle < 0x420)) {
            fn_3_49F40(8, 0);
            fn_3_49F40(6, 0);
            return;
        }
        if (g_Ball.Hit_HorizontalAngle < 0x400) {
            fn_3_49F40(8, 0);
            fn_3_49F40(6, 7);
            return;
        }
        fn_3_49F40(6, 0);
        fn_3_49F40(8, 6);
        return;
    } else if (g_Ball.hitClassification3 == 7) {
        if ((g_FieldingLogic.unk_F8[1] != 1) && (g_FieldingLogic.unk_F8[1] != 0xA) && (g_FieldingLogic.unk_F8[1] != 0xB)) {
            fn_3_49F40(8, 0);
            fn_3_49F40(6, 1);
            fn_3_49F40(7, 1);
            return;
        }
        fn_3_49F40(6, 1);
        fn_3_49F40(7, 1);
        fn_3_49F40(8, 1);
        return;
    } else if (g_Ball.hitClassification3 == 8) {
        if ((g_FieldingLogic.unk_F8[1] != 1) && (g_FieldingLogic.unk_F8[1] != 0xA) && (g_FieldingLogic.unk_F8[1] != 0xB)) {
            fn_3_49F40(6, 0);
            fn_3_49F40(7, 1);
            fn_3_49F40(8, 1);
            return;
        }
        fn_3_49F40(6, 1);
        fn_3_49F40(7, 1);
        fn_3_49F40(8, 1);
        return;
    } else {
        fn_3_49F40(6, 1);
        fn_3_49F40(7, 1);
        fn_3_49F40(8, 4);
        var_r31 = 2;
        do {
            fn_3_49F40(var_r31, 0);
            var_r31 += 1;
        } while (var_r31 < 6);
        return;
    }
}

// .text:0x0004A408 size:0x5A4 mapped:0x8068949C
void fn_3_4A408(s32 idx, f32* x, f32* z) {
    Fielder* f = &g_Fielders[idx];
    if (g_Ball.AtBat_ContactResult == 0) {
        s32 frame = g_Ball.framesUntilBallHitsGround + 30;
        if (fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) < g_Ball.framesUntilBallHitsGround + 30) {
            *x = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
            *z = g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
        } else {
            *x = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + 60].pos.x;
            *z = g_Ball.physicsSubstruct.futureCoordsAndDist[g_Ball.framesUntilBallHitsGround + 60].pos.z;
        }
        return;
    }
    if (fn_3_9CE0(f->pos[0], f->pos[2]) < 1.0f) {
        if (idx != -1) {
            setFielderReadyAction(idx, 0xC);
        }
        f->unk1D5 = 3;
        return;
    }
    if (idx >= 6) {
        f32 bx = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x;
        f32 bz = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z;
        f32 xSquare = bx * bx;
        f32 zSquare = bz * bz;
        f32 margin = 60.0f - dolsqrtf2(xSquare + zSquare);
        if (margin > 0.0f) {
            f32 dx = g_Ball.ballVelocityPercent.x * margin;
            f32 dz = g_Ball.ballVelocityPercent.z * margin;
            *x = dx + g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x;
            *z = dz + g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z;
            return;
        }
    }
    if (fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x,
                             g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z) < 30) {
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[30].pos.z;
    } else {
        *x = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.x;
        *z = g_Ball.physicsSubstruct.futureCoordsAndDist[60].pos.z;
    }
}

// .text:0x0004A9AC size:0x77C mapped:0x80689A40
void fn_3_4A9AC(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 target = g_Ball.fielderAboutToGetBall_hasBall;
    f32 x;
    f32 z;
    s32 i;
    s32 r;

    switch (fn_3_53130(fielderIdx)) {
    case 2:
        return;
    default:
        if (f->unk1C5 == 0) {
            fn_3_4A408(fielderIdx, &x, &z);
        } else if (target == -1) {
            x = f->pos[0];
            z = f->pos[2];
        } else if (f->unk74 < 5.0f) {
            x = f->pos[0];
            z = f->pos[2];
        } else if (g_Ball.ballState == 3) {
            x = 10.0f * g_Ball.ballVelocityPercent.x + g_Ball.AtBat_Contact_BallPos.x;
            z = 10.0f * g_Ball.ballVelocityPercent.z + g_Ball.AtBat_Contact_BallPos.z;
        } else if (f->unk50 == 0.0f && f->unk84[target] < 15.0f) {
            x = f->pos[0];
            z = f->pos[2];
        } else {
            x = 10.0f * g_Ball.ballVelocityPercent.x + g_Fielders[target].prevPos[0];
            z = 10.0f * g_Ball.ballVelocityPercent.z + g_Fielders[target].prevPos[2];
        }
        setFielderTarget(f, x, z);
        if (fielderIdx >= 6) {
            if (target >= 6 && f->unk68 < 20.0f) {
                f->unk1D6 = 5;
            }
            if (f->unk68 < 15.0f) {
                f->unk1D6 = 7;
            } else if (f->unk68 < 20.0f) {
                f->unk1D6 = 6;
            }
            r = fn_3_B7E44(f->unk70, f->unk180);
            if (r == 2) {
                f->unk1D6 = 8;
            }
            if (r == 1) {
                f->unk1D6 = 5;
            }
        } else if (target <= 5 && f->unk68 < 10.0f) {
            f->unk1D6 = 7;
        }
        for (i = 0; i < 9; i++) {
            if (i != fielderIdx && f->unk84[i] < 3.0f) {
                f->unk1D6 = 9;
                break;
            }
        }
        fn_3_526DC(fielderIdx);
    case 1:
        if (g_Ball.ballState != 0 && g_Ball.ballState != 3) {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
            if (fielderIdx <= 5) {
                f->unk1D6 = 7;
            } else {
                f->unk1D6 = 6;
            }
        }
        if (g_Ball.AtBat_ContactResult != 0 && f->unk84[target] > 5.0f + f->unk74) {
            if (dolsqrtf2((g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.x - f->pos[0]) *
                              (g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.x - f->pos[0]) +
                          (g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.z - f->pos[2]) *
                              (g_Ball.physicsSubstruct.futureCoordsAndDist[5].pos.z - f->pos[2])) < f->unk74 &&
                f->unk1C5 != 0) {
                fn_3_43038(fielderIdx);
                if (fielderIdx != -1) {
                    setFielderReadyAction(fielderIdx, 0x12);
                }
                g_Ball.fielderAboutToGetBall_hasBall = -1;
            }
        }
    }
}

// .text:0x0004B128 size:0x3EC mapped:0x8068A1BC
void fn_3_4B128(s32 fielderIdx) {
    s16 base;
    s32 ang;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;

    switch (fn_3_53130(fielderIdx)) {
    case 2:
        return;
    default:
        base = g_FieldingLogic.unkC4;
        if (base >= 1 && base <= 3 && g_FieldingLogic.unkE6 == 1 && (base == 2 || fielderIdx != 7)) {
            ang = fn_3_9FB8C(g_Ball.throwDestination.x - g_Ball.AtBat_Contact_BallPos.x,
                             g_Ball.throwDestination.z - g_Ball.AtBat_Contact_BallPos.z);
            fn_3_9F9C8(ang, &dx, &dz);
            x = 20.0f * dx + lbl_3_data_4444[g_FieldingLogic.unkC4].x;
            z = 20.0f * dz + lbl_3_data_4444[g_FieldingLogic.unkC4].z;
            ang = fn_3_9FB8C(x, z);
            if (ang <= 0x800 &&
                ((ang < 0x300 && fielderIdx == 8) || (ang > 0x500 && fielderIdx == 6) ||
                 (ang < 0x400 && (fielderIdx == 7 || fielderIdx == 8)) ||
                 (ang >= 0x400 && (fielderIdx == 7 || fielderIdx == 6)))) {
                if (z < lbl_3_data_4444[1].z) {
                    if (x < 0.0f) {
                        x = -35.0f;
                    } else {
                        x = 35.0f;
                    }
                    z = 30.0f;
                }
                setFielderTargetIdx(fielderIdx, x, z);
            }
        }
        fn_3_526DC(fielderIdx);
        if (g_Fielders[fielderIdx].unk68 < 5.0f) {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
        } else if (g_Ball.numberOfThrowsDuringPlay >= 2) {
            if (fielderIdx != -1) {
                setFielderReadyAction(fielderIdx, 0xC);
            }
        }
        break;
    case 1:
        break;
    }
}

// .text:0x0004B514 size:0x3BC mapped:0x8068A5A8
void fn_3_4B514(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 off = 0.0f;

    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (f->unk1D4 >= 2) {
        setFielderTarget(f, lbl_3_data_44B4[f->unk1D4].x, lbl_3_data_44B4[f->unk1D4].z);
    } else {
        if (fielderIdx == 6) {
            off = 10.0f;
        }
        if (fielderIdx == 8) {
            off = -10.0f;
        }
        setFielderTargetIdx(fielderIdx, f->pos[0] + off, f->pos[2] - 20.0f);
    }
    if (fielderIdx != -1) {
        setFielderReadyAction(fielderIdx, 6);
    }
}

// .text:0x0004B8D0 size:0x13C mapped:0x8068A964
void fn_3_4B8D0(s32 idx) {
    releaseFielderBase(idx);
}

// .text:0x0004BA0C size:0xFBC mapped:0x8068AAA0
void fn_3_4BA0C(void) {
    return;
}

// .text:0x0004C9C8 size:0x5E8 mapped:0x8068BA5C
// Covers the bases with whoever is free: catcher home (the pitcher on hit class 7), first and
// third by their baseman, the middle infielder or the pitcher depending on how deep the ball
// crosses the base line, second by the middle infielder on the side away from the ball.
void fn_3_4C9C8(void) {
    s32 i;

    if (g_FieldingLogic.unk_F8[1] == 0) {
        coverBase(1, 0);
    } else if (g_Ball.hitClassification2 == 7) {
        coverBase(0, 0);
    }
    if (g_FieldingLogic.unk_F8[2] == 0) {
        coverBase(2, 1);
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[2].unk186].pos.z < lbl_3_data_4444[1].z) {
        coverBase(3, 1);
    } else {
        coverBase(0, 1);
        g_Fielders[0].unk1D8 = 1;
    }
    if (g_FieldingLogic.unk_F8[4] == 0) {
        coverBase(4, 3);
    } else if (g_Ball.physicsSubstruct.futureCoordsAndDist[g_Fielders[4].unk186].pos.z < lbl_3_data_4444[3].z) {
        coverBase(5, 3);
    } else {
        coverBase(0, 3);
        g_Fielders[0].unk1D8 = 1;
    }
    if (g_Ball.Hit_HorizontalAngle < 0x400 || g_Ball.hitClassification3 == 7) {
        if (g_FieldingLogic.unk_F8[5] == 0) {
            coverBase(5, 2);
        } else if (g_FieldingLogic.unk_F8[3] == 0) {
            coverBase(3, 2);
        } else {
            g_Fielders[3].unk18C = 2;
            g_Fielders[5].unk18C = 2;
        }
    } else if (g_FieldingLogic.unk_F8[3] == 0) {
        coverBase(3, 2);
    } else if (g_FieldingLogic.unk_F8[5] == 0) {
        coverBase(5, 2);
    } else {
        g_Fielders[3].unk18C = 2;
        g_Fielders[5].unk18C = 2;
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk18C >= 0 && g_Fielders[i].unk18C <= 3) {
            g_Fielders[i].unk1D7 = 1;
        }
    }
}

// .text:0x0004CFB0 size:0x25C mapped:0x8068C044
/* FAKEMATCH (twin problem, see the unit notes): out of line this only matches with its own copy of
 * aimPitcherAtBase's body, and with the difference taken straight from the table before x is set. */
void fn_3_4CFB0(void) {
    f32 x;
    f32 z;
    f32 d;

    if (g_Fielders[0].unk18C == 1) {
        d = lbl_3_data_4444[1].x - g_Fielders[0].pos[0];
        x = lbl_3_data_4444[1].x;
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        z = lbl_3_data_4444[1].z - d;
    } else if (g_Fielders[0].unk18C == 3) {
        d = g_Fielders[0].pos[0] - lbl_3_data_4444[3].x;
        x = lbl_3_data_4444[3].x;
        if (d > 15.0f) {
            d = 15.0f;
        }
        d /= 3.0f;
        z = lbl_3_data_4444[3].z - d;
    } else {
        x = lbl_3_data_4444[g_Fielders[0].unk18C].x;
        z = lbl_3_data_4444[g_Fielders[0].unk18C].z;
    }
    setFielderTargetIdx(0, x, z);
}

// .text:0x0004D20C size:0x978 mapped:0x8068C2A0

void fn_3_4D20C(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s16 frames;
    s16 base;
    u8 state;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 step;

    if (g_Ball.homeRunClassification != 0 && fielderIdx <= 1) {
        return;
    }
    frames = g_Ball.framesSinceHit;
    if (frames < 15) {
        return;
    }
    if (fielderIdx == 1 && g_FieldingLogic.unk118 != 0) {
        return;
    }
    if ((frames < f->unk1D2 - 15 && fielderIdx != 0) || (frames < f->unk1D2 && fielderIdx == 0)) {
        return;
    }
    if (fn_3_53130(fielderIdx) != 0) {
        return;
    }
    if (g_FieldingLogic.unkC4 == f->unk18C) {
        fn_3_A7C88();
    }
    if (f->unk1D7 == 1) {
        if (f->unk216 != 0) {
            dz = f->prevPos[2] - f->pos[2];
            dx = f->prevPos[0] - f->pos[0];
            dist = dolsqrtf2(dx * dx + dz * dz);
            if (dist < f->unk58) {
                step = dist;
            } else {
                step = f->unk58;
            }
            f->unk30 = dx * step;
            f->unk34 = dz * step;
            f->unk50 = step;
            f->pos[0] += f->unk30;
            f->pos[2] += f->unk34;
            f->unk68 = dist - step;
        } else if (f->unk252 != 0) {
            fn_3_261E8(fielderIdx);
            f->unk1A2 = 0;
        } else {
            base = f->unk18C;
            state = g_FieldingLogic.unk101[base];
            if (state == 0) {
                if (f->unk1D8 == 1) {
                    aimPitcherAtBase();
                } else {
                    setFielderTarget(f, lbl_3_data_4444[base].x, lbl_3_data_4444[base].z);
                }
                fn_3_526DC(fielderIdx);
            } else if (state == 1) {
                if (f->unkA8[base] > lbl_3_data_4780[f->unk1C9]) {
                    dx = lbl_3_data_4444[base].x - f->pos[0];
                    dz = lbl_3_data_4444[base].z - f->pos[2];
                    f->prevPos[0] = lbl_3_data_4444[base].x;
                    f->prevPos[2] = lbl_3_data_4444[f->unk18C].z;
                    f->unk30 = 0.03f * dx / f->unkA8[f->unk18C];
                    f->unk34 = 0.03f * dz / f->unkA8[f->unk18C];
                    f->unk50 = 0.03f;
                    f->unk68 = f->unkA8[f->unk18C];
                    f->pos[0] += f->unk30;
                    f->pos[2] += f->unk34;
                } else {
                    f32 ex;
                    f32 ez;

                    ex = lbl_3_data_4444[base].x - f->pos[0];
                    ez = lbl_3_data_4444[base].z - f->pos[2];
                    dist = dolsqrtf2(ex * ex + ez * ez);
                    if (dist < 0.1f) {
                        f->pos[0] = lbl_3_data_4444[f->unk18C].x;
                        f->pos[2] = lbl_3_data_4444[f->unk18C].z;
                        stopFielder(fielderIdx);
                    } else {
                        f->unk30 = ex / 5.0f;
                        f->unk34 = ez / 5.0f;
                        f->pos[0] += f->unk30;
                        f->pos[2] += f->unk34;
                    }
                }
                f->unk30 = 0.0f;
                f->unk34 = 0.0f;
                f->unk50 = 0.0f;
            }
        }
    }
    if (f->unk1D7 == 1 && f->unk50 != 0.0f) {
        f->unk17E = f->unk68 / f->unk58;
    }
    fn_3_5372C(fielderIdx);
    if (g_Ball.fielderBeingThrownTo == fielderIdx) {
        fn_3_4E638();
    }
}

// .text:0x0004DB84 size:0x90 mapped:0x8068CC18
BOOL fn_3_4DB84(s32 i) {
    Fielder* f = &g_Fielders[i];

    if (g_Ball.ballVelocityPercent.x == 0.0f && g_Ball.ballVelocityPercent.z == 0.0f) {
        return FALSE;
    }
    if (-(g_Ball.ballVelocityPercent.x * g_Ball.AtBat_Contact_BallPos.x) - g_Ball.ballVelocityPercent.z * g_Ball.AtBat_Contact_BallPos.z +
            (g_Ball.ballVelocityPercent.x * f->pos[0] + g_Ball.ballVelocityPercent.z * f->pos[2]) > 0.0f) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0004DC14 size:0x5A8 mapped:0x8068CCA8
void fn_3_4DC14(s32 idx) {
    return;
}

// .text:0x0004E1BC size:0x47C mapped:0x8068D250
// Sends the two fielders nearest to the ball's position 120 frames ahead after it: both in
// action 0x12 for a CPU side, otherwise the nearest as the chaser (0xF) and the next one in
// action 0x10. Each gives up the base or backup spot he held.
void fn_3_4E1BC(void) {
    s32 nearest[2];
    f32 second = 9999.9f;
    f32 best = second;
    s32 i;
    f32 dist;
    Fielder* f;

    for (i = 0; i < 9; i++) {
        dist = dolsqrtf2((g_Fielders[i].pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.x) * (g_Fielders[i].pos[0] - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.x) +
                         (g_Fielders[i].pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.z) * (g_Fielders[i].pos[2] - g_Ball.physicsSubstruct.futureCoordsAndDist[120].pos.z));
        if (dist < best) {
            second = best;
            best = dist;
            nearest[1] = nearest[0];
            nearest[0] = i;
        } else if (dist < second) {
            second = dist;
            nearest[1] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        f = &g_Fielders[nearest[i]];
        fn_3_43038(nearest[i]);
        if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
            readyFielderIfValid(nearest[i], 0x12);
        } else if (i == 0) {
            readyFielderIfValid(nearest[i], 0xF);
            g_FieldingLogic.unkB0 = nearest[i];
        } else {
            readyFielderIfValid(nearest[i], 0x10);
        }
        if (f->unk18C >= 0 && f->unk18C <= 5) {
            releaseFielderBase(nearest[i]);
        }
        if (f->unk18C >= 7 && f->unk18C <= 14) {
            f->unk18C = -1;
            f->unk1D7 = 0;
        }
    }
}

// .text:0x0004E638 size:0x58C mapped:0x8068D6CC
// Detects a throw that got away from its receiver (flew past him, arrived without being caught,
// or died on the way) and, if he is not about to catch it, turns the ball loose: marks whether
// it went well past the target or fell short, sends the two nearest fielders and clears the throw.
void fn_3_4E638(void) {
    Fielder* f = &g_Fielders[g_Ball.fielderBeingThrownTo];
    f32 fromStart;
    f32 planned;
    f32 flown;
    s32 throwAngle;
    s32 ballAngle;
    s32 offLine;

    if (g_Ball.fielderBeingThrownTo < 0) {
        return;
    }
    fromStart = dolsqrtf2((g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) *
                              (g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                          (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z) *
                              (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z));
    if (!((g_Ball.framesSinceThrowStarted > 5 && f->unk74 > f->unk_0x78) ||
          (g_Ball.framesUntilThrowReachesDest < 1 && f->unk74 > 3.0f) ||
          (g_Ball.ballVelocity < 0.18f && g_Ball.fielderWBallIndex < 0 && g_Ball.framesSinceThrowStarted > 60) ||
          fromStart > 2.0f + g_Ball.throwDistance || g_Ball.throwHasLastedEstimatedNOfFrames != 0)) {
        return;
    }
    if (!(f->unk74 > f->unkE8)) {
        return;
    }
    if (f->unk252 != 0 && f->unk24C > 0) {
        return;
    }
    planned = dolsqrtf2((g_Ball.throwTarget.x - g_Ball.throwStartingLocation.x) *
                            (g_Ball.throwTarget.x - g_Ball.throwStartingLocation.x) +
                        (g_Ball.throwTarget.z - g_Ball.throwStartingLocation.z) *
                            (g_Ball.throwTarget.z - g_Ball.throwStartingLocation.z));
    flown = dolsqrtf2((g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) *
                          (g_Ball.throwStartingLocation.x - g_Ball.AtBat_Contact_BallPos.x) +
                      (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z) *
                          (g_Ball.throwStartingLocation.z - g_Ball.AtBat_Contact_BallPos.z));
    throwAngle = fn_3_9FB8C(g_Ball.throwTarget.x - g_Ball.throwStartingLocation.x,
                            g_Ball.throwTarget.z - g_Ball.throwStartingLocation.z);
    ballAngle = fn_3_9FB8C(g_Ball.AtBat_Contact_BallPos.x - g_Ball.throwStartingLocation.x,
                           g_Ball.AtBat_Contact_BallPos.z - g_Ball.throwStartingLocation.z);
    offLine = fn_3_9FCF8(throwAngle, ballAngle);
    if (g_Ball.framesSinceThrowStarted > 5 && (3.0f + planned < flown || (planned < flown && offLine < 0x20))) {
        g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 1;
        if (g_GameLogic.walkOffWinInd == 0) {
            g_FieldingLogic.unk128 = 1;
        }
    } else {
        g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 2;
        g_FieldingLogic.unk_0x12C = 1;
    }
    g_Ball.ballIsLooseInd_unused = 1;
    g_Ball.ballState = 3;
    fn_3_4E1BC();
    g_FieldingLogic.unkC4 = -1;
    g_Ball.fielderBeingThrownTo = -1;
    g_Ball.looseBall_5FrameCountdown = 5;
}

// .text:0x0004EBC4 size:0x404 mapped:0x8068DC58
static inline s32 anotherFielderReady(void) {
    s32 i;
    s32 otherReady = 0;
    for (i = 0; i < 9; i++) {
        if (g_FieldingLogic.unk_F8[i] == 1) {
            Fielder* f = &g_Fielders[i];
            if (f->unk1DD == 0) {
                otherReady = 1;
                break;
            }
            if (f->unk1DB == 0) {
                otherReady = 1;
                break;
            }
            if (f->unk1DC == 0 || f->unk1DC == 1) {
                otherReady = 1;
                break;
            }
        }
    }
    return otherReady;
}

void fn_3_4EBC4(void) {
    s32 best = -1;
    s32 arrival;
    s16 bestFrames = 9999;
    s16 nextFrames = 9999;
    s32 stayInfield = 0;
    s32 i;
    s16 thrownFrames;

    if (g_FieldingLogic.unkC4 >= 0) {
        g_Ball.fielderAboutToGetBall_hasBall = -1;
        return;
    }
    if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        return;
    }
    thrownFrames = g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow;
    if (thrownFrames > 0 && thrownFrames < 25) {
        return;
    }
    arrival = -1;
    if (g_Ball.ballZoneAwayFromHome <= 1 && g_Ball.maxYOfHit <= 3.0f) {
        stayInfield = 1;
    }
    for (i = 0; i < 9; i++) {
        Fielder* f;
        if (g_FieldingLogic.unk_F8[i] != 1) {
            continue;
        }
        f = &g_Fielders[i];
        if (f->unk17E == -1 && g_Ball.fielderAboutToGetBall_hasBall == i) {
            g_Ball.fielderAboutToGetBall_hasBall = -1;
            continue;
        }
        if (f->unk1DD == 1 && i <= 5 && f->unk80 > 5.0f) {
            stayInfield = 1;
            continue;
        }
        if (i >= 6 && stayInfield) {
            break;
        }
        arrival = f->unk17E;
        if (f->unk17E >= 0) {
            if (f->unk19C != 0) {
                arrival = f->unk17E + 60;
            } else if (f->unk1ED != 0) {
                arrival = f->unk17E + 60;
            }
            if (i == 0 && f->unk1DD == 1 && f->unk80 > f->unk70) {
                arrival += 30;
            }
            if (arrival < bestFrames) {
                best = i;
                bestFrames = arrival;
            } else if (arrival < nextFrames) {
                nextFrames = arrival;
            }
        }
    }
    if (best >= 0) {
        if (g_Fielders[best].unk1DD == 1 && bestFrames < 60) {
            if (bestFrames + 60 < nextFrames) {
                g_Ball.fielderAboutToGetBall_hasBall = best;
            }
            if (bestFrames < 30) {
                g_Ball.fielderAboutToGetBall_hasBall = best;
            }
            if (g_Ball.AtBat_ContactResult == 0) {
                if (g_Fielders[best].unk1DB == 0) {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                } else if (arrival == best) {
                    g_Ball.fielderAboutToGetBall_hasBall = best;
                }
            } else {
                g_Ball.fielderAboutToGetBall_hasBall = best;
            }
        }
        if (g_Fielders[best].unk1DC == 4 && bestFrames < 60) {
            g_Ball.fielderAboutToGetBall_hasBall = best;
        }
        if (g_Fielders[best].unk1DC == 2 && bestFrames < 30) {
            if (!anotherFielderReady()) {
                g_Ball.fielderAboutToGetBall_hasBall = best;
            }
        }
    }
    if (g_Ball.fielderAboutToGetBall_hasBall >= 0) {
        g_Ball.ballIsLooseInd_unused = 0;
        g_Ball.looseBall_codeForHowLongUntilSomeoneWillGetIt = 0;
        g_Ball.fielderBeingThrownTo = -1;
    }
}

// .text:0x0004EFC8 size:0x53C mapped:0x8068E05C
// Finds the frame at which a fielder can catch the ball: walks the predicted path from his
// reaction frame, skipping samples above 4.5 units, and compares the frames he needs to reach
// each sample with the sample's frame. Stores the catch frame, how he gets the ball (unk1DD:
// 1 on the ground, 2 in the air) and flags him in unk_0xF2 when he will be late.
void fn_3_4EFC8(s32 idx, s32 arg1) {
    Fielder* f = &g_Fielders[idx];
    f32* y;
    s32 frame;
    s32 start;
    s32 arrive;
    s32 bestFrame;
    s32 found;
    s32 near;
    s32 state;
    f32 bestY;

    bestFrame = 0;
    found = 0;
    near = 0;
    state = 0;
    bestY = 99.0f;
    start = f->unk1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    frame = start;
    while (frame < 360) {
        y = &g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y;
        if (*y > 4.5f) {
            frame += 3;
            continue;
        }
        arrive = start + fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                              g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) - 5;
        if (arrive < frame) {
            if (*y < 2.0f) {
                state = 1;
                break;
            }
            if (found && bestY < *y) {
                frame = bestFrame;
                state = 2;
                break;
            }
            bestY = *y;
            bestFrame = frame;
            found = 1;
        } else {
            if (arrive < frame + 30) {
                near = 1;
            }
            if (found) {
                if (arg1 == 0) {
                    state = 2;
                    frame = g_Ball.framesUntilBallHitsGround;
                    break;
                }
                frame = bestFrame;
                state = 2;
                break;
            }
        }
        frame++;
    }
    if (frame >= 360) {
        frame = 359;
    }
    f->unk186 = frame + g_Ball.framesSinceHit;
    if (state == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y < 2.0f) {
        state = 1;
    }
    if (state == 3 && near == 0) {
        state = 4;
    }
    f->unk1DD = state;
    f->unk_0x1DA = 0;
    if (state != 1 && state != 2) {
        f->unk_0x1DA = 1;
    }
    if (dolsqrtf2((g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) *
                      (g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) +
                  (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) *
                      (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z)) < 3.0f &&
        state == 1) {
        f->unk1DB = 0;
    } else {
        f->unk1DB = 1;
    }
    if (f->unk1DB == 0) {
        if (arrive + 30 < f->unk186) {
            g_FieldingLogic.unk_0xF2 |= 1 << idx;
        }
    } else if (state == 1) {
        if (g_RunningLogic.unk_0xE + 30 >
            f->unk186 + 60 + fn_3_A6810(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.x,
                                        g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.z,
                                        lbl_3_data_4444[1].x, lbl_3_data_4444[1].z)) {
            g_FieldingLogic.unk_0xF2 |= 1 << idx;
        }
    }
}

// .text:0x0004F504 size:0x630 mapped:0x8068E598
// Catcher's version of fn_3_4EFC8: finds the frame at which fielder idx can get to the ball,
// measured from the hit, and also stops (unk1DD 3) once the ball is more than 10 units from
// home and getting further out of his reach before any catchable sample was found.
void fn_3_4F504(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32* y;
    f32* z;
    f32* x;
    s32 frame;
    s32 start;
    s32 arrive;
    s32 lastArrive;
    s32 bestFrame;
    s32 found;
    s32 near;
    s32 state;
    f32 bestY;

    lastArrive = 9999;
    bestY = 99.0f;
    bestFrame = 0;
    found = 0;
    near = 0;
    state = 0;
    start = f->unk1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    frame = start;
    while (frame < 360) {
        y = &g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y;
        if (*y > 4.5f) {
            frame += 3;
            continue;
        }
        x = &g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x;
        z = &g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z;
        arrive = start + fielderFramesToReach(f, *x, *z) - 5;
        if (arrive < frame) {
            if (*y < 2.0f) {
                state = 1;
                break;
            }
            if (found && bestY < *y) {
                frame = bestFrame;
                state = 2;
                break;
            }
            bestY = *y;
            bestFrame = frame;
            found = 1;
        } else {
            if (arrive < frame + 30) {
                near = 1;
            }
            if (found) {
                frame = bestFrame;
                state = 2;
                break;
            }
        }
        if (arrive > lastArrive && !found && dolsqrtf2(*x * *x + *z * *z) > 10.0f) {
            state = 3;
            break;
        }
        lastArrive = arrive;
        frame++;
    }
    if (frame >= 360) {
        frame = 359;
    }
    f->unk186 = frame;
    if (state == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y < 2.0f) {
        state = 1;
    }
    if (state == 3 && near == 0) {
        state = 4;
    }
    f->unk1DD = state;
    f->unk_0x1DA = 0;
    if (state != 1 && state != 2) {
        f->unk_0x1DA = 1;
    }
    if (dolsqrtf2((g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) *
                      (g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) +
                  (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) *
                      (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z)) < 3.0f &&
        state == 1) {
        f->unk1DB = 0;
    } else {
        f->unk1DB = 1;
    }
    if (f->unk1DB == 0) {
        if (arrive + 30 < f->unk186) {
            g_FieldingLogic.unk_0xF2 |= 1 << idx;
        }
    } else if (state == 1) {
        if (g_RunningLogic.unk_0xE + 30 >
            f->unk186 + 60 + fn_3_A6810(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.x,
                                        g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.z,
                                        lbl_3_data_4444[1].x, lbl_3_data_4444[1].z)) {
            g_FieldingLogic.unk_0xF2 |= 1 << idx;
        }
    }
}

// Depth zone of a field position (see fn_3_51DF0), inlined into fn_3_4FB34. x * x is written
// out twice here: with fn_3_51DF0's xSq local the float registers of the inlined copy differ.
static inline s32 fieldDepthZone(f32 x, f32 z) {
    f32 dist;

    if (40.0f + (x - z) > 0.0f && 40.0f + (-x - z) > 0.0f) {
        return 0;
    }
    if (dolsqrtf2(z * z + x * x) < 38.8f) {
        return 1;
    }
    dist = dolsqrtf2((z - 18.4f) * (z - 18.4f) + x * x);
    if (dist < 28.0f) {
        return 1;
    }
    if (dist < 37.0f) {
        return 2;
    }
    if (dist < 43.0f) {
        return 3;
    }
    return 4;
}

// .text:0x0004FB34 size:0xD64 mapped:0x8068EBC8
// Finds the frame at which fielder idx can get to the ball (frames from the hit), like
// fn_3_4EFC8 but sampling the path every few frames by his reaction level, with the catch
// height taken from the fielder, a search for the best cut-off point for outfielders who cannot
// reach it, and the result downgraded for infielders by the depth zone of the catch point.
// Non-matching: registers only (55 lines), a single swap: idx / f are r30 / r31 for r31 / r30.
void fn_3_4FB34(s32 idx) {
    f32* y;
    s32 lastArrive;
    s32 start;
    s32 arrive;
    s32 bestFrame;
    s32 frame;
    s32 found;
    s32 near;
    s32 state;
    s32 step;
    Fielder* f;
    s32 lead;
    u8 level;
    s32 zone;
    s32 angle;
    f32 bestY;
    f32 limit;
    f32 dist;

    f = &g_Fielders[idx];
    bestFrame = 0;
    bestY = 99.0f;
    limit = 4.5f;
    found = 0;
    near = 0;
    lastArrive = 9999;
    state = 0;
    step = 5;
    if (g_d_GameSettings.minigamesEnabled) {
        step = 3;
        lead = lbl_3_data_1C3C[0];
    } else {
        level = f->unk1C4;
        if (level == 0) {
            step = 2;
        }
        if (level == 1) {
            step = 3;
        }
        if (level == 3) {
            step = g_Ball.StaticRandomInt1 % 3 + 6;
        }
        if (level == 4) {
            step = g_Ball.StaticRandomInt1 % 4 + 8;
        }
        lead = lbl_3_data_1C3C[0];
        if (idx >= 6) {
            limit = f->unkF4 - 0.1f;
        }
    }
    start = f->unk1D2 - g_Ball.framesSinceHit;
    if (start < 1) {
        start = 1;
    }
    frame = start;
    while (frame < 360) {
        y = &g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y;
        if (*y > limit) {
            if (*y > 20.0f) {
                frame += 10;
                continue;
            }
            if (*y > 10.0f) {
                frame += 6;
                continue;
            }
            frame += 3;
            continue;
        }
        arrive = start + fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                                              g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
        if (arrive < frame - lead) {
            if (*y < f->unkF4) {
                state = 1;
                break;
            }
            if (found && bestY < *y) {
                frame = bestFrame;
                state = 2;
                break;
            }
            bestY = *y;
            bestFrame = frame;
            found = 1;
        } else {
            if (arrive < frame + 30) {
                if (idx >= 2 && idx <= 5 &&
                    g_Ball.physicsSubstruct.futureCoordsAndDist[frame].dist > 5.0f + f->unk70) {
                    if (arrive < frame + 10) {
                        near = 1;
                    }
                } else {
                    near = 1;
                }
            }
            if (found) {
                frame = bestFrame;
                state = 2;
                break;
            }
        }
        if (arrive > lastArrive && !found) {
            if (f->unk1C4 <= 1 && idx >= 6 && lastArrive + 15 > frame) {
                s32 sample;
                s32 j;
                s32 offset;
                s32 gain;
                s32 k;

                lastArrive -= frame;
                offset = 0;
                for (j = 5; j <= 70; j += 5) {
                    sample = frame + j;
                    arrive = start + fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[sample].pos.x,
                                                          g_Ball.physicsSubstruct.futureCoordsAndDist[sample].pos.z);
                    if (arrive < sample) {
                        offset = j;
                        break;
                    }
                }
                offset += 10;
                for (k = 5; k < 30; k += 5) {
                    gain = frame + k;
                    arrive = start + fielderFramesToReach(f, g_Ball.physicsSubstruct.futureCoordsAndDist[gain].pos.x,
                                                          g_Ball.physicsSubstruct.futureCoordsAndDist[gain].pos.z);
                    gain = arrive - gain;
                    if (lastArrive <= gain) {
                        break;
                    }
                    offset = k;
                    lastArrive = gain;
                }
                frame += offset;
            }
            state = 3;
            break;
        }
        lastArrive = arrive;
        frame += step;
    }
    if (frame >= 360) {
        frame = 359;
    }
    f->unk186 = frame;
    if (state == 2 && g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.y < 2.0f) {
        state = 1;
    }
    if (state == 3 && near == 0) {
        state = 4;
    }
    f->unk1DD = state;
    f->unk_0x1DA = 0;
    if (state != 1 && state != 2) {
        f->unk_0x1DA = 1;
    }
    dist = dolsqrtf2((g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) *
                          (g_Ball.landingSpotLocation.x - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x) +
                      (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z) *
                          (g_Ball.landingSpotLocation.z - g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z));
    if (dist < 4.0f && state == 1) {
        f->unk1DB = 0;
    } else if (dist < 5.0f && state == 1 && idx >= 6) {
        f->unk1DB = 0;
    } else {
        f->unk1DB = 1;
    }
    if (idx <= 5 && (f->unk1DD == 1 || f->unk1DD == 2)) {
        zone = (u8)fieldDepthZone(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                              g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
        if (f->unk1DD == 2) {
            if (zone >= 2) {
                f->unk1DD = 4;
            }
        } else if (zone >= 4) {
            f->unk1DD = 4;
        }
    }
    if (g_Ball.howFoulTheBallWillBe != 0 && g_Ball.maxYOfHit >= 15.0f && f->unk1DB != 0) {
        f->unk186 = g_Ball.framesUntilBallHitsGround - 3;
        f->unk1DD = 3;
        f->unk_0x1DA = 1;
        f->unk1DB = 0;
    }
    if (!g_d_GameSettings.minigamesEnabled) {
        if (f->unk1DB == 0) {
            if (arrive + 15 < f->unk186) {
                g_FieldingLogic.unk_0xF2 |= 1 << idx;
            }
        } else if (idx <= 5 && state == 1) {
            angle = fn_3_9FB8C(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.x,
                               g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.z);
            if (fn_3_9FCF8(angle, f->unk180) < 0x80) {
                if (g_RunningLogic.unk_0xE - 20 >
                    f->unk186 + 20 + fn_3_A6810(g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.x,
                                                g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk186].pos.z,
                                                lbl_3_data_4444[1].x, lbl_3_data_4444[1].z)) {
                    g_FieldingLogic.unk_0xF2 |= 1 << idx;
                }
            }
        }
    }
}

// .text:0x00050898 size:0x388 mapped:0x8068F92C
// Finds where a fielder should go to cut the ball off: nothing if the ball's line is within
// lbl_3_data_49DC[27] angle units of the fielder, else a spot on its own depth line, a later
// path sample (first one beyond its z or its distance from home), or its catch frame led by a
// per-fielder number of frames. Returns 1 when a spot was written.
s32 fn_3_50898(s32 idx, f32* outX, f32* outZ) {
    Fielder* f = &g_Fielders[idx];
    s32 frame = f->unk186 - g_Ball.framesSinceHit + 1;
    s32 angle;
    s32 i;

    angle = fn_3_9FB8C(g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.x,
                       g_Ball.physicsSubstruct.futureCoordsAndDist[frame].pos.z);
    if (fn_3_9FCF8(angle, f->unk180) < lbl_3_data_49DC[27]) {
        return 0;
    }
    /* FAKEMATCH: the goto sends Toy Field straight to the z scan without a second mode test. */
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        goto scanByZ;
    }
    if (idx <= 5) {
        if ((idx == 3 && angle > f->unk180) || (idx == 5 && angle < f->unk180)) {
            *outX = f->unk28;
            *outZ = f->pos[2];
            return 1;
        }
        i = frame + lbl_3_data_48A4[0][f->unk1C4];
        *outX = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *outZ = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else if (idx == 7) {
    scanByZ:
        for (i = 60; i < 240; i += 5) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z > f->pos[2]) {
                break;
            }
        }
        if (i >= 240) {
            return 0;
        }
        *outX = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *outZ = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else if ((idx == 6 && f->unk180 > angle) || (idx == 8 && f->unk180 < angle)) {
        for (i = 60; i < 240; i += 5) {
            if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > f->unk70) {
                break;
            }
        }
        if (i >= 240) {
            return 0;
        }
        *outX = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *outZ = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    } else {
        i = frame + lbl_3_data_48A4[1][f->unk1C4];
        *outX = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.x;
        *outZ = g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.z;
    }
    return 1;
}

// .text:0x00050C20 size:0x1B8 mapped:0x8068FCB4
void fn_3_50C20(s32 fielderIdx, f32* x, f32* z) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 ang;
    f32 nx;
    f32 nz;

    ang = fn_3_9FB8C(f->unk28 - f->pos[0], f->unk2C - f->pos[2]);
    if (fielderIdx == 7) {
        if (ang > 0x200 && ang < 0x600) {
            *x = f->pos[0];
            *z = f->unk2C;
        } else {
            *x = f->unk28;
            *z = f->pos[2];
        }
        f->unk18A = lbl_3_data_48F8[f->unk1C4];
    } else if (fielderIdx == 8) {
        if (ang > 0x100 && ang < 0x600) {
            nx = f->pos[0] / f->unk70;
            nz = f->pos[2] / f->unk70;
            *x = nx * (10.0f + f->unk70);
            *z = nz * (10.0f + f->unk70);
        } else {
            *x = f->unk28;
            *z = f->pos[2];
        }
        f->unk18A = lbl_3_data_48F8[f->unk1C4];
    } else {
        if (ang > 0x200 && ang < 0x700) {
            nx = f->pos[0] / f->unk70;
            nz = f->pos[2] / f->unk70;
            *x = nx * (10.0f + f->unk70);
            *z = nz * (10.0f + f->unk70);
        } else {
            *x = f->unk28;
            *z = f->pos[2];
        }
        f->unk18A = lbl_3_data_48F8[f->unk1C4];
    }
}

// .text:0x00050DD8 size:0x448 mapped:0x8068FE6C
// Cut-off run for fielders 3 and 5 to 8. arg3 == 0 starts it: remembers the wanted spot and, if
// it is far enough away, replaces it with the cut-off spot from fn_3_50898. Later calls first
// hold the fielder's current target, then blend toward the remembered spot over 30 frames.
s32 fn_3_50DD8(s32 fielderIdx, f32* x, f32* z, s32 arg3) {
    Fielder* f = &g_Fielders[fielderIdx];
    /* FAKEMATCH: view local for the padded 0x188 / 0x20E fields, as in fn_3_2F924. */
    f32 stepX;
    f32 stepZ;
    f32 scale;

    if (g_d_GameSettings.minigamesEnabled) {
        return 0;
    }
    if (fielderIdx == 0 || fielderIdx == 1 || fielderIdx == 2 || fielderIdx == 4) {
        return 0;
    }
    if (g_Ball.someCollisionInd != 0) {
        f->unk18A = 0;
        return 0;
    }
    if (arg3 == 0) {
        f->unk28 = *x;
        f->unk2C = *z;
        if (dolsqrtf2((f->pos[0] - f->unk28) * (f->pos[0] - f->unk28) +
                      (f->pos[2] - f->unk2C) * (f->pos[2] - f->unk2C)) < lbl_3_data_4930[31]) {
            return 0;
        }
        if (fn_3_50898(fielderIdx, &stepX, &stepZ) != 0) {
            *x = stepX;
            *z = stepZ;
        }
        f->unk18A = 1;
        f->unk_0x188 = 30;
    } else if (f->unk_0x20E == 0) {
        if (f->unk18A > lbl_3_data_48A4[2][f->unk1C4]) {
            f->unk_0x20E = 1;
        } else if (dolsqrtf2((f->unk20 - f->pos[0]) * (f->unk20 - f->pos[0]) +
                             (f->unk24 - f->pos[2]) * (f->unk24 - f->pos[2])) < lbl_3_data_4930[32]) {
            f->unk_0x20E = 1;
        }
        *x = f->unk20;
        *z = f->unk24;
    } else {
        stepX = f->unk28 - f->unk20;
        stepZ = f->unk2C - f->unk24;
        f->unk_0x188--;
        if (f->unk_0x188 <= 0) {
            *x = f->unk28;
            *z = f->unk2C;
            f->unk18A = 0;
        } else {
            scale = 1.0f / f->unk_0x188;
            stepX *= scale;
            stepZ *= scale;
            *x = f->unk20 + stepX;
            *z = f->unk24 + stepZ;
        }
    }
    return 1;
}

// .text:0x00051220 size:0x42C mapped:0x806902B4
// Speed multiplier for a sprint charge level: 1 at no charge, 1 + lbl_3_data_4B98 at the maximum.
static inline f32 chargeSpeed(s32 level, s32 max) {
    f32 ratio = (f32)level / (f32)max;

    return ratio * lbl_3_data_4B98 + 1.0f;
}

// Per-frame update of the fielding side's sprint charge: counts button presses to start it,
// builds the charge up to its maximum, and winds the speed multiplier back down to 1.
void fn_3_51220(void) {
    Fielder* f;

    if (g_FieldingLogic.unk70->unk1A != 0) {
        if (g_FieldingLogic.unk70->unkC < 0x7FFE) {
            g_FieldingLogic.unk70->unkC++;
        } else {
            g_FieldingLogic.unk70->unkC = 0x7FFF;
        }
        if (g_FieldingLogic.unk70->unk_0xE < 0x7FFE) {
            g_FieldingLogic.unk70->unk_0xE++;
        } else {
            g_FieldingLogic.unk70->unk_0xE = 0x7FFF;
        }
        g_FieldingLogic.unk70->unk_0x12++;
        if (g_FieldingLogic.unk70->unk1A == 4 || g_FieldingLogic.unk70->unk1A == 3) {
            g_FieldingLogic.unk70->unk_0x18--;
            if (g_FieldingLogic.unk70->unk_0x18 == 0) {
                g_FieldingLogic.unk70->unk1A = 0;
                g_FieldingLogic.unk70->unkC = -1;
                g_FieldingLogic.unk70->unk_0xE = -1;
                g_FieldingLogic.unk70->unk_0x14 = -1;
                g_FieldingLogic.unk70->unk8 = 1.0f;
            } else {
                g_FieldingLogic.unk70->unk8 = (g_FieldingLogic.unk70->unk8 - 1.0f) * (1.0f - 1.0f / g_FieldingLogic.unk70->unk_0x18);
                g_FieldingLogic.unk70->unk8 += 1.0f;
            }
            return;
        }
        if (g_FieldingLogic.unk70->unkC == 1) {
            g_FieldingLogic.unk70->unk_0x16++;
            g_FieldingLogic.unk70->unk_0x10 += lbl_3_data_4B9C[0];
            if (g_FieldingLogic.unk70->unk_0x10 >= lbl_3_data_4B9C[1]) {
                g_FieldingLogic.unk70->unk_0x10 = lbl_3_data_4B9C[1];
                g_FieldingLogic.unk70->unk1A = 2;
                if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE || g_Practice.practiceType_2 == PRACTICE_TYPE_FIELDING ||
                    g_Practice.practiceLevel == 2) {
                    g_Practice._1CB = 1;
                }
            }
        } else if (g_FieldingLogic.unk70->unkC >= lbl_3_data_4B9C[2]) {
            f = &g_Fielders[g_FieldingLogic.unk70->unk_0x14];
            if (f->unk19E == -1) {
                g_FieldingLogic.unk70->unk1A = 4;
                g_FieldingLogic.unk70->unk_0x18 = lbl_3_data_4B9C[4];
                g_FieldingLogic.unk70->unk_0x0 = f->unk38;
                g_FieldingLogic.unk70->unk_0x4 = f->unk3C;
            } else {
                g_FieldingLogic.unk70->unk1A = 3;
                g_FieldingLogic.unk70->unk_0x18 = lbl_3_data_4B9C[5];
            }
            return;
        }
        g_FieldingLogic.unk70->unk8 = chargeSpeed(g_FieldingLogic.unk70->unk_0x10, lbl_3_data_4B9C[1]);
        return;
    }
    if (g_FieldingLogic.unk70->unkC < 0) {
        return;
    }
    if (g_FieldingLogic.unk70->unk_0xE < 0) {
        g_FieldingLogic.unk70->unk_0xE = 0;
        g_FieldingLogic.unk70->unk_0x10 = 0;
        g_FieldingLogic.unk70->unk_0x14 = -1;
        g_FieldingLogic.unk70->unk_0x16 = 0;
    }
    if (g_FieldingLogic.unk70->unkC < 0x7FFE) {
        g_FieldingLogic.unk70->unkC++;
    } else {
        g_FieldingLogic.unk70->unkC = 0x7FFF;
    }
    if (g_FieldingLogic.unk70->unk_0xE < 0x7FFE) {
        g_FieldingLogic.unk70->unk_0xE++;
    } else {
        g_FieldingLogic.unk70->unk_0xE = 0x7FFF;
    }
    if (g_FieldingLogic.unk70->unkC >= lbl_3_data_4B9C[2]) {
        g_FieldingLogic.unk70->unkC = -1;
        g_FieldingLogic.unk70->unk_0xE = -1;
        g_FieldingLogic.unk70->unk_0x14 = -1;
        return;
    }
    if (g_FieldingLogic.unk70->unkC == 1) {
        g_FieldingLogic.unk70->unk_0x16++;
    }
    if (g_FieldingLogic.unk70->unk_0x16 >= lbl_3_data_4B9C[3]) {
        if (g_d_GameSettings.minigamesEnabled) {
            g_FieldingLogic.unk70->unk_0x14 = g_Minigame.minigameRelatedIndex;
        } else {
            g_FieldingLogic.unk70->unk_0x14 = g_FieldingLogic.unkB0;
        }
        g_FieldingLogic.unk70->unk_0x12 = 0;
        g_FieldingLogic.unk70->unk1A = 1;
        g_FieldingLogic.unk70->unk8 = 1.0f;
        g_FieldingLogic.unk70->unkC = -1;
        g_FieldingLogic.unk70->unk_0x10 = lbl_3_data_4B9C[0];
    }
}

// .text:0x0005164C size:0x14C mapped:0x806906E0
s32 fn_3_5164C(s32 idx, VecXYZ* result) {
    Fielder* f = &g_Fielders[idx];
    f32 x = f->pos[0] + f->unk30;
    f32 z = f->pos[2] + f->unk34;
    f32 limit;
    f32 negativeX;
    f32 delta;
    f32 product;
    s32 status = 0;
    if (x > 0.0f) {
        if (x > z) {
            product = 0.5f * (x - z);
            x = z + product;
            z = x;
            status = 2;
        }
    } else {
        delta = -x;
        if (delta > z) {
            product = 0.5f * (delta - z);
            z += product;
            x = -z;
            status = 2;
        }
    }
    limit = lbl_3_data_4444[2].z;
    delta = z - limit;
    if (!(delta > x)) {
        negativeX = -x;
        if (!(delta > negativeX)) {
            if (x > 0.0f) {
                delta = limit - z;
                product = 0.5f * (x - delta);
                x = delta + product;
                z = -x + limit;
                status = 2;
            } else {
                delta = limit - z;
                product = 0.5f * (negativeX - delta);
                x = -delta - product;
                z = x + limit;
                status = 2;
            }
        }
    }
    if (z <= lbl_3_data_4444[2].x) return 1;
    result->x = x;
    result->z = z;
    return status;
}

// .text:0x00051798 size:0x658 mapped:0x8069082C
s32 fn_3_51798(s32 idx, VecXYZ* out) {
    return 0;
}

// .text:0x00051DF0 size:0x294 mapped:0x80690E84
// Classifies a field position into a depth zone: 0 behind the foul lines, 1 inside the
// infield arc or near the mound, then 2 to 4 by distance from the mound.
/* FAKEMATCH: same body as fieldDepthZone; as a wrapper of the inline it does not match (twin
 * problem, see the unit notes). */
s32 fn_3_51DF0(f32 x, f32 z) {
    f32 xSq;
    f32 dist;

    if (40.0f + (x - z) > 0.0f && 40.0f + (-x - z) > 0.0f) {
        return 0;
    }
    xSq = x * x;
    if (dolsqrtf2(z * z + xSq) < 38.8f) {
        return 1;
    }
    dist = dolsqrtf2((z - 18.4f) * (z - 18.4f) + xSq);
    if (dist < 28.0f) {
        return 1;
    }
    if (dist < 37.0f) {
        return 2;
    }
    if (dist < 43.0f) {
        return 3;
    }
    return 4;
}

// .text:0x00052084 size:0x25C mapped:0x80691118
// Distance from a point to a fielder: straight-line when the fielder is nearly still,
// otherwise the perpendicular distance from the point to the fielder's line of travel.
f32 fn_3_52084(s32 idx, f32 x, f32 z) {
    Fielder* f = &g_Fielders[idx];
    f32 dx;
    f32 dz;
    f32 along;
    f32 distSq;

    if (f->unk50 < 0.01f) {
        return dolsqrtf2((f->pos[0] - x) * (f->pos[0] - x) + (f->pos[2] - z) * (f->pos[2] - z));
    }
    dz = z - f->pos[2];
    dx = x - f->pos[0];
    along = f->unk38 * dx + f->unk3C * dz;
    distSq = dx * dx + dz * dz - along * along;
    if (distSq < 0.0f) {
        return 0.0f;
    }
    return dolsqrtf2(distSq);
}

// .text:0x000522E0 size:0x280 mapped:0x80691374
// Predicts where a fielder running along (dirX, dirZ) will be after the given number of
// frames, ramping its speed up to top speed first; also returns the distance covered.
void fn_3_522E0(s32 idx, f32 dirX, f32 dirZ, s32 frames, f32* outX, f32* outZ, f32* outDist) {
    Fielder* f = &g_Fielders[idx];
    f32 total = 0.0f;
    f32 speed = f->unk50;
    f32 unitX;
    f32 unitZ;
    f32 len;
    s32 i;
    s16 angle;

    if (0.0f == dirX && 0.0f == dirZ) {
        *outX = f->pos[0];
        *outZ = f->pos[2];
        *outDist = total;
        return;
    }
    len = dolsqrtf2(dirX * dirX + dirZ * dirZ);
    unitX = dirX / len;
    unitZ = dirZ / len;
    /* A fielder already moving that has to turn more than 0x2A8 angle units starts from rest. */
    angle = fn_3_9FB8C(unitX, unitZ);
    if (!(f->unk50 < 0.05f) && f->unk19A >= 0 && fn_3_9FCF8(angle, f->unk19A) > 0x2A8) {
        speed = 0.0f;
    }
    for (i = 0; i <= f->unk1D1; i++) {
        speed += f->unk5C;
        if (speed > f->unk58) {
            total += f->unk58;
            break;
        }
        total += speed;
    }
    frames -= i + 1;
    total += f->unk58 * frames;
    *outDist = total;
    *outX = unitX * total + f->pos[0];
    *outZ = unitZ * total + f->pos[2];
}

// .text:0x00052560 size:0x17C mapped:0x806915F4
s32 fn_3_52560(s32 fielderIdx, f32 x, f32 z) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 dist;
    f32 speed;
    u32 delay;

    if (x == f->pos[0] && z == f->pos[2]) {
        return 1;
    }
    dist = dolsqrtf2((x - f->pos[0]) * (x - f->pos[0]) + (z - f->pos[2]) * (z - f->pos[2]));
    delay = f->unk1D1 / 2;
    if (f->unk58 == 0.0f) {
        speed = 1.0f;
    } else {
        speed = f->unk58;
    }
    return delay + (s32)(dist / speed);
}

// .text:0x000526DC size:0x870 mapped:0x80691770
void fn_3_526DC(s32 fielderIdx) {
    return;
}

// .text:0x00052F4C size:0x1A0 mapped:0x80691FE0
void fn_3_52F4C(s32 fielderIdx, f32 x, f32 z) {
    Fielder* f = &g_Fielders[fielderIdx];
    f32 dx;
    f32 dz;

    f->prevPos[0] = x;
    f->prevPos[2] = z;
    dx = x - f->pos[0];
    dz = z - f->pos[2];
    if (dx == 0.0f && dz == 0.0f) {
        f->unk50 = 0.0f;
        f->unk68 = 0.0f;
    } else {
        f->unk64 = atan2(dz, dx);
        f->unk68 = dolsqrtf2(dx * dx + dz * dz);
    }
    f->unk1D9 = 1;
}

// .text:0x000530EC size:0x44 mapped:0x80692180

void fn_3_530EC(int index) {
    // Declaring the pointer but not immediately calculating it.
    Fielder* fielder;
    fielder = &g_Fielders[index];

    fielder->prevPos[0] = fielder->pos[0];
    fielder->prevPos[1] = fielder->pos[1];
    fielder->prevPos[2] = fielder->pos[2];

    // These use f0
    fielder->unk30 = lbl_3_rodata_B20;
    fielder->unk34 = lbl_3_rodata_B20;
    fielder->unk50 = lbl_3_rodata_B20;
    fielder->unk68 = lbl_3_rodata_B20;
}

// .text:0x00053130 size:0x5FC mapped:0x806921C4
int fn_3_53130(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    AnimationStruct* anim = g_hugeAnimStruct.AnimationStructPtrs[9];
    s32 minigameSlot;

    if (g_d_GameSettings.minigamesEnabled) {
        minigameSlot = g_Minigame.players.fielderRosterIDs[idx - 2];
        anim = g_hugeAnimStruct.AnimationStructPtrs[minigameSlot];
    }
    if (f->unk1D3 == 0xC && anim != NULL && anim->animID >= 0x11 && anim->animID <= 0x1C) {
        return 2;
    }
    if (f->unk20F != 0) {
        fn_3_25648(idx);
        return 2;
    }
    if (f->unk210 != 0) {
        fn_3_251E4(idx);
        return 2;
    }
    if (f->unk211 != 0) {
        fn_3_A96FC(idx);
        return 2;
    }
    if (f->unk252 == 0 && f->unk_25B != 0) {
        if (f->unk25A == 2 && f->unk1ED != 0) {
            return 2;
        }
        f->unk_25B = 0;
    } else if (f->unk25A == 2 && f->unk1ED != 0) {
        return 2;
    }
    if (f->unk252 == 0 && f->unk_0x262 != 0) {
        slideAfterCatch(idx);
        return 2;
    }
    if (g_Ball._1BDF != 0) {
        return 2;
    }
    if (f->unk25E >= 3) {
        if (f->unk25E == 3) {
            f->unk150 *= lbl_3_data_4930[14];
            f->unk158 *= lbl_3_data_4930[14];
            f->pos[0] += f->unk150;
            f->pos[2] += f->unk158;
            f->prevPos[0] = f->pos[0];
            f->prevPos[2] = f->pos[2];
            f->unk1F0 = 1;
        } else if (f->unk25E == 4) {
            f->unk50 = 0.0f;
            f->unk25F--;
            if (f->unk25F == 0) {
                f->unk25E = 0;
            }
        }
        return 1;
    }
    if (f->unk205 != 0) {
        f->unk206 = 0;
        if (f->unk205 == 1) {
            f32 dx = (f->unk128 - f->pos[0]) / f->unk1B2;
            f32 dz = (f->unk130 - f->pos[2]) / f->unk1B2;
            f->pos[0] += dx;
            f->pos[2] += dz;
            f->unk154 -= lbl_3_data_4930[18];
            f->unk148 += f->unk154;
            if (f->unk148 < 0.0f) {
                f->unk148 = 0.0f;
            }
            f->unk1B2--;
            if (f->unk1B2 <= 0) {
                f->unk205 = 2;
            }
        } else if (f->unk205 == 2) {
            fn_3_2FB9C(idx);
            f->unk1B2 = 0;
        } else if (f->unk205 >= 3) {
            fn_3_2FF2C(idx);
            goto wallUpdateDone;
        }
        f->unk30 = f->pos[0] - f->unkD4;
        f->unk34 = f->pos[2] - f->unkD8;
wallUpdateDone:
        return 1;
    }
    if (f->unk207 != 0) {
        fn_3_2F924(idx);
        return 1;
    }
    if (f->unk203 != 0) {
        fn_3_2F574(idx);
        return 1;
    }
    if (f->unk1EE != 0) {
        return 2;
    }
    if (f->unk1EF != 0) {
        return 2;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC) {
        if (((PiranhaFielderView*)&g_Minigame)->fielders[minigameSlot] != 0) {
            return 2;
        }
    } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        if (g_Minigame.starDashStunType[minigameSlot] == 1 || g_Minigame.starDashStunType[minigameSlot] == 2) {
            return 2;
        }
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
        return 0;
    }
    return f->unk1D2 > g_Ball.framesSinceHit;
}

// .text:0x0005372C size:0x7BC mapped:0x806927C0
void fn_3_5372C(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    s32 i;
    s16 base = f->unk18C;
    f32 distance;
    f32 dx, dz, dx2, dz2;

    if (base >= 0 && base <= 3) {
        dx = lbl_3_data_4444[base].x - f->pos[0];
        dz = lbl_3_data_4444[base].z - f->pos[2];
        dx2 = dx * dx;
        dz2 = dz * dz;
        distance = dolsqrtf2(dx2 + dz2);
        if (lbl_3_data_4780[f->unk1C9] > distance) {
            g_FieldingLogic.unk101[f->unk18C] = 1;
            f->unk1F5 = f->unk18C;
            if (fielderIdx == 0 && f->unk1D8 == 1) {
                f->unk1D8 = 0;
            }
        }
        if (g_Ball.fielderWBallIndex == fielderIdx && g_FieldingLogic.unkD0[f->unk18C] != fielderIdx &&
            g_FieldingLogic.unkD0[f->unk18C] >= 0 && g_FieldingLogic.unk101[f->unk18C] != 0) {
            releaseFielderBase(fielderIdx);
        }
    } else if (g_Ball.fielderWBallIndex == fielderIdx) {
        for (i = 0; i < 4; i++) {
            dx = lbl_3_data_4444[i].x - f->pos[0];
            dz = lbl_3_data_4444[i].z - f->pos[2];
            dx2 = dx * dx;
            dz2 = dz * dz;
            distance = dolsqrtf2(dx2 + dz2);
            if (lbl_3_data_4780[f->unk1C9] > distance) {
                releaseFielderBase(g_FieldingLogic.unkD0[i]);
                f->unk18C = i;
                g_FieldingLogic.unkD0[i] = fielderIdx;
                f->unk1D7 = 1;
                g_FieldingLogic.unk101[i] = 1;
                break;
            }
        }
    }
    if (f->unk1F5 >= 0) {
        dx = lbl_3_data_4444[f->unk1F5].x - f->pos[0];
        dz = lbl_3_data_4444[f->unk1F5].z - f->pos[2];
        dx2 = dx * dx;
        dz2 = dz * dz;
        distance = dolsqrtf2(dx2 + dz2);
        if (g_Ball.fielderWBallIndex == fielderIdx) {
            if (0.4f + lbl_3_data_4780[f->unk1C9] < distance) {
                f->unk1F5 = -1;
            }
        } else if (0.8f + lbl_3_data_4780[f->unk1C9] < distance) {
            f->unk1F5 = -1;
        }
    }
    if (f->unk203 != 0) {
        f->unk1F5 = -1;
    }
    if (f->unk1F5 < 0) {
        for (i = 0; i < 4; i++) {
            if (g_FieldingLogic.unkD0[i] == fielderIdx) {
                g_FieldingLogic.unk101[i] = 0;
                break;
            }
        }
    }
}

// .text:0x00053EE8 size:0x60 mapped:0x80692F7C
void fn_3_53EE8(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    if (idx == -1) return;
    f->unk1D3 = 0x13;
    if (lbl_3_data_3C40.unk98 >= 0) {
        g_FieldingLogic.unk_F8[idx] = (u8)lbl_3_data_3C40.unk98;
    }
    f->unk1D5 = 0;
    f->unk1D6 = 0;
    f->unk1A4 = 0;
    f->unk1AC = 0;
    f->unk1FF = 0;
}

// .text:0x00053F48 size:0x570 mapped:0x80692FDC
void fn_3_53F48(void) {
    s32 i, j;
    VecXYZ hit;
    for (i = 0; i < 8; i++) {
        Fielder* a = &g_Fielders[i];
        if (a->unk178 < 0) {
            continue;
        }
        for (j = i + 1; j < 9; j++) {
            Fielder* b = &g_Fielders[j];
            f32 dx, dz;
            f32 centerX, centerZ, normalX, normalZ;
            f32 xSquare, zSquare, distance, radius, fraction;
            if (b->unk178 < 0) {
                continue;
            }
            dx = b->pos[0] - a->pos[0];
            dz = b->pos[2] - a->pos[2];
            xSquare = dx * dx;
            zSquare = dz * dz;
            distance = dolsqrtf2(xSquare + zSquare);
            radius = lbl_3_data_476C[a->unk1C9] + lbl_3_data_476C[b->unk1C9];
            if (!(distance < radius)) {
                continue;
            }
            fraction = lbl_3_data_476C[a->unk1C9] / radius;
            centerX = a->pos[0] + fraction * (b->pos[0] - a->pos[0]);
            centerZ = a->pos[2] + fraction * (b->pos[2] - a->pos[2]);
            normalX = centerX - a->pos[0];
            normalZ = centerZ - a->pos[2];
            distance = dolsqrtf2(normalX * normalX + normalZ * normalZ);
            if (!(distance > 0.0f)) {
                continue;
            }
            normalX /= distance;
            normalZ /= distance;
            if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH) {
                s32 first = g_Minigame.players.fielderRosterIDs[i - 2];
                s32 second = g_Minigame.players.fielderRosterIDs[j - 2];
                if (g_Minigame.starDashStunType[first] != 0 || g_Minigame.starDashStunType[second] != 0) {
                    continue;
                }
                if (first == (s8)g_Minigame._1D6D) {
                    g_Minigame.starDashStunType[second] = 1;
                    ((StarDashContactView*)&g_Minigame)->displacement[second].x = b->pos[0] - a->pos[0];
                    ((StarDashContactView*)&g_Minigame)->displacement[second].z = b->pos[2] - a->pos[2];
                    fn_3_13A048(first, second);
                    continue;
                } else if (second == (s8)g_Minigame._1D6D) {
                    g_Minigame.starDashStunType[first] = 1;
                    ((StarDashContactView*)&g_Minigame)->displacement[first].x = a->pos[0] - b->pos[0];
                    ((StarDashContactView*)&g_Minigame)->displacement[first].z = a->pos[2] - b->pos[2];
                    fn_3_13A048(second, first);
                    continue;
                }
            }
            if (a->unk50 <= 0.0f) {
                b->pos[0] = a->pos[0] + normalX * (lbl_3_data_476C[a->unk1C9] + lbl_3_data_476C[b->unk1C9]);
                b->pos[2] = a->pos[2] + normalZ * (lbl_3_data_476C[a->unk1C9] + lbl_3_data_476C[b->unk1C9]);
            } else if (b->unk50 <= 0.0f) {
                a->pos[0] = b->pos[0] - normalX * (lbl_3_data_476C[a->unk1C9] + lbl_3_data_476C[b->unk1C9]);
                a->pos[2] = b->pos[2] - normalZ * (lbl_3_data_476C[a->unk1C9] + lbl_3_data_476C[b->unk1C9]);
            } else {
                a->pos[0] = centerX - normalX * lbl_3_data_476C[a->unk1C9];
                a->pos[2] = centerZ - normalZ * lbl_3_data_476C[a->unk1C9];
                b->pos[0] = centerX + normalX * lbl_3_data_476C[b->unk1C9];
                b->pos[2] = centerZ + normalZ * lbl_3_data_476C[b->unk1C9];
            }
            if (fn_3_51798(i, &hit) != 0) {
                a->pos[0] = a->unkD4;
                a->pos[2] = a->unkD8;
            }
            if (fn_3_51798(j, &hit) != 0) {
                b->pos[0] = b->unkD4;
                b->pos[2] = b->unkD8;
            }
        }
    }
}

// .text:0x000544B8 size:0x448 mapped:0x8069354C
void fn_3_544B8(void) {
    return;
}

// .text:0x00054900 size:0x258 mapped:0x80693994
void fn_3_54900(s32 fielderIdx) {
    Fielder *temp_r31;
    f32 var_f2;
    f32 var_f3;
    s32 var_r4;

    temp_r31 = &g_Fielders[fielderIdx];
    var_r4 = g_RunningLogic.unk4;
    if ((s8) (u8) temp_r31->unk1F5 >= 0) {
        var_f2 = lbl_3_data_4444[4].x;
        var_f3 = lbl_3_data_4444[4].z;
        goto block_28;
    }
    if ((u8) g_RunningLogic.unk10 == 0) {
        temp_r31->unk4C = (f32) temp_r31->unk48;
        temp_r31->unk_0x1F2 = 1;
        return;
    }
    if ((s16) g_Ball.AtBat_ContactResult == 3) {
        var_r4 &= 0xFFF0;
    }
    switch (var_r4) {                               /* irregular */
    case 0x1:
        var_f2 = lbl_3_data_4444[1].x;
        var_f3 = lbl_3_data_4444[1].z;
        break;
    case 0x10:
        var_f2 = (0.7f * lbl_3_data_4444[2].x) + (0.3f * lbl_3_data_4444[1].x);
        var_f3 = (0.7f * lbl_3_data_4444[2].z) + (0.3f * lbl_3_data_4444[1].z);
        break;
    case 0x100:
        var_f2 = (0.7f * lbl_3_data_4444[3].x) + (0.3f * lbl_3_data_4444[2].x);
        var_f3 = (0.7f * lbl_3_data_4444[3].z) + (0.3f * lbl_3_data_4444[2].z);
        break;
    case 0x11:
        var_f2 = 0.5f * (lbl_3_data_4444[1].x + lbl_3_data_4444[2].x);
        var_f3 = 0.5f * (lbl_3_data_4444[1].z + lbl_3_data_4444[2].z);
        break;
    case 0x110:
        var_f2 = 0.5f * (lbl_3_data_4444[2].x + lbl_3_data_4444[3].x);
        var_f3 = 0.5f * (lbl_3_data_4444[2].z + lbl_3_data_4444[3].z);
        break;
    case 0x111:
        var_f2 = (0.3f * lbl_3_data_4444[3].x) + (0.7f * lbl_3_data_4444[2].x);
        var_f3 = (0.3f * lbl_3_data_4444[3].z) + (0.7f * lbl_3_data_4444[2].z);
        break;
    case 0x101:
        var_f2 = lbl_3_data_4444[4].x;
        var_f3 = lbl_3_data_4444[4].z;
        break;
    default:
        var_f2 = lbl_3_data_4444->x;
        var_f3 = lbl_3_data_4444->z;
        break;
    }
block_28:
    temp_r31->unk48 = (f32) atan2((f64) (var_f3 - temp_r31->pos[2]), (f64) (var_f2 - temp_r31->pos[0]));
}

// .text:0x00054B58 size:0x818 mapped:0x80693BEC
void fn_3_54B58(s32 idx) {
    return;
}

// .text:0x00055370 size:0x23C mapped:0x80694404
// Per-frame fielder update: steps every active fielder, refreshes its distance from home and
// unit velocity, then (outside minigames) carries the ball with the fielder holding it.
void fn_3_55370(void) {
    s32 i;
    Fielder* f;
    s16 holder;

    for (i = 0; i < 9; i++) {
        f = &g_Fielders[i];
        if (!g_d_GameSettings.minigamesEnabled || g_Minigame.minigameRelatedIndex == i) {
            fn_3_54B58(i);
            f->unk7C = fn_3_9CE0(f->pos[0], f->pos[2]);
            if (0.0f == f->unk50) {
                f->unk38 = 0.0f;
                f->unk3C = 0.0f;
            } else {
                f->unk38 = f->unk30 / f->unk50;
                f->unk3C = f->unk34 / f->unk50;
            }
            f->unk_0x1EA = 0;
            f->unk_0x217 = 0;
        }
    }
    fn_3_544B8();
    if (g_d_GameSettings.minigamesEnabled) {
        fn_3_53F48();
        return;
    }
    holder = g_Ball.fielderWBallIndex;
    if (holder >= 0) {
        g_Ball.AtBat_Contact_BallPos.x = g_Fielders[holder].pos[0];
        g_Ball.AtBat_Contact_BallPos.y = g_Fielders[holder].pos[1];
        g_Ball.AtBat_Contact_BallPos.z = g_Fielders[holder].pos[2];
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x = g_Ball.AtBat_Contact_BallPos.x;
        g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z = g_Ball.AtBat_Contact_BallPos.z;
        g_Ball.ballDistanceFromHome = dolsqrtf2(g_Ball.AtBat_Contact_BallPos.x * g_Ball.AtBat_Contact_BallPos.x +
                                                g_Ball.AtBat_Contact_BallPos.z * g_Ball.AtBat_Contact_BallPos.z);
    }
}

// .text:0x000555AC size:0x164 mapped:0x80694640
void fn_3_555AC(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    f32 lo;
    f32 hi;

    f->unk1DE = 0;
    if (f->pos[2] > 45.0f) {
        return;
    }
    if (f->pos[2] < -5.0f) {
        return;
    }
    if (f->pos[0] > 25.0f) {
        return;
    }
    if (f->pos[0] < -25.0f) {
        return;
    }
    if (f->pos[2] > lbl_3_data_4444[1].z) {
        lo = lbl_3_data_4444[2].z - 2.0f;
        hi = 4.0f + lbl_3_data_4444[2].z;
        if (f->pos[0] > 0.0f) {
            if (f->pos[2] > -f->pos[0] + lo && f->pos[2] < -f->pos[0] + hi) {
                f->unk1DE = 2;
            }
        } else if (f->pos[2] > f->pos[0] + lo && f->pos[2] < f->pos[0] + hi) {
            f->unk1DE = 3;
        }
    } else {
        lo = lbl_3_data_4444[0].z - 4.0f;
        hi = 2.0f + lbl_3_data_4444[0].z;
        if (f->pos[0] > 0.0f) {
            if (f->pos[2] > f->pos[0] + lo && f->pos[2] < f->pos[0] + hi) {
                f->unk1DE = 1;
            }
        } else if (f->pos[2] > -f->pos[0] + lo && f->pos[2] < -f->pos[0] + hi) {
            f->unk1DE = 4;
        }
    }
}

// .text:0x00055710 size:0x208 mapped:0x806947A4
void fn_3_55710(s32 idx) {
    Fielder* f;
    s32 i;
    InMemRunnerType* r;
    s32 base;

    f = &g_Fielders[idx];
    base = f->unk1F5;
    if (g_FieldingLogic.unk116 != 0) {
        if (g_Runners[g_FieldingLogic.unk11B].baseStandingOn >= 0 ||
            g_Runners[g_FieldingLogic.unk11B].runnerOnFieldOrOutOrScored == 2) {
            g_FieldingLogic.unk116 = 0;
            g_FieldingLogic.unkEC = 0;
        }
        return;
    }
    if (g_FieldingLogic.unk125 >= 0) {
        base = g_FieldingLogic.unk125;
    }
    if (base < 0) {
        return;
    }
    for (i = 3, r = &g_Runners[3]; i >= 0; r--, i--) {
        if (r->runnerOnFieldOrOutOrScored == 1 && r->forceOutCd <= 0 &&
            r->baseRunningTowards == base && r->tagUpInd == 0 && r->baseStandingOn < 0 &&
            r->actionCode != 0) {
            if (r->actionCode == 2) {
                f->unk211 = 2;
                f->unk212 = 0;
                g_FieldingLogic.unk116 = 2;
                g_FieldingLogic.unkEC = 6;
                g_FieldingLogic.unk111 = 7;
                g_FieldingLogic.unk13F = 2;
                f->unk213 = i;
                if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0) {
                    fn_3_6C854(g_GameLogic.teamFielding, 2);
                }
            } else if (r->actionCode == 3) {
                f->unk211 = 1;
                f->unk212 = 0;
                g_FieldingLogic.unk116 = 1;
                g_FieldingLogic.unkEC = r->actionFrames_countDown;
                g_FieldingLogic.unk111 = 6;
                g_FieldingLogic.unk13F = 1;
                f->unk213 = i;
            } else if (r->actionFrames_countDown < 6) {
                g_FieldingLogic.unk116 = 2;
                g_FieldingLogic.unkEC = 6;
            } else {
                g_FieldingLogic.unk116 = 1;
                g_FieldingLogic.unkEC = r->actionFrames_countDown;
            }
            g_FieldingLogic.unk11B = i;
            return;
        }
    }
}

// .text:0x00055918 size:0x3AC mapped:0x806949AC
// End-of-frame fielding bookkeeping: sends fielders to action 0x11 after the third out, resets
// or parks them on a dead ball, and advances the throw and relay frame counters.
void fn_3_55918(void) {
    s32 i;

    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
        fn_3_41D78();
    }
    if (g_Strikes.outs >= 3 && g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        for (i = 0; i < 9; i++) {
            if (g_Fielders[i].unk1D3 != 0x11 && (g_Ball.fielderWBallIndex != i || g_FieldingLogic.unk116 == 0) &&
                g_Fielders[i].unk_0x200 == 0) {
                readyFielderIfValid(i, 0x11);
            }
        }
    }
    if (g_Ball._1BDF >= 1 && g_Ball._1BDF <= 4) {
        for (i = 0; i < 9; i++) {
            readyFielderIfValid(i, 0);
        }
    } else if (g_Ball.deadBallReason != 0) {
        for (i = 0; i < 9; i++) {
            if ((g_Ball._1BDF >= 1 && g_Ball._1BDF <= 4) || g_Fielders[i].unk1D3 != 0xF || g_Ball.deadBallReason == 0) {
                if (g_Fielders[i].unk1D3 != 0xC && g_Fielders[i].unk252 == 0) {
                    readyFielderIfValid(i, 0xC);
                }
            }
        }
    }
    if (g_FieldingLogic.unkC6 >= 0) {
        if (g_FieldingLogic.unkC8 < 0x7FFE) {
            g_FieldingLogic.unkC8++;
        } else {
            g_FieldingLogic.unkC8 = 0x7FFF;
        }
        if (g_FieldingLogic.unkC8 > 30) {
            g_FieldingLogic.unkC6 = -1;
            g_FieldingLogic.unkC8 = 0;
        }
    }
    if (g_FieldingLogic.unkC4 >= 0) {
        if (g_Ball.ballState == 2) {
            g_FieldingLogic.unk_0xF0 = 0;
        } else if (g_FieldingLogic.unk_0xF0 < 0x7FFE) {
            g_FieldingLogic.unk_0xF0++;
        } else {
            g_FieldingLogic.unk_0xF0 = 0x7FFF;
        }
    } else {
        g_FieldingLogic.unk_0xF0 = 0;
    }
    if (g_FieldingLogic.unk_0x12B != 0) {
        if (g_Ball.fielderWBallIndex < 0) {
            g_FieldingLogic.unk_0x12B = 0;
        } else if (g_Fielders[g_Ball.fielderWBallIndex].unk1F5 >= 0) {
            g_FieldingLogic.unk_0x12B = 0;
        } else {
            g_FieldingLogic.unk_0x12B--;
        }
    }
    for (i = 0; i < 9; i++) {
        g_Fielders[i].unk_0x192 = 15;
    }
}

// .text:0x00055CC4 size:0x228 mapped:0x80694D58
void fn_3_55CC4(s32 idx) {
    return;
}

// .text:0x00055EEC size:0x1258 mapped:0x80694F80
void fn_3_55EEC(s32 fielderIdx) {
    return;
}

// .text:0x00057144 size:0x344 mapped:0x806961D8
// Per-frame fielder AI: runs each fielder's control and current action handler, then either
// the CPU fielding logic or the human ball-taker check, and after frame 5 the base coverage.
void fn_3_57144(void) {
    s32 i;

    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0 &&
        g_Ball.matchFramesAndBallAngle.framesAfterReceivingThrow == 20) {
        fn_3_4197C(1);
    }
    if (g_FieldingLogic.unk123 != 0 && g_Ball.AtBat_ContactResult != 0) {
        g_FieldingLogic.unk123 = 0;
    }
    if (g_FieldingLogic.unk_0x124 != 0) {
        g_FieldingLogic.unk_0x124--;
    }
    fn_3_51220();
    for (i = 0; i < 9; i++) {
        fn_3_55EEC(i);
        lbl_3_data_3C40.actions[g_Fielders[i].unk1D3].update(i);
        fn_3_55CC4(i);
    }
    if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
        fn_3_4EBC4();
    } else {
        updateBallTaker();
    }
    if (g_Ball.framesSinceHit > 5) {
        fn_3_45E98();
        fn_3_4BA0C();
        fn_3_49F3C();
    }
    fn_3_55918();
}

// .text:0x00057488 size:0x22C mapped:0x8069651C
void fn_3_57488(void) {
    s32 idx = g_FieldingLogic.unkB0;
    Fielder* f;
    f32 dist;

    if (g_d_GameSettings.minigamesEnabled != 0) {
        idx = g_Minigame.minigameRelatedIndex;
    }
    f = &g_Fielders[idx];

    if (g_AiLogic._78 != 0 || g_Ball.ballState == 3) {
        goto useFuturePosition;
    }
    if (g_Ball.ballState == 0) {
        if (g_Ball.hitWallInd != 0 || g_Ball.ballStoppingCode1ReallySlow2Stopped != 0) {
            goto useFuturePosition;
        }
        if (g_FieldingLogic.unkB0 >= 6 || g_d_GameSettings.minigamesEnabled != 0) {
            dist = dolsqrtf2(f->unk20 * f->unk20 + f->unk24 * f->unk24);
            if (dist > 10.0f && g_Ball.ballDistanceFromHome > dist) {
                goto useFuturePosition;
            }
        }
    }
    if (f->unk20 > 1000.0f) {
        fn_3_43038(g_FieldingLogic.unkB0);
        f->unk20 = f->prevPos[0];
        f->unk24 = f->prevPos[2];
    }
    return;

useFuturePosition:
    g_AiLogic._78 = 1;
    f->unk20 = g_Ball.physicsSubstruct.futureCoordsAndDist[15].pos.x;
    f->unk24 = g_Ball.physicsSubstruct.futureCoordsAndDist[15].pos.z;
}

// .text:0x000576B4 size:0x360 mapped:0x80696748
// Decides whether the chasing fielder should jump for the ball: on a high fly it requests the
// jump when the fielder will be under the ball in time; for an infielder standing inside its
// reach it starts the catch hop if the ball passes overhead within the next 30 frames.
void fn_3_576B4(s32 idx) {
    Fielder* f = &g_Fielders[idx];
    s32 i;
    f32 reach;
    f32 limit;

    if (g_FieldingLogic.unk8C->unk_0x4 == 0) {
        return;
    }
    if (g_Ball.ballState != 0) {
        return;
    }
    if (g_Ball.framesSinceHit < f->unk1D2 + 3) {
        return;
    }
    g_FieldingLogic.unk8C->unk_0x3 = 0;
    if (g_Ball.AtBat_ContactResult == 0 && g_Ball.maxYOfHit > 5.0f) {
        if (g_Ball.framesUntilBallHitsGround >= lbl_3_data_4924[0]) {
            return;
        }
        if (g_Ball.framesUntilBallHitsGround <= 20) {
            return;
        }
        /* FAKEMATCH: the product in its own statement keeps `fmuls; fsubs` (no fmsubs). */
        reach = f->unk50 * (g_Ball.framesUntilBallHitsGround - 1);
        if (reach - 1.0f > f->unk80) {
            return;
        }
        if (f->unk184 > 0 && f->unk68 < 1.0f && g_Ball.physicsSubstruct.futureCoordsAndDist[f->unk184].pos.y <= f->unkF4) {
            return;
        }
        if (idx <= 5) {
            g_FieldingLogic.unk8C->unk2 = 2;
        } else {
            g_FieldingLogic.unk8C->unk2 = 2;
            g_FieldingLogic.unk8C->unk_0x3 = 1;
        }
        return;
    }
    if (idx >= 2 && idx <= 5) {
        if (f->unk7C < f->unkE8) {
            limit = f->unk70 - 1.0f;
            if (!(g_Ball.ballDistanceFromHome > limit)) {
                for (i = 6; i < 32; i += 2) {
                    if (g_Ball.physicsSubstruct.futureCoordsAndDist[i].dist > limit) {
                        break;
                    }
                }
                if (i <= 30 && g_Ball.physicsSubstruct.futureCoordsAndDist[i].pos.y > f->unkF4) {
                    g_FieldingLogic.unk8C->unk2 = 2;
                    if (f->unk203 == 0) {
                        tryBeginFielderCatch(idx);
                    }
                }
            }
        } else {
            g_FieldingLogic.unk8C->unk2 = 2;
        }
    }
}

// .text:0x00057A14 size:0x1A0 mapped:0x80696AA8
void fn_3_57A14(void) {
    f32 best;
    f32 second;
    s32 bestIdx;
    s32 secondIdx;
    s32 i;

    if (g_Ball.fielderWBallIndex >= 0) {
        g_FieldingLogic.unkB0 = g_Ball.fielderWBallIndex;
        return;
    }
    if (g_Ball.ballState == 2) {
        g_FieldingLogic.unkB0 = g_Ball.fielderBeingThrownTo;
        return;
    }
    second = 999.9f;
    secondIdx = -1;
    best = second;
    bestIdx = -1;
    for (i = 1; i < 9; i++) {
        if (g_Fielders[i].unk1D3 == 2 || g_Fielders[i].unk1D3 == 3) {
            if (g_Fielders[i].unk7C < second) {
                if (g_Fielders[i].unk7C < best) {
                    second = best;
                    secondIdx = bestIdx;
                    best = g_Fielders[i].unk7C;
                    bestIdx = i;
                } else {
                    second = g_Fielders[i].unk7C;
                    secondIdx = i;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        g_FieldingLogic.unkB0 = bestIdx;
    } else if (g_Fielders[0].unk1D3 == 2 || g_Fielders[0].unk1D3 == 3 || g_Fielders[0].unk1D3 == 4) {
        g_FieldingLogic.unkB0 = 0;
    }
    if (secondIdx >= 0) {
        g_FieldingLogic.unkB2 = secondIdx;
    }
    if (g_FieldingLogic.unkB0 >= 0) {
        fn_3_576B4(g_FieldingLogic.unkB0);
    }
}

// .text:0x00057BB4 size:0x804 mapped:0x80696C48
void fn_3_57BB4(void) {
    Fielder* f;
    s32 idx;
    f32 x;
    f32 z;
    f32 dist;
    f32 step;

    idx = g_FieldingLogic.unkB0;
    if (g_d_GameSettings.minigamesEnabled) {
        idx = g_Minigame.minigameRelatedIndex;
    }
    if (idx < 0) {
        return;
    }
    f = &g_Fielders[idx];
    if (g_Ball.framesSinceHit < f->unk1D2) {
        return;
    }
    fn_3_57488();
    if (g_Ball.pauseBallMovementWhenInPlant != 0) {
        x = g_Ball.AtBat_Contact_BallPos.x - f->pos[0];
        z = g_Ball.AtBat_Contact_BallPos.z - f->pos[2];
        dist = dolsqrtf2(x * x + z * z);
        if (dist < lbl_3_data_4930[37]) {
            setFielderTarget(f, f->pos[0], f->pos[2]);
        } else {
            step = lbl_3_data_4930[36] - 1.0f;
            x = step * (x / dist) + f->pos[0];
            z = step * (z / dist) + f->pos[2];
            setFielderTargetIdx(idx, x, z);
        }
        f->unk20 = f->prevPos[0];
        f->unk24 = f->prevPos[2];
    } else if (f->unk18A != 0) {
        fn_3_50DD8(idx, &x, &z, 1);
        setFielderTargetIdx(idx, x, z);
        f->unk20 = f->prevPos[0];
        f->unk24 = f->prevPos[2];
    }
    x = f->unk20 - f->pos[0];
    z = f->unk24 - f->pos[2];
    dist = dolsqrtf2(x * x + z * z);
    if (!(dist < 0.5f)) {
        if (f->unk1B6 == 0 && lbl_3_data_49DC[25] * f->unk58 < dist) {
            g_FieldingLogic.unk148 |= 0x200;
        }
        lbl_3_bss_170[0] = fn_3_9FB8C(x, z);
    }
    lbl_3_bss_16C = lbl_3_bss_170[0];
}

// .text:0x000583B8 size:0x2D0 mapped:0x8069744C
// Per-frame fielding entry point: clears the fielding team's stick history and input flags,
// then (once the ball is in play) runs the play setup or the fielder AI and steps the fielders.
void fn_3_583B8(void) {
    s32 i;

    for (i = 19; i > 0; i--) {
        lbl_3_bss_170[i] = -1;
    }
    lbl_3_bss_170[0] = -1;
    lbl_3_bss_16C = -1;
    g_FieldingLogic.unk148 = 0;
    g_FieldingLogic.unk14A = 0;
    g_FieldingLogic.unk14C = 0;
    if (g_Ball.framesSinceHit > 0) {
        if (g_Ball.framesSinceHit == 1) {
            fn_3_411AC();
        } else {
            if (g_FieldingLogic.unk_13B != 0) {
                fn_3_3F034();
                g_FieldingLogic.unk_13B = 0;
            }
            fn_3_57A14();
            fn_3_57144();
        }
        updateFielders();
    }
}

// .text:0x00058688 size:0x1E8 mapped:0x8069771C
void fn_3_58688(void) {
    s32 i;

    g_FieldingLogic.unkCE = g_FieldingLogic.unkCC;
    g_FieldingLogic.unkE0 = g_FieldingLogic.unkDE;
    if (g_Ball.looseBall_5FrameCountdown != 0) {
        g_Ball.looseBall_5FrameCountdown--;
    }
    for (i = 0; i < 9; i++) {
        g_Fielders[i].unk1FC = 0;
        g_Fielders[i].unk257 = g_Fielders[i].unk256;
        g_Fielders[i].unk256 = 0;
        g_Fielders[i].unk20C = g_Fielders[i].unk20B;
        g_Fielders[i].unk20B = 0;
        g_Fielders[i].unk216 = 0;
        g_Fielders[i].unk263 = 0;
    }
    if (g_Ball.framesSinceHit == 1 || (g_Ball.framesSinceHit == 101 && g_FieldingLogic._107 != 0)) {
        for (i = 0; i < 9; i++) {
            g_Fielders[i].unk118 = g_Fielders[i].pos[0];
            g_Fielders[i].unk11C = g_Fielders[i].pos[2];
        }
    }
    for (i = 0; i < 4; i++) {
        g_FieldingLogic.targets[i].unk2 = 0;
    }
    g_FieldingLogic.unk144 = 0;
    g_Ball.fielderActionOccuring = 0;
    g_Pitcher.unused_pitcherIsFielder = 0;
    if (g_FieldingLogic.unk146 != 0) {
        g_FieldingLogic.unk146--;
    }
}

// .text:0x00058870 size:0x5E0 mapped:0x80697904
void fn_3_58870(void) {
    return;
}


// .text:0x00058E50 size:0x108 mapped:0x80697EE4
void fn_3_58E50(void) {
    s32 i;
    s32 fielderIndex;
    Fielder* f;
    s32 id;

    g_GameLogic.rosterLoc_skippingCap = 0;
    if (g_d_GameSettings.minigamesEnabled == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (g_Minigame.players.fielderRosterIDs[i] >= 0) {
            id = g_Minigame.players.fielderRosterIDs[i];
            fielderIndex = (id == (s8)g_Minigame.minigamePlayerSelectedOrder) ? 0 : i + 2;
            setFielderValues(id, fielderIndex);
            f = &g_Fielders[fielderIndex];
            if (fielderIndex == 0) {
                f->unk1D2 = lbl_3_data_46F8[g_Minigame.players.battingHandedness[i]][0];
            } else {
                f->unk1D2 = lbl_3_data_46F8[g_Minigame.players.battingHandedness[i]][7];
            }
        }
    }
}

// .text:0x00058F58 size:0x254 mapped:0x80697FEC
void fn_3_58F58(s32 fielderIdx, f32* x, f32* z) {
    return;
}

// .text:0x000591AC size:0x18C mapped:0x80698240
void fn_3_591AC(void) {
    s32 i;
    f32 x;
    f32 z;

    for (i = 0; i < 9; i++) {
        if (g_GameLogic.pre_PostMiniGameInd != 0) {
            fn_3_58F58(i, &x, &z);
            g_Fielders[i].pos[0] = x;
            g_Fielders[i].pos[2] = z;
        }
        g_Fielders[i].prevPos[0] = 0.0f;
        g_Fielders[i].prevPos[1] = 0.0f;
        g_Fielders[i].prevPos[2] = 0.0f;
        g_Fielders[i].unk30 = 0.0f;
        g_Fielders[i].unk34 = 0.0f;
        g_Fielders[i].unkD4 = g_Fielders[i].pos[0];
        g_Fielders[i].unkD8 = g_Fielders[i].pos[2];
        g_Fielders[i].unk50 = 0.0f;
        g_Fielders[i].unk1D9 = 0;
        g_Fielders[i].unk1F5 = -1;
        g_Fielders[i].unk20F = 0;
        x = -g_Fielders[i].pos[0];
        z = -g_Fielders[i].pos[2];
        g_Fielders[i].unk48 = atan2(z, x);
    }
    if (g_GameLogic.pre_PostMiniGameInd != 0) {
        for (i = 0; i < 9; i++) {
            fn_3_58F58(i, &g_Fielders[i].pos[0], &g_Fielders[i].pos[2]);
            g_Fielders[i].pos[1] = 0.0f;
        }
    }
    if (g_Runners[1].runnerOnFieldOrOutOrScored == 1) {
        g_Fielders[2].unk18C = 1;
        g_Fielders[2].unk1D7 = 1;
        g_Fielders[2].unk1F5 = 1;
        g_FieldingLogic.unkD0[1] = 2;
        g_FieldingLogic.unk101[1] = 1;
    }
}

// .text:0x00059338 size:0x28C mapped:0x806983CC
void fn_3_59338(void) {
    return;
}

// .text:0x000595C4 size:0x134 mapped:0x80698658
void fn_3_595C4(void) {
    s32 i;

    fn_3_58870();
    for (i = 0; i < 9; i++) {
        g_FieldingLogic.unk_F8[i] = 0;
        g_Fielders[i].unk1CF = 100;
        g_Fielders[i].unk58 = 0.0003f * g_Fielders[i].unk1CF + 0.1f;
        g_Fielders[i].unk1CD = 120;
        g_Fielders[i].unk1D2 = 10;
        g_Fielders[i].unk1D1 = 15;
        g_Fielders[i].unk5C = g_Fielders[i].unk58 / g_Fielders[i].unk1D1;
        g_Fielders[i].unk1D3 = 0;
        g_Fielders[i].unk1D9 = 0;
        g_Fielders[i].unk1F1 = 0;
        g_Fielders[i].unk1E3 = 0;
        g_Fielders[i].unk219 = 1;
        g_Fielders[i].unk178 = -1;
    }
    g_FieldingLogic.unkB0 = -1;
    g_FieldingLogic.entries[0].unk8 = 1.0f;
    g_FieldingLogic.entries[0].unk8 = 1.0f;
    g_FieldingLogic.entries[0].unk8 = 1.0f;
    g_FieldingLogic.unkB2 = -1;
    g_FieldingLogic.unkB4 = -1;
    g_FieldingLogic.unkB6 = -1;
    g_FieldingLogic.unkB8 = -1;
    g_FieldingLogic.unkBA = -1;
    g_FieldingLogic.unkBE = -1;
    g_FieldingLogic.unk136 = 1;
    g_FieldingLogic.unk137 = 0;
    g_FieldingLogic.unk70 = g_FieldingLogic.entries;
    g_FieldingLogic.unk8C = g_FieldingLogic.targets;
    g_FieldingLogic.entries[0].unk8 = 1.0f;
}

// .text:0x000596F8 size:0x164 mapped:0x8069878C
static inline void setFielderReactionDelays(void) {
    s32 i;
    Fielder* f;
    s32 v;

    for (i = 0, f = g_Fielders; i < 9; f++, i++) {
        f->unk1D2 = lbl_3_data_46F8[g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam]][i];
        if (g_GameLogic.teamAIInd[g_GameLogic.awayTeamBattingInd_battingTeam] != 0) {
            v = lbl_3_data_470C[0] +
                (s32)((lbl_3_data_470C[1] - lbl_3_data_470C[0]) *
                      g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam]);
            if (i <= 1) {
                f->unk1D2 += v / 2;
            } else {
                f->unk1D2 += v;
            }
        }
    }
}

void fn_3_596F8(void) {
    s32 i;
    s32 team;

    g_GameLogic.rosterLoc_skippingCap = 0;
    team = g_GameLogic.awayTeamBattingInd_battingTeam;
    for (i = 0; i < 10; i++) {
        if (g_GameLogic.battingOrderAndPositionMapping[team][i][1] <= 8) {
            setFielderValues(g_GameLogic.battingOrderAndPositionMapping[team][i][0],
                             g_GameLogic.battingOrderAndPositionMapping[team][i][1]);
        }
    }
    setFielderReactionDelays();
}
