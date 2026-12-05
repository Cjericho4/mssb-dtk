#include "Dolphin/GX/GXPixel.h"
#include "UnknownHeaders.h"
#include "game/sta_c5.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "game/rep_1D58.h"
#include "C3/control.h"
#include "game/sta_c2.h"
#include "game/gap_16C410.h"
#include "game/rep_540.h"
#include "game/rep_AC8.h"
#include "musyx/musyx.h"
#include "Dolphin/GX/GXBump.h"
#include "game/m_sound.h"
#include "game/rep_3880.h"
#include "game/gap_B7EF0.h"
#include "game/game_batter.h"
#include "game/particle_spawn.h"
#include "Dolphin/gx.h"

void fn_3_CB7E8(f32 x, f32 y, f32 z); /* rep_23E8.h conflicts with game_batter.h */

// .text:0x000EDFAC size:0x110
void fn_3_EDFAC(void) {
    StaC5Bss_AEE0* bss = &lbl_3_bss_AEE0;
    u8 status = g_GameLogic.gameStatus;

    if (status == 0x21) {
        return;
    }
    if (status == 0xB) {
        if (bss->emittersPaused == 0) {
            fn_3_8B890(bss->emitter1C);
            fn_3_8B890(bss->emitter18);
            bss->emittersPaused = 1;
        }
    } else if (bss->emittersPaused != 0) {
        GameInitVariables* settings = &g_d_GameSettings;
        bss->emitter1C = fn_3_8BBC4(lbl_3_data_81DC[settings->StadiumID] + 6, NULL, 0, 4);
        bss->emitter18 = fn_3_8BBC4(lbl_3_data_81DC[settings->StadiumID] + 7, NULL, 0, 5);
        bss->emittersPaused = 0;
    } else {
        fn_3_8BA60(bss->emitter1C, NULL, NULL);
        fn_3_8BA60(bss->emitter18, NULL, NULL);
    }
}

// .text:0x000EE100 size:0x288 mapped:0x8072D194
/* Also StaC5Bss_AEE0 +0x24; this function addresses it as its own symbol. */
extern f32 lbl_3_bss_AF04;
extern f32 lbl_3_data_1BA70[2];

// Set up TEV and the projected texture matrix for a heat-haze bone: the bone's world matrix
// through the scaled, offset camera, the projection and a screen-to-texture bias.
void fn_3_EE100(StaC5DisplayObj* dispObj, MtxPtr camera) {
    Mtx view;
    Mtx texMtx;
    Mtx tmp;
    Mtx44 proj;
    GXColor white;
    f32 scale;

    white.r = 0xFF;
    white.g = 0xFF;
    white.b = 0xFF;
    white.a = 0xFF;
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetNumChans(1);
    scale = lbl_3_bss_AF04;
    PSMTXCopy(dispObj->worldMatrix, texMtx);
    PSMTXCopy(camera, view);
    view[0][3] += lbl_3_data_1BA70[0];
    view[1][3] += lbl_3_data_1BA70[1];
    view[0][0] *= 1.0f + scale;
    view[0][1] *= 1.0f + scale;
    view[0][2] *= 1.0f + scale;
    view[1][0] *= 1.0f + scale;
    view[1][1] *= 1.0f + scale;
    view[1][2] *= 1.0f + scale;
    PSMTXConcat(view, texMtx, texMtx);
    PSMTXIdentity(tmp);
    PSMTX44Copy(fn_80052734(fn_8005268C())->projMtx, proj);
    tmp[0][0] = proj[0][0];
    tmp[0][2] = proj[0][2];
    tmp[1][1] = proj[1][1];
    tmp[1][2] = proj[1][2];
    tmp[2][2] = proj[3][2];
    PSMTXConcat(tmp, texMtx, texMtx);
    PSMTXIdentity(tmp);
    tmp[0][0] = 0.5f;
    tmp[0][2] = 0.5f;
    tmp[1][1] = -0.5f;
    tmp[1][2] = 0.5f;
    tmp[2][2] = 1.0f;
    tmp[2][3] = 0.0f;
    tmp[1][3] = 0.0f;
    tmp[0][3] = 0.0f;
    PSMTXConcat(tmp, texMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3X4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// .text:0x000EE388 size:0x2F4 mapped:0x8072D41C
void fn_3_EE388(void) {
    return;
}

// .text:0x000EE67C size:0x2F0 mapped:0x8072D710
/* Bytes per vertex component of a GX component type (u8 / s8, u16 / s16, f32). */
static inline u8 componentSize(u8 type) {
    switch (type) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
        return 2;
    case 4:
        return 4;
    }
    return 0;
}

// Draw a heat-haze display object with positions only: its callback state sets up the projected
// distortion texture (fn_3_EE100) instead of the object's own material.
void fn_3_EE67C(StaC5DisplayObj* obj, MtxPtr camera) {
    GXVtxDescList list[26];
    Mtx matrix;
    StaC5DisplayState* state;
    s32 i;

    PSMTXConcat(camera, obj->worldMatrix, matrix);
    GXLoadPosMtxImm(matrix, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetArray(GX_VA_POS, obj->positionData->positionArray,
               obj->positionData->compCount * componentSize(obj->positionData->quantizeInfo >> 4));
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, obj->positionData->quantizeInfo >> 4,
                    obj->positionData->quantizeInfo & 0xF);
    GXSetNumTexGens(1);
    state = obj->displayData->states;
    for (i = 0; i < obj->displayData->numStates; i++) {
        switch (state->id) {
        case STA_C5_STATE_TEXTURE:
            break;
        case STA_C5_STATE_VTX_DESC: {
            s32 count;
            s32 shift;
            s32 attr;
            u32 type;

            GXClearVtxDesc();
            count = 0;
            type = state->setting & 3;
            if (type != 0) {
                list[0].mAttr = GX_VA_PNMTXIDX;
                list[0].mType = type;
                count = 1;
            }
            attr = GX_VA_POS;
            for (shift = 2; shift < 26; shift += 2) {
                type = (state->setting >> shift) & 3;
                if (type != 0) {
                    list[count].mAttr = attr;
                    list[count].mType = type;
                    count++;
                }
                attr++;
            }
            type = (state->setting >> 26) & 3;
            if (type != 0) {
                list[count].mAttr = attr;
                list[count].mType = type;
                count++;
            }
            list[count].mAttr = GX_VA_NULL;
            GXSetVtxDescv(list);
            break;
        }
        case STA_C5_STATE_CALLBACK:
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
            fn_3_EE100(obj, camera);
            break;
        /* FAKEMATCH: the empty case gives the target's compare tree (pivot on 3). */
        case STA_C5_STATE_MTX_LOAD:
            break;
        }
        if (state->primitiveList != NULL) {
            GXCallDisplayList(state->primitiveList, state->listSize);
        }
        state++;
    }
}

// .text:0x000EE96C size:0x228 mapped:0x8072DA00
void fn_3_EE96C(Vec* pos) {
    return;
}

// .text:0x000EEB94 size:0x160 mapped:0x8072DC28
extern u32 fn_800247E4(s32 x, s32 y, s32 width, s32 bpp);
/* Also StaC5Bss_AEE0 +0x38 and +0x238; this function addresses them as separate symbols. */
extern s8 lbl_3_bss_AF18[0x200];
extern u8* lbl_3_bss_B118;

// Animate the two channels of the stadium's 16-by-16 distortion texture: each texel channel
// drifts by a random step and reverses direction at 27 and 227.
void fn_3_EEB94(void) {
    u32 y;
    s8* direction;
    s8* secondDirection;
    u32 x;
    s32 first;
    s32 second;
    s32 offset;

    for (y = 0; y < 16; y++) {
        for (x = 0; x < 16; x++) {
            offset = fn_800247E4(x, y, 16, 2);
            first = lbl_3_bss_B118[offset];
            second = lbl_3_bss_B118[offset + 1];
            /* FAKEMATCH: assigning the pointers inside the expressions fixes the load schedule. */
            first += (rand() % 14 + 8) * (direction = &lbl_3_bss_AF18[offset])[0];
            second += (rand() % 14 + 8) * *(secondDirection = &direction[1]);
            if (first >= 227) {
                first--;
                direction[0] = -1;
            } else if (first <= 27) {
                first++;
                direction[0] = 1;
            }
            if (second >= 227) {
                second--;
                *secondDirection = -1;
            } else if (second <= 27) {
                second++;
                *secondDirection = 1;
            }
            lbl_3_bss_B118[offset] = first;
            lbl_3_bss_B118[offset + 1] = second;
        }
    }
}

// .text:0x000EECF4 size:0x148 mapped:0x8072DD88
void fn_3_EECF4(void) {
    return;
}

// .text:0x000EEE3C size:0xE8 mapped:0x8072DED0
void fn_3_EEE3C(void) {
    StaC5Actor* actor = lbl_3_bss_B55C->actor;
    StaC5Bone* bone;
    Vec pos;

    lbl_803C5090.unk1D = 1;
    fn_8003A144();
    SetDisplayStateTexture(fn_80039AB4(), 0, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    bone = actor->drawList;
    while (bone != NULL) {
        pos.x = bone->worldMtx[0][3];
        pos.y = bone->worldMtx[1][3];
        pos.z = bone->worldMtx[2][3];
        fn_3_EE96C(&pos);
        if (bone->dispObj != NULL) {
            DOSetWorldMatrix((struct DODisplayObj*)bone->dispObj, bone->worldMtx);
            fn_3_EE67C(bone->dispObj, fn_80052734(fn_8005268C())->viewMtx);
        }
        bone = bone->next;
        GXSetTevDirect(GX_TEVSTAGE0);
    }
}

// .text:0x000EEF24 size:0x80 mapped:0x8072DFB8
void fn_3_EEF24(void) {
    if (g_hugeAnimStruct.displayObjects == 0) {
        fn_800B0A14_removeQueue();
    } else if (g_hugeAnimStruct.renderStadiumFlag != 0) {
        fn_800BDA24(lbl_3_bss_B55C);
        fn_3_EE388();
        fn_3_EEB94();
        fn_800A7D4C(1, &lbl_3_data_1BA5C[lbl_803CBBC0 * 8]);
    }
}

// .text:0x000EEFA4 size:0x2C mapped:0x8072E038
// .text:0x000EEFA4 size:0x2C mapped:0x8072E038
void fn_3_EEFA4(void) {
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
}

// .text:0x000EEFD0 size:0x4 mapped:0x8072E064
void fn_3_EEFD0(void) {
    return;
}

// .text:0x000EEFD4 size:0x244 mapped:0x8072E068
static inline void fn_3_EF890_resetElems(OuterStruct_F13F8* arg0) {
    InnerStruct_F13F8* p = arg0->unk74;
    DeepStruct_F13F8* q = p->unk0;
    u32 i;

    for (i = 0; i < (u32)q->unk6; i++) {
        ElemStruct_F13F8* elem = q->unk18[i];
        elem->unk60 = 0;
        elem->unkA4 = 0;
    }
    arg0->unk74->unk58 = 0;
}

/* FAKEMATCH: the quadrant fix must be an inline for the angle to live in f2. */
static inline f32 fn_3_EEFD4_fullTurnAngle(f32 angle, f32 z) {
    if (z < 0.0f) {
        angle = 6.283185258507729 - angle;
    }
    return angle;
}

// Knock a stadium object over in the ball's travel direction, with its hit effect and sound.
void fn_3_EEFD4(s32 idx) {
    StadiumObjectElem* obj = &lbl_3_common_bss_350E4[0].src[idx];
    Vec dir;
    Vec axis = {1.0f, 0.0f, 0.0f};
    Vec pos;
    f32 angle;
    s32 stadium;
    u8 vol;
    u8 pan;
    SND_VOICEID vid;

    if (obj->unkC6 >= 3) {
        return;
    }
    dir.x = g_Ball.physicsSubstruct.velocity.x;
    dir.y = 0.0f;
    dir.z = g_Ball.physicsSubstruct.velocity.z;
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&axis, &dir));
    obj->unkB8 = fn_3_EEFD4_fullTurnAngle(angle, dir.z);
    obj->unk_0xBC = 0.5f;
    obj->unkC6 = 4;
    fn_3_EF890_resetElems((OuterStruct_F13F8*)obj);
    if (g_Ball.AtBat_ContactResult != 2 && lbl_800E8754[4] != 0) {
        CTRLGetTranslation(&obj->control, &pos.x, &pos.y, &pos.z);
        fn_3_CB7E8(pos.x, pos.y - 5.0f, pos.z);
        obj->unkC8 = 1;
    }
    stadium = g_d_GameSettings.StadiumID;
    if (g_d_GameSettings.GameModeSelected == 6) {
        vol = lbl_3_data_84B8[0][9].vol;
    } else {
        vol = lbl_3_data_8404[stadium][9].vol;
    }
    vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 9, vol, 0x3F, 0);
    if (g_d_GameSettings.GameModeSelected == 6) {
        pan = lbl_3_data_84B8[0][9].pan;
    } else {
        pan = lbl_3_data_8404[stadium][9].pan;
    }
    sndFXCtrl(vid, 0x5B, pan);
    fn_3_27648();
    g_FieldingLogic.unk_13B = 1;
}

// .text:0x000EF218 size:0x4 mapped:0x8072E2AC
void fn_3_EF218(void) {
    return;
}

/* lbl_3_data_1B820 overlay (data addressed off this one base). */
typedef struct StaC5Data1B820 {
    /* 0x000 */ s32 emitter0;
    /* 0x004 */ u8 _pad4[0x154 - 0x4];
    /* 0x154 */ s32 emitPeriod[3];
    /* 0x160 */ f32 emitScale[3];
    /* 0x16C */ u8 _pad16C[0x174 - 0x16C];
    /* 0x174 */ f32 emitArg174;
} StaC5Data1B820;
extern StaC5Data1B820 lbl_3_data_1B820;
u8 fn_800527C4(Vec* pos);
void fn_80064430(Vec* pos, s32 type, f32 a, f32 b);

// .text:0x000EF21C size:0x1B8 mapped:0x8072E2B0
// Play one of the stadium's sound effects with its per-stadium volume and pan.
static inline void playStadiumSound(s32 sound) {
    u32 stadium = g_d_GameSettings.StadiumID;
    u8 vol, pan;
    SND_VOICEID voice;

    if (g_d_GameSettings.GameModeSelected == 6) {
        vol = lbl_3_data_84B8[0][sound].vol;
    } else {
        vol = lbl_3_data_8404[stadium][sound].vol;
    }
    voice = sndFXStartEx(lbl_3_data_81DC[stadium] + sound, vol, 0x3F, 0);
    if (g_d_GameSettings.GameModeSelected == 6) {
        pan = lbl_3_data_84B8[0][sound].pan;
    } else {
        pan = lbl_3_data_8404[stadium][sound].pan;
    }
    sndFXCtrl(voice, 0x5B, pan);
}

// Emit a spot object's dust puffs (and the state-2 sound) on its per-state period.
/* The data base is a parameter so that callers that hold it in a register can share it. */
static inline void emitSpotDust(StaC5SpotObj* obj, StaC5Data1B820* d) {
    s32 stadium;
    u8 vol;
    u8 pan;
    SND_VOICEID vid;

    if (g_GameLogic.gameStatus != 2) {
        return;
    }
    if (!fn_800527C4((Vec*)&obj->x)) {
        return;
    }
    switch (obj->unkC6) {
    case 0:
        if (obj->unkC7 % d->emitPeriod[0] == 0) {
            fn_80064430((Vec*)&obj->x, 0, d->emitScale[0], 0.0f);
        }
        break;
    case 1:
        if (obj->unkC7 % d->emitPeriod[1] == 0) {
            fn_80064430((Vec*)&obj->x, 0, d->emitScale[1], 0.0f);
        }
        break;
    case 2:
        if (obj->unkC7 % d->emitPeriod[2] == 0) {
            fn_80064430((Vec*)&obj->x, 1, d->emitScale[2], d->emitArg174);
            stadium = g_d_GameSettings.StadiumID;
            if (g_d_GameSettings.GameModeSelected == 6) {
                vol = lbl_3_data_84B8[0][8].vol;
            } else {
                vol = lbl_3_data_8404[stadium][8].vol;
            }
            vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 8, vol, 0x3F, 0);
            if (g_d_GameSettings.GameModeSelected == 6) {
                pan = lbl_3_data_84B8[0][8].pan;
            } else {
                pan = lbl_3_data_8404[stadium][8].pan;
            }
            sndFXCtrl(vid, 0x5B, pan);
        }
        break;
    }
}

void fn_3_EF21C(StaC5SpotObj* obj) {
    StaC5Data1B820* d = &lbl_3_data_1B820;

    emitSpotDust(obj, d);
}

// .text:0x000EF3D4 size:0x34 mapped:0x8072E468



void fn_3_EF3D4(UnknownStruct_EF3D4* arg0, u32 index) {
    /* * clrlslwi r0, r4, 24, 2 
     * This instruction clears the top 24 bits of r4 and shifts left by 2.
     * This is the compiler's way of doing (u8)index * 4.
     */
    u8 scaledIndex = (u8)index;
    
    /* * lwz r3, 0x74(r3)
     * lwzx r4, r4, r0 (where r4 is base of lbl_3_bss_B154)
     * bl fn_3_B97DC
     */
    fn_3_B97DC(arg0->unk74, lbl_3_bss_B154[scaledIndex]);
}

// .text:0x000EF408 size:0x154 mapped:0x8072E49C
void fn_3_EF408(StaC5SpotObj* obj) {
    Vec toSpot;
    Vec facing;
    Vec cross;
    f32 ang;
    f32 dot;

    toSpot.x = lbl_3_data_1B9A4[obj->spotIdx].x - obj->x;
    toSpot.y = 0.0f;
    toSpot.z = lbl_3_data_1B9A4[obj->spotIdx].z - obj->z;
    PSVECNormalize(&toSpot, &toSpot);
    ang = -(0.017453292f * obj->rot);
    facing.x = cos(ang);
    facing.y = 0.0f;
    facing.z = sin(ang);
    PSVECNormalize(&facing, &facing);
    dot = PSVECDotProduct(&toSpot, &facing);
    if (dot < -1.0) {
        dot = -1.0f;
    }
    obj->turnAngle = 57.29578f * (f32)acos(dot);
    PSVECCrossProduct(&toSpot, &facing, &cross);
    if (cross.y < 0.0f) {
        obj->turnDir = 1;
    } else {
        obj->turnDir = -1;
    }
    obj->unkC6 = 0;
}

// .text:0x000EF55C size:0x258 mapped:0x8072E5F0
/* Corner points (x, z) of each boundary quad; also StaC5Data1B820 +0x4. */
extern f32 lbl_3_data_1B824[3][4][2];

// Whether a point is outside boundary quad idx (or above the ground): for each of the quad's four
// edges, the sign of the cross product of the edge with the vector to the point.
u8 fn_3_EF55C(Vec pos, u8 idx) {
    u8 edgesA[2][2] = {{1, 3}, {0, 2}};
    u8 edgesB[2][2] = {{0, 1}, {2, 3}};
    Vec a;
    Vec b;
    Vec cross;
    f32 (*pts)[2];
    u32 i;
    s32 sign;

    if (pos.y > 0.0f) {
        return 1;
    }
    pts = lbl_3_data_1B824[idx];
    for (i = 0; i < 2; i++) {
        /* FAKEMATCH: taking the sign first swaps the two strength-reduced registers. */
        sign = i * 2 - 1;
        a.x = pos.x - pts[edgesA[i][0]][0];
        a.z = pos.z - pts[edgesA[i][0]][1];
        b.x = pts[edgesA[i][1]][0] - pts[edgesA[i][0]][0];
        b.z = pts[edgesA[i][1]][1] - pts[edgesA[i][0]][1];
        b.y = 0.0f;
        a.y = 0.0f;
        PSVECNormalize(&a, &a);
        PSVECNormalize(&b, &b);
        PSVECCrossProduct(&b, &a, &cross);
        if (cross.y * (s8)sign < 0.0f) {
            return 1;
        }
    }
    for (i = 0; i < 2; i++) {
        sign = i * 2 - 1;
        a.x = pos.x - pts[edgesB[i][0]][0];
        a.z = pos.z - pts[edgesB[i][0]][1];
        b.x = pts[edgesB[i][1]][0] - pts[edgesB[i][0]][0];
        b.z = pts[edgesB[i][1]][1] - pts[edgesB[i][0]][1];
        b.y = 0.0f;
        a.y = 0.0f;
        PSVECNormalize(&a, &a);
        PSVECNormalize(&b, &b);
        PSVECCrossProduct(&b, &a, &cross);
        if (cross.y * (s8)sign < 0.0f) {
            return 1;
        }
    }
    return 0;
}

// .text:0x000EF7B4 size:0x4C mapped:0x8072E848
// Forwards a by-value position and an index to fn_3_EF55C and returns whether it succeeded.
static inline s32 isOutsideQuad(Vec pos, u8 quad) {
    return fn_3_EF55C(pos, quad) != 0;
}

s32 fn_3_EF7B4(Vec pos, u8 idx) {
    return isOutsideQuad(pos, idx);
}

// .text:0x000EF800 size:0x90 mapped:0x8072E894
void fn_3_EF800(StaC5PlacedObj* obj) {
    if (obj->blinkTimer == 0) {
        CTRLSetTranslation(&obj->control, obj->pos.x, 100.0f, obj->pos.z);
    } else {
        if (obj->blinkTimer % 6 == 0) {
            obj->flag90_7 = 0;
        } else {
            obj->flag90_7 = 1;
        }
        obj->blinkTimer--;
    }
}

// .text:0x000EF890 size:0xA0 mapped:0x8072E924
void fn_3_EF890(OuterStruct_F13F8* arg0) {
    fn_3_EF890_resetElems(arg0);
    CTRLSetScale(&arg0->control, 2.0f, 0.1f, 2.0f);
    arg0->unkC6 = 6;
    arg0->unkC7 = 0x4B;
}

// .text:0x000EF930 size:0x224 mapped:0x8072E9C4
void fn_3_EF930(StaC5PlacedObj* obj) {
    Quaternion q2;
    Quaternion q1;
    Vec cross;
    Vec delta;
    Vec dir;
    Vec axis = {0.0f, -1.0f, 0.0f};
    f32 ang;

    delta.x = 0.3 * (f32)cos(obj->unkB8);
    delta.y = obj->unkBC;
    delta.z = 0.3 * (f32)sin(obj->unkB8);
    PSVECAdd((Vec*)&obj->pos, &delta, (Vec*)&obj->pos);
    if (obj->unkBC < 0.0f && obj->pos.y - 1.0f < 0.0f) {
        obj->pos.x -= delta.x;
        obj->pos.y = 1.0f;
        obj->pos.z -= delta.z;
        obj->unkC6 = 6;
        obj->blinkTimer = 0x4B;
    } else {
        obj->unkBC -= 0.044;
    }
    C_QUATRotAxisRad(&q1, &axis, -(0.017453292f * obj->homeX));
    delta.y = -delta.y;
    dir.x = -delta.x;
    dir.y = -0.5f;
    dir.z = -delta.z;
    PSVECNormalize(&delta, &delta);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&dir, &delta, &cross);
    ang = acos(PSVECDotProduct(&delta, &dir));
    if (ang != 1.0f && ang != -1.0f) {
        C_QUATRotAxisRad(&q2, &cross, ang);
        PSQUATMultiply(&q2, &q1, &q2);
        PSQUATNormalize(&q2, &q2);
        CTRLSetQuat(&obj->control, q2.x, q2.y, q2.z, q2.w);
    }
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
}

// .text:0x000EFB54 size:0x630 mapped:0x8072EBE8
// Place a carried object 2.5 units from the carrier's hand bone, on the side given by its hold
// pose, and orient it (yaw, then pitch) along the offset from the hand.
void fn_3_EFB54(StaC5HeldObj* obj) {
    Vec handPos = {0.0f, 0.0f, 0.0f};
    Vec offset;
    Vec xAxis = {1.0f, 0.0f, 0.0f};
    Vec flat;
    Vec side;
    Vec axis;
    Quaternion q;
    Quaternion qYaw;
    Quaternion qPitch;
    f32 half;
    f32 yawRad;
    AnimationStruct* anim;
    s8 hand;
    f32 angle;
    f32 y;
    f32 radius;
    s32 i;

    anim = g_hugeAnimStruct.AnimationStructPtrs[obj->animSlot];
    if (anim == NULL) {
        return;
    }
    if (anim->blockIndex != obj->blockIndex) {
        for (i = 0; i < 9; i++) {
            anim = g_hugeAnimStruct.AnimationStructPtrs[i];
            if (anim != NULL && obj->blockIndex == anim->blockIndex) {
                obj->animSlot = anim->unk254;
                break;
            }
        }
    }
    if (anim == NULL) {
        return;
    }
    memset(&handPos, 0, sizeof(Vec));
    if (anim->unk25A == 0) {
        fn_8001B728(anim->unk254, 0x22, (VecXYZ*)&handPos);
        hand = -1;
    } else {
        fn_8001B728(anim->unk254, 0x1E, (VecXYZ*)&handPos);
        hand = 1;
    }
    switch (obj->holdPose) {
    case 0:
        angle = -anim->unk40.y - 0.017453292f * (hand * 30 + 90);
        break;
    case 1:
        angle = -anim->unk40.y - 0.017453292f * (hand * 30 + 60);
        break;
    case 2:
        angle = -anim->unk40.y - 0.017453292f * (hand * 30 + 120);
        break;
    }
    if (handPos.y < 0.0f) {
        y = handPos.y;
        if (handPos.y < -2.5f) {
            y = -2.5f;
        }
        radius = sqrt(6.25f - y * y);
    } else {
        y = 0.0f;
        radius = 2.5f;
    }
    offset.x = -radius * (f32)cos(angle);
    offset.y = -y;
    offset.z = -radius * (f32)sin(angle);
    /* FAKEMATCH: the scale as a local gives fmadds (offset, half, hand). */
    half = 0.5f;
    handPos.x += offset.x * half;
    handPos.y += offset.y * half;
    handPos.z += offset.z * half;
    handPos.y *= -1.0f;
    obj->pos = handPos;
    offset.x *= -1.0f;
    offset.y *= -1.0f;
    offset.z *= -1.0f;
    flat = side = offset;
    side.z = 0.0f;
    flat.y = 0.0f;
    side.x = sqrt(pow(offset.x, 2.0) + pow(offset.z, 2.0));
    if (0.0f != radius) {
        PSVECNormalize(&flat, &flat);
    }
    PSVECNormalize(&side, &side);
    yawRad = acos(PSVECDotProduct(&flat, &xAxis));
    obj->yaw = 57.29578f * -yawRad;
    if (flat.z < 0.0f) {
        obj->yaw = 360.0f - obj->yaw;
    }
    axis.z = 0.0f;
    axis.y = 1.0f;
    axis.x = 0.0f;
    C_QUATRotAxisRad(&qYaw, &axis, 0.017453292f * obj->yaw);
    obj->pitch = 57.29578f * (f32)acos(PSVECDotProduct(&side, &xAxis));
    if (side.y < 0.0f) {
        obj->pitch = 360.0f - obj->pitch;
    }
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.x = 0.0f;
    C_QUATRotAxisRad(&qPitch, &axis, 0.017453292f * obj->pitch);
    PSQUATMultiply(&qYaw, &qPitch, &q);
    PSQUATNormalize(&q, &q);
    if (!PSQUATDotProduct(&q, &q)) {
        axis.z = 0.0f;
        axis.x = 0.0f;
        axis.y = 1.0f;
        C_QUATRotAxisRad(&q, &axis, 0.0f);
    }
    if (anim->unk_25D != 1) {
        obj->flag90_80 = 0;
    } else {
        obj->flag90_80 = 1;
    }
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetQuat(&obj->control, q.x, q.y, q.z, q.w);
}

// .text:0x000F0184 size:0xA0 mapped:0x8072F218
void fn_3_F0184(void) {
    u32 i;
    StadiumObjectElem* obj;

    if (lbl_3_bss_AEE0.unk8 != 0) {
        fn_800B0A14_removeQueue();
        lbl_3_bss_AEE0.unk8 = 0;
    } else {
        for (i = 0; i < lbl_3_bss_AEE0.unk33C; i++) {
            obj = &lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_AEE0.unk33B];
            if (obj != NULL && obj->unkC6 == 3) {
                fn_3_EFB54((StaC5HeldObj*)obj);
            }
        }
    }
}

// .text:0x000F0224 size:0x608 mapped:0x8072F2B8
// State 2 of a spot object: walk toward the chosen fielder (0.12 per frame, staying inside its
// quad), face it, and when within 1.25 of it at hand height become a carried object (state 3).
void fn_3_F0224(StaC5SpotObj* obj) {
    StaC5Data1B820* d = &lbl_3_data_1B820;
    StaC5Bss_AEE0* bss = &lbl_3_bss_AEE0;
    Vec next;
    Vec toFielder;
    Vec dir;
    Vec xAxis = {1.0f, 0.0f, 0.0f};
    AnimationStruct* anim = g_hugeAnimStruct.AnimationStructPtrs[obj->unkC1];
    Fielder* fielder = &g_Fielders[obj->unkC1];
    StadiumObjectElem* other;
    f32 angle;
    f32 dist;
    u32 i;

    if (fn_3_EF55C(*(Vec*)fielder->pos, obj->unkC5)) {
        obj->unkC6 = 1;
        obj->unkC1 = -1;
        fn_3_B97DC(obj->animState, bss->animBanks[0]);
        obj->unkC7 = 0;
        return;
    }
    toFielder.x = fielder->pos[0] - obj->x;
    toFielder.y = 0.0f;
    toFielder.z = fielder->pos[2] - obj->z;
    PSVECNormalize(&toFielder, &dir);
    next.x = obj->x + 0.12 * dir.x;
    next.y = obj->y;
    next.z = obj->z + 0.12 * dir.z;
    if (!(isOutsideQuad(next, obj->unkC5) != 0)) {
        obj->x = next.x;
        obj->y = next.y;
        obj->z = next.z;
    }
    PSVECNormalize(&xAxis, &xAxis);
    angle = 57.29578f * (f32)acos(PSVECDotProduct(&dir, &xAxis));
    if (toFielder.z < 0.0f) {
        angle = 360.0f - angle;
    }
    obj->rot = -angle;
    /* toFielder is reused for the fielder's bone position. */
    memset(&toFielder, 0, sizeof(Vec));
    fn_8001B728(obj->unkC1, 0x23, (VecXYZ*)&toFielder);
    toFielder.y *= -1.0f;
    dist = sqrt(pow(fielder->pos[0] - obj->x, 2.0) + pow(fielder->pos[2] - obj->z, 2.0));
    if (dist < 1.25f && fabs(toFielder.y) <= 0.5) {
        fn_3_EF890_resetElems((OuterStruct_F13F8*)obj);
        for (i = 0; i < bss->unk33C; i++) {
            if (i != obj->spotIdx) {
                other = &lbl_3_common_bss_350E4[0].src[i + bss->unk33B];
                if (other->unkC6 == 3 && (s8)other->unkC1 == obj->unkC1) {
                    obj->unkC0++;
                }
            }
        }
        obj->unkC7 = 0;
        obj->unkC6 = 3;
        if (fn_800527C4((Vec*)fielder->pos)) {
            playStadiumSound(10);
        }
        g_Fielders[obj->unkC1].unk_0x217++;
        obj->unkC2 = fielder->unk_0x17A;
        obj->blockIndex = anim->blockIndex;
    }
    CTRLSetTranslation(&obj->control, obj->x, -obj->y, obj->z);
    CTRLSetRotation(&obj->control, 0.0f, obj->rot, 0.0f);
    emitSpotDust(obj, d);
    obj->unkC7++;
}

// .text:0x000F082C size:0x778 mapped:0x8072F8C0
void fn_3_F082C(StaC5SpotObj* obj) {
    return;
}

// .text:0x000F0FA4 size:0x454 mapped:0x80730038
// Put a spot object back on its spot, visible, in its idle animation.
static inline void resetSpotObj(StaC5SpotObj* obj) {
    obj->unkC5 = lbl_3_data_1B9A4[obj->spotIdx].unk14;
    obj->unkC6 = 1;
    obj->unkC7 = 0;
    obj->unkC1 = -1;
    if (!obj->flag90_7) {
        obj->flag90_7 = 1;
    }
    obj->unk99 = 1;
    obj->unkB0 = 0.0f;
    obj->x = lbl_3_data_1B9A4[obj->spotIdx].x;
    obj->y = lbl_3_data_1B9A4[obj->spotIdx].y;
    obj->z = lbl_3_data_1B9A4[obj->spotIdx].z;
    obj->rot = -lbl_3_data_1B9A4[obj->spotIdx].rot;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, obj->x, -obj->y, obj->z);
    CTRLSetRotation(&obj->control, 0.0f, obj->rot, 0.0f);
    CTRLSetScale(&obj->control, 1.0f, 1.0f, 1.0f);
    fn_3_B97DC(obj->animState, lbl_3_bss_B154[0]);
    obj->animState->playAnim = 1;
    obj->unkC0 = 0;
}

// Per-frame update of a spot object: reset between plays, otherwise run its state.
void fn_3_F0FA4(StaC5SpotObj* arg) {
    /* FAKEMATCH: deriving obj from the Control member keeps the incoming pointer a separate
       value, which puts the anim state in r3. */
    StaC5SpotObj* obj = (StaC5SpotObj*)&arg->control;
    ActorAnimState* anim = obj->animState;

    if (g_GameLogic.gameStatus == 0xB) {
        return;
    }
    if (g_GameLogic.gameStatus == 3) {
        if (obj->unk99 == 0) {
            resetSpotObj(obj);
        }
        return;
    }
    if (obj->unk99 != 0) {
        obj->unk99 = 0;
    }
    if (g_GameLogic.gameStatus == 0) {
        if (obj->unkC6 >= 4) {
            resetSpotObj(obj);
        }
        return;
    }
    if (anim->playAnim != 0) {
        AnimateActorBones(anim->actor);
    }
    switch (obj->unkC6) {
    case 0:
    case 1:
        fn_3_F082C(obj);
        break;
    case 2:
        fn_3_F0224(obj);
        break;
    case 4:
        fn_3_EF930((StaC5PlacedObj*)obj);
        break;
    case 5:
        fn_3_EF890_resetElems((OuterStruct_F13F8*)obj);
        CTRLSetScale(&obj->control, 2.0f, 0.1f, 2.0f);
        obj->unkC6 = 6;
        obj->unkC7 = 75;
        break;
    case 6:
        /* Flattened: blink for 75 frames, then move out of sight. */
        if (obj->unkC7 == 0) {
            CTRLSetTranslation(&obj->control, obj->x, 100.0f, obj->z);
        } else {
            if (obj->unkC7 % 6 == 0) {
                obj->flag90_7 = 0;
            } else {
                obj->flag90_7 = 1;
            }
            obj->unkC7--;
        }
        break;
    }
}

// .text:0x000F13F8 size:0x50 mapped:0x8073048C
void fn_3_F13F8(OuterStruct_F13F8* arg0) {
    InnerStruct_F13F8* p = arg0->unk74;
    DeepStruct_F13F8* q = p->unk0;
    u32 i;

    for (i = 0; i < (u32)q->unk6; i++) {
        ElemStruct_F13F8* elem = q->unk18[i];
        elem->unk60 = 0;
        elem->unkA4 = 0;
    }
    arg0->unk74->unk58 = 0;
}

// .text:0x000F1448 size:0xD0 mapped:0x807304DC
void fn_3_F1448(StaC5SpotObj* obj) {
    obj->x = lbl_3_data_1B9A4[obj->spotIdx].x;
    obj->y = lbl_3_data_1B9A4[obj->spotIdx].y;
    obj->z = lbl_3_data_1B9A4[obj->spotIdx].z;
    obj->rot = -lbl_3_data_1B9A4[obj->spotIdx].rot;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, obj->x, -obj->y, obj->z);
    CTRLSetRotation(&obj->control, 0.0f, obj->rot, 0.0f);
    CTRLSetScale(&obj->control, 1.0f, 1.0f, 1.0f);
}

// .text:0x000F1518 size:0x15C mapped:0x807305AC
void fn_3_F1518(StaC5SpotObj* obj) {
    resetSpotObj(obj);
}

// .text:0x000F1674 size:0xDC mapped:0x80730708
void fn_3_F1674(void) {
    s32 stadium = g_d_GameSettings.StadiumID;
    u8 vol;
    u8 pan;
    SND_VOICEID vid;

    if (g_d_GameSettings.GameModeSelected == 6) {
        vol = lbl_3_data_84B8[0][5].vol;
    } else {
        vol = lbl_3_data_8404[stadium][5].vol;
    }
    vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 5, vol, 0x3F, 0);
    if (g_d_GameSettings.GameModeSelected == 6) {
        pan = lbl_3_data_84B8[0][5].pan;
    } else {
        pan = lbl_3_data_8404[stadium][5].pan;
    }
    sndFXCtrl(vid, 0x5B, pan);
    fn_3_65A8();
    fn_3_27648();
    g_FieldingLogic.unk_13B = 1;
}

// .text:0x000F1750 size:0x154 mapped:0x807307E4
extern u8 lbl_3_bss_B219;

static inline void fn_3_F3A5C_inline(StaC5PlacedObj* obj, f32 x, f32 y, f32 z, f32 rotY) {
    obj->pos.x = x;
    obj->pos.y = y;
    obj->pos.z = z;
    obj->rotY = rotY;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation(&obj->control, 0.0f, rotY, 0.0f);
}

static inline void fn_3_F3AE0_inline(StaC5PlacedObj* obj) {
    obj->homeX = lbl_3_data_1B884[obj->targetIdx].pos.x;
    obj->homeZ = lbl_3_data_1B884[obj->targetIdx].pos.z;
    fn_3_F3A5C_inline(obj, obj->homeX, 10.0f, obj->homeZ, -lbl_3_data_1B884[obj->targetIdx].rot);
}

static inline void fn_3_F3BB0_inline(StaC5PlacedObj* obj) {
    fn_3_F3AE0_inline(obj);
    obj->unkC1 = 0;
    obj->flag90_7 = 1;
    obj->animState = &g_hugeAnimStruct.animTable->entries[lbl_3_bss_B219 + obj->targetIdx].anim;
    obj->unkC4 = 0;
    obj->unk99 = 1;
}

void fn_3_F1750(StaC5PlacedObj* obj, struct hugeAnimStruct* anim) {
    ActorAnimState* state = obj->animState;

    if (!fn_800B4A94((AnimLevel1*)state->actor, anim)) {
        fn_3_F3BB0_inline(obj);
    } else {
        AnimateActorBones(state->actor);
    }
}

// .text:0x000F18A4 size:0x98 mapped:0x80730938
extern u8 lbl_3_bss_B218;

void fn_3_F18A4(StaC5PlacedObj* obj) {
    ActorAnimState* state = &g_hugeAnimStruct.animTable->entries[lbl_3_bss_B218].anim;
    obj->animState = state;
    state->time = 0.0f;
    state->setTime = 1;
    fn_800B4CA0(state->actor, state->time);
    obj->rotY += 180.0;
    AnimateActorBones(state->actor);
}

// .text:0x000F193C size:0x4F0 mapped:0x807309D0
void fn_3_F193C(StaC5PlacedObj* obj) {
    return;
}

// .text:0x000F1E2C size:0x4D0 mapped:0x80730EC0
void fn_3_F1E2C(void) {
    return;
}

// .text:0x000F22FC size:0x14C mapped:0x80731390
extern u8 lbl_3_bss_B21B;
extern u8 lbl_3_bss_B21C;

// Turn a fielder to face this object, then release every object that was waiting on that fielder.
void fn_3_F22FC(StaC5PlacedObj* obj, s32 fielderIdx) {
    Vec dir;
    StadiumObjectElem* elem;
    u32 i;
    s32 idx;

    idx = (s8)fielderIdx;
    PSVECSubtract((Vec*)g_Fielders[idx].pos, (Vec*)&obj->pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    fn_3_253A4(idx, fn_3_9FB8C(dir.x, dir.z));
    fn_800527C4((Vec*)&obj->pos);
    for (i = 0; i < lbl_3_bss_B21C; i++) {
        elem = &lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21B + i];
        if (elem->unkC6 == 3 && (s8)elem->unkC1 == (s8)fielderIdx) {
            elem->unkB8 = 0.017453292f * (-elem->unkAC_f32 - 180.0f);
            elem->unkC6 = 4;
            elem->unk_0xBC = 0.5f;
            g_Fielders[idx].unk_0x217--;
        }
    }
}

// .text:0x000F2448 size:0x2DC mapped:0x807314DC
/* FAKEMATCH: fabs has to be an inline function (not the math.h macro) for the register order. */
static inline f64 fabsInline(f64 x) {
    return __fabs(x);
}


/* Fielder slots tested against a placed object, in order. */
typedef struct StaC5FielderOrder {
    u8 fielders[7];
} StaC5FielderOrder;
extern const StaC5FielderOrder lbl_3_rodata_2CEC;

// Find the first fielder standing inside this object's 6-by-3.5 box (in its rotated frame) at a
// matching height; plays the bump sound and returns the fielder slot, or -1 if there is none.
s32 fn_3_F2448(StaC5PlacedObj* obj) {
    StaC5FielderOrder order = lbl_3_rodata_2CEC;
    Vec diff;
    VecXYZ bonePos;
    f32 localX;
    f32 localZ;
    f32 cosX;
    f32 sinX;
    f32 sinZ;
    f32 cosZ;
    f32 reach;
    u32 i;
    Fielder* fielder;

    /* The original evaluates an unused sin/cos pair first. */
    sin(-(0.017453292f * obj->rotY));
    cos(-(0.017453292f * obj->rotY));
    for (i = 0; i < 7; i++) {
        fielder = &g_Fielders[order.fielders[i]];
        memset(&bonePos, 0, sizeof(VecXYZ));
        fn_8001B728(order.fielders[i], 4, &bonePos);
        bonePos.y *= -1.0f;
        if (bonePos.y < obj->pos.y) {
            reach = fielder->unk16C;
        } else {
            reach = 4.6666665f;
        }
        if (!(reach < fabs(bonePos.y - obj->pos.y)) && fielder != NULL && fielder->unk210 == 0) {
            PSVECSubtract((Vec*)fielder->pos, (Vec*)&obj->pos, &diff);
            cosX = cos(-(0.017453292f * obj->rotY));
            sinX = sin(-(0.017453292f * obj->rotY));
            sinZ = sin(-(0.017453292f * obj->rotY));
            cosZ = cos(-(0.017453292f * obj->rotY));
            localX = fabsInline(diff.x * cosX + diff.z * sinX);
            localZ = fabsInline(diff.x * -sinZ + diff.z * cosZ);
            if (localX <= 3.0 && localZ <= 1.75) {
                playStadiumSound(4);
                return (s8)order.fielders[i];
            }
        }
    }
    return -1;
}

// .text:0x000F2724 size:0x214 mapped:0x807317B8
// Flag another placed object as hit (state 5, with sound) when it lies inside this object's
// 6-by-3.5 box, measured in this object's rotated frame (rotY in degrees).
void fn_3_F2724(StaC5PlacedObj* obj, StaC5PlacedObj* other) {
    Vec diff;
    f32 localX;
    f32 localZ;
    f32 cosX;
    f32 sinX;
    f32 sinZ;
    f32 cosZ;

    /* The original evaluates an unused sin/cos pair first. */
    sin(-(0.017453292f * obj->rotY));
    cos(-(0.017453292f * obj->rotY));
    PSVECSubtract((Vec*)&other->pos, (Vec*)&obj->pos, &diff);
    diff.y = 0.0f;
    cosX = cos(-(0.017453292f * obj->rotY));
    sinX = sin(-(0.017453292f * obj->rotY));
    sinZ = sin(-(0.017453292f * obj->rotY));
    cosZ = cos(-(0.017453292f * obj->rotY));
    localX = fabsInline(diff.x * cosX + diff.z * sinX);
    localZ = fabsInline(diff.x * -sinZ + diff.z * cosZ);
    if (localX <= 3.0 && localZ <= 1.75) {
        other->unkC6 = 5;
        playStadiumSound(11);
    }
}

// .text:0x000F2938 size:0x6C4 mapped:0x807319CC
void fn_3_F2938(void) {
    return;
}

// .text:0x000F2FFC size:0x1E4 mapped:0x80732090
/* Control points of the degree-6 Bezier path walked by a placed object (see fn_3_F38D4). */
extern Vec lbl_3_bss_B260[7];

static inline f64 signOf(f32 value) {
    return value / fabsInline(value);
}

// Build the path from the object's home through (x, z) and out to the side wall at x = +-80.
void fn_3_F2FFC(StaC5PlacedObj* obj, f32 x, f32 z) {
    Vec dir;
    s8 side;

    side = signOf(x - obj->homeX);
    if (side == 0) {
        side = -signOf(obj->homeX);
    }
    dir.x = x - obj->homeX;
    dir.y = 0.0f;
    dir.z = z - obj->homeZ;
    PSVECNormalize(&dir, &dir);
    lbl_3_bss_B260[0].x = obj->homeX + 10.0f * dir.x;
    lbl_3_bss_B260[0].y = 0.0f;
    lbl_3_bss_B260[0].z = obj->homeZ + 10.0f * dir.z;
    lbl_3_bss_B260[1].x = obj->homeX + 0.33333334f * (x - obj->homeX);
    lbl_3_bss_B260[1].y = 0.0f;
    lbl_3_bss_B260[1].z = obj->homeZ + 0.33333334f * (z - obj->homeZ);
    lbl_3_bss_B260[2].x = obj->homeX + 0.6666667f * (x - obj->homeX);
    lbl_3_bss_B260[2].y = 0.0f;
    lbl_3_bss_B260[2].z = obj->homeZ + 0.6666667f * (z - obj->homeZ);
    lbl_3_bss_B260[3].x = x;
    lbl_3_bss_B260[3].y = 0.0f;
    lbl_3_bss_B260[3].z = z;
    lbl_3_bss_B260[4].x = x + ((f32)(side * 80) - x) / 3.0f;
    lbl_3_bss_B260[4].y = 0.0f;
    lbl_3_bss_B260[4].z = z;
    lbl_3_bss_B260[5].x = x + 2.0f * ((f32)(side * 80) - x) / 3.0f;
    lbl_3_bss_B260[5].y = 0.0f;
    lbl_3_bss_B260[5].z = z;
    lbl_3_bss_B260[6].x = (f32)(side * 80);
    lbl_3_bss_B260[6].y = 0.0f;
    lbl_3_bss_B260[6].z = z;
}

// .text:0x000F31E0 size:0x5DC mapped:0x80732274
void fn_3_F31E0(void) {
    return;
}

// .text:0x000F37BC size:0x118 mapped:0x80732850
static inline u32 binomial(u32 n, u32 k) {
    u32 result = 1;
    u32 i;

    for (i = 1; i <= k; i++) {
        result = result * (n - i + 1) / i;
    }
    return result;
}

u32 fn_3_F37BC(u32 n, u32 k) {
    u32 result = 1;
    u32 i;

    for (i = 1; i <= k; i++) {
        result = result * (n - i + 1) / i;
    }
    return result;
}

// .text:0x000F38D4 size:0x130 mapped:0x80732968
extern u32 lbl_3_bss_B244[7];

void fn_3_F38D4(void) {
    u32 i;

    for (i = 0; i < 7; i++) {
        lbl_3_bss_B244[i] = binomial(6, i);
    }
}

// .text:0x000F3A04 size:0x58 mapped:0x80732A98
void fn_3_F3A04(OuterStruct_F13F8* arg0) {
    u32 i;
    for (i = 0; i < (u32)arg0->unk74->unk0->unk6; i++) {
        // Empty loop
    }
}

// .text:0x000F3A5C size:0x84 mapped:0x80732AF0
void fn_3_F3A5C(StaC5PlacedObj* obj, f32 x, f32 y, f32 z, f32 rotY) {
    fn_3_F3A5C_inline(obj, x, y, z, rotY);
}

// .text:0x000F3AE0 size:0xD0 mapped:0x80732B74
void fn_3_F3AE0(StaC5PlacedObj* obj) {
    fn_3_F3AE0_inline(obj);
}

// .text:0x000F3BB0 size:0x120 mapped:0x80732C44
void fn_3_F3BB0(StaC5PlacedObj* obj) {
    fn_3_F3BB0_inline(obj);
}

// .text:0x000F3CD0 size:0x22C mapped:0x80732D64
void fn_80033620(void);
void fn_80033F64(f32 a, f32 b, f32 c);

BOOL fn_3_F3CD0(struct Struct_800339F0_Result* obj) {
    StaC2Particle* p;
    s32 count;

    count = 0;
    p = (StaC2Particle*)obj->listHead;
    fn_80033620();
    do {
        if (p->unk48 <= 0 && p->unk4A != 0) {
            fn_80033F64(p->unk38, p->unk3C, p->unk20);
            fn_80033CC8(p, obj->field_0x10);
            if (-p->unk48 < 5) {
                p->unk38 = p->unk38 + (p->unk28 - 10.0) / 5.0;
                p->unk3C = p->unk38;
                p->unk43 += 12.0;
            } else {
                p->unk38 = p->unk38 + (p->unk2C - p->unk28) / 495.0f;
                p->unk3C = p->unk38;
                p->unk43 = p->unk43 + -60.0 / (0x1EF - p->unk4F);
                if (p->unk43 >= 0x3C) {
                    p->unk43 = 0;
                }
            }
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->unk20 = p->unk1C * p->unk24 + p->unk20;
            p->unk4A--;
        }
        p->unk48--;
        if (p->unk4A != 0) {
            count++;
        }
        p = p->next;
    } while (p != NULL);
    return count == 0;
}

// .text:0x000F3EFC size:0x3A4 mapped:0x80732F90
extern u32 lbl_3_bss_B560;

/* FAKEMATCH: auto_inline lets fn_3_F42A0 inline fn_3_F3EFC while keeping its out-of-line copy. */
#pragma auto_inline on
// Set up the particles that trail a path-walking object: scattered around the path's first control
// point, sinking slowly, each starting one frame after the previous and living 500 frames in all.
void fn_3_F3EFC(struct Struct_800339F0_Result* obj) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;
    s32 i;

    obj->field_0x10 = lbl_3_bss_B560;
    for (i = 0; p != NULL; p = p->next, i++) {
        p->unk38 = p->unk3C = 10.0f;
        p->vel.z = 0.0f;
        p->vel.x = 0.0f;
        p->vel.y = -0.05f;
        p->pos.x = lbl_3_bss_B260[0].x + (rand() % 600 - 300) / 100.0;
        p->pos.y = -16.5 + (rand() % 600 - 300) / 100.0;
        p->pos.z = lbl_3_bss_B260[0].z + (rand() % 600 - 300) / 100.0;
        p->unk28 = 25.0 + (rand() % 300 - 150) / 10.0f;
        p->unk2C = 40.0 + (rand() % 300 - 150) / 10.0f;
        p->unk48 = p->unk4F = i;
        p->unk40[0] = p->unk40[1] = p->unk40[2] = 0xFF;
        p->unk43 = 0;
        p->unk4A = 500 - p->unk4F;
        p->unk1C = 0.3 + (rand() % 50) / 100.0f;
        p->unk20 = 0.0f;
        p->unk24 = 1 - rand() % 2 * 2;
        p->unk4D = 0xF;
        p->unk4E = 0;
    }
}

// .text:0x000F42A0 size:0x3CC mapped:0x80733334
// Start the trail-particle emitter (drawn by fn_3_F3CD0) if a slot is free.
void fn_3_F42A0(void) {
    struct Struct_800339F0_Result* obj = (struct Struct_800339F0_Result*)fn_80033A24((void (*)(void))fn_3_F3CD0, 0x80, 0, 8, 1, 0);

    if (obj != NULL) {
        fn_3_F3EFC(obj);
    }
}
#pragma auto_inline reset

// .text:0x000F466C size:0x30 mapped:0x80733700
// .text:0x000F466C size:0x30 mapped:0x80733700
void fn_3_27648(void);

void fn_3_F466C(void) {
    fn_3_27648();
    g_FieldingLogic.unk_13B = 1;
}

// .text:0x000F469C size:0x4 mapped:0x80733730
void fn_3_F469C(void) {
    return;
}

// .text:0x000F46A0 size:0x500 mapped:0x80733734
void fn_3_F46A0(StaC5DriftObj* obj) {
    return;
}

// .text:0x000F4BA0 size:0xAC mapped:0x80733C34
void fn_3_F4BA0(StaC5DriftObj* obj) {
    Vec target;
    Vec diff;

    PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    target.x = lbl_3_data_1B884[obj->targetIdx].pos.x;
    target.y = lbl_3_data_1B884[obj->targetIdx].pos.y;
    target.z = lbl_3_data_1B884[obj->targetIdx].pos.z;
    PSVECSubtract(&target, &obj->pos, &diff);
    obj->vel.x = 0.2f * diff.x;
    obj->vel.z = 0.2f * diff.z;
}

// .text:0x000F4C4C size:0xB4 mapped:0x80733CE0
void fn_3_F4C4C(StaC5DriftObj* obj) {
    f32 rad;
    f32 s;
    f32 c;

    rad = -obj->angle;
    rad = 0.017453292f * rad;
    s = sin(rad);
    obj->vel.x = 3.0f * s;
    obj->vel.y = 0.0f;
    c = cos(rad);
    obj->vel.z = 3.0f * -c;
    PSVECScale(&obj->vel, -1.0f, &obj->vel);
}

// .text:0x000F4D00 size:0xAC mapped:0x80733D94
void fn_3_F4D00(StaC5DriftObj* obj) {
    Vec diff;
    Vec target;

    PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    target.x = lbl_3_data_1B884[obj->targetIdx].pos.x;
    target.y = lbl_3_data_1B884[obj->targetIdx].pos.y;
    target.z = lbl_3_data_1B884[obj->targetIdx].pos.z;
    PSVECSubtract(&target, &obj->pos, &diff);
    obj->vel.x = 0.2f * diff.x;
    obj->vel.z = 0.2f * diff.z;
}

// .text:0x000F4DAC size:0x210 mapped:0x80733E40
extern u8 lbl_3_bss_B21F;
extern u8 lbl_3_bss_B220;

void fn_3_F4DAC(void) {
    Vec v;
    Vec n;
    Vec ref = {0.0f, 0.0f, 1.0f};
    u8 step = 100 / lbl_3_bss_B220;
    u8 i = 0;
    f32 mag;
    f32 ang;
    f32 t;
    u8 r;
    StadiumObjectElem* obj;

    v.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    v.y = 0.0f;
    v.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    PSVECNormalize(&v, &n);
    mag = PSVECMag(&v);
    ang = 57.29578f * (f32)acos(PSVECDotProduct(&n, &ref));
    if (ang < 18.0f) {
        r = fn_3_B7F70(100);
        while (r / step) {
            step += 100 / lbl_3_bss_B220;
            i++;
        }
        obj = &lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_B21F];
    } else if (n.x < 0.0f) {
        obj = &lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21F];
    } else {
        obj = &lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21F + 1];
    }
    t = ang / 45.0f;
    if (!(mag > 90.0 * (1.0 - t) + 73.0f * t)) {
        if (mag > 52.0f) {
            obj->unkC4 = 1;
        } else {
            obj->unkC4 = 2;
        }
    }
}

// .text:0x000F4FBC size:0x710 mapped:0x80734050
void fn_3_F4FBC(StaC5DriftObj* obj) {
    return;
}

// .text:0x000F56CC size:0x564 mapped:0x80734760
/* Same as fn_3_F3BB0_inline with the anim-table base passed by address (see resetDriftObj). */
static inline void resetPlacedObj(StaC5PlacedObj* obj, u8* animBase) {
    fn_3_F3AE0_inline(obj);
    obj->unkC1 = 0;
    obj->flag90_7 = 1;
    obj->animState = &g_hugeAnimStruct.animTable->entries[*animBase + obj->targetIdx].anim;
    obj->unkC4 = 0;
    obj->unk99 = 1;
}

// Put a drift object and its partner back at their start, drop its effect and stop its emitter.
/* The anim-table base is passed by address so that fn_3_F56CC can address it off its .bss base. */
static inline void resetDriftObj(StaC5DriftObj* obj, u8* animBase) {
    obj->pos.x = lbl_3_data_1B884[obj->targetIdx].pos.x;
    obj->pos.y = lbl_3_data_1B884[obj->targetIdx].pos.y;
    obj->pos.z = lbl_3_data_1B884[obj->targetIdx].pos.z;
    obj->angle = -lbl_3_data_1B884[obj->targetIdx].rot;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation(&obj->control, 0.0f, obj->angle, 0.0f);
    obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
    if (obj->fx != NULL) {
        if (obj->fx->unk8 != 0) {
            fn_80033964((u32)obj->fx);
            obj->fx = NULL;
        } else {
            obj->fx = NULL;
        }
    }
    if (obj->partner != NULL) {
        resetPlacedObj(obj->partner, animBase);
    }
    obj->unk99 = 1;
    obj->unkC4 = 0;
    if (lbl_3_data_1B820.emitter0 != -1) {
        fn_3_8B890(lbl_3_data_1B820.emitter0);
        lbl_3_data_1B820.emitter0 = -1;
    }
}

// Move a drift object by its velocity and steer it toward its target point (20% of the gap).
static inline void stepDriftObj(StaC5DriftObj* obj) {
    Vec target;
    Vec diff;

    PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    target.x = lbl_3_data_1B884[obj->targetIdx].pos.x;
    target.y = lbl_3_data_1B884[obj->targetIdx].pos.y;
    target.z = lbl_3_data_1B884[obj->targetIdx].pos.z;
    PSVECSubtract(&target, &obj->pos, &diff);
    obj->vel.x = 0.2f * diff.x;
    obj->vel.z = 0.2f * diff.z;
}

// Per-frame update of a drift object: reset between plays, run its state during a play.
void fn_3_F56CC(StaC5DriftObj* obj) {
    StaC5Bss_AEE0* bss = &lbl_3_bss_AEE0;

    if (g_d_GameSettings.GameModeSelected == 7) {
        return;
    }
    if (g_GameLogic.gameStatus == 3) {
        resetDriftObj(obj, &bss->unk339);
        obj->update = fn_3_F46A0;
    } else if (g_GameLogic.gameStatus != 2) {
        if (g_GameLogic.gameStatus == 0) {
            resetDriftObj(obj, &bss->unk339);
        }
        if (bss->unk1 != 0) {
            bss->unk1 = 0;
        }
        if (bss->unk2 != 0) {
            bss->unk2 = 0;
        }
    } else {
        if (obj->unk99 != 0) {
            obj->unk99 = 0;
        }
        if (obj->partner != NULL) {
            fn_3_F193C(obj->partner);
        }
        switch (obj->unkC4) {
        case 0:
        case 1:
        case 2:
            fn_3_F4FBC(obj);
            break;
        case 3:
            stepDriftObj(obj);
            break;
        }
    }
}

// .text:0x000F5C30 size:0x248 mapped:0x80734CC4
void fn_3_F5C30(StaC5DriftObj* obj) {
    resetDriftObj(obj, &lbl_3_bss_B219);
}

extern char lbl_3_rodata_2DB8[];
extern char lbl_3_rodata_2F10[];

void* fn_800ACF34(u32 align, u32 size);
void fn_800ACF14(void* block);
void fn_800C07BC(void* base, void* work, u32 count, u32 size, s32 (*compare)(f32*, f32*));

/* FAKEMATCH: auto_inline lets fn_3_F6084 inline fn_3_F5E78 and fn_3_F5F4C while keeping their
   out-of-line copies. */
#pragma auto_inline on
// .text:0x000F5E78 size:0x84 mapped:0x80734F0C
s32 fn_3_F5E78(u8 arg0) {
    u32 i;
    for (i = lbl_3_common_bss_350E4[0].memcpyCount; i != 0; i--) {
        if (lbl_3_common_bss_350E4[0].idEntries[i - 1].id == arg0) {
            return i - 1;
        }
    }
    OSPanic(lbl_3_rodata_2DB8, 0x637, lbl_3_rodata_2F10);
    return 0;
}

// .text:0x000F5EFC size:0x2C mapped:0x80734F90
s32 fn_3_F5EFC(unknown_tri_compare* a, unknown_tri_compare* b) {
    u32 valA = a->value;
    u32 valB = b->value;

    if (valA < valB) {
        return -1;
    }
    return valA > valB;
}

// .text:0x000F5F28 size:0x24 mapped:0x80734FBC
s32 fn_3_F5F28(f32* a, f32* b) {
    f32 fa = *a;
    f32 fb = *b;
    if (fa < fb) {
        return -1;
    }
    return fa > fb;
}

// .text:0x000F5F4C size:0x138 mapped:0x80734FE0
void fn_3_F5F4C(MtxPtr m) {
    Vec ball;
    StadiumIdEntry* entry;
    StadiumObjectElem* elem;
    u32 i;

    memcpy(&ball, &g_Ball.AtBat_Contact_BallPos, sizeof(ball));
    PSMTXMultVec(m, &ball, &ball);
    for (i = 0; i < lbl_3_common_bss_350E4[0].memcpyCount; i++) {
        entry = &lbl_3_common_bss_350E4[0].idEntries[i];
        elem = &lbl_3_common_bss_350E4[0].src[entry->id];
        if (elem->flag90_80) {
            if (elem->unk9D == 1) {
                entry->unk0 = 1.0f;
            } else if (entry->unk0 < 2.0f + ball.z) {
                entry->unk0 = 1.0f;
            } else if (entry->unk0 > 10.0f + ball.z) {
                entry->unk0 = 0.25f;
            } else {
                entry->unk0 = 1.0 - 0.75f * ((entry->unk0 - (2.0f + ball.z)) / 8.0f);
            }
        }
    }
}

// .text:0x000F6084 size:0x480 mapped:0x80735118
// Build the stadium objects' draw order for view matrix m: hidden objects first, then visible
// ones without depth sorting, then the depth-sorted ones by view-space z. Each drifting object is
// kept behind its partner, and objects near the ball are faded (fn_3_F5F4C).
void fn_3_F6084(MtxPtr m, StadiumIdEntry* entries) {
    Vec pos;
    StadiumIdEntry tmp;
    StadiumObjectElem* obj;
    StadiumObjectElem* elem;
    StaC5DriftObj* drift;
    void* buf;
    s32 i;
    s32 count;
    s32 back;
    u32 a;
    u32 b;

    if (lbl_3_common_bss_350E4[0].unk6C != 0) {
        count = 0;
        elem = &lbl_3_common_bss_350E4[0].src[lbl_3_common_bss_350E4[0].memcpyCount - 1];
        i = lbl_3_common_bss_350E4[0].memcpyCount - 1;
        do {
            if (!elem->flag90_80) {
                entries[count].unk0 = -512.0f;
                entries[count].id = i;
                count++;
            }
            elem--;
        } while (i-- != 0);
        elem = &lbl_3_common_bss_350E4[0].src[lbl_3_common_bss_350E4[0].memcpyCount - 1];
        i = lbl_3_common_bss_350E4[0].memcpyCount - 1;
        back = i;
        do {
            if (elem->flag90_80) {
                /* obj is the element of the previous pass and is not set on the first one
                   (original bug: the target reads through whatever is in r3). */
                if (obj->unk9D == 4) {
                    entries[lbl_3_common_bss_350E4[0].memcpyCount - 1].unk0 = -1.0f;
                    entries[lbl_3_common_bss_350E4[0].memcpyCount - 1].id = i;
                } else if (elem->flag90_20) {
                    CTRLGetTranslation(&elem->control, &pos.x, &pos.y, &pos.z);
                    PSMTXMultVec(m, &pos, &pos);
                    back--;
                    entries[back].unk0 = pos.z;
                    entries[back].id = i;
                } else {
                    entries[count].unk0 = -512.0f;
                    entries[count].id = i;
                    count++;
                }
            }
            elem--;
            obj = elem;
        } while (i-- != 0);
        buf = fn_800ACF34(0x20, (lbl_3_common_bss_350E4[0].memcpyCount - back) * sizeof(StadiumIdEntry));
        fn_800C07BC(&entries[back], buf, lbl_3_common_bss_350E4[0].memcpyCount - back, sizeof(StadiumIdEntry), fn_3_F5F28);
        fn_800ACF14(buf);
        for (i = 0; i < lbl_3_bss_B220; i++) {
            drift = (StaC5DriftObj*)&lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21F + i];
            a = fn_3_F5E78(drift->unkC5);
            b = fn_3_F5E78(drift->partner->unkC5);
            if (a > b) {
                tmp = entries[a];
                entries[a] = entries[b];
                entries[b] = tmp;
            }
        }
        fn_3_F5F4C(m);
    } else {
        elem = lbl_3_common_bss_350E4[0].src;
        for (i = 0; i < (s32)lbl_3_common_bss_350E4[0].memcpyCount; i++) {
            CTRLGetTranslation(&elem->control, &pos.x, &pos.y, &pos.z);
            entries[i].unk0 = 1.0f;
            entries[i].id = i;
        }
    }
}
#pragma auto_inline reset

// .text:0x000F6504 size:0xC4 mapped:0x80735598
struct StadiumModel* fn_3_F6504(s32 index, Mtx m) {
    StadiumObjectElem* obj = &lbl_3_common_bss_350E4[0].src[index];

    if (obj->unk9D == 2) {
        if (obj->unkC6 < 3 && g_Ball.ballState != 1) {
            CTRLBuildMatrix(&obj->control, m);
        } else {
            return NULL;
        }
    } else if (obj->unk9D == 0) {
        if (obj->unkC1 == 2) {
            return NULL;
        }
        if (g_Ball.AtBat_ContactResult >= 2) {
            return NULL;
        }
        CTRLBuildMatrix(&obj->control, m);
    } else {
        CTRLBuildMatrix(&obj->control, m);
    }
    return lbl_3_common_bss_350E4[0].src[index].unk_78;
}

extern u8 lbl_3_bss_B21A;

/* Local object control; the original local is 0x14 bytes larger than Control. */
typedef struct {
    Control control;
    u8 _pad3C[0x14];
} StaC5ObjControl;

// .text:0x000F65C8 size:0x100 mapped:0x8073565C
void fn_3_F65C8(s32* count) {
    StaC5ObjControl control;
    Mtx m;
    StadiumObjectElem* obj;
    struct StadiumModel* model;
    u16 start;

    obj = &lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21A];
    start = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
    lbl_3_common_bss_350E4[0].unk40[*count] = start;
    lbl_3_common_bss_350E4[0].unk44[start] = lbl_3_bss_B21A;
    lbl_3_common_bss_350E4[0].unk3C[*count]++;
    model = obj->unk_78;
    control.control.type = 0;
    CTRLBuildMatrix(&control.control, m);
    fn_3_B8464(m, model);
    fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
    (*count)++;
}

// .text:0x000F66C8 size:0x270 mapped:0x8073575C
// Append each boundary-quad object to the collision list, with its model placed at two opposite
// corners of the quad's bounding box.
void fn_3_F66C8(s32* count) {
    StaC5ObjControl control;
    Mtx m;
    struct StadiumModel* model;
    u16 start;
    s32 i;
    s32 index;
    StadiumObjectElem* object;
    s32 j;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;

    fn_3_B8574();
    for (i = 0; i < lbl_3_bss_B21C; i++) {
        start = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
        lbl_3_common_bss_350E4[0].unk40[*count] = start;
        index = lbl_3_bss_B21B + i;
        lbl_3_common_bss_350E4[0].unk44[start] = index;
        lbl_3_common_bss_350E4[0].unk3C[*count]++;
        object = &lbl_3_common_bss_350E4[0].src[index];
        minX = maxX = lbl_3_data_1B824[object->unk9C][0][0];
        minZ = maxZ = lbl_3_data_1B824[object->unk9C][0][1];
        for (j = 1; j < 4; j++) {
            if (minX > lbl_3_data_1B824[object->unk9C][j][0]) {
                minX = lbl_3_data_1B824[object->unk9C][j][0];
            } else if (maxX < lbl_3_data_1B824[object->unk9C][j][0]) {
                maxX = lbl_3_data_1B824[object->unk9C][j][0];
            }
            if (minZ > lbl_3_data_1B824[object->unk9C][j][1]) {
                minZ = lbl_3_data_1B824[object->unk9C][j][1];
            } else if (maxZ < lbl_3_data_1B824[object->unk9C][j][1]) {
                maxZ = lbl_3_data_1B824[object->unk9C][j][1];
            }
        }
        model = lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21B].unk_78;
        CTRLSetTranslation(&control.control, minX, 0.0f, maxZ);
        CTRLBuildMatrix(&control.control, m);
        fn_3_B8464(m, model);
        CTRLSetTranslation(&control.control, maxX, -5.0f, minZ);
        CTRLBuildMatrix(&control.control, m);
        fn_3_B8464(m, model);
        fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
        (*count)++;
        fn_3_B8574();
    }
}

/* FAKEMATCH: the collision-list builders reserve 8 bytes more than Control for their local. */
typedef struct StaC5WideControl {
    Control control;
    u8 _pad3C[0x8];
} StaC5WideControl;

// Append each moving stadium object to the collision list using its drift position.
/* FAKEMATCH: the object range is passed by address so that fn_3_F6C60 can address it off its
   .bss base while fn_3_F6938 uses the symbols directly. */
static inline void appendDriftObjects(s32* count, u8* first, u8* num) {
    Mtx m;
    StaC5WideControl control;
    struct StadiumModel* model;
    u16 start;
    s32 i;
    s32 index;
    StadiumObjectElem* object;
    StaC5DriftTarget* target;

    for (i = 0; i < *num; i++) {
        start = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
        lbl_3_common_bss_350E4[0].unk40[*count] = start;
        index = *first + i;
        lbl_3_common_bss_350E4[0].unk44[start] = index;
        lbl_3_common_bss_350E4[0].unk3C[*count]++;
        object = &lbl_3_common_bss_350E4[0].src[index];
        model = object->unk_78;
        control.control.type = 0;
        target = &lbl_3_data_1B884[object->unk9C];
        CTRLSetTranslation(&control.control, target->pos.x, -target->pos.y, target->pos.z);
        CTRLSetScale(&control.control, 1.5f, 1.5f, 1.5f);
        CTRLBuildMatrix(&control.control, m);
        fn_3_B8574();
        fn_3_B8464(m, model);
        fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
        (*count)++;
    }
}

// .text:0x000F6938 size:0x15C mapped:0x807359CC
void fn_3_F6938(s32* count) {
    appendDriftObjects(count, &lbl_3_bss_B21F, &lbl_3_bss_B220);
}

// .text:0x000F6A94 size:0x1CC mapped:0x80735B28
extern u8 lbl_3_bss_B21D;
extern u8 lbl_3_bss_B21E;

void fn_3_F6A94(s32* count) {
    Control control;
    Mtx m;
    struct StadiumModel* model;
    u16 start;
    s32 i;
    s32 j;

    start = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
    lbl_3_common_bss_350E4[0].unk40[*count] = start;
    j = start;
    for (i = 0; i < lbl_3_bss_B21E; i++) {
        lbl_3_common_bss_350E4[0].unk44[j] = lbl_3_bss_B21D + i;
        j++;
        lbl_3_common_bss_350E4[0].unk3C[*count]++;
    }
    fn_3_B8574();
    model = lbl_3_common_bss_350E4[0].src[lbl_3_bss_B21D].unk_78;
    control.type = 0;
    CTRLSetTranslation(&control, -50.0f, 0.0f, 40.0f);
    CTRLBuildMatrix(&control, m);
    fn_3_B8464(m, model);
    control.type = 0;
    CTRLSetTranslation(&control, 50.0f, -20.0f, 95.0f);
    CTRLBuildMatrix(&control, m);
    fn_3_B8464(m, model);
    if (lbl_3_common_bss_350E4[0].unk3C[*count] != 0) {
        fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
        (*count)++;
    }
}

// .text:0x000F6C60 size:0x36C mapped:0x80735CF4
/* Same as fn_3_F6A94, which only matches with its own copy of this body; the object range is
   passed by address for fn_3_F6C60's .bss base. */
static inline void appendPairObjects(s32* count, u8* first, u8* num) {
    Mtx m;
    StaC5WideControl control;
    struct StadiumModel* model;
    u16 start;
    s32 i;
    s32 j;

    start = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
    lbl_3_common_bss_350E4[0].unk40[*count] = start;
    j = start;
    for (i = 0; i < *num; i++) {
        lbl_3_common_bss_350E4[0].unk44[j] = *first + i;
        j++;
        lbl_3_common_bss_350E4[0].unk3C[*count]++;
    }
    fn_3_B8574();
    model = lbl_3_common_bss_350E4[0].src[*first].unk_78;
    control.control.type = 0;
    CTRLSetTranslation(&control.control, -50.0f, 0.0f, 40.0f);
    CTRLBuildMatrix(&control.control, m);
    fn_3_B8464(m, model);
    control.control.type = 0;
    CTRLSetTranslation(&control.control, 50.0f, -20.0f, 95.0f);
    CTRLBuildMatrix(&control.control, m);
    fn_3_B8464(m, model);
    if (lbl_3_common_bss_350E4[0].unk3C[*count] != 0) {
        fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
        (*count)++;
    }
}

// Allocate (once) and clear the stadium collision-list tables, then queue this stadium's objects.
void fn_3_F6C60(void) {
    StaC5Bss_AEE0* bss = &lbl_3_bss_AEE0;
    s32 count;
    u32 size;

    size = lbl_3_common_bss_350E4[0].memcpyCount * sizeof(u16) + lbl_3_common_bss_350E4[0].memcpyCount * sizeof(u32) + lbl_3_common_bss_350E4[0].memcpyCount * sizeof(u32) + lbl_3_common_bss_350E4[0].memcpyCount * 2 * sizeof(VecXYZ);
    if (lbl_3_common_bss_350E4[0].unk48 == NULL) {
        lbl_3_common_bss_350E4[0].unk48 = _OSAllocFromHeap(4, size);
        lbl_3_common_bss_350E4[0].unk3C = (u32*)&lbl_3_common_bss_350E4[0].unk48[lbl_3_common_bss_350E4[0].memcpyCount * 2];
        lbl_3_common_bss_350E4[0].unk44 = &lbl_3_common_bss_350E4[0].unk3C[lbl_3_common_bss_350E4[0].memcpyCount];
        lbl_3_common_bss_350E4[0].unk40 = (u16*)&lbl_3_common_bss_350E4[0].unk44[lbl_3_common_bss_350E4[0].memcpyCount];
    }
    memset(lbl_3_common_bss_350E4[0].unk48, 0, size);
    count = 0;
    if (bss->unk33E != 0) {
        appendPairObjects(&count, &bss->unk33D, &bss->unk33E);
    }
    if (bss->unk340 != 0) {
        appendDriftObjects(&count, &bss->unk33F, &bss->unk340);
    }
    if (bss->unk33C != 0) {
        fn_3_F66C8(&count);
    }
    lbl_3_common_bss_350E4[0].unk64 = count;
}

// .text:0x000F6FCC size:0x10 mapped:0x80736060
void fn_3_F6FCC(void) {
    lbl_3_bss_AEE8 = TRUE;
}

// .text:0x000F6FDC size:0x1468 mapped:0x80736070
void fn_3_F6FDC(void) {
    return;
}



s32 fn_3_EE0BC(u32 arg0) {
    s32 val = (arg0 >> 4) & 0xF;
    switch (val) {
        case 0:
        case 1:
            return 1;
        case 2:
        case 3:
            return 2;
        case 4:
            return 4;
        default:
            return 0;
    }
}
