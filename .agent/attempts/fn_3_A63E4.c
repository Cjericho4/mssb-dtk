/* fn_3_A63E4 NONMATCHING, 44 lines, all float registers (fable-1, 2026-12-05). Place in src/game/rep_18E8.c with
 * the `estimateThrowFrames` inline defined above fn_3_A41E8; header prototype
 * `s32 fn_3_A63E4(s32 runnerIdx, s32 forward, s32* fielderOut, s32* baseOut);`.
 * Remaining diff: the inlined estimate keeps `speed` in f7 (highest volatile register) in the target, f3 here; the
 * sqrt temporaries shift by one. 120 declaration orders inside the estimate, nested nonzero inlines, estimate
 * variants taking the Fielder or the speed as a parameter, and caller statement orders left it unchanged.
 * fn_3_AAC84 has the same residue. */
// Frames by which the play at the runner's base beats him: picks throw-to-coverer, run-it-in or throw-to-base.
s32 fn_3_A63E4(s32 runnerIdx, s32 forward, s32* fielderOut, s32* baseOut) {
    InMemRunnerType* runner = &g_Runners[runnerIdx];
    Fielder* holder = &g_Fielders[g_Ball.fielderWBallIndex];
    s32 runnerFrames;
    s32 throwFrames;
    s32 base;
    s32 coverer;
    s32 runFrames;
    f32 x;
    f32 z;
    f32 dist;
    Fielder* fielder;

    if (forward == 0) {
        runnerFrames = runner->framesToPreviousBase;
        base = runner->currentBase;
    } else {
        runnerFrames = runner->framesToNextBase;
        base = runner->nextBase;
    }
    x = lbl_3_data_4444[base].x;
    z = lbl_3_data_4444[base].z;
    coverer = g_FieldingLogic.unkD0[base];
    throwFrames = holder->unk_0x192 + estimateThrowFrames(x, z);
    dist = g_Ball.ballDistanceFromBase[base];
    if (dist > 60.0f && dist < 70.0f && (base == 0 || base == 3)) {
        throwFrames -= 45;
    }
    runFrames = fn_3_52560(g_Ball.fielderWBallIndex, x, z);
    if (coverer == g_Ball.fielderWBallIndex || coverer == -1 || dist < 3.0f) {
        *fielderOut = -1;
        *baseOut = base;
        return runFrames - runnerFrames;
    }
    fielder = &g_Fielders[coverer];
    if (runFrames < fielder->unk17E + 5) {
        *fielderOut = -1;
        *baseOut = base;
        return runFrames - runnerFrames;
    }
    if (throwFrames < fielder->unk17E) {
        *fielderOut = base + 10;
        *baseOut = -1;
        return fielder->unk17E - runnerFrames;
    }
    *fielderOut = base;
    *baseOut = -1;
    return throwFrames - runnerFrames;
}
