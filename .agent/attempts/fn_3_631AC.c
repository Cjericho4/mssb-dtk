/* Insert after RunnerTrackEntry and RunnerTimingEntry declarations. */
#include "game/m_sound.h"
extern u8 lbl_800E8558[][6];
extern u8 lbl_3_data_7760[][5];

void fn_3_631AC(s32 runnerIdx) {
    s32 slot = runnerIdx + 9;
    InMemRunnerType* runner = &g_Runners[runnerIdx];
    RunnerTrackEntry* track = &lbl_3_common_bss_321A0[runnerIdx];
    AnimationStruct* anim = g_hugeAnimStruct.AnimationStructPtrs[slot];
    s32 currentAnim;
    BOOL specialRun;
    u8 identity;

    if (g_d_GameSettings.minigamesEnabled) {
        slot = g_Minigame._18FC[runnerIdx];
        anim = g_hugeAnimStruct.AnimationStructPtrs[slot];
    }
    if (anim != NULL) {
        currentAnim = anim->animID;
    }
    switch (track->state) {
    case 0:
        return;
    case 2:
        specialRun = FALSE;
        identity = lbl_800E8558[runner->charID][2];
        if (identity == 0xE || identity == 0x14 || identity == 0x1A || identity == 0x1E) {
            specialRun = TRUE;
        }
        if (runner->runningDirectionCode == 1 && runner->framesToNextBase < 10 &&
            g_GameLogic.secondaryGameMode != 6 && specialRun) {
            AnimateCharacter(slot, 0x2E, 0, 1, 0, (s16)(lbl_3_data_7870[runner->charID]._4 - 10), 0, -1);
        } else if (currentAnim == 0x31) {
            AnimateCharacter(slot, 0x2D, 1, 2, 0, 0, 0, -1);
        } else {
            AnimateCharacter(slot, 0x2D, 1, 1, 0, 0, 0, -1);
        }
        break;
    case 3:
        if (g_Minigame.GameMode_MiniGame != 0) {
            AnimateCharacter(slot, 0x39, 1, 1, 1, 0, 0, -1);
        } else if (lbl_800E8558[runner->charID][2] == 0xC) {
            AnimateCharacter(slot, 0x39, 1, 1, 1, 0, 0, -1);
        } else {
            AnimateCharacter(slot, 0x38, 1, 1, 1, 0, 0, -1);
        }
        break;
    case 4:
        AnimateCharacter(slot, 0x39, 1, 1, 1, 0, 0, -1);
        break;
    case 5:
        if (runner->runningDirectionCode == 3) {
            AnimateCharacter(slot, 0x30, 0, 1, 0, 20, 1, -1);
        } else {
            AnimateCharacter(slot, 0x30, 0, 1, 0, 20, 0, -1);
        }
        break;
    case 7:
        if (runner->runnerDirectionCode_stored == 3) {
            AnimateCharacter(slot, 0x31, 0, 1, 0, 0, 1, 0);
        } else {
            AnimateCharacter(slot, 0x31, 0, 1, 0, 0, 0, 0);
        }
        break;
    case 8:
        if (runner->actionStage == 1) {
            if (runner->actionFrames_countUp == 1) {
                if (runner->actionCode == 2) {
                    AnimateCharacter(slot, 0x33, 0, 1, 1, (s16)(lbl_3_data_7760[runner->charID][2] - runner->actionFrames_countDown), 1, -1);
                } else if (runner->actionCode == 3) {
                    AnimateCharacter(slot, 0x33, 0, 1, 1, (s16)(lbl_3_data_7760[runner->charID][2] - runner->actionFrames_countDown), 1, -1);
                } else if (runner->actionInForwardDirectionInd && runner->nextBase) {
                    AnimateCharacter(slot, 0x32, 0, 1, 1, (s16)(lbl_3_data_7760[runner->charID][2] - runner->actionFrames_countDown), 1, -1);
                } else {
                    AnimateCharacter(slot, 0x34, 0, 1, 1, (s16)(lbl_3_data_7760[runner->charID][4] - runner->actionFrames_countDown), 0, -1);
                }
                if (g_GameLogic.gameStatus == 2) {
                    playSoundEffect(0x171);
                }
            }
        } else if (runner->actionStage == 2 && runner->actionFrames_countDown == 1) {
            AnimateCharacter(slot, 0x38, 1, 1, 1, 0, 0, 0);
        }
        break;
    case 9:
        AnimateCharacter(slot, 0x2D, 1, 1, 0, 0, 0, -1);
        break;
    case 10:
        AnimateCharacter(slot, 0x2F, 1, 1, 0, 0, 0, -1);
        break;
    case 11:
        AnimateCharacter(slot, 0x30, 1, 1, 0, 0, 0, -1);
        break;
    case 12:
        AnimateCharacter(slot, 0x2F, 1, 1, 0, 0, 0, -1);
        break;
    case 13:
        AnimateCharacter(slot, 0x2D, 1, 1, 0, 0, 0, -1);
        break;
    case 14:
        if (runner->slideHomeFrames_CountDown == 0 && runner->velocity.x != 0.0f) {
            AnimateCharacter(slot, 0x2D, 1, 1, 0, 0, 0, -1);
        }
        break;
    case 15:
        AnimateCharacter(slot, 0x35, 0, 1, 0, (s16)(lbl_3_data_7870[runner->charID]._2 - runner->leadOffTotalFrameCountDown), 0, -1);
        break;
    case 16:
        AnimateCharacter(slot, 0x39, 1, 1, 1, 0, 0, 0);
        break;
    case 17:
        if (currentAnim != 0x24) {
            fn_3_90220(runner->charID, 10);
        }
        AnimateCharacter(slot, 0x24, 0, 1, 1, 0, 0, 20);
        break;
    }
}
