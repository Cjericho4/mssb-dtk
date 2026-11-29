# menus/menus/gap_5E84C (src/menus/gap_5E84C.c)

fable-3, 2026-11-29: 35 -> 7 unmatched (28 slot state machines matched; recipe in
`.agent/lessons/2026-11-29-fable-3.md`).

Left, none of them near-misses:
* `fn_2_623AC`, `fn_2_62A38`, `fn_2_642F8`: read panel data with an unscaled slot index
  (`lha 0x72F0(base + unk1976FA * 0x28 + unkA)`, `lwz 0x72EC(...)`, `lha 0x72CA(base + unkA)`),
  i.e. byte offsets into MenusPanelState around 0x1E9E..0x1EC6; the layout there has to be worked
  out first. Otherwise they are the same shape as fn_2_625B0 / fn_2_5FDC4 (digits) / fn_2_648CC.
* `fn_2_62D18` (2.1 KB) and `fn_2_5F458` (2.4 KB, 20 `fn_800363D8` calls): big slot machines, not read.
* `fn_2_5EB78`, `fn_2_5E84C`: not slot callbacks, not read.

Facts: `GameInitVariables* settings = &g_d_GameSettings;` / `SaveData_80354768* save =
&lbl_80354768;` as the first local gives the hoisted `addi r29/r30` in the prologue.
`fn_8006C268` is declared with an s32 result here because the callers sign-extend it again.
`Gap5E84CMissionState` (in the .c) is a partial view of `*lbl_2_bss_1A8240`.
