# main/Musyx/hardware  (.text 99.46%, 42/43 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| hwLowPassFrqToCoef | pending | 90.79 | frame is 0x30 vs the target's 0x40 (target spills f31 via psq_st), so ours is 4 bytes longer |

## hwLowPassFrqToCoef
dead ends:
- clamp rewritten in the target's branch order (k = 1; if t<=1 { k=-1; if t>=-1 k=t }): size matches, score fell to 89.34 (reverted)
worked:
- first draft from asm: 2.0f - sndCos(2pi*frq/32000), then sqrt(c*c-1)-c clamped to [-1,1], then a0=32768*(1+t) and b1=-32768*t. Constants are externs lbl_803CD270/274/278. sndSqrt declared f32 to avoid an extra frsp.
next: try a local-double or local-struct shape for the frq-to-float conversion and the two stores, to shrink the frame.

## Open questions
- DSPvoice (include/musyx/musyx_priv.h) has no named fields at 0xD4..0xD9. The SRC filter on/off byte (0xD4) and coefA/coefB (0xD6/0xD8) overlap FILLER and FILLER2. The first pass uses local macros VOICE_FILTER_ON/COEF_A/COEF_B in hardware.c. Naming them in the shared header is a proposal, not done.
- lbl_803CC35C is a 4-byte .sbss flag that hwEnableCompressor sets to 1. No repo name.
- sndCos and sndSqrt have no shared prototype in include/. They are declared locally as f32 f32. Proposal: move them to the snd_service header.
- .sdata2 is 93.33%. hwFrq2Pitch, hwSetVolume and hwLowPassFrqToCoef pool their own copies of this unit's constants (1.0f, -1.0f, 32768.f, 32767.f, 4096.f at lbl_803CD27C..D294). The log leaves the literal 4096.f as a likely size/reloc mismatch for an Opus pass.
