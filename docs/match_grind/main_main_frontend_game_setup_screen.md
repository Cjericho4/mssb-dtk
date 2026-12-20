# main/main/frontend/game_setup_screen  (.text 96.92%, 5/7 functions matched)
readability pass pending: fn_80055798

| function | status | pct | what is left |
|---|---|---|---|
| fn_800559EC | pending | 94.26 | Target keeps r25 = &gameSetUpStep (used by the port-0 case 0x2C) and r31 = &stepFlags[...][port]; ours keeps an extra copy of port (mr r26, r23). |
| newMenuRelated | pending | 91.24 | First option copy and icon register lifetimes |

## fn_800559EC

The typed settings fields and inline record lookups let fn_80055798 stay out of line without a pragma.
Check the lifetime of the port index across the step-flag dispatch. The target keeps the setup base in r25.

## newMenuRelated

Read the four options for each port together. A loop over all 16 bytes interleaves loads and stores.
The target keeps more loads live before it stores the values. Check the order of the first selection store and the option loads.
Use the opponent captain only on the second side in Challenge. The other captain IDs come from Static_Stats_Tables.

## Open questions
- `.data` is 4 bytes short. The target has a 4-byte object `gap_08_801000A4` after the jump table.
- Process ids 0x29-0x31 are not in `CHAR_SELECT_PROCESS` (that enum has 0x01-0x21 and 0x38-0x45). Left as literals; likely a game settings screen range.
- The gameSettings bytes used here sit in a SetUpSelection view struct local to this file: 0x36 mode (0/1), 0x37[port] flag, 0x3B[5] and 0x40[5] value tables, 0x45[port][4] and 0x55[port][4], 0x65[port] selected, 0x69[port] target. Placeholder names. The shared GameSettingsScreenState is untouched.
- fn_80054910 leaves `selection` and `previousSelection` uninitialized, as the target does: on row zero the playing step compares whatever r8 and r9 hold. In case 0x30 fn_80054B00 runs just before it; a retail check of 900 input states found the start step loads both values on every path, so r8 and r9 hold them in practice.
- Numeric element indices (0x106, 0x107, ...) have no enum.
