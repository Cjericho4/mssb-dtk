/* Uses the shared candidate in fn_2_698EC.c (four floating-point register differences). */

void fn_2_6B4FC(Rep0B08Obj* obj) {
    s32 index = obj->index;
    updateMenuObjectBounce(index, 1.5f);
    if (obj->unkD0 == 0) {
        Rep0B08Obj* active = &lbl_2_bss_1A8248->rep0B08Objects[index];
        active->variant = 0;
        active->state = 0;
    }
}
