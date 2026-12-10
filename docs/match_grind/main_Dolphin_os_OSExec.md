# main/Dolphin/os/OSExec  (.text 99.54%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| __OSBootDolSimple | exhausted | 99.04 | inlined-GetApploaderPosition branch shape (lwz r3 / beq+b) and stack slots; the target was built with GetApploaderPosition and ReadDisc auto-inlined, which the existing `#pragma dont_inline on` region forbids |

## __OSBootDolSimple
dead ends:
- Old draft (argv reused as apploader header, entry called with &_04 three times): behaved differently from the game; replaced by an OSExecParams / OSAppLoaderHeader rewrite from the target asm.
- `if (pos) {} else {...}` and `if (pos) goto have_pos;` for the inlined GetApploaderPosition: tie (bne instead of beq+b).
- Reordered `doloffset = pos + size + 0x20` (paren, u32 cast, literal, size first): tie or worse.
- `static inline` copy of GetApploaderPosition: not inlined under the existing dont_inline pragma.
worked:
- Rewrite with SDK-shaped locals; `enabled = OSDisableInterrupts();` supplies the target's slot at sp+0xd8.
- Function-scope `block2` for the final reboot read (target puts it above the nested blocks at sp+0x8c).
- `doloffset = pos + size; doloffset += 0x20;`.
measured, not kept:
- One-case `switch (pos) case 0: {...}` reproduces beq+b (99.43); unnatural form.
- Extra unused u32 locals around block2 shift frame to 0x130 (99.49 with the switch); invented locals.
next: scratch build of the unit without the pragma (build/.match_grind/cc.sh) inlines GetApploaderPosition exactly as the target does and all ReadDisc calls; the target keeps the first two ReadDisc calls out of line. Finding why (call order, inline budget) is the only lead, and it needs the dont_inline region changed, which is existing pragma debt.

## Open questions
- `#pragma dont_inline on/reset` around __OSBootDolSimple and __OSBootDol is existing debt; the target evidently auto-inlined GetApploaderPosition into the doloffset == -1 branch.
- lbl_8010BFC0 ("2004/02/01", apploader date compared by strncmp) and lbl_803CBD98 (DVD reset prepared flag, SDK name `Prepared`) keep placeholder names.
- 5-byte gap after lbl_8010BFC0 in .data is an auto-generated gap symbol (gap_08_8010BFCB_data). Not touched.
