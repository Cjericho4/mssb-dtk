# main/Unknown/File_0x800bde8c  (.text 87.46%, 17/21 functions matched)
readability pass pending: fn_800BDEA0, fn_800BDF70, setVectors, fn_800BEB3C, returnMtxPtr, returnDrawShadows, GetDrawShadows, DrawShadows, updateVectorInArray, fn_800BEC00, loadTlutRelated, maybeUpdateFunctionPointer, fn_800BF048, fn_800BF058, ShouldDrawShadows

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800BDFE0 | pending | 95.00 | The loop counter and the list base use r29 and r28 in reverse order |
| fn_800BE158 | pending | 83.44 | no note in primary log |
| fn_800BE498 | pending | 82.80 | no note in primary log |
| fn_800BEC30 | pending | 80.79 | no note in primary log |

## fn_800BDFE0
worked:
- Index the actor table directly. Use the flag at entry +0x6C and the byte at actor +0x98. Pass the entry address to the stadium callback.
dead ends:
- Moving the loop or the callback into an inline helper did not fix the register pair. A separate pointer to the first entry changed the field displacements.
next: Check the element count expression. The loop uses a signed counter and loads the halfword at the table base each time.

## fn_800BE498
dead ends:
- Unlogged first draft: 6.81 (772 bytes vs 1388). Replaced by a rewrite from the asm.

## fn_800BEC30
dead ends:
- Texture, TLUT and camera-array setup, with the static corner table copied to the stack: 43.67 (size 652 vs 984).

## Open questions
- The shadow callback at +0x18 gets the address of a local actor table pointer in r3. At the call, r4 holds the shadow state. The registered callback fn_8001AAF0 ignores both. Check for other consumers before relying on the second parameter.
- .sdata2 is 87.10%. The difference is literal-pool order, which is a code issue.
