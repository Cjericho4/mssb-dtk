# CPU batting and steals

The CPU uses the active character ID to select one of 54 BatterHitbox rows. fn_3_1F998 clamps the AI position to that row, then applies the bat offsets and handedness. fn_3_1E7F4 uses batter class, handedness, pitch zone and difficulty for the swing decision. fn_3_1E4B8 checks the actual runner speed and character class for steals. fn_3_1EFE4 indexes the three adjacent windup counters in reverse pitch-type order when timing a charged swing.
