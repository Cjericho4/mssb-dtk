#include "Unknown/gap_800B117C.h"
#include "stdarg.h"
#include "Dolphin/gx.h"
#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXPixel.h"

void DOVARender(void* obj, Mtx viewMtx, u8 lightCount, va_list* args);
void DOVARenderSkin(void* obj, Mtx viewMtx, Mtx* skinMatrices, Mtx* inverseMatrices, u8 lightCount, va_list* args);
void DOSetWorldMatrix(void* obj, MtxPtr matrix);

// .text:0x800B117C size:0xC
void fn_800B117C(u8 value) {
    lbl_803CBB34->unk8C = value;
}

// .text:0x800B1188 size:0x11C
/* Draw a screen-sized quad using an orthographic projection, then restore sprite state. */
void fn_800B1188(void) {
    f32 projection[7];
    u8 previousFlag;
    u32 renderMode;
    f32* out;
    u16 extent;

    memcpy(projection, lbl_803CBB38->projection, sizeof(projection));
    renderMode = lbl_803CBB38->renderMode;
    previousFlag = lbl_803CBB38->unk8C;
    extent = 1 << lbl_803CC1C8;
    lbl_801115F0[3].uv.s = extent;
    lbl_801115F0[2].uv.s = extent;
    lbl_801115F0[2].uv.t = extent;
    lbl_801115F0[1].uv.t = extent;
    out = lbl_803CBB34->projection;
    out[0] = 1.0f;
    out[1] = lbl_801115B0[0][0];
    out[2] = lbl_801115B0[0][3];
    out[3] = lbl_801115B0[1][1];
    out[4] = lbl_801115B0[1][3];
    out[5] = lbl_801115B0[2][2];
    out[6] = lbl_801115B0[2][3];
    lbl_803CBB34->unk8C = 1;
    if (lbl_803CBB34->renderMode != 0x4000001F) lbl_803CBB34->renderMode = 0x4000001F;
    DrawSprite(0x80, lbl_801115F0, 4, NULL, 0, 0);
    memcpy(lbl_803CBB34->projection, projection, sizeof(projection));
    lbl_803CBB34->unk8C = previousFlag;
    lbl_803CBB34->renderMode = renderMode;
}

// .text:0x800B12A4 size:0x38
void DrawNullSprite(Gap800B117CVertex* vertices, s32 count) {
    DrawSprite(152, vertices, count, NULL, 0, 0);
}

// .text:0x800B12DC size:0x38
void fn_800B12DC(Gap800B117CVertex* vertices, s32 count) {
    DrawSprite(160, vertices, count, NULL, 0, 0);
}

// .text:0x800B1314 size:0x3C
void fn_800B1314(Gap800B117CVertex* vertices, Gap800B117CTexture* texture, u32 height, u32 width) {
    DrawSprite(0x80, vertices, 4, texture, height, width);
}

// .text:0x800B1350 size:0x38
void DrawSprite_TexObj(Gap800B117CVertex* vertices, Gap800B117CTexture* texture) {
    DrawSprite(0x80, vertices, 4, texture, texture->height, texture->width);
}

// .text:0x800B1388 size:0x38
void fn_800B1388(Gap800B117CVertex* vertices) {
    DrawSprite(0x80, vertices, 4, NULL, 0, 0);
}

// .text:0x800B13C0 size:0xA8
// Draws `count` coloured vertices (primitive 0xA0, no texture) through the scratch buffer;
// every vertex gets the first corner record.
void fn_800B13C0(Gap800B117CPos* positions, u32* colors, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        memcpy(&lbl_803C8A24[i].pos, &positions[i], sizeof(Gap800B117CPos));
        lbl_803C8A24[i].color = colors[i];
        memcpy(lbl_803C8A24[i].corner, lbl_801115A0.corners[0], 4);
    }
    DrawSprite(0xA0, lbl_803C8A24, count, NULL, 0, 0);
}

// .text:0x800B1468 size:0x98
// Draws a textured quad of one colour at four positions.
void fn_800B1468(Gap800B117CPos* positions, u32 color, Gap800B117CTexture* texture) {
    Gap800B117CVertex vertices[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        memcpy(&vertices[i].pos, &positions[i], sizeof(Gap800B117CPos));
        vertices[i].color = color;
        memcpy(vertices[i].corner, lbl_801115A0.corners[i], 4);
    }
    DrawSprite(0x80, vertices, 4, texture, texture->height, texture->width);
}

// .text:0x800B1500 size:0x9BC
#pragma dont_inline on
void DrawSprite(s32 primitive, Gap800B117CVertex* vertices, s32 count, Gap800B117CTexture* texture, u32 height, u32 width) {
    return;
}

#pragma dont_inline off

// .text:0x800B1EBC size:0x2A4
void fn_800B1EBC(void) {
    return;
}

// .text:0x800B2160 size:0xC
void fn_800B2160(u8 value) {
    lbl_803CBB34->unk8A = value;
}

// .text:0x800B216C size:0x3C
BOOL fn_800B216C(u8 a, u32 b, u8 c) {
    u32 mode = a | (b << 1) | (c << 4) | 0x40000000;
    if (lbl_803CBB34->renderMode == mode) return 0;
    lbl_803CBB34->renderMode = mode;
    return 1;
}

// .text:0x800B21A8 size:0x98
void fn_800B21A8(s32 mode) {
    if (mode == 2) {
        u32 old = lbl_803CBB34->renderMode;
        if (fn_800B216C(1, 1, 1)) {
            lbl_803CBB34->savedRenderMode = old;
        }
    } else if (mode != 0) {
        fn_800B216C(1, 3, 1);
    } else {
        fn_800B216C(1, 7, 1);
    }
}

// .text:0x800B2240 size:0x294
/* Configure the GX pipeline and submit a completed sprite display list. */
void fn_800B2240(Gap800B117CSpriteSubmit* submission) {
    Mtx identity;
    GXTexObj texture;
    GXColor fog;
    Gap800B117CCommandBuffer* buffer = submission->buffer;

    GXSetScissor(lbl_803CC1CC, lbl_803CC1D0, lbl_803CBB28, lbl_803CBB2C);
    GXSetZMode(1U, GX_ALWAYS, 1U);
    GXSetZCompLoc(1U);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    fog.r = fog.g = fog.b = 0;
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, fog);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0U);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0U);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, (u8) lbl_803CC1C8);
    GXSetChanCtrl(GX_COLOR0A0, 0U, GX_SRC_VTX, GX_SRC_VTX, 0U, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1U);
    GXSetNumTexGens(1U);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3X4, GX_TG_TEX0, GX_IDENTITY, 0U, GX_PTIDENTITY);
    GXInitTexObj(&texture, lbl_80111580, 4U, 4U, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, 0U);
    GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0U, 0U, GX_ANISO_1);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXLoadTexObj(&texture, GX_TEXMAP1);
    GXSetNumTevStages(1U);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0U, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0U, GX_TEVPREV);
    GXSetNumIndStages(0U);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetProjectionv((f32*)lbl_803CBB40);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 0U);
    GXSetCurrentMtx(0U);
    GXCallDisplayList((void*)buffer->words[0], buffer->words[2] - buffer->words[0]);
}

// .text:0x800B24D4 size:0x48
void fn_800B24D4(s32 index) {
    lbl_803CC1D4 = index;
    lbl_803CBB34 = &lbl_802FEBF8.current[index];
    lbl_803CBB38 = &lbl_802FEBF8.previous[index];
    lbl_803CBB40 = &lbl_802FE918[index];
    lbl_803CC1C0 = &lbl_803CC1E4[index];
}

// .text:0x800B251C size:0x288
void fn_800B251C(void) {
    return;
}

// .text:0x800B27A4 size:0x38
void fn_800B27A4(s32 index) {
    u16 mask;
    if (index < 0) return;
    if (index > 14) return;
    lbl_803CC1C8 = index;
    mask = 1 << index;
    lbl_801115A0.mask6 = lbl_801115A0.mask8 = lbl_801115A0.maskA = lbl_801115A0.maskC = mask;
}

// .text:0x800B27DC size:0x78
// Stores the GPU projection type and six matrix coefficients for the active render state.
void fn_800B27DC(f32 matrix[3][4], s32 type) {
    Gap800B117CFlags* state = lbl_803CBB34;
    s32 column = type == 1 ? 3 : 2;
    state->projection[0] = type;
    state->projection[1] = matrix[0][0];
    state->projection[2] = matrix[0][column];
    state->projection[3] = matrix[1][1];
    state->projection[4] = matrix[1][column];
    state->projection[5] = matrix[2][2];
    state->projection[6] = matrix[2][3];
}

// .text:0x800B2854 size:0x274
void fn_800B2854(void) {
    return;
}

// .text:0x800B2AC8 size:0x84
void fn_800B2AC8(Gap800B117CDisplayAnimation* animation) {
    s32 i;
    Gap800B117CModel* model = animation->model;
    Gap800B117CDisplay* display;
    for (i = 0; i < animation->count; i++) {
        if ((animation->records[i].flags & 0x18) && animation->records[i].index != 0xFFFF) {
            display = model->displays[animation->records[i].index].display;
            fn_800BC824(display, fn_800BF068()->value);
        }
    }
}

// .text:0x800B2B4C size:0x8
void fn_800B2B4C(Gap800B117CObj* obj, f32 value) {
    obj->unk90 = value;
}

// .text:0x800B2B54 size:0x18
void fn_800B2B54(Gap800B117CObj* obj, u16 index, u8 value) {
    obj->entries[index]->unk134 = value;
}

// .text:0x800B2B6C size:0x8
void Set_FUN_800b2b6c(Gap800B117CObj* obj, s32 value) {
    obj->unk88 = value;
}

// .text:0x800B2B74 size:0x34
void fn_800B2B74(Gap800B117CObj* obj, u16 index) {
    DSInsertListObject(&obj->list, obj->list.Tail, (Ptr)obj->entries[index]);
}

// .text:0x800B2BA8 size:0x3C
s32 fn_800B2BA8(Gap800B117CObj* obj, u16 index, Gap800B117CObj* other, u16 otherIndex) {
    Gap800B117CObj* entry = obj->entries[index];
    s32 previous = entry->unk14;
    if (other != NULL) entry->unk14 = other->entries[otherIndex]->unk14;
    else entry->unk14 = 0;
    return previous;
}

// .text:0x800B2BE4 size:0x18
void fn_800B2BE4(Gap800B117CObj* obj, u16 index) {
    obj->entries[index]->unk14 = (s32)obj->entries[index]->entries;
}

// .text:0x800B2BFC size:0xC
void fn_800B2BFC(Gap800B117CObj* obj, s16 a, s16 b) {
    obj->unk80 = a;
    obj->unk82 = b;
}

// .text:0x800B2C08 size:0x8
void fn_800B2C08(Gap800B117CObj* obj, s16 value) {
    obj->unk84 = value;
}

// .text:0x800B2C10 size:0x34
void fn_800B2C10(Gap800B117CObj* obj, u16 index, Vec* vec) {
    PSMTXMultVec(obj->matrices[index], vec, vec);
}

// .text:0x800B2C44 size:0x44
void fn_800B2C44(Gap800B117CObj* obj, u16 index, Vec* vec) {
    vec->x = 0.0f;
    vec->y = 0.0f;
    vec->z = 0.0f;
    PSMTXMultVec(obj->matrices[index], vec, vec);
}

// .text:0x800B2C88 size:0x34
void fn_800B2C88(Gap800B117CObj* obj, u16 index, f32 matrix[3][4]) {
    PSMTXCopy(obj->matrices[index], matrix);
}

// .text:0x800B2CBC size:0xA0
// Rebuilds the actor's draw list: bones with geometry, ordered by ascending drawing priority.
void ACTSort(GameActor* actor) {
    u16 i;
    ActBone* cursor;
    actor->drawPriorityList.Head = NULL;
    actor->drawPriorityList.Tail = NULL;
    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->dispObj != NULL) {
            cursor = (ActBone*)actor->drawPriorityList.Head;
            while (cursor != NULL) {
                if (cursor->drawingPriority > actor->boneArray[i]->drawingPriority) {
                    break;
                }
                cursor = (ActBone*)cursor->drawPriorityLink.Next;
            }
            DSInsertListObject(&actor->drawPriorityList, (Ptr)cursor, (Ptr)actor->boneArray[i]);
        }
    }
}

// .text:0x800B2D5C size:0x74
void fn_800B2D5C(Gap800B117CObj* obj) {
    Gap800B117CSkinHeader* skin;
    GQRSetup5(8, 4, 8, 4);
    skin = obj->skinHeaders[0];
    if (skin->format == 0x40) {
        SKNIt(obj->entries, obj->skinOutput, skin->data);
    } else {
        fn_800BF2A8(obj->entries, obj->skinOutput, skin->data);
    }
}

// .text:0x800B2DD0 size:0x36C
void fn_800B2DD0(void) {
    return;
}

extern Mtx lbl_80111640;
extern f32 lbl_803CCF5C;
extern f32 lbl_803CCF60;
extern u32 lbl_803CC1E8;
void fn_800B84AC(Control* dst, Control* from, Control* to, f32 weight);
void CTRLBuildMatrix_FlipX(Control* control, Mtx m);
void CTRLBuildMatrix_FlipY(Control* control, Mtx m);


// .text:0x800B313C size:0x378
void fn_800B313C(GameActor* actor) {
    ControlExt blended;
    Mtx world;
    Mtx local;
    Mtx rest;
    Mtx rotation;
    ActBone* bone;
    ActBone* source;
    ActBone* parent;
    f32 weight;
    u16 i;
    u16 sourceIndex;

    lbl_803CC1E8 = actor->unk99;
    CTRLBuildMatrix(&actor->worldControl.control, world);
    if (actor->boneRemap != NULL) {
        PSMTXConcat(world, lbl_80111640, world);
    }
    for (i = 0; i < actor->totalBones; i++) {
        bone = actor->boneArray[i];
        weight = actor->unk8C;
        switch (bone->animFlags & 3) {
        case 0:
            weight = lbl_803CCF5C;
            break;
        case 1:
            weight = weight; /* FAKEMATCH: keeps the original's separate (dead) branch for case 1 */
            break;
        case 2:
            weight *= weight;
            break;
        default:
            weight = lbl_803CCF5C;
            break;
        }
        if (bone->animFlags & 0x20) {
            if (bone->animFlags & 4) {
                bone->blendFromCtrl.control.controlParams.srt.t.x = bone->animationCtrl.control.controlParams.srt.t.x;
            }
            if (bone->animFlags & 8) {
                bone->blendFromCtrl.control.controlParams.srt.t.y = bone->animationCtrl.control.controlParams.srt.t.y;
            }
            if (bone->animFlags & 0x10) {
                bone->blendFromCtrl.control.controlParams.srt.t.z = bone->animationCtrl.control.controlParams.srt.t.z;
            }
        }
        if (bone->animationCtrl.control.type != 0) {
            if (actor->boneRemap == NULL) {
                fn_800B84AC(&bone->animationCtrl.control, &bone->blendFromCtrl.control, &bone->animationCtrl.control, weight);
                CTRLBuildMatrix(&bone->animationCtrl.control, local);
            } else {
                if (actor->remapCallback == NULL || !actor->remapCallback(bone, actor->boneArray[actor->boneRemap[i]], local, weight)) {
                    sourceIndex = actor->boneRemap[i];
                    source = actor->boneArray[sourceIndex];
                    fn_800B84AC(&source->animationCtrl.control, &source->blendFromCtrl.control, &source->animationCtrl.control, weight);
                    if (bone->branch.Parent != 0) {
                        CTRLBuildMatrix_FlipY(&source->animationCtrl.control, local);
                    } else {
                        CTRLBuildMatrix_FlipX(&source->animationCtrl.control, local);
                    }
                    switch (bone->unk137) {
                    case 1:
                        PSMTXRotRad(rotation, 'X', lbl_803CCF60);
                        PSMTXConcat(local, rotation, local);
                        break;
                    case 2:
                        PSMTXRotRad(rotation, 'Y', lbl_803CCF60);
                        PSMTXConcat(local, rotation, local);
                        break;
                    case 3:
                        PSMTXRotRad(rotation, 'Z', lbl_803CCF60);
                        PSMTXConcat(local, rotation, local);
                        break;
                    }
                }
            }
            if (bone->animPipe->replaceHierarchyCtrl == 0) {
                CTRLBuildMatrix(&bone->orientationCtrl.control, rest);
                PSMTXConcat(rest, local, local);
            }
        } else {
            fn_800B84AC(&blended.control, &bone->blendFromCtrl.control, &bone->orientationCtrl.control, weight);
            CTRLBuildMatrix(&blended.control, local);
        }
        parent = (ActBone*)bone->branch.Parent;
        if (bone->inheritanceFlag == 1 && parent != 0) {
            PSMTXConcat(parent->forwardMtx, local, bone->forwardMtx);
        } else {
            PSMTXConcat(world, local, bone->forwardMtx);
        }
        if (bone->dispObj != 0) {
            DOSetWorldMatrix(bone->dispObj, bone->forwardMtx);
        }
        if (actor->skinObject != 0) {
            PSMTXConcat(bone->forwardMtx, bone->orientationInvMtx, bone->skinMtx);
            if (actor->skinObject->lightingData != 0) {
                PSMTXInverse(bone->skinMtx, local);
                PSMTXTranspose(local, bone->skinInvTransposeMtx);
            }
        }
    }
}

// .text:0x800B34B4 size:0x2F0
/* FAKEMATCH: keeps this empty stub from being inlined away in fn_800B3F20; delete the pragma once
   the function has a body. */
#pragma dont_inline on
void fn_800B34B4(Gap800B117CObj* obj, Gap800B117CObj* bone, Mtx matrix) {
    return;
}
#pragma dont_inline off

// .text:0x800B37A4 size:0x2D4
/* Build inverse bind poses for this sibling chain and its children. */
void f_BuildBoneSkinOrientationMatrix(ActBone* bone, Mtx parent) {
    Mtx local;
    Mtx world;

    for (; bone != NULL; bone = (ActBone*)bone->branch.Next) {
        if (bone->inheritanceFlag == 1) {
            CTRLBuildMatrix(&bone->orientationCtrl.control, local);
            PSMTXConcat(parent, local, world);
            PSMTXInverse(world, bone->orientationInvMtx);
        } else {
            CTRLBuildInverseMatrix(&bone->orientationCtrl.control, bone->orientationInvMtx);
        }
        if (bone->branch.Children != NULL) {
            f_BuildBoneSkinOrientationMatrix((ActBone*)bone->branch.Children, world);
        }
    }
}

/* Draw an actor's skin and visible bone objects using the supplied lights. */
// .text:0x800B3A78 size:0x18C
void fn_800B3A78(GameActor* actor, Mtx viewMtx, u8 lightCount, ...) {
    va_list args;
    ActBone* bone;
    Gap800B117CObj* skinView = (Gap800B117CObj*)actor;
    Gap800B117CSkinHeader* skin;
    if ((actor->unk98 & 9) != 0) { /* draw flags bits 0 and 3 (meaning not yet named) */
        if (actor->skinObject != NULL) {
            GQRSetup5(8, 4, 8, 4);
            skin = skinView->skinHeaders[0];
            if (skin->format == 0x40) { /* SKNIt layout; others take fn_800BF2A8 */
                SKNIt(skinView->entries, skinView->skinOutput, skin->data);
            } else {
                fn_800BF2A8(skinView->entries, skinView->skinOutput, skin->data);
            }
            GXInvalidateVtxCache();
            va_start(args, lightCount);
            if (actor->skHeader != 0) {
                DOVARender((struct DODisplayObj*)actor->skinObject, viewMtx, lightCount, &args);
            } else {
                DOVARenderSkin((struct DODisplayObj*)actor->skinObject, viewMtx,
                               actor->skinMtxArray, actor->skinInvTransposeMtxArray,
                               lightCount, &args);
            }
        }
        bone = (ActBone*)actor->drawPriorityList.Head;
        while (bone != NULL) {
            if (bone->dispObj != NULL) {
                DOSetWorldMatrix((struct DODisplayObj*)bone->dispObj, bone->forwardMtx);
            }
            va_start(args, lightCount);
            DOVARender((struct DODisplayObj*)bone->dispObj, viewMtx, lightCount, &args);
            bone = (ActBone*)bone->drawPriorityLink.Next;
        }
    }
    va_end(args);
}

// .text:0x800B3C04 size:0x31C
/* Test the skinned mesh and visible bone meshes against the camera volume. */
u8 fn_800B3C04(s32 mode, GameActor* actor, Mtx view) {
    Vec corners[8];
    Mtx transform;
    Vec origin;
    Gap800B117CCulledDisplay* display;
    ActBone* bone;
    u8 visibility;

    visibility = 0;
    bone = (ActBone*)actor->drawPriorityList.Head;
    origin = lbl_800E7D28;

    if (actor->skinObject != NULL) {
        PSMTXCopy(actor->forwardMtxArray[actor->unk84], transform);
        PSMTXMultVec(transform, &origin, &origin);
        PSMTXConcat(view, transform, transform);
        display = (Gap800B117CCulledDisplay*)actor->skinObject;
        corners[0].x = 1.2f * display->x1;
        corners[0].y = display->y1 - origin.y;
        corners[0].z = 1.2f * display->z0;
        corners[1].x = 1.2f * display->x0;
        corners[1].y = display->y1 - origin.y;
        corners[1].z = 1.2f * display->z0;
        corners[2].x = 1.2f * display->x0;
        corners[2].y = display->y1 - origin.y;
        corners[2].z = 1.2f * display->z1;
        corners[3].x = 1.2f * display->x1;
        corners[3].y = display->y1 - origin.y;
        corners[3].z = 1.2f * display->z1;
        corners[4].x = 1.2f * display->x1;
        corners[4].y = display->y0 - origin.y;
        corners[4].z = 1.2f * display->z0;
        corners[5].x = 1.2f * display->x0;
        corners[5].y = display->y0 - origin.y;
        corners[5].z = 1.2f * display->z0;
        corners[6].x = 1.2f * display->x0;
        corners[6].y = display->y0 - origin.y;
        corners[6].z = 1.2f * display->z1;
        corners[7].x = 1.2f * display->x1;
        corners[7].y = display->y0 - origin.y;
        corners[7].z = 1.2f * display->z1;
        if (fn_800B7D3C(mode, corners, transform)) {
            if (actor->unk98 & 0x24) fn_800BEA04(origin);
            return 3;
        }
        corners[0].x = -2.0f;
        corners[0].z = 2.0f;
        corners[1].x = 2.0f;
        corners[1].z = 2.0f;
        corners[2].x = 2.0f;
        corners[2].z = -2.0f;
        corners[3].x = -2.0f;
        corners[3].z = -2.0f;
        corners[4].x = -2.0f;
        corners[4].z = 2.0f;
        corners[5].x = 2.0f;
        corners[5].z = 2.0f;
        corners[6].x = 2.0f;
        corners[6].z = -2.0f;
        corners[7].x = -2.0f;
        corners[7].z = -2.0f;
        if (fn_800B7D3C(mode, corners, transform)) visibility = 2;
    }
    for (; bone != NULL; bone = (ActBone*)bone->drawPriorityLink.Next) {
        display = (Gap800B117CCulledDisplay*)bone->dispObj;
        if (display != NULL) {
            corners[0].x = display->x1;
            corners[0].y = display->y1;
            corners[0].z = display->z0;
            corners[1].x = display->x0;
            corners[1].y = display->y1;
            corners[1].z = display->z0;
            corners[2].x = display->x0;
            corners[2].y = display->y1;
            corners[2].z = display->z1;
            corners[3].x = display->x1;
            corners[3].y = display->y1;
            corners[3].z = display->z1;
            corners[4].x = display->x1;
            corners[4].y = display->y0;
            corners[4].z = display->z0;
            corners[5].x = display->x0;
            corners[5].y = display->y0;
            corners[5].z = display->z0;
            corners[6].x = display->x0;
            corners[6].y = display->y0;
            corners[6].z = display->z1;
            corners[7].x = display->x1;
            corners[7].y = display->y0;
            corners[7].z = display->z1;
            PSMTXConcat(view, display->model, transform);
            if (fn_800B7D3C(mode, corners, transform)) {
                if (actor->unk98 & 0x24) {
                    PSMTXMultVec(display->model, &origin, &origin);
                    fn_800BEA04(origin);
                }
                return 3;
            }
        }
    }
    if (visibility && (actor->unk98 & 4)) fn_800BEA04(origin);
    return visibility;
}

// .text:0x800B3F20 size:0x128
/* World position of the origin of bone `index`. */
static inline void boneOrigin(Gap800B117CObj* obj, u16 index, Vec* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    PSMTXMultVec(obj->matrices[index], out, out);
}

// When the actor's two tracked bones differ: rebuilds both bones' matrices from the actor's
// control (through lbl_80111640 if unk88 is set) and moves the actor so that the first bone's
// origin keeps its place relative to the second on X and Z.
void fn_800B3F20(Gap800B117CObj* obj) {
    Mtx matrix;
    Vec from;
    Vec to;

    if (obj->unk80 != obj->unk82) {
        CTRLBuildMatrix(&obj->control, matrix);
        if (obj->unk88 != 0) {
            PSMTXConcat(matrix, lbl_80111640, matrix);
        }
        fn_800B34B4(obj, obj->entries[obj->unk80], matrix);
        fn_800B34B4(obj, obj->entries[obj->unk82], matrix);
        boneOrigin(obj, obj->unk82, &to);
        boneOrigin(obj, obj->unk80, &from);
        from.x = from.x - (to.x - from.x);
        from.z = from.z - (to.z - from.z);
        CTRLSetTranslation(&obj->control, from.x, from.y, from.z);
    }
}

// .text:0x800B4048 size:0x3C
BOOL fn_800B4048(u32* result, Gap800B117CRequest* request, u16 type) {
    request->type = type;
    *result = fn_800B43A0(request);
    return 1;
}

// .text:0x800B4084 size:0x1F4
/* Build display objects and bind transform matrices for the actor's bone hierarchy. */
void fn_800B4084(ActBone* parent, ActBoneLayout* layout, GameActor* actor, u16* numBones, ActBone* bones) {
    ActBone* bone;
    u16 geoFileID;

    while (layout != NULL) {
        bone = &bones[*numBones];
        bone->branch.Children = NULL;
        DSInsertBranchBelow(&actor->hierarchy, (Ptr)parent, (Ptr)bone);
        actor->boneArray[*numBones] = bone;
        bone->boneID = layout->boneID;
        bone->inheritanceFlag = layout->inheritanceFlag;
        bone->drawingPriority = layout->drawingPriority;
        bone->orientationCtrl.control.type = 0;
        if (layout->orientationCtrl != NULL) {
            bone->orientationCtrl = *layout->orientationCtrl;
        }
        bone->dispObj = NULL;
        geoFileID = layout->geoFileID;
        if (geoFileID != 0xFFFF) {
            DOGet(&bone->dispObj, actor->pal, geoFileID);
        }
        bone->unk18 = bone->dispObj;
        bone->animPipe = NULL;
        bone->animationCtrl.control.type = 0;
        bone->blendFromCtrl.control.type = 0;
        bone->animFlags = 1;
        bone->holdTranslation = 0;
        bone->unk137 = 0;
        bone->forwardMtx = actor->forwardMtxArray[*numBones];
        PSMTXIdentity(bone->forwardMtx);
        if (actor->skinObject != NULL) {
            bone->skinMtx = actor->skinMtxArray[*numBones];
            PSMTXIdentity(bone->skinMtx);
            bone->orientationInvMtx = actor->orientationInvMtxArray[*numBones];
            PSMTXIdentity(bone->orientationInvMtx);
            if (actor->skinObject->lightingData != NULL) {
                bone->skinInvTransposeMtx = actor->skinInvTransposeMtxArray[*numBones];
                PSMTXIdentity(bone->skinInvTransposeMtx);
            } else {
                bone->skinInvTransposeMtx = NULL;
            }
        } else {
            bone->skinMtx = NULL;
            bone->orientationInvMtx = NULL;
            bone->skinInvTransposeMtx = NULL;
        }
        (*numBones)++;
        if (layout->children != NULL) {
            fn_800B4084(bone, layout->children, actor, numBones, bones);
        }
        layout = layout->next;
    }
}

// .text:0x800B4278 size:0x128
/* Frees a display object and the five data blocks it owns. */
static inline void freeDisplayObj(ActDisplayObj* obj) {
    if (obj->displayData != 0) {
        fn_800ACFB0((void*)obj->displayData);
    }
    if (obj->lightingData != NULL) {
        fn_800ACFB0(obj->lightingData);
    }
    if (obj->textureData != 0) {
        fn_800ACFB0((void*)obj->textureData);
    }
    if (obj->colorData != 0) {
        fn_800ACFB0((void*)obj->colorData);
    }
    if (obj->positionData != NULL) {
        fn_800ACFB0(obj->positionData);
    }
    fn_800ACFB0(obj);
}

// Destroys an actor: frees its bones' animation pipes and display objects, the actor itself and
// its skin object.
void fn_800B4278(GameActor* actor) {
    ActDisplayObj* obj;
    s32 i;
    ActDisplayObj* skin = actor->skinObject;

    fn_800B4CDC(actor);
    for (i = actor->totalBones - 1; i >= 0; i--) {
        obj = actor->boneArray[i]->dispObj;
        if (obj != NULL) {
            freeDisplayObj(obj);
        }
    }
    fn_800ACFB0(actor);
    if (skin != NULL) {
        freeDisplayObj(actor->skinObject);
    }
}

// .text:0x800B43A0 size:0x384
#pragma dont_inline on
u32 fn_800B43A0(Gap800B117CRequest* request) {
}

#pragma dont_inline off

// .text:0x800B4724 size:0x8
void fn_800B4724(Gap800B117CObj* obj, s32 value) {
    obj->unk7C = value;
}

// .text:0x800B472C size:0x1DC
/* Draw visible layout geometry with the material flags stored on each bone. */
void fn_800B472C(Gap800B117CSceneModel* model) {
    Vec corners[8];
    Mtx transform;
    MtxPtr world = model->world;
    MtxPtr view = model->view;
    s32 i;
    Gap800B117CSceneLayout* layout = model->layout;
    Gap800B117CCulledDisplay* display;
    ActGeoPalette* palette = layout->header.geoPalettePtr;

    for (i = 0; i < layout->header.totalBones; ++i) {
        ActBoneLayout* bone = &layout->bones[i];
        if (bone->geoFileID != 0xFFFF) {
            display = (Gap800B117CCulledDisplay*)palette->descriptorArray[bone->geoFileID].layout;
            CTRLBuildMatrix(&bone->orientationCtrl->control, display->model);
            PSMTXConcat(world, display->model, display->model);
            PSMTXConcat(view, display->model, transform);
            corners[0].x = display->x1;
            corners[0].y = display->y1;
            corners[0].z = display->z0;
            corners[1].x = display->x0;
            corners[1].y = display->y1;
            corners[1].z = display->z0;
            corners[2].x = display->x0;
            corners[2].y = display->y1;
            corners[2].z = display->z1;
            corners[3].x = display->x1;
            corners[3].y = display->y1;
            corners[3].z = display->z1;
            corners[4].x = display->x1;
            corners[4].y = display->y0;
            corners[4].z = display->z0;
            corners[5].x = display->x0;
            corners[5].y = display->y0;
            corners[5].z = display->z0;
            corners[6].x = display->x0;
            corners[6].y = display->y0;
            corners[6].z = display->z1;
            corners[7].x = display->x1;
            corners[7].y = display->y0;
            corners[7].z = display->z1;
            if (fn_800B7D3C(0, corners, transform)) {
                if (bone->pad16 & 1) GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
                else GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                switch (bone->pad16 & 6) {
                case 2: GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR); break;
                case 4: GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCOL, GX_BL_ZERO, GX_LO_CLEAR); break;
                default: GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR); break;
                }
                DOVARender(display, view, 0, NULL);
            }
        }
    }
}

// .text:0x800B4908 size:0x8
void haveActLayoutPointToGeoHeader(Gap800B117CObj* obj, s32 value) {
    obj->unk10 = value;
}

// .text:0x800B4910 size:0xD4
void LoadActorLayout(void) {
    return;
}

// .text:0x800B49E4 size:0x60
// Relocates the packed actor header and each bone's rest-pose control.
void fn_800B49E4(ActLayout* layout) {
    struct ActorFile {
        ActLayout header;
        ActBoneLayout bones[1];
    };
    s32 i;
    u32 base = (u32)layout;
    layout->hierarchyOffset = base + layout->hierarchyOffset;
    layout->hierarchyRoot = (ActBoneLayout*)(base + (u32)layout->hierarchyRoot);
    layout->geoPalettePtr = (ActGeoPalette*)(base + (u32)layout->geoPalettePtr);
    layout->userData = base + layout->userData;
    for (i = 0; i < layout->totalBones; i++) {
        ActBoneLayout* bone = &((struct ActorFile*)layout)->bones[i];
        bone->orientationCtrl = (ControlExt*)(base + (u32)bone->orientationCtrl);
    }
}

static inline f32 getAnimationTime(ANIMPipe* pipe) {
    if (pipe != NULL) {
        if (pipe->forward == 0) return pipe->time;
        if (pipe->currentTrack != NULL) return pipe->currentTrack->animTime - pipe->time;
    }
    return 0.0f;
}

// .text:0x800B4A44 size:0x50
f32 fn_800B4A44(GameActor* actor, u16 index) {
    return getAnimationTime(actor->boneArray[index]->animPipe);
}

// .text:0x800B4A94 size:0x68
f32 fn_800B4A94(GameActor* actor) {
    u32 i;
    ANIMPipe* pipe;
    struct ANIMAnimTrack* track;
    for (i = 0; i < actor->totalBones; i++) {
        pipe = actor->boneArray[i]->animPipe;
        if (pipe != NULL) {
            if (pipe->forward == 0) {
                return pipe->time;
            }
            track = pipe->currentTrack;
            if (track != NULL) {
                return track->animTime - pipe->time;
            }
        }
    }
    return 0.0f;
}

// .text:0x800B4AFC size:0x3C
void fn_800B4AFC(GameActor* actor, u8 loop) {
    u32 i;
    for (i = 0; i < actor->totalBones; i++) {
        ANIMPipe* pipe = actor->boneArray[i]->animPipe;
        if (pipe != NULL) pipe->loop = loop;
    }
}

// .text:0x800B4B38 size:0x90
// Advances the actor's blend weight by its step (clamped to 1) and ticks every bone's pipe.
void AnimateActorBones(GameActor* actor) {
    u32 i;
    actor->unk8C += actor->unk90;
    if (actor->unk8C > 1.0f) actor->unk8C = 1.0f;
    for (i = 0; i < actor->totalBones; i++) {
        ANIMTick(actor->boneArray[i]->animPipe, actor->unk99);
    }
}

// .text:0x800B4BC8 size:0x3C
void fn_800B4BC8(GameActor* actor, u8 forward) {
    u32 i;
    for (i = 0; i < actor->totalBones; i++) {
        ANIMPipe* pipe = actor->boneArray[i]->animPipe;
        if (pipe != NULL) pipe->forward = forward;
    }
}

// .text:0x800B4C04 size:0x3C
void fn_800B4C04(GameActor* actor, f32 speed) {
    u32 i;
    for (i = 0; i < actor->totalBones; i++) {
        ANIMPipe* pipe = actor->boneArray[i]->animPipe;
        if (pipe != NULL) pipe->speed = speed;
    }
}

// .text:0x800B4C40 size:0x60
f32 fn_800B4C40(GameActor* actor) {
    u32 i;
    for (i = 0; i < actor->totalBones; i++) {
        if (actor->boneArray[i]->animPipe != NULL && actor->boneArray[i]->animPipe->currentTrack != NULL) {
            return actor->boneArray[i]->animPipe->time;
        }
    }
    return 0.0f;
}

// .text:0x800B4CA0 size:0x3C
void fn_800B4CA0(GameActor* actor, f32 time) {
    u32 i;
    for (i = 0; i < actor->totalBones; i++) {
        ANIMPipe* pipe = actor->boneArray[i]->animPipe;
        if (pipe != NULL) pipe->time = time;
    }
}

// .text:0x800B4CDC size:0x88
void fn_800B4CDC(GameActor* actor) {
    s32 i;
    for (i = actor->totalBones - 1; i >= 0; i--) {
        if (actor->boneArray[i]->animPipe != NULL) {
            fn_800ACFB0(actor->boneArray[i]->animPipe);
            actor->boneArray[i]->animPipe = NULL;
        }
    }
}

// .text:0x800B4D64 size:0x138
// Binds sequence `seqNum` (or `sequenceName`) of `bank` to every bone of the actor at `time`,
// blending from the current pose when blendStep != 0 (blend weight grows by blendStep per tick).
void ACTSetAnimation(GameActor* actor, ANIMBank* bank, char* sequenceName, u16 seqNum, f32 time, f32 blendStep) {
    u16 i;
    ANIMSequences* sequence = ANIMGetSequence(bank, sequenceName, seqNum);
    struct ANIMAnimTrack* track = NULL;
    ActBone* bone;

    for (i = 0; i < actor->totalBones; i++) {
        if (sequence != NULL) {
            track = ANIMGetTrackFromSequence(sequence, actor->boneArray[i]->boneID);
        }
        bone = actor->boneArray[i];
        ACTSetBoneTrack(bone, track, time, actor->unk8C < 1.0f && bone->animFlags != 0);
        bone = actor->boneArray[i];
        if (bone->animFlags & 0x1C) {
            bone->animFlags |= 0x20;
        } else {
            bone->animFlags &= 0xFFDF;
        }
    }
    actor->unk8C = blendStep ? 0.0f : 1.0f;
    actor->unk90 = blendStep;
}

// .text:0x800B4E9C size:0x100
// Finds the key pair surrounding `time`, starting from the cached *keyIndex (restarting at 0 when
// time moved before that key); after the last key the next key wraps to key 0.
void ANIMGetKeyFrameFromTrack(struct ANIMAnimTrack* track, f32 time, KeyFrame** currentFrame, KeyFrame** nextFrame,
                              u16* keyIndex) {
    u16 i;
    u16 remaining;
    s32 start = *keyIndex;

    if (track->keyFrames[start].time <= time) {
        start = *keyIndex; /* FAKEMATCH: redundant reload keeps the empty-then branch shape */
    } else {
        start = 0;
    }
    i = start;
    remaining = track->totalFrames;
    while (remaining-- != 0) {
        if (track->keyFrames[i].time <= time) {
            if (i < track->totalFrames - 1) {
                if (track->keyFrames[i + 1].time > time) {
                    if (currentFrame != NULL) *currentFrame = &track->keyFrames[i];
                    if (nextFrame != NULL) *nextFrame = &track->keyFrames[i + 1];
                    *keyIndex = i;
                    return;
                }
            } else {
                if (currentFrame != NULL) *currentFrame = &track->keyFrames[i];
                if (nextFrame != NULL) *nextFrame = track->keyFrames;
                *keyIndex = i;
                return;
            }
        }
        i = (i + 1) % track->totalFrames;
    }
}

// .text:0x800B4F9C size:0x50
struct ANIMAnimTrack* ANIMGetTrackFromSequence(ANIMSequences* sequence, u16 id) {
    u32 i;
    for (i = 0; i < sequence->totalTracks; i++) {
        if (id == sequence->trackArray[i].trackID) return &sequence->trackArray[i];
    }
    return NULL;
}

// .text:0x800B4FEC size:0xA0
ANIMSequences* ANIMGetSequence(ANIMBank* bank, char* name, u16 index) {
    u32 i;
    if (name != NULL) {
        for (i = 0; i < bank->numSequences; i++) {
            if (Strcmp(bank->animSequences[i].sequenceName, name) == 0) {
                return &bank->animSequences[i];
            }
        }
    } else if (bank == NULL) {
        return NULL;
    }
    return &bank->animSequences[index];
}
