# main/Unknown/File_0x800542c4  (.text 96.84%, 3/7 functions matched)
readability pass pending: fn_80055798

| function | status | pct | what is left |
|---|---|---|---|
| fn_80054910 | pending | 98.39 | Two extra initializers in r8 and r9 |
| fn_80054B00 | pending | 99.63 | Two extra initializers in r7 and r10 |
| fn_800559EC | pending | 94.26 | Target keeps r25 = &gameSetUpStep (used by the port-0 case 0x2C) and r31 = &stepFlags[...][port]; ours keeps an extra copy of port (mr r26, r23). |
| newMenuRelated | pending | 91.24 | First option copy and icon register lifetimes |

## fn_80054910 and fn_80054B00

The single-list menu can skip both value loads on row zero. fn_80054910 can also skip them on a per-port list.
Both functions compare the two values when the row stays the same.
Zero-initialize the locals until the caller proves both loads occur on every path to the comparison.
This adds exactly two instructions per function. Removing the initializers reproduced the retail instructions in a scratch build.
Check the transition to process 0x30 in the input handler.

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
- Numeric element indices (0x106, 0x107, ...) have no enum.
