# game/game/fielding/fielder_ai  (.text 99.78%, 50/59 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_AAC84 | pending | 97.60 | receiver.z load vs speed fdivs order (f5/f6); inlined into makeThrowVariables |
| makeThrowVariables | pending | 98.19 | prologue r8/r9 swap; inlined fn_3_AAC84 body; 0.0f load form (+4 B) |
| tagOutValues | exhausted | 98.93 | dead fcmpo of vel + accel vs jog; target emits the dist - vel fsubs before it |
| fielderBodyCheck_setStatus_Pos_Velo | pending | 99.07 | residual not recorded |
| setCutoffThrowTargetLocation | pending | 99.36 | len coloured f3 vs f0 after the 1.0f arm; one extra fmr and b |
| fn_3_A41E8 | pending | 99.82 | FPR colours only (conversion, fielder.z, base.x) |
| runnerTimeToCoverBase | pending | 99.84 | framesToBase and coveringFielder swapped (r26/r28) |
| fielderAIChaseRunner | pending | 99.95 | prev in r26 (ours) vs r25 (target), shared with the second block |
| throwTimeToBase | exhausted | 99.97 | windup/partial add operand order (MWCC reassociates) |

## fn_3_AAC84
dead ends:
- explicit speed/dx/dz/square body instead of throwFramesToPoint, 4 square forms x 3 speed positions: 95.27-97.15
- receiver x/z copied into locals: 97.60 unchanged here, but makeThrowVariables drops to 71.56
- `InMemFielder* receiver` pointer: 88.07; `s16 receiverIdx`: 97.33
- passing &g_Fielders[...] directly, or 16 copies of the helper body: neutral or worse
worked:
- body is the shared throwFramesToPoint helper (best of the bodies tried)
- square form `sqx = dx*dx; dz = dz*dz; dist = dolsqrtf2(dz+sqx)`
next: the target issues the receiver.z load before the speed fdivs; no statement order has reproduced that yet.

## makeThrowVariables
dead ends:
- explicit dx/dz/sqrt for throwDistance instead of distanceXZ, 4 forms: 96.22-97.03; fully inlined expression: neutral
- fielder->CharID instead of fielderChemistry(): 97.16
- target does not CSE g_Fielders[fielderIndex].CharID with the fielder pointer; moving the fielder init later was worse
- position sweeps of the loc line, the currentVelocity = 0.0f store, and the store block: none better; s16 loc: neutral
worked:
- armSpeed local for the arm-stat value (throwSpeed is address-taken), g_Fielders[at4]. index instead of a receiver pointer, ball-position sums in ballX/Y/Z temps, throwStartingLocation stores moved late (90.69 -> 93.19)
next: none recorded for the prologue r8/r9 swap; the 0.0f load form is also open.

## tagOutValues
dead ends:
- gap local before the if: 98.35 (compare vanishes); empty body or `vel = jog`: 98.35
- gap = gap, gap recomputed in the body, gap-first with no vel local, dist2 local, vel = vel, vel += accel bodies, function-scope dist: 98.35 or 98.89
- if/else with both arms the same: 97.92
- goto form at the five sites 92.78; flag form 89.73; inline helper 17.74 (goto kept, see open questions)
next: none (exhausted).

## fielderBodyCheck_setStatus_Pos_Velo
dead ends:
- flip `diff == countdown` operands: neutral
- drop the charID local (inline fielder->CharID): 90.39
- int charID; int loc; u8* consts row pointer; charID read before the decrement: neutral
- int status: 97.96; switch(status): 91.33; charID after the knockOutVelo store: 90.39
- single-statement sweeps of the four cover-release stores: none better
- static inline releaseCoverage(fielder): neutral; early-return chain instead of if/else-if/else: neutral
next: none recorded.

## setCutoffThrowTargetLocation
dead ends:
- plain if clamp 98.96; `0.1f >= len` 98.97; minLen local 98.96; empty-then if 98.49; `<||==` form 98.03; ternary `(len > 0.1f) ? len : 0.1f` 99.35
- single variable for lenSq and len: 98.58 / 98.99
- ternary for the 1.0f/sqrt choice: 99.01
worked:
- `len = (len <= 0.1f) ? 0.1f : len;` clamp (98.90 -> 99.30)
- `stepX` assigned before `stepZ` (99.36)
- thrower/cutoff decl-initialisers split into bare decls, cutoff assigned first, just before `frames = throwFramesToPoint(...)` (95.97 -> 96.68)
next: none recorded.

## fn_3_A41E8
dead ends:
- distanceXZ helper, speed before or after: 97.15 / 87.46
- dz*dz and dx*dx in place: 99.77; sqz/sqx then sum: 98.33
- hoisting baseX/baseZ above the distance: 92.44
- 6 square forms x 6 statement orders: none above 99.82
worked:
- `dz=...; dx=...; speed=...; sqz = dz*dz; dx = dx*dx; dist = dolsqrtf2(dx + sqz);` with an `f32 sqz` local (99.16 -> 99.82)
next: none recorded. Instruction order matches; the target puts conversion in f2, fielder.z in f1, base.x in f3.

## runnerTimeToCoverBase
dead ends:
- index form g_Runners[runnerIndex] (no runner pointer): 94.59; g_Fielders[...] index form: 88.79
- s16 coveringFielder or s16 framesToBase: neutral
- manual expansion of setRunStrategy/setThrowStrategy: neutral
- position sweeps of framesToBase, coveringFielder, fielder and the ballDist line: none better
worked:
- throwStratToMakePlay / runningStratToMakePlay as indexed globals instead of lbl_3_bss_17F8 offsets (74.48 -> 82.24)
- baseX/baseZ loaded from base_MoundCoordinates first; dx/dz derived from them
- sum split: `frames = windup + frames; frames = frames + lbl_3_data_1C40;` (94.27)
- framesToBase read right after the runner pointer init; ballDist read just before runFrames (95.13 -> 95.53)
next: none recorded.

## fielderAIChaseRunner
dead ends:
- one function-scope `s16 prev` shared by both blocks: 99.64
- drop `int assigned` (single s16 prev from the table, or re-read the table): 99.90
- `int prev = (s16)assigned`: 99.73; `(s16)assigned` at each use: 99.90; `assigned = (s16)assigned`: 99.73
- shared function-scope `int prev` with an (s16) cast in block 1: 99.76
- pointer hoisted to the top of the function: 96.21
- store-order sweep of isResponsibleForCoveringALocation in block 1: none better
worked:
- `s16 assigned` with a local `s16* assignedLocs` pointer, so the table access is addi + lhax/sthx (97.80 -> 98.91)
next: none recorded. Residue is prev in r25 (target, with extsh.) vs r26 (ours).

## throwTimeToBase
dead ends:
- windup-first operand order in every form (`windup + totalFrames`, `windup + (frames+0x14)`, +0x14 folded into the call, `frames += 0x14`): 97.45-97.49; MWCC reassociates and drops the addi
- `0x14 + frames` and compound `+=`: neutral
- declaration-order sweeps of locals (21 variants): no effect
- square forms F / F_swap (inlined multiply): 85-93
- prologue single-statement sweep (51 moves): none better
worked:
- `throwStratToMakePlay[i]` as an indexed global instead of `lbl_3_bss_17F8[12+i]` (73.15 -> 79.32)
- single if/else with the negated condition and the default block first (exact size)
- sum split: `totalFrames = frames + 0x14; totalFrames = totalFrames + windup; totalFrames = totalFrames + lbl_3_data_1C40;` (96.63)
- ballDist read sunk to just before runFrames (97.44 -> 97.80)
next: none (exhausted).

## Open questions
- Unit is not at 100%. Nine functions above are open.
- Possible struct for the file statics: the target reads a byte at 0x17FF inside lbl_3_bss_17F8, which suggests one struct with 4-byte elements. This is not recorded as tested. Any change must keep the existing .bss offsets (.bss is 100%).
- Gotos, measured against the structured form (kept):
  - tagOutValues, five sites: goto 92.78 vs flag 89.73 vs inline helper 17.74. A do/while(0) does not fit inside the nested for loops.
  - fielderHasBall afterInput: goto 99.88 vs flag 97.16.
  - autoMovement10_HasBall humanInput: goto 99.58 vs flag 97.68; afterChase: goto 99.58 vs duplicated test 99.32.
  - fielderAIDecideWhatRunnerToTarget checkOverrideReasons: goto 99.38 vs found-flag 99.08. This margin is the thinnest (+0.30). A better structured form would replace it.
  - runnerTagUpOrBatterTo1B tagFound: goto +3.06 over the structured form; prevBaseFrames +10.85 over the best structured form.
- Enum-shaped values with no enum:
  - g_FieldingLogic.stickAngleClassification: 0 neutral, 1 right, 2 up, 3 left, 4 down
  - g_FieldingLogic.humanSelectedPlaceToThrow: observed 0, 1, 2, 3, 6, 8
  - InMemRunnerType.runningDirectionCode: 1 toward next base, 2 stopped, 3 back
  - locationThrownTo: 6 = cutoff, 0-3 = bases; fielderAIMakePlay uses 9 as a chase-runner sentinel
  - knockBallLoose knockOutCause: 0 body check, 1 stadium hazard, other fireball
  - g_FieldingLogic.setThrowSpeedTypeTo9Ind: 0, 1, 9
  - control-stick cutoffs 0xe00 / 0xa00 / 0x600 / 0x200
  - sound id 0x1A8 in setFielder215; hexBaserunnerTracker / hexMovements masks (0x1000, 0x110)
- Suspect existing name: g_FieldingLogic.playerAtMoundCutoffLocation (0x105) is compared as a plain flag. Not renamed.
- Evidence-thin invented names: inningLimit, indBallNearBaselineWhereRunnerIs, framesRunnerIsOutOfReach, runnersInStartingBaselineBits, enoughTimeToGetLeadRunnerAt2B. nOffensivePlayersAtStartOfPlay came from Ghidra.
- Field name conflict: fielderAIMakePlay reads g_GameLogic.awayTeamBattingInd_battingTeam at 0x10, while setFielder215 reads offset 0x8 (teamFielding). One name is probably wrong. Not resolved in the log.
- lbl_3_data_1C38 is declared u8[2] in the .c; symbols.txt says size 1. Not verified.
- maybeUnused_SetThrowSpeedType2: float vs double parameter unresolved; no callers in the repo.
- Local declarations still without a header home (session 1 list, not rechecked): base_MoundCoordinates, lbl_3_data_475C, throwSpeedArray, bodyCheckBallAngles, calculateChemistry, chemThresholds, and others.
