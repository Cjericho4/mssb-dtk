# main/Unknown/File_0x80058394  (.text 67.86%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| zMenuLoadGraphics | pending | 67.86 | target keeps 7 GPRs (r25-r31, frame 0x30) and ours uses 5 (frame 0x20). Target keeps the swing result live in r29 until the record stores |

## zMenuLoadGraphics
dead ends:
- Same draft with the alternate macro form `(graphicsRelatedArray + slot)[firstHandle]`: 60.80, no gain.
- Row pointer as explicit byte offsets (team * 0x5A0 + slot * 0xA0) instead of the array index: 66.85, no gain, reverted.
worked:
- Draft from the asm, taking MenuScene* (the asm reads r3 and firstHandle at 0x14). Flag indexed by aiPosSwapInputs.playerWhoPaused at +0xCF63. Records at graphicsRelatedArray[firstHandle + N]. Static row from inMemRoster[pw][cursor-1].CharID: 60.80.
- Flag pointer indexed by aiPosSwapInputs.playerWhoPaused, and CaptainStarHitPitch cached in a local so it stays live across the translate call: 66.85.
next: keep the swing result live in r29 until the record stores. The remaining diffs are register allocation and the record reload pattern. Do not grind this further without a new lead.

## Open questions
- zMenuLoadGraphics had no callers in src. Its header prototype was void(void), but the asm takes an argument, so the prototype now takes MenuScene*.
- The flag byte at aiPosSwapInputs+0xCF63 sits in the _CF5F padding of AiPosSwapInputs_s. It is a per-pausing-player done flag. No named field exists.
- The CharacterStats bytes 0x34-0x36 (CaptainStarHitPitch, NonCaptainStarSwing, NonCaptainStarPitch) are used as they are. The +11 bias is undocumented.
