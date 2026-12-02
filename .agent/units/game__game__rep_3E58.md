# Character and ball particles

`fn_3_16699C` emits one particle with independent random RGB values. `fn_3_16689C` calls it while a fielder owns the ball. Its anchor is the visible ball or the object selected by `currentStarSwing`, including shared indices for swings 5 and 6. It does not query the catcher's glove or Magical Catch flag.

An ordinary catch in `fn_3_26A74` starts this effect only when the raw fielder character's six-byte family row at DOL `0x800E8558` has unique index 25. All four Magikoopas have index 25. The effect therefore follows that family index, independently of the roster ability bit.
