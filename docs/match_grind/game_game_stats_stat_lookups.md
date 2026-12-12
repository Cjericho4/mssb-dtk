# game/game/stats/stat_lookups  (.text 100.00%, 3/3 functions matched)
Status: complete

## Chemistry lookup
- Read the row for character A. Use character B as the byte index. The reverse lookup uses a different row.
- For the human team outside exhibition play, add the Buddy Emblem bonus when active. Read the bonus from game.rel .data+0x5FEC. The retail value is 50. Cap the result at 100.
