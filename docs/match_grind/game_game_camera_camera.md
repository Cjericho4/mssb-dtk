# game/game/camera/camera  (.text 99.74%, 75/76 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_19FA4 | pending | 97.47 | Both zoom blends colour the conversion constant's address differently, and the last branch's Z offset loads the start view first |

## fn_3_19FA4
dead ends:
- Caching the frame, duration or both zoom endpoints and reordering the zoom sum fail to fix the conversion schedule.
worked:
- `s32 i` in fn_3_19B3C (it stays 100%). The strength-reduced start of its `arg2[i]` loop is `buf + 0`, and IRO's CSE compares the constant's type: with an `int` counter it is `int 0` against the caller's `s32` loops' `long 0`, so the second copy re-formed the address instead of copying r26.
- Scale the zoom difference separately, as in the angle loop.
- Write the radian view update as a macro at both call sites instead of an inline function. Both copies then pair the pitch and the radius in f28, as the target does.
- In the last branch, declare the angle loop's own counter between the two view pointers (the pointers then take r25 and r23 and the counter r24), compute each position offset into a local before adding the start value, and write the zoom offset as one expression with the frame count first.
- Keep the view index in an int local in the first copy loop. The loop counter and the view address then take the target's r8 and r7.
- A `f32*` local for the angle buffer (declared with the buffer, in a block, or assigned; used for both calls, the second call only, or the calls and loops): 94.55 to 95.38. The second call given `(f32*)buf.points` or `(f32*)&buf`: 96.39. `&buf.anglePoints[0]` or `&buf.points[0].x`: same code.
- First copy loop with no local or with direct component reads: 95.85.
- Zoom blend with int view indices (96.41 to 97.20, but the reads become lfsx where the target adds the offset first), as one expression with pointers (96.51), with the frame count as the first multiply operand (same).
- Position blend in the last branch as one expression per component with the start value leading or trailing, or with the difference in a local first: the final add keeps the start value first, where the target has it second. Either declaration order of the two view pointers: same code.
- Last-branch zoom with the difference in its own statement, a frame or total local, or no local: same or 0.01 to 0.04 lower. The same one-expression form in the spline branch: 96.62.
- (Before the macro) fn_3_19FA4_updateView locals: the vector first, pitch, radius and yaw in all six orders declared before or after the other locals, and the radius stored back into the pitch local: 97.09 to 97.12 against 97.11. The target keeps the pitch and the radius in f28 and the yaw in f30. Ours pairs the pitch with the yaw.
- Spline-branch zoom with the frame count first and the two conversions in separate statements, through frame and total locals in either order, in a nested block, or with compound assignments: 97.22 to 97.24 against 97.24. The target forms the conversion constant's address with addi there and loads it directly in the last branch. Ours does the reverse.
- Last-branch position offsets in three locals (either order) or a Vec: 97.27. All three computed before the stores: 91.27. The Z component still reads the start view before the end view, where the target reads the end first.
- f64 pitch or yaw in CAM_AIM_FROM_VIEW_ANGLES: no change to cameraRelated or cameraControl.
next: the spline-branch zoom: the target's final order equals our pre-colouring schedule; the colouring of the conversion constant's address (addi kept in r5) and the cameraData base (r4) differs, and the target multiplies the frame count first.

## Open questions
- fn_3_195BC matched once `cam` came from a `static inline getCamera()` returning `g_pCamera`: a plain `cam = g_pCamera` local was coloured after the loop's induction pointer (r7 against the target's r5), and no declaration or statement order moved it. Its averaging loop also needs the `p` cursor over `sp8`; the indexed form colours the counter last. The same getter is untested on the remaining functions, whose cached `cam` locals may have the same problem.
- The family pattern is matched in camera_script.c (fn_3_1045A8 is 100%), but that file allocates the same source pattern differently. The original sources were not identical, so one fix will not carry across files.
- The standalone helpers (fn_3_16900, fn_3_1785C, fn_3_161C0, fn_3_16058) are 100% on their own. Their inlined copies in cameraRelated differ. A helper change must keep the helper at 100% and fix the host at the same time.
- fn_3_1C8AC_inline_2 (camera.c:368) is defined but never called.
