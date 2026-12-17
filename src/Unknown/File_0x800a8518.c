#include "Unknown/File_0x800a8cbc.h"
#include "Unknown/File_0x800a7544.h"
#include "Unknown/File_0x800a7568.h"
#include "Dolphin/OS/OSInterrupt.h"
#include "Dolphin/ai.h"

// 0x800A8518-0x800A94C4: the jukebox / DVD-stream TU, one unit by its .sbss
// (docs/splits.md, 2026-11-21): the former File_0x800a8cbc.c (LoadFile) plus
// fn_800A8518 ... fn_800A94A8, which have no C yet.

/* Commands taken by jukeboxCmd (the public entry). */
enum {
    JUKEBOX_CMD_PLAY = 1,
    JUKEBOX_CMD_PAUSE = 2,
    JUKEBOX_CMD_STOP = 3,
    JUKEBOX_CMD_NEXT = 4,
    JUKEBOX_CMD_PREVIOUS = 5,
};

/* Transport commands of fn_800A88D8. */
enum {
    JUKEBOX_TRANSPORT_STOP = 0,
    JUKEBOX_TRANSPORT_PLAY = 1,
    JUKEBOX_TRANSPORT_PAUSE = 2,
    JUKEBOX_TRANSPORT_PREPARE_PAUSED = 4,
};

/* What happens when a track ends (lbl_803CC140). */
enum {
    JUKEBOX_MODE_STOP_AT_END,
    JUKEBOX_MODE_LOOP_LIST,
    JUKEBOX_MODE_REPEAT_TRACK,
};

enum {
    JUKEBOX_STATE_STOPPED,
    JUKEBOX_STATE_PLAYING,
    JUKEBOX_STATE_PAUSED,
    JUKEBOX_STATE_BUSY,
};

LoadFileNode* lbl_803CC154;
LoadFileNode* jukeboxQueueHead;
LoadFileNode* lbl_803CC14C;
volatile u32 lbl_803CC148;
volatile u32 lbl_803CC144;
volatile u32 lbl_803CC140;
volatile s32 lbl_803CC13C;
u32 lbl_803CC138;
u8 lbl_803CC135;
u8 lbl_803CC134;
u32 lbl_803CC130;
volatile u32 lbl_803CC12C;
u32 lbl_803CC128;
extern DVDCommandBlock lbl_802EF140;
extern DVDCommandBlock lbl_802EF170;
extern DVDCommandBlock lbl_802EF1A0;
extern DVDCommandBlock lbl_802EF1D0;
extern DVDCommandBlock lbl_802EF200;
extern DVDCommandBlock lbl_802EF230;
extern DVDCommandBlock lbl_802EF260;
extern DVDCommandBlock lbl_802EF290;

BOOL fn_800A750C(char** path, DVDFileInfo* fileInfo);
BOOL DVDPrepareStreamAsync(DVDFileInfo* fileInfo, u32 length, u32 offset, void (*callback)(s32, DVDFileInfo*));
BOOL DVDStopStreamAtEndAsync(DVDCommandBlock* block, DVDCBCallback callback);
BOOL DVDGetStreamErrorStatusAsync(DVDCommandBlock* block, DVDCBCallback callback);
BOOL DVDGetStreamPlayAddrAsync(DVDCommandBlock* block, DVDCBCallback callback);

void fn_800A88D8(u32 cmd);
void fn_800A8FDC(s32 result, DVDCommandBlock* block);
void fn_800A9034(s32 result, DVDCommandBlock* block);
void fn_800A908C(s32 result, DVDCommandBlock* block);
void fn_800A90E4(s32 result, DVDCommandBlock* block);
void fn_800A9168(u32 count);
void fn_800A91B0(s32 result, DVDCommandBlock* block);
void fn_800A93AC(s32 result, DVDFileInfo* fileInfo);
void fn_800A9424(s32 result, DVDFileInfo* fileInfo);
void fn_800A94A8(s32 result, DVDCommandBlock* block);


static inline BOOL jukeboxStep(s32 cmd) {
    LoadFileNode* node = lbl_803CC154;
    BOOL enabled;

    if (node != NULL) {
        if (lbl_803CC148 == JUKEBOX_STATE_BUSY) {
            return FALSE;
        }
        switch (cmd) {
        case JUKEBOX_CMD_PLAY:
            fn_800A88D8(JUKEBOX_TRANSPORT_PLAY);
            break;
        case JUKEBOX_CMD_PAUSE:
            fn_800A88D8(JUKEBOX_TRANSPORT_PAUSE);
            break;
        case JUKEBOX_CMD_STOP:
            fn_800A88D8(JUKEBOX_TRANSPORT_STOP);
            break;
        case JUKEBOX_CMD_NEXT:
            if (lbl_803CC148 != JUKEBOX_STATE_BUSY && node != NULL) {
                lbl_803CC144 = lbl_803CC148;
                lbl_803CC148 = JUKEBOX_STATE_BUSY;
                if (lbl_803CC144 == JUKEBOX_STATE_PLAYING) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF170, fn_800A9034);
                } else {
                    enabled = OSDisableInterrupts();
                    node = lbl_803CC154;
                    if (node != NULL && node->next != NULL) {
                        lbl_803CC154 = node->next;
                    }
                    OSRestoreInterrupts(enabled);
                    lbl_803CC148 = lbl_803CC144;
                }
            }
            break;
        case JUKEBOX_CMD_PREVIOUS:
            if (lbl_803CC148 != JUKEBOX_STATE_BUSY && node != NULL) {
                lbl_803CC144 = lbl_803CC148;
                lbl_803CC148 = JUKEBOX_STATE_BUSY;
                if (lbl_803CC144 == JUKEBOX_STATE_PLAYING) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF140, fn_800A8FDC);
                } else {
                    enabled = OSDisableInterrupts();
                    node = lbl_803CC154;
                    if (node != NULL && node->prev != NULL) {
                        lbl_803CC154 = node->prev;
                    }
                    OSRestoreInterrupts(enabled);
                    lbl_803CC148 = lbl_803CC144;
                }
            }
            break;
        }
    }
    return TRUE;
}

BOOL fn_800A8518(s32 cmd) {
    return jukeboxStep(cmd);
}

void jukeboxCmd(u32 cmd) {
    while (!jukeboxStep(cmd)) {
    }
}

u16 fn_800A8864(void) {
    return (lbl_803CC135 << 8) | lbl_803CC134;
}

void fn_800A8878(u8 left, u8 right) {
    *(volatile u8*)&lbl_803CC135 = left;
    *(volatile u8*)&lbl_803CC134 = right;
    if (lbl_803CC148 == JUKEBOX_STATE_PLAYING) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

LoadFileNode* fn_800A88C0(void) {
    return lbl_803CC154;
}

u32 fn_800A88C8(void) {
    return lbl_803CC148;
}

u32 fn_800A88D0(void) {
    return lbl_803CC140;
}

void fn_800A88D8(u32 cmd) {
    LoadFileNode* node;

    if (lbl_803CC148 == cmd || lbl_803CC148 == JUKEBOX_STATE_BUSY) {
        return;
    }
    switch (cmd) {
    case JUKEBOX_TRANSPORT_STOP:
        if (lbl_803CC154 != NULL) {
            lbl_803CC148 = JUKEBOX_STATE_BUSY;
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            DVDCancelStreamAsync(&lbl_802EF1A0, fn_800A908C);
        }
        break;
    case JUKEBOX_TRANSPORT_PLAY:
        if (lbl_803CC148 == JUKEBOX_STATE_PAUSED) {
            AISetStreamVolLeft(lbl_803CC135);
            AISetStreamVolRight(lbl_803CC134);
            AIResetStreamSampleCount();
            AISetStreamTrigger(lbl_803CC138);
            AISetStreamPlayState(1);
            node = lbl_803CC154;
            lbl_803CC148 = JUKEBOX_STATE_PLAYING;
            if (node != NULL && node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PLAYING)) {
                node->callback(node->flags & JUKEBOX_EVENT_PLAYING);
            }
        } else {
            node = lbl_803CC154;
            if (node != NULL) {
                lbl_803CC148 = JUKEBOX_STATE_BUSY;
                DVDPrepareStreamAsync(&node->fileInfo, 0, 0, fn_800A9424);
            } else {
                lbl_803CC148 = JUKEBOX_STATE_PLAYING;
            }
        }
        lbl_803CC12C = 0;
        break;
    case JUKEBOX_TRANSPORT_PREPARE_PAUSED:
        if (lbl_803CC148 == JUKEBOX_STATE_STOPPED) {
            node = lbl_803CC154;
            if (node != NULL) {
                lbl_803CC148 = JUKEBOX_STATE_BUSY;
                DVDPrepareStreamAsync(&node->fileInfo, 0, 0, fn_800A93AC);
            }
            lbl_803CC12C = 0;
        }
        break;
    case JUKEBOX_TRANSPORT_PAUSE:
        AISetStreamPlayState(0);
        if (lbl_803CC148 == JUKEBOX_STATE_PLAYING) {
            lbl_803CC148 = JUKEBOX_STATE_PAUSED;
        }
        node = lbl_803CC154;
        if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PAUSED)) {
            node->callback(node->flags & JUKEBOX_EVENT_PAUSED);
        }
        break;
    }
}

void fn_800A8AB0(u32 mode) {
    lbl_803CC140 = mode;
}

void fn_800A8AB8(u32 callback) {
    LoadFileNode* node;

    if (lbl_803CC148 != JUKEBOX_STATE_BUSY) {
        u32 prev = lbl_803CC148;

        lbl_803CC128 = callback;
        lbl_803CC148 = JUKEBOX_STATE_BUSY;
        if (prev == JUKEBOX_STATE_PLAYING) {
            DVDCancelStreamAsync(&lbl_802EF1D0, fn_800A90E4);
        } else {
            AISetStreamPlayState(0);
            for (node = jukeboxQueueHead; node != NULL; node = node->next) {
                DVDClose(&node->fileInfo);
            }
            jukeboxQueueHead = NULL;
            lbl_803CC14C = NULL;
            lbl_803CC154 = NULL;
            lbl_803CC148 = JUKEBOX_STATE_STOPPED;
            if (lbl_803CC128 != 0) {
                ((void (*)(void))lbl_803CC128)();
                lbl_803CC128 = 0;
            }
            lbl_803CC148 = JUKEBOX_STATE_STOPPED;
            lbl_803CC130 = 0;
        }
    }
}

s32 fn_800A8B78(LoadFileNode* node) {
    LoadFileNode* next;
    LoadFileNode* prev;
    BOOL enabled;

    if (node == lbl_803CC154) {
        return 2;
    }
    enabled = OSDisableInterrupts();
    DVDClose(&node->fileInfo);
    if (node == jukeboxQueueHead && node == lbl_803CC14C) {
        jukeboxQueueHead = NULL;
        lbl_803CC14C = NULL;
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (node == jukeboxQueueHead) {
        next = node->next;
        jukeboxQueueHead = next;
        next->prev = NULL;
        if (lbl_803CC140 == JUKEBOX_MODE_LOOP_LIST) {
            lbl_803CC14C->next = jukeboxQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (node == lbl_803CC14C) {
        prev = node->prev;
        lbl_803CC14C = prev;
        prev->next = NULL;
        if (lbl_803CC140 == JUKEBOX_MODE_LOOP_LIST) {
            lbl_803CC14C->next = jukeboxQueueHead;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (node->prev != NULL && node->next != NULL) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

s32 LoadFile(char** path, LoadFileNode* node, u32 flags, LoadFileCallback callback, u32 checkQueued) {
    s32 savedEntryNum;
    BOOL startStream;
    BOOL enabled;
    LoadFileNode* it;

    if ((checkQueued & 1) && jukeboxQueueHead != NULL) {
        for (it = jukeboxQueueHead; it != NULL; it = it->next) {
            if (it == node) {
                return 0x100;
            }
        }
    }

    startStream = FALSE;
    savedEntryNum = lbl_803C6CF8.entryNum;
    lbl_803C6CF8.entryNum = ConvertPathToEntryNum(path);
    if (!fn_800A750C(path, &node->fileInfo)) {
        return 1;
    }
    lbl_803C6CF8.entryNum = savedEntryNum;

    enabled = OSDisableInterrupts();
    node->path = path;
    node->flags = flags;
    node->callback = callback;
    if (jukeboxQueueHead == NULL) {
        jukeboxQueueHead = node;
        lbl_803CC14C = node;
        node->prev = NULL;
        node->next = NULL;
        if (lbl_803CC148 == JUKEBOX_STATE_PLAYING) {
            startStream = TRUE;
        }
    } else {
        lbl_803CC14C->next = node;
        node->prev = lbl_803CC14C;
        lbl_803CC154 = node;
        node->next = NULL;
    }
    if (lbl_803CC154 == NULL) {
        lbl_803CC154 = node;
    }
    OSRestoreInterrupts(enabled);

    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_QUEUED)) {
        node->callback(node->flags & JUKEBOX_EVENT_QUEUED);
    }

    if (startStream) {
        lbl_803CC148 = JUKEBOX_STATE_BUSY;
        DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
    }
    return 0;
}

s32 fn_800A8E30(char** path, LoadFileNode* node, u32 flags, LoadFileCallback callback) {
    BOOL startStream = FALSE;
    s32 savedEntryNum;
    BOOL enabled;

    savedEntryNum = lbl_803C6CF8.entryNum;
    lbl_803C6CF8.entryNum = ConvertPathToEntryNum(path);
    if (!fn_800A750C(path, &node->fileInfo)) {
        return 1;
    }
    lbl_803C6CF8.entryNum = savedEntryNum;

    enabled = OSDisableInterrupts();
    node->path = path;
    node->flags = flags;
    node->callback = callback;
    if (jukeboxQueueHead == NULL) {
        jukeboxQueueHead = node;
        lbl_803CC14C = node;
        node->prev = NULL;
        node->next = NULL;
        if (lbl_803CC148 == JUKEBOX_STATE_PLAYING) {
            startStream = TRUE;
        }
    } else {
        lbl_803CC14C->next = node;
        node->prev = lbl_803CC14C;
        lbl_803CC154 = node;
        node->next = NULL;
    }
    if (lbl_803CC154 == NULL) {
        lbl_803CC154 = node;
    }
    OSRestoreInterrupts(enabled);

    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_QUEUED)) {
        node->callback(node->flags & JUKEBOX_EVENT_QUEUED);
    }

    if (startStream) {
        lbl_803CC148 = JUKEBOX_STATE_BUSY;
        DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
    }
    return 0;
}

void jukeboxStop(void) {
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
    lbl_803CC140 = JUKEBOX_MODE_STOP_AT_END;
    lbl_803CC13C = 0;
    lbl_803CC138 = 0x2EE0;
    lbl_803CC135 = 0xFF;
    lbl_803CC154 = NULL;
    jukeboxQueueHead = NULL;
    lbl_803CC14C = NULL;
    lbl_803CC134 = 0xFF;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(fn_800A9168);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

void fn_800A8FDC(s32 result, DVDCommandBlock* block) {
    LoadFileNode* node;
    BOOL enabled;

    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    node = lbl_803CC154;
    if (node != NULL && node->prev != NULL) {
        lbl_803CC154 = node->prev;
    }
    OSRestoreInterrupts(enabled);
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
    fn_800A88D8(lbl_803CC144);
}

void fn_800A9034(s32 result, DVDCommandBlock* block) {
    LoadFileNode* node;
    BOOL enabled;

    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    node = lbl_803CC154;
    if (node != NULL && node->next != NULL) {
        lbl_803CC154 = node->next;
    }
    OSRestoreInterrupts(enabled);
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
    fn_800A88D8(lbl_803CC144);
}

void fn_800A908C(s32 result, DVDCommandBlock* block) {
    LoadFileNode* node;

    AISetStreamPlayState(0);
    node = lbl_803CC154;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_STOPPED)) {
        node->callback(node->flags & JUKEBOX_EVENT_STOPPED);
    }
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
}

void fn_800A90E4(s32 result, DVDCommandBlock* block) {
    LoadFileNode* node;

    AISetStreamPlayState(0);
    for (node = jukeboxQueueHead; node != NULL; node = node->next) {
        DVDClose(&node->fileInfo);
    }
    jukeboxQueueHead = NULL;
    lbl_803CC14C = NULL;
    lbl_803CC154 = NULL;
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
    if (lbl_803CC128 != 0) {
        ((void (*)(void))lbl_803CC128)();
        lbl_803CC128 = 0;
    }
    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
    lbl_803CC130 = 0;
}

void fn_800A9168(u32 count) {
    AISetStreamTrigger(count + lbl_803CC138);
    if (lbl_803CC154 != NULL) {
        DVDGetStreamPlayAddrAsync(&lbl_802EF200, fn_800A91B0);
    }
}

void fn_800A91B0(s32 result, DVDCommandBlock* block) {
    LoadFileNode* node;

    lbl_803CC13C = result;
    if (lbl_803CC12C != 0) {
        node = lbl_803CC154;
        lbl_803CC12C = 0;
        if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_READY)) {
            node->callback(node->flags & JUKEBOX_EVENT_READY);
        }
        lbl_803CC148 = JUKEBOX_STATE_BUSY;
        switch (lbl_803CC140) {
        case JUKEBOX_MODE_STOP_AT_END:
            node = lbl_803CC154;
            if (node != NULL) {
                if (node->next != NULL) {
                    lbl_803CC154 = node->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
                } else {
                    lbl_803CC154 = jukeboxQueueHead;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    lbl_803CC148 = JUKEBOX_STATE_STOPPED;
                }
            }
            break;
        case JUKEBOX_MODE_LOOP_LIST:
            node = lbl_803CC154;
            if (node != NULL) {
                if (node->next != NULL) {
                    lbl_803CC154 = node->next;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
                } else {
                    lbl_803CC154 = jukeboxQueueHead;
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    AISetStreamPlayState(0);
                    DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
                }
            }
            break;
        case JUKEBOX_MODE_REPEAT_TRACK:
            if (lbl_803CC154 != NULL) {
                AISetStreamVolLeft(0);
                AISetStreamVolRight(0);
                AISetStreamPlayState(0);
                DVDPrepareStreamAsync(&lbl_803CC154->fileInfo, 0, 0, fn_800A9424);
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(&lbl_802EF230, fn_800A94A8);
    }
}

void fn_800A93AC(s32 result, DVDFileInfo* fileInfo) {
    LoadFileNode* node;

    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDStopStreamAtEndAsync(&lbl_802EF260, NULL);
    node = lbl_803CC154;
    lbl_803CC148 = JUKEBOX_STATE_PAUSED;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PREPARED)) {
        node->callback(node->flags & JUKEBOX_EVENT_PREPARED);
    }
}

void fn_800A9424(s32 result, DVDFileInfo* fileInfo) {
    LoadFileNode* node;

    AISetStreamVolLeft(lbl_803CC135);
    AISetStreamVolRight(lbl_803CC134);
    AIResetStreamSampleCount();
    AISetStreamTrigger(lbl_803CC138);
    AISetStreamPlayState(1);
    DVDStopStreamAtEndAsync(&lbl_802EF290, NULL);
    node = lbl_803CC154;
    lbl_803CC148 = JUKEBOX_STATE_PLAYING;
    if (node != NULL && node->callback != NULL && (node->flags & JUKEBOX_EVENT_PLAYING)) {
        node->callback(node->flags & JUKEBOX_EVENT_PLAYING);
    }
}

void fn_800A94A8(s32 result, DVDCommandBlock* block) {
    if ((u8)result != 0) {
        return;
    }
    lbl_803CC12C = 1;
    lbl_803CC13C = 0;
}

DVDCommandBlock lbl_802EF290;
DVDCommandBlock lbl_802EF260;
DVDCommandBlock lbl_802EF230;
DVDCommandBlock lbl_802EF200;
DVDCommandBlock lbl_802EF1D0;
DVDCommandBlock lbl_802EF1A0;
DVDCommandBlock lbl_802EF170;
DVDCommandBlock lbl_802EF140;
