# Batting contact and trajectory

- `atBat_batter` updates the charge meter, decides whether a bunt or swing connects, and gives the lead runner the batter's X and Z coordinates. The pre-swing update is inlined in retail.
- `calculateVerticalAngle` chooses captain and non-captain star swing ranges before it uses the ordinary launch-angle weights. Normal weights depend on the player's high/low tendency, slap or charge swing, easy batting, and contact quality. Toy Field and Bob-omb Derby use different tables. Barrel Batter uses fixed angles.
- The ordinary swing applies vertical input to the weighted categories. Angles outside +/-90 degrees turn the ball's horizontal direction by half a turn. This uses the game's 4096-unit circle.
- `calculateContactAndHitType` has a 33-line candidate in `.agent/attempts/calculateContactAndHitType.patch`. It reconstructs the capped contact stats, handedness, character-specific near/far reach, and contact-zone thresholds. The remaining differences are floating-point instruction order and register selection.
- `calculateHitVariables` has a 17-line candidate in `.agent/attempts/calculateHitVariables.patch`. The differences are in the initial star-hit assignment. The draft reconstructs the DK/Diddy banana's start and end frames and its direction from batting hand. Both patches are relative to this unit and apply independently.
