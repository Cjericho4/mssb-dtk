# main/main/graphics/shadow_map  (.text 99.79%, 20/21 functions matched)
readability pass pending: fn_800BDEA0, fn_800BDF70, setVectors, fn_800BEB3C, returnMtxPtr, returnDrawShadows, GetDrawShadows, DrawShadows, updateVectorInArray, fn_800BEC00, loadTlutRelated, maybeUpdateFunctionPointer, fn_800BF048, fn_800BF058, ShouldDrawShadows

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800BDFE0 | pending | 95.00 | The loop counter and the list base use r29 and r28 in reverse order |

## fn_800BDFE0
worked:
- Index the actor table directly. Use the flag at entry +0x6C and the byte at actor +0x98. Pass the entry address to the stadium callback.
dead ends:
- Moving the loop or the callback into an inline helper did not fix the register pair. A separate pointer to the first entry changed the field displacements.
- The counter declared in the `if`, an early return (92.66), nested ifs, the flags read with no local, through an actor local, in one `&&` chain or after a `continue`; explicit `!= FALSE` and `!= NULL`; a ShadowState pointer local (two orders); a count pointer local (two orders): same code or worse.
- The entry as a StadiumModel pointer local in the loop or at function scope, with the fn_800BDF70 field names (90.09), a static inline for the entry body taking the model or the entry (same code), an explicit walking table pointer (six forms, 90.49 to 95.00).
- Counter as s16, short or s8 (92.87), u16 (76.81), u8 (78.70), unsigned long (93.83), long or `register` (same); `table->count > i`, `!=`, an int cast on the count, pre-increment, pointer arithmetic for the entry: same or worse. match_sweep plain run: nothing improved.
- flags declared at function scope before or after the counter, as u8, s32 or u32: same code. A static inline for the entry body taking the table and the index (either order, s32 or int): same code; with a u32 or u16 index 80.83 to 83.74. The whole loop in a static inline taking the table (with or without the enabled test, or with the counter as a parameter): 94.36, the counter then takes r30, above the walking pointer. A table copy declared in the `if` or in the loop, a static inline getter for the entry or for the count: same code.
next: This is the unit's last miss. The target has the table in r29 and the counter in r28; ours has them the other way round, with the same instructions. fn_800BDF70 is the same body for one model, so the original may share a helper with it in a form not found yet.

## Open questions
- fn_800BE498 matches with `pts[0].y = 0.0f;` written before the four half extents and the rest of point 0 after them. The early zero store is what puts the zero constant in f31 ahead of the parameters; the half extents must be computed near x, near y, far x, far y. The original statement order around that store is not known.
- fn_800BEC30 reads the word at drawShadows +0x04 as the texture buffer pointer table and the word at +0x10 as the TLUT data; ShadowState has no fields for them (`_01` and `_10` cover the bytes), and the floats at ShadowCamera +0x24 and +0x28 are separate values inside `_24`. Naming them is a shared-header change.
- The shadow callback at +0x18 gets the address of a local actor table pointer in r3. At the call, r4 holds the shadow state. The registered callback fn_8001AAF0 ignores both. Check for other consumers before relying on the second parameter.
