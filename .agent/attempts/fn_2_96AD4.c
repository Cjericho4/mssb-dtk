static inline void resetMenuPaneFrame(u32 index, DrawingSceneStruct* scene) {
    lbl_80371C30[(u32)scene->unkIndex + index].obj->field_0x5C = 0;
}

void fn_2_96AD4(void) {
    DrawingSceneStruct* scene;
    s32 i;
    fn_80034E20(scene = lbl_803CC1B8, &lbl_2_data_30D04);
    for (i = 0; i < 3; i++) {
        fn_800363D8(scene, i + 15, 1, 0, i);
        fn_800363D8(scene, i + 15, 2, 0, i);
        fn_800363D8(scene, i + 21, 1, 1, i);
        fn_800363D8(scene, i + 21, 2, 1, i);
        switch (i) {
        case 0:
            fn_800363D8(scene, 24, 1, 2, 0);
            fn_800363D8(scene, 25, 1, 2, 1);
            break;
        case 1:
            fn_800363D8(scene, 26, 1, 2, 3);
            fn_800363D8(scene, 27, 1, 2, 2);
            fn_800363D8(scene, 28, 1, 2, 4);
            break;
        case 2:
            fn_800363D8(scene, 29, 1, 2, 0);
            fn_800363D8(scene, 30, 1, 2, 1);
            break;
        }
    }
    fn_800363D8(scene, 4, 1, 3, 0);
    fn_800363D8(scene, 3, 1, 4, 0);
    if (lbl_2_bss_1033C.enabled == 0) {
        resetMenuPaneFrame((u32)i + 16, scene);
        (&lbl_80371C30[16])[scene->unkIndex].obj->field_0x68 = 0;
        (&lbl_80371C30[19])[scene->unkIndex].obj->unk64 = 27;
        (&lbl_80371C30[22])[scene->unkIndex].obj->unk64 = 17;
    }
    lbl_803CC1B8->unk_00 = fn_2_96698;
}
