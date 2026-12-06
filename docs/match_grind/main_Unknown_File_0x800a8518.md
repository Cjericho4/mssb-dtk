# main/Unknown/File_0x800a8518

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 9.27% -> 99.06% (first pass) -> 100% (second pass).  Sections: .text 100%, .sbss 100% (all 13 objects defined in C, in reverse address order so the link order matches).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_800A8518 | 412 / 412 | 0 | 100 | matched |
| jukeboxCmd | 432 / 432 | 0 | 100 | matched |
| fn_800A8864 | 20 / 20 | 0 | 100 | matched |
| fn_800A8878 | 72 / 72 | 0 | 100 | matched |
| fn_800A88C0 / 88C8 / 88D0 | 8 / 8 each | 0 | 100 | matched |
| fn_800A88D8 | 472 / 472 | 0 | 100 | matched |
| fn_800A8AB0 | 8 / 8 | 0 | 100 | matched |
| fn_800A8AB8 | 192 / 192 | 0 | 100 | matched |
| fn_800A8B78 | 324 / 324 | 0 | 100 | matched |
| LoadFile | 372 / 372 | 100 | 100 | matched (not touched except event/state names) |
| fn_800A8E30 | 312 / 312 | 0 | 100 | matched |
| jukeboxStop | 116 / 116 | 0 | 100 | matched |
| fn_800A8FDC / 9034 / 908C / 90E4 | 88 / 88 / 88 / 132 | 0 | 100 | matched |
| fn_800A9168 | 72 / 72 | 0 | 100 | matched |
| fn_800A91B0 | 508 / 508 | 0 | 100 | matched |
| fn_800A93AC / 9424 / 94A8 | 120 / 132 / 28 | 0 | 100 | matched |

What the file is: the streamed-music jukebox driver. A queue of LoadFileNodes (jukeboxQueueHead..lbl_803CC14C, current node lbl_803CC154) is streamed from disc through the DVD
stream + AI stream hardware. lbl_803CC148 is the state (stopped / playing / paused / busy), lbl_803CC144 the state to restore after an async cancel, lbl_803CC140 the end-of-track
mode (stop at end of list / loop list / repeat track). jukeboxCmd(1 play, 2 pause, 3 stop, 4 next, 5 previous) spins fn_800A8518 until it is not busy; fn_800A88D8 is the
transport (stop / play-resume / pause / prepare paused) built on DVDPrepareStreamAsync / DVDCancelStreamAsync; the callbacks fn_800A8FDC..fn_800A94A8 are the DVD/AI completion
handlers (stream started, stopped, paused, track end -> advance per mode via fn_800A91B0, AI trigger refresh fn_800A9168). Node callbacks are called with the JUKEBOX_EVENT_* bit.
fn_800A8E30 is LoadFile without the "already queued" check; fn_800A8B78 removes a node from the queue; fn_800A8AB8 stops and frees everything (with a completion callback).

## Log
- [S1] all 22 functions drafted from the asm in one pass; the state words lbl_803CC144 / lbl_803CC148 must be `volatile` (the target reloads them before every compare): fn_800A8518 89.8 -> 100, jukeboxCmd 12 -> 100.
- [S1] jukeboxCmd: fn_800A8518 is inlined into it in the target but MWCC will not auto-inline it; the body is a `static inline jukeboxStep()` used by both (fn_800A8518 just returns it) -> both 100%.
- [S1] fn_800A8B78: hold `node->next` / `node->prev` in locals before the unlink writes (the target loads once) -> 100%.
- [S1] .sbss objects defined in address order.
  next: fn_800A8878 (stores of the two volume bytes are scheduled after the state load in ours, target stores first); fn_800A88D8 (the early `if (state == BUSY) return;` is compiled as `bne; b end` in the target); fn_800A8E30 (r29/r30 swap: savedEntryNum vs startStream); fn_800A91B0 (load order of lbl_803CC12C and lbl_803CC140).
- readability pass: done for the 100% functions: JUKEBOX_CMD_* / JUKEBOX_TRANSPORT_* / JUKEBOX_MODE_* / JUKEBOX_STATE_* enums (local) and JUKEBOX_EVENT_* bit defines (header File_0x800a8cbc.h, also used in LoadFile); AI volume constants 0 / 0xFF and the trigger 0x2EE0 left as numbers.

- [O2] fn_800A8878 (77.78%: the two volume stores come after the volatile state load in ours, before it in the target). `*(u32 *)&lbl_803CC148` (non-volatile read) 77.78; only the second store through a volatile cast 87.78; lbl_803CC134/135 declared `volatile` -> 100% but jukeboxStop drops to 93.10 (its 0xFF store to lbl_803CC135 moves up next to the volatile state store); both stores written `*(volatile u8 *)&lbl_803CC13x = ...` -> 100% with nothing else moving (kept).
- [O2] fn_800A88D8 (99.07%, 4 bytes short: the target has `bne; b end` for the busy guard). Wrapping the switch in `if (state != BUSY)` 99.07; `else if` 99.07; empty then-branch + `else switch` 99.07; nested ifs 99.15; one guard `if (state == cmd || state == BUSY) return;` -> 100% (kept).
- [O2] fn_800A8E30 (99.68%, r29/r30 swap). Declaring `BOOL startStream = FALSE;` before `s32 savedEntryNum;` -> 100% (kept); the LoadFile spelling (assignment after the loop) and assigning after savedEntryNum 99.68.
- [O2] fn_800A91B0 (96.77%: loads of lbl_803CC12C and lbl_803CC140 hoisted above the stores to lbl_803CC13C / lbl_803CC148). volatile on 140 only 98.43; 12C+13C 98.35; 13C alone or 12C alone 96.77; 12C, 13C and 140 all `volatile` -> 100% with no other function moving (kept). Together with 144/148 these are the words the DVD/AI callbacks share.
- [O2] flip: the first Matching link failed the DOL sha1 because MWCC emits .sbss in reverse declaration order; declaring the 13 objects from lbl_803CC154 down to lbl_803CC128 fixed it (4 files OK).
- readability pass: done; the fn_800A91B0 switch and jukeboxStop's reset use JUKEBOX_MODE_*.

## Open questions
- Names of lbl_803CC1xx are placeholders (evidence above); prototypes for DVDPrepareStreamAsync / DVDStopStreamAtEndAsync / DVDGetStreamPlayAddrAsync / DVDGetStreamErrorStatusAsync are declared locally (not in Dolphin/dvd.h, whose callback types differ from the file's callback signatures).
- Other units declare these functions with various signatures (fn_800A8B78(void) in m_sound.c vs (stream) in rep_0010.c, fn_800A88C0, fn_800A8AB8); no header prototypes added.
