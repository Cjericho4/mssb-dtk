## Runner movement

`fn_3_7FFD0` interpolates between two bases with a VecXZ delta. Separate scalar locals swap two floating-point registers.

`fn_3_86EF8` updates steal state and timing per occupied base. Seven register differences remain in the timing-window comparisons. Explicit age and short-circuit bounds produce ten schedule differences. The harness reached three strikes. See the saved candidate.

`fn_3_87CC8` selects runner facing from current or stored velocity and the minigame player state. Its first atan2 call reads X and Y and discards the result. Later calls use X and Z. Preserve the double addition for the reversed angle.

`fn_3_85A70` compares the runner and fielder travel times to both bases. Both base indices must be captured as integers before the calls. `fn_3_85840` checks the runner ahead before allowing an advance. A signed local for the initial next-base check gives the retail cmpwi.

`fn_3_85CB0` reuses the same inline direction checks as `fn_3_85C44` when the CPU orders a steal. Both functions match.

`fn_3_81BC8`, `fn_3_81EAC`, and `fn_3_823B4` match. They handle overrunning a base, overrunning first, and sliding in either direction. The slide recovery uses column 3 of the five-byte `lbl_3_data_7760` row indexed by the runner's raw character ID. For the reverse-base overrun, the staged division's single float temporary preserves the retail scheduling.

`fn_3_7F494` checks Body Check by team and roster slot, but checks the slide animation window with the raw character ID and columns 0 and 1 of `lbl_3_data_7760`. The runner needs at least 50 percent mash. The impact chance table at game.rel section 5 + 0x4BA8 uses runner weight for its row and defender weight for its column. Equal classes have 35 percent success; the two extremes are 70 and 23 percent. The candidate matches except for 16 register differences around that lookup. Five source variants exhausted the cap. The scoped attempt patch includes its dependencies.

`fn_3_8307C` matches. It converts the runner position into distances and estimated remaining frames to both bases. Use these fields to compare two clones' movement under the same inputs. The first baseline in Exhibition starts at the batter's position. The minigame always uses the base coordinate.

`fn_3_82670` consumes maximum velocity and stamina from the instantiated runner. A steal uses the second speed multiplier at `lbl_3_data_4B88`. Running normally uses the first. Mashing adds velocity only after the normal speed cap is reached. The best source candidate differs only in eight floating-point register operands in the final 1/10000-base quantization. Five source variants were tested.
