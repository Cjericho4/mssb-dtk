/* Uses the shared candidate in fn_2_698EC.c (four floating-point register differences). */

void fn_2_6B120(Rep0B08Obj* obj) {
    s32 index = obj->index;
    fn_2_69E1C(index);
    updateMenuObjectBounce(index, 0.0f);
    if (obj->unk50 <= 0.0f) {
        obj->unkBA = 4;
        obj->state = 2;
    }
}
