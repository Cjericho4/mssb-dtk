# Menu object movement

- `fn_2_69554` estimates travel frames from horizontal distance, speed, and start delay. Square each coordinate delta separately before calling `dolsqrtf2`. The target returns 1 when already at the destination and uses 1 as the divisor when speed is zero.
- `fn_2_69710` selects a direction from relative heading and caps speed as movement starts or stops.
- `fn_2_6B238`, `fn_2_6B744`, and `fn_2_6CDD4` reuse the destination setter in `fn_2_6A450`. The first two select animations and destinations, including half-scale placement from the `Rep1028Config` table. `fn_2_6C988` positions an actor at an offset from the midpoint of two waypoints.
- `fn_2_6D968` and `fn_2_6E88C` turn toward object zero. In `fn_2_6E88C` the original does not assign the step at exactly one degree. The small-angle exit covers that degree value.
- The standalone bounce candidate in `.agent/attempts/fn_2_698EC.c` is shared by the four corresponding caller drafts. It has six differing instruction lines. The callers differ only in four floating-point register operands. The target puts the negated sine result in f2 before multiplying by 1.6; our compiler chooses f3. Three scheduling/register strikes reached on `fn_2_6B024`. Preserve the original expression order when trying the permuter.

## Contact and waypoint transitions

The menu uses a stricter overlap test for contact than its nearby-object search. Both objects must be active. The test compares their distance with the sum of the two radii, without the search margin. The older external entry `fn_2_68C80` and its inlined callers have different register allocation, so both source forms are retained.

- `fn_2_6F88C`, `fn_2_6EA74`, `fn_2_6DB30`, `fn_2_6DE54`, and `fn_2_6ED30` respond to an assigned contact or test a leader against the active actor. They use different arrival states and timers. The last function rolls a 10 percent chance of waiting 60 to 239 ticks at a waypoint.
- `fn_2_6FE6C` and `fn_2_70110` check actors one through six. A facing reaction at +0x1978F1 depends on the contacted actor's variant and relative heading. The angle threshold is 90 degrees.
- `fn_2_6C348`, `fn_2_6C5E0`, and `fn_2_71C6C` reuse the same destination setter. The first two use the ninth ready flag to choose a route.
- The candidate for `fn_2_6FB0C` is in `.agent/attempts/`. Keeping the animation configuration pointer live across three calls reduced the difference to nine register assignments in the object-activation prologue after five attempts. It is outside the build.
