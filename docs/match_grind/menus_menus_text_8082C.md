# menus/menus/text_8082C  (.text 99.91%, 7/8 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_808D8 | partial | 98.73 | Captain icon lookup registers |

## fn_2_808D8

The cursor base belongs inside the start-step block before the challenge branch. A pointer before the step test loads it too soon. Direct array access shrinks the stack frame. The 644-byte body has the right instruction order. Check the menu cursor row and challenge captain row types to resolve the remaining allocation.
