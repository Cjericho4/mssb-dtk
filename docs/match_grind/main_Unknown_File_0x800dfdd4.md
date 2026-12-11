# main/Unknown/File_0x800dfdd4  (.text 88.67%, 10/33 functions matched)

Build: `mw_version="GC/1.2.5"`, no extra flags. The `-inline noauto` flag was removed on 2026-12-10 (user decision:
per-file flags and pragmas are not allowed as levers). Without it, MWCC auto-inlines three helpers the target calls
with bl. This is the main lead for the file (95.93 -> 88.67 when the flag went):
- fn_800E0CC8 (Huffman decode) into fn_800E10B4 (94.13 -> 41.42) and fn_800E423C (97.31 -> 49.85);
- fn_800E20A0 into fn_800E2580 (98.36 -> 24.13);
- fn_800E2310 into fn_800E3860 (93.77 -> 54.41).
Tried on fn_800E0CC8: `for (;;)` with an if-break stops the inlining (10B4 and 423C back to 94.13 / 97.31) but drops
fn_800E0CC8 to 86.18 (`int bit` outside the loop: same; return inside the loop 67.76). `for (node = root; node >= 0x100;)`
and a ternary node step keep it at 100 / 97.11 but it is still inlined. Next: a body shape the auto-inliner
rejects that still compiles to the target, and the same for fn_800E20A0 / fn_800E2310.

HVQM4Work's old `reader[13]` is split by role (user-approved, offsets and object code unchanged): dcReader[3] 0x30D8,
dcRunReader[3] 0x3114, weightReader[3] 0x3150, valueReader[2] 0x318C, runReader[2] 0x31B4. The names describe use;
they are not the original names.

| function | status | pct | what is left |
|---|---|---|---|
| fn_800DFDD4 | pending | 96.62 | Header sample insert form; target hoists `channels - 8` into r10 |
| fn_800E0488 | pending | 87.87 | Needs the reciprocal and clamp tables defined in this TU (see Open questions); the .bss split now exists |
| fn_800E0904 | pending | 99.83 | Frame is 0x30 in the target, 0x28 here |
| fn_800E0D60 | pending | 99.95 | One volatile register in the chroma store |
| fn_800E10B4 | pending | 41.42 | Auto-inlined helper (see Build); before that: Callee-saved numbering (k is r15 in the target), an extra copy for prev |
| fn_800E11C8 | pending | 99.00 | No lead logged |
| fn_800E156C | exhausted | 29.18 | Table pointer lands in r0, so every `tbl[x]` is add + lbz (120 vs 104 instructions) |
| fn_800E1708 | pending | 98.57 | Frame 0x38 vs 0x30; address `add` operand order |
| fn_800E1BB4 | pending | 98.64 | Same as fn_800E1708 (chroma) |
| fn_800E20A0 | pending | 98.82 | Target frame is 0x10 smaller (block at sp+0x24, not +0x30) |
| fn_800E2310 | pending | 98.82 | Same as fn_800E20A0 (chroma) |
| fn_800E2580 | pending | 24.13 | Auto-inlined helper (see Build); before that: No lead logged |
| fn_800E2AB0 | exhausted | 91.27 | Target keeps &plane->data in r30; callee-saved numbering |
| fn_800E2C18 | pending | 94.28 | Target strength-reduces the unrolled loop; row 1 s0 is a copy of row 0 s1 |
| fn_800E32E8 | exhausted | 93.88 | Callee-saved numbering (cursor, scale) |
| fn_800E33AC | pending | 98.27 | Frame 0x40 vs 0x50; volatile numbering |
| fn_800E3860 | pending | 54.41 | Auto-inlined helper (see Build); before that: Final store loop: target addresses acc[i+1..3] through lwzx with (i+n)*4 |
| fn_800E3E3C | exhausted | 92.18 | Frame 0x70 vs 0x68; callee-saved numbering |
| fn_800E40E4 | pending | 97.38 | Register numbering |
| fn_800E423C | pending | 49.85 | Auto-inlined helper (see Build); before that: Frame 0xA8 vs 0xD8 (spill slots); i/j register pairs; transition add order |
| fn_800E46D4 | pending | 94.85 | Target frame 0x148 vs 0x108, keeps mvx/mvy = 0 in registers |
| fn_800E4FF4 | pending | 97.84 | First SETUP folds `blocks` into displacements in the target |
| fn_800E5940 | pending | 97.19 | No lead logged |

## Shared helpers
- `huffDecode` / `getBit` static inlines replace the HUFF_DECODE macro (fn_800E0D60, 1708, 1BB4, 33AC). The frame
  size follows the inline's locals (old MWCC gives each its own slot). Body variants tried once more (no `value`,
  no `bit`, no tree local, `int` bit, u8 / s32 returns): none is a pure gain across the four users, so the body stays.
  fn_800E10B4, fn_800E3860 and fn_800E423C call fn_800E0CC8 out of line, as the target does.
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

## fn_800E0488
next: Unblocked (2026-12-11). The unit now owns `.bss 0x80328DA0-0x803297E0` (lbl_80328DA0 0x200, lbl_80328FA0 0x840; docs/splits.md). Define the reciprocal and clamp tables in this .c.

## fn_800E0904
worked:
- READ_BIT as `cur & mask`, then `mask >>= 1` (99.83).
dead ends:
- Leaf-computation rewrites did not reproduce the 8-byte-larger frame.

## fn_800E0D60
worked:
- rows/cols loaded unsigned (behaviour fix: the old s16 sign-extended counts over 32767); cols loaded once, inner
  for loop; huffDecode inline; declaration order run, out, rows, cols, readers; `out += 2` per branch;
  declare-then-assign in load order with its own `run2` (99.95).

## fn_800E10B4
worked:
- Readers addressed as `&w->dcReader[k]` and run reader through its own array; delta as `(s16)` of readEscaped;
  `val = pred + delta`, next predictor loaded, then `*dst = val`; cols declared before dst/rows; `n` before `pred`
  (70 -> 94.13).
dead ends:
- delta as s16 (87.5); prev/pred/n back in the row block (93.5); delta/val at top; for loop for n; u8 val.

## fn_800E156C
worked:
- The target's intermediate terms (up - down, left - right, up + left - 2b, mid +- sum/difference) (12 -> 29).
dead ends:
- Global table, stepped dst, inline terms, two declaration orders, declare-then-assign, tbl declared first: all keep
  the table pointer in r0.
- DO NOT APPLY the sweep_wins.json `type` entry for this function (`s32 ul` -> u32): it changes `>> 3` on negative sums.

## fn_800E1708 / fn_800E1BB4
worked:
- Pixel steps inside the expression (`*(p = src + colStep)`, `*(p += colStep)`); `u8* src` declared after min/max;
  src built in two steps (`src = (u8*)(base + row * stride); src += col;`); seed `min = max = out[0] = ...`
  (93.6 -> 98.6).
dead ends:
- Other declaration orders (92.1-95.1); separate seed stores; a reader local (98.14); `s32 v`.
next: The target materialises &weightReader[k] but loads the tree from w + k*20 directly; a decode written
differently for these two may explain the frame.

## fn_800E20A0 / fn_800E2310
worked:
- u32 counter for the unrolled 16-step loop; chained clear storing out[15] first; summed expression (87.2 -> 98.8).

## fn_800E2580
worked:
- Mode-6 raw copies row by row; the weighted path steps dst itself (62.6 -> 98.4). The shared copyRaw inline lowers
  it (97.64), so it keeps its own copy.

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
next: Find the decode body that gives the target's 0x50 frame without r28.

## fn_800E3860
worked:
- Summed mean; unrolled diff/min/max pass; locals for shift and escape bounds; readEscaped; `mean` declared last
  (45 -> 93.77).
dead ends:
- Store-loop spellings (counters, row loops, sub-pointers, a storeBlock inline at 93.83 that still folds the indices).

## fn_800E3E3C
worked:
- Same src form as fn_800E32E8; `static inline copyRaw` for the mode-6 copy (55.5 -> 92.18).
dead ends:
- xOdd/yOdd locals (90); inline per-block or per-plane helpers (46, not inlined); a `src + off` temporary.

## fn_800E40E4
worked:
- Scale hoisted, mode as u8, down neighbour fetched after left and right (97.4).

## fn_800E423C
worked:
- Rewritten in the target's shape (tag readers through w, three-plane cursor loops, chained data/dc stores, hoisted
  scale and escape bounds); per-plane cursor pointer; 1-D transition index; `lo` as if/else; readEscaped; tag bits
  through getBit (25.8 -> 97.31).
dead ends:
- Pointer-compare cursor loops (23-28); an inline readRun for the run loops (90.7).

## fn_800E46D4
worked:
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).

## fn_800E4FF4 / fn_800E5940
worked:
- READ_BE32 macro; SETUP_STREAM with a `blocks` local; READ_TREE copies the reader into a local (50 -> 97.8 / 97.2).

## Open questions
- Proposed names (not applied): fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj, fn_800E4B1C HVQM4BuffSize,
  fn_800E4B90 HVQM4SetBuffer, fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic,
  fn_800DFDD4 an IMA ADPCM audio decoder. Based on the public API shape; not checked against the library source.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
