# Pitcher gameplay

- `fn_3_70EF4` maps the curve stat through the special-pitch preset and the control stat through the response range. Controller direction changes the velocity. Releasing the input decays it toward zero.
- `fn_3_70B94` uses two separate Egg Ball bounce parabolas. The second peak is based on the remaining frames until the ball reaches the plate. Use the signed five-word signature from `src/Unknown/gap_8002244C.c` for the range mapping.
- `fn_3_6FB98` and its hit-by-pitch case in `fn_3_75560` share an exact inline. On contact with the ground, index the bounce table by stadium. Replacing the index with a local table pointer changes register allocation. `pitchBounceDrag` preserves the two fused-multiply operand registers. The earlier `fn_3_6FA28` draft has the same core bounce sequence.
- `fn_3_703EC` passes zero into the stat tracker. See the open shared-header request for `fn_3_7A154`.
- `fn_3_6FDA0` seeds the deflection angle with `StaticRandomInt1 % 257 - 128` and scales planar speed with `0.1 + 0.01 * (StaticRandomInt2 % 10)`. Its saved patch has a 16-line scheduling/allocation difference around speed calculation. `fn_3_6FFC4` inlines the same calculation.

## Cloner UI selection changes hit-by-pitch bounds (GYQE01)

The field named `bodyType` in `fn_3_70280` is byte 2 of each six-byte row at DOL 0x800E8558. Cloner `df297cffeccc` uses that same byte for the source/donor UI choice. The pitch reads three bytes at game.rel .data+0x76FC+3*family: maximum forward distance, maximum sideways distance, and magnitude of the opposite sideways bound. The latter is negated. These are centi-units in batter coordinates, mirrored horizontally for left-handed hitters. Both DK and Blue Toad have a maximum forward distance of 100. DK (family 2) accepts sideways offsets -40 through +80; Blue Toad (family 13) accepts 0 through +50.

Regression: build DK on Blue Toad (slot 29) twice with identical stats, paint and animation, varying only `--ui source` vs `--ui donor`. Extract game.rel from each finished game via its DOL disc descriptor. Run its original 0x16C bytes from .text+0x70280 with the corresponding DOL family table and REL data loaded. Set normal gameplay, batter position (0,0), no swing, no called strike, pitch x=0.65 / z=0.50. The routine wrote 1 to batter+0x93 on source UI and left it 0 on donor UI. A mirrored left-handed case gave the same split. The centered pitch hit both. A swing, a prior strike, x=0.90, and z=1.10 each suppressed HBP in both. The retail DK and Blue Toad controls and an independent two-DK tournament ISO agreed. 84 isolated PowerPC invocations (4 builds x 3 slots x 7 cases), using Unicorn 2.1.4. No live inning was simulated. A fix must separate this gameplay lookup from the UI family on cloned slots while retaining each stock character’s bounds. Do not change the shared family-13 row: that would also resize ordinary Toads.

## Per-slot pitch stats and the fastball overflow

`fn_3_72CA8` derives game-time pitch values from the current roster slot. The saved 1,124-byte candidate differs by seven instruction scheduling lines in the fastball boost; the remainder reproduces the calculation. For charge mode 3 or non-captain special pitch type 2 it multiplies FastBallSpeed by retail float 1.05 (.data+0x5F30), truncates and stores a single byte at pitcher+0x14A. For an ordinary pitch, the condition check uses the fielding team and pitcher roster slot rather than a family ID. A captain star takes its own preset and sets the three effective skill values to 100.

Using Cloner df297cffeccc API, create three DK clones on slots 29/30/31 with `fastball_speed` overrides 243, 244, 255. Read the values from the finished ISO stats.0 (+0x6CF8800, 0xA0-byte rows, byte 1). In that same disc’s .text+0x72D84..0x72EA4, run the actual instructions against each value. For charge 3 and non-captain 2 alike, expect speed bytes 255, 0, 11; untouched DK (165) gives 173. All 256 inputs were exercised for both branches. The Cloner accepts 0..255; 244 is the first input to wrap on these paths. This measures the computed byte, not on-screen velocity. Preserve the 243/244 boundary when adding stat validation.

## Pitch flight after the stat byte wraps

`fn_3_72768` converts the computed pitch-speed byte into forward velocity and simulates when the ball crosses the plate. The source candidate covers the full function but still differs in floating-point register allocation, instruction scheduling, and the setup of temporary values.

For the three edited DKs in the preceding fixture, execute the finished game's .text+0x72868..0x72A2C after obtaining the actual speed byte. Use the retail speed scaler 240, deceleration 0.998, pitch preset 0, release z=18.44, and target z=0.5. Stock DK (165) set z velocity to -0.720833 and reached the plate on iteration 26. The 243 clone set -1.0625 and crossed on iteration 18. The 244 clone wrote -0.0, never reached the plate, exhausted the game's bounded prediction loop, and left the supplied zero arrival frame untouched. The 255 clone wrote -0.0458333 and crossed on iteration 767. The two blocks were run with the original PowerPC instructions. This test does not determine how a full live match recovers from that pitch.

Cloner regression priority: warn or reject a selected fastball value that wraps the boosted calculation. Keep these four cases to distinguish arithmetic overflow from the intentional slowdown due to stamina.

### Inlined HBP check during pitch processing

The pitch update `fn_3_71248` contains its own compiled copy of the HBP logic at game.rel .text+0x72060..0x721B8; pitching paths call this parent routine. The family-byte instruction is at .text+0x72134. The standalone `fn_3_70280` also reads byte 2. A patch that edits just the standalone helper misses this path. Running the inlined block in a second 84-case PPC matrix reproduced the same slot- and UI-dependent HBP outcome. Inputs for registers r27/r28 were the pitcher/minigame addresses loaded at the start of the parent. Preserve both the normal-play and early-exit checks when testing a fix.
