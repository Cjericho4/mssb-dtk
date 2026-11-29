    GXBegin(0x80, 0, 4);
    for (i = 0; i < 4; i++) {
        writePosition(particle->pos.x + lbl_80180010[i].x, particle->pos.y + lbl_80180010[i].y,
                      particle->pos.z + lbl_80180010[i].z);
        GAP80032038_WGPIPE.u32 = particle->color;
        writeTexCoord(lbl_800F7860[particle->uvBase + i].s, lbl_800F7860[particle->uvBase + i].t);
    }
