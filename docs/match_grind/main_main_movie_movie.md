# main/main/movie/movie  (.text 93.11%, 21/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800AD6BC | pending | 98.78 | The raw audio capacity and the format byte swap r4 and r6. |
| YUV2RGB | pending | 56.88 | The clamp loads keep a 0xA00 displacement, which MWCC gives only without loop optimisation. |
| YUV2RGB_ | pending | 48.84 | Same clamp addressing as YUV2RGB, then the RGB565 pair packing. |

## fn_800AD6BC
worked:
- One local holds the DMA length first and the running total after it: `size = lbl_803CBAE4;`, the audio blocks
  rounded with `size`, then `size = player->videoCapacity; size = ALIGN32(size);` and the sum. The three reads of
  the global through that local and the two-step video size give the target's instruction order (83.88 -> 98.06).
- Declarations in the order audio, blocks, pixels, size, sample put the sample product in r11 and the DMA length
  in r10 (98.06 -> 98.78). Seven of the 24 orders tried give this.
dead ends:
- A separate local for the DMA length or for the video capacity (84.2); fn_800AD500's locals (width, height, a, b,
  texSize, blockSize, frameSize) with one return expression or a running sum (0 to 83.7).
- For the last two registers (the raw audio capacity is in r4 and the format in r6 in the target; ours swaps them):
  all 24 orders of the first four statements, a texSize, format, frame or `sample + 2` local at every declaration
  position, a u8 pair for the sampling factors, the raw capacity kept in `blocks`, `size` or `audio` first (72.5
  to 89.8), the rounding split into two or three statements, operand orders in the rounding (84.5 to 88.4),
  `1 + format`, `2 *` and `<< 1` for the doubled texture, the sum regrouped (70.0 to 98.4).
- decomp-permuter: 11 minutes from the 83.88 form (its best pointed at the shared local) and 17 minutes from the
  98.06 form at -j 12: nothing past the declaration order.
- Tests with separate width, height and sampling locals, repeated audio alignment, a shift local and two texture additions kept the register swap or changed the schedule. The best form still has nine differences.
next: only r4/r6 differ, in nine instructions. Both are compiler temporaries, so look for what changes their
  order of creation: the audio rounding or the texture shift reached through a macro or inline shared with
  fn_800AD500.

## YUV2RGB

The table at 0x803CBB08 selects YUV2RGB_ first and YUV2RGB second.
The GX formats at 0x803CBAD8 are 4 and 6. Each RGBA8 tile stores 32 bytes of
alpha and red, then 32 bytes of green and blue. Flush both cache lines after
the second pair of rows.

The target reads every clamp entry as `add rA, table, Y` / `add rB, rA, colour` /
`lbz 0xa00(rB)`: the table plus the luma offset is one pointer per pixel, shared
by the three channels, and 0xA00 stays the load's displacement. Ours shares
`colour + 0xA00` and uses `lbzx` (24 loads each way).

dead ends:
- The six tables as separate arrays: MWCC pools them from the start of the
  unit's .data and keeps each base in a register. The target's base is the
  table itself, so it is one object behind one pointer.
- Direct access to the global in place of the `table` local: the base is formed
  later and the clamp loads stay `lbzx`.
- Clamp pointers (`&table->clamp[Y]`), the table offset by Y
  (`(MovieColorTable*)((u8*)table + Y)` then `->clamp[colour]`), `(p + colour)[0xA00]`,
  s16 colour terms, u32 or s16 luma, operand order: all `lbzx`.
- The null tests as `!y`, `y == 0`, `NULL == y`, with casts: `cmplwi` each time;
  the target loads 0 into r0 once and uses `cmplw` for both.
- GC/1.2.5, 1.2.5n, 1.3.2, 2.0, 2.5 and 2.7 at -O4: same `lbzx` form in a reduced test.

What decides it: in a reduced test the offset-table form compiles to the
target's addressing in straight-line code and at `optimization_level 2`, and to
`lbzx` as soon as the code is inside any loop at level 3 or 4 (do/while, for,
while, goto). So the two converters were not optimised like the rest of
movie.c. Probes on the real functions, RGBA8 pair in the offset-table form:
- `optimization_level 2` around both: YUV2RGB 60.6, 24 of 24 clamp loads in the
  target's form.
- `opt_loop_invariants off` and `opt_strength_reduction off` at level 4: 61.4;
  both are needed for the clamp form (either one alone leaves `lbzx` in the
  reduced test).
- Those two with `opt_propagation off`: YUV2RGB 71.7, YUV2RGB_ 55.8 (its pair
  still in the old form), saved registers from r19 as in the target. With
  `opt_common_subs off` as well: 77.0 and 63.8.
- `global_optimizer off` alone gives the target's null tests (`li r0, 0`, then
  `cmplw` for both pointers) but keeps `lbzx` (54.3); the opt_ pragmas after it
  change nothing, and `optimization_level` after it overrides it.
- `optimization_level 0`, with or without `always_inline on`: 0.
- The whole file at level 2 breaks 16 matched functions, and at level 3 one
  (fn_800AD500), so the setting covers only these two functions.
next: the converters sit between fn_800ADD70 and fn_800AE5B8 with their own
table, strings and function-pointer table, which fits a separate source file
built with other flags as well as a pragma region. Deciding that needs a
`splits.txt` change (try the pair as its own unit, find the flags there) or a
pragma, and neither is allowed in a matching run without the evidence. The
target looks like code built with propagation, common subexpressions, loop
invariants and strength reduction all off, so the source has to spell out what
the optimiser would otherwise share: one pointer per luma sample, the row
pointer the first store walks, and `dst + offset` formed again in each pass.
Find the one setting that gives both the null tests and the clamp form, then
write the two bodies literally against it.

## YUV2RGB_

Each RGB565 tile stores 32 bytes. Use six green bits. The first blue value
in each pair has an arithmetic right shift after a mask. The second uses
a rotate and insert. Keep the cache flush on the last pair of rows.
Same clamp addressing and same cause as YUV2RGB.

## Open questions

- Check the range of the color table for extreme chroma values. A local
  instruction comparison covered 35 synthetic frames per format. The output
  bytes and cache-line addresses agreed for those frames. Playback is untested.
- Compare the exception tables after each code change. In the current object,
  two bytes differ in `extab` (+0x58 and +0x60). Five differ in `extabindex`.
  Check frame sizes and code lengths for the four functions above.
  The color tables, error strings, and small data now match. Keep the unit
  NonMatching until the code and both exception sections match.
