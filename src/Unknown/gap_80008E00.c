#include "Unknown/gap_80008E00.h"

// .text:0x80008E00 size:0x8
void fn_80008E00(s32 value) {
    lbl_803CBBB8 = value;
}

// .text:0x80008E08 size:0x1C8
void fn_80008E08(void) {
    return;
}

// .text:0x80008FD0 size:0x3C
void PostRetraceCallback(void) {
    if (OSGetResetButtonState() && lbl_803CBBAC != 0) lbl_803CBBC2[0] = 1;
}

// .text:0x8000900C size:0xC
void fn_8000900C(void) {
    lbl_803CBBAC = 0x1;
}

// .text:0x80009018 size:0x10
s32 fn_80009018(s32 value) {
    s32 old = lbl_803CBBBC;
    lbl_803CBBBC = value;
    return old;
}

// .text:0x80009028 size:0x6C
u8 fn_80009028(void) {
    switch (lbl_803C6CF8.unk722) {
    case 0:
        lbl_803CBBA4 = 0;
        break;
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        lbl_803CBBA0 = lbl_803C6CF8.unk722;
        lbl_803CBBA4 = 1;
        break;
    }
    return lbl_803CBBA4;
}

// .text:0x80009094 size:0x20
void fn_80009094(void) {
    fn_80035168();
}

// .text:0x800090B4 size:0x90
void fn_800090B4(void) {
    if (fn_80009028() != 1) {
        fn_8001D2D4();
    }
}

// .text:0x80009144 size:0x3C
void fn_80009144(void) {
    fn_800B0A5C_insertQueue(fn_800090B4, 0x6000);
    fn_800B0A5C_insertQueue(fn_80009094, 0x7000);
}

// .text:0x80009180 size:0x55C
void main(void) {
    return;
}

// .text:0x800096DC size:0xC4
// Boot task (first run): looks up the two data files' disc entry numbers, reports them, and
// hands the task over to fn_800097A0.
void PrepFilesToBeLoaded(void) {
    Gap80008E00Task* task;

    lbl_80366158.unk0.hi = lbl_803C7420.unk50.hi;
    lbl_80366158.unk0.lo = lbl_803C7420.unk50.lo;
    task = lbl_803CC1B8;
    lbl_803CBBD4 = ConvertPathToEntryNum(&lbl_800E8EE8);
    lbl_803CBBD0 = ConvertPathToEntryNum(&lbl_800E8EF8);
    task->unk18 = 0;
    lbl_803CC1B8->callback = fn_800097A0;
    OSReport(lbl_800E6568, lbl_803CBBD4);
    OSReport(lbl_800E6578, lbl_803CBBD0);
    lbl_80110080.unk5 = 4;
    lbl_80366158.unk1D = 1;
}

// .text:0x800097A0 size:0x6F4
void fn_800097A0(void) {
    return;
}

// .text:0x80009E94 size:0x178
void interpolatePointsUnknown(void) {
    return;
}

// .text:0x8000A00C size:0x88
// Evaluates the cubic Bezier curve through control points p0..p3 at t (0..1) into out.
void BezierInterpolate(f32 t, Gap80008E00Vec2* out, Gap80008E00Vec2* p0, Gap80008E00Vec2* p1, Gap80008E00Vec2* p2, Gap80008E00Vec2* p3) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    /* FAKEMATCH: the Bernstein weights must be written out in each component's expression;
       holding them in locals changes the float register allocation. */
#define BEZIER_AXIS(axis)                                                                   \
    (p0->axis * (-t3 + 3.0f * t2 + -3.0f * t + 1.0f) + p1->axis * (3.0f * t3 + -6.0f * t2 + 3.0f * t) + \
     p2->axis * (-3.0f * t3 + 3.0f * t2) + t3 * p3->axis)
    out->x = BEZIER_AXIS(x);
    out->y = BEZIER_AXIS(y);
#undef BEZIER_AXIS
}

// .text:0x8000A094 size:0x18
s32 fn_8000A094(s32 value) {
    s32 old = lbl_80366188.unk88;
    lbl_80366188.unk88 = value;
    return old;
}

// .text:0x8000A0AC size:0x13C
void fn_8000A0AC(void) {
    return;
}

// .text:0x8000A1E8 size:0x204
void interpolatePointsBezier_Vec2s(void) {
    return;
}

// .text:0x8000A3EC size:0xB30
void fn_8000A3EC(void) {
    return;
}

// .text:0x8000AF1C size:0xAAC
void fn_8000AF1C(void) {
    return;
}
