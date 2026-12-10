# game/game/math/spline  (.text 99.97%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| spline3D_evaluate | exhausted | 99.76 | GPR swap: target has count in r29 and &curveB[1] in r30; ours swaps them (CSE pointer from the inlined spline_evaluate) |

## spline3D_evaluate
dead ends:
- `count` typed s32 (parameter and header): 94.77.
- s32 i: 98.69.
- Static inline helper wrapping the spline2D_build and spline2D_evaluate calls: did not inline, 43.86.
- Pointer-walk copy loop: 82.73; `points->x` with `points++`: no gain.
- Calling spline_evaluate directly instead of spline2D_evaluate: 92.90.
- Swapping the out->y and out->x copy-out order: 99.07.
- `int n = count` copy, while-loop copy, combined array declarations, or VecXZ tmp declared first: no change.
- Explicit spline_evaluate calls for both pairs into f32 locals: no change.
- Separate `xy` temp, declared before or after `tmp`, or explicit f32 x and y from two spline_evaluate calls: ties at 99.76.
- Arrays and tmp declared before `i`: no change.
- `time` moved to the last parameter of spline2D_evaluate and spline_evaluate (definitions, header and all seven callers in this file): no function in the unit changes.
worked:
- Reuse tmp for the x and y pair (spline2D_evaluate into &tmp, out->x = tmp.x, out->y = tmp.z), with the second evaluate and tmp.z for z: 99.76.

## Open questions
- objdiff shows unnamed literal labels (@157, @158) in spline3D_evaluate where the target has lbl_3_rodata_194 and lbl_3_rodata_190 (2.0f, 3.0f). Logged as a naming difference, not codegen.
- fn_3_80023DFC and fn_80023D98 are a Vec ring-buffer first/next iterator (Ghidra). No struct type exists, so fn_3_2D6C takes void* and reads count at +8.
