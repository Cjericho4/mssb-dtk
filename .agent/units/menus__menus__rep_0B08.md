# Menu object movement

- `fn_2_69554` estimates travel frames from horizontal distance, speed, and start delay. Square each coordinate delta separately before calling `dolsqrtf2`. The target returns 1 when already at the destination and uses 1 as the divisor when speed is zero.
- `fn_2_69710` selects a direction from relative heading and caps speed as movement starts or stops.
- `fn_2_6B238`, `fn_2_6B744`, and `fn_2_6CDD4` reuse the destination setter in `fn_2_6A450`. The first two select animations and destinations, including half-scale placement from the `Rep1028Config` table. `fn_2_6C988` positions an actor at an offset from the midpoint of two waypoints.
- `fn_2_6D968` and `fn_2_6E88C` turn toward object zero. In `fn_2_6E88C` the original does not assign the step at exactly one degree. The small-angle exit covers that degree value.
- The standalone bounce candidate in `.agent/attempts/fn_2_698EC.c` is shared by the four corresponding caller drafts. It has six differing instruction lines. The callers differ only in four floating-point register operands. The target puts the negated sine result in f2 before multiplying by 1.6; our compiler chooses f3. Three scheduling/register strikes reached on `fn_2_6B024`. Preserve the original expression order when trying the permuter.
