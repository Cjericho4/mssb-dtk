# main/Unknown/File_0x80058394  (.text 100.00%, 4/4 functions matched)
Status: complete

## Open questions
- `int translateStarSwing(u8)` / `int translateStarPitch(u8)` are declared in this file instead of including mb_subfunc.h, which declares them returning u8. The definitions in mb_subfunc.c must stay u8 to match (an int return adds a clrlwi there). The callers here and in menus/text_76874 use the results without narrowing.
- The flag bytes at g_TeamManagement+0xCF63 (zMenuPageLoaded) and the cursor/playerWhoPaused fields are read through a file-local TEAM_MANAGEMENT_LOCAL_VIEW view.
- The CharacterStats bytes 0x34-0x36 (CaptainStarHitPitch, NonCaptainStarSwing, NonCaptainStarPitch) are used as they are. The +11 bias is undocumented.
- HitTrajectoryPushPull and HitTrajectoryHighLow switch on 0/1/2 with no enum. The UI record handles (281-307 off firstHandle, 0x19A-0x1D0 off firstHandle + port) have no names.
- `pitch = (u8)star - 1` in the challenge fallback carries a no-op cast. A plain `star - 1` is CSE'd with the call argument, and the target recomputes it.
