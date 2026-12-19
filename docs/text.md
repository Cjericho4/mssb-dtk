# On-screen text

How the game stores and draws its text, the two script formats that drive Challenge mode dialogue, and how to write text references in the decomp.

## Where text lives

All text the player reads comes from text bank files in `ZZZZ.dat` (`text/` in `config/GYQE01/assets.txt`). The binaries hold no text of their own in the game's encoding: a scan of `main.dol` and the three RELs for glyph strings (glyph codes ending in `0x4000`) found none. The C strings in the binaries are debug text and file names, which already read as plain strings in the source.

A mode loads a bank file with `ARAMTransfer`, `relocateTextBank` turns its string offsets into pointers, and the result goes in `screenTextArray.textBanks[n]`. The file is a `TextBank` (`include/main/text/text.h`): a `u16` string count, a `u16`, then one offset per string.

| index | `TEXT_BANK_x` | file | loaded by |
|---|---|---|---|
| 0 | `MENUS` | `text/text_strings_790_menus.dat` | `rel_loader.c` at boot; stays loaded |
| 1 | `TEST` | `text/text_strings_11.dat` | `mb_subfunc.c` (`testTextFileDescriptor`) |
| 2 | `RECORDS` | `text/text_strings_599.dat` | the Records book (`dictionary.c`) and Records screen (`records_screen.c`) |
| 3 | - | - | nothing in the decomp |
| 4 | `CHALLENGE` | `text/text_strings_954.dat` | `challenge_loadDialogueTextTask` (`challenge_script.c`) |
| 5 | `PRACTICE` | `text/text_strings_168.dat` | `practice_simulation.c` |
| 6 | `MATCH` | `text/text_strings_23.dat` | `match_loading.c` |
| 7 | `MENUS_SHIFTED` | - | `initTextRendering`: bank 0's string array viewed as a bank, so its string `i` is bank 0's string `i + 1` |
| 8-11 | `FONT` + style | - | the fonts' texture pages |
| 12- | `ICON` | - | the `TEXT_CODE_ICON` textures |

Bank 0's first strings are engine tables, not text: string 1 holds the digit glyphs (`screenTextArray.digitGlyphs`), string 5 the first glyph cell the metrics cover, and string 7 the glyph remap table that `initTextRendering` copies into `glyphRemapTable`.

The number after `text_strings_` in a file name is its string count. Better file names are a proposal (see "Open questions").

## Text IDs

A text ID is a string index within one bank. The same number means different strings in different banks, so code always passes the bank with it: `text_setPtrToWhereCharsAreStored(block, TEXT_BANK_CHALLENGE, 0x2E0)`.

## Encoding

A string is an array of `u16` codes, ended by `0x4000`.

- **Below `0x4000`**: a glyph, as an index into `glyphRemapTable`. In the table's order, `'!'` is 0 and the rest of printable ASCII follows (ProjectRio-Modding's `docs/text_engine.md` lists the order; the font has no `\`, `_`, `` ` `` or `|`).
- **`0x8000 | n`** (`TEXT_GLYPH_DIRECT_FLAG`): font cell `n` directly, skipping the remap table.
- **`0x4000 | code`** (`TEXT_CONTROL_FLAG`): a control code, the `TextControlCode` enum in `text.h`:

| code | meaning |
|---|---|
| `0x00` `TEXT_CODE_END` | end of string |
| `0x01` `TEXT_CODE_NEWLINE` | new line |
| `0x02` `TEXT_CODE_HALF_SPACE` | half-width space (the ordinary space) |
| `0x03` `TEXT_CODE_SPACE` | full-width space |
| `0x05`-`0x0E` `TEXT_CODE_COLOR` | colour; `0x05` is the block's own colour |
| `0x0F`-`0x12` `TEXT_CODE_NUMBER` | the block's `insertedValues[0..3]` as digits |
| `0x19`-`0x1C` `TEXT_CODE_SUBSTRING` | the bank 0 string in the block's `substringIndices[0..3]` |
| `0x2D`-`0x35` `TEXT_CODE_ICON` | one of 9 icon textures (button icons) |
| `0x37`, `0x38` | large font 2, reset font |
| `0x39`, `0x3A` | alternate font on, off |
| `0x42`-`0x4A` `TEXT_CODE_LETTER_DELAY` | typing speed |
| `0x4B`-`0x72` `TEXT_CODE_SOUND` | play one of 40 sounds when typed (Challenge mode voices) |

## Drawing

`screenTextArray` holds 30 `ScreenText` blocks. A block points at one string and has a position, colour, font style, justification and draw group. The scene draw pass calls `DrawText` for every block whose state is `TEXT_STATE_SHOWN` and whose group is being drawn, every frame.

- `initializeTextParameters(bank, string, x, y, group, color, style)` takes the first free block and points it at a bank string.
- `text_initializeNewChannel(scene, record, ..., bank, string, fade)` binds a block to a menu record (a `TextGraphicsObject`), so the text follows the record's matrix and colour. Menus use this.
- `text_setPtrToWhereCharsAreStored(block, bank, string)` points a block at another string.
- `text_setInsertedValues` and `text_setSubstringIndices` fill the values that `TEXT_CODE_NUMBER` and `TEXT_CODE_SUBSTRING` draw.
- `maxLettersToDraw` gives the typing effect; `unk34` is set once the whole string is shown, which is what the message scripts wait for.

## Menu message scripts

`src/menus/challenge/challenge_message.c`, header `include/menus/challenge/menu_message_script.h`.

Challenge mode dialogue runs as bytecode. `menuMessageScriptTable` holds 641 scripts (`menuMessageScript0` to `menuMessageScript640`, named by table index). `menuMessage_start`, `menuMessage_reload` and `menuMessage_setScript` take a table index, copy the script into a work buffer and run it with `menuMessage_step` once a frame. A script is an `s32` array: an opcode, then its operands. Wait opcodes overwrite the opcode under `pc` with an internal opcode and restore it from `savedOpcode` when the wait ends, which is why the script is copied first. Every text operand is a string in the bank `menuMessage_init` selected, always `TEXT_BANK_CHALLENGE`.

The scripts are written with one macro per instruction:

```c
s32 menuMessageScript0[16] = {
    MSG_BEGIN,
    MSG_OPEN_WINDOWS(1, 0, 6),
    MSG_SHOW_ACCENT(0, 1),
    MSG_TEXT(0, 941),
    MSG_TEXT(0, 942),
    MSG_CLOSE_WINDOWS,
    MSG_END,
};
```

was

```c
s32 lbl_2_data_13460[16] = {
    0, 14, 1, 0, 6, 26, 0, 1,
    11, 0, 941, 11, 0, 942, 16, 1,
};
```

Opcodes the scripts use. Words counts the opcode.

| op | macro | words | effect |
|---|---|---|---|
| `0x00` | `MSG_BEGIN` | 1 | reset the choice, next-page arrows and cancel target |
| `0x01` | `MSG_END` | 1 | stop; `menuMessage_step` returns 1 |
| `0x02` | `MSG_WAIT(frames)` | 2 | pause |
| `0x08` | `MSG_SET_TEXT(text)` | 2 | put a string in window 0 without waiting |
| `0x0B` | `MSG_TEXT(window, text)` | 3 | type a string out in a window, then wait for A |
| `0x0E` | `MSG_OPEN_WINDOWS(w0, w1, portrait)` | 4 | open window 0 and/or 1; `portrait` is window 0's icon |
| `0x10` | `MSG_CLOSE_WINDOWS` | 1 | close the windows and accents |
| `0x12`, `0x13` | `MSG_SHOW_CHOICES`, `MSG_HIDE_CHOICES` | 1 | show or hide the choice list (menu group 14) |
| `0x14`, `0x19` | `MSG_CHOOSE_2`, `MSG_CHOOSE_3` | 1 | pick a line with Up/Down and A; B picks the last |
| `0x18` | `MSG_JUMP(script)` | 2 | run another script |
| `0x1A` | `MSG_SHOW_ACCENT(window, kind)` | 3 | animate in one of a window's accents (menu groups 5-7 or 10-12) |
| `0x1C` | `MSG_TEXT_NO_BUTTON_0(text)` | 2 | type a string out in window 0; don't wait for A |
| `0x1F`, `0x27` | `MSG_BRANCH_3(a, b, c)`, `MSG_BRANCH_2(a, b)` | 4, 3 | jump by the line picked |
| `0x22` | `MSG_START_YES_NO(style)` | 2 | start the left/right two-option prompt |
| `0x23` | `MSG_WAIT_YES_NO` | 1 | wait for it |
| `0x24` | `MSG_BRANCH_YES_NO(yes, no)` | 3 | jump by its result; B counts as no |
| `0x25` | `MSG_TEXT_NO_BUTTON(window, text)` | 3 | type a string out; don't wait for A |
| `0x28` | `MSG_HIDE_ACCENT(window)` | 2 | hide window 0's or 1's accent, both with 2 |
| `0x2E` | `MSG_2E` | 1 | sets `MenuScriptState._1976DE` |
| `0x32` | `MSG_HIDE_ACCENTS` | 1 | hide both accents |
| `0x34` | `MSG_SET_CANCEL(enable, script)` | 3 | with enable 1, Start during a message jumps to `script` |
| `0x39` | `MSG_HIDE_ARROWS` | 1 | hide both next-page arrows |

The header also defines the opcodes the interpreter handles but no script uses (compose buffers, `MSG_APPEND_NUMBER`, portrait show and hide, arrows), and the internal wait opcodes. `0x0A` and `0x31` are not handled: the interpreter would stop on them.

The `portrait` operand of `MSG_OPEN_WINDOWS` and `MSG_SHOW_PORTRAIT` goes to `load_Icon(..., 0x54, id)`. Window 1's portrait is always `challengeState->captain` through the same call, so ids 0-5 are `CHALLENGE_CAPTAIN` values and the scripts write them that way. Ids 6-9 are other characters, not yet identified. `MSG_NO_PORTRAIT` (10) shows none.

## Challenge scripts

`src/menus/challenge/challenge_script.c`, header `include/menus/challenge/challenge_script.h`.

A second interpreter, `challengeScript_step`, runs a Challenge mode event: a story scene, a match result, a map event. `challengeScriptTable` holds 55 scripts (`challengeScript0` to `challengeScript54`); `challengeScript_load` takes an index. Most opcodes start a menu task and the next opcode waits for it. Those opcodes keep the task function's address in their name (`CS_START_3EA44`, `CS_WAIT_3EA44`) until the function gets a real name. The text-related opcodes:

| op | macro | effect |
|---|---|---|
| 5 | `CS_MESSAGE(script)` | start a menu message script |
| 6 | `CS_WAIT_MESSAGE` | wait for it |
| 27-32, 72, 73, 84 | `CS_MESSAGE_N` | start a message script whose index the opcode computes from the captain and opponent, e.g. `364 + captain * 6 + opponent` |
| 63, 65 | `CS_SHOW_TEXT_4(text)`, `CS_SHOW_TEXT_5(text)` | show a `TEXT_BANK_CHALLENGE` string in menu group 4 or 5 (the story scene captions) |
| 64, 85 | `CS_HIDE_TEXT_4`, `CS_HIDE_TEXT_5` | hide it |
| 66-68 | `CS_PLAY_ANIM(anim)`, `CS_WAIT_ANIM`, `CS_WAIT_ANIM_FRAME(frame)` | play a scene animation and wait for its end or a frame |

The header's enum lists every opcode with its effect.

## Writing text references

- Pass a bank as `TEXT_BANK_x`, never a bare number.
- Write a text ID as its number. Never copy a string from a bank file into source or comments: the bank files are game assets, and AGENTS.md forbids committing them.
- Name a text ID, or a range of them, only from what the code shows (which screen draws it, which table indexes it), and say which bank it belongs to in the name or a comment.
- Write a menu message script with the `MSG_` macros and a Challenge script with the `CS_` macros. A script ID in code is a table index: `menuMessage_setScript(0x26C, 0)` runs `menuMessageScript620`.
- A string the game builds at run time (a number, a name) goes through the compose buffers or `insertedValues`; it is still made of bank glyphs.

## Open questions

- **Bank file names.** `text_strings_<count>` names files by size. The table above gives each file's loader; `text/menus`, `text/test`, `text/records`, `text/challenge_dialogue`, `text/practice` and `text/match` would follow `docs/naming.md`.
- **Accents.** `MSG_SHOW_ACCENT` animates one of three pieces of a window (kinds 0, 1 and 2; 3 acts as 2). What they look like is not known from the code.
- **Portrait ids 6-9** and the yes/no prompt styles (`lbl_2_data_38CC`).
- **Text ID names.** Bank 0 strings `charID + 8` are per-character strings (Star progression menu, Records); `starRankTextIDs`, `practiceMenu_subMenuTextIds` and `practiceGuidedMessage_textIds` are text ID tables already named. A per-bank enum of text IDs would need each ID's meaning from code, not from the file's contents.
