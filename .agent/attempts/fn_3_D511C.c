/* fn_3_D511C (sta_c2.c) NONMATCHING best attempt (57 lines, instructions).
 * What it is: memset + staC2InitChainParams(..., 8) on lbl_3_bss_A8A8, then two inlined copies of fn_3_D501C on
 * lbl_3_bss_A8D0[12] and [4] (wrap fn_3_D501C..fn_3_D511C in #pragma auto_inline on/reset to get the copies).
 * The two inlined loops match. The remaining diff is the bss addressing: the target keeps &lbl_3_bss_A018 in r31
 * and derives everything from it (addi r3,r31,0x890 for memset, a second addi r9,r31,0x890 for the inline's p,
 * addic. r0,r31,0xbb8 for the NULL tests). With the StaC2Bss_A018 overlay and a local `bss` pointer MWCC
 * constant-propagates the address: it CSEs &bss->unk_0x890 into a saved register across memset and re-materialises
 * lis/addi lbl_3_bss_A018 for the later uses. Direct lbl_3_bss_A018.field access is worse (86 lines).
 * Real statics + #pragma pool_data on do pool the bss (base ...bss.0) when a function touches >= 3 statics, but
 * that pragma also pools the float constants (target loads each float through its own symbol) and MWCC lays the
 * statics out in its own order, so the unit would need its whole .bss defined. Needs an integrator decision.
 */
void fn_3_D511C(void) {
    StaC2Bss_A018* bss = &lbl_3_bss_A018;

    memset(&bss->unk_0x890, 0, sizeof(StaC2ChainParams));
    staC2InitChainParams(&bss->unk_0x890, 1.755f, 0.5f, 300.0f, 20.0f, 1.5f, 0.001f, 8);
    fn_3_D501C(&bss->unk_0x8B8[12]);
    fn_3_D501C(&bss->unk_0x8B8[4]);
}
