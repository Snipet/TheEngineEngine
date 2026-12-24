# What a person is told when the engine stops (FP, 24 Dec)

Two parts. The first is today's own fault, and lands without anyone. The second goes over C's restart policy (`c-restart-policy.md`) once that is filed.

## 1. FILED: `patches/fp-status.patch`, sha256 `d8ac50c8ce08a38b5d7027458cc3081236ced866053743252a7fbc9f72b74168`

**The fault, SHOWN BY A RUN** (MEASURED, Linux, the real window; `sim/` with one line added, a sample past the host's guard while the pedal is on the floor). The guard restarted the engine 7 times while the pedal was down. Eight seconds after the last, with the engine running at 691 rpm, the status line said:

    error: the program was stopped

It would have said so until the application was closed, in place of the file, health and load words. **Why:** the host keeps the words of a restart (`stopReason`), the application took them for a stop, and it read them only while it had none.

**How often a person meets it: seldom** (READ). The simulator silences a sample that is not finite and tells the host itself (`FLAG_FAULT`), which this never touched. It takes the host's own guard, its bounds check or its loop budget; the last two are in a development build only.

**The mend.** A restart's words are a stop's only when the fresh instance failed too (`SimAdapter::why`). The application reads the stop each frame, and it goes when it is over. The restart is said for five seconds, "the engine faulted and was restarted", as the simulator's own is.
`tee-headless` still fails a run in which the guard tripped, now in words of its own. The window's machine run prints its status line at the end.

*Cases:* `SimAdapterTest.cpp` (the host's stand-in, a level that is not a number), and `shell.window.faulted`, the run above in the real window. Both red with the words taken for a stop again; the window's red on the old program too. Lint clean. The whole tier and `asan`: section 3's line. NOT RUN: macOS, Windows.
Its base is `fp-bake-reason` (the top of my stack); it touches none of the same lines. **VER-S: GO (24 Dec, 08:29 UTC).**

(Refiled 24 Dec, 07:25 UTC: the window's case lets the pedal go at the first restart. With C's policy under it the first version met three faults in a row, and was rightly stopped.)

## 2. FILED, over C's refile (`c-restart-policy.patch` bcfc9ebd): `patches/fp-fault-stop.patch`, sha256 `3daab93af1478393945e28fff4392d53921027442073cf846c298390e206bf4e`

C's words are "stopped: the engine faulted 3 times in a row (...): press start". What the application did with them, and where each cure belongs:

1. **The words were not on the screen.** The status shows a first line, "error: the program was stopped"; at 1100 wide it has no room at all, and where the load is too high its place is the Quality advice's. **The application's cure:** they have the status line's place while the stop lasts, over the load's and the bake's words, in the first form that fits whole: C's sentence; "stopped: the engine faulted 3 times in a row: press start"; "the engine stopped: press start".
2. **The engine read as running** (state 2 and its last speed), so START held past 1.4 s would have switched it off, and
3. **the assistant could not start it** ("already running"). **THE HOST'S CURE, settled with C (07:09 UTC):** a stopped engine's frame says off and 0 rpm. C's refile does it; my own version is gone, and my case holds C's in the real `sim/`.

**The assistant.** `get_status` gives `stoppedByFaults`, C's sentence, and says the gauges are the engine's last moment. A stop asked of it: "already stopped, by its own faults". **A start it presses after such a stop is pressed, and never silently:** the answer has `wasStoppedByFaults` and a note to tell the owner, and is given only when the engine has run two seconds.
If the faults stop it again the answer is an error with the reason, and says not to start it again until the build is changed or the owner asks.

**Found on the way, and corrected.** I had said, from reading, that the nightly `shell.headless.fault.expected` "would go red" with C's patch alone. MEASURED: it goes red **some of the time**, 3 of 12, since the host's own thread writes the stop's words and a half-second render may end before it has. My first mend of it failed 2 of 12 as well: after a second start the words stand a moment longer than the stop.
Now the words count only while the engine is stopped (`SimAdapter::why`), and `--expect-fault` goes by the words: 40 of 40.

*Cases:* `FaultStopTest.cpp` (the application's own panel at 1100, driver and assistant, over a `sim/` that says FLAG_FAULT at every start while one field is over a bound: stopped, said, still stopped after eight seconds with a bake's writes between; START held two seconds runs it), and `shell.window.faultstop` (the real window, nobody touching it: stopped, still so ten seconds on, START, stopped again). Eight breaks, each red. To read: VER-S and VER-E; A for the assistant's lines (`Tools.cpp`, `ToolTable.cpp`).

**Who writes to the engine with no hand on it** (any write zeroes C's count). MEASURED, the real window: left alone for 60 s, the 452 fields as the program is attached and nothing after. With tables that are stale, for 150 s: the attach, then **one moment, 121 s in, as the bake landed: four fields** (the two tables' keys and switches; the tables came out as they were). So a landing bake clears the count once, and nothing in the application writes from frame to frame.

## 3. FILED: the bake's reason at every width: `patches/fp-reason-line.patch`, sha256 `b8a875989627017b275871fe665bf5d943e4a9c08b0e19007e708d9ce526243f`, over `fp-status`

The lead's ruling, 06:53 UTC. "restarted: compression changed" was dropped whole at 1100. Where it does not fit after the count it has **the line below, whole**, the longest field's name too ("Restarted: Friction: rings and skirts by piston speed changed" becomes "Friction: rings and skirts by piston speed changed").
**While old tables are in use** that line is theirs, and the two cannot both have it: the reason has it for its **first six seconds**, then the tables. JUDGEMENT: the reason is news, of an edit just made; the tables are a state that lasts for the whole bake.
And `waitingOn()`, which the assistant's `get_status` gives, now carries it: "the bake (baking the spark map 12 of 80, restarted: compression changed)" (B's find).
*Cases:* `frame.bake.stale` and `frame.settled`. Five breaks, each red. Lint clean. VER-E to read.

**The whole default tier: 1094 of 1094 (1254 s). `asan`: 494 of 494.** MEASURED, Linux, ended 07:50 UTC, on the fifteen, `fp-load-warnings-v6`, `fp-cells-bound`, `fp-bake-reason`, `fp-status` and `fp-reason-line` (my local 44822d6). Not run: nightly, tsan, macOS, Windows.

## 4. FILED: the resting words: `patches/fp-rest-words.patch`, sha256 `001002b7da3f93bab322cfc6ce5b9186cd4281b24afeeb0d6116705443a50c0e`, over `fp-reason-line`

B's find, the lead's word of 07:30 UTC. "Bakes once your edits rest" was said of a bake begun by a change of QUALITY, with no edit made. It was as false of a build opened with stale tables, and the status cannot tell which began the bake (READ, `Bake.cpp`). So one form that is true of each: **"Bakes in a moment"** (the wait is 1.5 s, at the most 15 s; each change starts it again).
`waitingOn()` says "the rest before the bake begins", and carries the reason while the bake rests and while its tables are taken in, as while it bakes: "the rest before the bake begins (restarted: QUALITY changed)". And "kept, unchanged by the edit" is "kept, still current".
*Case:* `frame.bake.stale` with B's reason, resting, no edit: neither line nor `waitingOn()` says "edit". Red with the old words. `ui`, `tests`; VER-E to read.

## 5. For B: what the engine must tell a person, in the status line's place

`Controls::status()` has **no room at 1100**: with no bake running the status line is not laid out there at all (its width is what the name leaves of 420 px, which is none), and a bake's words go before it. The second line of section 3 is the bake's alone. So "the engine is not starting: ..." should not go that way.
`fp-fault-stop` has the place for it: `FrameServices::engineSaid`, the sentence in the forms it can take, the longest first, each ending with what to do or where to look. The first that fits **whole** has the status line's place, over the load's words, the bake's and the Quality advice; at 1100 that is two lines of some 40 characters.
"the engine is not starting: second exhaust event at the firing top" (66) fits it in two lines by that count; a shorter form under it is still owed for a longer reason, and "the engine is not starting" last. Supplied in `app/Offline.cpp`, after the faults' stop, which goes first.

## 6. FILED: a true stop is always said: `patches/fp-stop-words.patch`, sha256 `bf0f2de66f565ebd7e8c5217016123c11eb9792ecd8f56eb6340c58a5318e779`, over `fp-fault-stop`

VER-S's finding, the lead's word of 08:30 UTC: a real stop ("a fresh instance failed too") that is not said to the person passed every case. The rule is now a function of its own, `SimAdapter::stopOf(words, faultStopped)`, and "shell: which of the host's words are a stop" gives it each of the host's words:
the guard's, the bounds check's, the loop budget's and the simulator's own restart are no stop; each of the first three with "a fresh instance failed too" is, and that alone, without its leading "; " (VER-S's (b)); so is a new instance that failed; the restart policy's stop is one while it lasts, whatever the last fault was.
Five breaks, each red. `shell.window.faultstop` also goes red on a stop latched and read once (VER-S's s4). MEASURED.

**`fp-fault-stop` must not land without it.** On `fp-fault-stop` alone, `fp-status`'s own case ("an engine the host's guard restarted is not said to be stopped") is RED: it held its bad value through three faults, and C's policy then stops the engine, rightly. I had not run that case on that top. The case now puts the value right at the first restart. I stopped the full run on `fp-fault-stop` unfinished when I found this, so there is no result for it.

Run on it: `tee-shell-tests` 97 cases, `shell.headless.fault*`, `shell.window.fault*`, `FaultStopTest`: green. Lint clean. The whole tier and `asan` on this top (my local 03f2feb), ended 08:59 UTC: **1098 of 1099 and 493 of 494: RED, one test, the same in each**, `ui.frames.checked` (section 7). It touches `shell/player/SimAdapter.h`, `.cpp` and its test, nothing of the assistant's. VER-S to read.

## 7. FILED: `patches/fp-draw-checked.patch`, sha256 `987be65a7816ebd97e3cf3b3c0dd73275b9865a33a0350eccafccce3c0176a74`, over `fp-stop-words`

`ui.frames.checked` found a frame drawn around the check for refused Canvas calls: one line of `GarageLoadTest.cpp`, mine, from `fp-load-follow`. It draws through `TEE_DRAW` now. A test's line only, nothing of the program. **`fp-load-follow` and all over it are red without this one.** I had run the cases I wrote and not that test.
Run: `ui.frames.checked`, `shell.app.entries`, GARAGE's 14 cases green; with the check made to refuse, that case is red. Lint clean. 

**The whole default tier: 1099 of 1099 (1380 s). `asan`: 494 of 494.** MEASURED, Linux, ended 09:27 UTC, on all 26 patches through this one, C's restart policy among them (my local 4993af8). Not run: nightly, tsan, macOS, Windows, and A's `a-fault-stop-bound`, which comes over it.

## 8. FILED for after the landing: `patches/fp-followup.patch`, sha256 `7c615d1c5a65c1d0e45d38798594a85c29f683faec6e93992e602cee11ddac3f`, over `fp-draw-checked`

Not needed for the round. The reviewers' LOWs, each now with a case that is red with its break (seven of seven, MEASURED):

- **The bake's count keeps its total at 1100** (VER-E): "Baking the spark map again 22 of" is "Baking spark map again 22 of 64" there; shorter still, "Baking 22 of 64". The one change to the program (`ui/`).
- The bake's reason has the second line for its six seconds; an engine's stop goes before a load's sentence, which comes back after it; the stop's words go with the stop, not a moment later (VER-E).
- Save does not ask of a part's cut values (m12), nor of a file written while the chooser was open (m14), nor of a build loaded by other hands (m21) (VER-S).

Left without a case, and why: **m17** is caught already. **m19** (the assistant gives every load's lines): `load_build` loads whole builds only, and a whole load leaves no earlier one's lines, so the check has nothing to stop today (READ). **`engineSaid` said for any stop** (VER-E): see the next line.
A knock-limit table malformed in the file, written over by a bake, loses its line and Save does not ask: the table is a bake's own product, and the bake has just made a good one (JUDGEMENT: leave it).

## 9. FILED for after the landing: a stop with no engine left: `patches/fp-true-stop.patch`, sha256 `17e957cd4f4bc83d8931426972b5a33e9d9af7837e5dea440485ff59a3463ca9`, over `fp-followup`

The hole found while writing section 8, the lead's word of 09:40 UTC. "...; a fresh instance failed too" was not in `engineSaid`, so at 1100 the frame did not say it.

**By a run first** (MEASURED, `tee-headless --checks`, 1100x700, a `sim/` that fails a bounds check while running and in every fresh `init` while a field is over a bound): the engine is silent, the picture says 707 rpm and "This build is heavy for this machine", and nothing of the stop.
**Only a run with `--checks`, the developer's option, can have it.** A fresh instance is only ever refused there (READ, `SimHost::makeLive`), and the same `sim/` without `--checks` plays on (MEASURED). So no person who starts the application plainly meets it. I had not said that when I called it a hole.
**What helps is a restart of the application, not another build:** with the field put right and START pressed, still silent (MEASURED); the host does not try again (READ).

So the forms, each ending with that: the reason whole; "Engine::process failed a bounds check: restart the application" (two lines at 1100); "the engine stopped: restart the application". `engineSaid` now has every stop `why()` tells. Case: "app: an engine with no instance to run...", three breaks red. Application cases, `shell.window.fault*`, `ui.frames.checked`: green; lint clean. The whole tier not run on it.
**Not mended, LOW, C's if anyone's:** the gauges keep the dead engine's last figures (707 rpm), and by the same telemetry the assistant would be told "running" (READ).

**For B:** "the engine is not starting" goes after these: `engineSaid` gives `why()`'s forms when there are any, else yours. In `app/Offline.cpp`, one lambda.

## Card A's read of the assistant's side (24 Dec, on fp-fault-stop.patch 3daab93a over c-restart-policy bcfc9ebd)

**Verdict: GO on (1), (2) and the no-op half of (4); NOT GO on (3) as written: the bound is said once and not held.**

1. **get_status while stopped by faults: holds.** `engine` reads "stopped" (the key's own word), `stoppedByFaults` gives the
   stop and its last reason (a reason naming a path loses its parenthesis), `gaugesNote` says the gauges are the last
   moment's. `engine` stop answers "already stopped, by its own faults: nothing was pressed"; a start is never answered
   "already running" (state is "stopped"). Low, not blocking: the reason is the simulator's own text; pass it through
   `fileText()` as every other string the tools return (one call, at `faultStop`'s return).
2. **A start after such a stop: holds on the success path only.** `wasStoppedByFaults` and "tell the owner why it had
   stopped" come with a start that runs. The other two ends of the same call, the owner taking the key and "did not
   start within 10 s", carry nothing of it. Low: put `wasStoppedByFaults` on those two replies too (`p->stoppedBefore`).
3. **Stopped again: the bound is advisory, and no case holds it.** The words "do not start it again until the build is
   changed or the owner asks" are in that one error only. They are not in the tool's description, nor in the chat's
   prompt or Claude Desktop's instructions, so they do not survive the next conversation or a summary. And nothing
   refuses a second start: the next `engine start` presses the key again, three more faults through the owner's
   speakers, and again. The owner's leave of 29 Nov is "start and stop the engine" when asked, not a loop. **Proposed
   mend (assistant/, mine to write if you like):** when Claude's start ends "stopped again", Tools keeps the build's
   `hash()` at that moment; a start of Claude's is then REFUSED, in words, while the engine is stopped by its faults
   and the build's hash is still that one ("the engine's faults stopped it after Claude's last start, and the build has
   not changed since: change the build, or the owner starts it"). The owner's own START, which runs it, ends the stop and
   so the refusal. The description says the rule. Case: start → stopped again; a second start refused, nothing pressed;
   a real change → a start presses again.
4. **A write that only looks like an edit: the no-op holds, the round trip does not.** A `set_fields` whose values are
   already so never reaches the host (`Build::change` returns on an equal value), so it clears nothing. But a set and a
   set back are two real edits by C's rule: the count clears and the build is as it was. With (3) as written the model
   could do that between starts; with the mend in (3) it cannot gain a start by it, since the hash compares what the
   build IS, not whether it was written.

## FP's read of A's `a-fault-stop-bound.patch` (d8bd3abb), 24 Dec, 10:02 UTC: GO

Read whole, over `fp-draw-checked`; it applies plain there. (3) is mended: the bound is held by the tool, not only said, and lifted by what the build IS or by the owner's own START. VER-S's count of faults is in place of the clock, with its no-audio case. `fileText()` and `wasStoppedByFaults` are where A's own LOWs asked for them.
Two things, LOW, neither in the way (READ): the flag the stop is read by and the count of faults come by two roads (the host's flag; the telemetry's newest copy), so a start asked within about a block of the stop itself could take the old stop for a new one, and be refused next time. And A's (a), a landing bake lifts the bound once: agreed, a bake writes once a change.

**THE ROUND'S LINE. The whole default tier: 1099 of 1099 (1628 s). `asan`: 494 of 494.** MEASURED, Linux, ended 10:31 UTC, on all 27 patches: the 26 through `fp-draw-checked`, then `a-fault-stop-bound` (my local b11640c). Not run: nightly, tsan, macOS, Windows, a real screen.

**`fp-followup` and `fp-true-stop` over the 27: the whole default tier 1099 of 1099, `asan` 494 of 494** (my local e09fba5). MEASURED, Linux, 24 Dec, started 10:31 UTC. `a-fault-stop-cases` (23f5890d) is not in that run; both apply plain over it.

**The round after, first form** (the 27, `a-fault-stop-cases-v2`, `fp-followup`, `fp-true-stop`): the whole default tier 1100 of 1100 (1447 s), `asan` 494 of 494 (my local 32196fb). MEASURED, Linux, ended 12:28 UTC. Replaced by section 10's order, which changes tests only.

## 10. FILED, IN THE APPLICATION'S ROUND, the 28th: `patches/fp-case-folders.patch`, sha256 `1382431c1d63a44a04efb487fad040f00d7733453eea83ab8c68c40631ad2698`, directly over `a-fault-stop-bound`

VER-S's find, the lead's ruling of 12:20 UTC: `FaultStopTest`'s cases made their simulator in one folder, and ctest runs the entries that hold them side by side: a red by chance. Each case now has a folder of its own name (`tests/shell/app/CaseName.h`), the same every run. Tests only.
The break: two such cases started together, three at a time, three rounds, on the code before: 6 of 9 red. After: ten rounds of two, 20 of 20 green. MEASURED.

**The rest of `tests/shell/app/`, every case that writes to a fixed place under `out/`:**
| Place | Written by | Shared? |
|---|---|---|
| `fault-stop-sim` | every `Rig` of FaultStopTest | YES: mended |
| `app-bake-stale.json` | four `[bake]` cases of GarageLoadTest | YES: `shell.app.bake.1` to `.3` hold a lock, but the fourth is nightly, in `shell.app.cases.nightly`, which does not: a run of both tiers together could cross them. Mended the same way. The lock stays: three real bakes side by side are another load (its comment in `CMakeLists.txt` gives the old reason; left, as B's hunk is in that file) |
| `bake-close`, `window-state`, `save-cut`, `drop-utf8`, `save-as-taken`, `document-file`, `menu-record` | one case each | no |
| the settings' and the user's folders | by entry (`app-settings-...`, `app-user-...`) | no |

**Over it:** `a-fault-stop-cases-v2` and `fp-followup` plain. `fp-true-stop` NOT (one line of the same function): refiled as `patches/fp-true-stop-v2.patch`, sha256 `2587d3b90c5e8f557e53700262452e59c720aee1e13bfce7bc77d1b26e5d5c8e`; its change to `app/` is the same to the letter, and `fp-true-stop` is replaced. On that whole stack `tee-shell-app-tests`' 29 "app:" cases are green, lint clean.

**THE ROUND'S LINE, THE 28. The whole default tier: 1099 of 1099 (1319 s). `asan`: 494 of 494 (467 s).** MEASURED, Linux, ended 13:03 UTC (my local a7ac39a), `shell.app.cases.1` to `.5` side by side in it. Not run: nightly, tsan, macOS, Windows, a real screen, and the round's other files.
**The stack after** (over the 28: `a-fault-stop-cases-v2`, `fp-followup`, `fp-true-stop-v2`): **1100 of 1100 (1251 s), `asan` 494 of 494** (my local f734023). MEASURED, Linux, started 13:03 UTC.

