## Fielding and baserunning

- `fn_3_A9354(fielderIdx, mode)` releases the ball only if that field position currently holds it. Mode 0 picks a knock-away angle from the contact-direction row. Mode 1 uses the fielder’s stored angle at +0x1C2. Other values reverse the ball’s angle from home. All three modes clear possession and record each occupied runner’s base at release.

- `fn_3_A1DA0` selects home as the fielding target. The checks use the ball holder, runner progress, running direction, and tag-up state.
- `fn_3_A8074` searches the four runner slots for a potential out between adjacent bases. It scans forward or backward and compares the fielder's distance to the base with the runner's remaining distance. Use signed 16-bit source and target bases to reproduce the register allocation.
- `fn_3_A96FC` has a typed candidate in `.agent/attempts/fn_3_A96FC.c`. Nine register operands differ in the stage-3 countdown comparison. The unsigned timing row is indexed by the fielder's character ID. Its recovery countdown and elapsed contact-frame fields are at offsets +2 and +3. An explicit local for their difference makes the match worse.
- `fn_3_A6810` needs separate locals for coordinate deltas and their squares. Use the four read-only multiplier symbols so CodeWarrior schedules the integer-to-float conversions as in retail.
- `fn_3_A6ABC` estimates throw time from the ball holder to an X/Z target. Its saved candidate differs in the zero-speed fallback. The compiler reuses f5 where retail moves the nonzero input to f1. A patch for the inlined calculations in `fn_3_A53DC` and `fn_3_AAC84` is saved in `.agent/attempts/fn_3_A53DC.patch`.
