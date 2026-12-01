/* Draft fields: lbl_80353A90 has u16 scores at 0x08 and 0x2E. MenusSceneState.playedMask is u8 at 0x4427; unk44EF is u8 at 0x44EF. starMissionRelated2 returns void and takes no arguments. */
/* 15 differences. Retail preserves the two clamped, unused score reads. */
void fn_2_4AB1C(void) {
    s32 first, second;
    fn_2_4B2D0();
    first = lbl_80353A90.first;
    second = lbl_80353A90.second;
    first = first < 0 ? 0 : first;
    first = first > 99 ? 99 : first;
    second = second > 99 ? 99 : second;
    if (lbl_2_bss_1A824C->unk197843 == 0) {
        lbl_2_bss_1A824C->resultComponents[0] = 0;
        lbl_2_bss_1A824C->resultComponents[2] = 0;
        lbl_2_bss_1A824C->resultComponents[4] = 0;
        lbl_2_bss_1A824C->unk197798 = lbl_2_bss_1A824C->resultComponents[0] + lbl_2_bss_1A824C->resultComponents[2] +
            lbl_2_bss_1A824C->resultComponents[4];
    } else if (lbl_2_bss_1A824C->unk197843 == 1) {
        lbl_2_bss_1A824C->resultComponents[1] = 0;
        lbl_2_bss_1A824C->resultComponents[3] = 0;
        lbl_2_bss_1A824C->unk197798 = lbl_2_bss_1A824C->resultComponents[1] + lbl_2_bss_1A824C->resultComponents[3];
    } else if (lbl_2_bss_1A824C->unk197843 == 2) {
        lbl_2_bss_1A824C->unk197796 = 0;
        lbl_2_bss_1A824C->unk197798 = 0;
    }
    if (!(lbl_2_bss_1A8248->unk441C == 5 && (s32)lbl_2_bss_1A8248->unk44EF == 1)) {
        if (!(lbl_2_bss_1A8248->playedMask & (1 << lbl_2_bss_1A8248->unk441E))) {
            lbl_2_bss_1A8248->playedMask |= 1 << lbl_2_bss_1A8248->unk441E;
        }
    }
    if (lbl_2_bss_1A824C->unk197843 == 0) {
        if (lbl_2_bss_1A8248->unk441C == 5 && (s32)lbl_2_bss_1A8248->unk44EF == 1) {
            lbl_2_bss_1A8248->unk4422++;
        } else if (!(lbl_2_bss_1A8248->unk4426 & (1 << lbl_2_bss_1A8248->unk441E))) {
            lbl_2_bss_1A8248->unk4422++;
            lbl_2_bss_1A8248->unk4426 |= 1 << lbl_2_bss_1A8248->unk441E;
        }
    }
    starMissionRelated2();
}
