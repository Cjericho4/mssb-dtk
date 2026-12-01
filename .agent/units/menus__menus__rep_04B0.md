# Captain selection

- fn_2_14CA0 and fn_2_15AFC map Exhibition through the 12-entry captain table. Challenge uses the active six-entry page. The controller-to-side map is separate from the captain cursor.
- See the saved function drafts in .agent/attempts. The 1,064-byte second-controller join fn_2_14790 differs by seven register allocations in the second cursor switch. Both the 15-tick hold loop and all four controller dispatch arms are confirmed. Use the same inline as fn_2_15104, returning its raw timer for the join loop and converting to zero for the public wrapper.
- fn_2_151BC (cancel) differs by eight register substitutions. fn_2_1560C (confirm) differs by 36 lines around cursor updating and register reuse. fn_2_15E80 (per-frame pad dispatch) differs by 27 lines. All three drafts use the pad, side and captain table indices separately. Preserve the confirmed signatures. Further work on these four near matches should start with the saved drafts.
- The adjacent retail debug menu has a 54-entry per-character flag editor. fn_2_13D70 wraps at 54, toggles an individual flag, sets all with Y and clears all with X. fn_2_14220 dispatches the four debug submenus.
