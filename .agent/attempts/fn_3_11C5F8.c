/* Four scheduling differences in the last animation loop. Uses the companion helper in fn_3_11C2CC.c. */
void fn_3_11C5F8(void) {
    u16 i;
    allocateMinigameActors(273);
    initMinigameActors(0, 0, 130, 0, 0);
    initMinigameActors(21, 130, 100, 0, 0);
    initMinigameActors(1, 230, 7, 0, 0);
    initMinigameActors(2, 237, 7, 0, 0);
    initMinigameActors(3, 244, 7, 0, 0);
    initMinigameActors(5, 251, 1, 0, 0);
    initMinigameActors(6, 252, 7, 0, 0);
    initMinigameActors(7, 259, 7, 0, 0);
    initMinigameActors(4, 266, 7, 0, 0);
    for (i = 0; i < 7; i++) {
        startMinigameAnimation(252 + i, 0, lbl_3_common_bss_32724.unk70);
        startMinigameAnimation(259 + i, 2, lbl_3_common_bss_32724.unk70);
    }
}
