# `fabs; fabs; frsp; frsp` then compares: fabs is an inline *function*, not our macro

Target shape (fn_3_1354BC, fn_3_137B10): two differences, both `fabs` results in fresh registers, then both `frsp`
results landing in the lowest free registers (f1, f2 / f1, f3) before the first compare:

    fsubs f4, f0, f1 ; fsubs f1, f3, f2 ; fabs f2, f4 ; fabs f3, f1 ; frsp f1, f2 ; frsp f2, f3 ; fcmpo ...

`include/stl/math.h` has `#define fabs(x) __fabs(x)`. MSL declares `inline double fabs(double x) { return __fabs(x); }`.
With the macro every variant (locals, casts, inline box helpers, 24 declaration orders) stays 5-8 register lines off.
With a real inline the first try matches:

    static inline f64 fabsInline(f64 x) { return __fabs(x); }
    f32 dx = fabsInline(a - x);      /* pass the subtraction directly; do not go through d1/d2 locals */
    f32 dz = fabsInline(b - z);
    if (dx <= K1) { if (dz <= K2) { ... } }   /* nested ifs, not && */

Still open: fn_3_1379A0 (same idiom with `<`, returns TRUE from inside a loop) keeps the second frsp after the
first compare. Worth trying on other units' fabs near-misses before touching math.h globally.
