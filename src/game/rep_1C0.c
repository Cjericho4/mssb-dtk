#include "game/rep_1C0.h"
#include "header_rep_data.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "game/rep_D0.h"
#include "game/game_batter.h"
#include "Dolphin/gx.h"

extern u32 fn_80009028(void);

static struct FanObject* lbl_3_bss_18[6];

// .text:0x000035D4 size:0x10
struct FanObject* setFanObjPtr(void) {
    return lbl_3_bss_18[0];
}

// .text:0x000035E4 size:0xC
void fn_3_35E4(struct FanObject* arg0) {
    lbl_3_bss_18[0] = arg0;
}

// .text:0x000035F0 size:0x48 mapped:0x80642684
void fn_3_35F0(void) {
    if (fn_80009028() == 0) {
        GXSetCopyClear(g_UNK_StadiumDetails.clearColor, 0xFFFFFF);
    }
}

#include "C3/actor.h"
#include "C3/unktypes.h"
#include <stdarg.h>
s32 fn_800B7D3C(s32 mode, Vec* corners, Mtx transform);
void DOVARender(void*, Mtx, u8, va_list*);
typedef struct Gap800B117CCulledDisplay {
    u8 _pad0[0x18];
    Mtx model;
    u8 _pad48[0xC];
    f32 x0, x1, y0, y1, z0, z1;
} Gap800B117CCulledDisplay;
typedef struct Gap800B117CSceneLayout {
    ActLayout header;
    ActBoneLayout bones[1];
} Gap800B117CSceneLayout;
typedef struct Gap800B117CSceneModel {
    u8 _pad0[8];
    Mtx world;
    Mtx view;
    Gap800B117CSceneLayout* layout;
} Gap800B117CSceneModel;
struct Rep1C0SceneModel {
    Gap800B117CSceneModel scene;
    s32 visibilityMode; /* 0x6C */
};
void fn_3_3638(struct Rep1C0SceneModel* model) {
    Vec corners[8];
    Mtx transform;
    MtxPtr world = model->scene.world;
    MtxPtr view = model->scene.view;
    s32 i;
    Gap800B117CSceneLayout* layout = model->scene.layout;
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
            if (fn_800B7D3C(model->visibilityMode, corners, transform)) {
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

// .text:0x00003818 size:0xD0 mapped:0x806428AC
void fn_3_3818(void) {
    s32 i;

    if (lbl_3_data_A10[!lbl_803CBBC0] != NULL) {
        i = fn_800527BC() - 1;
        do {
            fn_80052694(i);
            lbl_3_data_A10[!lbl_803CBBC0](fn_80052734(i)->viewMtx, 0, 0);
        } while (i-- != 0);
        lbl_3_data_A10[!lbl_803CBBC0] = NULL;
    }
}

extern CompressedDiskRead lbl_3_data_7EC[];

// .text:0x000064DC size:0x54 mapped:0x80645570
void fn_3_64DC(void) {
    u32 index = g_d_GameSettings.StadiumID * 3 + g_d_GameSettings.miniGameStadiumIndicator;
    ARAMTransfer(&lbl_3_data_7EC[index], NULL, 0, NULL);
}

// .text:0x000038E8 size:0x1C
void fn_3_38E8(ViewDrawCallback arg0) {
    lbl_3_data_A10[lbl_803CBBC0] = arg0;
}

// .text:0x00003904 size:0x2E4 mapped:0x80642998
void fn_3_3904(void) {
    return;
}

// .text:0x00003BE8 size:0x300 mapped:0x80642C7C
void fn_3_3BE8(void) {
    return;
}

// .text:0x00003EE8 size:0x3E4 mapped:0x80642F7C
void fn_3_3EE8(void) {
    return;
}

// .text:0x000042CC size:0x6B8 mapped:0x80643360
void fn_3_42CC(void) {
    return;
}

// .text:0x00004984 size:0xB4 mapped:0x80643A18
void fn_3_4984(void) {
    Mtx mv;
    Mtx44 proj;

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetScissor(0, 0, 640, 448);
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.5f, 1.5f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetCullMode(GX_CULL_NONE);
    PSMTXIdentity(mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

// .text:0x00004A38 size:0x558 mapped:0x80643ACC
void fn_3_4A38(s32 stadiumID) {
    return;
}

// .text:0x00004F90 size:0x450 mapped:0x80644024
void fn_3_4F90(void) {
    return;
}

// .text:0x000053E0 size:0x138 mapped:0x80644474
void fn_3_53E0(u16* code, s16* x, s16* y, s16* w, s16* h, s16* page) {
    s32 v = *code;

    if (v & 0x4000) {
        return;
    }
    if (v & 0x8000) {
        u16 rem;
        v &= 0x7FFF;
        *page = v / 2116;
        rem = v % 2116;
        *x = rem % 46;
        *y = (rem / 46) * 22;
        *x = *x * 22;
        *w = 22;
        *h = 22;
    } else {
        *x = v % 92;
        *y = (v / 92) * 22;
        *x = (*x % 2 + (*x / 2) * 2) * 11;
        *w = 11;
        *h = 22;
        *page = 0;
    }
}

// .text:0x00005518 size:0x164 mapped:0x806445AC
void fn_3_5518(void) {
    Mtx44 proj;
    Mtx mv;
    s16 table[7] = {0x49, 0x95, 0x1DB, 0x121, 0x1B2, 0xFB, 0};
    StadiumTexEntry* e = &g_UNK_StadiumDetails._00[table[g_d_GameSettings.StadiumID]];
    void* buf;

    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetScissor(0, 0, 640, 448);
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.5f, 1.5f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetCullMode(GX_CULL_NONE);
    PSMTXIdentity(mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetTexCopySrc(0, 0, 512, 480);
    GXSetTexCopyDst(512, 480, GX_CTF_R4, GX_FALSE);
    fn_3_4A38(g_d_GameSettings.StadiumID);
    buf = e->texBuf;
    GXDrawDone();
    GXCopyTex(buf, GX_TRUE);
    GXPixModeSync();
}

// .text:0x0000567C size:0x530 mapped:0x80644710
void fn_3_567C(void) {
    return;
}

// .text:0x00005BAC size:0x20 mapped:0x80644C40
void fn_3_5BAC(void) {
    fn_3_567C();
}

// .text:0x00005BCC size:0x24 mapped:0x80644C60

void fn_3_5BCC(Fn3_5BCCArg* arg0) {
    Fn3_5BCCArg* s = arg0;
    fn_80052694(s->viewIdx);
}

// .text:0x00005BF0 size:0x78 mapped:0x80644C84
void fn_3_5BF0(void) {
    UNK_StadiumCollision* details = &g_UNK_StadiumDetails;
    u32 sp8;

    if (lbl_3_bss_18[0] != NULL) {
        ((void (*)(void))lbl_3_bss_18[0])();
    }
    sp8 = details->unk_714;
    SetFog(
        details->unk_717,
        &sp8,
        details->unk_718,
        details->unk_71C,
        lbl_3_rodata_520,
        lbl_3_rodata_538
    );
}

// .text:0x00005C68 size:0x1F8 mapped:0x80644CFC
void fn_3_5C68(void) {
    return;
}

// .text:0x00005E60 size:0x60 mapped:0x80644EF4
void fn_3_5E60(void) {
    StadiumFileHeader* sfh = g_hugeAnimStruct.stadiumFileHeaderPointer;
    fn_80035CA4(5);
    fn_800BCDBC((u8*)sfh + sfh->field_0x10);
    fn_800BCDBC((u8*)sfh + sfh->field_0x0C);
    fn_800ACFB0(g_hugeAnimStruct.stadiumFileHeaderPointer);
}

// .text:0x00006424 size:0xB8 mapped:0x806454B8
s16 fn_3_6424(RelocTable* table, u32** outEntries) {
    s16 count = table->count;
    u32* p;
    s32 i;

    p = *outEntries = table->entries;
    for (i = count; i >= 0; i--) {
        *p += (u32)table;
        p++;
    }
    return count;
}
