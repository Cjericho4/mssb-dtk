/* Update one displayed stat bar. Best difference: eleven scheduled/register operands. */
void fn_2_74E14(DrawingSceneStruct* scene, s32 side, s32 rating, u8 stat) {
    s32 slot, texture;
    slot = scene->unkIndex + side;
    slot += 0x97;
    lbl_80371C30[slot].obj->flags |= 2;
    slot = scene->unkIndex + side;
    slot += 0x97;
    lbl_80371C30[slot].obj->field_0x5C = 0;
    slot = scene->unkIndex + side;
    slot += 0x97;
    lbl_80371C30[slot].obj->field_0x68 = 1;
    slot = scene->unkIndex + stat;
    slot += side * 4;
    slot += 0x9B;
    lbl_80371C30[slot].obj->field_0x5C = (rating - 1) << 16;
    texture = fn_80036214(scene, 0xAB, 0, (rating + 1) / 2 - 1);
    slot = scene->unkIndex + stat;
    slot += side * 4;
    slot += 0xA3;
    lbl_80371C30[slot].obj->field_0x5C = (rating - 1) << 16;
    slot = scene->unkIndex + stat;
    slot += side * 4;
    slot += 0xA3;
    lbl_80371C30[slot].obj->field_0x58 = texture;
}
