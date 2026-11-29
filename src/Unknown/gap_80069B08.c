#include "Unknown/gap_80069B08.h"

// .text:0x80069B08 size:0x60
void fn_80069B08(void) {
    Gap80069B08Queue* queue = lbl_803CC1B8;
    if (lbl_80366158.unk2A != 0) {
        lbl_80371C30[queue->slot].obj->unk5C = 0;
        lbl_80371C30[queue->slot].obj->flags |= 2;
        lbl_803CC1B8->callback = fn_80069AD4;
    }
}

// .text:0x80069B68 size:0x74
BOOL fn_80069B68(void) {
    if (fn_80035838(lbl_801092E8, 0x16) != 0) {
        fn_80034E20(lbl_803CBD30 = fn_800B0A5C_insertQueue(fn_80069B08, lbl_803CC1B8->priority), &lbl_80109378);
        lbl_80366158.unk2A = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80069BDC size:0x5B8
/* Composite the full-screen transition and its lower overlay using two textures. */
void fn_80069BDC(Gap80069B08Textures* textures, s32 image, f32 opacity, s32 overlay, f32 overlayOpacity) {
    f32 intensity;
    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale( (f32) lbl_80109250.xfbHeight / (f32) lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&textures->textures[image], 0, 0);
    SetDisplayStateTexture(&textures->textures[overlay], 1, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOrder(1, 0, 0, 5);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 1);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
    GXSetTevColorIn(1, 2, 0xA, 8, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 7, 7, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetNumTevStages(2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    intensity = 255.0f * opacity;
    GXPosition3s16(0, 0, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(608, 0, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(608, 448, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(0, 448, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 1);
    GXSetTevOrder(1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR1A1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    intensity = 255.0f * overlayOpacity;
    GXPosition3s16(0, 359, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(608, 359, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(608, 407, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(0, 407, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006A194 size:0x36C
/* Draw the fixed-position, single-channel transition quad. */
void fn_8006A194(Gap80069B08Textures* textures, s32 image, f32 opacity) {
    f32 intensity;
    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale( (f32) lbl_80109250.xfbHeight / (f32) lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&textures->textures[image], 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xA, 0xF, 0xF, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 4, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetNumTevStages(1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    intensity = 255.0f * opacity;
    GXPosition3s16(189, 150, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(421, 150, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(421, 262, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(189, 262, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006A500 size:0x324
/* Center the transition texture on the display using the archive dimensions. */
void fn_8006A500(Gap80069B08Textures* textures, s32 image, f32 opacity) {
    f32 intensity;
    u32 halfWidth, halfHeight;
    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale( (f32) lbl_80109250.xfbHeight / (f32) lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&textures->textures[image], 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetNumTevStages(1);
    halfWidth = (u32)textures->textures[image].width >> 1;
    halfHeight = (u32)textures->textures[image].height >> 1;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    intensity = 255.0f * opacity;
    GXPosition3s16(304 - halfWidth, 224 - halfHeight, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(304 + halfWidth, 224 - halfHeight, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(304 + halfWidth, 224 + halfHeight, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(304 - halfWidth, 224 + halfHeight, 0);
    GXColor4u8((u8)intensity, (u8)intensity, (u8)intensity, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006A824 size:0x400
/* Draw the two-channel transition overlay. */
void fn_8006A824(Gap80069B08Textures* textures, s32 image, f32 opacity) {
    f32 intensity;
    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale( (f32) lbl_80109250.xfbHeight / (f32) lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 0x260, 0x1C0);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&textures->textures[image], 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOrder(1, 0, 0, 5);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 1);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
    GXSetTevColorIn(1, 2, 0xA, 8, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 7, 7, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetNumTevStages(2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    intensity = 220.0f * opacity;
    GXPosition3s16(117, 154, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, 0, 0, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(493, 154, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, 0, 0, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(493, 258, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, 0, 0, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(117, 257, 0);
    GXColor1u32(0);
    GXColor4u8((u8)intensity, 0, 0, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006AC24 size:0x348
/* Draw one frame of the selected transition. Each case sets up its own orthographic projection. */
void fn_8006AC24(Gap80069B08Draw* draw) {
    switch (draw->mode) {
    case 0: {
        Mtx model;
        Mtx44 projection;
        PSMTXIdentity(model);
        C_MTXOrtho(projection, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_80069BDC(draw->textures, draw->image, draw->opacity, draw->overlay, draw->overlayOpacity);
        break;
    }
    case 1: {
        Mtx model;
        Mtx44 projection;
        PSMTXIdentity(model);
        C_MTXOrtho(projection, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A824(draw->textures, draw->image, draw->opacity);
        break;
    }
    case 2: {
        Mtx model;
        Mtx44 projection;
        PSMTXIdentity(model);
        C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A500(draw->textures, draw->image, draw->opacity);
        break;
    }
    case 3: {
        Mtx model;
        Mtx44 projection;
        PSMTXIdentity(model);
        C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A194(draw->textures, draw->image, draw->opacity);
        break;
    }
    case 4: {
        Mtx model;
        Mtx44 projection;
        PSMTXIdentity(model);
        C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        gOz_GXSetTexture(4, 0, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * draw->opacity / 30.0f));
        GXPosition3f32(640.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * draw->opacity / 30.0f));
        GXPosition3f32(640.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * draw->opacity / 30.0f));
        GXPosition3f32(0.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, (u8)(255.0f * draw->opacity / 30.0f));
        break;
    }
    }
}

// .text:0x8006AF6C size:0x30
void fn_8006AF6C(void) {
    if (lbl_803CC1B8->active == 0) fn_800B0A14_removeQueue();
}

// .text:0x8006AF9C size:0x294
/* Initialize the movie, service playback, and fade it out when the player presses Start. */
void fn_8006AF9C(void) {
    Gap80069B08Queue* task = lbl_803CC1B8;
    s32 bufferSize;
    switch (task->state) {
    case 0:
        task->unk_0x38 = 0;
        task->unk_0x36 = 0;
        task->movie = _OSAllocFromHeap(32, 0x1C0);
        memset(task->movie, 0, 0x1C0);
        task->frameHeap = _OSAllocFromHeap(32, 0x400000);
        fn_800ADC40(task->frameHeap, 0x400000);
        task->state++;
        break;
    case 1:
        if (fn_800ADB04(&lbl_801092C8, task->movie, 0, 0)) {
            fn_80009018(task->movie);
            task->state++;
        }
        break;
    case 2:
        if (fn_800ADAFC()) {
            bufferSize = fn_800AD6BC(task->movie);
            task->decodeBuffer = _OSAllocFromHeap(32, bufferSize);
            fn_800AD500(task->movie, task->decodeBuffer);
            fn_800AD95C(task->movie, 1);
            task->state++;
        }
        break;
    case 3:
        if (lbl_803C77B8[0].pressed & 0x1000) {
            task->state = 5;
            break;
        }
    case 4:
        if (fn_800AD780(task->movie)) {
            fn_80009018(NULL);
            fn_800AD9F4(task->movie);
            fn_800ADBFC();
            fn_800ACFB0(task->decodeBuffer);
            fn_800ACFB0(task->frameHeap);
            fn_800ACFB0(task->movie);
            task->state = 0;
            lbl_803CC1B8->active = 0;
            lbl_803CC1B8->callback = fn_8006B668;
            return;
        }
        break;
    case 5:
        if (++task->unk_0x38 == 30) {
            fn_800AD830(task->movie);
            task->state = 4;
        }
        break;
    }
    if (task->state >= 3) fn_800AD070();
    if (task->unk_0x38) {
        task->draws[lbl_803CBBC0].mode = 4;
        task->draws[lbl_803CBBC0].opacity = task->unk_0x38;
        task->draws[lbl_803CBBC0].next = NULL;
        task->draws[lbl_803CBBC0].draw = fn_8006AC24;
        fn_800A7D4C(14, &task->draws[lbl_803CBBC0]);
    }
}

// .text:0x8006B230 size:0x438
/* Drive the opening menu's sprite and sound transitions, including Start and the timed attract sequence. */
void fn_8006B230(void) {
    Gap80069B08Queue* task = lbl_803CC1B8;
    Gap80069B08Queue* parent = task->parent;
    s32 controller;
    switch (parent->state) {
    case 1:
        if (parent->unk_0x36) {
            parent->unk_0x36 = 0;
            changeScene(1, 6);
            lbl_80371C30[task->slot].obj->flags |= 2;
            lbl_80371C30[task->slot + 1].obj->unk5C = 0;
            lbl_80371C30[task->slot + 2].obj->unk5C = 0;
            lbl_80371C30[task->slot + 1].obj->flags |= 2;
            lbl_80371C30[task->slot + 2].obj->flags |= 2;
            lbl_80371C30[task->slot + 1].obj->visible = 0;
            lbl_80371C30[task->slot + 2].obj->visible = 0;
            return;
        }
        if (lbl_8037169C.ready) {
            lbl_80371C30[task->slot + 1].obj->visible = 1;
            lbl_80371C30[task->slot + 2].obj->visible = 1;
            parent->soundFade = 8;
            parent->voice = sndFXStartEx(0x318, 110, 255, 0);
            parent->unk_0x36 = 300;
            parent->state++;
        }
        break;
    case 2:
        if ((lbl_80371C30[task->slot + 2].obj->unk5C >> 16) == 100) parent->state++;
        break;
    case 3:
        if (lbl_803C77B8[0].last & 0x1100) {
            for (controller = 0; controller < 4; controller++) {
                if (lbl_803C77B8[controller].last & 0x1100) {
                    lbl_80366158.controller = controller;
                    break;
                }
            }
            parent->state = 4;
            sndFXStartEx(0x1B8, lbl_800EFBA4.volume, 63, 0);
        } else if (sndFXCheck(parent->voice) == (u32)-1) {
            if (lbl_803CB8D8 != 0) { parent->state = 6; } else { parent->state = 5; }
            lbl_803CB8D8 ^= 1;
        }
        if (parent->state != 3) {
            lbl_80371C30[task->slot + 1].obj->visible = 0;
            lbl_80371C30[task->slot + 2].obj->visible = 0;
            lbl_80371C30[task->slot].obj->unk5C = 0;
            lbl_80371C30[task->slot].obj->visible = 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (sndFXCheck(parent->voice) != (u32)-1) {
            if (parent->soundFade > 0 && sndFXCtrl(parent->voice, 7, --parent->soundFade * 110 / 8)) return;
            if (parent->soundFade >= 0) {
                parent->soundFade = -1;
                sndFXKeyOff(parent->voice);
            }
        }
        if (lbl_80371C30[task->slot].obj->unk5C >> 16 == 20) {
            fn_80034CEC(task);
            switch (parent->state) {
            case 4:
                fn_800214D0(); fn_8002149C(47);
                fn_800ACF14(parent->textureFile);
                fn_80035CA4(22);
                fn_800ACF14(parent->sequence);
                fn_800ACF14(parent->draws);
                parent->active = 2;
                break;
            case 5:
                parent->active = 1;
                break;
            case 6:
                fn_800214D0(); fn_8002149C(47);
                fn_800214D0(); fn_8002149C(37);
                fn_800ACF14(parent->textureFile);
                fn_80035CA4(22);
                fn_800ACF14(parent->sequence);
                fn_800ACF14(parent->draws);
                parent->active = 3;
                break;
            }
            fn_800B0A14_removeQueue();
        }
        break;
    }
}

// .text:0x8006B668 size:0x124
// Task: waits for unk_0x10, then starts the fn_8006B230 task with script lbl_801092F8 and
// changes scene; in states 4 to 6 it hands over to fn_8006AF6C or fn_8006AF9C once active.
void fn_8006B668(void) {
    Gap80069B08Queue* task = lbl_803CC1B8;

    if (lbl_803716B8.unk1E9 == 0 && task->state != 6) {
        fn_80022B68();
    }
    switch (task->state) {
    case 0:
        if (task->unk_0x10 != 0) {
            fn_80034E20(fn_800B0A5C_insertQueue(fn_8006B230, lbl_803CC1B8->priority), &lbl_801092F8);
            changeScene(3, 0);
            task->unk_0x38 = 0;
            task->unk_0x36 = 1;
            task->state++;
        }
        break;
    case 5:
        if (lbl_803CC1B8->active != 0) {
            task->state = 0;
            lbl_803CC1B8->callback = fn_8006AF9C;
        }
        break;
    case 4:
    case 6:
        if (lbl_803CC1B8->active != 0) {
            task->state = 0;
            lbl_803CC1B8->callback = fn_8006AF6C;
        }
        break;
    }
}

// .text:0x8006B78C size:0x3D4
/* Cycle through three timed opening cards and hand the scene to the movie player. */
void fn_8006B78C(void) {
    Gap80069B08Queue* task = lbl_803CC1B8;
    BOOL update = TRUE;
    s16 state = task->state;
    switch (state) {
    case 0:
        fn_8000900C();
        lbl_80366158.allowInput = 1;
    case 3:
    case 6:
        if (++task->unk_0x38 == 30) { task->unk_0x36 = 60; task->state++; }
        break;
    case 1:
    case 4:
    case 7:
        if (task->unk_0x36) { task->unk_0x36--; } else { task->state++; }
        break;
    case 8:
        update = FALSE;
    case 2:
    case 5:
        if (task->unk_0x38) {
            update = TRUE;
            task->unk_0x38--;
        } else if (state != 8 || (s32)(u8)lbl_803C6CF8.complete == 1) {
            task->state++;
        }
        break;
    }
    if (update) fn_80022B68();
    state = task->state;
    if (state == 9) {
        task->unk_0x36 = 0;
        task->state = 0;
        fn_80008E00(fn_800A7F10);
        lbl_803CC1B8->callback = fn_8006AF9C;
        return;
    }
    switch ((s32)state) {
    case 6:
    case 7:
    case 8:
        task->draws[lbl_803CBBC0].mode = 3;
        task->draws[lbl_803CBBC0].textures = *task->textureFile;
        task->draws[lbl_803CBBC0].image = 0;
        task->draws[lbl_803CBBC0].opacity = task->unk_0x38 / 30.0f;
        task->draws[lbl_803CBBC0].next = NULL;
        task->draws[lbl_803CBBC0].draw = fn_8006AC24;
        fn_800A7D4C(0, &task->draws[lbl_803CBBC0]);
        break;
    case 3:
    case 4:
    case 5:
        task->draws[lbl_803CBBC0].mode = 2;
        task->draws[lbl_803CBBC0].textures = *task->textureFile;
        task->draws[lbl_803CBBC0].image = 2;
        task->draws[lbl_803CBBC0].opacity = task->unk_0x38 / 30.0f;
        task->draws[lbl_803CBBC0].next = NULL;
        task->draws[lbl_803CBBC0].draw = fn_8006AC24;
        fn_800A7D4C(0, &task->draws[lbl_803CBBC0]);
        break;
    case 0:
    case 1:
    case 2:
        task->draws[lbl_803CBBC0].mode = 1;
        task->draws[lbl_803CBBC0].textures = *task->textureFile;
        task->draws[lbl_803CBBC0].image = 1;
        task->draws[lbl_803CBBC0].opacity = task->unk_0x38 / 30.0f;
        task->draws[lbl_803CBBC0].next = NULL;
        task->draws[lbl_803CBBC0].draw = fn_8006AC24;
        fn_800A7D4C(0, &task->draws[lbl_803CBBC0]);
        break;
    }
}

// .text:0x8006BB60 size:0x2A0
/* Fade the two opening textures in and out, then advance to the next presentation. */
void fn_8006BB60(void) {
    Gap80069B08Queue* task = lbl_803CC1B8;
    fn_80022B68();
    switch (task->state) {
    case 0:
        if (++task->unk_0x38 == 30) {
            task->unk_0x36 = 90;
            task->state++;
        }
        break;
    case 1:
        if (!task->unk_0x36--) {
            fn_8000900C();
            lbl_80366158.allowInput = 1;
            task->unk_0x36 = 3480;
            task->state++;
        }
        break;
    case 2:
    case 3:
        if (task->state == 2 && ++task->overlayAlpha == 30) {
            task->state = 3;
        } else if (task->state == 3 && --task->overlayAlpha == 0) {
            task->state = 2;
        }
        if (--task->unk_0x36 == 0 || lbl_803C77B8[0].buttons) {
            task->state = 4;
        }
        break;
    case 4:
        if (--task->unk_0x38 == 0) {
            task->state = 0;
            lbl_803CC1B8->callback = fn_8006B78C;
        }
        break;
    }
    task->draws[lbl_803CBBC0].mode = 0;
    task->draws[lbl_803CBBC0].textures = *task->textureFile;
    task->draws[lbl_803CBBC0].image = 6;
    task->draws[lbl_803CBBC0].opacity = task->unk_0x38 / 30.0f;
    task->draws[lbl_803CBBC0].overlay = 7;
    task->draws[lbl_803CBBC0].overlayOpacity = (task->overlayAlpha / 30.0f) * task->unk_0x38 / 30.0f;
    task->draws[lbl_803CBBC0].next = NULL;
    task->draws[lbl_803CBBC0].draw = fn_8006AC24;
    fn_800A7D4C(0, &task->draws[lbl_803CBBC0]);
}

// .text:0x8006BE00 size:0x288
void fn_8006BE00(void) {
    return;
}

// .text:0x8006C088 size:0x48
void fn_8006C088(BOOL alternate) {
    Gap80069B08RenderMode* mode;
    mode = alternate ? &lbl_8010928C : &lbl_80109250;
    lbl_803CBD34 = mode;
    VIConfigure(mode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
}

// .text:0x8006C0D0 size:0x30
void fn_8006C0D0(void) {
    fn_800B0A5C_insertQueue(fn_8006BE00, lbl_803CC1B8->priority);
}

// .text:0x8006C100 size:0x3C
u8 fn_8006C100(s16 value) {
    u32 i;
    i = 0;
    do {
        if (value >= lbl_80109400[i]) return i;
        i++;
    } while (i < 7);
    return 6;
}

// Converts a lineup's six capped values into scores (each at most 999) and adds the two bonus
// scores looked up from unk12 and unk13.
static inline void lineupScores(s16* scores, Gap80069B08Lineup* lineup) {
    u32 i;
    u8 kind;
    s16 value;
    s16 score;

    i = 0;
    do {
        kind = lineup->order[i];
        value = lineup->values[kind - 1];
        if (value > lbl_80109410[kind]) value = lbl_80109410[kind];
        score = value * lbl_801093E8[kind - 1];
        if (score > 999) score = 999;
        scores[kind - 1] = score;
        i++;
    } while (i < 6);
    score = lbl_803CB8E0[lineup->unk12];
    if (score > 999) score = 999;
    scores[6] = score;
    score = lineup->unk13 * lbl_803CB8E8;
    if (score > 999) score = 999;
    scores[7] = score;
}

// Sum of the eight scores, at most 9999.
static inline s16 scoreTotal(s16* values) {
    s16 total = 0;
    s16* entry = values;
    u32 i = 0;
    do {
        ++i;
        total += *entry++;
    } while (i < 6);
    total += values[6];
    total += values[7];
    if (total > 9999) total = 9999;
    return total;
}

// .text:0x8006C13C size:0x12C
// Total score of a lineup (at most 9999).
s16 fn_8006C13C(Gap80069B08Lineup* lineup) {
    s16 scores[8];

    lineupScores(scores, lineup);
    return scoreTotal(scores);
}

// .text:0x8006C268 size:0x4C
/* FAKEMATCH: same body as the scoreTotal inline; calling the inline here changes the registers. */
s16 fn_8006C268(s16* values) {
    s16 total = 0;
    s16* entry = values;
    u32 i = 0;
    do {
        ++i;
        total += *entry++;
    } while (i < 6);
    total += values[6];
    total += values[7];
    if (total > 9999) total = 9999;
    return total;
}

// .text:0x8006C2B4 size:0xE4
/* FAKEMATCH: same body as the lineupScores inline; calling the inline here changes the registers. */
void fn_8006C2B4(s16* scores, Gap80069B08Lineup* lineup) {
    u32 i;
    u8 kind;
    s16 value;
    s16 score;

    i = 0;
    do {
        kind = lineup->order[i];
        value = lineup->values[kind - 1];
        if (value > lbl_80109410[kind]) value = lbl_80109410[kind];
        score = value * lbl_801093E8[kind - 1];
        if (score > 999) score = 999;
        scores[kind - 1] = score;
        i++;
    } while (i < 6);
    score = lbl_803CB8E0[lineup->unk12];
    if (score > 999) score = 999;
    scores[6] = score;
    score = lineup->unk13 * lbl_803CB8E8;
    if (score > 999) score = 999;
    scores[7] = score;
}

// .text:0x8006C398 size:0x58
void fn_8006C398(Gap80069B08Lineup* lineup) {
    u32 i;
    memset(lineup, 0, sizeof(Gap80069B08Lineup));
    i = 0;
    do {
        lineup->order[i] = i + 1;
        i++;
    } while (i < 6);
    lineup->unk12 = 3;
}

// .text:0x8006C3F0 size:0x8
void fn_8006C3F0(Gap80069B08Callback value) {
    lbl_803CBD38 = value;
}

// .text:0x8006C3F8 size:0x44
void fn_8006C3F8(s32 a, s32 b, s32 c) {
    if (lbl_80366158.mode != 1 && lbl_803CBD38 != NULL) lbl_803CBD38(a, b, c);
}

// .text:0x8006C43C size:0x8
void fn_8006C43C(Gap80069B08Callback value) {
    lbl_803CBD3C = value;
}

// .text:0x8006C444 size:0x44
void fn_8006C444(s32 a, s32 b, s32 c) {
    if (lbl_80366158.mode != 1 && lbl_803CBD3C != NULL) lbl_803CBD3C(a, b, c);
}

// .text:0x8006C488 size:0x4
void fn_8006C488(void) {
    return;
}

// How many of a character's ten star missions pass challengeStarRelatedInd (0 for colour variants).
/* Inlined into challengeDrawStarsOnMissionMenu and challengeRelated; only the inline form gives
   their loop counter initialised by copying the zeroed count (`mr`, not a second `li`). */
static inline s32 countRelatedMissions(s32 charID) {
    s32 i;
    s32 count;

    if (lbl_800E8558[charID].isBase == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 10; i++) {
        if (challengeStarRelatedInd(charID, i)) {
            count++;
        }
    }
    return count;
}

// .text:0x8006C48C size:0x140
// Marks which star missions the pause menu shows for every recruited base character: those
// revealed from the start, those challengeStarRelatedInd passes, and those whose star count and
// challenge difficulty requirement (lbl_8010A768) are now met.
void challengeDrawStarsOnMissionMenu(void) {
    Gap80069B08Tracker* tracker = &starMissionCompletionTracker;
    s32 charID;
    s32 mission;
    s32 type;
    s32 minimum;
    s32 level;
    s32 difficulty = tracker->row;

    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        if (lbl_800E8558[charID].isBase == 1 && tracker->missions[charID].state == 1) {
            for (mission = 0; mission < 10; mission++) {
                Gap80069B08MissionReveal* reveal = &lbl_8010A768[lbl_800E8558[charID].uniqueIdx][mission];

                type = reveal->type;
                minimum = reveal->minimum;
                level = reveal->level;
                if (type == 0) {
                    tracker->missions[charID].inGameMissions[mission].shownOnPauseMenu = 1;
                }
                if (challengeStarRelatedInd(charID, mission)) {
                    tracker->missions[charID].inGameMissions[mission].shownOnPauseMenu = 1;
                }
                if (type == 1 && countRelatedMissions(charID) >= minimum && difficulty >= level) {
                    tracker->missions[charID].inGameMissions[mission].shownOnPauseMenu = 1;
                }
            }
        }
    }
}

// .text:0x8006C5CC size:0xF8
// TRUE once at least 28 characters outside captain 5's team are recruited in challenge mode.
BOOL fn_8006C5CC(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        /* FAKEMATCH: the (s32) cast gives the target's signed compare of the captain byte */
        if (starMissionCompletionTracker.missions[i].state == 1 &&
            (s32)starMissionCompletionTracker.missions[i].challengeCaptain != 5) {
            count++;
        }
    }
    return count >= 28;
}

// .text:0x8006C6C4 size:0xD8
// Number of characters recruited in challenge mode (records in state 1).
s32 fn_8006C6C4(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        if (starMissionCompletionTracker.missions[i].state == 1) {
            count++;
        }
    }
    return count;
}

// .text:0x8006C79C size:0x28
BOOL fn_8006C79C(s32 index) {
    Gap80069B08Mission* mission = &starMissionCompletionTracker.missions[index];
    return mission->state == 1;
}

// .text:0x8006C7C4 size:0x214
// Marks the team of every recruited rival captain as available: for each captain other than
// the player's whose own record is in state 1, every unrecruited record (state 0) of that
// captain's team goes to state 2. The outer state test reads whichever record `mission` was
// left on, as the retail code does.
void starMissionRelated2(void) {
    Gap80069B08Tracker* tracker = &starMissionCompletionTracker;
    Gap80069B08Mission* mission;
    s32 recruited[6];
    s32 captain;
    s32 charID;
    /* FAKEMATCH: a local moves the hoisted byte load to r12 */
    s32 playerCaptain = tracker->challengeCaptain;

    for (captain = 0; captain < 6; captain++) {
        recruited[captain] = 0;
    }
    for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
        mission = &tracker->missions[charID];
        for (captain = 0; captain < 6; captain++) {
            if (charID == lbl_803CB8F0[captain] && mission->state == 1 && playerCaptain != captain) {
                recruited[captain] = 1;
            }
        }
    }
    for (captain = 0; captain < 6; captain++) {
        if (recruited[captain] != 0 && mission->state == 0) {
            for (charID = 0; charID < NUM_CHOOSABLE_CHARACTERS; charID++) {
                mission = &tracker->missions[charID];
                /* FAKEMATCH: the (s8) cast gives the target's extsb on the captain byte */
                if (mission->state == 0 && (s8)mission->challengeCaptain == captain) {
                    mission->state = 2;
                }
            }
        }
    }
}

// .text:0x8006C9D8 size:0xC4
// Recruits every character whose scout-flag count is met for this difficulty and captain:
// marks the record recruited and flags the character as newly recruited. Against Bowser Jr.'s
// team only records already in state 2 are taken; otherwise only the beaten captain's players.
void fn_8006C9D8(void) {
    /* Non-matching: register numbering only (tracker in r5 instead of r6, and so on down);
       declaration order, operand order and local types do not change it. */
    Gap80069B08Tracker* tracker;
    Gap80069B08Mission* mission;
    s32 flagIndex;
    s32 i;
    s32 state;
    s8 needed;
    tracker = &starMissionCompletionTracker;
    flagIndex = tracker->row * 6 + tracker->challengeCaptain;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        mission = &tracker->missions[i];
        state = mission->state;

        if (state == 1) {
            continue;
        }
        /* FAKEMATCH: flat index into flags[difficulty][captain] keeps the row*6+captain sum hoisted */
        needed = mission->scoutFlags->flags[0][flagIndex];
        if ((s8)mission->scoutFlagsAchieved != needed || needed == 0) {
            continue;
        }
        if ((s32)tracker->opponentCaptainCharID == CHAR_ID_BOWSERJR) {
            if (state == 2) {
                mission->state = 1;
                tracker->newlyRecruited[i] = 1;
            }
        } else if (state != 2 && (s8)mission->challengeCaptain == tracker->opponentCaptain) {
            mission->state = 1;
            tracker->newlyRecruited[i] = 1;
        }
    }
}

// .text:0x8006CA9C size:0x2C
f32 fn_8006CA9C(void) {
    return lbl_8010B590[starMissionCompletionTracker.row][starMissionCompletionTracker.column];
}

// .text:0x8006CAC8 size:0x11C
// Value from lbl_8010B4B4 for a character: row = its variant classification, column = how many
// of its ten in-game star missions have the top status bit set (always 0 for colour variants).
f32 starMissionMenu(s32 charID) {
    Gap80069B08Mission* mission = &starMissionCompletionTracker.missions[charID];
    s32 count;
    s32 i;

    if (lbl_800E8558[charID].isBase == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if ((s8)mission->inGameMissions[i].status < 0) {
                count++;
            }
        }
    }
    return lbl_8010B4B4[mission->variantClassification][count];
}

// .text:0x8006CBE4 size:0xC0
// Value from lbl_8010B444 for a character: row = its variant classification, column = how many
// of its ten star missions pass challengeStarRelatedInd (always 0 for colour variants).
s32 challengeRelated(s32 charID) {
    Gap80069B08Mission* mission = &starMissionCompletionTracker.missions[charID];
    s32 count = countRelatedMissions(charID);

    return lbl_8010B444[mission->variantClassification][count];
}

// .text:0x8006CCA4 size:0x11C
// Value from lbl_8010B444 for a character: row = its variant classification, column = how many
// of its ten in-game star missions have the top status bit set (always 0 for colour variants).
s32 determineIfMissionDescriptionIsShown(s32 charID) {
    Gap80069B08Mission* mission = &starMissionCompletionTracker.missions[charID];
    s32 count;
    s32 i;

    if (lbl_800E8558[charID].isBase == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if ((s8)mission->inGameMissions[i].status < 0) {
                count++;
            }
        }
    }
    return lbl_8010B444[mission->variantClassification][count];
}

// .text:0x8006CDC0 size:0xFC
// Number of a character's ten in-game star missions whose status has the top bit set (always 0
// for colour variants).
s32 fn_8006CDC0(s32 charID) {
    Gap80069B08Tracker* tracker = &starMissionCompletionTracker;
    Gap80069B08Mission* mission;
    s32 count;
    s32 i;

    if (lbl_800E8558[charID].isBase == 0) {
        return 0;
    }
    mission = &tracker->missions[charID];
    count = 0;
    for (i = 0; i < 10; i++) {
        if ((s8)mission->inGameMissions[i].status < 0) {
            count++;
        }
    }
    return count;
}

// .text:0x8006CEBC size:0xB0
void fn_8006CEBC(void) {
    Gap80069B08Queue* queue = lbl_803CC1B8;
    s32 i;
    if (lbl_803297E0.pending != 0) {
        lbl_803297E0.pending = 0;
        for (i = 0; i < 4; i++) {
            fn_8000FEE8(lbl_803297E0.handles[i]);
        }
        fn_8000F8F4(queue);
        fn_80034CEC(queue);
        fn_800B0A14_removeQueue();
    }
    if (lbl_803297E0.unkCF69 == 0) {
        lbl_803297E0.unkCF69 = 1;
        lbl_803297E0.unkCF6A = 1;
    }
}

// .text:0x8006CF6C size:0xB8
void fn_8006CF6C(void) {
    Gap80069B08Queue* queue;
    s32 i;
    lbl_803297E0.pending = 0;
    fn_80034E20(queue = lbl_803CC1B8, &lbl_801075A8);
    for (i = 0; i < 4; i++) {
        lbl_803297E0.handles[i] = fn_8000F988(queue, i + 2, 0, 0, i + 0x1C1, 0);
        lbl_80366B18[lbl_803297E0.handles[i]].active = 1;
    }
    lbl_803CC1B8->callback = fn_8006CEBC;
}
