# Character model loading

`fn_3_6B870` unloads absent runners from model slots 10–12 using base occupancy. At three outs it unloads all four batting-side slots, with the slot 9 exception for mode 2/submode 15. The final loop clears the model-slot pointers separately. Reuse the function's loop index in each occupancy loop. An inline helper changed the induction registers.

`fn_3_6BD6C` starts fielding model loading. When game status is 9, it checks all nine roster rows on both teams. Unique index 25 at byte 2 of `lbl_800E8558[charID]` forces fielding arm 0 and batting stance 1. The stock DOL has this index only for the four Magikoopas, IDs 33–36. A clone that keeps this table identity can acquire these overrides. The remaining 21 differing lines are register assignments for the roster pointer and the two byte constants. The fielding-loader result uses double negation for the original epilogue.

### Confirmed in two finished Cloner ISOs
The field-model initializer modifies in-memory hand settings on its first call when game status is 9. No change was observed at status 8 or 10, or when the initializer had already run. Game status 9's player-visible name is unconfirmed.

Both ISOs had DK in Red Magikoopa slot 34, Magikoopa in Yellow Toad slot 30, and DK in Blue Toad slot 29. The Cloner's authored override was left throwing / right batting in every slot. With Source UI, slot 34 kept those settings while slot 30 changed to right throwing / left batting. With Donor UI, slot 34 changed and slot 30 kept them. Slot 29 kept the settings both ways. This is the unique-family byte at DOL 0x800E8558 + 6 × raw ID + 2, independent of the raw ID itself. Inspect it separately from the field hand-anchor bone. A UI-only option can otherwise affect authored hand settings.

Both teams, three statuses, fresh/repeated initialization and three loader return values were covered (1,296 roster-row comparisons). These tests executed the original PowerPC loop and intercepted the two asynchronous model service calls. A source-level near-match now differs by only the two constant register assignments (13 output lines) with an explicit animation state pointer; see .agent/attempts/fn_3_6BD6C.patch.
