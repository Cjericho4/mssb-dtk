/* fn_800A77A0 (gap_800A6870.c, .text:0x800A77A0 size:0x2E0): this body reported MATCH on
   2026-11-28 but was NOT committed, because gap_800A6870 was handed to the astra-batch2 branch
   mid-session. It is a candidate for whoever owns that unit: it replaces the `return NULL;` stub
   and needs the header changes in the diff at the bottom; rebuild and re-check before use.

   What mattered:
   - no local base pointers: use lbl_803C6CF8.x / gDataDecompressorValues.x directly, the
     compiler hoists &thread / &semaphore itself (r29, r27, r28);
   - declaration order done, cursor, length; statement order running -= pending; cursor = ...;
     readCursor = cursor + pending; done = fileSize - running;
   - the chunk size is `(running >= 0x8000) ? 0x8000 : running` (constant arm first): that gives
     `cmpw r0, r25; blt set; b end; set: mr r25, r0`. The `<` ternary, if/else and inline-min
     forms all give `bge`. */

// Reader thread: each time it is resumed it accounts for the chunk that just arrived (wakes the
// decompressor in states 0 and 3, sends the chunk to ARAM in state 2), then, while bytes remain,
// requests the next chunk of up to 0x8000 bytes from disc (states 0 to 2) or from ARAM
// (state 3). Closes the file when nothing is left. Never returns.
void* fn_800A77A0(void* param) {
    s32 done;
    u32 cursor;
    s32 length;

    for (;;) {
        OSSuspendThread(&lbl_803C6CF8.thread);
        lbl_803C6CF8.running -= lbl_803C6CF8.pending;
        cursor = lbl_803C6CF8.readCursor;
        lbl_803C6CF8.readCursor = cursor + lbl_803C6CF8.pending;
        done = lbl_803C6CF8.fileSize - lbl_803C6CF8.running;
        switch (lbl_803C6CF8.state3) {
            case 0:
            case 3:
                gDataDecompressorValues.unk360++;
                if (lbl_803C6CF8.readCursor == gDataDecompressorValues.unk354) {
                    lbl_803C6CF8.readCursor = lbl_803C6CF8.start;
                }
                if (OSIsThreadSuspended(&gDataDecompressorValues.thread) == 1) {
                    OSResumeThread(&gDataDecompressorValues.thread);
                }
                break;
            case 2:
                DCFlushRange((void*)cursor, (lbl_803C6CF8.pending + 0x1F) & ~0x1F);
                ARQPostRequest(&lbl_803C6CF8.requests[lbl_803C6CF8.requestIndex], 2000, 0, 0, cursor, lbl_803C6CF8.aramAddress,
                               (lbl_803C6CF8.pending + 0x1F) & ~0x1F, (void (*)(u32))fn_800A6890);
                if (lbl_803C6CF8.readCursor == lbl_803C6CF8.unk6BC) {
                    lbl_803C6CF8.readCursor = lbl_803C6CF8.start;
                }
                lbl_803C6CF8.requestIndex = (lbl_803C6CF8.requestIndex + 1) % 4;
                lbl_803C6CF8.aramAddress += (lbl_803C6CF8.pending + 0x1F) & ~0x1F;
                break;
        }
        if (lbl_803C6CF8.running == 0) {
            if (lbl_803C6CF8.state3 == 1 || lbl_803C6CF8.state3 == 4) {
                lbl_803C6CF8.stateWord = 1;
            }
            DVDClose((Gap800A6870StreamFile*)lbl_803C6CF8.block);
            continue;
        }
        length = (lbl_803C6CF8.running >= 0x8000) ? 0x8000 : lbl_803C6CF8.running;
        switch (lbl_803C6CF8.state3) {
            case 0:
                OSWaitSemaphore(&gDataDecompressorValues.semaphore);
            case 1:
                lbl_803C6CF8.pending = length;
                DVDReadAsyncPrio(lbl_803C6CF8.block, (void*)lbl_803C6CF8.readCursor, length, lbl_803C6CF8.fileOffset + done,
                                 (void (*)(s32, struct Gap800A6870CommandBlock*))fn_800A7A80, 2);
                break;
            case 2:
                OSWaitSemaphore(&lbl_803C6CF8.semaphore);
                lbl_803C6CF8.pending = length;
                DVDReadAsyncPrio(lbl_803C6CF8.block, (void*)lbl_803C6CF8.readCursor, length, lbl_803C6CF8.fileOffset + done,
                                 (void (*)(s32, struct Gap800A6870CommandBlock*))fn_800A7A80, 2);
                break;
            case 3:
                OSWaitSemaphore(&gDataDecompressorValues.semaphore);
                lbl_803C6CF8.pending = length;
                DCInvalidateRange((void*)lbl_803C6CF8.readCursor, length);
                ARQPostRequest(&lbl_803C6CF8.requests[lbl_803C6CF8.requestIndex], 2000, 1, 0, lbl_803C6CF8.aramAddress,
                               lbl_803C6CF8.readCursor, (lbl_803C6CF8.pending + 0x1F) & ~0x1F, (void (*)(u32))fn_800A68D4);
                lbl_803C6CF8.requestIndex = (lbl_803C6CF8.requestIndex + 1) % 4;
                lbl_803C6CF8.aramAddress += (lbl_803C6CF8.pending + 0x1F) & ~0x1F;
                break;
        }
    }
}


/* Header changes (include/Unknown/gap_800A6870.h):

diff --git a/include/Unknown/gap_800A6870.h b/include/Unknown/gap_800A6870.h
index 3bd08f6e..fba2cca8 100644
--- a/include/Unknown/gap_800A6870.h
+++ b/include/Unknown/gap_800A6870.h
@@ -51,11 +51,17 @@ typedef struct Gap800A6870Source {
     /* 0x08 * / s32 offset; /* from the start of the file * /
     /* 0x0C * / u32 size;
 } Gap800A6870Source;
+typedef struct Gap800A6870ARQRequest { u8 _pad0[0x20]; } Gap800A6870ARQRequest; /* ARQRequest * /
 typedef struct Gap800A6870Load {
     Gap800A6870Thread loadThread; /* 0x0, runs fn_800A6900 * /
     Gap800A6870Thread thread; /* 0x318, runs fn_800A77A0 * /
     Gap800A6870Semaphore semaphore; /* 0x630 * /
-    u8 _pad63C[0x90];
+    /* 0x63C * / Gap800A6870ARQRequest requests[4]; /* used in turn for the ARAM transfers * /
+    /* 0x6BC * / u32 unk6BC;      /* state 2: the read cursor wraps to `start` when it gets here * /
+    /* 0x6C0 * / u32 aramAddress; /* where the next ARAM transfer reads or writes * /
+    u8 _pad6C4[0x4];
+    /* 0x6C8 * / u8 requestIndex; /* next entry of `requests` * /
+    u8 _pad6C9[0x3];
     /* 0x6CC * / struct Gap800A6870Unk8010F420* unk_0x6CC;
     /* 0x6D0 * / s32 unk6D0;
     u8 _pad6D4[0x4];
@@ -89,9 +95,14 @@ typedef struct Gap800A6870Load {
 extern Gap800A6870Load lbl_803C6CF8;
 typedef struct Gap800A6870Decompressor {
     Gap800A6870Thread thread; /* 0x0 * /
-    u8 _pad318[0x44];
+    u8 _pad318[0x8];
+    /* 0x320 * / Gap800A6870Semaphore semaphore; /* fn_800A77A0 waits on it before each read * /
+    u8 _pad32C[0x28];
+    /* 0x354 * / u32 unk354; /* the loader's read cursor wraps to its `start` when it gets here * /
+    u8 _pad358[0x4];
     u8* buffer; /* 0x35C * /
-    u8 _pad360[0x8];
+    /* 0x360 * / u8 unk360;  /* counts the chunks fn_800A77A0 has delivered * /
+    u8 _pad361[0x7];
 } Gap800A6870Decompressor;
 extern Gap800A6870Decompressor gDataDecompressorValues;
 void OSCancelThread(Gap800A6870Thread* thread);
@@ -148,6 +159,13 @@ void fn_800A7670(s32 result, struct Gap800A6870CommandBlock* block);
 BOOL DVDCancelAsync(struct Gap800A6870CommandBlock* block, void (*callback)(s32 result, struct Gap800A6870CommandBlock* block));
 void ARQRemoveOwnerRequest(u32 owner);
 void fn_800A76BC(void);
+s32 OSSuspendThread(Gap800A6870Thread* thread);
+BOOL OSIsThreadSuspended(Gap800A6870Thread* thread);
+s32 OSWaitSemaphore(Gap800A6870Semaphore* semaphore);
+void DCFlushRange(void* addr, u32 numBytes);
+void DCInvalidateRange(void* addr, u32 numBytes);
+void ARQPostRequest(Gap800A6870ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest,
+                    u32 length, void (*callback)(u32 request));
 void* fn_800A77A0(void* param);
 void fn_800A7A80(s32 result);
 void fn_800A7AD4(void);

*/
