# menus/menus/menu_camera  (.text 99.89%, 9/11 functions matched)
readability pass pending: menuCamera_resetSpring, menuCamera_setSpringPreset, menuCamera_setFollowSlot, menuCamera_setEyeFollowsSlot, menuCamera_update, menuCamera_updateDebugFreeLook, menuCamera_springEye, menuCamera_springTarget2D, menuCamera_springTarget
| function | status | pct | what is left (one line) |
|---|---|---|---|
| menuCamera_snapToPreset | exhausted | 99.81 | FPR colouring inside the inlined spring blocks: target gives dist f28 and rest/d/k or x/y/z f31..f29; ours shifts them |
| menuCamera_updatePreset | exhausted | 99.80 | same FPR colouring residue as menuCamera_snapToPreset |

## menuCamera_snapToPreset
worked:
- inline fn_2_927C8(arg0, &lookAt) and fn_2_92CB0 (the calls auto-inline). Shared with menuCamera_updatePreset.
- end stores in the order 0x58, 0x38, 0x30, 0x32, 0x3C
dead ends:
- springStep local declaration order (dist first, mag before dist): no change
- ratio or dot as a separate local: every spring function drops to 87-91
- hand-expanding 927C8 into the caller: 99.62, layout off (reverted)
- moving the 927C8 and 92CB0 definitions above their callers: the pool order breaks sibling functions (reverted)
next: a non-inline wrapper shape, or a different caller argument (for example a CAM pointer). Try -inline levels as well.

## menuCamera_updatePreset
worked:
- inline fn_2_927C8(arg0, &lookAt) and fn_2_92CB0 (the calls auto-inline)
dead ends:
- cosY/sinY declaration swap: 99.75 (reverted)
- the shared dead ends listed under menuCamera_snapToPreset
next: same as menuCamera_snapToPreset.

## Open questions
- Offsets on the camera object (self+0x30 and up, lbl_2_bss_1A81D4) and CAM_F (0x76xx) are not struct fields yet. They wait for a struct that does not change codegen.
