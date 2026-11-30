# main/Unknown/File_0x80039aa8

Status: in progress (first pass done; every function drafted)

Unit: 1.06% -> 96.23%.  Sections: .text 96.0%, .data 100%, .sdata2 92.9%, .bss 16.9% (see Open questions: the target's label split of the 0x96000-byte UITexture buffer, not a real mismatch).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| GetUITexture | 12 / 12 | 100 | 100 | matched (not touched) |
| returnTexture | 12 / 12 | 100 | 100 | matched (not touched; now returns &lbl_800F7A40) |
| fn_80039AC0 | 1336 / 1344 | 0 | 93.26 | pending |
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

## Open questions
- Target labels the buffer as two symbols (UITexture 0x3297E + lbl_802706FE 0x63682, a dtk artifact: the real object is one 0x96000 buffer at 0x8023DD80); our single symbol shows the unit .bss at 16.9%. A symbols.txt fix (proposal: one UITexture object of size 0x96000) would make it 100%; I did not touch symbols.
- lbl_803C5090 is declared DbgFog in include/debug/rep_0610.h (only 6 fields known); UIBlurState here is the fuller layout (width/height at 0x10/0x12, textMode 0x18, repeat 0x19, tint 0x1A..0x1C, flags 0x1D). A shared header would be better.
- DrawSprite_TexObj is called with 2 arguments (via a function-pointer cast); sprt.h gives it 3.
