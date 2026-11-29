#include "math.h"
#include "string.h"
#include "challenge/rep_0138.h"
#include "game/compressed_disk_read.h"
#include "game/material_callback.h"
#include "challenge/rep_00B0.h"
#include "Dolphin/gx.h"
#include "Dolphin/GX/GXHardware.h"

typedef struct ChallengeTexturePreview {
    GXTexObj texture;
    u8 work[0x2AA4];
} ChallengeTexturePreview;

/* Keep the original addresses of the uninitialized texture preview data. */
#pragma cplusplus on
#pragma pool_data on
#pragma force_active on
u8 lbl_1_bss_C0;
u8 lbl_1_bss_C1;
u8 lbl_1_bss_C2;
s32 lbl_1_bss_C4;
static u8 previewSettingsC8[9];
static GXBool replaceWarpMode;
static GXIndTexScale warpScaleT, warpScaleS;
static u8 warpFlags;
static u8 previewSettingsE0[0x200];
u8 lbl_1_bss_2E0[0x200];
ChallengeFog* lbl_1_bss_4E0;
ChallengeTexturePreview lbl_1_bss_4E4;
#pragma force_active reset
#pragma pool_data off
#pragma cplusplus off

typedef struct ChallengeStadiumSetting {
    f32 values[3];
    u16 valuesC[2];
} ChallengeStadiumSetting;

typedef struct ChallengeStadiumPreset {
    ChallengeFog fog[3];
    ChallengeStadiumSetting settings[3];
    u32 other[3];
} ChallengeStadiumPreset;
STATIC_ASSERT(sizeof(ChallengeStadiumPreset) == 0x60);

typedef struct ChallengePreviewPass {
    u32 priority;
    void (*callback)(void);
} ChallengePreviewPass;

void fn_1_85A8(void);

/* Stadium presets, preview passes, archive records, and texture edit settings. */
#pragma pool_data on
#pragma explicit_zero_data on
#pragma force_active on
ChallengeStadiumPreset lbl_1_data_2A8[15] = {
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {112, 266}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
        },
        {0x37f403c5, 0x0, 0x8800000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{42.0f, 1.5f, 1.5f}, {4000, 448}},
            {{80.0f, 1.0f, 1.0f}, {3968, 448}},
            {{80.0f, 1.0f, 1.0f}, {3920, 448}},
        },
        {0x37f403c5, 0x0, 0x8400000},
    },
    {
        {
            {{255, 220, 150, 0}, 0.0f, 512.0f},
            {{255, 220, 150, 0}, 0.0f, 512.0f},
            {{255, 220, 150, 0}, 0.0f, 512.0f},
        },
        {
            {{42.0f, 1.5f, 1.5f}, {4000, 448}},
            {{80.0f, 1.0f, 1.0f}, {3968, 448}},
            {{80.0f, 1.0f, 1.0f}, {3920, 448}},
        },
        {0x37f403c5, 0x0, 0x8750000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {2928, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
        },
        {0x37f403c5, 0x0, 0x8600000},
    },
    {
        {
            {{150, 170, 220, 2}, 80.0f, 300.0f},
            {{150, 170, 220, 2}, 80.0f, 300.0f},
            {{150, 170, 220, 2}, 80.0f, 300.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {2928, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
        },
        {0x0, 0xffff00, 0x8600000},
    },
    {
        {
            {{170, 190, 210, 7}, 0.0f, 380.0f},
            {{170, 190, 210, 7}, 0.0f, 380.0f},
            {{170, 190, 210, 7}, 0.0f, 380.0f},
        },
        {
            {{50.0f, 1.0f, 1.0f}, {2944, 448}},
            {{50.0f, 1.0f, 1.0f}, {128, 448}},
            {{50.0f, 1.0f, 1.0f}, {2944, 448}},
        },
        {0x392b92a6, 0x0, 0x8480000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {112, 266}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
        },
        {0x37f403c5, 0x0, 0x8800000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {112, 266}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
        },
        {0x37f403c5, 0x0, 0x8800000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{42.0f, 1.5f, 1.5f}, {4000, 448}},
            {{80.0f, 1.0f, 1.0f}, {3968, 448}},
            {{80.0f, 1.0f, 1.0f}, {3920, 448}},
        },
        {0x37f403c5, 0x0, 0x8400000},
    },
    {
        {
            {{255, 220, 150, 0}, 0.0f, 512.0f},
            {{255, 220, 150, 0}, 0.0f, 512.0f},
            {{255, 220, 150, 0}, 0.0f, 512.0f},
        },
        {
            {{42.0f, 1.5f, 1.5f}, {4000, 448}},
            {{80.0f, 1.0f, 1.0f}, {3968, 448}},
            {{80.0f, 1.0f, 1.0f}, {3920, 448}},
        },
        {0x37f403c5, 0x0, 0x8750000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {2928, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
        },
        {0x37f403c5, 0x0, 0x8600000},
    },
    {
        {
            {{150, 170, 220, 2}, 80.0f, 300.0f},
            {{150, 170, 220, 2}, 80.0f, 300.0f},
            {{150, 170, 220, 2}, 80.0f, 300.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {2928, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
            {{80.0f, 1.0f, 1.0f}, {2880, 448}},
        },
        {0x0, 0xffff00, 0x8600000},
    },
    {
        {
            {{170, 190, 210, 7}, 0.0f, 380.0f},
            {{170, 190, 210, 7}, 0.0f, 380.0f},
            {{170, 190, 210, 7}, 0.0f, 380.0f},
        },
        {
            {{50.0f, 1.0f, 1.0f}, {2944, 448}},
            {{50.0f, 1.0f, 1.0f}, {128, 448}},
            {{50.0f, 1.0f, 1.0f}, {2944, 448}},
        },
        {0x392b92a6, 0x0, 0x8480000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {112, 266}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
        },
        {0x37f403c5, 0x0, 0x8800000},
    },
    {
        {
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
            {{170, 190, 210, 0}, 80.0f, 450.0f},
        },
        {
            {{40.0f, 1.0f, 1.0f}, {112, 266}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
            {{80.0f, 1.0f, 1.0f}, {64, 448}},
        },
        {0x37f403c5, 0x0, 0x8800000},
    },
};
Rep0138Light* lbl_1_data_848[3] = {NULL, NULL, NULL};
static u32 previewLightValue = 64;
GXColor lbl_1_data_858 = {255, 128, 128, 0};
u8 lbl_1_data_85C = 1;
static void (*previewControls[7])(void) = {fn_1_85A8, fn_1_8368, fn_1_7FF8, fn_1_85A8, NULL, fn_1_7EF8, NULL};
Vec lbl_1_data_87C = {0.0f, 1.0f, 0.0f};
static u32 previewPassState = 0;
static ChallengePreviewPass previewRestorePass[2] = {{0, fn_1_78E4}, {0, fn_1_78E4}};
static u32 previewClear[2] = {0, 0xFFFFFF0A};
static ChallengePreviewPass previewFogPass[2] = {{0, fn_1_786C}, {0, fn_1_786C}};
static ChallengePreviewPass previewBeginPass[2] = {{0, fn_1_7848}, {0, fn_1_7848}};
GXCullMode lbl_1_data_8C4 = GX_CULL_BACK;
u8 lbl_1_data_8C8 = 1;
static u32 previewStadiumCount = 7;
static CompressedDiskRead previewAssets[21] = {
    {0x0000040B, 0x40168A6C, 0x06CFD000, 0x000C69A8},
    {0x0000040B, 0x401331E0, 0x06DC4000, 0x000B67C4},
    {0x0000040B, 0x4011924C, 0x06E7A800, 0x000A5764},
    {0x0000040B, 0x400FBAE0, 0x06F20000, 0x000BE038},
    {0x0000040B, 0x400E5AC0, 0x06FDE800, 0x000B4FB8},
    {0x0000040B, 0x40131200, 0x07093800, 0x000A317C},
    {0x0000040B, 0x4011B660, 0x07137000, 0x000D0294},
    {0x0000040B, 0x4011B660, 0x07137000, 0x000D0294},
    {0x0000040B, 0x4011B660, 0x07137000, 0x000D0294},
    {0x0000040B, 0x40141C60, 0x07207800, 0x000CE904},
    {0x0000040B, 0x4013CA40, 0x072D6800, 0x000CA560},
    {0x0000040B, 0x40141C60, 0x07207800, 0x000CE904},
    {0x0000040B, 0x4016C138, 0x073A1000, 0x000ED41C},
    {0x0000040B, 0x401157B8, 0x0748E800, 0x000CA83C},
    {0x0000040B, 0x4016C138, 0x073A1000, 0x000ED41C},
    {0x0000040B, 0x400EB1C0, 0x07559800, 0x000A3510},
    {0x0000040B, 0x400EB1C0, 0x07559800, 0x000A3510},
    {0x0000040B, 0x400EB1C0, 0x07559800, 0x000A3510},
    {0x0000040B, 0x400D04E0, 0x075FD000, 0x00087390},
    {0x0000040B, 0x400D04E0, 0x075FD000, 0x00087390},
    {0x0000040B, 0x400D04E0, 0x075FD000, 0x00087390},
};
static u8 previewMipLevels = 3;
static f32 previewMipScales[4] = {0.0625f, 0.25f, 0.5f, 1.0f};
static f32 previewMipBias = 2.0f;
static s32 previewMipFilter = 5;
Vec lbl_1_data_A3C = {0.0f, 0.0f, -1.0f};
Vec lbl_1_data_A48 = {0.0f, 0.0f, -1.0f};
static f32 previewTransform[6] = {0.0f};
static GXBool previewWarpEnabled = GX_TRUE;
static GXBool signedWarpOffsets = GX_TRUE;
static f32 warpMatrixScale = 1.0f;
static Mtx23 warpMatrix = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};
#pragma force_active reset
#pragma explicit_zero_data off
#pragma pool_data off

// .text:0x00004E98 size:0x648
void fn_1_4E98(void) {
    return;
}

// .text:0x000054E0 size:0x60
void fn_1_54E0(Mtx view) {
    s32 i;
    for (i = 0; i < 3; i++) {
        LITXForm(lbl_1_data_848[i], view);
    }
}

// .text:0x00005540 size:0x4
void fn_1_5540(void) {
    return;
}

// .text:0x00005544 size:0x154
/* Use regular texture sampling when the preview disables indirect warping. */
#pragma pool_data on
void fn_1_5544(GXTevStageID stage, GXIndTexStageID indirectStage, GXIndTexMtxID matrix,
               GXTexCoordID coords, GXTexMapID texture) {
    u8 flags;
    GXLoadTexObj(&lbl_1_bss_4E4.texture, texture);
    flags = warpFlags;
    if (flags) {
        if (flags & 2) {
            texture--;
        }
        if (flags & 4) {
            coords--;
        }
        GXSetTevOrder(stage, coords, texture, GX_COLOR_NULL);
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    } else {
        GXSetNumIndStages(1);
        GXSetIndTexMtx(matrix, warpMatrix, warpMatrixScale);
        GXSetIndTexOrder(indirectStage, coords, texture);
        GXSetIndTexCoordScale(indirectStage, warpScaleS, warpScaleT);
        GXSetTevIndWarp(stage, indirectStage, signedWarpOffsets, replaceWarpMode, matrix);
    }
}

#pragma pool_data off

// .text:0x00005698 size:0x28C
void C_MTXOrtho(Mtx44 matrix, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
/* Draw the texture preview as a 256-pixel quad in an orthographic viewport. */
void fn_1_5698(void) {
    Mtx44 projection;
    Mtx view;
    C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 640.0f, -0.0f, -0.5f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 2);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXLoadTexObj(&lbl_1_bss_4E4.texture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 100.0f; GXWGFifo.f32 = 0.0f;
    GXWGFifo.u16 = 0; GXWGFifo.u16 = 0;
    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 356.0f; GXWGFifo.f32 = 0.0f;
    GXWGFifo.u16 = 0; GXWGFifo.u16 = 4;
    GXWGFifo.f32 = 256.0f; GXWGFifo.f32 = 356.0f; GXWGFifo.f32 = 0.0f;
    GXWGFifo.u16 = 4; GXWGFifo.u16 = 4;
    GXWGFifo.f32 = 256.0f; GXWGFifo.f32 = 100.0f; GXWGFifo.f32 = 0.0f;
    GXWGFifo.u16 = 4; GXWGFifo.u16 = 0;
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
}

// .text:0x00005924 size:0x19C
void fn_1_5924(void) {
    return;
}

// .text:0x00005AC0 size:0x590
/* Build tiled spherical UV offsets with rotation restricted to the selected rectangular region. */
void fn_1_5AC0(u16* pixels,s32 width,s32 height,f32 scale) {
    Mtx rotation;
    Vec normal, projected, axis;
    Quaternion quaternion;
    s32 y, x;
    s32 size = height * (width * 2);
    f32 u,v;
    f32 nx,ny,baseU,baseV;
    memset(pixels, 0, size);
    for (y = 0; y < height; y++) {
        ny = 2.0f * ((f32)y / height - 0.5f);
        baseV = ny / 2.0f + 0.5f;
        for (x = 0; x < width; x++) {
            f32 zSquared;
            u8 interior;
            nx = 2.0f * ((f32)x / width - 0.5f);
            baseU = nx / 2.0f + 0.5f;
            interior=(nx<0.8f)&((nx>0.2f)&((ny>0.2f)&(ny<0.8f)));
            if (y == height / 2) zSquared = 1.0f - nx * nx;
            else zSquared = 1.0f - nx * nx - ny * ny;
            if (zSquared < 0.0f) {
                normal.x = nx; normal.y = ny; normal.z = 0.0f;
                PSVECNormalize(&normal, &normal);
            } else {
                f32 depth = -sqrt(zSquared);
                normal.x = nx; normal.y = ny; normal.z = depth;
            }
            if (interior && 1.0f != scale) {
                PSVECCrossProduct(&lbl_1_data_A48, &normal, &axis);
                if (PSVECMag(&axis)) {
                    f32 angle;
                    PSVECNormalize(&axis, &axis);
                    angle = (f32)acos(PSVECDotProduct(&lbl_1_data_A48, &normal));
                    angle *= scale;
                    /* FAKEMATCH: reuse UV temporaries for quaternion trig register allocation. */
                    v = angle / 2.0f;
                    u = sin(v);
                    quaternion.w = cos(v);
                    quaternion.x = axis.x * u;
                    quaternion.y = axis.y * u;
                    quaternion.z = axis.z * u;
                    PSMTXQuat(rotation, &quaternion);
                    PSMTXMultVec(rotation, &lbl_1_data_A48, &normal);
                }
            }
            projected.x = normal.x;
            projected.y = 0.0f;
            projected.z = normal.z;
            if (!PSVECMag(&projected)) {
                u = 0.0f;
                v = u;
            } else {
                PSVECNormalize(&projected, &projected);
                if (0.0f == ny) v = 0.5f;
                else {
                    v = acos(PSVECDotProduct(&projected, &normal));
                    PSVECCrossProduct(&projected, &normal, &axis);
                    if (!PSVECMag(&axis)) v = 0.0f;
                    else if (axis.x < 0.0f) v = -v;
                    v /= 3.1415927f;
                    v += 0.5f;
                }
                if (0.0f == nx) u = 0.5f;
                else {
                    u = acos(PSVECDotProduct(&lbl_1_data_A48, &projected));
                    PSVECCrossProduct(&lbl_1_data_A48, &projected, &axis);
                    if (!PSVECMag(&axis)) u = 0.0f;
                    else if (axis.y > 0.0f) u = -u;
                    u /= 3.1415927f;
                    u += 0.5f;
                }
                u -= baseU;
                v -= baseV;
            }
            pixels[(x / 4) * 16 + (y / 4) * width * 4 + (y % 4) * 4 + (x % 4)] =
                ((u8)(s32)(128.0f * u + 128.0f) << 8) | (u8)(s32)(128.0f * v + 128.0f);
        }
    }
    DCFlushRange(pixels, size);
}

// .text:0x00006050 size:0x528
void fn_1_6050(u16* pixels, s32 width, s32 height, f32 scale) {
    return;
}

// .text:0x00006578 size:0x14C
#pragma pool_data on
void fn_1_6578(GXTexObj* texture, u16* pixels, s32 width, s32 height) {
    s32 filter;
    f32* scale;
    s32 mipWidth = width;
    s32 mipHeight = height;
    s32 offset = 0;
    s32 i;
    if (previewMipLevels == 0) {
        width /= 4;
        height /= 4;
        fn_1_6050(pixels, width, height, 1.0f);
        filter = 1;
    } else {
        scale = previewMipScales;
        for (i = 0; i <= previewMipLevels; i++) {
            fn_1_6050(&pixels[offset], mipWidth, mipHeight, *scale);
            offset += mipWidth * mipHeight;
            mipWidth /= 2;
            mipHeight /= 2;
            scale++;
        }
        filter = previewMipFilter;
    }
    GXInitTexObj(texture, pixels, width, height, GX_TF_IA8, GX_REPEAT, GX_REPEAT, previewMipLevels);
    GXInitTexObjLOD(texture, filter, GX_LINEAR, 0.0f, previewMipLevels, previewMipBias, 0, 0, 0);
}

#pragma pool_data off

// .text:0x000066C4 size:0x184
void fn_1_66C4(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 mode, option;
    fn_800AD038(lbl_80366158.unk8);
    scene->loadingState = 0;
    mode = lbl_1_common_bss_472B4.mode;
    option = lbl_1_common_bss_472B4.option;
    memset(&lbl_1_common_bss_472B4, 0, sizeof(ChallengePreviewState));
    lbl_1_common_bss_472B4.mode = mode;
    lbl_1_common_bss_472B4.option = option;
    lbl_1_common_bss_472B4.pixels = _OSAllocFromHeap(0x20, 0x80000);
    lbl_1_common_bss_472B4.position.x = -6.0f;
    lbl_1_common_bss_472B4.position.y = -10.666667f;
    lbl_1_common_bss_472B4.flags = 0xF36C;
    lbl_1_common_bss_472B4.position.z = 0.63f;
    lbl_1_common_bss_472B4.selection = -1;
    lbl_1_common_bss_472B4.active = 0;
    PSMTXIdentity(lbl_1_common_bss_472B4.poses[0].transform);
    lbl_1_common_bss_472B4.poses[0].draw = fn_1_77EC;
    lbl_1_common_bss_472B4.poses[1] = lbl_1_common_bss_472B4.poses[0];
    lbl_1_common_bss_472B4.poses[2].draw = fn_800B472C;
    lbl_1_common_bss_472B4.poses[3] = lbl_1_common_bss_472B4.poses[2];
    lbl_803CC1B8->aFunctionPointer = fn_1_6848;
}

// .text:0x00006848 size:0x5CC
void fn_1_6848(void) {
    return;
}

// .text:0x00006E14 size:0x368
union Gap800A6870PoolNode;
void fn_800A7D4C(s32 queue, union Gap800A6870PoolNode* node);
extern u8 lbl_803CBBC0;

static inline void queueChallengePreview(ChallengePreviewPass* tasks, u32 index) {
    fn_800A7D4C(0, (union Gap800A6870PoolNode*)&tasks[index]);
}
/* Queue the two model poses with their view matrices and fog passes. */
#pragma pool_data on
static inline void queueModelPreview(void) {
    ChallengePreviewState* state = &lbl_1_common_bss_472B4;
    ChallengeModelPose* pose = &state->primary[lbl_803CBBC0];
    PSMTXCopy(state->view, pose->view);
    queueChallengePreview(previewBeginPass, lbl_803CBBC0);
    fn_800A7D4C(0, (union Gap800A6870PoolNode*)pose);
    queueChallengePreview(previewFogPass, lbl_803CBBC0);
    pose = &state->secondary[lbl_803CBBC0];
    PSMTXRotRad(pose->transform, 'Y', 0.0000958738f * state->angle);
    PSMTXCopy(state->view, pose->view);
    fn_800A7D4C(0, (union Gap800A6870PoolNode*)pose);
    queueChallengePreview(previewRestorePass, lbl_803CBBC0);
}
#pragma pool_data off

void fn_1_196C(void);

/* Queue the model preview and apply the selected preview-menu action. */
#pragma pool_data on
void fn_1_6E14(void) {
    fn_1_7960();
    if (lbl_1_common_bss_472B4.showMeshes == 0) {
        queueModelPreview();
    } else {
        fn_1_196C();
    }
    if (lbl_803C77B8.held & 0x1000) {
        SetFogNoneAgain();
        lbl_803CC1B8->aFunctionPointer = fn_1_66C4;
    } else if (lbl_803C77B8.held & 0x200) {
        lbl_1_common_bss_472B4.runAction = 0;
        lbl_1_common_bss_472B4.showMeshes = 0;
        lbl_1_common_bss_472B4.menuOpen ^= 1;
        lbl_1_common_bss_472B4.selection = -1;
    }
    if (lbl_1_common_bss_472B4.menuOpen) {
        switch (lbl_803C77B8.pressed) {
        case 8:
            if (--lbl_1_common_bss_472B4.menuIndex < 0) lbl_1_common_bss_472B4.menuIndex = 7;
            break;
        case 4:
            if (++lbl_1_common_bss_472B4.menuIndex >= 8) lbl_1_common_bss_472B4.menuIndex = 0;
            break;
        case 0x100:
            /* The eight entries have distinct targets in the menu jump table. */
            switch (lbl_1_common_bss_472B4.menuIndex) {
            case 0:
                lbl_1_common_bss_472B4.runAction = 1;
                lbl_1_common_bss_472B4.menuOpen = 0;
                break;
            case 1:
                lbl_1_common_bss_472B4.selection = -1;
                lbl_1_common_bss_472B4.runAction = 1;
                lbl_1_common_bss_472B4.menuOpen = 0;
                break;
            case 2:
                lbl_1_common_bss_472B4.runAction = 1;
                lbl_1_common_bss_472B4.menuOpen = 0;
                break;
            case 3:
                lbl_1_common_bss_472B4.runAction = 1;
                lbl_1_common_bss_472B4.menuOpen = 0;
                break;
            case 4: lbl_1_common_bss_472B4.active ^= 1; break;
            case 5:
                lbl_1_common_bss_472B4.runAction = 1;
                lbl_1_common_bss_472B4.menuOpen = 0;
                break;
            case 6: lbl_1_bss_C0 ^= 1; break;
            case 7: lbl_1_bss_C1 ^= 1; break;
            }
            break;
        }
    }
    if (lbl_1_common_bss_472B4.runAction) {
        previewControls[lbl_1_common_bss_472B4.menuIndex]();
    }
    if (lbl_1_bss_C0) {
        fn_800B996C(fn_1_5544);
    } else {
        fn_800B996C(NULL);
    }
}
#pragma pool_data off

// .text:0x0000717C size:0x104
#include "C3/actor.h"
#include "C3/textureArchive.h"
/* The actor and geometry owners declare untyped stubs; both calls take their respective archive blocks. */
void fn_800B49E4(ActLayout* layout);
void fn_800BCE38(ActGeoPalette* geometry);
void fn_800BD190(ActGeoPalette* geometry, TextureArchiveHeader* textures);
void haveActLayoutPointToGeoHeader(ActLayout* layout, ActGeoPalette* geometry);

/* The six offsets in the packed archive are relative to its first byte. */
static inline u8* previewArchiveOffset(ChallengePreviewArchive* archive, u32 offset) {
    return (u8*)archive + offset;
}

/* Load the two actors and their geometry, sharing the material table and textures. */
void fn_1_717C(ChallengePreviewArchive* archive) {
    ActGeoPalette* geometry;
    ActLayout* actor;
    TextureArchiveHeader* textures;
    actor = (ActLayout*)previewArchiveOffset(archive, archive->actor);
    geometry = (ActGeoPalette*)previewArchiveOffset(archive, archive->geometry);
    textures = (TextureArchiveHeader*)previewArchiveOffset(archive, archive->textures);

    fn_1_4DD8((ChallengeMaterialBlock*)previewArchiveOffset(archive, archive->materials));
    fn_800B49E4(actor);
    fn_800BCE38(geometry);
    convertTextureHeader(textures);
    lbl_1_common_bss_472B4.textures = textures->textures;
    fn_800BD190(geometry, textures);
    haveActLayoutPointToGeoHeader(actor, geometry);
    lbl_1_common_bss_472B4.boneCount = actor->totalBones;
    lbl_1_common_bss_472B4.poses[1].layout = actor;
    lbl_1_common_bss_472B4.poses[0].layout = actor;

    actor = (ActLayout*)previewArchiveOffset(archive, archive->secondaryActor);
    geometry = (ActGeoPalette*)previewArchiveOffset(archive, archive->secondaryGeometry);
    fn_800B49E4(actor);
    fn_800BCE38(geometry);
    fn_800BD190(geometry, textures);
    haveActLayoutPointToGeoHeader(actor, geometry);
    lbl_1_common_bss_472B4.poses[3].layout = actor;
    lbl_1_common_bss_472B4.poses[2].layout = actor;
}

// .text:0x00007280 size:0x138
#pragma pool_data on
void fn_1_7280(void) {
    queueModelPreview();
}
#pragma pool_data off

// .text:0x000073B8 size:0x434
void fn_1_73B8(Rep0138Model* model, s32 count, ...) {
    return;
}

// .text:0x000077EC size:0x5C
void fn_1_77EC(Rep0138Model* model) {
    GXSetCullMode(lbl_1_data_8C4);
    fn_1_73B8(model, 3, lbl_1_data_848[0], lbl_1_data_848[1], lbl_1_data_848[2]);
}

// .text:0x00007848 size:0x24
void fn_1_7848(void) {
    fn_80048C28();
    fn_80048C1C();
}

// .text:0x0000786C size:0x78
void fn_1_786C(void) {
    fn_80048D4C();
    GXSetCopyClear(lbl_1_data_858, 0xFFFFFF);
    SetFog(lbl_1_bss_4E0->type, lbl_1_bss_4E0->color, lbl_1_bss_4E0->start, lbl_1_bss_4E0->end, 1.0f, 512.0f);
}

// .text:0x000078E4 size:0x7C
void fn_1_78E4(void) {
    GXSetCopyClear(lbl_1_data_858, 0xFFFFFF);
    if (lbl_1_bss_C4 != 0) {
        GXSetCullMode(GX_CULL_NONE);
    } else {
        GXSetCullMode(GX_CULL_BACK);
    }
    SetFogNoneAgain();
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
}

// .text:0x00007960 size:0x4A4
void fn_1_7960(void) {
    return;
}

// .text:0x00007E04 size:0xF4
void fn_1_7E04(f32 scale) {
    Mtx44 projection;
    f32 inverse = 1.0f / scale;
    C_MTXFrustum(projection, -0.175f * inverse, 0.175f * inverse, 0.25f * inverse, -0.25f * inverse, 1.0f, 512.0f);
    GXSetProjection(projection, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f * inverse, 240.0f * inverse, -320.0f * inverse, 320.0f * inverse, -512.0f, -1.0f, 1280.0f);
}

// .text:0x00007EF8 size:0x100
void fn_1_7EF8(void) {
    switch (lbl_803C77B8.pressed) {
    case 4:
    case 8:
        lbl_1_bss_C2 = !lbl_1_bss_C2;
        break;
    case 1:
        fn_80048E00(lbl_1_bss_C2, fn_80048EA8(lbl_1_bss_C2) - 1);
        break;
    case 2:
        fn_80048E00(lbl_1_bss_C2, fn_80048EA8(lbl_1_bss_C2) + 1);
        break;
    case 0x100:
        lbl_1_data_85C = !lbl_1_data_85C;
        if (lbl_1_data_85C != 0) fn_80048C14(0x3F);
        else fn_80048C14(0);
        break;
    }
}

// .text:0x00007FF8 size:0x370
/* Edit fog type, RGB color, and start/end distances in the preview menu. */
void fn_1_7FF8(void) {
    switch (lbl_803C77B8.pressed) {
    case 8:
        if (--lbl_1_common_bss_472B4.fogSelection < 0) lbl_1_common_bss_472B4.fogSelection = 5;
        break;
    case 4:
        if (++lbl_1_common_bss_472B4.fogSelection >= 6) lbl_1_common_bss_472B4.fogSelection = 0;
        break;
    case 1:
        switch (lbl_1_common_bss_472B4.fogSelection) {
        case 0:
            switch (--lbl_1_bss_4E0->type) {
            case 255: lbl_1_bss_4E0->type = 7; break;
            case 3: lbl_1_bss_4E0->type = 2; break;
            case 1: lbl_1_bss_4E0->type = 0; break;
            }
            break;
        case 1: lbl_1_bss_4E0->rgb[0]--; break;
        case 2: lbl_1_bss_4E0->rgb[1]--; break;
        case 3: lbl_1_bss_4E0->rgb[2]--; break;
        case 4:
            if ((lbl_1_bss_4E0->start -= 1.0f) < 0) lbl_1_bss_4E0->start = 0;
            break;
        case 5:
            if ((lbl_1_bss_4E0->end -= 1.0f) < 0) lbl_1_bss_4E0->end = 0;
            break;
        }
        break;
    case 2:
        switch (lbl_1_common_bss_472B4.fogSelection) {
        case 0:
            switch (++lbl_1_bss_4E0->type) {
            case 1: lbl_1_bss_4E0->type = 2; break;
            case 3: lbl_1_bss_4E0->type = 4; break;
            case 8: lbl_1_bss_4E0->type = 0; break;
            }
            break;
        case 1: lbl_1_bss_4E0->rgb[0]++; break;
        case 2: lbl_1_bss_4E0->rgb[1]++; break;
        case 3: lbl_1_bss_4E0->rgb[2]++; break;
        case 4:
            if ((lbl_1_bss_4E0->start += 1.0f) > 512) lbl_1_bss_4E0->start = 512;
            break;
        case 5:
            if ((lbl_1_bss_4E0->end += 1.0f) > 512) lbl_1_bss_4E0->end = 512;
            break;
        }
        break;
    }
}

// .text:0x00008368 size:0x240
/* Select collision meshes and move the test segment endpoints with the controller. */
void fn_1_8368(void) {
    if (lbl_803C77B8.pressed & 1) {
        if (--lbl_1_common_bss_472B4.selection < -1) {
            lbl_1_common_bss_472B4.selection = lbl_1_common_bss_472B4.meshCount - 1;
        }
    } else if (lbl_803C77B8.pressed & 2) {
        if (++lbl_1_common_bss_472B4.selection >= lbl_1_common_bss_472B4.meshCount) {
            lbl_1_common_bss_472B4.selection = -1;
        }
    } else if (lbl_803C77B8.held & 0x400) {
        lbl_1_common_bss_472B4.showBounds ^= 1;
    } else if (lbl_803C77B8.held & 0x100) {
        lbl_1_common_bss_472B4.showMeshes ^= 1;
    }
    lbl_1_data_200.start.x += (s8)lbl_803C77B8.axes.bytes[0] / 128.0f;
    lbl_1_data_200.start.z += (s8)lbl_803C77B8.axes.bytes[1] / 128.0f;
    lbl_1_data_200.end.x += (s8)lbl_803C77B8.axes.bytes[2] / 128.0f;
    lbl_1_data_200.end.z += (s8)lbl_803C77B8.axes.bytes[3] / 128.0f;
    if (!(lbl_803C77B8.buttons & 0x100)) {
        lbl_1_data_200.start.y -= (f32)(u32)lbl_803C77B8.axes.bytes[5] / 1024.0f;
        lbl_1_data_200.start.y += (f32)(u32)lbl_803C77B8.axes.bytes[4] / 1024.0f;
    } else {
        lbl_1_data_200.end.y -= (f32)(u32)lbl_803C77B8.axes.bytes[5] / 1024.0f;
        lbl_1_data_200.end.y += (f32)(u32)lbl_803C77B8.axes.bytes[4] / 1024.0f;
    }
}
