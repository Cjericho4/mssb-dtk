# Minigame results effects

The results dispatcher `fn_3_E07DC` enables this effect at game.rel .text+0xE0D24. The call requires `g_d_GameSettings.minigamesEnabled` (+0x11). At frame 1 in game status 0x0E or 0x27, the dispatcher chooses the results actors. It can repeat an actor to show two beams. `fn_3_15FA58` records the requested actor indices. `fn_3_BBF94` calls `fn_3_15FB84` with this list.

The constructor selects a width class with the raw actor character ID (+0x252). Read one byte from game.rel .data+0x27ED8+ID. The two signed words at .data+0x27EC0+8*class specify the two half widths. Divide by 100000. The first width sets the camera-facing sides of the beam near its offset position. The second sets the sides at the actor position and the half width of a separate ground quad. `fn_3_15FF28` submits the geometry to GX.

| Character | Raw ID | Width class | Beam and ground half widths |
| --- | ---: | ---: | --- |
| Retail DK | 2 | 2 | 0.30, 1.80 |
| Retail Blue Toad | 29 | 0 | 0.15, 0.90 |
| DK cloned into Blue Toad | 29 | 0 | 0.15, 0.90 |

Twelve replays of the relocated retail constructor covered actor indices 0 and 3 and one and two entries per actor. Each active record gave the widths in the table. Unused records stayed inactive. Cloner `origin/main` at `df297cf` leaves this class with the destination. A body-matched minigame result effect would copy the one class byte from the clean body source to the destination. These results measure draw records. They do not measure a live minigame screenshot.

Apply `.agent/attempts/fn_3_15FB84.patch` for the complete constructor and renderer candidates. The renderer uses the fixed 0x2C-byte record stride and separate upper and ground quads. Its remaining differences concern register assignments and scheduling. The constructor still needs the shared data pool at +0x27EC0. Preserve the adjacent unit's existing exact fade-mask and list-setup functions.

The final renderer candidate differs on 39 instruction lines. The constructor candidate was 156 lines away. Both compile. The unit has no assigned .data split.
