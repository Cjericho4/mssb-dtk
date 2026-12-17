# main/Unknown/File_0x800dfdd4  (.text 98.13%, 18/33 functions matched)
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
| fn_800E10B4 | pending | 94.28 | Callee-saved numbering; prev is computed into a temp and copied (target: straight into its register) |
| fn_800E2580 | pending | 98.36 | Mode-6 copy: the `*cursor` temp is r3 and `dst + stride` r5 in the target, swapped here |
| fn_800E2AB0 | exhausted | 91.27 | Target keeps &plane->data in r30; callee-saved numbering |
| fn_800E2C18 | pending | 98.39 | Row pointer d is r9 and s1 r8 in the target, swapped here (all four cases) |
| fn_800E32E8 | pending | 94.80 | Callee-saved numbering: target cursor r31 / scale r24, ours scale r31 / cursor r22 |
| fn_800E33AC | pending | 98.27 | Frame 0x50 vs 0x68 (inline slots); volatile numbering |
| fn_800E3860 | pending | 94.36 | Final store loop: target unrolls 2 rows per pass and indexes acc[i*4+1..3] with lwzx |
| fn_800E3E3C | pending | 92.47 | Callee-saved numbering (target: w r31, cursor r29, plane r28) |
| fn_800E40E4 | pending | 97.38 | Register numbering |
| fn_800E423C | pending | 98.10 | Frame 0xA8 vs 0xD8; tag bits: target stores the getBit result into the run value's slot per branch |
| fn_800E46D4 | pending | 97.02 | Target frame 0x148 vs 0x110: 0x24 more below the cursor array, 0x14 above |
| fn_800E4FF4 | pending | 97.84 | First SETUP: target keeps `blocks` in r0, ours folds +0x48; READ_TREE reader address computed late |
| fn_800E5940 | pending | 97.19 | No lead logged |

## Shared helpers
- `decodeWeight` reads the tree from the indexed plane before it forms the reader pointer.
  Return the leaf directly. This gives both fn_800E1708 and fn_800E1BB4 a 0x30-byte frame.
- `huffDecode` keeps the bit and value locals for fn_800E0D60 and fn_800E33AC.
  fn_800E10B4, fn_800E3860 and fn_800E423C call fn_800E0CC8 out of line.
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
- Header as one 16-bit value masked with 0xFF80 / 0x7F (u16 93.7, s32 93.8, s16 91.6); the reference's
  `sample = hi; sample <<= 8; sample |= lo & 0x80` (83.2).
  The target builds it as rlwinm(lo & 0x80) + rlwimi(hi << 8).

## fn_800E0D60
dead ends:
- `v2` local, inner `s16 v`, `(u8)v`, V store first; match_sweep (2 rounds, nothing).
- `(v >> 0) & 0xF` and `(u8)v & 0xF` (no change); the reference's `& 0xFFFF` on the decode (99.01); stores before the
  run read (91.4).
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
- The reference's getDeltaDC as `static inline s32 getDeltaDC(w, k, s32* run)` with an `s16 delta` inside (target's
  extsh pair and k in r15 now match); n/prev/pred declared in the row block, n first (94.28).
dead ends:
- delta as s16 (87.5); prev/pred/n back in the row block (93.5); delta/val at top; for loop for n; u8 val.
- getDeltaDC returning s16 (89.1) or with an s32 delta (92.0, 85.5); the reference's running u8/s32 `value` loop (85).
- With getDeltaDC: other declaration orders for prev/pred/n (94.06); match_sweep (once, nothing).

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
- Vertical and bilinear cases: row 1 starts with `s0 = s1; s1 += srcStride;` (94.3 -> 98.39).
dead ends:
- Bilinear case as a row loop with pointers (61.1) or as the reference's nested i/j loop (68.2).
- The reference's helper layer: four static inline per-case helpers behind the same if chain (98.07); behind the
  reference's nested `if (yFrac == 0)` dispatch (95.72, and 2C18 then inlines into its callers).
- Copy case as a static inline helper (98.20); s0/s1/d declaration orders (no change or 98.20); d set before s0 (97.5).
- match_sweep (1 round after the row-reuse change, nothing).
next: The d/s1 swap is the same in every case, so look for one shared cause (yFrac live into the cases, or per-case
  inline helpers as in the reference's _MotionComp_00..11).

## fn_800E32E8
worked:
- `s32 off = *offset++` before the call; `x & 1` / `y & 1` at the call; `s32 i, j;` at the top;
  `u8* pred = src + off;` before the call (70.8 -> 93.88).
- No `plane` local: every field read as `w->plane[i].` (93.88 -> 94.80).
dead ends:
- The reference's MotionComp shape (per-plane px/py, `(py >> 1) * width + (px >> 1)`, indexed blockOffset[j]),
  with or without hpel locals (48.6, 58.1); src terms in y-then-x order (81.9).
- Declaration order of plane/offset/src/scale (no change); `s32 scale` (91.2); cursor[i] (92.1, 93.0 without plane);
  match_sweep with --perm (nothing).

## fn_800E33AC
worked:
- plane->scale in a local per loop; `plane1 = &w->plane[1]` for the second half; `j` before `i` (72.5 -> 98.27).
dead ends:
- huffDecode body variants (see Shared helpers): frames 0x38-0x60, none 0x50 with the other users intact.
- The reference's decode_PB_cc shape (indexed blockIndex[i], run test first, huff != 0 first; u8 or u32 tag; with
  early return or else) (50.8-51.4).
next: Find the decode body that gives the target's 0x50 frame without r28.

## fn_800E3860
worked:
- fn_800E2310 kept out of line (see Build): 54.41 -> 93.77.
- Summed mean; unrolled diff/min/max pass; locals for shift and escape bounds; readEscaped; `mean` declared last
  (45 -> 93.77).
- Store loop as nested `i`/`j` loops (u32 j) indexing pred/acc with `i * 4 + j` (93.77 -> 94.36).
dead ends:
- Store-loop spellings (counters, row loops, sub-pointers, a storeBlock inline at 93.83 that still folds the indices).
- Nested loops with s32 j (93.26) or `dst[i * stride + j]` (88.9); match_sweep (once, nothing).

## fn_800E3E3C
worked:
- Same src form as fn_800E32E8; `static inline copyRaw` for the mode-6 copy (55.5 -> 92.18).
- copyRaw as a 4-row loop stepping dst: frame 0x70 like the target (92.21).
- No `plane` local, fields read as `w->plane[i].` (92.47).
dead ends:
- lumaBase in the reference's order (90.2) or with `/ 2` (89.8); `(x >> 1)` first (no change).
- xOdd/yOdd locals (90); inline per-block or per-plane helpers (46, not inlined); a `src + off` temporary; copyRaw
  with a second row pointer (87.8); match_sweep (2 rounds, nothing).

## fn_800E40E4
types: plane offsets are `blockIndex[4]` / `blockOffset[4]` (the reference's mcb_offset / pb_offset); target has no
  mode-8 branch here, unlike the reference (1.5).
worked:
- Scale hoisted, mode as u8, down neighbour fetched after left and right (97.4).
dead ends:
- match_sweep (2 rounds, nothing). Target numbers i r31, data r30, width r29, stride r28; ours puts the params first.
- The reference's indexed shape (cursor[i], plane->blockIndex[j], neighbours through data[(idx +- n) * 2]) (86.2);
  the reference's u32 mode / base (94.9, 94.1, both 91.7); no plane local (no change);
  cursor[i] instead of cursor++ (97.30, 97.38 with data before plane); body as a static inline behind a wrapper (82.9).
- Diagnosis: GC/1.0, 1.1, 1.2.5n give the same scores for the whole unit, 1.3 and later are far worse, so the
  numbering is not a compiler-version effect.

## fn_800E423C
worked:
- Rewritten in the target's shape (tag readers through w, three-plane cursor loops, chained data/dc stores, hoisted
  scale and escape bounds); per-plane cursor pointer; 1-D transition index; `lo` as if/else; readEscaped; tag bits
  through getBit (25.8 -> 97.31).
- lbl_800E82D8 as `[2][3]` indexed `[bit ? 1 : 0][state]` directly (target: mulli 0xC, base held in a stack slot;
  the reference's mcbtypetrans[2][3]) (97.31 -> 98.10).
dead ends:
- match_sweep after the table change (once, nothing).
- `[2][3]` through a `const s32 (*)[3]` local (96.35); tagFlag / lo straight from getBit or as if/else (95.1-97.1).
- Pointer-compare cursor loops (23-28); an inline readRun for the run loops (90.7; frame 0xB8, still short of 0xD8);
  match_sweep (2 rounds, nothing).

## fn_800E46D4
worked:
- Behaviour fix: mvx/mvy persist across macroblocks and reset to 0 only when the reference picture changes
  (target: `li r23/r24, 0` inside the change branch, `add r24, r24, r6`; reference getMVector accumulates) (94.85 -> 96.47).
- `refSet` declared before `w` (match_sweep) (97.02).
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).
dead ends:
- The reference's `getMVector(&mv, reader, bits)` as a static inline (96.11, frame 0x108); calling readMV from it
  leaves readMV out of line (74.4).
- The reference's helper layer (resetMCHandler, setMCTop, setMCTarget, setMCNextBlk, setMCDownBlk as static
  inlines): each one alone scores the same (reset 96.36), all together with getMVector 95.4; frame not reached.
- getBit in readMV (87.4; with an `int bit` local 94.85, frame 0x110); range wrap in an inline (73.3, 93.2 with
  getBit; frames 0x100 / 0x118); match_sweep (2 rounds, nothing).

## fn_800E4FF4 / fn_800E5940
worked:
- READ_BE32 macro; SETUP_STREAM with a `blocks` local; READ_TREE copies the reader into a local (50 -> 97.8 / 97.2).
dead ends:
- `blocks` / `w` declaration and assignment orders (no change); `i` as u32/int, in block scope, or a while loop
  (no change; target gives the final loop's i r30 and the plane pointer r28, ours the reverse);
- READ_TREE setting the two globals before taking the reader / tree (95.9 / 94.0, and without the `_r` local 94.5 / 93.2); SETUP as a static inline on HVQM4Stream (97.38);
  READ_TREE as a static inline (4FF4 97.45, 5940 86.0).

## Open questions
- Callee-saved numbering is the main residue in 10B4, 2AB0, 32E8, 3E3C, 40E4, 46D4 and 4FF4, with one shared pattern:
  the target gives the parameters (and their induction pointers) the lowest registers and the first loop counter
  r31; ours gives the parameters the highest. Same under GC/1.0-1.2.5n, so it comes from the source shape.
  Not explained by declaration order, an inline wrapper, or indexed vs walking cursors (see fn_800E40E4).
  fn_800E32E8 breaks the pattern (target cursor r31), and matched fn_800E20A0 numbers its params r26-r31 in order.
  Dropping the `plane` local helped 32E8 and 3E3C only. The reference's helper layering did not help anywhere it was
  tried (2C18, 46D4, 40E4); the original 1.3 code is not split along the reference's (1.5) function lines below the
  bl boundaries.
- Reference source: Tilka/hvqm4 on GitHub (`h4m_audio_decode.c`, LGPL), a bit-exact clean-room decoder of HVQM4 1.3/1.5
  written against the unoptimised SDK in "PK: Out of the Shadows". It gives the SDK's function names and helper
  boundaries (our fn_ -> its name): 0488 init_global_constants, 07E8 setHVQPlaneDesc, 0904 _readTree, 0CC8 decodeHuff,
  0D60 Ipic_BasisNumDec, 10B4 IpicDcvDec, 11C8 MakeNest, 156C WeightImBlock, 1708/1BB4 GetAotBasis/GetMCAotBasis,
  20A0/2310 GetAotSum/GetMCAotSum, 2580 IntraAotBlock (OrgBlock inlined), 2898 IpicBlockDec, 29DC IpicLineDec,
  2AB0 IpicPlaneDec, 2B8C initMCHandler, 2C18 _MotionComp, 32E8 MotionComp, 33AC decode_PB_cc, 3860 PrediAotBlock,
  3E3C MCBlockDecMCNest, 40E4 MCBlockDecDCNest, 423C spread_PB_descMap, 46D4 BpicPlaneDec. Its code is restructured,
  so use it for logic and helper boundaries, not statement order. Its audio decoder is hcs's, not Hudson's.
- The three .bss tables (lbl_80328DA0 clamp, lbl_80328FA0 16-step reciprocal, lbl_80328FE0 1/n) keep their
  placeholder names. symbols.txt split lbl_80328FA0 (0x840) into 0x40 + lbl_80328FE0 0x800: fn_800E0488 fills them
  in two loops and fn_800E1708 / 1BB4 index the first only with a 4-bit difference.
- HVQM4Plane +0x10 / +0x18 are the per-macroblock block index and pixel offset tables (reference: mcb_offset /
  pb_offset), now arrays.
- HVQM4Stream matches the first 0x10 bytes of HVQM4Reader (ptr, start, size, cur, mask), so the reader may be a
  {stream, tree} pair in the original. Measured only through a cast (see Shared helpers).
- fn_800E11C8 mixes `int` (cols, rows, copyW) and `s32` locals; the `int` ones are what the target's scheduling needs.
- Proposed names (not applied): fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj, fn_800E4B1C HVQM4BuffSize,
  fn_800E4B90 HVQM4SetBuffer, fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic,
  fn_800DFDD4 an IMA ADPCM audio decoder. Based on the public API shape; not checked against the library source.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
