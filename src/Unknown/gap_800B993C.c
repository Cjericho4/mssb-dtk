#include "Unknown/gap_800B993C.h"
#include "string.h"
#include "stl/math.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXTev.h"

// .text:0x800B993C size:0xC
void fn_800B993C(void) {
    lbl_803CC200 = 0x0;
}

// .text:0x800B9948 size:0x8
void fn_800B9948(s32 value) {
    lbl_803CC200 = value;
}

// .text:0x800B9950 size:0x1C
void fn_800B9950(u32 flags, f32 a, f32 b) {
    if (flags & 1) {
        lbl_803CC1F8 = a;
    }
    if (flags & 2) {
        lbl_803CC1FC = b;
    }
}

// .text:0x800B996C size:0x8
void fn_800B996C(MaterialTevCallback callback) {
    lbl_803CC1F4 = callback;
}

// .text:0x800B9974 size:0x50
void SetFogNone(void) {
    Gap800B993CColor color;
    color.r = color.g = color.b = 0;
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, color);
}

// .text:0x800B99C4 size:0x6C
// Caches the fog settings and applies them to the graphics processor.
void SetFog(u32 type, Gap800B993CColor color, f32 start, f32 end, f32 nearZ, f32 farZ) {
    lbl_80111700.type = type;
    lbl_80111700.start = start;
    lbl_80111700.end = end;
    lbl_80111700.nearZ = nearZ;
    lbl_80111700.farZ = farZ;
    lbl_80111700.color = color;
    GXSetFog(lbl_80111700.type, lbl_80111700.start, lbl_80111700.end, lbl_80111700.nearZ, lbl_80111700.farZ, lbl_80111700.color);
}

// .text:0x800B9A30 size:0x6C
void SetFogNoneAgain(void) {
    lbl_80111700.color.r = lbl_80111700.color.g = lbl_80111700.color.b = 0;
    lbl_80111700.type = 0;
    lbl_80111700.start = 0.0f;
    lbl_80111700.end = 0.0f;
    lbl_80111700.nearZ = 0.0f;
    lbl_80111700.farZ = 0.0f;
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, lbl_80111700.color);
}

// .text:0x800B9A9C size:0xC
void fn_800B9A9C(u32 a, f32 b) {
    lbl_803CC21C = a;
    lbl_803CC218 = b;
}

// .text:0x800B9AA8 size:0x8
void fn_800B9AA8(Gap800B993CLight* value) {
    lbl_803CC1F0 = value;
}

// .text:0x800B9AB0 size:0x3F8
void fn_800B9AB0(void) {
    return;
}

// .text:0x800B9EA8 size:0x5A4
extern u32 lbl_803CBB58;
extern const Gap800B993CVec lbl_800E7E78;
void PSMTXMultVecSR(f32 mtx[3][4], const Gap800B993CVec* in, Gap800B993CVec* out);
f32 PSVECDotProduct(const Gap800B993CVec* a, const Gap800B993CVec* b);
f32 PSVECMag(const Gap800B993CVec* v);
void PSVECNormalize(const Gap800B993CVec* in, Gap800B993CVec* out);
void PSVECCrossProduct(const Gap800B993CVec* a, const Gap800B993CVec* b, Gap800B993CVec* out);
void PSMTXRotAxisRad(f32 mtx[3][4], const Gap800B993CVec* axis, f32 angle);
void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, GXTexMtxType type);

s32 fn_800B9EA8(u32 mode, Gap800B993CObj* obj, GeoDisplayStateList* state, u32* stage,
                u32* coord, u32* map, u32* channel, f32 view[3][4]) {
    f32 modelView[3][4], scratch[3][4], translate[3][4], normal[3][4], offset[3][4];
    Gap800B993CVec direction, axis;
    Gap800B993CVec forward = lbl_800E7E78;
    GXColor konst;
    GXTexGenSrc source = GX_TG_NRM;
    GXTevColorArg color;
    GXTevAlphaArg alpha;
    GXTevColorArg factor;
    f32 dot, scale;
    if (!lbl_803CBB58) {
        return -1;
    }
    if (obj == NULL || obj->lighting == NULL || lbl_803CC1F0 == NULL || state == NULL) {
        return -1;
    }
    PSMTXIdentity(normal);
    PSMTXIdentity(offset);
    PSMTXConcat(view, obj->worldMatrix, modelView);
    PSMTXInverse(modelView, scratch);
    PSMTXTranspose(scratch, modelView);
    PSMTXMultVecSR(view, &lbl_803CC1F0->direction, &direction);
    dot = PSVECDotProduct(&direction, &forward);
    if (dot == -1.0f) {
        PSMTXScale(normal, 0.0f, 0.0f, 0.0f);
        PSMTXScale(offset, 0.0f, 0.0f, 0.0f);
    } else {
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        if (PSVECMag(&direction) == 0.0f) {
            return -1;
        }
        PSVECNormalize(&direction, &direction);
        if (dot == 1.0f) {
            PSMTXIdentity(scratch);
        } else {
            PSVECCrossProduct(&direction, &forward, &axis);
            if (PSVECMag(&axis) == 0.0f) {
                PSMTXIdentity(scratch);
            } else {
                PSMTXRotAxisRad(scratch, &axis, (f32)acos(PSVECDotProduct(&forward, &direction)));
            }
        }
        PSMTXConcat(scratch, modelView, normal);
        scale = lbl_803CC21C ? lbl_803CC218 : (f32)(state->materialSetting & 127) / 100.0f;
        scale = 0.5f * (0.5f - scale) + 0.75f;
        PSMTXScale(scratch, scale, -scale, 0.0f);
        PSMTXTrans(translate, 0.5f, 0.5f, 1.0f);
        PSMTXConcat(translate, scratch, offset);
    }
    if (mode == 5) {
        *channel = GX_COLOR0A0;
        color = GX_CC_RASC;
        alpha = GX_CA_RASA;
    } else {
        *channel = GX_COLOR_NULL;
        color = GX_CC_CPREV;
        alpha = GX_CA_APREV;
    }
    if (obj->layoutFlags) {
        konst.r = konst.g = konst.b = konst.a = obj->layoutFlags;
        factor = GX_CC_KONST;
        GXSetTevKColor(GX_KCOLOR0, konst);
        GXSetTevKColorSel(*stage, GX_TEV_KCSEL_K0);
    } else {
        factor = GX_CC_APREV;
    }
    if (obj->lighting->normals.compCount == 2) {
        source = GX_TG_BINRM;
    }
    GXLoadTexMtxImm(normal, GX_TEXMTX0 + *map * 3, GX_MTX3x4);
    GXLoadTexMtxImm(offset, GX_PTTEXMTX0 + *map * 3, GX_MTX3x4);
    if (state->textureSetting == 0) {
        GXSetTexCoordGen2(*coord, GX_TG_MTX3X4, source, GX_TEXMTX0 + *map * 3, GX_TRUE, GX_PTTEXMTX0 + *map * 3);
        GXSetTevOrder(*stage, *coord, *map, *channel);
        GXSetTevColorIn(*stage, GX_CC_ZERO, GX_CC_TEXC, factor, color);
        GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        (*stage)++;
        (*coord)++;
        (*map)++;
    } else {
        u32 nextMap = *map + 1;
        GXSetTexCoordGen2(*coord, GX_TG_MTX2X4, GX_TG_TEX0 + nextMap, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(*stage, *coord, nextMap, GX_COLOR0A0);
        GXSetTevColorIn(*stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        (*stage)++;
        (*coord)++;
        GXSetTexCoordGen2(*coord, GX_TG_MTX3X4, source, GX_TEXMTX0 + *map * 3, GX_TRUE, GX_PTTEXMTX0 + *map * 3);
        GXSetTevOrder(*stage, *coord, *map, GX_COLOR_NULL);
        GXSetTevColorIn(*stage, color, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        (*stage)++;
        (*coord)++;
        *map += 2;
    }
    return 0;
}

// .text:0x800BA44C size:0x3FC
extern char lbl_800E7E84[], lbl_800E7EE4[];
extern const f32 lbl_803CD038;

/* Default user TEV modes: add, subtract, or angular environment mapping. */
void fn_800BA44C(s32 mode, Gap800B993CObj* obj, f32 view[3][4], u8* numStages, u8* numTextures) {
    GXTevStageID stage;
    GXTexCoordID coord;
    GXTexMapID map;
    GXTevColorArg color;
    GXChannelID channel;
    GXTevAlphaArg alpha;
    if (obj->unk17) {
        OSReport(lbl_800E7E84);
        return;
    }
    map = coord = stage = *numTextures;
    if ((s32)stage == 0) {
        color = GX_CC_RASC;
        alpha = GX_CA_RASA;
        channel = GX_COLOR0A0;
    } else {
        color = GX_CC_CPREV;
        alpha = GX_CA_APREV;
        channel = GX_COLOR_NULL;
    }
    switch (mode) {
    case 9:
        GXSetTevOrder(stage, coord, map, channel);
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, color);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 10:
        GXSetTevOrder(stage, coord, map, channel);
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, color);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        GXSetTevColorOp(stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 11: {
        f32 x = view[2][0];
        f32 y = view[2][1];
        if (x == 0.0f && y == 0.0f) {
            GXSetTexCoordGen2(coord, GX_TG_MTX2X4, GX_TG_TEX0 + *numTextures, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        } else {
            f32 mtx[3][4];
            f32 angle = lbl_803CD038 * (f32)asin(y / dolsqrtf2(x*x + y*y));
            if (x < 0.0f) {
                angle = 0.5f - angle;
            }
            PSMTXIdentity(mtx);
            mtx[0][0] = 2.0f;
            mtx[0][3] = -angle;
            GXLoadTexMtxImm(mtx, GX_TEXMTX0 + *numTextures * 3, GX_MTX3x4);
            GXSetTexCoordGen2(coord, GX_TG_MTX3X4, GX_TG_TEX0 + *numTextures, GX_TEXMTX0 + *numTextures * 3,
                              GX_FALSE, GX_PTIDENTITY);
        }
        GXSetTevOrder(stage, coord, map, channel);
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_APREV, color);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    }
    default:
        OSReport(lbl_800E7EE4, mode);
        return;
    }
    (*numStages)++;
    (*numTextures)++;
}

// .text:0x800BA848 size:0x12E4
void Custom_SetState(void) {
    return;
}

// .text:0x800BBB2C size:0x430
void SetState(void) {
    return;
}

// .text:0x800BBF5C size:0x168
// Expands one stored vertex colour to 8-bit r, g, b, a; the colour format is the high nibble of
// `quant`. Formats without alpha give 0xFF. (RGBA6 is read as 16 bits, so its red is always 0.)
void GetColorFromQuant(void* color, u8 quant, u8* r, u8* g, u8* b, u8* a) {
    switch (quant >> 4) {
    case GAP800B993C_COLOR_RGB565:
        *r = (*(u16*)color >> 8) & 0xF8;
        *g = (*(u16*)color >> 3) & 0xFC;
        *b = (*(u16*)color & 0x1F) << 3;
        *a = 0xFF;
        break;
    case GAP800B993C_COLOR_RGBA4:
        *r = (*(u16*)color >> 12) & 0xF;
        *g = (*(u16*)color >> 8) & 0xF;
        *b = (*(u16*)color >> 4) & 0xF;
        *a = *(u16*)color & 0xF;
        *r = *r | (*r << 4);
        *g = *g | (*g << 4);
        *b = *b | (*b << 4);
        *a = *a | (*a << 4);
        break;
    case GAP800B993C_COLOR_RGBA8:
        *r = *(u32*)color >> 24;
        *g = (*(u32*)color >> 16) & 0xFF;
        *b = (*(u32*)color >> 8) & 0xFF;
        *a = *(u32*)color;
        break;
    case GAP800B993C_COLOR_RGB8:
    case GAP800B993C_COLOR_RGBX8:
        *r = *(u32*)color >> 24;
        *g = (*(u32*)color >> 16) & 0xFF;
        *b = (*(u32*)color >> 8) & 0xFF;
        *a = 0xFF;
        break;
    case GAP800B993C_COLOR_RGBA6:
        *r = (*(u16*)color & 0xFC0000) >> 16;
        *g = (*(u16*)color & 0x03F000) >> 10;
        *b = (*(u16*)color & 0x000FC0) >> 4;
        *a = (*(u16*)color & 0x3F) << 2;
        break;
    }
}

// .text:0x800BC0C4 size:0x724
// TODO: remove pragma once LoadGeoPalette is decompiled (keeps stub from inlining)
#pragma dont_inline on
void DOVARender(Gap800B993CObj* obj, f32 matrix[3][4], u32 a, u32 b) {
    return;
}

#pragma dont_inline reset

// .text:0x800BC7E8 size:0x3C
void DOVARenderSkin(Gap800B993CObj* obj, f32 matrix[3][4], f32 skinMatrices[][3][4], u16* indices, u32 a, u32 b) {
    lbl_803CC204 = skinMatrices;
    lbl_803CC208 = indices;
    DOVARender(obj, matrix, a, b);
    lbl_803CC204 = NULL;
    lbl_803CC208 = NULL;
}

// .text:0x800BC824 size:0x10
void fn_800BC824(Gap800B993CObj* obj, s32 value) {
    if (obj != NULL) {
        obj->unk50 = value;
    }
}

// .text:0x800BC834 size:0x2C
void DOSetWorldMatrix(Gap800B993CObj* obj, f32 matrix[3][4]) {
    PSMTXCopy(matrix, obj->worldMatrix);
}

// .text:0x800BC860 size:0x258
#pragma dont_inline on
void InitDisplayObjWithLayout(Gap800B993CObj* obj, Gap800B993CPart* part) {
    u16 i;
    if (part->positions) {
        obj->positions = _OSAllocFromHeap(32, sizeof(*obj->positions));
        *obj->positions = *part->positions;
    } else {
        obj->positions = NULL;
    }
    if (part->colors) {
        obj->colors = _OSAllocFromHeap(32, sizeof(*obj->colors));
        *obj->colors = *part->colors;
    } else {
        obj->colors = NULL;
    }
    if (part->textures && part->textureCount) {
        obj->textures = _OSAllocFromHeap(32, part->textureCount * sizeof(*obj->textures));
        obj->textureCount = part->textureCount;
        for (i = 0; i < part->textureCount; i++) {
            obj->textures[i] = part->textures[i];
        }
    } else {
        obj->textures = NULL;
        obj->textureCount = 0;
    }
    if (part->lighting) {
        obj->lighting = _OSAllocFromHeap(32, sizeof(*obj->lighting));
        *obj->lighting = *part->lighting;
    } else {
        obj->lighting = NULL;
    }
    if (part->display) {
        obj->display = _OSAllocFromHeap(32, sizeof(*obj->display));
        *obj->display = *part->display;
    } else {
        obj->display = NULL;
    }
    obj->enabled = 1;
    PSMTXIdentity(obj->worldMatrix);
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->layoutFlags = part->flags;
    memcpy(&obj->bounds[0][1], &part->bounds[0][1], sizeof(f32));
    memcpy(&obj->bounds[0][0], &part->bounds[0][0], sizeof(f32));
    memcpy(&obj->bounds[1][1], &part->bounds[1][1], sizeof(f32));
    memcpy(&obj->bounds[1][0], &part->bounds[1][0], sizeof(f32));
    memcpy(&obj->bounds[2][1], &part->bounds[2][1], sizeof(f32));
    memcpy(&obj->bounds[2][0], &part->bounds[2][0], sizeof(f32));
}
#pragma dont_inline reset

// .text:0x800BCAB8 size:0x8C
void DOGet(Gap800B993CObj** out, Gap800B993CModel* model, u16 index) {
    Gap800B993CPart* part;
    if (index >= model->count) {
        OSReport(lbl_800E7F8C, index, model->count);
        *out = NULL;
    } else {
        part = model->parts[index].part;
        *out = _OSAllocFromHeap(32, sizeof(Gap800B993CObj));
        InitDisplayObjWithLayout(*out, part);
    }
}

// .text:0x800BCB44 size:0x21C
// TODO: remove pragma once LoadGeoPalette is decompiled (keeps stub from inlining)
#pragma dont_inline on
Gap800B993CGeo* LoadGeoPalette(Gap800B993CGeoFile* file) {
    GeoPaletteHdr* pal = (GeoPaletteHdr*)file;
    u32 ret = 0;
    GeoDescriptor* desc;
    GeoLayout* layout;
    GeoRelocArray* arr;
    GeoTextureData* tex;
    GeoDisplayData* disp;
    GeoDisplayStateList* states;
    u16 i;
    u16 j;

    if (pal->userDataSize != 0 && pal->userData != 0) {
        pal->userData = pal->userData + (u32)pal;
    }
    pal->descriptorArray = pal->descriptorArray + (u32)pal;
    for (i = 0; i < pal->numDescriptors; i++) {
        desc = (GeoDescriptor*)pal->descriptorArray;
        desc[i].layout = desc[i].layout + (u32)pal;
        desc = (GeoDescriptor*)pal->descriptorArray;
        desc[i].name = desc[i].name + (u32)pal;
        layout = (GeoLayout*)((GeoDescriptor*)pal->descriptorArray)[i].layout;
        if (layout->positionData != 0) {
            layout->positionData = layout->positionData + (u32)layout;
            arr = (GeoRelocArray*)layout->positionData;
            if (arr->array != 0) {
                arr->array = arr->array + (u32)layout;
            }
            arr = (GeoRelocArray*)layout->positionData;
            if (arr->compCount == 6) {
                ret = arr->array;
            }
        }
        if (layout->colorData != 0) {
            layout->colorData = layout->colorData + (u32)layout;
            arr = (GeoRelocArray*)layout->colorData;
            if (arr->array != 0) {
                arr->array = arr->array + (u32)layout;
            }
        }
        if (layout->textureData != 0) {
            layout->textureData = layout->textureData + (u32)layout;
            for (j = 0; j < layout->numTextureChannels; j++) {
                tex = (GeoTextureData*)layout->textureData;
                if (tex[j].textureCoordArray != 0) {
                    tex[j].textureCoordArray = (u32)layout + tex[j].textureCoordArray;
                }
                tex = (GeoTextureData*)layout->textureData;
                if (tex[j].texturePaletteName != 0) {
                    tex[j].texturePaletteName = (u32)layout + tex[j].texturePaletteName;
                }
            }
        }
        if (layout->lightingData != 0) {
            layout->lightingData = layout->lightingData + (u32)layout;
            arr = (GeoRelocArray*)layout->lightingData;
            if (arr->array != 0) {
                arr->array = arr->array + (u32)layout;
            }
        }
        if (layout->displayData != 0) {
            layout->displayData = layout->displayData + (u32)layout;
            disp = (GeoDisplayData*)layout->displayData;
            if (disp->primitiveBank != 0) {
                disp->primitiveBank = disp->primitiveBank + (u32)layout;
            }
            disp = (GeoDisplayData*)layout->displayData;
            if (disp->displayStateList != 0) {
                disp->displayStateList = disp->displayStateList + (u32)layout;
            }
            for (j = 0; j < ((GeoDisplayData*)layout->displayData)->numStateEntries; j++) {
                states = (GeoDisplayStateList*)((GeoDisplayData*)layout->displayData)->displayStateList;
                if (states[j].primitiveList != 0) {
                    states[j].primitiveList = (u32)layout + states[j].primitiveList;
                }
            }
        }
        if (layout->unk18 != 0) {
            layout->unk18 = layout->unk18 + (u32)layout;
        }
    }
    return (Gap800B993CGeo*)ret;
}
#pragma dont_inline reset

// .text:0x800BCD60 size:0x5C
void convertGeometryAndSknHeader(Gap800B993CGeoFile* file, Gap800B993CSkin* skin) {
    Gap800B993CGeo* geo = LoadGeoPalette(file);
    if (skin != NULL) {
        SKNLoadFile(skin, geo);
    }
    file->geo = geo;
}

// .text:0x800BCDBC size:0x7C
void fn_800BCDBC(Gap800B993CModel* model) {
    s32 i;
    for (i = model->count - 1; i >= 0; i--) {
        if (model->parts[i].part->textures != NULL) {
            fn_800ACFB0((Gap800B993CAllocation*)model->parts[i].part->textures);
        }
    }
    fn_800ACFB0((Gap800B993CAllocation*)model->parts[0].part);
}

// .text:0x800BCE38 size:0xC0
void fn_800BCE38(void) {
    return;
}

// .text:0x800BCEF8 size:0x298
void* fn_800BCEF8(GeoLayout* layout, Gap800B993CObj* obj) {
    void* skinPositions = NULL;
    s32 i;
    if (layout->positionData) {
        obj->positions = (GeoRelocArray*)((u32)layout + layout->positionData);
        obj->positions->array = (u32)layout + obj->positions->array;
        if (obj->positions->compCount == 6) {
            skinPositions = (void*)obj->positions->array;
        }
    } else {
        obj->positions = NULL;
    }
    if (layout->colorData) {
        obj->colors = (GeoRelocArray*)((u32)layout + layout->colorData);
        obj->colors->array = (u32)layout + obj->colors->array;
    } else {
        obj->colors = NULL;
    }
    if (layout->textureData && layout->numTextureChannels) {
        obj->textures = (GeoTextureData*)_OSAllocFromHeap(32, layout->numTextureChannels * sizeof(*obj->textures));
        obj->textureCount = layout->numTextureChannels;
        for (i = 0; i < layout->numTextureChannels; i++) {
            obj->textures[i] = *(GeoTextureData*)((u32)&((GeoTextureData*)layout->textureData)[i] + (u32)layout);
            obj->textures[i].textureCoordArray = (u32)layout + obj->textures[i].textureCoordArray;
        }
    } else {
        obj->textures = NULL;
        obj->textureCount = 0;
    }
    if (layout->lightingData) {
        obj->lighting = (GeoLightingData*)((u32)layout + layout->lightingData);
        obj->lighting->normals.array = (u32)layout + obj->lighting->normals.array;
    } else {
        obj->lighting = NULL;
    }
    if (layout->displayData) {
        obj->display = (GeoDisplayData*)((u32)layout + layout->displayData);
        obj->display->primitiveBank = (u32)layout + obj->display->primitiveBank;
        obj->display->displayStateList = (u32)layout + obj->display->displayStateList;
        for (i = 0; i < obj->display->numStateEntries; i++) {
            GeoDisplayStateList* states = (GeoDisplayStateList*)obj->display->displayStateList;
            if (states[i].primitiveList) {
                states[i].primitiveList = (u32)layout + states[i].primitiveList;
            }
        }
    } else {
        obj->display = NULL;
    }
    obj->layoutFlags = layout->flags;
    obj->enabled = 1;
    obj->unk17 = 0;
    obj->render = fn_800BA44C;
    obj->unk4C = 0;
    obj->unk50 = 0;
    memcpy(&obj->bounds[0][1], &layout->bounds[0][1], sizeof(f32));
    memcpy(&obj->bounds[0][0], &layout->bounds[0][0], sizeof(f32));
    memcpy(&obj->bounds[1][1], &layout->bounds[1][1], sizeof(f32));
    memcpy(&obj->bounds[1][0], &layout->bounds[1][0], sizeof(f32));
    memcpy(&obj->bounds[2][1], &layout->bounds[2][1], sizeof(f32));
    memcpy(&obj->bounds[2][0], &layout->bounds[2][0], sizeof(f32));
    return skinPositions;
}

// .text:0x800BD190 size:0x58
void fn_800BD190(Gap800B993CModel* model, u32 value) {
    u32 i;
    s32 j;
    for (i = 0; i < model->count; i++) {
        for (j = 0; j < model->parts[i].part->textureCount; j++) {
            model->parts[i].part->textures[j].texturePalette = value;
        }
    }
}

// .text:0x800BD1E8 size:0x8
void fn_800BD1E8(s32 value) {
    lbl_803CC20C = value;
}

// Set quantization register 5 for paired-single loads and stores.
// .text:0x800BD1F0 size:0x8
asm void __MTGQR5(register u32 value) {
    nofralloc
    mtspr GQR5, value
    blr
}

// Set quantization register 6 for paired-single loads and stores.
// .text:0x800BD1F8 size:0x8
asm void __MTGQR6(register u32 value) {
    nofralloc
    mtspr GQR6, value
    blr
}

// Set quantization register 7 for paired-single loads and stores.
// .text:0x800BD200 size:0x8
asm void __MTGQR7(register u32 value) {
    nofralloc
    mtspr GQR7, value
    blr
}

// .text:0x800BD208 size:0x38
void GQRSetup7(u32 loadScale,u32 loadType,u32 storeScale,u32 storeType) {
    __MTGQR7((((loadScale << 8) + loadType) << 16) | ((storeScale << 8) + storeType));
}

// .text:0x800BD240 size:0x38
void GQRSetup6(u32 loadScale,u32 loadType,u32 storeScale,u32 storeType) {
    __MTGQR6((((loadScale << 8) + loadType) << 16) | ((storeScale << 8) + storeType));
}

// .text:0x800BD278 size:0x38
void GQRSetup5(u32 loadScale,u32 loadType,u32 storeScale,u32 storeType) {
    __MTGQR5((((loadScale << 8) + loadType) << 16) | ((storeScale << 8) + storeType));
}

// .text:0x800BD2B0 size:0x1C
u8 fn_800BD2B0(Gap800B993CColor* out) {
    if (lbl_803CC220 != 0) {
        *out = lbl_803CC224;
    }
    return lbl_803CC220;
}

// .text:0x800BD2CC size:0x10
void fn_800BD2CC(u8 enable, Gap800B993CColor* color) {
    u32 value = color->word;
    lbl_803CC220 = enable;
    lbl_803CC224.word = value;
}

// .text:0x800BD2DC size:0x24
void fn_800BD2DC(void) {
    lbl_803CC220 = 0;
    lbl_803CC224.r = 0;
    lbl_803CC224.b = 0;
    lbl_803CC224.g = 0;
    lbl_803CC224.a = 0xFF;
}

// .text:0x800BD300 size:0xA0
void LITXForm(Gap800B993CLight* light, f32 view[3][4]) {
    f32 matrix[3][4];
    CTRLBuildMatrix(&light->control, matrix);
    if (light->parentMatrix != NULL) PSMTXConcat(light->parentMatrix, matrix, matrix);
    PSMTXConcat(view, matrix, matrix);
    PSMTXMultVec(matrix, &light->position, &light->worldPosition);
    PSMTXInverse(matrix, matrix);
    PSMTXTranspose(matrix, matrix);
    PSMTXMultVec(matrix, &light->direction, &light->worldDirection);
}
