## Fielding and baserunning

- `fn_3_A1DA0` selects home as the fielding target. The checks use the ball holder, runner progress, running direction, and tag-up state.
- `fn_3_A8074` searches the four runner slots for a potential out between adjacent bases. It scans forward or backward and compares the fielder's distance to the base with the runner's remaining distance. Use signed 16-bit source and target bases to reproduce the register allocation.
- `fn_3_A96FC` has a typed candidate in `.agent/attempts/fn_3_A96FC.c`. Nine register operands differ in the stage-3 countdown comparison. The unsigned timing row is indexed by the fielder's character ID. Its recovery countdown and elapsed contact-frame fields are at offsets +2 and +3. An explicit local for their difference makes the match worse.
