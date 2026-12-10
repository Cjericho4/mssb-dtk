# game/game/batting/at_bat_results  (.text 99.98%, 17/18 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| shuffleU8Array | exhausted | 99.89 | Six instructions at +0x290 and +0x318 (inlined RNG remainder ABS): target uses r4 as temp, ours r0. Rest matches. |

## shuffleU8Array
dead ends:
- Manual flatten of the shuffle body into the wrapper: 95.31.
- Same body in a separate static inline clone, with variants on bound, counter, register, cast, while loop, post-decrement, unsigned locals and explicit output: 96.07 to 99.46, never above the shared form.
- Shared ABS bound helper: 99.19 (shuffleIntArray drops to 99.39).
- Helper return forms (expression, separate ABS return, long return, ABS ternaries, statement if, __abs builtin): 95.11 to 99.71; most regress a sibling.
- Scoped locals and lifetime changes: tie at 99.46.
- Nested ABS helper, explicit casts, unsigned negation, modulo inside ABS: 94.59 to 95.54 where they change the result.
- Inline levels 3, 4 and all, and -O3: tie.
- -nocse 86.71, -noschedule 64.39, -nopeephole 84.67: each drops 8 or more sibling functions.
- Bundled compiler versions: 1.3.2, 1.3.2r, 2.0, 2.0p1, 2.5, 2.6 and 2.7 tie. 1.0 to 1.2.5n, 1.3 and 3.0a3 to 3.0a5.2 regress.
- Reordering functions: codegen-neutral.
worked:
- Reuse the init-loop counter i for the descending loop in the shared shuffleIntArray (k removed): 99.46 to 99.89. Standalone shuffleIntArray stays 100.
next: none. Status is exhausted; reopen only with a new structural lead.

## Open questions
- Enum-shaped values with no enum: detailed abResultFinal and abResultTemporary codes (0x10 to 0x2C), reached-base code 1, infield-fly state 2, outType 4, base encoding, runner masks. The AT_BAT_RESULT enum is a different condensed code set.
- Ghidra inventory lists an unpaired atBatResult enum. No headers were changed.
- Four functions keep placeholder names: fn_3_9D550, fn_3_9D594, fn_3_9E834, fn_3_9EA1C.
- The unit must stay NonMatching until shuffleU8Array reaches 100%.
