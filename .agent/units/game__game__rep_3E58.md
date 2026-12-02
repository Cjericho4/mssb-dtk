# Character and ball particles

`fn_3_16699C` emits one particle with independent random RGB values. `fn_3_16689C` calls it while a fielder owns the ball. Its anchor is the visible ball or the object selected by `currentStarSwing`, including shared indices for swings 5 and 6. It does not query the catcher's glove or Magical Catch flag.

An ordinary catch in `fn_3_26A74` starts this effect only when the raw fielder character's six-byte family row at DOL `0x800E8558` has unique index 25. All four Magikoopas have index 25. The effect therefore follows that family index, independently of the roster ability bit.

The source/donor UI comparison is a static prediction. Cloner `df297cf` updates DOL family byte 2 only for source UI. To compare, have a Magikoopa clone on an ordinary donor catch the same ordinary ball with each UI setting. The same byte also selects the three-byte hit-by-pitch box at game.rel `.data+0x76FC` in `fn_3_70280`. A DK on a Green Toad slot gives `[100,80,40]` with source UI and `[100,50,0]` with donor UI.

`fn_3_167178` emits twenty particles in a ring at runner bone 4 for Body Check effect 12. Its closest candidate has 25 floating-point register differences. Every retail character has bone 4 on both body variants.

`fn_3_1678A8` emits a Super Catch particle from a random one of 23 bone IDs during clips 8–14 or 17–27. Unlike `spawnCharacterParticles`, the lookup has no fallback. On failure the zero-initialized anchor survives. Both retail Goombas lack bones 7, 18 and 24 from the sampled set. DK lacks 7. Every Magikoopa and Toad has all 23. Both versions of Dixie lack 20 and 26. The 20-line near-miss shows the complete eligibility, placement, and lifetime logic. Five candidates were checked for each effect.
