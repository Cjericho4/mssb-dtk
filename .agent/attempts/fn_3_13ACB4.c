// .text:0x0013ACB4 size:0x10C mapped:0x80779D48
void fn_3_13ACB4(WallBallMovingWall* wall) {
    f32 nx = -wall->target.z, nz = wall->target.x;
    f32 dx = wall->position.x - g_Minigame._6F4, dz = wall->position.z - g_Minigame._6FC;
    f32 reflectDistance, startX, startZ, endX, endZ;
    if (dx * nx + dz * nz > 0.0f) {
        nx *= -1.0f;
        nz *= -1.0f;
    }
    endX = g_Minigame._70C;
    endZ = g_Minigame._714;
    reflectDistance = (dz * nz + (dx * nx + lbl_3_rodata_35D0)) * 2.0f;
    dx = dx - reflectDistance * nx;
    dz = dz - reflectDistance * nz;
    nx *= -1.0f;
    nz *= -1.0f;
    startX = wall->position.x + dx;
    g_Minigame._6F4 = startX;
    startZ = wall->position.z + dz;
    g_Minigame._6FC = startZ;
    dx = wall->position.x - endX;
    dz = wall->position.z - endZ;
    reflectDistance = (dz * nz + (dx * nx + lbl_3_rodata_35D0)) * 2.0f;
    endX = wall->position.x + (dx - reflectDistance * nx);
    endZ = wall->position.z + (dz - reflectDistance * nz);
    g_Minigame._70C = endX;
    g_Minigame._714 = endZ;
    g_Minigame._700 = 0.5f * (endX + startX);
    g_Minigame._708 = 0.5f * (endZ + startZ);
}
