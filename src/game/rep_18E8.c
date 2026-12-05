#include "game/rep_18E8.h"
#include "game/rep_D0.h"
#include "game/rep_AC8.h"
#include "game/rep_1838.h"
#include "UnknownHeaders.h"
#include "header_rep_data.h"
#include <math.h>
#include "game/gap_5985C.h"

/* Fielder::_pad120 holds horizontal velocity for the ongoing impact. */
typedef union {
    Fielder fielder;
    struct {
        u8 _pad[0x120];
        VecXZ velocity;
    } motion;
} FielderImpact;

/* Divisor guard; the argument is evaluated twice, as retail does (two sqrt expansions in fn_3_AAFF0). */
#define NONZERO_F32(v) ((0.0f == (v)) ? 1.0f : (v))

extern void fn_8004AFA8(s32 slot);
extern void fn_8004AE18(s32 slot);

// .text:0x000A009C size:0x1C68 mapped:0x806DF130
void fn_3_A009C(void) {
    return;
}

// .text:0x000A1D04 size:0x9C mapped:0x806E0D98
s32 fn_3_A1D04(void) {
    s32 prev;
    s32 i;
    f32 prevPos;
    f32 pos;

    prevPos = -10.0f;
    for (i = 3; i >= 0; i--) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
            pos = g_Runners[i].fractionalBasesRan;
            prevPos = pos - prevPos;
            if (prevPos < 0.0f) {
                prevPos = -prevPos;
            }
            if (prevPos < 0.35f) {
                if (g_Runners[prev].baseStandingOn < 0) {
                    return prev;
                }
                return i;
            }
            prevPos = pos;
            prev = i;
        }
    }
    return -1;
}

// .text:0x000A1DA0 size:0x19C mapped:0x806E0E34
BOOL fn_3_A1DA0(void) {
    Fielder* fielder = &g_Fielders[g_Ball.fielderWBallIndex];

    if (fielder->unk70 > 80.0f - 0.1f * (100 - fielder->_pad1CE)) {
        return FALSE;
    }
    if (!(g_Runners[3].runnerOnFieldOrOutOrScored == 1 && g_Runners[3].fractionalBasesRan < 3.15f &&
          (g_Runners[3].runningDirectionCode == 2 || g_Runners[3].runningDirectionCode == 1)) &&
        !(g_Runners[2].runnerOnFieldOrOutOrScored == 1 && g_Runners[2].fractionalBasesRan > 2.85f &&
          g_Runners[2].fractionalBasesRan <= 3.15f && g_Runners[3].runningDirectionCode == 1 &&
          g_Runners[2].tagUpInd == 0)) {
        return FALSE;
    }
    if (g_Runners[1].runnerOnFieldOrOutOrScored == 1) {
        if (g_Runners[1].tagUpInd != 0) {
            if (g_Runners[1].fractionalBasesRan > 1.5f) {
                return FALSE;
            }
        } else if (g_Runners[1].forceOutCd == 1 && g_Runners[1].fractionalBasesRan <= 0.7f) {
            return FALSE;
        }
    }
    g_FieldingLogic.unkC4 = 0;
    g_FieldingLogic.unkCC = -1;
    g_FieldingLogic.unkDE = -1;
    return TRUE;
}

typedef struct {
    s32 runnerIndex[4]; /* 0x00 */
} Bss1808;

/* The unit's file statics, in .bss order (0x17F8..0x1900). Functions that touch three or more of them address
 * them from one base register and reach the arrays through `addi rN, base, off`: MWCC's data pooling, enabled
 * per function with `#pragma pool_data on` / `reset`. An overlay struct folds the array offsets instead. */
static u8 lbl_3_bss_17F8[4];
static u8 lbl_3_bss_17FC[4];
static u32 lbl_3_bss_1800;
static u32 lbl_3_bss_1804;
static Bss1808 lbl_3_bss_1808;
static s32 lbl_3_bss_1818;
static s32 lbl_3_bss_181C;
static s32 lbl_3_bss_1820;
static u32 lbl_3_bss_1824;
static s32 lbl_3_bss_1828[4];
static s32 lbl_3_bss_1838[4];
static s32 lbl_3_bss_1848[4];
static s32 lbl_3_bss_1858[42];

/* FAKEMATCH: layout anchor, not a retail function. MWCC places pooled statics in the order the first pooled
 * function of the file uses them, so this touches each one in .bss order before any real pooled function.
 * Delete it once fn_3_A009C (the file's first function) is matched with pooling on, and before this unit is linked. */
#pragma pool_data on
static void bssLayoutAnchor(void);
static void bssLayoutAnchor(void) {
    lbl_3_bss_17F8[0] = 0;
    lbl_3_bss_17FC[0] = 0;
    lbl_3_bss_1800 = 0;
    lbl_3_bss_1804 = 0;
    lbl_3_bss_1808.runnerIndex[0] = 0;
    lbl_3_bss_1818 = 0;
    lbl_3_bss_181C = 0;
    lbl_3_bss_1820 = 0;
    lbl_3_bss_1824 = 0;
    lbl_3_bss_1828[0] = 0;
    lbl_3_bss_1838[0] = 0;
    lbl_3_bss_1848[0] = 0;
    lbl_3_bss_1858[0] = 0;
}
#pragma pool_data reset

// .text:0x000A1F3C size:0x10C mapped:0x806E0FD0
s32 fn_3_A1F3C(void) {
    s32 i;
    s32 idx;

    if (g_Ball.ballZoneAwayFromHome >= 3) {
        return 0;
    }
    idx = lbl_3_bss_1808.runnerIndex[3];
    if (idx < 0 || idx > 3) {
        return 0;
    }
    if (lbl_3_bss_1858[idx] >= 7) {
        return 0;
    }
    if (g_Runners[idx].tagUpInd != 0) {
        return 0;
    }
    if (idx >= 1) {
        for (i = idx - 1; i >= 0; i--) {
            if (g_Runners[i].percentTowardsNextBase > 0.15f && g_Runners[i].percentTowardsNextBase < 0.85f) {
                return 0;
            }
        }
    }
    if (fn_3_A46A0(idx) != 0) {
        return 1;
    }
    return 0;
}

// .text:0x000A2048 size:0x1E4 mapped:0x806E10DC
s32 fn_3_A2048(void) {
    s32 i;
    s32 flags;
    s16 ang;

    flags = 0;
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
            if (g_Runners[i].fractionalBasesRan < 1.7f) {
                flags |= 0x10;
            } else if (g_Runners[i].fractionalBasesRan < 2.2f) {
                flags |= 0x100;
            } else if (g_Runners[i].fractionalBasesRan <= 3.0f) {
                flags |= 0x1000;
            }
        }
    }
    ang = g_Ball.ballAngleFromHome;
    if (ang > 0x500) {
        if (flags & 0x1000) {
            fn_3_A41E8(3);
            return 1;
        }
        if (flags & 0x100) {
            fn_3_A41E8(3);
            return 1;
        }
        if (flags & 0x10) {
            fn_3_A41E8(2);
            return 1;
        }
        return 0;
    }
    if (ang > 0x400) {
        if (flags & 0x1000) {
            fn_3_A41E8(3);
            return 1;
        }
        if ((flags & 0x100) && !(flags & 0x1000)) {
            fn_3_A41E8(2);
            return 1;
        }
        return 0;
    }
    if (flags & 0x1000) {
        if (!(flags & 0x10) || (flags & 0x100)) {
            fn_3_A41E8(0);
            return 1;
        }
    } else if (flags & 0x100) {
        fn_3_A41E8(3);
        return 1;
    }
    return 0;
}

// .text:0x000A222C size:0x1D8 mapped:0x806E12C0
s32 fn_3_A222C(void) {
    s32 order[3];
    s32 i;
    s32 idx;

    if (g_Ball.AtBat_ContactResult != 3) {
        return 0;
    }
    if (lbl_3_bss_1820 == 0) {
        return 0;
    }
    if (g_Ball.ballDistanceFromBase[1] < g_Ball.ballDistanceFromBase[3]) {
        if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[1]) {
            order[0] = 2;
            order[1] = 1;
            order[2] = 3;
        } else if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[3]) {
            order[0] = 1;
            order[1] = 2;
            order[2] = 3;
        } else {
            order[0] = 1;
            order[1] = 3;
            order[2] = 2;
        }
    } else {
        if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[3]) {
            order[0] = 2;
            order[1] = 3;
            order[2] = 1;
        } else if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[1]) {
            order[0] = 3;
            order[1] = 2;
            order[2] = 1;
        } else {
            order[0] = 3;
            order[1] = 1;
            order[2] = 2;
        }
    }
    for (i = 0; i < 3; i++) {
        idx = order[i];
        if (g_Runners[idx].runnerOnFieldOrOutOrScored == 1 && g_Runners[idx].tagUpInd == 2 &&
            lbl_3_bss_1858[idx] <= 4 && g_Ball.ballDistanceFromBase[idx] < 45.0f && fn_3_A46A0(idx) != 0) {
            return 1;
        }
    }
    return 0;
}

// .text:0x000A2404 size:0x1C0 mapped:0x806E1498
s32 fn_3_A2404(void) {
    s32 order[3];
    s32 i;
    s32 idx;

    if (g_Ball.AtBat_ContactResult != 3) {
        return 0;
    }
    if (lbl_3_bss_1820 == 0) {
        return 0;
    }
    if (g_Ball.ballDistanceFromBase[1] < g_Ball.ballDistanceFromBase[3]) {
        if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[1]) {
            order[0] = 2;
            order[1] = 1;
            order[2] = 3;
        } else if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[3]) {
            order[0] = 1;
            order[1] = 2;
            order[2] = 3;
        } else {
            order[0] = 1;
            order[1] = 3;
            order[2] = 2;
        }
    } else {
        if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[3]) {
            order[0] = 2;
            order[1] = 3;
            order[2] = 1;
        } else if (g_Ball.ballDistanceFromBase[2] < g_Ball.ballDistanceFromBase[1]) {
            order[0] = 3;
            order[1] = 2;
            order[2] = 1;
        } else {
            order[0] = 3;
            order[1] = 1;
            order[2] = 2;
        }
    }
    for (i = 0; i < 3; i++) {
        idx = order[i];
        if (g_Runners[idx].runnerOnFieldOrOutOrScored == 1 && g_Runners[idx].tagUpInd == 2 &&
            lbl_3_bss_1858[idx] <= 4 && fn_3_A46A0(idx) != 0) {
            return 1;
        }
    }
    return 0;
}

/* FAKEMATCH: copy of fn_3_AABF8 (defined later, so auto_inline cannot reach it). The inlined copy needs the last
 * test as an early return; fn_3_AABF8 itself only matches with `return !(...)`. */
static inline BOOL cutoffThrowReady(void) {
    s16 idx = g_FieldingLogic.unkD0[4];
    if (idx == -1) {
        return FALSE;
    }
    if (g_FieldingLogic.unk101[4] != 1) {
        return FALSE;
    }
    if (g_Fielders[idx].unk18C != 5) {
        return FALSE;
    }
    if (g_Fielders[g_Ball.fielderWBallIndex].unkB8 < 10.0f) {
        return FALSE;
    }
    return TRUE;
}

/* FAKEMATCH: referenced through their rodata symbols so pool_data leaves the remaining float literals unpooled
 * (it pools them once a function has three). */
extern const f32 lbl_3_rodata_199C; /* 3.0f */
extern const f32 lbl_3_rodata_19BC; /* 0.15f */
extern f32 lbl_3_rodata_19EC;       /* 1.2f */

/* One base's test in fn_3_A25C4: the runner heading for `base` is still deciding (state <= 5) and either has a
 * lead / the ball is at his base, or is flagged in 1800 with a 15% lead. */
#define TRY_THROW_AT_RUNNER(base, mask, cmp)                                                                       \
    if (lbl_3_bss_1808.runnerIndex[base] >= 0 && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[base]] <= 5) {          \
        if ((g_Runners[lbl_3_bss_1808.runnerIndex[base]].percentTowardsNextBase > 0.2f ||                           \
             (g_Runners[lbl_3_bss_1808.runnerIndex[base]].baseStandingOn == -1 &&                                   \
              g_Ball.baseBallAndFielderAreOn == base)) &&                                                           \
            fn_3_A46A0(lbl_3_bss_1808.runnerIndex[base])) {                                                         \
            target = base;                                                                                          \
            goto found;                                                                                             \
        }                                                                                                           \
        if ((lbl_3_bss_1800 & mask) &&                                                                              \
            g_Runners[lbl_3_bss_1808.runnerIndex[base]].percentTowardsNextBase cmp lbl_3_rodata_19BC &&             \
            fn_3_A46A0(lbl_3_bss_1808.runnerIndex[base])) {                                                         \
            target = base;                                                                                          \
            goto found;                                                                                             \
        }                                                                                                           \
    }

// .text:0x000A25C4 size:0x398 mapped:0x806E1658
// Looks for a runner to throw behind, lead base first; a play at first with the ball near home and the cut-off
// man set is redirected to the relay (unkC4 = 5).
#pragma pool_data on
s32 fn_3_A25C4(void) {
    s32 target;

    TRY_THROW_AT_RUNNER(3, 0x1000, >)
    TRY_THROW_AT_RUNNER(2, 0x100, >=)
    TRY_THROW_AT_RUNNER(1, 0x10, >)
    return 0;
found:
    if (g_Ball.ballDistanceFromBase[0] < lbl_3_rodata_199C && g_FieldingLogic.unkC4 == 2 &&
        lbl_3_bss_1808.runnerIndex[3] >= 0 && target == 1 &&
        g_Runners[lbl_3_bss_1808.runnerIndex[target]].fractionalBasesRan <= lbl_3_rodata_19EC && cutoffThrowReady()) {
        g_FieldingLogic.unkCC = -1;
        g_FieldingLogic.unkC4 = 5;
    }
    return 1;
}
#pragma pool_data reset

// .text:0x000A295C size:0x210 mapped:0x806E19F0
/* FAKEMATCH: copy of fn_3_A3768 (defined later, so it cannot be auto-inlined here). */
static inline s32 ballInShallowCentre(void) {
    if (g_Ball.ballAngleFromHome >= 0x380
        && g_Ball.ballAngleFromHome < 0x640
        && g_Ball.ballZoneAwayFromHome <= 1
        && g_Ball.AtBat_Contact_BallPos.z > (lbl_3_rodata_19B8 + g_Ball.AtBat_Contact_BallPos.x)) {
        return 1;
    }
    return 0;
}

/* FAKEMATCH: referenced through their rodata symbols so pool_data leaves the remaining float literals unpooled. */
extern const f32 lbl_3_rodata_19B4; /* 0.3f */

// Decides a throw on the runner heading for third (or the trailing runner at first) from his lead and the ball's spot.
#pragma pool_data on
s32 fn_3_A295C(void) {
    InMemRunnerType* r = &g_Runners[lbl_3_bss_1808.runnerIndex[2]];

    if (r->percentTowardsNextBase > 0.2f && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] < 3 &&
        g_Ball.ballZoneAwayFromHome <= 1 && r->percentTowardsNextBase <= 0.25f) {
        if (!(r->percentTowardsNextBase >= 0.25f) || r->runningDirectionCode != 1) {
            if ((lbl_3_bss_1824 & 1) && g_Ball.ballAngleFromHome > 0x1C0 && g_Ball.ballAngleFromHome < 0x300 &&
                r->percentTowardsNextBase <= lbl_3_rodata_19B4 && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[0]] <= 3 &&
                fn_3_A46A0(lbl_3_bss_1808.runnerIndex[0]) != 0) {
                return 1;
            }
        }
    }
    if (ballInShallowCentre()) {
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] <= 4 && g_Strikes.outs == g_Strikes.unk_C) {
            if (r->percentTowardsNextBase > 0.2f && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2]) != 0) {
                return 1;
            }
            if ((lbl_3_bss_1800 & 0x10) && r->percentTowardsNextBase > lbl_3_rodata_19BC &&
                fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2]) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#pragma pool_data reset

// .text:0x000A2B6C size:0x130 mapped:0x806E1C00
/* FAKEMATCH: pool_data also pools float literals once a function has three; one constant referenced through its
 * rodata symbol keeps the other two as plain `lis`/`lfs` loads, as in the target. */
extern const f32 lbl_3_rodata_19B0; /* 0.5f */

// Decides a throw home on the runner from third: when he is a quarter of the way and committed, or when he is
// retreating/advancing (1800 bits) with the catcher close to the plate.
#pragma pool_data on
BOOL fn_3_A2B6C(void) {
    s32 idx;
    s16 fielder;

    idx = lbl_3_bss_1808.runnerIndex[3];
    if (g_Runners[idx].percentTowardsNextBase >= 0.25f) {
        if (lbl_3_bss_1858[idx] <= 3 && fn_3_A46A0(idx)) {
            return TRUE;
        }
        if (lbl_3_bss_1800 & 0x6000) {
            idx = lbl_3_bss_1808.runnerIndex[3];
            if (lbl_3_bss_1858[idx] <= 4) {
                fielder = g_FieldingLogic.unkD0[3];
                if (fielder >= 0 && !(g_Fielders[fielder].unkA8[3] > 4.0f)) {
                    if (!(g_Runners[idx].percentTowardsNextBase < lbl_3_rodata_19B0) || lbl_3_bss_17FC[3] != 0) {
                        if (fn_3_A46A0(idx)) {
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A2C9C size:0x140 mapped:0x806E1D30
// Decides a throw to second: a runner from first forced there with the ball close, any flagged runner (1818), or
// the lead runner when the outs make it the last out.
#pragma pool_data on
BOOL fn_3_A2C9C(void) {
    s32 state;

    if ((lbl_3_bss_1824 & 0x100) && g_Ball.ballDistanceFromBase[3] < 5.0f &&
        lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] <= 2 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2])) {
        return TRUE;
    }
    if (lbl_3_bss_1818 != 0 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
        return TRUE;
    }
    state = lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]];
    if (state <= 4 && g_Strikes.outs == g_Strikes.unk_C) {
        if (g_Ball.ballDistanceFromBase[1] < 2.5f && state <= 2 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[0])) {
            return TRUE;
        }
        if (fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A2DDC size:0x1FC mapped:0x806E1E70
// Picks between the plays at home and at first when the ball is nearer home than second, and the reverse order
// of checks otherwise; any flagged runner (1818) at first is taken at once.
#pragma pool_data on
BOOL fn_3_A2DDC(void) {
    s16 fielder;

    if (lbl_3_bss_1818 != 0 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
        return TRUE;
    }
    if (g_Ball.ballDistanceFromBase[0] <= g_Ball.ballDistanceFromBase[2]) {
        if ((lbl_3_bss_1800 & 0x1000) && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 3 &&
            fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
            return TRUE;
        }
        if ((lbl_3_bss_1800 & 0x6000) && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 4) {
            fielder = g_FieldingLogic.unkD0[3];
            if ((fielder < 0 || g_Fielders[fielder].unkA8[3] > 4.0f) &&
                lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] == 3 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
                return TRUE;
            }
            if (fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                return TRUE;
            }
        }
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
            return TRUE;
        }
    } else {
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
            return TRUE;
        }
        if ((lbl_3_bss_1800 & 0x1000) && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 3 &&
            fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A2FD8 size:0x210 mapped:0x806E206C
/* FAKEMATCH: copy of fn_3_A372C (defined later, so it cannot be auto-inlined here). */
static inline s32 ballInFrontWedge(void) {
    if (g_Ball.AtBat_Contact_BallPos.z < 40.0f + g_Ball.AtBat_Contact_BallPos.x &&
        g_Ball.AtBat_Contact_BallPos.z < 40.0f - g_Ball.AtBat_Contact_BallPos.x) {
        return 1;
    }
    return 0;
}

// Picks the base to throw to on an infield ball: home first when the ball is in the front wedge, then third when
// the ball is within 5 of it, then home/first ordered by which of them the ball is nearer.
#pragma pool_data on
BOOL fn_3_A2FD8(void) {
    if (ballInFrontWedge()) {
        if (lbl_3_bss_181C >= 1) {
            if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                return TRUE;
            }
        } else {
            if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 3 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                return TRUE;
            }
        }
    }
    if (lbl_3_bss_181C <= 1 && g_Ball.ballDistanceFromBase[3] < 5.0f &&
        lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] <= 2 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2])) {
        return TRUE;
    }
    if (g_Ball.ballDistanceFromBase[0] <= g_Ball.ballDistanceFromBase[2]) {
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
            return TRUE;
        }
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
            return TRUE;
        }
    } else {
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
            return TRUE;
        }
        if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A31E8 size:0xD0 mapped:0x806E227C
// Throw home for the runner heading there: always if flagged in 1804, else once he is 20% down the line and his
// decision state (1858) is at most 6.
#pragma pool_data on
BOOL fn_3_A31E8(void) {
    s32 idx;

    if (!(lbl_3_bss_1824 & 0x1000)) {
        return FALSE;
    }
    if ((lbl_3_bss_1804 & 0x1000) && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3]) != 0) {
        return TRUE;
    }
    if (lbl_3_bss_1800 & 0x1000) {
        idx = lbl_3_bss_1808.runnerIndex[3];
        if (g_Runners[idx].percentTowardsNextBase >= 0.2f &&
            lbl_3_bss_1858[idx] <= 6 && fn_3_A46A0(idx) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A32B8 size:0xBC mapped:0x806E234C
// As fn_3_A31E8 without the decision-state limit.
#pragma pool_data on
BOOL fn_3_A32B8(void) {
    s32 idx;

    if (!(lbl_3_bss_1824 & 0x1000)) {
        return FALSE;
    }
    if ((lbl_3_bss_1804 & 0x1000) && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3]) != 0) {
        return TRUE;
    }
    if (lbl_3_bss_1800 & 0x1000) {
        idx = lbl_3_bss_1808.runnerIndex[3];
        if (g_Runners[idx].percentTowardsNextBase >= 0.2f && fn_3_A46A0(idx) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma pool_data reset

// .text:0x000A3374 size:0x348 mapped:0x806E2408
/* FAKEMATCH: referenced through their rodata symbols so pool_data leaves the rest (0.35f and the int-to-float
 * conversion constant) unpooled. */
extern const f32 lbl_3_rodata_19F4; /* 69.0f */
extern const f32 lbl_3_rodata_19F8; /* 62.0f */
extern const f32 lbl_3_rodata_19FC; /* 75.0f */
extern const f32 lbl_3_rodata_1A00; /* 68.0f */
extern const f32 lbl_3_rodata_1A04; /* 65.0f */
extern const f32 lbl_3_rodata_1A08; /* 50.0f */

// Outfield throw choice from the base-occupancy flags (1824), the runners' moves (1800) and the game situation
// (181C): home when only third is occupied and the ball is in arm range, else the lead runner within distance.
#pragma pool_data on
s32 fn_3_A3374(void) {
    Fielder* holder = &g_Fielders[g_Ball.fielderWBallIndex];
    u32 flags = lbl_3_bss_1824;

    if (flags & 0x1000) {
        if (!(flags & 0xFFF) && g_Ball.AtBat_ContactResult == 3 && g_Ball.timeSinceBallPickedUp < 30) {
            f32 dist = g_Ball.ballDistanceFromBase[0];
            f32 limit = lbl_3_rodata_19F4;

            limit += 0.35f * holder->_pad1CE; /* FAKEMATCH: accumulated so dist and limit take f3 and f4 */
            if (dist >= lbl_3_rodata_19F8 && dist <= limit && g_Runners[3].tagUpInd == 0) {
                if (g_Runners[3].runningDirectionCode == 1 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                    return 1;
                }
                return 1;
            }
        }
        if (lbl_3_bss_1800 & 0x1000) {
            if (lbl_3_bss_181C == 3) {
                if (g_Ball.ballDistanceFromBase[0] < lbl_3_rodata_19FC &&
                    lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 7 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                    return 1;
                }
                return 0;
            } else if (lbl_3_bss_181C == 2) {
                if (g_Ball.ballDistanceFromBase[0] < lbl_3_rodata_19FC &&
                    lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 6 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                    return 1;
                }
                return 0;
            } else if (g_Ball.ballDistanceFromBase[0] < lbl_3_rodata_1A00) {
                if (flags & 0x110) {
                    return 0;
                }
                if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[3]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[3])) {
                    return 1;
                }
            }
        }
    }
    if ((lbl_3_bss_1824 & 0x100) && g_Ball.ballDistanceFromBase[3] < lbl_3_rodata_1A04 && (lbl_3_bss_1800 & 0x100)) {
        if (!(lbl_3_bss_1824 & 0x10)) {
            if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] <= 5 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2])) {
                return 1;
            }
        } else if (!(lbl_3_bss_1800 & 0x60)) {
            if (lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[2]] <= 4 && fn_3_A46A0(lbl_3_bss_1808.runnerIndex[2])) {
                return 1;
            }
        }
    }
    if ((lbl_3_bss_1824 & 0x10) && g_Ball.ballDistanceFromBase[2] < lbl_3_rodata_1A08 && (lbl_3_bss_1800 & 0x10) &&
        !(lbl_3_bss_1824 & 0x1000) && lbl_3_bss_1858[lbl_3_bss_1808.runnerIndex[1]] <= 5 &&
        fn_3_A46A0(lbl_3_bss_1808.runnerIndex[1])) {
        return 1;
    }
    return 0;
}
#pragma pool_data reset

// .text:0x000A36BC size:0x70 mapped:0x806E2750
s32 fn_3_A36BC(void) {
    if (g_Ball.AtBat_Contact_BallPos.z < 15.0f &&
        g_Ball.AtBat_Contact_BallPos.z > 8.0f &&
        g_Ball.AtBat_Contact_BallPos.z < 1.5f + g_Ball.AtBat_Contact_BallPos.x &&
        g_Ball.AtBat_Contact_BallPos.z > g_Ball.AtBat_Contact_BallPos.x - 1.5f &&
        g_Ball.AtBat_Contact_BallPos.x > g_Runners[0].position.x) {
        return 1;
    }
    return 0;
}

// .text:0x000A372C size:0x3C mapped:0x806E27C0

#include "types.h"
#include "game/UnknownHomes_Game.h"

/**
 * @address 000A372C
 */
s32 fn_3_A372C(void) {
    if (g_Ball.AtBat_Contact_BallPos.z < 40.0f + g_Ball.AtBat_Contact_BallPos.x && g_Ball.AtBat_Contact_BallPos.z < 40.0f - g_Ball.AtBat_Contact_BallPos.x) {
        return 1;
    }
    return 0;
}

// .text:0x000A3768 size:0x54 mapped:0x806E27FC
s32 fn_3_A3768(void) {
    if (g_Ball.ballAngleFromHome >= 0x380
        && g_Ball.ballAngleFromHome < 0x640
        && g_Ball.ballZoneAwayFromHome <= 1
        && g_Ball.AtBat_Contact_BallPos.z > (lbl_3_rodata_19B8 + g_Ball.AtBat_Contact_BallPos.x)) {
        return 1;
    }
    return 0;
}

// .text:0x000A37BC size:0x90 mapped:0x806E2850
BOOL fn_3_A37BC(void) {
    sAng ang = g_Ball.ballAngleFromHome;
    if (ang < 0x398) {
        return FALSE;
    }
    if (g_Ball.ballDistanceFromBase[2] < 5.0f) {
        return TRUE;
    }
    if (ang < 0x400) {
        if (g_Ball.AtBat_Contact_BallPos.z + g_Ball.AtBat_Contact_BallPos.x > 40.0f) {
            return TRUE;
        }
    } else {
        if (g_Ball.AtBat_Contact_BallPos.z - g_Ball.AtBat_Contact_BallPos.x > 40.0f) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x000A384C size:0x2E4 mapped:0x806E28E0
void fn_3_A384C(void) {
    return;
}

// .text:0x000A3B30 size:0xD0 mapped:0x806E2BC4
void fn_3_A3B30(void) {
    s32 diff;
    diff = g_Scores.team[g_GameLogic.homeTeamBattingInd_fieldingTeam].score -
           g_Scores.team[g_GameLogic.awayTeamBattingInd_battingTeam].score;
    lbl_3_bss_181C = 0;
    if (g_Scores.highscore >= g_Scores.threshold && g_Scores.unkAD != 0 && diff == 0) {
        lbl_3_bss_181C = 3;
    } else if (g_Scores.highscore >= g_Scores.threshold - 1 && diff <= 1 && diff >= -1) {
        lbl_3_bss_181C = 2;
    } else if (g_Scores.highscore >= g_Scores.threshold - 4 && diff <= 1 && diff >= -3) {
        lbl_3_bss_181C = 1;
    }
}

// .text:0x000A3C00 size:0xC0 mapped:0x806E2C94
void fn_3_A3C00(void) {
    s32 i;

    lbl_3_bss_1800 = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_3_bss_1808.runnerIndex[i] >= 0) {
            if (g_Runners[lbl_3_bss_1808.runnerIndex[i]].runningDirectionCode == 1) {
                lbl_3_bss_1800 |= 1 << (i * 4);
            } else if (g_Runners[lbl_3_bss_1808.runnerIndex[i]].runningDirectionCode == 3) {
                lbl_3_bss_1800 |= 2 << (i * 4);
            } else if (g_Runners[lbl_3_bss_1808.runnerIndex[i]].runningDirectionCode == 2) {
                lbl_3_bss_1800 |= 4 << (i * 4);
            }
        }
    }
}

// .text:0x000A3CC0 size:0x498 mapped:0x806E2D54
void fn_3_A3CC0(void) {
    return;
}

// .text:0x000A4158 size:0x90 mapped:0x806E31EC
void fn_3_A4158(s32 runnerIdx) {
    InMemRunnerType* r = &g_Runners[runnerIdx];
    if (r->runningDirectionCode == 2) {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x, r->position.z);
    } else {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x + 2.0f * (r->velocity.x * r->distanceFromBall),
                   r->position.z + 2.0f * (r->velocity.y * r->distanceFromBall));
    }
}

// Estimates the frames a throw from the ball holder needs to reach (x, z), from his arm strength and the distance.
static inline s32 estimateThrowFrames(f32 x, f32 z) {
    Fielder* fielder = &g_Fielders[g_Ball.fielderWBallIndex];
    f32 speed;
    f32 denominator;
    f32 distance;
    s32 frames;
    f32 xSquared;
    f32 zSquared;
    f32 dz; /* FAKEMATCH: dz declared before dx swaps their float registers */
    f32 dx;
    f32 targetX = x; /* FAKEMATCH: the copies give x, z and speed the retail registers where this is inlined */
    f32 targetZ = z;

    speed = (f32)fielder->unk1CD / 200.0f;
    dx = targetX - fielder->pos[0];
    dz = targetZ - fielder->pos[2];
    xSquared = dx * dx;
    zSquared = dz * dz;
    distance = dolsqrtf2(xSquared + zSquared);
    denominator = NONZERO_F32(speed);
    if (distance > 60.0f) {
        frames = (s32)(1.15f * distance / denominator);
    } else if (distance > 30.0f) {
        frames = (s32)(distance / denominator);
    } else {
        frames = (s32)(0.8f * distance / denominator);
    }
    if (distance > 80.0f) {
        frames = (s32)scaleValue(frames, 1.3f);
        frames += 30;
    } else if (distance > 70.0f) {
        frames = (s32)scaleValue(frames, 1.15f);
        frames += 30;
    }
    return frames;
}

// .text:0x000A41E8 size:0x4B8 mapped:0x806E327C
// Chooses between throwing to `base` (unkCC) and running the ball there (unkC4); base 5 is the cut-off relay.
void fn_3_A41E8(s32 base) {
    s32 holderIdx;
    s32 coverer;
    Fielder* holder;
    s32 throwFrames;
    s32 runFrames;
    s32 arrive;
    f32 dist;
    s32 relay;

    holderIdx = g_Ball.fielderWBallIndex;
    holder = &g_Fielders[holderIdx];
    coverer = g_FieldingLogic.unkD0[base];
    if (base == 5) {
        if (cutoffThrowReady()) {
            g_FieldingLogic.unkCC = -1;
            g_FieldingLogic.unkC4 = 5;
            return;
        }
        if (g_Ball.ballZoneAwayFromHome >= 3 && (relay = g_FieldingLogic.unkBE, (s16)relay >= 0) && relay != holderIdx) {
            g_FieldingLogic.unkCC = -1;
            g_FieldingLogic.unkC4 = 6;
            return;
        }
        g_FieldingLogic.unkCC = -1;
        g_FieldingLogic.unkC4 = -1;
        return;
    }
    throwFrames = holder->unk_0x192 + estimateThrowFrames(lbl_3_data_4444[base].x, lbl_3_data_4444[base].z);
    dist = g_Ball.ballDistanceFromBase[base];
    runFrames = fn_3_52560(g_Ball.fielderWBallIndex, lbl_3_data_4444[base].x, lbl_3_data_4444[base].z);
    if (coverer == g_Ball.fielderWBallIndex || coverer == -1 || dist < 3.0f) {
        g_FieldingLogic.unkCC = base;
        g_FieldingLogic.unkC4 = -1;
        return;
    }
    arrive = g_Fielders[coverer].unk17E;
    if (runFrames < arrive + 5) {
        g_FieldingLogic.unkCC = base;
        g_FieldingLogic.unkC4 = -1;
        return;
    }
    if (throwFrames < arrive) {
        g_FieldingLogic.unkCC = base;
        g_FieldingLogic.unkC4 = -1;
        return;
    }
    g_FieldingLogic.unkCC = -1;
    g_FieldingLogic.unkC4 = base;
}

// .text:0x000A46A0 size:0x370 mapped:0x806E3734
extern u8 lbl_3_data_1C38[2]; /* low / high percent chance of a heads-up play, scaled by AI difficulty */
/* FAKEMATCH: referenced through its rodata symbol (as 15.0f, 8.0f via the header externs) so pool_data leaves
 * 1.5f and the conversion constant unpooled. */
extern const f32 lbl_3_rodata_1A14; /* 2.0f */

/* FAKEMATCH: copy of fn_3_A36BC (defined later) with the constants spelled for the pooled caller. */
static inline s32 ballByThePlate(void) {
    if (g_Ball.AtBat_Contact_BallPos.z < lbl_3_rodata_1A0C &&
        g_Ball.AtBat_Contact_BallPos.z > lbl_3_rodata_1A10 &&
        g_Ball.AtBat_Contact_BallPos.z < 1.5f + g_Ball.AtBat_Contact_BallPos.x &&
        g_Ball.AtBat_Contact_BallPos.z > g_Ball.AtBat_Contact_BallPos.x - 1.5f &&
        g_Ball.AtBat_Contact_BallPos.x > g_Runners[0].position.x) {
        return 1;
    }
    return 0;
}

/* FAKEMATCH: copy of fn_3_A4158 (defined later) taking the runner. */
static inline void aimAtRunner(InMemRunnerType* r) {
    if (r->runningDirectionCode == 2) {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x, r->position.z);
    } else {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x + lbl_3_rodata_1A14 * (r->velocity.x * r->distanceFromBall),
                   r->position.z + lbl_3_rodata_1A14 * (r->velocity.y * r->distanceFromBall));
    }
}

/* Non-matching: 21 lines (registers). `runner` and the saved `idx * 4` are swapped (r28/r27 in the target), and
 * in the tag-at-home block `li 9` / `&g_FieldingLogic` take r6/r5 in the target, r5/r6 here. 2,160 declaration
 * and initialisation orders give 21, 28 or 34 lines; keeping any float other than 1.5f as the literal costs 8. */
// Commits the ball holder to the play on runner `idx`: sets the throw target (unkCC), the run-to base (unkC4)
// and aims him; returns 0 when there is no play.
#pragma pool_data on
s32 fn_3_A46A0(s32 idx) {
    InMemRunnerType* runner;
    s32 chance;
    s32 holderIdx;
    s32 action;
    s32 target;
    Fielder* holder;

    runner = &g_Runners[idx];
    holderIdx = g_Ball.fielderWBallIndex;
    holder = &g_Fielders[holderIdx];
    if (idx < 0) {
        g_FieldingLogic.unkCC = -1;
        g_FieldingLogic.unkC4 = -1;
        return 0;
    }
    if (idx == 0 && runner->currentBase == 0 && holder->unk1ED == 0 && ballByThePlate()) {
        g_FieldingLogic.unkDE = idx;
        g_FieldingLogic.unkCC = 9;
        g_FieldingLogic.unkC4 = -1;
        fn_3_52F4C(holderIdx, runner->position.x, runner->position.z);
        return 1;
    }
    target = lbl_3_bss_1838[idx];
    if (target >= 0) {
        if (holder->unk1ED != 0) {
            g_FieldingLogic.unkCC = -1;
            g_FieldingLogic.unkDE = -1;
            return 1;
        }
        if (g_FieldingLogic.unkCC != target) {
            g_FieldingLogic.unkCC = target;
            if ((s16)target == 9) {
                if (g_FieldingLogic.unk_0x130 != 0 &&
                    g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] == 0) {
                    g_FieldingLogic.unkCC = -1;
                } else {
                    g_FieldingLogic.unkDE = idx;
                }
            }
            if (g_FieldingLogic.unkCC != 9) {
                fn_3_52F4C(holderIdx, lbl_3_data_4444[g_FieldingLogic.unkCC].x,
                           lbl_3_data_4444[g_FieldingLogic.unkCC].z);
            }
        }
        if (g_FieldingLogic.unkCC == 9) {
            aimAtRunner(runner);
        }
    } else {
        g_FieldingLogic.unkCC = -1;
        g_FieldingLogic.unkDE = -1;
    }
    action = lbl_3_bss_1828[idx];
    if (action >= 10) {
        g_FieldingLogic.unkC4 = -1;
        return 1;
    }
    g_FieldingLogic.unkC4 = action;
    g_FieldingLogic.unk_0x12D = 1;
    if (lbl_3_bss_1858[idx] >= 4) {
        chance = lbl_3_data_1C38[0] +
                 (s32)((lbl_3_data_1C38[1] - lbl_3_data_1C38[0]) *
                       g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.awayTeamBattingInd_battingTeam]);
        if (chance < RandomInt_Game(100)) {
            g_FieldingLogic.unk_0x12D = 0;
        }
    }
    if (g_FieldingLogic.unkC4 == -1 && g_FieldingLogic.unkCC == -1) {
        return 0;
    }
    return 1;
}
#pragma pool_data reset

// .text:0x000A4A10 size:0x540 mapped:0x806E3AA4
void fn_3_A4A10(void) {
    return;
}

// .text:0x000A4F50 size:0x48C mapped:0x806E3FE4
void fn_3_A4F50(void) {
    return;
}

// .text:0x000A53DC size:0x328 mapped:0x806E4470
void fn_3_A53DC(void) {
    return;
}

// .text:0x000A5704 size:0x448 mapped:0x806E4798
void fn_3_A5704(void) {
    return;
}

// .text:0x000A5B4C size:0x898 mapped:0x806E4BE0
void fn_3_A5B4C(void) {
    return;
}

// .text:0x000A63E4 size:0x404 mapped:0x806E5478
void fn_3_A63E4(void) {
    return;
}

// .text:0x000A67E8 size:0x28 mapped:0x806E587C
void fn_3_A67E8(s32 index) {
    lbl_3_bss_1838[index] = 9;
    lbl_3_bss_1828[index] = -1;
}

extern u8 lbl_3_data_4744[24];

extern f32 lbl_3_rodata_1A30, lbl_3_rodata_1970, lbl_3_rodata_19EC, lbl_3_rodata_1A34;

// .text:0x000A6810 size:0x2AC mapped:0x806E58A4
s32 fn_3_A6810(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dz, dx, speed;
    f32 zSquared, xSquared;
    f32 distance;
    s32 frames;

    speed = (f32)lbl_3_data_4744[10] / 400.0f;
    dx = x1 - x0;
    dz = z1 - z0;
    xSquared = dx * dx;
    zSquared = dz * dz;
    distance = dolsqrtf2(xSquared + zSquared);
    frames = (s32)(distance / (0.0f == speed ? 1.0f : speed));
    if (distance > 80.0f) {
        frames = (s32)(frames * lbl_3_rodata_1A30) + 30;
    } else if (distance > 70.0f) {
        frames = (s32)(frames * lbl_3_rodata_1970) + 30;
    } else if (distance > 60.0f) {
        frames = (s32)(frames * lbl_3_rodata_19EC) + 30;
    } else if (distance > 50.0f) {
        frames = (s32)(frames * lbl_3_rodata_1A34);
    }
    return frames;
}

// .text:0x000A6ABC size:0x28C mapped:0x806E5B50
/* FAKEMATCH: out-of-line twin of estimateThrowFrames; a one-line wrapper around the inline does not match. */
// Estimates the frames a throw from the ball holder needs to reach (x, z).
s32 fn_3_A6ABC(f32 x, f32 z) {
    Fielder* fielder = &g_Fielders[g_Ball.fielderWBallIndex];
    f32 speed;
    f32 denominator;
    f32 distance;
    s32 frames;
    f32 xSquared;
    f32 zSquared;
    f32 dz; /* FAKEMATCH: dz declared before dx swaps their float registers */
    f32 dx;
    f32 targetX = x; /* FAKEMATCH: the copies give x, z and speed the retail registers where this is inlined */
    f32 targetZ = z;

    speed = (f32)fielder->unk1CD / 200.0f;
    dx = targetX - fielder->pos[0];
    dz = targetZ - fielder->pos[2];
    xSquared = dx * dx;
    zSquared = dz * dz;
    distance = dolsqrtf2(xSquared + zSquared);
    denominator = NONZERO_F32(speed);
    if (distance > 60.0f) {
        frames = (s32)(1.15f * distance / denominator);
    } else if (distance > 30.0f) {
        frames = (s32)(distance / denominator);
    } else {
        frames = (s32)(0.8f * distance / denominator);
    }
    if (distance > 80.0f) {
        frames = (s32)scaleValue(frames, 1.3f);
        frames += 30;
    } else if (distance > 70.0f) {
        frames = (s32)scaleValue(frames, 1.15f);
        frames += 30;
    }
    return frames;
}

// .text:0x000A6D48 size:0x150 mapped:0x806E5DDC
void fn_3_A6D48(void) {
    s32 i;
    s32 base;

    lbl_3_bss_1824 = 0;
    for (i = 0; i < 4; i++) {
        lbl_3_bss_1808.runnerIndex[i] = -1;
    }
    for (i = 3; i >= 0; i--) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
            base = g_Runners[i].currentBase;
            lbl_3_bss_1824 |= 1 << ((s32)g_Runners[i].fractionalBasesRan * 4);
            if (lbl_3_bss_1808.runnerIndex[base] < 0 ||
                g_Runners[lbl_3_bss_1808.runnerIndex[base]].baseStandingOn >= 0) {
                lbl_3_bss_1808.runnerIndex[base] = i;
            }
        }
    }
}

// .text:0x000A6E98 size:0x1A8 mapped:0x806E5F2C
void fn_3_A6E98(s32 fielderIdx) {
    InMemRunnerType* runner;
    s8 ballFielder;

    if (g_FieldingLogic.unkEC > 0) {
        g_FieldingLogic.unkEC--;
    }
    ballFielder = g_FieldingLogic.unk125;
    if (ballFielder >= 0) {
        g_Ball.baseBallAndFielderAreOn = ballFielder;
        if (g_FieldingLogic.unkCC == ballFielder) {
            g_FieldingLogic.unkCC = -1;
        }
    }
    if (g_FieldingLogic.unkEC <= 0) {
        g_FieldingLogic._pad111 = 2;
    }
    if (g_FieldingLogic.unk111 == 2 && g_FieldingLogic._pad111 == 1) {
        fn_3_52F4C(fielderIdx, g_Runners[g_FieldingLogic.unkE8].position.x,
                   g_Runners[g_FieldingLogic.unkE8].position.z);
        if (g_FieldingLogic.unkCC == 9) {
            g_FieldingLogic.unkDE = g_FieldingLogic.unkE8;
        }
        fn_3_A3CC0();
        return;
    }
    if (g_FieldingLogic.unk111 == 1) {
        if (g_FieldingLogic.unkE8 >= 0) {
            runner = &g_Runners[g_FieldingLogic.unkE8];
            if (runner->runnerOnFieldOrOutOrScored == 1) {
                if (runner->baseStandingOn >= 0) {
                    g_FieldingLogic.unk111 = 0;
                } else if (runner->actionCode == 0 &&
                           (runner->runningDirectionCode == 1 || runner->runningDirectionCode == 3)) {
                    g_FieldingLogic.unk111 = 0;
                }
            } else {
                g_FieldingLogic.unk111 = 0;
            }
        } else {
            g_FieldingLogic.unk111 = 0;
        }
        if (g_FieldingLogic.unkDE >= 0) {
            g_FieldingLogic.unkDE = -1;
            g_FieldingLogic.unkCC = -1;
        }
    }
}

// .text:0x000A7040 size:0x674 mapped:0x806E60D4
void fn_3_A7040(void) {
    return;
}

// .text:0x000A76B4 size:0x5D4 mapped:0x806E6748
void fn_3_A76B4(void) {
    return;
}

// .text:0x000A7C88 size:0x270 mapped:0x806E6D1C
extern u8 lbl_3_data_475C;

void fn_3_A7C88(void) {
    InputStruct *var_r3;
    s16 temp_r0;
    u16 temp_r5;

    var_r3 = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    if ((g_d_GameSettings.GameModeSelected != 6) && ((u8) g_GameLogic.autoFielding[g_GameLogic.awayTeamBattingInd_battingTeam] == 0)) {
        if ((g_d_GameSettings.GameModeSelected == 2) && ((s8) (u8) g_Practice.instructionNumber >= 0)) {
            var_r3 = &g_Practice.inputs[g_GameLogic.teamFielding];
        } else if ((u8) g_d_GameSettings.minigamesEnabled != 0) {
            var_r3 = &g_Controls[(s8) g_Minigame.players.characterIndex[g_Minigame._1922]];
        }
        if (!(var_r3->buttonInput & 0x100)) {
            g_FieldingLogic._pad145 = 0;
        }
        if (g_FieldingLogic._pad145 != 0) {
            if (g_FieldingLogic._pad145 < 0xFEU) {
                g_FieldingLogic._pad145 += 1;
            } else {
                g_FieldingLogic._pad145 = 0xFF;
            }
        }
        temp_r5 = var_r3->buttonInput;
        if (temp_r5 & 0x100) {
            if (var_r3->newButtonInput & 0x100) {
                if (temp_r5 & 0x40) {
                    g_FieldingLogic.unkC6 = 6;
                } else {
                    temp_r0 = var_r3->controlStickAngle;
                    if (temp_r0 >= 0xE00) {
                        g_FieldingLogic.unkC6 = 1;
                    } else if (temp_r0 >= 0xA00) {
                        g_FieldingLogic.unkC6 = 0;
                    } else if (temp_r0 >= 0x600) {
                        g_FieldingLogic.unkC6 = 3;
                    } else if (temp_r0 >= 0x200) {
                        g_FieldingLogic.unkC6 = 2;
                    } else if (temp_r0 >= 0) {
                        g_FieldingLogic.unkC6 = 1;
                    } else {
                        g_FieldingLogic._pad145 = 1;
                    }
                }
                goto block_31;
            }
            if ((s32) g_FieldingLogic._pad145 >= (s16) lbl_3_data_49DC[0x28]) {
                if (g_FieldingLogic.unkC2 < 0) {
                    g_FieldingLogic.unkC6 = 8;
                    goto block_31;
                }
            } else {
block_31:
                g_FieldingLogic.unkC8 = 0;
                if ((s16) g_FieldingLogic.unkC6 == 8) {
                    g_FieldingLogic.unk_0x12D = 1;
                    return;
                }
                if (((u8) g_FieldingLogic.unk12F <= (u8) lbl_3_data_475C) && ((u8) g_d_GameSettings.minigamesEnabled == 0)) {
                    g_FieldingLogic.unk_0x12D = 0;
                    return;
                }
                g_FieldingLogic.unk_0x12D = 1;
            }
        }
    }
}



// .text:0x000A7EF8 size:0x17C mapped:0x806E6F8C
void fn_3_A7EF8(void) {
    InputStruct* input = &g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]];
    s16 angle;
    u8 prev;

    if (g_d_GameSettings.GameModeSelected == 2 && g_Practice.instructionNumber >= 0) {
        input = &g_Practice.inputs[g_GameLogic.teamFielding];
    } else if (g_d_GameSettings.minigamesEnabled != 0) {
        input = &g_Controls[g_Minigame.players.characterIndex[g_Minigame._1922]];
    }
    angle = input->controlStickAngle;
    prev = g_FieldingLogic.unk12E;
    if (angle >= 0xE00) {
        g_FieldingLogic.unk12E = 2;
    } else if (angle >= 0xA00) {
        g_FieldingLogic.unk12E = 3;
    } else if (angle >= 0x600) {
        g_FieldingLogic.unk12E = 4;
    } else if (angle >= 0x200) {
        g_FieldingLogic.unk12E = 1;
    } else if (angle >= 0) {
        g_FieldingLogic.unk12E = 2;
    } else {
        g_FieldingLogic.unk12E = 0;
    }
    if (g_FieldingLogic.unk12E == 0) {
        g_FieldingLogic.unk12F = 0;
    } else if (g_FieldingLogic.unk12E == prev) {
        if (g_FieldingLogic.unk12F < 0xFE) {
            g_FieldingLogic.unk12F++;
        } else {
            g_FieldingLogic.unk12F = 0xFF;
        }
    } else {
        g_FieldingLogic.unk12F = 1;
    }
}

// .text:0x000A8074 size:0x2C4 mapped:0x806E7108
void fn_3_A8074(s32 fielderIdx) {
    Fielder* fielder = &g_Fielders[fielderIdx];
    s16 fromBase = g_FieldingLogic.unkDC;
    s16 toBase;
    s32 runnerBase = -1;
    BOOL forward = FALSE;
    s32 selected = -1;
    s32 change;
    s32 i;

    if (fromBase < 0) {
        g_FieldingLogic.unkDE = -1;
        return;
    }
    toBase = g_FieldingLogic.unkCC;
    change = toBase - fromBase;
    if (change == 1 || change == -3) {
        runnerBase = fromBase;
    } else if (change == -1 || change == 3) {
        runnerBase = toBase;
    }
    if (runnerBase >= 0) {
        if (toBase > fromBase || (toBase == 0 && fromBase == 3)) {
            forward = TRUE;
        }
        if (forward) {
            for (i = 0; i < 4; i++) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == 1 && runnerBase == g_Runners[i].currentBase &&
                    g_Runners[i].baseStandingOn < 0 && fielder->unkA8[toBase] > g_Runners[i].distToNextBase) {
                    selected = i;
                    break;
                }
            }
        } else {
            for (i = 3; i >= 0; i--) {
                if (g_Runners[i].runnerOnFieldOrOutOrScored == 1 && runnerBase == g_Runners[i].currentBase &&
                    g_Runners[i].baseStandingOn < 0 && fielder->unkA8[toBase] > g_Runners[i].distToCurrentBase) {
                    selected = i;
                    break;
                }
            }
        }
    }
    g_FieldingLogic.unkDE = selected;
}

// .text:0x000A8338 size:0x140 mapped:0x806E73CC
void fn_3_A8338(s32 fielderIdx) {
    FieldingLogic* fl = &g_FieldingLogic;
    Fielder* fielder = &g_Fielders[fielderIdx];
    s16 base = fl->unkCC;
    s16 runner;

    if (base >= 0 && base <= 3 && fielder->unk1F5 == base) {
        fl->unkCC = -1;
        return;
    }
    if (g_FieldingLogic.unkE2 == -1) {
        runner = g_FieldingLogic.unkDE;
        if (runner >= 0 && g_Runners[runner].runnerOnFieldOrOutOrScored != 1) {
            g_FieldingLogic.unkDE = -1;
            fl->unkCC = -1;
            return;
        }
        g_FieldingLogic.unkE2 = base;
        fn_3_A8074(fielderIdx);
    }
    base = fl->unkCC;
    if (base >= 0 && base <= 3) {
        if (g_FieldingLogic.unkDE == -1) {
            fn_3_52F4C(g_Ball.fielderWBallIndex, lbl_3_data_4444[base].x, lbl_3_data_4444[base].z);
        } else {
            fn_3_52F4C(g_Ball.fielderWBallIndex, g_Runners[g_FieldingLogic.unkDE].position.x,
                       g_Runners[g_FieldingLogic.unkDE].position.z);
        }
    }
    fn_3_A3CC0();
}

/* Non-matching: 5 lines (registers). `previous` lands in r8, the target keeps it in r6 and reuses r7 for the
 * runner offset. 720 declaration orders and 30 spellings of the previous-base selection did not change it. */
// .text:0x000A8478 size:0x150 mapped:0x806E750C
// Select the forced runner or tagging runner and estimate frames to the threatened base.
BOOL fn_3_A8478(s32* runnerIndex, s32* frames) {
    s32 target = g_FieldingLogic.unkC4;
    InMemRunnerType* runner;
    if (target >= 4 || (s16)target < 0) {
        return FALSE;
    }
    if (g_Ball.AtBat_ContactResult == 3 &&
        (runner = &g_Runners[target])->runnerOnFieldOrOutOrScored == 1 && runner->tagUpInd == 2) {
        *runnerIndex = target;
    } else {
        s32 previous = 3;
        if (target != 0) {
            previous = target - 1;
        }
        runner = &g_Runners[previous];
        if (runner->runnerOnFieldOrOutOrScored == 1 && runner->forceOutCd == 1) {
            *runnerIndex = previous;
            goto forced;
        }
        return FALSE;
    }
    if (runner->currentBase == target) {
        u8 direction = runner->runningDirectionCode;
        if (direction == 3 || direction == 2) {
            *frames = runner->framesToPreviousBase;
        } else if ((direction == 1 && runner->nextDirectionBeingProcessed == 3) ||
                   (direction == 3 && runner->nextDirectionBeingProcessed == 1)) {
            *frames = runner->framesToPreviousBase + 20;
        } else {
            *frames = runner->framesToPreviousBase + 50;
        }
    } else {
        s32 next = runner->framesToNextBase;
        s32 prev = runner->framesToPreviousBase;
        next = prev + next;
        *frames = prev + next;
    }
    return TRUE;
forced:
    *frames = runner->framesToNextBase;
    return TRUE;
}

// .text:0x000A85C8 size:0x40C mapped:0x806E765C
// Picks the ball holder's throw-urgency level (unk106) from the distance to the play and the runner's time to base.
void fn_3_A85C8(f32 dist) {
    s32 runnerIndex;
    s32 frames;
    s32 i;
    s32 count;
    s32 margin;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
            count++;
        }
    }
    if (!fn_3_A8478(&runnerIndex, &frames)) {
        if (dist < 15.0f) {
            g_FieldingLogic.unk106 = 7;
            return;
        }
        if (dist < 20.0f && g_FieldingLogic.unk106 < 5) {
            g_FieldingLogic.unk106 = 5;
        }
    } else {
        margin = estimateThrowFrames(g_Ball.throwDestination.x, g_Ball.throwDestination.z) + 20 - frames;
        if ((g_Strikes.outs >= 2 || count == 1) && margin < -30 && g_Ball.numberOfThrowsDuringPlay <= 1) {
            g_FieldingLogic.unk106 = 4;
            if (dist > 30.0f) {
                g_FieldingLogic.unk106 = 3;
            } else if (dist < 13.0f) {
                g_FieldingLogic.unk106 = 6;
            }
            g_FieldingLogic._pad10B = 1;
        }
    }
}

// .text:0x000A89D4 size:0x980 mapped:0x806E7A68
void fn_3_A89D4(void) {
    return;
}

// .text:0x000A9354 size:0x3A8 mapped:0x806E83E8
extern s16 lbl_3_data_4860[][3];

void fn_3_A9354(s32 fielderIdx, s32 mode) {
    Fielder* f = &g_Fielders[fielderIdx];
    VecSrcDst ray;
    CollisionStruct hit;
    f32 dirX, dirZ, speed;
    s32 angle;
    u32 surface;
    s32 i;

    if (g_Ball.fielderWBallIndex != fielderIdx) {
        return;
    }
    g_Ball.AtBat_Contact_BallPos.x = f->pos[0] + g_Ball.offsetWhilePickedUpHistory[0].x;
    g_Ball.AtBat_Contact_BallPos.y = f->pos[1] + g_Ball.offsetWhilePickedUpHistory[0].y;
    g_Ball.AtBat_Contact_BallPos.z = f->pos[2] + g_Ball.offsetWhilePickedUpHistory[0].z;
    ray.src.x = g_Ball.AtBat_Contact_BallPos.x;
    ray.src.y = -10.0f;
    ray.src.z = g_Ball.AtBat_Contact_BallPos.z;
    ray.dst.x = g_Ball.AtBat_Contact_BallPos.x;
    ray.dst.y = 5.0f;
    ray.dst.z = g_Ball.AtBat_Contact_BallPos.z;
    if (g_d_GameSettings.GameModeSelected == 6) {
        surface = checkCollision(&ray, &hit, 2, FALSE);
    } else {
        surface = checkCollision(&ray, &hit, 1, FALSE);
    }
    surface &= 0x7F;
    if (surface != BALL_COLLISION_TYPE_GRASS && surface != BALL_COLLISION_TYPE_DIRT &&
        (u32)(surface - BALL_COLLISION_TYPE_ROUGH_TERRAIN) > 1) {
        g_Ball.AtBat_Contact_BallPos.x = f->pos[0];
        g_Ball.AtBat_Contact_BallPos.y = f->pos[1];
        g_Ball.AtBat_Contact_BallPos.z = f->pos[2];
        g_Ball.AtBat_Contact_BallPos.y = g_Ball.offsetWhilePickedUpHistory[0].y;
    }
    if (g_Ball.AtBat_Contact_BallPos.y < 0.5f) {
        g_Ball.AtBat_Contact_BallPos.y = 0.5f;
    }
    if (mode == 0) {
        angle = RandomInt_Game_Range(lbl_3_data_4860[f->_pad214][0], lbl_3_data_4860[f->_pad214][1]);
    } else if (mode == 1) {
        angle = f->unk1C2;
    } else {
        angle = fn_3_9FE6C_normalizeAngle(g_Ball.ballAngleFromHome + 0x800);
    }
    fn_3_9F9C8(angle, &dirX, &dirZ);
    g_Ball.physicsSubstruct.velocity.y = 0.0001f * RandomInt_Game(300) + 0.02f;
    speed = 0.0001f * RandomInt_Game(200) + 0.05f;
    g_Ball.physicsSubstruct.velocity.x = dirX * speed;
    g_Ball.physicsSubstruct.velocity.z = dirZ * speed;
    g_Ball.framesSinceThrowStarted = 0;
    g_Ball.ballState = 3;
    g_Ball.fielderWBallIndex = -1;
    g_Ball.baseBallAndFielderAreOn = -1;
    g_Ball.ballIsLooseInd_unused = 0;
    g_Ball.fielderAboutToGetBall_hasBall = -1;
    g_Ball.thrownBallHasHitGround = 0;
    g_Ball.matchFramesAndBallAngle.framesSinceLastThrow = g_Ball.timeSinceBallPickedUp;
    g_Ball.timeSinceBallPickedUp = -1;
    g_Ball.ballIsRollingIndicator = 0;
    g_Ball.groundRuleDoubleInd = 0;
    g_FieldingLogic.unk_0x124 = 0;
    g_FieldingLogic.unk125 = -1;
    g_FieldingLogic._pad12A = 0;
    for (i = 0; i < 4; i++) {
        InMemRunnerType* r = &g_Runners[i];
        if (r->runnerOnFieldOrOutOrScored == 1) {
            if (r->tagUpInd == 2) {
                r->baseReachedAtTimeOfThrow = r->startingBase_baseAchieved;
            } else {
                r->baseReachedAtTimeOfThrow = r->currentBase;
            }
        } else {
            r->baseReachedAtTimeOfThrow = -1;
        }
    }
}

// .text:0x000A96FC size:0x288 mapped:0x806E8790
/* Per-character body-check timing rows (same view as rep_E08.c). */
#define BODY_CHECK_DURATION 2      /* frames of the recovery stage */
#define BODY_CHECK_CONTACT_FRAME 3 /* frame of the recovery stage on which the ball is knocked away */
extern u8 lbl_3_data_7E34[NUM_CHOOSABLE_CHARACTERS][4];
extern f32 lbl_3_data_4878[2];
extern s16 lbl_3_data_4880;

// Steps a fielder's body-check state machine (wind-up, hit, recovery slide) one frame and releases the ball on contact.
void fn_3_A96FC(s32 fielderIdx) {
    Fielder* fielder = &g_Fielders[fielderIdx];
    InMemRunnerType* runner = &g_Runners[fielder->unk213];
    f32 dx;
    f32 dz;

    if (fielder->unk212 == 0) {
        fielder->unk212 = 1;
        g_FieldingLogic.bodyCheckStageCountdown = runner->actionFrames_countDown - 1;
    } else if (fielder->unk212 == 1) {
        if (--g_FieldingLogic.bodyCheckStageCountdown <= 0) {
            if (fielder->unk211 == 1) {
                fielder->unk212 = 2;
                g_FieldingLogic.bodyCheckStageCountdown = lbl_3_data_4880;
            } else {
                fielder->unk212 = 3;
                g_FieldingLogic.bodyCheckStageCountdown = lbl_3_data_7E34[fielder->unk_0x17A][BODY_CHECK_DURATION];
                fielder->unk174 = lbl_3_data_4878[0];
                fielder->unk1C2 = lbl_3_data_4860[(s8)fielder->_pad1F6[1]][2];
            }
        }
    } else {
        s32 hitFrame; /* FAKEMATCH: assigned after the decrement so the compare is (hitFrame, countdown) */

        --g_FieldingLogic.bodyCheckStageCountdown;
        hitFrame = lbl_3_data_7E34[fielder->unk_0x17A][BODY_CHECK_DURATION] -
                   lbl_3_data_7E34[fielder->unk_0x17A][BODY_CHECK_CONTACT_FRAME];
        if (hitFrame == g_FieldingLogic.bodyCheckStageCountdown && fielder->unk212 == 3) {
            fn_3_A9354(fielderIdx, 0);
            g_FieldingLogic.unk_13B = 1;
            g_FieldingLogic.unk111 = 0;
        }
        if (fielder->unk212 == 3) {
            fn_3_9F9C8(fielder->unk1C2, &dx, &dz);
            fielder->unk174 *= lbl_3_data_4878[1];
            fielder->unk30 = dx * fielder->unk174;
            fielder->unk34 = dz * fielder->unk174;
            fielder->unk50 = fielder->unk174;
            fielder->pos[0] += fielder->unk30;
            fielder->pos[2] += fielder->unk34;
        }
        if (g_FieldingLogic.bodyCheckStageCountdown <= 0) {
            if (fielder->unk212 == 3) {
                fn_3_5985C(fielderIdx, 9);
                g_FieldingLogic.unkD0[fielder->unk18C] = -1;
                g_FieldingLogic.unk101[fielder->unk18C] = 0;
                fielder->unk18C = -1;
                fielder->unk1D7 = 0;
                if (g_Ball.fielderWBallIndex == -1) {
                    g_FieldingLogic.unk_13B = 1;
                }
            }
            fielder->unk212 = 0;
            fielder->unk211 = 0;
        }
    }
}

// .text:0x000A9984 size:0x2F0 mapped:0x806E8A18
void fn_3_A9984(s32 fielderIdx) {
    FielderImpact* actor = (FielderImpact*)&g_Fielders[fielderIdx];
    VecXYZ delta;
    f32 scale;
    f32 dz, dx;

    if (actor->fielder.unk1AC == 0) {
        if (actor->fielder.unk1EE <= 1) {
            actor->fielder.unk_0x200 = 0;
            return;
        }
        delta.x = g_Ball.coordinateHistory[2].x - g_Ball.coordinateHistory[3].x;
        delta.y = g_Ball.coordinateHistory[2].y - g_Ball.coordinateHistory[3].y;
        delta.z = g_Ball.coordinateHistory[2].z - g_Ball.coordinateHistory[3].z;
        actor->motion.velocity.x = 0.7f * delta.x;
        actor->motion.velocity.z = 0.7f * delta.z;
        actor->fielder.unk_0x200 = 1;
        if (g_d_GameSettings.minigamesEnabled) {
            fn_8004AFA8(actor->fielder.unk20D);
        } else {
            fn_8004AFA8(fielderIdx);
        }
    } else {
        scale = (f32)(actor->fielder.unk1EE - 1) / actor->fielder.unk1EE;
        actor->motion.velocity.x *= scale;
        actor->motion.velocity.z *= scale;
        if (actor->fielder.unk1EE <= 1) {
            actor->fielder.unk_0x200 = 0;
        }
        if (actor->fielder.unk1AC > 0) {
            if (g_d_GameSettings.minigamesEnabled) {
                fn_8004AE18(actor->fielder.unk20D);
            } else {
                fn_8004AE18(fielderIdx);
            }
        }
    }
    actor->fielder.unk30 = actor->motion.velocity.x;
    actor->fielder.unk34 = actor->motion.velocity.z;
    dx = actor->fielder.unk30;
    dz = actor->fielder.unk34;
    dx *= dx;
    dz *= dz;
    actor->fielder.unk50 = dolsqrtf2(dx + dz);
    if (fn_3_51798(fielderIdx, &delta) != 0) {
        actor->motion.velocity.x = 0.0f;
        actor->motion.velocity.z = 0.0f;
        actor->fielder.unk30 = 0.0f;
        actor->fielder.unk34 = 0.0f;
        actor->fielder.unk50 = 0.0f;
    } else {
        actor->fielder.pos[0] += actor->fielder.unk30;
        actor->fielder.pos[2] += actor->fielder.unk34;
    }
}

// .text:0x000A9C74 size:0xAC mapped:0x806E8D08
void fn_3_A9C74(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    BOOL quick = checkFieldingStat(g_GameLogic.teamFielding, f->unk178, FIELDING_ABILITY_QUICK_THROW);
    if (f->unk1F8 >= 3) {
        f->unk215 = lbl_3_data_4900[quick].unk1;
    } else {
        f->unk215 = lbl_3_data_4900[quick].unk0;
    }
    if (quick && g_FieldingLogic.unkC4 >= 0) {
        playSoundEffect(0x1a8);
    }
}

// .text:0x000A9D20 size:0xD1C mapped:0x806E8DB4
void fn_3_A9D20(void) {
    return;
}

// .text:0x000AAA3C size:0x1BC mapped:0x806E9AD0
void fn_3_AAA3C(s32 fielderIdx) {
    FieldingLogic* fl = &g_FieldingLogic;
    Fielder* f = &g_Fielders[fielderIdx];
    s16 a;
    s16 base;
    s16 r;

    a = fl->unkCE;
    if (a < 0) {
        return;
    }
    base = fl->unkC4;
    if (base < 0 || base > 3) {
        return;
    }
    if (f->unkA8[base] > 10.0f && fl->unkDC < 0) {
        return;
    }
    if (base == a) {
        r = g_FieldingLogic.unkE0;
        if (r >= 0 && r <= 3) {
            if (g_FieldingLogic.unkDC == g_Runners[r].nextBase || g_FieldingLogic.unkDC == g_Runners[r].currentBase) {
                g_FieldingLogic.unk119 = 1;
            }
        }
    }
    if (fl->unkCE == 9) {
        r = g_FieldingLogic.unkE0;
        if (r >= 0 && r <= 3 && g_Runners[r].runnerOnFieldOrOutOrScored == 1 &&
            fl->unkC4 == g_Runners[r].baseRunningTowards) {
            g_FieldingLogic.unk119 = 1;
        }
    }
    if (g_FieldingLogic.unk119 != 0) {
        base = fl->unkC4;
        if (base >= 0 && base <= 3) {
            if (fn_3_9FC1C(game_atan2(lbl_3_data_4444[base].x - f->pos[0], lbl_3_data_4444[base].z - f->pos[2]), f->unk48) > 0x40) {
                g_FieldingLogic.unk119 = 0;
            }
        }
    }
}

// .text:0x000AABF8 size:0x8C mapped:0x806E9C8C
BOOL fn_3_AABF8(void) {
    s16 idx = g_FieldingLogic.unkD0[4];
    if (idx == -1) {
        return FALSE;
    }
    if (g_FieldingLogic.unk101[4] != 1) {
        return FALSE;
    }
    if (g_Fielders[idx].unk18C != 5) {
        return FALSE;
    }
    return !(g_Fielders[g_Ball.fielderWBallIndex].unkB8 < 10.0f);
}

// .text:0x000AAC84 size:0x36C mapped:0x806E9D18
// Aims a throw at the fielder covering the cut-off slot (unkD0[4]), or at the fixed spot when nobody covers it.
void fn_3_AAC84(f32* x, f32* z) {
    s32 target = g_FieldingLogic.unkD0[4];

    if (target < 0) {
        *x = lbl_3_data_4444[4].x;
        *z = lbl_3_data_4444[4].z;
        g_Ball.ballIsLooseInd_unused = 1;
        g_Ball.fielderBeingThrownTo = -1;
    } else {
        s32 frames;

        frames = estimateThrowFrames(g_Fielders[target].pos[0], g_Fielders[target].pos[2]);
        frames -= 10;
        if (g_Fielders[target].unk17E < frames) {
            *x = g_Fielders[target].prevPos[0];
            *z = g_Fielders[target].prevPos[2];
        } else {
            *x = frames * g_Fielders[target].unk30 + g_Fielders[target].pos[0];
            *z = frames * g_Fielders[target].unk34 + g_Fielders[target].pos[2];
        }
        g_Ball.fielderBeingThrownTo = target;
    }
}

// .text:0x000AAFF0 size:0x564 mapped:0x806EA084
// Aims a throw at the covering fielder (unkBE): at his destination if he arrives before the ball, else led along his run.
void fn_3_AAFF0(f32* x, f32* z) {
    Fielder* fielder = &g_Fielders[g_FieldingLogic.unkBE];
    s32 frames;
    f32 dx;
    f32 dz;
    f32 len;
    f32 speed;

    frames = estimateThrowFrames(fielder->pos[0], fielder->pos[2]);
    if (fielder->unk17E < frames - 5) {
        *x = fielder->prevPos[0];
        *z = fielder->prevPos[2];
    } else {
        dx = fielder->prevPos[0] - fielder->pos[0];
        dz = fielder->prevPos[2] - fielder->pos[2];
        len = NONZERO_F32(dolsqrtf2(dx * dx + dz * dz));
        if (len <= 0.1f) {
            len = 0.1f;
        }
        dx /= len;
        dz /= len;
        speed = 0.9f * fielder->unk58;
        dx *= speed;
        dz *= speed;
        *x = dx * (frames - 10) + fielder->pos[0];
        *z = dz * (frames - 10) + fielder->pos[2];
    }
    g_Ball.fielderBeingThrownTo = g_FieldingLogic.unkBE;
}

// .text:0x000AB554 size:0x5C mapped:0x806EA5E8
void fn_3_AB554(void) {
    if (g_FieldingLogic.unk10D != 0) {
        s16 t = g_Ball.timeSinceBallPickedUp;
        if (t >= 0 && t < 0x28) {
            if (g_FieldingLogic.unkC4 >= 0) {
                g_FieldingLogic.unk10C = 1;
                g_FieldingLogic.unk10D = 0;
            }
        } else {
            g_FieldingLogic.unk10D = 0;
        }
    }
}

// .text:0x000AB5B0 size:0x820 mapped:0x806EA644
void fn_3_AB5B0(void) {
    return;
}

// .text:0x000ABDD0 size:0xC28 mapped:0x806EAE64
void fn_3_ABDD0(void) {
    return;
}