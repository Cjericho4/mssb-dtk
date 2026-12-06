# game/game/match_setup/roster_init  (.text 99.89%, 6/7 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| setFielderValues | exhausted | 99.64 | captain check. Target reuses the long-lived g_GameLogic base (r30) for Team_CaptainRosterLoc[] and ++rosterLoc_skippingCap. Ours re-materialises lis and addi into r6: two instructions extra |

## setFielderValues
dead ends:
- Operand order swapped: 99.58. An (int) cast: same. A subtraction compare: 99.49.
- Team_CaptainRosterLoc retyped int in the header: same. Reverted.
- The ++ split into two statements: same. The minigame block without the s8 idx local: 99.58.
next: none logged.

## Open questions
- Same pattern as startChallengeModeMatch in game/game/match_setup/match_end: the target keeps a global base in a register across later blocks.
