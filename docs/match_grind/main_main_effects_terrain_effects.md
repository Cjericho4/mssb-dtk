# main/main/effects/terrain_effects  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- `.sdata2` scores 66.67% in objdiff: our 0.5f pool is 4 bytes and dtk sized `lbl_803CC8D0` 8. The linker's alignment fills the tail, so the unit links and all four sha1 checks pass.
- fn_80062C60 is fn_80062D94 inlined: it repeats the flag test, and fn_80062D94's counter is its own local while fn_80062C60's comes from an inline. At `-inline auto` a later function is not inlined, so `spawnBoneBurst` repeats the body. With `-inline deferred` (the flag mb_subfunc.c, sound.c and particle_effects.c use), the functions in reverse address order and fn_80062C60 simply calling fn_80062D94, the whole object is byte-identical to this one (.text, .data, .sdata2, extab, extabindex), and `findBurstBone`, `spawnBurstAtBone` and `spawnBoneBurst` are not needed. That is strong evidence for the flag but not proof, since the flag-free source also matches, so the flag was not changed. User to decide.
- fn_80062D94 is declared with `u8* obj` in `effects/dust.c`. The 0x27C-byte animation object still has a private struct in each file that uses it.
- The first argument of fn_8004B1C0 (the lbl_80108BF0 byte) is a particle-type index, where 0xB means none.
- 0x80062F38-0x80063028 (fn_80062F38, fn_80063010) joined by the default rule. They fit here: fn_80063010 installs fn_80062F38 as `Actor.unk94` and callers (challenge/challenge_map_models.c, model.c, character_viewer.c) call it beside fn_80062ED4, which sets `sBone.unk137` on the same actor. No evidence against the split.
- Callers declare fn_80062ED4 / fn_80063010 as `void` (challenge/challenge_map_models.c, model.c) or `u32` (character_viewer.c); both return int 0 and take `(void*, Actor**)`.
