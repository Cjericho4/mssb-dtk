# main/Unknown/File_0x800bde8c  (.text 87.24%, 16/21 functions matched)
readability pass pending: fn_800BDEA0, fn_800BDF70, setVectors, fn_800BEB3C, returnMtxPtr, returnDrawShadows, GetDrawShadows, DrawShadows, updateVectorInArray, fn_800BEC00, loadTlutRelated, maybeUpdateFunctionPointer, fn_800BF048, fn_800BF058, ShouldDrawShadows

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800BDFE0 | pending | 89.96 | no note in primary log |
| fn_800BE09C | pending | 99.79 | no note in primary log |
| fn_800BE158 | pending | 83.44 | no note in primary log |
| fn_800BE498 | pending | 82.80 | no note in primary log |
| fn_800BEC30 | pending | 80.79 | no note in primary log |

## fn_800BE498
dead ends:
- Unlogged first draft: 6.81 (772 bytes vs 1388). Replaced by a rewrite from the asm.

## fn_800BEC30
dead ends:
- Texture, TLUT and camera-array setup, with the static corner table copied to the stack: 43.67 (size 652 vs 984).

## Open questions
- .sdata2 is 87.10%. The difference is literal-pool order, which is a code issue.
