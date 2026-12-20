# game/game/minigame/minigame_hud  (.text 99.99%, 67/70 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameHudBodPitchRoulette | pending | 99.99 | The add at +0x574 uses the saved minigame base in r31. The target uses r3. |
| minigameHudWallBallScoreboard | pending | 99.82 | The score leader pointer and the loop index swap r19 and r22. |
| minigameHudCcsScoreboard | pending | 99.73 | The score leader pointer and loop index use opposite registers. |

## minigameHudBodPitchRoulette
worked:
- Use the minigame pointer to index the current AI flag.
dead ends:
- Route the whole input loop through the pointer. Cache the roster ID or human count.
- An inline helper for both AI checks uses r7 for the minigame base. A slot temporary does not restore r3.
- Reading the AI flag through g_Minigame directly (99.22) gives the target's instructions with the base in r7 and the temporaries one register lower. Every spelling of the direct read compiles to that code: pointer arithmetic, a slots or flag-array pointer, a block-scope minigame pointer, reassigning the pointer, a roster local.
- All eight mixes of pointer and direct access for the human count, AI flag and roster ID: the current one is best. The pointer in the input loop's roster or AI test: 98.12 to 99.00.
- With the direct read: all 720 orders of scene, mg, i, n, playMode and tier (99.19 to 99.22); the human count, AI flag or whole difference in a local; static inlines for the roster AI flag, the other-human count (global or pointer argument) and the next roulette slot `(_1E + 1U) % 7`; `&&` for the 110/50-frame checks; operand swaps in the input loop; a `for` loop (94.80); every single g_Minigame/mg swap elsewhere in the function (best 99.26). None moves the base off r7.
- Removing mg and writing g_Minigame everywhere: 96.22.
- decomp-permuter, 30 minutes (about 3,500 candidates, base 15): no gain. Permuter budget for this function is spent.
- No matched twin: this is the only `humanPlayerCount - (...)` test in src/.
next: needs a fresh reader. The target forms the g_Minigame address once in r3 for the condition and reuses it for the roster ID read ahead of the input loop. The direct form does the same but colours that base after the 110-frame check's temporaries (r7). Find what makes it the first register chosen.

## minigameHudWallBallScoreboard
worked:
- Declare the scene before the score pointer. Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- A second index for the startup icons fixes the register assignment but moves the first six instructions of the update loop.
- A second index for either startup loop alone: same code. For both (u32 or int, three declaration positions, block scope): 96.20 to 96.55.
- `--perm` sweep over shown, leader, leaderPoints, flag, slot and i (120 orders): no gain.
- Same symptom as minigameHudCcsScoreboard (see there). Direct `minigamePoints_current_Latest[leader][0]` in place of leaderPoints: 99.39 (leader address right, scene/shown/i rotate). Direct form with a second index for both startup loops: 96.82 (i and n swap, the i = 0 init is folded).
- `register` on leaderPoints, scene or i; scene assigned by statement; s32 types; a static inline accessor for the leader's points (98.96) or value (99.39); HUD_RECORD_AT as a static inline (94-95).
- decomp-permuter, 30 minutes (base 70, minigameHudSeekRecordFrame and minigameHudShouldRemove made static inline in base.c): no gain. Permuter budget for this function is spent.
next: needs a fresh reader. Solve minigameHudCcsScoreboard first; the same fix should apply here.

## minigameHudCcsScoreboard
worked:
- Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- Reorder declarations. Use a separate loop index or a local score difference.
- State 1 in a static inline that returns the changed flag (nine declaration orders of its locals), with or without state 0 in a second one: 95.61 to 95.74.
- The three loop counters taken from i, a second u32, flag, n or leader (74 assignments): 99.73 at best, the same as now.
- Direct `minigamePoints_current_Latest[leader][0]` as in the matched twins fn_3_11E7C4 and fn_3_11E364 (no leaderPoints): 99.31. The hoisted leader address then gets r21 as in the target, but the update loop's i takes r20 and scene r19 (target: scene r20, i r19). Every declaration order (120, plus 480 with a `diff` local and 240 with an early return) stays at or below 99.31.
- Direct form with both startup loops on a second u32 (j) and i only in the update loop: every register matches the target. What is left: the update loop's `i = 0` is folded into the 2*i induction's start (`li r24, 0`, scheduled late), where the target keeps `li r19, 0` early and copies it (`mr r24, r19`). Scores 97.84 because of the moved instructions. Any startup loop that also uses i brings back the copy and the wrong i/scene colours. `for` loops, `i = 0` before the calls or at the declaration, swapped roles for i/j/n/flag (192 assignments): no better.
- Startup loops in a static inline helper (own counter): update loop colours right, icon loop's counter and roster pointer swap, the init is still folded (97.65).
- Swapping the case order in the source changes the layout (66).
- decomp-permuter, 30 minutes (about 3,000 candidates, base 75): no gain.
- The copy appears only when the update loop's i is also used in case 0 (either startup loop alone is enough; then scene and i swap r19/r20, and in case 0 scene and the roster pointer swap). With i used only in case 1 the 2*i offset gets its own `li`, whatever else changes: a leaderPoints local (copy still missing, 97.10), `u32 i = 0` at the declaration with or without the case-1 reset (97.08 / 97.84), `i = changed`, `n = 0; i = n;`, `j = 0; i = j;`, `i = 0` before the two calls (97.10), `i, j` on one line, flag as the startup counter (all 97.84 or lower).
- With the j form: n or leader as the startup counter (96.13, 96.67); leader reusing n or j, n reusing leader or j (89 to 97.84); the sister fn_3_11E364's declaration order (96.69); early return (no change); a separate `j += 2` counter for the 2*i offsets (93 to 97.19); `i + i`, `i << 1`, `2 * i`, HUD_RECORD_PLUS or base+offset forms for 2*i (best 97.94 with `i << 1` everywhere).
- With shared i and the direct comparison: scene assigned by statement, scene declared last (98.68), `register` on i or scene, `int i` (98.68), changed declared first (98.30), load_Icon argument order, `i << 1`, a reversed clamp test (99.18). A full clone of fn_3_11E364's layout (its declaration order, early return, `moved`, with or without `diff`): 98.68.
- With leaderPoints: `&...[leader][0]`, a `s16 (*)[2]` row pointer (three spellings), `leaderPoints[0]`, s32 or u32 leader: all 99.73. leaderPoints at block scope in case 1: 98.18. Assigned inside the loop: 99.31. `!flag` 99.73, `BOOL flag` 99.51, operands of the leader test swapped 99.70.
- decomp-permuter on new bases, 30 minutes total, -j 2: the j form (base 495) only found the shared-i direct form (190); restarted from that form (base 190): best 130, which moves case 1's scene uses to a second pointer assigned in unreachable code (uninitialised, unusable). A legal copy of scene for case 1 (assigned after the label, before i = 0, or reloaded from currentDrawingItem): 99.31, 99.31, 98.63. Permuter budget is spent for these bases too.
next: needs a fresh reader. The target behaves as if the update loop's i were a fresh variable (all colours as in the j form) that still has an earlier use (the `li; mr` copy). No natural source shape found that gives both.
