/* Complete the focus animation when moving between roster positions. Best difference: fourteen scheduled/register operands in the two pane checks. */
void fn_2_7D85C(DrawingSceneStruct* scene, s32 side) {
    s32 ready, total, currentSlot, current, previous, previousSlot, i;
    if (lbl_803C66B0.flags[side] != 1) return;
    current = lbl_2_bss_F468.cursor[side];
    previous = lbl_2_bss_F468.prevCursor[side];
    ready = 0;
    total = 0;
    /* Normal roster cursors refer to entries in the side's order table. */
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.order[side][i] == current) currentSlot = i;
        if (lbl_803C6724.order[side][i] == previous) previousSlot = i;
    }
    if (previous != 9 && previous != 10 && previous < 9 &&
        lbl_803C6724.teams[side][previousSlot] != -1 &&
        lbl_803C6724.teams[side][previousSlot] != MENUS_ROSTER_SLOT_EMPTY &&
        previous != lbl_2_bss_F468.unk61[side] && previous != current) {
        total++;
        ready += !!fn_80042DA8(scene, previous + side * 9 + 0x34, 20);
    }
    if (current != 9 && current != 10 && current < 9 &&
        lbl_803C6724.teams[side][currentSlot] != -1 &&
        lbl_803C6724.teams[side][currentSlot] != MENUS_ROSTER_SLOT_EMPTY &&
        current != lbl_2_bss_F468.unk61[side]) {
        total++;
        ready += !!fn_80042DA8(scene, current + side * 9 + 0x34, 10);
    }
    if (ready == total) {
        lbl_2_bss_F468.prevCursor[side] = lbl_2_bss_F468.cursor[side];
        fn_80062674(side);
        lbl_803C66B0.flags[side] = 2;
        if (lbl_2_bss_F468._pad63[side]) {
            lbl_2_bss_F468._pad63[side] = 0;
            fn_800625A4(side, 0x1A);
        }
    }
}
