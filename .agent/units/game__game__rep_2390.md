## Star swing and pitch effects

The gameplay dispatcher `fn_3_BD504` reads the current star swing or star pitch and calls `fn_3_CB538` on the 1 and 2 path. The target saves the incoming r3 and compares it to 2. The current no-argument prototype hides this dependency. Check the caller and callee together before changing the prototype.

`fn_3_CB3AC` reads the first actor's byte at 0x25A. When it is set, the routine looks up bone 0x1A in either column of the halfword pair table at game .data+0x6660 and substitutes its partner. It passes the resulting bone to `getAnimRelatedCoordinates`. The table search stops at a first-column 0xFFFF sentinel.

The archived C for CB3AC built on a7ff8d9a with the current shared headers. The harness reported 39 differing lines. A separate pointer for both row comparisons and an index for the loop condition gave 40. In the target at 0xCB3F4 a separate register holds the segment base at offset zero. The extern overlay folds it into the enclosing base. Check whether static data pooling accounts for this difference before repeating register-order trials. The unit split currently assigns .text and .rodata only.
