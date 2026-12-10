# main/Unknown/File_0x800a9520  (.text 10.36%, 1/4 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| readControllers | pending | - | no C yet; links from asm |
| fn_800A97D0 | pending | - | no C yet; links from asm |
| fn_800A97EC | pending | - | no C yet; links from asm |

## fn_800A94C4
worked:
- Pointer walk over g_PadInput ports as `do { } while (++chan < PAD_MAX_CONTROLLERS)` (a `for` unrolls 4x); port pointer declared before mask and chan for the target's register order.

## Open questions
- Placement: fn_800A94C4 builds a PADRecalibrate mask from the per-port error byte (+0x08) of g_PadInput, the same byte readControllers copies from PADStatus.err. This is a PAD function, not a jukebox tail. Evidence is shared global (g_PadInput), so weak-to-medium; the shared per-port layout and PAD API fit this unit.
- g_PadInput's header type (PadInputBuffer) has no per-port struct; the .c uses a local `PadPort` view with only `err` at +0x08 named. Per-port fields from readControllers: +0x09 rumble state, +0x0A rumble timer, +0x0B rumble command, +0x0C/+0x0D repeat counters, +0x10 stick bytes, +0x14/+0x18 words.
- Drafting the other three needs `lbl_80110080` (.data, 0x10, repeat delays and stick thresholds) defined in this .c.
