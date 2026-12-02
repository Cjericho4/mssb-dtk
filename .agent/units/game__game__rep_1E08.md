## Animated sprites

`fn_3_BF8F8` draws camera-facing textured quads from 0x44-byte records. Each record chooses a texture archive and a texture index, then applies animated opacity and an optional transform callback. `fn_3_BFB3C` is the default callback. Its eight tracks supply X/Y scale, X/Y/Z translation, Y/Z rotation, and opacity. Absent scale and opacity tracks default to one. Other absent tracks default to zero.

The key sampler `fn_3_BFDA4` has a full candidate in `.agent/attempts/fn_3_BFDA4.c`. It searches forward or backward from a saved cursor, interprets a 12-bit frame and a 4-bit curve mode, and handles linear and cosine interpolation. Retain a signed 32-bit count and a byte cursor in the prototype. Its remaining 22 differences concern register allocation and instruction order around the segment endpoints.

`fn_3_BA538` draws a quad from both sides using separate colors. Its saved candidate has two reversed multiplication operands in the translation computation. The measured 0x100-byte frame needs the padded control record.

The saved fn_3_BC2DC candidate updates the per-actor foot flags from bones 0x1E and 0x22 using a per-character threshold in lbl_3_data_17000. Fielders use the active controller state and runners use their mash percentage. Only register allocation in the fielding loops differs.

Both constructors `fn_3_BB7F4` and `fn_3_BBBC4` create a type 0x19 effect. Each linked-list element has its own width, height, spin, front/back colors and staggered start time. `fn_3_BB15C` resets these per-particle values. `fn_3_BB454` initializes the full list. The constant angle passed to sin/cos shares its read-only zero with velocity and rotation. Qualify the zero and one pool symbols const to retain their original scheduling.

The saved fn_3_BBF94 dispatcher reproduces the 42-entry game-status jump table from retail and calls the foot-effect logic for thirteen actors. Ten instruction differences swap the actor index and model-list base. The two other reported differences are the generated jump-table symbol name.

- Footprint dimensions are the two floats in game.rel .data+0x111C8[charID*8]. fn_3_BF070 initializes 13 actor slots; a present actor uses actor+0x252, while an empty position uses row 0. fn_3_BF6C0 contains the same initialization. The distinct setter fn_3_BC850 also reads the table. fn_8003A6B0 initializes the ground-mark texture and passes both floats unchanged to exact fn_8003A688, which halves them. fn_8003A550 uses the two half extents along and across each footprint. Stock DK (2) has 1.5 by 1.5; stock Blue Toad (29) has 1.2 by 1.2. Cloner df297cf does not copy this row.
- Replayed fn_3_BF070 and fn_8003A688 from stock and a Cloner DK-in-Blue-Toad game. Skipped the intervening GX texture setup. The active slot stored half extents (0.75,0.75) for retail DK, (0.6,0.6) for retail Blue Toad, and (0.6,0.6) for the cloned DK. Twelve empty actor positions retained the row-0 default, (0.6,0.6), on every run.
- fn_3_BD504 has a full switch draft in .agent/attempts/fn_3_BD504.patch. It corrects the history destination to +0x44C and updates the timer when the effect is active and simulation is advancing. The batter branch passes star IDs 1/2 to fn_3_CB538, 7/8 to fn_3_15F574, 3/4 to fn_3_160814. The pitcher branch dispatches 1/2, 7/8 and calls fn_3_15B79C(star == 12) for 11/12. The functions actually read these arguments; the current CB538 and 15B79C external headers have void stubs. The only instruction missing is an unreachable branch before the batter case bodies; retain the existing matches while applying.


## Footprint initializer work packet

The typed pool experiment in `.agent/attempts/fn_3_BF070.patch` builds with the current worker compiler. On the 232-byte initializer, objdiff rose from 63.1% to 85.24%. The native side-by-side check fell from 50 differing rows to 27. Each stadium has one mode byte at game .data+0x111A8 and three color bytes at +0x111B0. The 55 width/depth pairs start at +0x111C8. The game uses these extents for every one of the thirteen actors. Retail keeps the pool anchor and the default extent address in separate registers. The normal split gives the extents their own symbol and places neither array in this unit. The candidate shows the memory layout across these symbol boundaries. Use the object and relocation checks before assigning any data range to the unit.
