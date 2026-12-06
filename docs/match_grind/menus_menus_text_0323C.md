# menus/menus/text_0323C  (.text 92.40%, 26/67 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_8CF8 | pending | 77.82 | store interleaving |
| cssUnloadScreen | pending | 78.02 | none logged |
| fn_2_B920 | pending | 80.19 | F468 +0x14 store-back |
| randCharBasedOnClass | pending | 83.20 | write pointer, register lifetime |
| randCharAlgo2 | pending | 83.25 | tail and sort structure |
| fn_2_95D8 | pending | 84.74 | opponent captain reload |
| fn_2_C7DC | pending | 85.92 | clrlslwi in tail |
| cssResetRosterStruct | pending | 87.36 | register and scheduling |
| fn_2_9ACC | pending | 89.19 | store interleaving; outer regs |
| teamReady1 | pending | 89.92 | guard order vs base addresses |
| characterSelectControls | pending | 90.81 | register naming |
| randCharacter1 | pending | 90.98 | preheader scheduling |
| challengeSetRoster | pending | 91.32 | pointer and register scheduling |
| cssLoadingScreenRelated | pending | 92.53 | none logged |
| fn_2_B324 | pending | 92.56 | register naming |
| characterSelectABDirectionInputs | pending | 92.87 | toggle base; clrlwi on held |
| cssChangeScreens | pending | 93.46 | shared zero-fill pointer |
| cssTransitionToNewScreen_maybe | pending | 93.84 | case 4 scheduling |
| fn_2_57F0 | pending | 93.96 | parameter lifetime; switch order |
| characterSelectBPress | pending | 94.10 | GameModeSelected and p2_CPU registers |
| fn_2_348C | pending | 94.26 | register swaps only |
| cssRandomFillRoster | pending | 95.39 | clrlwi before xor |
| fn_2_C484 | pending | 95.49 | raw ID and result lifetimes |
| fn_2_3624 | pending | 95.51 | r0 for GameModeSelected |
| fn_2_6AF4 | pending | 95.68 | induction-base scheduling |
| fn_2_A6E0 | pending | 95.78 | register naming |
| fn_2_B66C | pending | 96.53 | caller index and pointer lifetime |
| fn_2_CA60 | pending | 96.95 | clrlwi slot reuse |
| fn_2_6784 | pending | 97.19 | hoisted lbl_8010902C+0xC (symbol split) |
| fn_2_4970 | pending | 97.22 | cursor reload |
| fn_2_A62C | pending | 97.44 | val and inner register naming |
| fn_2_33BC | pending | 97.48 | pointer progression unresolved |
| fn_2_9F70 | exhausted | 97.79 | first four instructions (r0/r3) |
| copyInfoToInMemRoster | pending | 98.40 | register numbering; packed width |
| fn_2_A50C | pending | 98.54 | base and value registers |
| characterSelectAPress | pending | 98.73 | register naming |
| fn_2_A040 | pending | 99.03 | r7 and row pointer swap |
| fn_2_52CC | pending | 99.20 | lis order |
| fn_2_87A8 | exhausted | 99.31 | preheader register |
| fn_2_EAE0 | pending | 99.88 | lbz/extsb order |
| fn_2_AEE8 | pending | 99.96 | col in r29 (target r26) |

## fn_2_8CF8
worked: typed copyCharacterStats helper for four blocks.

## cssUnloadScreen
dead ends: fn_2_6784 call in place of the Bowser body (68.43).

## fn_2_B920
worked: initRosterSlot(i, 0); challengeRosters[captain] copy; `if (result != -1)` switch.
dead ends: raw byte index orders; SSTView struct; fillUnassignedRosterSlot.
next: F468 +0x14 store-back.

## randCharBasedOnClass
worked: signed class buffer; switch order 0/1/2/3; walking pointers.
dead ends: switch order 3/0/1/2 (77.42); cached narrow port (80.68).

## randCharAlgo2
worked: byte-pointer roster read; s8 CHAR_ID buffer; nested variant loop.
dead ends: cached stats base in first loop (79.06).
next: tail and sort structure.

## fn_2_95D8
worked: array-index team loop; s8 picks; status[1] on second hover branch.
dead ends: tail compares dropped by MWCC in every form tried.
next: opponent captain reloaded per team in target.

## fn_2_C7DC
worked: u8 params; setLineupSlot inline; tail calls fn_2_C698.
dead ends: s32 params (78.78); & 0xFF masks.
next: fresh clrlslwi of slot in tail.

## cssResetRosterStruct
worked: call to fn_2_33BC; branch order; bound 48.
dead ends: u16 character index (67.13); walking pointer folds anyway.

## fn_2_9ACC
worked: typed copyCharacterStats helper.
dead ends: copy body as static helper (extra .text symbol).
next: store interleaving and outer registers.

## teamReady1
worked: loop index i reused; call to fn_2_52CC.
next: copy-loop guard evaluated before base addresses.

## characterSelectControls
worked: Y loop 1..8; Z sets 0x45; input gate on gameSetUpStep[team+0x5D]; CSS_PREV_CURSOR_S32.
dead ends: declaration permutations (+0.01 max).
next: cursorPositions bases inside inlined calls.

## randCharacter1
worked: teamBase hoisted before the roster loop.
dead ends: collapsing the two identical addOrRemove blocks.
next: u8 argument materialization.

## challengeSetRoster
worked: signed -1 for missing row; (u8)i truncation; dont_inline pragma (sole caller).
dead ends: shared empty-slot helper (87.19).

## cssLoadingScreenRelated
worked: Challenge roster loop added; shared continuation label; fn_2_348C call.
dead ends: structured stop flag (87.89 vs 92.24).

## fn_2_B324
worked: CharacterStats (*)[9] CharID; s8 element type for -1 stores.
dead ends: no a/b locals; s8 cast on -1 stores only.
next: register naming.

## characterSelectABDirectionInputs
worked: PAD_* names; toggle inline; cursor pointer via menuCursors[0x20]; held u16.
dead ends: fn_2_57F0 u16 second parameter (-0.07).
next: toggle base; clrlwi on held.

## cssChangeScreens
worked: direct global state fields after calls.
next: one advancing pointer across both zero-fill runs.

## cssTransitionToNewScreen_maybe
worked: cases 1 and 2 as separate blocks; controllerInputs newInput field.
dead ends: cached state pointer (82.06).
next: case 4 store scheduling.

## fn_2_57F0
worked: pointer to stored backup state.
dead ends: oldState at idx*4 + 8 (90.03).
next: parameter lifetime; switch order.

## characterSelectBPress
worked: mismatchCount == 0 test; p2_CPU==1 path; CSS_PREV_CURSOR_S32 at six sites.
dead ends: neg/or/srwi idioms; hand-copied fn_2_C698 body (93.00).
next: GameModeSelected in r0 and p2_CPU in r8 through fn_2_C698.

## fn_2_348C
worked: flat for-loop scan with a BOOL/int flag.
dead ends: inner availability inline helper.

## fn_2_C484
worked: duplicate search replaced by fn_2_C324 call; fallback at loop tail.
dead ends: fallback inline near the top (82.89 vs 92.06).
next: raw ID and result lifetimes.

## cssRandomFillRoster
worked: switch cases 0-2 only; team & 0xFF at calls.
dead ends: masking the otherTeam xor (lower).
next: clrlwi before the xor; dead r5 IV.

## fn_2_3624
worked: jump-table order from relocations; arm polarity fixes; calls to fn_2_52CC and fn_2_C698.
dead ends: 9-trip search loops (82-88 vs 89.82); CSS_PREV_CURSOR_S32 at seven sites.
next: r0 for GameModeSelected; prev-store operand order.

## fn_2_6AF4
worked: typed row pointer; (s8) cast on tracker == 1.
next: induction-base scheduling.

## fn_2_A6E0
worked: findRosterOverlap static inline.
dead ends: j declared before i (lower); struct form (fn_2_A50C lower).

## fn_2_B66C
worked: initRosterSlot(i, 1); -1-first switch.
dead ends: plain call to fn_2_A1A0 (not inlined).
next: caller index and pointer lifetime.

## fn_2_CA60
worked: initRosterSlot(slot, team) inline; (slot & 0xFF) * 4.
dead ends: masking the stored value; C698 tail (not retested).
next: reuse of the clrlwi'd slot for slot*4 and the stored value.

## fn_2_6784
worked: retry scan restarts at rosterCharID[1][0]; struct fields.
dead ends: lbl_8010902C+0xC address forms (all fail).
next: needs a symbol split.

## fn_2_A62C
worked: rosterCharID[0][i] and [1][j]; unsigned val != 0xFF.
dead ends: inner static inline (much lower).
next: val and inner pointer register swap.

## fn_2_4970
worked: fn_2_C698 for the register part; cursor read once.
dead ends: search as static inline (lower).
next: charID-match cursor reload.

## fn_2_33BC
worked: full loop over slots 1..8.
dead ends: explicit pointer advance; named array pointer.
next: untried: opaque trip count or struct-stride walk.

## fn_2_9F70 (exhausted)
worked: `s32 result = port;` declared after otherPort.
dead ends: goto/switch rewrite (78.27); s8 result; s32 port (83.85).

## copyInfoToInMemRoster
worked: nested two-team loop; team-indexed dst and lineup.
dead ends: copy loops as helper (lower).
next: packed-byte extraction width (extrwi one bit off).

## characterSelectAPress
worked: cssChallengeLocked inline; structured search with break.
dead ends: (u8)port in the fn_2_5184 call (5184 drops 7 points).
next: team and captain register naming.

## fn_2_EAE0
worked: port pick and do-while skip as inlines; self-compare loop test.
dead ends: flag as ternary; playerNumberByPort type variants.
next: lbz/extsb order for playerNumberByPort[i].

## fn_2_AEE8
worked: row before col; u8 best, t2, t at top.
dead ends: no captain local (99.91).
next: col in r29.

## fn_2_A50C
worked: findRosterOverlap helper.
dead ends: signed compare local (lower).

## fn_2_A040
worked: fallback block last, no goto.
dead ends: early fallback return at top (0%).
next: r7 and row pointer swap.

## fn_2_52CC
worked: forwarded store index CSS_CURSOR(gameSetUpStep[0x59]) = 10.
dead ends: u8 local for the taken flag (lower).
next: lis order.

## fn_2_87A8 (exhausted)
worked: lhz input widened to u32.
dead ends: player temps; pointer getter (no change).

## Open questions
- Symbol splits (config, not done): starMissionCompletionTracker, lbl_8010902C, and an unnamed object at Static_Stats_Tables+0x51F8.
- Typed externs for cssWork and capSelectState: mixed results. Not applied.
- addRemoveCharVariantRelated as u8(u8, u8, u8): mixed results. Not applied.
- Stale include/Unknown prototypes are shadowed by local prototypes here.
- Flip blocker: .data 304 B and .rodata 80 B on our side, none on target (older log).
- captain_select.c calls stopShowingCaptainProfile with no argument (older log).
