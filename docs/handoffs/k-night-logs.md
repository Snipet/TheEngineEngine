# The night that could not read its own past (the steward)

Written 31 Dec 2026 by K.

## What happened

- The night of 31 Dec, run 52954725345, was created at 11:16:00 UTC on main's b8aa4a4a, as every schedule is. Its platforms job 163952719668 failed at 11:16:45; the matrix job and linux-x64-asan were skipped. No long run was chosen or run.
- The step's last line, from its own log: "the response contains terminal escape sequences; pass --allow-escape-sequences to output it anyway", then exit 1.
- That is the runner's gh refusing to print a response that holds terminal escape codes. The one raw read in the step is `log=$(gh api "repos/$REPO/actions/jobs/$pid/logs")`, in the reading of the last ten nights, inside the `schedule)` case alone. A pushed run never comes there.
- Every platforms log holds only the runner's colour codes ("ESC[36;1m" and the like). I read the last eleven nights' platforms logs: 80 to 252 escape codes each, every one a colour (SGR) code, nothing else.

## The image did not change

- Run 52954725345 (31 Dec, the failing night) ran on ubuntu-24.04 image 20261129.29.1, provisioner 20261111.635.
- So did run 52887013483's soak (job 163729602450, the last long run), its linux-x64 and asan jobs, the soak of 30 Dec on 2ad8e81af (163249880094), and the night of 30 Dec (52735390754).
- The night of 30 Dec read the same kind of logs, of nights that had soak jobs (29 Dec and before), on the same image, and passed.
- So B's soak will NOT be the first of ours on 20261129.29.1, and the change that broke the read is not the image's version. I do not know what changed: the gh the job runs, or how it answers this endpoint. It is said as unknown. I have not read the image's release notes, as the image is the same one.
- My own gh, 2.89.0, has no `--allow-escape-sequences` and prints these logs; so the flag could not be tried here.

## The mend: k-night-logs

`docs/handoffs/patches/k-night-logs.patch`: the log is read by `curl -fsSL --retry 3` with the job's own token, at `GITHUB_API_URL` (else api.github.com). The API's redirect to the log is followed, and the text is grepped as before. A read that fails still fails the step (`-f`, bash -e): a night is never chosen on a list that could not be read.

It rides B, after the two parts, and reaches the schedule only when main has it: no night runs until then. It applies on the 37 + `k-soak-two-parts-v4` (915b61dd), and `x-known-ceiling` and `k-soak-three-parts` still apply over it.

### Its test: scripts/test-night-reading.sh

The step's own text cut from the YAML, run under `bash --noprofile --norc -eo pipefail`, over a stand-in gh and a stand-in curl. The stand-in gh gives the API's JSON for one night that soaked 6c784f52, and refuses a job's log as the runner's gh does. The stand-in curl gives the fixture `tests/ci/night-reading/platforms.log`: 29 Dec's real platforms log, 152 escape codes in it.

| Case | Exit | What it printed |
|---|---:|---|
| 1. the log by curl | 0 | "the nightly long run skipped: the tip 6c784f52 has the trees of 6c784f52, which has its long run already" |
| 2. curl fails | 22 | "curl: (22) The requested URL returned error: 404" |
| 3. the old line, the log asked of gh | 1 | "the response contains terminal escape sequences; pass --allow-escape-sequences to output it anyway", as on 31 Dec |

## Every other gh call, as B will have it

A `--jq` that prints ids, times, shas and names from our own workflow cannot hold escape codes unless the data does. A raw response, a log or a file, can.

| Where | The call | What it prints | Can it hold escape codes? |
|---|---|---|---|
| build.yml, the night | `gh api .../commits/$branch --jq .sha` | a sha | no |
| build.yml, the night | `gh api .../actions/runs?branch=...&per_page=30 --jq '... "\(.id) \(.created_at)"'` | ids and times | no |
| build.yml, the night | `gh api .../actions/runs/$r/jobs --jq "$joined"` | a sha and two words | no |
| build.yml, the night | `gh api .../actions/runs?event=schedule&per_page=10 --jq '... id, created_at'` | ids and times | no |
| build.yml, the night | `gh api .../actions/runs/$r/jobs --jq '... id, name, status, conclusion'` | ids, job names, words | only if a job's name held one; ours are the workflow's own names |
| build.yml, the night | `gh api .../actions/runs/$r/jobs --jq "$joined"` (again, for the night) | a sha and two words | no |
| build.yml, the night | `gh api .../actions/jobs/$pid/logs` | **a raw log** | **yes: this is the one; k-night-logs reads it by curl** |
| build.yml, the night | `gh api .../commits/$named --jq .sha` | a sha | no |
| build.yml, the night | `gh api .../commits/$1 --jq .commit.tree.sha`, `gh api .../git/trees/$root --jq '... path, sha'` | shas and the ten tree names | no |
| k-skip-guard, k-soak-two-parts, k-soak-three-parts | none | | they call no gh |
| scripts/fetch-llvm.sh:76 (bootstrap and the Mac's and Windows' LLVM step) | `gh api -H "Accept: application/octet-stream" .../releases/assets/$id > file` | **a raw binary** | **yes, and binary bytes can look like escape codes.** It is the fallback only, after curl by URL fails; on CI the URL has served it. If it is ever reached on a runner whose gh refuses, it would fail there. A card: the same curl. |
| scripts/ci-status.sh:82 (my own tool, run from a session, never on CI) | `gh api .../actions/jobs/$job/logs` | **a raw log** | **yes**, on a gh that refuses. Not CI's. A card. |

So, with k-night-logs, the night has no raw gh read left. The two others are outside the night: one is a fallback on CI, the other a session's tool.

## v2, and the gathering job (31 Dec, about 11:45 UTC)

| File | sha256 | patch-id | State |
|---|---|---|---|
| k-night-logs-v2.patch | `9eeece2fa4024cfc427d8496baabcbb69c202f4536f9a309a9857cfe1a596f1e` | `e6c05eddab3eec21d9ec2824aa04a0186086e43d` | replaces v1 (98c942a3); after the split's v5 |
| k-soak-gather.patch | `b33d9c26e56690df1d76c768d082c97838d83e2dd7d444f81495d774ffff7435` | `617fbc2ff98a49ae2c0bea2276e136f19493eafb` | after k-night-logs v2 |
| k-soak-three-parts-v2.patch | `dea6ac2398771496e0d9d2b0351c1684a925b9d9f1f5cb30cf95f8dd15233b09` | `443896065157329a30db2535f635693586497417` | HELD: with x-known-ceiling, on the owner's word; replaces v1 (fd0d9a83) |

The order, checked on a fresh tree from the guard: v5 (47bfaae3), k-night-logs v2 (50f7e7fa), k-soak-gather (30bb5e97); then, held, x-known-ceiling (1b7238d3) and the three parts' v2 (6310171c). The three parts' v1 does not apply after the gather.

**k-night-logs v2** (VER3's low): `scripts/test-night-reading.sh` judges its cases, each by its exit and a line it must print, and exits 1 when one reads wrongly. `scripts/lint.sh` runs it, so the fast tier's Linux job runs it on every push: lint is where the tree's other script checks run, it needs no build, and it takes under a second. On CI a missing jq is a fault, not a skip. Shown red once: with the old gh line put back in build.yml, cases 1 and 2 read WRONG and lint fails.

**k-soak-gather:** a job named exactly `linux-x64-soak`. It needs the parts, runs when a soak in parts was asked and the run was not cancelled, and ends green only when every part ended green. An older copy of build.yml, main's, reads a parted run by that name. The new copy reads the parts alone and never that job. Main's own copy and the new one, cut from the YAML, over stand-in job lists:

| The run | main's copy (b8aa4a4a) | the new copy |
|---|---|---|
| parts done, the gathering job green | had: skips | had: skips |
| parts done, the gathering job red | had: skips | had: skips |
| parts running, the gathering job listed waiting | open: skips | open: skips |
| parts done, the gathering job still queued | open: skips | had: skips |
| a part cancelled, the gathering job red | **had**: skips | not had: the night runs |
| parts running, the gathering job NOT listed | **no long run found: soaks the tip in one job** | open: skips |
| parts done, no gathering job (B without this file) | no long run found: soaks | had: skips |

**What the gathering job surely covers, and what it does not yet:** it surely covers a night that starts after the parts have ended: then the job is listed, ended, and main's copy reads it. Whether it covers a night that starts while the parts still run is UNPROVED: it depends on whether GitHub lists a job whose needs are not yet met, and GitHub's pages do not say (VER3). It is to be read on A's push run, whose build jobs need platforms: its jobs list is recorded every 5 s while any job waits (K's watcher), and what it shows goes here. One sight already: today's failed night (52954725345), read after its end, lists the two jobs that never started as `skipped`, one under its unexpanded name; so a job whose needs failed is listed once the run is over. What is listed while a job waits, that sight does not say.

Two rows remain in main's copy. A cancelled part reads as had, since main's copy excludes only a cancelled job of that exact name; nobody cancels a soak, so it is said and left. While the parts run, main's copy skips only if GitHub already lists the gathering job, whose needs are not yet met. I do not know whether it does; B's own run will show it, and I read its jobs list while the parts run.

The gathering step's own text over a stand-in gh: both parts green, 0; one red, cancelled or timed out, 1; one missing, 1.

## v3 of the night's fix, v2 of the gathering job (31 Dec, about 11:55 UTC; VER3's NO GO on the gathering job's v1)

| File | sha256 | patch-id | Replaces |
|---|---|---|---|
| k-night-logs-v3.patch | `1a0c26581f6286b8315a9e068fe71c69f0719f2c4ad9f8c710ba109d3aa721d8` | `f43fbad7e0fcf24f4ffd113bef996d5e754f6463` | v2 (9eeece2f) |
| k-soak-gather-v2.patch | `92b939538186dff06f6bd1e0faa9aac8387e4a83ca9699c0648c1b3d666b4629` | `730c3c80fe42ef494afa48208a3e88f6f7ca59bf` | v1 (b33d9c26), which must not land |
| k-soak-three-parts-v3.patch (HELD) | `e0579e908dfc12ecbd5ede42bb134b9a5f1d4e556941bda619eac3b85fdb1ad7` | `62be96c254c0a907cfceaebca278d3daa9bc84a3` | v2 (dea6ac23) |

The order, on a fresh tree from the guard: the split's v5 (47bfaae3), k-night-logs v3 (10614e3b), k-soak-gather v2 (c7f533e3); then, held, x-known-ceiling (d9f16567) and the three parts' v3 (fdf9e383). Lint is ok on the last.

- **The fault in the gathering job's v1 (VER3's HIGH):** a skipped job is listed under its name. Skipped on every push without a long run, v1's job read "linux-x64-soak completed skipped", and both copies took that as had: no night would ever have soaked. Main's own copy over such a list: "skipped: the tip has the trees".
- **v2:** its name is `linux-x64-soak` only when a long run in parts was asked and the parts' matrix was not cancelled; else `soak-gather`. GitHub's table of contexts allows `needs` in `jobs.<job_id>.name` (github, needs, strategy, matrix, vars, inputs). Main's own copy on an ordinary push with `soak-gather` skipped: the night runs. The new copy also leaves out a skipped job of that name.
- **Two cases more** in the night's test: an ordinary push, the gathering job skipped even under the name `linux-x64-soak`: the night runs; both parts ended, the gathering job still open: had, by the parts. The second is VER3's low: with "the parts alone" taken out of the reading, it reads WRONG.
- **k-night-logs v3:** the test removes its scratch folder on exit (VER3's low on v2).
- **The row "parts running, the gathering job not listed" is now EXPECTED, not unknown:** in seven past runs VER3 read, a job with `needs` has its created time at the end of its need, never at the run's start. So while the parts run, main's copy is expected not to see the gathering job, and a night that fires then would soak the tip again in one job. The gathering job covers a night after the parts have ended, not one beside them. A's run is read to confirm it.

## k-soak-gather: NOT LANDED (the lead's ruling, 31 Dec 11:51 and 11:55)

Neither v1 (b33d9c26) nor v2 (92b93953) lands, in B or after it. Both files and these sections stay as written, for the record.

- **Why (the lead):** the gathering job could only cover the hours after a parted run has ended and before main moves: a window that closes for good the day main moves, and that the gh refusal shuts today in any case.
- **Against that:** v2's cure, a job name computed from `needs`, has never run on a real runner of ours. It sits in the path of every push, and a workflow GitHub will not take means no run at all, on the very push whose soak is to move main.
- **Its worst, uncovered:** one wasted soak: a night that soaks B's tip in one job on main's copy.

B's tail is: X's judge v4, the lock, the guard v2, the two parts v5 (with C's entry), and k-night-logs (v2, or v3 if VER3 has read its difference before B's tree is named). The held three parts are refiled over v5 and the night-logs that land, without the gather.

**Kept for after the round, one small file:** the new copy's reading leaves out a job listed as `skipped`, as well as a `cancelled` one, with the case "an ordinary push whose soak job is skipped: the night runs" (lifted from k-soak-gather v2). Today neither copy can meet a skipped job named `linux-x64-soak` without the gathering job: a soak job exists only in the build matrix, and when the matrix is skipped GitHub lists it under its unexpanded name ("${{ matrix.platform }}…", as on the nights of 30 and 31 Dec). So the line is a guard for the future, and it can wait.

## 31 Dec, A's run 52969687987: a window test that falls keeps nothing (filed: `k-window-crash-output`)

- `shell.window.fullscreen` fell on Linux by a segmentation fault (13.45 s). ctest's kept log holds only xvfb-run.sh's line ("Segmentation fault (core dumped)") and "xvfb-run: exit status 139". None of the application's output survived, and the run keeps no core.
- The history: 60 runs read (the branch's last 30, 23 to 31 Dec, and main's last 30, 14 to 31 Dec), 324 jobs. 234 logs were read; 90 jobs have none (80 cancelled, 10 skipped). The scan grepped for "Segmentation fault", "exit status 139", "exit status 134", Aborted, SIGSEGV, SIGABRT, ctest's "***Exception" and Windows' 0xc0000005 and 0xc0000409. Of the 64 Linux jobs with a log, 42 ran `shell.window.fullscreen`. The one hit in all 234 logs is this run's. This is the first death by a signal in that window, on any platform.
- The file: `patches/k-window-crash-output.patch` (sha256 a113a2c91f89238d49d208faa9139dcbfd73ca4fd9329792064029bad571327b, patch-id 8628359702e21e3daecf160e4820d2b1dcaaf4c6). It applies on ebad0742 and on a806ea1a. It is for VER3, and lands only on the lead's word.
  - xvfb-run.sh runs the command under `stdbuf -oL -eL`, names the signal, and with TEE_CORE_DIR and gdb prints each thread's stack, all before the exit status line.
  - build.yml's two window steps point `kernel.core_pattern` at `$RUNNER_TEMP/cores`.
  - bootstrap-cloud.sh installs gdb.
- v2, by the lead's 14:12:58 word that the directory be uploaded: `patches/k-window-crash-output-v2.patch` (sha256 ed6e3543e9888236856e630b56e7c41df83945cc22e3e3c5603b547d365d4d7a, patch-id 7bc3fc92d4ce7e1eae67a435cd3a36ac89ecc4d6, over ebad0742). It adds one step to v1: "Keep a window test's core (Linux)" keeps `$RUNNER_TEMP/cores/` as the artifact `cores-<platform>-<tier>[-<part>]` for 3 days. A job with no core uploads nothing. It is for after the round, not for B. v1 is superseded.
- v3, on VER3's NO GO of v2 (five mends; the upload out by the lead's rule): `patches/k-window-crash-output-v3.patch` (sha256 e8f345ce9ebdb57377b5e96b94ddc427c7585c5c2c54d409f7c15b9a69a1d2d8, patch-id 8157d530b1bb8d37115544d6da94e2804872285a, over ebad0742; applies on 132fb456). It replaces v1 and v2.
  - The falling thread's stack first (`bt 60`).
  - gdb is a try of its own in the bootstrap, said when it fails.
  - No core is uploaded.
  - The program is read from the core (AT_EXECFN), not the script.
  - `ulimit -c` is lifted only with TEE_CORE_DIR.
  - `scripts/test-xvfb-run.sh` is lint #15. It fails on the old wrapper (3 cases), without `bt 60`, and with the command taken as the program.
- v4, on the lead's 15:04:51 ruling (VER3's note on the core pattern): `patches/k-window-crash-output-v4.patch` (sha256 045c0a1ad094a2288ab1c6789efc08a5da943d58f7916893ceb20331b108e5fb, patch-id 7ae05fa4a460fd401017368b740d8b2d3638d30b; over ebad0742; on 132fb456 tree 70868cfd). It is v3, and each window step sets `kernel.core_pattern` back to what it found once its tests end. It replaces v1 to v3.
- VER3, 15:42 UTC: v4 (045c0a1a) GO WITH 1 LOW, both points for after the round:
  - `scripts/test-xvfb-run.sh` never checks on CI, since lint runs before the bootstrap installs Xvfb. It holds only on a session's machine.
  - Its "no core left" case reads WRONG when the caller's environment already sets TEE_CORE_DIR. The mend is `env -u`.
  - VER3: 8 of 8, lint 0, four breaks each red in the right case, and a 13-thread program's faulting function on line 16 of 404.
  - VER3's note: A's run's log says "(core dumped)", so the runner's core limit is not 0 today. Setting the pattern back is needed, not a nicety.

## 31 Dec, evening: the three parts refiled (v4), held for the owner's word
- `patches/k-soak-three-parts-v4.patch`: sha256 904e62f574eb0d074085a592640dbf087fd092093d64310eca7c32b85f8bc357, patch-id 7b417314f4b9a615cc3c5de0c9f7818ba833e9d8. It sits over the branch as it stands after the second mend (0429792f), on k-night-logs v3, without the gather. It replaces v1 to v3, which are not to be laid.
- Lists: 281 entries in 94, 93 and 94, by weights.tsv, with IE-C's four (three at the median weight). night-parts check: "281 entries are each in one part (94 + 93 + 94)".
- Night reading: eight cases. The two new guards each fail on a copy that lacks them (7: the skipped filter; 8: "partial" for two parts).
- Reckoning (weights, four lanes, plus 9 min of other steps): gate 0.75, middling 165 to 167 min, slowest 184 to 186; gate 0.70, middling 193 to 199, slowest 215 to 222. All under 233. Not in yet: the filed rows' 40 copies, the three median weights, D's clutch night entries.
- lint 0. Reader: VER3.
- v5, on VER3's GO WITH 1 LOW, 1 CONDITION (19:33): `patches/k-soak-three-parts-v5.patch`, sha256 91314b2dc344dd5112e434eb96091ae5fcfcb193a6751e081e25a4e8dda2497a, patch-id a14aee49b212190258d46a96e704f96ef595a16b. It replaces v4.
  - Case 9 is added: the night builds all three parts. It fails on a matrix with part 3 taken out.
  - The words are mended: build.yml's skipped-job comment, and night-parts.py's first lines.
  - THE CONDITION, said in its message: it lands only with x-known-ceiling and b-full-rate-cards v2, whose four entries its lists name. On the branch alone every part stops at the check. Lay it when no two-part soak is running.
  - Not in its weights yet: C's c-economy-threads v3, two cases in host.sim.nightly (some 170 to 190 s on VER3's machine).
- v6, on X's count (19:47: x-known-ceiling v4 brings two new nightly entries, not three; X-097's row plays 39 more copies at 10.3 s each): `patches/k-soak-three-parts-v6.patch` (sha256 e030dc06047d82e16ec8bba81b0592d4b260e3136c937442066cf10b74939e52). The lists are dealt again over 280 entries (94 + 93 + 93). The commit message's two sentences are mended, as VER3 asked. The code is v5's. It replaces v5.
- v7, on X's correction (19:50: v4 brings THREE new nightly entries, the list mode's among them): `patches/k-soak-three-parts-v7.patch` (sha256 1e489d1a1c10897322927c77a5fc4eb48ec6af27522783eded6dbaf81dc06b6c, patch-id a14aee49b212190258d46a96e704f96ef595a16b, the same as v5's). Its lists are v5's again, over 281 (94 + 93 + 94), compared file by file. Only its message differs from v5's, with VER3's two sentences mended. v6's lists over 280 were wrong: v6 is withdrawn and never laid.
- v8, on X's v5 (filed 22:00) and B's b-full-rate-shards: `patches/k-soak-three-parts-v8.patch` (sha256 8e58f94dfee5616adfea88fe72dc1987114919fdee0707d56f6cb05230fb02f7). Two commits: shell.app.cases.nightly in two shards (patch-id b8362d0b334480aec43f6bc29a87054957de3d36), then the three parts (patch-id a51f5234efb7ac958f5489b2fed9d78666fc4c37). v7 is stale: its lists name shell.app.cases.nightly and shell.app.fullrate.nightly whole, and miss X's six. The lists are dealt over 289 entries, the trial tree's own `ctest --preset nightly -N`: main 0429792f with b-full-rate-cards v2, b-full-rate-shards and x-known-ceiling v5, then v8. That tree is f937559a, laid twice from the mail files. Parts 97 + 96 + 96, 34,087 / 34,087 / 34,086 s; the check passes, and test-night-reading's nine cases pass. The reckoning is in the commit message: gate 0.75 middling 170 to 173 min, slowest 190 to 193; 0.70 is carried from v7's step, not reckoned again. Held for the owner's yes, as v7 was.
- The two-part lists for the next push, in case the owner has not said yes to three parts: `patches/k-night-lists-two.patch` (sha256 6be9d2aa060317bb188fe749466fb4e2f65c110b8bf8b28d327e8a6cc0b2bdba). Two commits: v8's first, the cases nightly entry in two shards (the same patch-id, b8362d0b334480aec43f6bc29a87054957de3d36); then part-1.txt and part-2.txt dealt again over the same 289 by the same weights (patch-id 8e3278db3cc286bd931afba6aa69254dc75b9466). build.yml, scripts/ and the skips' guard are unchanged. The tree is main 0429792f with b-full-rate-cards v2, b-full-rate-shards, x-known-ceiling v5, then this file: faeb2931, laid twice from the mail files. Parts 144 + 145, 51,130 s each; the check passes, and test-night-reading's three cases pass. At the gate's 0.80: 222.0 min middling, 248.7 on the slowest class.
- The push after the round (staged by K for the lead's word): the ten of IE-C's page `iec-next-push.md` over the branch's head, tree outside `docs/` the same as `090d0336`'s. Its soak is asked for by the commit that adds this line. It is for two things: X's new night rows (x-known-ceiling v5) judged for the first time on CI's runner, and the night's 289 entries run in two parts by k-night-lists-two's lists (144 and 145, 222 min a part by weight on the middling class).
- For the next sim window, behind its 30 files (tree 5f447ae6): `patches/k-host-night-split.patch` (sha256 1f050e67a69dfe48d928f87a370c14bedc3a02072584f41b5a87cd4e9bfb239d, patch-id f3d7eecbc678db3152a13520dcb3aef42199d900). host.sim.nightly is split by C's two new cases into host.sim.nightly (25 cases, TIMEOUT 3600) and host.sim.nightly.workers (2, TIMEOUT 1800); 25 + 2 = 27 by the binary's own listing. Here, side by side: 1197.09 s and 221.30 s. The five night entries that run many cases under one tag filter pass -d yes, so the kept log times each case. Tests only; the window's night becomes 322 entries. Its lists follow when the window's last two files are in.
- `patches/k-host-night-split-v2.patch` (sha256 2364ca0b0d8cd5cfdaf201748d90bddf4c41068fbbcdaafbee3626f231c133f2, patch-id 28e6c95e00e96e6f5dcd982444877bbff97ad7ba) takes v1's place (v1 is not to be laid). It is v1 with -d yes on host.sim.bakes and host.sim.cases as well, as the lead asked at 02:55: host.sim.bakes took 265.67 and 265.70 s on two Windows runs and its log could not name the case. It lays plain behind the window over main's head 0e841ee6: the window's tree 184364ca (IE-C's), then this, tree 39d9d891. The night's names are unchanged: 322.
- The sim window's two lists, both complete, over main 0e841ee6 with the window's 33 files (tree 6819a64b; its night 322 by its own ctest --preset nightly -N):
  - (A) `patches/k-night-lists-window.patch` (sha256 ab2e573752362368ff666534ce64334e3dc559e1e8a23fe9f284ff3972181f6f): k-host-night-split-v2, then the two parts' lists over the 322, 161 + 161, 55,476 s a part, with weights.tsv and docs/testing.md's gauge said again (patch-id 15cb315e). 240.2 min middling, 231.4 on 1 Jan's part-2 class, 269.0 on the slowest seen.
  - (B) `patches/k-soak-three-parts-v9.patch` (sha256 6ff09e48901f91c68d3a912a21c19210cde11ae02726ed5fd02194dc5000e9fe): k-host-night-split-v2, then v8's three-part machinery with lists over the same 322, 108 + 107 + 107, 36,984 s a part (patch-id 45a8de4d). 163.1 min middling, 182.7 slowest. On the owner's yes only.
  - Exactly one is laid, never both; their first commit is the same. v8 and k-host-night-split-v1 are not to be laid. The two-thirds list is empty on both.
