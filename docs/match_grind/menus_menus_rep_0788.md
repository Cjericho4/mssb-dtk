# menus/menus/rep_0788  (.text 99.65%, 137/150 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_20D08 | pending | 99.43 | state-18 A-button blocks 2-5: register numbering (target loads rec[0x40F3] before captain and reuses the address register) |
| fn_2_207FC | pending | 99.67 | target's jump-table entry for CHAR_ID_MARIO is its own `b end` block |
| fn_2_20328 | pending | 97.94 | i+=5 copy loop lacks the target's `cmpwi i,0x14; bge` guard; Mario-case `b end` block as in 207FC |
| fn_2_24800 | pending | 98.65 | `i + 2` CSE'd into r25 in loop 1 (frame 0x40 vs target 0x30); switch tail shape; fn_689CC result extsh |
| fn_2_25A48 | pending | 99.78 | r6/r7 swap: challenge pointer vs graphicsRelatedArray base |
| fn_2_262D0 | pending | 99.66 | r3/r4 swap of the challenge pointer in the two 'special' predicates |
| fn_2_26AF4 | pending | 97.89 | switch root: target pivot 4 with a `cmpwi 0x25; beq; bge; b end` subtree; ours leaves `cmpwi 6; beq` |
| fn_2_2A338 | pending | 97.62 | W base / charRow register numbering in the case-2 prologue |
| fn_2_2A77C | pending | 94.68 | case-2 text-id sum: target reloads W as addi + lwz 0 and keeps rankCol in r8 |
| fn_2_2F544 | pending | 99.70 | out-pointer / charID value register swap (r5/r7) in the lineup filter loop |
| fn_2_306D8 | pending | 89.50 | load_Icon args: target sets r3-r6 before the ternary's compare; ours evaluates the ternary first |
| fn_2_331C8 | pending | 95.95 | target refetches the record before the playMode store in cases 3 / 0x25; ours CSEs it |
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

## fn_2_207FC
dead ends:
- captain = MARIO, captain = captain, captain = 0 in that case; default: before or after; all 99.67
worked:
- `s32 i` (was int) restores the unfolded `cmpwi i,0x14` guard of the 20-store loop
next: give the CHAR_ID_MARIO jump-table entry its own `b end` block, as the target has.

## fn_2_20328
dead ends:
- plain i++ loop (84.8); while / for-without-step; j as s32, int, s16, u8 or u32; `<=19`; `20>i`; `_43C2[i+k]` as destination (83.1)
worked:
- `s32 i` (94.85 to 97.94)
- i+=5 copy loop hand-unrolled x2 gives the ctr 2 loop
next: restore the target's `cmpwi i,0x14; bge` guard on the copy loop, and the Mario-case `b end` block.

## fn_2_24800
next: stop `i + 2` being CSE'd into r25 in loop 1; the target recomputes `addi r3,r26,2` at each call.

## fn_2_25A48
dead ends:
- limit local (97.2); table on lhs (99.25); obj assignment forms; (u16) cast; no cast
worked:
- case 4 without the challenge local (99.55 to 99.78)
next: declaration-order sweep on the challenge pointer and the array base; not tried in this function.

## fn_2_262D0
dead ends:
- declaration order swaps (4 orders); no locals; assign-after-declare; difficulty read from the global directly. All 99.66 or worse.
next: no untried lead logged.

## fn_2_26AF4
dead ends:
- empty `case 5:` (root 3); cases 5+6; 0x24; separate break per label; default:; case 6+7; regrouping; separate case 4/5/6 statement combos (no gain)
worked:
- empty `case 6:` in the no-op group gives root 4 (96.56 to 97.89); leaves `cmpwi 6; beq`
next: find the case set that gives the target's `>4` subtree (`cmpwi 0x25; beq; bge; b end`) without the leftover `cmpwi 6`.

## fn_2_2A338
worked:
- tracker computed after the two display-rule reads; `(s32)shownOnPauseMenu == 1`; declare order textID, tracker, flags, minRow, mode, then assign (96.65 to 97.62; best of a 120-order sweep)
next: W base and charRow register numbering in the case-2 prologue (target lis order, 869C, 8248).

## fn_2_2A77C
dead ends:
- operand order swap (same code); WORK_S16 / s16 work local; u16 textID local (94.10)
next: find the form that reloads W as `addi; lwz 0` and keeps rankCol in r8.

## fn_2_2F544
dead ends:
- all 24 declaration orders of list/out/i/challenge; id local; out++ split; list[n++] (int 96.1, s16 94.1); slot walker (95.2); global direct (97.7); swapped compare (99.65)
next: out-pointer and charID register swap (r5/r7) in the lineup filter loop; no lead logged beyond the sweeps.

## fn_2_306D8
dead ends:
- work pointer + u8 compare (87.6); int flag local (88.6 / 89.05); s8 work (88.6); `frame = 0x14; if (!= 2) frame = sum` (77.0); duplicated call in if/else (67.7); s16 sum (75.3); fully inlined sum (76.8)
next: the target's r3-r6 setup before the ternary's compare; the same argument-order family is open in fn_2_338D4.

## fn_2_331C8
next: find the form that blocks the CSE of the record refetch after `frame =` in cases 3 and 0x25.

## fn_2_338D4
dead ends:
- empty else-if, switch and ternary for the `which == 3` arm
- value-returning inline: if-converted to a select (93.6); void inline with pointer (97.7), reverted
next: a form that yields `bne X; b end; X: add` for the empty `which == 3` arm; also the `(s16)part` argument order of the fn_80036270 call (extsh r5 after lha).

## Open questions
- `starRankTextIDs`: the header says u16[34], but the target reads signed halfwords (lha) in fn_2_2A77C. Casts are used. The header type is suspect.
- `fn_2_44F14`: the shared header says s8; the target has no extsb after the call. A local int prototype is used.
- ChallengeState `_4446[5]` and `[6]` are s8 with -1 meaning none; both are unnamed. `_44B9[54]` is added but unnamed.
- Screen identity: fn_2_20D08 is the main loop of menu REL screen 16 (fn_2_1B7B4 installs it in the screen table). The screen's name is not pinned, so the file stays rep_0788.
