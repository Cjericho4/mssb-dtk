# main/main/model/actor_util  (.text 94.95%, 7/8 functions matched)
readability pass pending: ACTActorRelated, fn_80026130

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80024FA4 | pending | 92.04 | nibble (kind 3) fmul/fmadds order; stack-slot order of the int-to-double magic stores; `size` local kept in a register, target stores it at each switch arm |

## fn_80024FA4
dead ends:
- u8/s16 lerp loops counted up: 8x unroll, +480 bytes, 70%. The count-down form gives the target's 4x/2x unroll.
- `1.0f` literal reused by CSE: 90.56. A local `f32 one = 1.0f` for the two fixed-point weights gave 91.55.
- `d[n]` indexing instead of `*d++` in the blend loops: 62.76%.
- Count and element-size locals (`cnt`, `esz`) hoisted like r8/r9: 61.5%, with more unrolling.
worked:
- u8/s16 lerp loops as `for (c = comps; c > 0; c--)`.
- s16 loops with post-incremented `s16 *pb` and `*pa` pointers, and `((s16*)dst)[di++]` writes (+4%, +1%).
- Key-hold test as `if (idx == count || (hold = keys[idx+1].hold) != 0)` (+0.4%).
- `1.0f - w` is re-expanded inside the fixed-point scale lines, not stored in a variable early.
- Entry search as a do-while that resumes from the previous e. Entries pointer hoisted; count reloaded each iteration.
- Types for the sweep: count s32, next u32, j u32.
- The two NULL tests as one `if (set == NULL || set->entries == NULL) return;`: the target's `bne body; b end` (91.55 to 91.73).
- The current key read as `keys[ctl->s0C]` at each use, with idx kept for the compare and for `idx + 1` (91.73 to 92.04). `keys[(u16)idx]` at every use 91.90, at the first use only 91.92; an s32 next with any of these 91.67 to 91.82; next from `ctl->s0C + 1` or a u16 count: same; an s32 idx 91.67.
- nodes, extraPtr and extraVal declared in two other orders, the two zero assignments chained, swapped or copied from one another: same code. A u16 idx 91.54, an s32 next 91.13, both 91.44.
next: the nibble (kind 3) path. In the no-extra branch the target loads one zero and stores it to both extraVal (0x90) and nodes (0x8c); ours loads two and has the slots at 0x80 and 0x84. The hold byte is at 0x68 in the target and 0x7c in ours. The target indexes the current key with `clrlslwi r7, r4, 16, 2` (a u16 index on the idx register; ours has a plain `slwi` now), compares idx with the count unsigned (`cmplw`) and `next` with it signed (`cmpw`), and indexes the next key from `next` without a mask. Check the fmul/fmadds order and the stack-slot order of the int-to-double magic stores. The target stores the stack `size` (0x88(r1)) at every switch arm. Ours keeps it in a register.

## Open questions
- lbl_803CC5B0 (0), 5B4 (1), 5BC (2^24) and 5C0 (2^16) are still extern. lbl_803CC5B8 is 100.0f. Defining them as const f32 would fix .sdata2, but it changes the literal pool order of the compiler-made magic doubles.
- fn_80024DB0, fn_80024FA4 and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`. model/hand_items.h has getHandTrackFlags(void*). No prototypes were added to model/actor_util.h, and the definitions use void* params.
- Low confidence: ActRelatedCtl s0A and s0C may be u16, since the asm uses lhz. ActRelatedKey.hold at 0x40 may be a "last key / hold" marker.
