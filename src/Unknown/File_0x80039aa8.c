#include "Unknown/File_0x80039aa8.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/graphic.h"
#include "Unknown/sprt.h"
#include "Dolphin/GX/GXFrameBuffer.h"
#include "Dolphin/GX/GXMisc.h"
#include "Dolphin/OS/OSThread.h"
#include "text/text.h"
#include <string.h>

// 0x80039AA8-0x8003A37C: one translation unit (docs/splits.md, 2026-11-21):
// the UI screen-capture texture (a 640x480 copy of the frame buffer) and the
// full-screen blur/echo overlay drawn from it.

typedef struct UITextureObj {
    /* 0x00 */ void* data;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 format;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1C;
} UITextureObj; // size 0x20

/* State of the overlay drawn by fn_80039AC0 (lbl_803C5090). */
typedef struct UIBlurState {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 f4;
    /* 0x08 */ f32 jitterX;
    /* 0x0C */ f32 jitterY;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
    /* 0x14 */ u16 textureHeight;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 alpha;
    /* 0x18 */ u8 textMode;
    /* 0x19 */ u8 repeat;
    /* 0x1A */ u8 red;
    /* 0x1B */ u8 green;
    /* 0x1C */ u8 blue;
    /* 0x1D */ u8 flags;
    /* 0x1E */ u8 _1E[2];
} UIBlurState; // size 0x20

#define UI_BLUR_CAPTURE_ONCE 0x01
#define UI_BLUR_HALF_RES 0x02
#define UI_BLUR_JITTER 0x04
#define UI_BLUR_TINT 0x08
#define UI_BLUR_CAPTURE_EVERY_FRAME 0x10

typedef struct CaptureNode {
    /* 0x00 */ DrawCallbackNode node;
    /* 0x08 */ UIBlurState state;
} CaptureNode; // size 0x28

#define DrawSprite_TexObj2 ((void (*)(void*, void*))DrawSprite_TexObj)

extern int rand(void);
extern OSThread* GXGetCurrentGXThread(void);
extern void fn_800B24D4(int a);
extern void fn_800A7D4C(s32 phase, DrawCallbackNode* node);
extern u8 drawStadiumRelated;

u8 UITexture[0x96000] __attribute__((aligned(32)));
extern UIBlurState lbl_803C5090;
void fn_80039FF8(DrawCallbackNode* node);

UITextureObj lbl_800F7A40 = {UITexture, 0, 0x1C0, 0x280, 0x101, 0, 4, 0, 0};

struct {
    CaptureNode nodes[2];
    u8 _50[0x10];
} lbl_800F7A60 = {
    {
        {{0, (void (*)(void))fn_80039FF8}},
        {{0, (void (*)(void))fn_80039FF8}},
    },
};

static inline void captureFrame(u16 width, u16 height) {
    GXSetTexCopySrc(0, 0, 0x280, 0x1C0);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, width != 0x280);
    GXCopyTex(UITexture, GX_FALSE);
    GXPixModeSync();
    lbl_800F7A40.width = width;
    lbl_800F7A40.height = height;
}

void* GetUITexture(void) {
    return UITexture;
}

void* returnTexture(void) {
    return &lbl_800F7A40;
}

void fn_80039AC0(void) {
    SpriteVertex quad[4];
    f32 grid[9][9][2];
    s32 r;
    s32 mode;
    s32 c;
    u32 color;
    s32 i;
    s32 j;
    u16 x1;
    u16 y0;
    u16 x0;
    u16 y1;

    if (lbl_803C5090.flags & UI_BLUR_TINT) {
        color = (*(u32*)&lbl_803C5090.red & 0xFFFFFF00) | lbl_803C5090.alpha;
    } else {
        color = 0xFFFFFF00;
    }
    fn_800B24D4(0xB);
    fn_800B216C(1, 3, 0);
    mode = 1;
    if (lbl_803C5090.textMode != 0) {
        mode = 2;
    }
    setTextRenderingMode(mode);

    if (lbl_803C5090.flags & UI_BLUR_JITTER) {
        for (i = 0; i <= 8; i++) {
            for (j = 0; j <= 8; j++) {
                f32* pt = grid[i][j];
                f32 w;
                f32 h;
                f32 rnd;

                w = (640.0f * lbl_803C5090.scale) / 1280.0f;
                pt[0] = -w / 2.0f + w * (f32)j / 8.0f;
                h = (448.0f * lbl_803C5090.scale) / 1280.0f;
                pt[1] = -h / 2.0f + h * (f32)i / 8.0f;
                rnd = (f32)(rand() & 0xFF) / 255.0f;
                pt[0] += lbl_803C5090.scale * (lbl_803C5090.jitterX / 2.0f - lbl_803C5090.jitterX * rnd) / 1280.0f;
                if ((j == 0 && pt[0] > 0.0f) || (8 - j == 0 && pt[0] < 0.0f)) {
                    pt[0] *= -1.0f;
                }
                rnd = (f32)(rand() & 0xFF) / 255.0f;
                pt[1] += lbl_803C5090.scale * (lbl_803C5090.jitterY / 2.0f - lbl_803C5090.jitterY * rnd) / 1280.0f;
                if ((i == 0 && pt[1] > 0.0f) || (8 - i == 0 && pt[1] < 0.0f)) {
                    pt[1] *= -1.0f;
                }
            }
        }
        y1 = 0;
        for (r = 0; r < 8; r++) {
            y0 = y1;
            y1 = y0 + 0x80;
            x1 = 0;
            for (c = 0; c < 8; c++) {
                x0 = x1;
                x1 = x0 + 0x80;
                quad[0].pos.x = grid[r][c][0];
                quad[0].pos.y = grid[r][c][1];
                quad[0].pos.z = -lbl_803C5090.scale;
                quad[0].color = color;
                quad[0].s = x0;
                quad[0].t = y0;
                quad[1].pos.x = grid[r + 1][c][0];
                quad[1].pos.y = grid[r + 1][c][1];
                quad[1].pos.z = -lbl_803C5090.scale;
                quad[1].color = color;
                quad[1].s = x0;
                quad[1].t = y1;
                quad[2].pos.x = grid[r + 1][c + 1][0];
                quad[2].pos.y = grid[r + 1][c + 1][1];
                quad[2].pos.z = -lbl_803C5090.scale;
                quad[2].color = color;
                quad[2].s = x1;
                quad[2].t = y1;
                quad[3].pos.x = grid[r][c + 1][0];
                quad[3].pos.y = grid[r][c + 1][1];
                quad[3].pos.z = -lbl_803C5090.scale;
                quad[3].color = color;
                quad[3].s = x1;
                quad[3].t = y0;
                do {
                    DrawSprite_TexObj2(quad, &lbl_800F7A40);
                    lbl_803C5090.repeat -= (lbl_803C5090.repeat != 0);
                } while (lbl_803C5090.repeat != 0);
            }
            if (y1 >= (lbl_803C5090.textureHeight << 10) / 448) {
                break;
            }
        }
    } else {
        f32 w = (640.0f * lbl_803C5090.scale) / 1280.0f;
        f32 h = (448.0f * lbl_803C5090.scale) / 1280.0f;
        f32 halfW;
        f32 halfH;

        halfW = w / 2.0f;
        halfH = -h / 2.0f;
        quad[0].pos.x = -w / 2.0f;
        quad[0].pos.y = halfH;
        quad[0].pos.z = -lbl_803C5090.scale;
        quad[0].color = color;
        quad[0].s = 0;
        quad[0].t = 0;
        quad[1].pos.x = -w / 2.0f;
        quad[1].pos.y = halfH + (f32)lbl_803C5090.textureHeight * lbl_803C5090.scale / 1280.0f;
        quad[1].pos.z = -lbl_803C5090.scale;
        quad[1].color = color;
        quad[1].s = 0;
        quad[1].t = (lbl_803C5090.textureHeight << 10) / 448;
        quad[2].pos.x = halfW;
        quad[2].pos.y = quad[1].pos.y;
        quad[2].pos.z = -lbl_803C5090.scale;
        quad[2].color = color;
        quad[2].s = 0x400;
        quad[2].t = (lbl_803C5090.textureHeight << 10) / 448;
        quad[3].pos.x = halfW;
        quad[3].pos.y = halfH;
        quad[3].pos.z = -lbl_803C5090.scale;
        quad[3].color = color;
        quad[3].s = 0x400;
        quad[3].t = 0;
        do {
            DrawSprite_TexObj2(quad, &lbl_800F7A40);
            lbl_803C5090.repeat -= (lbl_803C5090.repeat != 0);
        } while (lbl_803C5090.repeat != 0);
    }
}

void fn_80039FF8(DrawCallbackNode* node) {
    u8* n = (u8*)node;

    if (n[0x25] & 1) {
        captureFrame(*(u16*)(n + 0x18), *(u16*)(n + 0x1A));
    }
}

void fn_8003A090(void) {
    OSThread* thread = OSGetCurrentThread();

    if (GXGetCurrentGXThread() == thread && (lbl_803C5090.flags & (UI_BLUR_CAPTURE_ONCE | UI_BLUR_CAPTURE_EVERY_FRAME))) {
        captureFrame(lbl_803C5090.width, lbl_803C5090.height);
    }
}

void fn_8003A144(void) {
    OSThread* thread = OSGetCurrentThread();

    if (GXGetCurrentGXThread() == thread) {
        captureFrame(0x280, 0x1C0);
    }
}

void fn_8003A1D0(void) {
    if (lbl_803C5090.flags & UI_BLUR_HALF_RES) {
        lbl_803C5090.width = 0x140;
        lbl_803C5090.height = 0xE0;
        lbl_800F7A40.width = 0x140;
        lbl_800F7A40.height = 0xE0;
    } else {
        lbl_803C5090.width = 0x280;
        lbl_803C5090.height = 0x1C0;
        lbl_800F7A40.width = 0x280;
        lbl_800F7A40.height = 0x1C0;
    }
    if ((lbl_803C5090.flags & (UI_BLUR_CAPTURE_ONCE | UI_BLUR_CAPTURE_EVERY_FRAME)) == UI_BLUR_CAPTURE_ONCE) {
        lbl_800F7A60.nodes[drawStadiumRelated].state = lbl_803C5090;
        fn_800A7D4C(8, &lbl_800F7A60.nodes[drawStadiumRelated].node);
    }
    fn_80039AC0();
    removeCurrentDrawingItem();
}

void fn_8003A2C0(void) {
    insertGraphicDrawingFunction(fn_8003A1D0, 0x6001);
}

void fn_8003A2EC(void) {
    lbl_803C5090.flags = 1;
    lbl_803C5090.alpha = 0x60;
    lbl_803C5090.scale = 30.0f;
    lbl_803C5090.jitterX = 1.0f;
    lbl_803C5090.jitterY = lbl_803C5090.jitterX;
    lbl_803C5090.width = 0x140;
    lbl_803C5090.height = 0xE0;
    memset(UITexture, 0, 0x96000);
    lbl_803C5090.textureHeight = 0x1C0;
    lbl_803C5090.red = 0xFF;
    lbl_803C5090.green = 0xFF;
    lbl_803C5090.blue = 0xFF;
}
