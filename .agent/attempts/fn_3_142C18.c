/* Seven differing register operands. The loop uses a separate byte strength before calling the inline target initializer. */
void fn_3_142C18(void) {
    MinigameRandomTarget* target = g_Minigame.randomTargets;
    s8 i;
    memset(g_Minigame._1D7C, 0, 0x78);
    i = 0;
    do {
        u8 strength = g_Minigame.players.aIStrength[i];
        setRandomTarget(target, strength);
        ++target;
    } while (++i < 4);
}
