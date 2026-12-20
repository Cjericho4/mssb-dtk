# main/C3/anim/animPipe  (.text 99.93%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| DoScaleAnimation | pending | 99.72 | Float registers for linear interpolation and the three SlerpTrackQuat calls |

## DoScaleAnimation

dead ends:
- Replacing the linear interpolation with an indexed LerpVec loop shifts more registers.
- Copying quaternion components into separate scalar locals changes the instruction order.
- Moving the step variable after the angle changes Squad and both samplers.

worked:
- Use SlerpTrackQuat for the three terminal samples. Keep SlerpQuat for Squad. The remaining register differences drop from 89 to 46.
- Keep the time fraction by address. Cache the four target components in the dot product. A by-value call moves the angle product.
- Declare tripleSquare before tripleTime and cube in BezierVec. This resolves all 12 coefficient differences. DoTranslationAnimation and DoEulerAnimation stay at 100%.

A separate scale-only version of SlerpTrackQuat also reduced the raw differences from 34 to 28. The isolated object score rose by only 0.07 points. Keep the shared helper.

next: Check the lifetime of 1.0f in the linear case. The target uses f7 and the compiler uses f6. Swapping toZ and toX cuts six differences in the scale sampler but loses six instructions in DoQuatAnimation. The opposite path needs f31 for the first product and f29 for the third. The order is currently reversed.

## Open questions

- The target .sdata2 places the two integer conversion constants at offsets 0x28 and 0x30. The compiler emits them at 0x10 and 0x18. The target also places 0.5 before 3.0.
