# main/main/challenge/cap_application  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- g_Challenge + 0x42EC is a u32 with no name inside the untyped _40EE block of ChallengeState; menus increment it (challenge/challenge_results.c) and reset it (challenge/challenge_board.c). Its low byte selects the stat bonus (values 0..4, enum-shaped, no enum).
