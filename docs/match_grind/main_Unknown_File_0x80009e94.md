# main/Unknown/File_0x80009e94  (.text 68.07%, 1/3 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| interpolatePointsUnknown | pending | 70.64 | fused-multiply order: scheduling of the D/F/G sums and the E block; a single-temp form of E is untried |
| BezierInterpolate | pending | 55.35 | w0/w1 sum fusion; target w0 = K10 + (K6*t + (-t3 + K8*t2)) |

## interpolatePointsUnknown
dead ends:
- Explicit temporaries for the D/F/G sums (fmuls first, then fmadds accumulate): 70.64 -> 70.37, reverted.
worked:
- Eight point pointers (index-3..index+3), four stores gated by hasPrev/hasNext, fmuls/fmadds order taken from the target: 70.64.
next: rewrite the E block as a single temporary, and check whether MWCC fuses the target's K1*B + A pattern.

## BezierInterpolate
dead ends:
- Explicit temporaries for w1 and w0 (K9*t2 first, then K8*t3 accumulates): 55.35 -> 38.59, reverted.
- Inner sum of w1 with K9*t2 first: 49.47, reverted.
worked:
- t2 and t3 locals, weights w0..w2 as in target, x/y accumulated as p1*w1 then an fmadd chain (p0*w0, p2*w2, t3*p3): 55.35.
next: write w0 as one fused expression with -t3 leading.

## Open questions
- lbl_80366188 (.bss, 0x90 bytes) is declared `extern u32 lbl_80366188[]`. Its real struct type is unknown; offset 0x88 may deserve a named field.
- interpolatePointsUnknown: the four control-point pointers (index-3, index, index+3 as A/B/C) and the output slots are inferred from the asm. The meaning of hasPrev/hasNext is a guess from the r5/r6 branches.
- BezierInterpolate uses a Vec2f typedef local to this header; check whether a shared 2D float vector exists before reuse.
