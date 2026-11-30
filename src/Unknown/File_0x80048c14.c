#include "mssbTypes.h"
#include "string.h"
#include "Dolphin/gx.h"

// 0x80048C14-0x80048EB8: one translation unit by its .data/.sdata/.sbss/.bss
// (docs/splits.md, 2026-11-21): the GX performance-counter overlay. It selects one
// GXPerf0 and one GXPerf1 counter, reads the GP/vertex-cache/pixel metrics once per frame and
// keeps their running minimum and maximum.

#define GX_PERF0_COUNT 35
#define GX_PERF1_COUNT 23
#define METRIC_COUNT 11
#define METRIC_RESET_FRAMES 300

typedef struct GXMetricStats {
    /* 0x00 */ u32 cur[METRIC_COUNT];
    /* 0x2C */ u32 min[METRIC_COUNT];
    /* 0x58 */ u32 max[METRIC_COUNT];
    /* 0x84 */ u32 _84;
} GXMetricStats; // size 0x88

GXPerf0 lbl_800FB4C8[GX_PERF0_COUNT] = {
    GX_PERF0_CLIP_VTX,
    GX_PERF0_CLIP_CLKS,
    GX_PERF0_XF_WAIT_IN,
    GX_PERF0_XF_WAIT_OUT,
    GX_PERF0_XF_XFRM_CLKS,
    GX_PERF0_XF_LIT_CLKS,
    GX_PERF0_XF_BOT_CLKS,
    GX_PERF0_XF_REGLD_CLKS,
    GX_PERF0_XF_REGRD_CLKS,
    GX_PERF0_CLIP_RATIO,
    GX_PERF0_TRIANGLES,
    GX_PERF0_TRIANGLES_CULLED,
    GX_PERF0_TRIANGLES_PASSED,
    GX_PERF0_TRIANGLES_SCISSORED,
    GX_PERF0_TRIANGLES_0TEX,
    GX_PERF0_TRIANGLES_1TEX,
    GX_PERF0_TRIANGLES_2TEX,
    GX_PERF0_TRIANGLES_3TEX,
    GX_PERF0_TRIANGLES_4TEX,
    GX_PERF0_TRIANGLES_5TEX,
    GX_PERF0_TRIANGLES_6TEX,
    GX_PERF0_TRIANGLES_7TEX,
    GX_PERF0_TRIANGLES_8TEX,
    GX_PERF0_TRIANGLES_0CLR,
    GX_PERF0_TRIANGLES_1CLR,
    GX_PERF0_TRIANGLES_2CLR,
    GX_PERF0_QUAD_0CVG,
    GX_PERF0_QUAD_NON0CVG,
    GX_PERF0_QUAD_1CVG,
    GX_PERF0_QUAD_2CVG,
    GX_PERF0_QUAD_3CVG,
    GX_PERF0_QUAD_4CVG,
    GX_PERF0_AVG_QUAD_CNT,
    GX_PERF0_CLOCKS,
    GX_PERF0_NONE,
};

GXPerf1 lbl_800FB554[GX_PERF1_COUNT] = {
    GX_PERF1_TEXELS,
    GX_PERF1_TX_IDLE,
    GX_PERF1_TX_REGS,
    GX_PERF1_TX_MEMSTALL,
    GX_PERF1_TC_CHECK1_2,
    GX_PERF1_TC_CHECK3_4,
    GX_PERF1_TC_CHECK5_6,
    GX_PERF1_TC_CHECK7_8,
    GX_PERF1_TC_MISS,
    GX_PERF1_VC_ELEMQ_FULL,
    GX_PERF1_VC_MISSQ_FULL,
    GX_PERF1_VC_MEMREQ_FULL,
    GX_PERF1_VC_STATUS7,
    GX_PERF1_VC_MISSREP_FULL,
    GX_PERF1_VC_STREAMBUF_LOW,
    GX_PERF1_VC_ALL_STALLS,
    GX_PERF1_VERTICES,
    GX_PERF1_FIFO_REQ,
    GX_PERF1_CALL_REQ,
    GX_PERF1_VC_MISS_REQ,
    GX_PERF1_CP_ALL_REQ,
    GX_PERF1_CLOCKS,
    GX_PERF1_NONE,
};

GXMetricStats lbl_802E4B28;
s32 lbl_803CB838 = 1;
__declspec(section ".sdata") s32 lbl_803CB83C[3] = { 0, 0, 0 };
volatile u32 lbl_803CBCE8[2];

void fn_80048C14(s32 enable) {
    lbl_803CBCE8[0] = enable;
}

void fn_80048C1C(void) {
    if (lbl_803CBCE8[0] == 0) {
        return;
    }
}

void fn_80048C28(void) {
    u32* p;
    int i;

    if (lbl_803CBCE8[0] != 0) {
        GXSetDrawSync(0xABCD);
        while (GXReadDrawSync() != 0xABCD) {
        }
        GXReadGPMetric(&lbl_802E4B28.cur[0], &lbl_802E4B28.cur[1]);
        GXReadVCacheMetric(&lbl_802E4B28.cur[2], &lbl_802E4B28.cur[3], &lbl_802E4B28.cur[4]);
        GXReadPixMetric(&lbl_802E4B28.cur[5], &lbl_802E4B28.cur[6], &lbl_802E4B28.cur[7],
                        &lbl_802E4B28.cur[8], &lbl_802E4B28.cur[9], &lbl_802E4B28.cur[10]);
        if (--lbl_803CB838 == 0) {
            memset(lbl_802E4B28.max, 0, sizeof(lbl_802E4B28.max));
            memset(lbl_802E4B28.min, 0xFF, sizeof(lbl_802E4B28.min));
            lbl_803CB838 = METRIC_RESET_FRAMES;
        }
        i = METRIC_COUNT;
        p = &lbl_802E4B28.cur[METRIC_COUNT];
        while (i-- != 0) {
            p--;
            if (p[METRIC_COUNT] > *p) {
                p[METRIC_COUNT] = *p;
            }
            if (p[METRIC_COUNT * 2] < *p) {
                p[METRIC_COUNT * 2] = *p;
            }
        }
    }
}

void fn_80048D4C(void) {
    if (lbl_803CBCE8[0] != 0) {
        GXSetGPMetric(lbl_800FB4C8[lbl_803CB83C[0]], lbl_800FB554[lbl_803CB83C[1]]);
        GXClearGPMetric();
        if (lbl_800FB4C8[lbl_803CB83C[0]] == GX_PERF0_CLOCKS) {
            GXReadGP0Metric();
        }
        if (lbl_800FB554[lbl_803CB83C[1]] == GX_PERF1_CLOCKS) {
            GXReadGP1Metric();
        }
        GXSetVCacheMetric(GX_VC_ALL);
        GXClearVCacheMetric();
        GXClearPixMetric();
    }
}

s32 fn_80048E00(s32 which, s32 value) {
    s32 count = (which != 0) ? GX_PERF1_COUNT : GX_PERF0_COUNT;

    if (value >= count) {
        value = 0;
    } else if (value < 0) {
        value = count - 1;
    }
    if (value != lbl_803CB83C[which]) {
        lbl_803CB83C[which] = value;
        memset(lbl_802E4B28.max, 0, sizeof(lbl_802E4B28.max));
        memset(lbl_802E4B28.min, 0xFF, sizeof(lbl_802E4B28.min));
        lbl_803CB838 = METRIC_RESET_FRAMES;
    }
    return value;
}

s32 fn_80048EA8(s32 which) {
    return lbl_803CB83C[which];
}
