## Minigame effects

The effects list created by fn_3_154C7C stores the source position and rotation pointers in each particle. The first particle uses them to build a transform and sample an offset. fn_3_1549F0 applies that initialization to an existing list. Both use the same inline initializer. The standalone node initializer places its two local vectors in the opposite stack order, so its body is separate.

fn_3_14D2C0 copies the translation column of a barrel actor bone matrix into the effect offset. Taking the address of entries_68[slot].unk34 as an AnimLevel1** and dereferencing it reproduces the indexed load exactly. For fn_3_14E894, the saved two-row candidate trails retail by one zero materialization. Read the list head before computing the signed particle group to reproduce instruction scheduling.

fn_3_1542F4 draws live particles and restarts them when their delay or lifetime expires. It converts stored radians to degrees before it writes the lifetime and constructs the rotation matrix. Distinct branch-local alpha variables reproduce both halves of its fade.

fn_3_1552AC drives the equivalent effect from the ball position and its three spin angles. Its scale rise and fall use one third of the attachment effect step. The effect callbacks and both list paths match the retail object together.
