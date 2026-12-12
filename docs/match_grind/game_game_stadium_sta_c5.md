# game/game/stadium/sta_c5  (.text 98.83%, 68/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 91.52 | The loader spills an extra word and misses part of the model setup. |
| processJungleObjectCollisions | pending | 96.54 | The type test reads a different object on the first iteration. |
| handleBarrelFiring | pending | 99.60 | The target keeps the cannon in r30. Our code keeps it in r29. |
| dkBarrelAdvanceMotion | pending | 99.86 | The inlined Klaptrap collision block swaps f29 and f30. |
| handleDKJungleBarrel | pending | 99.89 | The target keeps the fielder index in r28. Our code keeps it in r27. |

## loadDKJungle
dead ends:
- Access to the B154 slots through DKJungleBss adds a spill. Chaining the _34 allocation does not help.
worked:
- Use the barrel launcher, Klaptrap and draw hook tables at .data 0x1B820 to 0x1BA88.
next: Check the model helper and the u8 model index after the field models.

## processJungleObjectCollisions
dead ends:
- A shared last index for i and obj does not match. Reordering declarations does not help.
- At +0xD0 the target tests byte 0x9D using the incoming view pointer. The loop sets the next object pointer at +0x16C. The donor reads an uninitialized pointer.
next: Check the first shadow test at the caller. Do not assume a stadium object at the view address.

## handleBarrelFiring
dead ends:
- Direct flag subscripts or a byte pointer and the expanded fn_3_F4DAC body change the register allocation.
- A StadiumObject parameter loses the typed cannon fields.
worked:
- Split the launch lock and chance flags at AEE1 and AEE2. Read the contact position in mode 2 and the landing spot in mode 1.
next: Check the lifetime of the inline sound helper in both launch paths.

## dkBarrelAdvanceMotion
dead ends:
- Reordering the trigonometric locals or passing the combined coordinates directly to fabsInline does not fix the register pair.
worked:
- Assign z and x separately. Test PSVECMag directly. Call fn_3_F3A5C for the position and rotation.
next: Check the two unused trigonometric calls in fn_3_F2724 for an inline rotation helper.

## handleDKJungleBarrel
dead ends:
- A direct g_Fielders subscript or a combined knockout call breaks the match in dkBarrelKnockFielder.
- A wider parameter with a signed byte cast shifts more registers in the helper.
worked:
- Use an s32 collision result and test its low signed byte. Call fn_3_F3A04 on a wall hit.
next: Check the lifetime of the attached Klaptrap counter across the knockout call.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
