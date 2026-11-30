# main/Unknown/File_0x8005268c

Status: in progress (first pass done; all functions drafted)

Unit: 66.39% -> 91.80%.  Nine functions were already drafted; four stubs are new.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| returnsCurrentMode, setScissorAndProjection, returnFloatFromModeIndex, fn_80052768_getCamera, setScissorMode, returnScissorMode, isWorldPosOnScreen | -- | 100 | 100 | matched |
| fn_800528AC | 8 / 8 | 0 | 100.00 | matched |
| fn_800528B4 | 12 / 12 | 0 | 100.00 | matched |
| fn_800528C0 | 168 / 168 | 0 | 95.83 | pending |
| graphics_relatedToVsScreen | 1032 / 1032 | 82.47 | 82.47 | pending (not touched) |
| fn_80052D70 | 552 / 552 | 0 | 100.00 | matched |
| possiblyTransitionBlackScreen | 568 / 568 | 91.48 | 91.48 | pending (not touched) |

What it is: camera/screen setup.
- fn_800528AC(cb) / fn_800528B4(): set/clear the screen-shake callback lbl_803CBD10 (sta_c1.c passes thwomp_screenShake).
- fn_800528C0(x, y, z, &sx, &sy): world position -> screen pixels (view * proj of cameras[0], x*320+320, -y*224+224).
- fn_80052D70: resets cameras[0] and [1] (eye (0,-1,-5), target (0,-1,-4), up (0,1,0), zoom 1), builds their frustum projection (C_MTXFrustum with +/-0.175, +/-0.25, near 1, far 512 scaled by 1/zoom), sets fn_800B806C slot 0, initialises lbl_803C60BC and clears the callback; sets scissorMode = 1.

## Log
- [S1] fn_800528C0 using extern lbl_803CC880/884 symbols: not declared in any header -> reverted to float literals.
  next fn_800528C0: target loads 320/224 once each into f1/f0 before use (`fmadds f1,f2,f1,f1`); ours loads them as local pool entries and orders the lfs differently.
- readability pass: done for fn_80052D70 (named camera fields, float literals are the layout values), fn_800528AC/B4 (callback typed; TRUE/FALSE n/a: the slot holds a pointer).

## Open questions
- lbl_803CBD10 is typed s32 in File_0x80052f98.h but holds the callback pointer (fn_800528AC stores it through a cast).
- graphics_relatedToVsScreen is only 82.5% (existing draft); target has a different camera-pointer register layout (cameras base + offsets rather than a cam pointer).
