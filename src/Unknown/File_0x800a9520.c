// 0x800A94C4-0x800A983C: controller reading and rumble, with its .data object
// (docs/splits.md, 2026-12-04 round 3; fn_800A94C4 placed by default rule,
// 2026-12-10).
// Only fn_800A94C4 has C so far; the unit links from the original asm.
#include "mssbTypes.h"
#include "Dolphin/pad.h"
#include "static/UnknownHomes_Static.h"

/* One port of g_PadInput (0x20 bytes). Only the fields used here are named. */
typedef struct {
    /* 0x00 */ u8 _00[0x8];
    /* 0x08 */ s8 err; // PADStatus.err from the last PADRead
    /* 0x09 */ u8 _09[0x20 - 0x9];
} PadPort;

void fn_800A94C4(void) {
    PadPort* port = (PadPort*)&g_PadInput;
    u32 mask = 0;
    s32 chan = 0;

    do {
        if (port->err == PAD_ERR_NONE) {
            mask |= PAD_CHAN0_BIT >> chan;
        }
        port++;
    } while (++chan < PAD_MAX_CONTROLLERS);
    PADRecalibrate(mask);
}
