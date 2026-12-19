# game/game/minigame/minigame_effects  (.text 99.95%, 123/125 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| starDash_stopAllSparks | pending | 94.29 | The target seeds the loop counter with mr r31,r30. C emits two li instructions. |
| piranhaPanic_updateBombExplosion | pending | 97.21 | The first size ramp needs one extra addi before the 100000.0f load. |

## starDash_stopAllSparks
dead ends:
- An explicit life parameter, a while loop and the second stop helper retained both li instructions. Passing a cast in the call lost 8 bytes.
worked:
- A signed byte index local keeps the target loop size.
- An int index with a signed byte test in starDash_stopSparks preserves both functions. The two zero loads remain.
- A signed byte parameter adds an extsb at +0x208 in sD_UpdateStarAndHolder. The target extends the index in starDash_stopSparks at +0x28.
- index at function scope: same; declared before i 87.40; u8 or u16 i 88.43; while with `u32 i = 0` and do/while: same; int index = (s8)i 87.40; (s32)index at the call: same; index as second counter 59.43
- body written out in the loop (no call): 93.14 and still two li; chained `life = i = 0` or a `life` local: constant-propagated back to li
- matched twins (sta_c6 fn_3_E6A48, awardScoutFlagsSequential, palace objects) get `li; mr` from a strength-reduced induction variable, but r31 here is never incremented
- index initialised to 0 at its declaration, in the `for` initialiser or chained with i: same. index assigned in the loop test 89.71; a `while` or `do` with index stepped after i 82.26; an s8 loop counter 80.06.
- life passed to a static inline copy of the stop helper from a u32, int or s16 local (set with i in the `for`, before it, copied from i, or as i's start value), or as `i * 0`: all folded back to two li. `while (1)` with a break, a goto loop, an int counter with a `(u32)` test: same. The loop in a static inline (with or without the start as a parameter) 93.14; a one-call inline wrapper taking s8 67.49, taking u32 87.40.
next: the target CSEs the hoisted life zero with i's init, so i = 0 must sit in the loop preheader; check whether the original loop had a derived induction variable that was later folded, or a callee with a second counter.

## piranhaPanic_updateBombExplosion
dead ends:
- Naming the divisor in each branch or at function scope made no difference. A table pointer and a per-particle size helper both moved more loads.
- Split the size endpoints into local variables or use a separate alpha target. Neither form restored the missing address calculation.
worked:
- Use the ten-entry row offset separately for each table read.
next: Compare the ramp expression order with the dust and puff updates. Check the first float load at +0x170.
