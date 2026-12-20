# menus/menus/captain_select/captain_model_load  (.text 99.93%, 24/25 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_16A98 | pending | 98.63 | Two instructions swap places before the second actorRelated call. |

## fn_2_16A98
dead ends:
- A local effect pointer, a local entry, a nested null guard and inline effect helpers with either argument order leave the same pair swapped.
- Changing the sequence temporary between u8, int, s32 and u32 does not change the order.
- Spelling the second argument as `(u8 *)entry + 0x68`, `&bufs[1]._04` or `(u8 *)&bufs[1] + 4`, casting seq to u32, or nesting the `_CC` test leaves the pair swapped.
- Passing boneKind instead of 5, reusing the anim parameter for seq, or declaring seq first leaves it swapped. Reading lbl_2_data_2794 in each call drops to 91.87.
- Inline helpers over all three calls, over the entry block taking the slot, or one per buffer change nothing. One taking the CapEntry drops to 96.88.
- match_sweep (plain) found nothing.
- Pairs of the dead ends (nested guard, raw offsets, boneKind for 5, bare-pointer conditions, seq as u8/int/u32 over all three calls): 60 combinations, all 98.63.
- Eleven more spellings of the second call's address (`bufs + 1`, `((CapBuffer *)entry)[1]`, `_04[0]`, `+ 0`, casts through void* and u32, with or without the same change on the third call), call-3-only changes, and boneKind in the second call only: all 98.63.
- CapBuffer is now typed as `void *buffer; ActRelatedEffect effect; s8 index;` (the layout matches model.c's ModelSlotBlock and actorRelated's effect), passing `&bufs[i].effect`. Kept for readability; the code is the same, so it is not the fix.
- A two-iteration loop over the buffers: 94.1-94.4. The actorRelated prototype as u32/u8/u16/s8 parameters (tested in the header, then restored): 97.9-98.63.
- Pragma probes (opt_propagation, opt_lifetimes, opt_dead_assignments, opt_dead_code, opt_strength_reduction, opt_loop_invariants, peephole, register_coloring, optimization_level 3) all leave the pair swapped. With scheduling off, the call is emitted as addi, li, mr, so the swap comes from the scheduler.
- match_sweep --perm (120 declaration orders): nothing; decomp-permuter 5 minutes at -j 4: nothing below the base score.
- `_2C` retyped as `CapBuffer *` with `&obj->_2C->effect` in the first call: same code, not kept (no other evidence for the type).
- Counting-down two-pass loops over the buffers (`i = 1; i >= 0`, `while (i-- > 0)`, `i != -1`, `bufs[1 - i]`): 92.3 to 94.4.
- A block local for `obj->_2C` in the first call, alone or with an entry local for the second call: 98.63; with the entry local in both buffer calls: 96.99.
- decomp-permuter 20 more minutes at -j 2 (about 10,600 candidates, 25 minutes in total with the earlier run): nothing below the base score.
worked:
- Use the two buffers at offsets 0x64 and 0. The effect in each starts at +4.
next: needs a fresh reader. In the first call both orders put `mr r5` before `addi r3`; in the second the target puts `addi r3, r3, 0x68` first. One reading is that MWCC emits a "complex" argument first, so the target's first argument in call 2 still held a load or other operation when the arguments were ordered. Untested: forms of the first argument that keep an operation the optimizer removes later.

## Open questions
- Identify the animation sequence 0x6B that marks the captain preview as settled.
