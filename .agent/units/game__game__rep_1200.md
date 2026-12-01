# Pitcher gameplay

- `fn_3_70EF4` maps the curve stat through the special-pitch preset and the control stat through the response range. Controller direction changes the velocity. Releasing the input decays it toward zero.
- `fn_3_70B94` uses two separate Egg Ball bounce parabolas. The second peak is based on the remaining frames until the ball reaches the plate. Use the signed five-word signature from `src/Unknown/gap_8002244C.c` for the range mapping.
- `fn_3_6FB98` and its hit-by-pitch case in `fn_3_75560` share an exact inline. On contact with the ground, index the bounce table by stadium. Replacing the index with a local table pointer changes register allocation. `pitchBounceDrag` preserves the two fused-multiply operand registers. The earlier `fn_3_6FA28` draft has the same core bounce sequence.
- `fn_3_703EC` passes zero into the stat tracker. See the open shared-header request for `fn_3_7A154`.
- `fn_3_6FDA0` seeds the deflection angle with `StaticRandomInt1 % 257 - 128` and scales planar speed with `0.1 + 0.01 * (StaticRandomInt2 % 10)`. Its saved patch has a 16-line scheduling/allocation difference around speed calculation. `fn_3_6FFC4` inlines the same calculation.
