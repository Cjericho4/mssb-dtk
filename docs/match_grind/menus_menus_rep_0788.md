# menus/menus/rep_0788  (.text 99.86%, 146/150 functions matched)
readability pass pending: the 137 functions matched before the Challenge menu pass were not tracked individually.

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_20D08 | pending | 99.43 | state-18 A-button blocks 2-5: register numbering (target loads rec[0x40F3] before captain and reuses the address register) |
| fn_2_2A77C | pending | 96.94 | rank lookup needs the mission-count result in r8 before the work pointer reload |
| fn_2_2F544 | pending | 99.70 | out-pointer / charID value register swap (r5/r7) in the lineup filter loop |
| fn_2_338D4 | pending | 98.27 | empty `which == 3` arm: target `bne X; b end; X: add`; ours a `beq` skip |

## fn_2_20D08
dead ends:
- blocks 2 onward with locals: 99.20 and 99.13
worked:
- dont_inline on fn_2_2469C, fn_2_24650, fn_2_246E0, fn_2_20074, fn_2_201E4: the target calls them, mwcc inlined them
- PAD_NEW2 at the sites the greedy pass kept; CHALLENGE_REC2 at the sites it kept
- case 12 sub-switch: `case 1:`/`case 2:` and `case 7:`/`case 8:` as separate `S = 0x12; break;` statements
- fn_2_201E4 returns int (no extsh at callers)
- state-18 A-button block 1 via `c`/`rec` locals; `(s32)u8 == 1` gives the target's cmpwi
next: write blocks 2-5 so the address register is reused, with rec[0x40F3] loaded before the captain load.

## fn_2_2A77C
dead ends:
- operand order swap (same code); WORK_S16 / s16 work local; u16 textID local (94.10)
worked:
- Call fn_8006CDC0 in the starRankByMissionCount subscript. This restores the work-pointer reload.
next: Keep the count in r8 until the row address is ready. A separate rank local costs the reload.

## fn_2_2F544
dead ends:
- all 24 declaration orders of list/out/i/challenge; id local; out++ split; list[n++] (int 96.1, s16 94.1); slot walker (95.2); global direct (97.7); swapped compare (99.65)
next: out-pointer and charID register swap (r5/r7) in the lineup filter loop; no lead logged beyond the sweeps.

## fn_2_338D4
dead ends:
- empty else-if, switch and ternary for the `which == 3` arm
- value-returning inline: if-converted to a select (93.6); void inline with pointer (97.7), reverted
next: a form that yields `bne X; b end; X: add` for the empty `which == 3` arm; also the `(s16)part` argument order of the fn_80036270 call (extsh r5 after lha).

## Challenge menu matches

- fn_2_20328 and fn_2_207FC use fn_2_20CB0 to convert the selected captain. The compiler unrolls the 20-byte flag copy.
- fn_2_24800 needs s32 loop counters, an indexed _440C access, and separate no-op cases 1 and 2.
- fn_2_25A48, fn_2_262D0, fn_2_306D8, and fn_2_331C8 use ChallengeMenuRecord and the UI record at scene->firstHandle + rec->handle. Read the UI record again after writing its frame.
- fn_2_26AF4 needs case 5 in the no-op group. Case 4 changes the switch tree.
- fn_2_2A338 reads the tracker after the display rule and uses the mission flag masks. The declaration order of rec and scene matters.

## Open questions

- The menu loop fn_2_20D08 occupies screen 16 in the table that fn_2_1B7B4 installs. Confirm the screen name before renaming the file.
- Several bytes in ChallengeState._4446 and _44B9 still lack names.
