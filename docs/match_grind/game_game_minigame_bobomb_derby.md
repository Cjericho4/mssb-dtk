# game/game/minigame/bobomb_derby  (.text 100.00%, 28/28 functions matched)
Status: complete

## Open questions
- Identify the owner of the unused .bss interval 0xB6A0–0xB6B8. The Derby flags occupy 0xB698 and 0xB699. Keep the remaining 24 bytes in the generated gap.
- Check whether minigamePlayerSelectedOrder should be signed in all modes. The Derby initializer uses the same -1 sentinel as the signed player slots.
- Width mismatches. minigameAICountDownTillAction is s16 at 0x1DD0 but accessed as one byte in fn_3_111C5C and the switcher. ai_wbThrowType_bbVertAngle is u8 at 0x1DCE but accessed as 2 bytes in bOD_BatterAI and fn_3_111C5C. Raw casts are used. Widening the u8 would overlap wallBallAISwitchVar at 0x1DCF.
- Enum-shaped with no enum: turnOverStatus (0 playing, 1 just ended, 2 fading); pointsTargetReachedInd (0/1 here, 2 in barrel_batter); starPitchType == 1; changeScene args 1, 3, 6; sound IDs 0x1BD and 0x1BE.
- Suspect names: bODPitchType reuses BARREL_BATTER_PITCH_NUM, which is not proven for this mode. bB_bombBarrelHitInd and bB_bombBarrelID hold yaw and pitch here.
- Unknown: lbl_3_common_bss_32220[8] == 4, _1DF4, and the 0x78 memset size of the AI block (no named struct yet).
