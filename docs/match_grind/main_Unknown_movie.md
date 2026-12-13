# main/Unknown/movie  (.text 62.41%, 7/36 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_800AFFC0 | pending | 88.89 | cmp/sub ordering vs asm |
| fn_800B0390 | pending | 67.40 | lbl base reload and store order |
| fn_800B0580 | pending | 56.96 | same shape as fn_800B0390; store order |
| fn_800AD490 | pending | 54.46 | return-value path; branch polarity of extsb/bge chain |
| fn_800AD780 | pending | 62.95 | code==4 branch and lbl_803CC170 test order |
| fn_800AD6BC | pending | 51.08 | extlwi/divwu ordering; ext term form unverified |
| fn_800AD830 | pending | 67.37 | branch polarity of the code select |
| fn_800ADB04 | pending | 96.29 | order of stores around lbl_803CC1AC |
| fn_800B0134 | pending | 85.56 | loop/reload shape; OSRestoreInterrupts argument |
| fn_800AD9F4 | pending | 65.76 | gate order and msg 3 placement |
| fn_800B0008 | pending | 86.52 | wrap-branch register shape |
| fn_800ADC40 | pending | 93.42 | thread stack/param args; sdata2 order |
| fn_800AFC10 | pending | 59.09 | reset-store ordering |
| fn_800B05E4 | pending | 57.65 | data_803C6780 read; alloc argument order |
| fn_800B0230 | pending | 60.23 | error gate and ARQ argument order |
| fn_800B03F4 | pending | 62.23 | error gate polarity and ARQ argument order |
| fn_800AD500 | pending | 58.32 | pointer chain offsets; GXInitTexObj arguments |
| fn_800ADD70 | pending | 66.56 | GXSetChanMatColor argument (see Open questions) |
| MovStreamThread | pending | 75.95 | strncmp argument order; empty-loop delay |
| fn_800AF9B4 | pending | 77.09 | auto-inlining of fn_800B0008/fn_800B0134 |
| fn_800AE8B8 | pending | 92.11 | case 2 clear ordering |
| fn_800AFD4C | pending | 69.84 | inlining of fn_800B0230/fn_800B03F4 |
| fn_800AE5B8 | pending | 44.69 | fold movieMixInto into this function |
| fn_800AF5FC | pending | 46.89 | slot rotation order |
| fn_800AD070 | pending | 70.69 | slot-state gating order |
| fn_800AF1A8 | pending | 76.18 | goto-based phases |
| MovDecodeThread | pending | 53.73 | thread restructuring |
| YUV2RGB | pending | 22.40 | packing format and tiling unverified |
| YUV2RGB_ | pending | 20.98 | packing format and tiling unverified |

## fn_800AFFC0
next: check cmp/sub ordering against the asm.

## fn_800B0390
next: lbl base reload and store order differ from the target.

## fn_800B0580
next: same shape as fn_800B0390; compare store order.

## fn_800AD490
next: return-value path differs; check branch polarity of the extsb/bge chain.

## fn_800AD780
next: check the code==4 branch and lbl_803CC170 test order.

## fn_800AD6BC
next: extlwi/divwu ordering; the ext term form is not verified.

## fn_800AD830
next: branch polarity of the code select.

## fn_800ADB04
next: order of stores around lbl_803CC1AC.

## fn_800B0134
next: loop/reload shape; OSRestoreInterrupts argument taken from the disable return.

## fn_800AD9F4
next: gate order and msg 3 placement.

## fn_800B0008
next: wrap-branch register shape vs asm.

## fn_800ADC40
next: thread stack and parameter arguments; sdata2 order.

## fn_800AFC10
next: reset-store ordering vs asm.

## fn_800B05E4
next: data_803C6780 read and alloc argument order.

## fn_800B0230
next: error gate and ARQ argument order.

## fn_800B03F4
next: error gate polarity and ARQ argument order.

## fn_800AD500
next: pointer chain offsets and GXInitTexObj arguments.

## fn_800ADD70
next: the draft passes GXSetChanMatColor the value; the target passes its address.

## MovStreamThread
next: strncmp argument order and the empty-loop delay.

## fn_800AF9B4
next: the log says MWCC auto-inlines fn_800B0008 and fn_800B0134 because they are defined earlier in the TU. Reverse address order is the proposed fix; the log does not say it was tried.

## fn_800AE8B8
next: case 2 clear ordering.

## fn_800AFD4C
next: inlining of fn_800B0230 and fn_800B03F4 (same issue as fn_800AF9B4).

## fn_800AE5B8
next: fold movieMixInto into this function; the target has no separate symbol for it.

## fn_800AF5FC
next: slot rotation order.

## fn_800AD070
next: slot-state gating order vs asm.

## fn_800AF1A8
next: goto-based phases (exit threading).

## MovDecodeThread
next: thread restructuring.

## Open questions
- Data sections (.data, .sbss, .sdata, .sdata2, .rodata) score 0%. The unit's globals are only extern-declared; the data pass is not done.
- lbl_803C7A00: symbols.txt size is 0x10, but code reads to +0x20. MovieRingB is sized by use.
- MovieDecoder state byte at 0x1BA takes the values 0, 1, 2, 4, 8, 9, 0x10. The repo has no enum for them; left as literals.
- OSSendMessage/OSReceiveMessage ids 0 to 4 are literals in MovDecodeThread, MovStreamThread and fn_800AE8B8. No enum.
- The clock is `OSTicksToMicroseconds(OSGetTime() - unk198) / unk24`. When the audio drives it (unk1B9 bit 0), MovDecodeThread and fn_800AD070 add the audio played (`unk1A8 * 1000000 / (unk40 * 4)`); fn_800AF5FC uses the audio played alone. The 64-bit calls match in all four functions, so unk24 reads as microseconds per frame, unk40 as the sample rate and unk180 as the current frame. Fields not renamed yet.
- fn_800ADD70: the target passes a GXColor by address; the draft passes it by value.
- MovDecodeThread returns void* and the target returns 0 at exit. Confirm the OSCreateThread cast.
- YUV2RGB and YUV2RGB_: packing format and 4x4 tiling are unverified. Both score about 20%.
