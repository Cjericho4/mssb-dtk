# main/main/frontend/process_code_update  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- The row count must stay a plain signed 14: `ARRAY_COUNT(gameSetUpStep.stepFlags)`, cast to s32 or not, drops the loop guard.
