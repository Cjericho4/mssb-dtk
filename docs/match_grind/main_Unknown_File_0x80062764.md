Status: complete (2026-11-30)

# main/Unknown/File_0x80062764

Unit: 23.97% -> 100.00%.  Flipped to Object(Matching) in configure.py; `ninja` sha1 check green (build/GYQE01/ok).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80062764 | 48 / 48 | 0 | 100.00 | matched |
| fn_80062794 | 48 / 48 | 0 | 100.00 | matched |
| pushDictionaryAudioGroup | 52 / 52 | 0 | 100.00 | matched |
| fn_800627F8 | 52 / 52 | 0 | 100.00 | matched |
| fn_8006282C | 48 / 48 | 0 | 100.00 | matched |
| fn_8006285C | 52 / 52 | 0 | 100.00 | matched |
| fn_80062890 | 68 / 68 | 0 | 100.00 | matched |
| playPlayerSelectedSound | 116 / 116 | 100 | 100.00 | matched |

What it is: menu sound/draw-item helpers.
- fn_80062764(item): stores the item into lbl_80108B84 (a DrawItemRequest {0x25, fn_8006282C, item}) and registers it with fn_800215F8.
- fn_80062794(voice): `sndFXCheck(voice) != SND_ID_ERROR` (BOOL).
- pushDictionaryAudioGroup / fn_800627F8 / fn_8006285C: push audio group 0, 0x31, 0x20 from audioFileDescriptors.files[5/0x27/0x26] via fn_80021518 (all return 0); fn_8006282C is the void variant of the 0x20 push and doubles as the request callback.
- fn_80062890(index): sndFXStartEx(lbl_80108E38[index], lbl_80108B3C[index], 0x3F, SND_STUDIO_DEFAULT).
- Data: lbl_80108B18 (per-character voice volumes), lbl_80108B3C (per-effect volumes) and lbl_80108B84 are defined in C with the original bytes.

## Log
- [S1] all seven new functions matched on the first compile; data tables defined from the asm bytes.
- [S1] readability pass: done (SND_STUDIO_DEFAULT, SND_ID_ERROR, BOOL return, files[] index into audioFileDescriptors); pan 0x3F kept raw (no named constant).
- [S1] Prune & promote: matching_notes.md entry added (subfic/addi/or/srwi idiom); unit flipped to Object(Matching); full ninja + sha1 check green; report unchanged for every other unit.
