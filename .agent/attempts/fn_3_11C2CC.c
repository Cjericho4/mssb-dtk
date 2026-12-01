/* Nine scheduling differences in the last animation loop. */
static inline void startMinigameAnimation(s32 index, s16 animation, s32 bank) {
    Rep3310AnimCtrl* ctrl = (Rep3310AnimCtrl*)&g_hugeAnimStruct.entries_68[index].unk34;
    ctrl->unk4 = bank;
    ctrl->unkE = animation;
    ctrl->unk5C = 0.0f;
    ctrl->unk58 = 1;
    ctrl->unk59 = bank != 0;
    ctrl->unk5A = bank != 0;
    ctrl->unk60 = 0.0f;
    ctrl->unk54 = 1.0f;
    ctrl->unk5A = 1;
    ctrl->unk5C = 0.0f;
    ctrl->unk59 = 1;
    ctrl->unk5B = 2;
}

// .text:0x0011C2CC size:0x32C mapped:0x8075B360
void fn_3_11C2CC(void) {
    s32 i;
    allocateMinigameActors(32);
    initMinigameActors(8, 0, 15, 0, 0);
    initMinigameActors(9, 15, 1, 0, 0);
    initMinigameActors(10, 16, 15, 0, 0);
    initMinigameActors(16, 31, 1, 0, 0);
    for (i = 0; i < 15; i++) {
        startMinigameAnimation(16 + i, 0, lbl_3_common_bss_32724.unk74);
    }
}
