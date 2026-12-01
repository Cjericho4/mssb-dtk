/* Seven register differences in the timing-window comparisons. */
extern s16 lbl_3_data_4B90[4];

void fn_3_86EF8(void) {
    s32 i;
    for (i = 1; i < 4; i++) {
        InMemRunnerType* runner = &g_Runners[i];
        if (runner->runnerOnFieldOrOutOrScored == 0 || runner->stealingStatus == 0) {
            continue;
        }
        if (runner->framesSinceStealInput < 0xfe) {
            runner->framesSinceStealInput++;
        } else {
            runner->framesSinceStealInput = 0xff;
        }
        if (g_Pitcher.pitchTotalTimeCounter > 0 && runner->stealingStatus == 1) {
            if (g_Pitcher.pitchTotalTimeCounter == lbl_3_data_4B90[2]) {
                s32 first = lbl_3_data_4B90[2] - lbl_3_data_4B90[1];
                s32 last = lbl_3_data_4B90[2] - lbl_3_data_4B90[0];
                if (runner->framesSinceStealInput >= first && runner->framesSinceStealInput <= last) {
                    runner->stealingStatus = 3;
                    runner->leadOffStatus = 0;
                    if (runner->rosterID >= 0) {
                        runner->runningDirectionDesired = 1;
                    }
                }
            } else if (g_Pitcher.pitchTotalTimeCounter >= lbl_3_data_4B90[3]) {
                runner->stealingStatus = 2;
                runner->leadOffStatus = 0;
                if (runner->rosterID >= 0) {
                    runner->runningDirectionDesired = 1;
                }
            }
        }
        if (runner->runnerOnFieldOrOutOrScored == 1) {
            if (runner->runningDirectionCode == 1 && runner->furthestBaseForcedToGoToOnWalk == 0) {
                s32 allOccupied = 1;
                s32 base;
                for (base = 1; base < i; base++) {
                    if (g_Runners[base].runnerOnFieldOrOutOrScored == 0) {
                        allOccupied = 0;
                    }
                }
                if (allOccupied) {
                    runner->furthestBaseForcedToGoToOnWalk = i + 1;
                } else {
                    runner->furthestBaseForcedToGoToOnWalk = 1;
                }
            }
            if (runner->furthestBaseForcedToGoToOnWalk != 0) {
                if (runner->framesSinceStealStarted < 0x7ffe) {
                    runner->framesSinceStealStarted++;
                } else {
                    runner->framesSinceStealStarted = 0x7fff;
                }
            }
        }
    }
}
