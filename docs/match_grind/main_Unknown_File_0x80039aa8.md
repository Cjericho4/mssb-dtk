# main/Unknown/File_0x80039aa8

Status: all functions 100% (2026-11-30), NOT flipped: blocked on the UITexture / lbl_802706FE symbol split (see Open questions). Stays NonMatching until symbols.txt is fixed.

Unit: 1.06% -> 96.23% (first pass) -> 100% code (second pass).  Sections: .text 100%, .data 100%, .sdata2 100%, .bss 16.9% (see Open questions: the target's label split of the 0x96000-byte UITexture buffer, not a real mismatch).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| GetUITexture | 12 / 12 | 100 | 100 | matched (not touched) |
| returnTexture | 12 / 12 | 100 | 100 | matched (not touched; now returns &lbl_800F7A40) |
| fn_80039AC0 | 1336 / 1336 | 0 | 100 | matched |
| fn_80039FF8 | 152 / 152 | 0 | 100 | matched |
| fn_8003A090 | 180 / 180 | 0 | 100 | matched |
| fn_8003A144 | 140 / 140 | 0 | 100 | matched |
| fn_8003A1D0 | 240 / 240 | 0 | 100 | matched |
| fn_8003A2C0 | 44 / 44 | 0 | 100 | matched |
| fn_8003A2EC | 144 / 144 | 0 | 100 | matched |

What the file is: the frame-buffer echo / blur overlay. UITexture is a 640x480 RGB565 copy of the frame buffer (lbl_800F7A40 is
its texture object). `captureFrame(w, h)` (static inline shared by fn_80039FF8, fn_8003A090, fn_8003A144) does GXSetTexCopySrc/Dst + GXCopyTex into it.
lbl_803C5090 (UIBlurState, 0x20 bytes) holds the effect: scale, jitter amounts, size, tint colour/alpha, repeat count and flags
(1 capture once, 2 half resolution, 4 jittered 8x8 grid, 8 tint, 0x10 capture every frame). fn_8003A2EC sets the defaults (scale 30, jitter 1, 320x224),
fn_8003A2C0 queues fn_8003A1D0 as a drawing function (priority 0x6001), which sizes the capture, registers the capture draw callback
(lbl_800F7A60[drawStadiumRelated] -> fn_80039FF8) and calls fn_80039AC0, the drawer: either one full-screen sprite or 8x8 quads on a randomly jittered 9x9 grid.

## Log
- [S1] all seven undrafted functions from asm; data lbl_800F7A40 / lbl_800F7A60 defined in C (.data 100%), UITexture defined as `u8[0x96000]` aligned 32.
- [S1] fn_80039AC0: `mode = 1; if (textMode != 0) mode = 2;` (not the ternary) and `repeat -= (repeat != 0)` inside the do/while (the idiom reproduces neg/or/srwi/subf) -> 88% -> 93.4%; grid accessed through an incrementing `f32 *pt` -> 93.6%.
  next: ours keeps one extra callee-saved FPR (f24 = jitterX/Y hoisted out of the grid loops) and loads the constant pool in a different order; the target reloads lbl_803C5090.jitterX / jitterY every iteration (stores through the grid pointer alias it). Also size +8 bytes. Try making the grid a pointer parameter-like object or an array of struct, or reading jitter through a pointer to the state.
- [S1] fn_8003A2EC: the 0x00 float is 30.0f and 0x08/0x0C are 1.0f (checked against lbl_803CC7D0 / lbl_803CC7D4).
- readability pass: done for the 100% functions: flags have UI_BLUR_* names, texture format GX_TF_RGB565, GX_FALSE, GXTexFmt; screen size literals 0x280 / 0x1C0 (640x448 with the 480 line buffer) left as numbers.

- [O2] fn_80039AC0 (93.62 at HEAD): every change below is an equivalent respelling.
  [1] jitter grid: the random term moved into an `f32 rnd = (f32)(rand() & 0xFF) / 255.0f;` statement before each jitter update (the target calls rand before reading jitterX/Y and scale, so it does not keep jitter in f24), w computed and used for pt[0] before h is computed (constant-pool order 640, 1280, 0.5, 0.125, 448) -> 97.15
  [2] the halves and eighths written `/ 2.0f` and `/ 8.0f` (MWCC turns them into multiplies with the variable as the first operand, as the target has) -> 98.23; `8 - j == 0` / `8 - i == 0` for the far-edge tests (the target computes `subfic 8 - i` once per row) -> 98.76 (`j == 8` 98.47 at the end)
  [3] match_sweep --perm on all locals (200 samples) -> 99.03; --perm-vars pt,color,mode,i,j,r,c (400) -> 99.25 (order r, mode, c, color, i, j kept)
  [4] pt declared per point as `f32* pt = grid[i][j];` (no row pointer) -> 99.60; an explicit row pointer 95.85; pt in the i-loop 98.82
  [5] full-screen branch: `/ 2.0f` 99.67; the u16 tMax local removed (the expression stored straight into quad[1].t / quad[2].t, both u16) -> 99.91; halfW / halfH declared in the else block after w and h -> 100%. Losers: h first 99.67, halfH computed first 95.50, `-halfW` for -w/2 96.18, tMax as s32 99.67.
- [O2] flip attempt: with the unit Matching the DOL link fails: `undefined: 'lbl_802706FE'`, referenced from lbl_800F7B00 in File_0x8003ae64.o (the other agent's unit, still the target object). dtk split the 0x96000-byte UITexture buffer at a data relocation (UITexture+0x3297E) into two symbols; our C defines one buffer. Splitting it in C (`u8 lbl_802706FE[0x63682]; u8 UITexture[0x3297E]`) does not work: MWCC 4-aligns the second array (0x32980), and forcing a 2-byte-aligned type would invent a shape. Fix needed (not done here; symbols.txt is off limits for this pass): merge lbl_802706FE into UITexture (size 0x96000) in config/GYQE01/symbols.txt so lbl_800F7B00's word becomes UITexture+0x3297E, then flip.
- readability pass: done (no new names).

## Open questions
- Target labels the buffer as two symbols (UITexture 0x3297E + lbl_802706FE 0x63682, a dtk artifact: the real object is one 0x96000 buffer at 0x8023DD80); our single symbol shows the unit .bss at 16.9%. A symbols.txt fix (proposal: one UITexture object of size 0x96000) would make it 100%; I did not touch symbols.
- lbl_803C5090 is declared DbgFog in include/debug/rep_0610.h (only 6 fields known); UIBlurState here is the fuller layout (width/height at 0x10/0x12, textMode 0x18, repeat 0x19, tint 0x1A..0x1C, flags 0x1D). A shared header would be better.
- DrawSprite_TexObj is called with 2 arguments (via a function-pointer cast); sprt.h gives it 3.
