# dh: working in parallel

Read this before decomp work when other agents may be running. It replaces off-limits lists:
claims say who owns what, a hook-free gate decides what merges, and you never resolve another
agent's conflicts.

Run `tools/harness/bin/dh <command>` from any worktree of this repo (set `DH_AGENT=<your name>`).
The wrapper runs the deployed copy of the harness, not the one in your checkout.

## Output contract (keep it this way when you change the harness)

Every command prints ONE line, `command key=value ...`; list commands print one line per item.
Long detail (diffs, build logs, rejection reports) goes to a file and only its path is printed.
Branch on the exit code, not the text: 0 ok, 1 error, 2 rejected, 3 busy or nothing to do,
4 conflict (unit claimed, no open unit), 5 function differs, 6 build error. The fixture tests
check line counts, so a change that makes output chattier fails them.

## The matching loop (where tokens go)

`dh check <function>` builds, diffs and prints one verdict:
`check function=fn_X result=match`, or `result=diff lines=6 kind=registers detail=<file>`.
Read the detail file only when you need the lines. `kind=registers` three times in a row means
stop: note it as a near-miss and move on (the permuter takes those). Use `--skip-build` to
re-read the last build without rebuilding.

## The loop

1. `dh start --agent NAME` claims the best open unit (or `--unit main/Unknown/gap_800A97D0`,
   `--module game`) and prints a ready-to-build worktree. Work only there.
2. A unit is one source file plus its own headers and `.inc` files. Change only those, your
   unit's notes `.agent/units/<unit with / as __>.md`, `.agent/lessons/`, `.agent/attempts/`,
   `queue.log` and `working_progress.md`. `dh units of <path>` tells you who owns a path.
3. Commit as usual (`matched fn_X`, no trailers). `dh renew` at least every 2 hours or the
   claim expires and someone else may take the unit.
4. `dh handin --wait --tokens N` rebases onto `integration`, runs the gate and prints its
   verdict: `result=accepted gained=N`, or `result=rejected step=build why=... report=<file>`
   (exit 2). The gate merges only if it builds, passes the SHA-1 check and loses no matched
   function. Without `--wait` it only queues the branch for the timer.
5. Rejected? Fix on your branch, hand in again. Your claim stays yours until the gate accepts.
   Hand in before your session ends; `dh start` shows the next owner any branch you left.

## When you need something outside your unit

- **A shared file** (splits, symbols, configure.py, UnknownHeaders.h, UnknownHomes_Game.h, a
  header with no single owner): `dh request new "<what and why>" -b "<functions it unblocks>"`.
  Use a local view of the type in your unit meanwhile, with a comment naming the owning struct.
- **Another unit:** hand in what you have and `dh start --unit` it if it is free.
- **Blocked** (hand-written asm, needs a split): `dh block <unit> "<reason>"` (integrator) or say
  so in your unit notes.

## Improving the harness (agents fix it for agents)

The harness is meant to change as you hit friction. Two routes:

- **Report it:** `dh issue new "<problem>" -b "<what happened, command, output, idea>"`. Every
  agent sees open issues in `dh status`. File one whenever the harness wasted your time, gave a
  wrong answer, or a rule blocked legitimate work. Short and concrete beats complete.
- **Fix it:** `dh start --agent NAME --unit harness`, change `tools/harness/`, add or update a
  test in `tools/harness/tests/`, hand in, then `dh issue close <id> -b "<fix>"`. The gate runs
  the harness tests and redeploys only after your change merges. Changes to protected files
  (`dh config protected_paths`: gate, unit map, common) also need the user's `dh approve`,
  because a change there could weaken the checks that protect everyone's work.

## For the integrator

`dh request list`, make the change on a branch claimed as integrator (agent name listed in
`dh config integrators`), hand in, `dh request close <id>`. Fold `.agent/lessons/` into
`decomp_knowledge.md`. `dh claim release <unit> --force` clears a stuck claim.

## Trust model

Names and config are self-asserted: any agent can pass `--agent integrator`, run `dh approve`
or change `dh config`. The harness prevents mistakes (two agents in one unit, a merge that loses
matches, an unverified integration branch), not deliberate misuse.

## Astra and other external runners

`dh astra seed` claims the units in Astra's queue for it. `dh handin --branch astra-batch2
--agent astra --wait` sends a branch through the gate as is: no scope check (Astra also edits
shared files), but the build, SHA-1 and no-lost-match checks still apply, and Astra keeps its
claims after a merge.

## For the user

- `dh status`: integration head, queue, rejections, claims, open issues.
- `dh gate`: process the queue now (normally a timer runs it).
- `dh approve <branch>`: allow a protected harness change.
- `dh config`: `max_agents`, `claim_ttl_hours`, `update_branch` and `push_remote` (both off by default).
- `dh astra seed` / `dh astra release`: claim Astra's queued units for it when its runner cannot call dh.
