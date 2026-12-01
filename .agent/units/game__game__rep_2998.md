## Castle actor animation and collision

The castle actor selects animation banks by index. fn_3_E266C chooses the next bank when the current animation ends, advances actor bones, and records playback time. fn_3_E2B70 chooses an animation from the ball position, height, and motion. A moving ball and a stationary ball use different distance tests. fn_3_E3914 starts the appearance animation when the ball is in range and excludes four star swings.

fn_3_E2324 uses the forward matrix from bone 16 to test contact with fielders 2 through 8. After a collision it derives a launch direction and starts the reaction animation. Both collision paths use the stadium sound tables. The retail fielding call supplies an unsigned byte. The generic public declaration sign-extends this parameter. All seven indices are positive.

The saved fn_3_E3044 candidate differs only in the placement of the animation-index load. Load the launch angle into a local before multiplying by radians per degree. The fn_3_E4658 candidate leaves four register differences after PSVECScale. The offset and the rotation-zero constant have separate live addresses at that point.

fn_3_E3284 tests the ball’s movement segment against bone 16. A hit starts bank 7, freezes velocity, and selects a launch angle from the object definition. The cross product determines the direction of a 60-frame rotation. The larger update dispatcher attaches the held ball to bone 17. Its saved candidate includes the state behaviors and remains sensitive to the register assigned to the actor. The fn_3_E4CB0 candidate recreates the ten collision groups and transformed model bounds with 19 register-only differences.
