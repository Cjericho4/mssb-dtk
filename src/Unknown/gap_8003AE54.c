#include "Unknown/gap_8003AE54.h"

// .text:0x8003AE54 size:0x8
u8 fn_8003AE54(void) {
    return lbl_803CBCB4;
}

// .text:0x8003AE5C size:0x8
void fn_8003AE5C(u8 value) {
    lbl_803CBCB4 = value;
}

// .text:0x8003AE64 size:0xC
void fn_8003AE64(void) {
    lbl_803CBCB8 = 0x0;
}

// .text:0x8003AE70 size:0x5C
u8 fn_8003AE70(s32 arg0) {
    u8 ret = 0;
    switch (arg0) {
    case 0:
        ret = lbl_802D4B00.unk95;
        break;
    case 1:
        ret = lbl_802D4B00.unk94;
        break;
    case 2:
        ret = lbl_802D4B00.unk96;
        break;
    }
    return ret;
}

// .text:0x8003AECC size:0x6E4
void fn_8003AECC(void) {
    return;
}

// .text:0x8003B5B0 size:0x5E0
void fn_8003B5B0(void) {
    return;
}

// .text:0x8003BB90 size:0x3C4
static inline s32 cardPortStatus(s32 result) {
    switch (result) {
    case 0: return 17;
    case -1: return 15;
    case -3: return 0;
    case -2: return 4;
    default: return -1;
    }
}

static inline void finishCardTask(s16 result) {
    Gap8003AE54Counter* parent = lbl_803CC1B8[0]->parent;
    parent->unk10 = result;
    fn_8000FE54(parent);
    fn_800B0A14_removeQueue();
}
static inline void handleCardChoice(Gap8003AE54Task* task) {
    switch (lbl_803C50E8.choice) {
    case 1: case 2: task->result = 7; task->unk14 = 6; break;
    case 3: case 4: task->result = 2; task->unk14 = 6; break;
    }
}

void fn_8003BB90(void) {
    Gap8003AE54Task* task = (Gap8003AE54Task*)lbl_803CC1B8[0];
    switch (cardPortStatus(lbl_803C7838.port[task->unk17].result)) {
    case 4: case 17: task->ready = 1; break;
    case 0: task->unk1D = 1; break;
    }
    switch (task->unk14) {
    case 0:
        fn_8004A34C(&lbl_803C50E8, task->unk15, 8, 0, 0);
        task->unk1D = 0;
        fn_800415A0(50);
        task->unk14++;
        break;
    case 1:
        if (fn_8004157C() == 0) {
            if (task->unk1D) {
                task->ready = 0;
                task->result = 9;
                task->unk14 = 3;
            } else {
                fn_800A9E34(task->unk17, task->unk18, lbl_802D4AE0.transfer[task->unk17]);
                task->unk14 = 2;
            }
        }
        break;
    case 2:
        if (lbl_803CC1B8[0]->unk10) {
            if (lbl_803C7838.status == 17) finishCardTask(1);
            else {
                task->unk14 = 3;
                if (task->unk1D) task->result = 9;
                else switch (lbl_803C7838.status) {
                case 13: task->result = 5; task->unk14 = 4; break;
                case 16: task->result = 8; break;
                case 0: task->result = 9; break;
                default: task->result = 2; break;
                }
            }
            task->ready = 0;
        }
        break;
    case 3:
        fn_8004A34C(&lbl_803C50E8, task->unk15, 10, 0, 0);
        task->unk14 = 5;
        break;
    case 4:
        fn_8004A34C(&lbl_803C50E8, task->unk15, 9, 0, 0);
        task->unk14 = 5;
        break;
    case 5:
        if (task->unk1D) {
            if (task->ready) handleCardChoice(task);
            else handleCardChoice(task);
        } else handleCardChoice(task);
        break;
    case 6: finishCardTask(task->result); break;
    }
}

// .text:0x8003BF54 size:0xB8
// Queues an fn_8003C00C task (priority 0x8000) with the nine parameters stored in its record,
// clears the word pair of slot `unk17` and resets the running task's counter.
void fn_8003BF54(u8 unk15, u8 unk16, u8 unk17, u8 unk18, u8 unk19, u8 unk1A, u8 unk1B, u8 unk20, u8 unk21) {
    Gap8003AE54Task* task = fn_800B0A5C_insertQueue(fn_8003C00C, 0x8000);
    s32* words; /* FAKEMATCH: one pointer for the pair, so its address is formed once */

    task->unk14 = 0;
    task->unk15 = unk15;
    task->unk16 = unk16;
    task->unk17 = unk17;
    task->unk18 = unk18;
    task->unk19 = unk19;
    task->unk1A = unk1A;
    task->unk1B = unk1B;
    task->unk1D = 0;
    task->unk20 = unk20;
    task->unk21 = unk21;
    words = &lbl_802D4AE0.pairs[unk17].unk0;
    words[1] = 0;
    words[0] = 0;
    task->unk1F = 2;
    lbl_803CC1B8[0]->unk10 = 0;
}

// .text:0x8003C00C size:0x28CC
void fn_8003C00C(void) {
    return;
}

// .text:0x8003E8D8 size:0x964
void fn_8003E8D8(void) {
    return;
}

// .text:0x8003F23C size:0x7C
void fn_8003F23C(void) {
    Gap8003AE54Task* task = fn_800B0A5C_insertQueue(fn_8003F2B8, 0x8000);
    task->unk14 = 0;
    task->unk15 = 0;
    task->unk16 = 0;
    task->unk17 = 0;
    task->unk18 = 0;
    task->unk1A = 0;
    task->unk1B = 7;
    task->unk1D = 0;
    task->unk21 = 0;
    lbl_803CC1B8[0]->unk10 = 0;
    lbl_802D4AE0.unkC = 0;
    lbl_802D4AE0.unk8 = 0;
    lbl_802D4AE0.unk4 = 0;
    lbl_802D4AE0.unk0 = 0;
}

// .text:0x8003F2B8 size:0x1284
void fn_8003F2B8(void) {
    return;
}

// .text:0x8004053C size:0x6D8
void fn_8004053C(void) {
    return;
}

// .text:0x80040C14 size:0x3CC
void fn_80040C14(void) {
    return;
}

// .text:0x80040FE0 size:0x94
s32 fn_80040FE0(Gap8003AE54Save* save) {
    u8* data = save->data;
    Gap8003AE54SaveBlock* block;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            save->checksum = fn_800ABB14(data, sizeof(save->data));
        } else {
            block = &save->blocks[i - 1];
            block->checksum = fn_800ABB14(block->data, sizeof(block->data));
        }
    }
    return 17;
}

// .text:0x80041074 size:0xDC
// Verifies the checksums of the save blocks selected by `mask` (bit 0 the header, bits 1..3
// the challenge slots) and records the bad ones; a bad header stops the scan. Returns 0xB if
// anything failed, 0x11 if all passed.
s32 fn_80041074(Gap8003AE54Save* save, s32 unused, u32 mask) {
    u8* data = save->data;
    u32 bit;
    Gap8003AE54SaveBlock* block;
    s32 i;
    u16 sum;

    lbl_803C50E8.badBlocks = 0;
    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        if (mask & bit) {
            if (i == 0) {
                sum = fn_800ABB14(data, sizeof(save->data));
                if (sum != save->checksum) {
                    lbl_803C50E8.badBlocks = bit;
                    break;
                }
            } else {
                block = &save->blocks[i - 1];
                sum = fn_800ABB14(block->data, sizeof(block->data));
                if (sum != block->checksum) {
                    lbl_803C50E8.badBlocks |= bit;
                }
            }
        }
    }
    if (lbl_803C50E8.badBlocks != 0) {
        return 0xB;
    }
    return 0x11;
}

// .text:0x80041150 size:0x1F8
void fn_80041150(void) {
    return;
}
