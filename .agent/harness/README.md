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

## The loop

1. `dh start` claims the best open unit (or `--unit main/Unknown/gap_800A97D0`, `--module game`)
   and prints a ready-to-build worktree. Work only there.
2. A unit is one source file plus its own headers and `.inc` files. Change only those, your
   unit's notes `.agent/units/<unit with / as __>.md`, `.agent/lessons/`, `.agent/attempts/`,
   `queue.log` and `working_progress.md`.
3. Match with `dh check <function>`: one verdict line, `result=match` or
   `result=diff lines=6 kind=registers detail=<file>`. Read the detail file only when you need
   the lines; `--skip-build` re-reads the last build. `kind=registers` three times in a row means
   stop: record it as a near-miss and move on. `check` also keeps your claim alive.
4. Commit as usual (`matched fn_X`, no trailers).
5. `dh handin --wait --tokens N` rebases onto `integration`, runs the gate and prints its verdict:
   `result=accepted gained=N`, or `result=rejected step=build why=... report=<file>` (exit 2).
   The gate merges only if it builds, passes the SHA-1 check and loses no matched function.
6. Rejected? Fix on your branch and hand in again; your claim stays yours. Hand in before your
   session ends: `dh start` shows the next owner any branch you left, and a claim lapses after
   2 hours without a `check` or `handin`.

## When you need something outside your unit

- **A shared file** (splits, symbols, configure.py, UnknownHeaders.h, UnknownHomes_Game.h, a
  header with no single owner, the harness itself): `dh issue new "<what and why>" -b "<functions
  it unblocks>"`. Use a local view of the type in your unit meanwhile, with a comment naming the
  owning struct.
- **Another unit:** hand in what you have, then `dh start --unit` it if it is free.
- **Blocked** (hand-written asm, needs a data split): say so in your unit notes and `dh issue new`.

## Improving the harness

File `dh issue new "<problem>" -b "<command, output, idea>"` whenever the harness wasted your
time, gave a wrong answer or blocked legitimate work. Short and concrete beats complete. Every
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
- `dh config`: `max_agents`, `claim_ttl_hours`, `integrators`, paths.
- Moving `main` and pushing stay manual: `git -C <main checkout> merge --ff-only integration`.
