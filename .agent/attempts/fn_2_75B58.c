/* Return whether every displayed chemistry star has reached frame 30. Best difference: nine scheduled/register operands. */
static inline s32 chemistryStarAtLastFrame(DrawingSceneStruct* scene, s32 side, s32 star) {
    s32 pane = star;
    pane += side * 5;
    pane += 0x6E;
    return !!fn_80042DA8(scene, pane, 30);
}

u8 fn_2_75B58(DrawingSceneStruct* scene, s32 side) {
    s32 i, ready, total;
    u8 stars;
    ready = total = 0;
    stars = lbl_8034E9A0.chemistryStars[side];
    for (i = 0; i < stars; i++) {
        total++;
        ready += chemistryStarAtLastFrame(scene, side, i);
    }
    return ready == total;
}
