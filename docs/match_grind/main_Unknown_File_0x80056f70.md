# main/Unknown/File_0x80056f70  (.text 99.58%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| someChallengeStarFunction | pending | 99.58 | operand order: the loop `fh + i` add, the `fh + starIdx` adds at the 0x31 records, and the g_Challenge tracker lookup (target loads starIdx into r4 before lis r5) |

## someChallengeStarFunction
worked:
- prototype in the header changed to (MenuScene*): 93.50
- text id branch polarity `<= difficulty` selects 0x1C5, else 0x1C6: 93.54
- (s8) cast on the shownOnPauseMenu test (target emits extsb.): 93.80
- requirementRow declared s16 (target emits extsh on the row): 98.14
- maybeCheckAndResetGrapicsElement result normalised into BOOL (`!= FALSE`, compare TRUE): 99.58
dead ends:
- charID and starIdx cached in locals (frame 0x30; the target's frame is 0x20): 79.93 (reverted)
- SCENE_RECORD operand order swapped to (i) + firstHandle: 93.32 (reverted)
- starIdx + 0x31 index written as 0x31 + starIdx: no change
next: operand order of the g_Challenge tracker lookup and the loop index. Try the expression order on the tracker lookup.

## Open questions
- extab (0%) and extabindex (0%) do not change with this .c. Both were 0% at baseline. Once the frame size matches, check the eti/etb entry against the target (Large Frame, saved GPR r27..r31). This may be a config or unwind issue.
- Literals to name later: `~2` and `|= 2` (UIRecord visible bit), 0x31, 0x45, 35 (scratch record at byte 0x118 of graphicsRelatedArray), 0x10000 (frame 1.0 in 16.16), text IDs 0x1C5 and 0x1C6.
- The aiPosSwapInputs byte at 0xCF7C, passed as a text block index, has no field. It is kept as unkCF7C in the local view.
