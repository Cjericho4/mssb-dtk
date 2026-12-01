#include "menus/gap_13BA4.h"
#include "Dolphin/pad.h"
#include "menus/rep_0568.h"
#include "menus/gap_8782C.h"

// .text:0x00013BA4 size:0xFC
static inline void editDebugRosterOption(MenusPlayerInput* input) {
    if (input->buttons & 8) {
        lbl_2_bss_100B8.unk4F--;
        if ((s8)lbl_2_bss_100B8.unk4F < 0) lbl_2_bss_100B8.unk4F = 3;
    } else if (input->buttons & 4) {
        lbl_2_bss_100B8.unk4F++;
        if ((s8)lbl_2_bss_100B8.unk4F == 4) lbl_2_bss_100B8.unk4F = 0;
    } else if (input->buttons & 1) {
        lbl_80361B20.options[(s8)lbl_2_bss_100B8.unk4F] ^= 1;
    } else if (input->buttons & 2) {
        lbl_80361B20.options[(s8)lbl_2_bss_100B8.unk4F] ^= 1;
    } else if (input->unk2 & 0x200) {
        lbl_2_bss_100B8.unk4F = 0;
        lbl_2_bss_100B8.unk50 = 0;
    }
}

void fn_2_13BA4(MenusPlayerInput* input) {
    editDebugRosterOption(input);
}

// .text:0x00013CA0 size:0xD0
static inline void editDebugRosterFlag(MenusPlayerInput* input) {
    if (input->buttons & 8) {
        lbl_2_bss_100B8.unk4E--;
        if ((s8)lbl_2_bss_100B8.unk4E < 0) lbl_2_bss_100B8.unk4E = 5;
    } else if (input->buttons & 4) {
        lbl_2_bss_100B8.unk4E++;
        if ((s8)lbl_2_bss_100B8.unk4E == 6) lbl_2_bss_100B8.unk4E = 0;
    } else if (input->buttons & 1) {
        lbl_80361B20.unkF5 ^= 1;
    } else if (input->buttons & 2) {
        lbl_80361B20.unkF5 ^= 1;
    } else if (input->unk2 & 0x200) {
        lbl_2_bss_100B8.unk50 = 0;
    }
}

void fn_2_13CA0(MenusPlayerInput* input) {
    editDebugRosterFlag(input);
}

// .text:0x00013D70 size:0x2FC
void fn_2_13D70(MenusPlayerInput* input) {
    s32 i;
    if (input->buttons & PAD_BUTTON_UP) {
        lbl_2_bss_100B8.debugCharacter--;
        if ((s8)lbl_2_bss_100B8.debugCharacter < 0) lbl_2_bss_100B8.debugCharacter = NUM_CHOOSABLE_CHARACTERS - 1;
    } else if (input->buttons & PAD_BUTTON_DOWN) {
        lbl_2_bss_100B8.debugCharacter++;
        if ((s8)lbl_2_bss_100B8.debugCharacter == NUM_CHOOSABLE_CHARACTERS) lbl_2_bss_100B8.debugCharacter = 0;
    } else if (input->buttons & PAD_BUTTON_LEFT) {
        lbl_80361B20.characterFlags[(s8)lbl_2_bss_100B8.debugCharacter] ^= 1;
    } else if (input->buttons & PAD_BUTTON_RIGHT) {
        lbl_80361B20.characterFlags[(s8)lbl_2_bss_100B8.debugCharacter] ^= 1;
    } else if (input->unk2 & PAD_BUTTON_Y) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) lbl_80361B20.characterFlags[i] = 1;
    } else if (input->unk2 & PAD_BUTTON_X) {
        for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) lbl_80361B20.characterFlags[i] = 0;
    } else if (input->unk2 & PAD_BUTTON_B) {
        lbl_2_bss_100B8.unk50 = 0;
    }
}

// .text:0x0001406C size:0xF8
static inline void editDebugGameFlags(MenusPlayerInput* input) {
    if (input->buttons & 8) {
        lbl_2_bss_100B8.unk4C--;
        if ((s8)lbl_2_bss_100B8.unk4C < 0) lbl_2_bss_100B8.unk4C = 5;
    } else if (input->buttons & 4) {
        lbl_2_bss_100B8.unk4C++;
        if ((s8)lbl_2_bss_100B8.unk4C == 6) lbl_2_bss_100B8.unk4C = 0;
    } else if (input->buttons & 1) {
        g_d_GameSettings.miniGameLevels[(s8)lbl_2_bss_100B8.unk4C + 7] ^= 1;
    } else if (input->buttons & 2) {
        g_d_GameSettings.miniGameLevels[(s8)lbl_2_bss_100B8.unk4C + 7] ^= 1;
    } else if (input->unk2 & 0x200) {
        lbl_2_bss_100B8.unk50 = 0;
    }
}

void fn_2_1406C(MenusPlayerInput* input) {
    editDebugGameFlags(input);
}

// .text:0x00014164 size:0xBC
static inline void moveDebugMenuCursor(MenusPlayerInput* input) {
    if (input->buttons & 8) {
        lbl_2_bss_100B8.unk51--;
        if ((s8)lbl_2_bss_100B8.unk51 == 0) lbl_2_bss_100B8.unk51 = 4;
    } else if (input->buttons & 4) {
        lbl_2_bss_100B8.unk51++;
        if ((s8)lbl_2_bss_100B8.unk51 == 5) lbl_2_bss_100B8.unk51 = 1;
    } else if (input->unk2 & 0x100) {
        lbl_2_bss_100B8.unk50 = lbl_2_bss_100B8.unk51;
    } else if (input->unk2 & 0x200) {
        lbl_2_bss_100B8.unk4C = 0;
        lbl_2_bss_100B8.unk50 = 0;
        lbl_2_bss_100B8.unk51 = 1;
        lbl_2_bss_100B8.unk4B = 0;
    }
}

void fn_2_14164(MenusPlayerInput* input) {
    moveDebugMenuCursor(input);
}

// .text:0x00014220 size:0x354
void fn_2_14220(MenusPlayerInput* input) {
    switch ((s8)lbl_2_bss_100B8.unk50) {
    case 0: moveDebugMenuCursor(input); break;
    case 1: editDebugGameFlags(input); break;
    case 2: fn_2_13D70(input); break;
    case 3: editDebugRosterFlag(input); break;
    case 4: editDebugRosterOption(input); break;
    }
}
