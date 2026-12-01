/* Thirty-three scheduling or register differences. Insert in src/menus/gap_1254.c. */
void fn_2_C7DC(u8 slot, u8 side) {
    s32 character;
    s32 i;
    s32 checkSide;

retry:
    if (slot == 0) {
        inMemRoster[side][slot].stats.CharID = lbl_8034E9A0.players[side];
        lbl_80354720[side][slot].unk0 = lbl_80353B98[side][slot].unk0 =
            lbl_80353B98[side][slot].unk1 = lbl_80354720[side][slot].unk1 = slot;
        lbl_80354720[side][slot].unk2 = slot;
        lbl_80353B98[side][slot].unk2 = slot;
    } else {
        do {
            character = fn_2_14F8(0, NUM_CHOOSABLE_CHARACTERS - 1);
        } while (lbl_8034E9A0.charTaken[lbl_800FDE84[character]] != 0);
        for (i = 0; i < slot; i++) {
            for (checkSide = 0; checkSide < 2; checkSide++) {
                if (inMemRoster[checkSide][i].stats.CharID == character) goto retry;
            }
        }
        inMemRoster[side][slot].stats.CharID = character;
        lbl_80354720[side][slot].unk0 = lbl_80354720[side][slot].unk1 = slot;
        lbl_80353B98[side][slot].unk0 = lbl_80353B98[side][slot].unk1 = slot;
        lbl_80354720[side][slot].unk2 = slot;
        lbl_80353B98[side][slot].unk2 = slot;
        markSlotTaken(slot, side);
    }
}
