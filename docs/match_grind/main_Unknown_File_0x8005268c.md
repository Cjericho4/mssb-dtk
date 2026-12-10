# main/Unknown/File_0x8005268c  (.text 99.39% report, 13/14 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| graphics_relatedToVsScreen | exhausted | 98.24 | In the scissorMode 2 path the target keeps `&cameras[1]` and its view pointer in r30 and r29. |

## graphics_relatedToVsScreen

worked:
- Written through CAM_LOOK(n) and CAM_PROJECT(n, slot, t, b, l, r) macros that index `cameras[n]` directly. The target re-forms the cameras address after every call: 81.94 to 97.62 (98.24 report).
- The extern lbl_803CC8xx float symbols replaced by literals.

dead ends:
- A cam pointer in CAM_LOOK: 84.85.
- Pointer assigned after the callback: 97.05.
- A cam or view block for camera 1: 96.08 and 92.62.

## Open questions
- Placement: fn_80052634 (head, placed by default rule) starts the fade task fn_800521B0 and fills the task's +0x14/+0x18/+0x1C fields that only fn_800521B0 reads; it likely belongs at the tail of File_0x800521b0.c (Matching), which ends where it starts. Evidence is a call and a private task layout, not file-local data (medium).
- fn_80052634 returns the task (rep_0610.c stores the result); model.c and menus/rep_0F60.c declare it void, rep_0610.c as u32.
- Unit blocker for 100%. The .sdata2 pool order does not match. Target order: 0.0, 0.25, -1, 1, 320, 224, -0.175, 0.175, -0.25, 512, -240, 240, -320, -512, 1280, 0.375, -0.125, -160, 160, 0.125, -0.375, -5, -4, -pi. Ours, in first-use source order: -1, 0, 1, 320, 224, -0.175, 0.175, 0.25, and so on. Everything after the first four matches first-use order. Something before isWorldPosOnScreen in the original used 0.0, then 0.25. The likely cause is a function the linker dead-stripped, whose literals stay in the pool. Not reproduced, since that would mean inventing a function.
- Named .sdata2 objects for the 24 values were measured and rejected. Non-const globals stop the constant reloads (fn_80052D70 at 36%). Const objects are folded back into a literal pool.
