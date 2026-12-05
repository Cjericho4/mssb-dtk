/* fn_3_A3CC0 NONMATCHING (fable-1, 2026-12-05). Everything outside the runner loop is within 6 register lines.
 * Needs: `#include "game/gap_5985C.h"` (fn_3_5985C), FieldingLogic.unk_0x11D (carved from _pad11D on the branch),
 * and a `static inline` copy of fn_3_A4158 above this function (fn_3_A4158 itself matches as
 * `void fn_3_A4158(s32 runnerIdx) { aimAtRunner(runnerIdx); }`; verify with dh check).
 *
 * Open 1, the runner loop: the target is a compiler-unrolled 4-copy loop (`li r5, k` per copy, `addi r3, r3, 0x154`,
 * `cmpw r4, r5`) with TWO `li r0, 2; stb r0, 0x11d(r31)` stores per copy and a `b` after the first. The else-if body
 * below only unrolls by 2 (`mtctr` with 2); a single `if (on && ((force && cc == next) || (tag && cc == i)))` unrolls
 * fully but shares one store. Tried: runner pointer, continue forms, goto, ternary, BOOL and void inlines,
 * do-while, hand-unrolled macro/inline copies (those fold `cc == 0` to cmpwi).
 * Open 2, `other` in the first take-over: target `lhax r5; cmpw r5, r28; ...; extsh. r25, r5` (an s16 copy of an
 * already loaded value), here `lhax r26; extsh. r0, r26`. The second take-over wants `lhax r25; cmpwi r25, 0`
 * (no extsh), so probably `s32 other` there. */
static inline void aimAtRunner(s32 runnerIdx) {
    InMemRunnerType* r = &g_Runners[runnerIdx];
    if (r->runningDirectionCode == 2) {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x, r->position.z);
    } else {
        fn_3_52F4C(g_Ball.fielderWBallIndex, r->position.x + 2.0f * (r->velocity.x * r->distanceFromBall),
                   r->position.z + 2.0f * (r->velocity.y * r->distanceFromBall));
    }
}

// Ball holder's per-frame base decision: drops a stale cover claim, claims the throw-target base (unkCC) or the
// chased runner's base (unkCC == 9), flags whether a force/tag play is on there (unk_0x11D) and starts his run.
void fn_3_A3CC0(void) {
    s32 holderIdx = g_Ball.fielderWBallIndex;
    Fielder* holder = &g_Fielders[holderIdx];
    s32 i;

    if (holder->unk1D7 == 1 && g_FieldingLogic.unkCC != holder->unk18C) {
        s32 old = holder->unk18C;
        holder->unk18C = -1;
        g_FieldingLogic.unkD0[old] = -1;
        g_FieldingLogic.unk101[old] = 0;
        holder->unk1D7 = 0;
    }
    g_FieldingLogic.unk_0x11D = 0;
    {
        s16 target = g_FieldingLogic.unkCC;
        if (target >= 0 && target <= 3) {
            if (g_FieldingLogic.unkD0[target] != holderIdx && holder->unkA8[target] < 3.0f) {
                s16 other = g_FieldingLogic.unkD0[target];
                if (other >= 0) {
                    fn_3_5985C(other, 9);
                    g_Fielders[other].unk18C = -1;
                }
                holder->unk18C = g_FieldingLogic.unkCC;
                holder->unk1D7 = 1;
                g_FieldingLogic.unkD0[holder->unk18C] = holderIdx;
            }
            {
                s16 cover = holder->unk18C;
                if (cover >= 0) {
                    if (holder->unk68 < lbl_3_data_4780[holder->unk1C9]) {
                        g_FieldingLogic.unk101[cover] = 1;
                    } else {
                        g_FieldingLogic.unk101[cover] = 0;
                    }
                }
            }
            g_FieldingLogic.unk_0x11D = 1;
            {
                s32 cc = g_FieldingLogic.unkCC;
                for (i = 0; i < 4; i++) {
                    if (g_Runners[i].runnerOnFieldOrOutOrScored == 1) {
                        if (g_Runners[i].forceOutCd == 1 && cc == g_Runners[i].nextBase) {
                            g_FieldingLogic.unk_0x11D = 2;
                        } else if (g_Runners[i].tagUpInd == 2 && cc == i) {
                            g_FieldingLogic.unk_0x11D = 2;
                        }
                    }
                }
            }
        }
    }
    if (g_FieldingLogic.unkCC == 9) {
        s16 base;
        aimAtRunner(g_FieldingLogic.unkDE);
        base = g_Runners[g_FieldingLogic.unkDE].baseStandingOn;
        if (base >= 0) {
            if (holder->unkA8[g_FieldingLogic.unkCC] < 3.0f) {
                s16 other = g_FieldingLogic.unkD0[base];
                if (other >= 0) {
                    fn_3_5985C(other, 9);
                    g_Fielders[other].unk18C = -1;
                }
                holder->unk18C = base;
                holder->unk1D7 = 1;
                g_FieldingLogic.unkD0[holder->unk18C] = holderIdx;
            }
            {
                s16 cover = holder->unk18C;
                if (cover >= 0) {
                    if (holder->unk68 < lbl_3_data_4780[holder->unk1C9]) {
                        g_FieldingLogic.unk101[cover] = 1;
                        g_FieldingLogic.unkCC = -1;
                    } else {
                        g_FieldingLogic.unk101[cover] = 0;
                    }
                }
            }
            g_FieldingLogic.unk_0x11D = 1;
        }
    }
    if (holder->unk50 > 0.01f) {
        holder->unk17E = (s32)(holder->unk68 / holder->unk50);
    }
    fn_3_526DC(g_Ball.fielderWBallIndex);
}
