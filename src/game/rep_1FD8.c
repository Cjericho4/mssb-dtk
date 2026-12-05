#include "game/rep_1FD8.h"
#include "header_rep_data.h"
#include "UnknownHeaders.h"
#include "game/rep_1D58.h"
#include "game/rep_3448.h"
#include "game/rep_AC8.h"
#include "game/particle_spawn.h"
#include "game/gap_16C410.h"
#include "musyx/musyx.h"
#include "game/sta_c5.h"
#include "game/rep_3880.h"
#include "Dolphin/gx.h"
#include "game/game_batter.h"
#include "Dolphin/mtxext.h"
#include "game/gap_B7EF0.h"
#include "game/textureHeader.h"
#include "Dolphin/GX/GXFifo.h"
#include "game/m_sound.h"

extern f32 lbl_3_rodata_21F0;
extern u32 lbl_3_bss_9D84;

extern void fn_800BF058(void (*fn)(void));
extern void fn_800BDF70(void** ptr);

typedef struct {
    void* _0;
    u8 _4[0x94];
    u8 unk98; /* 0x98 */
} C23E0Inner;

typedef struct CameraSlot_17804 {
    u8 _pad0[0x8];
    Mtx mtx;                    /* 0x08 */
    DrawingSceneStruct* scene;  /* 0x38 */
} CameraSlot_17804;             /* size 0x3C */

typedef struct {
    u8 _pad0[0x40];
    Mtx mtx; /* 0x40 */
} CameraMtx_52768;

typedef struct {
    u8 _pad0[0x14];
    f32 unk14;    /* 0x14 */
    f32 unk18;    /* 0x18 */
    f32 unk1C;    /* 0x1C */
    s16 unk20[2]; /* 0x20 */
    u8 unk24;     /* 0x24 */
    u8 unk25[2];  /* 0x25 */
    u8 unk27[2];  /* 0x27 */
    u8 unk29;     /* 0x29 */
    u8 unk2A;     /* 0x2A */
} RepC19C8Obj;

extern RepC19C8Obj* lbl_3_bss_9D90;
extern s16 lbl_3_data_17880[4][3];
extern Control* lbl_3_bss_9D94;
extern u8 lbl_3_bss_9D81;
extern u32 lbl_3_bss_9D8C;
void fn_800528B4(void);


extern u8 lbl_803CBBC0;
extern CameraSlot_17804 lbl_3_data_17804[];
extern CameraMtx_52768* fn_80052768(s32 arg0);

// .text:0x000C1964 size:0x10 mapped:0x807009F8
void fn_3_C1964(void) {
    lbl_3_bss_9D9C = 1;
}

// .text:0x000C1974 size:0x54 mapped:0x80700A08
void fn_3_C1974(u8 *arg0) {
    QueueEntry *q = fn_800B0A5C_insertQueue(fn_3_C2644, 4);
    q->unk10 = 0;
    lbl_3_bss_9D98 = (TextureHeader*)(arg0 + 0x3C4);
    lbl_3_bss_9D9C = 0;
}

// .text:0x000C19C8 size:0x250 mapped:0x80700A5C
void fn_3_C19C8(void) {
    s32 i;
    s32 r;

    if (lbl_3_bss_9D90 == NULL) {
        lbl_3_bss_9D90 = (RepC19C8Obj*)fn_800B0A5C_insertQueue(fn_3_C2244, 5);
    }
    if (lbl_803CC1B8->loadingState != 0x136) {
        fn_3_B7FC8(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 6, 8);
    }
    lbl_3_bss_9D90->unk2A = 0xFF;
    lbl_3_bss_9D90->unk29 = 2;
    r = rand() % 3;
    lbl_3_bss_9D90->unk14 = lbl_3_data_17880[r][0];
    lbl_3_bss_9D90->unk18 = lbl_3_data_17880[r][1];
    lbl_3_bss_9D90->unk1C = lbl_3_data_17880[r][2];
    lbl_3_bss_9D90->unk24 = 10 - rand() % 20;
    i = 2;
    while (i-- != 0) {
        lbl_3_bss_9D90->unk20[i] = (rand() * (((0x1FFF - (rand() * 0x3FFF) / 0x7FFF) >> (1 - i)) + 0x1FFF)) / 0x7FFF;
        lbl_3_bss_9D90->unk25[i] = lbl_3_bss_9D90->unk24 + 2 - rand() % 2;
        lbl_3_bss_9D90->unk27[i] = rand() % 2 + 1;
    }
}

// .text:0x000C1C18 size:0x62C mapped:0x80700CAC
extern f32 lbl_3_data_1787C;

// Draws the lightning strike: a camera-facing glow quad at the strike point, then the remaining bolt segments as textured quads chained from it; fades it out once all segments are shown.
void fn_3_C1C18(CameraSlot_17804* slot) {
    Mtx identity = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } };
    Vec pos;
    RepC19C8Obj* obj;
    s32 i;
    s32 alpha;
    s32 color;
    f32 dy;
    f32 dx;
    f32 halfWidth;
    f32 height;
    f32 segHeight;

    obj = (RepC19C8Obj*)slot->scene;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXLoadPosMtxImm(identity, 0);
    GXSetCurrentMtx(0);
    for (i = 0; i <= 2; i++) {
        SetDisplayStateTexture(&lbl_3_bss_9D98[i], i, i);
    }
    color = (s32)(obj->unk2A * lbl_3_data_1787C) | 0xFFFFFF00;
    PSMTXMultVec(slot->mtx, (Vec*)&obj->unk14, &pos);
    halfWidth = 512.0f * ((100.0f + (s8)obj->unk24) / 100.0f) * -pos.z / 1280.0f / 2.0f;
    height = 256.0f * ((100.0f + (s8)obj->unk24) / 100.0f) * -pos.z / 1280.0f;
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pos.x - halfWidth, pos.y - 0.25f * height, pos.z);
    GXColor1u32(color);
    GXTexCoord2u16(0, 0);
    GXPosition3f32(pos.x - halfWidth, pos.y + 0.75f * height, pos.z);
    GXColor1u32(color);
    GXTexCoord2u16(0, 1);
    GXPosition3f32(pos.x + halfWidth, pos.y + 0.75f * height, pos.z);
    GXColor1u32(color);
    GXTexCoord2u16(1, 1);
    GXPosition3f32(pos.x + halfWidth, pos.y - 0.25f * height, pos.z);
    GXColor1u32(color);
    GXTexCoord2u16(1, 0);
    segHeight = 256.0f * -pos.z / 1280.0f;
    color = obj->unk2A | 0xFFFFFF00;
    for (i = obj->unk29; i < 2; i++) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, obj->unk27[i], GX_COLOR0A0);
        SetDisplayStateTexture(&lbl_3_bss_9D98[obj->unk27[i]], 0, 0);
        dy = ((100.0f + (s8)obj->unk25[i]) / 100.0f) * segHeight * cos(0.0000958738f * obj->unk20[i]);
        dx = ((100.0f + (s8)obj->unk25[i]) / 100.0f) * segHeight * sin(0.0000958738f * obj->unk20[i]);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(pos.x, pos.y, pos.z);
        GXColor1u32(color);
        GXTexCoord2u16(0, 0);
        GXPosition3f32(pos.x - dx, pos.y + dy, pos.z);
        GXColor1u32(color);
        GXTexCoord2u16(0, 1);
        GXPosition3f32(pos.x + dy - dx, dx + (pos.y + dy), pos.z);
        GXColor1u32(color);
        GXTexCoord2u16(1, 1);
        GXPosition3f32(pos.x + dy, pos.y + dx, pos.z);
        GXColor1u32(color);
        GXTexCoord2u16(1, 0);
        pos.x += (dy - dx) / 2.0f;
        pos.y += (dy + dx) / 2.0f;
    }
    obj->unk29 -= (obj->unk29 != 0);
    alpha = obj->unk2A - (obj->unk29 == 0) * 42;
    alpha *= (alpha > 0);
    obj->unk2A = alpha;
}

// .text:0x000C2244 size:0xCC mapped:0x807012D8
void fn_3_C2244(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;

    if (lbl_3_bss_9D9C != 0) {
        lbl_3_bss_9D90 = 0;
        fn_800B0A14_removeQueue();
    } else if (scene->field17_0x2a != 0) {
        fn_800A7D4C(1, &lbl_3_data_17804[lbl_803CBBC0]);
        PSMTXCopy(fn_80052768(0)->mtx, lbl_3_data_17804[lbl_803CBBC0].mtx);
        lbl_3_data_17804[lbl_803CBBC0].scene = scene;
    }
}

// .text:0x000C2310 size:0xD0 mapped:0x807013A4
void fn_3_C2310(C2310Holder* holder, MtxPtr camera) {
    Mtx viewMtx;
    Mtx ctrlMtx;
    C2310Actor* actor;
    C2310Bone* bone;

    CTRLBuildMatrix(lbl_3_bss_9D94, ctrlMtx);
    PSMTXConcat(camera, ctrlMtx, viewMtx);
    actor = holder->actor;
    bone = actor->drawList;
    if (actor->skinObject != NULL) {
        if (actor->unk7C != 0) {
            fn_8003A8A0(actor->skinObject, viewMtx, 1);
        } else {
            DOVARenderSkin(actor->skinObject, viewMtx, actor->skinMtxArray, actor->skinInvTransposeMtxArray, 0, NULL);
        }
    }
    while (bone != NULL) {
        if (bone->dispObj != NULL) {
            DOSetWorldMatrix(bone->dispObj, bone->worldMtx);
            fn_8003A8A0(bone->dispObj, viewMtx, 0);
        }
        bone = bone->next;
    }
}

// .text:0x000C23E0 size:0xC0 mapped:0x80701474
void fn_3_C23E0(void) {
    StadiumObjectElem* obj;
    s32 i;

    fn_800BF058((void (*)(void))fn_3_B8184);
    for (i = 0; i < (s32)lbl_3_common_bss_350E4[0].memcpyCount; i++) {
        obj = &lbl_3_common_bss_350E4[0].src[i];
        fn_3_B828C((StadiumObject*)obj);
        if (i >= 1 && i < 11 && obj->flag90_80 && obj->unk74 != NULL) {
            ((C23E0Inner*)*obj->unk74)->unk98 = obj->unk93 | 6;
            fn_800BDF70(obj->unk74);
        }
    }
}

typedef struct {
    u8 _pad0[0x60];
    s16 state; /* 0x60 */
} StadiumSub14;

typedef struct {
    Vec lightDir; /* 0x00 */
    u8 _padC[0x51E4 - 0xC];
} CharLightingOut;

extern u16 lbl_800F7478[][0x16];
extern CharLightingOut lbl_80367318;
extern u16 lbl_3_data_177F8[6];
extern u32 lbl_3_data_177F4;
void fn_80023B90(u16* input, CharLightingOut* output);
void fn_800BEBCC(s32 index, Vec v);

// .text:0x000C24A0 size:0x1A4 mapped:0x80701534
void fn_3_C24A0(void) {
    StadiumFileHeader* sfh;
    Vec dir;
    s16 t;
    u8 alpha;

    lbl_803CC1B8->loadingState--;
    t = lbl_803CC1B8->loadingState;
    if (t == 0) {
        fn_800B0A14_removeQueue();
        fn_80023B90(lbl_800F7478[g_d_GameSettings._54], &lbl_80367318);
        sfh = g_hugeAnimStruct.stadiumFileHeaderPointer;
        if (sfh != NULL) {
            ((StadiumSub14*)((u8*)sfh + sfh->field_0x14))->state = 2;
        }
    } else {
        if (t < 12) {
            alpha = (t << 7) / 12;
        } else {
            alpha = 0x80;
        }
        fn_80023B90(lbl_3_data_177F8, &lbl_80367318);
        sfh = g_hugeAnimStruct.stadiumFileHeaderPointer;
        if (sfh != NULL) {
            ((StadiumSub14*)((u8*)sfh + sfh->field_0x14))->state = 3;
        }
        lbl_803C5090.unk1D = 0xB;
        lbl_803C5090.unk0 = 1.0f;
        lbl_803C5090.unk14 = 0x1C0;
        lbl_803C5090.unk17 = alpha;
        lbl_803C5090.unk19 = lbl_3_data_177F4;
        lbl_803C5090.unk18 = 1;
    }
    dir.x = -lbl_80367318.lightDir.x;
    dir.y = -lbl_80367318.lightDir.y;
    dir.z = -lbl_80367318.lightDir.z;
    PSVECNormalize(&dir, &dir);
    fn_800BEBCC(0, dir);
}

// .text:0x000C2644 size:0x330 mapped:0x807016D8
// Task: runs the stadium's 30-second lightning cycle, starting a flash (fn_3_C24A0) and a strike at frames 300, 310 and 1200; stops when flagged or at the championship screen.
void fn_3_C2644(void) {
    QueueEntry* q;
    s32 i;
    s32 r;

    if (g_d_GameSettings.minigamesEnabled && g_GameLogic.gameStatus >= GAME_STATUS_0x1B && g_GameLogic.gameStatus <= 0x29) {
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_CHAMPIONSHIP) {
        lbl_3_bss_9D9C = 1;
    }
    if (lbl_3_bss_9D9C != 0) {
        fn_800B0A14_removeQueue();
        return;
    }
    switch (lbl_803CC1B8->loadingState = (lbl_803CC1B8->loadingState + 1) % 1800) {
    case 300:
    case 310:
    case 1200:
        q = fn_800B0A5C_insertQueue(fn_3_C24A0, 5);
        q->unk10 = 0x10;
        /* FAKEMATCH: copy of fn_3_C19C8; inlining it (auto_inline or a shared static inline) swaps the loop counter registers */
        if (lbl_3_bss_9D90 == NULL) {
            lbl_3_bss_9D90 = (RepC19C8Obj*)fn_800B0A5C_insertQueue(fn_3_C2244, 5);
        }
        if (lbl_803CC1B8->loadingState != 0x136) {
            fn_3_B7FC8(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 6, 8);
        }
        lbl_3_bss_9D90->unk2A = 0xFF;
        lbl_3_bss_9D90->unk29 = 2;
        r = rand() % 3;
        lbl_3_bss_9D90->unk14 = lbl_3_data_17880[r][0];
        lbl_3_bss_9D90->unk18 = lbl_3_data_17880[r][1];
        lbl_3_bss_9D90->unk1C = lbl_3_data_17880[r][2];
        lbl_3_bss_9D90->unk24 = 10 - rand() % 20;
        i = 2;
        while (i-- != 0) {
            lbl_3_bss_9D90->unk20[i] = (rand() * (((0x1FFF - (rand() * 0x3FFF) / 0x7FFF) >> (1 - i)) + 0x1FFF)) / 0x7FFF;
            lbl_3_bss_9D90->unk25[i] = lbl_3_bss_9D90->unk24 + 2 - rand() % 2;
            lbl_3_bss_9D90->unk27[i] = rand() % 2 + 1;
        }
        break;
    }
}

// .text:0x000C2974 size:0x18 mapped:0x80701A08
void fn_3_C2974(void) {
    lbl_3_bss_9DE7 = TRUE;
    lbl_3_bss_9D82 = TRUE;
}

/* Dust-emitter view of struct Struct_800339F0_Result (rep_3880.h): this emitter kind keeps its position by value
 * at 0x18, where the other kinds keep a Vec* (field_0x18) and an owner pointer (field_0x20). */
typedef struct DustEmitter {
    u8 _pad0[0x8];
    u32 unk8;                 /* 0x08 */
    StaC2Particle* particles; /* 0x0C */
    s32 unk_0x10;             /* 0x10 */
    u8 _pad14[0x18 - 0x14];
    Vec origin;               /* 0x18 */
    u8 unk_0x24;              /* 0x24: emitter number */
} DustEmitter;

typedef struct C298CScene {
    u8 _pad0[0x14];
    DustEmitter* objs[6]; /* 0x14 */
} C298CScene;

// .text:0x000C298C size:0x114 mapped:0x80701A20
void fn_3_C298C(void) {
    C298CScene* scene = (C298CScene*)lbl_803CC1B8;
    u32 i;

    if (g_d_GameSettings.GameModeSelected == 7) {
        if ((g_GameLogic.gameStatus == 0xB || g_GameLogic.gameStatus >= 0x22) && g_Minigame._1A40 != 0 &&
            g_Minigame._1A38 == 0) {
            fn_800B0A14_removeQueue();
        }
    } else if (g_GameLogic._128 != 0 || g_d_GameSettings._13 != 0) {
        fn_800B0A14_removeQueue();
    }
    for (i = 0; i < 6; i++) {
        if (scene->objs[i] == NULL || scene->objs[i]->unk8 == 0) {
            scene->objs[i] = (DustEmitter*)fn_80033A24((void (*)(void))fn_3_C30F0, 0x80, 0, 0x15, 1, 0);
            if (scene->objs[i] != NULL) {
                fn_3_C366C(scene->objs[i], i);
            }
        }
    }
}

// .text:0x000C2AA0 size:0x1E0 mapped:0x80701B34
// Returns whether a width x height quad facing the camera at world position pos can be on screen.
u8 fn_3_C2AA0(Vec pos, f32 width, f32 height) {
    Vec corners[4];
    Vec out;
    CameraView* view;
    u32 i;
    u8 acc;
    u8 flags;

    acc = 0;
    view = fn_80052734(fn_8005268C());
    PSMTXMultVec(view->viewMtx, &pos, &pos);
    if (pos.z > -1.0f || pos.z < -512.0f) {
        return FALSE;
    }
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = pos.z;
    corners[0].x = corners[3].x = pos.x - width / 2.0f;
    corners[1].x = corners[2].x = pos.x + width / 2.0f;
    corners[0].y = corners[1].y = pos.y - height / 2.0f;
    corners[3].y = corners[2].y = pos.y + height / 2.0f;
    for (i = 0; i < 4; i++) {
        PSMTX44MultVec(view->projMtx, &corners[i], &out);
        flags = (out.x < -1.0f) | ((out.x > 1.0f) << 1);
        flags |= (out.y < -1.0f) << 2;
        flags |= (out.y > 1.0f) << 3;
        if (flags == 0) {
            return TRUE;
        }
        acc &= flags;
    }
    if ((u32)(acc & 3) == 1 || (u32)(acc & 3) == 2) {
        return FALSE;
    }
    if ((u32)(acc & 0xC) == 4 || (u32)(acc & 0xC) == 8) {
        return FALSE;
    }
    return TRUE;
}

// .text:0x000C2C80 size:0x25C mapped:0x80701D14
void fn_80033620(void* emitter);

#pragma auto_inline on /* FAKEMATCH: fn_3_C2C80 and fn_3_C2EDC are emitted and also inlined into fn_3_C30F0 */
extern const u8 lbl_3_rodata_2028[3]; /* particle base colour (r, g, b) */

extern const Vec lbl_3_rodata_202C[6]; /* dust emitter positions */
extern s32 lbl_3_bss_9F0C;

// Spawns a dust particle at the emitter: random horizontal direction, random size and growth, 72 to 95 frames of life.
void fn_3_C2C80(StaC2Particle* p, DustEmitter* emitter) {
    f32 angle = 0.017453292f * (rand() % 360);

    p->vel.x = 0.01 * (f32)cos(angle);
    p->vel.z = 0.01 * (f32)sin(angle);
    p->vel.y = 0.08f;
    p->unk1C = 0.5f;
    p->unk1C += ((u32)rand() % 2500) / 1000.0;
    p->unk38 = p->unk1C;
    p->unk3C = 2.0 * p->unk1C;
    p->unk20 = (rand() % 101) / 100.0;
    p->unk4F = p->unk4A = rand() % 24 + 72;
    p->pos.x = emitter->origin.x;
    p->pos.y = emitter->origin.y;
    p->pos.z = emitter->origin.z;
    p->unk40[0] = lbl_3_rodata_2028[0];
    p->unk40[1] = lbl_3_rodata_2028[1];
    p->unk40[2] = lbl_3_rodata_2028[2];
    p->unk43 = p->unk24 = 255.0f;
    p->unk4A = p->unk4F;
    p->unk48 = 0;
}

// .text:0x000C2EDC size:0x214 mapped:0x80701F70
// Per-frame update of a growing, fading particle: widens and heightens it, fades alpha over unk4F frames, tints by alpha and moves it.
void fn_3_C2EDC(StaC2Particle* p) {
    p->unk38 += p->unk20 * (3.0 * p->unk1C / p->unk4F);
    p->unk3C += p->unk20 * (2.0 * p->unk1C / p->unk4F);
    p->unk24 += -255.0f / p->unk4F;
    if (p->unk24 < 0.0f) {
        p->unk24 = 0.0f;
    }
    p->unk43 = p->unk24;
    p->unk40[0] = lbl_3_rodata_2028[0] * (p->unk43 / 255.0);
    p->unk40[1] = lbl_3_rodata_2028[1] * (p->unk43 / 255.0);
    p->unk40[2] = lbl_3_rodata_2028[2] * (p->unk43 / 255.0);
    p->pos.x += p->vel.x;
    p->pos.y -= p->vel.y;
    p->pos.z += p->vel.z;
    p->unk4A--;
}

// .text:0x000C30F0 size:0x57C mapped:0x80702184
// Draws and updates the dust emitter's particles each frame, respawning the ones whose life ran out; skipped in menus and when off screen.
BOOL fn_3_C30F0(DustEmitter* emitter) {
    StaC2Particle* p = emitter->particles;

    if (g_GameLogic.gameStatus >= GAME_STATUS_0x1B && g_GameLogic.gameStatus <= GAME_STATUS_MINIGAME_READY) {
        return FALSE;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
        if (!fn_3_C2AA0(emitter->origin, 4.0f, 4.0f)) {
            return FALSE;
        }
    }
    fn_80033620(emitter);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    do {
        if (p->unk48 <= 0 && p->unk4A != 0) {
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, emitter->unk_0x10);
            if ((u32)fn_8005268C() == 0) { /* FAKEMATCH: the cast gives the unsigned compare */
                fn_3_C2EDC(p);
            }
        }
        p->unk48 -= (fn_8005268C() == 0);
        if (p->unk4A == 0) {
            fn_3_C2C80(p, emitter);
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}
#pragma auto_inline reset

// .text:0x000C366C size:0x35C mapped:0x80702700
// Sets up dust emitter number idx at its fixed stadium position and spawns its particles 4 frames apart.
void fn_3_C366C(DustEmitter* emitter, u8 idx) {
    s16 delay = 0;
    StaC2Particle* p = emitter->particles;
    f32 angle;

    emitter->unk_0x10 = lbl_3_bss_9F0C;
    emitter->origin = lbl_3_rodata_202C[idx];
    emitter->unk_0x24 = idx;
    for (; p != NULL; p = p->next) {
        angle = 0.017453292f * (rand() % 360);
        p->vel.x = 0.01 * (f32)cos(angle);
        p->vel.z = 0.01 * (f32)sin(angle);
        p->vel.y = 0.08f;
        p->unk48 = delay;
        p->unk1C = 0.5f;
        p->unk1C += ((u32)rand() % 2500) / 1000.0;
        p->unk38 = p->unk1C;
        p->unk3C = 2.0 * p->unk1C;
        p->unk20 = (rand() % 101) / 100.0;
        p->pos.x = emitter->origin.x;
        p->pos.y = emitter->origin.y;
        p->pos.z = emitter->origin.z;
        p->unk40[0] = lbl_3_rodata_2028[0];
        p->unk40[1] = lbl_3_rodata_2028[1];
        p->unk40[2] = lbl_3_rodata_2028[2];
        p->unk43 = p->unk24 = 255.0f;
        p->unk4F = p->unk4A = rand() % 24 + 72;
        p->unk4D = 0x1D;
        p->unk4E = 0;
        delay += 4;
    }
}

// .text:0x000C39C8 size:0x70 mapped:0x80702A5C
void fn_3_C39C8(void) {
    u32 i = 0;
    do {
        DustEmitter* obj = (DustEmitter*)fn_80033A24((void (*)(void))fn_3_C30F0, 0x80, 0, 0x15, 1, 0);
        if (obj != 0) {
            fn_3_C366C(obj, (u8)i);
        }
        i++;
    } while (i < 6);
}

// .text:0x000C3A38 size:0x1F4 mapped:0x80702ACC
void fn_3_C3A38(CameraView* cam) {
    Mtx inv;
    Vec v;

    if (g_GameLogic.gameStatus != 2 || cam == NULL) {
        lbl_3_bss_9D8C = 0;
        lbl_3_bss_9D81 = 0;
        fn_800528B4();
        return;
    }
    if (lbl_3_bss_9D81 != 0) {
        lbl_3_bss_9D8C = 60;
        lbl_3_bss_9D81 = 0;
    }
    if (lbl_3_bss_9D8C != 0) {
        v.x = (f32)(rand() % 20 - 10) / 17.0f;
        v.y = (f32)(rand() % 20 - 10) / 17.0f;
        v.z = 0.0f;
        PSMTXInverse(fn_80052768(0)->mtx, inv);
        PSMTXMultVecSR(inv, &v, &v);
        cam->pos.x += v.x;
        cam->pos.y += v.y;
        cam->pos.z += v.z;
        cam->target.x += v.x;
        cam->target.y += v.y;
        cam->target.z += v.z;
        lbl_3_bss_9D8C--;
    }
}

typedef struct {
    u8 _pad0[0x14];
    u16 baseIdx; /* 0x14 */
} Bss9E50Obj;

typedef struct {
    Bss9E50Obj* obj; /* 0x00 */
    u8 _pad4[0xB8];
} Bss9E50;

/* FAKEMATCH: view of this file's statics from the first one, for functions that address several from one base register. */
typedef struct {
    u8 _pad0[0x2];
    u8 unk_0x02;        /* 0x02: lbl_3_bss_9D82 */
    u8 _pad3[0x62 - 0x3];
    u8 unk_0x62;        /* 0x62: lbl_3_bss_9DE2, first stadium object of the burst group */
    u8 unk_0x63;        /* 0x63: lbl_3_bss_9DE3, number of objects in the group */
    u8 _pad64[0x67 - 0x64];
    u8 unk_0x67;        /* 0x67: lbl_3_bss_9DE7 */
    VecXYZ sfxPos[8];   /* 0x68: lbl_3_bss_9DE8 */
    u8 sfxState[8];     /* 0xC8: lbl_3_bss_9E48 */
    Bss9E50 unk_0xD0;   /* 0xD0: lbl_3_bss_9E50 */
    s32 unk_0x18C;      /* 0x18C: lbl_3_bss_9F0C */
} Rep1FD8Bss;

extern Rep1FD8Bss lbl_3_bss_9D80;
extern Bss9E50 lbl_3_bss_9E50;
extern void fn_800528C0(f32 x, f32 y, f32 z, s16* outX, s16* outY);

// Moves marker sprite idx of the group to the screen position of a world point.
/* FAKEMATCH: inline copy of fn_3_C3E94 taking the group by address; fn_3_C3E94 itself only matches with its own body. */
static inline void setMarkerScreenPos(Bss9E50* group, Vec* pos, s32 idx) {
    s16 sx;
    s16 sy;

    fn_800528C0(pos->x, pos->y, pos->z, &sx, &sy);
    lbl_80371C30[group->obj->baseIdx + idx].obj->pos.x = sx;
    lbl_80371C30[group->obj->baseIdx + idx].obj->pos.y = sy;
    lbl_80371C30[group->obj->baseIdx + idx].obj->pos.z = 0.0f;
}

// .text:0x000C3C2C size:0x268 mapped:0x80702CC0
// Task: shows each pending ball-contact marker at its screen position, hides it when its animation ends, and removes itself when flagged.
void fn_3_C3C2C(void) {
    Rep1FD8Bss* bss = &lbl_3_bss_9D80;
    u8* state = bss->sfxState;
    VecXYZ* pos = bss->sfxPos;
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 i;

    for (i = 0; i < 8; i++, state++, pos++) {
        switch (*state) {
        case 1:
            setMarkerScreenPos(&bss->unk_0xD0, (Vec*)pos, i);
            lbl_80371C30[scene->unkIndex + i].obj->field_0x5C = 0;
            lbl_80371C30[scene->unkIndex + i].obj->flags |= 2;
            *state = 2;
            break;
        case 2:
            setMarkerScreenPos(&bss->unk_0xD0, (Vec*)pos, i);
            /* FAKEMATCH: only the explicit cntlzw form gives subfic; cntlzw; srwi. (same as fn_3_CE954) */
            if ((u32)__cntlzw(2 - lbl_80371C30[scene->unkIndex + i].obj->field_0x69) >> 5) {
                lbl_80371C30[scene->unkIndex + i].obj->flags &= ~2;
                *state = 0;
            }
            break;
        }
    }
    if (bss->unk_0x67 != 0) {
        fn_800B0A14_removeQueue();
        fn_80034CEC((u32)bss->unk_0xD0.obj);
        bss->unk_0x67 = 0;
    }
}

// .text:0x000C3E94 size:0xDC mapped:0x80702F28
void fn_3_C3E94(Vec* pos, s32 idx) {
    s16 sx;
    s16 sy;

    fn_800528C0(pos->x, pos->y, pos->z, &sx, &sy);
    lbl_80371C30[lbl_3_bss_9E50.obj->baseIdx + idx].obj->pos.x = sx;
    lbl_80371C30[lbl_3_bss_9E50.obj->baseIdx + idx].obj->pos.y = sy;
    lbl_80371C30[lbl_3_bss_9E50.obj->baseIdx + idx].obj->pos.z = 0.0f;
}

typedef struct C3F70Elem {
    u8 type;       /* 0x00 */
    u8 _pad1[0x3];
    u32 flags;     /* 0x04 */
    u8 _pad8[0x8];
} C3F70Elem;       /* size 0x10 */

typedef struct C3F70List {
    u8 _pad0[0x4];
    C3F70Elem* elems; /* 0x04 */
    u16 count;        /* 0x08 */
} C3F70List;

typedef struct C3F70Part {
    u8 _pad0[0x10];
    C3F70List* list; /* 0x10 */
} C3F70Part;

typedef struct C3F70Node {
    u8 _pad0[0x14];
    C3F70Part* part; /* 0x14 */
} C3F70Node;

typedef struct C3F70Model {
    u8 _pad0[0x6];
    u16 nodeCount;      /* 0x06 */
    u8 _pad8[0x10];
    C3F70Node** nodes;  /* 0x18 */
} C3F70Model;

extern u32 lbl_3_bss_9D88;
extern u16 lbl_3_data_177F0;

// .text:0x000C3F70 size:0xF8 mapped:0x80703004
void fn_3_C3F70(ActorObject* arg0) {
    C3F70Model* model = arg0->wrapper->boneData;
    C3F70Part* part;
    u32 i;
    u32 j;
    C3F70Elem* e;

    if (lbl_3_bss_9D88++ > 4) {
        lbl_3_data_177F0++;
        if (lbl_3_data_177F0 > 0x13) {
            lbl_3_data_177F0 = 4;
        }
        lbl_3_bss_9D88 = 0;
    }
    if (lbl_3_bss_9D88 == 0) {
        for (i = 0; i < model->nodeCount; i++) {
            part = model->nodes[i]->part;
            if (part != NULL) {
                e = part->list->elems;
                for (j = 0; j < part->list->count; j++) {
                    if (e->type == 1) {
                        e->flags &= ~0x1FFF;
                        e->flags |= lbl_3_data_177F0;
                    }
                    e++;
                }
            }
        }
    }
}

// .text:0x000C4068 size:0x84 mapped:0x807030FC
void fn_3_C4068(ActorObject* arg0) {
    hugeAnimStruct* has = (hugeAnimStruct*)arg0->wrapper->boneData;
    AnimObject* obj = has->entries_18->field_0x4->ptr14->ptr10->ptr04;
    u16 frame = obj->flags & 0x1FFF;

    if (lbl_3_bss_9D84++ > 4) {
        frame++;
        if (frame > 0x13) {
            frame = 4;
        }
        lbl_3_bss_9D84 = 0;
    }
    obj->flags &= ~0x1FFF;
    obj->flags |= frame;
}

// .text:0x000C40EC size:0x60 mapped:0x80703180
void fn_3_C40EC(ActorObject* arg0) {
    hugeAnimStruct* has = (hugeAnimStruct*)arg0->wrapper->boneData;
    u8 byte_a9 = arg0->field_0xa9;
    AnimLevel1* level1 = has->entries_18->field_0x4;
    AnimLevel2* level2 = level1->ptr14;
    AnimLevel4* level4 = level2->ptr10;
    AnimObject* obj = level4->ptr04;

    if (byte_a9 != 6) {
        obj->flags &= ~0x1FFF;
        obj->flags |= 0x19;
    } else {
        obj->flags &= ~0x1FFF;
        obj->flags |= 0x1a;
    }
}

// .text:0x000C414C size:0x158 mapped:0x807031E0
extern VecXYZ lbl_3_bss_9DE8[8];
extern u8 lbl_3_bss_9E48[8];

static inline void storeBallSfxPos(s32 idx) {
    lbl_3_bss_9E48[idx] = 1;
    lbl_3_bss_9DE8[idx].x = g_Ball.AtBat_Contact_BallPos.x;
    lbl_3_bss_9DE8[idx].y = -g_Ball.AtBat_Contact_BallPos.y;
    lbl_3_bss_9DE8[idx].z = g_Ball.AtBat_Contact_BallPos.z;
}

extern u8 lbl_800E8754[];
void fn_3_CB7E8(f32 x, f32 y, f32 z);

void fn_3_C414C(s32 idx) {
    StadiumObjectElem* elem = &lbl_3_common_bss_350E4[0].src[idx];
    Vec pos;
    u8 hit = FALSE;

    CTRLGetTranslation(&elem->control, &pos.x, &pos.y, &pos.z);
    if (g_Ball.AtBat_ContactResult != 2) {
        if (elem->unk_A9 == 5 && lbl_800E8754[4] != 0) {
            fn_3_CB7E8(pos.x, pos.y - 5.0f, pos.z);
            elem->unk_A9 = 6;
            hit = TRUE;
        } else if (elem->unk_A9 == 4 && lbl_800E8754[4] != 0) {
            fn_3_CB7E8(pos.x, pos.y, pos.z - 5.0f);
            elem->unk_A9 = 6;
            hit = TRUE;
        }
    }
    if (hit) {
        storeBallSfxPos((g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 6);
    }
}

// .text:0x000C42A4 size:0x1A8 mapped:0x80703338
typedef struct {
    Vec pos;     /* 0x00 */
    f32 unk_0xC; /* 0x0C: facing, degrees */
    u8 unk_0x10; /* 0x10: 7 = not drawn */
    u8 _pad11;
    u8 unk_0x12; /* 0x12: draw group */
    u8 _pad13;
} RepC42A4Entry; /* size 0x14 */

extern RepC42A4Entry lbl_3_data_17704[10];
extern RepC42A4Entry lbl_3_data_17514[10];
extern u8 lbl_3_bss_9DE0;

#pragma auto_inline on /* FAKEMATCH: emitted and also inlined into fn_3_C82B4 */
// Queues the draw batches of the five groups of lbl_3_data_17704 objects, each drawn in place and again with its y translation scaled by -100.
void fn_3_C42A4(s32* count, s32* drawn) {
    Mtx m;
    StadiumObjectElem* obj;
    u32 slot;
    s32 group;
    s32 i;

    for (group = 0; group < 5; group++) {
        slot = lbl_3_common_bss_350E4[0].unk40[*count] = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
        fn_3_B8574();
        for (i = 0; i < 10; i++) {
            if (group == lbl_3_data_17704[i].unk_0x12 && lbl_3_data_17704[i].unk_0x10 != 7) {
                if (lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_9DE0].flag90_40) {
                    lbl_3_common_bss_350E4[0].unk44[slot] = i + lbl_3_bss_9DE0;
                    slot++;
                    lbl_3_common_bss_350E4[0].unk3C[*count]++;
                    obj = &lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_9DE0];
                    CTRLBuildMatrix(&obj->control, m);
                    fn_3_B8464(m, obj->unk_78);
                    m[1][3] *= -100.0f;
                    fn_3_B8464(m, obj->unk_78);
                    (*drawn)++;
                }
            }
        }
        if (lbl_3_common_bss_350E4[0].unk3C[*count] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
            (*count)++;
        }
    }
}
#pragma auto_inline reset

typedef struct C5CE0Arg {
    u8 _pad0[0x99];
    u8 unk_0x99;  /* 0x99: reset done outside live play */
    u8 _pad9A[0x9C - 0x9A];
    Vec pos;      /* 0x9C */
    u8 unk_0xA8;  /* 0xA8: index in its position table */
    u8 _padA9[0xAC - 0xA9];
    union {
        struct { /* lbl_3_data_17514 pop-up objects */
            f32 unk_0xAC; /* 0xAC: rise speed */
            u8 unk_0xB0;  /* 0xB0: state */
            u8 unk_0xB1;  /* 0xB1: state timer, frames */
            u8 unk_0xB2;  /* 0xB2: armed */
        };
        struct { /* lbl_3_data_175FC launched objects */
            Vec vel;      /* 0xAC: per frame; y is subtracted */
            u16 unk_0xB8; /* 0xB8: launch heading, degrees */
            u16 unk_0xBA; /* 0xBA: random heading range, degrees */
            u8 unk_0xBC;  /* 0xBC: frames until the next launch */
            u8 unk_0xBD;  /* 0xBD: state (all object kinds) */
        };
    };
} C5CE0Arg; /* view of StadiumObjectElem, whose header types 0x9C and 0xBC differently */

// .text:0x000C444C size:0x2D8 mapped:0x807034E0
// Sets up a burst of particles from a stadium object's position: random direction over the whole sphere, released six per frame.
void fn_3_C444C(struct Struct_800339F0_Result* obj, C5CE0Arg* src) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;
    u32 i;
    f32 x = src->pos.x;
    f32 y = src->pos.y;
    f32 z = src->pos.z;
    f32 pitch;
    f32 yaw;
    f32 speed;

    for (i = 0; p != NULL; p = p->next, i++) {
        p->pos.x = x;
        p->pos.y = y;
        p->pos.z = z;
        pitch = 3.1415927f * (rand() % 360) / 180.0f;
        yaw = 3.1415927f * (rand() % 360) / 180.0f;
        speed = 0.5f - (rand() % 3) / 10.0f;
        p->vel.x = speed * cos(pitch) * cos(yaw);
        p->vel.y = -speed * sin(pitch);
        p->vel.z = speed * sin(pitch) * cos(yaw);
        p->unk3C = 4.4f;
        p->unk38 = 4.4f;
        p->unk48 = i / 6;
        p->unk4D = 0x1B;
        p->unk4E = 0;
        p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
        p->unk4A = 1;
    }
}


// .text:0x000C4724 size:0x1AC mapped:0x807037B8
BOOL fn_3_C4724(struct Struct_800339F0_Result* obj) {
    StaC2Particle* p;
    u32 i;

    i = 0;
    p = (StaC2Particle*)obj->listHead;
    fn_80033620(obj);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        if (p->unk48 != 0) {
            p->unk48 -= (lbl_80366158._28 == 0);
        } else {
            if (p->unk4A == 0) {
                goto next;
            }
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, obj->field_0x10);
            if (lbl_80366158._28 == 0) {
                p->pos.x += p->vel.x;
                p->pos.y += p->vel.y;
                p->pos.z += p->vel.z;
                p->unk38 -= 0.275f;
                p->unk3C -= 0.275f;
                p->unk43 -= 15;
                if (p->unk38 <= 0.0f || p->unk3C <= 0.0f) {
                    p->unk4A = 0;
                }
            }
        }
        i++;
    next:
        p = p->next;
    } while (p != NULL && i < obj->count);
    obj->field_0x24 -= (lbl_80366158._28 == 0);
    if (obj->field_0x24 == 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000C48D0 size:0x2B0 mapped:0x80703964
// Sets up a burst of particles from origin: random direction over the upper hemisphere, released six per frame.
void fn_3_C48D0(struct Struct_800339F0_Result* obj, Vec origin) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;
    u32 i;
    f32 pitch;
    f32 yaw;
    f32 speed;

    for (i = 0; p != NULL; p = p->next, i++) {
        p->pos.x = origin.x;
        p->pos.y = origin.y;
        p->pos.z = origin.z;
        pitch = 3.1415927f * (rand() % 181) / 180.0f;
        yaw = 3.1415927f * (rand() % 360) / 180.0f;
        speed = 0.5f - (rand() % 3) / 10.0f;
        p->vel.x = speed * cos(pitch) * cos(yaw);
        p->vel.y = -speed * sin(pitch);
        p->vel.z = speed * sin(pitch) * cos(yaw);
        p->unk3C = 4.4f;
        p->unk38 = 4.4f;
        p->unk48 = i / 6;
        p->unk4D = 0x1B;
        p->unk4E = 0;
        p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
        p->unk4A = 1;
    }
}

// .text:0x000C4B80 size:0x174 mapped:0x80703C14
void fn_3_C4B80(void) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection(fn_80052734(fn_8005268C())->projMtx, GX_PERSPECTIVE);
    GXLoadPosMtxImm(fn_80052734(fn_8005268C())->viewMtx, 0);
    GXSetCurrentMtx(0);
}

// .text:0x000C4CF4 size:0x20C mapped:0x80703D88
void fn_3_C4CF4(struct Struct_800339F0_Result* obj, u8 id) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection(fn_80052734(fn_8005268C())->projMtx, GX_PERSPECTIVE);
    GXLoadPosMtxImm(fn_80052734(fn_8005268C())->viewMtx, 0);
    GXSetCurrentMtx(0);
    for (; p != NULL; p = p->next) {
        if (p->unk48 <= 0 && p->unk4A > 0 && id == p->unk50) {
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, obj->field_0x10);
        }
    }
}

// .text:0x000C4F00 size:0x404 mapped:0x80703F94
// Each frame grows and brightens every particle up to size 2, shrinks it back to nothing, then restarts it at a random point within 1.5 units of the owner, 2.5 above it.
BOOL fn_3_C4F00(struct Struct_800339F0_Result* obj) {
    StaC2Particle* p;
    Mtx m;
    Vec offset;

    fn_80033620(obj);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    p = (StaC2Particle*)obj->listHead;
    do {
        if (p->unk48 != 0) {
            p->unk48 -= (lbl_80366158._28 == 0);
            if (p->unk48 == 0) {
                f32 radius;
                f32 angle;

                radius = (f32)(15 - rand() % 31) / 10.0f;
                angle = 3.1415927f * (f32)(rand() % 361) / 180.0f;
                offset.x = radius * cos(angle);
                offset.z = radius * sin(angle);
                offset.y = 2.5f;
                CTRLBuildMatrix((Control*)obj->field_0x20, m);
                PSMTXMultVec(m, &offset, &p->pos);
            }
        } else if (p->unk4A != 0 && lbl_80366158._28 == 0) {
            if (p->unk4F == 0) {
                p->unk43 += 15;
                p->unk38 += 0.125f;
                p->unk3C += 0.125f;
                if (p->unk38 >= 2.0f || p->unk3C >= 2.0f) {
                    p->unk4F = 1;
                }
            } else {
                p->unk43 -= 15;
                p->unk38 -= 0.125f;
                p->unk3C -= 0.125f;
                if (p->unk38 <= 0.0f || p->unk3C <= 0.0f) {
                    p->unk4A = 0;
                }
            }
        }
        if (p->unk4A == 0) {
            p->unk3C = 0.0f;
            p->unk38 = 0.0f;
            p->unk4A = 1;
            p->unk4F = 0;
            p->unk48 = 0;
            {
                f32 angle; /* FAKEMATCH: declared in the opposite order from the first copy to get the same registers */
                f32 radius;

                radius = (f32)(15 - rand() % 31) / 10.0f;
                angle = 3.1415927f * (f32)(rand() % 361) / 180.0f;
                offset.x = radius * cos(angle);
                offset.z = radius * sin(angle);
                offset.y = 2.5f;
                CTRLBuildMatrix((Control*)obj->field_0x20, m);
                PSMTXMultVec(m, &offset, &p->pos);
            }
            p->unk43 = 0;
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}


#pragma auto_inline on /* FAKEMATCH: emitted and also inlined into fn_3_C63D0 */
// .text:0x000C5304 size:0x1CC mapped:0x80704398
void fn_3_C5304(struct Struct_800339F0_Result* obj, C5CE0Arg* src) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;
    s16 delay = 0;

    obj->field_0x18 = &src->pos;
    obj->field_0x20 = src;
    for (; p != NULL; p = p->next) {
        p->unk3C = 0.0f;
        p->unk38 = 0.0f;
        p->unk48 = delay;
        delay += 4;
        p->unk4D = 0x15;
        p->unk4E = 0;
        p->unk40[0] = p->unk40[1] = p->unk40[2] = 0xFF;
        p->unk43 = 0;
        p->unk4A = 1;
        p->unk4F = 0;
        if (p->unk48 == 0) {
            p->pos.x = obj->field_0x18->x + (f32)(15 - rand() % 31) / 10.0f;
            p->pos.y = 2.5f + obj->field_0x18->y;
            p->pos.z = obj->field_0x18->z + (f32)(15 - rand() % 31) / 10.0f;
        } else {
            p->pos.x = p->pos.y = p->pos.z = 0.0f;
        }
    }
}
#pragma auto_inline reset

// .text:0x000C54D0 size:0x218 mapped:0x80704564
void fn_3_C54D0(StadiumObjectElem* elem) {
    struct Struct_800339F0_Result* obj;
    StaC2Particle* p;

    obj = fn_800339F0(0, (u8)(elem->unk_A8 + 0x2A));
    if (obj == NULL) {
        return;
    }
    p = (StaC2Particle*)obj->listHead;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection(fn_80052734(fn_8005268C())->projMtx, GX_PERSPECTIVE);
    GXLoadPosMtxImm(fn_80052734(fn_8005268C())->viewMtx, 0);
    GXSetCurrentMtx(0);
    for (; p != NULL; p = p->next) {
        if (p->unk48 <= 0 && p->unk4A > 0 && p->unk50 == 1) {
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, obj->field_0x10);
        }
    }
}

// .text:0x000C56E8 size:0x294 mapped:0x8070477C
void fn_3_C56E8(StadiumObjectElem* elem) {
    Vec elemPos;
    Vec particlePos;
    struct Struct_800339F0_Result* obj;
    StaC2Particle* p;

    PSMTXMultVec(fn_80052734(fn_8005268C())->viewMtx, (Vec*)&elem->unk9C, &elemPos);
    obj = fn_800339F0(0, (u8)(elem->unk_A8 + 0x2A));
    if (obj == NULL) return;
    p = (StaC2Particle*)obj->listHead;
    for (; p != NULL; p = p->next) {
        PSMTXMultVec(fn_80052734(fn_8005268C())->viewMtx, &p->pos, &particlePos);
        if (elemPos.z >= particlePos.z) p->unk50 = 0;
        else p->unk50 = 1;
    }
    p = (StaC2Particle*)obj->listHead;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetProjection(fn_80052734(fn_8005268C())->projMtx, GX_PERSPECTIVE);
    GXLoadPosMtxImm(fn_80052734(fn_8005268C())->viewMtx, 0);
    GXSetCurrentMtx(0);
    for (; p != NULL; p = p->next) {
        if (p->unk48 <= 0 && p->unk4A > 0 && p->unk50 == 0) {
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, obj->field_0x10);
        }
    }
}

// .text:0x000C597C size:0x364 mapped:0x80704A10
// Starts stadium object idx's particle burst (with its sound) and puts the object in state 2, hidden, for 10 units of unkA0.
void fn_3_C597C(s32 idx) {
    struct Struct_800339F0_Result* obj;
    u32 i;
    StaC2Particle* p;
    StadiumObjectElem* elem = &lbl_3_common_bss_350E4[0].src[idx];
    f32 speed;
    f32 x;
    f32 y;
    f32 z;
    f32 pitch;
    f32 yaw;

    pitchingMachinePitching((u8)(elem->unk_A8 + 0x2A));
    /* FAKEMATCH: UnknownHeaders.h declares the last parameter s32; the u8 conversion at the call needs the real prototype (gap_80032038.h) */
    obj = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C4724, 0x80, 0, 0x18, 1, elem->unk_A8 + 0x34);
    if (obj != NULL) {
        /* FAKEMATCH: copy of fn_3_C444C; inlining it allocates the float registers in another order */
        p = (StaC2Particle*)obj->listHead;
        x = ((C5CE0Arg*)elem)->pos.x;
        y = ((C5CE0Arg*)elem)->pos.y;
        z = ((C5CE0Arg*)elem)->pos.z;
        for (i = 0; p != NULL; p = p->next, i++) {
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            pitch = 3.1415927f * (rand() % 360) / 180.0f;
            yaw = 3.1415927f * (rand() % 360) / 180.0f;
            speed = 0.5f - (rand() % 3) / 10.0f;
            p->vel.x = speed * cos(pitch) * cos(yaw);
            p->vel.y = -speed * sin(pitch);
            p->vel.z = speed * sin(pitch) * cos(yaw);
            p->unk3C = 4.4f;
            p->unk38 = 4.4f;
            p->unk48 = i / 6;
            p->unk4D = 0x1B;
            p->unk4E = 0;
            p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
            p->unk4A = 1;
        }
        obj->field_0x10 = lbl_3_bss_9F0C;
        obj->field_0x24 = 30;
    }
    ((C5CE0Arg*)elem)->unk_0xBD = 2;
    elem->flag90_80 = 0;
    elem->unkA0 = 10.0f;
}

// .text:0x000C5CE0 size:0xFC mapped:0x80704D74
#pragma auto_inline on /* FAKEMATCH: emitted and also inlined into fn_3_C5DDC */
BOOL fn_3_C5CE0(C5CE0Arg* arg0) {
    VecXYZ fpos = {0.0f, 0.0f, 0.0f};
    Vec diff;
    u32 i;

    if (g_GameLogic.gameStatus == 2 && g_GameLogic.playOver != 0) {
        return FALSE;
    }
    for (i = 0; i < 9; i++) {
        memset(&fpos, 0, sizeof(fpos));
        fn_8001B728(i, 4, &fpos);
        PSVECSubtract((Vec*)&fpos, &arg0->pos, &diff);
        if (PSVECMag(&diff) <= 2.6f) {
            fn_3_25844(i, 1);
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x000C5DDC size:0x480 mapped:0x80704E70
// Task: bursts each armed object of the group when a fielder comes within reach, hiding it for 10 units of unkA0; removes itself when flagged.
void fn_3_C5DDC(void) {
    struct Struct_800339F0_Result* obj;
    Rep1FD8Bss* bss = &lbl_3_bss_9D80;
    u32 j;
    StaC2Particle* p;
    C5CE0Arg* elem;
    u32 i;
    Vec origin;
    f32 x;
    f32 speed;
    f32 y;
    f32 z;
    f32 pitch;
    f32 yaw;

    if (bss->unk_0x02 != 0) {
        bss->unk_0x02 = 0;
        fn_800B0A14_removeQueue();
        return;
    }
    for (i = 0; i < bss->unk_0x63; i++) {
        elem = (C5CE0Arg*)&lbl_3_common_bss_350E4[0].src[bss->unk_0x62 + i];
        if (elem->unk_0xBD == 1) {
            if ((u8)fn_3_C5CE0(elem)) {
                /* FAKEMATCH: UnknownHeaders.h declares the last parameter s32; the u8 conversion at the call needs the real prototype (gap_80032038.h) */
                obj = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C4724, 0x80, 0, 0x18, 1, elem->unk_0xA8 + 0x34);
                if (obj != NULL) {
                    /* FAKEMATCH: copy of fn_3_C48D0; inlining it allocates the float registers in another order */
                    origin = elem->pos;
                    p = (StaC2Particle*)obj->listHead;
                    y = origin.y;
                    z = origin.z;
                    x = origin.x;
                    for (j = 0; p != NULL; p = p->next, j++) {
                        p->pos.x = x;
                        p->pos.y = y;
                        p->pos.z = z;
                        pitch = 3.1415927f * (rand() % 181) / 180.0f;
                        yaw = 3.1415927f * (rand() % 360) / 180.0f;
                        speed = 0.5f - (rand() % 3) / 10.0f;
                        p->vel.x = speed * cos(pitch) * cos(yaw);
                        p->vel.y = -speed * sin(pitch);
                        p->vel.z = speed * sin(pitch) * cos(yaw);
                        p->unk3C = 4.4f;
                        p->unk38 = 4.4f;
                        p->unk48 = j / 6;
                        p->unk4D = 0x1B;
                        p->unk4E = 0;
                        p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
                        p->unk4A = 1;
                    }
                    obj->field_0x10 = bss->unk_0x18C;
                    obj->field_0x24 = 30;
                }
                elem->unk_0xBD = 2;
                ((StadiumObjectElem*)elem)->flag90_80 = 0;
                ((StadiumObjectElem*)elem)->unkA0 = 10.0f;
            }
        }
    }
}
#pragma auto_inline reset

// .text:0x000C625C size:0x174 mapped:0x807052F0
#pragma auto_inline on /* FAKEMATCH: emitted and also inlined into fn_3_C63D0 */
BOOL fn_3_C625C(C5CE0Arg* arg0) {
    Vec pos;
    Vec diff;
    s32 stadium;
    u8 vol;
    u8 pan;
    SND_VOICEID vid;

    pos = arg0->pos;
    if (g_Ball.ballState == 1) {
        return FALSE;
    }
    if ((g_Ball.currentStarSwing2 == 11) | (g_Ball.currentStarSwing2 == 12)) {
        return FALSE;
    }
    pos.y *= -1.0f;
    PSVECSubtract((Vec*)&g_Ball.AtBat_Contact_BallPos, &pos, &diff);
    if (PSVECMag(&diff) <= 2.6f) {
        stadium = g_d_GameSettings.StadiumID;
        if (g_d_GameSettings.GameModeSelected == 6) {
            vol = lbl_3_data_84B8[0][2].vol;
        } else {
            vol = lbl_3_data_8404[stadium][2].vol;
        }
        vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 2, vol, 0x3F, 0);
        if (g_d_GameSettings.GameModeSelected == 6) {
            pan = lbl_3_data_84B8[0][2].pan;
        } else {
            pan = lbl_3_data_8404[stadium][2].pan;
        }
        sndFXCtrl(vid, 0x5B, pan);
        return TRUE;
    }
    return FALSE;
}

// .text:0x000C63D0 size:0xDFC mapped:0x80705464
typedef struct {
    Vec pos;     /* 0x00 */
    f32 unk_0xC; /* 0x0C: facing, degrees */
    u8 unk_0x10; /* 0x10: 7 = not drawn */
    u8 _pad11;
    u8 unk_0x12; /* 0x12: draw group */
    u8 _pad13[0x18 - 0x13];
} RepC71CCEntry; /* size 0x18 */

extern f32 lbl_3_data_175F0[3]; /* launch speeds */
extern RepC71CCEntry lbl_3_data_175FC[11];

/* Non-matching: 9 register-only lines (hit is r25 in the target, r27 here; stadium r24, r26 here). See .agent/units/game__game__rep_1FD8.md. */
// Per-frame update of a lbl_3_data_175FC launched object: waits (while no fielder is within 5 units), launches on a random heading with a trail,
// flies under gravity turned along its velocity, and bursts when it lands or meets the ball, then resets after the burst.
void fn_3_C63D0(C5CE0Arg* obj) {
    Vec up = { 0.0f, 1.0f, 0.0f };
    VecSrcDst path;
    CollisionStruct collision;
    Vec axis;
    Vec dir;
    Quaternion quat;
    struct Struct_800339F0_Result* burst;
    u32 i;
    u32 stadium;
    u8 hit = 0;
    SND_VOICEID vid;
    u8 vol;
    u8 pan;
    f32 angle;
    f32 speed;

    if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (obj->unk_0x99 == 0) {
            obj->pos.x = lbl_3_data_175FC[obj->unk_0xA8].pos.x;
            obj->pos.y = lbl_3_data_175FC[obj->unk_0xA8].pos.y;
            obj->pos.z = lbl_3_data_175FC[obj->unk_0xA8].pos.z;
            obj->unk_0xBD = 0;
            CTRLSetTranslation((Control*)obj, obj->pos.x, obj->pos.y, obj->pos.z);
            ((StadiumObjectElem*)obj)->flag90_80 = 0;
            pitchingMachinePitching((u8)(obj->unk_0xA8 + 0x2A));
            pitchingMachinePitching((u8)(obj->unk_0xA8 + 0x34));
            obj->unk_0x99 = 1;
        }
        return;
    }
    obj->unk_0x99 = 0;
    switch (obj->unk_0xBD) {
    case 0:
        if (obj->unk_0xBC == 0) {
            for (i = 6; i < 9; i++) {
                if ((f32)sqrt(pow(g_hugeAnimStruct.AnimationStructPtrs[i]->unk34.x - obj->pos.x, 2.0) +
                              pow(g_hugeAnimStruct.AnimationStructPtrs[i]->unk34.z - obj->pos.z, 2.0)) < 5.0) {
                    obj->pos.x = lbl_3_data_175FC[obj->unk_0xA8].pos.x;
                    obj->pos.y = lbl_3_data_175FC[obj->unk_0xA8].pos.y;
                    obj->pos.z = lbl_3_data_175FC[obj->unk_0xA8].pos.z;
                    CTRLSetTranslation((Control*)obj, obj->pos.x, obj->pos.y, obj->pos.z);
                    return;
                }
            }
            obj->unk_0xBD = 1;
            ((StadiumObjectElem*)obj)->flag90_80 = 1;
            angle = 3.1415927f * (f32)(obj->unk_0xB8 + fn_3_B7F70(obj->unk_0xBA)) / 180.0f;
            speed = lbl_3_data_175F0[fn_3_B7F70(3)];
            obj->vel.x = speed * cos(angle);
            obj->vel.y = 0.37f;
            obj->vel.z = speed * sin(angle);
            burst = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C4F00, 0x80, 0, 7, 1, obj->unk_0xA8 + 0x2A);
            if (burst != NULL) {
                fn_3_C5304(burst, obj);
                burst->field_0x10 = lbl_3_bss_9F0C;
            }
            obj->unk_0xBC = fn_3_B7F70(240) + 1;
            stadium = g_d_GameSettings.StadiumID;
            if (g_d_GameSettings.GameModeSelected == 6) {
                vol = lbl_3_data_84B8[0][3].vol;
            } else {
                vol = lbl_3_data_8404[stadium][3].vol;
            }
            vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 3, vol, 0x3F, 0);
            if (g_d_GameSettings.GameModeSelected == 6) {
                pan = lbl_3_data_84B8[0][3].pan;
            } else {
                pan = lbl_3_data_8404[stadium][3].pan;
            }
            sndFXCtrl(vid, 0x5B, pan);
        } else {
            obj->unk_0xBC--;
        }
        break;
    case 1:
        path.src = obj->pos;
        obj->pos.x += obj->vel.x;
        obj->pos.y -= obj->vel.y;
        obj->pos.z += obj->vel.z;
        path.dst = obj->pos;
        obj->vel.y -= 0.0044f;
        PSVECNormalize(&obj->vel, &dir);
        PSVECCrossProduct(&dir, &up, &axis);
        C_QUATRotAxisRad(&quat, &axis, (f32)acos(PSVECDotProduct(&dir, &up)));
        CTRLSetQuat((Control*)obj, quat.x, quat.y, quat.z, quat.w);
        if (obj->vel.y < 0.0f) {
            if ((u32)checkCollision(&path, &collision, 0, FALSE) != 0) {
                hit = 1;
            }
        }
        if ((u8)fn_3_C625C(obj)) {
            hit = 2;
        }
        if (hit) {
            pitchingMachinePitching((u8)(obj->unk_0xA8 + 0x2A));
            if (hit == 1) {
                burst = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C4724, 0x80, 0, 0x18, 1, obj->unk_0xA8 + 0x34);
                if (burst != NULL) {
                    /* FAKEMATCH: copy of fn_3_C48D0; inlining it allocates the float registers in another order */
                    Vec origin;
                    u32 j;
                    StaC2Particle* p;
                    f32 x;
                    f32 speed;
                    f32 z;
                    f32 y;
                    f32 pitch;
                    f32 yaw;

                    origin = obj->pos;
                    p = (StaC2Particle*)burst->listHead;
                    y = origin.y;
                    z = origin.z;
                    x = origin.x;
                    for (j = 0; p != NULL; p = p->next, j++) {
                        p->pos.x = x;
                        p->pos.y = y;
                        p->pos.z = z;
                        pitch = 3.1415927f * (rand() % 181) / 180.0f;
                        yaw = 3.1415927f * (rand() % 360) / 180.0f;
                        speed = 0.5f - (rand() % 3) / 10.0f;
                        p->vel.x = speed * cos(pitch) * cos(yaw);
                        p->vel.y = -speed * sin(pitch);
                        p->vel.z = speed * sin(pitch) * cos(yaw);
                        p->unk3C = 4.4f;
                        p->unk38 = 4.4f;
                        p->unk48 = j / 6;
                        p->unk4D = 0x1B;
                        p->unk4E = 0;
                        p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
                        p->unk4A = 1;
                    }
                    burst->field_0x10 = lbl_3_bss_9F0C;
                    burst->field_0x24 = 30;
                }
            } else if (hit == 2) {
                burst = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C4724, 0x80, 0, 0x18, 1, obj->unk_0xA8 + 0x34);
                if (burst != NULL) {
                    /* FAKEMATCH: copy of fn_3_C444C; inlining it allocates the float registers in another order */
                    u32 j;
                    StaC2Particle* p;
                    f32 pitch;
                    f32 yaw;
                    f32 z;
                    f32 y;
                    f32 speed;
                    f32 x;

                    p = (StaC2Particle*)burst->listHead;
                    x = obj->pos.x;
                    y = obj->pos.y;
                    z = obj->pos.z;
                    for (j = 0; p != NULL; p = p->next, j++) {
                        p->pos.x = x;
                        p->pos.y = y;
                        p->pos.z = z;
                        pitch = 3.1415927f * (rand() % 360) / 180.0f;
                        yaw = 3.1415927f * (rand() % 360) / 180.0f;
                        speed = 0.5f - (rand() % 3) / 10.0f;
                        p->vel.x = speed * cos(pitch) * cos(yaw);
                        p->vel.y = -speed * sin(pitch);
                        p->vel.z = speed * sin(pitch) * cos(yaw);
                        p->unk3C = 4.4f;
                        p->unk38 = 4.4f;
                        p->unk48 = j / 6;
                        p->unk4D = 0x1B;
                        p->unk4E = 0;
                        p->unk40[0] = p->unk40[1] = p->unk40[2] = p->unk43 = 0xFF;
                        p->unk4A = 1;
                    }
                    burst->field_0x10 = lbl_3_bss_9F0C;
                    burst->field_0x24 = 30;
                }
            }
            obj->unk_0xBD = 3;
            ((StadiumObjectElem*)obj)->flag90_80 = 0;
            obj->pos.y = 10.0f;
        }
        break;
    case 2:
        if (fn_80033928((u8)(obj->unk_0xA8 + 0x34)) == 0) {
            obj->unk_0xBD = 3;
        }
        break;
    case 3:
        obj->unk_0xBD = 0;
        obj->pos.x = lbl_3_data_175FC[obj->unk_0xA8].pos.x;
        obj->pos.y = lbl_3_data_175FC[obj->unk_0xA8].pos.y;
        obj->pos.z = lbl_3_data_175FC[obj->unk_0xA8].pos.z;
        obj->vel.y = 0.37f;
        ((StadiumObjectElem*)obj)->flag90_80 = 0;
        obj->unk_0xBC = fn_3_B7F70(240) + 1;
        CTRLSetRotation((Control*)obj, 0.0f, lbl_3_data_175FC[obj->unk_0xA8].unk_0xC, 0.0f);
        break;
    }
    CTRLSetTranslation((Control*)obj, obj->pos.x, obj->pos.y, obj->pos.z);
}
#pragma auto_inline reset

// .text:0x000C71CC size:0x278 mapped:0x80706260

// Queues the draw batches of the five groups of lbl_3_data_175FC objects (all drawn with object *idx): each at its own pose plus two raised copies offset by +/- the spread in x and z.
void fn_3_C71CC(s32* count, s32* idx) {
    ControlExt control;
    Mtx m;
    StadiumObjectElem* obj;
    u32 slot;
    s32 group;
    s32 i;
    f32 height;
    f32 spread;
    f32 width;
    f32 scale;
    f32 base;

    for (group = 0; group < 5; group++) {
        slot = lbl_3_common_bss_350E4[0].unk40[*count] = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
        fn_3_B8574();
        for (i = 0; i < 10; i++) {
            if (group == lbl_3_data_175FC[i].unk_0x12 && lbl_3_data_175FC[i].unk_0x10 != 7) {
                if (lbl_3_common_bss_350E4[0].src[*idx].flag90_40) {
                    lbl_3_common_bss_350E4[0].unk44[slot] = *idx;
                    slot++;
                    lbl_3_common_bss_350E4[0].unk3C[*count]++;
                    obj = &lbl_3_common_bss_350E4[0].src[*idx];
                    control = *(ControlExt*)&obj->control;
                    CTRLBuildMatrix(&obj->control, m);
                    fn_3_B8464(m, obj->unk_78);
                    width = 168.18182f;
                    spread = lbl_3_data_175F0[2] * width;
                    scale = 84.09091f;
                    base = 15.556819f;
                    height = -0.3 * scale + base;
                    CTRLSetTranslation(&control.control, spread + lbl_3_data_175FC[i].pos.x, height + lbl_3_data_175FC[i].pos.y,
                                       spread + lbl_3_data_175FC[i].pos.z);
                    CTRLBuildMatrix(&control.control, m);
                    fn_3_B8464(m, obj->unk_78);
                    CTRLSetTranslation(&control.control, lbl_3_data_175FC[i].pos.x - spread, height + lbl_3_data_175FC[i].pos.y,
                                       lbl_3_data_175FC[i].pos.z - spread);
                    CTRLBuildMatrix(&control.control, m);
                    fn_3_B8464(m, obj->unk_78);
                    (*idx)++;
                }
            }
        }
        if (lbl_3_common_bss_350E4[0].unk3C[*count] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
            (*count)++;
        }
    }
}

// .text:0x000C7444 size:0x58 mapped:0x807064D8
void fn_3_C7444(ActorObject* arg0) {
    hugeAnimStruct* has = (hugeAnimStruct*)arg0->wrapper->boneData;
    int state = arg0->state;
    AnimLevel1* level1 = has->entries_18->unk34;
    AnimLevel2* level2 = level1->ptr14;
    AnimLevel4* level4 = level2->ptr10;
    AnimObject* obj = level4->ptr04;

    switch (state) {
    case 0:
        obj->flags &= ~0x1FFF;
        obj->flags |= 2;
        return;
    default:
        obj->flags &= ~0x1FFF;
        return;
    }
}

// .text:0x000C749C size:0x11C mapped:0x80706530
void fn_3_C749C(void) {
    u32 stadium;
    u8 vol;
    u8 pan;
    SND_VOICEID vid;

    storeBallSfxPos((g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 2);
    stadium = g_d_GameSettings.StadiumID;
    if (g_d_GameSettings.GameModeSelected == 6) {
        vol = lbl_3_data_84B8[0][4].vol;
    } else {
        vol = lbl_3_data_8404[stadium][4].vol;
    }
    vid = sndFXStartEx(lbl_3_data_81DC[stadium] + 4, vol, 0x3F, 0);
    if (g_d_GameSettings.GameModeSelected == 6) {
        pan = lbl_3_data_84B8[0][4].pan;
    } else {
        pan = lbl_3_data_8404[stadium][4].pan;
    }
    sndFXCtrl(vid, 0x5B, pan);
}

// .text:0x000C75B8 size:0x1F4 mapped:0x8070664C
BOOL fn_3_C75B8(struct Struct_800339F0_Result* obj) {
    StaC2Particle* p;
    s32 t = -obj->field_0x24;

    fn_80033620(obj);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    p = (StaC2Particle*)obj->listHead;
    do {
        if (p->unk48 != 0) {
            p->unk48 -= (lbl_80366158._28 == 0);
        } else if (p->unk4A != 0) {
            fn_8003403C(p->unk38, p->unk3C);
            fn_80033CC8(p, obj->field_0x10);
            if (lbl_80366158._28 == 0) {
                if (p->unk38 < p->unk1C) {
                    p->unk38 += p->unk1C / 12.0f;
                    p->unk3C += p->unk1C / 12.0f;
                }
                p->pos.x += p->vel.x;
                p->pos.z += p->vel.z;
                p->pos.y = (p->vel.y + obj->field_0x18->y) - 5.0 * pow(2.0, t);
                if (30 - obj->field_0x24 >= 16) {
                    p->unk43 -= 10.928572f;
                }
            }
        }
        p = p->next;
    } while (p != NULL);
    obj->field_0x24 -= (lbl_80366158._28 == 0);
    if (obj->field_0x24 == 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000C77AC size:0x260 mapped:0x80706840
#pragma auto_inline on /* FAKEMATCH: fn_3_C77AC is emitted and also inlined into fn_3_C7A0C */
// Sets up a 12-way burst of particles around a lbl_3_data_17514 object: one every 30 degrees from its facing, released a few at a time over 30 frames.
void fn_3_C77AC(struct Struct_800339F0_Result* obj, C5CE0Arg* src) {
    StaC2Particle* p = (StaC2Particle*)obj->listHead;
    u32 i;
    f32 angle;

    obj->field_0x18 = &src->pos;
    obj->field_0x20 = src;
    obj->field_0x10 = lbl_3_bss_9F0C;
    obj->field_0x24 = 30;
    for (i = 0; p != NULL; p = p->next, i++) {
        p->unk3C = 0.0f;
        p->unk38 = 0.0f;
        p->unk1C = 8.0f - (f32)(rand() % 3);
        angle = (f32)(i * 30) + lbl_3_data_17514[src->unk_0xA8].unk_0xC;
        angle = 3.1415927f * angle / 180.0f;
        p->vel.x = 0.35f * cos(angle);
        p->vel.y = -(rand() % 3);
        p->vel.z = 0.35f * sin(angle);
        p->pos.x = obj->field_0x18->x;
        p->pos.z = obj->field_0x18->z;
        p->unk48 = i / 4;
        p->unk4D = 0x1C;
        p->unk4E = 0;
        p->unk40[0] = p->unk40[1] = p->unk40[2] = 0x7F;
        p->unk43 = 0x99;
        p->unk4A = 1;
    }
}

// .text:0x000C7A0C size:0x650 mapped:0x80706AA0
extern f32 lbl_3_data_17508[3];

// Per-frame update of a lbl_3_data_17514 pop-up object: when a hit ball is heading for it and comes within 23 units it sinks 2.5,
// shoots up to y = -5 with a particle burst, camera shake and sound, waits 41 frames and settles back.
void fn_3_C7A0C(C5CE0Arg* obj) {
    Vec sfxPos;
    struct Struct_800339F0_Result* burst;
    f32 x;
    f32 dist;

    if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (obj->unk_0x99 == 0) {
            obj->pos.y = lbl_3_data_17514[obj->unk_0xA8].pos.y;
            obj->unk_0xB0 = 0;
            obj->unk_0xB2 = 1;
            CTRLSetTranslation((Control*)obj, obj->pos.x, obj->pos.y, obj->pos.z);
            pitchingMachinePitching((u8)(obj->unk_0xA8 + 0x3E));
            obj->unk_0x99 = 1;
        }
        if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
            obj->unk_0xAC = lbl_3_data_17508[fn_3_B7F70(3)];
        }
        return;
    }
    obj->unk_0x99 = 0;
    switch (obj->unk_0xB0) {
    case 0:
        if (obj->unk_0xB2 != 0) {
            if (g_Ball.ballState != 0) {
                obj->unk_0xB2 = 0;
            } else if (g_Ball.physicsSubstruct.velocity.z < 0.0f) {
                obj->unk_0xB2 = 0;
            } else if (g_Ball.deadBallReason != 0) {
                obj->unk_0xB2 = 0;
            } else {
                x = (g_Ball.physicsSubstruct.velocity.x / g_Ball.physicsSubstruct.velocity.z) * (obj->pos.z - g_Ball.AtBat_Contact_BallPos.z) + g_Ball.AtBat_Contact_BallPos.x;
                if (x < obj->pos.x - 25.0f || x > 25.0f + obj->pos.x) {
                    obj->unk_0xB2 = 0;
                } else {
                    dist = sqrt(pow(obj->pos.x - g_Ball.AtBat_Contact_BallPos.x, 2.0) + pow(obj->pos.y + g_Ball.AtBat_Contact_BallPos.y, 2.0) + pow(obj->pos.z - g_Ball.AtBat_Contact_BallPos.z, 2.0));
                    if (dist < 23.0f && g_Ball.AtBat_Contact_BallPos.y < 3.0f - obj->pos.y) {
                        obj->unk_0xB0 = 1;
                    }
                }
            }
        }
        break;
    case 1:
        if (obj->pos.y <= lbl_3_data_17514[obj->unk_0xA8].pos.y - 2.5) {
            obj->pos.y = lbl_3_data_17514[obj->unk_0xA8].pos.y - 2.5;
            obj->unk_0xB0 = 2;
        } else {
            obj->pos.y -= 0.25;
        }
        break;
    case 2:
        obj->pos.y += obj->unk_0xAC;
        if (obj->pos.y >= -5.0) {
            obj->pos.y = -5.0f;
            memcpy(&sfxPos, &obj->pos, sizeof(Vec));
            obj->unk_0xB0 = 3;
            obj->unk_0xB1 = 0;
            lbl_3_bss_9D81 = 1;
            fn_800528AC((void (*)(void))fn_3_C3A38);
            fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 5, (VecXYZ*)&sfxPos, NULL, 9);
        }
        if (obj->pos.y + 4.0f * obj->unk_0xAC >= -5.0) {
            /* FAKEMATCH: UnknownHeaders.h declares the last parameter s32; the u8 conversion at the call needs the real prototype (gap_80032038.h) */
            burst = ((struct Struct_800339F0_Result* (*)(void (*)(void), u8, s32, s32, BOOL, u8))fn_80033A24)((void (*)(void))fn_3_C75B8, 0x80, 0, 0xC, 1, obj->unk_0xA8 + 0x3E);
            if (burst != NULL) {
                fn_3_C77AC(burst, obj);
            }
        }
        break;
    case 3:
        if (obj->unk_0xB1++ > 40) {
            obj->unk_0xB0 = 4;
            obj->unk_0xB1 = 0;
        }
        break;
    case 4:
        if (obj->pos.y <= lbl_3_data_17514[obj->unk_0xA8].pos.y) {
            obj->pos.y = lbl_3_data_17514[obj->unk_0xA8].pos.y;
            obj->unk_0xB0 = 0;
        } else {
            obj->pos.y -= 0.2;
        }
        break;
    }
    CTRLSetTranslation((Control*)obj, obj->pos.x, obj->pos.y, obj->pos.z);
}
#pragma auto_inline reset

// .text:0x000C805C size:0x1E0 mapped:0x807070F0
extern u8 lbl_3_bss_9DE4;

#pragma auto_inline on /* FAKEMATCH: emitted and also inlined into fn_3_C82B4 */
// Queues the draw batches of the five groups of lbl_3_data_17514 objects, each drawn at its own pose and again at its table x and z, 5 units below ground.
void fn_3_C805C(s32* count, s32* drawn) {
    ControlExt control;
    Mtx m;
    StadiumObjectElem* obj;
    u32 slot;
    s32 group;
    s32 i;

    for (group = 0; group < 5; group++) {
        slot = lbl_3_common_bss_350E4[0].unk40[*count] = lbl_3_common_bss_350E4[0].unk40[*count - 1] + lbl_3_common_bss_350E4[0].unk3C[*count - 1];
        fn_3_B8574();
        for (i = 0; i < 10; i++) {
            if (group == lbl_3_data_17514[i].unk_0x12 && lbl_3_data_17514[i].unk_0x10 != 7) {
                if (lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_9DE4].flag90_40) {
                    lbl_3_common_bss_350E4[0].unk44[slot] = i + lbl_3_bss_9DE4;
                    slot++;
                    lbl_3_common_bss_350E4[0].unk3C[*count]++;
                    obj = &lbl_3_common_bss_350E4[0].src[i + lbl_3_bss_9DE4];
                    control = *(ControlExt*)&obj->control;
                    CTRLBuildMatrix(&obj->control, m);
                    fn_3_B8464(m, obj->unk_78);
                    CTRLSetTranslation(&control.control, lbl_3_data_17514[i].pos.x, -5.0f, lbl_3_data_17514[i].pos.z);
                    CTRLBuildMatrix(&control.control, m);
                    fn_3_B8464(m, obj->unk_78);
                    (*drawn)++;
                }
            }
        }
        if (lbl_3_common_bss_350E4[0].unk3C[*count] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4[0].unk48[*count * 2].x, &lbl_3_common_bss_350E4[0].unk48[*count * 2 + 1].x);
            (*count)++;
        }
    }
}
#pragma auto_inline reset

// .text:0x000C823C size:0x78 mapped:0x807072D0
struct StadiumModel* fn_3_C823C(s32 arg0, Mtx m) {
    StadiumObjectElem* obj;

    obj = &lbl_3_common_bss_350E4[0].src[arg0];
    CTRLBuildMatrix((Control*)obj, m);
    if (obj->unk_A9 == 5) {
        m[1][3] = lbl_3_rodata_21F0;
    }
    return lbl_3_common_bss_350E4[0].src[arg0].unk_78;
}

// .text:0x000C82B4 size:0x39C mapped:0x80707348
// Allocates (once) and clears the stadium draw-batch tables, then queues the lbl_3_data_17514 and lbl_3_data_17704 objects.
void fn_3_C82B4(void) {
    UnknownStruct_350E4* p = lbl_3_common_bss_350E4;
    u32 n = p->memcpyCount;
    u32 size = n * sizeof(u32) + n * sizeof(u16) + n * sizeof(u32) + n * sizeof(VecXYZ) * 2;
    s32 count;
    s32 drawn;

    if (p->unk48 == NULL) {
        p->unk48 = _OSAllocFromHeap(4, size);
        lbl_3_common_bss_350E4[0].unk3C = (u32*)&p->unk48[p->memcpyCount * 2];
        lbl_3_common_bss_350E4[0].unk44 = lbl_3_common_bss_350E4[0].unk3C + p->memcpyCount;
        lbl_3_common_bss_350E4[0].unk40 = (u16*)(lbl_3_common_bss_350E4[0].unk44 + p->memcpyCount);
    }
    memset(p->unk48, 0, size);
    count = 0;
    drawn = 0;
    fn_3_C805C(&count, &drawn);
    fn_3_C42A4(&count, &drawn);
    lbl_3_common_bss_350E4[0].unk64 = count;
}

// .text:0x000C8650 size:0xD2C mapped:0x807076E4
void fn_3_C8650(void) {
    return;
}
