# main/Unknown/File_0x800494cc  (.text 99.87%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| gameSettingsControllerInputs | pending | 99.87 | player-number check only: the target loads the raw byte into r4 (stored back) and extsb's into r5 (compared); ours swaps r4/r5 |

## gameSettingsControllerInputs
worked:
- early returns for the guards; `GS` byte-view macro, no hoisted gameSettings pointer local (sibling File_0x80049220 shape)
- `u8 isMine` (target uses `clrlwi.`), not BOOL
- the player-number write-back moved after the PlayerPorts checks, through `pn = &playerNumberByPort[idx]` (lbz/addi pair instead of lbzu)
- PlayerPorts checks as a 2-trip loop: keeps the g_d_GameSettings base across both compares
- input copied field by field into a `controllerInputStruct inputs` local (promoted to registers); zeroing it first, or skipping currentHeldInput, scores the same
- `cursor` is s32 read as `((s8 *)&gameSettings)[0x65]` after the 0x69 copy: removes `extsb; mr`
- `!= GAME_TYPE_TOY_FIELD ? 4 : 2` order; nested `if (mode == 0) 4 else 3` wrap; `else if (DOWN)`
- `int idx = port` index local (port lands in r7)
- `u8 mode = GS[0x36]` local in the up/down block (gs[0x36] in r7, limit in r3)
- declaration order from sweep (`playerNumber` before `pn`)
dead ends:
- reading `Static_Stats_Tables.playerNumberByPort[port]` directly in each compare (with or without pn): 95.3 to 97.0
- playerNumber/pn as u8 with an `(s8)` compare: worse
- `playerNumber` read before `pn` is formed: 99.04
- `do/while` form of the PlayerPorts loop: 95.1; `ports` pointer local: 95.2
- u8 idx: no gain over port; int mode: 99.36
- limit as ternary chain / nested if / `== TOY_FIELD` order: 97.9 to 99.6; wrap as ternary or `!= 0` order: worse
- cursor via `(s8)(GS[0x69] = GS[0x65])` chain, `unk33[...]` fields, or s8 read before the 0x69 copy: worse
- declaration-order sweeps (decl rule and --perm samples) at 99.87: nothing better
next: a form where the stored-back byte is a separate value from the sign-extended compare operand (e.g. the original compared through an inline helper or a different local type for the stored value)

## Open questions
- `MenuLabel` (lbl_800FEF70 entries, label at +8, size 0x10) is declared locally here and in File_0x80049220.c; it belongs in a shared header once the table is named.
- The gameSettings byte at 0x65 is read signed (s8) everywhere; a typed `s8` field would replace the `((s8 *)&gameSettings)[0x65]` view, but File_0x80049220 drops with typed fields (see its checkpoint), so the header was not changed.
- gameSetUpStep is declared locally as u8[0x64] (offsets 0x5D and 0x5E are read). captain_select.c declares gameSetUpStruct_t, a different type. There is no shared header declaration.
- The Static_Stats_Tables 0x48B0 write is a raw byte store into the _48AF[4] padding of Static_MSSB_Data. It needs a named field if one is found.
- Static_Stats_Tables.playerNumberByPort[port] is stored back with the value just read. It looks like a no-op but is in the target.
- Enum-shaped values left as literals: updateCharacterSelectProcessCode codes 0x2A, 0x2B, 0x30, 0x31; sndFXRelated and sndFXStartEx ids; changeScene(0xF, 6); menuNumber 0x7 and 0x15; gs[0x34], gs[0x35], gs[0x36], gs[0x65] and gs[0x69] are unnamed.
