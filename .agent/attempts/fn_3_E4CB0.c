/* 19 register differences. ControlExt and the bounds from two translated copies match retail. */
static inline void includeCastleBounds(StadiumObjectElem* object) {
    ControlExt control;
    Mtx matrix;
    Vec position;
    control = *(ControlExt*)&object->control;
    CTRLGetTranslation(&control.control, &position.x, &position.y, &position.z);
    CTRLSetTranslation(&control.control, position.x - 4.0, position.y, position.z - 4.0);
    CTRLBuildMatrix(&control.control, matrix);
    fn_3_B8464(matrix, object->unk_78);
    CTRLSetTranslation(&control.control, 4.0 + position.x, position.y - 10.0, 4.0 + position.z);
    CTRLBuildMatrix(&control.control, matrix);
    fn_3_B8464(matrix, object->unk_78);
}

void fn_3_E4CB0(s32* groupIndex, s32* objectIndex) {

    UnknownStruct_350E4* groups = lbl_3_common_bss_350E4;
    s32 group, definition;
    for (group = 0; group < 10; group++) {
        s32 index = *groupIndex;
        u32 next = groups->unk40[index] = groups->unk40[index - 1] + groups->unk3C[index - 1];
        fn_3_B8574();
        for (definition = 0; definition < 10; definition++) {
            CastleObjDef* def = &lbl_3_data_18ED0.defs[definition];
            if (group == def->group && def->kind != 2 && ((((u8*)lbl_3_common_bss_350E4->src)[*objectIndex * sizeof(StadiumObjectElem) + 0x90] >> 6) & 1)) {
                StadiumObjectElem* object;
                groups->unk44[next] = *objectIndex;
                next++;
                groups->unk3C[*groupIndex]++;
                object = getStadiumObj(*objectIndex);
                includeCastleBounds(object);
                (*objectIndex)++;
            }
        }
        if (groups->unk3C[*groupIndex] != 0) {
            fn_3_B8414(&groups->unk48[*groupIndex * 2].x, &groups->unk48[*groupIndex * 2 + 1].x);
            (*groupIndex)++;
        }
    }
}

