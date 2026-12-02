
## Automatic pitcher substitution

`fn_3_1D86C` filters the fielding team's nine roster slots by the condition returned by `fn_3_6D564` and prefers a replacement with a different CharacterClass (stats+0x31). It uses a random eligible slot, then swaps the pitcher and the replacement field position by roster slot. For clone tests, two DKs can share a model and still have different class bytes. Compare their slots and field positions after the substitution. The candidate reproduces the instructions with 18 schedule/register differences; see the saved patch. No live match was run for this test.
