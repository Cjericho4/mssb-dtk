# game/game/stadium/sta_c5  (.text 99.81%, 69/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 99.39 | The first two loops use different registers and counter setup instructions. |
| processJungleObjectCollisions | pending | 96.54 | The type test reads a different object on the first iteration. |
| handleBarrelFiring | pending | 99.60 | The target keeps the cannon in r30. Our code keeps it in r29. |
| dkBarrelAdvanceMotion | pending | 99.86 | The inlined Klaptrap collision block swaps f29 and f30. |

## loadDKJungle
dead ends:
- Access to the B154 slots through DKJungleBss adds a spill. A direct barrel index also spills the animation ID.
- A single actor pointer for the bone parameter store and update changes the table loads.
worked:
- Use the barrel launcher, Klaptrap and draw hook tables at .data 0x1B820 to 0x1BA88.
- Add the model counts in s32. Narrow the count before adding the four effect slots.
- Keep the actor index local to each barrel. Use it for both the model and the first animation byte.
- The barrel loop counter initialised before the actor index and the actor index incremented first in both loops: 99.40. Not in the source (a 0.01 gain). The lines below were measured on that form.
- Barrel loop zeroes: `objIndex = i = 0` with the actor index set after, in the `for` or from `i` (99.02); the actor index chained with `i` either way (98.93, 98.20); all three chained (98.93); both counters in the `for` initialiser (99.02).
- The actor index reusing klapCount, modelCount or barrelCount (99.03, or 99.06 with no block copy), the block copy removed (98.99) or reusing one of those locals (98.99).
next: Before the barrel loop the target loads zero into the loop counter (r30), stores that register to objIndex and copies it to the actor index (r28) and the object byte offset (r14). Ours stores the offset's zero and loads a second zero for the actor index. The counter and actor index registers are also swapped through the loop.

## processJungleObjectCollisions
dead ends:
- A shared last index for i and obj does not match. Reordering declarations does not help.
- At +0xD0 the target tests byte 0x9D using the incoming view pointer. The loop sets the next object pointer at +0x16C. The donor reads an uninitialized pointer.
next: Check the first shadow test at the caller. Do not assume a stadium object at the view address.

## handleBarrelFiring
dead ends:
- Direct flag subscripts or a byte pointer and the expanded fn_3_F4DAC body change the register allocation.
- A StadiumObject parameter loses the typed cannon fields.
- Expand one or both sound calls, share the sound ID, volume or voice local, and cache the cannon in either launch path. All retain or worsen the swap.
worked:
- Split the launch lock and chance flags at AEE1 and AEE2. Read the contact position in mode 2 and the landing spot in mode 1.
- Mode 2 tail order: sound before the mode store 98.66, mode before the barrel flag 98.71, sound first 97.25, sound ID through a local: same.
next: In the target the helper's stadium ID is r29 in both launch paths and the settings base takes the cannon's r30 in mode 1 and r31 in mode 2. Ours gives the stadium ID r30 in mode 1.

## dkBarrelAdvanceMotion
dead ends:
- Reordering the trigonometric locals or passing the combined coordinates directly to fabsInline does not fix the register pair.
- The fielder collision twin uses the same formula. Capturing the first two unused results, extracting a rotation helper, negating the second sine early and folding the cosines into the expression still leave the swap or regress fn_3_F2724.
worked:
- Assign z and x separately. Test PSVECMag directly. Call fn_3_F3A5C for the position and rotation.
next: Check the two unused trigonometric calls in fn_3_F2724 for an inline rotation helper.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
