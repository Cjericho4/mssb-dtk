## Runner movement

`fn_3_7FFD0` interpolates between two bases with a VecXZ delta. Separate scalar locals swap two floating-point registers.

`fn_3_86EF8` updates steal state and timing per occupied base. Seven register differences remain in the timing-window comparisons. Explicit age and short-circuit bounds produce ten schedule differences. The harness reached three strikes. See the saved candidate.

`fn_3_87CC8` selects runner facing from current or stored velocity and the minigame player state. Its first atan2 call reads X and Y and discards the result. Later calls use X and Z. Preserve the double addition for the reversed angle.

`fn_3_85A70` compares the runner and fielder travel times to both bases. Both base indices must be captured as integers before the calls. `fn_3_85840` checks the runner ahead before allowing an advance. A signed local for the initial next-base check gives the retail cmpwi.

`fn_3_85CB0` reuses the same inline direction checks as `fn_3_85C44` when the CPU orders a steal. Both functions match.
