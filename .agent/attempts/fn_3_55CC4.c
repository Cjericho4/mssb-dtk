/* fn_3_55CC4 NONMATCHING (rep_AC8.c): 22 register lines, re-checked 2026-12-05 (fable-2). Compiles against the
 * current headers (Fielder.unk_0x1C6 and FieldingLogic.unk_0xF4 are now carved).
 * Target: in the tracked-runner block the g_FieldingLogic base is a fresh temp in r4 and the `* 0x154` product
 * is in r5; here r5 / r4 (the base keeps the register it had in the first half). The target re-materialises
 * the base a third time (r3) for the unkCC test.
 * Tried: FieldingLogic* local (4 declaration places, 36 lines), s32 trackedIdx, assignment inside the
 * condition, no trackedIdx local, the tracked block and the pick block as static inlines (22 to 28 lines).
 */
void fn_3_55CC4(s32 fielderIdx) {
    Fielder* f = &g_Fielders[fielderIdx];
    u8 currentBase;
    u8 nextBase;
    InMemRunnerType* runner;
    s16 runnerIdx;
    s16 trackedIdx;
    f32 progress;

    if (f->unk1E8 == 2 && g_Ball.fielderWBallIndex != fielderIdx) {
        f->unk1E8 = 0;
    }

    if (f->unk50 <= 0.0f) {
        f->unk19A = -1;
        f->unk1A0 = 0;
    } else {
        f->unk19A = radToShortAngle(f->unk64);
        if (f->unk1A0 < 0x7FFE) {
            f->unk1A0 = f->unk1A0 + 1;
        } else {
            f->unk1A0 = 0x7FFF;
        }
    }

    runnerIdx = g_FieldingLogic.unkDE;
    if (runnerIdx >= 0 && f->unk_0x1C6 == 0 &&
        g_Runners[runnerIdx].runnerOnFieldOrOutOrScored != 1) {
        g_FieldingLogic.unkDE = -1;
    }

    if (g_Ball.ballState == 1 || g_Ball.ballState == 2) {
        if (g_FieldingLogic.unkDC >= 0 && g_FieldingLogic.unkCC == 9) {
            runnerIdx = g_FieldingLogic.unkDE;
            if (runnerIdx >= 0) {
                progress = g_Runners[runnerIdx].percentTowardsNextBase;
                if (progress >= 0.3f && progress <= 0.65f) {
                    g_FieldingLogic.unk_0xF4 = runnerIdx;
                }
            }
        }

        trackedIdx = g_FieldingLogic.unk_0xF4;
        if (trackedIdx >= 0) {
            runner = &g_Runners[trackedIdx];
            if (runner->runnerOnFieldOrOutOrScored != 1 ||
                runner->baseStandingOn >= 0) {
                g_FieldingLogic.unk_0xF4 = -1;
                return;
            }

            currentBase = runner->currentBase;
            nextBase = runner->nextBase;
            if (g_FieldingLogic.unkC4 != -1 &&
                g_FieldingLogic.unkC4 != currentBase &&
                g_FieldingLogic.unkC4 != nextBase) {
                g_FieldingLogic.unk_0xF4 = -1;
            }

            if (g_FieldingLogic.unkCC != -1 &&
                g_FieldingLogic.unkCC != 9 &&
                g_FieldingLogic.unkCC != currentBase &&
                g_FieldingLogic.unkCC != nextBase) {
                g_FieldingLogic.unk_0xF4 = -1;
            }
        }
    }
}
