# IE-1: the interface under the handles (22 Dec 2026)

**THE EIGHT ARE ON THE BRANCH since 22 Dec, 14:40 UTC** (`3db2867e..d606f5e4`, on the lead's word): `3ad82bdd`, `bebff816`, `344f2d16`, `23f388c1`, `1e128b50`, `17c3ce97`, `12ff884a`, `36d58d8f`, in the
order of the table. Sixteen nightly cases on the eight exactly as filed before the push: **16 of 16**.

**THE FOUR AFTER THEM ARE ON THE BRANCH since 22 Dec, 16:42 UTC** (`ae3fe1fb..4b708a1a`, on the lead's word): `0eb51abf`, `d5d9b88a`, `78cc1ae6`, `be7e550e`, in the order of their table. Built once more on the merged tree
(`865935b5`; only documents between it and the push): no warning, `ui.*` 378 of 378. The whole tier, the application's tree and the nightly cases were not run on that merged tree.

**ALL EIGHT ARE THROUGH, 22 Dec, 14:08 UTC: whole dev tier 773 of 773, the application's window tests 17 of 17.** The eighth, `ie1-table-left`, is as filed at `e8efd614`. The seven are as filed at `ac8a6f5f` (MENDED). Apply in this order with `git am`;
**all eight land in one push** (the lead's ruling, 13:49): none of them was built or tested without those after it. Base `a9f28d6`; all eight applied in order on the tip `246e663d`.

| # | `patches/` | What | sha256 |
|---|---|---|---|
| 1 | `ie1-fielddoc-gesture.patch` | A document says whether a gesture is open, and takes one back | `bf25897011d76b0178f9488614c7bf90c716ece9c34c378eb0fa5b6b71aaa3f4` |
| 2 | `ie1-before-curve.patch` | The curve shown as "before" is the one from when a drag began | `9f3628ed5834e977c9b64f467e8b8652b2e53a7ee5e80523ad9169ffe18bfb34` |
| 3 | `ie1-handle-keys.patch` | Test cases only: who has the keyboard at a handle | `4c466981527c83003ff4cb2a6764b3efc25cf65a737a6a94f0fb04210f19d5a2` |
| 4 | `ie1-undo-in-gesture.patch` | Undo and redo do nothing while a control is held; a burst of steps is closed first | `c43b46faeb3e3f334171aa7741a1fec79abca845f7a5c21f547a05dd3a2c6b47` |
| 5 | `ie1-f6.patch` | F6 moves the keyboard between the inspector and the stage | `ca3523b7da543c3014113adf5a7dc26762ff8c2ac0bae801d7c51eeae6eabefb` |
| 6 | `ie1-shift-in-a-drag.patch` | A Shift pressed in a drag is the drag's, not the clutch's (`app/`, on the lead's word) | `a1ce298bb23662be2c34903b272314ec08547a47b615ca3b37a122d26ba56fcd` |
| 7 | `ie1-card-on-handle.patch` | A press that a handle takes opens no card (`Workspace::onHandle`) | `527815e72c85bcc3ed4fd6cfef6f15afbacb88c1a3c0e8f12f1ee3dabf632830` |
| 8 | `ie1-table-left.patch` | A page gone within half a second of a step on it no longer kills undo | `1022e911da4e140f8dc0f2e45d78e23405057c10c023ae78302bb89ca9132196` |

### The eighth, `ie1-table-left`

A burst of steps on a row or a table is a gesture until half a second of rest, and closes in its owner's own tick. When the page goes first, nobody closes it, and undo is broken for the rest
of the session. **This is in today's application, not from the seven** (VER-E measured the base; the files are the same on `main`): without a guard undo takes back older steps, with one it
does nothing. The host's guard is on the branch since `fecf6ce0`. The frame now closes the inspector's bursts before it leaves a page or makes the pages again.

| How the page goes | Before (measured) | Case |
|---|---|---|
| A notch of the wheel, or a controller's step, on the cylinders, the displacement or the bore: the step itself makes the page again (VER-E's finding) | open for good | `build.row.remade` |
| A table stepped by a controller, then left: back, another page, another workspace, the settings | open for good | `build.table.left` |

Broken once each: `makeInspector` without the call fails `build.row.remade` and two ways of `build.table.left`; `showInspectorPage` without it, the other two.

**Other ways a page or a panel can go, by reading; no case tries these after a burst:** the units changed, a selection, an action's row: all go through `makeInspector`, covered. The stage's
own bursts when another workspace is shown: `Panes::set` calls `closeGestures()` on a pane that leaves. The part's card closed: a hidden item is still ticked, so the burst rests. **Not covered by the eighth, cured by `ie1-bursts-chat-window` below:** the
chat opened without the pointer (by the keyboard, or an accessibility press) within the half second: the row's page is not ticked until the chat closes, and undo waits until then. The window minimised in the
half second: the same, until it is back. The window's quit: nothing is lost but the step. A stage's item destroyed with its burst open: its owner's (the lead asks IE-2).

**Run so far, on the eight (`15c5cab`, the same tree as filed):** the application's tree built, its window tests **17 of 17**; the whole dev tier **773 of 773**, 1011 s (`host.sim.bakes` and
`shell.app.window` passed; no golden moved; no warning in our sources; lint ok). The two new cases run inside `ui.build`, so the number is the seven's. The nightly cases on the eight: 16 of 16.

### What was built and run on the seven alone, `ed4d00f` (exactly as filed; Linux)

| Build | What ran | Result |
|---|---|---|
| The application's tree: `build-app`, the dev preset with `TEE_BUILD_APP=ON`; targets TheEngineEngine, tee-headless, tee-shell-window-tests, tee-mcp | Its window tests on Xvfb with software Vulkan: `ctest --test-dir build-app -R '^shell\.(window\|probe)\.' -LE '^nightly$'` | **17 of 17**, 142 s |
| `build-dev`, the dev preset | The whole default tier | **773 of 773**, 1066 s; `host.sim.bakes` and `shell.app.window` passed; no golden moved; no warning in our sources; lint ok |
| `build-dev` | Sixteen nightly cases, on `753f7f3` (the same but for the shared wiring in `app/` and a comment) | **16 of 16**, 539 s |

**Which build compiled each changed file.** `app/Main.cpp`: **the application's tree only.** The other sources and headers in `app/` and `ui/`: both. The test files: `build-dev`
only (their targets were not built in the application's tree). **The dev preset never compiles the application**, so no dev tier says anything of `app/Main.cpp`; my earlier filings did
not say so. Also compiled only there: `app/WindowCommands.cpp`, `app/InputProbe.cpp`, `tests/shell/app/WindowPostTest.cpp`.

**Not run:** a Shift held in a pointer's drag in the running window (no window test drags; the rule is held by `app::frameParts`, which `app/Main.cpp` and `KeysTypingTest.cpp` share);
macOS; Windows; the seven built on today's tip.

The nightly cases: `ui.frame.pictures`; `ui.dyno.sheet.pictures`, `.framestages.pictures`; `ui.build.reverse`, `.inspect.pictures`, `.rows.pictures`,
`.rows.focus.pictures`, `.dyno.unsteady.pictures`, `.tunenightly`; `shell.app.cases.nightly`, `shell.app.pilot.bake`; `shell.workspace.engine`, `.valves`, `.dyno`, `.drive`, `.scope`.

**What changed since the filing of 12:09:** a burst of steps (the wheel, the arrows, a controller; a gesture until half a second of rest) swallowed an undo or
an F6 that came right after it (the reviewer's finding, with IE-2's handle). `AppFrame::closeBursts()` closes it before an undo, a redo, F6, and every press of the
pointer (else a wheel step and the drag after it were one step; IE-2's finding). It leaves a drag held by the pointer alone. Patch 1 gained a
test, `fielddoc.abandon.after`, and no code. It does not reach a stage in a window of its own: today only SCOPE has one, and it edits nothing.

*Package IE-1 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 5 and 6): `ui/kit/bind`,
`ui/app` and their tests. Patches only; no code pushed.*

## After the eight: four more, filed 22 Dec, 14:25 UTC, landed 16:42

In this order over the eight. **Whole dev tier 780 of 780**, 888 s (Linux; `26f5ab2`, exactly as filed; no golden moved; no warning; lint ok). All twelve, then IE-2's six, applied in order on
the tip `822784c0`, not built there. On `26f5ab2`: **the application's tree built,
its window tests 17 of 17**, 150 s; **the sixteen nightly cases 16 of 16**, 487 s. They landed in a push of their own, after VER-E's read (GO on each) and the lead's build.

**On the moved tip (15:54 UTC), Linux, both trees built with no warning in our sources, lint ok, the four's changes the same as filed:**

| The four over | Window tests | Whole dev tier |
|---|---|---|
| `327926c9` (W's five, M3's three) | 17 of 17 | **818 of 818**, 1028 s |
| `e20ee31d` (IE-2's four too) | 17 of 17 | **839 of 839**, 955 s |

The sixteen nightly cases on the second (`c251ac8`): **16 of 16**, 608 s.

| `patches/` | What | Tests | sha256 |
|---|---|---|---|
| `ie1-bursts-chat-window.patch` | A burst still resting is closed when the chat opens or the window loses the keyboard | `frame.burst.gone`; each line broken once | `62894959ab91cb40a78ac510b2e1331774f370f9bab92f6fec4c8e8864b97b57` |
| `ie1-frame-cases.patch` | Tests only: the reviewer's six breaks of the seven that failed no case, five of them held | `frame.card.burst`, `frame.chords`, `build.burst.table`; the five breaks fail them | `59e547bc47a5b4af35af0b22989819646521a4f95e05d6c9afd4ac9d6545d8bd` |
| `ie1-gesture-closed.patch` | Tests only: no scripted interaction leaves a gesture open (`tests/ui/GestureWatch.h`) | `gesture.watch`, `frame.gesture.closed`; two leaks put into the rows fail them | `ef5dbe6230cd90599ebfafd1a8393f6856a01566fe0ff67cf3722f33dfc3b8c8` |
| `ie1-shift-tab.patch` | Shift+Tab goes back through the stage's stops; Tab does nothing in a drag | `frame.shifttab`, `frame.tab.drag`; three breaks fail them | `053b8d9638177d1b84d9d88f15da25446f622908df61d326fd17e57b513a5a10` |

- **The right Shift** left out of the Shift rule fails no case: nothing is bound to that key today, so nobody could see it.
- **The inspector and Shift+Tab** (measured): its rows are one Tab stop, the arrows move between them, and Shift+Tab leaves for the frame's buttons. Nothing changed there.
- **The watch** is in `StageRig` (`ViewKit.h`), the frame's rigs in FrameTests, FrameA11yTests, ViewHostTests and HandleKeysTests, and the real Spec's (`BuildKit.h`). **A case that calls the frame directly,
  past the host, is not seen.** A leak tided over by input after input is told at the case's end, with the input it began at.

**For a rig of your own** (declare in this order: the watch outlives the host, and `end` runs first of all):

```cpp
std::unique_ptr<tee::test::GestureWatch> watch;
std::unique_ptr<funkgui::HeadlessHost> host;
tee::test::GestureWatch::End end;
// ... in the constructor, in place of the host over the Panel itself:
watch = std::make_unique<tee::test::GestureWatch>(*panel, doc, TEE_GESTURE_FAIL);   // under tests/ui/views; elsewhere a lambda that fails the case
host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
end.of(*watch);
```

## The reviewer's last gaps: tests only, filed 22 Dec, 16:49 UTC, landed 18:32 (`a561c6a7`, `630723a0..a561c6a7`)

`ie1-frame-cases-2.patch`, over the four, commit `f51aeaf`, sha256 `e75ca90be80d16d058e73fa1261613f7da6b3a28cd029914a148742fd0190e6d`. One file, `tests/ui/views/HandleKeysTests.cpp`; no code changed. **Whole dev tier 845 of 845**, 1014 s (Linux; `f51aeaf`, exactly as filed; no warning; lint ok). Not run: the application's tree, the nightly cases.

| Case | Fails when (each broken once) |
|---|---|
| `frame.card.asked` | the stage is asked for a handle on a press on the open card, or on any press |
| `frame.burst.stage` | the keyboard's loss is told to the stage by neither `closeBursts()` nor `panes_->keysLost()` |
| `frame.tab.burst` | Tab does nothing within the half second after a wheel's step |
| `frame.shifttab.elsewhere` | Shift+Tab goes back through the stage's stops from the inspector; from a button of the frame; with the stage in a window of its own (each) |
| `gesture.watch.keyup` | the watch keeps a key's release to itself |

- **The keyboard's loss** (VER-E's "inspector's bursts only"): that break still fails no case, rightly. `AppFrame::keysLost` reaches the stage by two lines, and with either one gone the burst still closes.
- **A stage in a window of its own:** the rule matters only for a key that comes before the frame's next tick; after it `Panes::set` has taken the stage's keys away. The case presses at that moment.

## Words over words: four mends, filed 22 Dec, 17:51 UTC, not landed

`ie1-overprints.patch`, four commits, one a stage, over `c5f14d18` (`n-over`, `bea595f`), sha256 `31b30d11791351066a2f422e585b75df361f25593971eeea91def2dd44ebd093`. The rows are VER-G's ([ver-g.md](ver-g.md), section 10); **each was seen
first, at that page's figure to the hundredth**, and looked at again in a picture after the mend. The cases read the ink of the glyphs (`tests/ui/TextInk.h`) in the frame over the demo, at widths from 1100 to 1920.

| Row | Was | Now | Case |
|---|---|---|---|
| T9, the cockpit's bar | LIMITER over X100 RPM, 2.42 px; SHIFT too | Where the unit leaves no room by the lights, the word stands under the digits in RPM's place | `over.limiter` |
| T3, CAR | the two axles' titles, 3.23 px | The longest of three wordings that fits between the axles | `over.axles` |
| T10, LISTEN | TUNNEL WALL over itself, 3.11 px | Outside the walls when both have no room inside; the labels keep clear of a place's words | `over.walls` |
| T11, SCOPE | PEAK over EVO 138, 3.45 px | The first place by its point that no word has | `over.peak` |

**Two more faults, found by the cases and mended in the same commits:**
- **CAR, all-wheel drive, windows from about 1340 wide:** the centre differential's box lay over the rear one's and hid it. It is drawn in the gearbox, as in a small window, wherever a box of its own does not fit: at all five sizes looked at.
- **LISTEN, GARAGE:** the garage's name lay over the car's FRONT from the rear and chase cameras.

**One golden moves:** `listen.garage`, which held that second fault. **One thing is lost, and mended in `ie1-overprints-2` below:** the number of one distance ring, TUNNEL from TRACKSIDE at 1280x800, has no room now (the glyphs counted before and after, 160 scenes of LISTEN).

**Breaks, each failing its case:** the word always beside the lights; one wording; the centre's box whether it fits or not; the walls' words always inside; the garage's always in its upper corner; the place's words not kept clear; PEAK whatever stands there.

**Run (Linux, `bea595f`, exactly as filed):** the whole dev tier **863 of 864**, 974 s. **The one red: `assistant.sim`**, by one case, "a load's two jobs wait two jobs and one gesture at most" (`ToolsTest.cpp:588`, `:590`). It is H2's known one, seen on Windows, by VER-G
and by M3 (READ: [h2.md](h2.md), 5b; its cure is filed as `h2-load-waits-2` and `-3`); nothing here touches `assistant/`. Not run again. The application's tree built, window tests **17 of 17**; fifteen nightly cases **15 of 15**
(`ui.frame`, `.scope`, `.listen`, `.dyno.sheet`, `.dyno.framestages`, `.build.inspect`, `.build.rows` pictures, `ui.build.reverse`, `shell.app.cases.nightly`, six `shell.workspace`). No warning, lint ok.

Beside the others' filed patches: `iex-cylinder-count`, `iex-scope-events` and `ie1-frame-cases-2` each apply over it. `iex-engine-named` does not, and did not apply on the tip without it either.

## Two more over `ie1-overprints`, filed 22 Dec, 18:19 UTC, not landed

**The three together (Linux, `31d37d7`, exactly as filed): whole dev tier 866 of 866**, 1031 s; the application's tree built, window tests **17 of 17**; sixteen nightly cases **16 of 16** (`shell.workspace.tune` among them). No warning, lint ok.
At 18:50 UTC all three and the check applied in order on the tip, over IE-2's seven and IE-C's two; **not built there.**

| In this order | What | Case; its break | sha256 |
|---|---|---|---|
| `ie1-tune-lamp.patch` (`5acc06b`) | TUNE's lamps say the longest words that fit by their measured width | `over.lamps`; the words by the lamps' width alone | `3e095f82f46855cd48d5295e5090051cb711015ec4c6d8b9db9d4d5da9c75a37` |
| `ie1-overprints-2.patch` (`31d37d7`) | LISTEN's distance rings: a number whose place at the top is taken goes to the ring's foot | `over.walls.ring`; the top alone | `6fe1b983dca38a800599f9e84233dc1f27ce44b1ec43679f02b20c54191c78dc` |

- **TUNE was worse than the check's one row.** "holding the launch speed" lay over LAUNCH in every window from 1340 wide up, 2.94 px (the shipped builds do not launch in the check). The limiter's row was seen before and after in `tee-headless` at 1440x900 with
  `inline-five-turbo-rally` on its limiter: "spark cut at 7000 rpm" over LIMITER, then "spark cut". `ui/views/tune/` for this one mend on the lead's word.
- **The dropped number was worse than said.** It was **"2 m"**, and in that view (TUNNEL from TRACKSIDE, 1280x800) **the only number any ring had**. Now nothing is dropped: against LISTEN before both mends, 200 scenes, no word is gone, and "2 m" is new in five (from the DRIVER's seat, 1100x700).
- No golden moves with either. The interface cases: 403 of 403 with TUNE's.

## ALL OF THE OVERPRINTS' MENDS ARE ON THE BRANCH since 22 Dec, 22:22 UTC; the check alone waits

`ie1-listen-bike` `54178efa` and `ie1-over-cases-2` `4c720f8b` (`a085df1a..935196e9`, on the lead's word). The tree pushed, over M3's: built with no warning, `ui.*` 461 of 461, lint ok; no golden moves.

**On the baked simulator (`f7ad62d5`): the check's six parts 6 of 6, 0 places,** 892 s.

**`ie1-text-over` lands last, after the simulator window's hold, on the lead's word** (refiled `bd85303`, over `935196e9`: its head says what it cannot prove, T14's moving point; no other change). With every package's mends in: **306 builds, 47,171 frames, 0 places**, 672 s, six parts of 316 to 355 s. **Whole dev tier with it 965 of 965**, 909 s, window tests 17 of 17 (`2c5bb16`,
the tip of 21:50 with these patches; its nightly part was stopped for the push). **Again on the tree as filed (`bd85303`, over the pushed tip): whole dev tier 986 of 986**, 1023 s; every nightly
case of the interface with `shell.app.cases.nightly` and the `shell.workspace` ones **37 of 37**, the check's six parts among them. The pushed tip `935196e9` itself: the application's tree built with no warning, window tests **17 of 17**.

## FIVE ON THE BRANCH since 22 Dec, 21:06 UTC, and two over them, filed 21:24 UTC, not landed

**Landed** (`2195818e..e571c10b`, on the lead's word, over IE-X's three; nine commits): `ie1-overprints` `c310f662`, `82c026d7`, `97dd1f38` (its message corrected: `listen.garage` moves by the rule's margin, the old picture did not hold the fault), `8b09ab31`; `ie1-tune-lamp` `876228d8`; `ie1-overprints-2` `6caa5a3e`; `ie1-over-cases`
`c5b48bb2`, `d90b6dd1`; `ie1-tune-lamp-2` `883c4aeb`. The merged tree built before the push: no warning, `ui.*` 424 of 424. All six then filed, on the baked tip: 946 of 946, window tests 17 of 17.

**Over them, in this order. The two together (Linux, `c8b06ba`, exactly as filed): whole dev tier 949 of 949**, 1028 s; window tests **17 of 17**; nightly **16 of 16**; no warning; lint ok:

| `patches/` | What | sha256 |
|---|---|---|
| `ie1-listen-bike.patch`, REFILED (`9e5c0e4`) | The listener's word takes the nearest free place, a line to it when that is not beside its point; names whole on the plan; no source loses its label | `c7c172956bbe94471a5b801f8b8912c6d041a23d4abd2dffad88d82f92c74359` |
| `ie1-over-cases-2.patch` (`c8b06ba`), tests only | VER-F's and VER-E's last breaks: titles exchanged, a stated split starred (both places), TUNE's shorter words never used | `59956773a97557e7404f07d20c349697fca0bca2433354c44810c55fad078322` |

- **LISTEN, every word of 4200 views before and after** (six motorcycles, six cars and trucks, idling and at full throttle, every place, seven cameras, five sizes, the engine following): 64 views with an overprint before, none after; every word gone was a cut one and stands whole ("NGINE, TURBO" is "ENGINE, TURBO"); the listener's word at most 27 px from its point, over 25 in three views.
- **Known, and as it was:** in the smallest window, STREET from the TAILPIPE, on two of the motorcycles, the engine's dot has no free place and no name; measured the same before the mend.
- `build.listen.bike` adds about 8 s to `ui.build`. Interface cases 424 of 424, no golden moves. Breaks, each caught: the word put across unasked; the farthest place; names cut; a name lost.

## From VER-E's verdict on the overprints: three more, filed 22 Dec, 19:53 UTC, not landed

**All six together (Linux, `3da78cf`, exactly as filed): whole dev tier 880 of 880**, 771 s; the application's tree built, window tests **17 of 17**; sixteen nightly cases **16 of 16**; no warning, lint ok.

In this order over `ie1-overprints`, `ie1-tune-lamp`, `ie1-overprints-2` ([ver-e.md](ver-e.md), sections 8 and 9):

| `patches/` | What | sha256 |
|---|---|---|
| `ie1-over-cases.patch`, two commits | CAR's split keeps its "*" in the gearbox; the `over.*` cases ask that their words are there, by name, place and ink | `21cc9b6e0decb0d8d786808af9464bbc68fb2aefdafbaa5204d4b92b362a075d` |
| `ie1-tune-lamp-2.patch` | TUNE's longest words are ones that fit the widest lamp | `d20e7bc7d14bbfad256a56f90c787d4e3daefb7e9c6b55a460d849be8070631f` |
| `ie1-listen-bike.patch` | LISTEN: the listener's word takes a free place, whole on the plan; `build.listen.bike`, the real engine heard from each camera | `refiled, see below` |

- **The ten breaks that failed no case** (and an eleventh, the missing "*"): each put back, each fails its case now.
- **My own fault, in `ie1-tune-lamp`:** "spark cut at 7000 rpm", "holding the launch speed" and "fuel off, lift" fit no lamp in any window (190 px at most), so that patch alone never shows them, nor the limiter's speed. The second gives "spark cut 7000", "holding the speed", "fuel off".
- **LISTEN on a motorcycle, before and after:** 2100 views (six motorcycles, idling and at full throttle, every place, seven cameras, five sizes, the engine running): 64 with an overprint, `LISTENER, DRIVER` over `EXHAUST L` and, not on VER-E's list, `LISTENER, ENGINE BAY` over the engine's name;
  24 with the listener's word cut by the plan's edge. After: none of either.
- **`listen.garage`:** the reason in `ie1-overprints`' LISTEN commit is wrong, my error: I said the old picture held the fault and had not measured it. The name was 3.5 px clear of FRONT (VER-E); it moves because the rule keeps a margin. The message is put right when the patch goes on the tip.

## The check over the shipped builds: its history

**Refiled (`940bb73`), over `ie1-listen-bike` and `ie1-over-cases-2`: the engine hears a pressed button before the picture is looked at (VER-E's section 10).** Its run on the tip with every package's mends is going.

**Before that, reworked on VER-E's section 9 (`87064e5`), over the six patches.** Words hidden by something opaque count now; two texts of one style at the seam; LISTEN from seven cameras, the engine heard from each; imperial units; files that are no build are counted (two).
**Named at its head as not looked at:** a word that is gone; hot oil and coolant, a moving car, a gear in, a launch, a slipping wheel, a stopped engine; an open card, the chat, a tooltip, a held handle; the inspector's other pages; widths between the five; the demo engine's stages; the pilots.
**Its first whole run (`3da78cf`, before the one exemption):** 306 builds, 47,171 frames; six parts of 320 to 433 s, 761 s together at -j4. It gave the open rows below (T14's was not met: its point moves), nothing in LISTEN, nothing that only imperial units show, and one covered thing: TUNE's notice over a map not baked, opaque, on
purpose. That is exempt by its words, and only where it does hide the numbers. **CAR's CENTRE box over REAR put back: the check names it.** **The filed version run whole:** 47,171 frames, 710 s; red for AIR, ENGINE, EXHAUST, VALVES alone. The figures under this are of the version before (`7f1b879`).

`ie1-text-over.patch`, over `ie1-overprints`, `ie1-tune-lamp` and `ie1-overprints-2`, in that order (refiled; `tests/ui/TextInk.h` went to the last), commit `7f1b879`, sha256 `2694dbbfadaaebd023c58ee14b83f43a09664eb1de0ca83a0e3d3aba0495fc9f`. Nightly `ui.frame.text.over.1.pictures` to `.6.pictures`; quick `frame.text.over` in `ui.build`. It is red until every open row is mended. Lint ok, built with no warning.

**Its first run (Linux, 22 Dec, 18:00 UTC, over the four mends):** all 306 builds, idling and at full throttle, 36,155 frames. **Six parts of 244 to 284 s each; 523 s together at -j4.** The quick one over four builds adds about 5 s to `ui.build`. (The full run was of the case before it
printed a build's warnings; the filed one was built, and run as the quick case and over one build.)

**What it finds:** ten of VER-G's rows, each still open, and none of T3, T9, T10, T11. **One is new.**

| Row | Page | Words | Worst | Sizes |
|---|---|---|---|---|
| T1 | ENGINE | "2 S N, at 10500 rpm (redline)" over "the build's ratio" | 2.95 px | 1920x1080 |
| T2 | VALVES | the two phasers' COLD OIL | 3.48 px | 1100x700 |
| T4 | EXHAUST | TURBINES over CONVERTER, or over HIGH-FLOW | 3.12 px | 1100x700, 1280x800 |
| T5 | AIR | "2" over "1" | 4.59 px | all five |
| T6 | ENGINE | "1" over "2" | 3.41 px | all five |
| T7, T8 | ENGINE | the banks' names and angles, seven pairs of words | 3.17 px | all five |
| T12 | ENGINE | INTAKE over EXHAUST | 1.50 px | all but 1920x1080 |
| T13 | VALVES | EXHAUST over INTAKE | 3.33 px | all five |
| T14 | AIR | CHOKE over "1" | 1.61 px | 1100x700 |
| **new** | **TUNE** | **LIMITER over "spark cut at 7000 rpm"**, `inline-five-turbo-rally` at full throttle on its limiter | 0.79 px | 1440x900 |

The new one came again in each of three runs. READ: `TuneWorkspace.cpp:1673`: the lamp's words when on are chosen to fit, but not this longest one. Mended since in `ie1-tune-lamp`.

**Its second run, as filed now (`7f1b879`), whole: 473 s, the same 306 builds and 36,155 frames.** TUNE's row is gone; the ten others are as above, and nothing is new.

**Not looked at by it:** the demo engine's stages (the four `over.*` cases do CAR's, LISTEN's, SCOPE's and the cockpit's), the pilots, a card open, a handle held.

## The settings page: its wheel, and the list given back: `ie1-settings-wheel.patch`, filed 23 Dec, 13:55 UTC, for VER-E; NOT to be pushed before `main` has moved

sha256 `1fc5043fc49a688348b58ba6b1268f0bda6d149815a67d6b654cb739371ceef4`, over 2e729b92. `ui/app/AppFrame` and tests; `ui/kit` is not touched. It closes the first two open rows below.

- **What the wheel did there, MEASURED on 2e729b92** (1100 x 700, every row served, the page 144 px too tall; every unit at its last; twenty rolls down the steppers' column, eight notches or a trackpad's 80 events each): 13 units changed, 7 of them by rolls begun beside a stepper; the same with the hand still and trembling, by notches and by a trackpad. (A first measure said 0: every unit stood at its first, where a roll down cannot move it. Not counted.) Each small event of a trackpad was a whole step.
- **The bounds, stated first:** begun beside a stepper 0 units; on one, that one alone; after half a second's rest a stepper takes the wheel; the settings come under a still pointer, 0; a page that fits, at once.
- **The settings opened and closed** give back the page, the list's place and the keyboard's row; the list's wheel waits for the pointer. New besides: they close on the page they were opened from, not on the first.
- **Cases:** `frame.settings.roll`, `frame.settings.wheel`, `build.page.stands.settings`; `frame.clutch` rests after its scroll now. **Breaks, 13, each caught:** the rest; the pointer's stepper not asked; a stepper come back; the settings' coming not seen; a step by the event; what is left over kept over a rest, and to the next stepper; a rest asked of a page that fits; the press that holds the page; the list not given back; the keys not; a value typed on. One check that nothing could reach was taken out.
- **Run:** the patch as filed, over 2e729b92, Linux, ended by 14:19 UTC: the whole tier 1027 of 1027; the application's tree, no warning; window 18 of 18; nightly 16 of 16; lint 0.

## The rest of the settings' wheel, held: `ie1-settings-rest.patch`, filed 23 Dec, 14:57 UTC; one push with `ie1-settings-wheel` (VER-E's GO, 14:52)

sha256 `edab493ce175818f5eef53a2a887fd712cdd7aec6efaaea5da5779304daf6301`. One case, `frame.settings.rest`: a notch every 0.3 s for some five seconds writes nothing it passes; 0.4 s after a scroll a notch scrolls, 0.6 s after it steps the unit. Six breaks, each caught: a rest of 0.1, 0.3, 0.4 and 0.7 s; its clock doubled; the rest counted from the roll's beginning. `ui.*` all pass, lint 0.

## Read for FP: `fp-page-top` 14f33644, 31 Dec: it keeps the rule

Over the 24, `ie1-notice-by-box`, `fp-tune-notice` and `fp-car-rows-v5`; all plain; `ui.*` and `docs.*` by day 504 of 504, every case of `build.page.*` among them.

- **By reading:** with the pointer over the rows, a value focused, the search open or the list scrolled, not a line of what runs is new. Only a list at its top without any of these stands otherwise. Each page made again is a new list, so "at its top" needs no scroll.
- **MEASURED by a probe, not kept:** three builds, every page with a list, every number, choice and switch that makes the page again, there and back: 1,793 pages made again. No hand, or a wheel a moment before and the pointer gone: at its top every time (without the patch it left it by 27 to 51 px). A row under the pointer or with the focus: stood every time, but where the list's end stops it (24, in all the ways held). 379 times two notches after it: none wrote to another row.
- **A button with the keyboard's focus is not counted as a hand, and that is right:** its place unchanged in 268 of 270, 28 px down in 2, the focus kept. Counted as one, it slides up 45 px in 98.
- **Pages:** ENGINE, VALVES, TUNE, CAR and DRIVE are made again by a value. AIR, EXHAUST and LISTEN never were; GARAGE, FUEL and DYNO had no list here. There is no page BUILD.
- **JUDGEMENT:** a hand on its way to a row when a line comes in above finds the row lower. Nothing is written by that; a press is on what is there. It is the price of the new line being seen.

## TUNE's notice known by its box: `ie1-notice-by-box.patch`, REFILED 31 Dec, 06:57 UTC (before it 9b97401c, not to be used), for VER-E, after the application round's 24

sha256 `f83f6f1a525e40f01ce9815bf0546c22941430d5f2a336e1bcecad448c331ec4`. One test file (`TextOverTests.cpp`); needs `fp-text-past-v2` under it. It mends the red `ui.frame.text.over.1.pictures` of the tables' window's long run (found out by IE-C).

- **The fault is the check's, no page's.** TUNE's opaque notice over a map not baked yet is meant to hide the map's numbers. The check knew it by two phrases of its words; at 1280x800 its second line is "map)." alone, and the V6 pickup has "11.8" under that.
- **The mend:** the notice is known by the words it begins with, its box, and its lines by their style and place, wherever they break.
- **In the refile, VER-E's two:** (b) it may hide NUMBERS alone, so the notice moved over other words is a find (the old phrases let it pass too); (c) only its own lines count as its words, so a stray number or word on its empty ground, over a hidden number, is a find. A row of numbers close together reads as one word and counts as numbers.
- **A new case by day, `frame.text.over.notice`** (inside `ui.build`, no time to speak of): eleven frames drawn there, two that must pass, nine that must not.
- **Breaks of the check, each red in that case:** any word may be hidden; any word on the box is the notice's; hidden not asked; the box not asked. **Of the page, each red on the V6 pickup:** the notice moved up over the map's head; a number on its empty ground. On the first filing, not repeated: the box clear on the page (it is in the case now), the box ending above its second line, a number over its words, two other words one over the other, one hidden by another box, the notice's words hidden by another box.
- **MEASURED, that pickup, TUNE, on 42 widths from 1100 to 1920,** the buttons pressed at each: the old check red at a dozen or more, this one at none.
- **Run, Linux, on the 24 over 1d41b0ad (last tree a3506815):** the whole tree builds, no warning; lint 0; `ui.*` and `docs.*` by day 503 of 503; the six nightly parts 6 of 6; under `asan` the new case, `ui.frame.text.over` and that pickup on every page, no report. **With FP's `fp-tune-notice` 27469fce on it:** 503 of 503 and 6 of 6 again, no warning. The rest of the tier not: one test file moves.

## One long drag by day, the rest by night: `ie1-held-by-day.patch`, filed 30 Dec, 15:00 UTC, for VER-E and K, over b8aa4a4 alone; for the next application round

sha256 `ad5afd0a0c946004efb175d7471fe6ef9651df3ff2355b45427a2e4c7218b8ca`. One test file (`PageHeldTests.cpp`). The lead's ruling, 14:38: K read `build.listen.held` at 75.2 s on a CI runner, 30.1 before de4878bd.

- **By day, `build.listen.held`:** 45 px, once, at 5520, the moment of the most tick. **By night, `build.enginenightly.held`:** all that the landed case played (45 px at 4640, 4960 and 5520; 25 and 10 px once), in a group that is there already, so no line of CMake.
- **Both mends lost** (the pipes' ramp 0.08 s, both halves of the open end's), MEASURED: the day's one drag RED, 4.49 of the tick's bound; at 15 moments of the cycle (`TEE_LISTEN_EVERY=400`) red at every one, 4.09 at the least. The nightly form red as well, every drag, 4.60 at the most.
- **Time,** the case's own, this machine: by day 28.3 and 27.3 s before, 9.6 and 9.5 after; the nightly form 28.2. JUDGEMENT: some 26 s on K's runner by the same ratio; K's own figure counts.
- **What the day loses:** the worst thump (25 px, 0.68 of its bound) and the worst loudness (0.51, for 0.49) are heard by night alone.
- **Two idles are played for nothing by day:** `listen::play` wants three moments named and plays the engine alone at each, also where no hand plays: 5 plays, 3 needed. A line in `Listen.h` (IE-C's) would take the day's case to some 6 s; not touched.
- **Other breaks, each caught by day:** the page not held (the nightly form too); the last writes not sent; a sample added at each write.
- **Run, Linux, on b8aa4a4:** the whole tree builds, no warning; lint 0; `ui.*` and `docs.*` by day 498 of 498; `ui.build.enginenightly` and `ui.build.reverse` passed (92 and 110 s); both forms under `asan`, no report. The rest of the tier not: one test file moves.

## Bore's long drags are played always: `ie1-long-drags.patch`, REFILED 24 Dec, 04:52 UTC (before it 33fb552f and 6e43639c, not to be used), over dff2a2ff; for a later round

sha256 `95d07e7d2425840986f39ce153bce74690fb137cd88fc94842064746766cb627`: against 33fb552f, which has VER-E's GO, only the head's comment and the commit's message move. Tests alone (`PageHeldTests.cpp`). N1's pipes are in the fourth window (e76c023a, ff57c381), and the tick is gone. MEASURED at 75 moments of the cycle on that simulator (a016acf6), every drag green at every one, also with the room at 0.9; no bound moved.

**Two mends ended the tick, not N1's alone (VER-E's LOW), and one of them is not held.** Each taken out of the simulator in turn on dff2a2ff's `sim/`, MEASURED here 24 Dec, Linux; my own case hears it only with both lost (VER-E: 0.52, 0.49, 4.60 of the bound). "Radiate" is `RadiateTest.cpp`'s two cases; "geometry" is `GeometryInPlaceTest.cpp`'s:

| Taken out | Radiate | Geometry | `ui.*listen*`, 11 entries (dff2a2ff's cases with 33fb552f's) |
|---|---|---|---|
| Nothing | green: 3.22 (the builder, bound 6), 0.98 (the older exhaust, bound 6) | green, by day | green |
| The open end's mend, both halves | **red** on the builder, 26.92; the older exhaust GREEN, 1.92 | green, by day | not run |
| The pipes' ramp, 0.08 s for 2 s | green: 3.22, 2.20 | **GREEN, by day (21 cases) and nightly (4)** | **GREEN** |
| The pipes stepped at once (0.0001 s) | not run | red, 3 cases | red, `ui.build.listen` |
| The ramp at 0.08 s and the open end's | red, 26.92 and 21.10 | red, the high band | not run (VER-E: 4.60) |

- **The open end's half in `network.fm`** is held alone: "a tail bore typed while idling is not heard as a tick".
- **Its half in `exhaust.fm`** is held only with the ramp cut as well: its case read 24 without the half before the pipes went smoothly, and reads 1.92 now.
- **That there is a ramp** is held; **that it lasts 2 s is held by nothing I ran.** The high band stands at most 2.7 dB over its null at 0.08 s (bound 5): with the open end mended the ear hardly needs the 2 s. Whether 2 s is still wanted, or a case for it, is N1's and the lead's to say.

Times the FIRST idle's own, to set beside the old figures: tick 1.12, 1.17 and 1.26 at 10, 25 and 45 px (4.5, 11.3, 15.2 before; bound 3); thump 1.08, 1.20, 1.35 (2.12 before at 45 px; bound 1.7).

- **The lead's ruling (01:33): held to the idle it comes to** (`Bounds::there`), for the loudest sample of 45 px stood at 0.88 of its bound. MEASURED: the engine at 127 mm idles at 0.0544 by itself, 1.7 times the first idle; the drag's loudest is 0.0552. So the loudness is the size's own. Held so, the most of 75 moments: tick 1.15 (0.38 of its bound), thump 1.16 (0.68), loudest 1.02 (0.51).
- **`build.listen.held`** plays 45 px at 4640, 4960 and 5520, and 25 and 10 px once, at 4640 (where 25 px has the worst thump of all). `TEE_HELD_FAR` is gone, and the 7 px drag.
- **Time:** 28 to 34 s of play here, 13 before; `ui.build.listen` 63 s beside the others, for a limit of 900. By day (the lead, for 21 s).
- **Broken:** the page not held: caught. (The last write not sent: caught on the first filing.)
- **Run, Linux:** `ui.*` and `docs.*` 494 of 494; under `asan` `ui.build.listen`, no report; lint 0. The whole tier not: one test file moves.

## A list that comes again has a wheel that has rested: `ie1-list-again.patch`, filed 24 Dec, 00:10 UTC, for VER-E, over `ie1-settings-lines`; the round after that one's

sha256 `bcf2609b7e7dcff91dc8b644ac7a32e6a24cf5688ae09884455602c5ce35004e`. VER-E's find, MEDIUM, older than the settings' patches.

- **The fault, MEASURED here too:** the list scrolled, the chat or another page shown for ten seconds, back, and a notch at once over a value: the list scrolls and the value is not written. What is not shown is not ticked, so the half second stood still. Another workspace's return makes its list anew and does NOT have it. Nothing was written wrongly.
- **The cure in one place:** `AppFrame::comesAgain()`: the wheel has rested, the pointer's place, no row its own. `listWaits()` asks it for every list that comes, the settings for the one they give back; so the line `ie1-settings-lines` keeps goes again, for its reason stands here. (One line in `listWaits()` alone would have left two tellers: the settings' old stand is given after it.)
- **Case:** `build.page.stands.again`: the settings, the chat, another page, another workspace. The settings' case of `ie1-settings-lines` is the first of them. **Breaks, each caught:** the line out; `0.0f`; the settings not asking; `listWaits()` not asking.
- **By reading, no case:** a swipe still going when a page is turned by the keys is not carried on to the page that comes; its wheel waits for the pointer.
- **Run, Linux:** `ui.*` and `docs.*` 485 of 485; under `asan` 484 of 484, no report; lint 0; the whole tier 1036 of 1036; the application's tree, no warning; window 18 of 18; nightly 16 of 16.

**`ie1-settings-lines` HAS LANDED: dff2a2ff, 24 Dec 01:01 UTC, on the lead's word.**

## One line less, and one with its reason: `ie1-settings-lines.patch`, REFILED 23 Dec, 23:33 UTC (before it 4f8c1d1d, not to land), over b3323aa5

sha256 `531650ca8cd377343c8a22075690b049c5632f88c07687324d74b2a85667c925`. The lead's ruling, 23:31.

- **Out:** `settingsRest_ = 1.0f` in `listWaits()`: the settings page's clock runs on while it is closed; held by `frame.settings.over`.
- **Stays, now with its reason beside it and a case:** `k.list->swipeRest = 1.0f` as the settings close. The first filing took it out as needless, and I said nobody could mind; VER-E read what it did: the list under the settings is not ticked, so its half second stood still while they were open, and a notch straight after closing scrolled the list.
- **The case,** in `build.page.stands.settings`: a scroll, the settings open for ten seconds, closed, the pointer to Bore's value and a notch at once: the list does not scroll, Bore takes it. Red with the line out, and with `0.0f`. The settings page's clock stopped is red in `frame.settings.over`.
- **Run on this filing, Linux:** `ui.*` and `docs.*` 485 of 485; under `asan` 484 of 484, no report; the whole tier 1036 of 1036; the application's tree, no warning; window 18 of 18; nightly 16 of 16; lint 0. VER-E's GO and the lead's build, 23 Dec 23:51 UTC.

## THE SETTINGS' THREE HAVE LANDED, 23 Dec, and one mend after them

84f17a9a (`ie1-settings-wheel`) and 4fa70a54 (`ie1-settings-rest`) at 15:59 UTC, c58d4709 (`ie1-settings-cases`) at 16:04, on the lead's word and VER-E's GO.
**028a81d9, 16:18: a fault of mine in a case, not in the application:** `build.page.stands.settings` asked a frame that `open(rig)` had put away: freed memory, read by every run of it, the lead's, VER-E's and mine, and passed. K's AddressSanitizer job found it. Red here under the `asan` preset at c58d4709, clean after; **all of `ui.*` under it at 028a81d9: 482 of 482.** So: a new case of mine is run under `asan` before it is filed.

**Open:**
- `ie1-gear-says-v2`: waits for the owner's answer and D's mend of reverse: [ie1-gear-says.md](ie1-gear-says.md).
- `ie1-truck-hands`: after it: [ie1-truck-hands.md](ie1-truck-hands.md).
- `ie1-notice-by-box`: filed 31 Dec, below; after the round's 24.
- `ie1-held-by-day`: filed 30 Dec, below; for the next application round.
- **`ie1-list-again` (6bddacc1) and `ie1-long-drags` (de4878bd) HAVE LANDED, 30 Dec 11:54 UTC, leg 8 of the application's round, on the lead's word.** Rehearsed on e38eeb3b, Linux: no warning, lint 0, `ui.*` and `docs.*` with their nightly entries 521 of 522; the red one, `ui.frames.checked`, is e38eeb3b's own (`GarageLoadTest.cpp`), mended by FP in 7182c07b and green by its script on e4faaab5.

## The rest of VER-E's list on the settings: `ie1-settings-cases.patch`, filed 23 Dec, 15:03 UTC, over `ie1-settings-rest`; after those two have landed

sha256 `7c3cd2865561f9d58fd83dd6ae80e854121f1f3528ea960590538a7210da7033`. Tests alone: `frame.settings.over`, and more in `build.page.stands.settings`. Five things the code did right and nothing held, each broken once and caught: a notch up at the page's top counts as a scroll; a press on a unit makes it the wheel's; under a question the settings' page neither steps nor scrolls; a page is found again by its title and not its place; a search being typed is left as the settings open, its words standing.
**Two of VER-E's nine have no case, for a person could see nothing of them:** the chat not asked in `stepperAt` (with the chat open no stepper is shown, and the wheel does not reach the page), and the pointer not followed in a drag (the next move or notch says where it is). The other two of the nine are `ie1-settings-rest`'s. `ui.*` 481 of 481, lint 0.

## THE FIVE HAVE LANDED, 23 Dec 13:35 UTC (`2e729b92`, on the lead's word and VER-E's GO)

ad1964ef (`ie1-page-keys`), 54bdc399 (`ie1-wheel-rest`), 7c82ab6e (`ie1-held-listen`), 7960701d (`ie1-page-same`), 2e729b92 (`ie1-wheel-long`). The five together before the push, over 8cba7b18, Linux: the whole tier 1025 of 1025; the application's tree, no warning; window 18 of 18; nightly 16 of 16; lint 0. Only `docs/` had moved since. Not on macOS or Windows yet, nor by hand in a window. The sections below are as they were filed.

**Open:** (the settings' two: `ie1-settings-wheel`, above;) Bore's long drags (tick and thump) until `n1-pipes-smooth`, and then drag them always; `build.listen.held`'s worst tick is 0.89 of its bound, so the 0.9 check of a simulator window may turn red with nothing wrong here.

## THE THREE HAVE LANDED, 23 Dec 10:44 UTC (`7042eb36..29fd3251`, on the lead's word)

78aa6806 (`ie1-page-scroll`), c401a90f (`ie1-page-held`), 29fd3251 (`ie1-page-gone`). Linux only; not macOS, Windows or by hand in a window.

- **On the baked simulator, before the push** (the three over efadf1b1): the whole tier 997 of 997; the application's tree, no warning; window 17 of 17; nightly 16 of 16; lint 0. **On the branch as it stands after it** (29fd3251, M3's lists in it): `ui.*` 468 of 468.
- **The 7 px drag at twelve moments, on the baked simulator** (steps of 512 samples, each against the same engine left alone): tick 1.31 to 2.50 (bound 3), thump 1.01 to 1.06 (bound 1.7), peak 1.03 at most, 1072 to 1125 rpm. The case plays the worst, 2.50, at moment 0. The figures at the head of `PageHeldTests.cpp` (1.13 to 2.17) are those before the bake: put right with its move onto `Listen.h`.
- **The long drags, by hand (`TEE_HELD_FAR=1`), at one moment: still RED, as before.** Tick 4.05 (10 px), 10.8 (25 px), 14.4 (45 px) against 3; thump 1.63 (25 px, under 1.7 now) and 2.12 (45 px). They wait for N1's `n1-pipes-smooth`.

## The wheel writes only to a row the pointer went to: `ie1-page-keys.patch`, filed 23 Dec, 10:47 UTC, for VER-E

sha256 `e9d0215700081d0500b41619d6fb9ed18bde6f86299b81c2896cf431e2975b5e`, over 29fd3251. The lead's rulings of 03:45 and 04:02: no exceptions.

- **What it does:** the list keeps the field the pointer moved to or pressed, and its wheel writes to that one alone; over any other it scrolls, until the pointer moves or presses. The frame asks in one place, `arrange()`, whether the list shown is another than before. So the keys' page, workspace and part, the settings and the chat closed, a search typed, a fold and the focus brought into view are all covered. This overrules what was decided at 02:54 (below).
- **What it costs, meant and no fault:** one who types in the search, folds a section or turns a page by the keys, and then means to wheel the value now under the pointer, moves the pointer first; a pixel is enough.
- **For a caller of `FieldInspector`:** `Stand`'s `waits` is gone; `under` is the field the pointer went to, -1 for a list that has just come. (IE-2: a line on the kit.)
- **Cases:** `build.page.stands.keys`, `.rows`; in `.other` the VALVES page of a two-stroke, a list's page that goes. Breaks, each caught: the rule taken out of the wheel; the first row come back; a move; a press; the field given to the list made again; the list that comes; the page, the making and the chat left out; the pointer; the list's own state; the old page's given to another title.
- **Run, over 29fd3251, Linux:** the whole tier 997 of 997; the application's tree, no warning; window 17 of 17; nightly 16 of 16; lint 0. IE-2, the kit's side: no fault found.

## A roll that began as a scroll goes on scrolling: `ie1-wheel-rest.patch`, filed 23 Dec, 11:41 UTC, for VER-E and IE-2, after `ie1-page-keys`

REFILED 11:59 UTC: sha256 `dd4404e1643b4f0fdc1f71d2f5d703084f2975d3f3d87974e060306f4d0b7bf9` (before it 60fc4e90, not to be used: IE-2 found that a list all in sight, the part's card for one, went dead under it: each ignored notch began the half second again. Such a list does not scroll, so there a notch over a value writes at once; held in `inspect.wheel`). The lead's ruling of 11:01, on IE-2's measure: a notched wheel rolled down the values, the hand trembling by a pixel, changed 35 values from 20 places.

- **What it does:** a wheel's notches keep the rule a trackpad's swipe had: what began by scrolling the list goes on scrolling it until it has rested half a second.
- **What it costs, meant and no fault:** one who scrolls to a value and wants to wheel it waits half a second first. `docs/manual/controls.md` says so (outside my paths, on the lead's word for "the manual's line").
- **The bound as I read it:** 0 values changed by a roll that began BESIDE the values; one that began ON a value may change that value alone, at every notch. So not 0 over all twenty places: some lie on a value.
- **Cases:** `build.page.stands.roll`, eight notches from twenty places. `inspect.wheel` held the opposite for a notch straight after a trackpad's scroll; changed on IE-2's word. The other cases of `build.page.stands` rest after a scroll now, in steps of a tenth of a second: half their time.
- **Breaks:** the 25 of all three patches done again on the changed cases, each caught (one only after `.rows` was mended: the first row come back).
- **OPEN, not held by this patch: the wheel on the settings' page** (by reading `AppFrame::wheel` and `Stepper::wheel`, not run). Where that page is taller than its room, a notch over a unit's stepper steps the unit, whatever brought the stepper under the pointer; anywhere else it scrolls the page. So a roll begun as a scroll steps a unit that passes under it, the hand still or not. It changes how figures are shown, never the build. Where the page fits, nothing scrolls. Other lists were not looked at.
- **The bound is the lead's own meaning** (11:41): beside the values none; on a value, that one alone.
- **Looked over for the Windows build's find** (a range-for over a member of a temporary): none in these two patches.
- **Run:** `ui.*` and `docs.*` 478 of 478, lint 0, with `ie1-page-keys` over 07ed2611. The two together over 07ed2611, Linux, ended 23 Dec by 12:25 UTC: the whole tier 1006 of 1006; the application's tree, no warning; window 17 of 17; nightly 16 of 16.

## A roll longer than its rest: `ie1-wheel-long.patch`, filed 23 Dec, 13:02 UTC, after `ie1-page-same`

sha256 `4e88402d944e033dc647ec0ea8184de1f78692266cc0ea887f88e057be0bc839`. One case, `build.page.stands.longroll`, on VER-E's figures. Five breaks of VER-E's, each caught: the half second counted from the roll's beginning; a rest of 0.1 s, of 0.3 s; the rest twice as fast; a notch up at the list's top not counted. `ui.*` 477 of 477, lint 0.

## VER-E's two missing cases: `ie1-page-same.patch`, filed 23 Dec, 12:38 UTC, after `ie1-held-listen`

sha256 `d2efa0856cc7e2428b89c14ce0c94913534ac65fa536743bc5fd8b7473822fc5`. One case, `build.page.stands.same`: the frame laid out again by itself leaves the wheel its value (without `listSeen_`'s return the wheel is dead on Bore, Stroke and Cylinders); a page left and come back to keeps the keyboard's row. Both breaks caught. `ui.*` 477 of 477, lint 0.
OPEN, VER-E's find, LOW, older than these patches: the settings opened and closed from the keys lose the keyboard's row (their pages are made again without the old list's stand).

## The held page's drag on the one listener: `ie1-held-listen.patch`, filed 23 Dec, 12:32 UTC, for VER-E, after the two above

sha256 `9b54bf6ab01e0a2aaa10b6df08e0cf5d6d5d615a63e740ba34da62ceeed81ae3`. Tests alone (`PageHeldTests.cpp`): `build.listen.held` plays on IE-C's `Listen.h`.

- **Moments:** 0, 3920, 5200 samples later. Of 75 over a cycle, on the simulator of 23 Dec: tick 1.26 to 2.68 (at 3920; bound 3, so 0.89 of it), thump 1.08 at the most (1.7), the first write 0.01 and 0.00 in 10 ms (0.3, 0.1), 0.51 and 0.66 in 50 ms (1.0, 1.25), heard after 199 samples at the soonest (96). So "the case plays the worst, 2.50", above, was of twelve moments and is put right.
- **By day** (the lead, 12:10): the nightly entries run in a long run alone, which a change under `ui/` never starts. 16 s of play, some 9 more than before; `ui.build.listen` 44 s here beside the others, for a limit of 900 (K).
- **The long drags**, by hand: tick 4.53, 11.3, 15.2 at 10, 25, 45 px, thump 2.12 at 45: red until `n1-pipes-smooth`.
- **Breaks, each caught:** the page not held; the drag shorter; the last write not sent; one sample of 0.01 in one ear at a write.
- **Run:** `ui.*` 477 of 477 over the two, lint 0. Nothing but this one test file moves.


## A notch never changes a row the hand did not go to: two patches, one push, REFILED 23 Dec, 01:23 UTC (first filed 01:10: 5ad1283c, 8f057eb2, not to be used), for VER-E

| In this order | What | sha256 |
|---|---|---|
| `ie1-page-scroll.patch` (`f5835296`) | The inspector's list stands as it did when its page is made again | `c74412e6bf7a2ea0c77d308de3d88943c649bed9e52f61945737f4e865b7ea1d` |
| `ie1-page-held.patch` (`d34cf029`) | The page is not made again while a gesture is open | `342f0d6aeb25d5764cd98e5ab4a941c02f28a11f416d46f124f16e2ef999ebdc` |
| `ie1-page-gone.patch` (`ec4a9896`) | A page that comes in another's place begins with its wheel waiting | `a3816f47d6f4abfb02fbd929828522bc4d932bff5e658df8f0b336c55a5bfb50` |

**The first two have VER-E's GO (as a7c2668b and 342f0d6a; docs/handoffs/ver-e.md, section 13).** At 02:53 UTC the first is refiled for its MESSAGE alone (the lead's word: its rule holds where the list is made again in its own page's place); no line of code moved.
**The third, for VER-E:** the page the person is on is gone, by an undo or another's write, and another comes up under a still pointer: a notch wrote to it. Now the list that comes waits until the pointer moves. A change of units did the same (MEASURED, not in VER-E's report: it wrote to Cylinders and to the layout) and is cured with it.
Case `build.page.stands.other`: BANK, KNOCK LIMIT and the units, up to six values and a heading each, four notches; four breaks, each caught (the remake without it, the units without it, the waiting, the pointer). `ui.*` 468 of 468 on 7dcd069b, lint 0; `ui.build.page` 20 s. The three together on 7dcd069b, Linux, ended by 03:15 UTC: the whole tier 995 of 995; the application's tree built, no warning; window 17 of 17; nightly 16 of 16.
**Decided (the lead, 02:54):** another workspace or page chosen from the keys with the pointer still is left as it is; a notch there writes to the row it is on (by reading, not run). The person chose that page, so the page did not change behind the hand; to make the wheel wait there would lose them a notch they meant.
**Breaks of VER-E's that no case of mine catches, LOW:** a refusal's reason lost when the page is made again; and three after which the wheel only waits when it need not: the pointer's row not looked for first, the nearest to the top kept instead, a press that leaves the wheel waiting.

**Run on the two together (`c2f3c90b`, on 6f057b20), Linux, ended 23 Dec 01:50 UTC:** the whole tier 995 of 995; the application's tree built, no warning; window tests 17 of 17; nightly cases 16 of 16; lint 0. **Then the second patch refiled (01:55 UTC; before it 87121005): its listening case has another name, `build.listen.held`, and so another entry; no other line of code moved.** I had said the group took 20 s: that left out the 10 s in which every entry compiles sim/, and a slower hour: MEASURED 38 s in the tier, 43 s alone, the longest of the day's entries. Now `ui.build.page` 33 s and `ui.build.listen` 28 s beside the others (`ui.build.overprint`, there before, had 36). After the renaming, on 77f6068e: `ui.*` 468 of 468, both `ui.build.entries` among them, lint 0; the whole tier, the application and the nightly cases not run again. Not on macOS or Windows, nor by hand in a window.

**And the first patch refiled (02:04 UTC; before it 1854dedd): its tests shorter, nothing else moved.** M3: the slow Windows runner takes 2 to 3.3 times as long as here. So the wheel's case walks 6 views, not 11 (the plain list with Cylinders, and with Bore at two heights; CHANGED, a search and a fold once each; the stroke by the drag's case), and the rests are 33 frames, not 40. Eleven breaks done again on the shorter cases, each caught. `ui.build.page` now 24 s beside the others; by M3's figures 47 to 78 s there (an estimate). On 43a71808: `ui.*` 468 of 468, lint 0.

**The fault (VER-E's find; on `main` too):** a notch on Bore, a second's rest, a notch, the pointer still: Cylinders goes 4 to 5. ENGINE's page is made again when the bore, the stroke, the cylinders or the layout move; the new list began at its top. MEASURED on the branch without the cure, the roadster:
the second notch missed its row in every view where the list did not stand at its top (68 of 72 views), and wrote to `engine.layout` in 12 and to `engine.cylinders` in 4. With CHANGED, a search or a fold on, these were forgotten as well. A step from the keys lost its row: the next did nothing.

**The rule and its cure:** the new list stands as the old did (scroll, search, CHANGED, folds, focus); where the row is gone or the list too short, the wheel scrolls and writes nothing until the pointer moves. The same where CHANGED drops a row without a new page (an undo from the keys: it wrote to `engine.rough`).
**The kit's new pair:** `FieldInspector::stand()` and `standAs()`, through `RowsPage::standAs` (the lead's word for the lines in `ui/kit/inspect`).
**What the first filing missed, each cured with a case that fails without it:** a swipe scrolling the list, the page made again under it: the rest of it stepped the values it passed (IE-2's find). A value being typed: "89" into Bore, the page made again after the 8 by another's write, wrote 9 mm (measured). The search, typed on: its letters lost. A wheel already waiting forgot to wait when the page was made again. A button's focus was lost.
**Not done, and named in the message:** a table's page; the list, or a value being typed, when the units change or another part is chosen.
**The 7 px drag at twelve moments of the idle's beat** (the engine 0 to 117 ms older at the press, steps of 512 samples, VER-G's way; each against the same engine left alone): tick 1.13 to 2.17 (bound 3), thump 0.97 to 1.02 (bound 1.7), peak 1.03 at most (bound 2), 1070 to 1126 rpm. All twelve hold; the case plays 2.15.

**Cases:** `build.page.stands.wheel`, `.gone`, `.swipe`, `.typed`, `.hand` (a second drag; three steps from the keys). For the refiling seven broken again, each caught: the swipe, the typed text, the search's keyboard, the button's focus, the waiting not kept; the wheel not waiting; the scroll. Before it twelve breaks, each caught: the scroll, CHANGED, the search, the folds, the focus, the keys, each not put back; the wheel not waiting, waiting for ever, not told to by the remake, nor by CHANGED; and for the held page the hold itself, a write not sent, a sample added.
**One line outside my paths, granted by the lead (01:11):** `tests/ui/CMakeLists.txt`, the group `build.page` (24 s here with its own compile of sim/): without it `ui.build` nears its 90 s.
**The held page's wheel:** three quick notches are one step of undo, not three (`build.page.held.wheel`).

## The held page, REFILED 23 Dec, 00:06 UTC, for VER-E; not landed; its whole tier is running

`ie1-page-held.patch` (`fe0511e`, over `4734a564`), sha256 `refiled, see above`. The code is as first filed; the case listens now, and the message no longer says to wait. **The lead's ruling (22 Dec, 23:55): it lands with the tick that is left**, the bound not widened.

- **On the baked simulator `f7ad62d5`, in the application** (the drag below, 45 px in 0.75 s): the loudest sample 0.058 (0.643 before the glide, 0.035 with no hand); 788 to 886 rpm.
- **What is left is one tick, always at 4.554 s, 0.55 s after the drag begins, however far it goes:** one sample's corner 1.3 times the idle's own at 5 px, 2.6 at 10, 7 at 15, 16 at 25, 23 at 45; 4 for 45 px four times slower. N1 has the script and the meter.
- **`build.listen.held`** (some 7 s, in `ui.build.listen`): 7 px, VALVES' meters and bounds; tick 2.15 of 3 allowed. **Not 10 px, as first meant:** in the test's own engine, which idles faster, 10 px reads 3.9.
- **`TEE_HELD_FAR=1`** makes that case drag 10, 25 and 45 px: 3.9, 11.7, 15.7 times; by hand only, until N1's cure. (No case of its own name: M3's `ui.build.entries` holds, rightly, that every case is in an entry.)
- **N1's `n1-pipes-smooth` cures it** (N1's own run of my script and meter: 45 px 1.2 times, 15 px 1.2, slow 1.2).
- Breaks, each caught: the page not held; a write not sent; one sample of 0.0035 at each write.

## The held page on the cured simulator: before the glide, for the record (measured 22 Dec, 23:08 UTC)

The stall's cure is on the branch (`56f5bc32`). The patch applies on the tip as filed (`d1fb516` locally); `build.page.held` passes. **In the application** (`tee-headless`, Linux, `twin-cam-roadster-18` idling, 1600x1000, V's script: the Bore row dragged 45 px in 0.75 s from 4.0 s; a run with no hand beside it):

| | No hand | Bore dragged by its row, the page held |
|---|---|---|
| Bore | 83 mm (nominal) | follows to the end, 126.7 mm in the picture at 4.7 s |
| Lowest and highest rpm printed, 4 to 9 s | 836 to 886 | 788 to 886; it does not stop |
| Loudest sample, 4 to 5 s | 0.035 | **0.643** |
| Sharpest corner over one sample, 4 to 5 s | 0.0011 | **0.782** |
| The same, 6 to 8.9 s | 0.0010 | 0.0012 |

- **The click is N1's known one** (the tailpipe's diameter in one step; [ie3.md](ie3.md)); that it is this same one is READ, not traced. **This patch brings it within easy reach:** without it the drag stops after 3 px. So it waits for the glide, and this is measured again then.
- **Seen in the picture:** while the hand is on Bore the page's own line "Displacement 1.84 L" keeps the size from before the drag; the card and DERIVED beside it move (4.29 L). It is right again when the page is made at the release. LOW, my judgement.
- **The case will listen as well** (the lead's rule of tonight), with `Listen.h` once that has landed.

## Filed, NOT TO LAND before the simulator's cure for the stall

| `patches/` | What | Test | sha256 |
|---|---|---|---|
| `ie1-page-held.patch` (over the twelve; filed 22 Dec, 15:11 UTC) | The inspector's page is not made again while a gesture is open | `build.page.held`; its break fails it | `refiled, see above` |

**Whole dev tier 780 of 780**, 1047 s (Linux; `628d4d6`, exactly as filed). The count is the twelve's because `build.page.held` runs inside `ui.build`. **Not run on it:** the application's
tree, the window tests, the nightly cases. Until the stall (fault 1 of [v-drag-defects.md](v-drag-defects.md)) is cured, this fault hides that one on the bore and the stroke.

**On the tip `327926c9`:** the four, then this one, apply in order; the four's changes are the same as those tested (`git range-diff`); lint ok on the four. The held page itself is not built there.

### Their cures, each broken once

| Broken | Fails |
|---|---|
| `BeforeCurve.h`: a build in a pause counts as at rest | `before.rule` |
| `BeforeCurve.h`: Escape does not bring back the "before" there was | `before.rule` |
| `Demo.cpp`, `HostSources.cpp`: the gesture is not told to the rule | `before.drag`; `build.dyno.before` |
| `AppFrame.cpp`, `keysToTextIn`: a focused item's keys do not count | `handle.keys.typing`, `handle.keys.tab` |
| `Board.cpp`: Escape keeps the focus; a focused item gets no key | `handle.keys.tab`; `handle.keys.drag` |
| `AppFrame::undoRedo`: not held back in a gesture; bursts not closed first | `frame.undo.gesture` (each) |
| `AppFrame::closeBursts`: the stage not told; the rows not told; also in a drag | `frame.undo.burst`; `frame.undo.gesture`; `frame.undo.gesture` |
| `AppFrame::pointerDown`, F6: bursts not closed first | `frame.burst.drag`; `frame.f6` |
| `MemoryDoc`: `undo()` alone, or the constructor, leaves "just ended" set; a step taken back moves no revision | `fielddoc.abandon.after` (each) |
| `MemoryDoc::redo()` leaves "just ended" set | nothing, rightly: a gesture that made a step empties the redo stack, so `redo()` returns before that line (the reviewer agrees) |
| `AppFrame::key`: F6 does nothing; moves in a drag; repeats while held; writes a value | `frame.f6` (each) |
| `AppFrame::dragOpen`: without the gesture; without the pointer | `frame.dragopen` (each) |
| `WindowEvents::handle`: without its Shift clause; `app::frameParts`: without `dragOpen` | "keys: a Shift pressed in a drag..." (each) |
| `MemoryDoc::setMap`, `setCurve`: past `write()` | `fielddoc.abandon.after` |
| `AppFrame::pointerDown`: the workspace is not asked | `frame.card.handle` |
| `AppFrame::tick`: the open gesture is not asked (the held page) | `build.page.held`: Bore stops following at 6 px |

### Shift in a drag, today (measured, Linux, the pedal as sent)

A 24 px drag, Left Shift pressed after 10 px: on an inspector row the value goes a tenth as far; on a VALVES cam Shift changes nothing; **on both the
clutch goes from 0.00 to 1.00.** The files concerned are the same on `main` at `1dbaddde`. What a car in gear does was not measured. On a row, a Shift between the
press and the first move is covered once `ie2-rows-press.patch` opens the row's gesture at the press.

### With IE-2's three patches

`ie2-handle`, `ie2-handle-2` (`7afa67c2`) and `ie2-rows-press` (`094b1322`) applied over my earlier stack, the held page included, before the F6 mend and the card patch: 130 of 130 of
the handle, inspector, frame, valves and engine cases, and the key cases with real SDL events. Not a whole tier.

### The gesture patch: its cures, each broken once

`fielddoc.abandon` (`tests/ui/views/FieldDocTests.cpp`) and `build.gesture` (`tests/ui/build/GestureTests.cpp`, the real Spec).

| Broken | Fails |
|---|---|
| `Fields.cpp:197`, the redo stack not put back | `fielddoc.abandon` |
| `Fields.cpp:188`, an open gesture's values not put back | `fielddoc.abandon` |
| `Fields.cpp:121`, a write outside a gesture can be abandoned | `fielddoc.abandon` |
| `Fields.h:139`, `MemoryDoc::gestureOpen()` false | `fielddoc.abandon` |
| `BuildDoc.h:46`, `gestureOpen()` false | `build.gesture` |
| `BuildDoc.h:47`, `abandonGesture()` not passed on | `build.gesture` |

Outside my paths, on the lead's word: the forwarding lines in the two wrappers of `tests/ui/InspectTests.inc`, and `false` for both in the
two read-only views (`ExhaustDemo.cpp`, `AirDemo.cpp`).

## The interface IE-2 builds on

`FieldDoc` (`ui/kit/bind/Fields.h`), both pure:

```cpp
virtual bool gestureOpen() const = 0;   // any writer's gesture is open
virtual bool abandonGesture() = 0;      // take it back as if it had never begun
```

The contract is `tee::Build::abandonGesture`'s (`host/include/tee/Build.h`):

- Every value goes back, no undo step is made, and the redo stack is as it was before the gesture.
- **An open gesture stays open.** Each `beginGesture` still owes its `endGesture`. A write after the abandon joins the
  gesture afresh and makes a step, so a handle ignores the rest of that press.
- It takes back from the outermost `beginGesture`, whoever opened it. Call it only for a drag you began.
- A gesture that has just ended, with nothing since, is taken back once.

A document that wraps another passes both on.

## Who has the keyboard (the lead's ruling, 22 Dec)

1. A pointer drag never takes the driver's keys, during it or after it.
2. Escape always reaches the handle in a drag.
3. A press without moving opens typing at the handle, which has the keys until Enter or Escape.
4. Focus that came by Tab has the keys (arrows step), and Escape gives them back.

How an `Item` on a `Board` keeps it, with what is there today: `takesAllKeys()` is true only while typing or focused by Tab;
`key()` answers false for Tab and for Cmd or Ctrl chords, and false for Escape when it has nothing to cancel (the board then drops the
focus). The board gives the focus **before** the press, so `focusChanged(true)` sets "by Tab" and `pointerDown()` clears it.
`tests/ui/views/HandleKeysTests.cpp` has a stand-in that does this, and a case for each rule.

The handle is an `Item` on a `Board` only (agreed with IE-2, 22 Dec; its header: [ie2-handle.md](ie2-handle.md)), so the frame needs no new hook.
One set holds many handles: its `key()` answers true for Tab while it has another handle to go to, and false past its last.

**F6** (the lead's ruling, 22 Dec): with nothing pressed, 400 Tabs and 400 Shift+Tabs never reached a handle on ENGINE's stage (measured, the
demo's frame, 1280 x 800). F6 gives the keys to the other of the inspector and the stage, Shift+F6 the other way; the next Tab is that pane's own.
Tab is unchanged.

**The card** (the lead's ruling; the name agreed with IE-2 and IE-C): `virtual bool onHandle(funkgui::Point p) const { return false; }` in
`ui/app/Workspace.h`, asked before a left press is passed on. A stage with handles answers `handles_->contains(p)`. Without it, today's card.

## For the next package that adds a test

`ui.names` wants every `TEST` of an `.inc` file listed in `tests/ui/CMakeLists.txt`, and fails by name when one is not. A `VIEW_TEST` in a file
under `tests/ui/views/`, or a `BUILD_TEST` under `tests/ui/build/`, registers itself.
