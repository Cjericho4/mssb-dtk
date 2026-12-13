# game/game/ball/ball_visuals  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- The local storage at .bss+0x16AC..0x1727 has no known references. The trail table passes the address at header + 4 + 0x20 * index to SetDisplayStateTexture. Its byte at +0x0D is wrapT in TextureBody.
