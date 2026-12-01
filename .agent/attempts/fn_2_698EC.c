static inline void updateMenuObjectBounce(s32 index, f32 cutoff) {
    Rep0B08Obj* obj = &lbl_2_bss_1A8248->rep0B08Objects[index];
    if (obj->unkD0 != 0) {
        f32 y = 1.6f * -(f32)sin(obj->bouncePhase);
        obj->bouncePhase += 0.07f;
        if (obj->position.y > cutoff) {
            obj->bouncePhase = 0.0f;
            obj->unkD0 = 0;
            y = 0.0f;
            if (obj->variant == 0x13) setMenuObjectActive(obj->index, 0);
        }
        obj->position.y = y;
    } else {
        obj->position.y = 0.0f;
    }
}

void fn_2_698EC(s32 index, f32 cutoff) {
    updateMenuObjectBounce(index, cutoff);
}
