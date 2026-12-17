# menus/menus/captain_select/captain_select  (.text 100.00%, 17/17 functions matched)
Status: complete

## Open questions
- captainSelect_handleInputs: the button that closes the debug camera menu (`INPUT_BUTTON_START`) is a guess. Retail never runs that arm, and its test was deleted after register allocation. The bytes only show that it loaded something, so it was not the flag cleared just before.
- captainSelect_handleInputs: the repeated `input.newInput == 0` test copies the target's second branch on one compare. The original condition behind it is unknown.
- Readability pass not yet done: captainSelect_setupCameraProjection, fn_2_166CC, fn_2_16664, fn_2_16460, onlySetPort1ToActiveOnInitialCapSSLoad, captainSelectScreenInputs, fn_2_15A90, loadNewCaptainModelOnCapSelectScreen, fn_2_150D0, captainSelect_randomizeCaptainForSlot, captainSelect_handleCursor, fn_2_14BB8, fn_2_14574. captainSelect_handleInputs was checked: the menu screen ID (0xA) and the sound IDs (0x1B7, 0x1B9) have no enum yet.
