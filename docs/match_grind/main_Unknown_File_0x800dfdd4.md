# main/Unknown/File_0x800dfdd4  (.text 88.81%, 10/33 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800DFDD4 | pending | 91.23 | Scheduling and registers in the header and nibble loop |
| fn_800E0488 | pending | 87.87 | Needs the reciprocal and clamp tables defined in this TU |
| fn_800E0904 | pending | 99.83 | Frame is 0x30 in the target, 0x28 here |
| fn_800E0D60 | pending | 82.89 | Scheduling and register allocation |
| fn_800E10B4 | pending | 70.04 | Register and scheduling; no lead logged |
| fn_800E11C8 | pending | 99.00 | No lead logged |
| fn_800E156C | pending | 29.18 | Target interleaves the intermediate ramp terms with the loads |
| fn_800E1708 | pending | 93.55 | Scheduling; no lead logged |
| fn_800E1BB4 | pending | 93.78 | Scheduling; same body as fn_800E1708 |
| fn_800E20A0 | pending | 98.82 | Target frame is 0x10 smaller (block at sp+0x24, not +0x30) |
| fn_800E2310 | pending | 98.82 | Same as fn_800E20A0 (chroma) |
| fn_800E2580 | pending | 98.36 | No lead logged |
| fn_800E2AB0 | pending | 81.24 | No lead logged |
| fn_800E2C18 | pending | 94.28 | Target strength-reduces the unrolled loop; row 1 s0 is a copy of row 0 s1 |
| fn_800E32E8 | pending | 70.80 | No lead logged |
| fn_800E33AC | pending | 72.50 | Scheduling only |
| fn_800E3860 | pending | 92.88 | No lead logged |
| fn_800E3E3C | pending | 81.03 | No lead logged |
| fn_800E40E4 | pending | 97.38 | Register numbering |
| fn_800E423C | pending | 25.80 | Target keeps loop state in stack slots; uninitialised-variable paths and loop nesting differ |
| fn_800E46D4 | pending | 83.74 | Scheduling only |
| fn_800E4FF4 | pending | 97.84 | First SETUP folds `blocks` into displacements in the target |
| fn_800E5940 | pending | 97.19 | No lead logged |

## fn_800DFDD4
worked:
- channels is an int parameter, compared with cmpwi and never masked; header byte src[1] read once (85.7 -> 91.2).

## fn_800E0488
dead ends:
- Table addressed through casts on lbl_80328DA0 (scored lower).
next: Define lbl_80328DA0 and lbl_80328FA0 in this TU (see the split proposal below).

## fn_800E0904
dead ends:
- Leaf-computation rewrites did not reproduce the 8-byte-larger frame.
worked:
- READ_BIT as `cur & mask`, then `mask >>= 1` (lifted to 99.83).
next: None logged beyond the frame size.

## fn_800E0D60
worked:
- READ_BIT form (cur & mask, then mask >>= 1); Huffman decode inlined through HUFF_DECODE.
next: Scheduling only.

## fn_800E10B4
worked:
- rows, cols, run and pred as int; stride * 2 hoisted per plane (60 -> 70).
next: None logged. The Huffman decode is a call here, as in the target.

## fn_800E11C8
worked:
- Clamp ifs test `cols < blockW` first; declaration order from a sampled search (99.0).

## fn_800E156C
dead ends:
- Vertical and horizontal ramp form (same values, 12%).
worked:
- Rewritten with the target's intermediate terms (up - down, left - right, up + left - 2b, mid +- their sum and difference) (12 -> 29).
next: Interleave these terms with the loads, as the target does. Source order is still used here.

## fn_800E1708
worked:
- Pixel 0 seeds max = min = out[0]; MINMAX_PIX written out for pixels 1 to 15 with the target's pointer steps; `if ((out[n] = v) > max)` keeps the stored byte for the first compare (49 -> 93.5).
- The two code bytes are read as `*w->stream[k].ptr++`.

## fn_800E1BB4
worked:
- Same written-out 4x4 body as fn_800E1708 (46.2 -> 93.8).

## fn_800E20A0
worked:
- u32 counter for the fully unrolled 16-step loop (an s32 counter keeps a cmpwi guard); chained `out[0] = ... = out[15] = 0` clear; summed expression (87.2 -> 98.8).
next: The target frame is 0x10 smaller (block at sp+0x24, not sp+0x30).

## fn_800E2310
worked:
- Same as fn_800E20A0 (chroma): 87.2 -> 98.8.

## fn_800E2580
worked:
- Mode-6 raw copies written row by row (row pointer = dst + stride, then += stride); the weighted path steps dst itself (62.6 -> 98.4).

## fn_800E2AB0
worked:
- Old-compiler idiom `ctx.lower = (ctx.code = ctx.upper = data) + ...` (81.2).

## fn_800E2C18
worked:
- Four half-pel cases spelled out row by row with s0, s1 and d row pointers (45.5 -> 94.3).
next: The target is a strength-reduced unrolled loop. Row 1's s0 is a copy of row 0's s1, which saves one live register. Here the xy case needs r31 and a stack frame.

## fn_800E32E8
worked:
- Scale hoisted; src = ref + (x >> ...) + (y >> ...) * width (60 -> 71).

## fn_800E33AC
worked:
- READ_BIT form (cur & mask, then mask >>= 1).
next: Scheduling only.

## fn_800E3860
worked:
- Mean as one summed expression; the diff/min/max pass unrolled with `if ((diff[n] = pred[n] - mean) < min)` (max declared before min); shift and escape bounds in locals; reciprocal `((s32 *)(tbl + 0x240))[max - min]`; `dc + contrast * diff + acc`; final store loop walks rows (45 -> 92.9).

## fn_800E3E3C
worked:
- Mode-6 raw copies written row by row (55.5 -> 81).

## fn_800E40E4
worked:
- Scale hoisted to a local, mode as u8, down neighbour fetched after left and right (97.4).
next: Register numbering.

## fn_800E423C
next: The target keeps seq, row, col, state, tagFlag and the transition table in stack slots. No variant of this is logged.

## fn_800E46D4
worked:
- PlaneCursor.blockStep as u16 (sth without extsh); READ_BIT form.
next: Scheduling only.

## fn_800E4FF4
worked:
- READ_BE32 as a macro (static inline was not inlined); READ_TREE copies the reader into a local first (50 -> 97.8).
next: The target's first SETUP folds `blocks` into displacements. Still open.

## fn_800E5940
worked:
- READ_TREE copies the reader into a local first (52 -> 97.2).

## Open questions
- Split proposal, not applied: add `.bss start:0x80328DA0 end:0x803297E0` to Unknown/File_0x800dfdd4.c, then define lbl_80328DA0 (0x200 bytes, clamp table) and lbl_80328FA0 (0x840 bytes, reciprocal tables) in C. fn_800E0488 and the 0x240 offset use depend on it.
- Naming proposals, not applied (symbols.txt untouched). Based on the public HVQM4 API shape and the movie.c calls; not checked against the library source: fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj, fn_800E4B1C HVQM4BuffSize, fn_800E4B90 HVQM4SetBuffer, fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic, fn_800DFDD4 an IMA ADPCM audio decoder.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*). This file uses (u8*, s16*, u8, u32, u32, HVQM4AudioState*). Compatible at the ABI level.
