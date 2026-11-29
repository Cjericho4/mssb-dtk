#!/bin/bash
# Merge new astra-batch2 and main commits into the merge-astra worktree, build, check matches.
S=/tmp/claude-1000/-home-plex-repos/22547d11-ab0d-4e29-96c8-9abd657982ad/scratchpad
W=$S/merge-astra
cd "$W" || exit 1
export PATH=$PWD/.venv/bin:$PATH
fnames() { python3 tools/find_matches.py build/GYQE01/report.json | sed 's/.*Function: \([^,]*\),.*/\1/' | sort -u; }
[ -f $S/merged_fns.txt ] || fnames > $S/merged_fns.txt
before=$(git rev-parse HEAD)
BRANCHES="astra-batch2 $(git for-each-ref --format='%(refname:short)' 'refs/heads/astra*' | grep -vx astra-batch2) main"
for br in $BRANCHES; do
  n=$(git rev-list --count HEAD..$br)
  # count only patches not already present (cherry-picked copies show as "-")
  # unique = not patch-equivalent AND no commit with the same subject already merged (reworked copies)
  u=0
  for c in $(git cherry HEAD $br 2>/dev/null | grep '^+' | awk '{print $2}'); do
    subj=$(git log -1 --format=%s $c)
    git log --format=%s HEAD | grep -qxF "$subj" || u=$((u+1))
  done
  echo "$br: $n new commits, $u unique patches"
  [ "$n" = 0 ] && continue
  if [ "$u" = 0 ]; then git merge -q -s ours -m "Merge $br (all patches already present)" $br; continue; fi
  if ! git merge --no-ff -q -m "Merge $br" $br; then
    echo "CONFLICT merging $br:"; git diff --name-only --diff-filter=U; git merge --abort; exit 2
  fi
done
[ "$(git rev-parse HEAD)" = "$before" ] && { echo "nothing new"; exit 0; }
python3 configure.py >/dev/null 2>&1
if ninja > $S/ninja.log 2>&1; then :; else echo "BUILD FAILED"; grep -E "Error|error" $S/ninja.log | head; exit 3; fi
grep -A3 "^  All:" $S/ninja.log | head -3
fnames > $S/new_fns.txt
lost=$(comm -23 $S/merged_fns.txt $S/new_fns.txt)
echo "matched: $(wc -l < $S/new_fns.txt) (was $(wc -l < $S/merged_fns.txt))"
if [ -n "$lost" ]; then echo "LOST MATCHES:"; echo "$lost"; exit 4; fi
mv $S/new_fns.txt $S/merged_fns.txt
echo OK
