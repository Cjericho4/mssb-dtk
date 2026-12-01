/* Six lines differ standalone: zero-speed selection reuses f5 instead of moving it into f1. */
extern f32 lbl_3_rodata_1960, lbl_3_rodata_1968, lbl_3_rodata_1970;

static inline s32 estimateThrowFrames(f32 x, f32 z) {
    Fielder* fielder = &g_Fielders[g_Ball.fielderWBallIndex];
    f32 dx, dz, speed;
    f32 denominator;
    f32 zSquared, xSquared;
    f32 distance;
    s32 frames;

    speed = (f32)fielder->unk1CD / 200.0f;
    dx = x - fielder->pos[0];
    dz = z - fielder->pos[2];
    xSquared = dx * dx;
    zSquared = dz * dz;
    distance = dolsqrtf2(xSquared + zSquared);
    denominator = (0.0f == speed) ? 1.0f : speed;
    if (distance > 60.0f) {
        frames = (s32)(lbl_3_rodata_1960 * distance / denominator);
    } else if (distance > 30.0f) {
        frames = (s32)(distance / denominator);
    } else {
        frames = (s32)(lbl_3_rodata_1968 * distance / denominator);
    }
    if (distance > 80.0f) {
        frames = (s32)(frames * lbl_3_rodata_1970) + 30;
    } else if (distance > 70.0f) {
        frames = (s32)(frames * lbl_3_rodata_1960) + 30;
    }
    return frames;
}

s32 fn_3_A6ABC(f32 x, f32 z) {
    return estimateThrowFrames(x, z);
}
