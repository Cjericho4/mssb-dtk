# menus/menus/text_1B1BC  (.text 99.98%, 19/20 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_1C860 | pending | 99.88 | The drawing node and trigger address swap r29 and r30. |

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
