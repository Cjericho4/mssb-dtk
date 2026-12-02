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
void fn_3_67620(s32 effect, u16 duration) {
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
#include "Dolphin/gx.h"
#include "game/textureHeader.h"

typedef struct BallTrailStrip {
    void* list;
    u32 length;
    VecXYZ* positions;
    void* uvs;
    void* colors;
} BallTrailStrip;

struct BallTrailDraw {
    u8 _pad0[8];
    BallTrailStrip* strips[2];
};

extern TextureHeader* lbl_3_bss_204;
void fn_80052694(s32 camera);
void SetDisplayStateTexture(TextureHeader* texture, s32 map, s32 palette);

void fn_3_67C34(void* object) {
    struct BallTrailDraw* draw = object;
    Mtx identity = {{1.0f, 0.0f, 0.0f, 0.0f},
                    {0.0f, 1.0f, 0.0f, 0.0f},
                    {0.0f, 0.0f, 1.0f, 0.0f}};
    s32 i;

    fn_80052694(0);
    GXLoadPosMtxImm(identity, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 14);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3X4, GX_TG_TEXCOORD0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    if (lbl_3_bss_204 != NULL) {
        lbl_3_bss_204->wrapT = 0;
        SetDisplayStateTexture(lbl_3_bss_204, 0, 0);
    }
    if (lbl_3_bss_204 != NULL) {
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    } else {
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    }
    GXSetZCompLoc(GX_FALSE);
    GXInvalidateVtxCache();
    for (i = 0; i < 2; i++) {
        GXSetArray(GX_VA_POS, draw->strips[i]->positions, sizeof(VecXYZ));
        GXSetArray(GX_VA_CLR0, draw->strips[i]->colors, 4);
        GXSetArray(GX_VA_TEX0, draw->strips[i]->uvs, 4);
        GXCallDisplayList(draw->strips[i]->list, draw->strips[i]->length);
    }
}

// .text:0x00067EF0 size:0x700 mapped:0x806A6F84
void fn_3_67EF0(void) {
    return;
}

// .text:0x000685F0 size:0x5C4 mapped:0x806A7684
#include "game/substitution_state.h"
#include "game/rep_3F60.h"

extern f32 lbl_3_bss_16A8;

static inline void stopBallTrail(void) {
    lbl_3_common_bss_32724.flagCC = 0;
    lbl_3_bss_16A8 = 0.0f;
}

void fn_3_685F0(void) {
    if (g_Minigame.GameMode_MiniGame == 4 || g_Minigame.GameMode_MiniGame == 5 ||
        g_Minigame.GameMode_MiniGame == 6) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == 2) {
        if (g_GameLogic.secondaryGameMode == 10) {
            stopBallTrail();
            return;
        }
        if (g_Practice.tutorialState == 2) {
            stopBallTrail();
            return;
        }
        if (g_Practice._19F && (lbl_3_common_bss_34C90.field_0x1D2 == 7 ||
            lbl_3_common_bss_34C90.field_0x1D2 == 9 || lbl_3_common_bss_34C90.field_0x1D2 == 11)) {
            stopBallTrail();
            return;
        }
    }
    if (g_Ball.pitchHangtimeCounter == 1) {
        if (g_Pitcher.starPitchType != 0) {
            if (g_Pitcher.starPitchType == 5 || g_Pitcher.starPitchType == 6) {
                fn_3_67620(5, 45);
            } else if (g_Pitcher.starPitchType == 9 || g_Pitcher.starPitchType == 10) {
                fn_3_67620(6, 120);
            } else {
                stopBallTrail();
            }
        } else if (g_Pitcher.starPitchType == 0 && g_Pitcher.ballHaloTrainInd_unused) {
            fn_3_67620(10, 45);
        } else {
            if (g_Pitcher.ChargePitchType == 3) {
                fn_3_67620(2, 45);
            } else if (g_Pitcher.ChargePitchType != 0) {
                fn_3_67620(1, 45);
            } else {
                fn_3_67620(1, 45);
            }
        }
    } else if (g_Ball.pitchHangtimeCounter >= 1 && g_Ball.framesSinceHit <= 0) {
        if (lbl_3_common_bss_32724.flagCC && g_Pitcher.pitcherActionState == 4) {
            stopBallTrail();
        }
    } else if (g_Ball.framesSinceHit == 1) {
        stopBallTrail();
    } else if (g_Ball.framesSinceHit == 2) {
        if (g_Minigame.GameMode_MiniGame == 1) {
            if (g_Ball.bODQualifyingHitInd) {
                fn_3_67620(3, 180);
            } else {
                stopBallTrail();
            }
        } else {
            if (g_Ball.currentStarSwing) {
                if (g_Ball.currentStarSwing == 5 || g_Ball.currentStarSwing == 6) {
                    fn_3_67620(5, 90);
                } else if (g_Ball.currentStarSwing == 9 || g_Ball.currentStarSwing == 10) {
                    fn_3_67620(7, 180);
                } else {
                    stopBallTrail();
                }
            } else if (!g_Batter.captainStarSwingActivated && g_Batter.didNonCaptainStarSwingConnect) {
                fn_3_67620(11, 90);
            } else if (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy) {
                fn_3_67620(4, 90);
            } else {
                fn_3_67620(3, 90);
            }
        }
    } else if (g_Ball.framesSinceHit > 0) {
        if (lbl_3_common_bss_32724.flagCC) {
            if (g_GameLogic.gameStatus != 2) {
                stopBallTrail();
            }
            if (g_Minigame.GameMode_MiniGame == 3) {
                if (g_Minigame.barrelBatter_scoreCalculatedInd) {
                    stopBallTrail();
                }
            } else if (!g_Ball.timeSinceBallPickedUp) {
                stopBallTrail();
            } else if (g_Ball.numFieldersWhoHandledBallDuringPlay == 1 && !g_Ball.numberOfThrowsDuringPlay) {
                stopBallTrail();
            } else if (0.0f == g_Ball.ballVelocity) {
                stopBallTrail();
            }
        }
        if (g_Ball.framesSinceThrowStarted == 1) {
            if (g_FieldingLogic.chemistryThrowState) {
                fn_3_168FA0(g_Ball.fielderBeingThrownTo, FALSE);
                fn_3_168FA0(g_Ball.throwingFielder, FALSE);
                fn_3_67620(8, 90);
            } else if (g_Ball.IsAntichemistryThrow) {
                fn_3_168FA0(g_Ball.fielderBeingThrownTo, TRUE);
                fn_3_168FA0(g_Ball.throwingFielder, TRUE);
                fn_3_67620(9, 90);
            } else if (g_FieldingLogic._pad140[0]) {
                fn_3_67620(2, 90);
            } else if (g_FieldingLogic._pad13D || g_FieldingLogic.unk106 == 1) {
                fn_3_67620(1, 90);
            }
        }
    }
}

// .text:0x00068BB4 size:0x548 mapped:0x806A7C48
#include "game/rep_1838.h"
#include "game/rep_1E08.h"

#define BALL_SPIN g_Ball.matchFramesAndBallAngle.ballSpinAngle

void fn_3_68BB4(void) {
    if ((lbl_80366158._28 == 0) || (lbl_3_common_bss_32724.flagCB == 7) || (lbl_3_common_bss_32724.flagCB == 8)) {
        if (g_GameLogic.gameStatus == 1) {
            if (g_Minigame.GameMode_MiniGame == 1) {
                if (g_Pitcher.pitcherActionState == 3) {
                    BALL_SPIN.yaw += 50;
                } else {
                    BALL_SPIN.yaw = 0;
                }
                BALL_SPIN.pitch = 0;
                BALL_SPIN.roll = 0;
            } else {
                if (lbl_3_common_bss_32724.flagCB == 9 || lbl_3_common_bss_32724.flagCB == 10) {
                    BALL_SPIN.roll = 0;
                    BALL_SPIN.yaw += 300;
                    BALL_SPIN.pitch += 100;
                } else if (lbl_3_common_bss_32724.flagCB == 7 || lbl_3_common_bss_32724.flagCB == 8) {
                    if (g_Pitcher.bulletPitchStageCode == 1) {
                        BALL_SPIN.yaw = radToShortAngle(3.1415927f + (6.2831855f - g_Pitcher.bulletPitchLoopAngleRadians));
                    } else {
                        BALL_SPIN.yaw = 0;
                    }
                    BALL_SPIN.pitch = 0;
                    BALL_SPIN.roll = 0;
                } else if (lbl_3_common_bss_32724.flagCB == 5 || lbl_3_common_bss_32724.flagCB == 6) {
                    BALL_SPIN.yaw = 0;
                    BALL_SPIN.roll = 0;
                    if (g_Pitcher.handedness != 0) {
                        BALL_SPIN.pitch += 200;
                    } else {
                        BALL_SPIN.pitch -= 200;
                    }
                } else if (lbl_3_common_bss_32724.flagCB == 11 || lbl_3_common_bss_32724.flagCB == 12) {
                    BALL_SPIN.yaw = 0;
                    BALL_SPIN.pitch = 0;
                    BALL_SPIN.roll = 0;
                } else {
                    BALL_SPIN.yaw -= 600;
                    BALL_SPIN.pitch = 0;
                    BALL_SPIN.roll = 0;
                }
            }
        } else if (g_GameLogic.gameStatus == 2) {
            if (g_Minigame.GameMode_MiniGame == 1) {
                if (g_Ball.AtBat_ContactResult == 0) {
                    BALL_SPIN.yaw += (s32) (400.0f * g_Ball.ballVelocity);
                } else {
                    BALL_SPIN.yaw -= (s32) (400.0f * g_Ball.ballVelocity);
                }
                BALL_SPIN.pitch = 0;
                BALL_SPIN.roll = 0;
            } else if (g_Ball.fielderWBallIndex >= 0) {
                BALL_SPIN.roll = 0;
                BALL_SPIN.pitch = 0;
                BALL_SPIN.yaw = 0;
            } else {
                if (lbl_3_common_bss_32724.flagCB == 9 || lbl_3_common_bss_32724.flagCB == 10) {
                    BALL_SPIN.pitch = -(g_Ball.ballTravelAngle - 0x400);
                    BALL_SPIN.yaw += (s32) (200.0f * g_Ball.ballVelocity);
                    BALL_SPIN.roll = 0;
                } else if (lbl_3_common_bss_32724.flagCB == 7 || lbl_3_common_bss_32724.flagCB == 8) {
                    BALL_SPIN.pitch = fn_3_9FE6C_normalizeAngle(0xC00 - g_Ball.Hit_HorizontalAngle);
                    BALL_SPIN.yaw = 0;
                    BALL_SPIN.roll = 0;
                } else if (lbl_3_common_bss_32724.flagCB == 5 || lbl_3_common_bss_32724.flagCB == 6) {
                    BALL_SPIN.yaw = 0;
                    BALL_SPIN.roll = 0;
                    if (g_Batter.batterHand != 0) {
                        BALL_SPIN.pitch -= 200;
                    } else {
                        BALL_SPIN.pitch += 200;
                    }
                } else if (lbl_3_common_bss_32724.flagCB == 11 || lbl_3_common_bss_32724.flagCB == 12) {
                    BALL_SPIN.yaw = 0;
                    BALL_SPIN.pitch = 0;
                    BALL_SPIN.roll = 0;
                } else {
                    BALL_SPIN.roll = 0;
                    BALL_SPIN.pitch = (s16) (0x800 - g_Ball.ballTravelAngle);
                    if (g_Ball.AtBat_ContactResult == 0) {
                        BALL_SPIN.yaw += (s32) (400.0f * g_Ball.ballVelocity);
                    } else if ((g_Ball.ballState == 2) && (g_Ball.thrownBallHasHitGround == 0)) {
                        BALL_SPIN.yaw += (s32) (800.0f * g_Ball.ballVelocity);
                    } else {
                        s32 rotation = (s32) (400.0f * g_Ball.ballVelocity);
                        BALL_SPIN.yaw -= rotation;
                    }
                }
            }
        } else {
            BALL_SPIN.roll = 0;
            BALL_SPIN.pitch = 0;
            BALL_SPIN.yaw = 0;
        }
        BALL_SPIN.yaw = fn_3_9FE6C_normalizeAngle(BALL_SPIN.yaw);
        BALL_SPIN.pitch = fn_3_9FE6C_normalizeAngle(BALL_SPIN.pitch);
        BALL_SPIN.roll = fn_3_9FE6C_normalizeAngle(BALL_SPIN.roll);
    }
}

#undef BALL_SPIN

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
