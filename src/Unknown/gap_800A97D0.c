#include "Unknown/gap_800A97D0.h"

// .text:0x800A97D0 size:0x1C
void fn_800A97D0(u8 a, s8 b) {
    lbl_80110080.unk7 = a;
    lbl_80110080.unk8 = -b;
    lbl_80110080.unk9 = b;
}

// .text:0x800A97EC size:0x50
void fn_800A97EC(s32 index, u32 command, u8 value) {
    Gap800A97D0Pad* pad = &lbl_803C77B8[index];
    if (lbl_80110080.disabledPads & (1 << index)) return;
    pad->command = command;
    pad->value = 0;
    if (command != 0) pad->value = value;
    pad->pending = 1;
}

// .text:0x800A983C size:0x28
void fn_800A983C(void) {
    PADInit();
    SISetSamplingRate(0);
}

// .text:0x800A9864 size:0x98
void fn_800A9864(u8 chan, u8 slot, u64 value) {
    Gap800A97D0Queue* queue;
    lbl_803C7838.unk55 = 6;
    queue = fn_800B0A5C_insertQueue(fn_800A98FC, 0xFF);
    memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
    queue->request.chan = chan;
    queue->request.slot = slot;
    lbl_802EF2C0[chan] = value;
    lbl_803CC1B8->unk10 = 0;
}

/* Outcome of the last card call: 0 = still busy, 1 = ready, 2 = failed. */
static inline s32 cardOutcome(Gap800A97D0Flags* flags) {
    if (flags->unk54 == GAP800A97D0_STATUS_BUSY) {
        return 0;
    }
    if (flags->unk54 != GAP800A97D0_STATUS_READY) {
        return 2;
    }
    return 1;
}

/* cardOutcome of the probe; a ready card must also have 8 KB sectors. */
static inline s32 probeOutcome(s32 chan) {
    Gap800A97D0Flags* flags = &lbl_803C7838;

    if (flags->unk54 == GAP800A97D0_STATUS_BUSY) {
        return 0;
    }
    if (flags->unk54 != GAP800A97D0_STATUS_READY) {
        return 2;
    }
    fn_800ACD64(flags->cards[chan].sectorSize == GAP800A97D0_SECTOR_SIZE ? 0 : GAP800A97D0_RESULT_BAD_SECTOR_SIZE);
    return cardOutcome(flags);
}

/* Starts mounting the card (asynchronously when slot is 1); TRUE when the call must be retried. */
static inline BOOL mountCard(s32 chan, s32 slot) {
    s32 result;

    if (slot == 1) {
        result = CARDMountAsync(chan, lbl_802EF3A0, NULL, NULL);
        if (result == -1) {
            return TRUE;
        }
    } else {
        result = CARDMount(chan, lbl_802EF3A0, NULL);
    }
    fn_800ACD64(result);
    return FALSE;
}

/* Starts the card's file-system check (asynchronously when slot is 1); TRUE when the call must be retried. */
static inline BOOL checkCard(s32 chan, s32 slot) {
    s32 result;

    if (slot == 1) {
        result = CARDCheckAsync(chan, NULL);
        if (result == -1) {
            return TRUE;
        }
    } else {
        result = CARDCheck(chan);
    }
    fn_800ACD64(result);
    return FALSE;
}

/* Reads the card's serial number into its record; TRUE when the card is busy. */
static inline BOOL readSerialNo(s32 chan) {
    u64 serialNo = 0;
    s32 result = CARDGetSerialNo(chan, &serialNo);

    lbl_803C7838.cards[chan].serialNo = serialNo;
    return result == -1;
}

// .text:0x800A98FC size:0x3FC
// Card task queued by fn_800A9864: remounts and checks the card in the request's channel,
// verifies its serial number against lbl_802EF2C0, runs the delete task fn_800A9CF8, unmounts
// and reports 1 in the parent's unk10 when finished (errors also end at step 10).
void fn_800A98FC(void) {
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    Gap800A97D0Queue* queue;
    s32 chan;

    switch (task->request.state) {
    case 0:
        chan = task->request.chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->request.state = 1;
            break;
        case 2:
            task->request.state = 9;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->request.chan, task->request.slot)) {
            task->request.state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->request.state = 3;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->request.chan, task->request.slot)) {
            task->request.state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        default:
            task->request.state = 5;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->request.chan)) {
                if (lbl_803C7838.cards[task->request.chan].serialNo == lbl_802EF2C0[task->request.chan]) {
                    task->request.state = 6;
                } else {
                    flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                    task->request.state = 9;
                }
            }
        } else {
            task->request.state = 6;
        }
        break;
    case 6:
        queue = fn_800B0A5C_insertQueue(fn_800A9CF8, 0xFF);
        memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
        lbl_803CC1B8->unk10 = 0;
        task->request.state = 7;
        break;
    case 7:
        switch (task->unk10) {
        case 0:
            break;
        case 1:
            task->request.state = 8;
            break;
        case 2:
            task->request.state = 9;
            break;
        }
        break;
    case 8:
        fn_800ACD64(CARDUnmount(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->request.state = 10;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 9:
        task->request.state = 10;
        break;
    case 10:
        task->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800A9CF8 size:0x13C
// Card task: deletes file lbl_802EF330 on the parent task's card (asynchronously when its slot
// byte is 1, then waiting for the result), reports 1 (done) or 2 (failed) in the parent's unk10
// and removes itself.
void fn_800A9CF8(void) {
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0Queue* parent = task->parent;
    Gap800A97D0CardStat* stat = &lbl_802EF330;
    s32 result;

    switch (task->request.state) {
    case 0:
        if (parent->request.slot == 1) {
            result = CARDDeleteAsync(parent->request.chan, stat->fileName, NULL);
            if (result < 0) {
                fn_800ACD64(result);
                task->request.state = 3;
            } else {
                task->request.state++;
            }
        } else {
            result = CARDFastDelete(parent->request.chan, stat->fileName);
            if (result < 0) {
                fn_800ACD64(result);
                task->request.state = 3;
            } else {
                task->request.state += 2;
            }
        }
        break;
    case 1:
        fn_800ACD64(CARDGetResultCode(parent->request.chan));
        switch (lbl_803CC1B8->unk10) {
        case 0x11:
            task->request.state++;
            break;
        case 0xF:
            break;
        default:
            task->request.state = 3;
            break;
        }
        break;
    case 2:
        parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    case 3:
        parent->unk10 = 2;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800A9E34 size:0x98
void fn_800A9E34(u8 chan, u8 slot, u64 value) {
    Gap800A97D0Queue* queue;
    lbl_803C7838.unk55 = 4;
    queue = fn_800B0A5C_insertQueue(fn_800A9ECC, 0xFF);
    memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
    queue->request.chan = chan;
    queue->request.slot = slot;
    lbl_802EF2C0[chan] = value;
    lbl_803CC1B8->unk10 = 0;
}

/* Starts formatting the card (asynchronously when slot is 1); TRUE when the call must be retried. */
static inline BOOL formatCard(s32 chan, s32 slot) {
    s32 result;

    if (slot == 1) {
        result = CARDFormatAsync(chan, NULL);
        if (result == -1) {
            return TRUE;
        }
    } else {
        result = CARDFormat(chan);
    }
    fn_800ACD64(result);
    return FALSE;
}

// .text:0x800A9ECC size:0x480
// Card task queued by fn_800A9E34: remounts and checks the card in the request's channel,
// verifies its serial number against lbl_802EF2C0, formats the card and re-reads its serial
// number, unmounts and reports 1 in the parent's unk10 when finished (errors also end at step 10).
void fn_800A9ECC(void) {
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    s32 chan;

    switch (task->request.state) {
    case 0:
        chan = task->request.chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->request.state = 1;
            break;
        case 2:
            task->request.state = 9;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->request.chan, task->request.slot)) {
            task->request.state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->request.state = 3;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->request.chan, task->request.slot)) {
            task->request.state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        default:
            task->request.state = 5;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->request.chan)) {
                if (lbl_803C7838.cards[task->request.chan].serialNo == lbl_802EF2C0[task->request.chan]) {
                    task->request.state = 6;
                } else {
                    flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                    task->request.state = 9;
                }
            }
        } else {
            task->request.state = 6;
        }
        break;
    case 6:
        if (!formatCard(task->request.chan, task->request.slot)) {
            task->request.state = 7;
        }
        break;
    case 7:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        flags = &lbl_803C7838;
        switch (flags->unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            readSerialNo(task->request.chan);
            task->request.state = 8;
            break;
        case GAP800A97D0_STATUS_IOERROR:
            flags->unk54 = GAP800A97D0_STATUS_FORMAT_IOERROR;
            task->request.state = 9;
            break;
        default:
            flags->unk54 = GAP800A97D0_STATUS_FORMAT_FAILED;
            task->request.state = 9;
            break;
        }
        break;
    case 8:
        fn_800ACD64(CARDUnmount(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->request.state = 10;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 9:
        task->request.state = 10;
        break;
    case 10:
        task->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800AA34C size:0x100
// Queues the memory-card task fn_800AA44C for file `name` (at most 31 characters) on a card
// slot; `value` replaces the channel's 64-bit value when setValue is set.
void fn_800AA34C(u8 chan, u8 slot, char* name, u64 value, u8 setValue) {
    char copy[0x21];
    Gap800A97D0Queue* queue;

    lbl_803C7838.unk55 = 5;
    strncpy(copy, name, 0x20);
    copy[0x20] = 0;
    if (strlen(copy) >= 0x20) {
        OSPanic("mcard.c", 0xA6A, "MemoryCard FileName Error!!");
    }
    queue = fn_800B0A5C_insertQueue(fn_800AA44C, 0xFF);
    memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
    queue->request.chan = chan;
    queue->request.slot = slot;
    queue->request.buffer = lbl_802EF2D0;
    memcpy(queue->request.buffer, name, sizeof(lbl_802EF2D0));
    if (setValue) {
        lbl_802EF2C0[chan] = value;
    }
    lbl_803CC1B8->unk10 = 0;
}

/* Looks for file `name` on a mounted card: 0 = it exists (status EXIST), 1 = no such file,
   2 = error (status from the result). */
static inline s32 findCardFile(s32 chan, char* name) {
    Gap800A97D0FileInfo fileInfo;
    char copy[0x21];
    s32 result;
    s32 outcome;

    strncpy(copy, name, 0x20);
    copy[0x20] = 0;
    if (strlen(copy) >= 0x20) {
        OSPanic("mcard.c", 0x1FE, "MemoryCard FileName Error!!");
    }
    result = CARDOpen(chan, name, &fileInfo);
    switch (result) {
    case CARD_RESULT_READY:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_EXIST;
        outcome = 0;
        CARDClose(&fileInfo);
        break;
    case CARD_RESULT_NOFILE:
        outcome = 1;
        break;
    default:
        fn_800ACD64(result);
        outcome = 2;
        break;
    }
    return outcome;
}

// .text:0x800AA44C size:0x4E4
// Card task queued by fn_800AA34C: remounts and checks the card in the request's channel,
// verifies its serial number against lbl_802EF2C0 (0 accepts any card), tests whether the
// request's file exists (status EXIST when it does), unmounts and reports 1 in the parent's
// unk10 (errors also end at step 8).
void fn_800AA44C(void) {
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    s32 chan;

    switch (task->request.state) {
    case 0:
        chan = task->request.chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->request.state = 1;
            break;
        case 2:
            task->request.state = 8;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->request.chan, task->request.slot)) {
            task->request.state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->request.state = 3;
            break;
        default:
            task->request.state = 8;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->request.chan, task->request.slot)) {
            task->request.state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->request.state = 5;
            break;
        default:
            task->request.state = 8;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->request.chan)) {
                if (lbl_803C7838.cards[task->request.chan].serialNo != 0) {
                    if (lbl_802EF2C0[task->request.chan] == 0) {
                        task->request.state = 6;
                    } else if (lbl_803C7838.cards[task->request.chan].serialNo == lbl_802EF2C0[task->request.chan]) {
                        task->request.state = 6;
                    } else {
                        flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                        task->request.state = 8;
                    }
                } else {
                    task->request.state = 8;
                }
            }
        } else {
            task->request.state = 8;
        }
        break;
    case 6:
        switch (findCardFile(task->request.chan, (char*)task->request.buffer)) {
        case 0:
            task->request.unk6 = 1;
            task->request.state = 7;
            break;
        case 1:
            task->request.state = 7;
            break;
        case 2:
            task->request.state = 8;
            break;
        }
        break;
    case 7:
        fn_800ACD64(CARDUnmount(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            if (task->request.unk6 == 1) {
                lbl_803C7838.unk54 = GAP800A97D0_STATUS_EXIST;
            }
            task->request.state = 8;
            break;
        default:
            task->request.state = 8;
            break;
        }
        break;
    case 8:
        task->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800AA930 size:0x140
// Queues the memory-card task fn_800AAA70 for the named file with the caller's parameters and
// stores the channel's 64-bit value. The size has to be a whole number of 512-byte units.
void fn_800AA930(Gap800A97D0SaveParams* params, u64 value) {
    char copy[0x21];
    Gap800A97D0LoadTask* task;

    if (params->size % 512 != 0) {
        OSPanic("mcard.c", 0x970, "MemoryCard LoadSize Error!!");
    }
    strncpy(copy, params->name, 0x20);
    copy[0x20] = 0;
    if (strlen(copy) >= 0x20) {
        OSPanic("mcard.c", 0x979, "MemoryCard FileName Error!!");
    }
    task = (Gap800A97D0LoadTask*)fn_800B0A5C_insertQueue(fn_800AAA70, 0xFF);
    task->chan = params->chan;
    task->slot = params->slot;
    task->buffer = params->buffer;
    task->size = params->size;
    task->name = lbl_802EF2D0;
    memcpy(task->name, params->name, sizeof(lbl_802EF2D0));
    lbl_802EF2C0[params->chan] = value;
    lbl_803CC15C = params->checkData;
    lbl_803CC158 = params->unk_0x14;
    lbl_803CC160 = params->unk_0x18;
    lbl_803CC1B8->unk10 = 0;
}

// .text:0x800AAA70 size:0x474
// Card task queued by fn_800AA930 (load): remounts and checks the card in the task's channel,
// requires its serial number to be the one in lbl_802EF2C0, runs the read task fn_800ABBD0 and
// the caller's check of the loaded data (its status is kept when it rejects the data), unmounts
// and reports 1 in the parent's unk10 (errors also end at step 9).
void fn_800AAA70(void) {
    Gap800A97D0LoadTask* task = (Gap800A97D0LoadTask*)lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    Gap800A97D0Queue* queue;
    u32 status;
    s32 chan;

    switch (task->state) {
    case 0:
        chan = task->chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->state = 1;
            break;
        case 2:
            task->state = 9;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->chan, task->slot)) {
            task->state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->state = 3;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->chan, task->slot)) {
            task->state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->state = 5;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->chan)) {
                if (lbl_803C7838.cards[task->chan].serialNo != 0) {
                    if (lbl_803C7838.cards[task->chan].serialNo == lbl_802EF2C0[task->chan]) {
                        task->state = 6;
                    } else {
                        flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                        task->state = 9;
                    }
                } else {
                    flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                    task->state = 9;
                }
            }
        } else {
            task->state = 9;
        }
        break;
    case 6:
        queue = fn_800B0A5C_insertQueue(fn_800ABBD0, 0xFF);
        memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
        task->state = 7;
        lbl_803CC1B8->unk10 = 0;
        break;
    case 7:
        switch (task->unk10) {
        case 0:
            break;
        case 1:
            if (lbl_803CC15C != NULL) {
                status = lbl_803CC15C(task->buffer, task->size, lbl_803CC158);
                if (status != GAP800A97D0_STATUS_READY) {
                    lbl_803C7838.unk54 = status;
                    /* FAKEMATCH: the jump into case 2 gives the target's block order (a
                       fall-through or an inline helper lays the blocks out differently). */
                    goto failed;
                }
            }
            task->state = 8;
            break;
        case 2:
        failed:
            task->state = 9;
            break;
        }
        break;
    case 8:
        fn_800ACD64(CARDUnmount(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->state = 9;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 9:
        task->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800AAEE4 size:0x108
// Queues the memory-card save task fn_800AAFEC with the caller's parameters and stores the
// channel's 64-bit value. The save size has to be a whole number of 512-byte units.
void fn_800AAEE4(Gap800A97D0SaveParams* params, u64 value) {
    Gap800A97D0SaveTask* task;
    u8 unkE;

    if (params->size % 512 != 0) {
        OSPanic("mcard.c", 0x822, "MemoryCard SaveSize Error!!");
    }
    lbl_803C7838.unk55 = 1;
    task = (Gap800A97D0SaveTask*)fn_800B0A5C_insertQueue(fn_800AAFEC, 0xFF);
    task->chan = params->chan;
    task->slot = params->slot;
    task->buffer = params->buffer;
    task->size = params->size;
    unkE = params->unk_0xE;
    if (unkE == 0) {
        unkE = 4;
    }
    task->unk_0x3A = unkE;
    lbl_802EF2C0[task->chan] = value;
    lbl_803CC15C = params->checkData;
    lbl_803CC158 = params->unk_0x14;
    lbl_803CC160 = params->unk_0x18;
    lbl_803CC1B8->unk10 = 0;
}

// .text:0x800AAFEC size:0x488
// Card task queued by fn_800AAEE4 (save): remounts and checks the card in the task's channel,
// requires its serial number to be the one in lbl_802EF2C0, runs the caller's check of the data
// (its status is kept when it rejects the data) and the write task fn_800ABF44, unmounts, frees
// lbl_803CC16C and reports 1 in the parent's unk10 (errors also end at step 9).
void fn_800AAFEC(void) {
    Gap800A97D0SaveTask* task = (Gap800A97D0SaveTask*)lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    Gap800A97D0Queue* queue;
    u32 status;
    s32 chan;

    switch (task->state) {
    case 0:
        chan = task->chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->state = 1;
            break;
        case 2:
            task->state = 9;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->chan, task->slot)) {
            task->state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->state = 3;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->chan, task->slot)) {
            task->state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->state = 5;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->chan)) {
                if (lbl_803C7838.cards[task->chan].serialNo != 0) {
                    if (lbl_803C7838.cards[task->chan].serialNo == lbl_802EF2C0[task->chan]) {
                        task->state = 6;
                    } else {
                        flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                        task->state = 9;
                    }
                } else {
                    flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                    task->state = 9;
                }
            }
        } else {
            task->state = 9;
        }
        break;
    case 6:
        if (lbl_803CC15C != NULL) {
            status = lbl_803CC15C(task->buffer, task->size, lbl_803CC158);
            if (status != GAP800A97D0_STATUS_READY) {
                lbl_803C7838.unk54 = status;
                task->state = 9;
                break;
            }
        }
        queue = fn_800B0A5C_insertQueue(fn_800ABF44, 0xFF);
        memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
        task->state = 7;
        lbl_803CC1B8->unk10 = 0;
        break;
    case 7:
        switch (task->unk10) {
        case 0:
            break;
        case 1:
            task->state = 8;
            break;
        case 2:
            task->state = 9;
            break;
        }
        break;
    case 8:
        fn_800ACD64(CARDUnmount(task->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->state = 9;
            break;
        default:
            task->state = 9;
            break;
        }
        break;
    case 9:
        fn_800ACFB0(lbl_803CC16C);
        lbl_803CC1B8->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800AB474 size:0xC0
// Queues card operation 3 (task fn_800AB534) for `chan` / `slot` with a copy of the caller's
// 32-byte block, and stores the channel's 64-bit value.
void fn_800AB474(u8 chan, u8 slot, u16 unk6, void* block, u64 value) {
    Gap800A97D0Queue* queue;

    lbl_803C7838.unk55 = 3;
    queue = fn_800B0A5C_insertQueue(fn_800AB534, 0xFF);
    memset((u8*)&queue->request, 0, sizeof(Gap800A97D0Request));
    queue->request.chan = chan;
    queue->request.slot = slot;
    queue->request.unk6 = unk6;
    queue->request.buffer = lbl_802EF2D0;
    memcpy(queue->request.buffer, block, sizeof(lbl_802EF2D0));
    lbl_802EF2C0[chan] = value;
    lbl_803CC1B8->unk10 = 0;
}

// .text:0x800AB534 size:0x5E0
// Card task queued by fn_800AB474: remounts and checks the card in the request's channel,
// requires its serial number to be the one in lbl_802EF2C0, then tests whether the request's
// file can be saved: when the file does not exist yet the card needs a free file entry (else
// status NOENT) and at least `blocksNeeded` free blocks (else status INSSPACE). Unmounts and reports 1
// in the parent's unk10 (errors also end at step 9).
void fn_800AB534(void) {
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0Flags* flags;
    s32 chan;
    s32 result;

    switch (task->request.state) {
    case 0:
        chan = task->request.chan;
        fn_800ACD64(CARDUnmount(chan));
        fn_800ACD64(lbl_803C7838.cards[chan].result);
        switch (probeOutcome(chan)) {
        case 0:
            break;
        case 1:
            task->request.state = 1;
            break;
        case 2:
            task->request.state = 9;
            break;
        }
        break;
    case 1:
        if (!mountCard(task->request.chan, task->request.slot)) {
            task->request.state = 2;
        }
        break;
    case 2:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_BROKEN:
        case GAP800A97D0_STATUS_ENCODING:
        case GAP800A97D0_STATUS_READY:
            task->request.state = 3;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 3:
        if (!checkCard(task->request.chan, task->request.slot)) {
            task->request.state = 4;
        }
        break;
    case 4:
        fn_800ACD64(CARDGetResultCode(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            task->request.state = 5;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 5:
        flags = &lbl_803C7838;
        if (flags->unk54 == GAP800A97D0_STATUS_READY) {
            if (!readSerialNo(task->request.chan)) {
                if (lbl_803C7838.cards[task->request.chan].serialNo != 0) {
                    if (lbl_803C7838.cards[task->request.chan].serialNo == lbl_802EF2C0[task->request.chan]) {
                        task->request.state = 6;
                    } else {
                        flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                        task->request.state = 9;
                    }
                } else {
                    flags->unk54 = GAP800A97D0_STATUS_WRONG_CARD;
                    task->request.state = 9;
                }
            }
        } else {
            task->request.state = 9;
        }
        break;
    case 6:
        switch (findCardFile(task->request.chan, (char*)task->request.buffer)) {
        case 0:
            task->request.unkC = 0;
            task->request.state = 8;
            break;
        case 1:
            task->request.state = 7;
            break;
        case 2:
            task->request.state = 9;
            break;
        }
        break;
    case 7:
        chan = task->request.chan;
        result = CARDFreeBlocks(chan, &lbl_803C7838.cards[chan].byteNotUsed, &lbl_803C7838.cards[chan].filesNotUsed);
        if (result >= 0) {
            lbl_803C7838.cards[chan].freeBlocks = lbl_803C7838.cards[chan].byteNotUsed / lbl_803C7838.cards[chan].sectorSize;
            lbl_803C7838.cards[chan].userBlocks =
                (lbl_803C7838.cards[chan].memSize << 20) / 8 / lbl_803C7838.cards[chan].sectorSize - 5;
        }
        fn_800ACD64(result);
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            if (lbl_803C7838.cards[task->request.chan].filesNotUsed == 0) {
                task->request.unkC = 1;
            } else if (task->request.blocksNeeded > lbl_803C7838.cards[task->request.chan].freeBlocks) {
                task->request.unkC = 2;
            } else {
                task->request.unkC = 0;
            }
            task->request.state = 8;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 8:
        fn_800ACD64(CARDUnmount(task->request.chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            switch (task->request.unkC) {
            case 1:
                lbl_803C7838.unk54 = GAP800A97D0_STATUS_NOENT;
                break;
            case 2:
                lbl_803C7838.unk54 = GAP800A97D0_STATUS_INSSPACE;
                break;
            }
            task->request.state = 9;
            break;
        default:
            task->request.state = 9;
            break;
        }
        break;
    case 9:
        task->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800ABB14 size:0x4C
u16 fn_800ABB14(u8* data, s32 count) {
    u16 crc = 0xFFFF;
    while (--count >= 0) {
        crc = (crc << 8) ^ lbl_800E7800[(crc >> 8) ^ *data++];
    }
    return ~crc;
}

/* FAKEMATCH: fn_800ABB14 with its parameters swapped. The copy inlined into fn_800ABBD0 has the
   count in the lower register, which this order gives and an inlined fn_800ABB14 does not. */
static inline u16 checksumOf(s32 count, u8* data) {
    u16 crc = 0xFFFF;
    while (--count >= 0) {
        crc = (crc << 8) ^ lbl_800E7800[(crc >> 8) ^ *data++];
    }
    return ~crc;
}

// .text:0x800ABB60 size:0x70
void fn_800ABB60(void) {
    Gap800A97D0Flags* flags = &lbl_803C7838;
    s32 i;
    if (flags->unk55 == 7) {
        fn_800B0A14_removeQueue();
    } else {
        for (i = 0; i < 2; i++) {
            flags->cards[i].result = CARDProbeEx(i, &flags->cards[i].memSize, &flags->cards[i].sectorSize);
        }
    }
}

// .text:0x800ABBD0 size:0x374
// Card task queued by the load task fn_800AAA70 (its parent): opens the file, requires an icon
// and a comment, reads `size` bytes at the file's data offset into the parent's buffer
// (asynchronously when the slot byte is 1, tracking progress), verifies the checksum unless
// lbl_803CC160 bit 0 is set, and reports 1 (done) or 2 (failed) in the parent's unk10.
void fn_800ABBD0(void) {
    Gap800A97D0CardStat* stat = &lbl_802EF330;
    Gap800A97D0Queue* task = lbl_803CC1B8;
    Gap800A97D0LoadTask* parent = (Gap800A97D0LoadTask*)task->parent;
    Gap800A97D0SaveFile* file;
    s32 result;
    s32 size;

    switch (task->request.state) {
    case 0:
        result = CARDOpen(parent->chan, (char*)parent->name, &parent->fileInfo);
        if (result == 0) {
            parent->fileNo = parent->fileInfo.fileNo;
        } else {
            fn_800ACD64(result);
            lbl_803CC1B8->parent->unk10 = 2;
            fn_800B0A14_removeQueue();
            break;
        }
        result = CARDGetStatus(parent->chan, parent->fileNo, stat);
        if (result == 0) {
            if (stat->iconAddr == 0xFFFFFFFF || stat->commentAddr == 0xFFFFFFFF) {
                fn_800ACD64(CARD_RESULT_CANCELED);
                lbl_803C7838.unk54 = GAP800A97D0_STATUS_BAD_FILE;
                lbl_803CC1B8->parent->unk10 = 2;
                fn_800B0A14_removeQueue();
                break;
            }
        } else {
            fn_800ACD64(result);
            lbl_803CC1B8->parent->unk10 = 2;
            fn_800B0A14_removeQueue();
            break;
        }
        task->request.state++;
        break;
    case 1:
        lbl_803CC168 = CARDGetXferredBytes(parent->chan);
        if (parent->slot == 1) {
            result = CARDReadAsync(&parent->fileInfo, parent->buffer, parent->size, stat->offsetData, NULL);
            if (result < 0) {
                fn_800ACD64(result);
                CARDClose(&parent->fileInfo);
                lbl_803CC1B8->parent->unk10 = 2;
                fn_800B0A14_removeQueue();
                break;
            }
            task->request.state++;
        } else {
            result = CARDRead(&parent->fileInfo, parent->buffer, parent->size, stat->offsetData);
            CARDClose(&parent->fileInfo);
            if (result < 0) {
                fn_800ACD64(result);
                lbl_803CC1B8->parent->unk10 = 2;
                fn_800B0A14_removeQueue();
                break;
            }
            task->request.state += 2;
        }
        break;
    case 2:
        size = parent->size;
        lbl_803C7838.xferredBytes = CARDGetXferredBytes(parent->chan) - lbl_803CC168;
        lbl_803C7838.progress = lbl_803C7838.xferredBytes * 100 / size;
        if (lbl_803C7838.progress > 100) {
            lbl_803C7838.progress = 100;
        }
        fn_800ACD64(CARDGetResultCode(parent->chan));
        switch (lbl_803C7838.unk54) {
        case GAP800A97D0_STATUS_BUSY:
            break;
        case GAP800A97D0_STATUS_READY:
            CARDClose(&parent->fileInfo);
            task->request.state++;
            break;
        default:
            CARDClose(&parent->fileInfo);
            lbl_803CC1B8->parent->unk10 = 2;
            fn_800B0A14_removeQueue();
            break;
        }
        break;
    case 3:
        if (!(lbl_803CC160 & 1)) {
            file = parent->buffer;
            if (file->header.checksum != checksumOf(parent->size - sizeof(Gap800A97D0SaveFileHeader), file->data)) {
                lbl_803C7838.unk54 = GAP800A97D0_STATUS_BAD_FILE;
                task->parent->unk10 = 2;
                fn_800B0A14_removeQueue();
                break;
            }
        }
        task->request.state++;
        /* fallthrough */
    case 4:
        lbl_803CC1B8->parent->unk10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x800ABF44 size:0x5C4
void fn_800ABF44(void) {
    return;
}

// .text:0x800AC508 size:0x764
void fn_800AC508(void) {
    return;
}

// .text:0x800ACC6C size:0x68
// Number of 0x2000-byte blocks needed for `size + extra` bytes plus a per-kind overhead
// (kind 1: 0x1800, kind 2: 0xE00), rounded up.
s32 fn_800ACC6C(s32 kind, s32 size, s32 extra) {
    /* Non-matching: operand order of the two adds only. */
    s32 blocks;

    switch (kind) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 0x1800;
        break;
    case 2:
        kind = 0xE00;
        break;
    }
    extra += size;
    extra += kind; /* total bytes */
    blocks = extra / 0x2000;
    if (extra % 0x2000 != 0) {
        blocks++;
    }
    return blocks;
}

// .text:0x800ACCD4 size:0x14
void fn_800ACCD4(void) {
    lbl_803C7838.unk55 = 7;
}

// .text:0x800ACCE8 size:0x5C
void fn_800ACCE8(void) {
    memset((u8*)&lbl_803C7838, 0, sizeof(Gap800A97D0Flags));
    lbl_803C7838.unk54 = 0xF;
    lbl_803C7838.cards[1].result = lbl_803C7838.cards[0].result = -1;
    fn_800B0A5C_insertQueue(fn_800ABB60, 0xF0);
}

// .text:0x800ACD44 size:0x20
void fn_800ACD44(void) {
    CARDInit();
}

// .text:0x800ACD64 size:0x1B0
// Records a CARD result code and turns it into the card status the tasks and menus read
// (unk54). A name that is too long is a programming error and panics; codes it does not know
// leave the status unchanged.
void fn_800ACD64(s32 result) {
    lbl_803C7838.lastResult = result;
    switch (result) {
    case CARD_RESULT_READY:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_READY;
        break;
    case CARD_RESULT_BUSY:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_BUSY;
        break;
    case CARD_RESULT_NOCARD:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_NOCARD;
        break;
    case CARD_RESULT_BROKEN:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_BROKEN;
        break;
    case CARD_RESULT_ENCODING:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_ENCODING;
        break;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_FATAL_ERROR:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_IOERROR;
        break;
    case CARD_RESULT_WRONGDEVICE:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_WRONGDEVICE;
        break;
    case CARD_RESULT_NOENT:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_NOENT;
        break;
    case CARD_RESULT_INSSPACE:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_INSSPACE;
        break;
    case CARD_RESULT_EXIST:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_EXIST;
        break;
    case CARD_RESULT_NOPERM:
    case CARD_RESULT_LIMIT:
    case CARD_RESULT_CANCELED:
        if (lbl_803C7838.unk55 == 1) {
            lbl_803C7838.unk54 = GAP800A97D0_STATUS_9;
        } else if (lbl_803C7838.unk55 == 2) {
            lbl_803C7838.unk54 = GAP800A97D0_STATUS_A;
        }
        break;
    case CARD_RESULT_NOFILE:
        if (lbl_803C7838.unk55 == 1) {
            lbl_803C7838.unk54 = GAP800A97D0_STATUS_9;
        } else if (lbl_803C7838.unk55 == 2) {
            lbl_803C7838.unk54 = GAP800A97D0_STATUS_E;
        }
        break;
    case CARD_RESULT_NAMETOOLONG:
        OSPanic("mcard.c", 0xEC, "CARD_RESULT_NAMETOOLONG           \n");
        break;
    case GAP800A97D0_RESULT_BAD_SECTOR_SIZE:
        lbl_803C7838.unk54 = GAP800A97D0_STATUS_BAD_SECTOR_SIZE;
        break;
    }
}

// .text:0x800ACF14 size:0x20
void fn_800ACF14(Gap800A97D0Block* block) {
    s32 end = block[-1].addr;
    lbl_803C7898.end = end;
    lbl_803C7898.size = end - lbl_803C7898.start;
}

// .text:0x800ACF34 size:0x44
// Allocates `size` bytes (rounded up to 4) from the high end of the game's two-ended arena,
// aligned down to `alignment`; the 8-byte header before the block records the old end and the
// bytes taken.
Gap800A97D0Block* fn_800ACF34(s32 alignment, u32 size) {
    /* Non-matching: registers only. */
    s32 end = lbl_803C7898.end;
    s32 start = lbl_803C7898.start;
    Gap800A97D0Block* block = (Gap800A97D0Block*)(-alignment & (end - ((size + 3) & ~3)));
    s32 newEnd = (s32)(block - 1);

    block[-1].addr = end;
    block[-1].size = end - newEnd;
    lbl_803C7898.size = newEnd - start;
    lbl_803C7898.end = newEnd;
    return block;
}

// .text:0x800ACF78 size:0x38
// Resizes the most recent low-end block to `size` bytes (rounded up to 4) and moves the arena
// start to its new end.
void fn_800ACF78(Gap800A97D0Block* block, u32 size) {
    /* Non-matching: registers only. */
    s32 base = block[-1].addr;

    size = ((size + 3) & ~3) + ((s32)block - base);
    base += size; /* now the new arena start */
    lbl_803C7898.start = base;
    lbl_803C7898.size = lbl_803C7898.end - base;
    block[-1].size = size;
}

// .text:0x800ACFB0 size:0x20
void fn_800ACFB0(Gap800A97D0Block* block) {
    s32 start = block[-1].addr;
    lbl_803C7898.start = start;
    lbl_803C7898.size = lbl_803C7898.end - start;
}

// .text:0x800ACFD0 size:0x4C
// Allocates `size` bytes (rounded up to 4) from the low end of the game's two-ended arena at
// the next `alignment` boundary that leaves room for the 8-byte header (old start, bytes
// taken). Nothing checks that the two ends do not cross.
Gap800A97D0Block* _OSAllocFromHeap(s32 alignment, u32 size) {
    /* Non-matching: registers only. */
    s32 start;
    s32 end;
    s32 total;
    Gap800A97D0Block* block;

    size = (size + 3) & ~3;
    start = lbl_803C7898.start;
    end = lbl_803C7898.end;
    block = (Gap800A97D0Block*)(-alignment & (start + (alignment + 7)));
    total = (s32)block - start + size;
    block[-1].addr = start;
    size += (u32)block; /* now the new arena start */
    block[-1].size = total;
    lbl_803C7898.size = end - size;
    lbl_803C7898.start = size;
    return block;
}

// .text:0x800AD01C size:0x1C
void fn_800AD01C(s32 end) {
    lbl_803C7898.end = end;
    lbl_803C7898.size = end - lbl_803C7898.start;
}

// .text:0x800AD038 size:0x1C
void fn_800AD038(s32 start) {
    lbl_803C7898.start = start;
    lbl_803C7898.size = lbl_803C7898.end - start;
}

// .text:0x800AD054 size:0x1C
void fn_800AD054(s32 start, s32 end) {
    lbl_803C7898.start = start;
    lbl_803C7898.end = end;
    lbl_803C7898.size = end - start;
}

// .text:0x800AD070 size:0x420
void fn_800AD070(void) {
    return;
}

// .text:0x800AD490 size:0x70
// Movie state word: 0xC0000000 for no movie, 4 when flag 4 is set, the disc error (0xA0000000
// for -1, otherwise the code with the top bit) or the low flags.
u32 fn_800AD490(Gap800A97D0Movie* movie) {
    if (movie == NULL) {
        return 0xC0000000;
    }
    if (movie->flags & 4) {
        return 4;
    }
    switch (lbl_803C6CF8.error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return lbl_803C6CF8.error | 0x80000000;
    }
    if (movie->flags & 2) {
        return movie->flags & 0x12;
    }
    if (movie->flags & 1) {
        return 1;
    }
    return 0;
}

// .text:0x800AD500 size:0x1BC
// Lays a movie's work memory out in `memory` (fn_800AD6BC gives the size): the decoder's work
// area, two cleared frame textures, the unk28 and unk30 buffers, 28 cleared read-buffer blocks
// and six plane buffers, each rounded up to 32 bytes.
void fn_800AD500(Gap800A97D0Movie* movie, u8* memory) {
    /* Non-matching: one register only. The target forms the read size in r5 (the register the
       unk30 load used); this build uses r4. A stepped local, compound assignments, a round-up
       inline and computing it first in statement order are no closer. */
    u32 pixels;
    u16 width = movie->video.width;
    u16 height = movie->video.height;
    u8 unk8 = movie->video.format;
    u8 unk9 = movie->video.flags;
    u32 readSize = (GAP800A97D0_ALIGN32(movie->unk30) + lbl_803CBAE4 - 1) / lbl_803CBAE4 * lbl_803CBAE4 * 0x1C;
    u32 textureSize;
    u32 planeSize;
    u32 planes;

    pixels = width * height;
    textureSize = pixels << (movie->unk1B8 + 1);
    fn_800E4B90(&movie->video);
    movie->textures[0] = memory + GAP800A97D0_ALIGN32(fn_800E4B1C(&movie->video));
    textureSize = GAP800A97D0_ALIGN32(textureSize);
    movie->textures[1] = movie->textures[0] + textureSize;
    memset(movie->textures[0], 0, textureSize * 2);
    GXInitTexObj(&lbl_803C78A4, movie->textures[0], width, height, lbl_803CBAD8[movie->unk1B8], 0, 0, 0);
    movie->unk174 = 0;
    movie->unk164 = movie->textures[1] + textureSize;
    movie->unk168 = movie->unk164 + GAP800A97D0_ALIGN32(movie->unk28);
    memset(movie->unk168, 0, readSize);
    planes = unk8 * unk9;
    movie->unkD0 = movie->unkE8 = movie->readBuffers = movie->unk168 + GAP800A97D0_ALIGN32(movie->unk30);
    movie->unk158 = movie->unk160 = movie->readBuffers;
    movie->unkD4 = movie->unkEC = movie->unk15C = movie->planes[0].data = movie->readBuffers + readSize;
    planeSize = GAP800A97D0_ALIGN32(pixels * (planes + 2) / planes);
    movie->planes[1].data = movie->planes[0].data + planeSize;
    movie->planes[2].data = movie->planes[1].data + planeSize;
    movie->planes[3].data = movie->planes[2].data + planeSize;
    movie->planes[4].data = movie->planes[3].data + planeSize;
    movie->planes[5].data = movie->planes[4].data + planeSize;
}

// .text:0x800AD6BC size:0xC4
// Bytes of work memory a movie needs (fn_800AD500 lays the same buffers out): two frame
// textures, the unk28 and unk30 buffers, 28 read-buffer copies of unk30 rounded to the block
// size, six plane buffers and the decoder's own work area, each rounded up to 32 bytes.
u32 fn_800AD6BC(Gap800A97D0Movie* movie) {
    /* Non-matching: registers and schedule only (same operations; the target keeps the movie
       pointer in r9 and forms `planes + 2` before the shift count). Locals for the read / texture /
       plane sizes, width / height / unk8 / unk9 locals and a single expression are no closer. */
    u32 planes = movie->video.format * movie->video.flags;
    u32 pixels = movie->video.width * movie->video.height;
    u32 size;

    size = GAP800A97D0_ALIGN32(movie->unk28);
    size += GAP800A97D0_ALIGN32(pixels << (movie->unk1B8 + 1)) * 2;
    size += GAP800A97D0_ALIGN32(movie->unk30);
    size += (GAP800A97D0_ALIGN32(movie->unk30) + lbl_803CBAE4 - 1) / lbl_803CBAE4 * lbl_803CBAE4 * 0x1C;
    size += GAP800A97D0_ALIGN32(pixels * (planes + 2) / planes) * 6;
    size += GAP800A97D0_ALIGN32(fn_800E4B1C(&movie->video));
    return size;
}
