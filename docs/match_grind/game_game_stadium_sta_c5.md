# game/game/stadium/sta_c5  (.text 98.79%, 67/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 91.27 | The loader spills an extra word and misses part of the model setup. |
| processJungleObjectCollisions | pending | 96.36 | The type test reads a different object on the first iteration. |
| handleBarrelFiring | pending | 99.60 | The target keeps the cannon in r30. Our code keeps it in r29. |
| dkBarrelAdvanceMotion | pending | 99.86 | The inlined Klaptrap collision block swaps f29 and f30. |
| handleDKJungleBarrel | pending | 99.89 | The target keeps the fielder index in r28. Our code keeps it in r27. |
| dkKlaptrapRoamUpdate | pending | 99.97 | The target negates the turn angle in f1. Our code negates it in f30. |

## loadDKJungle
dead ends:
- Routing lbl_3_bss_B154 slots through DKJungleBss in the loader: 86.74 (extra spill), reverted.
- Chained `_34` alloc: -0.02, not applied.
worked:
- Moved .data 0x1B820-0x1BA88 into the unit (DKJungleBarrelLauncherTable, KlaptrapTable, DrawHooks types): 83.70 -> 87.41.

next: Check the model helper and the u8 model index after the field models.

## processJungleObjectCollisions
dead ends:
- `int last = objectCount - 1` feeding both i and obj: 94.94.
- Other declaration orders: 95.05, 94.84.
- The target tests offset 0x9D from the incoming view pointer at +0xD0. The loop sets the pointer for the next iteration at +0x16C. The donor uses an uninitialized pointer.
next: Determine if the first object can have a shadow. Do not assume a valid object at the view address.

## handleBarrelFiring
dead ends:
- `lbl_3_bss_AEE0[1]` used directly: 96.58.
- `u8* base` local with fn_3_F4DAC pasted: 90.66.
- Named statics for the flags: 97.62 (from 97.91).
- StadiumObject* parameter: -0.8.
worked:
- Split the launch lock and chance flags at AEE1 and AEE2. Read the contact position in mode 2 and the landing spot in mode 1.
next: Check the lifetime of the inline sound helper in both launch paths.

## dkBarrelAdvanceMotion
dead ends:
- Permuter search: nothing.
worked:
- Assign z and x separately. Test PSVECMag directly. Call fn_3_F3A5C for the position and rotation.
next: Check the two unused trigonometric calls in fn_3_F2724 for an inline rotation helper.

## handleDKJungleBarrel
dead ends:
- Permuter search: nothing.
- A direct g_Fielders subscript or a combined knockout call breaks the match in dkBarrelKnockFielder.
worked:
- Use an s32 collision result and test its low signed byte. Call fn_3_F3A04 on a wall hit.
next: Check the field type of the fielder index and the signature of processFielderKnockout.

## dkKlaptrapRoamUpdate
dead ends:
- Calling jungleStadiumObjectRelated instead of the pasted body: about -1.4.
- StadiumObject* parameter: -0.6.
- Permuter search: nothing.
- A single expression for the negative radians changes both load registers.
worked:
- Move the turn calculation and position offset to inline helpers. Split the dust tuning variables.
next: Check if the degree conversion is a one-argument helper.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
