# main/Unknown/File_0x800a7ad8  (.text 99.34%, 1/2 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800A7AD8 | pending | 99.06 | instructions identical; relocs name lbl_802ECFC0 vs our .bss statics because .bss is not in this unit's split (report generate already counts it 100%) |

## fn_800A7AD8
dead ends:
- extern struct for lbl_802ECFC0: reloads lis/addi per use, no r31 base (67.9%)
- loop as for/indexed (`x*8`), pre-decrement stores, decl orders other than `s` before `t`: 73-94%
- `static u8 unk_100[0x50]` gap object: emitted after texObj, so tlut lands at 0x100
worked:
- texCoords/tlut/texObj as file statics (r31 section base, `addi r31,0x0`)
- texCoords sized 0x150 (tlut offset), `s` declared before `t`, flush through the walked-back pointer `p`
next: needs splits.txt `.bss start:0x802ECFC0 end:0x802ED140` for this unit and symbols.txt lbl_802ECFC0 (0x180) split into texCoords 0x802ECFC0 size 0x150 align:32, tlut 0x802ED110 size 0xC, texObj 0x802ED11C size 0x20 (all scope:local); then re-diff and flip.

## Open questions
- Placement: fn_800A7BAC sets g_Graphic.drawPhase and wakes g_Graphic.wakeQueue, the draw thread's private state that only graphic.c's drawThreadMain (the next function, 0x800A7C08) reads. It shares nothing with fn_800A7AD8. It is likely the head of graphic.c; evidence is fields of a shared global, so medium, not file-local data.
- fn_800A7AD8 builds a debug ASCII font (glyph 0 = '!', 0x21; 94 blank, 95 solid block); nothing else in the DOL references lbl_802ECFC0, so the code that drew with it was likely dead-stripped; texCoords/tlut/texObj are descriptive names, not recovered ones.
- g_Graphic's type is `GraphicState` in include/Unknown/graphic_state.h. dvdsys.c, movie.h, File_0x80008e00.c and File_0x800096dc.c still declare g_Graphic locally (u8[0x398] or a partial struct).
