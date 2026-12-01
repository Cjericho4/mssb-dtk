/* 28 register differences in the weighted ball position. */
static inline VecXYZ* cameraTrackingDelta(Camera* camera) {
    return (VecXYZ*)camera->_pad2884;
}

void fn_3_16D6C(void) {
    f32 x, y, z;
    f32 previousX, previousY, previousZ;

    if (g_Minigame.bOD_hitFinishedInd != 0) {
        cameraTrackingDelta(g_pCamera)->x = 0.95f * cameraTrackingDelta(g_pCamera)->x;
        cameraTrackingDelta(g_pCamera)->y = 0.95f * cameraTrackingDelta(g_pCamera)->y;
        cameraTrackingDelta(g_pCamera)->z = 0.95f * cameraTrackingDelta(g_pCamera)->z;
        g_pCamera->unk284C += cameraTrackingDelta(g_pCamera)->x;
        g_pCamera->unk2850 += cameraTrackingDelta(g_pCamera)->y;
        g_pCamera->unk2854 += cameraTrackingDelta(g_pCamera)->z;
    } else {
        cameraTrackingDelta(g_pCamera)->x = g_pCamera->unk284C;
        cameraTrackingDelta(g_pCamera)->y = g_pCamera->unk2850;
        cameraTrackingDelta(g_pCamera)->z = g_pCamera->unk2854;
        x = g_Ball.AtBat_Contact_BallPos.x;
        y = g_Ball.AtBat_Contact_BallPos.y;
        z = g_Ball.AtBat_Contact_BallPos.z;
        y *= 0.75f;
        if (y < 0.0f) {
            y = 0.0f;
        }
        previousX = 9.0f * g_pCamera->unk284C;
        previousY = 9.0f * g_pCamera->unk2850;
        previousZ = 9.0f * g_pCamera->unk2854;
        x += previousX;
        y += previousY;
        z += previousZ;
        x = 0.1f * x;
        y = 0.1f * y;
        z = 0.1f * z;
        g_pCamera->unk284C = x;
        g_pCamera->unk2850 = y;
        g_pCamera->unk2854 = z;
        cameraTrackingDelta(g_pCamera)->x = g_pCamera->unk284C - cameraTrackingDelta(g_pCamera)->x;
        cameraTrackingDelta(g_pCamera)->y = g_pCamera->unk2850 - cameraTrackingDelta(g_pCamera)->y;
        cameraTrackingDelta(g_pCamera)->z = g_pCamera->unk2854 - cameraTrackingDelta(g_pCamera)->z;
    }
}
