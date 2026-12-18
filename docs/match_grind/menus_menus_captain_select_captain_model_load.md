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
worked:
- Use the two buffers at offsets 0x64 and 0. The effect in each starts at +4.
next: The twin fn_2_8CD58 (challenge/challenge_map_models) passes two table locals, so it does not show the order. Try the remaining dead ends in pairs with match_variants, then the sweep with --perm. The target forms r3 + 0x68 before it moves r23 to r5 only in the second call.

## Open questions
- Identify the animation sequence 0x6B that marks the captain preview as settled.
