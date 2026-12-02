#include "game/rep_E08.h"
#include "UnknownHeaders.h"
#include "header_rep_data.h"
#include "game/rep_1CB8.h"
#include "game/m_sound.h"
#include "stl/math.h"
#include "game/rep_1838.h"

void QueueCharacterAnimation(int character, int animation, u8 arg2, u8 arg3, s16 arg4, u8 flip, int arg6);

static inline void repE08_resetEntry(HugeAnimEntry68* entry, s32 val, s16 arg) {
    entry->unk38 = val;
    entry->unk42 = arg;
    (entry + 1)->unk0 = 0.0f;
    entry->unk8C = 1;
    entry->unk8D = (val != 0);
    entry->unk8E = (val != 0);
    (entry + 1)->unk4 = 0.0f;
}

// .text:0x00060768 size:0x9C mapped:0x8069F7FC
void fn_3_60768(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        repE08_resetEntry(&g_hugeAnimStruct.ctrlOrBonePtr[i], 0, 0);
    }
}

// .text:0x00060804 size:0x294 mapped:0x8069F898
void fn_8001B4D8(s32 slot, s32 apply);

void fn_3_60804(s32 index, s32 enabled) {
    AnimationStruct_31EAC* state = &g_UnkAnimation_31EAC[index];
    Fielder* fielder = &g_Fielders[index];
    AnimationStruct* anim;
    VecXYZ world;
    f32 dz, dx;

    if (g_d_GameSettings.minigamesEnabled) {
        if (index == 0) {
            index = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            index = g_Minigame.players.fielderRosterIDs[index - 2];
        }
    }
    anim = g_hugeAnimStruct.AnimationStructPtrs[index];
    if (anim == NULL) {
        return;
    }
    if (enabled == 0) {
        if (state->tracksBone == 1) {
            state->tracksBone = 0;
            getAnimRelatedCoordinates(index, 4, &state->bonePosition);
            fielder->unk30 = state->bonePosition.x - fielder->pos[0];
            fielder->unk34 = state->bonePosition.z - fielder->pos[2];
            dx = fielder->unk30;
            dz = fielder->unk34;
            dx *= dx;
            dz *= dz;
            fielder->unk50 = dolsqrtf2(dx + dz);
            fielder->pos[0] = state->bonePosition.x;
            fielder->pos[2] = state->bonePosition.z;
            state->hasBonePosition = 1;
        }
    } else if (state->tracksBone == 0) {
        fn_8001B4D8(index, enabled);
        if (state->hasBonePosition == 1) {
            state->position[0] = state->bonePosition.x;
            state->position[2] = state->bonePosition.z;
        } else {
            state->position[0] = anim->unk34.x;
            state->position[2] = anim->unk34.z;
        }
        state->tracksBone = 1;
    } else {
        getAnimRelatedCoordinates(index, 4, &world);
        state->position[0] = anim->unk34.x = world.x;
        state->position[2] = anim->unk34.z = world.z;
    }
}

// .text:0x00060A98 size:0x2E8 mapped:0x8069FB2C
extern s16 lbl_3_data_7F10[NUM_CHOOSABLE_CHARACTERS];
extern f32 lbl_3_data_476C[5];
void fn_8001B5EC(s32 slot, s32 rootOnly);

void fn_3_60A98(s32 index, AnimationStruct* current) {
    AnimationStruct_31EAC* anim = &g_UnkAnimation_31EAC[index];
    Fielder* fielder = &g_Fielders[index];
    s32 slot = index;
    s32 animID = current->animID;
    f32 x, z, distance, deltaX, deltaZ, scale;

    if (current == NULL) {
        return;
    }
    if (fielder->unkA8[0] < 60.0f && !fn_3_B7E10(fielder->pos[0], fielder->pos[2])) {
        return;
    }
    deltaX = fielder->pos[0] - anim->position[0];
    deltaZ = fielder->pos[2] - anim->position[2];
    distance = dolsqrtf2(deltaX * deltaX + deltaZ * deltaZ);
    if (distance <= 0.0f) {
        return;
    }
    x = deltaX / distance;
    z = deltaZ / distance;
    if (animID == 0x1A || animID == 0x1B) {
        scale = 0.01f * (lbl_3_data_7F10[fielder->unk_0x17A] + 30) * charSizeMultipliers[fielder->unk_0x17A][0];
        x *= scale;
        z *= scale;
    } else {
        scale = lbl_3_data_476C[fielder->unk1C9];
        x *= scale;
        z *= scale;
    }
    x += fielder->pos[0];
    z += fielder->pos[2];
    if (fn_3_B7CDC(x, z)) {
        fn_3_60804(index, 0);
        if (g_d_GameSettings.minigamesEnabled) {
            if (index == 0) {
                slot = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.minigamePlayerSelectedOrder];
            } else {
                slot = g_Minigame.players.fielderRosterIDs[index - 2];
            }
        }
        fn_8001B5EC(slot, 0);
        fielder->pos[0] = fielder->unkD4;
        fielder->pos[2] = fielder->unkD8;
        fielder->_pad1FB = 0;
    }
}

// .text:0x00060D80 size:0x110 mapped:0x8069FE14
BOOL fn_3_60D80(s32 index) {
    AnimationStruct_31EAC* anim = &g_UnkAnimation_31EAC[index];
    s32 charIdx = g_Minigame.players.fielderRosterIDs[index - 2];
    s16 animID = g_hugeAnimStruct.AnimationStructPtrs[charIdx]->animID;
    s16 timer = g_Minigame._1B34[charIdx];

    if (timer < 0) {
        if (animID == 0x1D || animID == 0x1F) {
            AnimateCharacter(charIdx, 0, 1, 3, 0, 0, anim->unk40, -1);
        }
        return FALSE;
    }
    if (timer == 0) {
        if ((s32)g_Minigame._1C92[charIdx] == 3) {
            AnimateCharacter(charIdx, 0x1F, 0, 3, 0, 0, anim->unk40, -1);
        } else {
            AnimateCharacter(charIdx, 0x1D, 0, 3, 0, 0, anim->unk40, -1);
        }
    }
    return TRUE;
}

// .text:0x00060E90 size:0x2B8 mapped:0x8069FF24
extern u8 lbl_3_data_7E34[NUM_CHOOSABLE_CHARACTERS][4];

BOOL fn_3_60E90(s32 index) {
    s32 slot = index;
    AnimationStruct_31EAC* state = &g_UnkAnimation_31EAC[index];
    AnimationStruct* anim;
    Fielder* fielder = &g_Fielders[index];
    s32 clip;

    if (g_d_GameSettings.minigamesEnabled) {
        if (index == 0) {
            slot = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            slot = g_Minigame.players.fielderRosterIDs[index - 2];
        }
    }
    anim = g_hugeAnimStruct.AnimationStructPtrs[slot];
    clip = anim->animID;
    if (state->unk51 != 9 && g_Ball.fielderWBallIndex != index) {
        state->bodyCheckActive = 0;
        return FALSE;
    }
    if (state->unk51 == 9) {
        return TRUE;
    }
    if (state->bodyCheckActive != 0 && g_UnkThrowing_31ACC.unk10 == 0) {
        if (state->unk51 == 8 && fielder->unk212 == 3) {
            if (clip != 0x24) {
                fn_3_90220(fielder->unk_0x17A, 10);
            }
            state->unk51 = 9;
            AnimateCharacter(slot, 0x24, 0, 1, 0, 0, state->unk40, 0);
            QueueCharacterAnimation(slot, 0x25, 0, 1, 0, state->unk40, 0);
            fn_3_60804(index, 0);
            return TRUE;
        }
        if (anim->unk68 <= 0) {
            state->bodyCheckActive = 0;
            state->unk51 = 0;
            fn_3_60804(index, 0);
            return FALSE;
        }
        return TRUE;
    }
    if (state->unk51 != 0 && state->unk51 != 4) {
        if (state->unk51 == 8) {
            if (lbl_3_data_7E34[anim->unk252][1] - g_FieldingLogic.bodyCheckStageCountdown < 0) {
                goto inactive;
            }
            AnimateCharacter(slot, 0x23, 0, 1, 1, lbl_3_data_7E34[anim->unk252][0], state->unk40, -1);
            state->bodyCheckActive = 1;
        } else {
            AnimateCharacter(slot, 0x21, 0, 1, 0, lbl_3_data_7E34[anim->unk252][0], state->unk40, -1);
            state->bodyCheckActive = 1;
        }
        fn_3_60804(index, 0);
        return TRUE;
    }
inactive:
    state->bodyCheckActive = 0;
    return FALSE;
}

// .text:0x00061148 size:0xE0 mapped:0x806A01DC
BOOL fn_3_61148(s32 index) {
    AnimationStruct_31EAC* anim = &g_UnkAnimation_31EAC[index];
    s32 animIdx = index;
    AnimationStruct* animStruct;

    if (g_d_GameSettings.minigamesEnabled) {
        if (index == 0) {
            animIdx = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            animIdx = g_Minigame.players.fielderRosterIDs[index - 2];
        }
    }
    animStruct = g_hugeAnimStruct.AnimationStructPtrs[animIdx];
    if (animStruct == NULL) {
        return FALSE;
    }
    if (anim->unk43 != 0) {
        if (animStruct->unk68 <= 0) {
            anim->unk43 = 0;
            fn_3_60804(index, 0);
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

// .text:0x00061228 size:0x31C mapped:0x806A02BC
void fn_3_61228(void) {
    return;
}

// .text:0x00061544 size:0x620 mapped:0x806A05D8
void fn_3_61544(void) {
    return;
}

// .text:0x00061B64 size:0xDA0 mapped:0x806A0BF8
void fn_3_61B64(void) {
    return;
}

// .text:0x00062904 size:0x24C mapped:0x806A1998
static inline void repE08_checkFielder(s32 i) {
    if (g_Fielders[i].unk211 != 0 && g_UnkAnimation_31EAC[i].unk51 != 8 && g_UnkAnimation_31EAC[i].unk51 != 9) {
        g_UnkAnimation_31EAC[i].unk51 = 8;
    }
}

void fn_3_62904(void) {
    s32 i;
    s16 idx;
    s16 runner;
    AnimationStruct_31EAC* anim;
    Fielder* fielder;
    u8 type;
    s32 ang;
    s32 cur;

    if (g_d_GameSettings.minigamesEnabled != 0) {
        return;
    }
    for (i = 0; i < 9; i++) {
        if (g_Fielders[i].unk211 != 0) {
            repE08_checkFielder(i);
            break;
        }
    }
    idx = g_Ball.fielderWBallIndex;
    if (idx < 0 || g_FieldingLogic.unk111 == 0) {
        return;
    }
    fielder = &g_Fielders[idx];
    anim = &g_UnkAnimation_31EAC[idx];
    if (g_FieldingLogic.unk135 != 0) {
        fielder->unk1AA = 0;
    }
    g_UnkThrowing_31ACC.unk10 = g_FieldingLogic.unk135;
    if (g_FieldingLogic.unk111 == 1) {
        type = 1;
        if (g_FieldingLogic.unkE8 >= 0) {
            s16 diff;
            ang = fn_3_9FB8C(g_FieldingLogic.unk90 - fielder->pos[0], g_FieldingLogic.unk98 - fielder->pos[2]);
            cur = radToShortAngle(fielder->unk48);
            diff = fn_3_9FCA4((s16)ang, (s16)cur);
            if (diff < -0x280) {
                type = 2;
            } else if (diff > 0x280) {
                type = 3;
            }
        }
        anim->unk51 = type;
    } else if (g_FieldingLogic.unk111 == 2) {
        anim->unk51 = 4;
    } else if (g_FieldingLogic.unk111 == 5) {
        type = 5;
        runner = g_FieldingLogic.unkE8;
        if (runner >= 0) {
            InMemRunnerType* r = &g_Runners[runner];
            s16 diff;
            ang = fn_3_9FB8C(r->position.x - fielder->pos[0], r->position.z - fielder->pos[2]);
            cur = radToShortAngle(fielder->unk48);
            diff = fn_3_9FCA4((s16)ang, (s16)cur);
            if (diff < -0x1C0) {
                type = 7;
            } else if (diff > 0x1C0) {
                type = 6;
            }
        }
        anim->unk51 = type;
    }
}

// .text:0x00062B50 size:0x158 mapped:0x806A1BE4
void fn_3_62B50(void) {
    s16 fielder = g_Ball.fielderWBallIndex;

    if (fielder < 0) {
        g_UnkThrowing_31ACC.throwType = 0;
        return;
    }
    if (g_FieldingLogic.unkC4 < 0) {
        g_UnkThrowing_31ACC.throwType = 0;
        return;
    }
    if (g_UnkThrowing_31ACC.throwType != 0) {
        return;
    }
    g_FieldingLogic.unk10A = 0;
    g_UnkThrowing_31ACC.throwDest.x = g_Ball.throwDestination.x;
    g_UnkThrowing_31ACC.throwDest.y = g_Ball.throwDestination.y;
    g_UnkThrowing_31ACC.throwDest.z = g_Ball.throwDestination.z;
    if (g_FieldingLogic._107 == 1 && fielder == 0 && (g_FieldingLogic.unkC4 == 1 || g_FieldingLogic.unkC4 == 2 || g_FieldingLogic.unkC4 == 3) &&
        g_Pitcher.pickOffLoc != 4 && g_Pitcher.pickOffLoc != -1) {
        g_UnkThrowing_31ACC.throwType = 7;
    } else if (g_FieldingLogic.unk106 == 8) {
        g_UnkThrowing_31ACC.throwType = 3;
    } else if (g_FieldingLogic.unk106 == 9) {
        g_UnkThrowing_31ACC.throwType = 4;
    } else if (g_FieldingLogic.unk106 == 10) {
        if (fielder == 3) {
            g_UnkThrowing_31ACC.throwType = 5;
        } else {
            g_UnkThrowing_31ACC.throwType = 6;
        }
    } else if (g_FieldingLogic.unk109 != 0) {
        g_UnkThrowing_31ACC.throwType = 2;
    } else {
        g_UnkThrowing_31ACC.throwType = 1;
    }
}

// .text:0x00062CA8 size:0x9C mapped:0x806A1D3C
void fn_3_62CA8(s32 index) {
    AnimationStruct_31EAC* anim = &g_UnkAnimation_31EAC[index];
    Fielder* fielder = &g_Fielders[index];
    AnimationStruct* animStruct = g_hugeAnimStruct.AnimationStructPtrs[index];
    u8 type;

    if (anim->unk4C == 0) {
        type = fielder->unk252;
        anim->unk4C = type;
        anim->unk4A = fielder->unk24C;
        if (fielder->unk252 == 1 || fielder->unk252 == 2) {
            anim->unk4E = fielder->unk253;
        }
        if (anim->unk4C != 0) {
            anim->unk4D = anim->unk4C;
        }
    }
    if (animStruct != NULL && animStruct->animID == 0x24) {
        anim->unk4C = 0;
        anim->unk4F = 0;
    }
}

// .text:0x00062D44 size:0xC0 mapped:0x806A1DD8
void fn_3_62D44(s32 index) {
    Fielder* fielder = &g_Fielders[index];
    AnimationStruct_31EAC* anim = &g_UnkAnimation_31EAC[index];

    anim->unk41 = 0;
    if (fielder->unk1E5 == 2) {
        anim->unk41 = 1;
    } else if (fielder->unk1E5 == 3) {
        anim->unk41 = 2;
    }
    if (fielder->unk256 != 0 && g_Ball.AtBat_ContactResult == 0 && fielder->unk248 < fielder->unkE8 &&
        g_Ball.framesUntilBallHitsGround < 120 && g_Ball.maxYOfHit > 5.0f && g_FieldingLogic.unk144 != 0) {
        anim->unk45 = 1;
    }
}

// .text:0x00062E04 size:0x24 mapped:0x806A1E98
void fn_3_62E04(s32 index) {
    // This specific order matches the load/store pattern in the assembly
    g_UnkAnimation_31EAC[index].unk3A = g_UnkAnimation_31EAC[index].unk38;
    g_UnkAnimation_31EAC[index].unk38 = 0;
}

// .text:0x00062E28 size:0x48 mapped:0x806A1EBC

void fn_3_62E28(void) {
    AnimateCharacter(1, 0x3D, 1, 1, 1, 0, g_Fielders[1].unk1C7, 0);
}

// .text:0x00062E70 size:0x33C mapped:0x806A1F04
void fn_3_62E70(void) {
    return;
}

// .text:0x000631AC size:0x6C8 mapped:0x806A2240
void fn_3_631AC(s32 runnerIdx) {
    return;
}

typedef struct {
    s16 turnAroundFrames;
    s16 _2;
    s16 _4;
} RunnerTimingEntry;
extern RunnerTimingEntry lbl_3_data_7870[];

typedef struct {
    f32 groundVelocity; // 0x00
    u8 _pad04[0x0C];
    s16 unk10;
    u8 _pad12[4];
    s16 unk16;
    u8 unk18, unk19, _pad1A;
    u8 state;           // 0x1B
    u8 prevState;       // 0x1C
    u8 directionCode;   // 0x1D
    u8 _pad1E[0x2];
} RunnerTrackEntry; // size: 0x20

extern RunnerTrackEntry lbl_3_common_bss_321A0[4];

// .text:0x00063874 size:0x1C4 mapped:0x806A2908
void fn_3_63874(s32 runnerIdx) {
    InMemRunnerType* runner = &g_Runners[runnerIdx];
    RunnerTrackEntry* track = &lbl_3_common_bss_321A0[runnerIdx];
    u8 value;

    if (g_GameLogic.secondaryGameMode == 6 && g_Minigame._1B15[runnerIdx] == 1) {
        track->state = 0x11;
        return;
    }
    if (runner->batterStayInBattersBoxReason != 0) {
        track->state = 1;
        return;
    }
    if (runner->actionCode != 0) {
        track->state = 8;
        return;
    }
    value = runner->overRun1BStage;
    if (value >= 2) {
        if (value == 2) {
            track->state = 9;
        } else {
            track->state = 0xA;
        }
        return;
    }
    value = runner->overrunBaseStage;
    if (value >= 2) {
        if (value == 2) {
            track->state = 0xB;
        } else {
            track->state = 0xC;
        }
        return;
    }
    value = runner->runningToDugoutInd;
    if (value == 1) {
        track->state = 0xD;
        return;
    }
    if (value != 0) {
        track->state = 0xE;
        return;
    }
    value = runner->leadOffStatus;
    if (value == 1) {
        track->state = 0xF;
        return;
    }
    if (value == 2) {
        track->state = 0x10;
        return;
    }
    if (runner->turnaroundCode != 0) {
        track->state = 5;
        return;
    }
    value = runner->runningDirectionCode;
    if (value == 1 || value == 3) {
        if (runner->turningAroundInd != 0 && runner->framesSinceLastDirectionChange < lbl_3_data_7870[runner->charID].turnAroundFrames) {
            track->state = 7;
        } else {
            track->state = 2;
        }
        return;
    }
    if (runner->baseStandingOn >= 0) {
        track->state = 3;
        return;
    }
    track->state = 4;
}

// .text:0x00063A38 size:0xC0 mapped:0x806A2ACC
void fn_3_63A38(void) {
    s32 i;
    InMemRunnerType* runner;
    RunnerTrackEntry* entry;

    for (i = 0; i < 4; i++) {
        runner = &g_Runners[i];
        entry = &lbl_3_common_bss_321A0[i];
        entry->prevState = entry->state;
        if (g_d_GameSettings.minigamesEnabled && g_Minigame._18FC[i] < 0) {
            continue;
        }
        if (runner->runnerOnFieldOrOutOrScored == 0) {
            entry->state = 0;
        } else {
            entry->state = 3;
            entry->groundVelocity = runner->groundVelocity[0];
            entry->directionCode = runner->runningDirectionCode;
            fn_3_63874(i);
            fn_3_631AC(i);
        }
    }
}

/* The two dispatchers inline this loop. Wrapping fn_3_63A38 changes its register allocation. */
static inline void updateRunnerTracks(void) {
    s32 i;
    InMemRunnerType* runner;
    RunnerTrackEntry* entry;

    for (i = 0; i < 4; i++) {
        runner = &g_Runners[i];
        entry = &lbl_3_common_bss_321A0[i];
        entry->prevState = entry->state;
        if (g_d_GameSettings.minigamesEnabled && g_Minigame._18FC[i] < 0) {
            continue;
        }
        if (runner->runnerOnFieldOrOutOrScored == 0) {
            entry->state = 0;
        } else {
            entry->state = 3;
            entry->groundVelocity = runner->groundVelocity[0];
            entry->directionCode = runner->runningDirectionCode;
            fn_3_63874(i);
            fn_3_631AC(i);
        }
    }
}

// .text:0x00063AF8 size:0x10E4 mapped:0x806A2B8C
void fn_3_63AF8(void) {
    return;
}

// .text:0x00064BDC size:0xC08 mapped:0x806A3C70
void fn_3_64BDC(void) {
    return;
}

// .text:0x000657E4 size:0x7FC mapped:0x806A4878
void fn_3_657E4(void) {
    return;
}

// .text:0x00065FE0 size:0x160 mapped:0x806A5074
void fn_3_65FE0(void) {
    AnimationStruct* anim;

    s32 flip;
    s32 chr;
    s32 i;

    for (i = 0; i < 4; i++) {
        chr = i;
        anim = g_hugeAnimStruct.AnimationStructPtrs[i];
        flip = 0;
        if (g_d_GameSettings.GameModeSelected == 2) {
            chr = 9;
            anim = g_hugeAnimStruct.AnimationStructPtrs[9];
        }
        if (anim == NULL) {
            continue;
        }

        if (g_Minigame.teamEntries[i]._4 == 0 || g_Minigame.teamEntries[i]._4 == 2) {
            flip = 1;
        }
        if (g_Minigame.teamEntries[i].fieldB < 0) {
            AnimateCharacter(chr, 0x69, 1, 1, 1, 0, flip, 0);
        } else if ((s8)g_Minigame.teamEntries[i]._1 != 0) {
            if (anim->animID == 0x69) {
                AnimateCharacter(chr, 0x6A, 0, 1, 1, 0, flip, 0);
                QueueCharacterAnimation(chr, 0x6B, 1, 1, 0, flip, -1);
            }
        } else {
            AnimateCharacter(chr, 0x69, 1, 1, 1, 0, flip, 0);
        }
        if (g_d_GameSettings.GameModeSelected == 2) {
            break;
        }
    }
}

/* The standalone fn_3_65FE0 and the inlined copies allocate the slot and counter differently. */
static inline void updateMinigameActors(void) {
    AnimationStruct* anim;

    s32 flip;
    s32 i;
    s32 chr;

    for (i = 0; i < 4; i++) {
        chr = i;
        anim = g_hugeAnimStruct.AnimationStructPtrs[i];
        flip = 0;
        if (g_d_GameSettings.GameModeSelected == 2) {
            chr = 9;
            anim = g_hugeAnimStruct.AnimationStructPtrs[9];
        }
        if (anim == NULL) {
            continue;
        }

        if (g_Minigame.teamEntries[i]._4 == 0 || g_Minigame.teamEntries[i]._4 == 2) {
            flip = 1;
        }
        if (g_Minigame.teamEntries[i].fieldB < 0) {
            AnimateCharacter(chr, 0x69, 1, 1, 1, 0, flip, 0);
        } else if ((s8)g_Minigame.teamEntries[i]._1 != 0) {
            if (anim->animID == 0x69) {
                AnimateCharacter(chr, 0x6A, 0, 1, 1, 0, flip, 0);
                QueueCharacterAnimation(chr, 0x6B, 1, 1, 0, flip, -1);
            }
        } else {
            AnimateCharacter(chr, 0x69, 1, 1, 1, 0, flip, 0);
        }
        if (g_d_GameSettings.GameModeSelected == 2) {
            break;
        }
    }
}

// .text:0x00066140 size:0x3BC mapped:0x806A51D4
extern u8 lbl_803CBC3C;

void fn_3_66140(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_UnkAnimation_31EAC[i].hasBonePosition = 0;
    }
    if (g_Minigame._19A9 || g_GameLogic.gameStatus == 0x22 ||
        g_GameLogic.gameStatus == 0x26 || g_GameLogic.gameStatus == 0x27) {
        fn_3_657E4();
        return;
    }
    if (g_GameLogic.gameStatus >= 0x1B && g_GameLogic.gameStatus <= 0x29) {
        updateMinigameActors();
        return;
    }
    if (((u8)(g_GameLogic.gameStatus - 3) <= 4 ||
         g_GameLogic.secondaryGameMode == 10 || g_GameLogic.secondaryGameMode == 18 ||
         g_GameLogic.secondaryGameMode == 15) &&
        (g_Minigame.GameMode_MiniGame != 2 || g_GameLogic.gameStatus != 7)) {
        for (i = 0; i < 4; i++) {
            AnimateCharacter(i, 2, 1, 1, 0, 0, 0, 0);
        }
        return;
    }
    if (lbl_803CBC3C == 0) {
        if (lbl_3_common_bss_32234.unk1) {
            fn_3_6714C(0);
            lbl_3_common_bss_32234.unk1 = 0;
            return;
        }
        if (g_GameLogic.minigameLastTurnSuccessInd && g_Ball.totalFramesAtPlay == 0) {
            if (g_Minigame.GameMode_MiniGame == 2 && g_Minigame.soloMinigameDifficulty == 3) {
                lbl_3_common_bss_32234.unk0 = 0;
            } else {
                fn_3_6714C(0);
                return;
            }
        } else {
            lbl_3_common_bss_32234.unk0 = 0;
        }
        fn_3_64BDC();
        fn_3_63AF8();
        fn_3_62E70();
        updateRunnerTracks();
    }
}

// .text:0x000664FC size:0x3C0 mapped:0x806A5590
#include "game/gap_219CC.h"
#include "game/rep_A00.h"

void fn_3_664FC(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        g_UnkAnimation_31EAC[i].hasBonePosition = 0;
    }
    if (g_GameLogic.gameStatus == 11 || (u8)(g_GameLogic.gameStatus - 3) <= 2 ||
        g_GameLogic.secondaryGameMode == 10 || g_GameLogic.secondaryGameMode == 18 ||
        (g_d_GameSettings.GameModeSelected == 2 && g_Practice.tutorialState == 0)) {
        if (g_d_GameSettings.GameModeSelected == 2 && g_GameLogic.secondaryGameMode == 10 &&
            g_Practice.practiceType_1 == 6) {
            updateMinigameActors();
        } else {
            for (i = 0; i < 13; i++) {
                AnimateCharacter(i, 2, 1, 1, 0, 0, 0, 0);
            }
        }
        return;
    }
    if (g_GameLogic.gameStatus == 14) {
        if (g_GameLogic._125 > 2) {
            fn_3_657E4();
        }
        return;
    }
    if (lbl_3_common_bss_1323C->unk25C) {
        spinWait();
        return;
    }
    if (lbl_3_common_bss_32234.unk1) {
        fn_3_6714C(0);
        lbl_3_common_bss_32234.unk1 = 0;
        return;
    }
    if (g_GameLogic.minigameLastTurnSuccessInd && g_Ball.totalFramesAtPlay == 0) {
        fn_3_6714C(0);
        return;
    }
    lbl_3_common_bss_32234.unk0 = 0;
    fn_3_64BDC();
    fn_3_63AF8();
    fn_3_62E70();
    updateRunnerTracks();
}

// .text:0x000668BC size:0x874 mapped:0x806A5950
void fn_3_668BC(void) {
    return;
}

// .text:0x00067130 size:0x1C mapped:0x806A61C4
void fn_3_67130(void) {
    lbl_3_common_bss_32220.field_0x08 = 0;
    lbl_3_common_bss_32220.field_0x0B = 0;
    lbl_3_common_bss_32220.field_0x04 = 0;
}

// .text:0x0006714C size:0x394 mapped:0x806A61E0
void fn_8001C528(void);

/* g_UnkThrowing_31ACC begins with four per-actor throw records. */
typedef struct {
    u8 _pad00[0xE];
    u8 type;
    u8 _pad0F[5];
} ThrowAnimationTrack;

extern f32 lbl_3_rodata_E58;
void fn_3_6714C(s32 skipBatterAndPitcher) {
    s32 i, slot;

    fn_8001C528();
    lbl_3_common_bss_32230.state = 0;
    lbl_3_common_bss_32220.field_0x06 = 0;
    lbl_3_common_bss_32220.field_0x09 = 0;
    lbl_3_common_bss_32220.field_0x00 = 0;
    lbl_3_common_bss_32220.field_0x0a = 0;
    lbl_3_common_bss_32220.field_0x0D = 0;
    for (i = 0; i < 4; i++) {
        ((ThrowAnimationTrack*)&g_UnkThrowing_31ACC)[i].type = 0;
    }
    for (i = 0; i < 9; i++) {
        AnimationStruct_31EAC* state = &g_UnkAnimation_31EAC[i];
        AnimationStruct* anim;
        slot = i;
        if (g_d_GameSettings.minigamesEnabled) {
            for (slot = 0; slot < 4; slot++) {
                if (g_Minigame.minigameFielderIndex[slot] == i) {
                    break;
                }
            }
            if (slot >= 4) {
                continue;
            }
        }
        anim = g_hugeAnimStruct.AnimationStructPtrs[slot];
        state->unk38 = 0;
        state->unk3A = 0;
        state->tracksBone = 0;
        state->unk43 = 0;
        state->bodyCheckActive = 0;
        state->_pad46[0] = 0;
        state->_pad46[1] = 0;
        state->unk4C = 0;
        state->unk4F = 0;
        state->_pad50 = 0;
        state->unk51 = 0;
        state->unk00 = lbl_3_rodata_E58;
        /* Retail repeats the null check before testing the actor pointer at +0x30. */
        if (anim != NULL && (anim == NULL || anim->_unknown30 == NULL)) {
            fn_3_60804(i, 0);
        }
    }
    if (!g_hugeAnimStruct.field272_0x307d) {
        for (i = 0; i < 4; i++) {
            if (!g_d_GameSettings.minigamesEnabled || (i == 0 && g_Minigame.rosterID >= 0) ||
                g_Minigame._18FC[i] >= 0) {
                lbl_3_common_bss_321A0[i].unk10 = -1;
                lbl_3_common_bss_321A0[i].unk18 = 0;
                lbl_3_common_bss_321A0[i].unk19 = 0;
                lbl_3_common_bss_321A0[i].unk16 = 0;
            }
        }
    }
    lbl_3_common_bss_32220.field_0x08 = 0;
    lbl_3_common_bss_32220.field_0x0B = 0;
    lbl_3_common_bss_32220.field_0x04 = 0;
    if (skipBatterAndPitcher == 0) {
        lbl_3_common_bss_32234.unk0 = 1;
        fn_3_64BDC();
        fn_3_63AF8();
    }
    if (g_d_GameSettings.minigamesEnabled) {
        fn_3_62E70();
        return;
    }
    fn_3_62E70();
    updateRunnerTracks();
}
