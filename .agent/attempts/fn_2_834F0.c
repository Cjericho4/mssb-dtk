/* Start the Challenge option scene. Best difference: the loop compares its signed option counter and the unsigned limit in the reverse order with an equivalent branch. */
void fn_2_834F0(void) {
    extern MenusSceneScript lbl_2_data_2E02C;
    DrawingSceneStruct* scene;
    s32 option;
    fn_80034E20(scene = lbl_803CC1B8, &lbl_2_data_2E02C);
    option = 0;
    do {
        if (lbl_2_bss_F468._pad57[0] < option) {
            fn_800363D8(scene, option + 3, 1, 0x6B, 4);
        } else {
            fn_800363D8(scene, option + 3, 1, 0x6B, option);
        }
        option++;
    } while (option < 4);
    menuPane(scene, 12)->field_0x5C = 0;
    if (lbl_80361B20.challengeCaptainPage != 0) {
        menuPane(scene, 1)->unk64 = 34;
        menuPane(scene, 11)->field_0x5C = 0x40000;
    } else {
        menuPane(scene, 1)->unk64 = 33;
        menuPane(scene, 11)->field_0x5C = 0;
    }
    if (lbl_80361B20.options[0] != 0) {
        menuPane(scene, 9)->flags |= 2;
        menuPane(scene, 9)->field_0x68 = 1;
        fn_800363D8(scene, 9, 1, 0x27, 0);
    }
    lbl_803CC1B8->unk_00 = fn_2_82EC0;
}
