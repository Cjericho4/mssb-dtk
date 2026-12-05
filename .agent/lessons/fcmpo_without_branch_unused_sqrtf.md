# `fcmpo` against 0.0f with no branch after it: a discarded inline sqrtf

Target shape: a squared length is computed (`fmuls; fmuls; fadds`), compared with 0.0f
(`fcmpo cr0, f1, f0`), and nothing branches on it; the next instruction is unrelated.

Source: `dolsqrtf2(dx * dx + dz * dz);` (include/stl/math.h) with the result unused. The dead
Newton iterations and the NAN arms are removed, but the first `x > 0.0f` compare survives.
`dolsqrtf` (the `vf32 y` variant) does not match here: it keeps the whole expansion.

What does not produce it: empty `if (c) {}`, `if/else` with empty arms, an unused `BOOL`,
`c ? k : k`, dead stores in the arm (all drop the compare), or identical calls in both arms
(keeps a real branch). First match: fn_3_13A724 (game/rep_3520, shared inline, 3 functions).
