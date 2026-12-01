# Character model loading

`fn_3_6B870` unloads absent runners from model slots 10–12 using base occupancy. At three outs it unloads all four batting-side slots, with the slot 9 exception for mode 2/submode 15. The final loop clears the model-slot pointers separately. Reuse the function's loop index in each occupancy loop. An inline helper changed the induction registers.

`fn_3_6BD6C` starts fielding model loading. When game status is 9, it checks all nine roster rows on both teams. Unique index 25 at byte 2 of `lbl_800E8558[charID]` forces fielding arm 0 and batting stance 1. The stock DOL has this index only for the four Magikoopas, IDs 33–36. A clone that keeps this table identity can acquire these overrides. The remaining 21 differing lines are register assignments for the roster pointer and the two byte constants. The fielding-loader result uses double negation for the original epilogue.
