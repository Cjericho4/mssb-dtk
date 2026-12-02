/* Required header additions are documented in fn_3_61228.headers.diff. */
extern u8 lbl_3_data_7D24[NUM_CHOOSABLE_CHARACTERS][5];

BOOL fn_3_61228(s32 index) {
    s32 slot = index;
    AnimationStruct_31EAC* state = &g_UnkAnimation_31EAC[index];
    UnkThrowing31ACC* throwing = &g_UnkThrowing_31ACC;
    Fielder* fielder = &g_Fielders[index];
    FieldingLogic* fielding = &g_FieldingLogic;
    s32 clip = 0x1D;
    BOOL turn = FALSE;
    AnimationStruct* anim;
    s32 from, to, step, angle;

    if (g_d_GameSettings.minigamesEnabled) {
        if (index == 0) {
            slot = g_Minigame.minigameControlStruct[0].characterIndex[g_Minigame.minigamePlayerSelectedOrder];
        } else {
            slot = g_Minigame.players.fielderRosterIDs[index - 2];
        }
    }
    anim = g_hugeAnimStruct.AnimationStructPtrs[slot];
    if (anim == NULL) {
        return FALSE;
    }
    if (throwing->fielderIndex != index) {
        return FALSE;
    }
    if (state->unk43 != 0) {
        if (fielder->unk1D3 == 0x11) {
            state->unk43 = 0;
            fn_3_60804(index, 0);
            return FALSE;
        }
        if (anim->elapsedFrames > 0 && anim->unk68 <= 0) {
            state->unk43 = 0;
            fn_3_60804(index, 0);
            return FALSE;
        }
        {
            const u8* row = lbl_3_data_7D24[anim->unk252];
            if (anim->elapsedFrames >= row[anim->animID - 0x1D]) {
                fielding->unk10A = 1;
            }
        }
        return TRUE;
    }
    if (fielder->unk215 != 0) {
        return FALSE;
    }
    if (throwing->throwType != 0) {
        switch (throwing->throwType) {
        case 2: clip = 0x1E; break;
        case 3: clip = 0x1F; break;
        case 4: clip = 0x1D; break;
        case 5: clip = 0x1D; break;
        case 6: clip = 0x1D; break;
        case 7: clip = 0x1D; turn = TRUE; break;
        }
        if (turn) {
            from = radToShortAngle(fielder->unk48);
            to = fn_3_9FB8C(throwing->throwDest.x - fielder->pos[0], throwing->throwDest.z - fielder->pos[2]);
            angle = fn_3_9FCA4(from, to);
            step = -angle;
            if (angle < -0x600 || angle > 0x600) {
                if (angle < -0x600) {
                    step = -0x800 - angle;
                } else {
                    step = 0x800 - angle;
                }
            } else if (angle > 0x200) {
                step = 0x400 - angle;
            } else if (angle < -0x200) {
                step = -0x400 - angle;
            }
            fielder->unk48 = shortAngleToRad_Capped(from + step);
        }
        AnimateCharacter(slot, clip, 0, 1, 1, 0, state->unk40, -1);
        throwing->clip = clip;
        state->unk43 = 1;
        if (turn) {
            state->unk43 = 2;
        }
        state->unk4C = 0;
        state->unk4F = 0;
        state->unk47 = 0;
        state->unk46 = 0;
        state->unk50 = 0;
        fn_3_60804(index, 1);
        return TRUE;
    }
    return FALSE;
}

