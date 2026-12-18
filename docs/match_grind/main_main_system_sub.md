# main/main/system/sub  (.text 100.00%, 19/19 functions matched)
Status: complete

## Open questions
- `VecRing` (sub.h) is a repo-invented name for the point ring buffer used by fn_80023D4C..fn_80023EEC; `advance` (0x18) is 0 until the first push. ball_visuals.c (`TrailPointList`, extern prototypes returning void) and spline.c still use their own declarations; they could switch to `VecRing` and sub.h's prototypes.
- fn_80023F0C has no prototype in sub.h: test_scenes.c and stadium_draw.c declare it with `void` return and untyped pointers, and test_scenes.c passes a `u8*`, which errors against `TextureBody*`.
