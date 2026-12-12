# game/game/fielding/fielder_ai  (.text 100.00%, 59/59 functions matched)
Status: complete

## Open questions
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
