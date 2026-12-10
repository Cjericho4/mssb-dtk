# main/Unknown/File_0x80061b9c  (.text 76.92%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| teamManagementGraphics_initialLoad | pending | 76.92 | instruction-level: ARG_MISMATCH rows for battingOrderInfo, fieldingAlignmentInfo, battingOrderScreen and fieldingAlignmentScreen (target sets r3 = scene before each call); register allocation in the CHALLENGE loop (lineUp, roster and Static pointers in r24-r26) |

## teamManagementGraphics_initialLoad
worked:
- The in-game path (_06 == 2) is the else arm and the menu path is the if arm. The target lays out the in-game block last: 3.77 -> 75.61.
next: check whether a scene-taking prototype is right for the four helpers before changing anything. Then the register allocation of the loop in the CHALLENGE branch.

## Open questions
- The helpers teamManagementGraphics_battingOrderInfo, _fieldingAlignmentInfo, _battingOrderScreen and _fieldingAlignmentScreen take the scene in r3 in the target. include/Unknown/team_management_screens.h declares them void(void). Not changed; the header is shared.
- playerWhoPaused is read sign-extended in the target (lbz + extsb). The local view declares it s8; the full header declares it u8.
- `g_Challenge.opponentCaptainCharID == 0x13` is a literal. No CHAR_ID enumerator was checked for the value 0x13.
- `teamName[pw]` compiles to (t & 3) << 16 and is written as `& 3`. Confirm the intended meaning before the readability pass.
- The loop indexes lineUpInfoStruct with team 0 only. The target loops over lineUpInfoStruct[0].
- The field at 0xCF45 (stored as 0 on entry) has no name in the header; kept as unkCF45 in the local view.
