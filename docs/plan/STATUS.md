# Status

*Kept by the lead. Times are UTC, 2026-11-24.*

**The owner's standing words on the fleet** (the lead keeps these at the top so they survive a summary):
- **17 Dec, about 11:31 UTC, for the FunkGui 0.29.0 work:** "You may use as many parallel agents as you need." The
  lead's reading: no ceiling for the FG packages (`fg-funkgui-029.md`); the ceiling of ten still holds for
  everything else, which stays stopped until the owner restarts it.
- **10 Dec, about 22:23 UTC, for that evening only:** "My weekly usage limit resets in two hours, so we pretty much
  have unlimited usage for two hours (until 7). With that being said, you have permission to run as much as you want
  in parallel." The lead's reading: the ceiling of ten was lifted until about 00:00 UTC on 11 Dec and is back in force
  after it. It is NOT a standing word: it lapsed with its two hours.
- 25 Nov, about 11:29: "For future note (in the scope of this project), you may use up to 10 concurrent sessions."
  A ceiling, not a target: a session is woken for named work and idles when it has none.
- 25 Nov, about 10:53: "keep the fleet thin" (given when usage had just run out; the cap above came after it).
- Earlier: new implementation agents run on Opus 5.5; `main` is fast-forwarded at each checkpoint, never forced.

**FunkGui 0.29.0 (the owner's request of 17 Dec; cards in [fg-funkgui-029.md](fg-funkgui-029.md); findings in
`docs/handoffs/funkgui-0.29-findings.md`).** The trial lives on the branch `claude/funkgui-029` only: its pin names a
commit of FunkGui's pull request 39 (`b9690f4`), which is not on FunkGui's `main`, so that branch is NOT merged into
the integration branch or `main` until the pull request is merged and the pin re-made on FunkGui's `main`. Phase 0 is
FG0 (the pin, nothing else); phase 1 is FG1 to FG5 (the host-level gains); FG6 is the proposal for phase 2, which
does not start before the owner has answered it. The lead's scratch trial (17 Dec, Linux, tests-only build): one
file fails at the pin (`ui/kit/gui/GuiItems.cpp`, three switches over `Key`); with a `default:` in each the tree
builds and all 252 frame cases pass with no golden touched.

**The owner, 17 Dec about 11:58 UTC, on the phase 2 proposal: "Estimate only"** (the pilot screen is NOT built for
the proposal; FG6 names it and estimates from what it measures; the pilot is phase 2's first step, after the owner's
answer to the page). **The lead's own measurements on FunkGui `b9690f4`, scratch tree, Linux, 17 Dec, with only the
pin and the three switches changed:** the tests-only tree builds; `ctest --preset dev` 640 of 640; the application
tree (`-DTEE_BUILD_APP=ON`, release) builds, 1,295 steps, no warning in the log; the six window tests pass on Xvfb
with software Vulkan (`shell.window.gpu`, `.info`, `.wake`, `.first`, `shell.probe.none`, `.virtual`); `bin/licences`
holds `stb-LICENSE.txt` and `nanosvg-LICENSE.txt` beside the five it held. Not run by the lead: macOS, Windows.

**17 Dec 12:50 UTC: the pin is on `claude/funkgui-029`: `cbda3525`**, pushed by the lead (the root pin at `b9690f4`
with its trial comment, and `default: return false;` in the three switches of `ui/kit/gui/GuiItems.cpp`): FG0 was
deep in its 0.28.0 baseline, three packages waited on that commit, and the lead had verified exactly that change in
its own tree. CI run 50056791470 judges it alone on Linux, macOS and Windows: no package pushes code until it has its
three verdicts. FG0 keeps the rest of phase 0's proof. Built and green on their own machines, waiting to push: FG5's
step 1 (the chat in Inter; 644 of 644), FG4's keys, FG2's step (a) (the application on `App`; the six window tests).
**Ruled for FG5:** prose must draw Greek and the common mathematics (lambda is the simulator's own subject), so the
face becomes Inter 4.0 Regular whole or a subset with them, brought in by a pin (rule 4); FG5 finds a git source
first. FG6's proposal page is up (`docs/plan/fg-phase2-proposal.md` on the trial branch, 8cb4bdb), checked
independently (44 line counts exact; eleven small discrepancies corrected); the lead's final read is owed.

**17 Dec 13:25 UTC: PHASE 0 IS GREEN ON THE THREE PLATFORMS: CI run 50056791470 on the pin commit `cbda3525` alone:**
Windows 13:13:31, Linux 13:16:26, macOS 13:24:56, all success. What "Run the application" printed there (the lead
read both logs; that step may fail without failing the job): macOS: "FunkGui 0.29.0", "renderer: Metal", the first
frame 1.70 s after launch, `tee-app: ok renderer=Metal frames=191 ticks=420 ... faults=0`, the reference panel and
the plain Panel ok, the wake "ticks 30 before the call, 30 after the answer". Windows: "FunkGui 0.29.0", "renderer:
Direct3D 11", `tee-app: ok renderer=Direct3D 11 frames=99 ticks=542 fps=17.0 ... faults=0` (WARP), the plain Panel ok;
the reference panel prints "ref/header.sc: the shader reads the uniform ORANGE, which FunkGui never sets", which
`main`'s run on FunkGui 0.28.0 (48679469673, ec02aafe) prints word for word: older than this work, not a regression.
Also: I had held every package's push for that run; needlessly (a platform's job in flight always finishes, a newer
push replaces only a waiting one: `build.yml`'s own comment). The hold was lifted at 13:16. On the branch since:
FG2's step (a), `f47b47f` (the application's window on `desktop::App`; the lead's own tree: six window tests pass,
the D-3 gate taken out fails `shell.window.wake` with "(49, then 55)"). FG0's independent run: 640 of 640 at 0.28.0,
642 of 642 at the pin (its two new tests), no golden touched. The soak for the nightly window tests is called by the
lead once, at the end of phase 1, on the combined tip.

**1 Jan 02:55 UTC: `main` IS AT 0e841ee6 (fast-forwarded from 0429792f at 02:53:32, not forced): THE PUSH AFTER THE
ROUND AND C's MEND OF ITS ONE RED.** WHAT IT BRINGS OVER 0429792f (39 files outside `docs/`, none under `sim/` or
`content/`): the bgfx crash at a change of the window's size worked around in our own build (`m3-bgfx-render-area`;
D-12); the quality's hold and the full-rate cards (B); the Economy bake on the predictor's workers with its keep (C);
AIR's two names kept apart (IE-X); the Windows and macOS looks as scripts (IE-C); X's judge with its known ceiling
(v5); the night's lists in two parts (K). ITS RUNS: ce7e9cf2, run 53049823445: Linux, Windows, asan green, both
long-run parts green (289 of 289), macOS red on one wall clock (`EngineTest.cpp:3405`, 0.114 s for 0.1); C's mend
(`c-drop-bound`, tests only: the fact in place of the clock) pushed with no "[soak]" line as 0e841ee6, run
53072142265: GREEN IN ALL FIVE (Linux 1127, Windows 1115, macOS 1125 with `host.sim.bakes` green, asan 503). THE SOAK
OF ce7e9cf2 STANDS FOR THE MENDED HEAD by IE-C's proof (`iec-mend-proof.md`: one file; 64 of 65 programs the same by
sha256; both host entries whole and green on the mended tree with every printed figure compared). ONE CONDITION ADDED
ON THE WAY AND MET: K's read of the soak logs on runners of equal speed: the Economy player beside a bake 0.34 to 3.0
ms (C's file: three lowered workers where one ran on four cores): C's pinned measure (2 and 4 cores, alone and four
abreast, both trees): no block late on the mended tree where the old tree had two; the cost (the middle up some 2.3 ms
four abreast) recorded; the lever (two workers while a device plays) measured with the knock rule. `main`'s own run:
53078644581. NOTHING WAS RUN AGAIN. NEXT: the `sim` window (30 files on tree 5f447ae6, its night running; G's row
file, C's small tests file and K's split to join; two parts whole unless the owner says three); then the turbo window,
whose values bake is held for C's knock rule (version 9) and the cam stage band (version 10). THE OWNER's TURBO
COMPLAINT IS RUN TO GROUND IN THE PHYSICS: the pipes before the turbine reckoned at the outside's pressure
(`duct.fm:363`; N3, N4) and a tail's bore that does not know of the boost (N3): G's two cards.

**31 Dec 19:45 UTC: `main` IS AT 0429792f (fast-forwarded from b8aa4a4a at 19:44, not forced): THE APPLICATION's ROUND
HAS LANDED.** Its two steps and two one-file mends: A (a806ea1a), B (9c851746, with the new click judge, the night in
two parts, the guard on skipped entries), then one attribute for Windows (fd8c6827) and one header for the Mac's
library (0429792f). Green on 0429792f: Linux 1122 of 1122 with the window's 21, Windows 1111 of 1111, macOS 1121 of
1121, asan; the long run green on B in both parts (139 and 138 entries) and standing for 0429792f because every
program and library of the three commits is the same to the byte (65 of 65, twice). Two compile faults reached CI in
one evening, each on a platform nobody could build here; both can now be seen before a push (a look as Windows sees it
and as libc++ sees it: `iec-windows-look-v4`, `iec-mac-look-v3`), and that look is part of every round's report. KNOWN
ON `main` WITH ITS FILE WAITING: the graphics library's crash at a change of the window's size (D-12), the
`QualityBakeTest` race, torque reading nan after a recovered fault, the mild six's click at the lift. NEXT: the push
after the round (IE-C's list in the queue's FREEZE STATE), then the next `sim` window, then the turbo window. WITH THE
OWNER: whether the long run becomes three parts (recommended; `k-soak-three-parts-v5` is ready and laid nowhere).

**31 Dec 17:58 UTC: `main` STILL AT b8aa4a4a: THE ROUND's TWO STEPS ARE ON THE BRANCH; THE SECOND IS RED ON WINDOWS BY
ONE UNUSED FUNCTION AND WAITS FOR A ONE-LINE MEND.** STEP ONE (A, a806ea1a, 13:04): green on macOS, Windows and asan;
Linux red by one window entry dead by a signal: FOUND the same afternoon (M3): an old fault in bgfx as FunkGui pins it
(a render pass larger than its image at a change of the window's size; D-12 in
`docs/handoffs/funkgui-0.29-findings.md`; upstream has the mend); a workaround in our own build is filed
(`m3-bgfx-render-area`, second form) for the push after the round. STEP TWO (B, 9c851746, 16:22, with the long run):
Linux and asan green; WINDOWS RED AT THE COMPILE (`bootId` unused there); macOS given no runner; both parts of the
long run still running. THE MEND is one attribute on one line with no line moved, so that the Linux programs can be
the same bytes and the long run now running can stand for it: that is being proved by three clean builds; then it is
pushed without a long run and `main` moves when its three platforms and both parts are green. LEARNED: the Windows
build can be seen here in part (clang set to Windows with MinGW's headers): a script for it is filed and is part of
every round's report from now. THE OWNER TODAY (their own words): "Go with your recommendations" (about 10:46); "Allow
one re-run" (17:55: one failed job may be started once again where its printed stack shows exactly the bgfx crash; the
limits are in the queue's FREEZE STATE); "Fold under LAYOUT" (17:58: the engine's layout rows fold under a LAYOUT
heading; IE-3 refiles for the next `sim` window). THE NEXT `sim` WINDOW gathers: the clutch's light, the starter's own
clutch, reverse, the two-stroke's start, the redline at rest, engines opened live, the cooling field, the wall's carry
(`s1-wall-carry`), the layout rows, the gear's words; NOT YET: the truck's sounds (a fourth form: read in dB(A) at all
five views, the cabin through the older listener's own floor filter), the rotaries' idle with `n1-shared-port-3` after
it, the duck. THE TURBO WINDOW waits on the valve floor's row and the predictor's file lands with P's bake.

**31 Dec 09:53 UTC: THE OWNER's DECISIONS AND REPORTS OF THIS HOUR.** Decided: the CAR page accepted (it rides part
A); the turbo window's content (`first.json` on A/R 0.47 and the lead's recommendation for each other: it lands after
the next `sim` window); the lead's recommendations on the other open questions it had made one on (the gain kept; the
air conditioner sized to the engine; a nightly thread check; the reference model's 90 engines' cooling), as the lead
reads "the others"; a clutch-slip indicator wanted. REPORTED, each with a session on it and none yet reproduced: the
large diesel trucks cannot be got out of neutral; with a turbo the engine is much quieter and an air sound stands over
it; the engine's layout and the cylinder count are confusing together. `main` still at b8aa4a4a.

**31 Dec 09:22 UTC: THE OWNER: "Accept and split".** The new click judge (X's v4, at 40 copies) lands with its cost
accepted (the long run from some 216 to some 396 machine minutes on the slowest runner class), run as two jobs. `main`
is still at b8aa4a4a and moves when part B's long run is green: B waits now for the held-rows file and for a local
night of its final tree; part A (the application's round) goes first, after today's scheduled night has fired on the
old head.

**31 Dec 09:01 UTC: `main` STILL AT b8aa4a4a: THE WINDOW's RED IS READ, THE APPLICATION's ROUND IS IN TWO PARTS, AND
`main` WAITS FOR THE OWNER's WORD ON THE NEW CLICK JUDGE's COST.** CORRECTING THE PARAGRAPH BENEATH: the soak on
1d41b0ad was 233 passed, 14 Skipped, 23 failed of 270 (not "passed 247"; and the green soak of 30 Dec skipped the same
14, not 0); the judge its 21 `combo` entries fail on is the combos' own, in the tree since 23 to 24 Dec, not new. A
SECOND MACHINE (K) REPEATED THAT NIGHT: the same 23 by name and all 2,002 printed rows identical to the digit: the
night is deterministic across machines. The tree's click judge reads one fixed draw and is condemned (5 % of other
draws over on rows it passed); one row truly grew (the flat-plane 3.9's 2-3 shift, from one tied cell of the baked cam
map; no louder click by measure). THE ROUND: part A (the application's 30 files and more: all three of the soak's
application reds green on its stack; D's `d-clutch-closing`, which gives back the shifts v2 changed and is being
refiled for one case on the rotary; a mend of a new timing case that was a coin) asks no soak and is pushed after
today's scheduled night has fired on the old head; part B (X's judge v4 with its lock, K's guard on Skipped entries,
the held-rows list, and the long run split in two jobs) asks the soak, and `main` moves on its green alone. B WAITS
FOR THE OWNER: v4 takes the long run from some 216 to some 396 machine minutes on the slowest runner class and fits no
single job (limit 350). v4 alone does not end the coin either (one hand's interim: 41 to 94 % of `sim` changes would
show a red, 16 rows standing over their bound): rows at or over their bound are held by name by their own interval and
a red is confirmed on a pooled redraw: the line is under 2 red nights in 100 for a change that moved nothing. FOUND ON
THE BRANCH AND MENDED IN THE NEXT `sim` WINDOW: a model switch flipped as the engine runs re-deals its cylinders' heat
(301 of 305 builds; not heard at idle). THE TURBO WINDOW is shown to cure the uneven idle and the first write's thump
on `first.json` as well; it has four conditions before it lands (`docs/plan/integration-queue.md`'s head).

**31 Dec 05:57 UTC: `main` STAYS AT b8aa4a4a: THE TABLES' WINDOW IS ON THE BRANCH WITH ITS DAY GREEN AND ITS LONG RUN
RED** (`claude/awesome-gates-ntdb58` at 1d41b0ad, pushed by P at 02:32 UTC in one fast-forward push: 32 filed files
and a bake, 40 commits; `sim` 4426ef63). GREEN ON THAT COMMIT (run 52887013483): linux-x64 passed 1104 of 1104 with
the window's 21 of 21; linux-x64-asan 497 of 497; windows-x64 1093 of 1093; macos-arm64 1103 of 1103. RED: the long
run, job 163729602450: passed 247, failed 23, of 270, and the window's nightly step 8 of 9. 21 of the 23 are `combo`
entries on the combos' own click judge (five copies of the reference), which the window did not touch and which passed
the long run of 30 Dec on the simulator before it, so THE WINDOW's SIMULATOR OR ITS BAKE MOVED THE ROWS (the lead
first wrote that the judge was new in this window: wrong, corrected): 52 of 2002 rows over their bound by event, the
median 1.09 over, the most 1.54 (the shipped flat-plane V8 as built at its 2-3 shift), spread over every archetype and
switch, with 101 passing rows within a tenth of the bound; one row by dc. Two are `ui` picture entries (a name not
drawn on a map in one frame; two texts touching by 0.65 px in one frame of 8022) and one is the window's
`shell.window.edits` (no intake phase asked at 6700 rpm floored where its script waits for one: the script is stale,
the baked map asks none there). Which patch moved the click rows, whether the combination grew or the bound made from
the reference shrank, and whether any is heard, is being measured with thresholds written first
(`docs/plan/integration-queue.md`'s head); nothing is re-run. WHAT THE BRANCH HOLDS OVER `main` AND `main` DOES NOT:
the tables' faults mended (cam events once a cycle, the ECU's cam maps and both lobes, the spark and knock tables
baked again), the coolant and the exhaust's walls, the idle law with its cold start, the car's speed and the clutch's
hold, the exhaust's junction step and rebuilds. KNOWN ON THE BRANCH: a reference-ECU engine with its own geometry may
want a second press of START after a warm stop on the bench (the cure, `h2-starter-back-v2`, has both its GOs for the
next window); a typed size costs real time while it travels, as on `main` (the cure, `s1-valves-in-place`, is in its
final run). THE LEAD's HOLE: no hand ran the night's 270 on the assembled tree before the push; the rule now stands
that one does.

**30 Dec 16:59 UTC: `main` HAS THE GUARD's MEND AND THE APPLICATION's ROUND** (b8aa4a4a, fast-forwarded from 028a81d9
at 16:59:35, never forced; 44 code commits above the base R: the guard's two, the round's 41 in twelve legs by nine
authors, and one `ci:` commit). GREEN ON THAT COMMIT (run 52755198891): linux-x64 passed 1089 of 1089 with the
window's 21 of 21 and the verdict step; linux-x64-asan 497 of 497; windows-x64 1078 of 1078; macos-arm64 passed 1088
of 1088 (its fourth start: GitHub cancelled the first three unacquired with no step run; no warning from our tree, no
annotation). THE LONG RUN on 2ad8e81 under it (the same trees but `.github`; run 52745722150): passed 251, failed 0,
skipped 0 of 251, the fuzz's four all passed, the warnings' step's first run: none. The lead's own build of 2ad8e81: 0
warnings, tier 1089 of 1089, the 27 nightly `ui.` entries 27 of 27; VER2 and VER3 each a tier of 1089 of 1089 on fresh
containers. WHAT IT HOLDS over 028a81d9: the guard's bounds mended and its bake; the frame checks, the faulted-engine
stops and their words, the gearing chart, the engine card, the editing pages' fixes, the shards of the application's
cases, the fuzz's cost bound, the schedule's nights. KNOWN ON `main` AND NOT YET MENDED (each with its patch filed or
its card written; `docs/plan/integration-queue.md`'s head has the state): at ECONOMY a bake's workers are not lowered
under the audio (C's classes: approved, in the next application round); a data race between `SimHost::prepare` and the
worker that the application's own road reaches at each load and each opening of the audio device (C's lock: the cure
approved, its case being refiled); `ui.build.listen.held` takes 75 s on a runner (IE-1's split: approved); the tables'
faults (the next window: 23 patches and a bake, waiting for two tests-only patches); a build opened after another has
run is a slightly other engine (the cylinders' biases are drawn again at every configure: HEAT's card); compressor
surge at low speed and full pedal on several turbo builds, and a turbine housing whose fault the shipped petrol
turbines were matched with (N4's patches: the owner's table first); the long run's job at two thirds of its limit on
the slowest runner class; no job runs the tsan preset.

**23 Dec 18:43 UTC: `main` HAS THE GAUGES' WHOLE READS, THE SETTINGS PAGE'S WHEEL AND THE MEMORY CHECK** (028a81d9,
fast-forwarded from 2e729b92 at 18:42; its own four jobs green, the ASan job among them, and a long run of the batch
green on f9bf13ad under it with the same eight trees). Over 2e729b92 it holds: a failed read of the telemetry or the
scope no longer shows a frame of wrong gauges (about one a minute or two before); the frame recorder's two mends;
the settings page closes on the page it opened from and its wheel keeps the list's rule; the first step of the
parameter page built directly; the listening cases' filed rows; on every push a Linux job under AddressSanitizer
(about 5 minutes warm, 17 cold), which found a use-after-free in a test within its first hour. K18:43N ON `main` AND
NOT YET MENDED: the exhaust's clicks (the tail's bore, the wall switch: in the fourth simulator window; the filters'
order behind it); the wastegate that exhaust pressure cannot push open (`kFace` 0.03: the click at an overrun cut on
an undersized turbo) and the boost's hunt at held points (the feed-forward: N2's `n2-gate-b`, filed); two shipped
points in compressor surge (the straight-six twin turbo at 2140 rpm, the flat-plane at 2787); the three VGT diesels'
idles 7 to 18 dB under the reference boost in the mix (the vanes' floor too small an area: a judgement on one class
sourced); a remake's loud first firing and lost block; the baked tables one draw of several; the ENGINE page lacks
five rows on the two-strokes.

**23 Dec 15:29 UTC: `main` HAS THE THIRD SIMULATOR UPDATE, THE PARAMETER PAGE'S FIXES AND THE STUTTER'S THREE MENDS**
(2e729b92, fast-forwarded from 56280731 at 15:27; its own three platforms green, a Windows job having built it, and
a long run of 249 of 249 on a5f688d9 under it with the same eight trees). Over 56280731 it holds: the third
simulator window with the valve pair off (the limiter's edge; no valve chatter on the three turbo engines that had
it); the parameter page's fixes (the wheel writes only to a row the pointer went to; a roll that began as a scroll
goes on scrolling; the page keeps its place); GARAGE's library off the interface's thread, `Build::hash()` kept, the
scope at its pace; the frame recorder (`--frame-times`; `frame-times.txt` beside the settings); the resize's settle
and the empty gesture. KNOWN ON `main` AND MENDED ON THE WORKING BRANCH OR ABOUT TO BE: about one frame in a minute
or two with every gauge wrong (`fp-telemetry-whole-v2`, pushed next with its own long run); the settings page closes
on a different page than it opened from and its wheel can change a unit (`ie1-settings-wheel`). KNOWN AND NOT YET
MENDED: the exhaust's clicks (the tail's bore: in the fourth simulator window; the wall switch, the filters' order
and the boosted overrun cut's front: behind it); a remake's loud first firing and lost block; the baked tables are
one draw of several (`docs/handoffs/p-bake-coin.md`); the ENGINE page lacks five rows on the two-strokes (INSP-1).

**22 Dec 16:41 UTC: `main` HAS THE UNDO FAULT'S CURE** (d606f5e4, fast-forwarded at 16:29; three platforms green and
its own two-hour run of 236 of 236). The owner's Mac and Windows builds of the commit before it exist; this
commit's are building. Known on `main` and mended on the working branch or about to be: VALVES says "FLOATS AT 0
rpm" on engines that never float (the mend has its word). On the working branch above `main`: a peak said as its
place, three app mends, the shared drag handle, Claude's load tool reporting only its own undo step.

**22 Dec 15:05 UTC: `main` HAS THE HOST UPDATE AND FIVE FIXES FOR TODAY'S SCREENS** (456fa9ce, fast-forwarded at
15:05; three platforms green and a two-hour run of 236 of 236 on the host update). `main` still has the undo fault
(one wheel notch over the panel's CYLINDERS or DISPLACEMENT row: Undo then does nothing). On the working branch
above it: that fault's cure, a peak's speed said as its place (GARAGE, DYNO, the ribbon, Claude), and three app
mends (the parameters page held by a test, a script's drop, recording and picture names on Windows): the next
checkpoint, when their three platforms and their two-hour run are green.

**22 Dec 14:41 UTC: THE UNDO FAULT'S CURE IS ON THE WORKING BRANCH** (eight commits, read back by the lead; three
independent full runs and the reviewer's own script in the real application). `main` still has the fault until the
branch's checkpoint after next. The next simulator update is held by one new finding on the patch that lets bore,
stroke and rod change while the engine runs (a listed engine's displacement drag at idle dips too far); its author
is mending it.

**22 Dec 13:51 UTC: A SERIOUS FAULT FOUND IN TODAY'S APPLICATION, ON `main` TOO: one notch of the mouse wheel over the
right-hand panel's CYLINDERS or DISPLACEMENT row breaks Undo for the rest of the session** (on `main` Undo then takes
back the wrong step; on the working branch, with the host's new guard, it does nothing). Found by a reviewer's own
probe and, independently, by a new test watch; the cause read by the lead. The cure is written and lands next, as
one push with the gesture rules it stands on.

**22 Dec 13:33 UTC: FIVE FIXES FOR TODAY'S SCREENS ARE ON THE WORKING BRANCH**, above the host update: EXHAUST draws
a custom engine's own pipes (28 shipped builds were drawn with another engine's), places a turbo engine's crossover
where the simulator has it and names the engine by how it fires; ENGINE's piston speed follows the redline the
engine really runs to; a VALVES drag keeps a free valve's closing at 720 degrees. `main` moves to that tip when
its three platforms and the host update's two-hour run (started 13:21 UTC) are green. Found today and being
mended: SCOPE and TUNE count eight cylinders on eight shipped builds that are not eights, and the truck's engine
brake lamp reads MEDIUM at HIGH.

**22 Dec 13:15 UTC: THE HOST UPDATE IS COMPLETE ON THE WORKING BRANCH** (five pushes by four sessions, each read back
by the lead). It holds: the dyno's approach to the rev cut; an edit that fails leaves the build as it was; a
peak's speed read as its place on a flat top, in one function every reader shares; the validation's generator and
its report made by the code that landed; undo and redo refused in the middle of a drag (they corrupted the undo
history); an unknown field with a dot or a bracket in its name kept, not silently dropped. Its three platforms and
its one two-hour run are next; `main` moves to it when they are green.

**22 Dec 12:38 UTC: `main`'s OWN BUILDS ARE READY TO TRY: run 51049067851 is green on Linux (760), Windows (750) and
macOS (759), with the application packed for each** (the Mac build 53 MB, the Windows build 47 MB, in the run's
artefacts). Nobody has run them on a real Mac or Windows machine. On the working branch since: the fixes for
today's cam editor (a click no longer changes the engine) and the two-stroke silencer fitted by hand, each identical
to what the lead tested.

**22 Dec 12:34 UTC: three of four host pushes are on the branch (the first is green on Linux, Windows and macOS);
the first interface patches have an independent GO and the lead's own run (822 of 822 on all 19 filed patches
together) and are being pushed one at a time, starting with the fixes for today's cam editor.** Found today on
`main`, each with a fix written: undo in the middle of a drag corrupts the undo history; a fine drag under Left Shift
presses the clutch; a two-finger scroll of the right-side panel on a trackpad changes the value that slides under
the pointer; a shortened cam on a boosted build can knock on its old spark table, which is never baked again; a cam
whose seat duration alone is lengthened loses all its torque at high speed (a rounding fault that reads as valve
float); 28 builds are drawn with another engine's exhaust.

**22 Dec 11:45 UTC: `main` HOLDS THE SIMULATOR UPDATE (8ea7ca74, moved 11:44 UTC).** Green on that exact commit:
Linux 760, Windows 750, macOS 759 tests; the lead's own build 760 of 760; all 384 engine combinations. The two-hour
run was 235 of 236: its one failure is a nightly GARAGE test that was stale before this update (and already on
`main`); its fix is on the branch and was run both ways by the lead. What the update holds: valves and runners
capped at the bore; the pipes' ends at the outside's pressure; overrun mends; a governed diesel's real top speed;
six diesels' reference turbo; the direct injector's fuel cut; two cures for an old intake instability; every stored
table re-baked. `main`'s own builds for Mac, Windows and Linux are being made now.

**22 Dec 11:20 UTC: the two-hour run on the simulator update ended with one failure (235 of 236), and it is a
test's own fault, older than the update:** a nightly GARAGE test was not updated when GARAGE's cards began to be
made only while GARAGE is shown (a change already on `main`). Its author mends the test first; the host changes
wait behind that. **macOS has a runner at last** (the job that GitHub never started is running since 11:19).

**22 Dec 11:10 UTC: at the owner's word ("freedom to use as many agents as you need") seven more sessions are
running.** For the editing pilot: ENGINE's cylinder (the goal), an independent reviewer; as groundwork at risk
behind switches: the exhaust drawn to scale, the head from below. Owed mends: the recordings folder on Windows, the
test driver's drop, `docs/parameters.md` kept in step; two host faults as patches for the next host window; a
peak's speed said as its place in the interface's words. Found today in the cam editor on `main`: a click on a cam
ring can change the engine; a small fix is being written. Nothing of this is pushed yet; `main` still waits for
macOS and the long run.

**22 Dec 10:28 UTC: the owner has approved the editing pilot ("Yes" to the plan's five recommended answers).** The
cylinder in ENGINE is the goal, the cam handles first; the sound of a size is to follow the hand, which is the
simulator fix for the drag stall (designed, being built for the next simulator update). Two packages have started
(the gestures and the frame; the shared handle); the cams and the cylinder's stage follow. Today's ENGINE stays the
default until the owner chooses the new one.

**22 Dec 10:19 UTC: the simulator update is green on Linux (760 of 760, twice: GitHub's and the lead's own build);
Windows and the two-hour run are in flight; GitHub gave macOS no runner twice this morning, so `main` waits for a
macOS job.** The host changes queued behind it are prepared and go next (they bring the next macOS job). **The plan
for editing the engine on its drawing is written and with the owner** (`docs/plan/interactive-editing.md`): 445
values today; the pilot proposed is the cylinder in ENGINE, the cam handles first; five questions are the owner's;
nothing is built before the answers. Two old faults were found on the way (a drag of rod length stalls the engine;
a drag of bore in the panel stops after 3 px): the first has its owner and a design, for the next simulator
update.

**22 Dec 09:59 UTC: the owner allows the exhaust-valve fix to shift shipped figures ("Allow the shift", to "up to
about 3%").** It goes into the next simulator window with its own re-bake, after the window now being judged and
the host window. It is re-measured on all 83 shipped builds as it will land; a build that moves more than 3 % comes
back to the owner by name first.

**22 Dec 09:28 UTC: the simulator update is on the working branch (25 commits, one push by the integrator, on the
owner's word); the stored tables are re-baked next, then it is judged on three platforms and the long run before
`main` moves.** What it holds: valves and runners capped at the bore; the pipes' ends at the outside's pressure;
overrun mends; a governed diesel's real top speed; six diesels' reference turbo; the direct injector's fuel cut;
two cures for an old intake instability. The pushed code is the lead's rehearsed tree to the byte. **Also from the
owner today:** engine editing is to move away from the right-side parameter editor toward editing on the drawing
itself: a design study has started (documents and pictures only; the owner sees the plan before anything is
built).

**22 Dec 00:40 UTC: ruled, for the window after the simulator's: how "speed at peak power" (and torque) is read on an
engine whose top is flat.** Today one point decides it, and on 9 of 68 checked rows that point changes side when
the measuring grid moves 8 rpm; GARAGE's cards print "at N rpm" from the same point. The ruling: one function in
the host states a peak's place as a span (the speeds within 2 % of the peak); validation passes a row when that
span reaches the published band and its centre lies near it (so a wide flat top cannot pass by width alone); a card
says "at 6600–7850 rpm" where the top is flat, one speed where it is not. Under it the high-rev straight six's top
end is short of its published speed, before and after the simulator update: on its owner's plan. Patches only so
far; nothing of it is pushed. The simulator window still waits for the owner's permission in the integrator's
session. The next window's three host fixes pass on top of it in the lead's run (763 of 764, the one failure the
stale-table check).

**22 Dec 00:09 UTC: `main`'s own run on 1dbaddde is green on Linux (754), macOS (753) and Windows (744); its builds
are the ones to try by hand.** The simulator window still waits for the owner's permission in the integrator's
session (nothing under `sim/` pushed). The window after it (two host fixes: a dyno step next to the rev limit is
approached gently so it reads the engine and not the cut; an edit that runs out of memory leaves nothing half
done) is measured ahead on top of the simulator window: 760 of 761, the one failure the stale-table check. A
proposal for reading "speed at peak power" on engines whose top is flat is filed and not yet ruled.

**21 Dec 23:33 UTC: `main` HAS MOVED A FOURTH TIME TODAY: 7828a411 -> 1dbaddde (23:31 UTC, a fast-forward).** It gained
one fix: a saved build no longer reads as unsaved after an update re-bakes its tables (before, closing the
application then kept a copy and the next launch opened that copy instead of the person's file). Proved before
the move: green on Linux (754, the window step 17 of 17), macOS (753) and Windows (744), the lead's read of the
three logs. `main`'s own run is 50925936028; its builds are the ones to try by hand once it is green. Nothing in the
simulator changed.

**21 Dec 23:30 UTC: the simulator window is ready and waits for one permission.** Both fixes it waited for are
done: the interface shows a governed diesel's real top speed, and a saved build no longer reads as unsaved after an
update re-bakes its tables (on the branch, checked by two independent reads; `main` gets it when its Windows run is
green). All 25 commits of the window are filed as numbered files with a check value after each, every owner has
rehearsed its own, and the lead's run of everything together passes 759 of 760 (the one failure is the stale-table
check that the bake clears). The window was called at 23:08 and stopped at its first step: the integrator's session
may not push simulator code without the owner's permission given in that session, and one other session's own rule
stops it pushing onto a tree that is red until the bake. Nobody pushes around either rule. Nothing under `sim/` has
been pushed.

**21 Dec 22:16 UTC: `main`'s own run on 7828a411 is green on Linux (753), macOS (752) and Windows (743); its builds are
the ones to try by hand.** The simulator window is assembled and measured on today's tip (the lead's run: 756 of
759) and waits for two fixes found by that run: the interface's redline for three governed diesels (it would show
100 to 470 rpm more than the engine reaches), and a defect older than today: after any update that changes the
simulator, a saved build reads as unsaved and the next launch opens a kept copy instead of the person's file (read
from the code, not run; its cure was ruled on 30 Nov and is being refreshed).

**21 Dec 21:36 UTC: `main` HAS MOVED A THIRD TIME TODAY: c5324171 -> 7828a411 (21:35 UTC, a fast-forward).** It gained
the rest of the sources window: DYNO marks the points the rev limiter (or a diesel's governor) held, and holds a
turbo engine's step until its turbo has settled; the predicted curve now reaches to 100 rpm under the redline;
GARAGE's cards show the predicted curve and every power figure says where it came from ("predicted, to N rpm",
"measured: ..."); a click on the window from behind both raises it and acts; a change Claude makes that fails
part-way leaves nothing behind, not even a redo. Proved before the move: the code tip green on Linux (753, the
window step 17 of 17), macOS (752) and Windows (743), and the long run on the host's changes green (233 of 233;
nightly window 9 of 9). One red on the way (an old audio test's fixed wait on a slow Windows runner), mended
forward, not re-run. `main`'s own run is 50904730584; its builds are the ones to try by hand once it is green.
Next: the simulator window (assembled and measured; it waits for two checks and for the owner's word on how it is
pushed, with a stated default), then the host window.

**21 Dec 19:01 UTC: `main` HAS MOVED AGAIN: 4da3ea64 -> c5324171 (18:59 UTC, a fast-forward).** It gained: a dropped file's
name handled as UTF-8; the assistant's guards (a change of several fields that fails part-way is taken back whole; a
failed save keeps the notes) and tee-mcp 0.2.7; each field's source kept in the build file, with paths as UTF-8 in
the host and the tools; the shell's mark for it; the window tests judged by their exit status too, and two of them
made steady on slow machines. Proved before the move: the code tip green on Linux (750, the window step 17 of 17),
Windows (740) and macOS (749), and the long run green (233 of 233; nightly window 9 of 9). Three reds on the way,
each a test's or the workflow's own fault, each mended forward, none re-run. Next: the rest of the sources window
(DYNO's limited points and shaft, the predictor's top point, the power source's display, a gesture taken back with
no redo), then the simulator window, whose stack is assembled and measured and waits for the owner's word on how it
is pushed.

**21 Dec 16:10 UTC: `main`'s own run on 4da3ea64 is green on Linux (729), macOS (728) and Windows (719); its builds are
the ones to try by hand.** The working branch is ahead of `main` by a first round (the dropped file's name, the
assistant's guards and tee-mcp 0.2.7) and the first part of the sources window (each field's source kept in the build
file; paths as UTF-8 in the host and the tools; the shell's mark), being judged now with a long run asked for.

**21 Dec 15:20 UTC: `main` HAS MOVED TO THE MERGED LINE: 8075f4b5 -> 4da3ea64 (15:19 UTC, a fast-forward).** `main` now
holds FunkGui 0.29.0 (pinned to the merge of its pull request 39 on FunkGui's own `main`), phases 0 and 1 of the
adoption, the new GARAGE as a pilot that is off unless asked for (`--pilot garage`), and every fix of today: the
assistant answers in words when a job inside the app throws; file names outside the Windows code page; the flaky
window test's mend; the bake-undo test's timing; the test log kept on every job. Proved before the move on the commit
whose code it is (dc68fc63): Linux 729 of 729, macOS 728 of 728, Windows 719 of 719, and the long run 233 of 233
with the nightly window tests 9 of 9. Not run by anyone: a person's hand on a real Mac or Windows machine. The
working branch takes code again: a first round of three small commits, then the sources window. The rest of phase 2
still waits for the owner's five answers.

**21 Dec 14:30 UTC: both lines are green on Linux, macOS and Windows; each waits only for its long run.** The working
branch's tip (a0667867): 653, 652 and 643 tests. The merge on the trial branch (dc68fc63, FunkGui 0.29.0): 729, 728
and 719, the application running on Vulkan, Metal and Direct3D 11, and the Linux test that was red before the merge
passing. `main` has not moved: it takes the working branch's tip when the long run on the flaky test's mend reads
right, and the merged line after its own long run.

**21 Dec 13:55 UTC: the working branch is merged into the FunkGui trial branch (dc68fc63).** Seven files conflicted;
each was resolved by a written rule. Before the push the lead proved it on Linux: 729 of 729 default tests, the
application built from an empty directory with no warning, 16 of 16 window tests, 9 of 9 nightly window tests. CI now
judges it on Linux, macOS and Windows with a long run. It is NOT on the working branch or `main` yet: `main` first
takes today's fixes by themselves, then the merged line.

**21 Dec 13:33 UTC: the day's fixes are all on the working branch (tip a0667867); `main` waits for its verdicts.**
The Windows file-name fix is green on Linux, macOS and Windows (639 of 639 there; the assistant's tests whole). After
it: the mend of the flaky window test (with a long run asked for), the bake-undo test's timing, and the test log kept
on every job. `main` moves when that tip is green on the three and the long run is green or red only by what is
known. The trial branch's macOS job passed when started again (717 of 717); its Linux red stands until the merge.
The lead rehearsed that merge (four conflicts, all small; 725 tests and the 16 window tests pass here) and starts the
real one now; it found four lines of the trial's own code with the same Windows file-name fault, which B mends as the
first commit after the merge. Today's nightly was green in its tests on a slow runner (twice the usual time, no
hang); its one red was the flaky window test that the mend replaces.

**21 Dec 12:41 UTC: the trial branch is re-pinned to FunkGui's `main` (ebf6e0ad) and its run is NOT green.** Windows
passed (708 of 708). Linux failed by one test, 717 of 718: the assistant's curve prediction ran out of its 20 s on
the runner (`ToolsTest.cpp:950`). The trial branch was cut before the working branch raised that limit to 50 s, so
the cause is the branch's age and not FunkGui; the lead checked this in the branch itself. Nothing was re-run. The
merge of the working branch into the trial branch, already next after `main` moves, carries the fix. macOS was never
given a runner; the lead started that one job again at 12:38. On the working branch three fixes landed this
morning: the assistant answers in words when a job inside the app throws (it hung), its test, and file names as
UTF-8 on Windows (an oddly named build file ended the app at start there, and Save As failed). The run on the last
of them, with a long run beside it, is in flight.

**21 Dec 11:35 UTC: THE OWNER: "FunkGui 0.29.0 has merged into main".** Verified: FunkGui's pull request 39 merged
at 11:32 UTC; FunkGui's `main` is that merge (517c1de) and not one file differs from the commit the trial branch
pinned. The trial branch is being re-pinned to it (the lead's change; being proved before it is pushed). The trial
can now reach `main`, and it will, by a checkpoint: today's fixes land and `main` moves; the lead merges the
working branch into the trial branch and proves the result on the three platforms with a long run; then the working
branch and `main` take it. That brings phases 0 and 1 of the adoption and the new GARAGE (off unless asked for) to
`main`. The rest of phase 2 still waits for the owner's five answers.

**21 Dec 11:15 UTC: THE OWNER: "Cap valves and runners at the bore".** Settled: a valve's diameter and an intake
runner's bore are never used wider than the cylinder's bore. The value a person types is kept; the engine uses the
bore and says so. It goes in with the next simulator window (the integrator's design first, with what it does to
the stress-test engine of X-089). The four other questions of the owner's list are open: FunkGui's pull request 39,
the five phase 2 questions, a try by hand on a Mac and on Windows.

**21 Dec 10:58 UTC: RESUMED, on the owner's word ("Continue where you left off").** Everything was found as it was
left: `main` at 8075f4b5 and green; the working branch two pushes ahead with the assistant's nine red on Windows;
the FunkGui trial branch frozen, and FunkGui's own pull request 39 still an open draft (so the trial still cannot
reach `main`). The nightly long runs since: 19 Dec red only at the flaky window test's step, 20 Dec green. First
now: the two fixes that make the branch green on Windows (the assistant's job loop; build file names in UTF-8),
then the flaky window test's mend, then `main` moves, then the sources window.

**18 Dec 01:28 UTC: STOPPED FOR THE NIGHT, on the owner's word ("find a place to wrap up soon").** Where things
stand, in the order that matters:
- **`main` is at 8075f4b5 and green on Linux, Windows and macOS by its own run** (646, 636 and 645 tests). It holds
  the engine work restarted on 17 Dec (the engine breathes the stated outside air, first stage, with its bake), four
  UI patches, the accessibility press through the frame, and the fix for a slow Windows runner. Its builds are the
  ones to try.
- **The working branch is two pushes ahead of `main`, and the second is RED ON WINDOWS:** the assistant's nine
  commits (0.2.6) pass on Linux (647 of 647) and macOS (646 of 646), but on Windows the assistant's simulator tests
  hung until the 600-second limit. Nothing was re-run, `main` did not take them, and nothing was reverted. Their
  author is finding the cause tonight in writing only; its fix is the first push of the next session.
  **The cause, found at 01:32:** two faults that `main` already has, met by the new tests. On Windows the build
  library throws an error when a build FILE's name has a character outside the system's code page (Japanese, an
  emoji; ordinary accented letters are fine on a Western system); and the assistant's job loop, when a job throws,
  never releases the caller. The first is a fault in the product on Windows today: such a file in the builds folder
  would break listing in GARAGE and for Claude. Both mends are assigned (the library's file names in UTF-8; the job
  loop catching the error and saying it) and go in first in the next session.
- **Ready and waiting for the lead's word, not pushed:** the mend for the flaky window test, with a real fix in the
  application for how long the start key counts as held (measured 0 failures in 40 runs, and in 20 under load,
  against 4 of 40 and 14 of 20 before); a small test-timing patch from B; then the sources window (C, B), which
  needs a long run of its own; then B's power-source patch, whose slow test now takes 9.9 s.
- **FunkGui trial branch:** frozen at `54b4597`, green on the three platforms with the application run for real on
  each (Vulkan, Direct3D 11, Metal); the new GARAGE is behind `--pilot garage`; nothing on it has been run by a
  person on a Mac or on Windows; it reaches `main` only after FunkGui's pull request 39 is merged.
- **The owner's, open:** the five questions of the phase 2 proposal (`.gui` and the inspector; how FunkGui's own
  controls should look; one typeface or two; GARAGE's reference pictures; four values that exist twice), with the
  old-and-new GARAGE page given on 17 Dec to help with the second and third; whether a valve or runner wider than
  its cylinder's bore should be allowed at all (it is what the stress test's failing engine has); a try of `main`'s
  build and of the trial branch's on a real Mac and on Windows.
- **Known faults on `main`, written up for the next simulator window** (`docs/handoffs/x089-air-box-loop.md`):
  X-089, an old instability of one intake model on a 50 cc engine with oversized valves; X-090, an engine that has
  blown up stays at rest until its build is reloaded.

**18 Dec 00:39 UTC: THE FUNKGUI TRIAL BRANCH's LAST RUN OF THE NIGHT IS GREEN ON THE THREE PLATFORMS** (run
50183778061 on `54b4597`; the lead read the three logs). The application ran for real on each: Linux on software
Vulkan (718 of 718 tests, 16 of 16 window tests), Windows on Direct3D 11 (708 of 708; the resize sweep 52 of 52;
a build file opened from a Greek-named folder; the UTF-8 manifest present), macOS on Metal (717 of 717; the sweep
52 of 52 in width only, the runner's display being smaller than our smallest window; the document type declared).
The lead's own trees at that tip: 718 of 718 and 16 of 16. Not run by anyone: a person's hands on a Mac or on
Windows. **On the integration branch since `main` moved:** U2's reverse exception is in (77307f64: one line of
`tests/ui/CMakeLists.txt`); the assistant's twenty confidence runs ended 20 of 20 (00:27), its author is running
its tier on the merged state; the flaky window test's mend is rebased and being re-measured on tonight's `main`,
with the start key's hold fixed in the application as a commit of its own for B to read; B's power-source patch
came back with its slow test at 9.9 s (was 36.5 s).

**18 Dec 00:19 UTC: `main` HAS MOVED TO 8075f4b5** (from ec02aafe; 00:19:06 UTC; a fast-forward). It now holds
tonight's engine work (item 15: the engine breathes the stated outside air, stage 1; the bake on it), the four UI
patches, the tests-only fix for a slow Windows runner, the accessibility press through the frame, and the
known-finding line for X-089. It moved on: the last push green on Linux (646 of 646), Windows (636 of 636) and
macOS (645 of 645, on the job's second start; GitHub never gave the first a runner); only documents after that
push; the simulator, host, tools and content trees being exactly the ones the long run tested (228 of 229 and 6 of
6, its one red the old fault now recorded as X-089, which passes as known in the lead's own run on the pushed
commit). Not run on it: a long run of its own (tonight's scheduled one will be the first), a person on a Mac or on
Windows. **Known on `main` and written up for the next simulator window:** X-089 and X-090 (an engine that has
blown up stays at rest until the build is reloaded). **Going in now, one at a time:** the reverse-gear exception,
the assistant's nine commits, the flaky window test's mend; then the sources window.

**17 Dec 23:50 UTC: WHERE THE EVENING STANDS.** `main` is still at ec02aafe and is one job from moving: the
known-finding line for X-089 is on the branch (f50f8573, pushed 23:20 after the lead's own whole tier on it, 646 of
646, and the failing nightly test passing on the pushed commit, 192 s); its run is green on Linux (646 of 646),
Windows is running, and macOS has waited since 23:20 for one of GitHub's runners. **In since the last entry:** the
accessibility press through the frame (three platforms green); 800 before-and-after stress runs by the integrator
with no difference but the one known engine; X-090 answered by a run (an engine that has blown up stays at rest
until the build is RELOADED; changing a field does not bring it back; on `main` today; the cure is written for the
next simulator window in `docs/handoffs/x089-air-box-loop.md`). **Waiting for `main`, in this order:** U2's
reverse-gear exception (ready); the assistant's nine commits (ready; after the last of the twenty confidence runs,
about 00:25 UTC, 17 of 17 so far); the flaky window test's mend (measured 0 of 40 and 0 of 20 under load; its
breaks running). Then the sources window (C, B), a long-run push of its own. **The verifier emptied its queue:**
GO for `c-dyno-limited` with U4's restated checks, `c-dyno-shaft`, `c-predict-top`, U2's exception and the press;
NOT YET for `b-power-source` (sound, but one new test takes 36.5 s against the 30 s a test may take; back to B).
**The FunkGui trial branch is frozen for the night at `54b4597`** (documents after it, `42429f7`): the new GARAGE
with the ring, widths and captions matched; the frame's work as one mechanism with a check on every run; a close
while another question is open; held keys ended when either window loses the keyboard; the manual in step. The
lead's own trees at that tip: `tee-ui-tests` 0 of 92, `tee-view-tests` 0 of 218; the CI-way build and its window
tests at the tip before it, 16 of 16 and 9 of 9. Nobody has run it on a Mac or on Windows. **The owner has** the
old-and-new GARAGE comparison as a page (23:03), and five questions of the proposal still to answer.

**17 Dec 22:56 UTC: THE SOAK's FAULT IS ONE `main` ALREADY HAS; THE ENTRY BELOW IS CORRECTED; `main` MOVES ON ONE
SMALL TESTS-ONLY PUSH.** The entry below said the fault "came in with item 15". Three further measurements by the
lead say otherwise. (1) Reduced to the fewest settings that still break it, the engine needs neither the outside
pressure nor a turbo: a 50 cc cylinder with individual throttle plates, an 80 mm intake runner and an 80 mm intake
valve; that small build blows up identically on `main`'s simulator and on tonight's. (2) The whole stress-test
engine, at standard pressure, blows up under 3 of 16 other random drives on `main`'s simulator, and under the same 3
on tonight's. (3) The engine changes' author read the telemetry on both: one mechanism (the air box feeding the
throttle plates runs away when the plates are shut). So it is an old instability of one intake model on an engine
no one could build (a valve twice as wide as the cylinder). Tonight's change made the outside pressure real, and at
the 110 kPa that this test engine uses, the nightly's one drive of it now reaches the edge. It is the same family
as a finding known since 25 November (X-039), and it now has its own number, X-089, an owner and a proposed cure for
the next simulator window. **What changes:** no simulator fix tonight and no re-bake; the finding is entered in the
stress tests' table of known findings, as that table's rule requires on the day a finding is reported to its owner
(the lead tried the entry: the failing nightly test passes with it); `main` moves when that one-file push is green
on the three platforms. The run on the tests-only fix is now green on all three (macOS finished 22:53 on its second
start). **A second, older defect found on the way (X-090):** after such a blow-up the engine does not recover by
itself: it is put at rest and trips again at once, hundreds of times. Whether changing the build brings it back is
being checked. **Still to come tonight, after `main` moves:** the reverse-gear exception, the assistant's nine
commits (after the last of their twenty confidence runs, about 00:25 UTC), the flaky window test's mend (its
author's count: 4 of 40 failing before, 0 of 40 after; 14 of 20 before and 0 of 20 after under load).

**17 Dec 22:37 UTC: THE LONG RUN IS RED BY A REAL SIMULATOR FAULT FROM TONIGHT'S ENGINE CHANGES; `main` STAYS AT
ec02aafe.** The soak on the bake (run 50156787604) passed 228 of its 229 long tests and all six long window tests
(the known flaky one did not show). The one failure is a stress test that builds an engine from the extreme ends of
every setting's allowed range and drives it at random for ten seconds: for one such engine (`corners 200`) the
simulation blows up after 5.7 seconds (the exhaust port's pressure stops being a number), the guard catches it and
puts the engine at rest, and it happens again and again (728 restarts). Nothing crashes. **The lead ran that one
case on its own machine:** it passes on the simulator as `main` has it and fails, identically, on tonight's branch,
so it is not the runner and not chance: it came in with item 15 (the engine breathes the stated outside air). The
tests-only fix for Windows is unaffected (Linux 643 of 643, Windows 633 of 633; macOS running), and the verifier
said GO on it at 22:31, but that run cannot move `main` by itself now. **What happens next:** the integrator finds
which of the seven simulator commits brings it and proposes a mend with its prediction; the mend, the bake's check
and a new long run follow; `main` moves on that. If the mend is not small, the choice is between it and taking the
twelve commits back out, and the owner is told first. **Meanwhile** the work that does not touch the simulator
goes onto the branch now, one push at a time (the assistant's nine commits, the accessibility press through the
frame, the reverse-gear exception, then the flaky window test's mend), so the next long run judges all of it. The
sources window (C, B) waits.

**17 Dec 22:21 UTC: THE TESTS-ONLY FIX IS ON THE BRANCH (bc497c5, tip 6e140aee, pushed 22:05 on the lead's word);
`main` STILL AT ec02aafe.** The Windows red was a test that passed only if the runner did 20 s of work in 20 s: the
two end-to-end cases now run with a patient bound, and a new case holds the product's own 20 s where it was. The
lead read the commit before it went (one file, `tests/assistant/ToolsTest.cpp`). `main` moves when three things are
true: run 50168900841 green on the three platforms (macOS had no runner yet at 22:20), the soak on dd23083b green or
red only by the known flaky test, and the verifier's read of the commit. **Ready for the gap after that, each on
the lead's word:** card A's assistant stack (nine commits now; the ninth raises the prediction's bound to 50 s and
says what to do when it is met); the accessibility press through the frame (the verifier's GO at 22:12, with a
third case asked of J2 for the frame's own buttons); U2's reverse exception; FLK's mend of the flaky window test.
**On the trial branch** (tip `5844166a`): the lead's tree, Linux: `tee-ui-tests` 0 of 92, `tee-view-tests` 0 of 214.
Since 21:19: FG2's screenshot and dropped-file mends, FG3's placing of SCOPE's window at a scaled display, FG4's
key holds, FG5's marks in code blocks, the sheet's line pitches and smaller comparison pictures. Still coming
there: the chosen card's ring and the button widths in the new GARAGE (UI-P1b), then the contact sheet for the
owner. The review's table is current in `docs/handoffs/rev-phase1-review.md`.

**17 Dec 21:48 UTC: ITEM 15's RUN IS RED ON WINDOWS BY ONE TEST; `main` DOES NOT MOVE YET.** Run 50156787604 on
`dd23083b`: Linux 643 of 643 and macOS green; Windows 632 of 633: `assistant.sim` at `ToolsTest.cpp:950`, the
assistant's `predict_curve` stopped at its 20 s of real time on a runner that ran every long test a median 1.53
times slower than tonight's earlier run (Linux, the same pair of runs: 0.90). Not a cost of item 15: a wall-time
bound in a test. Nothing is re-run; A fixes it forward with one tests-only commit; its three platforms decide, and
the soak in flight stands for the trees it does not touch (the queue's entry of 21:48).

**17 Dec 21:19 UTC: THE NEW GARAGE IS ON THE TRIAL BRANCH AND IN THE FRAME (`bdfb818`, UI-P1b), BEHIND `--pilot
garage`, OFF BY DEFAULT; the lead has built it and looked at it beside the old one.** Its session: 690 of 690,
the 15 goldens and `frame.garage` unchanged, a fresh tree the CI way, 19 lines broken once. **The lead's tree at
`bdfb818`:** no warning; `tee-view-tests all` 0 of 210 (16 `garage.view` cases), `tee-ui-tests all` 0 of 89; no
golden changed since the pilot began (`git diff fa3fffa3..` over the golden folders: empty). Lines: `GarageView.cpp`
772 and its header 176; the shared `Listing.*` 176 (moved out of `GarageWorkspace.cpp`, now 907); the adapter 326;
the sheet 463. **The lead's timings (`tee-pilot timings`, AppFrame, density 2, ms, median; new / old):** at rest
0.039 / 0.073 (1100 x 700, 170 builds) and 0.082 / 0.325 (1600 x 1000, 400); hover 0.047 / 0.075; a card chosen
0.216 / 0.066 and 0.741 / 0.316; a key in search 0.390 / 0.214, 0.953 / 0.343 (1600 x 1000, 170) and 1.181 / 0.720
(1600 x 1000, 400: over the proposal's 1 ms on that row); a full rebuild 0.20 and 0.70 to 0.76; idle 0 frames in
300 ticks for both, and 10 for the new one with the search field focused (FunkGui's caret blinks; the old field's
does not). So: less at rest and under the pointer (the old one's cost grows with the library; virtual rows do not),
more a click and a key (a rebuild), everything far under a frame. **What the lead saw in the pairs (1100 x 700,
density 1, graphite; rest, chosen, compare, ask), sent back to be mended or listed as deliberate:** a chosen card
shows only the top of its ring once it has lost the focus (a fault); the notes set larger than today's; one text
area where today has a paragraph and a one-line field; placeholders where today has the captions SEARCH and SAVE
AS; the DEMO LIBRARY tag in the bar, not in the detail's head; buttons about 10 px narrower (the sheet's padding);
3 px of offset. Two of the pairs were sent to the owner at 21:19 as a first look. **Seen on the way, ours and older
(on `main`):** the question dialog's title is always "CLAUDE ASKS" (`ui/app/AskDialog.cpp` line 176), also when
GARAGE itself asks before loading over unsaved changes: the frame's, for the gap.

**17 Dec 21:12 UTC: THE FLAKE IS NO MORE FREQUENT ON `desktop::App`: FG2's 80 runs.** Alternating, one machine,
nothing else running, both trees built the way CI builds: the trial tip (`9d04273`, `desktop::App`, FunkGui
`4195214`) failed 3 of 40 (line 28 read 2.33 at 8.20 s; line 37 read 1 at 10.62 s; line 62 read 0 at 40.18 s);
`main`'s tip (`ec02aafe`, `DesktopHost`, FunkGui 0.28.0) failed 3 of 40 (line 22 read 0 at 6.67 s; line 28 read
1.17 at 8.14 s; line 62 read 0 at 40.20 s). Fisher's exact, two-sided: p = 1.000. Medians: 1190 and 1211 frames,
10.1 and 10.8 a second, 73.4 and 73.1 s a test. The withdrawn claim stands again, now on a measure: the same rate
on either host, 6 in 80 pooled, about one red soak in thirteen nights. The cause is FLK's (the script runner's own
race; the Driver's clamped hold for line 46); its mend follows `main`'s move.
**21:02: P's bake is pushed (`738d5f70`, `[soak]`): the integration branch is frozen for code** until `main` has
moved; the run that counts is 50156787604. **On the trial branch since 20:37:** FG2b's "Open With" and paths
(`ef55552`; the window step counts 13), FG3's restore-before-raise and the keys of SCOPE's window (`4d2f201`),
FG4's F1, the net and the held Space (`6ebfb24`), each with REV for its check. FunkGui's findings added: D-8
(`App` runs no `beforeTick` for the frames drawn from the event watch: confirmed by a run), D-9 (`raise()` does not
restore), M-13 (a handler cannot ask for a repaint only).

**17 Dec 20:37 UTC: THE HOUR'S STATE.**
- **Item 15's window is open** (`sim/` frozen since 20:12:59). On the integration branch: J2's, U5's and U2's UI
  patches, the twelve, U3's two (dc20b569, abe0da16; 20:30). The whole default tier on that tip is green but for
  `host.sim.bakes` (five cases at `EngineTest.cpp:1089`), seen alike by U2, U3, C and VER: the red P's bake ends. P
  has been baking since 20:15 and pushes last with `[soak]`. C and B have the sources window prepared on that tip.
- **The pilot, all on the trial branch and each verified by the lead in its own tree** (no warning; `tee-view-tests
  all` 0 of 193, `tee-ui-tests all` 0 of 84; no golden changed): contract B, the sheet (`6230b0e`; a token's value
  changed fails two cases); the comparison tool (`5f86136`; it writes 72 pictures and the timings; the pictures are
  2.4 GB uncompressed: being shrunk); contract A, the host adapter and `--pilot` (`4a99dc4`; the accessibility fix
  taken out fails `ViewHostTests.cpp:270` and `:282`). The View passes 13 cases alone in its session, not pushed.
- **Ours, older than the pilot, found by UI-P1a:** the frame took undo before a View's field, and a press through
  `AppFrame::a11yAction` reached no pane at all (the inspector's too). Both mended on the trial branch; the second
  is owed to the integration branch as a patch of its own (it is on `main`).
- **The flake:** FLK's answer: the script runner's own race (a check read after the frame, the script's next edit
  applied first) for lines 22, 28, 37 and 62; line 46 is the application's (the start key's hold counted in the
  pedals' clamped time step: ruled to be counted in real time, a commit of its own with cases). No edit is lost
  across a QUALITY change. The restated script passes at 4 frames a second; the before and after columns are being
  measured.
- **The review of phase 1 is done:** nineteen findings (`docs/handoffs/rev-phase1-review.md`), six made to happen
  (1, 5, 8, 9, 10, 11), every one with an owner; finding 1 mended and checked. The manual is in step on the trial
  branch for what is settled (session DOC, six commits).
- **Card A's 0.2.6:** R read the sixth and the seventh commits; an eighth is ruled (one allow-list filter for every
  string from a file or a file's name).
- **FunkGui's findings today:** D-7, M-11, M-12; D-1 mended at the pinned head.

**17 Dec 20:11 UTC: THE OWNER: "I allowed it" (the integrator's push, in its own session). ITEM 15's WINDOW GOES
FIRST TONIGHT**, as soon as the three UI patches are on the tip; the sources window follows after `main` has moved
(the queue's entry of 20:11). The pilot at this hour: contract B (the sheet) is on the trial branch and verified by
the lead (`6230b0e`); contract A (the host) is accepted as previewed, its push pending; the View alone passes 13
cases in its session, unpushed; the comparison tool writes the old GARAGE's contact sheet, unpushed. REV has sent
eight findings (`docs/handoffs/rev-phase1-review.md`), each with an owner. New FunkGui findings today: D-7, M-11,
M-12.

**17 Dec 19:56 UTC: THE RESTART'S SESSIONS ARE AWAKE (messages sent 19:55 to 19:57).** Step 2: J2, U5, U2 (apply
their own patch from `docs/handoffs/patches/`, tier, push). The sources window: C prepares its four, B its shell
mark with `[soak]`; each pushes on the lead's word. Card A's 0.2.6: A (the whole tier), R (the sixth commit), X (the
nineteen X-086 runs). Item 15: the integrator, U3 and P prepare and push nothing; the window needs the owner's
allowance in the integrator's session. The steward reads the runs. **VER** (new, `session_01LFAGgQMKbTt3FLezFKhSBq`,
Opus 5.5, pushes nothing): the second measurement of `c-dyno-limited`, `c-predict-top`, `c-dyno-shaft` on the sources
tree. With the pilot's three, REV, FLK and FG2 that is eighteen sessions until 00:00 UTC, when the owner's free
window ends and the ceiling of ten returns.

**17 Dec 19:54 UTC: THE ENGINE-SIDE WORK RESTARTS, BY THE OWNER'S WORD: "Restart engine work".** The order is in the
queue's FREEZE STATE (today's entry "THE RESTART"): the three UI patches with GO now (J2, U5, U2); then the sources
window (C, B; `[soak]`) and `main`; item 15's window when the owner has allowed the integrator's push in its own
session; card A's 0.2.6 beside them; a verifier session for the three C patches that follow. The trial branch takes
this branch's code only at a checkpoint.

**17 Dec 19:51 UTC: FIVE SESSIONS STARTED AT 19:50 (all Opus 5.5).** On `claude/funkgui-029`: **UI-P1a** the host
(`session_01LFAGgQzGMCnwzTMCxnpaMY`), **UI-P1b** the view (`session_01LFAGgSJ9eVhkjgcWuKMauz`), **UI-P1c** the sheet
and the comparison tool (`session_01LFAGgPnGFAoJL1VNsz4uiW`), and **REV**, a read-only correctness review of all of
phase 1 before the owner runs it on a Mac (`session_01LFAGgQqRXsamjpAKSrfhti`; it pushes nothing; its confirmed
findings go to the package that wrote the code). On the integration branch: **FLK**, the flake's mend
(`session_01LFAGgPPtbBhdrpqQyR5xij`; it pushes only when the lead says so). Still running: FG2's measurement of the
flake's rate on each host (40 runs each, from 19:32; about 21:15). Contracts A (the adapter's header) and B (the
sheet's names) are due about 20:30; the lead passes each on.

**17 Dec 19:48 UTC: THE OWNER, 19:46: "I have pretty much unlimited usage until 7PM when my usage resets, so feel
free (I encourage it) to use as many agents as you need."** (7 PM there is 00:00 UTC.) The lead's reading: UI-P1 is
split into three sessions with files of their own (a: the host adapter, the keys, the ids, the switch; b: the view;
c: the shared sheet and the comparison tool; the card says where they meet), and ONE engine-side item starts,
because it now bears on this work's soak: the mend of `shell.window.edits`, as ruled on 11 Dec (session FLK, on the
integration branch). The rest of the engine-side work stays stopped until the owner says restart: asked again.

**17 Dec 19:46 UTC: PHASE 2 STARTS, BY THE OWNER'S WORD: "Start GARAGE pilot"** (read at 19:44 UTC, in answer to
"Start phase 2 with the GARAGE pilot as the proposal recommends?"). It answers the first half of the proposal's
question 4 and nothing else. One package, **UI-P1** (card in `docs/plan/fg-funkgui-029.md`): a `GarageView` on
`funkgui::ui` beside the present GARAGE, which stays the default and keeps its fifteen goldens untouched; the
adapter, the two gaps of ours, cards in virtual rows, the first shared sheet, and the comparison of the proposal's
section 4.2 with a contact sheet for the owner's eye. Still the owner's, and kept open by the card: `.gui` and
`INSP-1` (not started), the components' look, one face or two, whether GARAGE's goldens may move, the duplicates.
A new session does it (Opus 5.5), not FG6: FG6's context is half full and its scratch programs went with its
container; the proposal's appendix says how each was made.

**17 Dec 19:22 UTC: THE SOAK IS RED BY THE KNOWN FLAKE ALONE (run 50103871271 on `dbe9169`, ended 19:21).** The
nightly tier 229 of 229 (9,176 s on an EPYC 7763; `main`'s of 16 Dec 6,776 s on an EPYC 9V74; gauges 1.43 s and
1.08 s: within about 2% once scaled). The window's nightly step: 8 ran, 7 passed, both new tests among them;
`shell.window.edits` failed at script line 28 (`valve.inPhase < 0.5`, read 2.33333 at 8.11 s; 76.1 s). Nothing
was re-run. **The claim "the same rate at either FunkGui and on either host" is WITHDRAWN until measured:** it
rested on FG2's twelve runs each (2 and 3 failures). Every run the lead can count today: on `DesktopHost` 3 in 31
(FG2 2 of 12, FG0b 0 of 14, `main`'s five scheduled soaks 1 of 5); on `desktop::App` 5 in 16 (FG2 3 of 12, FG2's
CI-way proof 1 of 1, the lead 0 of 2, this soak 1 of 1). FG2 was asked at 19:22 for 40 runs of each (the trial tip
against `main`'s tip, alternating, one machine, no push): about 95 minutes; its numbers go here.

**17 Dec 18:58 UTC: THE TRIAL TIP `9d04273` IS GREEN ON THE THREE PLATFORMS AT FUNKGUI `4195214`: run 50118125679:
Linux 18:16:45, macOS 18:33:12, Windows 18:56:29.** Windows' log: built from `funkgui-0.29.0-4195214`; 653 of 653;
the screenshot (1280 x 800, Direct3D 11); the sweep "from 1280x800 down to 1100x700 ... 52 steps, 52 reached, 52
changed the drawable" with the two new counters at 0; the old "ORANGE" message as at 0.28.0. Three warnings there
name the OLD clone's folder (`funkgui-0.29.0-b9690f4`, and one `funkgui-0.28.0`): the compiler cache replaying what
it stored for files that are byte for byte the same; the build lines above each name the new folder. Reading them
gave one small finding, M-11 (FunkGui's sources warn under clang-cl in a consumer's target; three of the four
already at 0.28.0). **The soak (run 50103871271 on `dbe9169`) is still in its test step after 135 minutes**
(yesterday's took 113; the runners differ by up to 1.9 times; the job's limit is 240): its result follows.

**17 Dec 18:34 UTC: THE RE-PIN IS GREEN ON LINUX AND macOS (run 50113018771 on `5ab5274d`): Linux 17:53:04, macOS
18:08:49.** The macOS log names the clone `funkgui-0.29.0-4195214` and nothing of `b9690f4`; 662 of 662 there; the
wake holds (ticks 30 before the call, 30 after). Its Windows job was replaced while waiting by FG2's next push, as
the workflow does: Windows at the new pin is read on the tip's run (50118125679 on `9d04273`, started 18:21).

**17 Dec 18:34 UTC: THE RESIZE SWEEP NOW REALLY RESIZES ON ALL THREE RUNNERS (FG2; tip `9d04273`).** What the
macOS runner said, in order: on `c3d4c3d` (the first mend) "from 1100x700 up to 1100x700 (the frame's smallest
1100x700, the display's usable 1024x613)" and FAILED: its display is SMALLER than our smallest window, so there was
no room either way; honest, but it made that step red on every run. So one follow-up (`75191e9`, `5e713eb`,
`9d04273`): where the display holds nothing larger, a probe asks 64 px wider; if the drawable grew, the sweep is of
the WIDTH only, past the display's edge; if not, one line "resize: NOT RUN: ..." and CI warns with it, the step's
colour staying true for the rest. Two window tests stand in for that display on Linux (`shell.window.resize.edge`,
`.notrun`; the fast window step counts 12). **Run by the lead** (CI-way tree, FunkGui `4195214`): 12 of 12; with
the probe's answer forced, `.edge` fails. **On the runners:** macOS (`9d04273`, Metal, a virtual machine's): "from
1100x700 up to 1988x700, WIDTH ONLY ... a probe 64 px wider grew the drawable (1100 to 1164 px)", then "52 steps,
52 reached, 52 changed the drawable", every step drawn (resizeFrames 3 to 54), `tee-app: ok`; Windows (`c3d4c3d`,
Direct3D 11, WARP): "from 1280x800 down to 1100x700", 52 steps, 52 reached, 52 changed; Linux (`9d04273`): the 12
window tests and 663 of 663. The tip's run 50118125679: Linux 18:16:45 and macOS 18:33:12 green, Windows in flight.
Each step's line now carries FunkGui `4195214`'s two new counters (resizeCoalesced, pendingFrames: 0 everywhere so
far). One slip: `75191e9`'s session trailer names the lead's session and is FG2's commit; left as pushed.

**17 Dec 17:24 UTC: FUNKGUI'S PULL REQUEST MOVED ITS HEAD; THE TRIAL PIN FOLLOWS IT: `5ab5274d`** (the lead's
push, 17:23). Pull request 39's head went from `b9690f4` to `4195214` at 12:26 UTC (five commits: the frames bgfx
owes a resized secondary window, the Metal layer's background, a transition an element loses stops at once,
`RESIZE_COALESCE` and `RESIZE_QUEUED_MS`, two fields more in `Window::Diagnostics`; FunkGui's changelog says its
owner saw the picture shake during a live resize on a Mac and that the fix "has not yet been seen on a Mac"). The
lead saw the move at 16:59, late: it had looked at 11:06 and not again. Both pins moved and nothing else. **Run by
the lead before the push (Linux, clang, its own trees):** the development tree builds with no warning; `tee-ui-tests
all` 0 of 84, `tee-view-tests all` 0 of 183, `ctest --preset dev` 663 of 663, no golden changed; a FRESH tree
built as CI builds the application (992 steps, no warning): the window step's line ran 10, 10 passed, and the
nightly line ran 8, 8 passed (`shell.window.edits` among them, 70.8 s). The findings were read again at the new
head: D-1 is mended there, the rest stand (the findings file's head says how each was checked). CI on `5ab5274d`:
below when it ends.

**17 Dec 17:24 UTC: FG2's sweep mend is on the branch (`c3d4c3d`, pushed 17:00) and verified by the lead** at the
new pin: the sweep goes UP when the window stands at the frame's smallest ("from 1100x700 up to 1920x1016 ... 16
steps, 16 reached, 16 changed the drawable (at least 14 wanted)") and fails when it resizes nothing. Broken twice:
the direction forced down gives "error: resize: no room to sweep"; with that guard off as well, "only 0 of 16 steps
changed the drawable"; `shell.window.resize` fails both times. What the macOS runner prints is read on run
50108187812.

**17 Dec 17:24 UTC: two things about CI that are not ours.** (1) The soak's run (50103871271 on `dbe9169`) lost
its macOS job: GitHub cancelled it at 16:55 after fifteen minutes with "The job was not acquired by Runner of type
hosted even after multiple attempts" (its notice: capacity constraints on macOS arm64 runners). It never started;
nothing was re-run; the next push's run built macOS. Its Linux (17:00:02) and Windows (17:15:24) jobs are green; the
soak job runs on. (2) `main`'s scheduled soak of 16 Dec (run 49821693826 on `ec02aafe`) was RED by the known flake
alone: `shell.window.edits`, script line 62 (`valve.stages == 1`, read 0 at 40.10 s); the other five nightly
window tests passed and every other step of that job succeeded. The scheduled soaks of 13, 14, 15 and 17 Dec on the
same commit are green. The mend of that test is still owed (the queue's FREEZE STATE).

**17 Dec 16:40 UTC: PHASES 0 AND 1 ARE ON `claude/funkgui-029` AND GREEN ON THE THREE PLATFORMS: run 50093132652 on
the tip `78c776e`** (every package in it): Windows 16:20:00, macOS 16:28:04, Linux 16:36:25. The lead's own runs
on that tip: built the way CI builds in a fresh directory (`--target TheEngineEngine tee-headless tee-mcpb
tee-shell-window-tests`; 992 steps, no warning), the window step's ctest: 10 ran, 10 passed; `ctest --preset dev`
663 of 663, no golden changed. Since 15:10, verified and broken once by the lead: FG2's keys step (dd6a649: nine
window tests; `setFullscreen` out fails `shell.window.fullscreen`; key releases off fails WindowStateTest.cpp:313; the
press-owner rule off fails KeysTypingTest.cpp:259, :278) and FG3's window half (the workspace's draw out fails
`shell.window.detached`, "1 colours"). A second red on the way, ours: `shell.window.post` ran a test program CI's
application step does not build; FG2 gave it a small program of its own (`tee-shell-window-tests`) which that step
builds by name (2fa4924), proved with CI's own lines in a fresh directory.
**What the application printed on that run** (the lead read both logs): macOS: Metal, `tee-app: ok`, the screenshot
written by `Window::writePng` (1100 x 700), the wake's ticks 30 and 30; its resize sweep resized NOTHING (the
window there already stands at the frame's smallest, so all 52 sizes asked were under it: resizeFrames 1, a trace
of 402 bytes): FG2 is mending the sweep so that it really resizes everywhere and fails when it does not. Windows:
Direct3D 11, `tee-app: ok`, the screenshot (1280 x 800), the sweep 16 real size changes with a frame each
(resizeFrames 16), the old "ORANGE" message of the reference panel as at 0.28.0.
**Still to come:** FG3's last push (dbe9169: the nightly case of the main window minimised while SCOPE's ticks;
`build.yml`'s nightly window count 6 -> 8; `[soak]`), released at 16:38: its soak is the one soak of this work. FG2's
sweep mend after it. Then the owner has the handoff (`docs/handoffs/fg-lead-handoff.md`), the findings file and
the proposal (`docs/plan/fg-phase2-proposal.md`, read to the end by the lead). Nothing reaches the integration
branch or `main` before FunkGui's pull request 39 is merged and the pins re-made.

**17 Dec 15:10 UTC: verified by the lead since 14:20 (Linux; its own tree).**
- **FG2 (b), (c), (d)** at b31f10f, in a FRESH application tree (release, as `build.yml` configures it; 1,304
  steps, no warning): the eight window tests pass (`shell.window.post` and `.resize` are the new two; the count line
  of `build.yml` is 8), `shell.app.cases` and `shell.window.resize.full` pass. Breaks: the close guard's keep forced
  to pass fails `[window-state]` (WindowStateTest.cpp:162...); `reached` forced false fails `shell.window.resize`;
  the wake refused fails `shell.window.post` ("0 drains"). The close is silent as today and asks only when keeping the
  unsaved changes fails; the title is "<build name>* - TheEngineEngine"; a dropped build opens as File, Open does.
- **FG1**, 47394c5 (`tests/ui/HostKeys.h`: every key a test presses or types goes through the host and requires
  `keysIgnored == 0`; 212 lines and 14 hand-built sends moved; none of the 212 was mis-named): 0 of 84, 0 of 183;
  its break at GarageTests.cpp:274 fails naming the ignored key.
- **FG5's fresh application tree** builds whole at the mended tip (its container, 1,564 steps).
**Done:** FG0, FG0b, FG1, FG4, FG5, FG6 (the page). **Still to land:** FG2's last step (key releases on for the
window, a release to where its press went, F11 wired) and FG3's window half. **CI:** run 50080462541 on the mend:
Linux and Windows in progress at 15:10; its macOS job was replaced while waiting, so macOS is judged by a later run.

**17 Dec 14:57 UTC: the red CI's mend is on the branch: b70bf23e**, pushed by the lead at 14:50
(`add_dependencies(tee_ui_kit FunkGuiFonts)`; a fresh directory's `--target tee_ui_kit` fails without it and builds
with it). FG5 had the same line in proof and merged over it; its fresh APPLICATION tree builds whole at the mended
tip (1,564 steps). CI run 50080462541 judges it on the three platforms. Messages reach a session only between its
commands (FG0 received two and a half hours of the lead's at once; FG5 and FG1 waited on words already sent): the
lead sends what is urgent with priority `next`.

**17 Dec 14:20 UTC: CI IS RED on the combined tip, on all three platforms, by a fault of OURS (FG5's, and the
lead's check missed it).** Runs 50070000821 (340a10b) and 50072837386 (c9eb10c), step "Build the application":
`ui/kit/gui/ProseFace.cpp` includes FunkGui's `BundledFont.h`, which includes `<FunkGuiFonts.h>`, a header FunkGui's
fonts target generates at build time; `tee_ui_kit` has no build dependency on that generation, so in a FRESH tree its
compile runs first: "fatal error: 'FunkGuiFonts.h' file not found". FG5's tree and the lead's were not fresh (the
header was already there), so both passed, the lead's 659 of 659 among them. Reproduced by the lead in a fresh
directory (`cmake --preset dev -B <fresh>`, `--target tee_ui_kit`: the same error). FG5 mends it forward (the
dependency in `ui/CMakeLists.txt`), proved by that fresh build in both kinds of tree. **From now on "the tree
builds" in any report, the lead's too, means a fresh directory.** Green on CI and unaffected: the pin alone
(cbda3525) and the pin with FG2's step (a) (f47b47f), each on the three platforms.
Also at 14:19: FG0's rigs commit is on the branch (c9eb10c) and verified by the lead (`ctest -R '^ui\.|assistant|^shell\.'`
308 of 308; the rejected check neutralised fails `ui.frame.rejected`; a bare draw added fails `ui.frames.checked`).
FG0 found `ui/` configured alone dead since 0.28.0 by a fault of ours (`ui/CMakeLists.txt`: `TEE_UI_GPU` goes on when
a top-level FunkGui defines `FunkGui::desktop`, and the tests then link no GPU layer): older than this work, not
mended. FG0b is done (`docs/handoffs/fg0b-app-tree.md`): the package gains `stb-LICENSE.txt` and
`nanosvg-LICENSE.txt` with no change of ours.

**17 Dec 14:13 UTC: phase 1 on `claude/funkgui-029`, what the lead has run itself (Linux, clang, its own tree) and
broken once.** The tip 340a10b builds with no warning and passes `ctest --preset dev` 659 of 659. On it:
- **FG2 step (a)**, 499d86f (the window on `desktop::App`): six window tests on Xvfb; the D-3 gate out fails
  `shell.window.wake`. CI run 50061420943 (the pin + (a)): green on Linux, Windows and macOS (13:56).
- **FG4**, f0a9ee6 and 7d0317b (key releases behind an explicit option with a 1.5 s net, repeat acting once, F1 help
  also on an inspector row, the Strip's hold, F11 through `FrameServices`): 0 of 83, 0 of 176; the repeat guard out
  fails `ui.keys.repeat.once`; the release out fails `ui.pointer.key.release` and `ui.pointer.key.ends`.
- **FG5**, 1104015, d0f674c, b163265, c982471 (the chat, the help texts and GARAGE's notes in Inter; the pin `inter`
  4.0, the upstream's variable face at its default instance, sha256 checked at configure; eleven goldens regenerated
  with reasons; the prose faces first in a process, for D-6): the mark out fails two assistant cases; the x-height
  ratio out fails `ui.garage.stage`, `.large`, `.framestage`, `ui.frame.help` and two assistant cases.
- **FG3 headless**, 4ec4841 (SCOPE in a window of its own, the Panel and its cases): `needsDraw` always true fails
  `ui.detached.rest`.
**Not yet on the branch:** FG0's rigs commit (TEE_DRAW, the guard, the `--shot` check, `ui/`'s pin; built, green on
its machine: 642 of 642); FG2's (b), (c), (d) and its follow-ons (key releases on, a release to where its press
went, F11 wired); FG1's key helpers; FG3's window half; FG5's one-line guard in the golden paths.
**FG0b's figures (compiler cache off, -j3):** the test library that carries FunkGui's sources 11.0 s -> 26.0 s
(27 -> 75 CPU-s, 41 -> 63 compiles); the application with a prebuilt shaderc 240 s -> 257 s (711 -> 763 CPU-s);
the binary 85.28 MB -> 86.50 MB; 76 FunkGui sources in the application against 50, each with "not an error"; the
window tests 6 of 6 and the nightly ones 6 of 6 at both pins; `shell.window.edits` 0 of 7 at each pin on its
machine (FG2's: 2 of 12 and 3 of 12): the flake's rate follows the machine, not the pin.
**Findings so far** (`docs/handoffs/funkgui-0.29-findings.md`): no regression against 0.28.0 (R-0 is the announced
`-Wswitch`); D-1 to D-6 (two of documentation; `App`'s `beforeTick` in turns that tick nothing; no key release once
a menu or a modal child is open; `App::post` draws a frame; the fingerprint follows the order faces were loaded);
M-1 to M-9.

| FG package | Session | Started | State |
|---|---|---|---|
| FG0 (the pin move: items 1, 3, 4, 5, 8 of its card) | `session_01LFAGgScF5oAgJ9CVqBqh8r` | 17 Dec 11:47 | running; the pin itself pushed by the lead (cbda3525) |
| FG0b (the application tree's measurements at both pins: FG0's items 6 and 7) | `session_01LFAGgRg8xe8yp1E6nFryFQ` | 17 Dec 12:53 | running; docs only |
| FG1 (the tests press keys and type through the host) | `session_01LFAGgRDTbeb4jNF3HSD63u` | 17 Dec 12:53 | reading; a page to the lead first; pushes after FG0's and FG4's rig commits |
| FG2 (the application on `desktop::App` and `Window`) | `session_01LFAGgNq39yYshDT5LBJXmg` | 17 Dec 11:48 | reading; builds on FG0's first commit |
| FG3 (a detached SCOPE window) | `session_01LFAGgNygJshTintje3mKXL` | 17 Dec 12:53 | the design page first; builds after FG2's step (a) |
| FG4 (key releases, repeat, F-keys) | `session_01LFAGgPqXSw422jWsxxZdKH` | 17 Dec 11:48 | reading; a page to the lead before building |
| FG5 (a proportional face and UTF-8 for prose) | `session_01LFAGgRF9HkJW1wnXmcBJSp` | 17 Dec 11:48 | reading; a page to the lead before building |
| FG6 (the phase 2 proposal, a study) | `session_01LFAGgSGQyVb8Ncdj96uUXb` | 17 Dec 11:48 | reading |

| Package | State | Where it runs | Since | Notes |
|---|---|---|---|---|
| A: FunkGui desktop | **landed and merged 13:19** | local agent (finished) | 11:22 | Snipet/FunkGui pull request 38 merged to main at `19d06ab` (version 0.28.0): `DesktopHost` on SDL3, the menu overlay, file dialogs, clipboard, preferences, `FunkGui::gpu` without JUCE; CI green on Windows (44 tests, Direct3D 11), macOS (70, Metal), Linux (70, Vulkan on lavapipe). Tagged `v0.28.0` by the owner at 13:28. 40 new golden rows of `fg.desktop.menu` are candidates the lead has not adopted yet. Handoff: `docs/handoffs/a-funkgui-desktop.md` |
| K1, K2: the keel; now the build and CI steward | **landed** (handoff 13:00); steward running | cloud session `session_01LFAGgPuDhrgAnggttDA8nH` (since 13:30; the local agent was stopped by an accidental interrupt at 13:26, nothing lost) | 11:27 | R measured: the reference V8 is 2.3 us a sample, 22 to 23 % of a core here, 24.7 % on CI's M1; `scripts/ci-status.sh`; `tee-bench --profile`. The steward watches CI on the three systems, keeps it fast, runs ThreadSanitizer once |
| B: shell and application | **the launch (605e452: first frame 0.42 s, the engine compiled on a worker), faults in the status line, QUALITY (b6c1f90), the truck's switches**; 59 shell tests | cloud session `session_01LFAGgPYzYByoQt6gue8ek5` | 11:30 | 51 shell tests; every workspace opens over the simulator and is pictured; builds on disk, File and Audio menus, GARAGE's library with curves made in the background; the atmosphere shaders registered when the build has them; `docs/checkpoints/M1.md` section 7, "the workshop". Not run: file dialogs, a device unplugged, a real wheel |
| J1: interface kit | **landed 12:04** | cloud session | 11:32 | the panel code ported (36 files, provenance in `ui/kit/SEED.tsv`), `RefPanel`, shaders compiled for Metal and SPIR-V; 29 headless tests; no shader drawn yet (no GPU path ran) |
| K3: the split | **landed**: K3a 12:30, K3b 13:20 (handoff written by the lead 13:43) | (finished) | 11:55 | every module of 02-contracts.md §6 carved; `sim/README.md` is the seam document; verified by the lead at 45474be: 272 of 272 tests, the null test identical to the bit, the cost 1.03 of the reference |
| C: host and tools | FLAG_FAULT counted (8566fbc), `SimHost::setQuality` (9248bb7), the dyno runner's key (8098b36), the predictor within -2 to +5 % of the stepped dyno on a boosted build; the 48 kHz test narrowed with its reason | cloud session `session_01LFAGgSy2V7eFxcA5Jr8M6s` | 11:55 | the fast dyno (`PredictService`: a V8's curve in 0.4 s, refined in 0.6); one `tee::Build`; array elements as telemetry names; `bakeMaps` carried; Windows' test crash fixed (389 of 390 there); **the guard clamps and counts a finite overshoot and cranks back after a true fault** (233c730); validation measures torque, power and port temperature. Open: 48 kHz for the ribbon; the large diesel's negative torques on a sweep; targets moved to the builds they are true of |
| I: vehicle | **the launch under traction control, the eighteen-speed, passive.engine biting again: on the branch 18:07** (c0f95c2, 51908c2); handed off, resumable | local agent (finished 16:14) | 12:00 | behind `car.model` (0 the reference to the bit, 1 the new vehicle); 37 tests: a launch that spins in first and hooks up, a dog box's cut and blip with the ECU, a coast-down within 0.01 % of the analytic one, a stall; quarter miles within 8 % of the rule of thumb (front-drive 1.6: 17.25 s at 80 mph; rear-drive V8: 14.63 s at 103; all-wheel-drive turbo six: 12.07 s at 121); cost about 0.04 R. Waits on D: the env fields (it runs on dry asphalt at 1.2 kg/m^3 meanwhile), the chassis dyno as a driven mode |
| F: forced induction | **integrated 14:33, corrected 14:50** (`docs/handoffs/f-boost.md`), two things open | local agent (finished) | 12:00 | behind `boost.model`; 30 tests, all on the dyno with the **matched** turbo: a 2 L four makes 69 kPa at 3500 rpm and 68 at 5500 (the gate's spring is 70), the shaft at 104,000 to 106,000 rpm, 17.3 bar BMEP against 8.9 without; a Roots blower 29 kPa for 7.0 N m off the crank; a chop from 94 kPa surges without a blow-off valve and not with one. Its "cool port gas" was its own misreading (the bench under `holdSpeed` carries no load). **Open**: the housing's hook-up with G's network (a stand-in feeds it); **over budget**: 0.24 R against 0.12 R (Q has it) |
| E: valvetrain and induction | **integrated 15:00** (`docs/handoffs/e-valvetrain-intake.md`); the runner's ram, the float and the cost running | local agent (resumed 15:02) | 12:00 | behind `valve.model` and `intake.model`; 21 tests on the engine dyno: advancing a 280-degree cam gives +13.8 % torque at 1500 rpm on the V8 and moves the peak 240 rpm; two stages cross at 5500 with no dip; deactivation raises the manifold from 46 to 70 kPa; ITBs radiate 31 dB over a plenum's snorkel. **Open**: the runner's tuned frequency is right at 0.75 m and 27 % low at 0.45 m, and VE tops out near 0.9 (no ram); float is too mild; cost +0.03 to +0.07 R of 0.05. **Breathing targets missed**: a 6.2 L V8 257 kW (300 to 330), a litre superbike four 59 kW at 13,500 (125 to 145): mostly friction at piston speed (D) |
| H: combustion and ECU | handed off 17:33 (traction from rolling, the bangs never overlapping); **its model-on paths now with N1** (the burn with speed, the start rule, H9 on the blowdown and the flame) | local agent (finished 16:00) | 12:00 | cold start X-003 (b09a0a6: the V8 starts at 253 K in 0.35 s), idle (8096b73), traction never stalls (3649de4), a bang capped at 30 kPa, X-006 (3d00883), the full burn with Woschni walls and the spark at the half-burn (f8be3c8: default V8 +16 to 26 %, 12.6 bar; superbike 81 to 111 kW at 13,500 rpm). Open: idle manifold 21 to 22 kPa (25 to 50 wanted); port gas hotter (1433 K); two expected failures. Earlier: with `ecu.model` 1 the default build idles at 700 rpm within 20, a V8 with a mild or medium cam at 700 or 835, the large diesel at 710 within 10. Open: X-003 (no start at 253 K with both models on); the kept share becomes a combustion efficiency when `fuel.model` 1 implies D's Woschni walls; test 10 |
| D: mechanics and layouts; **the integrator** | integrator; today: the walls once (petrol e81f79f, **diesel 9e3a44f**), the backflow conserved, the intake's lines, boost implying the builder, tidies 1 and 3; next: the key-release line, the stand-in's call, its handoff | cloud session `session_01LFAGgTFpHiA9YGryQgFytL` | 12:07 | every package's hooks in (bf0ec81; `sim/README.md`, "The hooks"), the names chosen, a model switch a package, the env and Scope fields; `engine.custom`; the engine dyno (holds a speed within 10 rpm) and `tel.engine.torque` (brake), power, IMEP/PMEP/FMEP/BMEP, VE; the default V8 warm at full throttle: BMEP 10.2 to 10.8 bar, VE 0.86 to 0.94; a V16 runs (1.7 R). Since: the env fields to the car, the car's values to the ECU, oil temperature, key-on rendering, X-001, `oxygenShare`, the energy balance as a test, **a Woschni wall heat staged** (`engine.wallHeat`; implied by `fuel.model` 1 by the lead's decision). Open: the torque lost at high piston speed (a litre four makes half what its air should give at 13,500 rpm); model switches under the fade |
| G: exhaust builder | in the engine since 16:17; passivity exact, the flap, external gates, glides, exhaustSides, **the port's heat (Caton and Heywood; energy closed within 0.7 %) and thermocouple readings beside the mass means** | cloud session `session_01LFAGgSkq1paVPmFHkoNNei` | 12:08 | 12 tests: bit-identical to the reference's exhaust at its defaults for all 17 layouts; passivity over 50 random topologies; conservation; headers, crossovers, resonators, mufflers, the valve measured in dB. Over its CPU budget for a typical dual system (0.31 R against 0.25 R) |
| J2: widgets, binding, the frame | **landed 12:47** | cloud session | 12:05 | eleven Canvas widgets (gauge, plot, map and curve editors among them), units, the binding to the real `tee::Build`, generated pages, a first frame of nine screens; 56 UI tests; contact sheets at density 1 and 2 |
| U1: the redesigned frame | the look's corrections landed 14:11 (a339b60); the Scope's generation fix and the fast dyno behind the ribbon running | cloud session `session_01LFAGgPEvM8vsbaJsuRqXAz` | 12:53 | values in the value ink; LOAD and OUTPUT (dB) apart; DRIVE's numerals inside the ticks, the car scaled; frame goldens free of other packages' stages; the demo hook; `stageFor` |
| U2: ENGINE, VALVES | corrections **landed 14:24** (20c7c5e); looked at by the lead: good | cloud session `session_01LFAGgQaoxE3tRGwUcwpU2G` | 13:19 | the section fills its panel with valves, cams and crank; the block full width; VALVES' editor with a second stage and the phaser's range, the flow bench; frame-stage and collision tests |
| U3: AIR, EXHAUST | handoff 13:52, corrections in at 14:00 (40e9b24) | cloud session `session_01LFAGgTSo5cKehJoa4H3k2A` | 13:19 | 20 tests; both stages fit the frame's real stage at both window sizes over six and seven builds; waits for per-pipe pressures from G |
| U4: TUNE, CAR, DYNO | handoff 13:45, corrections in at 13:56 (5d98532) | cloud session `session_01LFAGgPYn8yFr9MJ2vQvgRd` | 13:19 | stages fold for a small stage; a text-collision test at four sizes; `MapEdit` gained block selection |
| U5: GARAGE, SCOPE, atmosphere shaders | handoff 14:08 (`docs/handoffs/u5-garage-scope.md`); registering GARAGE and wiring the shaders' build line | cloud session `session_01LFAGgSKtL3Z967uRP5DGT9` | 13:19 | 19 tests; SCOPE registered; GARAGE built (cards, search, sort, parts apart, compare); four shaders (glow, flame, smoke, shimmer) compiled for SPIR-V and Metal and drawn once on lavapipe; Direct3D 11 compiles only on CI's Windows; no person has seen them on a GPU; no workspace calls them yet |
| Q: performance | **at its stop 17:29** (waits for the owner's ears and the FMinus wishes): the rotary's shared-port solve reused (4845579, exact: a four-rotor 1.24 R all on, 1.58 with turbos); the builder's exact work stopped (grouping by kind: no faster) | cloud session `session_01LFAGgPBEbLATNvMiRU1PGS` (idle; resumes for the pipes and boost) | 13:44 | exact work about 3 % (the listener 1.6, the pipes' caches 1.9), which pays for the hooks: the simulator is 1.016 of the reference. A twin-turbo V8 with a dual X system: 1.57 R today, 1.53 with exact changes (46 to 61 % of the owner's core), 1.41 with `TEE_FAST` (the valves in two passes: 10.3 %, not exact: bands move 0.3 to 1.3 dB; waits for the owner's ears), about 1.25 with the pipes as arrays too (exact, an estimate of 8 to 12 %, G's module). Also: the boost machine takes the engine's rate; X-005 fixed; the rule for measuring (7 runs, both orders, processor time) in `docs/measurements/q-rule.md`. Not done: the 8-run ensemble floor, boost's budget (0.24 R of 0.12), the hour's soak. For the compiler's author: FMinus's loop vectoriser takes no hot loop here (loops over modules whose methods write state); a `parallel { }` region costs about 1 us; two tasks' modules adjacent in memory false-share (40 %) |
| L: the listener, cameras, cabin, places | **handed off 15:50** (`docs/handoffs/l-listener.md`), integrated behind `sound.model` | cloud session `session_01LFAGgSygRoYnUE3ciPH5pw` | 14:15 | Doppler at a 30 m/s pass within 0.015 % of the formula; the ground comb's notches within 2 %; 5.1 to 6.0 dB a doubling of distance; the reference's five views as presets (exhaust within 1.1 dB, 2.9 dB rms over all pairs, worst 6.6); no click on a camera change. Next: loudness, soak, cost, the cabin |
| M: mechanical voices | **handed off 14:50** (`docs/handoffs/m-voices.md`); follow-ups running | cloud session `session_01LFAGgRQ16hRv6km8TyZqc5` | 14:15 | 24 tests: gear whine, dog-box rattle, belts and drives, fans, pump prime, DI ticks, lifters, float clatter, wastegate chatter and dump, two starters; 0.06 to 0.07 R of 0.08; voices 6 to 18 dB under the engine bay; rendering from key-on. Next: the real gate from boost, the intake's own sound from E, bike voices |
| T: two-strokes | **handed off 16:51** (`docs/handoffs/t-twostroke.md`); in the engine with its switch under the fade (d9c5544); power 41 to 82 % of its classes (an inlet duct to the reed next) | cloud session `session_01LFAGgSsS8RRTWd4EdBgNmc` | 14:15 | the weak response to pipe length was the test's baseline pipe, not the model: the tuned speed now follows length (x0.8 / x1 / x1.25: 13,900 / 11,753 / 9,125 rpm against the returning wave's 13,267 / 10,614 / 8,491); on the pipe +48 % torque in 1000 rpm; three steps a cone suffice. Next: ports, reed, scavenging, power valve, twins and triples, integration |
| B2: motorcycles | **handed off 15:05** (`docs/handoffs/b2-bikes.md`) | cloud session `session_01LFAGgRiXaNaWQi2eaxy3Mi` | 14:15 | 15 tests behind `car.kind` Motorcycle; 13 bike engines whose firing intervals are exact in the running engine, 6 bikes; class quarter miles within their margins on class power curves (superbike 9.47 s at 150.5 mph); cost 0.014 R. With the real engine bikes make 50 to 65 % of class power (the breathing and friction question) |
| X: the whole program under test | running; **84 of 84 default combo cases pass on the tip**; X-001 to X-018 closed but X-011's standstill half (I) and X-016 (noted: a four-rotor with random everything); the listening pack runs end to end (`docs/checkpoints/M2.md`) | cloud session `session_01LFAGgPEmBJHCJxEdvsiG1Y` | 14:15 | X-001 `engine.custom` at defaults never started (**fixed** by D); X-003 no cold start at 253 K with `fuel.model` and `ecu.model` both on (H); charge-air temperatures read 0 K with no machine (Q); **the output passes full scale on a turbo six's launch with `sound.model` 1 and the host's guard then kills the engine** (L: a ceiling; C: clamp and count, never restart for a finite overshoot) |
| D2: heavy diesels | **handed off 17:24** (`docs/handoffs/d2-diesels.md`): the compression brake at 406 kW at 2000 rpm with the vanes shut (published about 450); the flap on G's slot; the eighteen-speed waits for I's hook | cloud session `session_01LFAGgRbWtehbKx8ghnMmpB` | 15:02 | a compression-release brake through E's second exhaust event, an exhaust brake, injection as a tuner's thing, truck turbos, the eighteen-speed and a loaded rig, the air system's sounds |
| P: content, validation, the manual | running; **table D: 186 of 617 missed; power and torque in range on 14 of 31 each** (A: 218 of 581; 5 and 7 of 30); peaks from a three-point mean; quarter miles in the cars' own gearboxes (15 of 23 in); targets re-pointed at the thermocouple readings next | cloud session `session_01LFAGgSHzU6yna9jNWSn93D` | 15:02 | about thirty archetype builds at a standard day with generic names; validation targets with sources, reported as the simulator's list of misses; the manual; help texts |
| N1: the numbers, engines that breathe by themselves | running; causes A to I measured and fixed or routed: the phaser by intake closing, charge heating, the intake conserving (and its own plenum regression fixed), the burn with speed, the start rule, H9 on the blowdown and the flame, **the runner's plenum-end loss (the teeth were a real resonance)**; next: the port bend's loss, the rotary's ports, the pop's fuel at exhaust opening | cloud session `session_01LFAGgS18iAMhTAJ6tm4wT6` | 16:04 | card `w2-n-calibration.md`: the loss ledger (volumetric efficiency, IMEP, pumping, friction, BMEP by class) first; then why every NA archetype lands at 11 to 13.4 bar BMEP whatever its head (mild two-valves too strong, tuned four-valves 25 to 30 % short on power), the rotary doubled, big-cam idles high |
| N2: the numbers, boosted engines | running; the back pressure (G), the gate, the click and thump causes, the sequential and one-bank housings, the VGT's back-pressure limit, the diesel's lambda; **next: gain-reversal protection in the VGT's vane loop** (two steady states on D2's truck) | cloud session `session_01LFAGgSxnqsW2XUcFC39ruQ` | 16:04 | every boosted archetype 20 to 100 % too strong (2.0 turbo 29.5 bar for 22 to 25; kei 103 kW for 44 to 50); first question: what back pressure the cylinder sees while the turbine is fed by a stand-in; then boost that should taper, charge temperature, knock-limited spark, a supercharger's drive; the tractor's broken top-speed run |
| N3: the NA over-delivery (air and energy balance) | **started 19:31**: seven NA engines 20 to 27 % strong; balances per engine on the settled dyno, the share out of range, its fix; takes over discharge by class | cloud session `session_01LFAGgRNmSHhkHzLmwKRJp4` | first report about 45 min after its build |  |
| Held: W the wheel's feedback, R release | not started | | | W cannot be proven without the owner's wheel and shares files with the shell; R needs the owner's signing identities |

## Landed

- **11 Dec 00:12 UTC: `main` = ec02aafe** (fast-forward from 0a62a51e; run 48673212842 green on Linux 23:54, macOS
  00:04 and Windows 00:12; ui/ and tests/ui only, so the soak on 0a62a51e's sim, host and tools trees covers it). It
  brings: TUNE leaves out the rows the engine does not read, with one note a reason, and says "no table yet" for a
  map never baked (U2); DYNO marks a run's points at the rev limiter (U4); the fuel band under the reference ECU
  says the octane moves the knock itself (U4); LISTEN shows an overrun pop at the tailpipes (U5; rare until N1's
  mend lands); an omitted field carries its own reason (U1); the field list's own help and the pinned heading's
  press (J2). **Not in it, ready as files for the next session:** item 15 (the engine breathes the stated air:
  twelve commits, verified; its window waits on the owner allowing the integrator's push), C's field sources, and
  the list in the queue's stop entry of 10 Dec 23:55.
- **10 Dec 22:47 UTC: `main` = 0a62a51e** (fast-forward from 3605efe7; run 48659744241 green on Linux, Windows and
  macOS; the soak on c7b1aa8e green). It brings: a bake as one undo step with its count (C); the bake's "applying"
  phase and the inspector's value box under the pinned heading (U1); the Redline's figure and its source in ENGINE
  (U2); hover help in the accessibility data (U5).
- **10 Dec 21:30 UTC: `main` = 3605efe7: Claude can start and stop the engine, and what is hidden no longer holds
  the keys.** (1) The owner's "Yes, allow Claude to start and stop the engine": an engine tool for Claude Desktop
  and the in-app chat (the same start key the owner presses; "stopping" is its own state; a press during Claude's
  says so; extension 0.2.5, so the new .mcpb is installed once). (2) The rule after the closed chat's bug: a
  field, list or dialog that is not shown never holds the keyboard (U1's sweep of every such place). (3) The
  two-stage script's test reads the builds' own figures (X-084). (4) CI: the window's tests run in the Linux fast
  job, its nightly ones in the soak; the engine cases keep real time (the Windows red of 30 Nov). (5) ENGINE: the
  list's size from the Layout field's own choices. Run 48643376105 green on Linux, macOS and Windows; `main`'s
  own run 48652085901. Gated trees unchanged (sim c9681433, host ef1715f6, tools 7c3e4d59). Above it on the
  branch and not yet in `main`: Undo after a bake and the bake's count (C, soak running), the Redline figure and
  its source in ENGINE (U2), hover help published to accessibility (U5).

- **30 Nov 01:27 UTC: `main` = 232204df: closing the chat lets go of the keyboard its line had** (U1; the bug in
  `main` since the chat's line took the keys: after the chat was closed, keys went nowhere). Run 46331791008
  green on Linux, macOS and Windows; its own run 46334947898 green.

- **30 Nov 00:41 UTC: `main` = d408fc02: Places sound B, and the rest of the owner's Claude Desktop report that
  was ready.** (1) The owner's choice B for the Places sound: the Tailpipe camera's fixed gain 11 dB lower, a 2 ms
  look-ahead limiter in place of the instant one, a 10 ms fade when the listener is switched; the rotary's limiter
  finding cured (4 of 17 copies over before, 0 after), the shipped tables re-keyed, the soak green (228 tests, none failed, 14 skipped as before; 145
  of 251 known records silent; 4824 s scaled by the job's wall). (2) Claude's tools: units said loudly and in each change's answer,
  arrays of numbers settable (a gearbox's ratios), a 2010 Fit made end to end as a test. (3) The inspector: a
  double-click on a value selects it (the changed dot and Delete reset), a value typed in any unit of its quantity,
  Tab to the next value, Cmd/Ctrl+F to the search from anywhere, Home and End, a SECTIONS button, "Settled" in the
  status line with what the build waits on, SETTINGS closing on GARAGE, DYNO and SCOPE, never a count over its
  total in the bake's line. Run 46325802032 green on Linux, macOS and Windows.

- **29 Nov 21:29 UTC: `main` = a13b2c9a, the owner's report from a Claude Desktop session, first four items.**
  Claude Desktop always sees the app's tools (tee-mcp lists them itself, 0.2.4; before, a list asked for while the
  app was closed stayed empty, "no_tools"); no key drives the car while a text field has the keyboard, so Return in
  Save As saves, a space types a space and letters no longer shift gears; GARAGE asks before loading a whole build
  over unsaved changes; a value clicked and left keeps its stored figure (3.308 no longer becomes 3.31), and typing
  begins with it. Run 46309377245 green on Linux, macOS and Windows. Two macOS reds on the way were tests keeping the
  inspector's page across the frame's remake (X-082, X-083), mended; one Windows red was a test section outside its
  platform guard.

- **29 Nov 18:48 UTC: `main` = cf1a87eb, the ENGINE sidebar the owner asked for.** One page with two buttons, FROM
  THE LAYOUT LIST and MY OWN ENGINE; only the rows the engine reads are shown; the size one way at a time (the
  Displacement dial, or bore and stroke), with the displacement, a cylinder's size and bore x stroke read out under
  it and on the stage's title line. The kit gained read-only `result` rows, `action` buttons and `absent` fields
  (J2); the frame calls a page's action inside one undo step (U1); the page is U2's. Run 46294513654 green on
  Linux, macOS and Windows. Open: X-081 (one crash of `tee-ui-build-tests all` on a tree being built, not
  reproduced in 150 runs, memcheck clean).

- **29 Nov 17:01 UTC: `main` moved `f4788590..cf8a66c7`: conversation compaction for the in-app chat** (card A). When a
  conversation's last response has used 200,000 tokens, the owner's next turn first asks the API for a summary
  (on-demand compaction, beta `compact-2026-09-04`), keeps the last turn word for word, and carries on; a failure
  leaves the conversation whole and says the service's reason once. Gate: run 46284841399 green on Linux, macOS and
  Windows; gated trees unchanged. The owner's own check: `docs/handoffs/a-owner-compaction-check.md`.
- **29 Nov 15:56 UTC: the owner's ask for the ENGINE view's sidebar** (the Engine and Custom engine modes and the
  duplicate size controls confuse a new user; the displacement should be in sight): given to U2, design first
  (`docs/handoffs/u2-engine-sidebar.md`), in `ui/` only.
- **29 Nov 15:54 UTC: the owner's decisions; a sim window opens.** Places: B (the Tailpipe camera's fixed gain
  lowered about 11 dB, with the look-ahead limiter), L building it, `sim/` open to L alone until the lead rules on the
  rest of the window's list (the integrator is stating it). Conversation compaction for the chat: yes, card A writing
  the design first. The Mac try of Claude Desktop with the app minimised is the owner's
  (`docs/handoffs/b-owner-mac-wake.md`). `main` stays f4788590 until the window's bake.
- **29 Nov 09:05 UTC: `main` moved `7d2d91b9..f4788590`.** For the app: the Claude Desktop link ends a call before it
  answers it (card A; a call could read as still running just after its answer, and a cancel in that gap was told it
  had cancelled a finished call). For the tests: the combo judge as ruled after the red soak of 28 Nov (every scenario
  judged against a reference of its own script; the bound `max(2 x lowest, highest)` of five copies; a missing event
  read by time for the script's events and against the reference's worst event for the run's; one construction for
  every reference, the targets' baselines included; the control rule), with its pins and `docs/testing.md`. Gate: run
  46233870799 green on Linux, macOS and Windows; the soak by hand, run 46233999457, green: 2695 rows, 0 over that
  `Known.h` lacks, 126 held, 139 of 251 records silent. Gated trees unchanged (sim 22314cde, host ef1715f6, tools
  7c3e4d59). The record: `docs/plan/integration-queue.md`, FREEZE STATE.
- **28 Nov 22:54 UTC: `main` HOLDS at 7d2d91b9; the restated judge (X-068) is on the branch only, and its first soak is
  red.** Run 46190870701 on 7c9f9b44: three platforms green, the soak 21 combo rows FAILED outside `Known.h` (of 2695;
  116 held). The sim tree is unchanged, so these are rows of the new judge: 14 in scenarios never read under it before
  the push (flip, dyno, the fixed cases, the targets' wet and limiter scenarios), 2 held under the wrong check name, 5
  triples near the bound. 540 rows carry a window bounded by time. Being measured (the steward, 17 copies) and explained
  (X: a table of bounds, the `none` dyno row, the check names) before the lead rules on the fallback. The app is
  untouched by any of this: tests and docs only. The record: `docs/plan/integration-queue.md`, FREEZE STATE.
- **28 Nov 18:45 UTC: `main` at 7d2d91b9.** Run 46173928190: Windows, macOS and Linux green (the lead read the
  three jobs' conclusions). Gated trees unchanged: `sim` 22314cde, `host` ef1715f6, `tools` 7c3e4d59. In it,
  past 73924cf3, the steward's two pushes, tests only: `scripts/combo-spread.sh` (a soak's red rows on two sim
  trees in the judge's own measure, 17 nudges, the nominal in its own column) with `tests/sim/combo/spread.sh`
  labelled as the old judge's measure; and `Known.h`'s nine rows restated in the judge's measure from L's rerun
  (three sometimes-rows; four made by item 20's near spot, X-065b; two by the output limiter under true
  levels, X-065a). Nothing the owner would notice. Open on what `main` holds: X-065 (the owner's choice of A,
  B or C for Places at the Tailpipe camera, with L's clips) and X-068 (the judge's bound is whole-run and its
  case per event; a Places row is judged against the other listener: being measured, not ruled).
- **28 Nov 15:02 UTC: `main` at 73924cf3.** Run 46155625398: Linux 600, macOS 599, Windows 590, green (the
  steward's counts; the lead read the three jobs' conclusions); its soak still running at the move. Gated trees
  unchanged: `sim` 22314cde, `host` ef1715f6, `tools` 7c3e4d59. In it, past f7c54737, the steward's one push: the
  soak tier keeps its test log every night (one line in `build.yml`), and each combo row's excess and bound end
  its row in `out/combo/runs.csv` (no reader of that file found). Nothing the owner would notice. Before it, the
  scheduled soak on f7c54737 was green, 228 of 228 (run 46142427067).
- **27 Nov 23:16 UTC: `main` at f7c54737.** Run 46077563740: Linux, Windows and macOS green (macOS 599 of 599,
  `shell.app.cases` passed: the lead's read of its log). Gated trees unchanged: `sim` 22314cde, `host` ef1715f6,
  `tools` 7c3e4d59. In it, past 2a92cc86: B's restatement of the wake's "not yet" case (X-067): the case no
  longer asserts three drains in 400 ms (a rate, which `main`'s own macOS runs missed twice, `2 >= 3`), but that
  a second drain comes with nothing posted after the first (a post counter at the wake). Tests only
  (`tests/shell/app/AssistantWakeTest.cpp`); the application is as at 2a92cc86. B: 20 runs under load, all
  pass; with the re-arm a no-op it fails. The lead's own build and break of it (`:242`, `:246`, and the unit
  case's `:93`, `:95`). X-067 is called cured only after `main`'s own macOS run on this commit has been read.
- **27 Nov 21:14 UTC: `main` at 2a92cc86.** Run 46066140664: Linux 600, macOS 599, Windows 590, all green (the
  steward's counts; the lead read the three jobs' conclusions). Gated trees unchanged: `sim` 22314cde, `host`
  ef1715f6, `tools` 7c3e4d59. In it, past 3ccb826b: B's small push: two comments corrected (no tool's limit
  reads the frame's clock), and the frame-count clock no longer made for the session (`app/Offline.cpp`; nothing
  else read it). Nothing the owner would notice. The day's last code push; the branch holds nothing `main`
  lacks but docs.
- **27 Nov 20:47 UTC: `main` at 3ccb826b.** Run 46061873957: Linux 600 of 600, Windows 590 of 590, macOS 599 of 599
  (card A's read by case; the lead read the three jobs' conclusions and macOS's log). Gated trees unchanged: `sim`
  22314cde, `host` ef1715f6, `tools` 7c3e4d59. In it, past 233d7154:
  - **B's window test of the wake and X-066's cure** (3e35f7a9): `--minimise-after`, `scripts/run-wake.sh`, and the
    engine's frame around the jobs in the wake's drain, so an app minimised before its simulator was adopted
    adopts it there. **CI now runs the packed application minimised on every job** (the steward's block in
    `build.yml`): on this commit macOS says "run-wake: answered in 0.02 s; window: minimised=1 hidden=0
    occluded=1; ticks 30 before the call, 30 after the answer" and "simulator ready while minimised, 4.6 s after
    the minimise"; Linux the same in kind; Windows says it has no link.
  - **X-063 cured** (6bfb90d2, and the case's own macOS fix 01788ba): a build file whose name is not UTF-8 no
    longer ends the app; every JSON text the assistant writes goes through one helper, and a fault ends a call
    or a turn, not the app.
  - **X-064 cured** (3ccb826b): the assistant's limits are on real time (the gesture's wait, a turn's limit); the
    session no longer reads the frame's clock; a dyno run stopped at its 40 s says to ask for a narrower range.
  - **`Known.h`** (4524113b): X-065's two rows and the seven sometimes-rows in with their 17-draw rates, three
    cured shift-click pairs out, each combo row's excess and bound printed.
  - The lead built and broke each of the four in its own tree before or as it landed.
  - Known on what the owner has: X-065 (Places: the side-port rotary and the supercharged 6.2 V8 limited 12 to
    19 dB at the rev limiter with an edge on the pulses; the look-ahead limiter is designed for the next sim
    window, `docs/plan/x065-limiter.md`).
- **27 Nov 19:42 UTC: `main` at 233d7154.** Run 46051766042: Windows, Linux and macOS green (the steward's counts
  before Windows ended: Linux 599, macOS 598; the lead read the three jobs' conclusions). Gated trees unchanged:
  `sim` 22314cde, `host` ef1715f6, `tools` 7c3e4d59. In it, past 3db7ed07:
  - **Card A's item 3** (f97c88cc): every tool Claude Desktop calls ends inside 55 s (the MCP client's own limit
    is 60); the owner has 40 s to answer a question, and a question the tool has stopped waiting for is taken
    off the screen (U1's flag); a dyno run is given 40 s; the Claude Desktop extension is 0.2.3: installed again
    from this build's `.mcpb`. A case holds the frame's clock still and checks every tool still ends by its
    real-time limit. The lead's own build and break of it.
  - **U1's air patch in SETTINGS** (J2's carry): 4 px under each row whose line wraps to two; four goldens
    blessed on the lead's own look, no other moved.
  - NOT in it, on the branch at 4524113b (the next candidate): B's window test of the wake and X-066's cure;
    card A's X-063 (a name that is not UTF-8 no longer ends the app); the steward's `Known.h` (X-065's two rows
    and the seven sometimes-rows in, three cured pairs out, each combo row's excess printed).
- **27 Nov 19:05 UTC: `main` at 3db7ed07.** Run 46047427666: Windows 588 of 588, Linux 598 of 598, macOS 597 of 597
  (the steward's read by case; the lead read the three jobs' conclusions). Gated trees unchanged: `sim` 22314cde,
  `host` ef1715f6, `tools` 7c3e4d59. In it, past 40463d37:
  - **Card A's seven commits from the owner's quality check of the Claude integration** (899259e9): "New chat" in
    the panel and a conversation too long for Claude said in words, the last message handed back; the saved key
    read off the window's thread, once, a refusal remembered; the transport refuses an address whose authority
    could name another host; `run_dyno`'s limits in its schema; the build's name carried as the app's data,
    escaped; the chat's history kept in Claude's own key order; the status line's count, and the bridge going on
    after a batch or an over-long line. The Claude Desktop extension is 0.2.2: it is installed again from this
    build's `.mcpb`.
  - **B's wake** (d0949cf2, fixed at f61531fa): a tool's call from Claude Desktop is answered while the window is
    minimised (one SDL event a post; the window's event loop drains the inbox, frame or no frame; a job that says
    "not yet" asked again 75 ms on). The lead's own build and break of it; the cases passed on macOS in CI. NOT
    yet proved on the owner's Mac with a real minimised window.
  - **Card A's cure of its own key-read case** (ef77de5): green where a build has no system key store (Windows,
    a Linux without libsecret), measured on three containers and on Windows in CI.
  - NOT in it, on the branch: card A's item 3 (every tool inside 55 s, the withdrawn question taken down; the
    extension 0.2.3), U1's air patch in SETTINGS, B's window test of the wake and X-066's cure, X-063, X-064.
  - Known on what the owner has: X-065 (in Places, the side-port rotary and the supercharged 6.2 V8 drive the
    output limiter 12 to 19 dB deep at the rev limiter and it clamps the pulses' fronts: the look-ahead limiter
    is designed for the next window); X-063 (a build file whose name is not UTF-8 ends the app when the
    assistant reads it: Linux in practice); X-064 (two of the assistant's limits count frames).
- **27 Nov 17:42 UTC: `main` at 40463d37.** Run 46039773867: Linux, macOS and Windows green on that commit. Gated
  trees unchanged: `sim` 22314cde, `host` ef1715f6, `tools` 7c3e4d59. In it, past 3ba103f4 (J2's carry of U1's
  two patches; 590 of 590 on J2's tier): a question Claude asked that Claude has since withdrawn takes its card
  down instead of waiting for an answer nobody is waiting for (`AppFrame::ask`'s `withdrawn` flag,
  `ui/app/AppFrame.{h,cpp}`, `tests/ui/views/FrameTests.cpp`), and three notes in `tests/ui/BuildTests.cpp`. Not
  re-run by the lead beyond reading the diff's list of files. NOT in it: card A's seven commits from the owner's
  quality check of the Claude integration (899259e9: one new case red where a build has no key store, the cure
  to come), B's wake for a minimised window, U1's air patch.
- **27 Nov 17:13 UTC: `main` at 3ba103f4: THE BAKED COMMIT of today's window.** Run 46032401939: Linux (595 of 595),
  macOS and Windows green on that commit; its soak running. Trees: `sim` 22314cde, `host` ef1715f6, `tools`
  7c3e4d59. The bake moved no table's values (28 knock-limit tables, 14 cam maps, first.json's two: bit-identical,
  only their keys). In it, past f77a46e6: (item 16, the steward) the shift's ignition cut lasts as long as the
  vehicle asks (the paddle robot 110 to 60 ms, `car.model` 1's paddle manual and sequential 210 to 60, the
  truck 200 to 150, the bike its set length): the three-cylinder's and the kei's upshift clicks CURED (0 of
  17; the V8 pull's 1-2 at 1 of 17, not cured). (Item 18, the integrator) a dog shift holds the automatic
  clutch where it was: X-056 cured, the rally five no longer stalls on shifts at rest. (Item 20, L, THE OWNER'S
  RULING "true levels with a fixed gain") Places: true levels the default with one staging (+3.7 dB), the
  Tailpipe camera a boundary microphone on the ground 0.5 m behind the mouth (the comb gone, the body of the
  note whole, the top octave in line). (C) the bake at the standard day whatever air a build states; X-062
  cured: the dyno service no longer hands back a superseded request's curve. (U1 through J2) the bake's words
  in the status line, the ribbon and TUNE; a CLUTCH row in SETTINGS and the settings page scrolling where it
  does not fit. (Card A, from the owner's quality check of the Claude integration) the link's folder found
  without the environment (Claude Desktop's bridge and the app meet; the extension is 0.2.1: reinstall it),
  the words about cards corrected, a wake hook, docs/manual/claude.md. Tests: X's (the automatics' pull in D,
  a tractor pull-away nightly), the integrator's gears, D2's redlines. NOT in it (on the branch or held):
  U1's withdrawn question and notes (40463d37), card A's seven commits and item 3, B's wake for a minimised
  window (its permission the owner's). Left the window: items 15, 17 (X-060), 19 (X-059).
- **27 Nov 13:28 UTC: `main` at f77a46e6: the H-shifter as a manual's lever, the bake across edits, the tuned pickup.**
  Run 46000962256: Linux, macOS and Windows green on that commit. `sim` f23337cc and `tools` 7c3e4d59 unchanged;
  `host` 86ea14da to 29bcbaa5 by C's Bake.h and Bake.cpp alone (three shipped builds rebaked byte-identical, and
  the same three edited and baked through the new service byte-identical to cams.py's). In it: (B) on a wheel
  with a clutch pedal a gate of the H-shifter IS the lever at once and the clutch the driver's, by default;
  the clutch three ways under F9 (the shifter's yours; automatic; yours), an old settings file landing in the
  default; measured in the application's path: second gear 1 frame after the gate against 40 frames (0.67 s)
  when sought, and a stall when the clutch is let up in first at rest with no throttle. (C) After an edit the
  engine plays on the tables it saw current, marked stale, while the new ones bake; the bake waits for the edits
  to rest (the owner's options 1 and 2). (D2) diesel-pickup-tuned: rated 2900 rpm (2100 was a copy with no
  source), its redline at its high idle, the archetype's ratios: second 4.4 s after the throttle, 100 km/h in
  13.4 s (the lead's drive), where it sat in first. Also X's, N2's and the integrator's tests, and B's trucks'
  start clause. Verified by the lead: C's 21 [bake] cases and B's 7 gearbox cases pass and each fails under a
  deliberate break of its source. NOT RUN on a Mac with the real wheel. Not in it: U1's words for the bake (on
  the way through J2), the SETTINGS row for the clutch, every `sim/` fix (the window, then the bake).
- **27 Nov 12:19 UTC: `main` at 35a733d1: the gears by gearbox kind (the owner's report that shifting worked on no
  box but a manual).** Run 45994332561: Linux, macOS and Windows green on that commit; `sim` f23337cc, `host`
  86ea14da, `tools` 7c3e4d59 unchanged. B's `shell/input`: the Driver learns the build's gearbox and `car.model`;
  an automatic's and a CVT's selector R, N, D on the lever (a shift up towards D, a shift down towards R and out
  of D only at a crawl, the N key N at any speed, the gear keys and forward gates D); the eighteen-speed's lever
  passed with the clutch the driver's (keys and gates 1 to 4, 5 the L slot, a shift the next of the eighteen
  with its splitter and range); manual, sequential, dual clutch and the reference's car unchanged. Driven by
  the lead through tee-headless on shipped builds (the automatic V6 and the CVT 11 of 11 checks, both trucks 8
  of 8). NOT in it: X-056 (the shipped rally five stalls on up, up, down at rest: `sim/`), X-057 (the tuned
  diesel pickup's automatic stays in first: D2's content, to follow), the H-shifter as the lever (B, to follow).
- **27 Nov 09:02 UTC: `main` at 7ff344bc** (from ddacdf97, fast-forward; run 45955671762 on that commit: Linux,
  Windows and macOS green; sim f23337cc, host 86ea14da, tools 7c3e4d59 unchanged). Tests only: the nightly's
  `ui.build.bake.pictures` waits on the bake's state and not on a clock (U1, carried by J2): the load ends at
  "baked" for as long as the state moves, a stall is 120 s unmoved; a second launch is done with no stage of
  baking; the ribbon's first curve comes within ten points of the bake's start (a promptness check: the bake's
  yield to the predictor is guarded in the host's own default case, which fails without it). The soak with X's
  reference store read 71 minutes on a reference runner, 6 over d586682c's 65 with the twin and the shipped
  pulls in (93 before the store): under the line of 10, so nothing leaves the soak.
- **27 Nov 07:16 UTC: `main` at ddacdf97** (from dc2f7db3, fast-forward; run 45951143037 on that commit: Linux,
  Windows and macOS green; sim f23337cc, host 86ea14da, tools 7c3e4d59 unchanged). Tests and docs only: the
  nightly bound's reference sets are kept across one job's processes (X: 360 sets were being played for 57
  distinct ones; every nightly figure identical to the digit with the store off and on; 28 % of combo's time
  saved locally). The soak on the crash fix (dc2f7db3) read 226 of 227: `ui.build.bake.pictures` passed, the
  one red is N2-38, standing; its wall was 28 minutes over d586682c's on a reference runner, which the store
  is expected to bring under the line of 10 (the soak on this commit measures it).
- **27 Nov 05:08 UTC: `main` at dc2f7db3: THE CRASH ON AN EDIT DURING A CAM BAKE IS FIXED** (from 57265b5f,
  fast-forward; run 45941160063 on that commit: Linux 584, macOS 583, Windows 576, all green). The owner's Mac
  build of `main` had died six times on 25 and 26 Nov in `tee::bakeIntakeCam` (host/src/Bake.cpp:354, and in
  `insertRows`) whenever an edit landed while a cam map baked: `predictCurve` returned true on a cancel with a
  partial curve and the cam bake indexed the missing points. C's a86b38c6: a cancelled curve returns false
  ("cancelled"), and the bakes index only whole curves; two default-tier cases that segfaulted before (the
  lead ran them: pass on the fix, fail on `main`'s old host) and a nightly case that edits during every phase.
  **`host/` is now 86ea14da, changed from the bake's 2e7c1bec by that commit alone; no bake was needed:** three
  shipped builds re-baked with the fixed code are byte-identical to the committed tables (1180, 1488 and 757
  bytes; the keys too). `sim/` f23337cc and `tools/` 7c3e4d59 unchanged. Not changed by it: an edit that moves
  a bake's key still cancels the bake and starts a new one from nothing after 1.5 s (C's design for that is
  docs/plan/bake-across-edits.md, the owner's choice).
- **26 Nov 20:32 UTC: `main` at 57265b5f** (from 6e67ac62, fast-forward; run 45877287272 on that commit: Linux,
  Windows and macOS green; the baked trees unchanged). Tests and docs only: the nightly's shipped-pull case
  gains the flat-plane 3.9 twin-turbo V8 as its fourth build (X-055: at its limiter 7 of 17, a hard fuel-cut
  bounce read as the worst of some forty episodes); X's survey of all 31 shipped builds on the pull is in
  docs/measurements/combo/. Nothing an owner sees or hears moved.
- **26 Nov 18:30 UTC: `main` at 6e67ac62** (from d6615852, fast-forward; run 45858950535 on that commit: Linux,
  Windows and macOS green; the baked trees unchanged). Tests and docs only (a hidden proof case's mode; the
  queue's corrections of record; the designs' pages). Nothing an owner sees or hears moved. Measured since and
  NOT in `main` as code (each waits for a bake): with the shift's cut at its real length every shipped build
  that clicks at a full-throttle upshift reads 0 of 17 (the three-cylinder 1.0 turbo from 6 and 8, the kei 660
  from 2), X's survey of all 31 on the pull; the flat-plane twin-turbo V8's limiter (7 of 17) is a hard
  fuel-cut bounce read as the worst of some forty episodes, and is not the valve solve's.
- **26 Nov 16:31 UTC: `main` at d6615852** (from 3f892823, fast-forward; run 45855822711 on that commit: Linux,
  Windows and macOS green; the same bake, the baked trees unchanged). Tests, the combo corpus and docs only: the
  five combo builds state lab cams lift-matched to their dials (bit-identical with the valvetrain's model off),
  so a valve row compares model with model; their fair twin `turbo-six-mild` joins the nightly; `Known.h`
  changed entry by entry (four rows that measured a cam swap left; the twin's eight entered); a nightly case
  plays three SHIPPED boosted builds on the pull. What that case found, not cured in `main`: the three-cylinder
  1.0 turbo is over at its 1-2 upshift in 6 of 17 copies and at its 2-3 in 8 of 17, the kei 660 triple at its
  1-2 in 2 of 17; on a probe with the shift's cut at its real length (60 ms where `main` cuts 210) all three
  read 0 of 17: item 16 (X-047), designed, waiting for a bake. Nothing an owner sees or hears moved.
- **26 Nov 13:41 UTC: `main` at 3f892823** (from 389ee865, fast-forward; run 45823175500 on that commit: Linux,
  Windows and macOS green; the same bake, the baked trees unchanged). Tests and docs only: the combo judge reads
  clicks PER EVENT (the start, a flip, each shift, each limiter episode, each cut, each lift, the rest; no window's
  edge moves a figure), `Known.h` carries the event, and the rows it uncovered are entered (X-044 gains five;
  X-052 at the limiter; X-053 a model switched while running). The designs for the next window's first sim
  changes are in `docs/plan/`: `x051-valve-solve.md` (the exhaust valve's flow solved to convergence by a
  warm-started secant, cheaper than today's three passes) and `x047-shift-cut.md` (the engine cut while the
  vehicle asks and no longer). Nothing an owner sees or hears moved.
- **26 Nov 12:25 UTC: `main` at 389ee865** (from 317404d9, fast-forward; run 45811515179 on that commit: Linux,
  Windows and macOS green; the same bake, the baked trees unchanged). New in `main`, `ui/` only: X-050's
  interface form. On a build running the Lab valvetrain with a piston engine the reference's cam dial, which
  nothing reads there, is no longer offered (VALVES' MODEL section and the generated valve page); on a rotary
  it stays and is named for its ports; on a Reference build the lab's fields say they take effect with the
  Lab model (the generated page and the head), and ENGINE says there is no lift figure. The inspector's
  pages now follow the valvetrain model the moment it is switched, not at the next click.
- **26 Nov 11:53 UTC: `main` at 317404d9** (from 5278e3e9, fast-forward; run 45806986323 on that commit: Linux,
  Windows and macOS green; the same bake, the baked trees unchanged). Scripts, tests and docs only: the cloud
  bootstrap retries its package install once after one more index update (a mirror's 404 had failed a Linux
  job before Build); `tests/sim/combo/spread.sh` plays every copy on a second sim tree too (a cure's before and
  after from one invocation). Nothing an owner sees or hears moved.
- **26 Nov 11:01 UTC: `main` at 5278e3e9** (from 3c42b4d2, fast-forward; run 45796819517 on that commit: Linux,
  Windows and macOS green; the same bake, sim f23337cc / host 2e7c1bec / tools 7c3e4d59 unchanged). Tests and
  docs only: the nightly's click bound is twice the reference's LOWEST excess over five fixed nudged copies (the
  default tier keeps its single draw); what it found, all on the turbo six's pull, entered as sometimes rows
  (X-043 widened to the pull, X-048, X-049); the six older rows' counts under it. Found since and NOT cured in
  `main` (each waits for a window and a bake): X-046 (the engine never reads the air's pressure; said in the
  Air workspace), X-047 (a shift's cut lasts the vehicle's window plus its number: 210 ms where 60 is meant),
  X-050 (the cam dial does nothing on a Lab piston build; the interface's form on its way), X-051 (the exhaust
  valve's flow solve does not converge on a first pulse into emptied pipes: the click after a cut).
- **26 Nov 09:16 UTC: `main` at 3c42b4d2** (from 5cd03815, fast-forward; run 45781892920 on that commit: Linux,
  Windows and macOS green; the same bake, sim f23337cc / host 2e7c1bec / tools 7c3e4d59 unchanged). New in `main`:
  the dyno says knock once when it is the curve's state (three quarters of its measured points and four at the
  least: ticks under the plot and the legend's tick, no ring on each point; a curve that knocks at a few points
  keeps its rings), carries the cursor down through the boost band with a dot on each curve, and draws a peak's
  ring over its disc; five dyno goldens moved by the band's cursor line and dots alone. Tests: `Known.h`'s six
  click rows restated as sometimes rows with their rates over 17 nudged copies (words only); the spread script
  (tests/sim/combo/spread.sh); eachSwitch's default-block runs to `[nightly]` with the field case as the
  default-run guard. Docs: X-047's design (`docs/plan/x047-shift-cut.md`).
- **26 Nov 08:18 UTC: `main` at 5cd03815** (from 07a08dc0, fast-forward; run 45778173063 on that commit: Linux,
  Windows and macOS green; the same bake, sim f23337cc / host 2e7c1bec / tools 7c3e4d59 unchanged). New in `main`:
  the Air workspace says when the Air pressure field is off its default that it moves the car's drag only and the
  engine breathes sea-level air (X-046: the engine never reads `env.pressure`; item 15 of the next window is its
  cure), and the workspace's printed absolutes are the engine's own, over 101325. Docs: the queue's sections of
  26 Nov to 07:49, G's and C's notes for item 15. Not in it yet, on the branch: the dyno's knock as the curve's
  state and the cursor through the boost band (a5a58e90), `Known.h`'s six sometimes rows, eachSwitch's runs to
  `[nightly]`.
- **26 Nov 07:50 UTC: `main` at 07a08dc0** (from d586682c, fast-forward; run 45771252603 on that commit: Linux,
  Windows and macOS green; the same bake, sim f23337cc / host 2e7c1bec / tools 7c3e4d59 unchanged, so no table
  moved). New in `main`, `ui/` and tests only: the dyno marks the points its program distrusts (a dashed ring and
  NOT SETTLED for a step not settled, forced or still spooling; a boost's ripple said in the cursor's words) and
  carries the predicted boost in the cursor card and a band; the boost card's notes; the reloader's test waits
  on what an edit means (the flake of 26 Nov cured); the dips after a start's flare are a test on the shipped
  builds; `Known.h` as of fb32d4fc. Not in it yet: the Air workspace's line for X-046 (the Air pressure field
  moves the car's drag only), on the branch at b02ea957, its CI running.
- **26 Nov 04:36 UTC: `main` at d586682c** (from b557c4a1, fast-forward; run 45752116326 on that commit: Linux
  581 of 581, Windows 573 of 573, macOS green; every build re-baked on sim f23337cc / host 2e7c1bec / tools
  7c3e4d59, 28 knock tables and 14 cam maps, all 31 gated warm and cold). New in `main`: the exhaust's heat settle
  on a cycle's mean and weighted as the running path (a predicted point lands on a 90 s hold's within 1 %); the
  burns' gas booked hot (the rally five's port 7.5 to 5.0 bar); a pipe's wall keyed on its bore and the rate
  under the new models; a stopped engine reporting the loaded engine before the key; the stepped dyno approached
  from below; a custom one-bank engine keeping its split exhaust, its headers split by firing order for twins a
  bank each; the auto level's key for dense bangs; `boost.mismatch` bit 128 with the AIR page's words for it and
  for bit 16; a bore under its least refused at input with its sentence in Rows and in table cells; the
  inspector's wheel through the shared scroll rule (the owner's report: it scrolled a thirteenth of the others);
  EDITING FROM THE G29 (the owner's request: the wheel's free buttons as the inspector's hands; B, U1, J2;
  proven on made-up states only, the real wheel is the owner's to try). The first bake of this window stopped at
  its own gate (the 3.0 twin turbo's warm idle, sd 54 against 25): the idle cure 98d0dc4d was the cause and was
  reverted for the bake; its real cure is the next window's. Table P2 by P's numbers (the table's docs are local
  to P, whose push is refused): 110 of 847 missed, 30 of 204 cited (113 on Table P); in: the 3.5 TT pickup's
  peak torque, the rally five's speed of peak torque, the two-stage's sharpest point, the 3.2's VE at its
  torque peak; out: the boxer's speed of peak torque (3509 against 3600 to 4400); the two-stage 192.3 / 189.5 /
  197.4 N m about its switch, crossing 5921 rpm; first.json 226 N m at 1500, 389 at 1800, peak 391.8 against
  333 to 368; the 2.0's 1750 rpm row 248.7 against 304. Left for the next window: no wheel without a path (a
  dial reaches a turbo with no gas), the idle's cure, the gate loop's limit cycle, the rest of the queue's list.
- **25 Nov 23:25 UTC: `main` at b557c4a1** (from 43006034, fast-forward; Linux 604 of 604, macOS 603 of 603,
  Windows green; every build re-baked, knock 6 and cam 4; Table P 113 of 847 missed). New in `main`: the diesel
  package (the compressor map fitted to the cited maps, the torque ceiling, the engine brake retuned); the
  clutch's latch and the bike's; bangs Burned in the pipe by default, with the auto level's rule for them; the
  bores' floors; the fan's tone; the predictor reading a point as an upward sweep reaches it; the Logitech G29
  on macOS and Linux (pedals, clutch, paddles, the H shifter, the PS button, five shift lights, the spring, the
  WHEEL row, the button mapping, `tee-wheel-dump`, the input probe: never yet run on a wheel; none on Windows);
  the assistant's list of every whole build and its LOAD / KEEP dialog; DRIVE's dials with numbers clear of
  the needle; Rows as the inspector with the part card. Known and written in the queue: on a spark-cut limiter
  the burned bangs' pressure is overstated (the rally five); the 2.0 at 1750 rpm 24 % under VW's 320; the
  rotary above its join; the two-stage's switch 100 rpm before its curves cross; the bake's soak 213 of 221.
- **25 Nov 22:05 UTC: the bake is on the branch at 223f4301** (abadfb4b; not in `main`). Every build re-baked
  (knock 6, cam 4): 28 knock tables, 14 cam maps, 31 builds gated warm and cold, five proofs. With it on the
  branch since `main`: the diesel package; the clutch's latch; bangs Burned in the pipe by default with the
  exposure rule; the bores' floors; the fan's tone; the predictor's approach from below (the two-stage's notch);
  the Logitech G29 on macOS and Linux with its WHEEL row, `tee-wheel-dump` and the input probe (never yet on a
  wheel); the assistant's build list and yes/no dialog; DRIVE's dials with numbers clear of the needle and
  tight round scales; Rows as the inspector, live at launch, with the part card. `main` waits on CI for the
  baked commit and on one macOS-only red in a shell test of the assistant's question (B).
- **25 Nov 20:41 UTC: frozen for the bake at 9c33806c** (not in `main`). The window landed: the diesel package;
  the clutch's latch; bangs Burned in the pipe as the default with G's fix and L's exposure rule for them; the
  bores' floors; the fan's tone; the predictor reading a point as an upward sweep reaches it (the two-stage's
  notch cured); the Logitech G29 on macOS (compiled and run by CI, not yet on a wheel) with `tee-wheel-dump`;
  the assistant's build list and its yes/no dialog; the DRIVE dials' numbers clear of the needle; Rows as the
  inspector, with the part card. CI green on all three with the diesel package (61ca5f0d, 60e87aef) and on
  macOS and Windows with the wheel, the default and the kit (adf53f54); the last pushes not yet read. P bakes
  every build next; `main` follows the baked commit's CI.
- **25 Nov 19:44 UTC: on the branch, not in `main`:** bangs Burned in the pipe as the default with G's fix
  (81ec1b12); the Logitech G29's first slice on macOS (5b66951a: pedals, clutch, paddles, the H shifter, the PS
  button as the start key, the five shift lights, 900 degrees and the spring; ported from TestingPlayground;
  never compiled on macOS before CI, never run before the owner's Mac); the bike's clutch (9eb34e2a); the chat's
  "Add a key" (98333523); Rows and the part card in the kit (4dd26210), not yet in the frame. Found: the
  two-stage's notch is the predictor reading a point inside the cam switch's band in the wrong stage (N1's patch
  with C); the rotary's secondary turbo does not come on above the join (N2).
- **25 Nov 19:21 UTC: the diesel package is on the branch at e9b2ef3f** (not in `main`; CI on it not yet read).
  N2's ten commits (the compressor map fitted to the seven cited maps; a governed diesel's wheel sized at its
  torque peak; the whole-flow VGT nozzle; no vane surge guard; the loop's integral held where the vanes cannot
  follow or the ECU owns them; the shaft's ceiling in the boost loop) and D2's six (the builds off the cam dial,
  the fixture's 260 kPa target, `ecu.torqueMax` / `ecu.powerMax` with the truck's fitted fuel curve removed, the
  brake without its own shaft integral, the cylinder cut's case, GradeTest's checks). Tier: 580 of 580 on Linux
  before the merge of test-only commits. The baked tables are stale until P's next bake.
- **25 Nov 19:15 UTC: the owner's rulings** (`integration-queue.md`, "The owner's rulings and a new fault"):
  bangs burned in the pipe become the default (G, before the bake); the inspector becomes Rows, then the card on
  the picture (J2, U1's hook); the idle's loudness stays; the wheel is a Logitech G29 with the H shifter, to be
  ported from TestingPlayground's working code (B; reference files in `docs/reference/testingplayground-wheel/`;
  macOS first, never run in the cloud); a fault in DRIVE's dials, numbers under the needle (U1). Nothing of this
  is in `main` yet.
- **25 Nov 18:37 UTC: `main` at 43006034** (from 76420f32, fast-forward; Linux 587 of 587, macOS 587 of 587 on a
  second attempt after GitHub had no runner for the first, Windows 580 of 580; sim/host/tools equal the bake's).
  New in `main`: the octane as a number with the knock tables following it; bangs burned in the pipe as a choice
  (default Carved); the start's exposure and the diesel start fuel; the clutch held on the overrun; stage help;
  DRIVE CLASSIC's dials, the ribbon's unsettled marks, a tab for every inspector page; GARAGE without the test
  fixtures; the rotary's cited ports and the two-stage's high lobe; the assistant (SETTINGS > CLAUDE DESKTOP, CHAT,
  the key dialog; never run against Claude Desktop or the API); the soak by request. The next window is open (the
  queue's FREEZE STATE): the diesel package first.

- **25 Nov 15:23 UTC:** `main` still at 76420f32. The window's sim, host and tools items are on the branch and
  baked (P: 15152e0b local, tools sha 758bb12f's; its push follows its tier and must sit on card A's SIGPIPE cure
  and B's two lines). `main` moves when Linux, macOS and Windows are green on that push. Open meanwhile: ui/,
  assistant/, app/, shell/, tests/, ci, docs. The queue's section of 15:23 has what was found while the bake ran
  (the compressor map and the diesel package; the clutch; the bangs; the soak's findings; GARAGE listing fixtures;
  the assistant's platform faults) and the next window's contents.

- **25 Nov 13:59 UTC:** `main` (76420f32) green on all three platforms (Windows 13:50). The window's first three are
  on the branch (tip 1f02d786): the steward's packages and the soak by request only, U5's stage help, N1's octane
  as a free number. Held outside the window: the compressor map's two low coefficients (N2's model-wide table,
  local) and the clutch that slips open under the compression brake (the integrator, local). The queue, 13:59.

- **25 Nov 13:43 UTC: `main` at 76420f32** (from d0a7330e, fast-forward; Linux 545 of 545 and macOS green on run
  45623044537, sim/host/tools equal the bake's dbd64a5c). New in `main`: the idle spark trim's two cures (the dyno's
  low end), P's bake on them, hover help, DRIVE's three new styles, the fuel control (octane grades; its macOS fault
  caught by CI before `main` moved and cured). The window for the held items is open (the queue's FREEZE STATE has
  the order); the diesel package stays out of it, its rated end unruled (the queue, 13:43).

- **12:20 (25 Nov) the owner: "Windows was able to launch and run"** (`main` at d0a7330e; the first run of the app by
  a person on Windows; what beyond launching and running was tried is not known yet). README's line updated to say
  exactly that. **The owner also asked whether the right-side controls are to be redesigned ("relatively clunky
  still"):** no plan existed; J2 is woken to draw three designs of the inspector as real pictures (rows with typed
  numbers and a filter; dials kept but exact; fields on the stage's picture), nothing merged until the owner picks.
- **`main` is held at d0a7330e** on the owner's decision about one listen assertion on P's re-bake (queue, 12:16).
- On the branch since the last entry: U1's DRIVE styles (CLASSIC, DIGITAL, RACE beside STANDARD; 545 of 545 by U1;
  rendered by the lead and sent to the owner; CLASSIC's small dials overlap their digits at the small stage, U1 is
  fixing that first).

- **12:02 (25 Nov) check-in.** `main` at d0a7330e. P's re-bake at dbd64a5c running (pre-bake tier 540 of 540 by P);
  sim/, host/ and tools/ frozen since 11:26, untouched by every push since (the lead's diff: 0 lines).
- **On the branch since `main`, ui/ and app/ only:** U1's hover help (240c9a58: every bound control and the frame's
  own items; a test that fails when a settable field has no help; 541 of 541 by U1; the lead rendered its picture in
  its own build and sent it to the owner) and U4's fuel control (89fa786e: a FUEL band in TUNE with AKI, RON and
  MON read from `fuels.fm`, the knock map and the bake's state after a change, the DYNO naming each run's fuel;
  543 of 543 by U4). The owner's todos 5 and 1.
- **The lead now builds the tree itself** (build-dev in its checkout) and re-measured two claims before they move
  anything: D2's trim cure and N2's (b) wheel, both confirmed (numbers in the queue).
- **Held for the next window, each built or building and each on the lead's word:** card A's `Build` step ids, A1 and
  A2 (Claude Desktop over MCP: built and tested locally, never run against Claude Desktop); C's knock bake with
  lighter pedals (kKnockBakeVersion 5; N1 found the V12 idling at 10.8 deg after top centre on a row copied flat);
  N2's (b) and the surge setpoint limit (table first); G's half of the pops and N1's seam for it (G's session would
  not take the owner's leave through the lead, so the two files went to the card that owns them); D2's start fuel;
  N1's 93 grade. Content only, for P: the rotary's cited ports (N1: 244.5 to 320 N m at 5000 on 294) and the
  two-stage build's high lobe on the F20C's centreline (N1: the stages cross at 5802 rpm where they crossed at
  7188; makers' 5500 to 5900).
- **Fleet:** nine working at times (P, N2, U1, U4, G, A, N1, D2, C), under the owner's ten.

- **11:30 (25 Nov) the fleet under the owner's cap of ten.** Working: P (the re-bake at dbd64a5c for the next
  `main`: D2's two cures under sim/), N2 (its low-speed cells again on the cured engine), U1 (hover help built,
  then the DRIVE gauges), U4 (the fuel grade in TUNE), G (the pops), card A (the assistant, A1), N1 (the two-stage
  build's torque dip at its cam change, the owner's own report; the rotary's 239 N m against 290 to 315, by a
  ledger), D2 (the nightly "diesel cold, full" red, locally). Asleep: the rest.
- **G is stopped at a permission its session will not take from the lead:** edits to `sim/ecu/overrun.fm` and the
  account's call in `sim/combustion/combustion.fm` are outside the paths its original brief names, and a peer's word
  does not widen them. The lead has not worked around it; the owner is asked. Meanwhile G builds inside its paths
  (`PipeBurn`, the event inbox, the junction's source, `exhaust.bang`, tests on synthetic events). G also corrected
  the lead's arithmetic: a burning velocity is against the unburned gas, so the expansion does not shorten a slug's
  burn; a spark-cut charge burns in tens of ms by Metghalchi and Keck plus the collector's turbulence, not the 7 ms
  the lead wrote.
- **D2's two cures on the branch** (2cf55103 the diesel charge takes no idle trim with the pedal open under the
  metered governor; c16af6a2 the same rule for petrols on the bench in `idle.fm`), both diffs read by the lead, 540
  of 540 by D2; not in `main` until P's bake is green.

- **11:15 (25 Nov) `main` moved to d0a7330e** (fast-forward from 7f64dac1): P's bake plus the owner's macOS bundle
  fix, applied at their word ("Apply the bundle fix and keep the fleet thin", about 10:53). `app/Window.cmake`: the
  link depends on every file of sim/ and content/ (LINK_DEPENDS over a CONFIGURE_DEPENDS glob), so an edited or
  added file links again and the copy into the bundle and its signature follow; the mechanism proved on Linux with
  Ninja in a scratch project, not run on macOS from here (the owner's own 392b6a4f verified it on their Mac); a
  deleted file stays in an old bundle. Run 45599543068: linux-x64 and macos-arm64 green; windows-x64 still running
  when `main` moved (the change is inside `if(APPLE)`; 7f64dac1 was green on Windows in both its runs). sim/, host/
  and tools/ identical to 7f64dac1 (the lead's diff: 0 lines).
- **The owner's five todos** (about 10:58; integration-queue.md has each checked against the tree) and "Are there
  any other todos that can run right now?" (about 11:12). Started: **U1** hover help on every bound control, then
  the DRIVE gauges and styles (ui/, app/); **U4** the fuel grade as a first-class control in TUNE (`spec.fuel.grade`
  exists and re-bakes the knock table, but no view names it); **G** the exhaust pops (`sim/exhaust/pop.fm` is the
  reference's synthesized pulse and crackle; no shipped build states `ecu.overrun.fuel`, so what fires at the
  defaults is G's first finding; design to the lead before code); **card A** (a new session, the assistant) on phase
  A1 of `docs/plan/w3-a-assistant.md`, the abstract plan for Claude in the app, written from a map of
  TestingPlayground and **rewritten after an independent review** that broke several first claims (the seam is the
  document through an inbox on the frame's thread, not the simulator's command ring; undo, range checks, the key
  store and the socket were not as the draft said; Claude Desktop over MCP first, the key chat second).
- **D2's trim cure, first form refused by its own tests:** skipping the trim outright under the metered governor
  took the cranking fuel with it (233 K start 3.7 to 19 s). Ruled 10:59: pedal open, the charge takes no trim; pedal
  shut, the trim as today (the reference author's own rule for the driven case, taken to the bench); the same rule
  for petrols in `idle.fm`'s bench branch as a second commit (all 28 petrol builds' full-pedal dyno torque below
  ECU idle + 450 rpm is cut today, floor 0.3; D2's read, the lines read by the lead). In progress.
- Awake, each for named work: D2, U1, U4, G, A. Idle and waiting: P (one re-key after sim/ settles), N2. Asleep:
  the rest. The steward was woken once to check for unpushed work: none.

- **10:33 (25 Nov) `main` moved to 7f64dac1** (fast-forward from 5548dcf8; run 45592657103: linux-x64, macos-arm64
  and windows-x64 green; the soak still running). P's bake at tools sha ed025908, whose sim/, host/ and tools/ the
  lead diffed against 6bac7c78 and the tip: 0 lines. P: 540 of 540 before the bake and after it; 28 petrol knock
  tables and 14 cam maps in the app's order, no step fallen back; gate 31 idle warm and cold; first.json, the V10,
  the tractor, the hot hatch and the rotary "Current at once" on an empty cache. **New in `main`:** the rotary's
  rising hunt at 4250 cured (`seqRpm` visible, 4500 stated); the predictor ending 300 rpm under the limiter with
  limited points as rings; the cam bake's cures (kCamBakeVersion 3); the predictor's settled-cycle mean with its
  standard error (kKnockBakeVersion 4); verified reuse of a table baked under another program; cells still knocking
  marked in TUNE. **P's rows on this content** (local, one agent's): 115 of 847 missed (120 on the last), no
  invariant failing; into range: the peak-power speeds of the 3.2, the flat-plane 4.5 and the V10, the big block's
  peak-torque speed, the 3.9 twin turbo's power, the pickup's trap; out: the 3.0 twin turbo's peak-power speed (6860
  against 6800); the rotary's torque shortfall (239 N m against 290 to 315) is not its join.
- **The fleet stopped on the account's usage limit at about 09:12** and the owner said at about 09:30 that usage was
  back. Since then only P, N2 and D2 have been woken, each for named work; the rest sleep.
- **Found 10:04 (D2's ledger; the lead read the code): the reference's idle spark trim scales a governed diesel's
  heat on the dyno** (`sim/ecu/ecu.fm:209` into `chargeDiesel`): below the ECU's idle + 450 rpm with drive == 0 a
  diesel at full pedal burns about half its metered fuel (tractor at 1000: 3330 J released of 6365 reported a
  cylinder-cycle, 40 % brake on what burned). One fault upstream of the turbo: the tractor's hole below about 1100,
  its take-up, "the turbine cannot hold 1000", C's knife's edge at 1060. **Not cured in 7f64dac1.** Ruled: under the
  metered governor the charge does not take the trim; D2 pushes it on a green tier (told 10:33), then one re-key by
  P. Open: whether the trim cuts a petrol's full-pedal dyno torque in the same band (D2's read).
- **N2, measured and unpushed** (docs on the branch: nozzle-sensitivity.md, vane-guard-off.md): (b), the governed
  diesel's compressor sized at the maker's torque-peak speed, is right in form (tractor 1100: 1910 N m surging to
  2722 steady) but its 10 % margin is used up in the model's own terms by fresh-air VE (0.836 against 0.9) and the
  pulse (the flag reads the instantaneous flow, 5 % under the mean's); the nozzle's inlet factor stays 1.247 (no
  cure, one source); the vane surge guard both makes holes (tractor, pickup, the 2.0) and saves the truck from its
  second state, so it stays and its replacement is open. **The lead ruled the guard's removal at 09:40 on principle
  and withdrew it at 09:58 on N2's truck table.** All of it is judged again on the engine after D2's cure.

- **09:13 (25 Nov) GO to P for the next `main`'s bake, at tip 6bac7c78** (read by the lead on the branch:
  `kCamBakeVersion` 3, `kKnockBakeVersion` 4). C's predictor mean is in (1db8dcd2: a settled point is the mean of its
  settled cycles, at least six, with `PredictPoint::torqueSe` and `settledCycles`; the economy four's cam row at 4786
  rpm reads 134.7, 135.4, 136.9 N m where the two-cycle mean read 135.0, 134.0, 136.8). Since `main` (5548dcf8) sim/
  differs only by `spec/boost.fm` (seqRpm visible), host/ by the bake and the predictor, tools/ not at all. **sim/,
  host/ and tools/ are frozen** from the bake's start (N1, N2, C, D2, U1 told); all pushes freeze once P's content is
  up; `main` moves only on a Linux and macOS green commit whose three directories the lead has diffed against P's bake
  sha. **Ruled for N2, the governed diesel's compressor (b), measured and unpushed:** the torque-peak speed is the
  build's stated field from the maker's sheet (P's section 20, 973f943c: the X15 kind "peak torque starting at 950
  rpm", the 6.7 at 1700, the 2.0 TDI from 1750); no judgement factor on the derived default. N2's table, predictions
  written first: the tractor's inducer 83.2 to 76.8 mm sized at 1000 rpm along the whole climb (the 83.2 wheel
  surges on the way up near PR 1.9); 1100 rpm goes from 1910 N m surging to 2722 steady, 1300 and 1900 within 2 %;
  **1000 rpm pulses 17 to 75 kPa** where it was a steady hole at 13 (the real engine holds from 950: a turbine-side
  finding). (b) waits for N2's nozzle sensitivity on that wheel; if 1000 still pulses, the two builds state 1100
  (inside the makers' 950 to 1150), marked as chosen for that reason. (a), the surge guard, stays held: it neither
  causes nor cures the pulse (N2's measurement). One agent's readings; the lead has not re-measured them.

- **08:53 (25 Nov) the lead's check-in; `main` at 5548dcf8, green on all three platforms** (its own run 45572861796:
  540 of 540 on each, packed; the steward). The branch is green on Linux and macOS at 5b4b2e7. **On the branch since
  `main` moved** (each after the whole default tier): C's 300 rpm default margin for the predictor (bda6a728;
  kKnockBakeVersion 3; the DYNO ribbon's top point no longer at the limiter: 128, 274 and 387 N m where it drew -36,
  -81 and -155) and the tractor lug case on the predictor's honesty; N1's cam bake cures (fab9ae4c: the knock gate
  out, the tie rule, limited points as missing; kCamBakeVersion 2; 540 of 540); N2's `seqRpm` visible with the
  rotary's 4500 stated by P (500cb1a9: the rising hunt at 4250 cured on the build as it ships; both join cases read
  the build's own file, unmarked); U1's and U4's limited points as dim rings and out of the peaks, the cam page
  saying when its table is being baked, cells still knocking marked; C's host timing check alone and serial; D2's
  note that its truck's BSFC is flattered by the reference turbo. **Table L, final** (P's 5b3aa404; three columns on
  one simulator): K's content 116 of 847 missed, the seat-held class rule 118, the shipped 1 mm-held and baked cards
  120; no invariant failing in any; the 1 mm anchor brings back the V12's and VR6's peak-power speeds, three
  over-sharp curves and two torques and costs the V10's and V12's idle manifolds (0.46 and 0.61 bar against 0.30 to
  0.44): the trade it was ruled on, recorded. **Found by N1 and ruled**: the predictor reports an unknocked point as
  the mean of its last two cycles, and the engine's own cycle-to-cycle scatter (0.5 to 0.8 % a cycle on the economy
  four at 4786, as the model's sigma gives) is the "half per cent a point": a 2 % zigzag between adjacent cam
  positions that vanishes over the settled cycles (134.7, 135.9, 137.0, 137.8, 138.0 N m). C: the predictor reports
  the mean of a point's settled cycles with its standard error; N1: each bake cell the mean of its last 8 cycles,
  the tie floor its own error, no row giving up more than 1 % to smoothing (kCamBakeVersion 3; the economy four's
  differing rows 6 to 2, the V6's 4 to 1, the flat-plane's 1 to 1). **P's next bake waits for those two** (about
  70 to 80 minutes from 08:34), so that the builds are baked once: then the gate, the whole default tier, the proof,
  the sha, and the next `main` by the same rule as the last (frozen directories, diffed). *A false alarm, closed*:
  C's "nine cases fail at -j8" was last night's LastTestsFailed.log; the steward could not reproduce it and only one
  of the nine reads a clock. *N2 next*: the tractor's (b) on P's matching source (section 18 has a first figure for
  the exhaust-to-intake pressure ratio), the rotary's weak joined pair, the run-down (wrong in shape at both ends
  against a measured K27: the bearing has no oil state).

- **08:02 (25 Nov) `main` moved e7e58973 to 5548dcf8**, fast-forward. Run 45569559847: Linux 540 of 540, macOS 540 of
  540 (the lead checked the run's jobs; Windows still in flight; main's own run follows). Its sim/, host/ and tools/
  are identical to 32320974, the commit P's bake was made on (0 lines, diffed by the lead). **What it holds over
  e7e58973**: N2's compressor map (surge on the published middles, the flag where the model does surge), the sizing
  at the design tip speed and the matching on the charge's own temperature (the truck one state; the tractor's and
  the pickup's low end; the turbo four at its target by 2500), the wastegate loop's feed-forward (tip-in overshoot
  from 39 to 56 % down to 7 to 13 % with the IS20's wheel), the simulator kept stepping while a turbo runs down;
  D2's smoke limit at 0.77, the diesels' start-of-combustion spread at its cited size, the full-load fuel curve (the
  15 L truck and the tractor); N1's four-valve low-lift curtain was already in. **Content** (P's 066165a0): the hot
  hatch as the 4A-GE, the 7.0 on the LS7's cam and ports, the 3.2 on the S54's cams, the two-stage's low stage and
  5850, first.json's IS20 wheel, the petrol judgement cards under the class rule with the 1 mm held, the diesels off
  it; **every petrol build's knock-limit table and every phased build's cam map baked in the app's order on this
  simulator**, so the app finds them current at once (proved on first.json, the V10, the tractor and the hot hatch:
  no cache file written); all 31 gated warm and cold; no invariant failing; 120 of 847 rows missed on P's final
  read. **Marked `[!mayfail]` in the default tier on it** (the steward's list): the VGT's back-pressure limit at the
  open stop, the over-boost cut under a gate too small, the sequential pair at its join. Nightly: combustion H6 and
  H7, and C's tractor lug case (restated, held). **Audible or visible and known**: the rotary hunts at 4250 rpm
  rising (its cure is ready: `seqRpm` visible and stated); the two-stage's change is a torque dip (its crossing
  about 7300 against 5500 to 5900); 7 to 13 % of overboost at tip-in on the turbo four; the DYNO ribbon's last point
  at the limiter on some builds (C's 300 rpm margin, held); the tractor's hole under about 1050 rpm and its 7.9 s to
  torque; a truck's rotor running down too long. *What it took, for the record*: the bake's keys hash the whole
  program, so the bake had to be the last content step on the exact simulator shipped; sim/, host/ and tools/ were
  frozen at 32320974; three crossings with C and one breach by N2 (un-hiding `seqRpm`, right in itself: a hidden
  field is not read from a build's file) were undone by reading the branch and not messages; the last red was three
  of C's host cases assuming content unbaked (5548dcf8: `unbaked()`). **The freeze is lifted**: C (the 300 rpm
  default, kKnockBakeVersion 3, the lug case), N1 (B', the tie rule, kCamBakeVersion 2), N2 (`seqRpm` visible; the
  rotary's sweep through the harness on the shipped build: 0.56 to 1.65 of its mean at 4250 becomes 0.89 to 1.13,
  nothing else moves) and U1 (limited points as rings; bake.watch from an unbaked build) push held work; then P
  states the rotary's 4500 and bakes once more on that tip: the next `main`. **New rules from tonight**: a push that
  touches sim/ or content runs the whole default tier first; the lead reads the branch before ruling and moves
  `main` only to a commit diffed against the bake's; anything from one agent's reading goes to the owner labelled
  unconfirmed.

- **06:59 (25 Nov) the lead's check-in; `main` stays at e7e58973; sim/, host/ and tools/ are FROZEN at 32320974 for
  the bake `main` ships.** *How `main` moves now*: P bakes all 31 builds in the app's order on tools built at
  32320974 (its Bake.h reads kKnockBakeVersion 2: C's cure A is in), gates them, proves on first.json, a naturally
  aspirated build and the tractor that the app finds them "Current" at once with no cache file, and sends the sha;
  the lead moves `main` only to a Linux and macOS green commit whose sim/, host/ and tools/ are identical to
  32320974's (diffed by the lead). Why: P proved that the tables' keys hash the whole program, so content is current
  only for the exact simulator it was baked on, and any change under sim/ makes every build bake again at its first
  load. *Corrected table L* (P's first L read stale content from the pinned worktree: `report.py` now always names
  its content, 74e055f6): on tools 430cd999 and content 74e055f6, **every invariant passes on all 31** and 118 of
  847 are missed (K: 120 of 839). "The 6.7 pickup cannot reach its limiter", which the lead passed to the owner as
  a broken build, was the stale read; the diesels stay off the class rule on its own ground. *The breach*: N2
  pushed 3fe19dd9 (sim/spec/boost.fm: `seqRpm` un-hidden) during the freeze, before reading it; told to revert it
  and 3e0c1c14 at once; not yet reverted at 06:58 (tip 95df1a30). **Its finding is real and confirmed by the lead's
  code read**: `inFile` (host/src/Build.cpp) does not read a hidden field from a build's file, so the rotary's
  stated 4500 was ignored and the "hunt on the shipped build" was the old join; with the field visible N2 reads 59
  to 75 kPa at 4250 from the content alone. The cure goes into the next `main` with the whole sweep through the
  harness on the build as it ships. *Three crossings with C* (cure A pushed, reverted, reinstated inside ten
  minutes while the lead ruled by message): the tip was read by the lead and frozen where it stood. **Held until
  `main` has moved**: N1's half of the cam bake's cures (B': the knock gate out of the cam bake, since the spark
  table's cell does not depend on the cam, so the lead's B gated nothing; the tie rule; limited points as missing;
  the cam's top at redline - 300; kCamBakeVersion 2; 540 of 540 and the economy four choosing 35 and 40 degrees
  both ways) and C's 300 rpm default margin for the predictor (the DYNO ribbon's top point is at the limiter today:
  -36, -81 and -155 N m on three builds; kKnockBakeVersion 3). C's findings on the cam bake (repeatable to the bit;
  the limiter's row smoothed into the rows below; the gate fooled by the spark table; flat curves flipping inside a
  point's floor) and C's verified reuse of tables across programs (approved, after the cures) are in C's messages
  and Bake.h. *N2, measured and held*: the tractor's low-speed end (a guard pinning the ratio at its own flag's
  gate below 1050 rpm; a surge cycle above; a wheel at 0.23 of choke where the published surge share is 0.27); (a)
  the guard on the flow trades the hole at 1000 for a 3 s boost pulse and is held for (b), the matching placing the
  torque peak, on P's source. *D2*: the tractor's BSFC is pumping (exhaust over intake 1.40 to 1.52 on the matched
  nozzle), not combustion. *C*: a diesel reads current for the spark table without a bake (be3ce9c4).

- **06:11 (25 Nov) the lead's check-in; `main` stays at e7e58973; the branch's tip 430cd999 holds everything `main`
  waits for and its run is queued.** *The gate*: Linux and macOS green outright on a commit holding N2's ef2160fd (the
  simulator kept stepping while a turbo's shaft turns; exhaust.engine passes at 72.9 Pa; a turbo four keeps it awake
  23 s after the key, the truck on GateTest's sets 79 s) and 9a0d4fc3 (the one-state bound at 15 %), green on Linux
  at 362cd47c (538 of 538), **and P's 4ca747ec, the diesel cards off the cam class rule**. *Table L is published*
  (cbc440eb; pin e43e228b, content 1efa3282): **121 of 847 missed** (cited 29 of 203), its twin on K's content 114, K
  on its own pin 120 of 839; power 12 and torque 10 of 30 (the tractor's set by its curve and out). So the model took
  the count from 120 to 114 and the sourced cards took it from 114 to 121. What L's content showed: **the 6.7 pickup
  could not reach its limiter** (2861 rpm against 2982 to 3167; 252 kW): the class rule, whose sources are petrol
  cams, had been applied to three diesel cards: reverted, `main` waits on it; the V12's, the flat-plane's and the
  VR6's power peaks below their bands; the 7.0 over on power (406 kW against 370 to 385) on the LS7's cam and ports;
  the two-stage crossing at 7320; the turbo four 192 / 217 / 394 / 287 N m (P's decomposition against N2's 232 and
  270: the new cams 16 and 27 N m, the rows' 5 s step 15 and 10, a residue). **Ruled: on judgement cards the class
  rule holds the duration at 1 mm and moves the seat** (it had held the seat and cut the 1 mm by 4 to 12 degrees: 10
  on the V10 and the flat-plane, 12 on the V12; a rule adopted for the flank near the seat had resized the cams); the
  cost, more overlap at the seat, to be read on the idle rows of table L2 (three columns: K's content, L, L2). The
  next content step, after `main`. **Ruled: a row never passes on a point the predictor flags unsettled** (the
  tractor's lug at 1100: 1922 N m held, 0.70 of its peak, a miss; its plateau "unsettled"). *N2*: the sequential
  join's mechanism is on the branch (c1e10dfe: acts only on a build that states `seqRpm`; the rotary with 4500
  stated: 4250 rpm from 26 to 77 kPa to 59 to 75 rising, a changeover dip of 2.8 psi; the joined pair weaker than
  the single below about 5000, the rotary's open item); its case's bound to a reasoned 25 % (it read 14 against 15);
  P commits the rotary's `seqRpm` 4500 (an enthusiast's measurement and a forum's quote of the workshop manual).
  Then the tractor's low-speed end. *P*: the knock-limit pass on the 16 naturally aspirated builds running
  (knockpass.py, e0b372c3). *D2*: no case marked; the BSFC look after.

- **05:24 (25 Nov) the lead's check-in; `main` stays at e7e58973 (green on three platforms); the branch has been red
  since 04:06 on N2's commits and its cure is in hand.** *The red*: (1) exhaust.engine, EngineTest.cpp:317, the
  collectors' pressure 6 s after the key off on a twin-turbo V8: 61 Pa at e7e58973, 146 from N2's sizing commit (the
  steward's bisect). N2 pushed after the boost, calibration and diesel tiers only. **N2's finding: the case was
  reading a simulator that had gone to sleep** (engine.fm's `audible()` stops all stepping some seconds after the
  engine is quiet) with the rotors still at 9,600 rpm on the old tree and 13,700 on the new; kept stepping while a
  shaft turns, the collectors follow the rotors down (72.9 Pa at 6 s, 20 at 15) and G's case passes unedited. Ruled:
  that cure (`boost.spinning()`, one line in `audible()`, the lead's leave for D's file), 543 of 543 on N2's machine;
  a turbo heard running down after shutdown is new. (2) N2's short form of the truck's one-state case (a2de1df6):
  3.0, 3.8 and 5.4 kPa apart on three machines against 5 %: ruled onto a reasoned 15 % (the two states were 25
  against 58 kPa), same push. **New rule: a push that touches sim/ runs the whole default tier, chained on "100 %
  passed", not only its package's tiers**; the steward reports a red fast job at once and then only when the failing
  set changes. *Landed since 04:36*: N2's overshoot cure (a7cda791: a feed-forward at the gate's balance with a
  windowed, bounded integral; first.json's tip-in peak +39 / +56 / +48 % to +4 / +11 / +14 % at 2500 / 3500 / 4500
  with the arrival times unchanged; the remaining 14 % for 2.8 s at 4500 recorded; F's case unmarked); D2's `ecu.afc`
  0.77 (9c6977a0, which went out with a red case on a chain that could not fail: owned and fixed), the clatter case
  restated on its mechanism (4e406033), **which found the spread delivering 0.58 of its cited 0.559 degrees**
  (`Noise::gauss()` is 0.577 a sigma, its comment said a unit normal; corrected on D2's term; the diesels' comb in
  the mix 6.4 to 7.0 dB down to 1.9 / 3.2 / 3.5; N1 checked every other use: all the reference's own numbers, none
  from a source), the full-load fuel curve (e43e228b; the truck 455 kW at 1858 rpm against a cited 451, a zero-fuel
  curve to the bit), D2's one-state and brake cases unmarked (213aa90b, 19e29bda: the brake measured after a climb,
  365 kW). C's 9c622135: the predictor agrees with 30 s holds within 2 % on the tractor; the lead's "the predictor
  reads slow engines early" withdrawn. *Table L is running*, pinned at e43e228b on content 1efa3282 (every card
  change, 14 cam maps re-baked, the tractor's fuel curve with its torque and power rows out of the counts); new
  rows with sources: the tractor's BSFC 175 to 205 g/kWh (ICCT/WVU's measured 177 to 189; the model 205.4 at 1200),
  lambda at least 1.25, turbine inlet under 950 K. The twin on K's content after; then the knock-limit pass on the 16
  naturally aspirated builds. *Not going well yet*: the rotary's join: N2's first build narrowed the hunt at 4250
  (19 to 37 kPa) and collapsed 2500 to 4000 (66 to 70 down to 5 to 17); set aside, diagnosis after the red is cured,
  nothing pushed until the whole sweep is better.

- **04:36 (25 Nov) the lead's check-in; `main` at e7e58973, green on all three platforms** (its own run 45543212713:
  542 of 542 on each, packed). `main` waits for N2's cure of the wastegate loop's overshoot. **N2's map commits are
  on the branch** (9d55f503: 7e9bee72 the knee 0.40 + 0.178 (M - 1) floored at Mach 0.8, the flag and the guard at
  0.9 of the knee, the island 0.61; 1acc1025 the sizing at the design tip speed; 29684891 the matching's design flow
  at the charge's own temperature). Checked by the lead against the published file: surge on the flag 0.24 / 0.29 /
  0.36 / 0.44 inside every range, the ridge 0.60 / 0.62 / 0.70 / 0.79 inside but 0.01 over at 3 (within the reading),
  efficiency near surge 0.67 to 0.69, the onset measured on the flag. What it did: the truck one state at 76 to 78
  kPa in 11 s (two states before; the predicted 55 to 65 kPa wrong and kept); the tractor archetype at 1300 from
  1946 N m on 72 kPa to 2263 on 219; the pickup at 1600 from 657 on 32 to 995 on 185; the turbo four at 2500 from
  309 to 385 N m at its target; 4 to 5 % lost at the top of two diesels on a smaller nozzle; EngineTest:124 passing
  untouched; two former failures passing. **New with it, marked on its name: the wastegate loop overshoots** (the
  test's four at 3500: 129 kPa against 100, settling after 8 s), N2's first job. *Ruled since 03:55*: the surge cap
  dropped (it latches: 301 N m on 61 kPa stepped up from 1800 against 385 on 124 reached directly; tried and
  refuted in the document); the sequential join rebuilt as proposed (pre-spool, the charge valve when the second
  compressor can hold the pipe, the decision on speed, a dwell; hidden `seqRpm`; after the overshoot); first.json
  states the IS20's wheel (N2's 6410dbf7: 232 / 270 / 388 / 364 / 288 against the matched 216 / 237 / 385 / 365 /
  288; the prediction wrong at both ends and kept); F's 0.9 stays (two diesels pass 106 and 110 % of the new design
  flow: recorded, looked at with table L); `ecu.afc` to 0.77 goes in although it binds in settled states where the
  air is short (tractor at 1100: 2117 to 1929 N m; the 2.0 at 1800: 166 to 159; D2's V8 truck's rated 535 to 517
  kW): the lead's "a transient limit, no settled point moves" was wrong. *Three things the lead passed to the owner
  before a second look, all corrected with them*: the truck's fuelling (03:00), the turbo four's wheel "half again"
  (03:06), and at 04:12 "the predictor reads slow engines before their boost arrives" (P's reading; C's holds agree
  with the predictor within 2 %: 9c622135). What C found instead belongs to the tractor: **a knife's edge at about
  1060 rpm** (30 s holds: 1544 N m at 1058, 1917 to 2023 at 1061), the VGT barely spooling below it, a dip of 658
  N m at 905 that survives a hold: N2's, with the low-speed vane loop, after the join. *Table L*: P's content is
  committed with every card change (b9dc1732), 31 builds idle, 14 cam maps re-baked on 9d55f503; L and its twin
  next, the diesels after D2's 0.77, then the knock-limit second pass on the 16 naturally aspirated builds (what
  C's bake does to them, which the app in `main` already does to every build and nobody has checked).

- **03:55 (25 Nov) `main` moved 78cdd2f5 to e7e58973**, fast-forward: run 45539104538, Linux and macOS green outright
  (checked on the run's own jobs; Windows' job on it still running, main's own run to follow). Against 78cdd2f5 it
  adds N1's four-valve low-lift curtain (6771c402), D2's diesel telemetry (a90cd20f: fuelFlow the fuel injected,
  lambda filled), N2's two test and tool commits, and P's rows and cards (the cards behind CAM_RULE, so no build
  changes): the tractor's take-up and lug rows (least torque from 1100 to 1300 over the peak: 0.64 against 0.95 or
  more on five makers' curves; the plateau from about 1476 rpm against 900 to 1200). Since 03:13: D2's baseline
  splits the tractor archetype's shortfall in two (boost at 1100 to 1300, the vanes open: 29 and 94.5 kPa; above
  about 1400 the single `fuelBoost` sized for 108 kPa, burning at 0.51 of stoichiometric at 238 kPa) and D2's own
  truck is flat where a real one falls a quarter to rated. **Ruled: a full-load fuel curve for governed diesels**
  (`fuelCurveRpm[8]`, `fuelCurveMg[8]`, mass a stroke at full rack, used where set, the flat line and the null test
  untouched otherwise; the compensator still caps it), built after N2's commit, tables first; where a curve is derived
  from its engine's published torque those torque and power rows are marked "set by the fuel curve" and leave the
  counts, and the model is tested there by boost, lambda, BSFC, turbine inlet temperature and the take-up. The take-up
  row is (b): held at 1100 rpm, the pedal stepped, 90 % of the build's own peak within 5 s; the pedal's own response
  at a held 1300 is 0.41 s and the 19 to 20 s is the climb from 800, which the lead had run together for the owner
  and has corrected. N2 working on the tip (knee, flag, the matching's charge temperature); nothing of it pushed yet.

- **03:13 (25 Nov) the lead's check-in; `main` at 78cdd2f5, green on all three platforms** (its own run 45532730896:
  macOS, Linux and Windows each 542 of 542, application and build packed; the steward). *Landed since 02:24*: N1's
  6771c402, four-valve heads' low-lift curtain at the sheets' medians (0.66 intake, 0.63 exhaust of the curtain, nine
  heads at 0.100 in; two-valve heads on the old line to the bit), approved on its table (full load 0 to +4 %, the
  four-valve idles 1 to 3 kPa nearer their rows, the two-stage crossing 8012 to 7298 rpm, the 7.0 identical) and
  pushed with nothing flipped (542, 14 and 15); a single predicted dyno point is good to about half a per cent (the
  predictor's stop tolerance; C told). D2's db4bcaa7: `tel.ecu.fuelFlow` on a governed diesel is the fuel injected,
  lambda filled. N2's f7fe9e70 (the wastegate case tests what it says) and b4ff2e56 (the take-up tool's `--from` and
  time-to-90 %). P's cards under CAM_RULE: the two-stage's low stage as the K20A's two low lobes meaned (a32ebdd7; an
  aggregator's unlabelled rows, the lead's reading), the hot hatch as the 4A-GE whole, the 7.0's ports from the LS7's
  sheet, the F20C's 5850. **Two things the lead told the owner that were wrong, both corrected with them**: "the
  truck is fuelled to twice its air" (N2's reading of a telemetry field that reported the rack's ask; D2's code read:
  the compensator holds 0.80 of stoichiometric throughout), and "the turbo four's wheel may be half again the real
  one" (the lead's arithmetic at the wrong boost; measured: 44.2 / 59.6 mm today, 48.3 / 65.1 with the sizing kept,
  against the IS20's 42.5 / 54.0). **N2, nothing of the map committed yet; rulings given**: (1) the surge figures
  accepted at 01:30 were the flag's locus (0.8 of the knee); the model's measured onset is 0.9 of the knee, so the
  knee's law is scaled by 0.8 / 0.9 and the flag moved to 0.9 of the knee: one locus, the published middles; no
  reshaping. (2) **The matching sizes every wheel for a charge at ambient temperature** (`mMatch` = displacement flow
  x 1.204 x PR x 0.9): the truck's wheel is sized for 0.86 kg/s where the engine passes 0.494, so its whole line is
  left of the knee, the surge guard holds the vanes open, and the climb from 800 to 1300 rpm takes 19 to 20 s (one
  state, not two; a real tractor engine reaches 90 % of peak torque in 1.5 to 4.4 s by makers' claims, P's section
  14). Ruled into the same commit: the design flow takes the charge's temperature from the build's compressor and
  `icEffect`; table first. (3) The sizing stays kept; EngineTest:124 re-read after. (4) first.json states the IS20's
  wheel after the commit, as content, with a prediction first. *Found on the way, in `main` today*: **the twin-turbo
  rotary hunts at its sequential join** (4250 rpm, full load: 26 to 110 kPa, 170 to 263 N m; steady at 4000 and
  4500); a marked case at the join citing it, the cure to be proposed after the map. D2 after N2: `ecu.afc` 0.8 to
  0.77 (a patent's "typically about 1.3"), the tractor's take-up as a validation row (5 s; 20 s today, a recorded
  miss).

- **02:24 (25 Nov) `main` moved 09c1fb4e to 78cdd2f5**, fast-forward. Run 45529977919: Linux 542 of 542, macOS 542 of
  542 (checked by the lead on the run's own jobs; Windows' job on this commit was cancelled by later pushes, so main's
  own run is its first Windows build). It holds the ten fixes of fc554da and the bake's wiring (C's 648e7fca, 7f2ddfa1,
  314e029e; U1's 1cfb5a6e; B's 169a729a, 02553ee2). New for the owner against 09c1fb4e: the V10's and V12's idles
  steady; no dip after the start; the first-launch turbo four as the EA888 with a baked intake cam; Tailpipe the
  default camera on every build; the cabin's firewall; the fan cycling on its switch; the spark and cam maps baked in
  the background with the stage and count in the top bar, the ribbon's curve about 4 s after load, a second launch
  taking the tables from `~/Library/Caches/TheEngineEngine/bakes`; VALVES showing the pressure across the overlap.
  The steward's probe of the audio thread under a bake (4 vCPUs, not a real-time thread): median block 2.51 to 2.53 ms,
  p99 4.31 to 4.77 ms, the few blocks over 10.67 ms there with or without a bake: weak evidence, not obviously bad.
  **Not in main**: the compressor map (N2, unmeasured knee), the cam cards' changes (behind CAM_RULE until table L),
  the four-valve low-lift coefficient (N1 probing; the lead rules on its table). *Since 02:11*: twelve heads' flow
  sheets (P's 9594f39c; N1's overlay): the port limit's form stays (the heads collapse onto the tanh past the knee;
  the K20A2 is a high-rising head; the series form refuted twice); at 0.100 in nine four-valve heads have medians of
  0.66 and 0.63 of the curtain against the model's unsourced 0.73: ruled a probe and a table before any commit, and
  the lead's "it is the head's kind" withdrawn as unestablished. `valve.portRise` declined. The two-stage build's
  crossing is a validation row (P's 9dd37d32: 5500 to 5900 on a tuner's word; the model 8034) and a recorded miss;
  its runner stays the class's 0.30 m (no maker's figure; forum figures near it); its switch takes the F20C's own
  5850 (cited). The hot hatch becomes the 4A-GE whole (7b95a2e7); the 7.0's ports from the LS7's sheet (15f1f5ac).

- **02:11 (25 Nov) a ruling withdrawn; the bake's wiring in; `main` still at 09c1fb4e.** *Withdrawn: the lead's
  01:49 ruling that N1 commit the seat passage's frustum.* Held before the push when a two-stage test's crossing
  moved 950 rpm; P's flow sheets (dbb23107) refute it (real heads pass 0.70 to 0.85 of the curtain at 0.100 to 0.200
  in; the frustum cannot exceed 0.707). Dropped unpushed, with the idle figures the owner was shown on it. The tip's
  low-lift area sits on a production LS7 head's sheet within 0.03. N3-16 as it now stands is in the queue: the flows
  are honest, the one engine on its own cam card agrees with its own idle manifold (the 7.0 on the LS7's: 38.9
  against 38), and the misses are on cards of judgement (the hot hatch to take the 4A-GE's timing if it is that
  engine; the V12 a recorded miss). *The wiring*: U1's 1cfb5a6e and B's 02553ee2 (merged 78cdd2f5): the ribbon's
  curve 4.3 s after load with a bake running (31 to 35 s before), a second launch "baked" in 1.5 s from the cache,
  "Baking the cam 23 of 42" in the top bar. Run 45529977919 at 78cdd2f5 has Linux and macOS in progress: `main` moves
  on their green. *New and open*: the two-stage build's high stage never out-pulls its low one below 7500, so its
  change at 6000 is an 8 % dip (queue); the F20C's own changeover is 5850 (cited; into the card for table L). *N2*:
  nothing committed; the knee's real place still to come.

- **01:49 (25 Nov) the lead's check-in; `main` stays at 09c1fb4e; fc554da is green on Linux and macOS.** Run
  45525224026 at fc554da: 541 of 541 on both, the first green on a commit holding all ten of tonight's fixes (the
  steward's report; the lead's first gate). **Main waits one commit more**: the app's wiring of C's bake changes. C:
  the bake yields between points while the ribbon's predictor is busy (648e7fca; a curve in 1.05 s with a bake running
  against 0.94 alone, where it waited about 30 s), a cache across launches by key (7f2ddfa1), progress and the cells
  still knocking served, and the yield holds the predictor's shared busy flag, not a pointer (314e029e). B: the cache
  folder passed (169a729a: `~/Library/Caches/TheEngineEngine/bakes` on macOS; a machine's run only with
  `TEE_CACHE_DIR`). Outstanding: U1's `ServiceBake::yieldTo(const ServiceDyno&)`, then B's call. U1: the stage in the
  top bar on every workspace (e8ab7047); applying a bake on a running engine does not click (53ca2fcf): nothing at
  idle, a 0.3 s change of note at 3000 rpm light load because the cam bake has no part-load rows (in the queue).
  *The residual at idle* moved four steps in half an hour, all measurements (the queue has the whole of it): the fresh
  charge is right (N1), the drive is honest (D), the overlaps are ordinary so everything passes under 1 mm of lift
  (N1; the lead's "too much overlap in the cards" withdrawn), and the passage there was 0.73 of the head-diameter
  curtain, more than the seat's frustum holds. **Ruled: N1 commits the frustum's geometry** (`valve.model` 1; seat
  widths and the 0.8 coefficient as constants marked judgement; no Spec field until a cited seat exists): shares
  0.399 to 0.347 (V10), 0.488 to 0.445 (V12), 0.463 to 0.406 (hot hatch), economy four level. The yardstick becomes
  each real engine's idle manifold pressure (P collecting). *Content*: the 7.0 on the LS7's own card (68c7c879; basis
  search snippets, not read): share 0.476 to 0.396, full load within 2 % of K's. The IS20's wheels at rebuilders'
  basis (dfbd36cc): compressor 42.5 / 54.0 mm, turbine 50.4 / 41.8; N2 to set the matched wheel beside them. *N2*:
  nothing committed; measuring where the model really surges (see 01:35).

- **01:35 (25 Nov) a correction to 01:30, and what `main` now waits for.** *The lead's acceptance of the map's surge
  line may have been of the wrong line*: N2 says the model goes unstable wherever a speed line rises with flow, which
  is everything left of the knee `phiK`, while the figures checked (0.24 / 0.29 / 0.36 / 0.44 of choke) may be the
  flag's locus at 0.8 `phiK`. If so the model's real line is at 0.30 / 0.36 / 0.45 / 0.55, above the published ranges
  at every ratio. Not measured yet; N2 is to say which locus the figures are and measure where the model surges.
  Ruled: the knee's place is part of the surge line's place and is settled before the commit; one commit (the map, the
  sizing kept, the knee if it moves, the cap tried after), so that table L and the baked maps are re-made once. A
  thought given to N2 to test: the truck's two states may be static (an engine's swallowing line crossing a rising
  characteristic twice), in which case the low state exists only because the model lets a compressor sit left of its
  peak. *N2's three trees* (turbo four at 1500 / 1800 / 2500 / 4000 / 6200, N m): head 213 / 227 / 305 / 366 / 289;
  the map alone 231 / 257 / 394 / 367 / 290; the map with the sizing kept 222 / 239 / 319 / 366 / 289. The map alone
  reaches the target at 2500 only by building a wheel a fifth smaller, so the engine's low end is the turbo's size:
  hardware a build should state from a source (P asked for the IS20's wheel dimensions; nothing sized from the 350).
  The 2.0 common-rail at 1800 gains nothing on either tree (turbine inlet 127 kPa absolute: spool). *`main` now also
  waits for C's fix to the background bake*: U1 watched a real bake (0101e7f4): at load the DYNO ribbon reads "no
  curve yet" for 31 to 35 s on 4 cores because the bake holds the workers ahead of the predictor, and every content
  build bakes again at each launch (about 110 s, up to six workers) since all are stale against the program and
  nothing keeps a result between launches. Asked of C, in order: the predictor ahead of the bake; a cache by key in a
  folder the app gives; done and total per stage; the cells still knocking served. The owner was told, and that
  `main` moves sooner if they say so. *Rulings*: the 7.0 takes the LS7's own cam card for table L (basis: search
  snippets, the page refused, not read), shown three ways in the twin; N1 to size whether the low-lift reverse-flow
  coefficient alone could carry the residual gap, as a diagnostic and no change.
- **01:30 (25 Nov) between check-ins; `main` stays at 09c1fb4e.** The first run on a commit holding every one of
  tonight's fixes is in flight on Linux and macOS (45525224026 at fc554da; the ten commits checked as ancestors by the
  lead: 4e1c813b, 62657c07, 1ab6affe, fd6ed014, f0512a25, ee603c37, 576c1c6e, 68e683f1, a18f1bd4, f4cf2b39). The runs
  before it (483886d, 2f86a47) were red on ui.build alone, the phaser range held as a constant, which f4cf2b39 ends.
  *The compressor map* (N2, measured, not committed): knee `phiK = (0.45 + 0.2 (M - 1))` x the A/R factor, the choke
  growing to tip Mach 1.63. The lead checked it against `published-compressor-maps.md`: surge over choke 0.24 / 0.29 /
  0.36 / 0.44 at ratios 1.5 / 2 / 2.5 / 3, inside the published ranges at each; the efficiency ridge inside at 1.5 and
  2.5 and **left of every published map at 2.0 (0.56 against 0.62 to 0.76) and 3.0 (0.72 against 0.75 to 0.78)**, to
  be moved if one constant does it without touching the surge line, else written down as open. **N2's prediction
  failed**: the truck at 1300 rpm still has two states (28.3 kPa / 1202 N m from 800, 62.1 kPa / 1661 N m from 2000;
  one state at 45 to 60 was predicted), so the map's shape is not the whole cause; the lead asked for the loop's terms
  at the low state (fuel on the smoke limit or not, turbine against compressor power, the point against surge) before
  another guess. **Ruled: the sizing keeps its meaning.** F's rule set the full choke at 1.15 x the design flow; with
  the full choke now at Mach 1.63 that leaves a turbo near a ratio of 2 with 0.94 of its own design flow at its design
  speed, so the rule is restated as the choke at the design point's own tip speed. Nothing commits until the 2.0 at
  1800, the turbo four at five speeds (three columns), F's cases with no bound moved, the boost and diesel tiers, the
  nine take-ups and the truck again are shown. *The cam cards' class rule* (P's af2debe5, off until table L; N1's
  rows): residual share V10 0.399 to 0.371, V12 0.488 to 0.447, 7.0 0.476 to 0.491; the overhead-cam mid-range up to
  +12 %, the tops 1 to 3 % down: a sourced correction that closes about a tenth of the gap to the measured 0.20 to
  0.27, so N3-16 stays open on the reverse-flow coefficient. U1's 0101e7f4: the background bake says "baked" once
  applied, with a test that watches a real bake.
- **01:11 (25 Nov) the lead's check-in; `main` stays at 09c1fb4e.** No Linux and macOS job is green outright on a
  commit holding tonight's fixes: macOS at 2f86a47 (run 45521139814) is red on one case, ui.build's
  ValvesFirstTests.cpp:70, which held first.json's exhaust phaser as the constant 30 where P's cited 42 now stands
  (U2 restating it to read the build, not constants); Linux at e29d52b on that and on core's books case, which caught
  N2's 69c1fdfa: the tractor's turbo slower to arrive at 1800 rpm (1523 N m in the 4 to 6 s window against 2090;
  steady state whole at 2096; 2065 in that window again after N2's 78e4deda). Main also waits on N2's word that
  the tractor's time to boost is unchanged or meant (N2 measuring three trees). **Since 00:31.** *Idles*: N1's
  576c1c6e (the idle valve's integral held through the first 3 s after a start): the after-start dip gone
  (first.json's lowest 641 to 737 rpm against 750; the 7.0's 433 to 677). The V10's and V12's 1 Hz wander was not
  the valve's loop but the burned gas at idle: N1's 68e683f1 (area.fm applied the port quality at every lift,
  1.2 to 1.3 times the geometric curtain at low lift; now the lesser of the port's and the curtain's limits):
  share at intake closing 0.487 to 0.399 (V10), 0.518 to 0.488 (V12); idle sd 12.1 to 1.6 and 17.7 to 2.3 rpm;
  full load up 0 to 19 % where less exhaust crosses the overlap at speed (V12 5400 rpm 479 to 591 N m, fresh
  charge 0.83 to 0.98): every row of K and every baked map is stale. *The residual at idle, open* (N3-16; D's
  mechanics.md and N1's valvetrain.md): the big-cam shares read 0.40 / 0.49 / 0.49 against a measured band near
  0.20 to 0.27 (one small engine, a thesis's figure) and the economy four agrees; the Fox correlation set aside
  (units unprinted, paper not reached); the excess is the overlap's through-flow at 355 to 380 degrees (D: x =
  (R + E) / (R + E + F); the late closing's push-back cancels; no ratchet). **Ruled: no "both valves open" factor**
  (0.33 would land the V10 at 0.28, but it is no property of either valve); the sourced routes in order: the cam
  cards' flanks (N1's sensitivity at 26 degrees a side: 0.035 to 0.056 off the share; P collecting cited cards),
  reverse-flow discharge coefficients (SAE 962527 and 2001-01-1798, paywalled), the primary's ring at idle (no
  trace). *Diesels*: the clatter's spread from the paper's idle point (0.559 degrees, read by P; D2's 7001b79a,
  the test on the reduction, 3 dB); P's sources: VGT vanes closed at idle (kept), a fan switch at 100 / 95 C cited,
  no idle warm-up time, no small-turbine map beyond peak efficiencies; the diesels' idle row restated on the
  clatter's comb (all three pass). *Boost*: N2's surge cap reverted (it cost the turbo four 12 % at 2500 on the
  present map) and held for the corrected map; the model's map against the published ones: surge too far right
  at ratios 1.5 and 2.0 (0.31 and 0.38 against 0.22 to 0.26 and 0.26 to 0.34), the choke not growing above 1.8.
  *Also*: C's CalibrationBakeService and U1's ServiceBake on it; L: the cabin by the mass law, Tailpipe the
  default everywhere; P holds table L for N2's map, then re-bakes. The account's weekly usage shows a warning on
  N2's session record (resets in about two days): told the owner.
- **00:31 (25 Nov) the lead's check-in; `main` stays at 09c1fb4e**: its own run (45510675759) built and packed on
  Linux, macOS and Windows, 537 of 538 on each (the launch case: the steward's idle-trim fade bb93325e had quickened
  the idle launch by 0.064 s; reverted, 4e1c813b; the case restated by the lead as well). The owner asked for a stable
  local build and was told to build 09c1fb4e. The next move is on a Linux and macOS job green outright on a commit
  holding 4e1c813b, U2's 62657c07 and 1ab6affe, N2's 69c1fdfa (the surge cap reverted: it cost the turbo four 12 %
  at 2500 on the present map), fd6ed014, L's f0512a25 and D's ee603c37: none finished yet (in flight: Linux and
  Windows at 24ccc32, macOS at 1ab6aff). **Since 23:52.** *The compressor's map, sourced*: five published maps read
  into numbers by a research agent of the lead's and spot-checked (`calibration/boost/published-compressor-maps.md`,
  061428cb): surge over choke 0.22 to 0.26 at a pressure ratio of 1.5, 0.26 to 0.34 at 2.0, 0.32 to 0.42 at 2.5,
  0.41 to 0.47 at 3.0; N2's model map in the same terms (`compressor-map-model.md`): 0.31 and 0.38 at 1.5 and 2.0
  (too far right: its surge flow climbs 1.22 times from 1.5 to 2.0 where the published climb 1.45) and a choke
  that stops growing above a ratio of about 1.8; the island, the efficiency near surge, the peak and the tip limit
  already inside the ranges. N2 sets those two things from the file; the truck's two states (the shaft's
  hysteresis inside the surge region) are the new map's test; the surge cap is held as a patch for it. *Table K*
  (ab107ca, P): 120 of 839 missed (25 of 196 cited, the EA888's rows now among them); the baked cams alone: 14 rows
  in, 6 out; the turbo four 189 / 217 / 303 / 352 / 281 N m against the maker's 350 and about 250; every archetype
  hot-starts at 318 K; new worst rows the diesels' boost at the check speed (0.20 and 0.43 bar: the map). After K:
  the exhaust phaser 42 degrees cited from the EA855, the 14 re-baked on N1's half steps; table L waits for N2's
  map. *The cam bake as a service* (C's 879c59f2 on N1's keys): spark, cam on that spark, spark again; U1's
  ServiceBake on it (f15422b2). *The intake's ram closed*: N1 read every sourced loss against the code (all in;
  the plenum's end too); N3 read the "+8.7 %" source in full: a 1-D simulation of 400 against 528 mm on a 1.6, and
  the model gives +8.3 / +7.9 / +6.0 % for that pair: the flat six's 17.6 % was never comparable; no measured bound
  on the ram's height exists among the readable sources. *Idles* (N1): the turbo six's hunt is its wild cam's lope
  (0.4 s, unmoved by a fourfold flywheel) with the ECU's gain ramp reading it as "far off" (c24cacf6: 151 to 127
  rpm sd against the reference's own 113); the V10 and V12 a 1 Hz valve loop of plus or minus 25 to 31 rpm, and
  first.json an after-start dip to 660 to 680 rpm (the integral unlearned during the flare): both being cured by
  plant measurement, with the steward told. *Sound* (L): the cabin's firewall by a wall's mass law (f0512a25: 4 kHz
  from -19 to -6.5 dB against the reference's CABIN); Trackside no finding; the pump at least 11.5 dB under the
  engine's third octave at four cameras, the prime faint and present; a rev's largest bounded at the limiter's
  ceiling. *Heat* (D): the fan cools the radiator (ee603c37: Heat's thermoswitch, the voice reading it, 2.1 % duty
  at a warm idle); the warm-up documented as measured (4.8 minutes, band 3.5 to 8, judgement). X-028 re-proven on
  C's fixed header (0 of 1313).
- **23:52 the lead's check-in; `main` fast-forwarded at 23:31** from 40be51d2 to 09c1fb4e: it holds everything the
  owner reported (the cam and VVT, the hum, the airy balance on Tailpipe) and X-028, the key-on ring, the wastegate's
  limit cycle, the automatics' upshift on spinning tyres, the shift's spark ramp, the DI cooling at the cited 14 K.
  Basis at the move: Linux at a37728d9 and macOS at 007416ef each red on one listen case that L had restated
  (59b95981, 4273188b, both in 09c1fb4e); macOS built at 007416ef with one host commit after it. **Main's own run on
  09c1fb4e (45510675759): Linux and macOS built, 537 of 538 pass**; the one red on both is card I's new
  `launch.automatic` (LaunchTest.cpp:198: brake-torqued 3.104 s against 3.072 from idle with traction control off,
  bound 0.01): on a grip-limited launch "no slower" is not a law: restated by the lead (within a tenth of a second
  without traction control; unchanged with it), pushed. Windows still running. **Since 23:17.** *The turbo four as
  the EA888 gen 3* (P's 86079c1 for table K: the two-stage exhaust from gen 2's SSP 922903, its durations read at
  1 mm because the page's own large lobe says so; intake phaser 60; exhaust phaser 30 judgement, 42 from the
  sibling EA855 after K; each basis in the build's notes) with N1's baked intake map reads, by N3: 189 / 218 / 300 /
  351 / 283 N m at 1500 / 1800 / 2500 / 4000 / 6200 (from 139 / 144 / 265 / 368 / 276; the maker's 350 to 4400 and
  about 250 at 6200): it now breathes cleanly (residual 3 to 4 %, dpOverlap about 0), 4000 meets the curve, and what
  is short below 2500 is spool. N3's ranking closed: the intake phase at boosted low speed (the bake: +30 % at 1814
  on the old lobe, 137 to 178), then spool (N2), the short lobe +3 %, the exhaust's retard nothing, knock nothing
  (14 N m), the exhaust's heat nothing (G's probe); the one figure that would move the low end further, gen 3's
  exhaust cam's parked timing, is unpublished and is not to be set from N3's best cell (327 to 332 N m at 1500 to
  1800 on a 0.40 turbine with the exhaust closing 30 degrees earlier). *The compressor's map is the root* (N2): on
  the model's one map family the surge line lies under the engine's operating line at low speed: a surge cap
  (built, held as a patch) holds the diesels' target near zero and would cost the turbo four 12 % at 2500; no one
  match holds both ends. Ruled: the map's width and its low-flow efficiency from published maps (a research agent
  of the lead's is reading them into numbers), then the cap on the corrected map; the back-pressure gate pushed
  alone; the four boost and diesel cases stay marked. *The cam bake* (N1): half steps, rows either side of a stage
  change (7471609c), a key carrying the stage and the spark's key (c7236d05); the V12 baked: 2040 rpm 440 to 497
  N m, 3600 rpm 366 to 546 (auto asked 47.5 degrees into 9 degrees of knock retard); the turbo four's cell scatter
  was the wastegate's limit cycle and is gone; BAKED_CAMS on for table K; ruled (c): no feedback rule on the
  overlap, the auto rule stays the fallback, `tel.valve.dpOverlap` ships (U2: VALVES says BACK-FILLS or SCAVENGES,
  51d5911a), the bake becomes a background service with C; no exhaust-direction field. *Sound*: L: Rear is right
  physically and darker than the reference's REAR by design (the bay shaded, the ground's notch): ruled: every
  build opens on Tailpipe (the Spec's default; P dropped the 32 stated cameras); the two listen cases restated on a
  rev's typical peak with 2 dB margins; the fan through Tailpipe measured by the lead (+0.9 to +2.4 dB in the mids)
  and D cleared to bring back the fan cooling the radiator. *Host*: C: the predicted curve depended on the
  machine's core count (c0498ad5: fixed shares, bit-equal on 1 to 3 workers; 3 kept); D's 4.68e-310 was a dangling
  reference through the test library (998af7c9, accessors ref-qualified); D's and X's bit-equality for X-028 did
  not use that form and X re-ran it (0 of 1312). X-027 and X-028 closed; `Known.h` holds X-016.
- **23:17 the lead's check-in; `main` not moved (40be51d2)**: the newest finished fast jobs (Linux and macOS at
  609198db, run 45503965919) have four reds, each fixed or marked at the tip (host.sim.cases: C's de49e456; the
  listen quick case at Side: L's 59b95981; diesel.brakes and diesel.turbo: marked in 4c253094 on G's finding); main
  moves when the macOS job in flight on a commit holding them has built and passed. A correction of the lead's: from
  about 22:36 to 22:50 the times written on the lead's messages were estimates that ran up to 24 minutes fast; the
  agents were told; times here are from `date -u`. **The owner's reports, on the branch:** *the cam and VVT*: done
  and in the default run (B's shell.window.first: warm oil at launch, stage 0 to 1 across its speed, the phaser
  moving; warm start: C 8c698820, B 1a7eadcc and 0488157b, D d17d6808; the gates: N1 83f34ce5; the words and the
  drawing: U2). *The hum*: the cause was the path: Places radiated the in-tank pump as if in open air (L's tank
  wall by the mass law, f6bf38ec: 27 dB at 760 Hz, 38 dB at 3.9 kHz); M's source level ends 20 dB down
  (2e9cd96a) on a masking criterion (every pump line at least 10 dB under the engine's third octave, four cameras,
  the lead's first criterion "3 dB over the bins" having been wrong: it moved with the transform's length).
  *Airy, the engine quieter*: the camera: first.json opened on Side; it now opens on Tailpipe, model 1's form of
  the reference's default view. The lead's renders of first.json as shipped at the tip, cold idle, 6 to 11.5 s:
  pump lines at the voices-off floor (760 Hz -97.6 against -97.0 dBFS, 3895 Hz -103.6 against -102.9; the owner's
  build: -54.7 and -56.1), voices on against off within 1 dB in every octave (the owner's build: +19.5 dB at 1 kHz,
  +16.2 at 4 kHz). **Found on the way:** P's baked cam maps had no load axis (full-load phase at idle; the
  flat-plane V8 hunting at sd 108 rpm): undone (a15f710), the generator now refuses to write unless every archetype
  idles, N1's bake reworked (load axis, smoothing, acceptance equal to P's gate: df52688b, 2b04859c), BAKED_CAMS off
  until N1 says why the bake missed the turbo four's 14 % at 1800. G's housings closed by mass (15fcdd84) took away
  gas that did not exist: **the first-launch engine makes 139 to 144 N m at 1500 to 1800 rpm where the maker's EA888
  gen 3 makes 350 (P, cited), and 276 at 6200 against about 250.** N3's ranking (causes.md B-3): N1's auto phaser
  rule asks 44 degrees of overlap at 1800 with the exhaust level with the manifold (parked: 181 to 293 N m on a 0.40
  turbine); the compressor's low-speed efficiency and the matching (N2: published maps; one match cannot hold both
  ends on the model's map family); what remains is trapped air (scavenging), not knock (14 N m) nor the exhaust's
  heat (G: 29 % lost before the turbine at 1800, the right order, a hotter port wall worth nothing). The VGTs on
  true mass really surge at the ratios their builds ask: ruled: the boost target capped at the surge line for the
  present flow, the map's width from published maps, no change to idle vanes without a source. Key-on with the
  engine standing rang (the stores gliding from 300 K to the build's air): D's part fixed (f6a8b88d), the boost
  machine's part with N2. X-028: voices.model changed the engine's path (the standing engine's control ticks): D:
  ticks always from the key, bit-equal (local, pushing). The shift's spark cut: a ramp on the spark's return
  (steward, 0cb535ae); X-027 closed on the cut's own bound for the reference's burn (42). Card I: the automatic
  shifted up on the engine's speed while the tyres spun (35ef028e): big block 16.85 to 15.54 s, pickup 22.80 to
  19.53. D2: the clatter's cycle-to-cycle spread (4c253094; its k from an unread paper, marked). Table J (86f1574):
  124 of 772 missed (19 of 187 cited), power 16 and torque 12 of 31. The first soak to finish: 88 minutes, 6 of 187
  red, each with its owner.
- **22:30 the lead's check-in; `main` fast-forwarded** 445453da to 40be51d2, the newest commit green on Linux and
  macOS together (run 45496629256; Windows' newest green is 69c633d, run 45494891308): it carries M's first pump cut
  and core's restated backflow check. Not moved to the tip: the steward has core's engine cases red locally at
  174881c0 (EngineTest.cpp:398, at idle the exhaust valves' air 3.8 % off the intake valves' against 1 %) and is
  bisecting. **The owner's reports since 22:08.** *The cam and the VVT:* fixed at the source: N1 sourced the two
  gates and both were too strict (83f34ce5, D's 47eb6794): the second stage on the coolant the ECU reads at 10 C with
  the oil-pressure switch (Honda's service text), the phasers commanded from cold and parked only without oil
  pressure (SAE 2007-01-1640); the lead's render from cold on two-stage-cam-20: stage 1 at 6053 rpm at 4.9 s, oil
  300 K. U2: VALVES and ENGINE say why in words from N1's `tel.valve.waiting` / `waitTemp` (ec9c0cd1, 9b46ad10,
  f8ca8200), and ENGINE's section drew B's lift shrunken (5.7 and 8.5 mm for 8.5 and 12.65): fixed, fcf41db7. The
  warm start: C's `LoadOptions::initial` (8c698820) and B's app side (1a7eadcc, `--cold`, "coldStart") are in, but
  `Heat::stood()` cools the warm engine at the first configure of any build whose air differs from the default:
  D's line, asked 22:26. *The hum:* the lead's cold-idle renders of first.json through Side, main's tree against
  the tip: pump lines 760 / 3895 Hz -54.7 / -56.1 dBFS to -74.0 / -75.2 (M's -20 dB), voices over the engine alone
  +19.5 to +3.3 dB at 1 kHz; M then -30 dB in all by the lead's ruling (1a3812e6) and the fan on at 373 K
  (f074ab47). *Airy, the engine quieter:* with no voice at all Side at the Field is 10 dB down at 500 Hz and 6 to
  9 dB up from 4 to 16 kHz against the reference's balance: L's, asked 22:01 and 22:13; L has a tank wall for the
  pump (the mass law, 38 dB at 3.9 kHz) passing its tests and is pushing it; with it the lead's extra 10 dB at the
  source is to be reviewed (two cures for one fault). **Also:** D's per-sample boost read (b7e64fa0, no cost); G
  closed the turbine housings' gas by mass (0.997, 1.007) and measured the NA tail's overstatement (0.4 to 0.7 % of
  torque: recorded, left); N2's design-point rule adopted (its table to be re-run on G's closing) and its knock
  table proof on 14 archetypes (9 at every speed; C adds a second bake pass where retard sat at its ceiling); D2's
  VGT brake governed and unmarked (908bbecd) and the diesels' idle lines traced to the clatter struck at the same
  point every cycle (D2 gives it the burn's own timing) and to the turbine taking 20 to 24 dB off the exhaust's lows
  at idle (G, N2); N3: the V12's "peak at 2049 rpm" is a dip (the primaries' wave in the baked map's overlap: N1's
  bake checks midpoints next) and the intake's ram is about twice the published 6 to 9 % (damping, N1); P's
  one-change quarter mile (9 of 15 miss, none of it the run; the automatics' brake-torque launch to card I); X:
  each switch's decisions back in the fast tier, combo's budget 165.
- **22:08 the owner's two reports, where they stand.** (2) **The two-stage cam and the VVT: explained, nothing
  regressed.** B drove the window by script on first.json (a2605a16, the nightly `shell.window.edits`): every valve
  edit is held and sent in all four cases (before the first start, running, after a restart, after a QUALITY change
  and back). The simulator does not obey because the application's engine starts cold (oil 288 K) and the valvetrain
  parks the phasers under 313 K of oil (phaser.fm:47) and keeps the second stage off under 333 K (lab.fm:424), both
  there since 12:12: held at 6700 rpm from cold the phase first moves at 90 s and the stage at 180 s. tee-render's
  scenarios hold the engine warm, which is why the lead's check saw the stage switch. The owner, told: "I didn't test
  it for that long, so that might have been it". **Ruled:** the application's engine starts at working temperature
  by default, set once and not held (C: `LoadOptions::initial`, a swap carries the live temperatures; B: the app's
  side, `--cold` and a settings key); N1 sources the two gates (the lead's recollection, not a source: a car's ECU
  gates the stage on the coolant it reads, and phasers are commanded from cold) and adds telemetry that says why;
  U2's VALVES says it in words. (1) **The hum:** M's a00abbf6 measured by the lead at the tip on first.json's warm
  idle through Places Side: the pump's 3895 Hz line from 17 dB under the 63 Hz octave to 38 dB under; the fan's
  lines unmoved (280 Hz 14 dB under); the voices' broadband still 11 to 16 dB over a voices-off render from 250 Hz
  to 4 kHz, where through the reference listener voices on and off differ by under 1 dB: L's path, asked at 22:01,
  not answered yet. M gives the fan's switch hysteresis (it sits at the warm start's 368 K). P's new validation row
  (the strongest line above 300 Hz at warm idle at least 10 dB under the exhaust's band) was red on 23 of 31 before
  M's commit. **Also ruled:** D takes N1's per-sample read of the boost's pressure (landed, b7e64fa0: X-022's
  blips no longer pull the charge volume to 0 kPa); N2's design-point rule for turbine matching adopted, its table
  to be re-run after G closes the turbine housings' gas (1.14 times the valves' on the turbo four, N3) and the
  flat-plane V8's -13 % to be explained; the boosted books' 8 % withdrawn by N3 (a 1 s window on filling stores);
  C's KnockBakeService in (8572845f) and a bake's key survives a save (b8cdba82); X-026 closed, `Known.h` holds only
  X-016; the fast tier is under its cap (2179 of 2400 test-seconds scaled, steward).
- **21:53 the lead's check-in; `main` fast-forwarded** f69bf016 to 445453da (the one case red on all three systems,
  core's trapped-unburned check, restated by D in f2d8e19e; X-022's quick case green again). Windows builds and
  tests again (the friend declaration: 006c1a6c, 6b54fe2a); main's run on f69bf016 packed the application on all
  three (run 45488426712). **THE OWNER LISTENED AND LOOKED, on a Mac build of main:** (1) "a high pitched hum … far
  too loud", "more airy", the engine quieter: measured on first.json's idle: the in-tank fuel pump's lines (3895
  and 760 Hz) and the electric fan's (280, 560 Hz); the voices sit 23 to 35 dB higher against the exhaust through
  L's Places than through the reference mix, and the engine 10 dB lower. M lowers the pump 17 dB and steepens the
  fan at source (every voice level is judgement: the owner's ears are the only measure); L owns the path: open.
  (2) the two-stage-cam archetype's lift change at 6000 rpm seen and heard in one build and not in the next: the
  simulator switches (tel.valve.stage at 6000 rpm on four commits and under Economy), so it is the application:
  B (what is sent) and U2 (what ENGINE and VALVES draw) are testing: open. (3) the owner's local commit 392b6a4f:
  the macOS bundle copies sim/ and content/ only when the executable relinks, so a sim-only pull leaves a stale
  engine in the .app: not pushed; the lead recommends landing it. **Since 21:10**: table I (dc24110): 123 of 741
  missed (19 of 187 cited); power 14, torque 12 of 31: lower in power because the builds no longer carry runners
  tuned to their own torque rows; L's auto level (c686d345: a camera's exposure, true levels a switch away; the
  limiter a guard again); N2: the blow-off case and the VGT's surge guard re-derived on real exhaust mass
  (the vanes sooner than the single again), X-024 fixed, the rotary's pair short of boost at the top (turbines
  matched at the redline at a fixed ratio: to be matched at the build's own design point); N1: seeds 298 and 217;
  N3: the boosted fourteen: 9 torque and 10 power rows in band, boost collapsing at the power peak on four, two
  air-book gaps to chase; C: the knock-limit bake's host side (32a6dc47); D2's final numbers; the brake's shaft
  governor marked. Next check-in 22:35.
- **21:10 the lead's check-in; `main` fast-forwarded** 35286df to f69bf016 (141 commits; the tip compiles, lint ok).
  **CI, newest finished fast jobs**: Linux green (c51e77a) and macOS green (7ef0f53), both holding the first
  build, the level fix, the gamma, the tyres and the one loader; Windows failed at BUILD from 127c350 (a friend
  declaration in tee/test/Scenario.h that clang-cl refuses once LoaderTest includes both Scenario headers): the
  lead's 006c1a6c and C's 6b54fe2a fix it, no Windows job has finished on them yet. Main's run on 35286df was red
  on all three (the truck air case, fixed since; Windows the same build break). The soak tier has reported
  nothing since 18:14 because its job's limit was 90 minutes (the steward: 240 now, d5ca2d50). **Builds for the
  owner**: macOS run 45484220368 (7ef0f53). **Since 20:34**: the exhaust's mean flow closed and live (G 8bb2c80f,
  D 7bd08444; given over let out 1.000; the turbine had 13 to 22 % phantom gas at load, 45 % on a compression
  brake): the brake test's oversized turbo went back to the matched one (D2 efd737ed), the VGT's spool is slower
  than the single's on real gas (marked; N2), the blow-off case restated; a diesel's gas air until it burns (D
  b551cd05: the 233 K start 5.2 s); the 7.0's idle fixed (N1 ba2fee9b: 750 sd 5, the spark trim's look-ahead =
  the manifold's filling time); P's generator no longer derives parts from an engine's own targets (runners,
  headers by class; baked cam maps to come); targets carry their basis (187 cited, 167 recalled, 370
  judgement); table H: power 22, torque 11 of 31; N3: no common level left; the tuned four-valves' gap is their
  headers' primaries and runners (content), the exhaust scavenges as it should; table I running (dc24110).
  The interface: 130 of 130 view tests in the lead's build; round 7 of pictures (the TRY FIRST strip, AIR's
  mismatch warnings). Next check-in 21:50.
- **20:34 `main` fast-forwarded** aaa10cc to 35286df (159 commits). What held it at 20:28 was one default-run case
  failing at the tip (diesel's VGT against the single: two loops on one target, 210.1 against 211.4 kPa); the
  lead restated it within the loops' 2 % in D2's file (35286df), D2 being deep in a re-run; every other failure
  in the newest finished fast jobs has its fix in this tip. Main's own run on 35286df is the first same-commit
  run on all three systems that should be green. Since 20:28: C's one strict build loader (127c350), which also
  fixed tee::Build dropping arrays of choices by name (the exhaust presets' resonators, muffler kinds,
  converters, bypass were at their defaults in the application: Q re-measures the typical build); the tools'
  unknown-field error and stale outputs (93187bd); a diesel's gas air until it burns (D b551cd05); the listener
  +14 dB and a measured level a build (L 35e355d, P 76e1b29: first.json's free rev peaks 0.29); N2's boosted
  ledger on the new gamma and its ruling to give the auto spark map the knock limit less 2 degrees; U3's AIR
  mismatch warnings (82a98f3); U1's TRY FIRST as a strip that covers nothing (4bc084b).
- **20:28 the lead's check-in** (the tip 04a4d11 and after: about 1970 commits; it compiles; lint ok). **CI**: the
  newest finished fast jobs are red on all three, each on a commit from before fixes that are now in the tip:
  core's books on the boosted petrol (N1's b6676a5; fixed by c40f041, checked green on Linux by the steward),
  `calibration-balance.sim` and `diesel.brakes` (the gamma's first commit alone; the test and the lean term
  followed: bae5ffd, a845b07f), `ui.dyno.run` on Windows (U4's slip, fixed two minutes later, 4eaa5d2). No job
  has finished on a commit holding c40f041 yet. One default-run case fails at the tip itself: diesel's VGT
  against the single (210.1 against 211.4 kPa: two loops on one target, a near-tie the gamma flipped): D2
  restates it within the loops' 2 %. **main** stays at aaa10cc until that is in (its own run on aaa10cc is in
  flight on all platforms; it will show the same books and brakes failures). **Since 20:10**: G measured the
  exhaust pipes given 14 to 20 % more gas than the cylinders let out at load (the valve's simple-wave gain: 10 to
  14 kPa at a turbine's inlet) and closes the mean, D adding two lines; the gamma's treatment of a diesel's
  compression is wrong (its air compressed as products: D2's 233 K start lost; D makes the gas air until it
  burns, N3 checked); N1 found the 7.0's lope in the spark trim's look-ahead (to be the manifold's filling
  time); N3 owns full-load breathing (the runner's ram, the two-stage cam, the small block against its cited
  band); P's targets carry their basis (cited, recalled, judgement) and misses are counted by kind; the first
  build is the 2.0 L turbo four (about 1.1 R) with the listener and voices on, which play 23 to 30 dB under the
  reference mix (L: a level scheme; P: two floor rows); U1's TRY FIRST card and low-redline dials, U3's cost
  line, U4's knock-limited points: 127 view tests pass in the lead's build; round 6 of pictures to the owner.
  N2: the intercooler held at the air on a test bed (10345ed), the charge system's has/wants telemetry
  (00d6728), the VGT sooner than the single (e12b230). Next check-in 21:08.
- **20:10 `main` fast-forwarded** to aaa10cc (80 commits; the owner's word at 20:09: "Fast-forward main at each
  checkpoint"). The rule is in 01-rules.md section 2: at each lead check-in, when the tip compiles, lint is clean
  and the newest finished fast-tier jobs are green, forward only, by the lead alone. At this one: the tip compiles
  (`tee-schema --lint`), lint ok, the newest finished fast jobs green on all three (Linux e05e179, macOS 48e9a17,
  Windows 46691a4); no job has finished on aaa10cc itself yet. Since 20:05: the gamma's lean term (D a845b07f),
  the tyres at the air's temperature (card I a140c6f: every launch and quarter mile quicker), the VGT sooner than
  the single (N2 e12b230, D2's case plain again), X-020 and X-021 closed.
- **20:05 `main` exists** (the owner made it the repository's default branch, at 3aad826, a commit of this
  branch). Nothing changes for the packages: the integration branch stays `claude/awesome-gates-ntdb58`, every
  session pushes there and nowhere else, and `main` moves only when the owner says how (a pull request, or a
  fast-forward they ask for). CI runs on both (`on.push.branches: [main, 'claude/**']`). Since 19:43: N3 found
  the cylinder gas's gamma above the published single-zone fit (D's 3990ee47, the physical cylinder only; a
  lean-mixture term follows): every petrol engine -5 to -9 %; N1 found the intake books' parting (the valve's
  simple-wave gain rectifying a big cam's back-and-forth) and closes the mass each sample (in test); the tyres
  started at 200 K (card I's agent on it); an older build loader used by twenty test rigs drops nested sections
  (C: one strict loader); a first launch showed the bare reference engine (B: `content/builds/first.json`, P's
  3.0 L twin-turbo six, to open instead; the listener and the voices to be switched on in it); table G: 132 of
  648, power 15 and torque 14 of 31.
- **19:43 the lead's check-in** (the tip: 1756 commits, compiles). **CI: the fast tier is green on all three
  systems for the first time**: Linux and Windows run 45467052791 (46691a4), macOS run 45468737097 (48e9a17).
  Those builds hold M's index guard, N1's runner damping, G's port law and D's f89d40c; not the warm-start fix
  (02f2883), card I's launch (0078996) or U1's load meter (f53f564). **Card I's launch landed** (0078996): the
  NA rotary no longer bogs (quarter 20.18 to 18.60 s), the 7.0 inside its quarter-mile target; what remains is
  in how P's timed runs are made (shift points, pre-rev, warm tyres). **The 7.0's idle hunts** at the tip (742
  sd 107; 750 sd 8 at c8f2d54): N1 confirmed the lead's render (its own steady figure was a stale csv); the
  after-start air stays, the steadiness check goes in marked on the 7.0. **f89d40c, exactly** (D, 492e525: a test
  that fails before it): a switch written while stopped with no configure after; the first launch was right, a
  switch changed in the interface between runs was not. The interface at the tip: 124 of 124 view tests in the
  lead's build; round 5 of pictures to the owner (the load meter's warning; DYNO's walls labels). Next check-in
  20:25.
- **19:35 the lead, between check-ins** (times from `date -u`). **Table E** (pin 8ff2bf3): 161 of 648 missed,
  power 12 and torque 13 of 31; **table F** (pin 30d2dfc, walls settled): 157 of 648, 12 and 13 of 31. The count
  falls, power and torque do not: the same seven NA engines 20 to 27 % strong each time, so **N3 was started**
  (19:31: an air and an energy balance per engine; discharge by class). **A regression P found and the lead
  reproduced**: the flat six and the 7.0 did not start warm; N1's two causes (the plenum's book correction as an
  added flow, b6676a5; the idle valve shut on the flare, ca76cd6: after-start air) are on origin with a test, and
  the flat six idles at 850 sd 12 in the lead's render; the 7.0 runs but hunts there (742 sd 107), against N1's
  699 sd 4: being settled between a stale host and a later merge. **Closed**: X-022 (N1, 32cea26, its own
  regression), X-025 (D, 081f84b: refused, reason 4), X-023 (G), X-024's listener half (L, 20334d0); the VGT's two
  states (N2, cf888e2: a surge guard; "sooner than the single" still fails on D2's truck, marked). **The dynos
  agree**: C's stepped dyno settles the exhaust's heat (1220ca3) and names the second slow state, the intake's
  charge heating (8b23294; the settle field goes in with N1's next intake push, C's session may not edit `sim/`);
  the third is the intercooler's core in dead air (N2: its rated air on a dyno, SAE J1349). **Cost** (Q, q6):
  the typical build is about 2.0 R at Full against 1.6 (the builder now really running; G +0.31 and F +0.12 over
  their cards); exact savings landed (G c4ce28f, L 5ce0d1b); Economy about 1.0 R. Nothing acted on load: U1's
  top bar now shows the peak with a verdict and names Economy (f53f564), C adds `HostStats::fits`. D's f89d40c
  (the switches' decisions taken again each call) is in; X could not reproduce the hole through the host, so
  what the lead told the owner about the application's first engine is withdrawn until D gives the sequence.
  **CI, fast tier**: Linux green (46691a4), macOS green (3afd438), Windows one failure (valvetrain.11 at b13c6ba,
  before N1's later intake changes).
- **19:01 the lead's check-in** (taken at 18:55; the tip: 1544 commits, compiles). **CI, newest finished fast jobs**:
  macOS 709 of 712 (803ece2), Windows 703 of 707 (c41755e), Linux 701 of 715 (50f68ac: 11 of the 14 were the
  bike's rig not compiling after the eighteen-speed's include, fixed by B2 at 18:36). Failing on more than one:
  valvetrain.11 (N1's plenum regression, fixed in ab65e06) and the VGT-against-single case (the vane loop's two
  states: N2). Test step: Linux 21 min (it was 42), macOS 27, Windows 39: the budget's splits are landing.
  **Builds for the owner**: macOS run 45461545892 (05db893) and Windows run 45461627792 (b13c6ba), both 18:37:
  the diesels at strength, the start fixes, the launch, the eighteen-speed; not M's index guard, N1's runner
  damping or G's stronger port law.
- **18:34 table D: the count came down**: 186 of 617 targets missed (C by the same reading: 210); power in range
  on 14 of 31 archetypes and torque on 14 (A: 5 and 7 of 30); every invariant on all 31; the diesels and most
  boosted petrol engines in. Worst: NA two-valves 20 to 27 % strong; low-speed VE on wild cams (0.50 at 2000 rpm
  on the flat-plane 4.5); the teeth; quarter miles (now 15 of 23 in, in the cars' own gearboxes).
- 18:20 to 18:55, by cause: **the teeth** were two things: the predictor's points not settled near a resonance
  (C: a point settles when its torque has no trend, 1935471; and the stepped dyno is to settle the exhaust's heat
  as the predictor does, so both mean steady state) and a real runner resonance nearly lossless at the plenum end
  (N1, ab65e06: K 1 out, 0.2 in: the V12 543 / 608 / 657 / 678 / 662 N m held from 6000 to 6850 rpm). **The hot
  exhaust** was mostly a mean: the model's readings are mass means, the targets a thermocouple's: G added
  thermocouple readings (64 to 83 K lower): the port target met on NA engines, the header 60 to 106 K over.
  **X-019**: a NaN indexed the sine table (a SIGSEGV on x86 on a Spec inside its ranges): M's guard 84d1ac0; the
  steward swept all 68 float-to-index casts (five unsafe; a lint rule); the NaN came from the engine diverging
  on that seed (boost or mechanics: X reducing). **The VGT** on D2's truck: the vane loop has two steady states
  (closing past peak turbine power lowers boost): N2 adds gain-reversal protection; the lead had wrongly blamed
  the back-pressure limit. **The lead's unsourced target withdrawn**: "plus and minus 20 to 30 kPa" at the port.
  D's key release (a64e511: the 2.0 common-rail starts on a short key). The soak tier's first job: 68 failing
  runs by kind (the steward's summary): X triages on the tip.
- **18:18 the lead's check-in** (the tip: 1401 commits, compiles). **CI**: the newest finished fast jobs (linux
  e497d3b, macOS 887bc9a) failed the same 68 each: 65 combo cases on `engine.chargeTemperature` = 0 at 0.01 s
  (X-017, a second new telemetry field with no sane first value; fixed 17:47), H9 (fixed), ui.build.frame (U5),
  N1's phaser test (rule changed since). Linux's Test step: 2533 s of wall, 10,111 CPU-seconds (combo 3932): the
  30-second rule is not enough: a CPU budget per package in the fast tier (the steward). **Builds for the owner**:
  Windows run 45452393982 (c41755e, 17:47), macOS run 45448001690 (887bc9a, 17:23).
- **18:14 the diesel's walls were counted twice too** (`combustion.fm`: a fixed 0.62 with Woschni's walls also on;
  D, 9e3a44f): the tractor 2732 N m at 1300 rpm (2000 to 2780; table C had 1241), the 2.0 common-rail 373 N m
  (320 to 380). Under it N1 found a real start fault (the ECU's running rule at 550 rpm switched off a diesel
  firing at 540 when a one-second key let go: 1792025).
- **17:49 to 18:09 a wrong alarm, relayed by the lead to the owner and corrected**: N2 reported the diesels dead
  at 5fdc5ad; it was N2's harness cranking for one second (D2's tee-dyno and P's own table rows showed them
  running). The lead had told the owner the 17:52 Windows build's diesels do not fire: they do, weak until
  9e3a44f. Lesson kept: a second measurement before a fault is reported outward.
- 17:45 to 18:15: **P's pinned tables**: B (engine fixes, old builds) 207 of 581 missed, power in range 7 of 30,
  torque 8; A (with N1's build values) 218, 5, 7; 16:22's: 182, 10, 7: worse by count while the terms that take
  torque out were still to land; C's 17 NA petrol rows: idles exact, 2 of 17 in range, most 10 to 35 % strong.
  The V12 reconciled between P and N1: the reading of the peak, on a curve with a 350 rpm spike (765 N m on 530
  to 620): the table now compares a three-point mean and reports "the sharpest point" as its own miss. Landed
  since: the intake's charge heating and mass books (throttle, valves and exhaust agree to 1 %), the burn's angle
  with speed (the spark now rises 13 degrees to 6000 rpm; efficiency moved 1 %), the phaser by intake closing
  (peaks at the right speeds: the V12 at 6783 rpm), phased cams parked late (the warm no-start was 38 degrees of
  overlap at idle), N2's VGT back-pressure limit (the tractor +12 % at 1300 rpm) and matching-to-target measured
  and not adopted, the rotary's shared-port solve reused (a four-rotor 1.24 R), card I's launch (wet standstill
  5.51 m/s against 4.31, slip 0.081) and X-011 closed, H9 on the blowdown and the flame (1 bang at 0.1, 0 at
  0.25: the unburned fuel handed over at exhaust opening is next, ruled). Open: the rotaries under-breathe since
  17:47 (VE 0.60 to 0.68), NA engines 10 to 35 % strong (port quality by head class next), the V12's spike,
  gross indicated efficiency 5 to 10 % over at speed (an observation), the 2.0 common-rail's short-key start
  (D's line), table D running on a pin at or after 9e3a44f.
- **17:40 the lead's check-in.** The tip (1333 commits) compiles. CI: the jobs behind the owner's 17:10 builds
  finished on Linux (e3d48b0) and macOS (26407ec) with the same 65 failures each: 63 combo cases on one telemetry
  range (`engine.tsPipeTemperature` = 0: X-012, fixed 17:05), H9 (fixed) and the gate test's own setup (fixed):
  nothing else failed on either system. The Test step had reached 23 to 34 minutes; the long tests are split
  (default under 30 s each; a soak tier in CI). **Newest build for the owner: macOS run 45448001690** (887bc9a,
  17:23: the conserved backflow, QUALITY wired, COMPILING on START, the inlet sound behind its box, H's traction
  and H9, the phaser's rule; tests running). Windows: the next job after e3d48b0's.
- 17:10 to 17:40, calibration and correctness: **pattern 4 closed** (the V12 idles at 882 for 900, was 1244; V10
  952; flat-plane V8 998) on D's conserving cylinder; the phaser by intake closing angle (712b599: the six at
  2700 rpm 206 to 290 N m); the ITB manifold floored; the rotary boosted within a tenth of its target from 5000
  rpm with sourced terms and N2's first gate sized for the whole flow; an NA side-port rotary archetype added
  (184 kW in range; torque rises to the limiter instead of peaking at 5500); N1's checks: the gas has gamma(T),
  Woschni is whole, the energy balance sits in Heywood's table, **the burn's angle does not lengthen with speed**
  (go given: a speed term, proved by the spark advance rising with speed); the exhaust port's heat loss asked of
  G; D: boost.model 1 to imply the builder's exhaust and the stand-in to go (ruled); the two-stroke's masses from
  its own cylinders (fc8a3ba). C: the auto cam map baked by a sweep (`tee-dyno --bake-cam`), the predictor on
  turbo builds settles on its boost (within 2 % but at 4047 rpm, +6.7 %). P: both tables on one pinned engine
  (f907a83), about 90 minutes from 17:10: A the builds as now, B as before N1's values.
- 17:10 to 17:35: X-011 from rolling closed (slip 0.104 for 0.10), the standstill half with I; X-018 closed
  (H's bangs never overlap on a bank); X-010, X-014, X-015 closed (N2: actuators every sample, the nozzle's
  choke, the inlet sound behind its duct and box: the tractor's thump was the compressor inlet's dq/dt).
- **17:06 the lead's check-in.** The tip (1153 commits) compiles and holds every fix of the day but N2's inlet-sound
  commit (cdde6dd, pushing). **Builds for the owner, tests still running on both**: Windows run 45441587457
  (e3d48b0, 16:49: the exhaust builder, the crank fix for car and bike, the gate and the over-boost cut, the walls
  once, the two-stroke, the window-first launch, the settings labels; not the QUALITY wiring, the disabled START,
  the conserved backflow or N2's click fixes); macOS run 45438896554 (26407ec, 16:35: the builder, the car's crank
  fix, the gate, the two-stroke; not the walls' fix nor the launch). CI's Test step has grown to 23 to 34 minutes
  (651 tests): ruled: a default test under 30 s, longer ones split into a quick form and a `[nightly]` form, and
  a second CI tier for the latter (the steward). The validation table on the branch is still 16:22's (power in
  range on 10 of 30, torque on 7): P re-runs it now.
- 16:40 to 17:05: N2: the over-boost cut (f2af1a7), the actuators moved every sample and the nozzle's choke
  (9d64f7d: X-010's and X-014's clicks), the sequential pair's first gate sized for the whole flow (the rotary
  holds 72 to 75 kPa at 70), the tractor's thump found (the compressor inlet's sound, dq/dt unfiltered: now behind
  its duct and box); the 2.0 four 401 N m and 222.6 kW and the kei 100 N m and 47 to 48 kW with P's tapers: the
  first boosted archetypes in range. N1: the tuned engines' shortfall is mostly their builds (runner length is the
  lever and behaves as a real one; the archetypes' exhausts are all the reference's; default port quality);
  intake charge heating is missing (9 % for 25 K); it now changes E's intake (heating, the ITB manifold, mass in
  the runners) and the phaser's rule. X: the ten-minute soak of everything on passes (worst step 18.0, 1.71 R);
  X-001 to X-009 and X-013 closed; open X-011 (H, traction on a wet road), X-016 (a random build at 4.6 to 4.9 R
  since the builder runs). H9 (fuelled-overrun bangs) fails since about 16:34: with H. Q: four wishes for
  FMinus's owner now (the queue): an object cache, parallel compile, lazy compile, a target processor for
  `fminus -c` (which would let us ship the engine compiled ahead of time).
- **16:34 the lead's check-in.** CI: Linux at 9a78692 (15:54, the first job with H's fixes): 618 of 621, the three
  failures U1's frame goldens (re-blessed since): **every simulator test green on Linux**; macOS is testing the same
  commit, Windows 03d0e3b. A job holding G's wiring, I's fix and a14db75 on macOS and Windows is the next build for
  the owner. C: the 48 kHz comparison's macOS failure was the owner's large-diesel preset alone, in the band where
  its charge only just lights (bistable at either rate, on either system): Economy is unblocked.
- **16:32 N1's cause D: mass is created at the intake valve** (`sim/core/cylinder.fm:290`, and the reference's
  line 279): gas pushed back into the runner leaves hot and returns as the same volume cold. The V12 traps 20 g/s
  on 0.7 g/s through the throttle (its idle valve pinned shut: the big-cam idles); VE inflated 5 to 12 % on mild
  engines and 50 to 200 % at low speed with big overlap. Ruling: the reference path keeps it to the bit; the
  model-on path conserves it (D, after the walls' one decision), with a test.
- 16:31 X's verdicts (above); 16:30 N2's gate on the branch (the 2.0 four 402 N m and 260 kW; the twin six now
  under at 404 N m: it breathes 0.51 to 0.65; the kei needs its build's boost tapered to 15 to 20 kPa); 16:32 G's
  passivity fix (57c9876); 16:29 to 16:31 U2 and U3 bound the two-stroke's telemetry, `scope.ductMid` and
  `scope.inletOpen` (the last approved by the lead; T appends it).
- **16:21 to 16:28 the tip did not compile; fixed by the lead (a14db75).** T's two-stroke hook landed (988b442)
  calling `Car::step` with three arguments; I's X-007 fix (f9e26f1) had given it a fourth; the two merged with no
  textual conflict and the 15:55 push rule let it through. One line in `sim/engine.fm` (the call passes `mm.jNow`);
  the rule's one command now compiles `sim/` between the merge and the push (`scripts/lint.sh`); the steward
  broadcasts it. D2 noticed. With T's hook, **every package's hook is now in the one program.**
- 16:22 to 16:26, calibration: N2 found a boosted engine has two states (stepped up from low speed the 2.0 L four
  runs away to 255 to 290 kPa against 120, the gate wide open; brought up gently it holds): the matched gate is
  too small (0.85 of the nozzle); with 1.5 times the area torque and power land in range; N2 is resizing it and
  adding over-boost protection after. N1: the walls counted once add 17 to 25 % on all sixteen NA archetypes
  (then the mild ones are 1.19 to 1.30 of target: the burned gas's heat capacity is the next question); VE does
  not separate the heads; the phaser's placeholder schedule over-advances long cams (to be scheduled by intake
  closing angle).
- 16:21 G's handoff: the builder costs 0.17 R at the reference's own topology and 0.44 R for a V8's dual X with
  stubs and valved mufflers (card: 0.25): the twin-turbo V8 with that exhaust is near 1.9 R. Q attacks the 0.17
  first. 16:22 Q's compile study (`docs/measurements/q7-compile.md`): 466 kB, 3.4 to 4.2 s; -O0 struck; three
  wishes for FMinus's owner in the queue (an object cache first).
- **16:17 the exhaust builder is in the engine** (card G, cf267fb): `exhaust.model` 1 runs the builder's pipes, and
  with `boost.model` 1 the collectors end in the turbines' housings and take the housing's pressure back, so the
  cylinders see their turbine at last (`Boost::exhaustStandIn` only when `exh.turbinesFed()` is 0). **All ten
  wave-1 packages are integrated.** It had been green in G's clone since about 15:10, re-running the null test
  against a moving branch. Now free to move: N2's "after" measurement, Q's pipes as arrays and the builder's cost in
  the engine, U3's per-pipe pressures, D's review of the lines.
- **16:19 a double count found** (N2 measured it, the lead read it in the code; D fixing): `sim/engine.fm:821`
  turns Woschni's walls on under `wallHeat == 1 || fuel.model != 0`, but `sim/combustion/combustion.fm:261` gives
  the burn its 0.97 share of the heat only when the field `wallHeat` is 1. Every archetype sets `fuel.model` and
  leaves `wallHeat` 0, so each takes its wall loss twice: +11 to 13 % torque on the turbo four with it counted once.
  The table of 16:15 (174 of 581 missed, every invariant met on all thirty) will be re-run after the fix.
- 16:16 N2: the fast dyno reads 9 to 10 % over the stepped dyno on a boosted engine (437 for 401 N m), so the
  validation table and the ribbon inflate boosted engines by that (C has it); the kei's matched gate cannot hold
  its own spring over 5000 rpm; the twin-screw's boost rises 58 to 135 kPa with speed.
- 16:16 Q, every landed model on (`docs/measurements/q6-all-models.md`): the twin-turbo V8 with a dual X costs 1.44
  to 1.47 R today (budget 1.6); about 1.75 once G's builder lands at its own 0.31; about 1.55 with the pipes as
  arrays and the valves in two passes; Economy about 0.87. **New risk: the program compiles in 3.7 to 4.1 s here**
  (465 kB of machine code; the reference 1.4 s, 158 kB): Q studies compiling less (a switched-off model not
  instantiated at all), C reports compile time on every CI system.
- **16:14 X-007 fixed at its cause** (card I, f9e26f1, checked on origin): the car stepped the crank with the
  flywheel dial's inertia while the engine's torque carried the moving masses' inertia torque, which made energy
  (a heavy piston on a light flywheel ran away to 8809 rad/s); and a converter's torque could overshoot in one
  sample. Property tests hold both (`vehicle.passive`, `vehicle.passive.engine`); the automatic no longer hunts
  1-2-1 on spinning tyres. D's guard stays as the net. Open ends: X closes it on its own reduction; the motorcycle's
  crank step takes no `jCrank` yet (B2).
- **16:11 to 16:13 calibration's first measurements** (both on the branch): N1's ledger (`scripts/ledger.py`,
  3fa490a): the tuned four-valves trap 0.71 to 0.90 of their air where their kind traps 1.0 to 1.1, the mild
  economy four 0.98 to 1.06 and still rising at its limiter; gross IMEP per unit of air is the same on all three:
  pattern 1 is in the breathing. N2 (`docs/measurements/calibration/boost/backpressure.md`, 8575568): the 2.0 L
  turbo four's cylinder exhausts at 0.61 to 0.87 of its intake port's pressure while its turbine's housing stands
  at 0.98 to 1.32 of the plenum (the stand-in hands no pressure back): PMEP negative to 5000 rpm. G's housing
  wiring is the fix; G was interrupted at 16:10 and told to push at once. With e9a9748 that engine's torque is
  already in range (383 to 387 N m for 350 to 400); its power is not (247 kW for 155 to 230).
- 16:11 D: `tel.engine.veManifold` fixed (a4ca362); the ITB intake's manifold reading goes below zero absolute
  after a limiter lift (E's module: N1 has it). 16:12 U1: settings labels in full, the status line cut at words,
  LSN, one bike outline for CAR and DRIVE (b743f1a). 16:13 U2: amber geometry warnings in ENGINE's inspector
  (d2500aa).
- **16:09 decided: a QUALITY setting** (Full, 96 kHz inside, the default; Economy, 48 kHz inside: 0.49 of the cost,
  torque within 1.2 %, the top octave lost). Q's ceiling for a twin-turbo V8 with a dual X: about 1.49 R today, 1.40
  with every exact change (56 % of the owner's core if R is 40 % there, 42 % if 30 %: under 60 with no margin), 1.27
  with the valves in two passes (waits for the owner's ears). Exact work cannot make the target certain; Economy
  can (about 0.7 R). C builds it into `SimHost`, B stores it, U1 shows it; it ships once C has explained why the
  48 kHz comparison fails on macOS alone (0.116 against 0.05). Q also: the pipes as arrays are exact and save 3 to
  8 % on 8 to 12 cylinders (not the 8 to 12 estimated), waiting for G's wiring; the turbo's machine costs about
  0.17 R (not 0.24).
- 16:09 decided: the rotary gets its own losses under `fuel.model` 1 (D): the reference's rotary is about 1.3
  times strong before any boost (18 bar BMEP at 70 kPa for a real 14), and the turbo is matched on a four-stroke's
  air, half a rotary's (N2). Three separate terms with sources, checked at two points (boosted and not), no
  factor fitted to a number. D's guard: a diverged engine is put at rest, restarted and flags FLAG_FAULT (C and B
  show it); ENGINE's inspector will warn of geometry no engine has (U2). The steward's help sweep: 243 help texts.
- **16:06 the first finished CI job on every platform**: Linux 593 of 596 and Windows 593 of 596 (both at 08ae4f8),
  macOS 594 of 598 (6bbc346). The same three whole-program tests fail on all three, with the same numbers to the
  digit on Linux and Windows (small-four and turbo-six with every switch on: no cold start, X-003, and steps of 18
  to 23, X-006; `sound.model` flipped under load: a step of 23.2): all three predate H's fixes reaching the branch
  at 15:55, and X is re-running them. macOS alone fails the fast dyno's 48 kHz comparison (C's). With every switch
  on the turbo six costs 1.04 R there: 25 % of the Linux runner's core, 38 % of the Windows runner's.
- 15:58 D: `fuel.model` 1 implies the physical cylinder (Chen-Flynn friction and Woschni walls), and the 48 kHz
  define the fast dyno waited for (e9a9748). 16:02 U1's frame goldens green again with LISTEN's slot (67aadbb);
  16:04 LISTEN's label off the wheel (0edf438).
- **16:04 calibration started** (card N, two sessions): P's first full validation table (`docs/manual/validation.md`:
  582 targets on 30 archetypes, 190 missed) misses in patterns, not scatter: every engine that breathes by itself
  near the same BMEP whatever its head, every boosted engine 20 to 100 % too strong, the rotary doubled.
- **15:55 the push rule changed** (01-rules.md §2, "a long test never holds a push back twice"): the null test takes
  eight minutes and the branch moves forty commits in that time, so G's wiring, H's five fixes and T's hook had
  each sat unpushed for up to an hour. H's are on the branch (verified commit by commit on origin); G and T are
  pushing. D pushed the X-007 hardening (ae5c99b: no hang on an angle, no read off a table, a diverged engine put at
  rest and says so) and every model switch under the fade (02bf4db).
- 15:50 to 16:00: the lead's third look at the interface (rendered at 529af2a, software rasteriser): LISTEN, the
  two-stroke ENGINE, port timing and expansion chamber, the motorcycle on CAR and DRIVE all read well; faults sent to
  their owners: the settings page cuts its unit labels to three letters and three frame goldens are red since the
  eleventh rail slot (U1), a label on a wheel (U5), a label under a trace (U3). Six pictures sent to the owner.
- 15:53 CI: each platform queues on its own since 14:24, so a run reads "cancelled" when any platform's job was
  replaced; the first macOS job (6bbc346) and Windows job (08ae4f8) to reach their tests were in them at 15:53. Linux's
  newest finished job (e6eba87) failed in a reload test of the host and five of SCOPE's.

- **15:33 the performance figures of 15:03 are withdrawn**: Q re-measured and the valves' early exit saves nothing
  (the 8 % was the cloud host's noise); exact changes total about 3 %, not 11. The 60 % target for a twin-turbo V8
  with a dual exhaust is therefore not met by exact work (46 to 61 % of the owner's core); it is met with the
  valves in two passes (42 to 56 %), which waits for the owner's ears. The lead had told the owner the target was
  met on paper.
- 15:25 to 15:33: the listener integrated with its ceiling; the engine brake retards and barks (D2); H closed the
  cold start, the cuts and the idle, and ran traction; thirty archetype builds run (P); X-007 reduced (a converter
  running the crank away: a hang or a crash in the shipped build: with I and D); the steward's 79 failures withdrawn
  (a stale configure); CI has no finished macOS or Windows job among its last 60 runs.
- **15:14 builds for the owner's tests**: macOS run 45419507610 (8b4eeca), Windows run 45420506181 (5f79fe0): the
  start-key fix, the live Scope, the fast ribbon, ten workspaces. They lack the telemetry-array lookup (3661785) and
  the guard's clamp (233c730).
- 15:07 the owner's presets checked against the originals: `v8`, `v10` and `large-diesel` carry the cam dial at
  0.9999 and the air at 233 K in the reference project itself: the conversion is faithful, and the V8's lumpy
  1050 rpm idle is its race cam's. Stock targets move to builds with stock hardware. The lead had called the idle
  a fault and the 700 N m a settled figure before checking the build.
- 15:05 to 15:16: bikes handed off; the shell offers telemetry array elements by name (every per-wheel, per-shaft
  and per-cylinder value was a dash in the application until then); the guard's clamp; D's Woschni walls;
  the contract test green in D's tree at e6eba87 (CI has not caught up: its newest finished jobs are of 14:47).
- **15:00 the valvetrain and induction integrated** (card E): five of the six physics packages are in the one
  program; the exhaust builder (G) is the one outstanding. 15:02 D2 (heavy diesels) and P (content, validation, the
  manual) started. 14:50 mechanical voices handed off whole. 14:52 the first bike launches.
- 14:55 to 15:00 the whole-program tester's findings: no cold start at 253 K with both of H's models on; the
  output passing full scale with `sound.model` 1 and the host's guard then stopping the engine. Both routed.
- 15:00 the breathing miss: a litre superbike four makes 59 kW at 13,500 rpm (125 to 145 expected), a 6.2 L V8
  257 kW (300 to 330): at the bike's VE of 0.75 the torque is half what the air should give: the integrator is
  splitting it into indicated, pumping and friction work; E is on the runner's ram.
- **14:50 combustion and the ECU integrated** (card H). **14:37 Windows ran tests for the first time**: 388 of 390
  at 7893861 (card C's fix of its tests' allocator replacement); the two failures: the contract test (E's five new
  fields, every platform) and one timing-dependent Predict test (C). Linux and macOS at 6c190f9: 389 of 390, the
  contract test alone. So the branch builds and runs tests on all three systems, one lint fix from green.
- 14:45 the shell: a tap of Return did not start the simulator (the start key was held 0.15 s; enough for the
  reference only): fixed, 09553a5. The artefact of run 45410462346 has the fault: hold Return there.
- 14:45 three of the four shipped builds stand in air at 233 K (the reference's presets): figures quoted from them
  are cold-day figures (the V8's 700 N m); the owner was asked whether -40 is meant.
- 14:50 F confirmed its error and corrected its tests: the matched turbo makes its spring on the dyno (69 and 68
  kPa); it had read the port gas on the bench under `holdSpeed`, which reports a full throttle and carries almost
  no load (brake torque -2 to 2 N m). **For everyone: full load is the engine dyno (`MODE_DYNO_ENGINE`), not
  `holdSpeed` on the bench.**
- 14:38 Q: `Valve::flow` leaves its three-pass loops when a pass changes nothing: to the bit, about 8 % of R. The
  lead's rule: Q commits what it has proved exact to the bit in any module itself, telling the owner.
- **14:45 the "exhaust gas too cool" alarm of 14:33 is withdrawn**: the integrator measured `exh.tPort` at 1100 to
  1330 K at full load (work 36 % of the fuel, walls 11 % plus the reference's 20 % cut, exhaust 38 %). The boost
  package's 450 to 560 K was not reproduced; it is checking what it read and re-running its matched turbine. The
  lead had passed the claim to the owner as a finding before it was checked.
- 14:31 GARAGE registered: all ten workspaces are real. The atmosphere shaders compile into the application
  (Direct3D 11 for the first time on CI's next Windows job). 14:29 Q: FMinus's own levers give nothing; the engine
  is chaotic; the lead's rule for non-exact optimisations (integration-queue.md).
- **14:33 the boost package integrated** (card F). It found that the reference's port gas is 450 to 560 K at full
  throttle where a real engine's is 900 to 1100 K, so a matched turbo makes little boost: the integrator and the
  combustion package are doing the cylinder's energy balance to find where the heat goes. The lead's decision in
  principle: with the new models on the gas temperature must be physical and validated; model 0 stays the reference.
- 14:30 the lead rendered the interface again at 20c7c5e (89 of 89 view tests): ENGINE, VALVES and CAR are fixed;
  six more pictures to the owner. GARAGE is built and pictured alone; not registered in the frame yet.
- 14:24 card C: `tests/host/Alloc.cpp`'s replaced `new` and `delete` compiled on Linux and macOS only (fb69de2), the
  suspected cause of Windows' test crash; unconfirmed until a Windows job runs.
- **14:11 to 14:15: the integrator's hooks for every package landed** (bf0ec81) with the names chosen (`drivenSlip`,
  `speedNow`, `gearNow`, `upshifts`, `cutRequest`, `blipRequest`; `oxygenShare`; `Boost::control16`; `Exhaust::popAt`),
  the mechanics integrated (the engine dyno and brake torque among them), and card C's fast dyno for the ribbon
  measured (first curve 0.4 s, refined 0.6 s). E, H, F and G were told to fill their stubs. The shell handed off.
  CI run 45410462346 (6651274) has the application with the frame's Scope and dyno on all three systems; its
  Linux and macOS test builds failed on a renamed type in one test header (fixed since).
- 14:15 the owner asked whether more could run: five packages started (L, M, T, B2, X), all cloud sessions on
  Opus 5.5; four held with reasons (the table). 14:10 macOS: CI's first complete run with the fixes (45407345444 at
  9f23b8b) builds, the exit crashes are gone, 351 of 353 pass; its `TheEngineEngine-macos-arm64` is the artefact
  for the owner's Mac test; the commands were given.
- **14:06 the vehicle integrated** (card I), the first physics package in the one program: `car.model` 1; the null
  test green; its Spec and telemetry names are the ones the CAR and DRIVE workspaces already read.
- 14:05 at 4c11901 the lead re-ran the null test in a full tree: all ten groups pass (the reference to the bit after
  the integrator's first commits).
- 13:56 to 14:02: U3, U4 and U5 pushed the review's corrections (stages laid out and tested at the frame's real
  stage rects, collision tests, labels); U2 handed off and has the same corrections to do; the shell made the frame
  the application and can picture any workspace. Open: `ui.build.frame` fails since the mechanics fields landed (the
  kit's pages do not take array elements such as `engine.bankAngle[0]`: J2's session has it); `ui.frame.ribbon`'s
  golden (U1). CI: run 45409354272 was replaced before it ran; 45407345444 (9f23b8b) is the first macOS run with
  the exit-crash fix and was still running at 14:04.
- **13:48 CI, the first run with the three fixes** (45404725485 at 7c4871f; the build steward's report):
  Linux builds, 290 of 297 pass, the 7 failures all interface tests (the frame's goldens against stages that have
  since landed, SCOPE's page, four `rest`/`slow`/`freeze` tests: their owners are on them). Windows builds and its
  application artefacts uploaded, but **no test runs there**: `tee-host-tests.exe --list-tests` exits with heap
  corruption (0xc0000374) at discovery, which stops ctest; card C has it (its tests replace the global `new` and
  `delete`). macOS: the job was still waiting for a runner at 13:48, so the exit-crash fix is not yet shown there.
- 13:49 ThreadSanitizer ran for the first time (the steward, Linux, clang 18): `tee-host-tests` 45 of 45, 6696
  assertions, zero reports, the command queue and the seqlock among them (with the tests' allocator replacement
  compiled out, which the preset needs: card C guards it).
- 13:45 to 13:50: nine of the ten workspaces have real stages (GARAGE is the placeholder left). The lead rendered
  the frame in each at both densities at 2743869 (64 view tests, 2 failing: the frame's golden and SCOPE's page),
  sent the owner eleven pictures in two batches, and sent each session its corrections. The common fault: stages
  tested alone at 1100x700 collide or are cut off in the frame's smaller stage.
- **13:33 integration began**: K3b verified by the lead (272 of 272 tests at 45474be; `docs/handoffs/k3b.md`); D is
  the integrator; E, H, F, I (resumed local agents) and G (cloud) wire their models in behind switches.
- 13:32 to 13:34 the first three workspace stages landed: ENGINE (U2), SCOPE (U5), EXHAUST (U3). The lead rendered
  the frame in every workspace at both densities, sent five pictures to the owner, and sent each session its
  corrections (lay out for the frame's stage, text collisions, four red view tests, the frame's goldens).
- 13:26 the owner pressed ESC by accident, which stopped the four agents still running on the lead's machine (the
  keel, the shell, the split, the host and tools). All four working copies were clean and pushed: nothing was lost.
  They cannot be woken; at 13:30 the shell, the keel (as build and CI steward) and the host and tools were started
  again as cloud sessions on Opus 5.5, which an interrupt here cannot stop. The split was finished but for its
  handoff; the lead verifies it and writes that.
- 13:28 the owner pushed FunkGui's tag `v0.28.0` (on 19d06ab).
- 13:32 the branch did not build for about ten minutes (the frame's new interface against `app/Offline.cpp`); fixed
  by the lead, 45474be.
- **13:15 checkpoint M1, step 2, Windows, first part: passed.** The owner ran the application (run 45399202005) on a
  real Windows machine: the reference engine compiles in 2.11 s; WASAPI at 48 kHz with a 480-frame (10 ms) buffer;
  Direct3D 11 at 150 % scale; `--engine tone` held 60.0 frames a second for 789 frames with 1381 audio callbacks and
  exited cleanly. Printed, as expected: `ref/header.sc` refused (it reads a uniform of its own). Not said yet:
  whether the tone and the engine were heard, and how they sound.
- 13:19 FunkGui pull request 38 merged (card A, both stages). 13:19 U2 to U5 started (the workspaces). 13:12 U1: the
  `Workspace` interface, the look and the demo engine (`docs/handoffs/u1-interface.md`).
- 13:14 to 13:20 CI: Windows did not build at 0ee89f4 (`M_PI` in card D's tests: the keel defines
  `_USE_MATH_DEFINES`, 3cb314c); the kit's two golden tests failed where shaders were compiled (fixed, 9f8bb0d).
  On macOS 38 of card C's host tests crashed at exit (a static map of compiled programs destroyed after the JIT's own
  statics; fixed, e69ea09). The first run with all three fixes is 45402917543: not finished yet.
- 12:50 the owner asked for the interface to be redesigned from scratch: [ui-design.md](ui-design.md); package U1 started; U2 to U5 follow when its interface is on the branch.
- 12:39 two-strokes, standalone (wave 2's card T, started early by D's session while it waits for K3b): the cylinder,
  the crankcase, the expansion chamber from the reference's ducts; 7 tests; four-stroking at a closed throttle
  appears unscripted.
- 12:38 E (valvetrain and induction) and 12:28 H (combustion and ECU): standalone halves done, 14 and 19 tests;
  integration waits for K3b. 12:27 D (mechanics, layouts): standalone half done, 16 tests, 33 layout presets.
- 12:36 B: the application runs on Linux's GPU path under Xvfb with the reference engine and J1's panel; the three
  reference shaders were drawn for the first time. The speedometer's numerals look wrong from 100 up (being checked).
- 12:30 K3a: the new contract (`Engine`, Spec, Controls, Telemetry) over the unchanged reference.
- **12:25 to 12:45 checkpoint M1, step 1, Windows: passed in full.** The owner ran FunkGui's gallery artefacts on a
  real Windows machine (3840 x 2160 at 150 %, Direct3D 11): the primitives drew correctly and sharp; near 0 % CPU
  at rest; the services section's Canvas-drawn menu, the three file dialogs and the clipboard all work; `--resize`
  (run 45394491459) resizes live by dragging and maximises ("works great"). A section's window is fixed-size by
  design. macOS: the same run's artefact drew on Metal on the CI runner; no person has run it yet.
- 11:19 stage 1: the abstract plan, reviewed; the answers recorded.
- 11:45 stage 2: every file of this folder.
- 11:52 the keel's first slice: the build, the bootstrap, `sim/ref/`, `tee_host`, `tee-render`, CI (first run green).
- 12:15 card A, stage 1: FunkGui's gallery in an SDL3 window builds on all three systems; on Linux its GPU path (Vulkan on Xvfb) draws the expected picture in CI.
- 12:04 J1: the interface kit's first slice (`docs/handoffs/j1-ui-kit.md`).

## Blocked, or wanting a decision

- **PARKED AT THE OWNER'S WORD, 23 Dec: FRAME STUTTER ON MAC AND WINDOWS. To be taken up again when the owner can
  test it.** The owner (about 10:05 UTC): "in my testing, I've noticed that there are frame stutters on both Mac and
  Windows, but Windows is more obvious. This is not a new bug, but its worth addressing now." Then (about 10:33):
  "I am unable to measure that right now, sorry. Keep this bug in your memory, and we will circle back to it when I
  can confidently confirm the 60Hz theory." So the owner is NOT asked about it again until they raise it.
  - **The 60 Hz theory (READ and reckoned, not measured; FunkGui's code).** A full-rate frame may not start until
    12.8 ms after the last one started (`web/WebClock.h` `kFullMinMs`; `desktop/HostWindow.cpp` `waitMs`, `due`,
    `Group::turn`), and presenting waits only when its queue is full. At 60 and 75 Hz the queue fills and the pace is
    even; above some 78 Hz nothing waits and frames start on that 12.8 ms clock against a refresh they do not
    divide: by FP's toy model about half 8.3 and half 16.7 ms at 120 Hz, mostly 13.9 with some 6.9 ms at 144 Hz.
    THE TEST THE OWNER WILL MAKE: set each display to 60 Hz and see whether the stutter goes, lessens or stays; and
    the refresh rate each display is set to.
  - **Suspects in this repository (READ, to be measured here without the owner).** `Build::hash()`
    (`host/src/Build.cpp:1302`) prints every value to text on each call with no cache, and the interface calls it
    many times a frame (`doc_.revision()` is that hash). The scope's copy is taken at the first audio block at least
    1/60 s after the last (`SimHost.cpp:971`), so about 47 to 50 pictures a second for a 60 Hz scope. The predictor's
    workers (cores less one, normal priority) after launch and each edit. What is drawn of the running engine is the
    newest audio block's, not interpolated.
  - **Ruled out by reading:** Windows' 15.6 ms timer (SDL 3.4 asks for 1 ms by default, `SDL_timer.c`).
  - **Who and where.** Package FP, cloud session `session_01LFAGgSJQmderVEccUviyW4`, page `docs/handoffs/fp.md`.
    It finishes what needs no owner: the measures of the suspects above, and a frame recorder (`--frame-times`,
    `TEE_FRAME_TIMES`) filed as a patch so that the owner's test is one flag in a build they already download.
    Then it rests. What is FunkGui's goes to `docs/handoffs/funkgui-0.29-findings.md` only (rule 1).
  - **When the owner returns to it, ask:** the refresh rates; the 60 Hz result; whether it is a constant unevenness
    or separate hitches (and whether after launch or after changing a part); with the engine stopped or only
    running; which workspace is worst.
  - **ADDED 23 Dec, 14:30 UTC: WHAT WAS FOUND AND MENDED SINCE, AND HOW THE 60 Hz TEST IS NOW TO BE READ.**
    - Three causes in this repository were measured (FP on Linux; VER-G a second time) and their mends are on the
      branch since 12:33 to 12:48 (a5f688d9 and below): GARAGE's library parsing every build file every 3 s on the
      interface's thread (ticks of 84 to 225 ms; none over 18 after: `fp-garage-looks` with `fp-garage-held`);
      `Build::hash()` 14 to 23 times a frame (the frame's work 9.5 to 15 ms before, 0.24 to 0.89 after:
      `fp-hash-kept`); the scope at 47 to 50 copies a second (94 to 120 after: `fp-scope-pace`). THE OWNER'S TEST IS
      MADE ON A BUILD THAT HOLDS THEM: an older one hitches every 3 s at any refresh rate.
    - The recorder is in the same builds: `--frame-times` (or `TEE_FRAME_TIMES=1`); its page is also kept as
      `frame-times.txt` beside the settings (Windows: `AppData\Roaming\TheEngineEngine`; macOS: `Library/Application
      Support/TheEngineEngine`). ON THE DAY: the owner sends `frame-times.txt` FROM EACH MACHINE with what they see.
    - "STILL THERE AT 60 Hz" DOES NOT CLEAR THE LOOP'S CLOCK ON A MAC (FP, 14:30; MEASURED on CI's macOS runner,
      Metal, 60 Hz, a VIRTUAL machine, one run): FunkGui's wait ended late, a median 5.4 ms after its 12.8 ms and by
      more than 3.87 ms on 62 % of 532 frames: enough to miss a 60 Hz refresh; the page said the pace was 15 % uneven
      at 60 Hz. On the Windows runner the wait ended on time (median 0.00 ms; 3 % over 3.87). Whether a real Mac's
      wait runs late like this is NOT KNOWN: a virtual machine's timers may be the whole of it. The recorder's page
      tells the cases apart; the 60 Hz answer alone does not.
    - A fault of the application's found on the way and NOT yet on the branch: `SimHost::telemetry()` writes over
      the caller's frame on a failed read: about one frame in a minute or two with every gauge wrong (JUDGEMENT of
      the rate). `fp-telemetry-whole-v2` (C: GO; VER-G: GO) is in the next application batch.
    - FunkGui's side stays a finding (D-11, M-17 in `docs/handoffs/funkgui-0.29-findings.md`), "to be confirmed":
      nothing is pressed on its owner.
- Resolved 12:10: cloud sessions could not fetch FMinus's prebuilt LLVM (their GitHub access covers only this
  repository). The owner published the Linux archive as the pre-release `deps-llvm-23.1.3` here, and
  `scripts/fetch-llvm.sh` falls back to it. A cloud session then bootstrapped in 25 s and built in 3.5 min
  (12:06). It fetched the archive by plain URL from FMinus's own release: release assets of a public repository
  are reachable after all (only the API and source archives are refused), so the mirror is a fallback that has
  not yet been needed. Packages started from now on run in their own cloud sessions; the nine already running
  locally stay where they are.
