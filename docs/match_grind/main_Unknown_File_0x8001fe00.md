# main/Unknown/File_0x8001fe00  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- `include/Unknown/sprt.h` declares `DrawSprite_TexObj(void* vtx, void* texObj, s32 arg2)`; the body never reads arg2 and the calls in File_0x8000ba3c and File_0x80039aa8 leave r5 unset, so the real prototype has two parameters. This unit declares the two-parameter form locally. Fixing the header (and the callers in text.c, File_0x8000ba3c.c, File_0x80039aa8.c, scene_effects.c) took drawTransformedSprite 99.33 to 99.92 but updateHUDRelatedUI 49.02 to 48.95, so it was not kept.
- `currentScene == 13` and the other SceneChangeState.currentScene values have no enum.
- `SceneChangeState.textureEnd` (+0x04) is passed as the texture object to DrawSprite_TexObj; the name may be wrong.
