# main/C3/anim/animPipe  (.text 99.91%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DoScaleAnimation | pending | 99.62 | Float register allocation in the three SlerpTrackQuat calls and the Bezier weights |

## DoScaleAnimation

dead ends:
- Replacing the linear interpolation with an indexed LerpVec loop shifts more registers.
- Copying quaternion components into separate scalar locals changes the instruction order.
- Moving the step variable after the angle changes Squad and both samplers.

worked:
- Use SlerpTrackQuat for the three terminal samples. Keep SlerpQuat for Squad. The remaining register differences drop from 89 to 46.
- Keep the time fraction by address. Cache the four target components in the dot product. A by-value call moves the angle product.

next: Check the Bezier coefficient lifetimes separately. The opposite path needs f31 for the first product and f29 for the third. The order is currently reversed.

## Open questions

- The target .sdata2 places the two integer conversion constants at offsets 0x28 and 0x30. The compiler emits them at 0x10 and 0x18. The target also places 0.5 before 3.0.
