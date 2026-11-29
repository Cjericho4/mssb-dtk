#include "Unknown/gap_80008E00.h"

// .text:0x80008E00 size:0x8
void fn_80008E00(s32 value) {
    lbl_803CBBB8 = value;
}

// .text:0x80008E08 size:0x1C8
/* Check the reset switch and the controller reset chord after the startup debounce. */
BOOL fn_80008E08(void) {
    u8 loading;
    u16 buttons;
    switch (lbl_803C6CF8.unk722) {
    case 0:
        lbl_803CBBA4 = 0;
        break;
    case -1: case 4: case 5: case 6: case 11:
        lbl_803CBBA0 = lbl_803C6CF8.unk722;
        lbl_803CBBA4 = 1;
        break;
    }
    loading = lbl_803CBBA4;
    buttons = lbl_803C77B8[0];
    if (lbl_803CBBAC != 0) {
        if ((buttons & 0x1600) != 0x1600) {
            if ((!lbl_80366158.resetEnabled || !lbl_80366158.chordArmed) && lbl_803CBBB4 >= 5)
                lbl_80366158.chordArmed = 1;
            lbl_803CBBB0 = 0;
            lbl_803CBBB4++;
        } else if (lbl_80366158.resetEnabled && lbl_80366158.chordArmed) {
            lbl_803CBBB4 = 0;
            lbl_803CBBB0++;
        }
        if (lbl_803CBBB0 >= 30) lbl_803CBBC1 = 1;
    }
    if (lbl_80366158.resetPending) return 1;
    if ((lbl_803CBBC2[0] || lbl_803CBBC1) && !OSGetResetButtonState() &&
        (!loading || lbl_803C6CF8.unk722 != -1) && lbl_80366158.resetEnabled) return 1;
    return 0;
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
/* Fill the two-dimensional Bezier handles around three consecutive anchor points. */
/* The game calls this helper separately for each neighboring segment. */
#pragma dont_inline on
void interpolatePointsUnknown(s32 index, Gap80008E00CurvePoint* points, u32 leading, u32 trailing) {
    Gap80008E00Vec2* prev = &points[index - 3].position;
    Gap80008E00Vec2* mid = &points[index].position;
    Gap80008E00Vec2* next = &points[index + 3].position;
    Gap80008E00Vec2* leftOuter = &points[index - 2].position;
    Gap80008E00Vec2* leftInner = &points[index - 1].position;
    Gap80008E00Vec2* rightInner = &points[index + 1].position;
    Gap80008E00Vec2* rightOuter = &points[index + 2].position;
    if (leading) {
        leftOuter->x = ((7.0f * prev->x + 6.0f * mid->x) - next->x) / 12.0f;
        leftOuter->y = ((7.0f * prev->y + 6.0f * mid->y) - next->y) / 12.0f;
    }
    leftInner->x = ((6.0f * mid->x + prev->x) - next->x) / 6.0f;
    leftInner->y = ((6.0f * mid->y + prev->y) - next->y) / 6.0f;
    rightInner->x = (next->x + (-1.0f * prev->x + 6.0f * mid->x)) / 6.0f;
    rightInner->y = (next->y + (-1.0f * prev->y + 6.0f * mid->y)) / 6.0f;
    if (trailing) {
        rightOuter->x = (7.0f * next->x + (-1.0f * prev->x + 6.0f * mid->x)) / 12.0f;
        rightOuter->y = (7.0f * next->y + (-1.0f * prev->y + 6.0f * mid->y)) / 12.0f;
    }
}

#pragma dont_inline off

// .text:0x8000A00C size:0x88
// Evaluates the cubic Bezier curve through control points p0..p3 at t (0..1) into out.
/* FAKEMATCH: fn_8000A0AC calls this instead of inlining it. */
#pragma dont_inline on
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
#pragma dont_inline off

// .text:0x8000A094 size:0x18
s32 fn_8000A094(s32 value) {
    s32 old = lbl_80366188.unk88;
    lbl_80366188.unk88 = value;
    return old;
}

// .text:0x8000A0AC size:0x13C
// Position at `t` on the Bezier segment between two keys: from the first key through its out
// handle and the second key's in handle to the second key.
void fn_8000A0AC(Gap80008E00Vec2* out, Gap80008E00CurveKey* from, Gap80008E00CurveKey* to, f32 t) {
    /* Non-matching: 4 lines. The target takes &p1 early into r11 and moves it to r5 at the call;
       here it is formed in r5 at the call. A points[4] array or a struct of the four points gives
       the early temporary but in r9, pushing the handle pointers to r10/r11. */
    Gap80008E00CurveHandles* fromHandles;
    Gap80008E00CurveHandles* toHandles;
    Gap80008E00CurvePoint p3;
    Gap80008E00CurvePoint p2;
    Gap80008E00CurvePoint p1;
    Gap80008E00CurvePoint p0;

    /* FAKEMATCH: the target keeps two identical branches here, so the handles are read through
       two union members at the same offset. */
    if (from->type == 2) {
        fromHandles = &from->handles;
        toHandles = &to->handles;
    } else {
        fromHandles = &from->handlesOther;
        toHandles = &to->handlesOther;
    }
    p0.position.x = from->x;
    p0.position.y = from->y;
    p1.position.x = fromHandles->outX;
    p1.position.y = fromHandles->outY;
    p2.position.x = toHandles->inX;
    p2.position.y = toHandles->inY;
    p3.position.x = to->x;
    p3.position.y = to->y;
    BezierInterpolate(t, out, &p0.position, &p1.position, &p2.position, &p3.position);
}

// .text:0x8000A1E8 size:0x204
/* Four keys share generated handles across three adjoining cubic segments. */
void interpolatePointsBezier_Vec2s(Gap80008E00Vec2* out, Gap80008E00KeyXY* a, Gap80008E00KeyXY* b, Gap80008E00KeyXY* c, Gap80008E00KeyXY* d, u32 segment, f32 t) {
    Gap80008E00CurvePoint points[10];
    points[0].position.x = a->x;
    points[0].position.y = a->y;
    points[3].position.x = b->x;
    points[3].position.y = b->y;
    points[6].position.x = c->x;
    points[6].position.y = c->y;
    points[9].position.x = d->x;
    points[9].position.y = d->y;
    if (segment == 0) {
        interpolatePointsUnknown(3, points, 1, 0);
        BezierInterpolate(t, out, &points[0].position, &points[1].position, &points[2].position, &points[3].position);
    } else if (segment == 1) {
        interpolatePointsUnknown(3, points, 1, 0);
        interpolatePointsUnknown(6, points, 0, 1);
        BezierInterpolate(t, out, &points[3].position, &points[4].position, &points[5].position, &points[6].position);
    } else {
        interpolatePointsUnknown(6, points, 0, 1);
        BezierInterpolate(t, out, &points[6].position, &points[7].position, &points[8].position, &points[9].position);
    }
}

// .text:0x8000A3EC size:0xB30
void fn_8000A3EC(void) {
    return;
}

// .text:0x8000AF1C size:0xAAC
void fn_8000AF1C(void) {
    return;
}
