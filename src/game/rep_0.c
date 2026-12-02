#include "game/rep_0.h"
#include "header_rep_data.h"
#include "UnknownHeaders.h"
#include "static/UnknownHomes_Static.h"
#include "game/gap_B3B70.h"
#include "Unknown/disk_file_desc.h"
#include <string.h>

typedef struct {
    u8 unk0;    /* 0x0 */
    u8 unk1;    /* 0x1 */
    u8 unk2;    /* 0x2 */
    u8 state;   /* 0x3 */
    u8 _pad4[4];
} Rep0Bss10;

typedef struct {
    u8 _pad0[4];
    u16 buttons; /* 0x4 */
    u8 _pad6[0xA];
} PadStatus_803C77B8;

extern Rep0Bss10 lbl_3_bss_10;
extern PadStatus_803C77B8 lbl_803C77B8[];

/* The debug team loader treats stats.0 as twelve consecutive nine-player teams. */
typedef struct PresetLineup {
    u8 battingOrder[PLAYERS_PER_TEAM];
    u8 orderExtras[PLAYERS_PER_TEAM]; /* Semantics here are specific to the debug loader. */
} PresetLineup;

typedef struct PresetTeamFile {
    CharacterStats teams[12][PLAYERS_PER_TEAM];
    PresetLineup lineups[12][4];
} PresetTeamFile;

extern DiskFileDesc lbl_3_data_0;
void* ARAMTransfer(DiskFileDesc* desc, void* dest, s32 loadInfo, void* aramAddress);
extern PresetTeamFile* lbl_3_bss_4;

// .text:0x00000000 size:0x258
void maybeProcessTeamData(void) {
    s32 selected[2];
    PresetLineup* preset;
    s32 slot, order, side;
    selected[0] = g_d_GameSettings.maybeHomeAway;
    selected[1] = g_d_GameSettings.maybeHomeAway2;
    switch (lbl_3_bss_10.unk0) {
        case 0:
            lbl_3_bss_4 = ARAMTransfer(&lbl_3_data_0, NULL, 1, NULL);
            lbl_3_bss_10.unk0++;
            break;
        case 1:
            if ((s32)(u8)lbl_803C6CF8.allowLoad == 1) {
                lbl_3_bss_10.unk0++;
            }
            break;
        case 2:
            memcpy(inMemRoster[0], lbl_3_bss_4->teams[selected[0]], sizeof(inMemRoster[0]));
            memcpy(inMemRoster[1], lbl_3_bss_4->teams[selected[1]], sizeof(inMemRoster[1]));
            lbl_3_bss_10.unk0++;
            break;
        case 3:
            for (side = 0; side < TEAMS_PER_GAME; side++) {
                preset = &lbl_3_bss_4->lineups[selected[side]][0];
                for (slot = 0; slot < PLAYERS_PER_TEAM; slot++) {
                    LineUpEntry* entry = &lbl_80354720[side][slot];
                    entry->rosterSlot = slot;
                    entry->battingOrder = 10;
                    entry->fieldPosition = 10;
                    entry->slotState = 0;
                    for (order = 0; order < PLAYERS_PER_TEAM; order++) {
                        if (slot == preset->battingOrder[order]) break;
                    }
                    if (order < PLAYERS_PER_TEAM) {
                        entry->battingOrder = order;
                        entry->fieldPosition = preset->orderExtras[order];
                        entry->slotState = 1;
                    }
                }
            }
            lbl_3_bss_10.unk0++;
            break;
    }
}

// .text:0x00000258 size:0x20C
void fn_3_258(void) {
    u16 btn;

    if (lbl_3_bss_10.state == 0) {
        btn = lbl_803C77B8[0].buttons;
        if (btn & 8) {
            if (lbl_3_bss_10.unk1 != 0) {
                lbl_3_bss_10.unk1--;
            }
        }
        if (btn & 4) {
            if (lbl_3_bss_10.unk1 < 1) {
                lbl_3_bss_10.unk1++;
            }
        }
        if (btn & 0x100) {
            lbl_3_bss_10.state = 1;
        }
    } else if (lbl_3_bss_10.state == 1 && lbl_3_bss_10.unk1 == 0) {
        btn = lbl_803C77B8[0].buttons;
        if (btn & 8) {
            if (lbl_3_bss_10.unk2 != 0) {
                lbl_3_bss_10.unk2--;
            }
        }
        if (btn & 4) {
            if (lbl_3_bss_10.unk2 < 3) {
                lbl_3_bss_10.unk2++;
            }
        }
        if (btn & 0x100) {
            lbl_3_bss_10.state = 3;
        }
        if (btn & 0x200) {
            lbl_3_bss_10.state = 0;
        }
    } else if (lbl_3_bss_10.state == 1 && lbl_3_bss_10.unk1 == 1) {
        g_d_GameSettings.GameModeSelected = 2;
        lbl_803CC1B8->unk_00 = maybeProcessTeamData;
    } else if (lbl_3_bss_10.state == 2) {
    } else if (lbl_3_bss_10.state == 3) {
        btn = lbl_803C77B8[0].buttons;
        if (btn & 1) {
            if (g_d_GameSettings.StadiumID != 0) {
                g_d_GameSettings.StadiumID--;
            }
        }
        if (btn & 2) {
            if (g_d_GameSettings.StadiumID < 10) {
                g_d_GameSettings.StadiumID++;
            }
        }
        if (btn & 0x100) {
            lbl_3_bss_10.state = 4;
        }
        if (btn & 0x200) {
            lbl_3_bss_10.state = 1;
        }
    } else if (lbl_3_bss_10.state == 4) {
        g_d_GameSettings.GameModeSelected = 0;
        g_d_GameSettings._10 = lbl_3_bss_10.unk2;
        lbl_803CC1B8->unk_00 = maybeProcessTeamData;
    }
}
