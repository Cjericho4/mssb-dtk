# main/Unknown/File_0x8004b284

Status: in progress (first pass done; the one function drafted)

Unit: 0% (no percentage) -> 92.79%.  .text 92.8%; .data (lbl_800FBF10 tables, two jump tables) left extern/compiler.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8004B284 | 1128 / 1128 | 0 | 92.79 | pending |

What it is: spawns the stadium-coloured impact/foot effect for an actor. fn_8004B284(obj, kind, colourIndex, frame): kinds 0x1A, 0x1B, 0x30 and 0x32..0x34 each pick a per-actor-state frame window (two s16 tables each: window start/end, from lbl_800FB798..lbl_800FBC3C);
when the frame is inside the window it builds a direction from the actor's angle (obj+0x44), looks up the effect node (nodes table at lbl_800FBF10+0x214 indexed by character and kind slot) through getAnimRelatedCoordinates (falling back to the actor position),
sets texture and colour (colour table at lbl_800FBF10+0x1EC) in the matching burst record and, by colour index, calls fn_8002955C then fn_80030D88 (indices 1/3/7) or only fn_80030D88 (0,2,5,6,8,10..12; 4 and 9 spawn nothing).
Skips entirely when lbl_80366158[0x28] == 1.

## Log
- [S1] lbl_800FBF10 modelled as one struct: burst[3] (0x50 each), aux[3] (0x54 each), colors[13][3] at 0x1EC, nodes[] at 0x214 (the target addresses all four through one base register: `ImpactEffectData* d = &lbl_800FBF10` local -> +10%).
- [S1] two switches on kind for the burst / aux pointers (compare chains in the target), a jump-table switch for the windows (cases 0x1A..0x34 sparse) and one for colour index.
  next: ours stores dir.y before the call to cos (target after), `hi < 0` branch polarity (`bge; b end` vs `blt`), node table index arithmetic form (`d+0x214` base + byte offset), one extra mr of the table base.
- readability pass: not applicable.

## Open questions
- Names: kind numbers are animation ids (no enum); ImpactEffectData is inferred.
