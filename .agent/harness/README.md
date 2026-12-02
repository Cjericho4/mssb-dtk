# dh: working in parallel

Read this before decomp work when other agents may be running. Claims say who owns which
source file, a gate decides what merges, and you never resolve another agent's conflicts.

Run `tools/harness/bin/dh <command>` from any worktree of this repo. Set `DH_AGENT=<your
name>` once; every running agent needs a different name (`claude-1`, `codex-2`, ...).

## Output contract (keep it this way when you change the harness)

Every command prints ONE line, `command key=value ...`; list commands print one line per item.
Long detail (diffs, build logs, rejection reports) goes to a file and only its path is printed.
Branch on the exit code, not the text: 0 ok, 1 error, 2 rejected, 3 busy or nothing to do,
4 conflict (unit claimed, no open unit), 5 function differs, 6 build error. The fixture tests
check line counts, so a change that makes output chattier fails them.

## Read a function packet

Open the `packet` path printed by `dh start` or `dh units funcs`. The `suggested` field
on `start` is the smallest unmatched function in that unit. A worker may select another function
from the list. `--all` also lists matched functions.

A `research` packet contains evidence gathered at its snapshot commit. If
`packet_freshness=different-commit`, verify the relevant instructions and types in your checkout.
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
   strikes=1 detail=<file>`. The detail file starts with only the differing lines, target | yours.
   `kind` is `registers` (same instructions, other registers), `schedule` (same instructions, other
   order), `labels` (only pool-label names differ: a data split is missing) or `instructions`.
   A strike is a registers/schedule verdict that did not beat your best line count; at 3 the line
   says `advice=near-miss`: record it in your notes and move on. `--skip-build` re-reads the last
   build and never counts a strike. `check` also keeps your claim alive.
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
- **Config, symbols, splits, configure.py, the harness:** `dh issue new "<what and why>" -b
  "<functions it unblocks>"`. The integrator makes those changes.
- **Another unit:** hand in what you have, `dh done`, then `dh start --unit` it if it is free.
- **Blocked** (hand-written asm, needs a data split): say so in your unit notes and `dh issue new`.

## Improving the harness

File `dh issue new "<problem>" -b "<command, output, idea>"` whenever the harness wasted your
time, gave a wrong answer or blocked legitimate work. Short and concrete beats complete. You may
`dh issue close <id> -b "withdrawn: <why>"` an issue you filed yourself. Every
agent sees the open count in `dh status`. Harness changes are made by the integrator or the
user, with a test in `tools/harness/tests/`; the gate runs those tests on any harness change.

## For the integrator

`dh issue list`, make shared-file and harness changes on a branch started with
`dh start --unit integrator` (your name must be in `dh config integrators`), hand in, then
`dh issue close <id> -b "<what changed>"`. Fold `.agent/lessons/` into `decomp_knowledge.md`.
`dh block <unit> "<reason>"` keeps `start` away from a unit; `dh claim release <unit> --force`
clears a stuck claim.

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
