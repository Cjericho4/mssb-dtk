# main/Unknown/File_0x800211f0  (.text 100.00%, 19/19 functions matched)
Status: complete

## Open questions
- `.sbss` scores 50%. `lbl_803CBC40` is a 4-byte pointer that dtk sized 8 because of the gap after it. The link is still sha1-exact.
- Names: all `fn_` names are placeholders. `fn_800211F0` returns `lbl_800EFBC0[6]` (a stream or pool size?).
- Left as literals: the audio file sizes and ARAM addresses, the `lbl_800EFBC0` values (200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0), and the `lbl_800EFBA4` volumes.
- `audioFileDescriptors._399[0]` is an unnamed flag byte (when set, file 1 loads to a fixed ARAM address). `inningSetting._pad_23[0..1]` have no field names. `audioFileDescriptors._397` has no name.
- `fn_80022CB4` is declared with local callback typing, because its definition in `File_0x80021ac8.c` uses another callback type.
