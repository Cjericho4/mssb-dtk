# Match start assets

`fn_3_5AE9C` dispatches modes 6 and 7 to the minigame asset loader, mode 2 to the practice loader, and the other modes to the normal match loader.

- Practice, `fn_3_59C2C`: byte-matched. It loads common UI resources 0, 14, and 29 into runtime slots 2, 11, and 9. Resource 29 is the grid-portrait atlas. It waits for model loading before moving to the next scene task.
- Minigame, `fn_3_59F40`: the entire state machine is in `.agent/attempts/fn_3_59F40.c`. It loads resource 5 (game .data+0x3DD0) into UI slot 20. This is the small lineup/results portrait atlas, not the Exhibition batter/pitcher card. The compiler folds the resource subtable offset and element offset. Retail materializes the pooled base and adds them separately. See harness issue 20261201T171715-give-the-minigame-lineup-archive-loader.
- Normal match, `fn_3_5A28C`: the complete draft and two shared-header field aliases are under `.agent/attempts/fn_3_5A28C.*`. It walks 18 roster slots, selects the voice bank as 5 + unique character index, and requests the two team logos as 17 + each logo ID divided by 4, in UI slots 15 and 16. Only the scheduling of the roster address near the division by nine remains. Five C variants did not move its address materialization.
