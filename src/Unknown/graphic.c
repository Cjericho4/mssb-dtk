#include "Unknown/graphic.h"
#include "Dolphin/os.h"
#include "Dolphin/gx.h"
#include "Dolphin/vi.h"

OSThread* GXSetCurrentGXThread(void);
s32 OSSignalSemaphore(OSSemaphore* sem);
GXFifoObj* GXInit(void* base, u32 size);
void fn_800AD054(int lo, int hi);
void graphicPreRetraceCallback(u32 retraceCount);
extern u8 lbl_802ED140[];
GXColor lbl_803CBAD0 = { 0x00, 0x00, 0x00, 0xFF };

extern struct {
    /* 0x000 */ void* xfb;
    /* 0x004 */ void* xfbEnd;
    /* 0x008 */ GXFifoObj* fifo;
    /* 0x00C */ GXRenderModeObj* renderMode;
    /* 0x010 */ GXRenderModeObj renderModeOverscan;
    /* 0x04C */ DrawCallbackNode* callbacks;
    /* 0x050 */ void* fifoEnd;
    /* 0x054 */ void* arenaHi;
    /* 0x058 */ u32 spareSize;
    /* 0x05C */ OSThreadQueue retraceQueue; /* woken at the vertical blank; waitRetraceAndCopyDisp sleeps on it */
    /* 0x064 */ u8 _064[0x68 - 0x64];
    /* 0x068 */ OSThread drawThread;
    /* 0x380 */ OSThreadQueue wakeQueue;
    /* 0x388 */ OSSemaphore doneSemaphore;
    /* 0x394 */ u8 _394[2];
    /* 0x396 */ u8 drawing;
    /* 0x397 */ u8 drawPhase;
} g_Graphic;

void drawThreadMain(void) {
    g_Graphic.drawPhase = 0;
    while (1) {
        GXRenderModeObj* rmode;
        DrawCallbackNode* node;
        u32 link;

        OSSleepThread(&g_Graphic.wakeQueue);
        GXSetCurrentGXThread();
        g_Graphic.drawing = TRUE;
        rmode = g_Graphic.renderMode;
        if (rmode->field_rendering) {
            GXSetViewportJitter(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
        }
        GXInvalidateVtxCache();
        node = g_Graphic.callbacks;
        while (1) {
            link = node->link;
            if (link == 0) {
                break;
            }
            if (!(link & 1) && (link & 2) == g_Graphic.drawPhase && node->func != NULL) {
                node->func();
            }
            node = (DrawCallbackNode*)(link & ~3);
        }
        g_Graphic.drawing = FALSE;
        OSSignalSemaphore(&g_Graphic.doneSemaphore);
    }
}

void addDrawCallback(s32 slot, DrawCallbackNode* node) {
    u32* slots = (u32*)g_Graphic.callbacks;

    node->link = (slots[slot] & ~3) | (node->link & 3);
    slots[slot] = (u32)node | 1;
}

void initDrawCallbackList(DrawCallbackNode* first, s32 count) {
    u32* link = (u32*)first;

    g_Graphic.callbacks = first;
    count--;
    do {
        *link = ((u32)link + 4) | 1;
        link++;
    } while (--count != 0);
    *link = 0;
}

void waitRetraceAndCopyDisp(void) {
    OSSleepThread(&g_Graphic.retraceQueue);
    GXSetColorUpdate(TRUE);
    VIFlush();
    GXDrawDone();
    GXCopyDisp(g_Graphic.xfb, TRUE);
}

static void configureDisplayCopy(void) {
    GXRenderModeObj* rmode;

    VIConfigure(g_Graphic.renderMode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    rmode = g_Graphic.renderMode;
    GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyDst(rmode->fbWidth, rmode->xfbHeight);
    GXSetDispCopyYScale((f32)rmode->xfbHeight / (f32)rmode->efbHeight);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, TRUE, rmode->vfilter);
}

void fn_800A7E00(void) {
    GXAdjustForOverscan(&GXNtsc480Int, &g_Graphic.renderModeOverscan, 0, 0x10);
    g_Graphic.renderMode = &g_Graphic.renderModeOverscan;
    configureDisplayCopy();
}

void fn_800A7F10(s32 overscan) {
    if (overscan != 0) {
        GXAdjustForOverscan(&GXNtsc480Int, &g_Graphic.renderModeOverscan, 0, 0x10);
        g_Graphic.renderMode = &g_Graphic.renderModeOverscan;
        configureDisplayCopy();
    } else {
        configureDisplayCopy();
    }
}

void initRenderMode(GXRenderModeObj* rmode, u32 fifoSize, u16 overscan) {
    void* arenaLo;
    void* arenaHi;
    void* xfbEnd;
    u32 xfbBytes;
    GXRenderModeObj* mode;

    g_Graphic._394[0] = 0;
    g_Graphic._394[1] = 0;
    OSCreateThread(&g_Graphic.drawThread, (OSThreadStartFunction)drawThreadMain, NULL, lbl_802ED140 + 0x2000, 0x2000, 12, 1);
    OSInitThreadQueue(&g_Graphic.wakeQueue);
    OSInitSemaphore(&g_Graphic.doneSemaphore, 0);
    OSResumeThread(&g_Graphic.drawThread);
    OSInitThreadQueue(&g_Graphic.retraceQueue);
    VIInit();

    if (rmode != NULL) {
        g_Graphic.renderMode = rmode;
    } else {
        switch (VIGetTvFormat()) {
        case VI_NTSC:
            g_Graphic.renderMode = &GXNtsc480IntDf;
            break;
        case VI_PAL:
            g_Graphic.renderMode = &GXPal528IntDf;
            break;
        case VI_MPAL:
            g_Graphic.renderMode = &GXMpal480IntDf;
            break;
        default:
            OSPanic("graphic.c", 0x60, "sNp_InitRenderMode: invalid TV format\n");
            break;
        }
        GXAdjustForOverscan(g_Graphic.renderMode, &g_Graphic.renderModeOverscan, 0, overscan);
        g_Graphic.renderMode = &g_Graphic.renderModeOverscan;
    }

    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();
    mode = g_Graphic.renderMode;
    g_Graphic.xfb = (void*)(((u32)arenaLo + 0x1F) & ~0x1F);
    xfbBytes = ((mode->fbWidth + 0xF) & ~0xF) * mode->xfbHeight * 2;
    xfbEnd = (void*)(((u32)g_Graphic.xfb + xfbBytes + 0x1F) & ~0x1F);
    g_Graphic.xfbEnd = xfbEnd;
    g_Graphic.fifo = GXInit(xfbEnd, fifoSize);
    g_Graphic.fifoEnd = (u8*)xfbEnd + fifoSize;
    fn_800AD054((int)g_Graphic.fifoEnd, (int)arenaHi);
    g_Graphic.arenaHi = arenaHi;
    g_Graphic.spareSize = ((u32)arenaHi - (u32)g_Graphic.fifoEnd + 0x1F) & ~0x1F;
    OSSetArenaLo(arenaHi);

    VIConfigure(g_Graphic.renderMode);
    VISetPreRetraceCallback(graphicPreRetraceCallback);
    if (g_Graphic.renderMode->aa) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }
    mode = g_Graphic.renderMode;
    GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyYScale((f32)mode->xfbHeight / (f32)mode->efbHeight);
    GXSetCopyFilter(mode->aa, mode->sample_pattern, TRUE, mode->vfilter);
    GXSetDispCopyGamma(GX_GM_1_0);
    GXCopyDisp(g_Graphic.xfb, TRUE);
    VISetNextFrameBuffer(g_Graphic.xfb);
    VIFlush();
    VIWaitForRetrace();
    if (g_Graphic.renderMode->viTVmode & 1) {
        VIWaitForRetrace();
    }
    GXSetScissorBoxOffset(0, 0);
    mode = g_Graphic.renderMode;
    GXSetScissor(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetViewport(0.0f, 0.0f, mode->fbWidth, mode->efbHeight, 0.0f, 1.0f);
    GXSetCopyClear(lbl_803CBAD0, 0xFFFFFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    VISetBlack(FALSE);
}
