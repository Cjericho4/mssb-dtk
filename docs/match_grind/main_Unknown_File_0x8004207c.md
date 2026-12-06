# main/Unknown/File_0x8004207c  (.text 95.27%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| capApplicationFunction | pending | 95.27 | register allocation (target: team base r28, row r29, bonus r24, mode r25, player r26, team r27; ours differ); chemistry loop shape |

## capApplicationFunction
worked:
- team loop (2) times player loop (9) over inMemRoster[team][player]. Scaled stats go through a static helper scaleStat. Speed, curve and contact fields are clamped to 100. Curve and fast ball speeds gain 10, clamped to 200. The switch on mode sets a bonus that carries across rows. Batting, pitching, running and fielding StatBars add the bonus, clamped to 10. (kept)
- case 3 and case 4 with a `variant` local and an if/else chain. This matches the target's branch layout better than default-then-override.
dead ends:
- chemistry loop as a 9 x 6 unrolled pointer walk (ADD_CHEMISTRY macro): 91.65
- outer loop walking a teamRoster pointer with += 9, in place of inMemRoster[team]: 93.00
- case 3 and case 4 with a `variant` local and an explicit default-then-override: 92.44
next: the chemistry block looks like a 9-trip counted loop over the row's chemistry table. The draft writes it as per-entry statements, so try the loop form.

## Open questions
- g_Challenge + 0x42EC is read as a 32-bit word, and its low byte is used as `mode`. It has no name. It is probably a field inside the untyped _40EE block of ChallengeState.
- The mode values 0..4 are not named. The mode 3 and 4 logic uses CHARACTER_VARIANT_CLASSIFICATION 0 and 1 (PRIMARY_CAPTAIN, SECONDARY_CAPTAIN), which could be named.
- The per-row mode and bonus carry over from team 0 into the team 1 rows. The asm does the same, so this is kept.
