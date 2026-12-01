/* Needs GX/GXTransform.h, GX/GXFifo.h, GX/GXGeometry.h and C3/control.h.
 * Update rep_1E08.h to declare the Rep1E08Quad pointer argument. Two fmuls operand swaps remain in CTRLSetTranslation. */
struct Rep1E08Quad {
    u8 _pad0[4];
    f32 x, y, depth;
    u8 _pad10[0xC];
    Vec rotation;
    u8 _pad28[0x10];
    f32 width, height;
    u32 frontColor, backColor;
};

void fn_3_BA538(struct Rep1E08Quad* quad) {
    struct { Control ctrl; u8 _pad[8]; } control;
    f32 half = 0.5f;
    f32 halfWidth = quad->width * half;
    f32 halfHeight = quad->height * half;
    Vec corners[4];
    Mtx transform;
    Mtx44 projection;
    s32 i;
    corners[0].x = -halfWidth;
    corners[0].y = -halfHeight;
    corners[1].x = halfWidth;
    corners[1].y = -halfHeight;
    corners[2].x = halfWidth;
    corners[2].y = halfHeight;
    corners[3].x = -halfWidth;
    corners[3].y = halfHeight;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
    control.ctrl.type = 0;
    CTRLSetRotation(&control.ctrl, quad->rotation.x, quad->rotation.y, quad->rotation.z);
    {
        f32 half = 0.5f;
        CTRLSetTranslation(&control.ctrl, 0.5f * quad->x * half * quad->depth, 0.35f * quad->y * half * quad->depth, -1.5f);
    }
    CTRLBuildMatrix(&control.ctrl, transform);
    GXLoadPosMtxImm(transform, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    C_MTXOrtho(projection, -0.175f * quad->depth, 0.175f * quad->depth, 0.25f * quad->depth, -0.25f * quad->depth,
               1.0f, 512.0f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    GXSetCullMode(GX_CULL_BACK);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(corners[i].x, corners[i].y, corners[i].z);
        GXColor1u32(quad->frontColor);
    }
    GXSetCullMode(GX_CULL_FRONT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(corners[i].x, corners[i].y, corners[i].z);
        GXColor1u32(quad->backColor);
    }
}
