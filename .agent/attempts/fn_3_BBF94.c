/* Include game/rep_3F60.h and game/gap_1690C0.h. fn_3_BC888 provides the same foot-effect loop. */
void fn_8003A550(s32 idx, VecXYZ* pos, Vec* dir, s32 flag);
extern f32 lbl_3_bss_9964;
extern f32 lbl_3_data_12CB4;

static inline void updateActorFootEffects(s32 i, AnimationStruct* anim) {
    Mtx m;
    VecXYZ pos;
    Vec dir;
    s32 bits;
    if (anim->unk_25D == 0) {
        anim->unk279 = 0;
        return;
    }
    PSMTXRotRad(m, 'Y', anim->unk40.y);
    dir.x = lbl_3_bss_9964;
    dir.y = 0.0f;
    dir.z = lbl_3_data_12CB4;
    PSMTXMultVec(m, &dir, &dir);
    bits = anim->unk276 & 0x14;
    if (bits == 0x10 && (anim->unk275 & 0x7F) == 6) {
        getAnimRelatedCoordinates(i, 0x22, &pos);
        pos.y = 0.0f;
        fn_8003A550(i, &pos, &dir, !anim->unk25A);
    }
    anim->unk279 = (bits == 4);
    bits = anim->unk276 & 0xA;
    if (bits == 8 && (anim->unk275 & 0x7F) == 6) {
        getAnimRelatedCoordinates(i, 0x1E, &pos);
        pos.y = 0.0f;
        fn_8003A550(i, &pos, &dir, anim->unk25A);
    }
    anim->unk279 |= (bits == 2) << 1;
}

void fn_3_15FB84(s32 a, ...);
s32 fn_8004ABE8(BOOL clear);
s32 fn_8004ABE0(void);

void fn_3_BBF94(void) {
    s32 i;
    switch (g_GameLogic.gameStatus) {
    case 0: case 3: case 4:
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 18: case 24:
    case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41:
        lbl_3_common_bss_35154.unk_479 = 1;
        break;
    }
    if (g_GameLogic.gameStatus < 27) {
        fn_3_BC2DC();
    }
    if (g_GameLogic.gameStatus == 1 || (u8)(g_GameLogic.gameStatus-2) <= 1 ||
        (u8)(g_GameLogic.gameStatus-19) <= 1 || g_GameLogic.gameStatus == 22 || g_GameLogic.gameStatus == 23) {
        for (i = 0; i < 13; i++) {
            AnimationStruct* anim = g_hugeAnimStruct.AnimationStructPtrs[i];
            if (anim != NULL) {
                updateActorFootEffects(i, anim);
            }
        }
    }
    if (lbl_3_common_bss_35154.unk_470 != 0) {
        fn_3_15FB84(lbl_3_common_bss_35154.unk_472, lbl_3_common_bss_35154.unk_473[0],
                    lbl_3_common_bss_35154.unk_473[1], lbl_3_common_bss_35154.unk_473[2],
                    lbl_3_common_bss_35154.unk_473[3]);
    }
    fn_3_169150();
    fn_8006C43C((s32)fn_3_168CD8);
    fn_8006C3F0((s32)fn_3_16892C);
    if (fn_8004ABE8(TRUE)) {
        fn_3_CB3AC();
        if (fn_8004ABE0()) {
            playSoundEffect(0x1B6);
        }
    }
}

