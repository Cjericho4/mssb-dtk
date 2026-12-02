
### Raw clone IDs in roster shuffles
Matched the 752-byte signed-count word shuffle at 9E078. The byte adapter at 9DC18 widens entries, uses the same permutation, then narrows each result. Original PowerPC code ran for 2,496 calls across both APIs, both random sources, and game modes 0, 2 and 7. Equal initial random states gave the same permutation for valid common counts. Every case preserved distinct clone-slot IDs, repeated entries and neighbor sentinels, including zero count. Raw IDs can remain independent through this step in roster assembly.

The byte roster shuffle draft is saved in .agent/attempts/fn_3_9DC18.patch. Its 1,120 bytes differ in six register names. Both remaining differences select r0 instead of r4 for the signed random remainder before its absolute value. The matched 9E078 implementation preserves the retail word version independently.
