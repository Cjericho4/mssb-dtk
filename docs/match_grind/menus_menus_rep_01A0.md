# menus/menus/rep_01A0  (.text 100.00%, 10/10 functions matched)
Status: complete

## Open questions
- `#pragma inline_max_auto_size(1024)` is still in the source (known debt); with the SND_SEQ_ERROR_ID compare the unit measures 100% without it, so it can be removed.
- lbl_2_bss_D958 holds the current song per slot with -1 as "none"; no enum or define exists for that sentinel.
- `insertSceneTask(..., 0x8000)` priority has no named constant.
