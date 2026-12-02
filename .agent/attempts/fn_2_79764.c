/* Apply in menus/gap_71EC4.c and declare fn_2_79764(DrawingSceneStruct*, s32) in its header.
 * Only five nonvolatile register assignments in the chemistry-star loop differ. */
static inline BOOL lineupStarsReady(struct DrawingSceneStruct* scene, s32 side) {
    s32 stars;
    s32 base;
    s32 slot;
    s32 readyStars;
    s32 totalStars;
    readyStars = 0;
    totalStars = readyStars;
    base = side * 5;
    stars = (u8)lbl_8034E9A0.chemistryStars[side];
    for (slot = readyStars; slot < stars; slot++) {
        totalStars++;
        readyStars += !!fn_80042DA8(scene, base + (slot + 0x6E), 30);
    }
    return readyStars == totalStars;
}

void fn_2_79764(struct DrawingSceneStruct* scene, s32 side) {
    s32 ready, total;
    s32 slot;
    if ((u32)__cntlzw(1 - lbl_803C66B0.flags[side]) >> 5) {
        ready = 0;
        total = 0;
        for (slot = 0; slot < 9; slot++) {
            total++;
            ready += !!fn_80042DA8(scene, side * 9 + (slot + 0x34), 20);
        }
        if (lineupStarsReady(scene, side) && ready == total) {
            for (slot = 0; slot < 9; slot++) {
                if ((s8)lbl_803C6724.unk4A[side][slot] == 0) lbl_803C6724.unk4A[side][slot] = 1;
            }
            fn_80062674(side);
            lbl_803C66B0.flags[side] = 2;
        }
    }
}
