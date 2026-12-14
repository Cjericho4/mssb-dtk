# game/game/camera/camera  (.text 99.63%, 72/76 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| cameraRelated | pending | 99.94 | Elevation and yaw registers in the inlined minigame and results views |
| cameraControl | pending | 99.91 | Elevation and yaw registers in three inlined view setups |
| camera_matchLiveBall | pending | 99.87 | The two depth differences swap f1 and f2. Extra interpolation locals did not help. |
| fn_3_19FA4 | pending | 96.55 | same family pattern; not examined beyond the family match |

## cameraRelated
dead ends:
- all 719 declaration orders of the float locals in helper fn_3_1785C (match_sweep --perm --with cameraRelated): best 99.97, the same as the baseline. No ordering of this helper's float locals helps.
next: add or reorder the locals in cameraRelated itself. They change the colouring of every inlined copy at once, so sweep them with --perm once a candidate exists. Also teach match_sweep's perm rule to permute declarations that open a nested block. The `else { f32 ... }` block in fn_3_16900 currently gives 0 variants.

## cameraControl
The direct secondary mode checks match. Keep the script array stride at sizeof(CamScript). Inlining the view angle setup in both branches moved the same register differences to the next copy. Reusing one set of host locals did not fix them. Check the first copy independently of the second.


## fn_3_19FA4
next: same family pattern. Not examined beyond the family match.

## Open questions
- fn_3_195BC matched once `cam` came from a `static inline getCamera()` returning `g_pCamera`: a plain `cam = g_pCamera` local was coloured after the loop's induction pointer (r7 against the target's r5), and no declaration or statement order moved it. Its averaging loop also needs the `p` cursor over `sp8`; the indexed form colours the counter last. The same getter is untested on the remaining functions, whose cached `cam` locals may have the same problem.
- The family pattern is matched in camera_script.c (fn_3_1045A8 is 100%), but that file allocates the same source pattern differently. The original sources were not identical, so one fix will not carry across files.
- The standalone helpers (fn_3_16900, fn_3_1785C, fn_3_161C0, fn_3_16058) are 100% on their own. Their inlined copies in cameraRelated differ. A helper change must keep the helper at 100% and fix the host at the same time.
- fn_3_1C8AC_inline_2 (camera.c:368) is defined but never called.
