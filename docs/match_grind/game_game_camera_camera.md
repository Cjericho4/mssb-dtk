# game/game/camera/camera  (.text 99.71%, 72/76 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| cameraRelated | pending | 99.94 | Elevation and yaw registers in the inlined minigame and results views |
| cameraControl | pending | 99.91 | Elevation and yaw registers in three inlined view setups |
| camera_matchLiveBall | pending | 99.87 | The two depth differences swap f1 and f2. Extra interpolation locals did not help. |
| fn_3_19FA4 | pending | 97.35 | The second fn_3_19B3C copy re-forms the buffer address and both zoom blends schedule the conversions differently |

## cameraRelated
dead ends:
- all 719 declaration orders of the float locals in helper fn_3_1785C (match_sweep --perm --with cameraRelated): best 99.97, the same as the baseline. No ordering of this helper's float locals helps.
- Sharing pitch and yaw and permuting the remaining locals regresses the standalone helpers. Moving the macro to a static inline, splitting cosPitch and reusing angle locals for sine also fail.
- CAM_AIM_FROM_VIEW_ANGLES wrapped in a static inline function, at all six uses or any one: cameraRelated and cameraControl unchanged, the helper that uses it regresses. (In fn_3_19FA4 the opposite change, inline function to macro, fixed the same pitch and radius pairing.)
- Sine and cosine through `static inline f32` wrappers in CAM_AIM_FROM_VIEW_ANGLES (all 15 combinations of the four calls): wrappers for the radius, cosYaw or sinYaw give the same code; any combination with the sinPitch wrapper regresses six helpers (cameraRelated 99.91, cameraControl 99.85). Every copy in the target, standalone or inlined, has the pitch and radius in f30 and the yaw in f28; ours has that in the standalone helpers only.
next: add or reorder the locals in cameraRelated itself. They change the colouring of every inlined copy at once, so sweep them with --perm once a candidate exists. Also teach match_sweep's perm rule to permute declarations that open a nested block. The `else { f32 ... }` block in fn_3_16900 currently gives 0 variants.

## cameraControl
The direct secondary mode checks match. Keep the script array stride at sizeof(CamScript). Inlining the view angle setup in both branches moved the same register differences to the next copy. Reusing one set of host locals did not fix them. Sharing a pitch and yaw local in the common macro also regresses the standalone helpers. Check the first copy independently of the second.


## camera_matchLiveBall
dead ends:
- Reusing f0 in the weight calculation changes the schedule. Caching depth, factoring the two differences and reversing the multiply operands do not fix it.
- The interpolated weight stored in a local before the depth correction: 99.89, and the depth and the starting weight then swap f3 and f4. Not in the source (a 0.02 gain). The lines below were measured on that form.
- Reusing the stored ratio in the weight (98.04), `-=` on the depth, one expression without the weight local (99.87), the multiply operands swapped, the cached `cam` pointer (96.33), and the depth difference in a local before or after the weight (99.76): none fix the swap.
- getCamera() for every camera read in the weight block (99.85), for the depth update only, or through a block local: no gain.
- Weight split into a span local, a scale statement then an add (98.02), the start weight or the depth in a local, the correction in a local (99.39), `-=` with the weight first: no gain.
next: Try an inline interpolation function and vary when the starting weight is read.

## fn_3_19FA4
dead ends:
- Caching the frame, duration or both zoom endpoints and reordering the zoom sum fail to fix the conversion schedule.
worked:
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
next: The target holds the buffer address in r26 from the first copy loop and copies it for the float conversion loop of the second inlined fn_3_19B3C. Ours forms the stack address again there, though r26 still holds it. Compare the loop with fn_3_195BC.

## Open questions
- fn_3_195BC matched once `cam` came from a `static inline getCamera()` returning `g_pCamera`: a plain `cam = g_pCamera` local was coloured after the loop's induction pointer (r7 against the target's r5), and no declaration or statement order moved it. Its averaging loop also needs the `p` cursor over `sp8`; the indexed form colours the counter last. The same getter is untested on the remaining functions, whose cached `cam` locals may have the same problem.
- The family pattern is matched in camera_script.c (fn_3_1045A8 is 100%), but that file allocates the same source pattern differently. The original sources were not identical, so one fix will not carry across files.
- The standalone helpers (fn_3_16900, fn_3_1785C, fn_3_161C0, fn_3_16058) are 100% on their own. Their inlined copies in cameraRelated differ. A helper change must keep the helper at 100% and fix the host at the same time.
- fn_3_1C8AC_inline_2 (camera.c:368) is defined but never called.
