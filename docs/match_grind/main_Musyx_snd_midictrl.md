# main/Musyx/snd_midictrl  (.text 68.39%, 28/35 functions matched)
readability pass pending: inpResetMidiCtrl, inpGetMidiCtrl, inpGetChannelDefaults, inpFXCopyCtrl, inpGetAuxA, inpGetAuxB, inpTranslateExCtrl, inpGetExCtrl, inpSetExCtrl

| function | status | pct | what is left (one line) |
|---|---|---|---|
| _GetInputValue | pending | 37.02 | bipolar path as shared tail; varGet cast width; combine & 0x10 path |
| inpSetRPNHi | pending | 37.32 | re-check the RPN bodies against the 9-byte CHANNEL_DEFAULTS |
| inpSetRPNDec | pending | 35.69 | re-check the RPN bodies against the 9-byte CHANNEL_DEFAULTS |
| inpSetRPNInc | pending | 35.69 | re-check the RPN bodies against the 9-byte CHANNEL_DEFAULTS |
| inpSetMidiCtrl | pending | 27.31 | re-check against the bss layout after the 9-byte CHANNEL_DEFAULTS |
| inpInit | pending | 84.36 | 0x10000 scale literals; struct field order |
| inpResetChannelDefaults | pending | 73.70 | 8-byte copy from lbl_803CC39C / lbl_803CC398 (values unknown) |

## _GetInputValue
dead ends:
- Rewrite with `goto bipolar` threading: 34.58, reverted. The flat if/else order in the draft is closer.
next: the target uses the bipolar path as a shared tail for the LFO and ex-controls. Check the varGet cast width and the `combine & 0x10` path.

## inpSetRPNHi, inpSetRPNDec, inpSetRPNInc
dead ends:
- Local 9-byte shadow type for inpChannelDefaults: RPNHi 36.98, Dec and Inc 35.29, but inpSetMidiCtrl fell to 26.18. Reverted.
worked:
- CHANNEL_DEFAULTS is 9 bytes in musyx_priv.h (pbRange plus unk01[8]). RPNHi, Dec and Inc went up about 3 to 6 points.
next: re-check the RPN bodies against the 9-byte struct. The target strides are set*0x90 + ch*9, with mulli 0x860 for midi_ctrl and a 0x458 voice stride.

## inpSetMidiCtrl
next: re-check against the bss layout after the 9-byte CHANNEL_DEFAULTS change. The larger arrays shifted the bss addresses.

## inpInit
next: check the 0x10000 scale literals and the struct field order against the target.

## inpResetChannelDefaults
worked:
- CHANNEL_DEFAULTS is 9 bytes (follow-up applied).
next: the target copies an 8-byte constant at offsets 1..8 (lbl_803CC39C / lbl_803CC398) after setting pbRange = 2. The values are not recoverable from this unit.

## Open questions
- lbl_803CC39C and lbl_803CC398 are 4-byte sbss values. Their values are not recoverable from this unit, so they are left unset.
- midi_ctrl, fx_ctrl and inpChannelDefaults layout order affects the bss addressing for inpSetMidiCtrl. The struct fix is applied. The re-check is still open.
- 0xFF as the "no channel" sentinel has no CHANNEL_NONE macro in the headers. It is left as a literal.
- Dirty-flag masks in inpGet* have no named enum. They are left as literals.
- inpSetRPNLo has an empty body in the source. It has no score row.
