#include "Unknown/gap_80067AC8.h"

// .text:0x80067AC8 size:0x78
s16 fn_80067AC8(s16 key, s8 column) {
    s32 i;
    s32 j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (key == lbl_80108EDC[i][j]) {
                if (column == -1) return key;
                return lbl_80108EDC[i][column];
            }
            if (lbl_80108EDC[i][j] == -1) break;
        }
    }
    return -1;
}

// .text:0x80067B40 size:0x108
// Marks (value 0/1) or only queries (value 2) every colour variant of charID's family in the
// roster grid taken-flags; returns 1 when charID belongs to a colour family, else 0.
// `side` is passed by every caller but never read. charID arrives as the zero-extended byte the
// callers pass, so the retail `== -1` guard can never fire; it is kept because the binary has it.
u8 fn_80067B40(u8 side, u8 charID, u8 value) {
    s32 i;
    s32 j;
    s32 k;
    s16 member;
    if (charID == -1) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (charID == lbl_80108EDC[i][j]) {
                for (k = 0; k < 5; k++) {
                    member = lbl_80108EDC[i][k];
                    if (member != -1 && value != 2) {
                        lbl_8034E9A0.charsOnCharacterGridSelected[member] = value;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x80067C48 size:0x328
void fn_80067C48(u8 side) {
    u8 order[NUM_CHOOSABLE_CHARACTERS];
    u8 chemistry[NUM_CHOOSABLE_CHARACTERS];
    s32 i;
    s32 j;
    s32 captain = lbl_8034E9A0.selected[side];
    s32 statSlot = captain % 9;
    s32 statPage = captain / 9;
    u8 best;
    u8 oldCharacter;
    u8 oldValue;

    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        chemistry[i] = lbl_8034E9A0.stats[statPage][statSlot].chemistry[i];
        order[i] = i;
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        best = chemistry[i];
        for (j = i + 1; j < NUM_CHOOSABLE_CHARACTERS; j++) {
            if (best < chemistry[j]) {
                best = chemistry[j];
                oldValue = chemistry[i];
                oldCharacter = order[i];
                chemistry[i] = chemistry[j];
                order[i] = order[j];
                chemistry[j] = oldValue;
                order[j] = oldCharacter;
            }
        }
    }
    for (i = 0; i < NUM_CHOOSABLE_CHARACTERS; i++) {
        lbl_8034E9A0.rankedByChemistry[side][i] = order[i];
    }
}

// .text:0x80067F70 size:0x534
void fn_80067F70(s32 player) {
    return;
}

// .text:0x800684A4 size:0x70
void fn_800684A4(void) {
    return;
}

// .text:0x80068514 size:0x118
// One frame of a music fade-in over `frames` frames up to volume `target`: raises the stream
// volume by one every 60 / rate frames. Returns 1 while fading, 0 (state reset) once the
// target is reached.
u8 fn_80068514(u32 frames, s32 target) {
    lbl_803CBD1F = (fn_800A8864() >> 8) & 0xFF;
    if (lbl_803CBD1F >= (u8)target) {
        lbl_803CBD1F = target;
        return 0;
    }
    if (lbl_803CBD1C == 0) {
        lbl_803CBD1E = (u8)target / (frames / 60);
        if (lbl_803CBD1E > 60) {
            lbl_803CBD1E = 60;
        }
        lbl_803CBD1C = 1;
    }
    if (lbl_803CBD1D % (60 / lbl_803CBD1E) == 0) {
        lbl_803CBD1D = 0;
        lbl_803CBD1F++;
    }
    if (lbl_803CBD1F >= (u8)target) {
        lbl_803CBD1D = 0;
        lbl_803CBD1E = 0;
        lbl_803CBD1C = 0;
        fn_800A8878(target, target);
        return 0;
    }
    fn_800A8878(lbl_803CBD1F, lbl_803CBD1F);
    lbl_803CBD1D++;
    return 1;
}

// .text:0x8006862C size:0xF4
// One frame of a music fade-out over `frames` frames down to volume `target`: lowers the
// stream volume by one every 60 / rate frames. Returns 1 while fading, 0 (state reset) once
// the target is reached or frames is 1.
u8 fn_8006862C(u32 frames, s32 target) {
    s32 volume = (fn_800A8864() >> 8) & 0xFF;

    if (lbl_803CBD18 == 0) {
        lbl_803CBD20 = volume / (frames / 60);
        if (lbl_803CBD20 > 60) {
            lbl_803CBD20 = 60;
        }
        lbl_803CBD18 = 1;
    }
    if (lbl_803CBD19 % (60 / lbl_803CBD20) == 0) {
        lbl_803CBD19 = 0;
        volume--;
    }
    if ((u8)volume <= (u8)target || frames == 1) {
        lbl_803CBD19 = 0;
        lbl_803CBD1A = 0;
        lbl_803CBD20 = 0;
        lbl_803CBD18 = 0;
        return 0;
    }
    fn_800A8878(volume, volume);
    lbl_803CBD19++;
    return 1;
}

// .text:0x80068720 size:0x5C
void fn_80068720(u8 index) {
    if (lbl_800EF808.enabled398 != 0) {
        fn_800A86B4(3);
        fn_800A8B78(&lbl_802E4CE8[index]);
    }
}

// .text:0x8006877C size:0xBC
void fn_8006877C(u8 index) {
    if (lbl_800EF808.enabled398 != 0) {
        u8 track = lbl_800E88A4[index].track;
        fn_800A8878(track, track);
        if (index == 12) {
            fn_800A8AB0(0);
        } else {
            fn_800A8AB0(2);
        }
        fn_800A8E30(&lbl_800E87B4[index], &lbl_8034E478[index], 0, 0);
        fn_800A86B4(4);
        fn_800A86B4(1);
    }
}

// .text:0x80068838 size:0xF78
void fn_80068838(void) {
    return;
}

// .text:0x800697B0 size:0xA4
BOOL fn_800697B0(void) {
    switch (lbl_803CBD24) {
    case 0:
        lbl_80366B18.aramAddr = ARAMTransfer(lbl_80109044, 0, 1, 0);
        lbl_803CBD24++;
        break;
    case 1:
        if ((s32)lbl_803C6CF8.done == 1) {
            fn_800111B4(lbl_80366B18.aramAddr);
            lbl_803CBD24 = 0;
            return FALSE;
        }
        break;
    }
    return TRUE;
}

// .text:0x80069854 size:0xA4
void fn_80069854(void) {
    s32 side;
    s32 i;
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 9; i++) {
            if (lbl_8034E9A0.selected[side] == inMemRoster[side][i].id) {
                lbl_8034E9A0.indices[side] = i;
            }
        }
    }
}

// .text:0x800698F8 size:0x170
/* fn_800698F8 -- findCharacterID: charID -> roster-grid index (0..31, or 0x20 for the alternate
 * Birdo cell when lbl_8034E9A0.useAltBirdoGrid is set; the flag is cleared on every call).
 * Base characters are found in lbl_80108DB8 (mainCharArray, 32 scanned); colour variants in
 * lbl_80108DDC map to their family base's grid cell (piantas 0x15, nokis 0x16, toads 0x0D,
 * magikoopas 0x19, koopa 0x0C, paratroopa 0x14, shy guys 0x10, dry bones 0x1F, bros 0x17).
 * A charID in neither table OSPanics ("mb_subfunc.c" lines 0x95/0x99).  Names, portraits and the
 * announcer call-out are keyed by this index, which is why variants share their base's.
 * Match status: NOT matched -- 24 lines: retail hoists &lbl_800E69B8 into r31 in the prologue and
 * the switch's local jump table is named jumptable_801091F4; logic verified against the asm. */
s32 fn_800698F8(s32 charID) {
    s32 i;
    s32 grid;
    for (i = 0; i < 32; i++) {
        if (lbl_80108DB8[i] == charID) {
            if (i == 0x11 && lbl_8034E9A0.useAltBirdoGrid != 0) {
                i = 0x20;
            }
            lbl_8034E9A0.useAltBirdoGrid = 0;
            return i;
        }
    }
    if (i == 0x20) {
        for (i = 0; i < 22; i++) {
            if (lbl_80108DDC[i] == charID) {
                grid = charID;
                switch (i) {
                case 0: case 1: grid = 0x15; break;
                case 2: case 3: grid = 0x16; break;
                case 4: case 5: case 6: case 7: grid = 0x0D; break;
                case 8: case 9: case 10: grid = 0x19; break;
                case 11: grid = 0x0C; break;
                case 12: grid = 0x14; break;
                case 13: case 14: case 15: case 16: grid = 0x10; break;
                case 17: case 18: case 19: grid = 0x1F; break;
                case 20: case 21: grid = 0x17; break;
                }
                lbl_8034E9A0.useAltBirdoGrid = 0;
                return grid;
            }
        }
        if (i == 0x16) {
            OSPanic(lbl_800E69B8.file, 0x95, lbl_800E69B8.notFound);
        }
    }
    OSPanic(lbl_800E69B8.file, 0x99, lbl_800E69B8.badIndex);
    return 0;
}

// .text:0x80069A68 size:0x30
void fn_80069A68(void) {
    fn_80021518(0x35, lbl_800EF808.soundC0);
}

// .text:0x80069A98 size:0x3C
void fn_80069A98(void) {
    fn_80034CEC(lbl_803CBD30);
    lbl_803CBD30 = NULL;
    lbl_80366158.state = 2;
}

// .text:0x80069AD4 size:0x34
void fn_80069AD4(void) {
    if (lbl_80366158.state == 2) fn_800B0A14_removeQueue();
}
