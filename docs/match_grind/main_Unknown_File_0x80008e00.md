# main/Unknown/File_0x80008e00

Status: complete (2026-12-02). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 53.19% -> 93.43% (first pass) -> 100% (second pass). .text/.bss 100%; .sbss 97.6% and .sbss2 50% only because dtk sized lbl_803CBBC2 (u8 + pad) and lbl_803CD300 (u32 + pad) by the gap.  main and PostRetraceCallback were already drafted; the eight stubbed functions are new.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80008E00 | 8 / 8 | 0 | 100.00 | matched |
| fn_80008E08 | 456 / 456 | 0 | 100 | matched |
| PostRetraceCallback | 60 / 60 | 100 | 100.00 | matched |
| fn_8000900C | 12 / 12 | 0 | 100.00 | matched |
| fn_80009018 | 16 / 16 | 0 | 100.00 | matched |
| fn_80009028 | 108 / 108 | 0 | 100 | matched |
| fn_80009094 | 32 / 32 | 0 | 100.00 | matched |
| fn_800090B4 | 144 / 144 | 0 | 100 | matched |
| fn_80009144 | 60 / 60 | 0 | 100.00 | matched |
| main | 1372 / 1372 | 83.56 | 100 | matched |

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

## [O2] session 1 (2026-12-02)
- fn_80009028 / fn_800090B4 -> 100 (and fn_80008E08 95.26 -> 96.49): lbl_803C6CF8 declared as an s8 array. With it u8
  and an (s8) cast (or an s8 / u8 / int local, an s8 or int parameter to the inline, volatile reads) MWCC extends the
  scene id once; with the array itself s8 it re-extends at the store (`extsb r3,r3`) exactly as the target does.
  updateSceneMode now switches on lbl_803C6CF8[0x722] directly and stores it again.
- fn_80008E08 -> 100: the button word read into `u16 held` before the reset-enable test (the target loads it before
  the branch; same value).
- main 91.31 -> 100:
  [1] the frame-end reset check is the same code as fn_80008E08: a `static inline s32 resetRequested(u8 cur)` used
      by both (`} while (!resetRequested(cur));`) -> 95.23
  [2] the movie-decoder block: cur != 0 -> stop path first, else-if cur == 0 -> restart path, both tests on
      `(s32)cur` (target cmpwi; cmplwi elsewhere) -> 97.84
  [3] OSResetSystem's code argument with fn_80023D3C() called inline in the expression -> 99.66
  [4] the decoder status in its own `u32 status` (the fn_80021188 result stays `s32 ret`: cmpwi vs cmplwi) -> 99.84
  [5] the semaphore address in a `void* sem` local declared first -> 100 (sweep --perm over the other locals: no gain)
- data: lbl_801181A0[0x80], all twelve .sbss objects (reverse order; drawStadiumRelated, menuControlVariables and
  lbl_803CBBC4 are owned here), and lbl_803CD300 as `__declspec(section ".sdata2") const u32` (MWCC rejects
  ".sbss2" by name; an uninitialised const in .sdata2 lands in .sbss2).
- readability pass: done (RESET_COMBO for the START|X|B mask; Dolphin/pad.h cannot be included next to this file's
  local OS prototypes, so the value is spelled out with a comment).

## Open questions
- main is passed fn_80008E08 as `void (*)(void)` but it returns int (cast needed).
- fn_80009018 prototype elsewhere is void(void*), but it returns the previous pointer.
