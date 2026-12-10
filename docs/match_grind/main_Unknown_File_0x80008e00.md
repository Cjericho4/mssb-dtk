# main/Unknown/File_0x80008e00  (.text 100.00%, 10/10 functions matched)
Status: complete

## Open questions
- `.sbss` scores 97.6% and `.sbss2` scores 50%. dtk sized `lbl_803CBBC2` (u8 plus pad) and `lbl_803CD300` (u32 plus pad) by the gap.
- main passes fn_80008E08 as `void (*)(void)`, but fn_80008E08 returns int, so a cast is needed.
- The fn_80009018 prototype elsewhere is `void(void*)`, but the function returns the previous pointer.
