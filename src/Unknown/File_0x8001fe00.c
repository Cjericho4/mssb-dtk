#include "Unknown/File_0x800204cc.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x80034e20.h"
#include "text/text.h"
#include "Dolphin/mtx.h"

// 0x8001FE00-0x80020048: one translation unit by its own literal pool
// (docs/splits.md, 2026-12-04 round 3).

extern SceneChangeState lbl_8037169C;
extern f32 lbl_803CBBDC;
extern f32 lbl_803CBBE0;

// Declared here rather than through Unknown/sprt.h, whose prototype has a
// third parameter: the body (sprt.c) never reads it, and the calls in
// File_0x8000ba3c and File_0x80039aa8 leave r5 unset.
extern void DrawSprite_TexObj(void* vtx, void* texObj);
extern void setTextRenderingMode(s32 mode);

#define ITEM_TEXT(item) (*(u16*)((u8*)(item) + 0x1C))
#define REC(item, n) ((UIRecord*)graphicsRelatedArray[((MenuScene*)(item))->firstHandle + (n)].object)

void fn_8001FE00(DrawingSceneStruct* item) {
    Quaternion c[4];
    Mtx trans;
    Mtx m;
    SpriteVertex vtx[4];
    f32 k;

    if (lbl_8037169C.textureStage < 2) {
        return;
    }

    if (lbl_8037169C.currentScene == 13) {
        lbl_8037169C.textureAlpha = lbl_8037169C.fade;
    } else {
        s32 a = lbl_8037169C.textureAlpha + 16;
        if (a > 0xFF) {
            a = 0xFF;
        }
        lbl_8037169C.textureAlpha = a;
    }

    REC(item, 4)->rgba = (REC(item, 4)->rgba & ~0xFF) | lbl_8037169C.textureAlpha;
    text_setPtrToWhereCharsAreStored(ITEM_TEXT(item), 0, lbl_8037169C.textureFile + 0x92);
    setTextRenderingMode(1);

    PSMTXTrans(trans, -320.0f, -224.0f, 0.0f);

    c[0].x = 0.0f;
    c[0].y = 0.0f;
    c[1].x = c[0].x + 640.0f;
    c[1].y = c[0].y;
    c[2].x = c[0].x;
    c[2].y = c[0].y + 256.0f;
    c[3].x = c[1].x;
    c[3].y = c[2].y;
    c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;

    k = lbl_803CBBE0 / lbl_803CBBDC;
    PSMTXScale(m, k, k, 1.0f);
    PSMTXConcat(m, trans, m);

    PSMTXMultVec(m, (Vec*)&c[0], (Vec*)&c[0]);
    PSMTXMultVec(m, (Vec*)&c[1], (Vec*)&c[1]);
    PSMTXMultVec(m, (Vec*)&c[2], (Vec*)&c[2]);
    PSMTXMultVec(m, (Vec*)&c[3], (Vec*)&c[3]);

    vtx[0].pos.x = c[0].x;
    vtx[0].pos.y = c[0].y;
    vtx[1].pos.x = c[2].x;
    vtx[1].pos.y = c[2].y;
    vtx[2].pos.x = c[3].x;
    vtx[2].pos.y = c[3].y;
    vtx[3].pos.x = c[1].x;
    vtx[3].pos.y = c[1].y;
    vtx[0].pos.z = vtx[1].pos.z = vtx[2].pos.z = vtx[3].pos.z = -lbl_803CBBE0;
    vtx[0].color = vtx[1].color = vtx[2].color = vtx[3].color = 0xFFFFFF00 + lbl_8037169C.textureAlpha;

    vtx[0].s = vtx[1].s = 0;
    vtx[2].s = vtx[3].s = 0x400;
    vtx[0].t = vtx[3].t = 0;
    vtx[1].t = vtx[2].t = 0x400;
    DrawSprite_TexObj(vtx, lbl_8037169C.textureEnd);
}
