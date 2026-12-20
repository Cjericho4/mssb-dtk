# main/main/model/actor_util  (.text 96.42%, 7/8 functions matched)
readability pass pending: ACTActorRelated, fn_80026130

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80024FA4 | pending | 94.35 | callee-saved numbering and spill-slot order (hold is at 0x68 in the target, 0x7c in ours); `size` local kept in a register, target stores it at each switch arm |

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
- Types for the sweep: count s32, next u32.
- The span loops use a signed `j` and an `s32 start` local: the target compares `j` with the span count signed (`cmpw`) and adds `start + j` in every pass before the multiply. A u32 `j` or a u16 `start` lets MWCC fold the sum into a walking `start`, which also reversed the fmuls/fmadds operands of the nibble blend (92.04 -> 94.35). A signed `j` alone scores 91.87.
- The two NULL tests as one `if (set == NULL || set->entries == NULL) return;`: the target's `bne body; b end` (91.55 to 91.73).
- The current key read as `keys[ctl->s0C]` at each use, with idx kept for the compare and for `idx + 1` (91.73 to 92.04). `keys[(u16)idx]` at every use 91.90, at the first use only 91.92; an s32 next with any of these 91.67 to 91.82; next from `ctl->s0C + 1` or a u16 count: same; an s32 idx 91.67.
- nodes, extraPtr and extraVal declared in two other orders, the two zero assignments chained, swapped or copied from one another: same code. A u16 idx 91.54, an s32 next 91.13, both 91.44.
- On the signed-`j` form: an s32 `next` (93.88), `keys[(u16)idx]` at the first use (93.94), both (94.13). The target does have `clrlslwi r7, r4, 16, 2` for the current key and `cmpw` for `next` against the count, so these are right in isolation; they move the allocation the wrong way.
next: the three span loops now have the target's instructions. What is left is allocation: the target keeps set in r22 and ctl in r23 (ours r18 and r19), puts hold at 0x68(r1), extraVal at 0x90 and nodes at 0x8c (ours 0x7c, 0x80, 0x84), and in the no-extra branch stores one zero to both slots. The target stores the stack `size` (0x88(r1)) at every switch arm; ours keeps it in a register. Retry the s32 `next` and u16 index after the spill order is fixed.

## Open questions
- lbl_803CC5B0 (0), 5B4 (1), 5BC (2^24) and 5C0 (2^16) are still extern. lbl_803CC5B8 is 100.0f. Defining them as const f32 would fix .sdata2, but it changes the literal pool order of the compiler-made magic doubles.
- fn_80024DB0, fn_80024FA4 and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`. model/hand_items.h has getHandTrackFlags(void*). No prototypes were added to model/actor_util.h, and the definitions use void* params.
- Low confidence: ActRelatedCtl s0A and s0C may be u16, since the asm uses lhz. ActRelatedKey.hold at 0x40 may be a "last key / hold" marker.
