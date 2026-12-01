# Roster transition options

`fn_2_895F8` maps the current or alternate roster selection to an option index. The caller passes zero for the current selection and one for the alternate. The current selection is `MenusGameChoiceState.rosterMode`. The alternate word is at offset 0x1C of `MenusRosterTransition`.

The four transition modes map the following selections to consecutive indices from zero. Unlisted selections also return zero.

| Mode | Selections in index order |
| --- | --- |
| 0 | 0, 5 |
| 1 | 1, 3, 4, 5 |
| 2 | 2, 3, 4, 5 |
| 3 | 1, 2, 3, 4, 5 |

The best candidate in `.agent/attempts/fn_2_895F8.c` differs in six scheduling lines at entry. The nested switches match the target.
