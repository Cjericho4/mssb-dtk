# dh: working in parallel

Read this before decomp work when other agents may be running. It replaces off-limits lists:
claims say who owns what, a hook-free gate decides what merges, and you never resolve another
agent's conflicts.

Run `tools/harness/bin/dh <command>` from any worktree of this repo (set `DH_AGENT=<your name>`).
The wrapper runs the deployed copy of the harness, not the one in your checkout.

## The loop

1. `dh start --agent NAME` claims the best open unit (or `--unit main/Unknown/gap_800A97D0`,
   `--module game`) and prints a ready-to-build worktree. Work only there.
2. A unit is one source file plus its own headers and `.inc` files. Change only those, your
   unit's notes `.agent/units/<unit with / as __>.md`, `.agent/lessons/`, `.agent/attempts/`,
   `queue.log` and `working_progress.md`. `dh units of <path>` tells you who owns a path.
3. Commit as usual (`matched fn_X`, no trailers). `dh renew` at least every 2 hours or the
   claim expires and someone else may take the unit.
4. `dh handin --tokens N` rebases onto `integration` and queues your branch. The gate merges it
   only if it builds, passes the SHA-1 check and loses no matched function.
5. Rejected? Read `dh status` and the report it names, fix on your branch, hand in again. Your
   claim stays yours until the gate accepts.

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

## For the user

- `dh status`: integration head, queue, rejections, claims, open issues.
- `dh gate`: process the queue now (normally a timer runs it).
- `dh approve <branch>`: allow a protected harness change.
- `dh config`: `max_agents`, `claim_ttl_hours`, `update_branch` and `push_remote` (both off by default).
- `dh astra seed` / `dh astra release`: claim Astra's queued units for it when its runner cannot call dh.
