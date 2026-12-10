// 0x800A7AD8-0x800A7C08: one function with its own .data, .bss and literal pool
// (docs/splits.md, 2026-12-04 round 3), then fn_800A7BAC (placed by default
// rule, 2026-12-10).
// Only fn_800A7BAC has C so far; the unit links from the original asm.
#include "Unknown/graphic_state.h"
#include "Dolphin/PPCArch.h"

void fn_800A7BAC(u8 secondPhase) {
    if (secondPhase) {
        g_Graphic.drawPhase = 2;
    } else {
        g_Graphic.drawPhase = 0;
    }
    PPCSync();
    OSWakeupThread(&g_Graphic.wakeQueue);
}
