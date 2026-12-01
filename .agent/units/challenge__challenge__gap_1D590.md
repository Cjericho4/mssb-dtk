# Challenge tile texture copy

`fn_1_1D590` clears a destination texture, copies the selected tiles, and flushes its pixels to the data cache. The existing `TextureHeader` and `fn_80023F0C` prototype now cover both images. The candidate in `.agent/attempts/fn_1_1D590.c` requires only the companion change to its own header.

The best result has seven register differences. The target walks tile IDs in r29 and holds the destination X coordinate in r30. The candidate swaps those registers and reorders one increment. An explicit inner pointer produced 19 differences, a destination-X local produced seven, and a row pointer produced 38. The harness reached its three-strike limit. Leave the production stub in place.
