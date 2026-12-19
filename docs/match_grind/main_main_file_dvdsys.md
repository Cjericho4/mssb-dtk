# main/main/file/dvdsys  (.text 100.00%, 15/15 functions matched, every section 100%)
Status: complete

## Open questions
- Merged with convert_path, dvd_cancel, dvd_cancel_callback1/2 and dvd_init on 2026-12-19; see main_main_file_dvd_init.md for the .bss order and the stripped createReadThread.
- The last byte of .rodata is linker padding; lbl_800E7730 is sized 0x97 in symbols.txt so objdiff scores it 100.
- LoadState.cancel at +0x714 has three views. flags[0] reads the unsigned loader state and flags[1] reads completion. Other callers read bytes[1] as signed. A halfword store sets both bytes. The original declaration is unknown.
- State 1 retries a read after a decode error. State 2 tracks a pending transfer. State 4 refills the stream. State 3 releases the pending block. Its trigger is unknown. These are loader states, separate from DVDGetDriveStatus().
