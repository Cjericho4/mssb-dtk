#include "Unknown/File_0x8000a0ac.h"
#include "Unknown/File_0x80009e94.h"
#include "Unknown/File_0x8000ba3c.h"
#include "Dolphin/mtx.h"

void fn_8000E764(f32 angle, f32 *out);

/* One flag byte of a UI keyframe record, MSB first (the game tests these as single-bit fields). */
typedef struct UIFlagByte {
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 bit5 : 1;
    u8 bit4 : 1;
    u8 bit3 : 1;
    u8 bit2 : 1;
    u8 bit1 : 1;
    u8 bit0 : 1;
} UIFlagByte;

#define UI_FLAGS(rec, off) ((UIFlagByte *)((rec) + (off)))

/* A record byte split into two 4-bit fields. */
typedef struct UINibbleByte {
    u8 hi : 4;
    u8 lo : 4;
} UINibbleByte;

#define UI_NIBBLES(rec, off) ((UINibbleByte *)((rec) + (off)))

void fn_8000A0AC(void *out, f32 t, u8 *a, u8 *b) {
    InterpPoint pts[4];
    s16 *handles[2];

    if (a[4] == 2) {
        handles[0] = (s16 *)(a + 0x34);
        handles[1] = (s16 *)(b + 0x34);
    } else {
        handles[0] = (s16 *)(a + 0x34);
        handles[1] = (s16 *)(b + 0x34);
    }

    pts[0].x = *(s16 *)(a + 0x14);
    pts[0].y = *(s16 *)(a + 0x16);
    pts[1].x = handles[0][2];
    pts[1].y = handles[0][3];
    pts[2].x = handles[1][0];
    pts[2].y = handles[1][1];
    pts[3].x = *(s16 *)(b + 0x14);
    pts[3].y = *(s16 *)(b + 0x16);
    BezierInterpolate((Vec2f *)out, (Vec2f *)&pts[0], (Vec2f *)&pts[1], (Vec2f *)&pts[2], (Vec2f *)&pts[3], t);
}

void interpolatePointsBezier_Vec2s(void *dst, s16 *p0, s16 *p1, s16 *p2, s16 *p3, u32 mode, f32 t) {
    InterpPoint pts[10];

    pts[0].x = p0[2];
    pts[0].y = p0[3];
    pts[3].x = p1[2];
    pts[3].y = p1[3];
    pts[6].x = p2[2];
    pts[6].y = p2[3];
    pts[9].x = p3[2];
    pts[9].y = p3[3];

    if (mode == 0) {
        interpolatePointsUnknown(3, pts, TRUE, FALSE);
        BezierInterpolate(dst, (Vec2f*)&pts[0], (Vec2f*)&pts[1], (Vec2f*)&pts[2], (Vec2f*)&pts[3], t);
    } else if (mode == 1) {
        interpolatePointsUnknown(3, pts, TRUE, FALSE);
        interpolatePointsUnknown(6, pts, FALSE, TRUE);
        BezierInterpolate(dst, (Vec2f*)&pts[3], (Vec2f*)&pts[4], (Vec2f*)&pts[5], (Vec2f*)&pts[6], t);
    } else {
        interpolatePointsUnknown(6, pts, FALSE, TRUE);
        BezierInterpolate(dst, (Vec2f*)&pts[6], (Vec2f*)&pts[7], (Vec2f*)&pts[8], (Vec2f*)&pts[9], t);
    }
}

#define UI_BLEND_U8(a, b) ((u8)(inv * (f32)(a) + t * (f32)(b)))

u32 fn_8000A3EC(Mtx dest, Mtx outBuf, u8 *c, u8 *d, void *ctx, f32 t, f32 s) {
    u8 *out = (u8 *)outBuf;
    Mtx trans;
    Mtx scale;
    Mtx rot;
    union {
        u8 rgba[4];
        u32 color;
    } tmp;
    f32 inv = 1.0f - t;
    f32 tx = 0.0f;
    f32 ty = 0.0f;
    u8 *channels;
    u8 *rowC;
    u8 *rowD;
    u8 *cc;
    u8 *dd;
    s32 i;
    int k;
    s32 stride;
    u32 changed;
    f32 angle;

    if (c[4] == 2) {
        *(f32 *)(out + 0x30) = (*(u16 *)(c + 0x1C) != d[0x28]) ? (f32)c[0x28] * inv + (f32)d[0x28] * t : (f32)c[0x28];
        *(s16 *)(out + 0x34) = (*(u16 *)(c + 0x1E) != *(u16 *)(d + 0x1E))
                                   ? (f32)*(u16 *)(c + 0x1E) * inv + (f32)*(u16 *)(d + 0x1E) * t
                                   : (f32)*(u16 *)(c + 0x1E);
        out[0x36] = (c[0x2A] != d[0x2A]) ? (f32)c[0x2A] * inv + (f32)d[0x2A] * t : (f32)c[0x2A];
        if (*(u32 *)(c + 0x20) != *(u32 *)(d + 0x20)) {
            out[0x20] = UI_BLEND_U8(c[0x20], d[0x20]);
            out[0x21] = UI_BLEND_U8(c[0x21], d[0x21]);
            out[0x22] = UI_BLEND_U8(c[0x22], d[0x22]);
            out[0x23] = UI_BLEND_U8(c[0x23], d[0x23]);
        } else {
            *(u32 *)(out + 0x20) = *(u32 *)(c + 0x20);
        }
        if (*(u32 *)(c + 0x24) != *(u32 *)(d + 0x24)) {
            out[0x24] = UI_BLEND_U8(c[0x24], d[0x24]);
            out[0x25] = UI_BLEND_U8(c[0x25], d[0x25]);
            out[0x26] = UI_BLEND_U8(c[0x26], d[0x26]);
            out[0x27] = UI_BLEND_U8(c[0x27], d[0x27]);
        } else {
            *(u32 *)(out + 0x24) = *(u32 *)(c + 0x24);
        }
        cc = c + 0x2C;
        dd = d + 0x2C;
    } else {
        for (i = 0; i < 8; i++) {
            *(s32 *)(out + i * 4) = (s32)((f32) * (s16 *)(c + 0x40 + i * 2) * inv + (f32) * (s16 *)(d + 0x40 + i * 2) * t);
        }
        cc = c;
        dd = d;
        stride = (UI_FLAGS(c, 8)->bit2 | UI_FLAGS(d, 8)->bit2) << 2;
        for (i = 0; i < 4; i++) {
            channels = tmp.rgba;
            rowC = cc + 0x1C;
            rowD = dd + 0x1C;

            for (k = 3; k >= 0; k--) {
                if (rowC[k] != rowD[k]) {
                    channels[k] = (u8)((f32)rowC[k] * inv + (f32)rowD[k] * t);
                } else {
                    channels[k] = rowC[k];
                }
                if (c[5] == 2 && k <= 2) {
                    channels[k] = channels[3] * channels[k] / 255;
                }
            }
            *(u32 *)(out + 0x20 + i * 4) = tmp.color;
            cc += stride;
            dd += stride;
        }
        cc = c + 0x2C;
        dd = d + 0x2C;
    }

    if ((*(s16 *)(c + 0x10) ^ *(s16 *)(d + 0x10)) != 0) {
        tx = (f32)*(s16 *)(c + 0x10) * inv + (f32)*(s16 *)(d + 0x10) * t;
    } else if (*(s16 *)(c + 0x10) != 0) {
        tx = *(s16 *)(c + 0x10);
    }
    if ((*(s16 *)(c + 0x12) ^ *(s16 *)(d + 0x12)) != 0) {
        ty = (f32)*(s16 *)(c + 0x12) * inv + (f32)*(s16 *)(d + 0x12) * t;
    } else if (*(s16 *)(c + 0x12) != 0) {
        ty = *(s16 *)(c + 0x12);
    }

    PSMTXTrans(trans, -tx, -ty, 0.0f);
    PSMTXScale(scale, ((f32)*(s16 *)(c + 0xC) / 1024.0f) * inv + ((f32)*(s16 *)(d + 0xC) / 1024.0f) * t,
               ((f32)*(s16 *)(c + 0xE) / 1024.0f) * inv + ((f32)*(s16 *)(d + 0xE) / 1024.0f) * t, 1.0f);
    PSMTXConcat(scale, trans, scale);

    changed = 0;
    i = 3;
    while (i-- != 0) {
        angle = inv * ((f32)*(s16 *)(cc + i * 2) / 4096.0f) + t * ((f32)*(s16 *)(dd + i * 2) / 4096.0f);
        changed |= !!angle;
        if (angle) {
            angle *= 6.2831855f;
            switch (i) {
            case 0:
                PSMTXRotRad(rot, 'X', angle);
                break;
            case 1:
                PSMTXRotRad(rot, 'Y', angle);
                break;
            case 2:
                PSMTXRotRad(rot, 'Z', angle);
                break;
            }
            PSMTXConcat(rot, scale, scale);
        }
    }

    PSMTXTrans(trans, tx, ty, 0.0f);
    if (UI_FLAGS(c, 8)->bit4) {
        trans[0][3] += ((f32 *)ctx)[0];
        trans[1][3] += ((f32 *)ctx)[1];
    } else {
        trans[0][3] += (f32)*(s16 *)(c + 0x14) * inv + (f32)*(s16 *)(d + 0x14) * t;
        trans[1][3] += (f32)*(s16 *)(c + 0x16) * inv + (f32)*(s16 *)(d + 0x16) * t;
    }
    trans[2][3] = s;
    PSMTXConcat(trans, scale, dest);
    return changed;
}

#define UI_BLEND_S16(a, b) ((f32)(a) * inv + (f32)(b) * t)

u32 fn_8000AF1C(Mtx dest, u8 *out, u8 *c, u8 *d, u8 *block, f32 *ctx, f32 t) {
    Mtx m3;
    Mtx m1;
    Mtx m2;
    f32 sc[4];
    Quaternion quat;
    u8 tmp[4];
    f32 inv = 1.0f - t;
    f32 angle;
    f32 tx = 0.0f;
    f32 ty = 0.0f;
    f32 qc;
    f32 qd;
    s32 i;
    u8 *cc;
    u8 *dd;
    s32 *offsets;
    u8 *rowC;
    u8 *rowD;
    u32 color;

    if ((*(s16 *)(c + 0x14) ^ *(s16 *)(d + 0x14)) != 0) {
        tx = UI_BLEND_S16(*(s16 *)(c + 0x14), *(s16 *)(d + 0x14));
    } else if (*(s16 *)(c + 0x14) != 0) {
        tx = *(s16 *)(c + 0x14);
    }
    if ((*(s16 *)(c + 0x16) ^ *(s16 *)(d + 0x16)) != 0) {
        ty = UI_BLEND_S16(*(s16 *)(c + 0x16), *(s16 *)(d + 0x16));
    } else if (*(s16 *)(c + 0x16) != 0) {
        ty = *(s16 *)(c + 0x16);
    }

    PSMTXIdentity(m1);
    m1[0][0] = ((f32)*(s16 *)(c + 0x10) / 1024.0f) * inv + ((f32)*(s16 *)(d + 0x10) / 1024.0f) * t;
    m1[1][1] = ((f32)*(s16 *)(c + 0x12) / 1024.0f) * inv + ((f32)*(s16 *)(d + 0x12) / 1024.0f) * t;
    m1[0][3] = m1[0][0] * -tx;
    m1[1][3] = m1[1][1] * -ty;

    if (*(s16 *)(c + 0xE) != *(s16 *)(d + 0xE)) {
        angle = (f32)*(s16 *)(c + 0xE) / 4096.0f * inv + (f32)*(s16 *)(d + 0xE) / 4096.0f * t;
    } else {
        angle = (f32)*(s16 *)(c + 0xE) / 4096.0f;
    }
    if (angle) {
        angle *= 360.0f;
        if (UI_FLAGS(c, 1)->bit1 != UI_FLAGS(d, 1)->bit1) {
            angle *= 0.5f;
            fn_8000E764(1.5707964f * t, sc);
            qc = sc[UI_FLAGS(c, 1)->bit1];
            qd = sc[UI_FLAGS(d, 1)->bit1];
            fn_8000E764(0.017453292f * angle, sc);
            quat.x = 0.0f;
            quat.y = qc * sc[0];
            quat.z = qd * sc[0];
            quat.w = sc[1];
            PSMTXQuat(m2, &quat);
        } else if (UI_FLAGS(c, 1)->bit1) {
            PSMTXRotRad(m2, 'Y', 0.017453292f * angle);
        } else {
            PSMTXRotRad(m2, 'Z', 0.017453292f * angle);
        }
        PSMTXConcat(m2, m1, m1);
    }

    PSMTXTrans(m3, tx, ty, 0.0f);
    if (UI_FLAGS(c, 1)->bit3) {
        m3[0][3] += ctx[0];
        m3[1][3] += ctx[1];
    } else if (*(s16 *)(c + 4) != *(s16 *)(d + 4) || *(s16 *)(c + 6) != *(s16 *)(d + 6)) {
        m3[0][3] += UI_BLEND_S16(*(s16 *)(c + 4), *(s16 *)(d + 4));
        m3[1][3] += UI_BLEND_S16(*(s16 *)(c + 6), *(s16 *)(d + 6));
    } else {
        m3[0][3] += *(s16 *)(c + 4);
        m3[1][3] += *(s16 *)(c + 6);
    }
    PSMTXConcat(m3, m1, dest);

    cc = c + 0x18;
    dd = d + 0x18;
    offsets = (s32 *)out;
    for (i = 0; i < 4; i++) {
        if (*(u32 *)cc != *(u32 *)dd) {
            offsets[0] = (s32)UI_BLEND_S16(*(s16 *)cc, *(s16 *)dd);
            offsets[1] = (s32)UI_BLEND_S16(*(s16 *)(cc + 2), *(s16 *)(dd + 2));
        } else {
            offsets[0] = *(s16 *)cc;
            offsets[1] = *(s16 *)(cc + 2);
        }
        cc += 4;
        dd += 4;
        offsets += 2;
    }

    if (UI_NIBBLES(c, 0)->lo == 3) {
        *(f32 *)(out + 0x30) = (*(u16 *)(c + 0x18) != *(u16 *)(d + 0x18))
                                   ? (f32)*(u16 *)(c + 0x18) * inv + (f32)*(u16 *)(d + 0x18) * t
                                   : (f32)*(u16 *)(c + 0x18);
        *(s16 *)(out + 0x34) = (*(u16 *)(c + 0x1A) != *(u16 *)(d + 0x1A))
                                   ? (f32)*(u16 *)(c + 0x1A) * inv + (f32)*(u16 *)(d + 0x1A) * t
                                   : (f32)*(u16 *)(c + 0x1A);
        out[0x36] = (c[0x26] != d[0x26]) ? (f32)c[0x26] * inv + (f32)d[0x26] * t : (f32)c[0x26];
        *(u32 *)(out + 0x20) = (*(u32 *)(c + 0x1C) != *(u32 *)(d + 0x1C))
                                   ? (f32)*(u32 *)(c + 0x1C) * inv + (f32)*(u32 *)(d + 0x1C) * t
                                   : (f32)*(u32 *)(c + 0x1C);
        *(u32 *)(out + 0x24) = (*(u32 *)(c + 0x20) != *(u32 *)(d + 0x20))
                                   ? (f32)*(u32 *)(c + 0x20) * inv + (f32)*(u32 *)(d + 0x20) * t
                                   : (f32)*(u32 *)(c + 0x20);
    } else if (UI_NIBBLES(c, 0)->lo != 2) {
        if (*(u32 *)(c + 8) != *(u32 *)(d + 8)) {
            tmp[0] = UI_BLEND_U8(c[8], d[8]);
            tmp[1] = UI_BLEND_U8(c[9], d[9]);
            tmp[2] = UI_BLEND_U8(c[10], d[10]);
            tmp[3] = UI_BLEND_U8(c[11], d[11]);
            *(u32 *)(out + 0x2C) = *(u32 *)tmp;
            *(u32 *)(out + 0x28) = *(u32 *)tmp;
            *(u32 *)(out + 0x24) = *(u32 *)tmp;
            *(u32 *)(out + 0x20) = *(u32 *)tmp;
        } else {
            *(u32 *)(out + 0x20) = *(u32 *)(out + 0x24) = *(u32 *)(out + 0x28) = *(u32 *)(out + 0x2C) = *(u32 *)(c + 8);
        }
    } else {
        for (i = 0; i < 4; i++) {
            rowC = block + *(u16 *)(c + 2) * 16 + 4 + i * 4;
            rowD = block + *(u16 *)(d + 2) * 16 + 4 + i * 4;
            color = *(u32 *)rowC;
            if (color != *(u32 *)rowD) {
                tmp[0] = UI_BLEND_U8(rowC[0], rowD[0]);
                tmp[1] = UI_BLEND_U8(rowC[1], rowD[1]);
                tmp[2] = UI_BLEND_U8(rowC[2], rowD[2]);
                tmp[3] = UI_BLEND_U8(rowC[3], rowD[3]);
                *(u32 *)(out + 0x20 + i * 4) = *(u32 *)tmp;
            } else {
                *(u32 *)(out + 0x20 + i * 4) = color;
            }
        }
    }

    return !!angle;
}


/* Turns the file offsets in a loaded UI layout into pointers, in place: the
 * element table, the block at +0xC (when unk6 is 0), every element in the
 * table and every part of each element. */
void fn_8000B9C8(UILayout *layout) {
    u32 *p;
    u32 *q;
    u32 n;
    u32 m;
    u32 *group;
    u32 *table;

    layout->elementTable += (u32)layout;
    if (layout->unk6 == 0) {
        *(u32 *)((u8 *)layout + 0xC) += (u32)layout;
    }

    table = (u32 *)layout->elementTable;
    n = table[0];
    p = table;
    do {
        p[2] += (u32)table;
        group = (u32 *)p[2];
        m = group[0] & 0x7FFFFFFF;
        q = group;
        do {
            q[2] += (u32)group;
            q++;
        } while (--m);
        p++;
    } while (--n);
}
