# main/Unknown/File_0x800dfdd4

Status: in progress (Opus pass, session 2: 64.04% -> 88.81%, 12 functions matched; session 3: -> 95.44%; session 4: -> 95.93% .text)

Unit: 0% -> 64.04%.  .data (IMA tables), .rodata (mode transition table) and .sbss are 100%.

Inlining (S3): the unit is now built with `extra_cflags=["-inline noauto"]` instead of the old
`#pragma dont_inline on` in front of fn_800E0CC8 (and a stray `#pragma dont_inline reset`). Both stop the compiler
auto-inlining fn_800E0CC8 into its callers, and every function scored identically after the swap. The difference:
the pragma stayed on to the end of the file, so no `static inline` after fn_800E0CC8 was ever inlined. The S1/S2
note "GC/1.2.5 does not inline static inline here" was caused by that pragma, not by the compiler. With
noauto, `static inline` helpers work, and fn_800E3E3C's raw copy is one now (copyRaw).
Decision (user, S4): `-inline noauto` stays in configure.py for this unit. Do not bring back the `#pragma dont_inline`
form and do not add `dont_inline` pragmas to this file; if a function needs inlining blocked, report it instead.

Compiler: this unit is built with `mw_version="GC/1.2.5n"` (configure.py), like File_0x800a1a70 -- the small-frame prologue
(`mflr; stw r0,4(r1); stwu r1,-N(r1)`) identifies the old compiler. Switching to it took the unit from ~49% to ~64%.

What it is: Hudson's HVQM4 movie decoder (version string "HVQM4 1.3"), called only from Unknown/movie.c: video is
decoded plane by plane (Huffman trees + 4x4 block modes, motion compensation), audio is 4-bit IMA ADPCM
(lbl_80117FE0 = index adjust table, lbl_80118020 = 89-entry step table). The entry points match the shape of the public
HVQM4 decoder API (InitDecoder / InitSeqObj / BuffSize / SetBuffer / DecodeIpic / DecodePpic / DecodeBpic); the names below
are proposals from that shape and the movie.c call pattern -- not verified against the library source.

| Function | Target / ours size | Before (S1) | After (S2) | Status | Role |
|---|---|---|---|---|---|
| fn_800DFDD4 | 1716 / 1716 | 85.7 | 96.62 (S3) | pending | IMA ADPCM audio decode (header mode + nibble loop, ring buffer output) |
| fn_800E0488 | 864 / 864 | 87.87 | 87.87 | blocked | builds the saturation table and 1/n reciprocal tables |
| fn_800E07E8 | 284 / 284 | 79.55 | 100.0 | matched | initialises one plane record from the sequence header |
| fn_800E0904 | 964 / 964 | 80.89 | 99.83 | pending | reads a Huffman tree from the bit stream (recursive) |
| fn_800E0CC8 | 152 / 152 | 86.26 | 100.0 | matched | decodes one Huffman symbol |
| fn_800E0D60 | 852 / 852 | 77.58 | 99.95 (S3) | pending | decodes the run-length coded flat planes |
| fn_800E10B4 | 276 / 276 | 60.33 | 94.13 (S3) | pending | decodes the DC planes (delta + escape sums + zero runs) |
| fn_800E11C8 | 932 / 932 | 93.4 | 99.0 | pending | fetches a block of plane 0 with edge mirroring |
| fn_800E156C | 412 / 412 | 12.25 | 29.18 | exhausted | 4x4 block from a base level and four edge samples |
| fn_800E1708 | 1196 / 1196 | 47.69 | 98.57 (S4) | pending | luma 4x4 motion block fetch + weight |
| fn_800E1BB4 | 1260 / 1260 | 46.2 | 98.64 (S4) | pending | chroma 4x4 motion block fetch + weight |
| fn_800E20A0 | 624 / 624 | 87.19 | 98.82 | pending | accumulates weighted luma blocks |
| fn_800E2310 | 624 / 624 | 87.19 | 98.82 | pending | accumulates weighted chroma blocks |
| fn_800E2580 | 792 / 792 | 62.6 | 98.36 | pending | reconstructs a 4x4 block (raw or weighted) |
| fn_800E2898 | 324 / 324 | 96.91 | 100.0 | matched | one 4x4 block of a plane by mode code |
| fn_800E29DC | 212 / 212 | 97.92 | 100.0 | matched | one row of blocks |
| fn_800E2AB0 | 220 / 220 | 75.05 | 91.27 (S4) | exhausted | one whole plane of blocks |
| fn_800E2B8C | 140 / 140 | 94.29 | 100.0 | matched | sets up the three plane cursors |
| fn_800E2C18 | 1744 / 1744 | 45.54 | 94.28 | pending | half-pel 4x4 motion compensation |
| fn_800E32E8 | 196 / 196 | 58.18 | 93.88 (S4) | exhausted | motion-compensates a macroblock in all planes |
| fn_800E33AC | 1204 / 1204 | 66.89 | 98.27 (S3) | pending | reads the per-block mode tags |
| fn_800E3860 | 1500 / 1500 | 45.13 | 93.77 (S4) | exhausted | predicted luma block with DC + contrast corrections |
| fn_800E3E3C | 680 / 680 | 55.54 | 92.18 (S3) | exhausted | predicted-picture block decode |
| fn_800E40E4 | 344 / 344 | 79.48 | 97.38 | pending | intra block reconstruction per plane |
| fn_800E423C | 1176 / 1176 | 24.94 | 97.31 (S3) | pending | picture tag / DC decode loop |
| fn_800E46D4 | 1012 / 1012 | 81.51 | 94.85 (S3) | pending | predicted picture loop (motion vectors) |
| fn_800E4AC8 | 32 / 32 | 100.0 | 100.0 | matched | HVQM4InitDecoder (proposed name) |
| fn_800E4AE8 | 52 / 52 | 100.0 | 100.0 | matched | HVQM4InitSeqObj (proposed name) |
| fn_800E4B1C | 116 / 116 | 69.79 | 100.0 | matched | HVQM4BuffSize (proposed name) |
| fn_800E4B90 | 1124 / 1124 | 97.97 | 100.0 | matched | HVQM4SetBuffer (proposed name) |
| fn_800E4FF4 | 2344 / 2344 | 49.96 | 97.84 | pending | HVQM4DecodeIpic (proposed name) |
| fn_800E591C | 36 / 36 | 100.0 | 100.0 | matched | HVQM4DecodePpic (proposed name) |
| fn_800E5940 | 2544 / 2544 | 51.67 | 97.19 | pending | HVQM4DecodeBpic (proposed name) |

## Log
- [S1] switched the unit to GC/1.2.5n: prologues and the sraw/li idiom for `mask >>= 1` now match (49% -> 64%).
- [S1] bit reads are the READ_BIT macro (a `static inline` readBit was not inlined at -inline auto); the shift goes through a local `_one = 1` to get `li; sraw`.
- [S1] Huffman decode is inlined (HUFF_DECODE) in fn_800E0D60 / fn_800E1708 but called in fn_800E10B4 / fn_800E3860: fn_800E0CC8 is wrapped in `#pragma dont_inline`.
- [S1] counted loops are plain `for` loops over 16 / 4 elements; the compiler unrolls them like the target in most places.
  next (pending rows): scheduling / register allocation only for the 80-98% rows. The low rows are structural:
  fn_800E156C (12%: the target factors the 2*base terms differently; my vertical/horizontal ramp form is semantically identical),
  fn_800E423C (25%: uninitialised-variable paths and loop nesting differ), fn_800E1708/1BB4 (47%: the pixel min/max loop reloads from out[] after each store),
  fn_800E2C18 and fn_800E3860 (45%).
- [S2] functions put in address order (fn_800E40E4 before fn_800E423C; fn_800E46D4 before the API entry points; fn_800E4B90 / fn_800E4FF4 before fn_800E591C); the report is unchanged by the move.
- readability pass: done for the 100% rows (nothing to replace: no enums for these values); the structs HVQM4Seq / Work / Plane / Reader / Stream / Tree / BlockCtx / PlaneCursor / AudioState document the layouts.

- [S2 Opus] compiler GC/1.2.5n -> GC/1.2.5: the plain 1.2.5 epilogue (`mtlr` before `addi r1`) is what the target has
  (fn_800E4B90 97.3 -> 100, fn_800E0904 -> 99.8); GC/1.0 / 1.1 score the same, 1.1p1 is worse, 1.3.x does not build the file.
- [S2] READ_BIT is `cur & mask` then `mask >>= 1` (no `_one` local): the li/sraw idiom comes from the compiler for the
  plain shift. Lifted fn_800E0904, 0CC8 (100), 0D60, 33AC, 1708, 1BB4, 46D4.
- [S2] fn_800E29DC: `*(u16*)(ctx->code += 2)` (the old compiler reuses the stored value instead of reloading);
  fn_800E2898: one `row` pointer stepped by stride; fn_800E4B1C: each quarter size computed next to its sampling test,
  `>> 1` for the half (non-negative); fn_800E4B90: `if ((buf->landscape = ...) != 0)` and chained reader tree
  assignments in the target's store order.
- [S2] fn_800E0904: the target frame is 8 bytes larger (0x30 vs 0x28); leaf-computation rewrites did not reproduce it.

- [S2] fully unrolled 16-step loops: with an `s32` counter GC/1.2.5 keeps a `cmpwi i,16; bge` guard in front of the
  unrolled body; the target has none, which a `u32` counter reproduces (fn_800E20A0 / 2310 87.2 -> 98.8, together with
  the chained `out[0] = ... = out[15] = 0` clear -- the target stores out[15] first -- and the summed expression).
  Remaining there: the target frame is 0x10 smaller (block at sp+0x24, not +0x30).
- [S2] fn_800E2B8C: `data2 = data = plane->data` and PlaneCursor.blockStep is u16 (sth without extsh; also lifts 423C/46D4).
- [S2] fn_800E11C8: the clamp ifs test `cols < blockW` first; declaration order from a sampled search (99.0).
- [S2] fn_800E0488: the target addresses the reciprocal tables as lbl_80328DA0 + 0x200 / + 0x240 from one base register,
  i.e. lbl_80328DA0 and lbl_80328FA0 were defined in this TU. The .bss range 0x80328DA0-0x803297E0 is not in this unit's
  split (proposal below); expressing it through casts on lbl_80328DA0 scored lower, so the draft stays.

- [S2] GC/1.2.5 does not inline `static inline` here, so readBE32 was a real call in the decode entry points:
  READ_BE32 is a macro now. SETUP_STREAM takes a `blocks = data + 0x48 / 0x4C` local, tests `size == 0` first and
  chains `ptr = start = ...`; READ_TREE copies the reader into a local first (fn_800E4FF4 50 -> 97.8,
  fn_800E5940 52 -> 97.2). Left: the first SETUP folds `blocks` into displacements.
- [S2] old-compiler idioms that keep the stored value instead of reloading it: `a = (b = x) + k` (fn_800E07E8 -> 100),
  single ternary stores for hShift / vShift, `ctx.lower = (ctx.code = ctx.upper = data) + ...` (fn_800E2AB0 81).
- [S2] fn_800E40E4: scale hoisted into a local, mode as u8, the down neighbour fetched after left / right (97.4;
  register numbering left).
- [S2] fn_800E156C rewritten with the target's intermediate terms (up - down, left - right, up + left - 2b, ... and
  mid +- their sum / difference); semantically the same ramps, 12 -> 29%. The target interleaves these with the loads;
  the order here is still the source order.

- [S2] GC/1.2.5 will not fully unroll the nested 4x4 loops the target unrolls (whatever counter types / pointer forms
  were tried), so the 4x4 bodies are written out:
  - fn_800E1708 / 1BB4: pixel 0 seeds `max = min = out[0] = ...`, then MINMAX_PIX for pixels 1..15 with the row / column
    pointer steps of the target; `if ((out[n] = v) > max)` keeps the stored byte for the first compare and reloads
    for the assignment and the min test, as the target does. The two code bytes are `*w->stream[k].ptr++`. 49 -> 93.5.
  - fn_800E2C18: the four half-pel cases spelled out row by row (s0 / s1 / d row pointers). 45.5 -> 94.3. Left:
    the target is a strength-reduced unrolled loop (row 1's s0 is a copy of row 0's s1), which makes one fewer live
    register; here the xy case needs r31 and a stack frame.

- [S2] fn_800E2580 / fn_800E3E3C: the mode-6 raw copies are written out row by row (row pointer = dst + stride, then
  += stride); fn_800E2580's weighted path steps dst itself. 62.6 -> 98.4 / 55.5 -> 81.
- [S2] fn_800E3860: mean is one summed expression; the diff / min / max pass is unrolled with
  `if ((diff[n] = pred[n] - mean) < min)` (declare max before min for the target's registers); shift and the escape
  bounds are loaded into locals before the decode loops; the reciprocal is `((s32*)(tbl + 0x240))[max - min]`
  (= lbl_80328FA0[0x10 + ...]); `dc + contrast * diff + acc` and the final store loop walks rows. 45 -> 92.9.
- [S2] fn_800E10B4: rows / cols / run / pred are ints (lhz + cmpwi in the target), stride * 2 hoisted per plane. 60 -> 70.
- [S2] fn_800E32E8: scale hoisted, src = ref + (x >> ...) + (y >> ...) * width. 60 -> 71.

- [S2] fn_800DFDD4: channels is an int parameter (the target compares it with cmpwi and never masks it; movie.h's u8
  prototype passes a zero-extended value, so behaviour is the same), and the header byte src[1] is read once. 85.7 -> 91.2.
- Left (S2): fn_800E423C (25.8%) keeps seq, row, col, state, tagFlag and the transition table in stack slots in the
  target (register pressure in the original); fn_800E156C's term order; fn_800E33AC / 0D60 / 46D4 scheduling;
  fn_800E0488 needs the .bss tables in this TU (split proposal below).

## Session 3 (Opus)
fn_800E423C
  baseline: 25.80%
  [1] rewrite after the target's shape: tag readers addressed through w (no reader locals), transitions set after the
      header reads, cursor loops over three planes, `data = data2 += ...` and `data[idx*2] = dc += sum` chained,
      scale / escapeLow / escapeHigh hoisted into locals  -> 87.43% (kept)
  [2] cursor loops spelled `for (i...) { HVQM4PlaneCursor* c = &cursor[i]; ... }` (the target keeps cursor+52 / +104
      in r15 / r14 across the row loop) -> 94.70% (kept). Pointer-compare loops (`c < cursor + 3`, end pointer, while)
      collapse to 23-28%; count-down 86.9; `c = cursor` + `c++` in body 89.3.
  [3] state==0 loop: `HVQM4Reader* reader = &w->reader[i]` local, c / plane / reader declared in the target's
      induction order -> 96.15 -> 96.95 (kept)
  [4] transition lookup: 1-D `transitions[(bit ? 1 : 0) * 3 + state]` 96.85 beats the 2-D table and every
      pointer-arithmetic spelling (96.15); the target adds transitions + bit*12 first then lwz 0(r) -- not reproduced.
  [5] declaration order of the spilled locals, i/j placement, while vs for loops: no effect (spill slot order and
      the target's 64-byte larger frame unchanged); `s32 row = 0` / transitions initialised at the top: worse.
  [6] match_sweep 2 rounds: `lo` as if/else -> 97.03 (kept).
  Left: frame 216 vs 152 (spill slots at sp+116.. vs sp+56..; slot order seq,row,col,state,tagFlag,transitions in the
  target), i / reader-base and j / index register pairs swapped, the transition add order.

fn_800E156C (second visit; objdiff diff 26.95%, report 29.18%)
  The real problem is size: ours is 120 instructions vs 104 because the table pointer lands in r0, so every
  `tbl[x]` becomes add + lbz instead of lbzx (r0 cannot be a base register). The target keeps it in r5.
  [1] table indexed as the global directly / dst stepped instead of a row pointer -> 26.97 / 26.95, still r0
  [2] terms written inline in the stores (no p/m/n/q locals), declaration orders A (dv, dh, sum, diff first) and B
      -> 25.6 / 24.4 / 30.3 (A with dst), all still 120 instructions
  [3] declare-all-then-assign (target-like C89 order), q/dmr swapped -> 26.95 / 28.20, still 120
  [4] tbl declared first -> 120 instructions
  [5] match_sweep 2 rounds -> 34.03 with `s32 ul` -> u32 (rejected: changes the >> 3 to a logical shift on negative
      sums, i.e. behaviour) plus base2 de-initialised; the decl swaps it found are <1.5 points each.
      DO NOT APPLY the fn_800E156C `type` entry in docs/match_grind/sweep_wins.json (`s32 ul` -> u32): it is recorded
      there as a score win, but it changes behaviour.
  exhausted: no form found that keeps the table pointer out of r0.

fn_800E10B4
  baseline: 70.04% (objdiff diff)
  [1] readers addressed in the loop body (`&w->reader[k]`) instead of locals: gives the target's peeled
      `mulli k*20` reader induction -> 69.1 alone, 70.5 with [2]
  [2] delta as s32 = (s16)sum (same value as the old s16 delta) -> 71.4 alone
  [3] run reader as `&w->reader[k] + 3` (folds into the same induction as the target's +12564; `&w->reader[k + 3]`
      recomputes (k+3)*20) -> 77.72 (kept with [1][2]). Readers 0-2 / 3-5 / 6-8 / 9-10 / 11-12 look like separate
      arrays in the original work struct; restructuring HVQM4Work was not tried.
  [4] prev / pred / n declared at function level and assigned per row -> 78.16 (kept)
  [5] `val = pred + delta` temporaries (s32 / u8, chained), `(u8)*dst` reload, for loop for n, do/while k: <=0.06
  Left: frame 96 vs 88 (target has 8 more bytes), callee-saved numbering (target: k = r15, w = r21), one extra
      `mr` for prev in ours.

fn_800E32E8
  baseline: 70.80%
  [1] `s32 off = *offset++;` then the call (the target loads and steps offset before the call) -> 82.86 (kept)
  [2] `x & 1` / `y & 1` written at the call instead of xFrac / yFrac locals (the compiler still hoists them) -> 92.24 (kept)
  [3] src as `ref + ((x >> ..) + (y >> ..) * width)` -> 92.35 (kept); ref + y*w + x orders, dx / dy locals: 64-79
  [4] yFrac declared first, cursor[i] / `c = &cursor[i]` instead of cursor++: <= +0.1 or worse; sweep: nothing new
  Left: callee-saved numbering (target: cursor r31, plane r30, x / y r22 / r23; ours cursor r22).
  [5] (S4) `s32 i, j;` at the top (or j before plane) 93.16; plus `u8* pred = src + off;` before the call (target
      forms src+off before dst) -> 93.88 (kept). pred alone 93.06, dst temp 93.16, scale first: no change,
      scale as s32 90.51, cursor[i] 91.80. Left: cursor/scale register numbering -> exhausted.

fn_800E33AC
  baseline: 72.50%
  [1] plane->scale loaded into a local for each loop (the stores through data may alias it, so the target's
      single load and the 8x unrolled ctr loop in the mode-1 path need the local) -> 97.20 (kept)
  [2] second half: `HVQM4Plane* plane1 = &w->plane[1]` and index2 / scale2 through it -> 98.17 (kept)
  [3] sweep: `s32 j;` declared before `s32 i;` -> 98.24 (kept)
  [4] HUFF_DECODE as a static inline function (needs inlining enabled, see above): 97.30, but the frame becomes
      0x50 like the target (ours 0x40). A nested inline getBit gives 98.27 with a 0x38 frame; ternary node step
      98.30. Not kept (with the macro the frame is wrong; with the inline one register too many). Lead: the original
      probably did use an inline Huffman decoder; find the body shape that gives the 0x50 frame without r28.
  Left: frame 0x40 vs 0x50, volatile register numbering in both paths.

fn_800E3E3C
  baseline: 81.03%
  [1] same src form and `x & 1` / `y & 1` as fn_800E32E8; lumaBase as `ref + (x >> 1) + ((..) * width - 0x20)`
      -> 84.29 (kept). lumaBase as s32, assigned after the declarations, through cursor->ref: no change.
  [2] mode-6 raw copy as `static inline void copyRaw(u8* dst, s32 stride, u8** stream)` -> 92.18 (kept).
      Using the same helper in fn_800E2580 lowers it (98.36 -> 97.64; its copy computes the second row pointer
      first), so fn_800E2580 keeps its own copy.
  Left: frame 0x70 vs ours 0x68 (another inline in the original?), callee-saved numbering (target w r31,
      cursor r29, plane r28; ours w r23).
  [3] (S4) `xOdd = x & 1` / `yOdd = y & 1` locals (target computes them into r26/r27 up front), both orders, at the
      top or before i: 89.97-90.15. Inline helpers for the per-block body or the whole per-plane loop: 46 (they are
      not inlined, too large or wrong shape). `s32 i, j;` / j before plane: no change. `src + off` temp: 92.17.
      Second visit, nothing new -> exhausted.

HVQM4Work readers (S3, approved by the user): `reader[13]` is split into the groups the code uses. The offsets did not
change, and the object disassembly (with relocations) is byte-identical to before:
  dcReader[3] 0x30D8 (tree 0, signed; DC sums in fn_800E10B4 / fn_800E423C, DC + contrast in fn_800E3860),
  dcRunReader[3] 0x3114 (tree 1; DC zero runs in fn_800E10B4), weightReader[3] 0x3150 (tree 2; block weights in
  fn_800E1708 / fn_800E1BB4), valueReader[2] 0x318C (tree 3; flat-plane / block-tag values, luma then chroma),
  runReader[2] 0x31B4 (tree 1; their zero runs). Names come from how each group's decoded values are used. They are
  not the original names.

Leads for other functions now that static inline works: the target frames are larger than ours in fn_800E423C
(+0x40), fn_800E10B4 (+8), fn_800E33AC (+0x10) and fn_800E3E3C (+8). That is consistent with inlined helpers in
the original (an inline function's locals keep their own stack slots), e.g. the "sum escape-coded values" loop
shared by fn_800E10B4 / fn_800E423C, the tag-run reads in fn_800E423C, and the Huffman decode.

Inline Huffman decode (S3): `static inline getBit(reader)` (returns `bit != 0`) and `huffDecode(reader)` (bit taken
into an `int bit` local, result through an `s16 value` local) replace the HUFF_DECODE macro everywhere it was used
(fn_800E0D60, fn_800E1708, fn_800E1BB4, fn_800E33AC; each scores the same or higher). fn_800E0CC8 is still the
out-of-line copy and is still called by fn_800E10B4 / fn_800E3860 / fn_800E423C / readMV.
  The frame size depends on how many locals the inline body has (old MWCC gives each inlined local its own slot). In
  fn_800E0D60, getBit + `int bit` + `value` gives the target's 0x48. The plain body gives 0x30, getBit without the
  `bit` local 0x20, and READ_BIT macro + `value` + a copied flag 0x48 as well. With the chosen body, fn_800E33AC is
  0x68 vs 0x50 and fn_800E1708 / 1BB4 are 0x40 vs 0x30, so no single body matches every frame yet. Lead: those
  functions may use a differently written decode.

Huffman decode body (S4, one pass as the user asked; not kept). The helper body was varied while every user of
huffDecode kept calling it (fn_800E0D60 / 1708 / 1BB4 / 33AC; base 99.95 / 98.57 / 98.64 / 98.27):
  no `value` local: 0D60 99.93, rest same. `if (getBit(reader))` without the `bit` local (with or without `value`):
  0D60 99.93, 1708 98.59, 1BB4 98.66, 33AC same. No tree local (reader->tree each time): 84.67 / 96.31 / 96.50 /
  90.29. getBit with an `int` bit: all four down 1-3 points. getBit returning u8: 0D60 99.93. getBit returning s32,
  `u8 bit` in the loop, tree / node assigned after the declarations: no change or 0D60 99.93.
  None is a pure gain, so the current body stays. fn_800E423C / fn_800E10B4 / fn_800E3860 call fn_800E0CC8 out of
  line, as the target does, so the helper does not apply there.

fn_800E1708 / fn_800E1BB4 (S4; the same edits in both)
  baseline: 93.65% / 93.88%
  [1] pointer steps inside the pixel expression: `MINMAX_PIX(n, *(p = src + colStep))`, `*(p += colStep)` (the target
      keeps p in one register) -> 94.97 / 95.13 (kept). Only the `p +=` ones: no change. `*(src += rowStep)`: no gain.
  [2] src address as `(u8*)(base + row * stride) + col` -> +0.07 (kept; superseded by [4]). `(u8*)base + ...`,
      `row * stride + base`: same; col first: worse.
  [3] `u8* src;` declared after min / max (target gives src a later volatile register) -> 96.73 / 96.89 (kept).
      min / max first: 92.95-94.43; max before min: 95.09; colStep / rowStep before code: 92.08.
  [4] src in two steps, `src = (u8*)(base + row * stride); src += col;` -> 98.36 / 98.45 (kept).
  [5] seed as `min = max = out[0] = ...` -> 98.57 / 98.64 (kept). Separate stores: 94.27 / 96.27.
  [6] decode: reader local (98.14), `w->weightReader + k`, no `v` local, `s32 v`: no change or worse.
  Left: frame 0x38 vs 0x30, `add` operand order for the address (target: mul + base, col + src), and the target
      materialises &weightReader[k] while loading the tree from w + k*20 + 0x3160 directly; ours folds both.
      Lead: a decode helper written differently for this function (see the inline Huffman note).

fn_800E2AB0
  baseline: 81.24%
  [1] `u16 stride = plane->width` (target keeps a 16-bit copy) declared before cols -> 84.60
  [2] `s32 skip = plane->stride * 2` local (loaded before the data pointer) -> 90.35 (kept with [1])
  [3] `step = plane->width << 2` -> 90.62 (kept)
  [4] `u8** data = &plane->data` reproduces the target's 7-register frame (it keeps &plane->data in r30) -> 91.27,
      not kept: an unnatural pointer to a field; the real cause is unknown. cols as u16, ctx.k set later, no step local: worse.
  Left: the &plane->data register, callee-saved numbering.
  [5] (S4) no plane local, every field read as `w->plane[index].` -> 91.27 (kept; same score as [4] in natural form).
      Mixed form (plane local, data read through `w->plane[index].data` in both places) 91.55: not kept, mixed
      access to the same struct reads as an artefact. Only the second data read through the index: 90.62.
      Second visit, nothing further -> exhausted.

fn_800E0D60
  baseline: 82.89%
  [1] rows / cols as s32 (the target loads them with lhz and compares with cmpwi; the old s16 draft sign-extended
      them, which differs only for counts over 32767), cols loaded once with an inner `for (i = 0; i < cols; i++)`
      (ctr loop as in the target) -> 91.54
  [2] huffDecode inline instead of the macro -> 94.20
  [3] declaration order run, out, rows, cols, readers (volatile registers follow declaration order) -> 95.62
  [4] `out += 2` / `outU += 2` / `outV += 2` written in each branch (the target repeats them per branch) -> 97.90
  [5] declare-then-assign in the target's load order; the chroma half gets its own `run2` -> 99.78; else branch
      `out += 2` before `run--` -> 99.93; getBit + value inline body -> 99.95 (kept)
  Left: one volatile register in the chroma store (clrlwi r11 vs r3).

fn_800E46D4
  baseline: 83.74%
  [1] READ_MV macro replaced by `static inline s32 readMV(reader, shift)` (Huffman high part + READ_BIT low bits),
      shift and range loaded into locals before the call, wrap written in the caller; cursor set-up after the two calls
      in the target's order with `data2 = data = plane->data` chained; for loops -> 94.85 (kept)
  [2] readMV with getBit (87.4), `bit << k` without the ternary (87.4), readMV taking and returning the accumulated
      mv with the wrap inside (92.9 / 86.1), `cursor[2].outY = (cursor[1].outY = ...) + ...` chain (93.8), 5-instruction
      bit idiom (94.4): all worse.
  Left: the target's frame is 0x148 vs ours 0x108 with two more callee-saved registers; it keeps mvx / mvy = 0 in
  registers and adds the delta (ours folds the 0); bit branch polarity (bne vs beq+b).

fn_800E10B4 (second visit)
  [6] escape-coded sum as `static inline s32 readEscaped(w, reader)` -> 78.59, and the frame becomes the target's 0x60
  [7] `val = pred + delta; pred = (*(prev += 2) + (u8)val + 1) >> 1; *dst = val;` (the target stores after the
      predictor load) and cols declared before dst / rows -> 93.91 (kept)
  [8] sweep: `s32 n;` declared before `s32 pred;` -> 94.13 (kept)
  delta as s16 (87.5), prev / pred / n back in the row block (93.5), delta / val at top, for loop for n, u8 val: no gain.
  Left: callee-saved numbering (k is r15 in the target), the extra copy for prev.
readEscaped is also used in fn_800E423C (97.03 -> 97.07) and fn_800E3860 (92.88 -> 93.63; its frame now matches).
It returns s32: fn_800E423C adds the sum to dc without truncation, and fn_800E10B4 truncates with (s16) at the call.
fn_800E423C: the tag bits read with getBit instead of READ_BIT -> 97.31 (frame 0xA8 vs the target's 0xD8). A readRun
inline for the `do { run += v } while (v >= 0xFF)` loops dropped it to 90.7. The HUFF_DECODE macro is gone (unused).

fn_800DFDD4
  baseline: 91.23%
  [1] the state write-back loop moved inside the do / while (the target stores the channel state after every
      sample frame; same final result) -> 96.62 (kept). Frame now matches.
  [2] header sample spelled every other way (operand order, hi / lo locals and types, + vs |, src[1] read twice,
      masked big-endian forms): no gain. The target builds it as rlwinm(lo & 0x80) + rlwimi(hi << 8); ours as
      slwi(hi) + rlwimi(lo).
  [3] sweep 1 round: nothing.
  Left: the header sample insert form, and the target keeps `channels - 8` hoisted in r10 for the unrolled store loop.

fn_800E3860
  baseline: 92.88% -> 93.63% with readEscaped (above)
  [1] final store loop: separate s32 / u8 / s16 counter, row loop with j*4 indices, flat 16-loop with `j & 3`,
      row pointer per row, p / a sub-pointers, static inline storeBlock(dst, stride, pred, acc, shift, tbl) with
      s32 / u32 counter: best 93.83 (u32 storeBlock) but still folds the indices. Not kept. The target is unrolled
      2x with acc[i+1..3] / [i+5..7] addressed through lwzx with (i+n)*4 computed from a counter, which nothing
      here reproduces.
  Left: that loop, and one register pair in the escape bounds.
  [2] (S4) sweep: `s32 mean;` declared last -> 93.77 (kept). Store-loop spellings `acc[1 + i]`, `(acc + 1)[i]`,
      acc term first: no change; dc/contrast folded into the store loop (no first loop): 85.21. The target keeps
      acc[i] in a stepped pointer but computes (i+1..3)*4 for lwzx; ours folds all four. Second visit -> exhausted.

## Open questions
- fn_800E0488 is BLOCKED (not exhausted): the split below was tried by the coordinator in an earlier round. It
  caused a dtk link-order cycle and was reverted; docs/splits.md round 4 says the common .bss region needs per-TU
  common splits first. Do not retry the split until that is done.
- Split proposal (tried, reverted; see above): add `.bss start:0x80328DA0 end:0x803297E0` to Unknown/File_0x800dfdd4.c (lbl_80328DA0
  clamp table 0x200 + lbl_80328FA0 reciprocal tables 0x840), then define both in C.
- Proposed names (not applied; symbols.txt untouched): fn_800E4AC8 HVQM4InitDecoder, fn_800E4AE8 HVQM4InitSeqObj, fn_800E4B1C HVQM4BuffSize, fn_800E4B90 HVQM4SetBuffer, fn_800E4FF4 HVQM4DecodeIpic, fn_800E591C HVQM4DecodePpic, fn_800E5940 HVQM4DecodeBpic, fn_800DFDD4 an IMA ADPCM audio decoder.
- movie.h declares fn_800DFDD4 as (void*, void*, u8, u32, u32, void*); ours is (u8*, s16*, u8, u32, u32, HVQM4AudioState*), compatible at the ABI level.
- fn_800E4B1C: the target uses srawi/addze for `/ 4` of the u16 width/height; ours emits srwi because the fields are unsigned.
