## Camera tracking anchors

- The field and runner tracking camera reads game.rel .data+0x3B4C as 54 signed 32-bit bone IDs indexed by character slot. Bowser (9) uses bone 78, Petey (38) uses bone 52 and every other retail character uses bone 9. `fn_3_106270` reads this table for either an assigned fielder or a runner. An absent bone falls back to bone 4. `fn_3_FDB30` also reads the table.
- Replayed the original PowerPC camera routine, original DOL coordinate lookup and actual model rest-pose matrices. Bowser cloned into Blue Toad (29) and Petey into Green Toad (31) both targeted bone 9. Camera focus differed from stock by 0.7046 and 0.7760 world units respectively. Copying the 4-byte row from source to donor restored all three focus coordinates. The replay covered both body detail levels and actor slots 0, 5, 9 and 12. Four stock controls and two clone outputs gave 48 baseline and 16 corrected cases. The SDK matrix multiply used a reference affine transform. This measures rest-pose world coordinates.

### Reproduction values

Read a complete big-endian 32-bit word from .data+0x3B4C+4*slot. The bytes for default bone 9 are `00 00 00 09`. Bowser is `00 00 00 4E` and Petey is `00 00 00 34`. The first byte alone is zero in all 54 entries.

| Source model | Donor slot | Stock bone | Uncorrected bone | Stock XYZ minus clone XYZ | Corrected focus |
| --- | --- | ---: | ---: | --- | --- |
| Bowser | Blue Toad (29) | 78 | 9 | (0, 0.5599, -0.4278) | Exact on x, y, z |
| Petey | Green Toad (31) | 52 | 9 | (0, 0.7333, 0.2539) | Exact on x, y, z |

The replay initialized an actor at (18,1,30), loaded the hierarchy and rest transforms from each verified Cloner output and selected the model’s default camera anchor. All 16 corrected clone scenarios matched stock on both the selected bone and the output position. The remedy in the test changed only the donor’s four-byte table entry.

The compact replay receipt is `.agent/attempts/fn_3_106270.camera-receipt.json`. A typed near-match is in `.agent/attempts/fn_3_106270.patch`. The remaining 67 instruction or register differences concern the fielder stride and floating-point register scheduling. The attempt cap was reached.

- A separate camera-script path in `fn_3_FDB30` handles opcodes 0x51, 0x52, 0x53 and 0x54. It indexes runner slot 0’s raw character ID into the big-endian word tables at .data+0x37AC, +0x3888, +0x3964 and +0x3A40, stores the selected halfword at camera state +0x940 and calls `fn_3_FC938`. The first table selects program 58 for DK and 69 for a Toad. The last three select 120 for Mario, 121 for Wario and 118 for other retail characters. These are camera program choices, separate from the focus-bone table; the visual effect of changing them was not tested.
