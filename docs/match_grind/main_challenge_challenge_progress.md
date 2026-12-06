# main/challenge/challenge_progress  (.text 97.37%, 8/11 functions matched)
readability pass pending: challengeDrawStarsOnMissionMenu, challenge_isCharRecruited, challenge_checkRecruitment, intermediateStatBuffForScoutFlags, intermediateStatBuffForCompletedMissions, challenge_getStarRank
| function | status | pct | what is left (one line) |
|---|---|---|---|
| challenge_hasRecruitedEnoughNonBowserCharacters | pending | 87.08 | not attempted yet; check the loop bound (45) against the target and the BOOL return |
| challenge_countRecruitedCharacters | pending | 90.72 | not attempted yet; check the loop bound (48) and the int return against the asm |
| challenge_leftoverTeammatesJoinBowserJr | pending | 96.92 | not attempted yet; the second loop reads t from the first loop's last iteration; check whether the asm reloads the tracker |

## challenge_hasRecruitedEnoughNonBowserCharacters
next: check the loop bound (45) against the target count, and the BOOL return.

## challenge_countRecruitedCharacters
next: check the loop bound (48) and the int return against the asm.

## challenge_leftoverTeammatesJoinBowserJr
next: check whether the asm reloads the tracker between the two loops.

## Open questions
- src/Unknown/File_0x80056ae4.c declares `s32 determineIfMissionDescriptionIsShown(s32 charID)` and does not include this header. It is ABI-compatible with the s16 (int) definition here. The owner of that file should align the declaration.
- scoutMissionTable (.data 99.74%) and starRankByMissionCount (99.10%) are not investigated.
- Literal loop and array bounds (54, 48, 45, 6) in the older functions are not named.
