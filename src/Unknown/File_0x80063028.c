#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "stl/math.h"

// .text 0x80063028-0x80063718: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20): two builders of a transform matrix from a bone-like description.

#define BONE_SCALE 0x01
#define BONE_EULER 0x02
#define BONE_QUAT 0x04
#define BONE_TRANS 0x08
#define BONE_MATRIX 0x10
#define BONE_SCALE_ROT 0x20

#define DEG_TO_RAD 0.017453292f

typedef struct BoneXform {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 _01[3];
    union {
        /* 0x04 */ Mtx matrix; // BONE_MATRIX: ready-made matrix
        struct {
            /* 0x04 */ Vec scale;
            union {
                /* 0x10 */ Quaternion quat; // BONE_QUAT
                /* 0x10 */ Vec euler;       // BONE_EULER, degrees
            } rot;
            /* 0x20 */ Vec trans;
            /* 0x2C */ Quaternion scaleRot; // BONE_SCALE_ROT: orientation of the scale axes
        } parts;
    } u;
} BoneXform;

/* Composes `out` from the bone, optionally pre-rotating by PI about the axes in `flipAxes`
 * (bit 0 X, bit 1 Y, bit 2 Z). The translation lives in a matrix of its own. */
static inline void eulerToMatrix(Mtx m, Vec* euler, Mtx out) {
    f32 angle;
    f32 s;
    f32 c;

    if (0.0f != euler->x) {
        angle = DEG_TO_RAD * euler->x;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = c;
        m[1][2] = -s;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = s;
        m[2][2] = c;
        m[2][3] = 0.0f;
    }
    if (0.0f != euler->y) {
        angle = DEG_TO_RAD * euler->y;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        m[0][0] = c;
        m[0][1] = m[2][1] * s;
        m[0][2] = m[2][2] * s;
        m[2][0] = -s;
        m[2][1] = m[2][1] * c;
        m[2][2] = m[2][2] * c;
    }
    if (0.0f != euler->z) {
        angle = DEG_TO_RAD * euler->z;
        s = (f32)sin(angle);
        c = (f32)cos(angle);
        {
            f32 m11s = m[1][1] * s;
            f32 m11c = m[1][1] * c;

            m[1][0] = m[0][0] * s;
            m[0][0] = m[0][0] * c;
            m[1][1] = m[0][1] * s + m11c;
            m[0][1] = m[0][1] * c - m11s;
            m11s = out[1][2] * s;
            m11c = m[1][2] * c;
            m[1][2] = m[0][2] * s + m11c;
            m[0][2] = m[0][2] * c - m11s;
        }
    }
}

void fn_80063028(BoneXform* bone, Mtx out, u32 flipAxes) {
    Mtx transM;
    Mtx rotM;
    Mtx scaleM;
    Mtx scaleRotM;
    Mtx scaleRotInv;
    Mtx acc;
    Mtx mirror;
    Mtx flip;

    if (bone->flags & BONE_MATRIX) {
        PSMTXCopy(bone->u.matrix, out);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flip);
    if (flipAxes & 1) {
        PSMTXRotRad(flip, 'X', 3.1415927f);
    }
    if (flipAxes & 2) {
        PSMTXRotRad(flip, 'Y', 3.1415927f);
    }
    if (flipAxes & 4) {
        PSMTXRotRad(flip, 'Z', 3.1415927f);
    }
    PSMTXIdentity(out);
    PSMTXIdentity(transM);
    PSMTXIdentity(rotM);
    PSMTXIdentity(scaleM);
    PSMTXIdentity(scaleRotM);
    PSMTXIdentity(scaleRotInv);
    PSMTXIdentity(acc);

    if (bone->flags & BONE_QUAT) {
        PSMTXQuat(rotM, &bone->u.parts.rot.quat);
    } else if (bone->flags & BONE_EULER) {
        eulerToMatrix(rotM, &bone->u.parts.rot.euler, out);
    }

    if (bone->flags & BONE_SCALE) {
        scaleM[0][0] = bone->u.parts.scale.x;
        scaleM[1][1] = bone->u.parts.scale.y;
        scaleM[2][2] = bone->u.parts.scale.z;
        if (bone->flags & BONE_SCALE_ROT) {
            PSMTXQuat(scaleRotM, &bone->u.parts.scaleRot);
            PSMTXInverse(scaleRotM, scaleRotInv);
        }
    }
    if (bone->flags & BONE_TRANS) {
        transM[0][3] = bone->u.parts.trans.x;
        transM[1][3] = bone->u.parts.trans.y;
        transM[2][3] = bone->u.parts.trans.z;
    }
    PSMTXConcat(acc, flip, acc);
    PSMTXConcat(scaleRotInv, acc, acc);
    PSMTXConcat(scaleM, acc, acc);
    PSMTXConcat(scaleRotM, acc, acc);
    PSMTXConcat(rotM, mirror, rotM);
    PSMTXConcat(mirror, rotM, rotM);
    PSMTXConcat(rotM, acc, acc);
    PSMTXConcat(transM, acc, acc);
    PSMTXCopy(acc, out);
}

/* Same as fn_80063028, but the translation goes straight into the rotation matrix. */
void fn_800633AC(BoneXform* bone, Mtx out, u32 flipAxes) {
    Mtx rotM;
    Mtx scaleM;
    Mtx scaleRotM;
    Mtx scaleRotInv;
    Mtx acc;
    Mtx mirror;
    Mtx flip;

    if (bone->flags & BONE_MATRIX) {
        PSMTXCopy(bone->u.matrix, out);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flip);
    if (flipAxes & 1) {
        PSMTXRotRad(flip, 'X', 3.1415927f);
    }
    if (flipAxes & 2) {
        PSMTXRotRad(flip, 'Y', 3.1415927f);
    }
    if (flipAxes & 4) {
        PSMTXRotRad(flip, 'Z', 3.1415927f);
    }
    PSMTXIdentity(out);
    PSMTXIdentity(rotM);
    PSMTXIdentity(scaleM);
    PSMTXIdentity(scaleRotM);
    PSMTXIdentity(scaleRotInv);
    PSMTXIdentity(acc);

    if (bone->flags & BONE_QUAT) {
        PSMTXQuat(rotM, &bone->u.parts.rot.quat);
    } else if (bone->flags & BONE_EULER) {
        eulerToMatrix(rotM, &bone->u.parts.rot.euler, out);
    }

    if (bone->flags & BONE_SCALE) {
        scaleM[0][0] = bone->u.parts.scale.x;
        scaleM[1][1] = bone->u.parts.scale.y;
        scaleM[2][2] = bone->u.parts.scale.z;
        if (bone->flags & BONE_SCALE_ROT) {
            PSMTXQuat(scaleRotM, &bone->u.parts.scaleRot);
            PSMTXInverse(scaleRotM, scaleRotInv);
        }
    }
    if (bone->flags & BONE_TRANS) {
        rotM[0][3] = bone->u.parts.trans.x;
        rotM[1][3] = bone->u.parts.trans.y;
        rotM[2][3] = bone->u.parts.trans.z;
    }
    PSMTXConcat(acc, flip, acc);
    PSMTXConcat(scaleRotInv, acc, acc);
    PSMTXConcat(scaleM, acc, acc);
    PSMTXConcat(scaleRotM, acc, acc);
    PSMTXConcat(rotM, acc, acc);
    PSMTXConcat(acc, mirror, acc);
    PSMTXConcat(mirror, acc, acc);
    PSMTXCopy(acc, out);
}
