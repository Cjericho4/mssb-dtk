## Animated sprites

`fn_3_BF8F8` draws camera-facing textured quads from 0x44-byte records. Each record chooses a texture archive and a texture index, then applies animated opacity and an optional transform callback. `fn_3_BFB3C` is the default callback. Its eight tracks supply X/Y scale, X/Y/Z translation, Y/Z rotation, and opacity. Absent scale and opacity tracks default to one. Other absent tracks default to zero.

The key sampler `fn_3_BFDA4` has a full candidate in `.agent/attempts/fn_3_BFDA4.c`. It searches forward or backward from a saved cursor, interprets a 12-bit frame and a 4-bit curve mode, and handles linear and cosine interpolation. Retain a signed 32-bit count and a byte cursor in the prototype. Its remaining 22 differences concern register allocation and instruction order around the segment endpoints.

`fn_3_BA538` draws a quad from both sides using separate colors. Its saved candidate has two reversed multiplication operands in the translation computation. The measured 0x100-byte frame needs the padded control record.

The saved fn_3_BC2DC candidate updates the per-actor foot flags from bones 0x1E and 0x22 using a per-character threshold in lbl_3_data_17000. Fielders use the active controller state and runners use their mash percentage. Only register allocation in the fielding loops differs.

Both constructors `fn_3_BB7F4` and `fn_3_BBBC4` create a type 0x19 effect. Each linked-list element has its own width, height, spin, front/back colors and staggered start time. `fn_3_BB15C` resets these per-particle values. `fn_3_BB454` initializes the full list. The constant angle passed to sin/cos shares its read-only zero with velocity and rotation. Qualify the zero and one pool symbols const to retain their original scheduling.

The saved fn_3_BBF94 dispatcher reproduces the 42-entry game-status jump table from retail and calls the foot-effect logic for thirteen actors. Ten instruction differences swap the actor index and model-list base. The two other reported differences are the generated jump-table symbol name.
