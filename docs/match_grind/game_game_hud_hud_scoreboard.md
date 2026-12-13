# game/game/hud/hud_scoreboard  (.text 99.99%, 42/43 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| scoutMissionProgress_update | pending | 99.45 | r6/r7 exchange in the row loop |

## scoutMissionProgress_update
worked:
- Use a records pointer per row. Add the row base and slot before the scene handle.
dead ends:
- Reversing the loop declarations, changing the row index type, and moving the inner loop to an inline helper.
- Using REC_AT, REC_PREV_AT or REC directly changes the order of the handle and row loads. Five explicit slot calls change the loop shape.
next: Check whether the graphics array and the current handle are parameters of a shared sprite accessor.

## Open questions
- The result HUD at game .text+0x94760 reads the first byte of each captain pair in .data+0xF430. All 12 retail pairs are 00 01. Other HUDs read the second byte. The variant is a separate 16.16 frame.
- The scout HUD sign-extends the achieved byte at .text+0x94D3C. Keep the shared storage unsigned. Changing the shared field to signed moves a load in assignScoutFlagRewardToTarget.
