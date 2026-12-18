#include "file/dvd_cancel_callback1.h"
#include "file/disk_read.h"
#include "file/dvd_cancel.h"
#include "system/memory_stack.h"

void cancelReadCallback1(s32 result, DVDCommandBlock* block) {
    OSCancelThread(&gDataDecompressorValues.t);
    StartThreadForReadingFromDisk();
    lbl_803C6CF8.cancel.cancelRequested = 1;
    if (gDataDecompressorValues.pendingBlock != NULL) {
        unkLoadingCleanupRelated(gDataDecompressorValues.pendingBlock);
        gDataDecompressorValues.pendingBlock = NULL;
    }
    if (lbl_803C6CF8.pendingBlock != NULL) {
        unkLoadingCleanupRelated(lbl_803C6CF8.pendingBlock);
        lbl_803C6CF8.pendingBlock = NULL;
    }
}
