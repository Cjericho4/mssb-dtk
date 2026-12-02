#include "game/rep_EA0.h"
#include "header_rep_data.h"
#include "game/rep_720.h"
void fn_8001D148(s32 index, f32 x, f32 y, f32 z);

// .text:0x0006750C size:0xAC mapped:0x806A65A0
void fn_3_6750C(Elem6750C* elems) {
    s32 i;

    for (i = 1; i < 12; i++) {
        lbl_3_data_6880[i].ptr = &elems[lbl_3_data_6880[i].index].sub;
        if (lbl_3_data_6880[i].unk8 == 0.0f) {
            lbl_3_data_6880[i].unk8 = 1.0f;
        } else {
            lbl_3_data_6880[i].unk8 = lbl_3_data_6880[i].unk8 / lbl_3_data_6880[i].unk4;
        }
        lbl_3_data_6880[i].unkC = lbl_3_data_6880[i].unkC * 60 / 100;
        if (lbl_3_data_6880[i].unkC < 2) {
            lbl_3_data_6880[i].unkC = 2;
        }
    }
    lbl_3_bss_169C = 0;
}

// .text:0x000675B8 size:0x68 mapped:0x806A664C
void fn_3_675B8(u16 arg0) {
    Bss200Struct *bss200 = &lbl_3_bss_200;
    if (arg0 == 0) {
        lbl_3_common_bss_32724.flagCC = 0;
        bss200->unk14A8 = lbl_3_rodata_F20;
        return;
    }
    bss200->unkC = (s32)arg0;
    bss200->unk14A4 = bss200->unk14A8 / (f32)arg0;
}

// .text:0x00067620 size:0x298 mapped:0x806A66B4
void fn_3_67620(void) {
    return;
}

// .text:0x000678B8 size:0x190 mapped:0x806A694C
void fn_3_678B8(void) {
    return;
}

// .text:0x00067A48 size:0x1EC mapped:0x806A6ADC
void fn_3_67A48(void) {
    return;
}

// .text:0x00067C34 size:0x2BC mapped:0x806A6CC8
void fn_3_67C34(void) {
    return;
}

// .text:0x00067EF0 size:0x700 mapped:0x806A6F84
void fn_3_67EF0(void) {
    return;
}

// .text:0x000685F0 size:0x5C4 mapped:0x806A7684
void fn_3_685F0(void) {
    return;
}

// .text:0x00068BB4 size:0x548 mapped:0x806A7C48
void fn_3_68BB4(void) {
    return;
}

// .text:0x000690FC size:0x70 mapped:0x806A8190
void fn_3_690FC(void) {
    g_hugeAnimStruct.starAnimRelated[0].visible = 0;
    g_hugeAnimStruct.starAnimRelated[1].visible = 0;
    g_hugeAnimStruct.starAnimRelated[2].visible = 0;
    g_hugeAnimStruct.starAnimRelated[3].visible = 0;
    g_hugeAnimStruct.starAnimRelated[5].visible = 0;
    g_hugeAnimStruct.starAnimRelated[6].visible = 0;
    g_hugeAnimStruct.starAnimRelated[7].visible = 0;
    g_hugeAnimStruct.starAnimRelated[8].visible = 0;
    g_hugeAnimStruct.starAnimRelated[9].visible = 0;
    g_hugeAnimStruct.starAnimRelated[10].visible = 0;
    g_hugeAnimStruct.starAnimRelated[12].visible = 0;
    g_hugeAnimStruct.starAnimRelated[13].visible = 0;
}

// .text:0x0006916C size:0x18 mapped:0x806A8200
void fn_3_6916C(void) {
    lbl_3_common_bss_32724.flagCB = 0;
    lbl_3_common_bss_32724.flagCC = 0;
}

// .text:0x00069184 size:0x15C mapped:0x806A8218
extern f32 lbl_3_data_6848[];

void fn_3_69184(void) {
    StadiumObjEntry* entry;

    if (g_Batter.trimmedBat == 1) {
        entry = &g_hugeAnimStruct.starAnimRelated[6];
    } else {
        entry = &g_hugeAnimStruct.starAnimRelated[5];
    }
    entry->visible = 0;
    if (g_d_GameSettings.GameModeSelected == 2) {
        if (g_GameLogic.secondaryGameMode == 10) {
            return;
        }
        if (g_Practice.practiceLevel != 4 && g_Practice.practiceType_2 != 1) {
            return;
        }
    } else if (!g_Batter.easyBatting) {
        return;
    }
    if (g_Stats.unk36 != 0) {
        return;
    }
    if (g_GameLogic.gameStatus != 0 && g_GameLogic.gameStatus != 1) {
        return;
    }
    if (g_GameLogic.sceneID != 1) {
        return;
    }
    entry->visible = 1;
    if (g_Batter.batterHand) {
        entry->pos.x = -g_Batter.batPosition2.x;
        entry->rot.y = 3.1415927f;
    } else {
        entry->pos.x = g_Batter.batPosition2.x;
        entry->rot.y = 0.0f;
    }
    entry->pos.z = g_Batter.batPosition2.z + lbl_3_data_6848[1];
    entry->pos.y = lbl_3_data_6848[0];
}

// .text:0x000692E0 size:0x318 mapped:0x806A8374
extern u8 lbl_800E8754[];
extern f32 lbl_3_data_6840[2];

void fn_3_692E0(void) {
    VecSrcDst ray;
    CollisionStruct hit;
    StadiumObjEntry* marker;
    s32 id;
    u32 surface;
    f32 rotation;
    f32 spin;
    f32 scale;

    g_hugeAnimStruct.starAnimRelated[2].visible = 0;
    g_hugeAnimStruct.starAnimRelated[3].visible = 0;
    if (g_Stats.unk36 || g_d_GameSettings.GameModeSelected == 6 ||
        g_Minigame.GameMode_MiniGame != 0 || g_Ball.pauseBallMovementWhenInPlant ||
        g_Ball.frameCountdownAfterLeavingPlant) {
        return;
    }
    if (g_Ball.deadBallReason) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected != 2 &&
        !lbl_800E8754[g_GameLogic.teams[g_GameLogic.teamFielding] * 7 + 11]) {
        return;
    }
    if (g_GameLogic.sceneID != 2 || g_FieldingLogic._107 || g_Ball.AtBat_ContactResult ||
        g_Ball.maxYOfHit < 2.0f || g_Ball.currentStarSwing2 == 11 || g_Ball.currentStarSwing2 == 12) {
        return;
    }
    if (g_Ball.warioWaluGarlicIsActive) {
        return;
    }
    if (g_FieldingLogic.unk144) {
        if (g_d_GameSettings.GameModeSelected == 2 &&
            (g_Practice.practiceType_2 == 1 || g_Practice.practiceLevel == 4)) {
            id = 2;
        } else {
            id = 3;
        }
    } else {
        id = 2;
    }
    marker = &g_hugeAnimStruct.starAnimRelated[id];
    marker->visible = 1;
    ray.src.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    ray.src.y = -1.0f;
    ray.src.z = g_Ball.physicsSubstruct.hitLandingSpotDistFromHome;
    ray.dst.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    ray.dst.y = 1.0f;
    ray.dst.z = g_Ball.physicsSubstruct.hitLandingSpotDistFromHome;
    surface = checkCollision(&ray, &hit, 0, FALSE);
    if (surface == 1 || surface == 6 || (u32)(surface - 9) <= 1 || surface == 50) {
        marker->pos.y = hit.position.y - 0.06f;
    } else {
        marker->pos.y = -0.06f;
    }
    marker->pos.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    marker->pos.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    rotation = marker->rot.y;
    spin = 30.0f - g_Ball.AtBat_Contact_BallPos.y;
    if (spin < 1.0f) {
        spin = 1.0f;
    }
    spin *= 0.003f;
    spin = rotation + spin;
    marker->rot.y = fn_3_9FEA8(spin);
    scale = LinearInterpolateToNewRange(g_Ball.framesUntilBallHitsGround, 0.0f, 120.0f,
                                        lbl_3_data_6840[0], lbl_3_data_6840[1]);
    fn_8001D148(id, scale, scale, scale);
}

// .text:0x000695F8 size:0x1D4 mapped:0x806A868C
extern f32 lbl_3_data_6830[2];
extern f32 lbl_3_rodata_F24;

void fn_3_695F8(BOOL show) {
    StadiumObjEntry* objects = g_hugeAnimStruct.starAnimRelated;
    s32 collision;

    objects[1].visible = 0;
    objects[1].pos.x = g_Ball.AtBat_Contact_BallPos.x;
    objects[1].pos.y = -g_Ball.physicsSubstruct.twoFrameLookback[1] - 0.04f;
    objects[1].pos.z = g_Ball.AtBat_Contact_BallPos.z;
    if (g_Ball.warioWaluGarlicIsActive) {
        if (g_Ball.framesSinceHit & 1) {
            objects[1].pos.x = g_Ball.warioStarHitCoords[2].x;
            objects[1].pos.z = g_Ball.warioStarHitCoords[2].z;
        }
    } else if (g_Pitcher.warioWaluStarAnimationStage == 1 && (g_Pitcher.pitchTotalTimeCounter & 1)) {
        objects[1].pos.x = g_Pitcher.ballCurrentPosition.x + g_Pitcher.pitchX_parabolicAdjustment -
                           g_Pitcher.starPitchPositionAdjustment.x;
    }
    if (g_Ball.fielderActionOccuring) {
        objects[1].pos.x = g_Ball.fielderActionCatchCoords.x;
        objects[1].pos.y = -g_Ball.fielderActionCatchCoords.y;
        objects[1].pos.z = g_Ball.fielderActionCatchCoords.z;
    }
    if (g_Ball.hitNoteBlockInd) {
        objects[1].pos.x = lbl_3_common_bss_350E4[0].ballPos.x;
        objects[1].pos.z = lbl_3_common_bss_350E4[0].ballPos.z;
    }
    if (g_d_GameSettings.GameModeSelected == 6) {
        fn_8001D148(1, lbl_3_data_6830[1], lbl_3_rodata_F24, lbl_3_data_6830[1]);
    } else {
        fn_8001D148(1, lbl_3_data_6830[0], lbl_3_rodata_F24, lbl_3_data_6830[0]);
    }
    if (show) {
        collision = g_Ball.collisionCode & 0x7f;
        if (collision == 1 || collision == 6 || (u32)(collision - 9) <= 1 ||
            (collision >= 0x70 && collision < 0x79)) {
            objects[1].visible = 1;
        }
    }
}

// .text:0x000697CC size:0x994 mapped:0x806A8860
void fn_3_697CC(void) {
    return;
}
