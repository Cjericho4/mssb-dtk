#include "Dolphin/GX/GXFifo.h"
#include "Dolphin/GX/GXGeometry.h"
#include "Dolphin/GX/GXLight.h"
#include "Dolphin/GX/GXPixel.h"
#include "Dolphin/GX/GXTev.h"
#include "Dolphin/GX/GXTransform.h"
#include "game/rep_3310.h"
#include "game/rep_3448.h"
#include "UnknownHeaders.h"
#include "header_rep_data.h"
#include "game/rep_1E08.h"
#include "game/gap_90754.h"
#include "game/rep_1C0.h"
#include "game/rep_1D58.h"
#include "game/rep_1838.h"
#include "game/m_sound.h"
#include "game/gap_1293D0.h"

typedef struct Rep3310Item {
    u8 _pad0[0x14];
    AnimLevel2* field_0x14;
} Rep3310Item;

typedef struct Rep3310List {
    u8 _pad0[0x06];
    u16 count;
    u8 _pad1[0x10];
    Rep3310Item** items;
} Rep3310List;

typedef struct Rep3310Entry2D94Ext {
    u8 _padPreFCC[0xFCC];
    f32 field_0xFCC;
    f32 field_0xFD0;
    f32 field_0xFD4;
    u8 _pad0[0xFEE - 0xFD8];
    u8 field_0xFEE;
    u8 _padFEF[0x19F0 - 0xFEF];
    void (*field_0x19F0)(s32);
    f32 field_0x19F4;
    f32 field_0x19F8;
    f32 field_0x19FC;
    u8 _pad1A00[0x1A16 - 0x1A00];
    u8 field_0x1A16;
    u8 _pad1[0x2440 - 0x1A17];
    void (*field_0x2440)(void);
    f32 field_0x2444;
    f32 field_0x2448;
    f32 field_0x244C;
    u8 _pad2450[0x2454 - 0x2450];
    f32 field_0x2454;
    u8 _pad2458[0x2466 - 0x2458];
    u8 field_0x2466;
    u8 _pad2467[0x2508 - 0x2467];
    void (*field_0x2508)(s32);
    f32 field_0x250C;
    f32 field_0x2510;
    f32 field_0x2514;
    u8 _pad2[0x252E - 0x2518];
    u8 field_0x252E;
} Rep3310Entry2D94Ext;

typedef struct Rep3310Entry2D94Pos {
    u8 _pad0[0x04];
    f32 field_0x04;
    f32 field_0x08;
    f32 field_0x0C;
} Rep3310Entry2D94Pos;

typedef struct Rep3310MiniPos {
    f32 field_0x00;
    u8 _pad0[0x04];
    f32 field_0x08;
    u8 _pad1[0x31];
    u8 field_0x3D;
} Rep3310MiniPos;

static const f32 lbl_3_rodata_338C[8] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f };

void fn_8001D0D0(s32 index, f32 scale);
extern s32 fn_8005268C(void);
extern void fn_80033B58(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern f32 lbl_3_rodata_33C0;
extern f32 lbl_3_rodata_33C4;
extern f32 lbl_3_rodata_33C8;
extern f32 lbl_3_rodata_33E4;
extern f32 lbl_3_rodata_33E8;
extern f32 lbl_3_rodata_33EC;
extern f32 lbl_3_data_21A64;

extern void minigamesGXStuff(void);
extern void minigamesSetSomePointers(void);
extern void minigamesSetSomePointers2(void);
extern void fn_80035B50(s32 arg0);
extern void fn_80018B38(void);
extern int lbl_3_data_69D0;
u32 fn_80024DB0(CommonBss32724Timer* timer);
void fn_80024FA4(AnimLevel1** anim, s32 arg1, CommonBss32724Timer* timer, s32 arg3);
extern f32 lbl_3_data_22694[6];
extern s16 lbl_3_data_226AC[8];

/* Animation control block embedded at HugeAnimEntry68+0x34 (spans into the next entry). */
typedef struct Rep3310AnimCtrl {
    /* 0x00 */ AnimLevel1* anim;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 _pad8[0x6];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 _pad10[0x44];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 unk59;
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
} Rep3310AnimCtrl;

// .text:0x00116840 size:0x190 mapped:0x807558D4
void fn_3_116840(void) {
    return;
}

// .text:0x001169D0 size:0x168 mapped:0x80755A64
void fn_3_1169D0(void) {
    s32 i;

    g_hugeAnimStruct.entries_2D94[251].unk_26 = 0;
    for (i = 0; i < 7; i++) {
        g_hugeAnimStruct.entries_2D94[i + 230].unk_26 = 0;
        g_hugeAnimStruct.entries_2D94[i + 237].unk_26 = 0;
        g_hugeAnimStruct.entries_2D94[i + 244].unk_26 = 0;
        g_hugeAnimStruct.entries_2D94[i + 252].unk_26 = 0;
        g_hugeAnimStruct.entries_2D94[i + 259].unk_26 = 0;
        g_hugeAnimStruct.entries_2D94[i + 266].unk_26 = 0;
    }
}

// .text:0x00116B38 size:0x3C mapped:0x80755BCC


void fn_3_116B38(void) {
    s32 multiplier = 2;

    if (g_Minigame.GameMode_MiniGame == 3) {
        multiplier = 31;
    }

    ((u8*)g_hugeAnimStruct.entries_2D94)[multiplier * 40 + 0x26] = 0;
}

// .text:0x00116B74 size:0x8A8 mapped:0x80755C08
void fn_3_116B74(void) {
    return;
}

// .text:0x0011741C size:0x78 mapped:0x807564B0
void fn_3_11741C(s32 index) {
    Rep3310List* list;
    s32 cmpA;
    s32 cmpB;
    s32 i;
    s16 state;
    u8 temp;

    temp = g_Minigame._CCE[0];
    cmpA = temp - 1;
    cmpB = 1 - temp;
    state = 2 & ~((~(cmpA | cmpB)) >> 0x1F);

    list = (Rep3310List*)g_hugeAnimStruct.entries_68[index].unk34;
    for (i = 0; i < list->count; i++) {
        list->items[i]->field_0x14->ptr08->ptr0C->field_0x20 = state;
    }
}

// .text:0x00117494 size:0xF4 mapped:0x80756528
void fn_3_117494(void) {
    StadiumObjEntry* actors;
    MiniGameStruct* minigame = &g_Minigame;
    actors = (StadiumObjEntry*)g_hugeAnimStruct.entries_2D94;
    actors[237].visible = 0;
    actors[101].visible = 0;
    actors[237].func = NULL;
    if ((u8)minigame->_CCE[0] != 0 && (minigame->_CCC > 60 || minigame->_CCC % 2 != 0)) {
        actors[237].visible = 1;
        actors[237].func = fn_3_11741C;
        actors[237].pos.x = minigame->_CB0;
        actors[237].pos.y = -minigame->_CB4;
        actors[237].pos.z = minigame->_CB8;
        fn_8001D0D0(237, 2.5f);
        actors[101].visible = 1;
        actors[101].pos.x = minigame->_CB0;
        actors[101].pos.y = -0.05f;
        actors[101].pos.z = minigame->_CB8;
        fn_8001D0D0(101, 12.5f);
    }
}

// .text:0x00117588 size:0x464 mapped:0x8075661C
void fn_3_117588(s32 index) {
    Rep3310Entry2D94Pos* entry;
    Rep3310List* list;
    Rep3310MiniPos* minigamePos;
    Fn52768Result* camera;
    f32 scale;
    f32 texCoords[8];
    f32 vertices[4][3];
    u32 color;
    s32 state;
    s32 i;

    entry = (Rep3310Entry2D94Pos*)&g_hugeAnimStruct.entries_2D94[index];
    minigamePos = (Rep3310MiniPos*)&g_Minigame.unkBB0[index - 0xE9];

    scale = 2.5f *
            (1.0f - ((-entry->field_0x08 * 0.5f) / lbl_3_data_21A64));

    texCoords[0] = lbl_3_rodata_338C[0];
    texCoords[1] = lbl_3_rodata_338C[1];
    texCoords[2] = lbl_3_rodata_338C[2];
    texCoords[3] = lbl_3_rodata_338C[3];
    texCoords[4] = lbl_3_rodata_338C[4];
    texCoords[5] = lbl_3_rodata_338C[5];
    texCoords[6] = lbl_3_rodata_338C[6];
    texCoords[7] = lbl_3_rodata_338C[7];

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);

    color = 0x9B;

    vertices[0][0] = minigamePos->field_0x00 - ((2.8f * scale) * 0.5f);
    vertices[0][1] = -0.060000002f;
    vertices[0][2] = entry->field_0x0C + ((2.5f * scale) * 0.5f);
    vertices[1][0] = minigamePos->field_0x00 + ((2.8f * scale) * 0.5f);
    vertices[1][1] = -0.060000002f;
    vertices[1][2] = entry->field_0x0C + ((2.5f * scale) * 0.5f);
    vertices[2][0] = minigamePos->field_0x00 + ((2.8f * scale) * 0.5f);
    vertices[2][1] = -0.060000002f;
    vertices[2][2] = entry->field_0x0C - ((2.5f * scale) * 0.5f);
    vertices[3][0] = minigamePos->field_0x00 - ((2.8f * scale) * 0.5f);
    vertices[3][1] = -0.060000002f;
    vertices[3][2] = entry->field_0x0C - ((2.5f * scale) * 0.5f);

    camera = fn_80052768(fn_8005268C());
    GXLoadPosMtxImm(camera->mtx, 0);
    GXSetCurrentMtx(0);
    camera = fn_80052768(fn_8005268C());
    GXSetProjection(*(Mtx44*)camera, GX_PERSPECTIVE);
    fn_80033B58(lbl_3_common_bss_32724.field6C, 0x13, 0, 0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GX_WRITE_F32(vertices[0][0]);
    GX_WRITE_F32(vertices[0][1]);
    GX_WRITE_F32(vertices[0][2]);
    GX_WRITE_U32(color);
    GX_WRITE_F32(texCoords[0]);
    GX_WRITE_F32(texCoords[1]);
    GX_WRITE_F32(vertices[1][0]);
    GX_WRITE_F32(vertices[1][1]);
    GX_WRITE_F32(vertices[1][2]);
    GX_WRITE_U32(color);
    GX_WRITE_F32(texCoords[2]);
    GX_WRITE_F32(texCoords[3]);
    GX_WRITE_F32(vertices[2][0]);
    GX_WRITE_F32(vertices[2][1]);
    GX_WRITE_F32(vertices[2][2]);
    GX_WRITE_U32(color);
    GX_WRITE_F32(texCoords[4]);
    GX_WRITE_F32(texCoords[5]);
    GX_WRITE_F32(vertices[3][0]);
    GX_WRITE_F32(vertices[3][1]);
    GX_WRITE_F32(vertices[3][2]);
    GX_WRITE_U32(color);
    GX_WRITE_F32(texCoords[6]);
    GX_WRITE_F32(texCoords[7]);

    list = (Rep3310List*)g_hugeAnimStruct.entries_68[index].unk34;
    state = 1;
    if ((minigamePos->field_0x3D == 1) || (minigamePos->field_0x3D == 5)) {
        state = 0;
    }

    for (i = 0; i < list->count; i++) {
        list->items[i]->field_0x14->ptr08->ptr0C->field_0x20 = state;
    }
}

// .text:0x001179EC size:0xF8 mapped:0x80756A80
void fn_3_1179EC(void) {
    HugeAnimEntry2D94* e;
    MiniGamePosElement* p;
    u32 i;

    for (i = 0; i < 4; i++) {
        e = &g_hugeAnimStruct.entries_2D94[i + 233];
        p = &g_Minigame.unkBB0[i];
        e->unk_26 = 0;
        e->callback = NULL;
        if (g_Minigame.unkBB0[i].unk3D != 0) {
            e->unk_26 = 1;
            e->pos.x = p->_00;
            e->pos.y = -p->unk4;
            e->pos.z = p->_08;
            e->vel.x = 0.017453292f * p->unk18;
            e->vel.y = 0.017453292f * p->unk1C;
            e->vel.z = 0.017453292f * p->unk20;
            fn_8001D0D0(i + 233, 2.5f);
            e->callback = fn_3_117588;
        }
    }
}

typedef struct {
    void (*func)(s32);
    VecXYZ pos;
    VecXYZ rot;
    u8 _pad1C[0xA];
    u8 visible;
    u8 _pad27;
} Rep3310Entry2D94;

extern VecXYZ lbl_3_data_21A48;

// .text:0x00117AE4 size:0x94 mapped:0x80756B78
void fn_3_117AE4(void) {
    Rep3310Entry2D94* entry = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[0xE7];

    entry->visible = 1;
    entry->pos.x = lbl_3_data_21A48.x;
    entry->pos.z = lbl_3_data_21A48.z;
    entry->pos.y = 0.0f;
    entry->rot.x = 0.0f;
    entry->rot.z = 0.0f;
    entry->rot.y = shortAngleToRad(0x1000 - g_Minigame._1D64);
    fn_8001D0D0(0xE7, 3.0f);
}

// .text:0x00117B78 size:0x450 mapped:0x80756C0C
void fn_3_117B78(void) {
    return;
}

// .text:0x00117FC8 size:0xDC mapped:0x8075705C
void fn_3_117FC8(void) {
    Rep3310Entry2D94Ext* entry = (Rep3310Entry2D94Ext*)g_hugeAnimStruct.entries_2D94;

    entry->field_0x2466 = 0;
    ((Rep3310Entry2D94Ext*)g_hugeAnimStruct.entries_2D94)->field_0xFEE = 0;
    if (g_Minigame._72A != 0) {
        entry->field_0x2466 = 1;
        entry->field_0x2444 = g_Minigame._6E8;
        entry->field_0x2448 = -g_Minigame._6EC;
        entry->field_0x244C = g_Minigame._6F0;
        fn_8001D0D0(0xE8, 3.0f);
        if (g_Minigame._724 == 0) {
            entry->field_0x2454 = RandomF32_Game_Range(-3.1415927f, 3.1415927f);
        } else {
            entry->field_0x2454 = fn_3_9FEA8(0.1f + entry->field_0x2454);
        }
        entry->field_0x2440 = fn_3_117B78;
    }
}

// .text:0x001180A4 size:0xC0 mapped:0x80757138
void fn_3_1180A4(void) {
    Rep3310Entry2D94* entries = (Rep3310Entry2D94*)g_hugeAnimStruct.entries_2D94;

    entries[0x64].visible = 0;
    entries[0xE6].visible = 0;
    if (g_Minigame._B6C._40[0] == 1) {
        entries[0xE6].visible = 1;
        entries[0xE6].pos.x = g_Minigame._B6C._0.x;
        entries[0xE6].pos.y = -g_Minigame._B6C._0.y;
        entries[0xE6].pos.z = g_Minigame._B6C._0.z;
        entries[0xE6].rot.x = 0.0f;
        entries[0xE6].rot.y = 0.0f;
        entries[0xE6].rot.z = 0.0f;
        entries[0x64].visible = 1;
        entries[0x64].func = NULL;
        entries[0x64].pos.x = g_Minigame._B6C._0.x;
        entries[0x64].pos.y = -0.05f;
        entries[0x64].pos.z = g_Minigame._B6C._0.z;
        fn_8001D0D0(0x64, 10.0f);
    }
}

// .text:0x00118164 size:0x1F4 mapped:0x807571F8
void fn_3_118164(void) {
    Rep3310Entry2D94* coin;
    Rep3310Entry2D94* shadow;
    s32 i;
    s32 coinId;
    for (i = 0; i < 100; i++) {
        coinId = i + 130;
        coin = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[coinId];
        coin->visible = 0;
        shadow = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[i];
        shadow->visible = 0;
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 || g_Minigame.wallBall_coinsVisibleInd[i] == 3) {
            coin->visible = 1;
            coin->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            coin->pos.y = -g_Minigame.wallBall_coinCoordinates[i].y;
            coin->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            coin->rot.x = 0.0f;
            coin->rot.z = 0.0f;
            fn_8001D0D0(coinId, 2.0f);
            if (g_Minigame.wallBall_coinsVisibleFrameCounter[i] <= 1) {
                coin->rot.y = RandomF32_Game_Range(-3.1415927f, 3.1415927f);
            } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 1) {
                coin->rot.y = fn_3_9FEA8(0.05f + coin->rot.y);
            } else {
                coin->rot.y = fn_3_9FEA8(10.0f + coin->rot.y);
            }
            shadow->visible = 1;
            shadow->func = NULL;
            shadow->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            shadow->pos.y = -0.05f;
            shadow->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            fn_8001D0D0(i, 5.0f);
            if (g_Minigame.wallBall_coinsVisibleFrameCounter[i] > lbl_3_data_21A04.coinLifetime - 180 &&
                g_Minigame.wallBall_coinsVisibleInd[i] == 1 && (g_d_GameSettings.FrameCountWhileNotAtMainMenu & 1)) {
                coin->visible = 0;
                shadow->visible = 0;
            }
            if (g_Minigame.wallBall_coinsVisibleInd[i] == 3 && (g_d_GameSettings.FrameCountWhileNotAtMainMenu & 1)) {
                coin->visible = 0;
                shadow->visible = 0;
            }
        }
    }
}

// .text:0x00118358 size:0xA4 mapped:0x807573EC
void fn_3_118358(s32 index, Vec* out) {
    s32 i = index + 0x82;
    AnimObjMtxHolder* holder = ((ActRelatedEntry*)g_hugeAnimStruct.entries_68)[i].sub.obj->unk18->field_0x44;

    if (index < 0 || index > 2) {
        return;
    }
    if (out != NULL) {
        memset(out, 0, sizeof(Vec));
        PSMTXMultVec(holder->mtxEC, out, out);
        out->y *= -1.0f;
    }
}

typedef struct {
    VecXYZ pos;
    u8 _pad0C[0x24];
} Rep3310Data21BC4;

extern VecXYZ lbl_3_data_21B94[4];
extern Rep3310Data21BC4 lbl_3_data_21BC4[];
extern f32 lbl_3_data_226C4[4];
extern f32 lbl_3_data_226DC;
extern f32 lbl_3_data_226D4[2];
void fn_8001D110(s32 index, f32 a, f32 b, f32 c);

// .text:0x001183FC size:0x10C mapped:0x80757490
void fn_3_1183FC(void) {
    Rep3310Entry2D94* entry;
    s32 i;

    for (i = 0; i < 4; i++) {
        entry = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[i + 0xF0];
        entry->pos.x = lbl_3_data_21B94[i].x;
        entry->pos.y = -lbl_3_data_21B94[i].y;
        entry->pos.z = lbl_3_data_21B94[i].z;
        entry->pos.y = 0.0f;
        entry->pos.z -= lbl_3_data_226DC;
        entry->visible = 1;
    }
}

// .text:0x00118508 size:0x10C mapped:0x8075759C
void fn_3_118508(void) {
    DrawingSceneStruct* scene = lbl_803CC1B8;
    s32 i;

    if (g_GameLogic.gameStatus == 0xF) {
        fn_80034CEC((u32)scene);
        fn_800B0A14_removeQueue();
        return;
    }
    for (i = 0; i < 40; i++) {
        if (g_Minigame.objects[i].active == 0) {
            lbl_80371C30[scene->unkIndex + i].obj->flags &= ~2;
        } else {
            lbl_80371C30[scene->unkIndex + i].obj->flags |= 2;
            lbl_80371C30[scene->unkIndex + i].obj->pos.x = g_Minigame.objects[i].pos.x;
            lbl_80371C30[scene->unkIndex + i].obj->pos.y = -g_Minigame.objects[i].pos.y;
            lbl_80371C30[scene->unkIndex + i].obj->pos.z = g_Minigame.objects[i].pos.z;
        }
    }
}

// .text:0x00118614 size:0x138 mapped:0x807576A8
void fn_3_118614(void) {
    DrawingSceneStruct* scene;
    s32 i;

    fn_80034E20(scene = lbl_803CC1B8, &lbl_3_data_69D0);
    for (i = 0; i < 40; i++) {
        lbl_80371C30[scene->unkIndex + i].obj->field_0x5C = 0x20000;
    }
    lbl_803CC1B8->aFunctionPointer = fn_3_118508;
}

// .text:0x0011874C size:0xD0 mapped:0x807577E0
void fn_3_11874C(void) {
    Rep3310Entry2D94* entry;
    VecXYZ* objPos;
    s32 i;

    if (g_GameLogic.secondaryGameMode == 8) {
        return;
    }
    for (i = 0; i < 40; i++) {
        entry = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[i];
        objPos = &g_Minigame.objects[i].pos;
        entry->visible = 0;
        entry->func = NULL;
        if (g_Minigame.objects[i].active != 0) {
            entry->visible = 1;
            entry->pos.x = objPos->x;
            entry->pos.z = objPos->z;
            entry->pos.y = -0.01f;
            fn_8001D110(i, lbl_3_data_226D4[1], 1.0f, lbl_3_data_226D4[1]);
        }
    }
}

// .text:0x0011881C size:0x60 mapped:0x807578B0
void fn_3_11881C(s32 arg0) {
    int val;
    HugeAnimEntry68* entries;
    if (arg0 - 0xe9 < 4) {
        val = lbl_3_data_226BC[arg0 - 0xe9];
    } else {
        val = lbl_3_data_226BC[4];
    }
    entries = g_hugeAnimStruct.entries_68;
    entries[arg0].unk34->unk18->field_0->field_14->ptr08->ptr0C->field_0x20 = val;
}


// .text:0x0011887C size:0x100 mapped:0x80757910
void fn_3_11887C(void) {
    Rep3310Entry2D94* entry;
    s32 i;

    for (i = 0; i < 7; i++) {
        entry = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[i + 0xE9];
        entry->visible = 1;
        if (i < 4) {
            entry->pos.x = lbl_3_data_21B94[i].x;
            entry->pos.y = -lbl_3_data_21B94[i].y;
            entry->pos.z = lbl_3_data_21B94[i].z;
            entry->pos.y = 0.0f;
            fn_8001D110(i + 0xE9, lbl_3_data_226C4[2], lbl_3_data_226C4[3], lbl_3_data_226C4[2]);
            entry->func = fn_3_11881C;
        } else {
            entry->pos.x = lbl_3_data_21BC4[i - 4].pos.x;
            entry->pos.y = -lbl_3_data_21BC4[i - 4].pos.y;
            entry->pos.z = lbl_3_data_21BC4[i - 4].pos.z;
            fn_8001D110(i + 0xE9, lbl_3_data_226C4[0], lbl_3_data_226C4[1], lbl_3_data_226C4[0]);
            entry->func = fn_3_11881C;
        }
    }
}

// .text:0x0011897C size:0x4C mapped:0x80757A10

void fn_3_11897C(s32 index) {
    g_hugeAnimStruct.entries_68[index].unk34->ptr14->ptr08->ptr0C->field_0x20 =
        (s16)lbl_3_data_22670[((u8*)&g_Minigame)[index * 0x38 - 0x1C44]];
}

// .text:0x001189C8 size:0x150 mapped:0x80757A5C
void fn_3_1189C8(s32 idx, s32 type, s32 base, s32 count, u8 flag) {
    MinigameProgressItem* item = &g_Minigame.progressItems[idx];
    Rep3310AnimCtrl* ctrl = (Rep3310AnimCtrl*)&g_hugeAnimStruct.entries_68[idx + 0x82].unk34;
    f32 rate = 0.0f;
    s32 v;

    if (count != 0) {
        rate = 1.0f / count;
    }
    v = lbl_3_common_bss_32724.unk78;
    ctrl->unk4 = v;
    ctrl->unkE = type;
    ctrl->unk5C = 0.0f;
    ctrl->unk58 = 1;
    ctrl->unk59 = v != 0;
    ctrl->unk5A = v != 0;
    ctrl->unk60 = rate;
    ctrl->unk54 = lbl_3_data_22694[type];
    ctrl->unk5A = 1;
    ctrl->unk5C = base + lbl_3_data_226AC[type];
    ctrl->unk59 = 1;
    if (flag) {
        ctrl->unk5B = 3;
    } else {
        ctrl->unk5B = 2;
    }
    item->field_0x33 = type;
    item->field_0x28 = base;
}

// .text:0x00118B18 size:0x7A0 mapped:0x80757BAC
void fn_3_118B18(s32 index) {
    return;
}

typedef struct ProgressScaleTiming {
    u8 _pad0[0xC];
    s16 transitionFrames;
} ProgressScaleTiming;

extern ProgressScaleTiming lbl_3_data_21E68;
extern f32 lbl_3_data_22678[4];
extern f32 lbl_3_data_22688[3];

// .text:0x001192B8 size:0x1B0 mapped:0x8075834C
void fn_3_1192B8(void) {
    Rep3310Entry2D94* actor;
    s32 i;
    for (i = 0; i < 3; i++) {
        MinigameProgressItem* item = &g_Minigame.progressItems[i];
        actor = (Rep3310Entry2D94*)&g_hugeAnimStruct.entries_2D94[i + 130];
        actor->visible = 0;
        if (item->field_0x2A != 0) {
            actor->visible = 1;
            actor->pos.x = item->pos.x;
            actor->pos.y = -item->pos.y;
            actor->pos.z = item->pos.z;
            if (item->field_0x2A != 3) {
                fn_8001D0D0(i + 130, lbl_3_data_22678[item->field_0x2B]);
            } else {
                f32 fraction = (f32)item->field_0x1A / lbl_3_data_21E68.transitionFrames;
                f32* scales = &lbl_3_data_22678[item->field_0x2B];
                fn_8001D0D0(i + 130, (1.0f - fraction) * scales[0] + scales[2] * fraction);
            }
            if (item->field_0x2B == 0) {
                actor->rot.y = item->rotationY;
                actor->rot.x = 0.0f;
                actor->rot.z = 0.0f;
            } else {
                actor->rot.y = lbl_3_data_22688[i];
            }
            if (item->field_0x2A == 4 && item->field_0x1C <= 0 && (item->field_0x1A & 1)) {
                actor->visible = 0;
            }
            actor->func = fn_3_11897C;
            fn_3_118B18(i);
        }
    }
}

// .text:0x00119468 size:0x44 mapped:0x807584FC

void fn_3_119468(s32 index) {
    if (g_hugeAnimStruct.entries_68[index].unk34->animFlags & 0x9) {
        fn_3_14225C();
    }
}

// .text:0x001194AC size:0x50 mapped:0x80758540
void fn_3_1194AC(s32 index) {
    HugeAnimEntry68* entries = g_hugeAnimStruct.entries_68;
    entries[index].unk34->unk18->field_0->field_14->ptr08->ptr0C->field_0x20 =
        (s16)lbl_3_data_2265C[((u8*)&g_Minigame)[index + 0x1AFF]];
}

// .text:0x001194FC size:0x358 mapped:0x80758590
void fn_3_1194FC(void) {
    return;
}

// .text:0x00119854 size:0x24 mapped:0x807588E8
// Register Mismatch

f32 fn_3_119854(u32 index) {
    u32 var_r3;

    var_r3 = index;
    if ((u8) var_r3 > 2U) {
        var_r3 = 2;
    }
    return lbl_3_data_22650[(u8)var_r3];
}
// .text:0x00119878 size:0xBC mapped:0x8075890C
void fn_3_119878(void) {
    MiniGameStruct* minigame = &g_Minigame;
    HugeAnimEntry2D94* obj = &g_hugeAnimStruct.entries_2D94[166];

    obj->unk_26 = 0;
    obj->callback = NULL;
    if (minigame->_CCE[0] != 0 &&
        (minigame->_CCC > 60 || minigame->_CCC % 2 != 0 || minigame->_1B19 == 2 || minigame->_1B19 == 3)) {
        obj->unk_26 = 1;
        obj->callback = fn_3_11741C;
        obj->pos.x = minigame->_CB0;
        obj->pos.y = -minigame->_CB4;
        obj->pos.z = minigame->_CB8;
        fn_8001D0D0(0xA6, 3.5f);
    }
}

// .text:0x00119934 size:0x300 mapped:0x807589C8
void fn_3_119934(void) {
    return;
}

// .text:0x00119C34 size:0x74 mapped:0x80758CC8
// Initialises hugeAnim entries 31/32 from the current bss value.
void fn_3_119C34(void) {
    HugeAnimEntry68* entries = g_hugeAnimStruct.entries_68;
    s32 unk74 = lbl_3_common_bss_32724.unk74;
    f32 zero;
    u32 isNonZero;

    entries[31].unk38 = unk74;
    entries[31].unk42 = 1;
    zero = 0.0f;
    isNonZero = (u32)(-unk74 | unk74) >> 31;
    entries[32].unk0 = zero;
    entries[31].unk8C = 1;
    entries[31].unk8D = isNonZero;
    entries[31].unk8E = isNonZero;
    entries[32].unk4 = zero;
    entries[31].unk88 = 1.0f;
    entries[31].unk8E = 1;
    entries[32].unk0 = zero;
    entries[31].unk8D = 1;
    entries[31].unk8F = 2;
}

// .text:0x00119CA8 size:0x74 mapped:0x80758D3C
void fn_3_119CA8(s32 index) {
    s32 unk74;
    ActRelatedSub* sub;

    sub = &((ActRelatedEntry*)g_hugeAnimStruct.entries_68)[index].sub;
    unk74 = lbl_3_common_bss_32724.unk74;
    sub->unk38_s32 = unk74;
    sub->unk42 = 0;
    (sub + 1)->prevFloat = 0.0f;
    sub->unk8C = 1;
    sub->flag59 = (unk74 != 0);
    sub->flag5a = (unk74 != 0);
    (sub + 1)->unk38_f32 = 0.0f;
    sub->float54 = 1.0f;
    sub->flag5a = 1;
    (sub + 1)->prevFloat = 0.0f;
    sub->flag59 = 1;
    sub->flag5b = 2;
}

// .text:0x00119D28 size:0xC mapped:0x80758DBC
f32 fn_3_119D28(void) {
    return lbl_3_data_2262C;
}

// .text:0x00119D34 size:0xFC mapped:0x80758DC8
static inline void rep3310_resetEntry(HugeAnimEntry68* entry, s32 val, s16 arg) {
    entry->unk38 = val;
    entry->unk42 = arg;
    entry[1].unk0 = 0.0f;
    entry->unk8C = 1;
    entry->unk8D = (val != 0);
    entry->unk8E = (val != 0);
    entry[1].unk4 = 0.0f;
}

void fn_3_119D34(void) {
    HugeAnimEntry2D94* obj = &g_hugeAnimStruct.entries_2D94[31];
    HugeAnimEntry68* entry;

    obj->unk_26 = 1;
    fn_3_11A92C(obj, 0x1F);
    if (lbl_80366158._28 == 0 && g_GameLogic.gameStatus == 1 &&
        g_Pitcher.pitchTotalTimeCounter == lbl_3_data_217A4[7]) {
        entry = &g_hugeAnimStruct.entries_68[31];
        rep3310_resetEntry(entry, lbl_3_common_bss_32724.unk74, 1);
        entry->unk88 = 1.0f;
        entry->unk8E = 1;
        entry[1].unk0 = 0.0f;
        entry->unk8D = 1;
        entry->unk8F = 2;
        fn_3_90064(0x2E6);
    }
}

// .text:0x00119E30 size:0xB0 mapped:0x80758EC4
void fn_3_119E30(void) {
    return;
}

// .text:0x00119EE0 size:0x8C mapped:0x80758F74
void fn_3_119EE0(void) {
    return;
}

// .text:0x00119F6C size:0x2A0 mapped:0x80759000
void fn_3_119F6C(void) {
    return;
}

// .text:0x0011A20C size:0x4 mapped:0x807592A0
void fn_3_11A20C(void) {
    return;
}

// .text:0x0011A210 size:0x140 mapped:0x807592A4
void fn_3_11A210(void) {
    HugeAnimEntry2D94* coin;
    HugeAnimEntry2D94* shadow;
    s32 i;
    for (i = 0; i < 100; i++) {
        coin = &g_hugeAnimStruct.entries_2D94[i + 130];
        coin->unk_26 = 0;
        coin->stadiumFileHeaderPointer = NULL;
        shadow = &g_hugeAnimStruct.entries_2D94[i];
        shadow->unk_26 = 0;
        shadow->stadiumFileHeaderPointer = NULL;
        if (g_Minigame.wallBall_coinsVisibleInd[i] != 0) {
            coin->unk_26 = 1;
            coin->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            coin->pos.y = -g_Minigame.wallBall_coinCoordinates[i].y;
            coin->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            fn_8001D0D0(i + 130, 1.75f);
            if (g_Minigame.wallBall_coinsVisibleFrameCounter[i] <= 1) {
                coin->vel.y = RandomF32_Game_Range(-3.1415927f, 3.1415927f);
            } else {
                coin->vel.y = fn_3_9FEA8(0.05f + coin->vel.y);
            }
            shadow->unk_26 = 1;
            shadow->pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
            shadow->pos.y = -0.05f;
            shadow->pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
            fn_8001D0D0(i, 4.325f);
        }
    }
}

// .text:0x0011A350 size:0x3C mapped:0x807593E4




u32 fn_3_11A350(s32 index) {
    // Cast the existing pointer to our 0x90-stride struct
    HugeAnimEntry68* entries = (HugeAnimEntry68*)g_hugeAnimStruct.entries_68;
    
    // This perfectly aligns the registers:
    // r4 is used for &g_hugeAnimStruct (arg 2) and as the base pointer load.
    // r3 calculates the array offset, loads unk34 (arg 1), and is passed directly.
    return (u32)fn_800B4A94(entries[index].unk34, &g_hugeAnimStruct);
}

// .text:0x0011A38C size:0x7C mapped:0x80759420
void fn_3_11A38C(s32 index, s16 arg1) {
    s32 unk70;
    ActRelatedSub* sub;

    sub = &((ActRelatedEntry*)g_hugeAnimStruct.entries_68)[index].sub;
    unk70 = lbl_3_common_bss_32724.unk70;
    sub->unk38_s32 = unk70;
    sub->unk42 = arg1;
    (sub + 1)->prevFloat = 0.0f;
    sub->unk8C = 1;
    sub->flag59 = (unk70 != 0);
    sub->flag5a = (unk70 != 0);
    (sub + 1)->unk38_f32 = 0.0f;
    sub->float54 = 1.0f;
    sub->flag5a = 1;
    (sub + 1)->prevFloat = 0.0f;
    sub->flag59 = 1;
    sub->flag5b = 2;
}

// .text:0x0011A408 size:0x524 mapped:0x8075949C
void fn_3_11A408(void) {
    return;
}

extern Vec lbl_3_data_22620;
extern Vec lbl_3_data_21380;
extern f32 lbl_3_bss_B6BC;
void fn_80062C24(Vec* pos);
void fn_3_14B9A0(s32 arg0, Vec* arg1);
void fn_3_14A90C(Vec* pos);

// .text:0x0011A92C size:0x200 mapped:0x807599C0
void fn_3_11A92C(HugeAnimEntry2D94* entry, s32 idx) {
    Vec v;

    entry->pos.x = lbl_3_data_22620.x;
    entry->pos.y = lbl_3_data_22620.y;
    entry->pos.z = lbl_3_data_22620.z;
    entry->vel.x = 0.0f;
    entry->vel.y = 0.0f;
    entry->vel.z = 0.0f;
    fn_8001D0D0(idx, lbl_3_data_2262C);
    if (g_Minigame.pauseInd != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == 2) {
        return;
    }
    if (g_Minigame.GameMode_MiniGame == 1) {
        if (g_Pitcher.pitcherActionState < 3) {
            return;
        }
        if (g_Pitcher.currentStateFrameCounter == 1 && g_Pitcher.pitcherActionState == 3) {
            lbl_3_bss_B6BC = 3.0f;
            v.x = lbl_3_data_21380.x;
            v.y = -lbl_3_data_21380.y;
            v.z = lbl_3_data_21380.z - 0.5f;
            fn_80062C24(&v);
            fn_3_90064(0x2D6);
        }
        entry->pos.z += lbl_3_bss_B6BC;
        lbl_3_bss_B6BC -= 0.2 * (entry->pos.z - lbl_3_data_22620.z);
    } else if (g_Minigame.GameMode_MiniGame == 3) {
        if (g_Pitcher.currentStateFrameCounter != 1) {
            return;
        }
        if (g_Pitcher.pitcherActionState == 1) {
            fn_3_14B9A0(lbl_3_data_217A4[6] + lbl_3_data_217A4[7], &lbl_3_data_22620);
            fn_3_90064(0x30E);
        } else if (g_Pitcher.pitcherActionState == 3) {
            v.x = lbl_3_data_21380.x;
            v.y = 0.4f + lbl_3_data_21380.y;
            v.z = lbl_3_data_21380.z - 0.5f;
            fn_3_14A90C(&v);
        }
    }
}

// .text:0x0011AB2C size:0x140 mapped:0x80759BC0
void fn_3_11AB2C(void) {
    s32 idx;
    HugeAnimEntry2D94* entry;
    CommonBss32724Timer* timer;

    idx = 2;
    if (g_d_GameSettings.GameModeSelected == 2) {
        idx = 0;
    }
    entry = &g_hugeAnimStruct.entries_2D94[idx];
    if (entry != NULL) {
        entry->unk_26 = 1;
        fn_3_11A92C(entry, idx);
        if (g_Pitcher.pitcherActionState >= 2 && lbl_80366158._28 == 0) {
            timer = &lbl_3_common_bss_32724.timer10;
            if (timer != NULL) {
                lbl_3_common_bss_32724.timer10.flag80 = 1;
            }
            fn_80024DB0(timer);
            fn_80024FA4(&g_hugeAnimStruct.entries_68[idx].unk34, lbl_3_common_bss_32724.unk30, timer, -1);
        } else if (g_Pitcher.pitcherActionState < 2 && lbl_3_common_bss_32724.timer10.unkE == 0) {
            lbl_3_common_bss_32724.timer10.unkC = 0;
            lbl_3_common_bss_32724.timer10.unk0 = lbl_3_common_bss_32724.timer10.unkC;
            lbl_3_common_bss_32724.timer10.unkE = 1;
        }
    }
}

// .text:0x0011AC6C size:0xAF0 mapped:0x80759D00
void fn_3_11AC6C(void) {
    return;
}

void fn_800BDC88(HugeAnimEntry68* entries, u16 a, u16 b, s32 c, s32 d, s32 e);
extern HugeAnimEntry68* ActorObjectInitTable(u16 count);
extern void fn_80025C58(u8* data, HugeAnimSubObj34* actor);

extern f32 lbl_3_rodata_33AC;

static inline void initMinigameActors(s32 resource, s32 start, s32 count, s32 mode, s32 flags) {
    s32 index;
    for (index = start; index < start + count; index++) {
        fn_800BDC88(g_hugeAnimStruct.entries_68, index, index, g_hugeAnimStruct.slots_2DA0[resource].unk0, mode, flags);
        fn_800BD548(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[index].sub34, 4,
                    g_hugeAnimStruct.menuLights[0], g_hugeAnimStruct.menuLights[1],
                    g_hugeAnimStruct.menuLights[2], g_hugeAnimStruct.menuLights[3]);
        CTRLSetTranslation(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[index].ctrl, lbl_3_rodata_33AC, lbl_3_rodata_33AC, lbl_3_rodata_33AC);
        CTRLSetRotation(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[index].ctrl, lbl_3_rodata_33AC, lbl_3_rodata_33AC, lbl_3_rodata_33AC);
    }
}

static inline void allocateMinigameActors(u16 count) {
    g_hugeAnimStruct.field268_0x3078 = count;
    g_hugeAnimStruct.entries_2D94 = _OSAllocFromHeap(0x20, g_hugeAnimStruct.field268_0x3078 * sizeof(HugeAnimEntry2D94));
    g_hugeAnimStruct.entries_68 = ActorObjectInitTable(g_hugeAnimStruct.field268_0x3078);
}

// .text:0x0011B75C size:0x448 mapped:0x8075A7F0
void fn_3_11B75C(void) {
    allocateMinigameActors(244);
    initMinigameActors(0, 0, 130, 0, 0);
    initMinigameActors(17, 130, 3, lbl_3_common_bss_32724.unk78, lbl_3_common_bss_32724.unk60);
    initMinigameActors(18, 133, 50, 0, 0);
    initMinigameActors(13, 183, 50, 0, 0);
    initMinigameActors(19, 233, 7, 0, 0);
    initMinigameActors(20, 240, 4, 0, 0);
}

// .text:0x0011BBA4 size:0x488 mapped:0x8075AC38
void fn_3_11BBA4(void) {
    allocateMinigameActors(238);
    initMinigameActors(0, 0, 130, 0, 0);
    initMinigameActors(21, 130, 100, 0, 0);
    initMinigameActors(22, 230, 1, 0, 0);
    initMinigameActors(23, 231, 1, 0, 0);
    initMinigameActors(24, 232, 1, 0, 0);
    initMinigameActors(25, 233, 4, 0, 0);
    initMinigameActors(26, 237, 1, 0, 0);
}

// .text:0x0011C02C size:0x2A0 mapped:0x8075B0C0
void fn_3_11C02C(void) {
    allocateMinigameActors(167);
    initMinigameActors(0, 0, 130, 0, 0);
    initMinigameActors(11, 130, 35, 0, 0);
    initMinigameActors(12, 165, 1, 0, 0);
    initMinigameActors(26, 166, 1, 0, 0);
}

// .text:0x0011C2CC size:0x32C mapped:0x8075B360
void fn_3_11C2CC(void) {
    return;
}

// .text:0x0011C5F8 size:0x708 mapped:0x8075B68C
void fn_3_11C5F8(void) {
    return;
}

// .text:0x0011CD00 size:0x204 mapped:0x8075BD94
void fn_3_11CD00(void) {
    allocateMinigameActors(3);
    initMinigameActors(13, 0, 1, 0, 0);
    initMinigameActors(14, 1, 1, 0, 0);
    initMinigameActors(15, 2, 1, 0, 0);
    lbl_3_common_bss_32724.timer10.unk4 = lbl_3_rodata_33E4;
    fn_80025C58(lbl_3_common_bss_32724.animationData, &((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[2].sub34);
}

// .text:0x0011CF04 size:0x80 mapped:0x8075BF98
void fn_3_11CF04(void) {
    if (g_d_GameSettings.GameModeSelected != 6) {
        g_hugeAnimStruct.field268_0x3078 = 0;
    }
    
    g_hugeAnimStruct.renderStadiumFlag = 0;
    
    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();
    
    fn_80035B50(0xD);
    fn_3_B95EC();
    fn_3_5E60();
    fn_80018B38();
    fn_3_909B0();
    fn_3_9081C();
    fn_80035B50(0x11);
}

void fn_80011B64(s32 idx);
void fn_800B4CDC(AnimLevel1* model);
void fn_800B4278(AnimLevel1* model);

static inline void fn_3_11CF04_inline(void) {
    if (g_d_GameSettings.GameModeSelected != 6) {
        g_hugeAnimStruct.field268_0x3078 = 0;
    }

    g_hugeAnimStruct.renderStadiumFlag = 0;

    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();

    fn_80035B50(0xD);
    fn_3_B95EC();
    fn_3_5E60();
    fn_80018B38();
    fn_3_909B0();
    fn_3_9081C();
    fn_80035B50(0x11);
}

// .text:0x0011CF84 size:0x22C mapped:0x8075C018
void fn_3_11CF84(void) {
    s32 i;

    if ((g_Minigame._1A3C == 0 || g_Minigame.field_1E26[4] >= 6) && g_Minigame._1A38 == 0) {
        for (i = 0; i < 4; i++) {
            fn_80011B64(i);
        }
    }
    for (i = g_hugeAnimStruct.field268_0x3078 - 1; i >= 0; i--) {
        g_hugeAnimStruct.entries_68[i + 1].unk10 = 0;
    }
    for (i = g_hugeAnimStruct.field268_0x3078 - 1; i >= 0; i--) {
        fn_800B4CDC(g_hugeAnimStruct.entries_68[i].unk34);
    }
    if (g_d_GameSettings.GameModeSelected == 7) {
        for (i = g_hugeAnimStruct.field268_0x3078 - 1; i >= 0; i--) {
            fn_800B4278(g_hugeAnimStruct.entries_68[i].unk34);
        }
        fn_800ACFB0(g_hugeAnimStruct.entries_68);
        fn_800ACFB0(g_hugeAnimStruct.entries_2D94);
    }
    fn_800B993C();
    fn_3_90CB0();
    if (g_Minigame._1A38 == 0 || g_Minigame._1A3C != 0) {
        fn_3_11CF04_inline();
    }
}

// .text:0x0011D1B0 size:0x118 mapped:0x8075C244
void fn_3_11D1B0(void) {
    s32 i;

    switch (g_Minigame.GameMode_MiniGame) {
    case 1:
        fn_3_11CD00();
        break;
    case 2:
        fn_3_11C5F8();
        break;
    case 3:
        fn_3_11C2CC();
        break;
    case 4:
        fn_3_11C02C();
        break;
    case 6:
        fn_3_11BBA4();
        break;
    case 5:
        fn_3_11B75C();
        break;
    }
    for (i = 0; i < g_hugeAnimStruct.field268_0x3078; i++) {
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].pos.x = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].pos.y = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].pos.z = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].rot.x = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].rot.y = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].rot.z = 0.0f;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].visible = 0;
        ((StadiumObjEntry*)g_hugeAnimStruct.entries_2D94)[i].func = NULL;
    }
}

// .text:0x0011D2C8 size:0xE4 mapped:0x8075C35C
void fn_3_11D2C8(s32 slot, s32 start, s32 count, s32 arg3, s32 arg4) {
    s32 i;

    for (i = start; i < start + count; i++) {
        fn_800BDC88(g_hugeAnimStruct.entries_68, i, i, g_hugeAnimStruct.slots_2DA0[slot].unk0, arg3, arg4);
        fn_800BD548(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[i].sub34, 4, g_hugeAnimStruct.field30_0xac,
                    g_hugeAnimStruct.field31_0xb0, g_hugeAnimStruct.field32_0xb4, g_hugeAnimStruct.field33_0xb8);
        CTRLSetTranslation(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[i].ctrl, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&((HugeAnimCtrlEntry*)g_hugeAnimStruct.entries_68)[i].ctrl, 0.0f, 0.0f, 0.0f);
    }
}
