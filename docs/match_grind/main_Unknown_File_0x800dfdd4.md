# main/Unknown/File_0x800dfdd4  (.text 98.38%, 24/33 functions matched)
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
| fn_800E10B4 | pending | 94.13 | Callee-saved numbering (k is r15 in the target), an extra copy for prev |
| fn_800E2AB0 | exhausted | 91.27 | Target keeps &plane->data in r30; callee-saved numbering |
| fn_800E2C18 | pending | 94.28 | Target strength-reduces the unrolled loop; row 1 s0 is a copy of row 0 s1 |
| fn_800E32E8 | exhausted | 93.88 | Callee-saved numbering (cursor, scale) |
| fn_800E3860 | pending | 93.77 | Final store loop: target addresses acc[i+1..3] through lwzx with (i+n)*4 |
| fn_800E3E3C | exhausted | 92.21 | Callee-saved numbering (target: w r31, cursor r29, plane r28) |
| fn_800E423C | pending | 98.48 | First tag bit: the target keeps the flag (and the shared constant 1) in its spill slot |
| fn_800E46D4 | pending | 94.85 | Target frame 0x148 vs 0x108 (likely inline locals), keeps mvx/mvy = 0 in registers |

## Shared helpers
- SETUP_STREAM starts at the block base and advances by the header offset. The inline readTree takes the
  tree and stream separately from the reader before applying the sign and shift parameters.
- Each HVQM4Cell holds a base byte followed by a mode byte, as read by MCBlockDecDCNest. A post-increment
  on the cell pointer when writing mode gives the chroma stores in Ipic_BasisNumDec.
  MCBlockDecDCNest walks plane and cursor together with the loop locals declared before both pointers.
- `decodeSymbol` reads the tree before the bit cursor. It handles weights and decode_PB_cc run lengths.
  Return the leaf directly. This gives both fn_800E1708 and fn_800E1BB4 a 0x30-byte frame.
- `huffDecode` keeps the bit and value locals for Ipic_BasisNumDec and decode_PB_cc.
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
  The target builds it as rlwinm(lo & 0x80) + rlwimi(hi << 8).

## fn_800E10B4
worked:
- fn_800E0CC8 kept out of line (see Build): 41.42 -> 94.13.
- Readers addressed as `&w->dcReader[k]` and run reader through its own array; delta as `(s16)` of readEscaped;
  `val = pred + delta`, next predictor loaded, then `*dst = val`; cols declared before dst/rows; `n` before `pred`
  (70 -> 94.13).
dead ends:
- delta as s16 (87.5); prev/pred/n back in the row block (93.5); delta/val at top; for loop for n; u8 val.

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

## fn_800E423C
worked:
- Typed HVQM4Cell base, BOOL tagFlag, readTagBit inline, tagFlag before state and col before row, j local
  to the DC loop. Matches the 0xD8 frame and spill slots. Advance the transition pointer by row then state.
- The DC loop is a `static inline decode_PB_dc(w, cursor)` (the library function of that name) with its own `i` and `j` at the top, plane fields read as
  `w->plane[i].` and `&w->dcReader[i]` passed straight to readEscaped: fixes the counter / reader base registers
  and keeps the 0xD8 frame (a `plane` local there moves every spill slot by 4).
dead ends:
- No type conflicts or raw reads. The closest matched instruction runs in fn_800E0904 and fn_800E0CC8
  cover bit refill, not the initial mode flag.
- First bit via READ_BIT, getBit, flag-return and out-parameter inlines, ternary or if/else with int/s32/u32
  flags, and reader locals. The target reuses the 1 stored at sp+0x84 as the mask shift. Ours keeps it in r5.
- DC loop in the body: declaration and load order, counter scope and widths, explicit reader pointer. Cursor pointer
  comparisons paired with readRun inline on the reader or work/index both lose the unrolled loops.
- decode_PB_dc with `j` declared after index/scale, plane before cursor, a walking cursor parameter, or the index
  read inside the subscript.
- Row start / next block / next row / DC reset as inlines with their own counters (frame changes, no gain).
- First bit without the nested readTagBit -> getBit pair (value-first, early-return, if/else forms, a wrapper inline,
  an init helper writing flag and run through pointers): the frame drops to 0xC8 or the result still joins in r5.
  readTagBit return / shift / flag type combinations are neutral. Initialising tagFlag does not change the join.
- The reference shape in full (spread_PB_descMap: init/get helpers for both run-coded tags writing value and count
  through pointers or an RLDecoder struct): 85 to 89, the values go to memory. A `getBit` returning `bit ? 1 : 0` as
  s16 (the reference's 1.3 form) adds an extsh and shrinks the frame; as int/s32 it is neutral or loses the frame.
- `tagFlag = !tagFlag` / `1 - tagFlag`; readRun inline for the run sums; match_sweep after the decode_PB_dc change.
next: The target's ternary result is the spilled flag itself (li 1, stw, lwz as the shift count; only the zero arm
  stores). Ours keeps it in r5 and stores at the join. Look for what lets the copy into the flag coalesce.

## fn_800E46D4
worked:
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).
dead ends:
- getBit in readMV (87.4; with an `int bit` local 94.85, frame 0x110); range wrap in an inline (73.3, 93.2 with
  getBit; frames 0x100 / 0x118); match_sweep (2 rounds, nothing).

## Open questions
- Mode 6 is the raw block path in IntraAotBlock and fn_800E3E3C. No HVQM4 mode enum is in the headers.
  A stream pointer followed by a row pointer and a four-row countdown matches the raw copy in IntraAotBlock.
- The three .bss tables (lbl_80328DA0 clamp, lbl_80328FA0 16-step reciprocal, lbl_80328FE0 1/n) keep their
  placeholder names. symbols.txt split lbl_80328FA0 (0x840) into 0x40 + lbl_80328FE0 0x800: fn_800E0488 fills them
  in two loops and fn_800E1708 / 1BB4 index the first only with a 4-bit difference.
- HVQM4Stream matches the first 0x10 bytes of HVQM4Reader (ptr, start, size, cur, mask), so the reader may be a
  {stream, tree} pair in the original. Measured only through a cast (see Shared helpers).
- fn_800E11C8 mixes `int` (cols, rows, copyW) and `s32` locals; the `int` ones are what the target's scheduling needs.
- Reference: github.com/Tilka/hvqm4 `h4m_audio_decode.c`, a public HVQM4 1.3/1.5 decoder. Its `symbols.inc` lists
  the function symbols of the debug HVQM4 SDK build (README: "PK: Out of the Shadows" links it, nothing inlined);
  the bodies and comments are the reimplementer's.
  Checked against the reference body, arguments and callers: Ipic_BasisNumDec, IntraAotBlock, decode_PB_cc,
  MCBlockDecDCNest (applied), fn_800E423C spread_PB_descMap, fn_800E2898 IpicBlockDec, fn_800E46D4 BpicPlaneDec,
  fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic.
  Proposed from argument lists and position in the call graph only, not checked line by line:
  fn_800E0488 init_global_constants (not in symbols.inc), fn_800E07E8 setHVQPlaneDesc (not in symbols.inc),
  fn_800E0904 _readTree, fn_800E0CC8 decodeHuff, fn_800E10B4 IpicDcvDec, fn_800E11C8 MakeNest,
  fn_800E156C WeightImBlock, fn_800E1708 GetAotBasis, fn_800E1BB4 GetMCAotBasis (not in symbols.inc),
  fn_800E20A0 GetAotSum, fn_800E2310 GetMCAotSum, fn_800E29DC IpicLineDec, fn_800E2AB0 IpicPlaneDec,
  fn_800E2B8C initMCHandler, fn_800E2C18 _MotionComp, fn_800E32E8 MotionComp, fn_800E3860 PrediAotBlock,
  fn_800E3E3C MCBlockDecMCNest, fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj,
  fn_800E4B1C HVQM4BuffSize, fn_800E4B90 HVQM4SetBuffer.
  The three picture entry points are 100% but declared in include/Unknown/File_0x800dfdd4.h and called from movie.c.
  The inline helpers here correspond to library functions that this build inlined: decode_PB_dc, readTree, getBit,
  getByte, decodeSOvfSym (readEscaped). fn_800DFDD4 is the IMA ADPCM audio decoder.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
