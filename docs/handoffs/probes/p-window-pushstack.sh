#!/bin/bash
# The tables' window: steps 1-4 (and 5 only with PUSH=1). P's, 31 Dec.
set -u
S=/tmp/claude-0/s/754125156528/scratchpad; REPO=/home/user/TheEngineEngine; R=$REPO/docs/handoffs/patches
WT=$S/push-${1:-dry}; BR=claude/awesome-gates-ntdb58
cd $REPO && git fetch -q origin $BR || { echo "fetch failed"; exit 1; }
HEADNOW=$(git rev-parse FETCH_HEAD); echo "1. head $HEADNOW"
for t in sim tests host tools content cmake; do a=$(git rev-parse FETCH_HEAD:$t); b=$(git rev-parse 0707671d:$t); [ "$a" = "$b" ] || { echo "STOP: $t moved on the head ($a)"; exit 1; }; done
git diff --name-only 0707671d FETCH_HEAD -- docs/manual | grep . && echo "NOTE: docs/manual touched since 0707671d"
rm -rf $WT; git worktree prune; git worktree add -q --detach $WT FETCH_HEAD || exit 1
cd $WT
cp $REPO/docs/handoffs/patches/p-window-bake.patch $S/w/bake.at.push.patch
while read n s; do a=$(sha256sum $R/$n.patch | cut -c1-16); [ "$a" = "$s" ] || { echo "STOP: sum $n $a != $s"; exit 1; }; git am -q $R/$n.patch 2>/dev/null || { echo "STOP: am $n"; git am --abort; exit 1; }; done < $S/w/legs3.txt
echo "2. 32 files on: $(git rev-list --count $HEADNOW..HEAD) commits, head $(git rev-parse --short HEAD)"
a=$(sha256sum $S/w/bake.at.push.patch | cut -c1-16); [ "$a" = "64934b8ece0e31eb" ] || { echo "STOP: bake sum $a"; exit 1; }
git am -q $S/w/bake.at.push.patch || { echo "STOP: am bake"; git am --abort; exit 1; }
echo "3. bake on: head $(git rev-parse HEAD)"
# 4. checks
want=$( (sed -n '/^patch-ids/,$p' $S/w/push-order3.txt | tail -n +2 | awk '{print $1}'; echo 2c6a4872f8686a66) )
got=$(for c in $(git rev-list --reverse $HEADNOW..HEAD); do git show $c | git patch-id --stable | cut -c1-16; done)
[ "$want" = "$got" ] && echo "4a. 40 patch-ids equal to the list's, in order" || { echo "STOP: patch-ids differ"; diff <(echo "$want") <(echo "$got"); exit 1; }
bad=0; for p in sim:4426ef63 tests:b22709b0 host:68a26e1a tools:b953fe4a .github:d9cded27 content:d18d2a50; do t=${p%%:*}; h=$(git rev-parse HEAD:$t | cut -c1-8); [ "$h" = "${p#*:}" ] || { echo "STOP: $t $h"; bad=1; }; done; [ $bad = 0 ] || exit 1
echo "4b. trees: sim 4426ef63 tests b22709b0 host 68a26e1a tools b953fe4a .github d9cded27 content d18d2a50; docs/manual $(git rev-parse HEAD:docs/manual | cut -c1-8) (the commit's 6a96810e)"
last=$(git log -1 --format=%B | grep -v '^$' | tail -1); n=$(git log --format=%B $HEADNOW..HEAD | grep -c '^\[soak\]$')
[ "$last" = "[soak]" ] && [ "$n" = 1 ] && echo "4c. [soak] alone on the last line of the last commit, in no other" || { echo "STOP: soak mark ($last, $n)"; exit 1; }
if [ "${PUSH:-0}" = 1 ]; then git push origin HEAD:refs/heads/$BR && echo "5. PUSHED $(git rev-parse HEAD)"; else echo "5. (dry: not pushed)"; fi
