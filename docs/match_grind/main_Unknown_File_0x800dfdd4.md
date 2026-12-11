# main/Unknown/File_0x800dfdd4  (.text 97.57%, 17/33 functions matched)
readability pass pending: none

Build: `mw_version="GC/1.2.5"`, no extra flags (auto-inlining is on). The three helpers the target calls with bl are
kept out of line by their source shape: fn_800E0CC8 with a `value` local before the return, fn_800E20A0 / fn_800E2310
with the 16 multiply-adds written out (a loop there makes them small enough to inline).

HVQM4Work's old `reader[13]` is split by role (user-approved, offsets and object code unchanged): dcReader[3] 0x30D8,
dcRunReader[3] 0x3114, weightReader[3] 0x3150, valueReader[2] 0x318C, runReader[2] 0x31B4. The names describe use;
they are not the original names.

| function | status | pct | what is left |
|---|---|---|---|
| fn_800DFDD4 | pending | 96.62 | Header sample insert form; target hoists `channels - 8` into r10 |
| fn_800E0D60 | pending | 99.95 | One volatile register in the chroma store (`v & 0xF` temp is r11 in the target) |
| fn_800E10B4 | pending | 94.13 | Callee-saved numbering (k is r15 in the target), an extra copy for prev |
| fn_800E1708 | pending | 98.70 | Frame 0x38 vs 0x30; target loads the tree before forming the reader pointer |
| fn_800E1BB4 | pending | 98.77 | Same as fn_800E1708 (chroma) |
| fn_800E2580 | pending | 98.36 | Mode-6 copy: the `*cursor` temp is r3 and `dst + stride` r5 in the target, swapped here |
| fn_800E2AB0 | exhausted | 91.27 | Target keeps &plane->data in r30; callee-saved numbering |
| fn_800E2C18 | pending | 94.28 | Target strength-reduces the unrolled loop; row 1 s0 is a copy of row 0 s1 |
| fn_800E32E8 | exhausted | 93.88 | Callee-saved numbering (cursor, scale) |
| fn_800E33AC | pending | 98.27 | Frame 0x50 vs 0x68 (inline slots); volatile numbering |
| fn_800E3860 | pending | 93.77 | Final store loop: target addresses acc[i+1..3] through lwzx with (i+n)*4 |
| fn_800E3E3C | exhausted | 92.21 | Callee-saved numbering (target: w r31, cursor r29, plane r28) |
| fn_800E40E4 | pending | 97.38 | Register numbering |
| fn_800E423C | pending | 97.31 | Frame 0xA8 vs 0xD8 (inline slots or spills); i/j register pairs; transition add order |
| fn_800E46D4 | pending | 94.85 | Target frame 0x148 vs 0x108 (likely inline locals), keeps mvx/mvy = 0 in registers |
| fn_800E4FF4 | pending | 97.84 | First SETUP: target keeps `blocks` in r0, ours folds +0x48; READ_TREE reader address computed late |
| fn_800E5940 | pending | 97.19 | No lead logged |

## Shared helpers
- `huffDecode` / `getBit` static inlines replace the HUFF_DECODE macro (fn_800E0D60, 1708, 1BB4, 33AC). The frame
  size follows the inline's locals (old MWCC gives each its own slot). Body variants tried once more (no `value`,
  no `bit`, no tree local, `int` bit, u8 / s32 returns, ternary, READ_BIT inside): none is a pure gain across the four
  users, so the body stays. Target frames: 0D60 0x48 (matches now), 33AC 0x50, 1708 / 1BB4 0x30.
  fn_800E10B4, fn_800E3860 and fn_800E423C call fn_800E0CC8 out of line, as the target does.
- `getBit((HVQM4Reader*)&reader->ptr)` inside huffDecode (the shape of a {bit buffer, tree} reader whose bit reads take
  the inner buffer) lifts 1708 / 1BB4 to 99.45 but drops 0D60 to 88.8 and 33AC to 91.4: measured, not kept.
- `getByte` (8 READ_BITs into an s16) is the leaf read of fn_800E0904; its locals give the target's 0x30 frame.
- `blockMean` (mean of 16 sums, with an `s32 sum` local) ends fn_800E20A0 / fn_800E2310; its slot puts block/acc at
  the target's offsets.
- `readEscaped(w, reader)` (sum Huffman symbols while they hit the escape bounds) is shared by fn_800E10B4,
  fn_800E423C and fn_800E3860. It returns s32; fn_800E10B4 truncates with (s16) at the call.

## fn_800DFDD4
worked:
- channels is an int parameter; header byte src[1] read once (85.7 -> 91.2).
- The channel-state write-back loop moved inside the do/while; the target stores it after every frame, same final
  result (96.62, frame matches).
dead ends:
- Header sample in every spelling (operand order, hi/lo locals and types, `+` vs `|`, src[1] twice, masked forms).
  The target builds it as rlwinm(lo & 0x80) + rlwimi(hi << 8).

## fn_800E0D60
dead ends:
- `v2` local, inner `s16 v`, `(u8)v`, V store first; match_sweep (2 rounds, nothing).
worked:
- rows/cols loaded unsigned (behaviour fix: the old s16 sign-extended counts over 32767); cols loaded once, inner
  for loop; huffDecode inline; declaration order run, out, rows, cols, readers; `out += 2` per branch;
  declare-then-assign in load order with its own `run2` (99.95).

## fn_800E10B4
worked:
- fn_800E0CC8 kept out of line (see Build): 41.42 -> 94.13.
- Readers addressed as `&w->dcReader[k]` and run reader through its own array; delta as `(s16)` of readEscaped;
  `val = pred + delta`, next predictor loaded, then `*dst = val`; cols declared before dst/rows; `n` before `pred`
  (70 -> 94.13).
dead ends:
- delta as s16 (87.5); prev/pred/n back in the row block (93.5); delta/val at top; for loop for n; u8 val.

## fn_800E1708 / fn_800E1BB4
worked:
- Pixel steps inside the expression (`*(p = src + colStep)`, `*(p += colStep)`); `u8* src` declared after min/max;
  src built in two steps (`src = (u8*)(base + row * stride); src += col;`); seed `min = max = out[0] = ...`
  (93.6 -> 98.6).
dead ends:
- Other declaration orders (92.1-95.1); separate seed stores; a reader local (98.14); `s32 v`; `idx * stride + base`
  (same code); decode as fn_800E0CC8 call (74.9).
- Decode written out in place (READ_BIT, block locals): frame becomes 0x30; tree loaded as `w->weightReader[k].tree`
  before node, reader pointer last: 99.48 (tree in r7 vs r4). Hand copy of the decode, not kept.
- `src = &base[row * stride + col]` with `base` typed `u8*` through 1708/1BB4/20A0/2310/3860 (drops the s32 casts):
  fixes the address `add` order (98.57 -> 98.70, 98.64 -> 98.77).
next: A decode helper that takes the tree and the reader separately, if another user shows the same shape.

## fn_800E2580
worked:
- Mode-6 raw copies row by row; the weighted path steps dst itself (62.6 -> 98.4).
dead ends:
- copyRaw inline (97.64); `d` set after row 0; `d` from dst; HVQM4Stream local; direct `w->stream[k].ptr++` (96.8);
  stepping dst itself (98.59, loses the separate row pointer); row loops with s32/int/down counters (98.47-98.59);
  `d` or cursor at function scope; match_sweep (2 rounds, nothing).

## fn_800E2AB0
worked:
- `u16 stride` copy, `skip = plane->stride * 2`, `step = width << 2`, every field read as `w->plane[index].` (91.27).
dead ends:
- `u8** data = &plane->data` (91.27, unnatural); mixed plane-local and indexed access (91.55, reads as an artefact).

## fn_800E2C18
worked:
- Four half-pel cases spelled out row by row (45.5 -> 94.3).
next: Reproduce the strength-reduced loop (row 1's s0 copies row 0's s1).

## fn_800E32E8
worked:
- `s32 off = *offset++` before the call; `x & 1` / `y & 1` at the call; `s32 i, j;` at the top;
  `u8* pred = src + off;` before the call (70.8 -> 93.88).

## fn_800E33AC
worked:
- plane->scale in a local per loop; `plane1 = &w->plane[1]` for the second half; `j` before `i` (72.5 -> 98.27).
dead ends:
- huffDecode body variants (see Shared helpers): frames 0x38-0x60, none 0x50 with the other users intact.
next: Find the decode body that gives the target's 0x50 frame without r28.

## fn_800E3860
worked:
- fn_800E2310 kept out of line (see Build): 54.41 -> 93.77.
- Summed mean; unrolled diff/min/max pass; locals for shift and escape bounds; readEscaped; `mean` declared last
  (45 -> 93.77).
dead ends:
- Store-loop spellings (counters, row loops, sub-pointers, a storeBlock inline at 93.83 that still folds the indices).

## fn_800E3E3C
worked:
- Same src form as fn_800E32E8; `static inline copyRaw` for the mode-6 copy (55.5 -> 92.18).
- copyRaw as a 4-row loop stepping dst: frame 0x70 like the target (92.21).
dead ends:
- xOdd/yOdd locals (90); inline per-block or per-plane helpers (46, not inlined); a `src + off` temporary; copyRaw
  with a second row pointer (87.8); match_sweep (2 rounds, nothing).

## fn_800E40E4
worked:
- Scale hoisted, mode as u8, down neighbour fetched after left and right (97.4).
dead ends:
- match_sweep (2 rounds, nothing). Target numbers i r31, data r30, width r29, stride r28; ours puts the params first.

## fn_800E423C
worked:
- Rewritten in the target's shape (tag readers through w, three-plane cursor loops, chained data/dc stores, hoisted
  scale and escape bounds); per-plane cursor pointer; 1-D transition index; `lo` as if/else; readEscaped; tag bits
  through getBit (25.8 -> 97.31).
dead ends:
- Pointer-compare cursor loops (23-28); an inline readRun for the run loops (90.7; frame 0xB8, still short of 0xD8);
  match_sweep (2 rounds, nothing).

## fn_800E46D4
worked:
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).
dead ends:
- getBit in readMV (87.4; with an `int bit` local 94.85, frame 0x110); range wrap in an inline (73.3, 93.2 with
  getBit; frames 0x100 / 0x118); match_sweep (2 rounds, nothing).

## fn_800E4FF4 / fn_800E5940
worked:
- READ_BE32 macro; SETUP_STREAM with a `blocks` local; READ_TREE copies the reader into a local (50 -> 97.8 / 97.2).
dead ends:
- `blocks` / `w` declaration and assignment orders (no change); SETUP as a static inline on HVQM4Stream (97.38);
  READ_TREE as a static inline (4FF4 97.45, 5940 86.0).

## Open questions
- The three .bss tables (lbl_80328DA0 clamp, lbl_80328FA0 16-step reciprocal, lbl_80328FE0 1/n) keep their
  placeholder names. symbols.txt split lbl_80328FA0 (0x840) into 0x40 + lbl_80328FE0 0x800: fn_800E0488 fills them
  in two loops and fn_800E1708 / 1BB4 index the first only with a 4-bit difference.
- HVQM4Stream matches the first 0x10 bytes of HVQM4Reader (ptr, start, size, cur, mask), so the reader may be a
  {stream, tree} pair in the original. Measured only through a cast (see Shared helpers).
- fn_800E11C8 mixes `int` (cols, rows, copyW) and `s32` locals; the `int` ones are what the target's scheduling needs.
- Proposed names (not applied): fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj, fn_800E4B1C HVQM4BuffSize,
  fn_800E4B90 HVQM4SetBuffer, fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic,
  fn_800DFDD4 an IMA ADPCM audio decoder. Based on the public API shape; not checked against the library source.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
