# Wall Ball

- `fn_3_1360BC` releases coins at a struck fielder. Spawning searches the first 50 coin slots. It uses the fielder's release height at offset 0x16C. The launch tune at `lbl_3_data_219B8+0x40` holds minimum and maximum horizontal speed and vertical lift. The loss is capped at the player's current points.
- `fn_3_13AFE4` advances the turn-end state, plays the end sound, and changes scene when the countdown reaches seven. At zero it records the result, clears 100 coin flags, and clears the four player flags.
- `fn_3_135A64` detects a player near any of four active beam segments. It checks the approach angle, uses the fielder's byte at 0x1C9 to select a radius, drops coins, and sets the player stun to 3. The saved draft has 33 register differences. Preserve separate references to the start and end arrays and the signed extension of the heading.
- `fn_3_13ACB4` reflects the two arc endpoints about a moving wall's normal and recalculates their midpoint. The draft still needs floating-point allocation and scheduling.
- `fn_3_135600` already has the correct math. Explicit pointer locals in either declaration order left the same r5/r6 swap for the center and minigame addresses. Leave the baseline implementation in place.
- `fn_3_135600`: a `static inline` taking the two differences (x - cx, z - cz) is worse (16 lines vs 10); same r5/r6 swap plus float temps.

- `fn_3_13A724`, `fn_3_13A89C`, `fn_3_13AA78` MATCH (2026-12-04): the leftover XZ squared-length `fcmpo` with no branch is a discarded `dolsqrtf2(dx*dx + dz*dz);` call (inline sqrtf whose result is unused).
- `fn_3_1354BC` (2026-12-04): inline `inBox((f32)fabs(d1), (f32)fabs(d2))` gets 5 lines (d1 f4 / d2 f1 right; second fabs coalesces in place instead of f3, frsp targets swapped). f64 locals, param reuse and an `absf` inline are no better. `fn_3_1379A0` has the same fabs/fabs/frsp/frsp shape.
- `fn_3_135C18` MATCH (2026-12-04): plain nested loops over `g_Minigame.wallBallBeams[4]` (new typed array at 0x1CE8) and `objects[]`; `for (i = 0, objectIdx = 0; ...)` and `j++, objectIdx++` fix init/increment order.
- `fn_3_135A64` (2026-12-04): implemented in source, 33 register-only lines; see `.agent/attempts/fn_3_135A64.c` for what was tried (inline forms are worse).
- `fn_3_13C468` MATCH (2026-12-04): game-status switch (cases in source order 4, 26, 0, 2, 15) that inlines the bodies of fn_3_13BBF4, fn_3_13BB30 and fn_3_13B9C4. The first two now share a `static inline` with their standalone copy; fn_3_13B9C4 must keep its own body (wrapping the inline changes the clear-loop unrolling).
- `fn_3_13802C` MATCH (2026-12-04): falling-ball state; inlines fn_3_1371E8 (camera shake) and fn_3_137224 (coin scatter).
- `fn_3_138AA4` MATCH (2026-12-04): per-ball switch on state3D inlining fn_3_138448 / 1382E0 / 13802C / 137F14 / 137DE4 / 137CF8 (cases 0..5). Needs `g_Minigame.wallBallBalls[i]` (native Rep3520Ball union view, no cast) and the unit's statics through `Rep3520Bss_B700* bss` (ballCount 0x80, unk_0x81, shakeFrames 0x02). fn_3_1382E0 and fn_3_137224 keep duplicate standalone bodies.
- Unit statics live in one .bss block starting at lbl_3_bss_B700; functions touching two or more of them address them off that base.
- `fn_3_13B284` MATCH (2026-12-04): the in-play frame update = fn_3_108854 guard, `_17C0++`, round-timer beep inline, then fn_3_133320 / 139F84 / 139700 / 136048 / 136EA4 / 135924 / 13AFE4 bodies inlined between the real calls. 133320, 136048 and 135924 keep duplicate standalone bodies; the inlined coin clamp needs a `Vec* coin` local declared after `i`.
