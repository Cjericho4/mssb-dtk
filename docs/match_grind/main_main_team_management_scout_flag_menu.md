# main/main/team_management/scout_flag_menu  (.text 99.41%, 1/2 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_80057CAC | pending | 98.88 | Register allocation in the SHOW_FLAGS loop |

## fn_80057CAC
The local TeamManagementState_s view ends after the achieved counts. This keeps one base register for both arrays.
The callback now has the right size. In the SHOW_FLAGS loop, the target uses r11 for the team base and r6 for the flag. The build uses r8 and r9.
Changing the loop variable widths, moving the zero initialization inside the guard or caching the achieved count did not help.
Try the same loop boundaries as teamManagementShowScoutFlags. Keep the zero-count guard.

## Open questions
- `teamName[1]` (0x470E in Static_Stats_Tables) is used as `(x % 4) << 16` for the frame of the opponent-captain record. The codegen matches; the field name is a guess from the header and was not renamed.
- `lbl_80107688` is declared `UIRecordDescriptor lbl_80107688[]` in this file's header. The name comes from symbols.txt; the real name is unknown.
- fn_80057CAC was placed in this unit by the default gap rule (docs/splits.md). Nothing in it contradicts that: it is scoutFlagMenu's per-frame callback (scoutFlagMenu stores it in currentDrawingItem->func) and uses the same g_TeamManagement scout-flag fields and flag-record layout. A real name for it needs evidence beyond that.
- Sound id 0x1B1 (vol 0x7F, pan 0x3F) has no name; team_management_screens.c uses the same call.
