## Roster and option screens

- `fn_2_7E194` resolves the other side’s captain ID through the nine team slots, then uses that slot’s order value for the on-screen animation. Retail assumes the captain is present.
- `fn_2_837D8`, `fn_2_83974`, `fn_2_84194`, and `fn_2_84388` all use byte 0x2B of the input state. The menu waits for its panes before publishing the selected option. The closing path writes -1.
- `fn_2_85310` resets the prompt’s idle timer to 600 on input. `fn_2_854B0` asks about progressive display mode, applies the answer, and waits for acknowledgement.
- `fn_2_73994` uses the two captain table indices for its non-Challenge preview. In Challenge it takes the player and opponent captain IDs from the save data. The two IDs select 0xA0-byte stat rows. Byte 0x34 selects an icon through `lbl_2_data_2B3A4`.
- Six drafts in `.agent/attempts/` record the closest results for `fn_2_7EF68`, `fn_2_74E14`, `fn_2_75B58`, `fn_2_80E0C`, `fn_2_834F0`, and `fn_2_7D85C`. Start from those before trying new forms. For the two-instruction count scheduling difference in `fn_2_80E0C`, compare the matched `fn_2_7E194` counter increments before each pane call.
- The closest two-sided star preview candidate is now in `.agent/attempts/fn_2_73994.c` (33 differing lines). The Challenge-only preview `fn_2_760CC` matches with the named `captainStar` field. `fn_2_7D85C` remains at 14 scheduling differences after three scheduling strikes.

### Tournament custom paint and in-game portraits

The 54-entry HUD, menu mini, and grid art can retain the stock source's face even when custom body paint differs. Reproduced with Cloner `origin/main` `df297cf` (core tree `9a739e737bd4cd2095f764e7ea38e95bb4bc530c`) on a clean USA revision 0 disc. Use the Tournament `api::run_job` settings: DK source 2, donors 29 and 30, `colour = "original"`, `ui_source = true`, `copy_stats = true`. Supply opaque 8×8 checkerboards to `t02_64x64.png`, `t03_64x64.png`, `t05_64x64.png`, `t07_64x64.png`, and `t08_128x128.png`. Alternate RGB `F61C40/FF9B10` for donor 29 and `1E48F8/00D7F5` for 30.

Read the finished ISO and decode the effective in-match body and the portrait textures to unpadded RGBA. All five body materials differ between the two donors and stock DK. Material 2 SHA-256 is `df46ec016e94377703b5cd90da2b272b17e840df3d7b87aa55605befdce38601` for donor 29 and `6fb2603ebadc33c5a42dbbdd9b3d7f2282a54e2a185389f9590e12c78308cb3c` for 30. The two HUD cards (resource 1, textures 59/60) and grid portraits (sequence 0x19, textures 33/34) equal stock DK: `fe3d7d4f904d1b2a1f4255e95a43ce5ba3a198ff22360de525d65eae4d711fea`. The two lineup minis (sequence 0x83, textures 182/183) also equal stock DK: `539028b5ea89a16578a41ef79120f4c821e16de4f0a930b226666d267b7a0c38`. Their packed GX pixels and palettes are identical to stock DK too. The retail donors have different portraits before patching.

In the finished ISO, `game.rel` section 5 +0x6140 is byte-identical to both HUD descriptors in the DOL and points to `ZZZZ.dat+0x1A6B3000`. The call at game .text +0x5BFB8 loads it into UI slot 12. Game .text +0x91DF8..+0x91E00 reads the runtime roster's 16-bit charID at +0x24 and writes it to the pane as a 16.16 frame. The Cloner's `copy_portrait` and `patch_menu_art` receive a palette recolour. Tournament supplies its neutral colour and provides PNGs only to the body painter. To regress a painted-head fix, resolve these three frame maps independently, preserve stock DK's own pixels, and compare the two donor lookups after reopening the generated ISO. The 32-entry shared-unique-index portrait resource is a separate route.

`game/rep_16B8::fn_3_9669C` provides a second independent retail consumer. In a normal match it reads the four `g_Runners[i].charID` fields at +0xE2, skips negative/empty slots and sets each runner portrait pane (scene base +5..+8) to `charID << 16`. The three base indicator panes at +9..+11 have fixed frames 0, 1 and 2. The mini-game branch has separate fixed player frames. Changing paint for an in-game runner therefore requires the portrait referenced by the clone ID, independent of the body model.

The script entries for `game .data+0xF224` (upcoming batters, panes 5–7) and `game .data+0xBFEC` (four runners, panes 5–8) bind logical resource 1 and sequence 0x83. These two scenes show the 52×60 CI8 common mini portraits. The matching separate 50×50 HUD card was independently observed in the finished image; its runtime use cannot be inferred solely from the raw-ID writes in those two scenes.

Live confirmation, isolated Dolphin 2503 Exhibition on a two-clone Cloner ISO, core tree `9a739e737bd4cd2095f764e7ea38e95bb4bc530c`, `ui_source=true`. The active game module reported ID 3, text `0x8063f094`. A debugger temporarily set the first two runner `charID` fields to 29 and 30 in place of 24 and 0. The retail code at text +0x96850/+0x96878 then stored frames `29 << 16` and `30 << 16` in separate existing runner panes (`0x803a0e20` and `0x803a0ee0`, each field +0x5C). Both input fields were restored after the observed writes. No pane frame or texture was injected. Coupled with the identical decoded frame hashes above and the BFEC sequence-0x83 bindings, the two runner heads resolve to identical stock DK art for this red/blue custom-paint fixture. The 50×50 card bank was checked on disc separately.

`fn_2_79930` initializes all nine positions of one team in the lineup screen. Per roster slot `i`, `order[side][i]` chooses the pane position and the signed raw `teams[side][i]` chooses the portrait frame (`charID << 16`). Thus two slots with identical DK body models can display distinct portraits, and a position swap should move the existing portrait with the roster entry. Use `side * 9 + (pos + (scene->unkIndex + offset))` for this pane family to reproduce MWCC scheduling.

`fn_2_7F8BC` refreshes one roster portrait when the cursor is on a field position. It searches the team’s nine `order` values for the cursor position, reads `teams[side][found_slot]`, and writes its signed character ID to the portrait frame. It then updates chemistry stars and the selected character display. A signed 32-bit temporary for the character ID matches the retail code.

The captain-star preview in `fn_2_7630C` resolves the hovered captain table index and the previously selected index for that side through `lbl_800FE5D4` before reading the character stat row at +0x34. The 12-entry captain table holds character IDs. For one player, the P1 mapping selects the side. For two players, the caller supplies the controller index. A replacement slot ID, captain-table index and controller side are distinct inputs.

The roster details screen `fn_2_76DF0` reads the selected raw character ID's 32-bit fielding ability mask at stat row +0x20 and passes it to `fn_2_76650`. That menu displays two ability icons. An offline count of the 54 retail GYQE01 rows found 38 with one visible ability and 16 with two. Adding Magical Catch (bit 7) while preserving the inherited abilities would produce a third visible ability for source IDs 0, 1, 2, 3, 4, 5, 6, 9, 10, 11, 14, 15, 17, 19, 37 and 53. DK already has Clamber and Laser. The Cloner should validate the effective, inherited mask before building and explain the two-icon limit when an edit exceeds it. This result comes from the retail display code and a read-only scan of the stock rows. No out-of-range gameplay behavior was tested.

The detailed roster card (`fn_2_76DF0`) obtains a specialty label from DOL `fn_80064918(rawCharID)` at table `0x80109124`. Menus `.data+0x2B59C` panes 0xCC and 0xCD bind logical resource 1, sequence 0xAF. Each of its two image layers maps frames 0–5 to texture headers 315–320. The decoded labels are Batting, Pitching, Fielding, Running, Might, and Nothing Particular. On the saved GrandPOOBear vs xwater image, donor 30 has model and unique index 2 (DK), but the label entry remains frame 3, Running. DK resolves to frame 0, Batting. A `ui_source` clone should inherit its source’s label; keep the labels and numeric ratings separate. The on-disc table and artwork were checked. This did not require advancing a match.

`fn_2_7EF68` highlights the current field position by comparing positions 0 through 8 with the cursor. `fn_2_7FAFC` uses the new and prior per-side captain-table index outside Challenge. In Challenge it uses the raw player or opponent captain saved at +0x441D/+0x441F for both sides of that comparison. Their row +0x34 captain-star fields select preview art, independent of which ordinary roster position is highlighted.

`fn_2_78AC0` completes a held lineup-position transition. It searches the side’s position map for the picked-up field position before reading the corresponding roster ID. A valid character at a distinct position adds one portrait-animation wait. This step clears the held-position sentinel after the animation. `fn_2_80E0C` waits for two or six panel animations according to side, opponent input state, and controller mode.

`fn_2_80F5C` sets up the per-side captain panel, then calls `fn_2_7630C` to select the captain art and `fn_2_74F40` to draw the displayed ratings. One-controller Exhibition can use its alternate side panel; Challenge explicitly suppresses the Exhibition opponent panes.

### Exhibition rating bars in a four-DK Cloner build

The captain picker and Select Teammates read four menu-rating bytes from the selected character's own 0xA0-byte parameter row. The bytes at +0x37, +0x38, +0x39 and +0x3A encode Batting, Pitching, Running and Fielding, respectively. The screen lists Fielding before Running. The foreground panes 0x9B–0x9E and their backing panes 0xA3–0xA6 use zero-based frames for each rating. The game does not calculate the four ratings from the selected gameplay parameters.

The current Cloner core (df297cffeccc, source DK 2, copy_stats and ui_source on) built four clones in a private GYQE01 ISO with SHA-256 09ea276d15b64c260c4d4808413a329419cd21073bfc44f389038d5c56533b3f. Each clone received the same value in four gameplay fields: slap_power, fastball_speed, speed and throwing_arm. The following values are decoded game ratings in table order.

| Slot | Value in each gameplay field | Explicit menu ratings | Visible ratings in both screens |
| --- | ---: | --- | --- |
| 29 | 10 | none | 8, 7, 4, 4 |
| 30 | 200 | none | 8, 7, 4, 4 |
| 31 | 10 | 1, 3, 7, 9 | 1, 3, 7, 9 |
| 32 | 200 | 10, 8, 4, 2 | 10, 8, 4, 2 |

A Dolphin 2503 Exhibition replay injected each donor ID into one selectable captain-grid cell before selection. For Select Teammates it moved the cursor from Clear to the existing first player. Retail code loaded that character through the lineup position and resolved the four ratings. The probes inspected both visible pane sets after fn_2_74F40 ran. The test did not write to the stats, bars or renderers. All eight observations matched the finished ISO rows. The Cloner can label these fields as separate display ratings and retain manual values when a player edits gameplay parameters.

The matched team-chemistry refresh (fn_2_75BE4) averages the nonzero selection flags for up to eight teammates, excluding the captain by raw character ID. It displays one star at 1–14, two at 15–34, three at 35–54, four at 55–69 and five at 70 or higher. Two clones that use different roster IDs are distinct for this exclusion, even when both use the same source model.

### Remaining menu and field HUD attempts

The draft patches in `.agent/attempts/roster3_20261202/` apply to `4ec5e240b3503a39a2974043fbda38971418d4e6`. Each filename identifies a source unit. Some units use fields declared in the header-only patches. To recover the complete working set in a clean, appropriately claimed worktree at the recorded revision, run `git apply --unidiff-zero .agent/attempts/roster3_20261202/*.patch`. A temporary index reproduced all 12 working files byte for byte before hand-in. These are partial reconstructions. They do not count as accepted matches.

The closest menu candidates include the nine-player lineup confirmation fn_2_5444, the chemistry completion check fn_2_75B58, the roster panel initializer fn_2_8279C and the stadium/option selector fn_2_834F0. The chemistry completion check exhausted its register-allocation refinements; its best draft differs in four operands. The remaining game HUD drafts include fn_3_94BC4 and fn_3_93688. See the live verification above before interpreting the status bars in fn_2_74F40.

### Lineup readiness

The saved fn_2_79764 draft checks all nine roster panes at frame 20 and the selected side's chemistry stars at frame 30. It advances the side to phase 2 only when both groups are ready. Use `side * count + (slot + firstPane)` inside both calls. This groups the index arithmetic the way MWCC expects. An inline star check with an explicit five-pane base and copied zero counters reproduces every target instruction. Eleven aligned rows still use different registers for the star count, base, slot and accumulators.

The fn_2_834F0 draft uses a signed difference between the option limit and an option in the range 0–3. Only one comparison differs. The C emits a subtract with condition codes where retail compares the two values directly.
