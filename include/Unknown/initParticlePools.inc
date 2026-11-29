    s32 i;

    memset(lbl_80180040, 0, sizeof(lbl_80180040));
    for (i = 0; i < GAP80032038_PARTICLES - 1; i++) {
        lbl_80180040[i].next = &lbl_80180040[i + 1];
    }
    lbl_803CBC74 = lbl_80180040;
    lbl_803CBC78 = 0;
    lbl_803CBC84.unk0 = 0;
    lbl_803CBC84.next = NULL;
    memset(lbl_801F8040, 0, sizeof(lbl_801F8040));
    for (i = 0; i < GAP80032038_EMITTERS - 1; i++) {
        lbl_801F8040[i].obj.next = &lbl_801F8040[i + 1].obj;
    }
    lbl_803CBC80 = &lbl_801F8040[0].obj;
    buildParticleCosTable();
    lbl_803CBC7C = 0;
