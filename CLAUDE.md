# MSSB Decomp

## Matching a file

Use the `match` agent (Opus) for any source file with functions below 100%. It does its own edits, builds and diffs. Never run two on the same file at once.

Each file's checkpoint is `docs/match_grind/<objdiff unit name with / as _>.md` (unit `game/game/batting/charge_effects` → `game_game_batting_charge_effects.md`). It lists only what is left: unmatched functions, their dead ends, and the next lead. Commit it with the source changes it describes. When a file reaches 100%, lessons that help other files move to `docs/matching/` and the checkpoint is cut to its header and `Status: complete`. `<unit>.sweep.md` and `sweep_wins.json` belong to `tools/match_sweep.py`. Scratch files go in the gitignored `build/.match_grind/`.

Cross-file lessons live in `docs/matching/`, indexed by `docs/matching/README.md`.

## After a function reaches 100%

Run the readability pass in `.claude/agents/match.md`: replace bare values with the game's enums and names (`CHAR_ID` / `CHAR_ID_NONE`, `INPUT_BUTTON`, other `E(storage, ENUM)` types, `TRUE`/`FALSE`, sentinels, struct fields), including initialised data tables, then confirm it is still 100%. Use a name only on evidence; note enum-shaped values with no enum in the checkpoint.
