# menus/menus/captain_select/teamselect  (.text 98.75%, 5/10 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| challengeCaptainRelated | exhausted | 98.02 | roster-loop register and base scheduling; equivalent add operands |
| captainSelectDefaultProcess | exhausted | 99.59 | one extra global-base addi; loop register and clrlwi differences |
| fn_2_12B60 | exhausted | 97.08 | narrowed-port argument and live-base registers at 212 bytes; target hoists no slot-cast register |
| fn_2_12CD8 | exhausted | 97.56 | inherited seed scheduling; one extra game-setup base instruction |
| captainSelectScreen_manager | exhausted | 98.57 | inherited seed and global-base scheduling; equivalent branch layout |

## challengeCaptainRelated
dead ends:
- explicit roster, cursor and challenge base pointers -> 76.95 (caller regressions 84.75 and 94.75; reverted)
- enum-width temporary -> 97.28 (helper regressed, callers improved; reverted)
- separate static-inline seed helper -> 97.38 (both callers regressed; reverted)
worked:
- explicit row-base and character-read temporaries, with E(u8, CHAR_ID) documentation
next: none left in the log. The open item is roster-loop register and base scheduling.

## captainSelectDefaultProcess
dead ends:
- u8 outer slot -> 86.04 (reverted)
- int vs s32 loop types and tighter scope -> neutral (kept for readability)
worked:
- default state-mode range replaced by a target-faithful 0..4 switch
- redundant slot casts removed in both retry loops (slot proven 0/1 by the bound) -> 99.14
next: no untried lead recorded. The extra global-base addi needs shared-global changes that the log ruled out.

## fn_2_12B60
dead ends:
- exit-guarded infinite loop -> 64.09 (manager regressed to 94.89; reverted)
- narrow u8 slot -> 76.00 (manager 95.18; not kept)
- manual expansion of the prior int-counter body in the manager -> manager 95.29 (reverted)
- explicit pointer induction -> 32.81 (manager 95.02; reverted)
- signed-byte loop counter -> 42.23 (manager 96.38; reverted)
worked:
- redundant slot casts removed in both retry loops (slot proven 0/1 by the bound) -> 97.08
next: the remaining mr and clrlwi and register lifetimes at 212 bytes, in the narrowed-port argument.

## fn_2_12CD8
dead ends:
- entry scalar byte dereference spelling -> neutral (kept the array notation)
- manual expansion of the allocator checkpoint -> neutral (reverted to the shared call)
next: none left in the log. The open items are inherited seed scheduling and one extra game-setup base instruction.

## captainSelectScreen_manager
dead ends:
- manual entry-helper expansion -> neutral (reverted to the shared call)
- helper-boundary probes, state and exit-switch shapes, width and induction experiments -> no gain
worked:
- explicit exitMenu case 0 and target physical case order 1/3/2/4 -> 98.42
- redundant slot casts removed in the retry loops -> 97.71
next: none untried in the log. The open items are inherited seed and global-base scheduling.

## Open questions
- The 48-byte switch table (0x19B4..0x19E4) is now owned by this unit through config/GYQE01/menus/splits.txt. The unit .data is 0% because the natural switch relocations have different branch addends from the target. The 4-byte gap at 0x19E4 stays separate.
- .rodata: the target is 120 bytes and ours is 116. The target has a 4-byte trailing alignment gap that our constants do not emit. No padding was added.
- Unknowns: the original scalar or global declaration shape for gameSetUpStep byte0 and lbl_803CBBC2+2; the roster-loop alias and inlining register lifetimes; the model-call narrow-port cast lifetime.
