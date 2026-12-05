# main/Unknown/File_0x8005268c

Status: in progress (second pass: unit 99.37%, blocked from 100% by the .sdata2 literal order; see [O2])

Unit: 66.39% -> 91.80%.  Nine functions were already drafted; four stubs are new.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| returnsCurrentMode, setScissorAndProjection, returnFloatFromModeIndex, fn_80052768_getCamera, setScissorMode, returnScissorMode, isWorldPosOnScreen | -- | 100 | 100 | matched |
| fn_800528AC | 8 / 8 | 0 | 100.00 | matched |
| fn_800528B4 | 12 / 12 | 0 | 100.00 | matched |
| fn_800528C0 | 168 / 168 | 0 | 100 (report) | matched |
| graphics_relatedToVsScreen | 1032 / 1032 | 82.47 | 98.24 | exhausted |
| fn_80052D70 | 552 / 552 | 0 | 100.00 | matched |
| possiblyTransitionBlackScreen | 568 / 568 | 91.48 | 100 (report) | matched |

What it is: camera/screen setup.
- fn_800528AC(cb) / fn_800528B4(): set/clear the screen-shake callback lbl_803CBD10 (sta_c1.c passes thwomp_screenShake).
- fn_800528C0(x, y, z, &sx, &sy): world position -> screen pixels (view * proj of cameras[0], x*320+320, -y*224+224).
- fn_80052D70: resets cameras[0] and [1] (eye (0,-1,-5), target (0,-1,-4), up (0,1,0), zoom 1), builds their frustum projection (C_MTXFrustum with +/-0.175, +/-0.25, near 1, far 512 scaled by 1/zoom), sets fn_800B806C slot 0, initialises lbl_803C60BC and clears the callback; sets scissorMode = 1.

## Log
- [S1] fn_800528C0 using extern lbl_803CC880/884 symbols: not declared in any header -> reverted to float literals.
  next fn_800528C0: target loads 320/224 once each into f1/f0 before use (`fmadds f1,f2,f1,f1`); ours loads them as local pool entries and orders the lfs differently.
- readability pass: done for fn_80052D70 (named camera fields, float literals are the layout values), fn_800528AC/B4 (callback typed; TRUE/FALSE n/a: the slot holds a pointer).

## [O2] session (2026-12-03): unit 91.80 -> 99.37
- possiblyTransitionBlackScreen is fn_80052D70's body plus the drawing-function switch: the camera reset is a
  `static inline resetCameras()` used by both, with `cam = cameras; for (i...; i++, cam++)` and `int i` declared before
  `cam` -> both 99.6 (objdiff) / 100 (report); the rest of their rows are only literal-pool relocations.
- fn_800528C0: the half screen sizes in locals (`f32 halfWidth = 320.0f, halfHeight = 224.0f`) -> 99.76 / 100 report.
- graphics_relatedToVsScreen 81.94 -> 97.62 (98.24 report): written through CAM_LOOK(n) / CAM_PROJECT(n, slot, t, b, l, r)
  macros indexing `cameras[n]` directly (the target re-forms the cameras address after every call); lbl_803CBD10 is
  now `void*` in File_0x80052f98.h (cmplwi; it holds the callback). The extern lbl_803CC8xx floats are replaced by
  literals. Remaining: in the scissorMode 2 path the target keeps &cameras[1] and its view pointer in r30/r29;
  a cam pointer in CAM_LOOK 84.85, pointer assigned after the callback 97.05, a cam/view block for camera 1 96.08 /
  92.62 -> exhausted.
- BLOCKER for 100% / flip: the .sdata2 pool order. Target: 0.0, 0.25, -1, 1, 320, 224, -0.175, 0.175, -0.25, 512, -240,
  240, -320, -512, 1280, 0.375, -0.125, -160, 160, 0.125, -0.375, -5, -4, -pi. Ours (first use in source order):
  -1, 0, 1, 320, 224, -0.175, 0.175, 0.25, ... Everything after the first four matches first-use order, so something
  before isWorldPosOnScreen in the original used 0.0 and then 0.25 -- most likely a function the linker dead-stripped
  (its literals stay in the pool). Not reproduced (it would mean inventing a function). Defining the 24 values as
  named .sdata2 objects was measured and rejected: non-const globals stop the constant reloads (fn_80052D70 36%),
  const ones are folded back into a literal pool.
- not done (pointless before the pool is solved): .sdata (scissorMode = 1) and .sbss (lbl_803CBD10, currentMode) definitions.

## Open questions
- lbl_803CBD10 is typed s32 in File_0x80052f98.h but holds the callback pointer (fn_800528AC stores it through a cast).
- graphics_relatedToVsScreen is only 82.5% (existing draft); target has a different camera-pointer register layout (cameras base + offsets rather than a cam pointer).

## [O3] session (2026-12-04): .sdata / .sbss defined
- `int scissorMode = 1;` (.sdata; symbols.txt size 0x8 -> 0x4, the rest is alignment) and `int currentMode;`
  `void* lbl_803CBD10;` (.sbss, declared in reverse address order). .sdata and .sbss 100%; no function moved
  (unit 99.37, the .sdata2 pool-order blocker above is unchanged).
