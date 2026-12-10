# main/C3/actor/act  (.text 97.82%, 24/30 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| f_BuildBoneSkinOrientationMatrix | pending | 86.08 | target inlines the recursive child walk about 7 levels deep; no inline mechanism found that keeps extab |
| maybeProcessActLayout | pending | 96.06 | not investigated; likely register or allocation order around the OSRoundUp32B size computation |
| actorBoneRelated | pending | 97.82 | not investigated; shares the bone-blend block with fn_800B2DD0 and fn_800B313C (index-based parent lookup) |
| LoadActorLayout | pending | 98.02 | not investigated; pointer-relocation order of the userData, hierarchy and geoPaletteName fixups |
| fn_800B3C04 | pending | 98.69 | not investigated; visibility-box setup: check which corners are dispObj fields and which are constants |
| fn_800B2DD0 | pending | 99.04 | logic clean; near-miss in register allocation of the weight switch |

## f_BuildBoneSkinOrientationMatrix
dead ends:
- `#pragma inline_depth(7)` with `inline` on the definition: 86.05 (no change). extab and extabindex fell to 94.7 and 88.9. Reverted.
worked:
- Recursive walk over branch.Children and branch.Next; CTRLBuildMatrix, then PSMTXConcat(out, local, world) and PSMTXInverse. Logic matches the target.
next: an inline mechanism that unrolls the recursion without changing extab. A manual 7-deep unroll only if readability allows; otherwise leave it as an open question.

## maybeProcessActLayout
next: not investigated yet.

## actorBoneRelated
next: not investigated yet.

## LoadActorLayout
dead ends:
- Bone pointer from layout->bones, (ActorBone*)((u32)layout + sizeof(ActorLayout)), a (u8*) cast, or &layout->header + 1: no gain.
- Comma-init in both orders, i = 0 before or after, while loop, bone = (ActorBone*)((u32)bone + sizeof) step: no gain.
- Indexed layout->bones[i]: 94.06%. Bones local initialised at declaration: 93.21%. u16 i: 94.62%. u32 i declared before bone: 96.51% (r4 and r5 roles swap).
- Typed ActorLayoutFile* parameter: 96.51%. Static inline relocateBones(layout, bone): 96.51%, and its other param-order and local-copy forms at 96.51% or 98.02%.
- Bone in a nested block: 96.51%. u32 address induction variable: 98.02%.
next: not investigated yet.

## fn_800B3C04
next: not investigated yet.

## fn_800B2DD0
next: logic is clean; near-miss in register allocation of the weight switch.

## Open questions
- The target inlines the recursive call in f_BuildBoneSkinOrientationMatrix about 7 levels deep, with per-level stack slots at 0x278..0x38. The matching mechanism is unknown.
- The readability pass has not run on any function in this file.
- No CHAR_ID or other enum literals were reviewed in this file.
