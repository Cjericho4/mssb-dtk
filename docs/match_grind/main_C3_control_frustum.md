# main/C3/control/frustum  (.text 100.00%, 3/3 functions matched)
Status: complete

## Open questions
- frustum.h declares fn_800B806C with generic argument names (arg1..arg7). The body uses bottom, top, left, right, nearZ, farZ and dist (it builds an off-centre perspective matrix); proposals only, header not changed. fn_800B806C (setFrustum-like) and lbl_803CB1FC are still placeholder names.
- checkPlaneIntersection takes `face` as Vec*, but the body indexes it as a four-element array. That matches the target, so it is left as is.
