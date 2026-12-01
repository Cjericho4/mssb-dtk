/* Four register differences after PSVECScale. Both constants are const f32 externs. */
static inline void setCastleInitialRotation(CastleRotObj* obj, f32 zero) {
    RotTableEntry* entries = lbl_3_data_18ED0.entries;
    CTRLSetRotation(&obj->control, zero, entries[obj->rotIdx].rotValues[0], zero);
    obj->curRotation = entries[obj->rotIdx].rotValues[0];
}

void fn_3_E4658(CastleRotObj* obj) {
    const f32* height;
    f32 zero;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, lbl_3_data_18ED0.defs[obj->rotIdx].pos.x, lbl_3_rodata_2B20 + lbl_3_data_18ED0.defs[obj->rotIdx].pos.y, lbl_3_data_18ED0.defs[obj->rotIdx].pos.z);
    PSVECScale((Vec*)&lbl_3_data_18ED0.defs[obj->rotIdx].pos, 1.0f, (Vec*)&obj->pos);
    height = &lbl_3_rodata_2B20;
    zero = lbl_3_rodata_2A5C;
    obj->pos.y -= *height;
    setCastleInitialRotation(obj, zero);
    CTRLSetScale(&obj->control, 0.2f, 0.2f, 0.2f);
    obj->scale = 0.2f;
}

