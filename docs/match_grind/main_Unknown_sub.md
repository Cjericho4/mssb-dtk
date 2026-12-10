# main/Unknown/sub  (.text 99.23%, 18/19 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| byteWiseMultiply | exhausted | 89.38 | Target divides into a fresh FP register (fdivs f8 after fsubs f0) for bytes 0-2 while keeping the statement-form slot order; ours either shares the register or flips the slot pair. GPR rotation r5-r8 for the channel extracts also differs. |

## byteWiseMultiply
dead ends:
- Standalone forms: `u8` scale parameter 71; `(s/255.0f) * v` 72.2; `ratio = s; ratio /= 255` 72.6; `s * (1/255.0f)` 89; mw_version 1.3 to 2.7 identical.
- `f32 fs = s; fs /= 255.0f` with the division as its own statement: 72.8. Slots and fmuls right, value mask late.
- Float reassigned into an int (`f = conv/255; v = v*f`): 81.6. `s = (u8)value; s = s*f`: 64.
- `scaleChannel(factor, channel)` helper, inline, OR'd left to right: 73.58 (standalone).
- Helper taking f32 parameters, with the channel converted at the call: 57.3.
- Per-byte helper in multBottomBits statement form: 85.85 as a helper, 89.11 written out.
- Channel extraction spellings, separate r/g/b f32 variables, declaration orders: 89.11 at best.
worked:
- Byte 3 as an inline expression `(int)(s * ((int)(color >> 24) / 255.0f)) << 24`. All slot groups now match (85.85 -> 88.84).
- Full sweep of per-byte forms (4^3 combinations): best 89.38, with bytes 0 and 1 as `f = conv / 255.0f`, byte 2 in statement form, and byte 3 inline.
next: Keep the statement-form slot order but divide into a fresh FP register. No variant logged.

## Open questions
- `VecRing` (sub.h) is a repo-invented name for the point ring buffer used by fn_80023D4C..fn_80023EEC; `advance` (0x18) is 0 until the first push. ball_visuals.c (`TrailPointList`, extern prototypes returning void) and spline.c still use their own declarations; they could switch to `VecRing` and sub.h's prototypes.
- fn_80023F0C has no prototype in sub.h: rep_7730.c and stadium_draw.c declare it with `void` return and untyped pointers, and rep_7730.c passes a `u8*`, which errors against `TextureBody*`.
- The unit stays Object(NonMatching) until byteWiseMultiply matches. Flip it then.
