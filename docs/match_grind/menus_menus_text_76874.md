# menus/menus/text_76874  (.text 99.67%, 5/7 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| cssAction_0x1d | partial | 99.49 | Saved register order |
| fn_2_76874 | partial | 97.93 | Star icon call results |

## cssAction_0x1d

The 784-byte body matches the instructions. The source position, step pointer and roster stride use different registers. Keep the second read of swapSourceSlot. Reusing previous changes the body. Widening the slot or changing the loop counter does not fix the allocation. Try a shared position lookup inline.

## fn_2_76874

The 1404-byte body diverges at the star lookups. Check the return widths of translateStarPitchHitIndex, translateStarSwing and translateStarPitch against all callers. Keep the shared mb_subfunc prototypes until the definitions and other calls agree. The two challenge flag tables use offsets 0x15F1 and 0x43C2.
