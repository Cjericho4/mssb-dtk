# main/main/graphics/debug_font  (.text 100.00%, 2/2 functions matched)
Status: complete

## Open questions
- Placement: fn_800A7BAC sets g_Graphic.drawPhase and wakes g_Graphic.wakeQueue, the draw thread's private state that only graphic.c's drawThreadMain (the next function, 0x800A7C08) reads. It shares nothing with fn_800A7AD8. It is likely the head of graphic.c; evidence is fields of a shared global, so medium, not file-local data.
- fn_800A7AD8 builds a debug ASCII font (glyph 0 = '!', 0x21; 94 blank, 95 solid block); nothing else in the DOL references lbl_802ECFC0, so the code that drew with it was likely dead-stripped; texCoords/tlut/texObj are descriptive names, not recovered ones.
- g_Graphic's type is `GraphicState` in include/main/graphics/graphic_state.h. dvdsys.c, movie.h, system/main.c and system/loader_files.c still declare g_Graphic locally (u8[0x398] or a partial struct).
