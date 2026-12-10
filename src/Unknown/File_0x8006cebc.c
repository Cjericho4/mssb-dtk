#include "mssbTypes.h"

// 0x8006CEBC-0x8006D024: menu-graphics load/unload pair. Kept out of
// challenge_progress.c on evidence (docs/splits.md: fn_8006CF6C is installed by
// SetMenuNumber and reads lbl_801075A8 from the menu .data block, so it is menu
// glue, not Challenge logic), and the next unit is the Dolphin SDK, so the pair
// gets its own unit until its real neighbours are known.
