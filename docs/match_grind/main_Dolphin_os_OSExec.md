# main/Dolphin/os/OSExec  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- Reference: doldecomp/ttyd libs/dolsdk2004/src/os/OSExec.c (same text in TeamOrre/xd-decomp and ACreTeam/ac-decomp), ported with SDK_REVISION >= 1 (no OSGetTime timeouts).
- lbl_8010BFC0 is the "2004/02/01" string literal in IsNewApploader and lbl_803CB920 the "%d" literal in __OSBootDol; symbols.txt keeps dtk's labels for both.
- CachedApploaderAddr is a function-local static `apploaderPosition` in the reference; kept at file scope under its existing name.
