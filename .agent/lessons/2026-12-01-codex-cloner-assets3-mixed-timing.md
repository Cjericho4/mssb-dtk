# Separate body and animation sources in one clone

On Cloner `origin/main` (`df297cf`), build a Mario body in slot 29 (Blue Toad) and select Luigi as the animation source. The retail source IDs are Mario 0, Luigi 1 and Blue Toad 29. Use `--source mario --slot 29:blue --anims 29:luigi`. Reopen the resulting ISO and read the disc descriptors from the final DOL. All tracks 2 through 18 and the ARAM copy of track 15 (master entry 461) matched Luigi. The final DOL, game.rel text and game.rel data matched the corresponding extracted build used for instruction replay.

| Source or test | Forward slide 0x32, starting frame | Back/home slide 0x34, starting frame | First release flag tick, throw 0x1E |
| --- | ---: | ---: | ---: |
| Retail Mario | 34 | 34 | 30 |
| Retail Luigi | 25 | 25 | 32 |
| Retail Blue Toad | 34 | 34 | 31 |
| Mario body, Luigi banks in slot 29 | 34 | 34 | 31 |
| Same mixed fixture, five bytes from Luigi in memory | 25 | 25 | 32 |

The slide tests set the remaining countdown to 10 and observed r8 at the real `AnimateCharacter` call in `fn_3_631AC`. The throw test ran the elapsed-frame comparison and store in `fn_3_61228` for ticks 27–33. It observed the receiver state byte at fielding+0x10A. For the positive control, replace only .data+0x7760 columns 2/4 and .data+0x7D24 columns 0/1/2 in the mixed clone's emulated data. The control kept both the Mario body and the Luigi banks.

Retail has 32 distinct sets of the 17 ANIM descriptors among its 53 playable IDs. Nine sets are shared by multiple IDs. For every shared set, all five timing values are identical. For example, Blue Toad shares its banks and values with all other Toad colors. These results directly establish the frame arguments and the engine's release tick. Using the selected clean animation source (`plan.anims`) for these five columns in gameplay mode is a patching recommendation inferred from these controls. The game selects a raw roster slot at runtime. The test does not measure rendered hand-to-ball contact or complete an Exhibition play.

Keep slide action-window and recovery bytes 0/1/3 separate. Leave throw row columns 3/4 pending proof of their consumers. Use separate byte spans for the noncontiguous slide columns. Read all source data from the clean image to support simultaneous cross-slot replacements.
