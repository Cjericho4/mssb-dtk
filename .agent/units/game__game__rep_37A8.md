
### Wall Ball throw origin and arm strength
The original fn_3_14471C selects an attachment for the active fielder. The check at game.rel .text+0x144764 treats raw character ID 38 as Petey (tag 9) and chooses 25 or 19 by throwing hand for all others. This is a second independent selector after the Exhibition pitcher setup at 73360. The resolved point sets both the launch position and the normal-throw velocity toward the target. In 384 native calls on stock plus four finished Cloner discs, we varied both model detail levels, both teams, both hands, and all four Wall Ball player positions. After normal field-stat setup, 192 calls differed from the matching stock body. Changing the source-model comparison at this site restored the position and initial velocity in all 192. No change to the game's raw roster IDs was required.

Separately validated 73360 against animated body matrices from Cloner outputs. For regular and charged pitcher clips (bank 5 sequences 3 and 1) at raw sample times 0, 3, 7 and 10, the native resolver produced 384 discrepancies in 768 cases. Remapping the comparison fixed all of them. The bank data and sampled skeleton are from the finished games; these are instruction and matrix checks.

The saved combined patch reconstructs Wall Ball launch (62 differing lines) and its stance input/update (56). The two remaining candidates are not credited as matches.
