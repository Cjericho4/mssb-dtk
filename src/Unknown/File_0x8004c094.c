#include "Unknown/File_0x8004c094.h"
#include "Dolphin/stl.h"
#include "Unknown/File_0x8001b728.h"
#include "Unknown/sub.h"

// 0x8004C094-0x8004C5F8: one translation unit by its .sdata and literal pool
// (docs/splits.md, 2026-11-21): spawnDust plus fn_8004C108, fn_8004C19C and
// fn_8004C510, which have no C yet.

void spawnDust(Vec* pos) {
    ParticleBurstParams params;
    ParticleBurstParams* p = &params;

    if (pos != NULL) {
        memcpy(p, lbl_803CB860, sizeof(ParticleBurstParams));
        p->texture = lbl_803CBD0C;
        p->unkC = 120000;
        p->unk10 = 60000;
        fn_80031CA4(pos, p);
    }
}


/* The footprint-dust data (lbl_800FC720): the default burst, four timing tables
 * (fixed-point 1/100000 frames) and three burst records. */
typedef struct FootDustData {
    /* 0x00 */ ParticleBurstParams base;
    /* 0x50 */ s32 phase[3];
    /* 0x5C */ s32 end[3];
    /* 0x68 */ s32 period[3];
    /* 0x74 */ s32 limit[3];
    /* 0x80 */ ParticleBurstParams effect[3];
} FootDustData; // size 0x170

extern FootDustData lbl_800FC720;
extern u8 lbl_800FC0FC[][3];
extern s16 lbl_800FBD80[];
extern u8 lbl_803CB864[8];
extern void fn_80062D94(void* obj, f32 frame);

#define COLOR_FROM_TABLE(idx) \
    (((u8)lbl_800FC0FC[idx][0] << 24) | ((u8)lbl_800FC0FC[idx][1] << 16) | ((u8)lbl_800FC0FC[idx][2] << 8))

void fn_8004C108(Vec* pos, u8 colorIndex) {
    ParticleBurstParams params;
    ParticleBurstParams* p = &params;

    if (pos != NULL) {
        memcpy(p, lbl_803CB860, sizeof(ParticleBurstParams));
        p->texture = lbl_803CBD0C;
        p->color = ((u8)lbl_803CB864[colorIndex * 3] << 24) | ((u8)lbl_803CB864[colorIndex * 3 + 1] << 16) | ((u8)lbl_803CB864[colorIndex * 3 + 2] << 8);
        fn_80031CA4(pos, p);
    }
}

void fn_8004C19C(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    FootDustData* d = &lbl_800FC720;
    s32* phase = d->phase;
    s32* end = d->end;
    s32* period = d->period;
    s32* limit = d->limit;
    u8* o = (u8*)obj;
    Vec v;
    f32 f;
    f32 endF;
    f32 phaseF;
    f32 periodF;
    s32 i;

    if (o[0x252] == 0x12) {
        if (arg1 == 0x48) {
            if (frame < (f32)limit[2] / 100000.0f) {
                o[0x25D] = 2;
            }
            endF = (f32)end[2] / 100000.0f;
            phaseF = (f32)phase[2] / 100000.0f;
            periodF = (f32)period[2] / 100000.0f;
            if (frame < endF) {
                f = frame - phaseF;
                if (f >= 0.0f) {
                    while (f >= periodF) {
                        f -= periodF;
                    }
                    if (0.0f == f) {
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = 0.0f;
                        getAnimationCollisionOffset((s8)o[0x254], 4, &v);
                        v.y = 0.0f;
                        d->effect[2].texture = lbl_803CBD0C;
                        d->effect[2].color = COLOR_FROM_TABLE(arg2);
                        fn_80031CA4(&v, &d->effect[2]);
                    }
                }
            }
        } else {
            if (frame >= (f32)limit[0] / 100000.0f && frame < (f32)limit[1] / 100000.0f) {
                o[0x25D] = 2;
            }
            for (i = 0; i < 2; i++) {
                endF = (f32)end[i] / 100000.0f;
                phaseF = (f32)phase[i] / 100000.0f;
                periodF = (f32)period[i] / 100000.0f;
                if (frame < endF) {
                    f = frame - phaseF;
                    if (f >= 0.0f) {
                        while (f >= periodF) {
                            f -= periodF;
                        }
                        if (0.0f == f) {
                            v.x = 0.0f;
                            v.y = 0.0f;
                            v.z = 0.0f;
                            getAnimationCollisionOffset((s8)o[0x254], 4, &v);
                            v.y = 0.0f;
                            d->effect[i].texture = lbl_803CBD0C;
                            d->effect[i].color = COLOR_FROM_TABLE(arg2);
                            fn_80031CA4(&v, &d->effect[i]);
                        }
                    }
                }
            }
        }
    }
}

void fn_8004C510(fn_80024C6C_s* obj, f32 frame, int colorIndex) {
    u8* o = (u8*)obj;
    Vec v;

    if (0.0f == frame) {
        fn_80062D94(obj, frame);
    } else if (frame == (f32)lbl_800FBD80[(s8)o[0x252]]) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        getAnimationCollisionOffset((s8)o[0x254], 4, &v);
        v.y = 0.0f;
        lbl_803CB860->texture = lbl_803CBD0C;
        lbl_803CB860->color = COLOR_FROM_TABLE(colorIndex);
        fn_80031CA4(&v, lbl_803CB860);
    }
}
