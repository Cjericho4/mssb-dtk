# Naming conventions

How symbols and source files are named in this repo. [agents/label-symbols.md](agents/label-symbols.md) says how to find the evidence for a name and how to apply it. This file says what the name should look like.

These rules describe what the repo already does. Where existing names break them, leave the name unless you are renaming it anyway with new evidence (see "Weak names" below).

## Functions

- **Game code: `lowerCamelCase`.** `stadiumSelectControls`, `handleBallBounceAndRoll`, `updateOutfielderPositionBasedOnBallState`.
- **A subsystem prefix with an underscore** when the file or feature has one: `running_lerpBetweenBases`, `menuCamera_updatePreset`, `chainChomp_updateItemSparkleFly`, `minigameWinnerStars_initEffect`. Use the prefix its neighbours already use. Don't invent a second prefix for the same feature.
- **Existing short prefixes stay.** Minigames and menus have established abbreviations (`bOD_`, `pP_`, `sD_`, `mm_`, `bB_`, `ccs_`, `css`). Use them for new names in the same feature. Spell out a new prefix in full unless it would be very long.
- **Verb first** for things that act: `init`, `update`, `draw`, `load`, `unload`, `set`, `get`, `check`, `handle`, `calc`. Use `update` for per-frame functions, `init` for one-time setup and `draw` for render calls, as the code around them does.
- **Library code keeps its library's names.** Dolphin SDK (`GXSetCopyFilter`, `OSGetTick`, `__OSInitMemoryProtection`), MusyX (`sndFXCtrl14`, `macHandleActive`), MetroTRK and HVQM4 use the names from their SDKs and reference sources, including leading underscores and their own case style. Never apply the game's style to them.
- **No addresses in real names.** `fn_8001C67C_animation` is still a placeholder.

## Data

- **Globals: `g_` + `PascalCase` or `lowerCamelCase`**, matching the module's existing style: `g_RunningLogic`, `g_d_GameSettings`. debug.rel uses `g` + `PascalCase` (`gVoice2Index`, `gSeMode`); keep that inside debug.rel.
- **File-local statics: `s` prefix** where the module already does it (`sCardIcon`).
- **Constant tables: say what the table maps.** `batterRunDelayFrames`, `stadiumHazardSoundIDs`, `menuCameraPresets`. Float and double constants that compilers pool keep their `@1234` names. Name a pooled constant only if the source declares it by name.
- **File descriptor tables** follow [file_descriptor_tables.md](file_descriptor_tables.md): `PascalCaseFiles` for a table, `...FileDescriptor` for one descriptor.
- **Split a mixed symbol before naming it.** If one `lbl_` covers a table plus pointers, or two structs, split it in `symbols.txt` first (as `rep_0F60`'s `lbl_2_data_2FDC0` was). A whole-symbol name over mixed data misleads.

## Source files

- **`snake_case.c`**, named for what the file does: `stadium_select.c`, `team_management_screens.c`, `captain_model_load.c`.
- **Library code goes in `libs/`,** one folder per library, each with its own `src/` and `include/`: `Dolphin` (the SDK), `PowerPC_EABI_Support` (the C library and runtime), `TRK_MINNOW_DOLPHIN` (the debugger stub), `Musyx`, `C3` (the character pipeline) and `HVQM4`. A new library gets its own folder, and its object prefix goes in `LIB_SOURCE_DIRS` in `configure.py`. `src/` and `include/` hold only the game's own code.
- **The folder is the category.** `src/game/<category>/` for the match REL (see [file_map.md](file_map.md)). `src/menus/` folders such as `captain_select/` are used once a category has more than one file. `src/` has one folder per module: `main/` (main.dol), `game/`, `menus/` and `debug/`. DOL game code goes in a subsystem folder under `src/main/` (`system/`, `graphics/`, `frontend/` and the others in [file_map.md](file_map.md)), and its headers under `include/main/`.
- **Placeholder file names:** `File_0x<address>.c` (DOL), `rep_XXXX.c` and `text_XXXXX.c` (RELs). `text_XXXXX.c` units in menus.rel are address-window cuts, not recovered file boundaries, so one may belong with its neighbour. Merge units only when the evidence shows where the real boundary is, and keep splits changes in their own commit.
- **Generic descriptive names are fine.** When the evidence shows what a file does but not what the developers called it, a plain name like `star_effect_glow.c` beats keeping `rep_0730.c`. Tag it `inferred` in `file_map.md`.

## Weak names

Some existing names hedge: `stadiumScreenAnimations_maybe`, `stadiumRandomRelated`, `cssCheckSomethingAboutCharacters`. A name containing `maybe`, `Related`, `Something`, `unk` or `probably` counts as weak. Replace a weak name when you have high-confidence evidence for a better one, and list the change separately in your report so a reviewer sees it. Correct a name that isn't weak only on evidence that contradicts it.

Don't add new weak names. If you can't name it plainly, leave the placeholder or use a generic descriptive name.
