/* Draft field: MenusPanelState.resourceWords is u32[15] at +0. The existing _pad0 spans 0x80 bytes. */
/* 15 mode-specific words. The compiler still uses extra address registers. */
void fn_2_4906C(void) {
    s32 i;
    for (i = 0; i < 15; i++) {
        u32* table = lbl_80366B18.tables[lbl_2_bss_1A824C->panel.mode] + i;
        lbl_2_bss_1A824C->panel.resourceWords[i] = table[1];
    }
}
