#include "Unknown/File_0x8000af1c.h"

extern f32 lbl_803CC428;
extern f32 lbl_803CC42C;
extern f32 lbl_803CC430;
extern f32 lbl_803CC434;
extern f32 lbl_803CC448;
extern f32 lbl_803CC44C;
extern f32 lbl_803CC450;
extern f32 lbl_803CC454;

#define FLD(T, p, off) (*(T*)((u8*)(p) + (off)))
#define LERP(T, off) ((f32)FLD(T, a, off) * s + (f32)FLD(T, b, off) * t)

typedef struct {
    u8 unk0 : 4;
    u8 useOffset : 1;
    u8 unk5 : 1;
    u8 axisY : 1;
    u8 unk7 : 1;
} AnimFlags;

#define FLAGS(p) (*(AnimFlags*)((u8*)(p) + 1))

static inline u32 blendColor(u8* ca, u8* cb, f32 s, f32 t) {
    union {
        u32 word;
        u8 byte[4];
    } color;

    if (*(u32*)ca != *(u32*)cb) {
        color.byte[0] = s * (f32)ca[0] + t * (f32)cb[0];
        color.byte[1] = s * (f32)ca[1] + t * (f32)cb[1];
        color.byte[2] = s * (f32)ca[2] + t * (f32)cb[2];
        color.byte[3] = s * (f32)ca[3] + t * (f32)cb[3];
        return color.word;
    }
    return *(u32*)ca;
}

u32 fn_8000AF1C(Mtx out, void* block, u8* a, u8* b, u8* colors, f32* offset, f32 t) {
    Mtx scale;
    Mtx trans;
    Mtx rot;
    Quaternion quat;
    f32 sc[2];
    f32 s;
    f32 pivotX;
    f32 pivotY;
    f32 angle;
    f32 sx;
    f32 sy;
    f32 sinA;
    f32 sinB;
    int i;
    u8* dst;

    pivotY = pivotX = lbl_803CC42C;
    s = lbl_803CC428 - t;

    if (FLD(s16, a, 0x14) ^ FLD(s16, b, 0x14)) {
        pivotX = LERP(s16, 0x14);
    } else if (FLD(s16, a, 0x14) != 0) {
        pivotX = (f32)FLD(s16, a, 0x14);
    }
    if (FLD(s16, a, 0x16) ^ FLD(s16, b, 0x16)) {
        pivotY = LERP(s16, 0x16);
    } else if (FLD(s16, a, 0x16) != 0) {
        pivotY = (f32)FLD(s16, a, 0x16);
    }

    PSMTXIdentity(scale);
    sx = ((f32)FLD(s16, a, 0x10) * lbl_803CC430) * s + ((f32)FLD(s16, b, 0x10) * lbl_803CC430) * t;
    scale[0][0] = sx;
    scale[0][3] = sx * -pivotX;
    sy = ((f32)FLD(s16, a, 0x12) * lbl_803CC430) * s + ((f32)FLD(s16, b, 0x12) * lbl_803CC430) * t;
    scale[1][1] = sy;
    scale[1][3] = sy * -pivotY;

    if (FLD(s16, a, 0xe) != FLD(s16, b, 0xe)) {
        angle = ((f32)FLD(s16, a, 0xe) / lbl_803CC434) * s + ((f32)FLD(s16, b, 0xe) / lbl_803CC434) * t;
    } else {
        angle = (f32)FLD(s16, a, 0xe) / lbl_803CC434;
    }

    if (angle != lbl_803CC42C) {
        angle = angle * lbl_803CC448;
        if (FLAGS(a).axisY != FLAGS(b).axisY) {
            angle = angle * lbl_803CC44C;
            fn_8000E764(sc, lbl_803CC450 * t);
            sinA = sc[FLAGS(a).axisY];
            sinB = sc[FLAGS(b).axisY];
            fn_8000E764(sc, lbl_803CC454 * angle);
            quat.x = lbl_803CC42C;
            quat.y = sinA * sc[0];
            quat.z = sinB * sc[0];
            quat.w = sc[1];
            PSMTXQuat(rot, &quat);
        } else if (FLAGS(a).axisY) {
            PSMTXRotRad(rot, 'Y', lbl_803CC454 * angle);
        } else {
            PSMTXRotRad(rot, 'Z', lbl_803CC454 * angle);
        }
        PSMTXConcat(rot, scale, scale);
    }

    PSMTXTrans(trans, pivotX, pivotY, lbl_803CC42C);
    if (FLAGS(a).useOffset) {
        trans[0][3] = trans[0][3] + offset[0];
        trans[1][3] = trans[1][3] + offset[1];
    } else if (FLD(s16, a, 4) != FLD(s16, b, 4) || FLD(s16, a, 6) != FLD(s16, b, 6)) {
        trans[0][3] = trans[0][3] + LERP(s16, 4);
        trans[1][3] = trans[1][3] + LERP(s16, 6);
    } else {
        trans[0][3] = trans[0][3] + (f32)FLD(s16, a, 4);
        trans[1][3] = trans[1][3] + (f32)FLD(s16, a, 6);
    }
    PSMTXConcat(trans, scale, out);

    dst = (u8*)block;
    for (i = 0; i < 4; i++) {
        s16* pa = (s16*)(a + 0x18) + i * 2;
        s16* pb = (s16*)(b + 0x18) + i * 2;
        s32* pd = (s32*)dst + i * 2;
        if (*(u32*)pa != *(u32*)pb) {
            pd[0] = (f32)pa[0] * s + (f32)pb[0] * t;
            pd[1] = (f32)pa[1] * s + (f32)pb[1] * t;
        } else {
            pd[0] = pa[0];
            pd[1] = pa[1];
        }
    }

    if ((FLD(u8, a, 0) & 0xf) == 3) {
        f32 v;
        if (FLD(u16, a, 0x18) != FLD(u16, b, 0x18)) {
            v = LERP(u16, 0x18);
        } else {
            v = (f32)FLD(u16, a, 0x18);
        }
        FLD(f32, dst, 0x30) = v;

        if (FLD(u16, a, 0x1a) != FLD(u16, b, 0x1a)) {
            v = LERP(u16, 0x1a);
        } else {
            v = (f32)FLD(u16, a, 0x1a);
        }
        FLD(u16, dst, 0x34) = v;

        if (FLD(u8, a, 0x26) != FLD(u8, b, 0x26)) {
            v = LERP(u8, 0x26);
        } else {
            v = (f32)FLD(u8, a, 0x26);
        }
        FLD(u8, dst, 0x36) = v;

        if (FLD(u32, a, 0x1c) != FLD(u32, b, 0x1c)) {
            v = LERP(u32, 0x1c);
        } else {
            v = (f32)FLD(u32, a, 0x1c);
        }
        FLD(u32, dst, 0x20) = v;

        if (FLD(u32, a, 0x20) != FLD(u32, b, 0x20)) {
            v = LERP(u32, 0x20);
        } else {
            v = (f32)FLD(u32, a, 0x20);
        }
        FLD(u32, dst, 0x24) = v;
    } else if ((FLD(u8, a, 0) & 0xf) != 2) {
        u32 c = blendColor(a + 8, b + 8, s, t);
        FLD(u32, dst, 0x2c) = c;
        FLD(u32, dst, 0x28) = c;
        FLD(u32, dst, 0x24) = c;
        FLD(u32, dst, 0x20) = c;
    } else {
        for (i = 0; i < 4; i++) {
            FLD(u32, dst, 0x20 + i * 4) = blendColor(colors + (FLD(u16, a, 2) << 4) + i * 4 + 4,
                                                     colors + (FLD(u16, b, 2) << 4) + i * 4 + 4, s, t);
        }
    }

    return angle != lbl_803CC42C;
}
