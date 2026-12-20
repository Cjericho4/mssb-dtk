# main/main/movie/movie  (.text 92.54%, 20/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800AD6BC | pending | 83.88 | Schedule the aligned workspace sizes. |
| fn_800ADC40 | pending | 93.42 | Keep the thread stack address and size as separate additions. |
| YUV2RGB | pending | 56.88 | Recover table addressing and register lifetimes for RGBA8. |
| YUV2RGB_ | pending | 48.84 | Recover the RGB565 pair packing sequence. |

## fn_800AD6BC

The calculation includes two aligned textures and six aligned frames.
The audio length rounds up to a multiple of the DMA length, then scales by 28.
The target starts with the sampling factors in r4 and r0, then reuses r4 for
the audio length. Test a shared block-size expression with fn_800AD500.

## fn_800ADC40

The control and decode stacks start at work offsets 0x2500 and 0x3500.
The target adds the stack sizes in separate instructions before OSCreateThread.
MWCC folds each sum. A local pointer, an array member and an inline helper
with the size as an argument produced the same result.

## YUV2RGB

The table at 0x803CBB08 selects YUV2RGB_ first and YUV2RGB second.
The GX formats at 0x803CBAD8 are 4 and 6. Each RGBA8 tile stores 32 bytes of
alpha and red, then 32 bytes of green and blue. Flush both cache lines after
the second pair of rows. The target reads the clamp table with
`lbz 0xA00(reg)`. MWCC tends to share the clamp base and use `lbzx`.

## YUV2RGB_

Each RGB565 tile stores 32 bytes. Use six green bits. The first blue value
in each pair has an arithmetic right shift after a mask. The second uses
a rotate and insert. Keep the cache flush on the last pair of rows.

## Open questions

- Check the range of the color table for extreme chroma values. A local
  instruction comparison covered 35 synthetic frames per format. The output
  bytes and cache-line addresses agreed for those frames. Playback is untested.
- Compare the exception tables after each code change. In the current object,
  two bytes differ in `extab` (+0x58 and +0x60). Five differ in `extabindex`.
  Check frame sizes and code lengths for the four functions above.
  The color tables, error strings, and small data now match. Keep the unit
  NonMatching until the code and both exception sections match.
