# menus/menus/text_1B1BC  (.text 99.93%, 19/21 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_1C860 | pending | 99.88 | The drawing node and trigger address swap r29 and r30. |
| fn_2_1C33C | pending | 96.15 | The compiled tail contains one extra blr. |

## fn_2_1C860

Worked
- Keep the two checks for the character mission flag. Read the byte before fetching the mission type. Test it as a signed word afterwards.
- Use the typed controller and challenge state. Track completed missions separately from the available missions.

Dead ends
- A typed task swaps the node and character registers instead.
- Moving both bulk update loops into helpers changes code generation.
- Caching pressed buttons and reordering locals do not recover the target registers.

Next
- Try sharing the mission test between the individual and bulk paths. Keep the two different comparisons in case 2.

## fn_2_1C33C

Dead ends
- Combining the scene and captain tests leaves the extra return.
- Returning before the final infinite loop also adds a branch.

Next
- Check for incoming references to fn_2_1C3A4 before changing either boundary. Cjericho4 at 5aa673530 gives fn_2_1C33C size 0x6C. This tree and nlopez at 407dbcbe7 give it 0x68 and put a separate 4-byte function at +0x1C3A4. Keep that matched function intact.
