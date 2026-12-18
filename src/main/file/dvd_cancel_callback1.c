#include "main/file/dvd_cancel_callback1.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"

void cancelReadCallback1(s32 result, DVDCommandBlock* block) {
    OSCancelThread(&gDataDecompressorValues.t);
    StartThreadForReadingFromDisk();
    lbl_803C6CF8.cancel.cancelRequested = 1;
    if (gDataDecompressorValues.pendingBlock != NULL) {
        freeAlignedMemoryBlock(gDataDecompressorValues.pendingBlock);
        gDataDecompressorValues.pendingBlock = NULL;
    }
    if (lbl_803C6CF8.pendingBlock != NULL) {
        freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
        lbl_803C6CF8.pendingBlock = NULL;
    }
}
