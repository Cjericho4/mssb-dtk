/* Standalone split tables are declared individually here. Retail groups these in lbl_3_data_225F0. */
extern f32 lbl_3_data_22678[4], lbl_3_data_22688[3];
void fn_3_116840(void) {
    StadiumObjEntry* actor;
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 id = i + 130;
        MinigameProgressItem* item = &g_Minigame.progressItems[i];
        actor = (StadiumObjEntry*)&g_hugeAnimStruct.entries_2D94[id];
        actor->visible = 0;
        if (item->field_0x2A != 0) {
            actor->visible = 1;
            actor->pos.x = item->pos.x;
            actor->pos.y = -item->pos.y;
            actor->pos.z = item->pos.z;
            fn_8001D0D0(id, lbl_3_data_22678[item->field_0x2B]);
            actor->rot.y = lbl_3_data_22688[i];
            actor->func = fn_3_11897C;
            if (item->field_0x1C == 1) {
                Rep3310AnimCtrl* ctrl = (Rep3310AnimCtrl*)&g_hugeAnimStruct.entries_68[id].unk34;
                s32 bank = lbl_3_common_bss_32724.unk78;
                ctrl->unk4 = bank;
                ctrl->unkE = 0;
                ctrl->unk5C = 0.0f;
                ctrl->unk58 = 1;
                ctrl->unk59 = bank != 0;
                ctrl->unk5A = bank != 0;
                ctrl->unk60 = 1.0f;
                ctrl->unk54 = lbl_3_data_22694[0];
                ctrl->unk5A = 1;
                ctrl->unk5C = lbl_3_data_226AC[0];
                ctrl->unk59 = 1;
                ctrl->unk5B = 3;
                item->field_0x33 = 0;
                item->field_0x28 = 0;
                item->field_0x1C++;
            }
        }
    }
}
