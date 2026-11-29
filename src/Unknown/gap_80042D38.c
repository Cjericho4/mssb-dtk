#include "Unknown/gap_80042D38.h"

// .text:0x80042D38 size:0x30
void fn_80042D38(u16 state) {
    lbl_803CBBCC->previous = lbl_803CBBCC->current;
    lbl_803CBBCC->previousTimer = lbl_803CBBCC->timer;
    lbl_803CBBCC->current = state;
    lbl_803CBBCC->timer = 0;
}

// .text:0x80042D68 size:0x40
BOOL fn_80042D68(Gap80042D38Task* task, s32 index, s32 time) {
    Gap80042D38Entry* entry = lbl_80371C30[task->baseIndex + index].entry;
    if ((s32)(entry->time >> 16) >= time) {
        entry->active = 0;
        return 1;
    }
    return 0;
}

// .text:0x80042DA8 size:0x40
BOOL fn_80042DA8(Gap80042D38Task* task, s32 index, s32 time) {
    Gap80042D38Entry* entry = lbl_80371C30[task->baseIndex + index].entry;
    if ((s32)(entry->time >> 16) == time) {
        entry->active = 0;
        return 1;
    }
    return 0;
}

// .text:0x80042DE8 size:0x5A4
void challengeStarMenu(void) {
    return;
}

// .text:0x8004338C size:0x4F4
/* Move through the star grid and handle the confirmation buttons. */
void starMenuCursor(void) {
    StarMenuInput input;
    u8 singleRow = 0;
    s8 layout;
    u8 count;
    memset(&input, 0, sizeof(input));
    input.held = g_d_GameSettings.mode == 2 ?
        lbl_803297E0.input[lbl_8034E9A0.port].held : lbl_8034E9A0.input.held;
    input.pressed = g_d_GameSettings.mode == 2 ?
        lbl_803297E0.input[lbl_8034E9A0.port].pressed : lbl_8034E9A0.input.pressed;
    input.directions = g_d_GameSettings.mode == 2 ?
        lbl_803297E0.input[lbl_8034E9A0.port].directions : lbl_8034E9A0.input.directions;
    layout = starMissionCompletionTracker[lbl_803297E0.mission].layout;
    count = (u8)lbl_8010B42C[layout];
    if (layout == 3) singleRow = 1;
    if (input.directions & 8) {
        if (!singleRow) {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell -= (count >> 1);
            if (lbl_803297E0.starCell < 0) lbl_803297E0.starCell += count;
            if (lbl_803297E0.oldStarCell != lbl_803297E0.starCell) {
                lbl_803297E0.starEvent = 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (input.directions & 4) {
        if (!singleRow) {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell += (count >> 1);
            {
                    s32 next = lbl_803297E0.starCell;
                    if (next >= count) lbl_803297E0.starCell = next - count;
                }
            if (lbl_803297E0.oldStarCell != lbl_803297E0.starCell) {
                lbl_803297E0.starEvent = 2;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
        }
    } else if (input.directions & 1) {
        if (!singleRow) {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell--;
            if (lbl_803297E0.starCell < 0 && lbl_803297E0.starCell < (count >> 1)) {
                lbl_803297E0.starCell = (count >> 1) - 1;
            } else if (lbl_803297E0.starCell < (count >> 1) && lbl_803297E0.starCell >= (count >> 1) - 1) {
                lbl_803297E0.starCell = count - 1;
            }
        } else {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell--;
            if (lbl_803297E0.starCell < 0) lbl_803297E0.starCell = count - 1;
        }
        if (lbl_803297E0.oldStarCell != lbl_803297E0.starCell) {
            lbl_803297E0.starEvent = 2;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if (input.directions & 2) {
        if (!singleRow) {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell++;
            if (lbl_803297E0.starCell > (count >> 1) - 1 && lbl_803297E0.starCell <= (count >> 1)) {
                lbl_803297E0.starCell = 0;
            } else if (lbl_803297E0.starCell > count - 1 && lbl_803297E0.starCell >= (count >> 1)) {
                lbl_803297E0.starCell = (count >> 1);
            }
        } else {
            lbl_803297E0.oldStarCell = lbl_803297E0.starCell;
            lbl_803297E0.starCell++;
            if (lbl_803297E0.starCell == count) lbl_803297E0.starCell = 0;
        }
        if (lbl_803297E0.oldStarCell != lbl_803297E0.starCell) {
            lbl_803297E0.starEvent = 2;
            sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
        }
    } else if ((input.pressed & 0x100) || (input.pressed & 0x200)) {
        lbl_803297E0.starEvent = 3;
        if (input.pressed & 0x100) {
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else {
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        lbl_803297E0.selection = 2;
    }
}

// .text:0x80043880 size:0x1418
void fn_80043880(void) {
    return;
}

// .text:0x80044C98 size:0x14E4
void fn_80044C98(void) {
    return;
}

// .text:0x8004617C size:0x1078
void fn_8004617C(void) {
    return;
}

// .text:0x800471F4 size:0xAEC
void fn_800471F4(void) {
    return;
}

// .text:0x80047CE0 size:0x304
void fn_80047CE0(void) {
    return;
}

// .text:0x80047FE4 size:0x6FC
void pauseMenuSelection(void) {
    return;
}

// .text:0x800486E0 size:0x84
void fn_800486E0(s32 priority, s8 team, u8 player) {
    fn_800B0A5C_insertQueue(pauseMenuSelection, priority);
    lbl_803297E0.selection = 0;
    lbl_803297E0.team = team;
    lbl_803297E0.unkCF42 = 0;
    if (g_d_GameSettings.mode != 2) {
        lbl_803297E0.player = 0;
    } else {
        lbl_803297E0.player = player;
    }
}

// .text:0x80048764 size:0xBC
// State handler, step 0: once neither player has a request pending, queues the pause menu task
// (priority 0x1000), resets the pause selection (nothing selected, team -1, player 0) and
// moves to step 1.
void fn_80048764(void) {
    switch (lbl_803CBBCC->timer) {
    case 0:
        if (lbl_803C66B0.flags[0] == 0 && lbl_803C66B0.flags[1] == 0) {
            fn_800B0A5C_insertQueue(pauseMenuSelection, 0x1000);
            lbl_803297E0.selection = 0;
            lbl_803297E0.team = -1;
            lbl_803297E0.unkCF42 = 0;
            if (g_d_GameSettings.mode != 2) {
                lbl_803297E0.player = 0;
            } else {
                lbl_803297E0.player = 0;
            }
            lbl_803CBBCC->timer++;
        }
        break;
    case 1:
        break;
    }
}

// .text:0x80048820 size:0x3CC
/* Scroll the debug menu, edit the current value at the selected speed, and dispatch its button action. */
s32 fn_80048820(ChallengeScript* menu, u16 buttons, u16 held, u16 pressed, u8 axis) {
    ChallengeScriptEntry* entry;
    s32 speed;
    s32 visible;
    if (axis >= 145) speed = 2;
    else if (axis >= 80) speed = 1;
    else speed = 0;
    visible = menu->count < menu->kind ? menu->count : menu->kind;
    if (pressed & 8) {
        menu->timer--;
        if (menu->enabled) {
            if (menu->timer < 0) {
                menu->timer += menu->count;
                menu->state = menu->count - visible;
            }
            if (menu->timer < menu->state) menu->state = menu->timer;
        } else {
            if (menu->timer < 0) menu->timer = 0;
            if (menu->timer < menu->state) menu->state = menu->timer;
        }
    } else if (pressed & 4) {
        menu->timer++;
        if (menu->enabled) {
            if (menu->timer >= menu->count) {
                menu->timer -= menu->count;
                menu->state = 0;
            }
            while (menu->timer - menu->state >= visible) menu->state++;
        } else {
            if (menu->timer >= menu->count) menu->timer = menu->count - 1;
            while (menu->timer - menu->state >= visible) menu->state++;
        }
    } else if (pressed & 1) {
        s32 delta;
        ChallengeScriptEntry* item = menu->entries + menu->timer;
        delta = -item->steps[speed];
        if (item->value != NULL) {
            switch ((s32)item->unk0) {
            case 2:
                delta += *(s8*)item->value;
                if (delta < item->minimum) delta = item->minimum;
                *(s8*)item->value = delta;
                break;
            case 3: case 4: case 5:
                delta += *(u8*)item->value;
                if (delta < item->minimum) delta = item->minimum;
                *(u8*)item->value = delta;
                break;
            case 6: case 7: case 8:
                break;
            default:
                delta += *item->value;
                if (delta < item->minimum) delta = item->minimum;
                *item->value = delta;
                break;
            }
        }
    } else if (pressed & 2) {
        s32 delta;
        ChallengeScriptEntry* item = menu->entries + menu->timer;
        delta = item->steps[speed];
        if (item->value != NULL) {
            switch ((s32)item->unk0) {
            case 2:
                delta += *(s8*)item->value;
                if (delta > item->maximum) delta = item->maximum;
                *(s8*)item->value = delta;
                break;
            case 3: case 4: case 5:
                delta += *(u8*)item->value;
                if (delta > item->maximum) delta = item->maximum;
                *(u8*)item->value = delta;
                break;
            case 6: case 7: case 8:
                break;
            default:
                delta += *item->value;
                if (delta > item->maximum) delta = item->maximum;
                *item->value = delta;
                break;
            }
        }
    }
    entry = &menu->entries[menu->timer];
    if (entry->select != NULL) {
        if (entry->value != NULL) {
            if (pressed & entry->buttons) return entry->select(menu, pressed);
        } else {
            switch ((s32)entry->unk0) {
            case 6:
                if (buttons & entry->buttons) return entry->select(menu, buttons);
                break;
            case 7:
                if (held & entry->buttons) return entry->select(menu, held);
                break;
            case 8:
                if (pressed & entry->buttons) return entry->select(menu, pressed);
                break;
            }
        }
    }
    return 0;
}
