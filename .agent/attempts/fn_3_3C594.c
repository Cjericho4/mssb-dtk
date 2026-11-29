// fable-2, 2026-11-29: logic complete, 303 differing lines, all register allocation / scheduling.
// Target keeps the loop's strength-reduced pointers in r4..r7 and the locals above them (f r8,
// ballHolder r9, base r10, holder r11); this form gives ballHolder r5, base r6, f r7, holder r8
// and the loop pointers in r11, r12, r31, r30. Statement vs declaration initialisers made no
// difference; `s32` holder / ballHolder plus a separate `homeHolder` local (the target compares
// them with plain cmpwi, so they probably are s32) moved ballHolder to r0 and got no closer.
// Untried: the loop as a static inline.
// Lets a fielder take over a base from its current coverer: any of the four bases he is within
// 1 unit of or 2 units nearer to than its holder (the pitcher only 5 units nearer to first or
// third while a slow ball lies close to home on that side), else home when he is within 5 units
// or 3 units nearer. The old holder is released and readied (action 0xC). Returns 1 on a change.
s32 fn_3_3C594(s32 fielderIdx) {
    Fielder* f;
    s16 ballHolder;
    s32 base;
    s16 holder;
    s16 ballAngle;
    f32 ballDist;
    f32 ballSpeed;
    f32 mine;
    f32 theirs;

    f = &g_Fielders[fielderIdx];
    ballHolder = g_Ball.fielderWBallIndex;
    ballDist = g_Ball.ballDistanceFromHome;
    ballSpeed = g_Ball.ballVelocity;
    ballAngle = g_Ball.ballAngleFromHome;
    for (base = 0; base < 4; base++) {
        if (g_FieldingLogic.unk101[base] == 0) {
            holder = g_FieldingLogic.unkD0[base];
            if (ballHolder != holder) {
                mine = f->unkA8[base];
                if (mine < 1.0f) {
                    goto takeBase;
                }
                theirs = g_Fielders[holder].unkA8[base];
                if (mine < theirs - 2.0f) {
                    if (fielderIdx != 0) {
                        goto takeBase;
                    }
                    if (!(ballDist < 18.0f) || !(ballSpeed < 0.15f)) {
                        goto takeBase;
                    }
                    if (base == 1 && ballAngle > 0x200 && ballAngle < 0x400) {
                        if (mine < theirs - 5.0f) {
                            goto takeBase;
                        }
                    } else if (base == 3 && ballAngle > 0x400 && ballAngle < 0x600) {
                        if (mine < theirs - 5.0f) {
                            goto takeBase;
                        }
                    } else {
                        goto takeBase;
                    }
                }
            }
        }
    }
    if (g_FieldingLogic.unk101[4] == 0 && g_FieldingLogic.unkD0[4] != -1) {
        if (f->unkB8 < 5.0f || 3.0f + f->unkB8 < g_Fielders[g_FieldingLogic.unkD0[4]].unkB8) {
            holder = g_FieldingLogic.unkD0[4];
            if (holder >= 0 && ballHolder != holder) {
                releaseFielderBase(holder);
                readyFielderIfValid(holder, 0xC);
                g_Fielders[holder].unk1D5 = 4;
            }
            f->unk18C = 5;
            f->unk1D7 = 2;
            readyFielderIfValid(fielderIdx, 0xE);
            g_FieldingLogic.unkD0[4] = fielderIdx;
            return 1;
        }
    }
    return 0;
takeBase:
    if (g_Ball.fielderBeingThrownTo == holder) {
        g_Ball.fielderBeingThrownTo = fielderIdx;
    }
    if (holder >= 0) {
        releaseFielderBase(holder);
        readyFielderIfValid(holder, 0xC);
        g_Fielders[holder].unk1D5 = 3;
    }
    f->unk18C = base;
    f->unk1D7 = 1;
    readyFielderIfValid(fielderIdx, 1);
    g_FieldingLogic.unkD0[base] = fielderIdx;
    return 1;
}
