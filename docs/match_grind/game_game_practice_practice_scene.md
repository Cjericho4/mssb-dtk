# game/game/practice/practice_scene  (.text 99.99%, 19/20 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| practiceGoalHud_update | exhausted | 99.87 | count register (ours r30, target r28) in the inlined practiceGoalHud_updateCounter. Fixing the register breaks the li order |

## practiceGoalHud_update
dead ends:
- Type sweep of count and threshold over {int, s32, u32, u8}: s32 or u8 count, with an (s32) cast at the call, fixes the register (99.91 in update) but schedules `li r6,0x32` before `li r4/r5`, in both the standalone (99.79) and update. u32 is worse. Reverted.
- Count declared first, or block-scoped: no change.
- Order of the i and freed declarations, s32 i, entry pointer hoisted to function scope, entry inlined as a full array expression: no change.
- Reading guidedPracticeCounter directly in each call: 91.6.
- Passing `(PracticeScene*)currentDrawingItem` to the inline: 94.97.
next: the conversion node from the type sweep is the right lever for the register. Something else must restore the li order.

## Open questions
- None recorded.
