#!/usr/bin/env bash
# scripts/test-night-reading.sh: the platforms step's reading of the nights (build.yml, its `schedule)` case), run here
# as the runner runs it, over stand-in gh and curl (k-night-logs, 31 Dec).
#
# The fixture tests/ci/night-reading/platforms.log is a night's real platforms log (52509554676, 29 Dec), with the
# runner's colour codes in it: the night of 31 Dec failed on reading such a log through `gh api` (the runner's gh
# refuses to print a response that holds terminal escape codes). The stand-in gh answers the API's JSON for one night
# that soaked 6c784f52 and refuses a job's log as that gh does; the stand-in curl gives the fixture, or fails.
#
#   scripts/test-night-reading.sh [build.yml]      (from the tree's top; the file read is .github/workflows/build.yml)
#
# Three cases, each its exit, a line it must print, and ok or WRONG; the script exits 1 when any reads wrongly.
# scripts/lint.sh runs it, so the fast tier's Linux job runs it every push (k-night-logs v2, VER3's low).
#   1. the log read by curl: the night reads 6c784f52 as had, the tip has its trees, and it skips: exit 0;
#   2. curl fails: the step fails (a night is never chosen on a list that could not be read);
#   3. the log asked of gh instead (the step before k-night-logs): the step fails as on 31 Dec.
set -u
root=$(cd "$(dirname "$0")/.." && pwd)
wf=${1:-$root/.github/workflows/build.yml}
fix=$root/tests/ci/night-reading
work=$(mktemp -d "${TMPDIR:-/tmp}/night-reading.XXXXXX")
trap 'rm -rf -- "$work"' EXIT
python3 - "$wf" "$work/step.sh" <<'PY'
# the platforms step's run: text, cut from the YAML by its indentation (no YAML library needed)
import re, sys
lines = open(sys.argv[1]).read().split("\n")
i = next(k for k, l in enumerate(lines) if re.match(r"^\s*- id: platforms\s*$", l))
j = next(k for k in range(i, len(lines)) if re.match(r"^\s*run: \|\s*$", lines[k]))
ind = len(lines[j]) - len(lines[j].lstrip())
body = []
for l in lines[j + 1:]:
    if l.strip() and len(l) - len(l.lstrip()) <= ind:
        break
    body.append(l)
pad = min(len(l) - len(l.lstrip()) for l in body if l.strip())
open(sys.argv[2], "w").write("\n".join(l[pad:] for l in body) + "\n")
PY
mkdir -p "$work/bin"
full=6c784f52aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
cat > "$work/bin/gh" <<GH
#!/usr/bin/env bash
# the stand-in gh: api <path> [--jq <filter>]
path=\$2; jq_f=.; [ "\${3:-}" = --jq ] && jq_f=\$4
case "\$path" in
  */actions/jobs/*/logs)
    echo "the response contains terminal escape sequences; pass --allow-escape-sequences to output it anyway" >&2; exit 1 ;;
  */commits/claude/awesome-gates-ntdb58|*/commits/6c784f52|*/commits/$full) out='{"sha":"$full","commit":{"tree":{"sha":"root1"}}}' ;;
  *"/actions/runs?branch="*) out='{"workflow_runs":[{"id":1001,"created_at":"2026-12-31T10:00:00Z"}]}' ;;
  */actions/runs/1001/jobs) out='{"jobs":[{"id":11,"name":"linux-x64","status":"completed","conclusion":"success","head_sha":"$full"}]}' ;;
  *"/actions/runs?event=schedule"*) out='{"workflow_runs":[{"id":2002,"created_at":"2026-12-29T11:20:11Z"}]}' ;;
  */actions/runs/2002/jobs) out='{"jobs":[{"id":21,"name":"platforms","status":"completed","conclusion":"success","head_sha":"main"},{"id":22,"name":"linux-x64-soak","status":"completed","conclusion":"failure","head_sha":"main"}]}' ;;
  */git/trees/root1) out='{"tree":[{"type":"tree","path":"sim","sha":"s1"},{"type":"tree","path":"content","sha":"s2"},{"type":"tree","path":"host","sha":"s3"},{"type":"tree","path":"tools","sha":"s4"},{"type":"tree","path":"app","sha":"s5"},{"type":"tree","path":"shell","sha":"s6"},{"type":"tree","path":"scripts","sha":"s7"},{"type":"tree","path":"assistant","sha":"s8"},{"type":"tree","path":"tests","sha":"s9"},{"type":"tree","path":"ui","sha":"s10"}]}' ;;
  *) echo "stand-in gh: no answer for \$path" >&2; exit 1 ;;
esac
jq -r "\$jq_f" <<< "\$out"
GH
cat > "$work/bin/curl" <<CURL
#!/usr/bin/env bash
[ -z "\${FAIL_CURL:-}" ] || { echo "curl: (22) The requested URL returned error: 404" >&2; exit 22; }
cat "$fix/platforms.log"
CURL
chmod +x "$work/bin/gh" "$work/bin/curl"
fails=0
run() {
  local name=$1 want_rc=$2 want=$3 script=$4; shift 4
  : > "$work/out"; : > "$work/summary"
  ( cd "$root" && env -i PATH="$work/bin:/usr/bin:/bin:/usr/local/bin" HOME="$HOME" "$@" \
      ONLY= TIER=fast EVENT=schedule MESSAGES='[]' MESSAGE= REF=refs/heads/main REPO=Snipet/TheEngineEngine \
      GH_TOKEN=x GITHUB_RUN_ID=9999 GITHUB_OUTPUT="$work/out" GITHUB_STEP_SUMMARY="$work/summary" \
      ALL='[{"platform":"linux-x64","os":"ubuntu-24.04","jobs":4,"tests":4}]' \
      bash --noprofile --norc -eo pipefail "$script" ) > "$work/log" 2>&1
  local rc=$? verdict=ok
  if [ "$want_rc" = 0 ]; then [ "$rc" -eq 0 ] || verdict=WRONG; else [ "$rc" -ne 0 ] || verdict=WRONG; fi
  grep -qF -- "$want" "$work/log" "$work/out" 2>/dev/null || verdict=WRONG
  [ "$verdict" = ok ] || fails=$((fails + 1))
  echo "test-night-reading: $verdict: $name: exit $rc (wanted ${want_rc/1/non-zero}), wanted \"$want\""
}
run "1. the log by curl" 0 "the tip 6c784f52 has the trees of 6c784f52" "$work/step.sh"
run "2. curl fails" 1 "curl: (22)" "$work/step.sh" FAIL_CURL=1
sed -E 's|log=\$\(curl -fsSL[^\\]*\\|log=$(gh api "repos/$REPO/actions/jobs/$pid/logs") #|; /^ *"\$\{GITHUB_API_URL/d' "$work/step.sh" > "$work/old.sh"
run "3. the log asked of gh (the line before k-night-logs)" 1 "terminal escape sequences" "$work/old.sh"
[ "$fails" -eq 0 ] || { echo "test-night-reading: $fails case(s) read wrongly" >&2; exit 1; }
