#include "game/rep_140.h"
#include "Dolphin/vec.h"
#include "Unknown/gap_8002244C.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"

// .text:0x000014A4 size:0xB8 mapped:0x80640538
f32 fn_3_14A4(f32* xs, f32* ys, f32* ds, s32 n, f32 x) {
    s32 lo = 0;
    s32 hi = n - 1;
    s32 mid;
    f32 t;
    f32 h;

    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (xs[mid] < x) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    t = x - xs[lo];
    h = xs[lo + 1] - xs[lo];
    return ys[lo] + t * (t * (3.0f * ds[lo] + t * (ds[lo + 1] - ds[lo]) / h) + ((ys[lo + 1] - ys[lo]) / h - h * (2.0f * ds[lo] + ds[lo + 1])));
}

// .text:0x0000155C size:0x454 mapped:0x806405F0
void fn_3_155C(f32* times, f32* values, f32* curve, s32 count) {
    f32 interval[17];
    f32 slope[17];
    s32 i;

    curve[0] = 0.0f;
    curve[count - 1] = 0.0f;
    for (i = 0; i < count - 1; i++) {
        interval[i] = times[i + 1] - times[i];
        slope[i + 1] = (values[i + 1] - values[i]) / interval[i];
    }
    curve[1] = slope[2] - slope[1] - interval[0] * curve[0];
    slope[1] = 2.0f * (times[2] - times[0]);
    for (i = 1; i < count - 2; i++) {
        f32 ratio = interval[i] / slope[i];
        curve[i + 1] = slope[i + 2] - slope[i + 1] - ratio * curve[i];
        slope[i + 1] = 2.0f * (times[i + 2] - times[i]) - ratio * interval[i];
    }
    curve[count - 2] -= interval[count - 2] * curve[count - 1];
    for (i = count - 2; i > 0; i--) {
        curve[i] = (curve[i] - interval[i] * curve[i + 1]) / slope[i];
    }
}

// Evaluate one spline component at the requested time.
/* FAKEMATCH: The two components inline the shared spline evaluation. */
static inline f32 interpolateCurve(f32* xs, f32* ys, f32* ds, s32 n, f32 x) {
    s32 lo = 0;
    s32 hi = n - 1;
    s32 mid;
    f32 t;
    f32 h;

    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (xs[mid] < x) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    t = x - xs[lo];
    h = xs[lo + 1] - xs[lo];
    return ys[lo] + t * (t * (3.0f * ds[lo] + t * (ds[lo + 1] - ds[lo]) / h) + ((ys[lo + 1] - ys[lo]) / h - h * (2.0f * ds[lo] + ds[lo + 1])));
}

// .text:0x000019B0 size:0x174 mapped:0x80640A44
// Evaluate the X and Z components of a spline using their shared time keys.
static inline void interpolatePoint(VecXZ* out, f32* valuesX, f32* valuesZ, f32* times, f32* curvesX, f32* curvesZ, s32 count, f32 time) {
    out->x = interpolateCurve(times, valuesX, curvesX, count, time);
    out->z = interpolateCurve(times, valuesZ, curvesZ, count, time);
}

void fn_3_19B0(VecXZ* out, f32* valuesX, f32* valuesZ, f32* times, f32* curvesX, f32* curvesZ, s32 count, f32 time) {
    interpolatePoint(out, valuesX, valuesZ, times, curvesX, curvesZ, count, time);
}

// .text:0x00001B24 size:0xABC mapped:0x80640BB8
void fn_3_1B24(f32* valuesX, f32* valuesZ, f32* times, f32* curvesX, f32* curvesZ, s32 count) {
    return;
}

// .text:0x000025E0 size:0x304 mapped:0x80641674
void running_roundBasePosition(VecXZ* out, VecXZ* points, s32 count, f32 t) {
    f32 valuesX[17], valuesZ[17], times[17], curvesX[17], curvesZ[17];
    s32 i;

    for (i = 0; i < count; i++) {
        valuesX[i] = points[i].x;
        valuesZ[i] = points[i].z;
    }
    fn_3_1B24(valuesX, valuesZ, times, curvesX, curvesZ, count);
    interpolatePoint(out, valuesX, valuesZ, times, curvesX, curvesZ, count, t);
}

// .text:0x000028E4 size:0x488 mapped:0x80641978
void fn_3_28E4(Vec* out, Vec* points, s32 count, f32 t) {
    f32 valuesX[17], valuesY[17], valuesZ[17], times[17], curvesX[17], curvesOther[17];
    VecXZ point;
    s32 i;

    for (i = 0; i < count; i++) {
        valuesX[i] = points[i].x;
        valuesY[i] = points[i].y;
        valuesZ[i] = points[i].z;
    }
    fn_3_1B24(valuesX, valuesY, times, curvesX, curvesOther, count);
    interpolatePoint(&point, valuesX, valuesY, times, curvesX, curvesOther, count, t);
    out->x = point.x;
    out->y = point.z;
    fn_3_1B24(valuesX, valuesZ, times, curvesX, curvesOther, count);
    interpolatePoint(&point, valuesX, valuesZ, times, curvesX, curvesOther, count, t);
    out->z = point.z;
}

// .text:0x00002D6C size:0x3A0 mapped:0x80641E00
void fn_3_2D6C(Vec* out, Gap8002244CObj* points, s32 sampleCount) {
    f32 times[2][17], curvesX[2][17], curvesOther[2][17];
    f32 x[17], y[17], z[17];
    Gap8002244CVector input;
    VecXZ point;
    s32 i;
    s32 count;
    f32* px;
    f32* py;
    f32* pz;

    if (points != NULL) {
        count = points->unk8;
        fn_80023DFC(points, &input);
        px = x;
        py = y;
        pz = z;
        do {
            *px++ = input.x;
            *py++ = input.y;
            *pz++ = input.z;
        } while (fn_80023D98(points, &input));
        fn_3_1B24(x, y, times[0], curvesX[0], curvesOther[0], count);
        fn_3_1B24(x, z, times[1], curvesX[1], curvesOther[1], count);
        for (i = 0; i < sampleCount; i++) {
            f32 t = (f32)i / (sampleCount - 1);
            interpolatePoint(&point, x, y, times[0], curvesX[0], curvesOther[0], count, t);
            out[i].x = point.x;
            out[i].y = point.z;
            interpolatePoint(&point, x, z, times[1], curvesX[1], curvesOther[1], count, t);
            out[i].z = point.z;
        }
    }
}

// .text:0x0000310C size:0x4C8 mapped:0x806421A0
void fn_3_310C(Vec* out, Vec* points, s32 count, s32 sampleCount) {
    f32 times[2][17], curvesX[2][17], curvesOther[2][17];
    f32 x[17], y[17], z[17];
    VecXZ point;
    s32 i;

    for (i = 0; i < count; i++) {
        x[i] = points[i].x;
        y[i] = points[i].y;
        z[i] = points[i].z;
    }
    fn_3_1B24(x, y, times[0], curvesX[0], curvesOther[0], count);
    fn_3_1B24(x, z, times[1], curvesX[1], curvesOther[1], count);
    for (i = 0; i < sampleCount; i++) {
        f32 t = (f32)i / (sampleCount - 1);
        interpolatePoint(&point, x, y, times[0], curvesX[0], curvesOther[0], count, t);
        out[i].x = point.x;
        out[i].y = point.z;
        interpolatePoint(&point, x, z, times[1], curvesX[1], curvesOther[1], count, t);
        out[i].z = point.z;
    }
}

