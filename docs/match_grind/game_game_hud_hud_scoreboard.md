# game/game/hud/hud_scoreboard  (.text 99.89%, 41/43 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| manageScoreboardGraphic | pending | 99.33 | score, column, inning, and row pointer registers |
| scoutMissionProgress_update | pending | 99.45 | r6/r7 exchange in the row loop |

## manageScoreboardGraphic
worked:
- Reuse the inning counter and displayed value across both loops. The frame now matches.
dead ends:
- Separate inning counter, declaration permutations, and changing the handle index grouping.
next: compare the register lifetime of the score table pointers through the totals block.

## scoutMissionProgress_update
worked:
- Use a records pointer per row. Add the row base and slot before the scene handle.
dead ends:
- Reversing the loop declarations, changing the row index type, and moving the inner loop to an inline helper.
next: check whether the sprite access uses a scene helper with a one-based index.

## Open questions
- The result HUD at game .text+0x94760 reads the first byte of each captain pair in .data+0xF430. All 12 retail pairs are 00 01. Other HUDs read the second byte. The variant is a separate 16.16 frame.
- The scout HUD sign-extends the achieved byte at .text+0x94D3C. Keep the shared storage unsigned. Changing the shared field to signed moves a load in assignScoutFlagRewardToTarget.
