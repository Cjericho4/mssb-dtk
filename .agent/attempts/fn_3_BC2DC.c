/* Character foot-height threshold and controller flag update. Remaining 34 register differences occur only within the two fielding-controller loops. */
static inline void flagChargingFielder(s32 slot, FieldingLogicEntry* controller) {
    AnimationStruct* actor = g_hugeAnimStruct.AnimationStructPtrs[slot];
    if (actor != NULL && controller->unk1A != 0 && slot == controller->unk_0x14) {
        actor->unk276 |= 1;
    }
}

void fn_3_BC2DC(void) {
    AnimationStruct* actor;
    VecXYZ foot;
    s32 i;
    for (i = 0; i < 13; i++) {
        actor = g_hugeAnimStruct.AnimationStructPtrs[i];
        if (actor != NULL) {
            actor->unk276 >>= 1;
            actor->unk276 <<= 3;
            getAnimRelatedCoordinates(i, 0x1E, &foot);
            actor->unk276 |= ((actor->unk34.y - foot.y) < (f32)lbl_3_data_17000[(s8)actor->unk252] / 100000.0f) << 1;
            getAnimRelatedCoordinates(i, 0x22, &foot);
            actor->unk276 |= ((actor->unk34.y - foot.y) < (f32)lbl_3_data_17000[(s8)actor->unk252] / 100000.0f) << 2;
        }
    }
    if (g_d_GameSettings.minigamesEnabled != 0) {
        for (i = 0; i < 4; i++) {
            flagChargingFielder(i, &g_FieldingLogic.entries[i]);
        }
    } else {
        for (i = 0; i < 9; i++) {
            flagChargingFielder(i, &g_FieldingLogic.entries[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        actor = g_hugeAnimStruct.AnimationStructPtrs[9 + i];
        if (actor != NULL && g_Runners[i].mashPercent >= 0.75f) {
            actor->unk276 |= 1;
        }
    }
}
