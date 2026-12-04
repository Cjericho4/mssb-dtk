# main/Unknown/File_0x8004b284

Status: in progress (second pass: fn_8004B284 exhausted at 99.73% objdiff / 99.86% report; not flipped)

Unit: 0% (no percentage) -> 92.79%.  .text 92.8%; .data (lbl_800FBF10 tables, two jump tables) left extern/compiler.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8004B284 | 1128 / 1128 | 0 | 99.73 | exhausted |

What it is: spawns the stadium-coloured impact/foot effect for an actor. fn_8004B284(obj, kind, colourIndex, frame): kinds 0x1A, 0x1B, 0x30 and 0x32..0x34 each pick a per-actor-state frame window (two s16 tables each: window start/end, from lbl_800FB798..lbl_800FBC3C);
when the frame is inside the window it builds a direction from the actor's angle (obj+0x44), looks up the effect node (nodes table at lbl_800FBF10+0x214 indexed by character and kind slot) through getAnimRelatedCoordinates (falling back to the actor position),
sets texture and colour (colour table at lbl_800FBF10+0x1EC) in the matching burst record and, by colour index, calls fn_8002955C then fn_80030D88 (indices 1/3/7) or only fn_80030D88 (0,2,5,6,8,10..12; 4 and 9 spawn nothing).
Skips entirely when lbl_80366158[0x28] == 1.

## Log
- [S1] lbl_800FBF10 modelled as one struct: burst[3] (0x50 each), aux[3] (0x54 each), colors[13][3] at 0x1EC, nodes[] at 0x214 (the target addresses all four through one base register: `ImpactEffectData* d = &lbl_800FBF10` local -> +10%).
- [S1] two switches on kind for the burst / aux pointers (compare chains in the target), a jump-table switch for the windows (cases 0x1A..0x34 sparse) and one for colour index.
  next: ours stores dir.y before the call to cos (target after), `hi < 0` branch polarity (`bge; b end` vs `blt`), node table index arithmetic form (`d+0x214` base + byte offset), one extra mr of the table base.
- readability pass: not applicable.

## [O2] session (2026-12-03): 92.79 -> 99.73
- data split into the objects the target addresses separately (section-base rule, see docs/matching_notes.md):
  lbl_800FBF10 / BF60 / BFB0 (burst records, ParticleBurstParams), lbl_800FC000 / 054 / 0A8 (ImpactAuxParams, 0x54),
  lbl_800FC0FC u8[13][3] colours, lbl_800FC124 u16[32][7] nodes; ImpactEffectData and its `d` local removed -> 93.95; .data 100%.
- `if (lo < 0.0f || hi < 0.0f) return;` (target falls to one exit), dir.y stored after dir.z, switch cases ordered
  0x32..0x34 / 0x1A..0x1B / 0x30, the `colorIndex <= 12` wrapper dropped (the switch ignores other values) -> 97.18
- node lookup: `ch = findCharacterID(((s8 *)obj)[0x252])` into an s32 local, then lbl_800FC124[ch][idx] with
  ((s8 *)obj)[0x254] -> 99.73 (flat [ch * 7 + idx] 98.40; u8 / s8 local 99.52).
- remaining: r5/r6 swap between the aux pointer and colorIndex * 3. Tried: aux typed ImpactAuxParams* / void**,
  declaration swap, colour row pointer (99.43), no NULL init for aux (98.86) / burst (98.73), u32 colorIndex, default
  case, aux store from burst->texture (99.52), sweep --perm (no gain). -> exhausted.
- symbols.txt split proposal (not done): lbl_800FBF10 0x1EC -> 0x50 plus objects at 0x800FBF60, 0x800FBFB0 (0x50),
  0x800FC000, 0x800FC054, 0x800FC0A8 (0x54); lbl_800FC0FC 0x1E8 -> 0x27 (+pad) plus a 0x1C0 object at 0x800FC124.

- [O3 bonus, 2026-12-04] `((s8 *)obj)[0x252]` in the twelve window-table indexes (instead of `(s8)obj[0x252]`):
  no change (99.73, same code). The node lookup already uses the form. Reverted; the remaining diff is still
  the r5/r6 swap between aux and colorIndex * 3.

## Open questions
- Names: kind numbers are animation ids (no enum); ImpactEffectData is inferred.
