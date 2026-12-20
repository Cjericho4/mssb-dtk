# main/main/model/actor_util  (.text 98.34%, 7/8 functions matched)
readability pass pending: ACTActorRelated, fn_80026130

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80024FA4 | pending | 97.39 | callee-saved numbering and spill-slot order (the target has hold at 0x68, mode at 0x70, size at 0x88); one zero for both no-extra stores; u16 key index and signed `next` |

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
- Behaviour fix: the flush size is set only inside the kind switch (`elems = hi * lo;` first, then `size = elems * ...` in each case). The target stores the product to the stack slot of `size` in every case and loads the slot for DCFlushRangeNoSync, so for a kind of 8 or more it passes the size left by the previous record; ours passed `hi * lo` (94.35 -> 96.05). `... * elems` scores 96.00.
- The entry search reads `set->entries[e]` directly, with no `entries` local: the target then reads the kind byte with `lbzx` from the entries base and its own offset counter, as ours now does (96.05 -> 96.59). The hoisted local, which earlier forms needed, folds the kind read into the index pointer.
- The order of the local declarations, found by a search (45 random orders, then about 2,500 single moves keeping every other function at 100%): 96.59 -> 97.39. The order has no meaning of its own; it only stands in for the original's.
- On the current form: an s32 `next` (96.13), `keys[(u16)idx]` at the first use (96.31), both (96.38); the two zero stores swapped, chained either way or copied from one another (same code). The target does have `clrlslwi r7, r4, 16, 2` for the current key and `cmpw` for `next` against the count, so these are right in isolation; they move the allocation the wrong way.
next: apart from three small items (one `li` for the two zero stores, `clrlslwi` for the current key index, `cmpw` for `next`), every remaining row is a register or spill-slot number. The target's slots: hold 0x68, the group pointer 0x6c, mode 0x70, the record counter 0x74, size 0x88, nodes 0x8c, extraVal 0x90; ours puts size at 0x68 and hold at 0x80, so the spill order is reversed for those two. The declaration-order search is spent (it stopped improving at 97.39), so the next step is a structural one: what makes the target spill hold first. Then the s32 `next` and u16 index again.

## Open questions
- lbl_803CC5B0 (0), 5B4 (1), 5BC (2^24) and 5C0 (2^16) are still extern. lbl_803CC5B8 is 100.0f. Defining them as const f32 would fix .sdata2, but it changes the literal pool order of the compiler-made magic doubles.
- fn_80024DB0, fn_80024FA4 and getHandTrackFlags are declared differently in other headers. stadium_framework.h has `void fn_80024DB0(u8*)` and `fn_80024FA4(StadiumModel*, void*, u8*, int)`. model/hand_items.h has getHandTrackFlags(void*). No prototypes were added to model/actor_util.h, and the definitions use void* params.
- Low confidence: ActRelatedCtl s0A and s0C may be u16, since the asm uses lhz. ActRelatedKey.hold at 0x40 may be a "last key / hold" marker.
