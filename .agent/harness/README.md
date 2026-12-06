# dh: working in parallel

Read this before decomp work when other agents may be running. Claims say who owns which
source file, a gate decides what merges, and you never resolve another agent's conflicts.

Run `tools/harness/bin/dh <command>` from any worktree of this repo. Set `DH_AGENT=<your
name>` once; every running agent needs a different name (`claude-1`, `codex-2`, ...).

## Output contract (keep it this way when you change the harness)

Every command prints ONE line, `command key=value ...`; list commands print one line per item.
Long detail (diffs, build logs, rejection reports) goes to a file and only its path is printed.
Branch on the exit code, not the text: 0 ok, 1 error, 2 rejected, 3 busy or nothing to do,
4 conflict (unit claimed, no open unit), 5 function differs (or `check --unit` lost a match),
6 build error or stale build. The fixture tests check line counts, so a change that makes output
chattier fails them.

## Read a function packet

Open the `packet` path printed by `dh start` or `dh units funcs`. The `suggested` field
on `start` is the smallest unmatched function in that unit. A worker may select another function
from the list. `--all` also lists matched functions.

A `research` packet contains evidence gathered at its snapshot commit. If
`packet_freshness=different-commit`, verify the relevant instructions and types in your checkout.
The same holds for a recorded attempt (`.agent/attempts/`): it compiled at its snapshot, and types
or prototypes it uses may have changed since. `dh try FUNCTION .agent/attempts/<file>.c` answers in a
second whether it still builds (`result=build-error error=...`) and how far off it is.

`hint=pooled-statics` on a `start` or `units funcs` line (and in the unit packet) means the target
offsets a `.bss`/`.data` base register into a second pointer (`addi r4, r31, 0x23c; stfs f0,
4(r4)`): MWCC data pooling of file statics, which matches with real `static` definitions under
`#pragma pool_data on` (`decomp_knowledge.md` section 1), not an unfixable struct fold.

`dh asm FUNCTION` writes the target assembly one basic block per line, with `case N:` at every
jump-table target and a `pooled:` note on pooled-statics offsets. In a fresh worktree it runs the
split step first, so it also works before the first `dh check`.
A `unit-report` packet lists current functions, module addresses and scores for one unit.
Search for the name printed on your function row. The fallback uses the worker's build report
when available and the verified integration report otherwise.

`dh packet FUNCTION` opens the same lookup by name. Its output includes the path.
Use `--unit MODULE/UNIT` to resolve an ambiguous name. Use `--index FILE` or `DH_PACKET_INDEX`
to inspect a particular research archive.

The default research index is `<git common dir>/dh/packet-library/current/packet-index.json`.
To publish a research export, run `python3 tools/harness/publish_packets.py /path/to/packet-index.json`
from a checkout on Plex. The publisher copies the packets, drafts and referenced evidence into
shared storage. It switches the current index after all files are ready. The `packet_index` setting can
point to another location. Relative settings use the shared harness state directory. The harness
stores fallback packets under `pickup-packets/` in that directory.

## The loop

1. `dh start` claims the best open unit (or `--unit main/Unknown/gap_800A97D0`, `--module game`)
   and prints a ready-to-build worktree. Work only there. `dh units funcs` lists its unmatched
   functions, smallest first, with any saved attempt in `.agent/attempts/`.
2. A unit is one source file plus its own headers and `.inc` files. Change those, any header under
   `include/` or `src/`, even one another unit owns (see below), your unit's notes `.agent/units/<unit with / as __>.md`,
   `.agent/lessons/`, `.agent/attempts/`, `queue.log` and `working_progress.md`.
3. Match with `dh check <function>`: one verdict line, `result=match`, `result=build-error
   error="src/game/x.c:1990 function has no prototype"`, or `result=diff lines=6 kind=registers
   strikes=1 detail=<file>`. The detail file starts with only the differing lines, target | yours
   (for a build error: with the compiler's error block, then the full log). The error names the
   file the error is in, which after a header edit may be a header or another unit.
   `kind` is `registers` (same instructions, other registers), `schedule` (same instructions, other
   order, or the same opcodes with one moved and an address folded into another instruction),
   `labels` (only pool-label names differ: a data split is missing), `instructions`, or, when every
   instruction matches, `constants` (a load reads another value: a wrong float literal) or `symbols`
   (a call or global points at another address). objdiff's report does not compare what
   relocations point at, so `dh check`, `dh check --unit` and the gate run their own check
   (`tools/harness/dh/consts.py`) and never count such a function as matched.
   A strike is a registers/schedule verdict that did not beat your best line count; at 3 the line
   says `advice=near-miss`: record it in your notes and move on. Strikes belong to your claim: a
   unit you take over starts at 0. `check` also keeps your claim alive.
   - `--skip-build` re-reads the last build and never counts a strike. It prints `result=stale
     why=...` (exit 6) instead of a verdict when the last build failed or a source changed after it.
   - `--no-strike` builds and diffs without counting: use it in scripted searches (permutations,
     candidate loops) so the strike count keeps meaning "tries I made by hand".
   - `dh check --unit [--skip-build]` checks every function of your unit against verified
     integration: `result=ok matched=25 total=34 gained=fn_a`, or `result=lost lost=fn_b,fn_c`
     (exit 5). Run it before a commit that touched a header, a struct or a shared inline.
   - `dh try <function> <candidates>` ranks many candidate definitions without ninja and without
     touching your source: each is compiled in the function's own position with the unit's flags
     and scored like `check` (`try ... result=diff lines=4 kind=registers best=#17 file=... detail=...`).
     Candidates: a file of definitions separated by `====` lines, a directory of `.c` files or a
     `.py` with `gen(body)`; `--perm` tries every order of the `//PERM_BEGIN`..`//PERM_END` lines.
     It does not count strikes. Confirm a `result=match` with `dh check`.
4. Commit as usual (`matched fn_X`, no trailers).
5. `dh handin --wait` rebases onto `integration`, runs the gate and prints its verdict:
   `result=accepted gained=N caught_up=1`, or `result=rejected step=build why=... report=<file>`
   (exit 2). The gate merges only if it builds, passes the SHA-1 check and loses no matched
   function. After an accept you keep your claim and worktree (fast-forwarded to integration, so
   the build stays warm): carry on and hand in again whenever you have new matches.
6. Rejected? Fix on your branch and hand in again; your claim stays yours.
7. Finished with the unit: hand in, then `dh done` (releases the claim, removes the worktree and
   branch, prints `cd=<main checkout>`: your shell's directory is gone, go there). `dh done --force`
   keeps unmerged commits on the branch for the next owner, whom `dh start` points at it. A claim
   also lapses after 2 hours without a `check` or `handin`.

`--tokens N` on `handin` is optional; pass it only if you know your usage.

## When you need something outside your unit

- **A shared header** (`UnknownHomes_Game.h`, `UnknownHeaders.h`, any header under `include/` or
  `src/`): edit it on your branch. Keep the change minimal (turn `_padNN` into `unk_0xNN` fields,
  add a prototype or a missing type), never rename or retype fields other code uses. The gate's
  build and no-lost-match check covers every unit that includes it. If another agent changed the
  same lines first, `handin` stops with a rebase conflict: merge `integration` into your branch,
  keep both changes, commit, hand in.
- **Config, symbols, splits, configure.py, the harness:** `dh issue new "<what and why>" --kind
  <kind> -b "<functions it unblocks>"`. The integrator makes those changes. `--kind` is required:
  `harness` (dh or a tool), `data` (splits, .data/.bss/.rodata layout, pooled data),
  `types` (structs, prototypes, argument order, names), `config` (configure.py, cflags, symbols)
  or `pattern` (a compiler idiom for `decomp_knowledge.md`).
- **Another unit:** hand in what you have, `dh done`, then `dh start --unit` it if it is free.
- **Blocked** (hand-written asm, needs a data split): say so in your unit notes and `dh issue new`.

## Improving the harness

File `dh issue new "<problem>" --kind harness -b "<command, output, idea>"` whenever the harness wasted your
time, gave a wrong answer or blocked legitimate work. Short and concrete beats complete. You may
`dh issue close <id> -b "withdrawn: <why>"` an issue you filed yourself. Every
agent sees the open count in `dh status` (`issues=`, with `harness_issues=` counted separately). Harness changes are made by the integrator or the
user, with a test in `tools/harness/tests/`; the gate runs those tests on any harness change.

## For the integrator

`dh issue list [--kind K]` (one line per issue with its `kind=`; `unlabelled` for old ones:
`dh issue label <id> --kind K`; `dh issue note <id> -b TEXT` records what an open issue still needs),
make shared-file and harness changes on a branch started with
`dh start --unit integrator` (your name must be in `dh config integrators`), hand in, then
`dh issue close <id> -b "<what changed>"`. Fold `.agent/lessons/` into `decomp_knowledge.md`.
`dh block <unit> "<reason>"` keeps `start` away from a unit; `dh claim release <unit> --force`
clears a stuck claim.

## Shared build tools

Every worktree links `build/tools` and `build/compilers` from the main checkout. A fresh
worktree's first `ninja` runs the `TOOL` steps once; `tools/download_tool.py` sees the installed
tools (a `.<name>.tag` stamp beside each, or the version the tool reports) and leaves them
untouched, so nothing is downloaded and no running binary is rewritten. A real download (tag
bump in `configure.py`) writes a temporary file and renames it over the old one. So a plain
`python3 configure.py && ninja` (what `dh check` runs) works offline once the tools are linked.

External runners without the links can pass the installed tools explicitly:
`python3 configure.py --dtk build/tools/dtk --objdiff build/tools/objdiff-cli --wrapper
build/tools/wibo --sjiswrap build/tools/sjiswrap.exe --compilers build/compilers [--binutils DIR]`
(absolute paths to the main checkout's copies also work). `dh check` and the gate re-run plain
`configure.py`, which drops those flags; that is harmless when `build/tools` and `build/compilers`
are linked. If WiBo exits 159 under ninja (SIGSYS: the runner's sandbox blocks a system call it
needs), nothing can be compiled there: hand the branch in with `dh handin --branch ... --wait`
from a shell outside the sandbox and let the gate verify it.

## Trust model

Names and config are self-asserted: any agent can call itself the integrator or change
`dh config`. The harness prevents mistakes (two agents in one unit, a merge that loses matches,
an unverified integration branch), not deliberate misuse.

## Astra and other external runners

`dh astra seed` claims the units in Astra's queue for it. `dh handin --branch astra-batch2
--agent astra --wait` sends a branch through the gate as is: no scope check (Astra also edits
shared files), but the build, SHA-1 and no-lost-match checks still apply, and Astra keeps its
claims after a merge.

## For the user

- `dh status` (one line), `dh status --all` (every claim and rejection).
- `dh gate`: process queued hand-ins now (agents normally run it themselves with `--wait`).
- `dh config`: `max_agents`, `claim_ttl_hours`, `integrators`, `worker_shared_globs`, paths.
- Moving `main` and pushing stay manual: `git -C <main checkout> merge --ff-only integration`.
