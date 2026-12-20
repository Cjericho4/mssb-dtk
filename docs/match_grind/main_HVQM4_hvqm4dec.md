# main/HVQM4/hvqm4dec  (.text 99.60%, 28/33 functions matched)
readability pass pending: none

Build: `mw_version="GC/1.2.5"`, no extra flags (auto-inlining is on). The three helpers the target calls with bl are
kept out of line by their source shape: fn_800E0CC8 with a `value` local before the return, fn_800E20A0 / fn_800E2310
with the 16 multiply-adds written out (a loop there makes them small enough to inline).

HVQM4Work's old `reader[13]` is split by role (user-approved, offsets and object code unchanged): dcReader[3] 0x30D8,
dcRunReader[3] 0x3114, weightReader[3] 0x3150, valueReader[2] 0x318C, runReader[2] 0x31B4. The names describe use;
they are not the original names.

| function | status | pct | what is left |
|---|---|---|---|
| fn_800DFDD4 | pending | 99.88 | Nine register differences in the scalar header loop and its setup |
| fn_800E3860 | pending | 97.09 | Frame 0x110 vs 0x100; the store loop's first column reads through an acc pointer set before the sum loop, ours through an offset counter |
| fn_800E3E3C | pending | 96.56 | scale and the stream pointer swap r20 and r30; lumaBase is summed through r3 in the target |
| fn_800E423C | pending | 98.48 | First tag bit: the target keeps the flag (and the shared constant 1) in its spill slot |
| fn_800E46D4 | pending | 98.41 | Target frame 0x148 vs 0x110: 0x24 more below the cursor array, 0x14 above; callee-saved numbering |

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
- The channel-state write-back loop moved inside the frame loop; the target stores it after every frame, same final
  result (96.62, frame matches).
- Behaviour fix: the frame loop is `while (count != 0) { ...; count--; }`. The target enters at the bottom test
  (`b` to `cmplwi r7, 0`) and decrements with a separate `subi`, so a count of 0 (mode 1 with one sample) decodes
  nothing; the do/while ran the body first (96.62 -> 97.24).
- Put header parsing and the high-nibble reset inside `if (src != NULL)`. Return in the else arm. MWCC keeps the two branches after the reset. There is no need for a loop there.
- Use `(u16)(src[0] << 8) | (u8)(lo & ~0x7F)`. The low seven bits hold the index. The two casts and the complement mask make MWCC insert the high byte into the masked low byte in all eight unrolled iterations. A direct 0x80 mask reverses the insert.
- The scalar loop uses r10 for the state pointer and r9/r6 for the bytes. Retail uses r6 and r10/r9. There are nine register differences including the pointer setup. Separate channel counters, byte locals and a walking state pointer did not fix them.
next: compare the scalar pointer setup after loop unrolling with the state write-back loop. Keep the unrolled loads and the frame size.

## fn_800E3860
worked:
- fn_800E2310 kept out of line (see Build): 54.41 -> 93.77.
- Summed mean; unrolled diff/min/max pass; locals for shift and escape bounds; readEscaped; `mean` declared last
  (45 -> 93.77).
- Store loop as nested `i`/`j` loops (u32 j) indexing pred/acc with `i * 4 + j` (93.77 -> 94.36).
- `max = min = diff[0] = ...` gives the target's `mr r31, r30`; `min = max = ...` gives `addi r31, r30, 0`
  (96.93 -> 97.09). Separate statements score 95.7 to 96.7.
- Outer loop stepping the index (`for (i = 0; i < 16; i += 4)`, `pred[i + j]` / `acc[i + j]`): pred becomes one
  pointer walked by 8 per pass with offsets 0..7 and the index counter steps by 8, as in the target
  (94.36 -> 96.93). `(i << 2) + j` with `i < 4` gives the same code.
dead ends:
- Store-loop spellings (counters, row loops, sub-pointers, a storeBlock inline at 93.83 that still folds the indices).
- Nested loops with s32 j (93.26) or `dst[i * stride + j]` (88.9); match_sweep (once, nothing).
- The four stores written out per row, with `i += 4` or `i * 4`, u32 or s32 index, `1 + i`, `(s32)i + 1`: the
  frame becomes 0x100 like the target, but every acc read folds to `lwz n(r5)`; the target keeps `lwzx` for
  columns 1 to 3 (91.6 to 94.9).
- s32 or int index with s32 or u32 j (93.9 to 96.3); u8 or u16 (85.6); inner do/while (83.3); outer do/while
  (87.3); `*dst++` (95.5); the index advanced inside the inner loop (86.8, 93.3); j at function scope (same).
- A pointer stepped beside the index and not read (`p += 4` per row): removed, same code. Read as `p[j]` for all
  four columns: every read becomes `lwz n(r5)` (93.4).
- The diff/min/max pass as a loop: not fully unrolled (70.2).
- GC/1.1 and 1.2.5n give the same code for this function; 1.3 and 1.3.2 break the unit.
- A 4 by 4 accumulator, pointer aliases in the sum loop and separate row pointers in the output loop did not improve the score.
next: the target sets r5 to acc before the sum loop (`addi r5, r1, 0x88`, `addi r4, r5, 0`), leaves it alone
  there, then reads column 0 with `lwz 0(r5)` / `lwz 0x10(r5)` and steps it by 0x20, while columns 1 to 3 use a
  fresh acc base with `(i + n) << 2`. A probe with `p = acc;` before the sum loop, `dst[0]` read through `*p`,
  the inner loop from `j = 1` and `p += 4` gives exactly that (98.59; only r5/r6 swapped and the frame left), but
  nobody would write the loop that way. Find the natural form that makes column 0 a pointer; then the frame
  (ours has 0xC more below diff; no local or reader spelling changes it).

## fn_800E3E3C
worked:
- Same src form as fn_800E32E8; `static inline copyRaw` for the mode-6 copy (55.5 -> 92.18).
- copyRaw as a 4-row loop stepping dst: frame 0x70 like the target (92.21).
- No `plane` local, fields read as `w->plane[i].` (92.47).
- The motion-compensated cases share one `u8* ref = src + off;` inside the `else` of the raw-copy test: the target
  forms it once after the mode-6 branch (92.47 -> 93.68).
- `HVQM4PlaneCursor* c = &cursor[i];` at the top of the plane loop, as fn_800E32E8 has it, with no `cursor++`:
  w, the cursor and the plane pointer take the target's r31, r29 and r28 (93.68 -> 96.09). A walking `c` set
  before the loop scores 95.2 to 95.4.
- `s32 i, j;` at function scope and the loop locals declared src, index, offset, scale, stream: i, j, src, index
  and offset take r25 down to r21 as in the target (96.09 -> 96.56).
dead ends:
- lumaBase in the reference's order (90.2) or with `/ 2` (89.8); `(x >> 1)` first (no change).
- xOdd/yOdd locals (90); inline per-block or per-plane helpers (46, not inlined); a `src + off` temporary; copyRaw
  with a second row pointer (87.8); match_sweep (2 rounds, nothing).
- On the current form: the stream address passed without a local (94.3), an s32 scale (95.2), no scale local
  (94.2), stream declared first (96.0), a `dx` local (93.7), lumaBase with x first, without the inner
  parentheses or as an index into ref (94.0 to 96.56, none better).
next: scale is in r20 and the stream pointer in r30 in the target; ours has them the other way round, in all 120
  orders of the five loop locals and four spellings of the function-scope declarations. The target also adds `(x >> 1) + ref` into r3 before the row term; ours accumulates in
  r19.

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
- Direct mask reads, a tagFlag shift count and inline output pointers did not reproduce the first spill. The direct forms also changed the frame or the branch order.
next: The target's ternary result is the spilled flag itself (li 1, stw, lwz as the shift count; only the zero arm
  stores). Ours keeps it in r5 and stores at the join. Look for what lets the copy into the flag coalesce.

## fn_800E46D4
worked:
- Behaviour fix: mvx/mvy persist across macroblocks and reset to 0 only when the reference picture changes
  (target: `li r23/r24, 0` inside the change branch, `add r24, r24, r6`; reference getMVector accumulates) (94.85 -> 96.47).
- `refSet` declared before `w` (match_sweep) (97.02).
- `static inline readMV(reader, shift)`; shift and range in locals; cursor set-up after the two calls (83.7 -> 94.85).
- The second and third plane starts come from a local pointer (`p = outY + plane 0 pixels`, then `p += plane 1
  pixels`): the target chains them in r3 and keeps outY (97.02 -> 97.44; `outY +=` scores the same but
  overwrites the parameter's register).
- readMV adds `(!bit ? 0 : 1) << k`: the target loads 1, tests the bit and loads 0 on the zero arm with one
  `bne`. `(bit ? 1 : 0)` gives `beq` + `b` (97.44 -> 98.31; with the pointer 98.41).
dead ends:
- The reference's `getMVector(&mv, reader, bits)` as a static inline (96.11, frame 0x108); calling readMV from it
  leaves readMV out of line (74.4).
- The reference's helper layer (resetMCHandler, setMCTop, setMCTarget, setMCNextBlk, setMCDownBlk as static
  inlines): each one alone scores the same (reset 96.36), all together with getMVector 95.4; frame not reached.
- getBit in readMV (87.4; with an `int bit` local 94.85, frame 0x110); range wrap in an inline (73.3, 93.2 with
  getBit; frames 0x100 / 0x118); match_sweep (2 rounds, nothing).
- readMV with `bit << k` or `(bit != 0) << k` (89.2); an `s32 one` set by if/else in either order (96.9 to 97.8);
  the u8 bit read written out in place of READ_BIT (same). `mvx + x * 2` as the argument: same code.
next: the frame. An unused local array does reserve stack under GC/1.2.5 (a probe `s32 unused[9]` after the
  declarations grew the frame and scored 98.70), so the target's 0x24 below the cursor array and 0x14 above are
  most likely locals the function declares and never uses, or locals of helpers it inlines. Their real shape is not
  known; the public decoder's BpicPlaneDec is the place to look. Until then every stack offset and most
  callee-saved numbers differ.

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
  The three picture entry points are 100% but declared in libs/HVQM4/include/HVQM4/hvqm4dec.h and called from movie.c.
  The inline helpers here correspond to library functions that this build inlined: decode_PB_dc, readTree, getBit,
  getByte, decodeSOvfSym (readEscaped). fn_800DFDD4 is the IMA ADPCM audio decoder.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32,
  HVQM4AudioState*), compatible at the ABI level.
- Callee-saved numbering is the main residue in 10B4, 2AB0, 32E8, 3E3C and 46D4, with one shared pattern:
  the target gives the parameters (and their induction pointers) the lowest registers and the first loop counter
  r31; ours gives the parameters the highest. Same under GC/1.0-1.2.5n, so it comes from the source shape.
  Not explained by declaration order, an inline wrapper, or indexed vs walking cursors (see MCBlockDecDCNest).
  fn_800E32E8 breaks the pattern (target cursor r31), and matched fn_800E20A0 numbers its params r26-r31 in order.
  Dropping the `plane` local helped 32E8 and 3E3C only. The reference's helper layering did not help anywhere it was
  tried (2C18, 46D4, MCBlockDecDCNest); the original 1.3 code is not split along the reference's (1.5) function lines below the
  bl boundaries.
- HVQM4Plane +0x10 / +0x18 are the per-macroblock block index and pixel offset tables (reference: mcb_offset /
  pb_offset), now arrays.
