# main/C3/anim/animPipe  (.text 93.49%, 3/8 functions matched)
readability pass pending: GetData, ANIMTick, ANIMBind

| function | status | pct | what is left |
|---|---|---|---|
| Squad | pending | 97.09 | Prologue and frame layout: stwu -0xe0, psq_st saves of f31 and f30, lfd and lfs constant refs. Frame size and saved FPR set differ. |
| DoTranslationAnimation | pending | 89.69 | Constant-pool refs (lbl_803CCFB0, lbl_803CCF90). Temporaries `addi r5, r1, 0x40` and `0x34` are inserted or deleted, around the GetData out-pointer temps v[] against easeOut and easeIn. |
| DoScaleAnimation | pending | 89.1 | Frame and prologue differ (stwu -0xd0, psq_st saves). The quaternion copies (curQuat, nextQuat, resultQuat) likely do not match the target's stack-slot allocation. |
| DoEulerAnimation | pending | 88.34 | Constant refs: `lfd f1, lbl_803CCFB0` and `lfs f31, lbl_803CCF90`. fsubs operand swaps. |
| DoQuatAnimation | pending | 94.15 | The `beq` at the case 4 fallthrough differs (our case 5 falls into case 4). Missing or inserted instructions at 134-137, around the Squad call. |

## Squad

next: Frame size and saved FPR set. Check whether SlerpQuat inlining (Squad calls it 3 times) changes the saved register set.

## DoTranslationAnimation

next: The `&easeOut` and `&easeIn` address-taken locals, and the v[5][3] slice layout. The extra-temp item from the first-look list is not tried yet.

## DoScaleAnimation

next: Frame and locals layout. Try removing the curQuat, nextQuat and resultQuat initialisers in favour of direct sIdentity copies.

## DoEulerAnimation

next: Constant pool first. The 180.0f, -180.0f and 360.0f literals in the wrap branch load from different pool slots. Check the literal order.

## DoQuatAnimation

next: The switch case 5 fallthrough into case 4 (the EaseTime block) is the leading candidate. Try an explicit ordering check.

## Open questions
- `lbl_803CBB51` (.sdata, u8 = 3) is 7 bytes in the target. The size is gap-sized. This looks like a splits.txt or symbols.txt boundary issue, and .sdata is short because of it.
- .sdata2 is mostly the constant pool: lbl_803CCF80 to lbl_803CCFB0 (4-byte floats, and the 8-byte magic doubles at CFA8 and CFB0). The pool order follows first use across the translation unit. This likely needs a splits or symbols fix, not source edits.
- The quaternion statics sIdentityQuat0, sIdentityQuat1 and sIdentityQuat2 are file-local const. Check that they map to the target's .sdata2 or rodata entries once the pool is aligned.
