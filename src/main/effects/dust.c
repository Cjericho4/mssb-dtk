#include "main/effects/dust.h"
#include "Dolphin/stl.h"
#include "main/model/File_0x8001b728.h"
#include "main/system/sub.h"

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


/* The footprint-dust data: the default burst, four timing tables (fixed point, 1/100000 frame; entries 0 and 1
 * are the two feet of animation 0x12, entry 2 the single burst of its 0x48 variant) and three burst records. */
ParticleBurstParams lbl_800FC720 = {
    NULL, 4, 20, 80000, 30000, { 78000, 60, 10, 109000, 101000, 0, 40, 0xC35000, 0, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 },
};
s32 lbl_800FC770[3] = { 500000, 2050000, 200000 };   // phase
s32 lbl_800FC77C[3] = { 1100000, 2300000, 500000 };  // end
s32 lbl_800FC788[3] = { 450000, 400000, 400000 };    // period
s32 lbl_800FC794[3] = { 1100000, 2400000, 600000 };  // limit
ParticleBurstParams lbl_800FC7A0[3] = {
    { NULL, 4, 20, 60000, 20000, { 88000, 28, 4, 109000, 101000, 0, 128, 0x9A1D20, 0, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } },
    { NULL, 4, 20, 60000, 20000, { 88000, 28, 4, 109000, 101000, 0, 128, 0x9A1D20, 0, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } },
    { NULL, 4, 20, 60000, 20000, { 88000, 28, 4, 109000, 101000, 0, 128, 0x9A1D20, 0, 0, 0 }, 0xFFFFFF00, { 0, 75000, 0 } },
};

ParticleBurstParams* lbl_803CB860 = &lbl_800FC720;
/* Dust colours (RGB) by colour index. */
__declspec(section ".sdata") u8 lbl_803CB864[4][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xB6, 0x64 } };

extern u8 lbl_800FC0FC[][3];
extern s16 lbl_800FBD80[];
extern void fn_80062D94(u8* obj);

#define COLOR_FROM_TABLE(idx) \
    (((u8)lbl_800FC0FC[idx][0] << 24) | ((u8)lbl_800FC0FC[idx][1] << 16) | ((u8)lbl_800FC0FC[idx][2] << 8))

void fn_8004C108(Vec* pos, u8 colorIndex) {
    ParticleBurstParams params;
    ParticleBurstParams* p = &params;

    if (pos != NULL) {
        memcpy(p, lbl_803CB860, sizeof(ParticleBurstParams));
        p->texture = lbl_803CBD0C;
        p->color = ((u8)lbl_803CB864[colorIndex][0] << 24) | ((u8)lbl_803CB864[colorIndex][1] << 16) | ((u8)lbl_803CB864[colorIndex][2] << 8);
        fn_80031CA4(pos, p);
    }
}

void fn_8004C19C(fn_80024C6C_s* obj, int arg1, int arg2, f32 frame) {
    u8* o = (u8*)obj;
    Vec v;
    f32 periodF;
    f32 f;
    f32 endF;
    f32 phaseF;
    s32 i;

    if (obj->_252 == 0x12) {
        if (arg1 == 0x48) {
            if (frame < (f32)lbl_800FC794[2] / 100000.0f) {
                o[0x25D] = 2;
            }
            endF = (f32)lbl_800FC77C[2] / 100000.0f;
            phaseF = (f32)lbl_800FC770[2] / 100000.0f;
            periodF = (f32)lbl_800FC788[2] / 100000.0f;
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
                        getAnimationCollisionOffset(obj->_254, 4, &v);
                        v.y = 0.0f;
                        lbl_800FC7A0[2].texture = lbl_803CBD0C;
                        lbl_800FC7A0[2].color = COLOR_FROM_TABLE(arg2);
                        fn_80031CA4(&v, &lbl_800FC7A0[2]);
                    }
                }
            }
        } else {
            if (frame >= (f32)lbl_800FC794[0] / 100000.0f && frame < (f32)lbl_800FC794[1] / 100000.0f) {
                o[0x25D] = 2;
            }
            for (i = 0; i < 2; i++) {
                phaseF = (f32)lbl_800FC770[i] / 100000.0f;
                periodF = (f32)lbl_800FC788[i] / 100000.0f;
                endF = (f32)lbl_800FC77C[i] / 100000.0f;
                if (frame >= endF) {
                    continue;
                }
                f = frame - phaseF;
                if (f >= 0.0f) {
                    while (f >= periodF) {
                        f -= periodF;
                    }
                    if (0.0f == f) {
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = 0.0f;
                        getAnimationCollisionOffset(obj->_254, 4, &v);
                        v.y = 0.0f;
                        lbl_800FC7A0[i].texture = lbl_803CBD0C;
                        lbl_800FC7A0[i].color = COLOR_FROM_TABLE(arg2);
                        fn_80031CA4(&v, &lbl_800FC7A0[i]);
                    }
                }
            }
        }
    }
}

void fn_8004C510(fn_80024C6C_s* obj, int arg1, int colorIndex, f32 frame) {
    u8* o = (u8*)obj;
    Vec v;

    if (0.0f == frame) {
        fn_80062D94((u8*)obj);
    } else if (frame == (f32)lbl_800FBD80[(s8)o[0x252]]) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        getAnimationCollisionOffset(obj->_254, 4, &v);
        v.y = 0.0f;
        lbl_803CB860->texture = lbl_803CBD0C;
        lbl_803CB860->color = COLOR_FROM_TABLE(colorIndex);
        fn_80031CA4(&v, lbl_803CB860);
    }
}
