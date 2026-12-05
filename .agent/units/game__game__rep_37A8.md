
### Wall Ball throw origin and arm strength
The original fn_3_14471C selects an attachment for the active fielder. The check at game.rel .text+0x144764 treats raw character ID 38 as Petey (tag 9) and chooses 25 or 19 by throwing hand for all others. This is a second independent selector after the Exhibition pitcher setup at 73360. The resolved point sets both the launch position and the normal-throw velocity toward the target. In 384 native calls on stock plus four finished Cloner discs, we varied both model detail levels, both teams, both hands, and all four Wall Ball player positions. After normal field-stat setup, 192 calls differed from the matching stock body. Changing the source-model comparison at this site restored the position and initial velocity in all 192. No change to the game's raw roster IDs was required.

Separately validated 73360 against animated body matrices from Cloner outputs. For regular and charged pitcher clips (bank 5 sequences 3 and 1) at raw sample times 0, 3, 7 and 10, the native resolver produced 384 discrepancies in 768 cases. Remapping the comparison fixed all of them. The bank data and sampled skeleton are from the finished games; these are instruction and matrix checks.

The saved combined patch reconstructs Wall Ball launch (62 differing lines) and its stance input/update (56). The two remaining candidates are not credited as matches.

Regression vectors are saved in .agent/attempts/fn_3_14471C.cloner-receipt.json. The receipt includes the four disc layouts and before/after coordinates from the rested and animated models. Wall Ball handles arm strength differently from Exhibition. In 576 original-code launches the fixed-geometry result was identical and nonzero for arm values 100, 150, 200, 220 and 255. This included the unmodified authored 220 from both finished test discs. A Wall Ball playtest alone cannot detect the Exhibition arm-220 failure.


### fable-1, 2026-12-04/05 session
Matched: fn_3_142030, 142088, 14423C, 14402C, 143770, 14443C, 144ADC, 142570, 143358, 146408, 1430D0, 1439EC, 142DB4.
Near-misses (code is in src with a `Non-matching:` note above each function):
- fn_3_14471C: 33 lines schedule (delta.x f3/f4, lob branch conversions).
- fn_3_141C8C: 13 lines; target keeps bss->texData in r4 for the first-texel read and the fill loop.
- fn_3_142C18: 7 lines registers (target r29, walker r28, i r27); an unused local between i and target moves ranks.
- fn_3_142284: registers only (target ptr r28 / _1B50 walker r27 / controller r26 rotation).
- fn_3_1428F0: 9-11 lines in the prologue (base `g + player*4` should become `target` in place in r29).
- fn_3_145B98: 3 lines (`stw r4, 8(r1)` reuses the live zero register for the first open-panel index).
- fn_3_146A90: ~100 lines registers + the inlined pulse-texture fill is not unrolled in the target.
Untouched: fn_3_144CB8, fn_3_1453BC.
Patterns: see .agent/lessons/2026-12-04-fable-1.md. Later finds: separate `dx2`/`dz2` locals stop fmadds
(fn_3_143358); a `Fielder*` local before the velocity math fixed the fn_3_1430D0 family; pass
`item->unk_0x2F[0]` straight to the inline instead of through a local (fn_3_1439EC); `s32 charID` local (fn_3_142DB4);
frame update fn_3_146408 = inlines of the stand-alone twins, which must stay written out.
Header retypes with asm evidence: MinigameRandomTarget.active -> s8, MiniGameStruct._1C92 -> s8.
TODO: lbl_3_data_21E24 is indexed as f32[] ([2], [8]..[11], [13], [15]); give it a struct.
