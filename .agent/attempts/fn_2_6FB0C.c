/* Candidate: shared animation configuration pointer reduces the diff to 41 lines. */
void fn_2_6FB0C(Rep0B08Obj* obj) {
    Rep0B08AnimationConfig* configs = lbl_2_data_3C84;
    s32 index = obj->index;
    s32 leader = lbl_2_bss_1A8248->rep0B08Objects[0].index;
    setMenuObjectActive(index, 1);
    {
        Rep0B08Obj* active = &lbl_2_bss_1A8248->rep0B08Objects[obj->index];
        if (lbl_2_bss_1A824C->animations[active->index] != 1) {
            fn_2_8CD58(active->index, configs[1].animation, configs[1].flag, 1, configs[1].time, 0, 0);
            lbl_2_bss_1A824C->animations[active->index] = 1;
        }
    }
    obj->unk34 = obj->angle;
    if (index >= 2 && index <= 6) {
        s32 action = lbl_2_bss_1A8248->rep0B08Objects[0].unkCD;
        s32 partner = lbl_2_bss_1A8248->rep0B08Objects[0].unkCC;
        if (action == 1 && partner == index) {
            {
                Rep0B08Obj* active = &lbl_2_bss_1A8248->rep0B08Objects[index];
                if (lbl_2_bss_1A824C->animations[active->index] != 1) {
                    fn_2_8CD58(active->index, configs[1].animation, configs[1].flag, 1, configs[1].time, 0, 0);
                    lbl_2_bss_1A824C->animations[active->index] = 1;
                }
            }
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->state = 2;
            return;
        }
    }
    if ((u8)menuObjectsTouch(index, leader)) {
        if (index == 1) {
            {
                Rep0B08Obj* active = &lbl_2_bss_1A8248->rep0B08Objects[index];
                if (lbl_2_bss_1A824C->animations[active->index] != 1) {
                    fn_2_8CD58(active->index, configs[1].animation, configs[1].flag, 1, configs[1].time, 0, 0);
                    lbl_2_bss_1A824C->animations[active->index] = 1;
                }
            }
            obj->unkC4 = 2;
            obj->unkCB = 0;
            obj->state = 2;
            return;
        } else if (index >= 2 && index <= 6) {
            obj->unkCB = 0;
        }
    } else {
        obj->unkCB = -1;
    }
    obj->state = 1;
}
