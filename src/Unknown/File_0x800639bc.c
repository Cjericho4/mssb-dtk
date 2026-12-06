#include "Unknown/File_0x80064344.h"
#include "Unknown/File_0x8004c094.h"
#include "Dolphin/mtx.h"
#include "string.h"
#include "Unknown/File_0x80064430.h"
#include "Unknown/File_0x8001b728.h"
#include "Unknown/File_0x800527c4.h"
#include "HugeAnimStruct.h"

// 0x800639BC-0x80064534: one translation unit by its literal pool and .data
// (docs/splits.md, 2026-11-21): fn_800639BC (no C yet) plus the former
// File_0x80064344.c and File_0x80064430.c.

/* .data: two 12-entry lists of animation ids (last two of each are padding),
 * then the effect template. */
s8 lbl_80108D30[12] = { -1, 7, 8, 13, 15, 28, 29, 30, 31, 32, 0, 0 };
s8 lbl_80108D3C[12] = { -1, 7, 8, 13, 15, 28, 29, 30, 31, 32, 0, 0 };

EffectSpawnParams lbl_80108D48 = {
    NULL,
    {9, 4, 30, 15},
    {0.6f, 1.4f, 0.6f, 1.2f, 1.2f, 2.0f},
    {0, 255, 0},
    0.02f,
    {0x00, 0x00, 0x00, 0x00, 0x43, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x5A, 0x00, 0x00, 0x00, 0x32},
    {0.0f, 2.0f, 2.8f},
    {0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xC8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0E},
};

f32 lbl_803CB898 = 1.0f;
f32 lbl_803CB89C = 1.5f;
f32 lbl_803CB8A0 = 0.7f;
f32 lbl_803CB8A4 = 0.7f;
f32 lbl_803CB8A8 = 1.0f;
f32 lbl_803CB8AC = 0.5f;
f32 lbl_803CB8B0 = 0.25f;
f32 lbl_803CB8B4 = 0.35f;
f32 lbl_803CB8B8 = 0.1f;
s8 lbl_803CB8BC[8] = {-1, 2, 9, 10, 11, 0, 0, 0};
s8 lbl_803CB8C4[1] = {-1};
s8 lbl_803CB8C8[8] = {-1, 14, 37, 0, 0, 0, 0, 0};

/* Per-fielder water-splash state: last sampled foot positions, a spawn
 * counter and the previous action flags. */
typedef struct {
    /* 0x00 */ Vec footA;
    /* 0x0C */ Vec footB;
    /* 0x18 */ u32 counter;
    /* 0x1C */ u8 flags;
    /* 0x1D */ u8 _1D[3];
} FielderSplash; // size 0x20

extern FielderSplash lbl_802E4BC0[];

#define spawnPuff(pos, count, size, height)              \
    do {                                                 \
        EffectSpawnParams params;                        \
        memcpy(&params, &lbl_80108D48, sizeof(params));  \
        params.texture = lbl_803CBD0C;                   \
        params.unk14[0] *= (height);                     \
        params.unk14[1] *= (height);                     \
        params.unk14[2] *= (height);                     \
        params.unk14[3] *= (height);                     \
        params.unk14[4] *= (height);                     \
        params.unk14[5] *= (height);                     \
        params.unk38 *= (height);                        \
        params.unk54[0] *= (size);                       \
        params.unk54[1] *= (size);                       \
        params.unk54[2] *= (size);                       \
        fn_8002B7F8((pos), &params, (count));            \
    } while (0)

u8 fn_800639BC(s8 index, Vec* currentPos, Vec* prevFramePos) {
    int fielderIndex = index;
    FielderSplash* splash = &lbl_802E4BC0[fielderIndex];
    u8 ret = 0;
    u8* obj = hugeAnimStruct.objects[fielderIndex];
    f32 sizeScale;
    f32 heightScale;
    f32 threshold;
    Vec diff;
    Vec offset;
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((s8)obj[0x252] == lbl_803CB8C8[i]) {
            return 0;
        }
    }
    if (!isWorldPosOnScreen((Vec*)(obj + 0x34))) {
        return 0;
    }

    sizeScale = lbl_803CB898;
    heightScale = lbl_803CB8A4;
    for (i = 0; i < 5; i++) {
        if ((s8)obj[0x252] == lbl_803CB8BC[i]) {
            sizeScale = lbl_803CB89C;
            heightScale = lbl_803CB8A8;
        }
    }
    for (i = 0; i < 10; i++) {
        if ((s8)obj[0x252] == lbl_80108D30[i]) {
            sizeScale = lbl_803CB8A0;
            heightScale = lbl_803CB8AC;
        }
    }

    PSVECSubtract(currentPos, prevFramePos, &diff);
    if (!PSVECMag(&diff)) {
        if (splash->counter == 0) {
            offset.x = offset.y = offset.z = 0.0f;
            if (getAnimationCollisionOffset(fielderIndex, 0x23, &offset)) {
                offset.y = 0.0f;
                spawnPuff(&offset, 0, sizeScale, 0.0f);
            }
            offset.x = offset.y = offset.z = 0.0f;
            if (getAnimationCollisionOffset(fielderIndex, 0x1F, &offset)) {
                offset.y = 0.0f;
                spawnPuff(&offset, 0, sizeScale, 0.0f);
            }
            ret = 1;
            splash->counter++;
        } else if (splash->counter >= 15) {
            splash->counter = 0;
        } else {
            splash->counter++;
        }
    } else if ((s8)obj[0x252] == 0xD || ((s8)obj[0x252] >= 0x1D && (s8)obj[0x252] <= 0x20)) {
        threshold = lbl_803CB8B0;
        for (i = 0; i < 1; i++) {
            if ((s8)obj[0x252] == lbl_803CB8C4[i]) {
                threshold = lbl_803CB8B4;
            }
        }
        for (i = 0; i < 10; i++) {
            if ((s8)obj[0x252] == lbl_80108D3C[i]) {
                threshold = lbl_803CB8B8;
            }
        }
        splash->counter = 0;
        offset.x = offset.y = offset.z = 0.0f;
        if (getAnimationCollisionOffset(fielderIndex, 0x23, &offset)) {
            if (offset.y >= -threshold && splash->footA.y < -threshold) {
                offset.y = 0.0f;
                spawnPuff(&offset, 1, sizeScale, heightScale);
                ret = 3;
            }
            splash->footA = offset;
        }
        offset.x = offset.y = offset.z = 0.0f;
        if (getAnimationCollisionOffset(fielderIndex, 0x1F, &offset)) {
            if (offset.y >= -threshold && splash->footB.y < -threshold) {
                offset.y = 0.0f;
                spawnPuff(&offset, 1, sizeScale, heightScale);
                ret = 3;
            }
            splash->footB = offset;
        }
    } else {
        offset.x = offset.y = offset.z = 0.0f;
        if ((splash->flags & 4) && !(obj[0x276] & 4)) {
            getAnimationCollisionOffset(fielderIndex, 0x23, &offset);
            offset.y = 0.0f;
            spawnPuff(&offset, 1, sizeScale, heightScale);
            ret = 3;
        }
        offset.x = offset.y = offset.z = 0.0f;
        if ((splash->flags & 2) && !(obj[0x276] & 2)) {
            getAnimationCollisionOffset(fielderIndex, 0x1F, &offset);
            offset.y = 0.0f;
            spawnPuff(&offset, 1, sizeScale, heightScale);
            ret = 3;
        }
        splash->flags = obj[0x276];
    }
    return ret;
}

void handleBallRollInWater(Vec* pos, Vec* vel) {
    f32 scale = 3.0f * PSVECMag(vel);
    EffectSpawnParams params;

    memcpy(&params, &lbl_80108D48, sizeof(params));
    params.texture = lbl_803CBD0C;
    params.unk14[0] *= scale;
    params.unk14[1] *= scale;
    params.unk14[2] *= scale;
    params.unk14[3] *= scale;
    params.unk14[4] *= scale;
    params.unk14[5] *= scale;
    params.unk38 *= scale;
    params.unk54[0] *= scale;
    params.unk54[1] *= scale;
    params.unk54[2] *= scale;
    fn_8002B7F8(pos, &params, 1);
}

void spawnDustPuff(Vec* pos, int type, f32 size, f32 height) {
    EffectSpawnParams params;

    memcpy(&params, &lbl_80108D48, sizeof(params));
    params.texture = lbl_803CBD0C;
    params.unk14[0] *= height;
    params.unk14[1] *= height;
    params.unk14[2] *= height;
    params.unk14[3] *= height;
    params.unk14[4] *= height;
    params.unk14[5] *= height;
    params.unk38 *= height;
    params.unk54[0] *= size;
    params.unk54[1] *= size;
    params.unk54[2] *= size;
    fn_8002B7F8(pos, &params, type);
}
