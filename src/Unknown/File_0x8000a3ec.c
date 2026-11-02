#include "Unknown/File_0x8000a3ec.h"

extern f32 lbl_803CC428;
extern f32 lbl_803CC42C;
extern f32 lbl_803CC430;
extern f32 lbl_803CC434;
extern f32 lbl_803CC438;

#define FLD(T, p, off) (*(T*)((u8*)(p) + (off)))
#define LERP(T, off) ((f32)FLD(T, a, off) * s + (f32)FLD(T, b, off) * t)
#define LERP_ST(T, off) (s * (f32)FLD(T, a, off) + t * (f32)FLD(T, b, off))

typedef struct {
    u8 unk0 : 3;
    u8 useOffset : 1;
    u8 unk4 : 1;
    u8 wideStride : 1;
    u8 unk6 : 2;
} TransformFlags;

#define FLAGS(p) (*(TransformFlags*)((u8*)(p) + 8))

u32 fn_8000A3EC(Mtx out, Mtx frameOut, u8* a, u8* b, Vec* offset, f32 t, f32 z) {
    Mtx rot;
    Mtx scale;
    Mtx trans;
    union {
        u32 word;
        u8 byte[4];
    } color;
    f32 s;
    f32 pivotX;
    f32 pivotY;
    u32 changed;
    int i;
    int j;
    int k;
    int stride;
    u8* pa;
    u8* pb;
    u8* ca;
    u8* cb;
    s16* ea;
    s16* eb;
    u8* dst;
    f32 v;

    s = lbl_803CC428 - t;
    pivotX = lbl_803CC42C;
    pivotY = lbl_803CC42C;
    dst = (u8*)frameOut;

    if (FLD(u8, a, 4) == 2) {
        if (FLD(u16, a, 0x1c) != FLD(u8, b, 0x28)) {
            v = LERP(u8, 0x28);
        } else {
            v = (f32)FLD(u8, a, 0x28);
        }
        FLD(f32, dst, 0x30) = v;

        if (FLD(u16, a, 0x1e) != FLD(u16, b, 0x1e)) {
            v = LERP(u16, 0x1e);
        } else {
            v = (f32)FLD(u16, a, 0x1e);
        }
        FLD(s16, dst, 0x34) = v;

        if (FLD(u8, a, 0x2a) != FLD(u8, b, 0x2a)) {
            v = LERP(u8, 0x2a);
        } else {
            v = (f32)FLD(u8, a, 0x2a);
        }
        FLD(u8, dst, 0x36) = v;

        if (FLD(u32, a, 0x20) != FLD(u32, b, 0x20)) {
            FLD(u8, dst, 0x20) = LERP_ST(u8, 0x20);
            FLD(u8, dst, 0x21) = LERP_ST(u8, 0x21);
            FLD(u8, dst, 0x22) = LERP_ST(u8, 0x22);
            FLD(u8, dst, 0x23) = LERP_ST(u8, 0x23);
        } else {
            FLD(u32, dst, 0x20) = FLD(u32, a, 0x20);
        }

        if (FLD(u32, a, 0x24) != FLD(u32, b, 0x24)) {
            FLD(u8, dst, 0x24) = LERP_ST(u8, 0x24);
            FLD(u8, dst, 0x25) = LERP_ST(u8, 0x25);
            FLD(u8, dst, 0x26) = LERP_ST(u8, 0x26);
            FLD(u8, dst, 0x27) = LERP_ST(u8, 0x27);
        } else {
            FLD(u32, dst, 0x24) = FLD(u32, a, 0x24);
        }
        ea = (s16*)(a + 0x2c);
        eb = (s16*)(b + 0x2c);
    } else {
        FLD(s32, dst, 0x00) = LERP(s16, 0x40);
        FLD(s32, dst, 0x04) = LERP(s16, 0x42);
        FLD(s32, dst, 0x08) = LERP(s16, 0x44);
        FLD(s32, dst, 0x0c) = LERP(s16, 0x46);
        FLD(s32, dst, 0x10) = LERP(s16, 0x48);
        FLD(s32, dst, 0x14) = LERP(s16, 0x4a);
        FLD(s32, dst, 0x18) = LERP(s16, 0x4c);
        FLD(s32, dst, 0x1c) = LERP(s16, 0x4e);

        stride = (FLAGS(a).wideStride | FLAGS(b).wideStride) << 2;
        pa = a;
        pb = b;
        for (i = 0; i < 4; i++) {
            ca = pa + 0x1c;
            cb = pb + 0x1c;
            for (j = 3; j >= 0; j--) {
                if (ca[j] != cb[j]) {
                    color.byte[j] = (f32)ca[j] * s + (f32)cb[j] * t;
                } else {
                    color.byte[j] = ca[j];
                }
                if (FLD(u8, a, 5) == 2 && j <= 2) {
                    color.byte[j] = color.byte[j] * color.byte[3] / 255;
                }
            }
            FLD(u32, dst, 0x20) = color.word;
            pa += stride;
            pb += stride;
            dst += 4;
        }
        ea = (s16*)(a + 0x2c);
        eb = (s16*)(b + 0x2c);
    }

    if (FLD(s16, a, 0x10) ^ FLD(s16, b, 0x10)) {
        pivotX = LERP(s16, 0x10);
    } else if (FLD(s16, a, 0x10) != 0) {
        pivotX = (f32)FLD(s16, a, 0x10);
    }
    if (FLD(s16, a, 0x12) ^ FLD(s16, b, 0x12)) {
        pivotY = LERP(s16, 0x12);
    } else if (FLD(s16, a, 0x12) != 0) {
        pivotY = (f32)FLD(s16, a, 0x12);
    }

    PSMTXTrans(trans, -pivotX, -pivotY, lbl_803CC42C);
    PSMTXScale(scale,
               ((f32)FLD(s16, a, 0xc) * lbl_803CC430) * s + ((f32)FLD(s16, b, 0xc) * lbl_803CC430) * t,
               ((f32)FLD(s16, a, 0xe) * lbl_803CC430) * s + ((f32)FLD(s16, b, 0xe) * lbl_803CC430) * t,
               lbl_803CC428);
    PSMTXConcat(scale, trans, scale);

    changed = 0;
    for (k = 3; k-- != 0;) {
        v = s * ((f32)ea[k] / lbl_803CC434) + t * ((f32)eb[k] / lbl_803CC434);
        changed |= (v != lbl_803CC42C);
        if (v != lbl_803CC42C) {
            v = v * lbl_803CC438;
            switch (k) {
            case 0:
                PSMTXRotRad(rot, 'X', v);
                break;
            case 1:
                PSMTXRotRad(rot, 'Y', v);
                break;
            case 2:
                PSMTXRotRad(rot, 'Z', v);
                break;
            }
            PSMTXConcat(rot, scale, scale);
        }
    }

    PSMTXTrans(trans, pivotX, pivotY, lbl_803CC42C);
    if (FLAGS(a).useOffset) {
        trans[0][3] = trans[0][3] + offset->x;
        trans[1][3] = trans[1][3] + offset->y;
    } else {
        trans[0][3] = trans[0][3] + LERP(s16, 0x14);
        trans[1][3] = trans[1][3] + LERP(s16, 0x16);
    }
    trans[2][3] = z;
    PSMTXConcat(trans, scale, out);
    return changed;
}
