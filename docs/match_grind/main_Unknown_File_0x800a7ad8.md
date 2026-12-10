# main/Unknown/File_0x800a7ad8  (.text 30.26%, 1/2 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800A7AD8 | pending | - | no C yet; links from asm |

## Open questions
- Placement: fn_800A7BAC sets g_Graphic.drawPhase and wakes g_Graphic.wakeQueue, the draw thread's private state that only graphic.c's drawThreadMain (the next function, 0x800A7C08) reads. It shares nothing with fn_800A7AD8 (its own .data/.bss/.sdata2 texture setup). It is likely the head of graphic.c; evidence is fields of a shared global, so medium, not file-local data.
- Drafting fn_800A7AD8 needs lbl_8010F460 (0xC00 CI8 font/glyph texels), lbl_80110060 (0x20 TLUT), lbl_802ECFC0 (.bss 0x180) and the 0.0f in .sdata2 defined in this .c.
- g_Graphic's type is `GraphicState` in include/Unknown/graphic_state.h (moved out of graphic.c). dvdsys.c, movie.h, File_0x80008e00.c and File_0x800096dc.c still declare g_Graphic locally (u8[0x398] or a partial struct).
