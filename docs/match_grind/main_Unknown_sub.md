# main/Unknown/sub  (.text 99.91%, 18/19 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| byteWiseMultiply | pending | 98.72 | Stack slots and FP ops match. GPR rotation of the channel extracts and the 0x4330 high word (target b1x r5, K r6, b0 r7, b2 r8; ours b2 r5, b1x r6, K r7, b0 r8), and byte 3's fmuls lands in s's register (f1) instead of the quotient's (f0). |

## byteWiseMultiply
dead ends:
- Standalone forms: `u8` scale parameter 71; `(s/255.0f) * v` 72.2; `ratio = s; ratio /= 255` 72.6; `s * (1/255.0f)` 89; mw_version 1.3 to 2.7 identical.
- `f32 fs = s; fs /= 255.0f` with the division as its own statement: 72.8. Slots and fmuls right, value mask late.
- Float reassigned into an int (`f = conv/255; v = v*f`): 81.6. `s = (u8)value; s = s*f`: 64.
- `scaleChannel(factor, channel)` helper, inline, OR'd left to right: 73.58 (standalone). With the current byte 3 form, E-body helper 50.8, S-body helper 45.8.
- Helper taking f32 parameters, with the channel converted at the call: 57.3.
- Per-byte helper in multBottomBits statement form: 85.85 as a helper, 89.11 written out. Calling multBottomBits_asFloat per byte: 30-76.
- Channel extraction spellings (`(u8)x`, `x & 0xFF`, `% 256`, `<< 8 >> 24`, mask-then-shift), upfront int/u8 channel locals in all 24 assignment orders, `hi = color >> 16`, `color >>= 8` per byte, declaration orders, `scale = (u8)scale`, `s = scale & 0xFF`: GPR rotation unchanged in every one.
- `for` loop over the four bytes: 21-44.
- Statement order permutations of the four bytes: some score higher (95.47 for 0,2,1,3 in the old form) only by moving slots away from the target; rejected.
- Byte 3 alternatives with bytes 0-2 as `f = c / 255.0f`: `f = s; x = f * (c/255)` 62; `a = f *= ...` 62; `f = s * (c/255); a = f` 62; `f = c; f = s * (f / 255)` 61; `f = c / 255; f *= s` puts the slot pair wrong.
- OR tail: single return expression 60-68 except left-to-right `r | g << 8 | ...` (98.31); `+` 60.8.
- GPR experiments: all compiler versions GC/1.0 to 3.0a5.2 and C++ mode give the same rotation (diagnosis only).
worked:
- Byte 3 as `f = s; f *= c / 255.0f;`: the compound statement keeps bytes 0-2 unfolded, so all slot pairs and the byte 2 quotient register match (89.38 -> 95.81).
- Each byte into its own int (`r, g, b, a`), then `result = r; result |= g << 8; ...`: OR registers match (98.72).
next: GPR rotation looks like a vreg-numbering difference where byte 2's extract is numbered first; nothing tried has moved it. A source form that makes byte 3's product a fresh web (not the `f = s` web) while still blocking the fold is the other open lead.

## Open questions
- `VecRing` (sub.h) is a repo-invented name for the point ring buffer used by fn_80023D4C..fn_80023EEC; `advance` (0x18) is 0 until the first push. ball_visuals.c (`TrailPointList`, extern prototypes returning void) and spline.c still use their own declarations; they could switch to `VecRing` and sub.h's prototypes.
- fn_80023F0C has no prototype in sub.h: rep_7730.c and stadium_draw.c declare it with `void` return and untyped pointers, and rep_7730.c passes a `u8*`, which errors against `TextureBody*`.
- The unit stays Object(NonMatching) until byteWiseMultiply matches. Flip it then.
