# main/Unknown/File_0x800494cc  (.text 74.63%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| gameSettingsControllerInputs | pending | 74.63 | ordering and register allocation: the target sets its r8 flag before the gameSetUpStep checks, loads the Static base before the g_d base, and keeps port in r7 (ours uses r6); many argument mismatches follow from that shift |

## gameSettingsControllerInputs
worked:
- gameSettings base pointer assigned after the player check, not at the top (the target does not load it early)
- isMine as an explicit BOOL set by two if statements, not an || expression (kept)
next: move the top-level loads (Static base, and the port*6 controllerInputs address) ahead of the gameSetUpStep test. Check whether port is copied into a separate u8 local.

## Open questions
- extab @etb_80006078 and extabindex are 0%. The data differs. The target's frame is Large Frame with saved GPR r30-r31. Recheck once the function reaches 100%.
- gameSetUpStep is declared locally as u8[0x64] (offsets 0x5D and 0x5E are read). captain_select.c declares gameSetUpStruct_t, a different type. There is no shared header declaration.
- The Static_Stats_Tables 0x48B0 write is a raw byte store into the _48AF[4] padding of Static_MSSB_Data. It needs a named field if one is found.
- Static_Stats_Tables.playerNumberByPort[port] is stored again with the same value. It looks like a no-op, but it is kept for codegen.
- Enum-shaped values left as literals: updateCharacterSelectProcessCode codes 0x2A, 0x2B, 0x30, 0x31; sndFXRelated and sndFXStartEx ids; changeScene(0xF, 6); menuNumber 0x7 and 0x15; gs[0x34], gs[0x35], gs[0x36], gs[0x65] and gs[0x69] are unnamed.
