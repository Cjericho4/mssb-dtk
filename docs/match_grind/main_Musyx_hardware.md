# main/Musyx/hardware  (.text 100.00%, 43/43 functions matched)
Status: complete

## Open questions
- Readability pass pending: not recorded per function; check each 100% function before relying on it.
- DSPvoice (include/musyx/musyx_priv.h) has no named fields at 0xD4..0xD9. The SRC filter on/off byte (0xD4) and coefA/coefB (0xD6/0xD8) overlap FILLER and FILLER2. The first pass uses local macros VOICE_FILTER_ON/COEF_A/COEF_B in hardware.c. Naming them in the shared header is a proposal, not done.
- lbl_803CC35C is a 4-byte .sbss flag that hwEnableCompressor sets to 1. No repo name.
- sndCos and sndSqrt have no shared prototype in include/. They are declared locally as f32 f32. Proposal: move them to the snd_service header.
- Not flipped to Object(Matching): every section scores 100%, but `salHooks` (.bss 0x80326420, size 0x10) has no range in the unit's split, so a flip alone fails with `multiply-defined: 'salHooks'`. A trial that adds `.bss start:0x80326420 end:0x80326430` to the split and flips the unit links and passes the sha1 check on all four files; the unit's `.bss` then scores 50% (`salHooks` is a `SND_HOOKS2`, 0xC bytes in our object, and symbols.txt sizes it 0x10) and `auto_09_8030F970_bss` changes. Not applied: it is a splits.txt change, which needs approval.
