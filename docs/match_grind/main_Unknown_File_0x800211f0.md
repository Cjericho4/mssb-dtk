# main/Unknown/File_0x800211f0

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 27.52% -> 99.18% (first pass) -> 100% (second pass).  Sections: .text, .data, .bss, .sdata, .sdata2 100%; .sbss 50% (lbl_803CBC40 is a 4-byte pointer that dtk sized 8 by the gap; the link is sha1-exact).

All 19 functions are 100%; sizes of every function equal the target's.

| Function | Size | Before | After |
|---|---|---|---|
| fn_800211F0, fn_80021204, fn_80021228, fn_8002128C | 20 / 36 / 100 / 124 | 0 | 100 |
| soundOrMusicRelated, maybeLoadsGameSoundFiles, f_initSound | 236 / 140 / 236 | 100 | 100 |
| fn_800213F4, fn_800213F8, fn_8002149C, fn_800214D0 | 4 / 24 / 52 / 72 | 0 | 100 |
| fn_80021518 | 116 | 0 | 100 |
| fn_8002158C, fn_800215F8 | 108 / 88 | 0 | 100 |
| fn_80021650 | 168 | 0 | 100 (89.88 after S1) |
| fn_800216F8 | 96 | 0 | 100 |
| audioFileLoaderTask | 508 | 0 | 100 (99.76 after S1) |
| fn_80021954, fn_80021980 | 44 / 52 | 0 | 100 |

What the file is: the sound system glue (sound mode / output settings, audio group push/pop, and the audio file loader task). fn_80021204 copies enableMusic and soundMode into inningSetting+0x23/0x24
(the options screen's saved fields); fn_80021228 / fn_8002128C set the sound mode (mono / stereo / surround) from the options; fn_800213F8 bumps the bump-allocator pointer by a 32-byte aligned size;
fn_80021518 / fn_8002158C / fn_800214D0 push and pop sound groups (group ids kept in audioFileDescriptors+0x340); fn_800215F8 queues an audio group file on the ARAM load queue (fn_80022CB4)
with fn_80021650 as the completion callback (relocates the group header's four offsets, runs the request's callback, flushes the block); audioFileLoaderTask (set up by fn_800216F8) is the same load as a drawing task with a three-state
machine (start ARAMTransfer -> wait for the transfer and decompressor -> run the callback until it returns 0).

## Log
- [S1] audio group file header as AudioGroupHeader {projectData 0, sampleDir 8, pool 0x10, samples 0x18} (sndPushGroup args in that order); the offset relocation is a `static inline relocateAudioGroup` defined before use so it inlines into fn_80021650 and the loader while fn_80021980 stays a real function.
- [S1] sndPushGroup declared locally with an `s32` group id (a u16 parameter adds a clrlwi the target does not have); fn_80021518's id is also s32.
- [S1] fn_80021650: `*++slot = dest;` through a pointer to files[fileIndex] gets the lwzu form (+10%); remaining diff is instruction scheduling only.
- readability pass: done for the 100% functions: OS_SOUND_MODE_MONO / SND_OUTPUTMODE_* used; BOOL / FALSE / TRUE. Left: the audio file indices, the 0xB44000 ARAM size, inningSetting._pad_23[0/1] (no named fields), audioFileDescriptors._399[0] (an unnamed flag byte: when set, file 1 loads to a fixed ARAM address).

- [O2] audioFileLoaderTask (99.76%: `add` operand / register order for files[it[0x19] + 1] in case 2). match_sweep: 9 variants, none. `(files + 1)[i]`, `(&files[1])[i]`, `*(files + i + 1)`, `files[1 + i]` all 99.76; a slot-pointer inline (flushAudioGroup) 97.83; `slot = &files[i + 1]; *slot` 97.83; casting the size to u32 99.76. `slot = &files[it[0x19]]; fn_800ACF78(slot[1], slot[1]->samples - slot[1])` -> 100% (kept); `*(T **)((u8 *)files + i * 4 + 4)` also 100%.
- [O2] fn_80021650 (89.88%: the base `addi` is scheduled before the index `lwz`, so base and index swap registers). All of these stayed at 89.88: `slot` from `files + i`, `&files[0] + i`, byte offset `i * 4 + base`, `i[files]`, `(u32)i`, an index local, a struct-pointer local, a `void **` slot, an inline returning the slot, an inline wrapping the relocate, `slot++` separately (82.26), `slot[1] = dest` (82.26), `&files[i + 1]` (80.07), and the request taken as `void *` and cast (84.40; 89.88 with the cast as a separate statement). `slot = files; slot += request->fileIndex; *++slot = dest;` -> 100% (kept).
- [O2] data: every .data/.bss/.sdata/.sbss object is now defined in C in address order: audioFileTable as MatchFileDescriptor[48] (`{0, size, ARAM address, size}`; the callers now pass `&audioFileTable[i]`), audioFileDescriptors (zero apart from the volumes 0x7F, soundMode OS_SOUND_MODE_STEREO, _397 = 1, enableMusic TRUE), lbl_800EFBA4 (13 SFX volume bytes used by the menus), lbl_800EFBB4 as SndConfig {64 voices, 48 music, 16 sfx, 1 studio, flags 1, ARAM 0x800000}, lbl_800EFBC0 u32[10], lbl_803CB7D8 SND_HOOKS {fn_800213F8, fn_800213F4}, then .bss (declared in reverse order) and lbl_803CBC40. fn_800213F8 is now `void *(u32)` returning the old bump pointer (the target leaves it in r3; it is the MusyX malloc hook) and fn_800213F4 takes the `void *` free argument; both are still 100%.
- readability pass: done. Left as literals: the audio file sizes/ARAM addresses, lbl_800EFBC0's values (200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0; fn_800211F0 returns [6]), the lbl_800EFBA4 volumes, and audioFileDescriptors._397.

## Open questions
- Names: fn_800211F0 returns lbl_800EFBC0[6] (a stream/pool size?); all fn_ names are placeholders.
- audioFileDescriptors._399[0] and inningSetting._pad_23[0..1] want field names; fn_80022CB4 is declared with local callback typing because its definition (File_0x80021ac8.c) uses another callback type.
