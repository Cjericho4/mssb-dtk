# game/game/practice/guided_practice  (.text 99.56%, 12/15 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| practiceLogicRelatedPause | pending | 98.29 | register choice and load order around the `g_Practice` / `pauseControl` stores |
| practicePauseRelated | pending | 99.54 | `g_Practice` base in r3 where the target has r4; the constants shuffle to fit |
| practiceRelatedInit | pending | 96.00 | `li r0,-1` comes after the `g_GameLogic` address; the target has it before |

## practiceLogicRelatedPause
next: nothing tried yet. The instructions are the same; start with declaration and statement order around the stores.

## practicePauseRelated
next: nothing tried yet. Find what takes r3 in the target before the `g_Practice` address is formed.

## practiceRelatedInit
next: nothing tried yet. Find the source order that loads the -1 constant before the `g_GameLogic` address.

## Open questions
- `practiceCompletionMenu_actions` is two 5-byte rows (entry count, then four action codes) and is typed that way. symbols.txt sizes it 0xC, which includes two bytes of padding before `guidedPracticeThresholds`; `.data` stays 100%.
- Enum-shaped values with no enum: the pause-menu states written to `pauseControl.state` (4, 6, 0xA, 0xC) and the action codes 0..3 in `practiceCompletionMenu_actions`.
