# main/Musyx/synth  (.text 99.84%, 26/27 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| synthStartSound | pending | 98.04 | Target keeps `midi` (r10) in callee-saved r24 (`mr r24, r10`). Ours does not. The rest is register and scheduling for the 16-argument call. |

## synthStartSound

next: Keep the `midi` parameter live across the call, or reorder the argument loads, so the callee-saved register assignment matches.

## Open questions
- The `0xFF` literals in `synthFXStart`, `synthInit`, `synthAddJob` (the `0xff` jobTabIndex sentinel) and `synthAuxAMIDI` are "no value" sentinels. No enum found in the headers, so they stay literals.
