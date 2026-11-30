# main/Unknown/File_0x80008e00

Status: in progress (first pass done; every function drafted)

Unit: 53.19% -> 93.43%.  main and PostRetraceCallback were already drafted; the eight stubbed functions are new.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80008E00 | 8 / 8 | 0 | 100.00 | matched |
| fn_80008E08 | 456 / 456 | 0 | 95.26 | pending |
| PostRetraceCallback | 60 / 60 | 100 | 100.00 | matched |
| fn_8000900C | 12 / 12 | 0 | 100.00 | matched |
| fn_80009018 | 16 / 16 | 0 | 100.00 | matched |
| fn_80009028 | 108 / 108 | 0 | 94.81 | pending |
| fn_80009094 | 32 / 32 | 0 | 100.00 | matched |
| fn_800090B4 | 144 / 144 | 0 | 96.11 | pending |
| fn_80009144 | 60 / 60 | 0 | 100.00 | matched |
| main | 1372 / 1372 | 83.56 | 91.52 | pending |

What it is: game entry and per-frame loop helpers.
- fn_80008E00(cb): sets lbl_803CBBB8 (post-frame callback run with the screen blanked).
- updateSceneMode (static inline, shared by fn_80008E08, fn_80009028, fn_800090B4 and main): from (s8)lbl_803C6CF8[0x722]: 0 clears lbl_803CBBA4; -1, 4, 5, 6, 11 latch lbl_803CBBA0 = id and set lbl_803CBBA4 = 1.
- fn_80008E08: mode update + the reset-combo counters (buttons 0x1600 held counted in lbl_803CBBB0, flag lbl_803CBBC1 after 30) and returns nonzero when main should exit. main passes it to fn_80021188/fn_800211BC as a callback (cast to void(*)(void)).
- fn_8000900C: lbl_803CBBAC = 1 (enable reset combo). fn_80009018(p): swaps lbl_803CBBBC, returns old. fn_80009028: mode update, returns lbl_803CBBA4.
- fn_80009094: maybeProcessUIUpdates. fn_800090B4: mode update then fn_8001D2D4 unless mode == 1. fn_80009144: registers fn_800090B4 (0x6000) and fn_80009094 (0x7000) as drawing functions.

## Log
- [S1] added static inline updateSceneMode with a switch (compare-tree form matches the target) and used it in main -> main 83.56 -> 86.89.
- [S1] reset-combo branch written `!= 0x1600` first (target code order) in fn_80008E08 and main -> fn_80008E08 78.5 -> 95.3, main 86.9 -> 91.5.
- [S1] s8 local vs u8 raw for the scene id: no change (target extsb into r0, reloading r3 raw for the store).
  next fn_80009028/fn_800090B4/fn_80008E08: target does `lbz r3; extsb r0,r3` and stores `extsb r3,r3` later (value kept unextended in r3); ours extends in place.
  next main: register numbering (r24 vs r25 for `mode`, base pointers r27..r31 ordering); the lbl_803CBBBC decoder block branch order (target tests cur first via `cmpwi r26,0` then ==1).
- readability pass: done for the matched functions (nothing to replace: no scene-id or draw priority enums known).

## Open questions
- main is passed fn_80008E08 as `void (*)(void)` but it returns int (cast needed).
- fn_80009018 prototype elsewhere is void(void*), but it returns the previous pointer.
