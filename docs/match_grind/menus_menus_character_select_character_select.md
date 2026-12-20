# menus/menus/character_select/character_select  (.text 99.8%, 66/67 functions matched)
The roster copy, character controls, class selection and variant paths use the menu and roster types. See the verification notes below.

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_C7DC | pending | 93.73 | cmpw operand order, slot-0 mulli schedule, random-path store order and registers |

## cssUnloadScreen
Use the same roster helpers as the standalone code. The retail routine tests the music state first. It then waits for each file load in turn. Only resume the saved teams when the Challenge flag at +0x4445 is set. The other path selects the opponent and copies the saved lineup. The target loads superstarUnlocked[0xE4] after both stores at +0x4445 and +0xCFA1.

The character select tables occupy .data 0x720 through 0xFFF. The 4 bytes at 0x71C are zero alignment padding. The file lists start at 0xD14, 0xD24 and 0xD44. The position names at 0xE3C point into rep_0318. The main menu reads the two sets of 18 character IDs at 0xE64 and 0xE88.

Adapted the table layout and unload sequence from nlopez99/mssb-decomp commits 094f09f9c and ec07e4a93.

## fn_2_C7DC
The two lineup arrays have a 0x24-byte team stride. Each entry has a roster slot at +0, batting order at +1 and fielding position at +2. Set the character ID first on both paths. The retry label (`retry:` above the slot-0 test, `goto retry` from the duplicate scan) gives the exact loop and hoists the three table addresses as in retail. The duplicate scan is a nested `for (k = 0; k < 2; k++)` over both rosters, as in fn_2_A1A0; it fixes the scan's pointer register (93.63 -> 93.73).
Still different: (1) both duplicate compares are `cmpw r3, r0` where retail has `cmpw r0, r3`; operand order, `int`/`u32`/enum types for pick and casts don't change it. (2) The slot-0 path schedules `mulli r0, r31, 0xa0` one store early, so the captain load lands in r7, not r6. (3) The random path's stores: retail emits lu.bo, lu.rs, lbl.bo, lbl.rs, lu.fp, CharID, lbl.fp, with team in r0, slot in r11 and slot*4 in r12. The zero-extension of slot is already shared with the inlined fn_2_C698.
`lu.rs = lu.bo = slot; lbl.rs = lbl.bo = slot; lu.fp = slot; CharID = pick; lbl.fp = slot;` gives the exact retail store order, but slot*4 then needs a saved register (r26) and the volatile registers shift: 87.7.
dead ends: every order of the seven random-path stores as separate statements; every per-table chain form (bo/rs separate, rs=bo, bo=rs) with fp separate or cross-chained and CharID at every position (256 variants, none above 93.70); cross-table chains per field in every field order; an inline helper filling one LineUpInfo for both tables; pointers to the team rows (`LineUpInfo *a = lineUpInfoStruct[team]`) in three store forms, best 91.34; all 120 orders of the slot-0 statements. A duplicated `lbl.fp = slot` store first scores 95.68 (it moves the lbl address computation first); not usable.
permuter: 30 minutes with the whole unit kept (local copy of decomp-permuter with extract_fn's body stripping disabled, objdump filtered to the function); best usable change was the k-loop.
next: needs a fresh reader. The retail order looks like the chain form above with less register pressure; look for what frees one volatile register there (an address formed once and reused), or a different source shape for the whole tail, such as the inlined fn_2_C698 taking its row pointers from the caller.

## cssResetRosterStruct
The saved position is signed in the comparison with slot 0. The target reads the resume flag once per team. Use TEAM_MANAGEMENT_LOCAL_VIEW. The full 0x24C98-byte declaration lets MWCC move that load above the team loop. The menu reads only through +0xCFA1. The same view keeps the store order in cssUnloadScreen, cssChangeScreens and cssTransitionToNewScreen_maybe.

## cssChangeScreens
The exit timer is signed. Clear the four completion flags and challengeMusicRestarted separately. Reset previousState after changeScreenVariables(9). The target stores zero at +8. Writing currentScreen at +2 would undo the switch to screen 9. Set the first menu flag before loading the zero at +0x15C.

## cssTransitionToNewScreen_maybe
Keep cases 1 and 2 separate. Read controllerInputs.newInput. Keep the 8-byte state area at .bss 0x3A0. A single u8 places the following array four bytes early. Check the object symbols with readelf -sW. The handedness array starts at 0x3A8. The next four bytes start at 0x3E0. The two rows of nine saved character IDs start at 0x3E4. The remaining 0x350 bytes start at 0x408.

Compare the storage with nlopez99/mssb-decomp commits 10f1a9c08, 6bf82b40f, a3cac945e and 10cd89125. See commits 094f09f9c, ec07e4a93 and 15c6c7e31 for the menu fields.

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
