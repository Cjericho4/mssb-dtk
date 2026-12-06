# game/game/minigame/chain_chomp_sprint  (.text 99.27%, 30/37 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| chainChompSprintRelated | pending | 97.47 | Target keeps `&g_Minigame` in r24 from the runner loop to the coin loop; ours rematerialises it. |
| chainChompSpringMainFun | pending | 97.52 | Target CSEs `&g_Minigame` from the inlined clear loop into the inlined runner loop; ours rematerialises it. |
| ccs_spawnItem | pending | 97.68 | Callee-saved register numbering (g_Minigame base, item, gemCount). |
| chainChompSpringPoints | pending | 94.46 | Register numbering of the loop setup; target materialises the table and coin pointers in another order. |
| ccs_dropCoinsOnBite | pending | 99.83 | Register numbering of `angle` (target uses f30 where the last variant used f31). |
| ccs_updatePowerupOnField | pending | 97.40 | Register numbering of the loop setup. |
| ccsAI_init | pending | 97.36 | Target makes an extra copy of the AI base: `addi r25,0x1dcc` before the memset, then `mr r31,r25`. |

## chainChompSprintRelated
dead ends:
- Static inline helper for the coin and item reset: the helper auto-inlined into its callers, and the target keeps a `bl`. Reverted.
- `MiniGameStruct *mg` local for the runner, 810C4 and coin loops: 85-89%. Reverted.
worked:
- Chomp home position copied per component (lfs/stfs, not a word copy), with `chompYaw = 0` first.
- Coin-clear loop counter as `u32` (target uses `cmplwi 0x64`).
- Init rewritten as `if (_125 == 0) {...} else SetGameStatus(5)`, the `order[i] = 0` store dropped, and `lbl_3_data_21860[4][order[i]]` typed as u8[5][4].
- `fielderIndex`, `runnerPlayerIndex` and `playerRunnerIndex` added as s8 views in `MinigamePlayerSlots`. The target stores -1 from one register.
- `i` declared before `runnerIdx`.
next: keep the g_Minigame base in one register from the runner loop to the coin loop without a block-scope `mg` local. Not tried in that form.

## chainChompSpringMainFun
dead ends:
- Clear loop written inline instead of calling the clear helper: 96.19 (loses the inlined `mr r3,r4` zero copy). Reverted.
- Inline copy of the runner loop body (from the `ccs_countRunnerMoveFrames` helper): 97.61. Both inlined: 96.31. Reverted to calls.
worked:
- Clear helper written as `i = 0; do { } while (++i < 4);`, with no loop-entry branch: this took the function from 90.6 to 96.1.
next: CSE the g_Minigame base from the inlined clear loop into the inlined runner loop. The target keeps it in r7 across both.

## ccs_spawnItem
dead ends:
- `count = 0` re-set at the start of each list build: 97.59. Moving the loop-top `count = 0` into the non-special branch: 96.16. Both reverted.
- `*state` replaced with a direct `itemState[item]` index: identical code.
- Other associations of the gem position sum: 96.15, no change.
worked:
- The four `if (seg[k] == 0) list[count++] = k` blocks as `for` loops (MWCC unrolls them): 93.07.
- `runner->nextBase & 3` (target uses clrlslwi; `% 4` on the promoted int emits signed-mod code): 94.25.
- State-4 branch writes the list through a pointer (`next = list; *next++ = i; count++`): 95.44.
- Gem position sum written `rand + 2 + seg * 10`: 96.19.
- Plain-gem count read into a local `baseCount` before the retry loop: 97.26.
- Declaration order of gem and gemCount swapped: 97.66.
next: none logged. Residual is callee-saved numbering (g_Minigame base r31 vs r25, item r28 vs r29, gemCount r29 vs r31) and runner-loop temps shifted by one.

## chainChompSpringPoints
dead ends:
- Declaration-order permutations (120, block scope): no effect. Function-scope locals, no `state` local, and `int state`: no gain or worse.
worked:
- Candidates written through a pointer (`*next++ = i; count++;`, target `stw; addi r6,4`): 94.02 in the log's run. The log does not say whether it was reverted.
next: none logged. Residual is the order the table and coin pointers are materialised in the loop setup.

## ccs_dropCoinsOnBite
dead ends:
- `angle * lit`, `lit * angle`, or the literal inside each SINF/COSF: 99.70. This fixed the fmuls operand order but swapped `angle` between f30 and f31.
- Declaration-order sweeps (6 orders) and function-scope float locals: no effect.
worked:
- Runner pointer computed once at the top, with `if (!PSVECMag(&dir))`: 89.83 in the log's run.
- sin and cos in temps, re-evaluated per line in target call order; `vy` stored through a local after `vx`: 99.57.
- `angle = 45.0*(2.0*(rand/32767 - 0.5)); angle *= 0.017453292f;` (deg2rad last in the pool): 99.83, `.rodata` 94.2 -> 98.1.
next: none logged for the kept form.

## ccs_updatePowerupOnField
dead ends:
- Candidates written through a pointer: 88.62. Reverted.
- Declaration-order permutations (120, block scope): no effect. Function-scope locals, no `state` local, and `int state`: no gain or worse.
worked:
- Pickup range read into a local before the loop (target hoists `lfs f3,0x2c`): 97.35.
next: none logged. Residual is register numbering of the loop setup.

## ccsAI_init
dead ends:
- Index form `ccsAI[i].x`, `ai` assigned after the memset, block-local `&ccsAI[i]`, separate aiBase and ai variables, and `MiniGameStruct *mg`: all 88-93%. Reverted.
worked:
- Loop rewritten as do-while: 97.21 standalone. Its inlined copies in `ccs_startGame` and `chainChompSprintSwitcher` reached 100%.
next: reproduce the target's extra copy of the AI base (`addi r25,0x1dcc` before the memset, then `mr r31,r25`). Not logged as tried.

## Open questions
- Enum-shaped values left as literals, because no enum exists and the values are not fully known:
  - `ccs.chompState`: 0 idle, 1, 2, 3 = lunge at target (set by `fn_3_140284`).
  - `ccs.runnerChompHitState[4]`: 0 normal, 1 knocked away, 2 waiting, 3 recovering, 4 skip (from runner.c).
  - `ccsAI[i].state`: 0..13, jump table.
  - `ccs.itemState[6]`: values 2, 3 and 4 are used by the AI.
- Fields at 0x18A2 and 0x18A4 (`bB_bombBarrelHitInd_bOD_hrYaw`, `bB_bombBarrelID_bOD_hrPitch`) hold CCS timers (random * 60), but only CCS writes them. They keep their combined names.
- Wall-ball scalars inside the anonymous unions keep their wall_ball names. The wall_ball owner keeps those names.
- 0x18F4 to 0x1904 are s8 in bobomb_derby too. Not applied there.
- The log's `mVPRelated` is not in report.json or symbols.txt. Its entries are the shared-block notes above.
- The log records no readability pass for any function at 100%.
