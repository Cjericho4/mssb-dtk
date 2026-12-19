# menus/menus/character_select/character_select  (.text 99.69%, 65/67 functions matched)
The roster copy, character controls, class selection and variant paths use the menu and roster types. See the verification notes below.

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_C7DC | pending | 90.96 | retry-label form 93.60 awaits a goto decision; then store order |
| characterSelectBPress | pending | 97.27 | Keep the previous cursor address live |

## cssUnloadScreen
Use the same roster helpers as the standalone code. The retail routine tests the music state first. It then waits for each file load in turn. Only resume the saved teams when the Challenge flag at +0x4445 is set. The other path selects the opponent and copies the saved lineup. The target loads superstarUnlocked[0xE4] after both stores at +0x4445 and +0xCFA1.

The character select tables occupy .data 0x720 through 0xFFF. The 4 bytes at 0x71C are zero alignment padding. The file lists start at 0xD14, 0xD24 and 0xD44. The position names at 0xE3C point into rep_0318. The main menu reads the two sets of 18 character IDs at 0xE64 and 0xE88.

Adapted the table layout and unload sequence from nlopez99/mssb-decomp commits 094f09f9c and ec07e4a93.

## fn_2_C7DC
The two lineup arrays have a 0x24-byte team stride. Each entry has a roster slot at +0, batting order at +1 and fielding position at +2. The captain and random picks use different store orders. Set the character ID first on both paths.

The retail duplicate check branches directly to the slot test. The structured loop uses a common test after the scan. A retry label scores 93.63% with the separate stores. Keep the structured loop. A flag and a separate scan helper both add branches.

Retry-label form (kept in build/.match_grind/cs.goto_C7DC.c, not committed because match.md allows goto only for exit threading and arm jumps; fn_2_A1A0 and fn_2_9F70 already use the same retry label): `retry:` above the slot-0 test, the duplicate scan does `goto retry`, no do/while. It gives the exact loop (ctr only, no j test) and hoists the three table addresses above the slot test as in retail: 90.96 -> 93.60. Needs a decision on the goto rule.
On the retry form, still different: (1) the first duplicate compare is `cmpw r3, r0` where retail has `cmpw r0, r3`; swapping either operand order changes nothing. (2) The random-path stores: retail emits lineUp.bo, lineUp.rs, lbl.bo, lbl.rs, lineUp.fp, CharID, lbl.fp, and shares one zero-extension of slot between the inMemRoster index and the inlined fn_2_C698 (ours does it twice).
dead ends on the retry form: 13 store orders and chain shapes (separate, rs=bo, four-way chains, CharID moved, fp chained) 87.5-93.6; casts on the inMemRoster slot index; fn_2_C698 taking s32 idx (drops fn_2_C698 to 95.11 and 9 others); the permuter's best (fp chain passed to fn_2_C698) scored 93.48 in the real build.
permuter note: the permuter build does not reproduce the real one here: base.c makes fn_2_C698 static inline, which drops a clrlwi that the auto-inlined call keeps, so its scores do not carry over.
Compare the first cmpw operands and the order of the indexed stores. See nlopez99/mssb-decomp 094f09f9c and cd5acd9fc for the layouts and a300f23c1, 8f18c86c7 and a1a8e1fa3 for the stores.

## cssResetRosterStruct
The saved position is signed in the comparison with slot 0. The target reads the resume flag once per team. Use TEAM_MANAGEMENT_LOCAL_VIEW. The full 0x24C98-byte declaration lets MWCC move that load above the team loop. The menu reads only through +0xCFA1. The same view keeps the store order in cssUnloadScreen, cssChangeScreens and cssTransitionToNewScreen_maybe.

## cssChangeScreens
The exit timer is signed. Clear the four completion flags and challengeMusicRestarted separately. Reset previousState after changeScreenVariables(9). The target stores zero at +8. Writing currentScreen at +2 would undo the switch to screen 9. Set the first menu flag before loading the zero at +0x15C.

## cssTransitionToNewScreen_maybe
Keep cases 1 and 2 separate. Read controllerInputs.newInput. Keep the 8-byte state area at .bss 0x3A0. A single u8 places the following array four bytes early. Check the object symbols with readelf -sW. The handedness array starts at 0x3A8. The next four bytes start at 0x3E0. The two rows of nine saved character IDs start at 0x3E4. The remaining 0x350 bytes start at 0x408.

Compare the storage with nlopez99/mssb-decomp commits 10f1a9c08, 6bf82b40f, a3cac945e and 10cd89125. See commits 094f09f9c, ec07e4a93 and 15c6c7e31 for the menu fields.

## characterSelectBPress
Keep fn_2_EC54 inline. Its two nested loops remove four extra calls. Read the low byte of the BOOL from cssChallengeLocked before testing bit 0. See the lock check in nlopez99/mssb-decomp commit dcd7a6da1. The retail code uses a full register for the slot and masks the low byte in fn_2_C698. The position map must contain each position once. Retail assumes the position exists, so `slot` is left uninitialized (initialising it to zero added a register: 97.18%). The target keeps the previous cursor address live through the removal path.
Retail computes port*4 once (r6) for captainSelectedID, lineupCursor and lineupCursorPrev, keeps &lineupCursorPrev[port] in r7 (stwu) and reads it again in the 2-player removal path; port is in r31 and the capSelectState+0x2E base (shared by the inlined fn_2_EC54) in r18. Ours puts that base in r31 and shifts every saved register by one.
dead ends: `pad` replaced by `port` 95.10 (the CSE comes back but registers shift); `s32 *prev = &cssWork.lineupCursorPrev[port]` at declaration 90.40, at first use 91.46, from pad 92.36. Scoped pragma probes (opt_propagation, opt_common_subs, opt_lifetimes, opt_loop_invariants, opt_strength_reduction, opt_dead_code, opt_dead_assignments, peephole, scheduling, optimization_level 2/3, unroll, global_optimizer, inline_depth(0)) on characterSelectBPress and fn_2_C7DC: none raises either.
permuter note: base.c differs from the real build by 5 instructions even with cssChallengeLocked, fn_2_EC54, fn_2_EC34 and fn_2_C698 kept, so a run would mislead.

## cssRandomFillRoster
Use an s32 team for the roster index. Use `(u32)port ^ 1` for the other port. The unsigned expression keeps the input byte live until the logo and process calls.

## Verification notes

- The menu picker at 0x6784 reads ten IDs from 0x80109038. The final ID is Mario. The retry loop rejects that pick after it fills slot 0.
- 0xEAE0 uses the same cursor twice in its final test. Replacing the test with an unconditional loop reduced the score to 88.65%. The nested search and the direct port expression match.
- Keep the common exit after the variant search. Breaking both loops added branches. The scores were 94.61% for characterSelectControls, 96.21% for fn_2_4970, 95.69% for randCharAlgo2 and 87.96% for randCharacter1. Inline searches gave 98.73%, 93.44%, 98.21% and 97.78% respectively. The same break form gave 95.67% for fn_2_3624 and 98.25% for characterSelectAPress.
- The four class paths in randCharBasedOnClass share one random fallback and one variant update. Separate fallback loops gave 88.65%. The variant helper gave 99.65%. The one shared tail matches.
- In cssLoadingScreenRelated a short variant row ends the search for that slot. An inner break gave 99.96% and a helper gave 99.52%. Retain the jump to the next slot.
- fn_2_9F70 leaves its result unset outside presets 1 to 3; the retail code returns the incoming port register. Initialising it to the port added an extsb into r3 (99.71%); an s32 parameter gave 91.92%.
- A second pass in fn_2_9F70 restarts the search. Resetting the index in the inner loop gave 84.31%.
- The only remaining inline pragma guards cssTransitionToNewScreen_maybe. Removing it inlined that function in teamSelectScreenMain and cut the score to 39.69%. Check the translation unit boundary first.
- A short row of variantPairs contains CHAR_ID_NONE. The selection flag for that sentinel is the byte before charOnCharacterGridSelected. Address it through the full static table.
- In the menu translation unit the character argument of addOrRemoveCharacterToTeam is s32. Using int changed fn_2_B508 and randCharAlgo2 to 99.38% and 98.37%.

## Challenge presets and saved lineup

- The menus loader at 0x554 reads 0x46E0 bytes from ZZZZ.dat +0x06CF8800 into Static_Stats_Tables at 0x8034E9A0. The first 54 records have a 0xA0 stride. Each record holds its character ID at +0x24.
- The presets start at ZZZZ.dat +0x06CFCB80, or 0x80352D20 in memory. Add 0x48 per captain group and 0x12 per preset. There are 12 groups and four presets per group. Bytes 0 through 8 hold character IDs. A value of 0xFF marks an empty slot. All nine trailing bytes are 0x0A in each retail preset. Preserve those bytes.
- Use the 12-byte table at 0x80108EC4 to map a captain ID to a group. The first slot can differ. For group 11, preset 0 starts with gray Dry Bones (48). Presets 1 through 3 start with Bowser Jr. (19). Preset 0 has no players for groups 6 through 10. Preset 3 contains only the captain for all groups.
- fn_2_6AF4 and challengeSetRoster require an opponent ID from the captain table. The retail comparison sign-extends the byte at g_Challenge +0x441F. The unsigned view remains available to other callers.
- fn_2_A288 checks slots 1 through 8 of presets 1 and 2 for a captain conflict. fn_2_B920 uses the resulting flags to choose a preset. challengeSetRoster clears both preset selectors and reads preset 0 for the opponent.
- The player's saved Challenge lineup lives at g_Challenge +0x40B8 (0x80365D08). Each of the nine slots has a six-byte stride. Read the signed 16-bit character ID at +0, batting order at +2, fielding position at +3 and handedness at +4. The preset bytes do not specify batting order or fielding position.

## Saved fielding positions

- Use the signed position at cursorPositions +0x14 for teamReady1 and fn_2_3624. Each team has nine one-byte slots. Both functions copy the character ID, batting order and fielding position to the saved Challenge lineup. The stores also update the in-memory roster and lineUpInfoStruct.
- Preserve the unsigned views. Changing the two fields globally changes unknownSettingTeamValues in the DOL and cssUnready in the menus REL.
