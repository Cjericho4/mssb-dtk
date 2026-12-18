#include "main/file/dvd_cancel_callback2.h"
#include "main/file/dvd_cancel.h"
#include "main/system/memory_stack.h"

void cancelReadCallback2(s32 result, DVDCommandBlock* block) {
    lbl_803C6CF8.cancel.cancelRequested = 1;
    if (lbl_803C6CF8.pendingBlock != NULL) {
        freeAlignedMemoryBlock(lbl_803C6CF8.pendingBlock);
        lbl_803C6CF8.pendingBlock = NULL;
    }
}
