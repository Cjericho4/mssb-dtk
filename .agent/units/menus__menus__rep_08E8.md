
## Character preview and Challenge rewards

The preview arena scans 54 entries spaced 19 resource descriptors apart. It masks the size to 28 bits, rounds up to 32 bytes, and allocates four equal buffers. This describes the retail loop, not the size of the data symbol at its base. The stick-driven preview scales X and Y by 1/768 and applies them to the actor X and Z positions.

The Challenge result display uses 10000 for a hidden component. Minigame rewards read the base coin field at game settings +0x30. Stage rewards use the stage and settings +0x3A to index the base and multiplier tables. Both update the bounded 0–999 Challenge coin counter.

- fn_2_47540 — 21 register differences. Bank sizes, alignment and four actor buffers agree.
- fn_2_4906C — 15 mode-specific words. The compiler still uses extra address registers.
- fn_2_49F7C — 25 differences. Retail places the backwards-copy pointer setup past the return.
- fn_2_4A0C4 — Nine differences. The control-code comparison and branch back to the start still differ.
- fn_2_4AB1C — 15 differences. Retail preserves the two clamped, unused score reads.
