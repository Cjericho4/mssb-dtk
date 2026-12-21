# game/game/stadium/sta_c5  (.text 99.93%, 72/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 99.40 | The barrel loop zeroes and the Klaptrap pointer use different registers. |

## loadDKJungle
dead ends:
- Access to the B154 slots through DKJungleBss adds a spill. A direct barrel index also spills the animation ID.
- A single actor pointer for the bone parameter store and update changes the table loads.
worked:
- Use the barrel launcher, Klaptrap and draw hook tables at .data 0x1B820 to 0x1BA88.
- Add the model counts in s32. Narrow the count before adding the four effect slots.
- Keep the actor index local to each barrel. Use it for both the model and the first animation byte.
- Increment idx before i in the Klaptrap animation loop. The barrel animation loop uses the same order. This matches the instructions at +0x338 and +0x33C without changing the initializers.

dead ends:
- A byte counter for the barrel animation slot can reduce the number of register differences. It adds separate zero loads and lowers the full score. A separate byte offset and an inline actor getter also failed to match.
- Barrel loop zeroes: `objIndex = i = 0` with the actor index set after, in the `for` or from `i` (99.02); the actor index chained with `i` either way (98.93, 98.20); all three chained (98.93); both counters in the `for` initialiser (99.02).
- The actor index reusing klapCount, modelCount or barrelCount (99.03, or 99.06 with no block copy), the block copy removed (98.99) or reusing one of those locals (98.99).
- Changing the barrel counters and the lifetime of the Klaptrap index reduced the raw instruction differences from 51 to 43. The object score fell from 99.36 to 99.25. Compare the register operands before using that count.
next: Before the barrel loop the target loads zero into the loop counter (r30), stores that register to objIndex and copies it to the actor index (r28) and the object byte offset (r14). Ours stores the offset's zero and loads a second zero for the actor index. The counter and actor index registers are also swapped through the loop.

## Jungle draw order

At game.rel .text+0xF6154, the first shadow test reads byte +0x9D from the incoming view address. At +0xF61F0, the loop sets the base for the next object. The only caller passes the view from getCameraByMode(0). The first read, if the last object has a shadow, is at cameras[1].proj + 0x35 in bytes. It does not identify a stadium object. Keep the incoming address until the loop advances.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
