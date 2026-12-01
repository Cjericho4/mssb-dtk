/* Replace the prototype with s32 fn_2_895F8(u8 useTransition).
 * MenusRosterTransition.rosterMode is a signed word at 0x1C, inside the existing padding.
 * Six scheduling differences at the entry. All four selection maps match. */
s32 fn_2_895F8(u8 useTransition) {
    s32 selection = lbl_2_bss_F410.rosterMode;
    s32 transition = lbl_2_bss_33FBCC.rosterMode;
    s32 index;

    if (useTransition != 0) selection = transition;
    index = 0;
    switch (lbl_2_bss_33FBCC.mode) {
    case 0:
        switch (selection) {
        case 0: index = 0; break;
        case 5: index = 1; break;
        }
        break;
    case 1:
        switch (selection) {
        case 1: index = 0; break;
        case 3: index = 1; break;
        case 4: index = 2; break;
        case 5: index = 3; break;
        }
        break;
    case 2:
        switch (selection) {
        case 2: index = 0; break;
        case 3: index = 1; break;
        case 4: index = 2; break;
        case 5: index = 3; break;
        }
        break;
    case 3:
        switch (selection) {
        case 1: index = 0; break;
        case 2: index = 1; break;
        case 3: index = 2; break;
        case 4: index = 3; break;
        case 5: index = 4; break;
        }
        break;
    }
    return index;
}
