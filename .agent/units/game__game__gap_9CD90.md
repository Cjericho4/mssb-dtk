
### Raw clone IDs in roster shuffles
Matched the 752-byte signed-count word shuffle at 9E078. The byte adapter at 9DC18 widens entries, uses the same permutation, then narrows each result. Original PowerPC code ran for 2,496 calls across both APIs, both random sources, and game modes 0, 2 and 7. Equal initial random states gave the same permutation for valid common counts. Every case preserved distinct clone-slot IDs, repeated entries and neighbor sentinels, including zero count. Raw IDs can remain independent through this step in roster assembly.
