/* Highlight the roster cursor for one of the nine positions. Best difference: six destination-register operands. */
void fn_2_7EF68(DrawingSceneStruct* scene, s32 side) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (i == lbl_2_bss_F468.cursor[side]) {
            s32 slot = scene->unkIndex + i;
            slot += side * 9;
            slot += 0x22;
            lbl_80371C30[slot].obj->flags |= 2;
        }
    }
}
