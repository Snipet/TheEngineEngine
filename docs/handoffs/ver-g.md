# VER-G: an independent reading of the pilot stages (22 Dec 2026)

*Reviewer's page: verdicts and findings, no code. Each patch is taken at the sha256 its section gives, applied with `git am`, built in both trees, run, and broken on purpose in ways its author did
not list. MEASURED: run here. READ: in the code. JUDGEMENT: mine. Linux container, 4 cores. No macOS, no Windows, no person's hand, nobody has listened.*

## Where I stand, 30 Dec

*The pause of 25 Dec was lifted at 09:29 UTC.* Read since: `g-rebuild-pack` refiled, `n1-pipes-ramp-law`, `g-three-pass-packed` (sections 34 to 36).

**STOPPED 1 Jan at the owner's pause: where I stand is at the end of section 88.** **Next (1 Jan):** the 2.0 diesel's surge at a lift on v2 (section 85), when answered; G's pipes' mean v2 and N4's whole exhaust, when filed: section 78 again with the engine bay; HEAT's duck at a start; G's form 3 when filed; the fourth window's whole-cycle listening check (`TEE_LISTEN_EVERY=80`, `TEE_LISTEN_ROOM=0.9`, both cases) on the lead's final order; after the bake, `EngineTest.cpp:636`, `:637` and `:891`.

## The verdicts

| Patch | Verdict |
|---|---|
| `iec-valves-pilot.patch` | **GO WITH** `ie1-shift-tab.patch`, landed before a person is given it; its four gaps are held now (section 7) |
| `iec-valves-band.patch` | **GO WITH** `ie1-shift-tab.patch`, landed before a person is given it; its gaps are held now (section 7) |
| `ie3-engine-pilot.patch` | **GO WITH** `ie1-shift-tab.patch`, landed before a person is given it; its gaps are held now (section 7) |
| `iec-valves-head.patch` | **GO WITH** `ie1-shift-tab.patch`, as the stage it stands on; its three LOW are answered by `iec-valves-head-2`, read next |
| `iec-second-lobe.patch` | **GO** |
| `iec-valves-head-2.patch`, `iec-valves-short-free.patch`, `iec-shift-tab.patch`, `iec-bench-words.patch`, `ie3-shift-tab-back.patch` | **GO** |
| `ie3-section-valves.patch` | **GO WITH** `ie3-section-plug.patch` in the same push: without it the plug stands over the intake's edge |
| `ie3-section-plug.patch`, `ie3-section-cases.patch` | **GO** |
| `iec-never-float.patch` (today's stage, a fault on `main`) | **GO**; three cases asked for (MEDIUM), which may follow (section 9) |
| `iec-never-float-2.patch` `6df6c889`, `iec-valves-short-free-2.patch` `640a748c`, `iec-bench-words-2.patch` `89d5187e` | **GO**, each (section 9) |
| The simulator window's: `iec-lobe-short-ramp`, `iec-lobe-short-ramp-pilot`, `iec-free-valve-stage`, `iec-free-valve-float` | **GO WITH** S1's patches in the same push and the bake after it; one case asked for (MEDIUM), which may follow (section 11) |
| `iec-listen-case.patch` `efa7cc0d` (tests only) | **GO** (section 16) |
| `ie3-held-edge.patch` `5e787373` | **GO** (section 17); on the branch as `da63d7b7` |
| `ie3-listen-case.patch` `332da555` (tests only) | GO, **given at one moment of the idle's beat: too little** (section 18); on the branch as `82eed94c` |
| `ie3-listen-moments.patch` `488c0fff` (tests only) | **GO** (section 18); on the branch as `77f6068e` |
| `ie3-golden-words.patch` `c5ecced3` (tests only) | **GO** (section 19) |
| `ie3-listen-first-write.patch` `638c2160` (tests only) | **GO**; `7b6822d3` was not (section 18) |
| `iec-listen-header.patch` `0882d8af`, `iec-listen-header-2.patch` `2b1ab074` (tests only) | **GO** both (section 21) |
| `ie3-listen-bound.patch` `785fa044` (tests only) | **GO**, on the header, with or after `n1-pipes-smooth-v2-2s`, never before (section 21) |
| `iec-listen-first-write.patch` `9ecab982` (tests only) | **GO**; `cc1bbe5f` and `b5fad8a4` were **NO** (section 18) |
| `n1-shape-returned.patch` `ed969728` | **GO** (section 20) |
| `n1-pipes-smooth-v2.patch` `cdffd11c` with `n1-pipes-smooth-v2-2s.patch` `257acbd7` | **GO** (section 20) |
| `iec-listen-room.patch` `b15eb000` (tests only) | **GO** (section 21) |
| `iec-listen-there.patch` `03ac7055` (tests only) | **GO** (section 21) |
| `g-wall-switch.patch` `e8a9d9a4` (`41fe1bba` was not yet the whole cure) | **GO**, on `n1-pipes-smooth-v2`, its 2 s and `g-solve-open` (section 22) |
| `g-wall-rise.patch` `251f60f3`, refiled over `98c1a5d7` (over it) | **GO** (section 22) |
| `fp-garage-looks.patch` `7d907703` **with** `fp-garage-held.patch` `00b3ff5b` | **GO, the two together**, never the first alone (section 23) |
| `fp-hash-kept.patch` `9ab28fb4` | **GO** (section 23) |
| `fp-scope-pace.patch` `15732411` | **GO** (section 23) |
| `fp-frame-times.patch` `552d0efe` with `fp-frame-clock.patch` `324e3ae3` (a tool) | **GO**, the two together (section 23) |
| `fp-telemetry-whole-v2.patch` `113a8a85` | **GO** (section 23) |
| `fp-frame-lookback.patch` `6531265f` (the recorder) | **GO** (section 23) |
| `fp-frame-last.patch` `630bea50` (over it) | **GO** (section 23) |
| `iec-listen-filed.patch` `241976ab`, refiled over `4673f4c5` (tests only) | **GO** (section 21) |
| `n2-scroll-feed.patch` `a5d419af`, `n2-stage-split-case` `6b9be387`, `n2-scroll-feed-apply` `b3d36e13`, after `n2-stage-law` `010529dc` | **GO**, each, in N2's order and beside the content (section 27); `n2-scroll-feed-ui` is VER-E's |
| `g-junction-step.patch` `66b878eb` | my GO was **WRONG**: red in the default tier, and it made a three-pass muffler click (section 32) |
| the same, `0b11fb89` | **NO**: the three-pass muffler's click (section 32) |
| the same, v3 `306d784a` | **GO** (section 32) |
| the same, v4 `ba49a867` | **NO to its removal of two lines** (section 32): they stay, as in v3; my first GO on it withdrawn |
| the same, v6 `3af20f0a` | **GO** (section 32) |
| `g-rebuild-glide.patch` `9a914c8c`, `bbb6fb80` | **NO**: each red in the default tier (section 32) |
| the same, remade, `5a3935a4` | **GO** (section 32); its whole tier is stated on its page |
| `g-solve-open-older-held-v2.patch` `005a3ebd` | **GO** at the ramp's 2 s; its reading still moves with the ramp's length (section 32) |
| `n2-stage-law.patch` `010529dc` | **GO**; `9b7e0461` and `3e77f732` were **NO** (section 25) |
| `iec-second-event.patch` `fc9a9847` | **GO WITH** the lines not made anew at every frame (0.5 ms), and the rule's edge at 40 degrees looked at again (section 26) |
| `iec-second-event.patch` refiled, `62429f7e` | **GO**: both conditions met (section 28) |
| `g-leave-layout.patch` `49127577` | **GO**: the bang of section 27 is gone (section 28) |
| the same, v2 `47450ad6` | **GO**: my LOW closed, tests only (section 28) |
| `heat-loudness-highpass.patch` `dae7bd82` | **GO for the sound, 40 Hz kept**, on the owner's word (section 29) |
| `iec-second-event-2.patch` `37940679` | **GO**: both LOWs of section 28 closed |
| `m-rate-strikes.patch` `2b59e31c` | **GO**: the strikes' level and spectrum at 48 kHz are 96's, up to 10 kHz (section 30) |
| `m-rate-noise.patch` `f1a7dfe2` | **GO**: the noises at 48 kHz are 96's, by thirds of an octave and in the whole car (section 31) |
| `m-rate-noise.patch` refiled, `a4599a10` | **GO**: tests only, the squeal's window (section 31) |
| `d-vehsound-level.patch` `9a3bf263` | **GO**: the car's three noises held at their level (section 33) |
| `d-vehsound-level.patch` refiled, `954abc04` | **GO**: my LOW closed (section 33) |
| `g-rebuild-pack.patch` `1aeb3c68` | **GO WITH** two more flags (section 34) |
| the same, refiled, `e5238d99` | **GO** (section 34) |
| `g-three-pass-packed.patch` `04ece1fc` | **GO WITH** the help's words made true at full pedal too, and its whole tier stated (section 35) |
| the same, `a78c81e4` | **GO**, once its whole tier is stated on its page (section 35) |
| the same, `6676e6ae` | **GO** (section 35) |
| `n1-pipes-ramp-law.patch` `19da62b5` | **GO** for its hunk over v2 and my three checks (section 36) |
| `n1-click-against-control.patch` `9f8b3bfe` (tests only) | **GO**; its bound better at 2.4, and one sentence of it untrue until the ramp law lands (section 37) |
| the same, refiled, `cf07fbec` | **GO** (section 37) |
| `n1-pipes-ramp-law.patch` `40d9d7c8` (the rate at 0.30) | **GO**; two sentences of comment, LOW, wait for the next change to `engine.fm` (section 39) |
| `n1-pipes-ramp-law-rows.patch` `47a2e195` (tests only) | **withdrawn by N1** 30 Dec 15:20; my GO does not carry to its next form (section 39) |
| `g-rebuild-seeds.patch` `2c8964b0` (tests only) | **GO** (section 40) |
| `g-tail-one-moment.patch` `8249916b` (tests only) | **GO** (section 41) |
| `n1-pipes-ramp-law.patch` `bccb5976` (0.65 a second, least 0.25 s), in place of `40d9d7c8` | **GO** (section 43) |
| `n1-pipes-ramp-law-rows.patch` `a879db33` (tests only) | **GO**; its day case is at the 30 s limit (section 43) |
| `n1-pipes-ramp-law-v2.patch` `89dc251f` with its rows `44dadf0c`, in place of the two above | **GO**, both (section 43) |
| `g-stated-lengths-v3.patch` `20cc99f6`; now `g-stated-lengths-v4.patch` `b4527add` | **GO**, each (section 47) |
| `fp-tune-notice.patch` `27469fce` | **GO** (section 48) |
| `fp-gears-road-v8.patch` `58d1d0a8` (tests only) | **GO** (section 49) |
| `iex-air-named.patch` `bda796a9` | **GO**; three LOWs (section 50) |
| `ie1-gear-says.patch` `617daba7` | **GO WITH** D's mend of reverse (`sim/vehicle`) before it or beside it; one case asked for (MEDIUM), which may follow (section 51) |
| `iex-air-named-2.patch` `b4c6b462` | **GO**; one LOW (section 52) |
| `h2-two-stroke-start.patch` `b2b005b6` | By its sound alone: nothing that would hold it (section 53); no verdict on the rest |
| `ie3-layout.patch` `81fabfc0` (the rows open) | **GO WITH** one line, the cycle written by every pick, before it lands; one case asked for (MEDIUM), which may follow (section 54) |
| `l-one-intake-voice-v2.patch` `405554e0` | By its sound: **GO WITH** the exhaust's mend for a turbo in the same push, heard again on that stack; **NO alone** (section 55) |
| G's form (iv): the pipes' mean pressure mended and the steepening off, for a turbo (scratch, no file yet) | By its sound: **yes, and with L's `l-one-intake-voice-v2`** (section 56); no verdict on the file |
| `ie1-gear-says-v2.patch` `f42e5efc`, over section 51's | **GO WITH** D's mend of reverse, as before; my MEDIUM is held: the wait taken out is red now, 6 checks |
| `ie3-layout-2.patch` `16f344da` and `ie3-layout-cases.patch` `a0ed108d`, over section 54's | **GO** both: the interface's 498 by day green; the cycle for a listed engine alone, `sides` kept and `collectorTo` kept, red each (section 54's two MEDIUMs) |
| X-097, a click at a lift | Heard, if at all, as a crack of the overrun, not a fault (section 57) |
| `ie1-truck-hands.patch` `d234373e` | **GO on the flat and downhill; a climb wants a mend** (MEDIUM: rolling back, no gear goes in), before it lands if it can be had, else named with it (section 58) |
| `s1-wall-carry.patch` `8ec59715` | By its sound: the ticks are gone and nothing new is heard (section 59); no verdict on the rest |
| `d-truck-sounds-v3.patch` `60529e3e` | By its sound: **NO at the wheel** (8 to 17 dB(A) too loud and too bright: a low-pass, not another gain); the other views and the start: yes (section 60) |
| `d-truck-sounds-v4.patch` `2ddec866` (`sim` c32df4bc) | By its sound: **GO, all five views** (section 60, its end) |
| `ie3-layout-5.patch` `2d357fcb` (`-4` `1700fc4d` over H2's six) | **GO** (section 54, its end) |
| `heat-switch-keeps.patch` `a320bb6f` | By its sound: **(a), the engine's own answer; no step a person hears.** GO as a Known, with one MEDIUM to follow: a V12 all but stops (section 61) |
| `heat-open-duck.patch` `07fb1036` | By its sound: **GO, openings and quality changes both** (section 62); no verdict on the code |
| `l-firing-trim.patch` `ea37104c` | By hand, by its sound and broken: **GO** (section 75) |
| `n4-rotary-join.patch` `27165a82` | By its sound: **GO**; a jolt at the other end is older (section 76) |
| `n4-diesel-110-kw-v3.patch` `48ff01bb` | By its sound: **GO**; its "new" brief surge is there today too, lower down (section 77) |
| `g-pipe-mean-v2-DRAFT.patch` `fb28c71d` | **An early reading, no verdict:** v2 is coming (section 78) |
| `h2-rotary-key.patch` `c45be21d` | A four-rotor picked live and switched off at once starts by the key, 35 of 35 (8 of 35 stopped without it), and sounds like a start: **GO** (section 87) |
| `heat-duck-stopped.patch` `e8a40b6a` | The start heard, on a real engine: **GO** (section 83) |
| `s1-cam-light-pedal.patch` `e59c91df` | By its sound and its feel: **GO** (section 84) |
| `g-pipe-mean-v2` `515d674e`, cut and not filed | **Measures, no verdict** (section 82): the click is heard and is not the output's ceiling; one shipped build snaps that did not, the 2.0 diesel, by a SURGE, and the flat-plane a little; ten cars' levels |
| `h2-size-alone.patch` `09c7f21a` | By its sound and by the page: **GO**; section 79's four-rotor is cured (section 81) |
| `l-firing-trim-v2.patch` `21214092` | The difference alone: **GO** (section 81, its end) |
| The V12's knock at a light pedal, today and with S1's trial bound (no patch) | What is heard (section 80): **light knocks make no sound at all**, by a fault of ours |
| `heat-angle-glide-v2.patch` `35c418d3` | By hand, by its sound and broken: **GO**, behind `l-firing-trim` (section 79); a find beside it for H2: a four-rotor picked over a running engine stops |
| `heat-angle-glide.patch` `e0ea07d6` | By hand and by its sound: **GO WITH**, two before it lands: a quick hand on a fast mouse makes another engine with no silence over it; the exhaust's level steps in one sample as a bank turns (section 73) |
| `heat-open-duck-v2.patch` `60d38334` | By its sound: **GO**, as v1 (section 72) |
| `heat-switch-keeps-v2.patch` `94c04a54`, over `h2-opened-parts-v2` | By its sound: **GO**; the MEDIUM of section 61 is closed (section 70) |
| `ie3-stage-sides-2.patch` `97dab062`, for `4ac1830d` | **GO**; the LOW is closed (section 68, its end) |
| `h2-opened-parts-v2.patch` `2f828e73` | By hand and by its sound: **GO**, three LOWs (section 69); the code is VER3's |
| `n4-diesel-110-kw-v2.patch` `3fec63d8` | By its sound: **GO** (section 64, its end) |
| `ie3-stage-sides.patch` `4ac1830d` | **GO**; one LOW (section 68) |
| `n4-diesel-110-kw.patch` `4e7e2013`, for the window after the turbo's | By its sound: **GO**; it is still itself, and nothing new is heard where the torque falls (section 64). The figures are not mine to judge |
| `ie3-layout-6.patch` `a924afc6` | **GO**, as `-5`, read by its difference alone: the same files, every added and removed line the same and in the same order; only the lines around differ (the air conditioner's file is not under it). Then built at P's 20a (1 to 20 over `ce7e9cf2`, `sim` 9ed65767 unmoved): the interface's day tier 506 of 506; every row that takes the focus walked by the keys, in the page's order, none missed (V6, two-stroke, rotary, listed V8; folded and open), the older air conditioner switch among them where it stands today, on a two-stroke too; no word over another; the page looked at, folded and open: right |
| `l-one-intake-voice-v2.patch` `405554e0`, on the turbo window's stack | **NO alone,** still (section 66): the seat falls 3 to 17 LU under today's on the turbo four and the boxer, up to 11 on the kei |
| `n4-outlet-heat.patch` `bccda863` | By its sound: **GO** (section 67) |
| `ie3-bank-drag-2.patch` `9ef4ccc1`, after `ie3-layout-6` | **GO,** nothing open (section 63, its end) |
| `ie3-pin-table-carry.patch` `bbd9a367`, after it | **GO,** nothing open (section 63, its end) |
| `ie3-bank-drag.patch` `75d89375`, after `ie3-layout-5` | **GO WITH** the old number typed back after a drag, before it lands (MEDIUM, this file's own: a V8 is refused); a pin's cell in its table carries nothing (MEDIUM, may follow) (section 63) |
| `ie3-window-edit.patch` `f42f89e0`, now `ff69e13c` (its message alone changed) | **GO, with** `ie3-window-count.diff` `422daf68` in the same push (section 17) |
| `iec-valves-softest.patch` `093e2db3`; tests only: `iec-valves-softest-2.patch` `ef820e56`, `iec-valves-cases.patch` `bb6987b2` | **GO**, each (section 14) |
| `ie3-pilot-overprint.patch` `f0840383`, `ie3-pilot-numbers.patch` `8d4d2f97`, `ie3-pilot-revision.patch` `d2de1d82`; tests only: `ie3-text-cases.patch` `ffea4920`, `ie3-framedoc-cases.patch` `60560038` | **GO**, each, in IE-3's order (section 13) |
| `ie3-engine-overprints.patch` `45914ec4`, `ie3-text-split.patch` `0a51ca81`, `iec-valves-overprints.patch` `a974fe10`; tests only: `iec-overprints-cases.patch` `f6d08536`, `iec-window-cases.patch` `00f53638` | **GO**, each (section 12) |
| `iec-valves-band-2.patch`, `iec-valves-inks.patch`, `ie3-engine-inks.patch`, `ie3-gesture-watch.patch`, `ie3-reviewer-cases.patch` (tests only) | **GO**: each of my breaks they are for fails with them, and they pass on the code unchanged |

## The three stacks

| | First | Second | Third |
|---|---|---|---|
| Base | `246e663d` | `358deb78` | `b0c90d13` (IE-1's eight and W's five landed in it) |
| Under the stages | IE-1's seven, IE-2's four | IE-1's twelve (the eight, then `ie1-bursts-chat-window`, `ie1-frame-cases`, `ie1-gesture-closed`, `ie1-shift-tab`), IE-2's five and `ie2-tab-case` | IE-1's other four, IE-2's five and `ie2-tab-case` |
| The stages | `iec-valves-pilot` `d8512991`, `iec-valves-band` `cf63fdb1`, `ie3-engine-pilot` `8e7d5f6f` | the same three | the same three, IE-3's three of tests, IE-H's three, **`iec-valves-head` `dda7b928`, `iec-second-lobe` `960f8e3d`**; also `iec-shift-tab` and `iec-valves-short-free`, not judged |
| Builds, both trees | no warning from our code | no warning from our code | no warning from our code |
| Lint | ok (659 sources) | ok (663 sources) | ok (671 sources) |
| Whole default tier | **851 of 851** | **861 of 861** | **884 of 884** |
| Window tests | **17 of 17**, and see below | **17 of 17** | **17 of 17** |
| Nightly | 6 of 6: `shell.workspace.engine`, `.valves`, `ui.build.reverse`, `ui.frame.pictures`, `ui.build.inspect.pictures`, `ui.stages.help.pictures` | the same 6 of 6 | the same 6 of 6 |

All MEASURED. The three stages were built together, not each alone. Every hash is on its author's page.

**The window tests' first run was 16 of 17, my own mistake:** I had not built `tee-mcp`, and `shell.window.wake` said so ("bin/tee-mcp: No such file or directory"). With it built all seventeen were run again
as a set.

**Which build compiled them** (READ from the targets): every file of the three patches is compiled by the dev tree. None is the application's alone.

**No nightly case opens a pilot** (READ): `shell.workspace.engine` and `.valves` open today's stages. What covers the pilots in the application is the authors' scripted runs, by hand.

## The finding that holds them: Escape after a Tab in a drag

MEASURED on the first stack, in the frame, on all six cam handles and all four cylinder handles, with Tab and with Shift+Tab: a handle dragged, Tab, then Escape, and the value stays where the hand left it. The plan's
rule is that Escape always reaches the handle. MEDIUM. It is VER-E's finding, on the real stages. **On the second stack, with `ie1-shift-tab`, all ten go back,** with no step and no gesture left. The lead's ruling (14:27):
both pilots GO WITH that patch landed before a person is given them.

## The authors' runs in the application, repeated (first stack, `tee-headless`)

| Run | Checks | Faults | Rpm in the drag | The sound differs from no hand at |
|---|---|---|---|---|
| `--pilot valves`, the intake's peak | 9, none failed | 0 | 726 to 774 (no hand: 744 to 774) | 4.214 s |
| `--pilot valves`, past the band, the roadster | 5, none failed: 187 and 151 | 0 | 827 to 894 | not compared |
| `--pilot engine`, the compression, ten seconds | 10, none failed | 0 | 736 to 770 (no hand: 743 to 770) | 5.259 s |
| the two with no hand | 2 and 4, none failed | 0 | | |

Seen in two pictures: the hatched stop with its reason in amber, the ghost, "was 240.0 deg"; in ENGINE the dashed old deck, "was 9.6", and no card over the drawing.

## My probes

- **The band:** 1751 stops, from 30 pairs of lift and fatness and ramps of 4 to 90 degrees. None lands on a lobe the simulator makes otherwise, and the two stops never cross. By the drawing's own `Lobe::build`, not by the running simulator.
- **Random hands:** 88 sequences a stage on the first stack and 35 on the second (press, move, wheel over a grip, keys, undo and redo, F6, another workspace; the second also presses anywhere on the stage and turns the wheel anywhere over the
  panel). At rest no gesture was open, and undo gave every value back exactly.
- **They would not have found the lost undo that `ie1-table-left` cures.** The first 88 never turned the wheel over the panel. The 35 did, and changed something 14 times in VALVES and 5 in ENGINE, but over the demo's document and with that patch
  in; I did not record which rows. `build.row.remade` is what holds it.
- **A free valve's peak at the cycle's end** (VER-E's LOW): today's stage and the pilot stop at the same place, 0 and 720. No difference; the pilot also says why.

## 1. `iec-valves-pilot.patch`

- **Read:** without the handle set today's lines run as they did; the two differences I found there are the draw key, which mixes two more numbers (the band's), and the piston's room moved into one function. VER-E's three points are kept in this filing.

| My break (`ValvesWorkspace.cpp`) | Result |
|---|---|
| 893, the room's doubt without the phaser | `valves.edit.stage` 1145, 1149; `.look` |
| 841, the number at the inner marks | `valves.edit.look`, `.band` (goldens) |
| 337, `closeGestures` not passed on | `valves.handles.closed` 441; `valves.edit.undo` 1180 |
| 163, the handles left out of the draw key | `valves.edit.rest` 1286 |
| 750, Delete on a free valve's peak goes to another middle | **NO TEST FAILS** |
| 942, a free valve's ghost with its ends swapped | **NO TEST FAILS** |
| 948, the ghost with the new ramps, not the old | **NO TEST FAILS** |
| 1254, the ghost in the other cam's ink | **NO TEST FAILS** |

LOW, all four: the code is right today. They may follow the landing.

## 2. `iec-valves-band.patch`

| My break | Result |
|---|---|
| `ValvesModel.h:169`, no margin at the soft end | `valves.band` 982, 991; `.handles.corners`; `.edit.limits` |
| `ValvesModel.h:150`, "made otherwise" at ten times the tolerance | `valves.band` 968 |
| `ValvesWorkspace.cpp:866`, the exhaust's float from the intake's speed | `valves.edit.band` 1076 |
| 1199, "+N MORE" one too few | `valves.edit.band` (golden) |
| 703, the exhaust's marks stopped by the intake's lobe | `valves.handles.range` 533 |
| 703, **stage B's marks stopped by stage A's lobe** | **NO TEST FAILS** |
| 672, **the band kept by the lift alone, so a new fatness gets the old band** | **NO TEST FAILS** |
| 875, **stage B's lobes never said to be made otherwise** | **NO TEST FAILS** |
| 862, a float said only 10 % under the redline | **NO TEST FAILS** |
| 159, the redline and the exhaust's float out of the draw key | **NO TEST FAILS** |
| 897, "made otherwise" lost beside the piston's doubt | **NO TEST FAILS** |
| 711, the stop's sentence with a wrong 1 mm figure | **NO TEST FAILS** |
| 1202, the page's amber lines in grey | **NO TEST FAILS** |

MEDIUM: the three in bold on the left. Each would give a person a wrong stop, or a silent wrong cam, on a build with two stages or another fatness. The code is right today. **Asked for:** a drag of a stage B mark whose lobe differs from stage
A's; the fatness changed and the mark dragged again; `INTAKE B RUNS ...`. The other four words and figures are LOW.

## 3. `ie3-engine-pilot.patch`

- **Read:** `CylinderEdit` writes a listed engine's two fields in one gesture and reads them back; the stops are the simulator's. A drag of the bore, the stroke or the rod can stop a running engine: the simulator's fault, said on its page, not measured here.

| My break | Result |
|---|---|
| `CylinderEdit.cpp:134`, bore over stroke not written when undersquare | five cases, `engine.edit.arithmetic` 708 among them |
| `CylinderEdit.cpp:219`, a stop's own value typed back refused | `engine.edit.limits` 824 |
| `EngineWorkspace.cpp:1181`, the stroke drifting in a bore's drag | `engine.edit.hold` 272, `.drag`, `.keys`, `.a11y` |
| 1201, 1342, "Size" one cylinder's (the words; the figure) | `engine.edit.hold`; `.stage`, `.said` |
| 1216, the stroke's doubt another's | `engine.edit.said` 639 |
| 1308, the ghost following the hand | `engine.edit.hold` (golden) |
| 1186, **an unset stroke of your own engine shows the bore** | **NO TEST FAILS** |
| 1346, **the piston speed in ft/min under "m/s"** | **NO TEST FAILS** |
| 168, the hold left out of the draw key | **NO TEST FAILS** |
| 1343, 1345, 1347, B/S, ROD / S or PISTON SPEED never amber (each) | **NO TEST FAILS** |

MEDIUM: the first two in bold on the left; each would print a wrong number. The code is right today. **Asked for:** an unset engine whose dials give a bore unlike its stroke, its number read; the figures read once in imperial units. The rest LOW.

## 4. The inks no case holds (MEASURED, each broken)

The lead's rule: an amber, or a strong against a faint, that a person relies on is held by a fact in a case. These are not, on either stage:

| Ink | Where | Who |
|---|---|---|
| Every doubt, and every stop's words and hatched edge | `Handles.cpp:41`, `amberOn`: grey passes all 142 handle, frame, VALVES and ENGINE cases | IE-2 |
| The page's lines: float, and a lobe made otherwise | `ValvesWorkspace.cpp:1202` | IE-C |
| The ghost of the lobe in its own cam's ink | `ValvesWorkspace.cpp:1254` | IE-C |
| B / S, ROD / S, PISTON SPEED in amber | `EngineWorkspace.cpp:1343`, `:1345`, `:1347` | IE-3 |

**All of them are held since** (section 7). What was held is the words (`doubted()`, `said()`, `valvesWarnings()`). The three ENGINE figures have no words of their own beside them, only the ink. A derived size is dim **and** says "derived". I did not break the inks of the dimension lines at rest,
of the parked lobe, or of STAGE B's reason (`EngineWorkspace.cpp`, the cam's `stg.why`).

## 5. `iec-valves-head.patch`

- **Taken:** `dda7b928`, over IE-H's three (`fed244b1`, `fa3f7576`, `a1f609ce`), on the second stack. So `ieh-head-below.patch` is called by a stage here, and by no other.
- **View cases** (`ui.valves.*`, `ui.engine.*`, without the pictures), unbroken: 81 of 81.
- **The application, repeated by me** (the 2.0 L turbo four at idle, `--pilot valves`): the intakes' rim 20 px in over 1.5 s: 33.8 to 24.0 mm sent, 740 to 774 rpm in the drag, 739 to 758 after it, no fault: the page's figures. And pulled 150 px out: it stops at
  80.0 mm, the field's range, not at this engine's bore of 82.5; both stop and "valves touch, seen flat" in amber; 726 to 774 rpm. *Three checks of my two scripts failed, by my own wrong expectations:* a stored 0.028 asked for with `==`, and the bore expected
  as the stop.
- **The eleven pictures, each looked at by me** (an agent, not a person). The eight blessed again: the four small ones have the HEAD tab and nothing else new; the four large ones have the HEAD panel, a smaller ring and a shorter bench. The derived sizes are dim, and the words
  say so. The three new ones show what the page says. In `.head.held` the words cover much of the exhausts and part of the panel's own sentences while a rim is in the hand (LOW: the part in the hand and the sizes stay clear).

| My break (`ValvesWorkspace.cpp`) | Result |
|---|---|
| 1563, the ghost on the other kind; 898, the words over the hand; 882, "of the bore" by another number | `valves.edit.head.look` (golden), each |
| 2158, a panel of its own where it does not fit | `valves.edit.head.place` 109; `.a11y` |
| 874, touching not said at the handle | `valves.edit.head.touch` 239 |
| 865, a valve stated over the bore does not come away at once; 2159, dragged to 0 | `valves.edit.head.stops` 218; 187 |
| 872, taking a rim selects the cam; 1187, the tabs' row selects the head | `valves.edit.head.drag` 158; `.place` 83 |
| 330, a rim under the pointer lights the intake cam | **NO TEST FAILS** |
| 848, the field's range on a big bore no longer a stop | **NO TEST FAILS**: the handle's own range stops it there with other words ("the most it takes"), so these lines say nothing a person sees |
| 897, the exhaust's pixel with the wrong sign | **NO TEST FAILS**: it is read only for which side the hatched edge stands |

LOW, all three.

## 6. `iec-second-lobe.patch` (today's stage)

- **Taken:** `960f8e3d`. **`valves.lab` before and after, looked at and compared pixel by pixel:** nothing differs but the small lobe at the cycle's two ends: steeper, flat at its top, shorter. That is the reason given.
- **Breaks, 4 of 4 caught:** the greater of the two flanks, and the lobe a cam again (`build.lobe.free` 80, 91, and `valves.lab`); a short free event drawn as asked, and a degree too short (`build.lobe.free` 80, 91). The case compares with the simulator's own shapes.

## 7. The gaps, closed: every break of sections 1 to 4 that failed no test fails one now

MEASURED: the authors filed tests-only patches, and I made my own 19 surviving breaks again over them.

| Patches | My breaks again | Fail |
|---|---|---|
| `iec-valves-band-2` (`023da6db`), `iec-valves-inks` (`7b7b4b93`) | twelve, sections 1 and 2 | `valves.edit.band.more` (seven), `valves.edit.ghost.was` (four), `valves.edit.inks` (the page's amber; the ghost's ink too) |
| `ie3-engine-inks` (`8250e34f`), `ie3-gesture-watch` (`8e8e3c5f`), `ie3-reviewer-cases` (`113bbf5a`) | six, section 3 | `engine.edit.inks` 795 (three), `.units` 746, `.keys` 481, `.hold` 301 |
| `ie2-handle-inks` (`0f2546c0`, after `ie2-gesture-watch`) | the shared amber made grey | `ui.handle.inks` 469, 484, 485 |

**They were gaps in the cases, not faults in the code:** the pilots' files are the same (`d8512991`, `cf63fdb1`, `8e7d5f6f`), and the new cases pass on them unbroken. The pilots should land with these beside them. `iec-valves-band-2` applies directly after the band; it does not apply after `iec-shift-tab`.

## 8. The fourth and fifth stacks: seven small patches

**Stack four** (dev and application trees): IE-2's nine, IE-1's four, the pilots with their tests, IE-H's three, the head, the second lobe, then `iec-shift-tab` `aa42219c`, `iec-valves-short-free` `14b527bc`, `iec-valves-head-2` `36543801`,
`ie3-section-valves` `79496e3f`, `iec-bench-words` `6f64b2ad`, `ie3-shift-tab-back` `38b49962`, on the tip that held IE-1's eight, W's five and M3's three. No warning from our code; **tier 894 of 894; window tests 17 of 17; nightly 6 of 6.**
**Stack five:** the same, `ie3-section-plug` `c2196532` and `ie3-section-cases` `4bc0df66`, the dev tree. No warning, lint ok (676 sources); **tier 894 of 894; nightly 6 of 6** (no application tree of its own: the two patches it adds are compiled by the dev tree). The VALVES and ENGINE view cases pass on both, 90 of 90; the breaks were run over those.

| Patch | Read, and seen | My breaks |
|---|---|---|
| `iec-valves-head-2` | The dead branch is out and the words asked for are the ones shown | a rim lighting the cam, the hatched edge's side, the bore's stop gone: `valves.edit.head.place` 114, `.stops` 210, 247 |
| `iec-valves-short-free` | The words are what the simulator runs: `cam.fm:151` takes the longer of the length asked and two flanks and a degree | the exhaust's line from the intake, no words at the handle, a wrong figure for the flanks: `valves.edit.short` 1144, 1145, 1149; a cam said too: seven cases. **Said only from five degrees over: NO TEST FAILS** (LOW) |
| `iec-shift-tab`, `ie3-shift-tab-back` | One argument, and tests | without the argument: `valves.edit.keys` 902; IE-2's part taken out: that and `engine.edit.frame` 621 |
| `iec-bench-words` (today's stage) | The two words stand apart about the middle of their marks | swapped, or only touching: `valves.benchwords` 740, 708. **The marks themselves moved with the words; the pair past the plot's end: NO TEST FAILS** (each LOW) |
| `ie3-section-valves` (today's stage too) | All eleven pictures seen before and after: every changed pixel is in the section's head. The plug stood over the intake's edge in all of them | one derived said as both, an ink exchanged, the line not lowered: `engine.section.sizes` 94, `.drawn` 183, 190. **NO TEST FAILS** for the five below |
| `ie3-section-plug` | Seen: the plug stands between the two heads in all eleven, and no other pixel moved | the plug at the exhaust's edge, or on the wrong side: `engine.section.sizes` 110, `.drawn` 244, goldens. **The word SPARK left on the axis: NO TEST FAILS** (LOW) |

**The five below and the word SPARK are held since by `ie3-section-cases`:** I made the six again and each fails (`engine.section.sizes` 123, 126, 149; `.drawn` 279, 296, 320). The five of `ie3-section-valves`, all LOW: the spread with another gap (`SectionValves.cpp:31`); an exhaust held at the bore not said so (:45; the line still says OVERLAPPING in amber); the cam dial's words where a document names no valves (:38); the names' room by the old sizes
(`EngineWorkspace.cpp:976`); the line's guard for a two-stroke (:1138).

## 9. `iec-never-float.patch` (today's stage)

- **Taken:** `4b4519fc`, on the branch's tip `c0b796bb`.
- **Run:** no warning from our code in either tree, lint ok (659 sources); **the whole default tier 834 of 834; window tests 17 of 17; nightly 5 of 5** (`shell.workspace.engine`, `.valves`, `ui.build.reverse`, `ui.frame.pictures`,
  `ui.stages.help.pictures`). No golden moved. Compiled by both trees.
- **The claim against the running simulator (MEASURED),** a probe of mine over every file under `content/builds` that loads as a build, parts included: of 292 four-strokes, 195 state no spring rate and read a float speed of 0; 97 state one and read a speed, never 0.
  Among whole builds, counted from the files: 136 of 204 four-strokes state none (IE-C counts 123 of 169, by another list).
- **0 is "never" (MEASURED on seven, READ for the rest):** seven of the 0s revved to their limiters, up to 16,032 rpm, without floating; an eighth, a large diesel, did not start in my probe. `float.fm`, `speedFor` and `severity`: no rate or air springs gives 0, and 0 never floats.
- **There is a third way to 0 (READ):** under the cam dial the simulator returns before it writes the speed (`valvetrain.fm`, `telemetry`). 162 of the 195 are such. "never" is true there. The reason said, "SPRING RATE 0", is not the whole of it, and with a rate stated under the dial the
  page says "never" and no reason. LOW: no shipped build does that.
- **In the application (MEASURED, seen):** `bike-adventure-twin` at idle, before: "0 rpm", "NEAR FLOAT -1387" in amber, the reason printed over CYLINDERS; after: "never", "SPRING RATE 0: NO FLOAT", nothing amber. The 1.8 L roadster with its own spring: 7651 rpm and a margin. With its spring at
  0.88: "NEAR FLOAT 213" **in amber**; at 0.70: "FLOATING NOW -546" **in amber**.

| My break (`ValvesWorkspace.cpp`; the 92 VALVES, ENGINE and frame cases) | Result |
|---|---|
| 1221, the reason in amber; 1214, valves that float said "never" | `valves.neverfloat` 786; 795 |
| 1221, **the reason back over CYLINDERS** | **NO TEST FAILS** |
| 1225, **a real near-float never amber** | **NO TEST FAILS** |
| 1214, **any speed up to 3820 rpm said "never"** | **NO TEST FAILS** |
| 1216, near from 100 rpm, not 500; 1192, air springs given the rate's reason; 1218, "never rpm"; 1214, a rate of 0 not said without telemetry | **NO TEST FAILS** (each) |

MEDIUM: the three in bold on the left. The code is right in all seven. The cases may follow the landing.

**`iec-never-float-2.patch` `6df6c889`, GO (MEASURED).** On `bd25dfab` with the first patch: no warning; **the whole tier 841 of 842**, its only red `assistant.sim` (`ToolsTest.cpp:588`, `:590`), known, in the test's own rig and in no file of this patch, not run again; **nightly 5 of 5.** My seven that failed
no test, made again: each fails `valves.neverfloat.words` (846, 848, 857, 873, 876, 887). The cam dial has its own reason, one letter shorter than the spring's, so it fits where that does (READ).

**`iec-valves-short-free-2.patch` `640a748c`, GO (MEASURED).** Tests only. On the head's stack 146 of 146 view cases; the words said only from five degrees over, my break that failed nothing: `ValvesHandleTests.cpp:1144`.

**`iec-bench-words-2.patch` `89d5187e`, GO (MEASURED).** No warning, lint ok; 27 of 27 VALVES cases. The marks moved with their words: `valves.benchwords` 749; the words only touching: 709. The guard it drops could not act: the fields stop at 70 mm (READ). **The pair of words pushed 30 px to the right: NO TEST FAILS** (LOW).

**For every stage: `textFaults` does not see a small overprint** (corrected at 16:41; I first wrote "about 4 px", reading the glyphs' quads as ink). A quad carries 7 texels of the atlas's padding a side, some 1.5 px on the 10 px type, which its trim of 1.5 px takes off; what it then
forgives is the 1 px of overlap it allows (`tests/ui/views/EngineTests.cpp:274`, `:305`; READ). On larger type the trim is less than the padding. This fault's overprint passes it (MEASURED: my break puts it back and the case stays green).

## 10. Text over text, every stage

**What was looked for (my choice).** A glyph's ink is its quad less the seven texels of padding the atlas gives it a side. Two glyphs of **different words** may share one texel each (0.4 px on the 10 px type: the antialiased edge) and no more, in both directions at once.
What something opaque covers, or a panel clips, is not counted. The chat's own face is not looked at.

**How (MEASURED).** A probe of mine in a scratch tree, never pushed: the frame with today's stages on the tip, 306 files under `content/builds` that load as a build (parts included), each with the engine started, half idling and half at full throttle, all eleven pages at five window sizes; on every twelfth build
each small button on the stage pressed too, at two sizes: 19,048 frames. Then the demo engines' stages, 2,034 frames. Then both again with the two pilots, 19,002 and 2,052. Each row below was looked at in a picture. **A person would see every one.**

| | Page | The two texts | Most ink over ink | Builds (first named) | Sizes |
|---|---|---|---|---|---|
| T1 | ENGINE | `2 S N, at 10500 rpm (redline)` over `the build's ratio` | 2.95 px | **all 306** | 1920x1080 only |
| T2 | VALVES | `INTAKE PHASER SLOWED: COLD OIL` over `EXHAUST PHASER SLOWED: COLD OIL`: neither can be read | 3.48 px, 13 letters | 38 (`v10-52`), while the oil is cold | 1100x700 |
| T3 | CAR | `FRONT AXLE TORQUE` over `REAR AXLE TORQUE` | 3.23 px | 17, all-wheel drive (`boxer-four-turbo-unequal`) | 1100x700 |
| T4 | EXHAUST | `TURBINES` over `CONVERTER` or `HIGH-FLOW` | 3.12 px | 14 (`straight-six-twin-turbo-30`, `flat-plane-v8-39-twin-turbo`) | 1100x700, 1280x800 |
| T5 | AIR | `1` over `2`, the names of two compressors working at one place on the map | 4.59 px | 11 (`twin-turbo-hot-vee-v8-40`) | all five |
| T6 | ENGINE | `1` over `2`, two cylinders on one crankpin | 3.41 px | 4 (`bike-v4-bigbang`, `bike-v4-screamer`) | all five |
| T7 | ENGINE | the banks' names and angles over one another: `BANK A` over `BANK B`, `BANK C` over `BANK D`, both pairs of angles | 2.98 px | `w16` at all five, `w12` at two | see left |
| T8 | ENGINE | `BANK A` or `BANK B` over the next bank's angle | 3.17 px | `vr6-28` (three files), `v16-45` at all five; `v12-65`, `ref-15-v12-60` at three | see left |
| T9 | the cockpit's bar, under every page | `X100 RPM` over `LIMITER` | 2.42 px | 6 slow diesels on their limiters (`diesel-v8-truck`) | 1100x700, 1280x800 |
| T10 | LISTEN, TUNNEL pressed | `TUNNEL WALL` over `TUNNEL WALL` | 3.11 px | the demo engine (no build needed) | all five |
| T11 | SCOPE, PRESSURE pressed | `PEAK` over `EVO 138` | 3.45 px | the demo engine | 1100x700 |
| T12 | ENGINE | `INTAKE` over `EXHAUST`, in the section | 1.50 px; **3.27 px with the pilot's section** | `x007-heavy-piston`, a finding's build | all but 1920x1080 |
| T13 | VALVES | `EXHAUST` over `INTAKE`, the lobes' names | 3.33 px | `x036-random103`, a finding's build | all five |
| T14 | AIR | the compressor's `1` over an axis numeral, or over `CHOKE` | 1.79 px | `rotary-twin-13`, as the point moves | three |

Where they are drawn (READ): T1 `EngineWorkspace.cpp:833`, `:849`; T2 `ValvesModel.cpp:311`; T3 `CarWorkspace.cpp:979`, `:996`; T4 `ExhaustWorkspace.cpp:1031`, `:1077`; T6 `EngineWorkspace.cpp:586`; T7, T8 `:690`; T9 `Cockpit.cpp:116`; T10 `ListenWorkspace.cpp:594`;
T11 `ScopeWorkspace.cpp:201`, `:209`; T12 `EngineWorkspace.cpp:918`; T13 `ValvesWorkspace.cpp:945`.

**The probe itself:** `patches/verg-text-over.patch`, sha256 `11ea0e28...`, tests only, NOT TO LAND AS IT IS (it prints and fails nothing). Its rule for a word, a cover and an ink is in the head of `VgText.h`. The 306 builds took 6.5 to 8 minutes as three processes on this 4-core
machine with other work beside them, 11.5 as two with the pilots (MEASURED).

**T1 is older than today (MEASURED):** on `8ea7ca74`, `main` as it was this morning, the same row on all 306 builds, the same 2.95 px. `ie3-derived-redline` did not bring it.

**The pilots** add no row and cure none; T12 is wider with ENGINE's.

**Mended, and swept again by the same probe (MEASURED; no tier or breaks of mine, so not verdicts):** `iex-overprints` `b3997f07` (refiled: at full throttle a name of the first filing jumped, by IE-X's count) on `c5f14d18`, AIR and EXHAUST, all 306 builds at five sizes: T4, T5, T14 gone. `ie3-engine-overprints` `45914ec4` on `c514c344`, ENGINE, the same: T1, T6, T7, T8 and, on
today's stage, T12 gone. Neither brings a new row; both seen in pictures. T14 rests on IE-X's own case, which moves the points: my sweep sees one moment of each build.

**ENGINE's pilot (MEASURED):** IE-3's whole order with `ie3-pilot-overprint` `90ef8e8f` last, 21 patches on `1039c8e8`, the same sweep: all five of ENGINE's rows gone there too. With `ie3-engine-overprints` first, `ie3-section-plug` needs `git am -3`; it merges without a conflict. Seen there, both LOW: on
`x007-heavy-piston` GAS's value lies hidden under the compression's chip; on `w16` two dimension chips stand over the section panel's left border.

**The trim is not what hid these (JUDGEMENT, from the figures).** All fourteen reach more than the 1 px that `textFaults` allows today. It passed because no case shows it these builds, these sizes or these states: the demo engine has no second axle, no W, no cold oil. A tighter trim alone would leave them
all in place; what would hold them is the check run over the shipped builds.

**And measured:** `textFaults` made by this section's rule in a scratch tree, on `bd25dfab` with the two never-float patches: all 380 quick `ui.` cases pass. No case of today's would go red.

**What this does not see:** words that only touch, or stand too close. The springs' reason over CYLINDERS (section 9) was such: it was on this tree's VALVES and made no row (MEASURED), and is plainly wrong to look at. Nor a state my probe did not make: a card open, a handle held, a long name typed.

## 11. The simulator window's four on the pilot's stage

- **Taken:** `iec-lobe-short-ramp` `299adc00`, `iec-lobe-short-ramp-pilot` `b3ca7707`, `iec-free-valve-stage` `624e7b46`, `iec-free-valve-float` `b90dac7f`, on `81a92dae` (the pilot and the band on the branch), with S1's ten and `s1-cases-last`, `iec-never-float-2` and `iec-bench-words-2`. The four `-today` files are not judged.
- **GO WITH S1's patches in the same push, and the tables baked again after it.** Seventeen patches, plain `git am`. No warning in either tree, lint ok (665 sources).
- **The whole tier 884 of 885 (MEASURED).** The one red is `host.sim.bakes`: 5 of its 17 cases, each `knockLimitCurrent` false at `EngineTest.cpp:1344`: the tables are keyed to the simulator, which this step changes. I ran that one a second time to read its log, not to clear it. `assistant.sim` passed.
  **Window tests 17 of 17; nightly 5 of 5.** `build.lobe.law` and `build.lobe.free` pass. `valves.lab` moves once, as IE-C says.
- **Seen:** a free intake's page has its actuation, opening, closing, flank and lift, and a line, not amber, that says what became of the rest. The springs' panel: "EXHAUST FLOATS AT 8000 rpm" with a free intake, "never, FREE VALVES: NO CAM TO LEAVE" with both free, on the large stage; the smallest has them on a tab I did not open.
- **What is offered against what is read (READ):** `lab.fm`, `apply()`: a free valve reads its opening, closing, lift and the flank, on both stages; the phaser moves it still. The page offers those and no other.

| My break (107 VALVES and frame cases, and five of `ui.build`) | Result |
|---|---|
| Stage B of a free valve at its own lift; the lift called unread; the exhaust's stage B lift still offered; one free valve takes the stages away; the page not made again; the search without a reason | `valves.free.page`, `.free.search`, `.handles.moves`, `.lab`, `build.lobe.free` |
| The cam dial offered where nothing reads it | `build.valves.camdial` |
| The exhaust never the first to float; the two speeds changed about | `valves.free.float`, `valves.edit.inks` |
| The old law for a ramp too short; the sharpest ramp found coarsely; the ramp past the peak | `build.lobe.law`, `valves.band` |
| **FLANKS gone from a free intake's page** | **NO TEST FAILS** (MEDIUM: a field of a person's out of the page and nothing says so) |
| "NO CAM TO LEAVE" said with one valve free | **NO TEST FAILS** (LOW: shows only where the other has no spring rate) |
| The new branch taken by a build that states no 1 mm duration | **NO TEST FAILS** (LOW) |

The three cases may follow the landing: the code is right in each.

## 12. The two overprint patches: ENGINE's and VALVES'

**`ie3-engine-overprints` `45914ec4` and `iec-valves-overprints` `a974fe10`: GO, each.** Taken together on `112c1e17`; they touch no file in common. MEASURED: no warning, lint ok (665 sources), **the whole tier 861 of 861, nightly 5 of 5**, no golden moved. The application's tree was not built with them: every file is compiled by the dev tree (READ).

**ENGINE.** T1, T6, T7, T8, T12 gone (section 10). *Was a label dropped to make room?* No (MEASURED): every word on ENGINE's stage, before and after, 306 builds at five sizes, 1,530 frames: 1,204 the same to the word; 324 only lose the formula or a tail (`2 S N, at 10500 rpm (redline)` is `at 10500 rpm (redline)`,
`rod 3.3 r, the reference's` is `rod 3.3 r`); 2 say four banks as `A -52.5`. The tabs of a small window were not in this comparison; IE-3's case looks at them for ink.

| My break (71 ENGINE, stage and frame cases, and `build.engine.text`) | Result |
|---|---|
| Each of the five mends taken out: the pins, their size, the banks, DERIVED's words, the valves' names; a W's banks not said; the redline unsaid; no shorter wording | `build.engine.text`, each |
| The banks named on the wrong rows; always the shortest words | ENGINE's goldens |
| **INTAKE and EXHAUST changed about over a narrow bore** | **NO TEST FAILS** (LOW: one finding's build) |
| A row let out of its room; a clear row passed through the rule | **NO TEST FAILS** (LOW; no shipped build shows either) |

**`ie3-text-split` `0a51ca81`, tests only: GO (MEASURED),** straight after the patch above, as it would land first. The quick `build.engine.text` looks at 12 engines and takes 11 s by hand, most of it the simulator's compiling (READ); the sweep of all 306 builds is `ui.build.enginenightly`, passes, and CTest lists it for the night alone. Eight of the nine breaks the full case held, made again with the split alone: the quick case fails under every one. No whole tier of its own; it is in the one of the pilot's order.

**VALVES.** T2 and T13 gone, and **the widths between (MEASURED):** every 9 px from 1100 to 2100, at a height of 700 and at one rising with the width, the 45 shipped files with two phasers or a free valve, engines started, waiting for warm oil, for pressure and for nothing, both stages: 60,624 frames, no row. IE-C's ink rule and mine give the same figures on its two builds;
its word rule is another, and I found no case where that hid one: my sweep, by mine, is as empty as its own. Seen: `v10-52` cold and without pressure, each line whole beside its band.

Of my eleven breaks five fail `valves.wordsapart` or `build.valves.overprint`. **Six failed no case**, among them "COLD OIL" said for no oil pressure and the two cams changed about. `iec-overprints-cases` `f6d08536` (tests only, **GO**) holds all six: made again, each fails `valves.wordsapart.which`.
LOW, seen: on `x036-random103` INTAKE, a line lower, touches the ring of its own peak.

**`iec-window-cases` `00f53638`, tests only: GO.** Section 11's three breaks made again: `valves.free.page` 74, `valves.free.float` 175, `build.lobe.law`.

## 13. ENGINE's pilot: the last three of its order

**`ie3-pilot-overprint` `f0840383`, `ie3-pilot-numbers` `8d4d2f97`, `ie3-pilot-revision` `d2de1d82`: GO, each, in IE-3's order.** Taken with the whole order, seventeen patches by plain `git am`, on the branch with IE-2's on it (the revision as `a7a1e00e`; refiled since, its message alone). MEASURED: no warning, lint ok (679 sources), nightly 7 of 7
(`ui.build.enginenightly` among them), **the whole tier 903 of 904.** The one red is `shell.app.window` (`WindowStateTest.cpp:459`): it compares the whole frame before and after ten keys, and meanwhile the bake began on the real clock ("Bakes once your edits rest" became "Baking the spark map 0 of 48", no other line differs). Not of these patches by all I see; not run again.
The application's tree was not built with them.

- **Seen:** `x007-heavy-piston` with GAS and its figure on one line, `w16` with every number inside the panel. The sweep of section 10 on the pilot: no row of ENGINE's.
- **Staleness, the revision patch (MEASURED).** One random script on the order without it and with it, both stages, a real `Build`, forty seeds: outside writes, undo, loads, drags, keys, resizes, pages, away and back. Each outside write given a frame of its own: 4,800 steps, 3,996 outside writes, 727 drags, **every picture the same**.
  Drawn only when `needsDraw()` says: 4,800 more, **no screen left out of date**. An outside write and a press within one frame: in 4 of 4,800 steps the drag ends elsewhere (once a compression of 9.9, not 9.4), because it goes by the drawing the person still saw. No fault (JUDGEMENT).
- **My breaks:** eleven on the first two, eight on the last. Six fail no case of theirs: the gas's figure or its unit left out, the compression's number not kept inside; a drag taken back, a gesture's end, a refusal not passed on by `FrameDoc` (LOW). `ie3-text-cases` `ffea4920` (tests only, **GO**) holds the first three, and two of section 12's; made again, each fails
  `build.engine.text`. `ie3-framedoc-cases` `60560038` (tests only, **GO**) holds the last three: made again, each fails `engine.edit.framedoc`.

## 14. The band's soft end, and the bench's pair of words

**`iec-valves-softest` `093e2db3` and `iec-valves-cases` `bb6987b2`: GO, each; `iec-valves-softest-2` `ef820e56`, tests only, GO.** The first two with IE-C's whole wave on `ba279ff6`'s simulator: no warning, lint ok (675 sources), **the whole tier 956 of 956, nightly 5 of 5.** The third came after and is in no whole tier of mine: 67 of 67 VALVES cases. MEASURED.

- **Is the soft end no worse than the rest?** It is the best of it (MEASURED, a probe of mine): 12,000 random cams inside the band, the simulator's own code against the law in double: the float speed's worst error is 0.48 % to k 0.1, 0.56 % to 0.25, 0.66 % to 0.5, 0.85 % to 1, 1.5 % to 2, 2.5 % to 5. All 12,000 are made as asked, and the page and the simulator never differ on that. So 1 % is the right bound at the soft end.
- **My eight breaks** all fail a case: the margin back, a little margin, a band softer or harder by a thousandth, the fatness left out (`valves.band`, `.edit.limits`, `.handles.corners`, `build.lobe.soft`); the words 30 px right, 3 px left (`valves.benchwords`). With the third patch two ten-thousandths either way fail `valves.band`.
- I asked for a tighter bound against S1's table (0.0015) and was wrong: a right band fails it at 12 mm. IE-C's exact check is the better answer.

## 15. Does an edit in VALVES tick?

**No drag does (MEASURED, by the samples; nobody has listened).** The meter: the largest second difference of the output, in units of the largest in the second before the write; 1 is the engine itself.

**By field,** on the baked simulator: each trial an exact copy of a running engine, one write or sixty a second for 1.5 s, 6 % of the field's range each way, against the same engine left alone. Four engines (`first`, `twin-cam-roadster-18`, `big-block-74-pushrod-v8`, `v10-52`), four states. Two states I meant as held speeds ran on the limiter instead and are named so. Largest reading:

| Written | Idle | Held at 3,000 rpm | On the limiter, 45 % throttle | On the limiter, full |
|---|---|---|---|---|
| **Valve and port sizes** | 1.24 | 1.11 | 1.43 | 1.26 |
| **Lifts, durations, centrelines of stage A** | 2.26 | 1.15 | 1.35 | 1.30 |
| All 44 continuous fields of `valve.`, 2,704 trials | 3 trials over 1.5 | 2 trials over 1.5 | none | none |
| **The bore** (N1's fault) | **5,993** | **565** | **31** | **27** |
| **The stroke, the same** | **6,075** | **551** | **31** | **26** |

The five, none of them a size: the big block at idle, both 1 mm durations longer (1.6 to 2.3); `first` held at 3,000 with the stage speed moved, or stage B's intake longer (1.6, 1.8). They come tens of milliseconds or more after a write, on engines near a change of stage or a rough idle: the engine's answer, not a step (JUDGEMENT).

**Switches, a click and not a drag:** the valvetrain model, Lab to the cam dial: 28 at idle within 7 ms of the press on `first`, at the end of the fade, a step of 0.0034 of full scale; then the engine lights again. That one ticks (LOW). The second exhaust event turned on: 49 at idle, a brake's loud blowdowns, after which the sound of all four idling engines falls to a fifth or less: by the sound they stall (rpm not read). Five valves for two on the big block: 8.5, half a second later. A valve made free: up to 3.8. Stages, lift control, the train, the resting cylinders: nothing.

**By the hand, in the application:** IE-C's three scripts (`probes/iec-drags`), idling, `tee-headless`, with the band's soft end in (three checks of `seat-stop.txt` name the old stop, as expected). A bore dragged by 6 mm the same way for comparison.

| | While the hand is down | The second after | The same engine, no hand |
|---|---|---|---|
| `cam.txt` | 1.14 | 1.43 | 1.00 |
| `head.txt`, a valve made smaller | 0.99 | 0.96 | 1.00 |
| `seat-stop.txt` | 1.34 | 1.12 | 1.11 |
| the bore | **953** at 5.038 s | 4.29 | 1.00 |

**The bore and the stroke with N1's `n1-pipes-glide` `3dc0b05b`** (the same trials, 15 mm either way, idle and held at 3,000; a measure, not a verdict: no tier and no breaks of mine). The largest reading of each engine, today and with it:

| | Idle, today | Idle, glide | 3,000 rpm, today | 3,000 rpm, glide |
|---|---|---|---|---|
| `first` | 6,075 | **56.5** (one write of a larger bore), 14 by hand | 565 | 11.4 |
| `twin-cam-roadster-18` | 555 | 8.2 | 114 | 3.2 |
| `big-block-74-pushrod-v8` | 379 | 4.5 | 60 | 4.2 |
| `v10-52` | 106 | 4.4 | 38 | 3.4 |

**A smaller bore or stroke clicks too today,** on the engines larger than the reference: 374 on the big block, 75 to 84 on the V10; N1's page says a smaller one never moves the pipes, which holds for `first` and the roadster only. The glide cures those as well.

The probe: `probes/verg-ticks.cpp.txt`. Not tried: a loaded engine in a car, two fields at once, sizes left at 0 (the build's own rule) changed by a new bore.

## 16. The two stages listened to, nightly

**`iec-listen-case` `efa7cc0d` (tests only): GO (MEASURED).** No warning, lint ok (698 sources), **the whole tier 986 of 986, nightly 7 of 7** with `ui.build.valvesnightly` (35 s) among them. The first form, `aac39392`, let through what it is there to hear; the second holds it:

| My break | `aac39392` | `efa7cc0d` | `ie3-listen-case` `59c1f900`, over N1's glide |
|---|---|---|---|
| Nothing the hand writes is sent to the engine | passed | 13 failures | **passes** |
| A 2 ms thump at each write: 0.01, 0.02 | passed | 13 failures each | 0.03 **passes** |
| The right ear alone | not tried | 0.01: 21 failures | 0.3 **passes** |
| One sample at each write | 0.0009 passed | 0.0006 fails; 0.0003 passes | 0.0015 passes; 0.0035 fails on the roadster alone |

**`ie3-listen-case` `59c1f900`: no GO;** its author had the three and refiled it. The thump is heard by the same meter over 1 ms, `|x[n] - 2 x[n-48] + x[n-96]|`: IE-C's three clean drags read at most 1.20 of the engine left alone, a bump of 0.01 reads 2.4 on `first` and 3.4 on the roadster.

**Refiled as `332da555` (MEASURED, over the glide).** It passes as it stands. Eleven failures when nothing is sent, 21 with a sample of 0.01 on the right ear alone, 11 with the 2 ms thump of 0.01, 11 with one sample of 0.003, 19 with the glide taken out. One sample of 0.0015 passes, as its comment says. What the glide leaves reads 3.0 times the engine's own on the roadster and 19.6 on `first`. **GO:** on `f7ad62d5` with `ie3-held-edge` and `ie3-window-edit`, the whole tier 988 of 988, nightly 4 of 4 of those that touch it, no warning, lint ok.

**Its bound, with `n1-pipes-smooth` `e1048d30` (MEASURED).** It passes with VALVES' bound, the larger of 3 times the idle's corner and 0.02 of its peak, and heard to 10.3 s: the largest tick of ten drives 1.36 times the idle's own on `first` and 1.15 on the roadster, the largest thump 1.21. With or after that patch, never before it. One write of the bore, the loudest 10 ms over the untouched idle's, 8 to 16 kHz: `first` +28.3 dB before, +4.0 with it; the roadster +2.5 with it.

**What N1's glide `6bdb86c9` leaves on `first.json` (MEASURED; not a verdict).** One write of the bore at idle, in `tee-headless`: half a second later a faint tick, near -70 to -63 dBFS under an idle of -37 dBFS, where that idle has next to nothing. The loudest 10 ms against the loudest the untouched idle has:

| | 4 to 8 kHz | 8 to 16 kHz |
|---|---|---|
| `first`, 82.5 to 92 mm | +18.0 dB | +23.6 dB |
| `first`, 82.5 to 97.5 mm | +24.6 dB | +29.9 dB |
| `twin-cam-roadster-18`, 83 to 98 mm | +10.3 dB | +10.8 dB |

None of the other sizes makes it: each line of `sizesInPlace` taken out alone leaves the figure as it is. It is the glide's own staircase, a step every 16 samples (JUDGEMENT); easing it in over 240 steps only spreads it. A person in a quiet room likely hears it (JUDGEMENT; nobody has listened).

## 17. A stated bore is itself on every machine; the window's own pointer

**`ie3-held-edge` `5e787373`: GO (MEASURED).** The whole tier 986 of 986, nightly 6 of 6 of those that touch it, no warning, lint ok. With the cube root moved by one step of a float, as another machine's library may give it, `ui.engine.edit.hold` goes red without the patch, one way of the two; with it all 215 cases pass both ways. Seven breaks of the code each fail a case. The mend alone moves one golden, `ui.engine.edit.held.stroke`, in its text only: 96.0 to 97.0 mm, 2.23 to 2.25 L, B/S 0.90 to 0.89, both pictures looked at. Not shown: macOS and Windows themselves, which are CI's to say.

**`ie3-window-edit`.** The first form, `c74f80ed`, fails with the wrong button and with no pointer motion, and passed with the button never let go. The refiled one, `f42f89e0`, moves the pointer on after the release, says how far each move went, applies the display's scale and refuses a press outside the window (READ). The eighteen window tests pass on both forms (MEASURED). **GO** on the refiled one; seven breaks of it, six fail: the button never let go (the bore comes to 0.139), the wrong button, no motion, moves that do not say how far, a press without a frame of its own, a press outside not refused. LOW: with the display's scale taken out everything passes, as no window test sends a pointer on a scaled display; it touches scripts alone. The fourth and fifth are held by `shell.window.ref` alone, which is nightly. `ie3-window-count.diff` `422daf68` names those eighteen (READ).

## 18. A listening case stands on more than one moment

What a write leaves in the sound depends on where in the idle's beat it falls. **Every listening case is now read at twelve moments before its GO** (the lead's rule of 23 Dec): straight before the case's loop, the starter is played 0, 400, 800, 1200, 1600, 2000, 2400, 2800, 3200, 4000, 4800 and 5600 samples longer, so that the hand comes as much later; the engine left alone gets the same. Beside it: nothing sent, one bump at one write, one ear, and a step on the first write's own sample.

MEASURED, nothing planted:

| Case | Red at | Largest over the twelve, of the bound |
|---|---|---|
| `ie3-listen-case` as landed, over N1's glide | **9 of 12** | tick 0.0056 of 0.0039 (`first`'s bore) |
| `ie3-listen-moments` `488c0fff` | 0 of 12, each over the case's own three: 36 moments | tick 0.202 of 0.3 of the idle's loudest, thump 1.26 of 1.7 |
| `ie3-listen-first-write` `7b6822d3` | 1 of 12 | thump 0.40 of 0.3 |
| `iec-listen-first-write` `cc1bbe5f` | 10 of 12 | in 20 ms tick 0.79 of 0.3, thump 0.53 of 0.1; in 50 ms 1.11 of 1.0, 0.77 of 0.4 |
| VALVES' case as landed | 0 of 12 | |
| `ie3-listen-bound` over `n1-pipes-smooth` `e1048d30` | 0 of 12 | tick 1.43 times the idle's own on `first`, 1.19 on the roadster (the glide: 15 to 38 on `first`) |

**One bump at one write hides under the idle (IE-X's find).** A smooth 2 ms bump at the first write alone, three places in the frame: of 0.005 neither ENGINE's case nor VALVES' fails (0 of 30, 0 of 36); of 0.01, 20 of 30 and 18 of 36; of 0.02, all. The 20 ms after the write less the engine left alone shows it: 0.64 of the idle's thump or more.

**`ie3-listen-moments`: GO.** Eleven breaks, nine turn it red: nothing sent, a sample or a bump at each write, one bump of 0.02, one of 0.01 in the right ear, one sample of 0.01, the right ear silent, a step at the first write's sample, a bump half a second after the last. A sample of 0.0035 at each write and one bump of 0.005 pass. With the glide taken out all 18 hands on the bore and the stroke fail. The nightly entry 126 s.

**`iec-listen-first-write` `9ecab982`: GO (MEASURED, on `6f057b20`).** Green at all twelve moments: at most 0.02 and 0.001 of the idle's own in the first 10 ms (bounds 0.3 and 0.1), 1.11 and 0.77 in 50 ms (1.5 and 1.0). Thirteen breaks, all red, down to one bump of 0.002 in one ear.

**`ie3-listen-first-write` `638c2160`: GO (MEASURED, on `cf46aea1`).** Green at the twelve moments, each over the case's own three. Thirteen breaks, all red, down to one bump of 0.002 in one ear and a step of 0.003 on the first write's own sample. **`ie3-listen-bound` `4a0e7b5a`** over it and `e1048d30`'s simulator: the same, and a sample of 0.0035 at each write fails all 22 hands.

**With the converged valve solve off (`g-valvesolve-default-0` `ff04e7a1`, on `c2cbdb69`; MEASURED at the twelve moments).** Both landed cases green. ENGINE's: tick 0.210 of 0.3 of the idle's loudest, thump 1.37 of 1.7, the loudest sample 1.42 of 2. VALVES': tick 0.40 of its bound, thump 1.38 of 1.7, the loudest sample 1.27 of 2. Both first-write patches green there too.

**Twelve starts can step over a narrow band (VER-F's find), so a whole cycle in steps of 80 samples (MEASURED, on the third window's simulator `5a71fa80`):** 75 starts from 0 to 5920, both landed cases green at every one. ENGINE's: tick 0.212 of 0.3, thump 1.35 of 1.7. VALVES': tick 0.44 of its bound, thump 1.39 of 1.7. No band the twelve had missed. A listening case is read so before a GO from now on; the twelve are for a first look.

## 19. A golden's words

**`ie3-golden-words` `c5ecced3`: GO (MEASURED).** The whole tier 993 of 993, no warning, no golden moved. A letter added, a weight and a spacing changed move 3, 5 and 3 goldens' text, and exactly those goldens' printed lines. Its first form, `12eb6c43`, printed the same words before and after the last two.

## 20. The sizes in place: a size brought back, and N1's ramp

**A FAULT ON THE BRANCH, MEDIUM: a size brought back leaves the engine at the sizes it passed through.** The bore or the stroke moved for more than half a second with the engine running, then given its old value to the bit without a rest, as Escape does (READ; not driven in the application). MEASURED on `d128e24a`, bore +12 % over a second and back:

| Engine | Before | 13 s after it came back | With the mend |
|---|---|---|---|
| `first`, the pipes' bore | 52.0 mm | 54.7 mm | 52.0 |
| `twin-cam-roadster-18`, the pipes' bore | 52.0 mm | 52.9 mm | 52.0 |

How far off, by the drag (MEASURED on `cf46aea1`: the bore moved for 2 s without a rest and given back; 6 s later full throttle from idle, against the engine left alone):

| Engine, drag | The pipes' bore | Boost, most | Torque, most | Idle to 4000 rpm |
|---|---|---|---|---|
| `three-cylinder-10-turbo`, +12 % | +8 % | -3 % | -3 % | +9 % |
| the same, +25 % | +17 % | -15 % | -6 % | +22 % |
| the same, +40 % | +27 % | -46 % | -12 % | +33 % |
| `first`, +40 % | +26 % | -16 % | +8 % | +32 % |
| `first`, -25 % | 0 | +6 % | -13 % | -16 % |

From +40 to -25 % no engine stalls and the idle comes back to its own. It needs the hand still moving, or moving back, when the size returns: after a second's rest the engine comes back right. The lead's ruling: first in the fourth window, by itself.

**`n1-shape-returned` `ed969728`: GO (MEASURED, after `g-valvesolve-default-0`).** No warning, lint ok, its two cases and the geometry group 16 of 16. The table above is cured on four builds; the stroke comes back too on `first` and the roadster. Both landed listening cases green at twelve moments, the figures as without it. The line taken out, both new cases fail; `shapeSig` in its place, they pass and three older landing cases fail. Not run by me: the whole tier (N1: 988 of 990), a pointer in the real window.

**What the return sounds like (MEASURED: `probes/verg-return.cpp.txt`, bore +12 % over a second and given back at once, twelve moments).** The largest corner after it, over the idle's loudest sample: `first` 0.07, the roadster 0.075, the hot-vee 0.02. **`three-cylinder-10-turbo` clicks loudly, 0.56 to 6.7, its loudest sample up to 3.6 times the idle's.** It is a pipe's wall filter coming on in one sample (`duct.fm`, `wallOn`; IE-X's find): always on, at most 0.15. The branch makes it without this patch: held a second and a half and then given back, 4.4 to 11.4 at four moments of four; a plain 3 s drag, 7.6 at one of four. G has the mend.

**How many builds (MEASURED, a floor):** of 308 files 84 have a bore to move; one engine of them clicks loudly, that one. `small-block-57-carb` reads 0.39, five more 0.10 to 0.18. One size of change, one timing, two moments; IE-X finds the click hangs on how warm the engine is.

**IE-X's caution on that drive (IE-X's measurement):** it gives the bore back 1.000 s after the first write, just on the engine's half-second clock; one frame later the click is gone at all twelve moments, 0.23 at most. So on a quick return it is luck, not a rule. The plain 3 s drag is the common case: twelve of twelve on that engine, up to 10.6. With the wall filter always on, both `three-cylinder-10-turbo` rows go quiet and the other builds' figures stay: theirs is not the switch.

Cause: `sizesInPlace(0)`, made at the 0.5 s cap for a shape on its way, does not note that the sizes that stand are not `shapeUsed`'s; back at the first signature nothing is owed. In since `266e96c8`. The mend tried: `else shapeUsed = -1.0e30f;` after `if (landed != 0) { ... }`. No tier run on it. It is N1's to file, with a case.

**`n1-pipes-smooth` `e1048d30`: its tick is cured (section 18); one thing is not right yet (MEASURED).** Its author has both and is rebuilding it.

- **The boost: my first finding is withdrawn.** I had read an overshoot (726, 1055, 797) on a closed throttle, in pascals over the outside air: some 0.3 kPa, nothing to a person. Under load (the dyno at 3000 rpm, full throttle, the bore +12 % in a second, means of 0.1 s) N1's ramp is the better one: the hot-vee 122.7 kPa at the most where the glide kicks to 136.1 and dips to 115, left alone 120.5; `three-cylinder-10-turbo` 102.5 against 105.4 and a dip to 91, left alone 101.2.
- **The pipes scarcely follow a hand.** Each new size starts the 4 s again from rest. On `first`, a drag of 5 s: 17 % of the way at its end, there some 4 s after it.

**`n1-pipes-smooth-v2` `cdffd11c` (a ramp of 4 s that keeps its rate when the size moves again): GO WITH a case for the lag.** MEASURED on `287d4f90` after `g-valvesolve-default-0` and `n1-shape-returned`, with the listening patches over it:

- The whole tier 997 of 999; the two reds, `host.sim.bakes` and `host.sim.cases`, ask for a bake of this simulator. No warning, lint ok. The nightly set not run.
- `ie3-listen-bound` over it, 75 starts of a whole cycle: none red; the largest tick 1.41 times the idle's own on `first`, 1.34 on the roadster (3 allowed). VALVES' at 13 starts: none red.
- A drag, a quick return and a held one, twelve moments: quiet on three builds (`first` at most 0.005 of the idle's loudest, 0.07 before). `three-cylinder-10-turbo` clicks still when held and given back, up to 8.6: the wall filter's switch, G's.
- The boost under load 118.5 to 122.7 kPa on the hot-vee; every size its own again to the bit, four seconds after.
- The lag: 44 % of the way at the end of a 5 s drag, 63 % a second later (the first form 17 %). At 2 s N1 reads 77 % by N1's reading, which gives 55 here, and a tick of 1.80: under the 3 that is held. JUDGEMENT: 2 s would serve a person better.
- Six breaks. A ramp of 0.5 s fails the high band's case. Five pass all 20 cases: the ramp begun again from rest (the lag), the rate's clip out, the machine without its ramp, and two that change nothing (JUDGEMENT). LOW.

**`n1-pipes-smooth-v2-2s` `257acbd7`, over v2 (a ramp of 2 s, the machine on the engine's gliding volume): GO.** MEASURED on `ffe2ea89` after `g-valvesolve-default-0` and `n1-shape-returned`, `g-wall-switch` under it:

- The lower bound at 75 starts of a whole cycle: none red, the largest tick 1.63 on `first`, 1.35 on the roadster (3 allowed). VALVES' at 13: none red.
- Drags, quick and held returns at 75 starts: `first` and the hot-vee at most 0.006 of the idle's loudest; the roadster its own idle's 0.06.
- The boost under load 119.6 to 120.8 kPa on the hot-vee, as left alone. The lag 70 % at the end of a 5 s drag, home 2 s after. Its 22 cases green; the breaks above that mattered have cases.
- The whole tier 999 of 1001, no warning; the two reds, `host.sim.bakes` and `host.sim.cases`, are every tree's with the solve off before its bake. Two of the checks in the second, EngineTest.cpp:636 and :637 (the top point's hunting), do not speak of tables: to be looked at again after the bake.

## 21. One listener

**`iec-listen-header` `0882d8af`, `iec-listen-header-2` `2b1ab074`, `ie3-listen-bound` `785fa044`: GO (MEASURED).** ENGINE's and VALVES' cases on one header, with a whole cycle to be had by `TEE_LISTEN_EVERY`. Over a cycle by 240: none red; ENGINE's thump 0.74 of its bound, VALVES' 0.81. Six breaks on each, red at every hand: nothing sent, one bump of 0.002 in one ear, a step of 0.003 at the first write, an ear silent, a sample or a bump at each write. `there`, which no case uses yet, lifts the bound where the new size's own idle is rougher.

**`iec-listen-room` `b15eb000`: GO.** The check of every simulator window: `TEE_LISTEN_EVERY=80 TEE_LISTEN_ROOM=0.9`, red at 0.9 of any bound. MEASURED on the fourth window's stack, a cycle by 480: green, the nearest 0.81 and 0.74; at 0.6 red; 0, 1.5, -1 and a word refused.

**`iec-listen-there` `03ac7055`: GO.** A tick planted in the new size's idle turns it red, and a 2 ms bump there, 9.7 times the old idle's thump; the first form, `9407e696`, let the bump by. Its limit on the thump is 2.5 times: IE-C reads 1.99 on the hot-vee with nothing wrong.

**`iec-listen-filed` `4673f4c5`: GO.** A case may name a row filed over the room. MEASURED: the three cases that listen (ENGINE's, VALVES', the held page's) print the same to the letter with it and without, at night and at a room of 0.9. On VALVES' lobe's top, which reads 0.79 of its thump's bound, with rows of my own: filed at 0.77 green, at 0.74 red, unnamed red; another row over the room red beside it; a wrong hand, engine or meter, or a share of 1, red at night too; a first write's window can be named. LOW, two: a filing that has gone stale keeps its leave (a tick filed at 0.96 and read at 0.33 is only said to be "within the room", and may climb back to its bound without a red); a row named twice takes the last figure. Both are mended in the refiled `241976ab`: **GO.** MEASURED: a row named twice is red at night too; a named row is printed at night; and over the real whole cycle (75 starts, both engines, 43 minutes), the row reading 0.82: named at 0.95 with a room of 0.9 it is red, "take the name out"; named at 0.80 with a room of 0.75 it is green. (The two cycles ran on the patch's form before the last, whose test with a room is the same.)

## 22. The wall filter's switch

**`g-wall-switch` `41fe1bba`: the loud click is cured (MEASURED).** `three-cylinder-10-turbo`, bore +12 %, 75 starts, at two warmths: after a return at most 0.27 of the idle's loudest, where it was 11.4.

**A fainter one stays: the filter going OFF, when the bore is made wider.** Up to 0.46, some forty times the engine's own tick once N1's ramp has quieted the rest. With the filter kept from going off again the same drags fall from 0.352 to 0.055 and from 0.266 to 0.038. IE-X finds the same, 0.40 against 0.03. It wants the short fade G had written. (I first called it the glide's: wrong.)

**Five breaks over its 73 cases:** the pipe's own seed out, and the shelves emptied, fail its case. Three pass: the lanes never seeded, the backward wave not seeded, seeded at every step. A bound of 0.2 for the tick, where it is 1.0, would see more (JUDGEMENT).

**`g-wall-switch` `e8a9d9a4`, refiled with a fade of 2 ms at going off: GO.** MEASURED on G's stack (`bb196ea1`, N1's two, `g-solve-open` `1fd397ae`; sim `9f3b4980` here, G's `3f594a4d` was with the `g-solve-open` before it):

- The three-cylinder, bore +12 %, the three drives at 75 starts of a whole cycle and two warmths, 450 in all: the tick at most 0.014 of the idle's loudest, 1.3 times the idle's own; the loudest sample 1.13 times. With no fade, ten starts: up to 0.31.
- `first`, the roadster and the hot-vee, 12 % either way, and the three-cylinder at -12, -5, 3 and 6 %, 136 starts: at most 1.8 times the idle's own tick.
- ENGINE's and VALVES' listening cases on the branch's tip with the same stack, 15 moments of a cycle, room 0.9: green, the nearest 0.77 and 0.81.
- Ten breaks over its two default cases. Four fail: the shelves emptied, no seed, seeded at every sizing, the fade the wrong way round. Six pass: the backward wave not seeded, or not faded; a fade of 0.1 ms; the shelves standing still in the fade; seeded again inside the fade; the fade not ended by a wall coming on. The first four read 0.011 to 0.035 against a bound of 0.2: a bound of 0.05 is still three times what the mend reads (JUDGEMENT). LOW.
- **LOW, a hole no case meets:** a wall that comes on again INSIDE the 2 ms goes from the half-faded wave to its shelves whole in one sample. Made to happen on purpose it is a click of 0.23. By itself it did not happen once: 94 bore drives of 47 builds, 8 % either way, two starts each, and ten starts of the three-cylinder's drag, with a shout put on that line. The mend, if wanted: slide back up from where the fade stood.

**`g-wall-rise` `98c1a5d7`, over it: GO.** The hole is closed. MEASURED on `4c9666e5` (sim `cc252526`, tests `01eb386a`, as G says):

- In the running three-cylinder, every fade cut short by hand and the wall put on again at 1/4, 1/2 and 3/4 of it, seven starts each: at most 0.012 of the idle's loudest; without the rise 0.238. Off again inside the rise, at three places: at most 0.013; fading from whole there instead 0.278.
- G's whole cycle with the bound of 0.021: 150 of 150 under, mean 0.0114, sd 0.0010, the highest 0.0137. The exhaust's default entries and those for the telemetry and the parameters 9 of 9; no warning; lint ok.
- Five breaks over the default cases. No rise, and a rise from the bare wave, fail the forced case. Three pass, LOW: off again inside the rise fading from whole (a click of 0.278 by the drive above: the forced case could switch off once more); the backward wave not risen; a rise at every coming on.

**Refiled as `251f60f3`, a fourth commit of tests alone (sim unchanged): GO.** The forced case switches off again inside the rise. MEASURED: 0.45, 0.73, 0.83 of the plain fade's, under 1.5; my break 4.56, 3.23, 1.62: fails. Two more of mine at that line fail too (the fade begun at the rise's mirror; no fade at all). The bound of 0.021 holds on Linux alone; macOS and Windows keep 0.2, not drawn, by the lead's ruling.

## 23. The frame stutter: FP's five

All five on `72d04bea`: shell cases 32 of 32, window tests 17 of 17, host cases 63 of 63, lint ok (707). A turn of the window's loop (MEASURED, no real display): median 9.5 to 15 ms before, 0.24 to 0.89 after; every 3 s one of 84 to 225 ms before, none over 18 after.

**`fp-garage-looks` `7d907703` with `fp-garage-held` `00b3ff5b`: GO, together.** Alone, the first loses a file that could not be opened at the moment it was read: it stays missing. The second mends it, and a case of mine with an unreadable file passes. One look 0.7 ms. LOW: a file changed with its size and its time both the same is not seen; three breaks pass (the size not looked at, the fields not looked at, the notes not watched).

**`fp-hash-kept` `9ab28fb4`: GO.** 6,126 random checks of the kept hash against one worked out anew: 0 wrong. Each of five places where it is forgotten, taken out, fails a case. LOW: a Build moved from keeps its hash.

**`fp-scope-pace` `15732411`: GO.** MEASURED, real simulator, the scope asked 60 times a second, two runs of 12 s, `first` and the V12:

| | Before | After |
|---|---|---|
| Frames that found no new copy, blocks of 256 | 105 of 479 | 0 |
| The same, blocks of 480 | 79 of 479 | 0 |
| The host's own work a block, mean, 256 | 4 to 10 us | 8 to 18 us |
| The same, 480 | 6 to 12 us | 12 to 29 us |

At most 0.35 % of a block's time. No allocation on the audio side; it does not wait (READ). LOW: three breaks pass its cases (what is owed since long ago paid in a row, the pace taken from the block again, a copy at every block).

**`fp-frame-times` `552d0efe`: GO WITH one mend, which is `fp-frame-clock` `324e3ae3`: GO.**

- Its figures are right: 17 pages worked out again from their rows by my own code, 0 differ. Each turn's end against a clock of mine: 0.0005 ms median, 0.4 at the most.
- Its cost when on: no allocation in its part of a turn, 0.0005 ms a turn. Off: one test of a null pointer at each place (READ).
- **The find, LOW to MEDIUM:** submission, renderer and present are split by bgfx's stamps, which on macOS and Linux are the wall clock (`bx/src/timer.cpp`, `gettimeofday`), set against the steady clock once at the start. If the machine's clock is put right while it records, the split is wrong and nothing says so. With a second's step: "present -971 ms", and `shell.window.gpu` passes. The mend: the difference taken anew each turn, and stamps outside their frame refused. The rest of the page does not hang on it.
- LOW: two more breaks passed (the empty turns never set back, the percentiles one place off); they have cases now.
- **The mend, MEASURED:** the wall clock stepped under the running application by 1 s, -1 s and 3 ms. Before: "present -956 ms". After: present as in a run left alone, 1 or 2 frames said to have no split. 4 pages worked out again, 0 differ.

**Two window tests were red once in one run with all of FP's in. Neither is FP's fault.**

- `shell.window.resize.edge`, "NOT RUN, probe asked 1164x700, got 1100x700": its `settle()` ends on three still turns, before the window manager has answered. Red 2 of 44 without FP's patches, 8 of 44 with them (their turns are shorter), 0 of 24 with a settle of at least 150 ms. `m3-resize-settle` mends it.
- `shell.window.first`, "try-first: no card", 1 of 39: **MEDIUM, older than the batch.** `SimHost::telemetry` reads into the caller's own frame; when a write meets the copy it returns false with the caller's bytes written over, and `SimAdapter::refresh` shows them: state 2 becomes 289, the speed 0, and the frame closes the TRY FIRST card for good. A read made to fail gives the red's own line. On two threads 453,366 of 595,238 failed reads changed the caller's frame; read into bytes of its own and swapped in when whole, 0 of 2,727,912. The probe: `probes/verg-torn.cpp.txt`. That the one natural red was this is my judgement: it was not caught in the act. For a person: every gauge wrong for one frame every minute or two (JUDGEMENT of the rate).
- The count, on `e19e17c3` with `m3-resize-settle`: each of the two tests 0 red of 20 quiet and 0 of 20 under load (six busy loops on 4 cores).

**`fp-telemetry-whole-v2` `113a8a85`: GO.** It reads into spare bytes of the caller's own frame and swaps them in when whole, the scope's too. MEASURED on `bea411b9`: its two cases 10 times of 10, `[simhost]` 24 of 24, the shell's 87, window tests 18 of 18, lint ok. In the application, every 7th and 13th read made to fail: "the card is wanted" (before: "no card"). Of my seven breaks five fail a case. LOW: `SimAdapter::refresh` letting go of the last whole frame passes the shell's cases; so does one spare shared by all readers, which today's one reader does not meet.

**`fp-frame-lookback` `6531265f`: GO.** The same 6,000 made-up drawn turns given to the recorder before and after, with 0 to 400 undrawn ones between: every frame has its split but the newest, whose stamps have not come (before: up to 211 without). On the page only the lines of submission, renderer and present change, and the count of frames with no split; all others are the same to the letter. (By reading, a late frame may be laid to another of those three parts: the split is what decides it.) Three undrawn turns were enough to lose a split, not four. LOW: if undrawn turns follow the last drawn one, that frame is still counted and still laid to the clock ("1 frames have no split"). LOW: the bound of four given frames made two, or taken away, passes the cases, as does counting drawn frames for given ones.

**`fp-frame-last` `630bea50`: GO.** The last frame drawn is no longer said to have lost its split when undrawn turns follow it; on the same made-up turns nothing else on the page changes. The bound of four has a case now. Of my three breaks one fails (nothing excused); two pass, LOW: the frame before the last excused too, and a frame drawn but not given taken for the last.

## 24. The twin scroll fed by one collector

**`n2-scroll-feed` `ec32a645`, on `69d3ff74`: the simulator's part GO; GO WITH three things on its cases and words, none in `sim/`.** MEASURED here, beside the same tree without it.

**The file as it settled, `24c3b72a`** (a commit; its patch-id is that of the bare `6d555dff`, `2ec4a751`): its three `sim/` files are the ones measured below, byte for byte; the third case is out, and the warning's words are in a patch of their own and no longer say "divide the manifold" (it says "TWIN SCROLL ON ONE COLLECTOR: runs as a single scroll"). So the first and the third of the four points under "Before it lands" are **answered**. **Open: a case with one turbo; and the claim "green by itself on today's content" does not hold:** `calibration.boost.rest` passes, but `calibration.boost.warn`, `host.sim.cases` and `host.sim.bakes` are red with it, and green without.

*N2's claims:*

- **(1) As one scroll in content: holds.** The turbo four at 2000, 3000, 4500 and 6500 rpm: 237.0 for 236.9 N m, 390.1 for 391.2, 367.1 for 366.6, 287.6 for 287.8. One run of the straight six differs by 1.9 %; that is its own spread. Seven nudged copies each way (means, N m): six 562.6 and 565.2 (sd 7.1 and 5.0), hot vee 755.4 and 755.7, flat plane 761.4 and 761.8, turbo four at 2000 233.4 and 233.7.
- **(2) The hashes: hold.** The four twin-scroll archetypes and `first.json` move, no other line.
- **(3) Divided, to the byte: holds**, on a pull of my own; also with an external gate, sequential, compound, and one turbo on the V6 and on the hot vee.
- **(4) The third case is red on exactly the five.** 101 s.
- **(5) "4 of 15" is no coin.** The case has 15 checks; the break fails the same four each time (both speeds, the warning and the torque): three runs, the same figures to the digit.

*In a running engine* (the turbo four held at 3000): the manifold divided and undivided again, either way first: the rule is taken anew within 5 ms of the rebuild and changes at no other moment; the rebuild's own click is no larger than without the patch. A/R, target and turbo size dragged: no change of the bit, the same as one scroll. A turbo no pipe reaches (four turbos on the hot vee): unchanged, bit 128 as before; the two that are fed on one scroll say 256 beside it.

*Before it lands:*

- **MEDIUM: the third case does not belong in this file.** It is red by design until the content is there: it goes in the content's commit. It also takes 101 s for a bit that is right from the first block, and it does not look at `content/builds/parts`, where eight more files say "Twin scroll" (four engines, four turbos).
- **MEDIUM: no case has one turbo.** Broken for a single turbo alone, the default engine's own layout, both cases pass; once the content says one scroll, nothing is left to see it. The turbo four asked for two scrolls against itself with one would.
- **MEDIUM: the ruled words cannot be followed with two turbos on one bank, or four.** `housingOf` gives such a turbo one scroll whatever the manifold: the straight six (1-3 and 4-6 on a turbo each) and any quad would be told to "divide the manifold to use both" and could not. Words for those: "choose a single scroll".
- **The landing's own reds**, beside `host.sim.bakes`: `calibration.boost.warn` (GateTest.cpp:239, the turbo four's mismatch 256 for 0) and `host.sim.cases` (EngineTest.cpp:891, `first.json` at 1503 rpm 24 N m off its 224.7; and :636 and :637). N2's page names none of these. The first goes with the content; the second wants its figures again.

*Breaks:* the rule undone, always one scroll, the decision not cleared by a configure: fail. The volume left at half, compound and sequential brought under the rule, a quad or a single turbo left out: pass, LOW but the last.

## 25. The turbine as a stage

**`n2-stage-law` `9b7e0461`, and `3e77f732` which adds a case and leaves `sim/` as it was: NO, for one fault; the law itself is right.** MEASURED on `d843aef9`, three simulators in one program: as it is, as filed, and with each scroll on its own ratio (mine, scratch).

**HIGH: one expansion ratio for two scrolls.** The nozzle's share is taken at the ratio of the scroll worked last; on the five starved builds, the default engine's among them, that is often the one no gas reaches. N3 found the same on the turbine alone, before me (`n3-boost-edges.md`, section 10). What it does to the engines:

- *Heard.* `first.json` at full load, 0.35 of the redline: 2.6 dB quieter, 5 dB under 100 Hz, 3 dB more at 300 to 1000 Hz. The straight six -1.8, the hot vee -1.5 (and +1.5 at 0.7 of the redline), the flat-plane -0.9 at 0.7. Each scroll on its own ratio: -0.2 to -0.6.
- *Torque, N m, as it is / as filed / own ratio:* flat-plane at 7000 658 / 641 / 654; hot vee at 6000 663 / 650 / 661; turbo four at 5000 334 / 327 / 333. So most of what the page lays to "half a turbine" is this.
- *A divided manifold keeps it*, with the feed's patch or without: the turbo four divided, 3000 rpm, 20 s after the start: 44.9 / 66.6 / 101.8 kPa.
- *The new case cannot see it:* its rig gives both scrolls the same gas. N3's swap of the two pressures would.
- Builds with one scroll read the same with and without my mend.

**The law (MEASURED here from the two nozzle equations):** k = 1.5 is the pair's lowest point at a ratio of 1.5 (0.880); the quartic is 0.24 % off at the worst; the choke flow is unchanged. `[.simhash]`: 143 of 167 identical, the 24 as named.

**As the exhaust's reviewer, the 24 at idle and at full load at 0.35 and 0.7 of the redline, three copies each.** The builds with one scroll move the way a turbine that passes less at low ratios should: 0 to 20 kPa more before it, a little more pumping, more boost low down. Their level moves by under 0.5 dB on most; 0.5 to 1.1 dB quieter at 0.35 on seven, where the boost is higher; x024 -1.4 and the two big diesels of the combos -1.3 at idle.

**LOW to MEDIUM: the vanes.** They are the stator, and the rotor does not shut with them, so k is 1.5 over their opening: at 0.3 the pair is 0.99 of an orifice at a ratio of 1.5, where the patch gives 0.915. On the held 2.0 it shows little: 1500 rpm, before the turbine 215.6 / 223.0 / 217.0 kPa.

**Not reproduced: the 2.0 at 2014.** Held 60 s from a start, seven copies: one of seven cycles as it is, none as filed, none with the vanes' own k. N2's set-up is another; the start chooses.

The probe: `probes/verg-stage.cpp.txt`.

**Refiled as `010529dc`, each scroll on its own ratio: GO.** MEASURED on the same tree:

- *The sound*, as filed / refiled, against today's: `first.json` at 0.35 of the redline -2.59 / -0.11 dB, the straight six -1.77 / -0.06, the hot vee -1.52 / -0.15, the flat-plane at 0.7 -0.86 / -0.20 (at 0.35 -0.51). The brightness is back too (within 0.6 dB, from +3 to +5).
- *The torque*: at 0.7 of the redline flat-plane 648.3, now 648.7; hot vee 673.8, 673.3; straight six 445.7, 444.2; turbo four 324.3, 323.3 N m. So N2's "half a turbine's back pressure" was the fault, and N2's page says so.
- *Hashes*: against `main`'s the same 24; against the first filing the five twin-scroll builds.
- *The whole tier here*: 1051 of 1053: `host.sim.bakes` (the bake) and `host.sim.cases` (EngineTest.cpp:891, to be measured again, and :636, :637). GateTest.cpp:81 is green (1.66 by N2). All boost cases green.
- *Nine breaks.* Fail: one ratio for both scrolls; an orifice again; the solve on scroll 0 alone; the solve an orifice and the split a stage; the share 3 % off. No other boost case sees any of them: the law's own two cases are what holds it. Pass, LOW: each scroll given the OTHER's share (the total is the same, so the swap cannot tell: one scroll's own flow would); the residual in halves; the compound's first turbine left an orifice; the ratios not reset.
- The vanes are said, not mended, in the code and in the model's page.

## 26. The second exhaust event, in amber

**`iec-second-event` `fc9a9847`, on `61216998`: GO WITH two things.** MEASURED, Linux; the picture is the test's, no window opened.

- **The place holds.** Every letter's ink, both stages, metric and inches, five states of the cams, twelve sizes from a window of its own at 640 x 440 to 2560 x 1440, the three lines: 720 frames, no word over a word, none outside the stage, none left as a bare count. VALVES' cases 71 of 71.
- **MEDIUM, its cost: 0.5 ms a frame, always.** `step()` works out the cams (`train()`) and the lines anew at every frame, with the event off too. In the application's own build a tick of today's stage goes from 0.50 to 1.03 ms, the pilot's from 1.03 to 1.54. The same function works out the same `Train` a few lines below for the lift's axis: one for both would do.
- **MEDIUM, the rule: it is silent on an engine that does not start.** Thirty-one archetypes, eleven events each: the first row's three events stopped every piston engine (29 of 29), and the seven silent ones ran, but on `v12-65`. There an event that opens 40 to 50 degrees after the firing top and is short: 6 of 84 events tried from 40 on, at three lifts (40 for 20 at 2 and 10 mm, 40 for 60 at 2 mm, 45 for 20 at 2 mm, 50 for 20 at 10 mm: never started; 45 for 20 at 10 mm: died). From 60 on none. So the edge at 40 wants to be some 55, or V's word on it.
- **Ten breaks.** Fail: said last; over the axis's label; in another colour; opening at nought not the top; a reader told at every frame, with the short words, or never; the count one short. Pass, LOW: the two-stroke not asked (the case over the shipped engines counts two-strokes, and passes without the question: they are quiet for another reason); the reader's ids begun at nought.

## 27. The feed over the law, the junctions, and a bang

**The feed refiled over the stage law, five patches on `d843aef9`: GO.** MEASURED, sim `b62733b7`:

- **A turbo fed by one collector is its single-scroll self to every digit printed**, in all ten such layouts of my twenty but the quad (625.6 and 621.8 N m, one of whose turbos no pipe reaches), held; and in a running engine with the A/R, the target and the size dragged, sound and torque alike. Divided and undivided again, either way first: re-taken within 5 ms. Two scrolls kept where two are fed.
- **Patch 5 is a fault I had missed:** I had dragged the turbo's own sizes, not the bore. With it out, `first.json`'s bore in one write steps 1.53 for a bound of 1.5; with it 1.33.
- The whole tier 1050 of 1053: `host.sim.bakes`, `host.sim.cases` (EngineTest.cpp:891, :636, :637), `calibration.boost.warn` (GateTest.cpp:239): the content's and the bake's, as N2 lists them.
- Seven breaks. Fail: patch 5 out; one turbo left out; each scroll the other's share; always one scroll. Pass, LOW: the count never asked anew when the scrolls asked for change; the volume at half; the second ratio left behind.

**`g-junction-step` `66b878eb`, on `9c15a372`: GO.** MEASURED, sim `ac77ec9b`. Nine sizes typed or dragged on five builds, idling and held at 3000 rpm, five starts each: 90 rows, nothing made worse but by its spread (the hot vee's main pipe 2.49 to 2.97 at the worst of five, the middle 2.23 to 2.27).

- By itself the tail's bore made wider still clicks 18 to 48 times the engine's own on `first.json` and the hot vee: that is the wall filter, not this. Over `g-wall-switch`, `g-filter-order` and `g-wall-rise` (they apply in that order, this last: sim `1d9da5be`): `first.json` 1.29 to 0.76, the hot vee 2.07 to 0.75; made narrower 1.02 to 0.78 and 1.56 to 0.63. So it is heard when the wall's are in.
- Eight breaks. One fails: the pair sending with one side's old impedance. Pass: **the area losses' move out (the case reads the same to four places: nothing holds that part)**, the open end's losses out of its move, the move half as far, a node or a housing sending with the old impedance, a new end keeping the last one's bore, the count of moving losses not set back. LOW: a node with three pipes and a stepped primary, typed, would hold the first three.
- The whole tier not run by me.

**HIGH, on `main`, found on the way: the first number given to a derived exhaust size on a running engine bangs.** `first.json` idling: the main pipe's bore 14 times the idle's loudest sample, the tail's length 5; the roadster 18, the economy four 20. The same whatever is typed: `XBuild::glide` starts from the stored 0, and the pipe still playing runs down to the 10 mm floor before the fade is down. Every listening case states its sizes before the key, so none could see it. G has the mend (`g-leave-layout`). The probe: `probes/verg-typed.cpp.txt`.

## 28. The bang mended, and the second event refiled

**`g-leave-layout` `49127577`, on `dc132538`: GO.** MEASURED, Linux. The loudest sample after the write over the loudest before it or settled, the worst of three moments, before -> after the patch:

| given its first number | `first`, idle | `first`, 3000 rpm held | roadster, idle | roadster, held |
|---|---|---|---|---|
| main pipe's bore | 14.5 -> 0.74 | 6.9 -> 1.69 | 17.7 -> 1.60 | 4.3 -> 1.92 |
| tail's length | 5.6 -> 0.64 | 4.1 -> 1.45 | 10.0 -> 1.16 | 4.4 -> 1.94 |
| muffler's length | 3.7 -> 0.79 | 2.1 -> 1.71 | 7.9 -> 1.64 | 4.2 -> 2.02 |

- What is left is the rebuild's own: a size that builds nothing (the crossover's bore here) gives 0.74, 1.69, 1.60 and 1.92.
- **Elsewhere:** 167 other fields that stand at 0, each given 0.4 of its range on an idling engine (`first`, the economy four): none over 1.4 but the bank angle on the economy four (2.1), a rebuild of the layout.
- **Breaks:** the tail's length on the old glide, a wrong threshold, nothing gliding: red in the default tier. Taken at once and not held: red in the nightly only. **LOW:** the tail's bore, or the primaries' bore, back on the old glide alone fails nothing (1.79 and 1.44, under the bound).
- Not run by me: the fuzz entry its author saw red once under load.
- **v2 `47450ad6`, tests only (its `sim/` is the same tree, `c6a31b65`): GO.** The LOW is closed: a nightly case gives the primaries' bore and the tail's bore their own values over ten moments. MEASURED: green as filed (0.878 and 1.236, under 1.317 and 1.854); each put back on the old glide alone is red, on its own row (1.778 and 2.077).

**`iec-second-event` `62429f7e`: GO.** MEASURED, Linux.

- The cost a tick, the event off -> on, best of seven runs of 2000: today's stage 0.0014 -> 0.0014 ms, the pilot's 0.476 -> 0.479 (0.477 -> 0.490 with the telemetry moving).
- 72 of 72 VALVES cases pass. The edge at 60 degrees is held: at 50 a case fails.
- **LOW:** of seven breaks two fail nothing: the units, or the redline, left out of what the lines are made again on. Only a screen reader's words could go stale.

**Its golden, `valves.lab.txt`, read 30 Dec** (IE-C asked; this section had not named the file). Three lines move: the text's fingerprint, `texts` 720 -> 764, `statics` 4504 -> 4548; geometry, live, rrects, segments and areas stand. READ: the case turns the event on at its defaults, 680 for 60 degrees, and at 1100 x 700 the line is drawn in its shorter form, "CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP": 44 letters, and both counts rise by 44. MEASURED on `54b6f5bc`: the case is green on the new file; with the rule silenced and the patch otherwise in place it is green on the *old* file, fingerprint and all, and red on the new. So the golden moves by that line and by nothing else.

## 29. The loudness stage's high-pass, by its sound

**`heat-loudness-highpass` `dae7bd82`: GO for the sound, with the corner at 40 Hz, on the owner's word.** MEASURED, Linux, one reading each; which corner is right is my judgement, and no ear has heard it.
Ten builds at the default camera, with no filter and with 25, 40 and 60 Hz (staging 1.522, 1.512 and 1.494): idle, the dyno from 700 to 3100 rpm in 24 s at 0.2 of throttle, full pedal, idle. Four of them at cameras 2, 3 and 4 too (0 is the default), with no filter and with 40.

dB(A) against no filter, default camera:

| | 25 Hz | 40 Hz | 60 Hz |
|---|---|---|---|
| `first`, idle / 1100 / 1500 / 1900 rpm | +0.7 / +0.5 / -0.1 / -0.2 | +1.5 / +0.9 / +0.4 / -0.2 | +2.6 / +1.7 / +1.4 / +0.4 |
| six twin turbo, the same | +0.9 / +0.6 / +0.6 / -0.1 | +2.2 / +1.0 / +1.2 / +0.5 | +3.0 / +1.7 / +1.8 / +1.4 |
| four-cam V8, the same | +0.9 / +0.1 / +0.1 / +0.2 | +2.1 / +0.3 / +0.2 / +0.3 | +3.2 / +0.8 / +0.6 / +0.7 |

- **At 40** what the idle gains fades out by 1500 to 2200 rpm on most builds (the V8 keeps 0.3 to 0.4 to 2900). No new dip: the deepest fall in level on the way up is at most 0.4 dB more than today's. Full pedal is within 0.2 dB.
- **At 25** about half of the petrol idles' fault is left. **At 60** the driven range is lifted too.
- **The limiter:** the largest peak of any run is 0.40, its line 0.7.
- **Other cameras:** idles within 0.13 dB of today's; low revs up to +1.3 dB, the pickup +2.7 below 1000 rpm at camera 3.
- **What the owner should know:** the step from idle to full pedal shrinks by what the idle gains (`first.json`, 28.5 -> 26.9 dB).
- Not run by me: its own cases (VER did), other sample rates.

## 30. The mechanical strikes at 48 kHz

**`m-rate-strikes` `2b59e31c`: GO.** MEASURED, Linux, unless marked.

The whole engine in the engine bay (Places, true levels), 48 kHz over 96, dB(A), before -> after:

| | idle | 3000 rpm, 0.3 of throttle |
|---|---|---|
| `first` | +5.4 -> -0.3 | +0.6 -> +0.1 |
| small-block, carburettor | +4.4 -> -0.1 | +0.4 -> -0.1 |
| 6.7 pickup diesel | +3.6 -> 0.0 | +3.4 -> 0.0 |
| 2.0 diesel | +5.5 -> +0.4 | +3.7 -> 0.0 |
| tuned pickup diesel | +4.4 -> 0.0 | +3.0 -> -0.1 |

- **The V12 and the superbike** change little: their strikes are not what is heard there.
- **The spectrum,** the test rig's nine channels by thirds of an octave: within 0.5 dB up to 6.4 kHz, within 1.8 at 10 kHz, then falling: -1.7 to -2.4 at 12.8 kHz, -3.5 at 16 kHz. READ: the bandpass has a zero at half the rate; no gain a mode can mend that, and ECONOMY loses its top octave anyway.
- **192 kHz** (the rig only; the program has no such rate): the nine within 0.1 dB overall.
- **The 2.0 diesel's idle** keeps +6.2 dB in the 250 Hz octave at 48 kHz, before and after alike: not the strikes', not traced.
- **The neutral rattle** is better than the author's page says. What stays (+1.7 dB at 48 kHz, +1.9 at 192) is one state: the dog box at 13.3 Hz with 4 % ripple. With 2 %, at 20 Hz, or in a manual box, it is within 0.3 dB, where the tip has +5.8 and -6.0.
- **The anti-lag's bang** is still tied to the rate. READ: its chance is drawn, and its 48 samples counted, a sample at a time.
- **Noise with the same kind of fault, outside this patch, READ only:** the listener's wind (`sim/listen/scene.fm:879`), the tyres' rumble and squeal and the reference car's wind (`sim/vehicle/sound.fm`, `car.fm`) and the truck's air (`truckair.fm`) take white noise without the scale the mechanical voices have. By arithmetic some 3 dB more at 48 kHz.
- **Breaks:** of eighteen, a scale taken out or made wrong each time, ten are red. **LOW:** green are the pump, the block, the chain's lash, the gear rattle and the starter's three, alone and together. The case's starter line holds nothing (the motor covers the strikes), and the slap hides the block; on whole engines the block's scale is worth up to 1.8 dB in one octave.
- Not repeated by me: the author's census at 96 kHz.

## 31. The noises at 48 kHz

**`m-rate-noise` `f1a7dfe2`, over `m-rate-strikes` `a37e75f0` and its cases, on `4ea69de9`: GO.** MEASURED, Linux, unless marked. The strikes' refile changes no line of `sim/` from the one read in section 30.

**The whole car.** `first` with an automatic at 0.35 of pedal, 24 to 30 s, 48.6 and 48.8 m/s; everything sounding; Places, true levels; 48 kHz over 96, dB(A), before -> after:

| camera | dB(A) | octaves 250 Hz to 4 kHz, after |
|---|---|---|
| Chase | +2.6 -> -0.3 | within 0.3 |
| Driver | +1.8 -> -0.1 | within 0.5 |
| Rear | +1.7 -> -0.1 | within 0.3 |

At 96 kHz the twelve runs (four builds, three cameras) are the same bytes with the patch and without.

**Each noise alone,** in the author's rig, 60 s of it (the air: 60 bursts), 48 kHz over 96, below 20 kHz:

| | all | by thirds, within 15 dB of the loudest |
|---|---|---|
| tyres' rumble | 0.0 | within 0.2 to 6.4 kHz, +0.8 at 12.8 |
| squeal | +0.05 | within 0.1 |
| wind past the car | +0.15 | within 0.2 to 8 kHz, +0.7 at 12.8 |
| truck's air | -0.48 | -0.4 to -0.7 throughout |
| grind, 40 Hz and 300 Hz | +0.07, 0.0 | within 0.2 |
| listener's wind | -0.22 | within 0.3 to 6.4 kHz, -1.8 at 12.8 |

- **The measure is fair** (my judgement): the output is at 48 kHz whichever rate the engine runs at, so what lies above 24 kHz is never played. The thirds need no such choice, and they agree.
- **sqrt(rate) is the right law** for white noise drawn a sample at a time: the thirds are flat at 48 and at 192 kHz.
- **The squeal's +0.28 is chance,** not a fault: one second of a band some 100 Hz wide is read to about half a decibel. Over 60 s it is +0.05.
- **The air's -0.39 is real, and flat.** A one-pole high-pass of that form passes 2a / (1 + a) at the top: 0.947 with a = 0.9, 0.895 with 0.81, -0.49 dB by arithmetic. One factor would take it out. Nobody would hear it: not asked for.
- **Breaks:** eleven, ten red, among them each noise unscaled and the two new lines. The green one makes the car's noises 3 dB louder at both rates, which a comparison of rates cannot see. I did not look for another case that does.
- `null|sound`: 45 of 45. Not repeated by me: the census, the whole tier, the fuzz entries. The truck's air, the squeal and the grind were not heard in a whole vehicle.

**Refiled as `a4599a10`: GO.** Its `sim/` is the same tree as `f1a7dfe2`'s (`658ea8b0`), on the same base. The squeal's line reads -0.15 dB over 4 s; the two rate cases pass.

## 32. The junctions' step, read again

**My GO on `66b878eb` was wrong, twice over.** I had run the exhaust's cases and my own rows, not the whole default tier, where the geometry cases were red (N1's find). And none of the engines I typed sizes on had a three-pass muffler.

**The losses' ramp made a three-pass muffler click.** MEASURED, Linux, on the second filing `0b11fb89`. The main pipe's bore typed 55 to 73 mm; the sharpest corner over the same start left alone, the worst of three starts:

| three-pass muffler | before the patch | with the losses' ramp | the losses set at once |
|---|---|---|---|
| `first`, idle | 1.26 | **4.70** | 1.15 |
| `first`, 3000 rpm, half pedal | 0.89 | **5.48** | 0.90 |
| four-cam V8, idle | 1.04 | **2.64** | 1.00 |
| four-cam V8, 3000 rpm, half pedal | 1.08 | **1.82** | 1.08 |

- **Why, READ:** `shape()` adds the turn's own loss (`+=`) after `areaLoss` at each control step. With the ramp `areaLoss` no longer sets the loss while a size moves, so the turn's is added again and again, and lost at the landing. `bKf` and `bKr` both.
- **The losses do reach the sound.** That they do not was read on engines that never use `areaLoss`: the chambered muffler has sums of its own. With no muffler, a straight-through or a three-pass one, stepped primaries or a Helmholtz resonator, all of them at 0 changes the sound in every one of 84 pairs of runs.
- **They still need no ramp:** set at once, the worst of the 28 rows is 1.46 times the engine's own corner, where the tree without the patch has 1.46 too.

**v3 `306d784a`, on `9c15a372` (sim `c4a2bd17`): GO.** The ramp is out and nothing else has changed (READ, the whole difference). MEASURED: the same bits as "the losses set at once" in 84 of 84 runs; the geometry, exhaust, `ref` and null cases of the default tier all pass. On `0b11fb89` I ran the whole default tier: 1052 of 1053, the red `host.sim.bakes`, stale keys. On v3 the whole tier is the author's.

- **LOW:** a rebuild that comes while a size is still gliding leaves the move's target and step behind (`zJTo`, `zJInc`, `rTo`, `rInc`: four fields on `first` with v3): `Duct::clear` and a new end set the count to 0 and not these. The sound does not read them. Set to 0 there, nothing is left and the sound is the same to the bit (24 of 24 runs, on `0b11fb89`).
- **No case holds a size typed on a three-pass muffler,** which is how this passed two filings and me.

**v4 `ba49a867` (sim `4f47eaf5`): NO to its removal of the new end's two lines (`dLast` and `rN` set to 0). v3's `sim/` is the form.** I first passed it, on 138 runs that gave v3's bits; none of them had a short pipe with an open end. The lead named the weak spot: an end reached within the 16 samples, and a system not at rest. MEASURED, `first` and the four-cam V8, v4 against v3, four moments each, idle and at 3000 rpm half throttle, the engine at 96 and at 48 kHz:

| the rebuild | the same bits |
|---|---|
| to a tail of 1 mm (the delay's own least, 2 samples), another bore, no muffler | 32 of 32 |
| from such a tail to another end | 32 of 32 |
| to open stacks 20 mm long | 21 of 32 |
| to open stacks 1 mm long | 21 of 32 |
| from open stacks back to a system | 32 of 32 |
| 5 ms into a primary's glide, open stacks 20 mm long | **0 of 32** |

- **The author's reason holds for the tail and not for a stack:** a wave from the engine must cross the whole system to reach the tail, but an open primary ends 20 mm from a valve that may be open.
- **It is not heard as a click:** in 48 rebuilds at 96 kHz (the stacks and the glide) v4's sharpest corner is within 4 % of v3's. The rule here is the bits, and they differ.

**v6 `3af20f0a`, on `9c15a372`: GO.** Its `sim/` is v3's, file for file, and it has the case that was owed: the main pipe's bore typed 4/3 on `first` with a three-pass muffler. MEASURED: green on it (the default start 1.20; the ten nightly ones 1.20 idle, 1.75 held), red with the losses' ramp back (3.87; 3.93 and 7.64). The whole default tier on v6 with `bbb6fb80` over it: 1051 of 1053, the keys and that patch's own case; the author states v3's for the same `sim/`.

**`g-rebuild-glide`: what a rebuild during a glide leaves behind.**

- **`9a914c8c`, over v5: NO.** One of the 25 geometry-in-place cases is red ("a listed engine's displacement lands on the fresh start's engine to the bit"): the end of the fresh start still in its move, the other not. v5 and v3 alone are green.
- **`bbb6fb80`, over v6: NO.** Its own case is red: 14 fields of the open end left.
- **`5a3935a4`, over v6 (sim `b49884af`): GO WITH its whole default tier stated on its page.** Both halves are cleared, the pipe's in `Duct::clear` and the end's in `XNet::open`. MEASURED: v3's bits in 48 of 48 rebuilds to and within open stacks; none of the fields left in any of them; its case green, red with either half out (2 and 14 left); the geometry, exhaust, `ref` and null cases 75 of 75.

**The rebuild's own click is not mended by any of these** (30 Dec, asked by the lead: X's judge reads it 5.14 times its bound at the tailpipe, warm, on `f3a509ba`, which holds none of this stack). MEASURED: X's edit, the crossover's bore written to 0.05 at 4 s on `first` idling, gives the same bytes on `9c15a372`, with `g-junction-step` and `g-rebuild-glide` over it, and with the pack and the packed three-pass too; the sharpest corner is 33 times the engine's own on each, 53 on X's tree. So I expect X's judge to stay red over the glide. Form 3 (`g-rebuild-ahead`) is the mend meant for it; not filed, not measured by me.

**`g-solve-open-older-held-v2` `005a3ebd` (N1's, the older exhaust's stress case with its drive stepped once a control step), on the tip: GO as the tip stands.** MEASURED, the times the engine's own corner, bound 6:

| the pipes' ramp | as it is | the older half out |
|---|---|---|
| 2 s (the tip's) | 1.98 | 13.14, red |
| 1 s | 3.34 | 25.92, red |
| 0.5 s | **6.07, red** | 51.57, red |
| 0.25 s | **6.82, red** | 62.93, red |
| 4 s | 1.39, its own check of the landing red | 7.00 |

- It still holds the older half at every length. But the drive is 8 times the ramp's own pace, so its reading moves with the ramp: a shorter ramp needs the case's drive restated in the same patch.

## 33. The car's noises held at a level

**`d-vehsound-level` `9a3bf263`, tests only, over `m-rate-noise` `a4599a10`: GO.** MEASURED, Linux, unless marked.

- **The figures are right.** Worked out again by me from the filters as the code has them, sample by sample at 96 kHz: -15.44, -5.42 and -28.42 dB(A), the case's own three.
- **The bounds are right.** By arithmetic one reading scatters by 0.05 dB (rumble), 0.12 (squeal) and 0.04 (wind): the bounds are 3 to 5 times that. The seeds are fixed, so the readings do not change from run to run.
- **It closes what I left open in section 31:** the break that lifts all three by 3 dB at both rates is red now. So is half a decibel either way.
- **Breaks:** also red are the rumble's low-pass at 800 Hz, the wind's at 4400, the squeal's Q at 7, the wind by the square of the speed and the rumble by the first power. Green: the rumble's high-pass at 160 Hz for 110, which moves the level by 0.09 dB. Nobody would hear it.
- **LOW, not this patch's: three more noises have no level held.** The listener's wind, the truck's air and the range box's grind, each 3 dB up at both rates, and the car's wind left out of the car's sum: all 89 of the default cases of the sound, listener, vehicle and diesel groups pass each time. I did not run the rest of the tier with them.

**Refiled as `954abc04`: GO.** Six noises now, and the car's sum against its parts. MEASURED: the three new figures come out the same when I work them out (-20.91, -25.85, -16.57 dB(A)); each of the three 3 dB up is red, and so is the car's sum without its wind, or without its squeal; the sound group's default cases 32 of 32. The whole tier is the author's, stated (1056 of 1057).

## 34. A build is the one its file says: the flags a rebuild leaves

**`g-rebuild-pack` `1aeb3c68`, over `g-rebuild-glide` `5a3935a4`: GO WITH two more flags.** MEASURED, Linux, unless marked. Its four cases are green on it (34 switches, 306 builds, the loads) and all four red without its mend (5 switches' flags, 28 builds, 6 loads).

**The same fault stays in two places its switches do not reach.** A size typed at 3 s on an idling engine, against the same build made from the start:

| | what stays | heard |
|---|---|---|
| a packed bottle typed to a quarter-wave or a Helmholtz | the bottle's packing, on the pipe after the resonator | the octaves from 2 to 16 kHz 3.4 to 8.8 dB down on `first`, 4.5 to 9.7 on the four-cam V8 |
| a resonator added behind a crossover that sits after the main pipes | the scattering, on the pipe after the crossover | hardly: within 0.6 dB an octave |

- **A scratch mend of both** (`probes/verg-two-flags.diff.txt`): the six switches I tried have the built one's flags, the sound within 0.6 dB an octave, and the patch's four cases stay green.
- **140 random switches** over twelve fields on three builds: 10 differ on the patch, 4 with the scratch mend. Those four are the walls' flag on two stepped primaries. READ: a threshold on a loss of 0.005 dB, worked out anew as the gas's temperature moves; not a leftover.

**The three-pass is called "(quiet)" and is not,** as the model stands with this patch. Idle, dB(A) over the chambered muffler at the same size:

| | none | straight-through | three-pass |
|---|---|---|---|
| `first`, size 0.4 | +16.9 | +12.8 | +9.3 |
| `first`, size 0.85 | +24.8 | +20.4 | +12.6 |
| four-cam V8, size 0.4 | +19.6 | +13.8 | +14.2 |
| four-cam V8, size 0.85 | +30.5 | +22.8 | +19.3 |

The owner's answers, by the lead: "Make it quiet" (25 Dec), then "Keep the familiar sound and correct the label" (30 Dec): section 35.

**Refiled as `e5238d99` (sim `fe2a99b7`): GO.** MEASURED, 30 Dec. Both flags are mended as my scratch mend had them.

- My six switches have the built one's flags, the sound within 0.6 dB an octave.
- **My 140 random switches leave none:** 4 differ, by the walls' flag alone. 140 new ones over fourteen fields, two twin-turbo builds among them: 2, by the walls' flag alone.
- Its walk is green (0 of 300 steps). Each part taken out alone is caught: the resonator's link, the three-pass's chambers and the main pipe by the walk, the pipe after a crossover by the 43 switches, which the walk does not reach.

## 35. The three-pass packed

**`g-three-pass-packed` `04ece1fc`, over `g-rebuild-pack` `e5238d99`: GO for the sound; GO WITH the help's words made true, and its whole default tier stated on its page.** MEASURED, Linux, unless marked; nobody has listened.

**The sound asked for is there.** `stock-quiet` after the default, against the sound it has had, thirds of an octave from 50 Hz:

| | dB(A) | bands, rms | the worst |
|---|---|---|---|
| idle | +0.4 | 2.0 dB | +4.0 at 20 kHz, +3.8 at 10 kHz |
| 3000 rpm, half pedal | +0.1 | 2.1 dB | +4.2 at 20 kHz |
| 5000 rpm, full pedal | +0.1 | 1.8 dB | +3.9 at 20 kHz |
| *idle, the pack without this patch* | *+5.8* | *11.6 dB* | *+23.8 at 20 kHz* |

- **One three-pass by every road.** Typed from each other kind on `first`, from the chambered on the four-cam V8, and from a resonator to none: the built one's flags, every octave within 0.7 dB. `stock-quiet` loaded alone and after the default: within 0.1 dB(A).
- **Nothing else can move:** READ, the change stands in the three-pass's branch alone, and only `stock-quiet` has one. The census is the author's.
- **Breaks:** the second chamber unpacked, or packed a tenth more, and a tube packed: red in the walk. The packing's choking with the flow taken out is green there; the walk idles, where there is hardly a flow. LOW; I did not run the shipped builds' case, which has a pull, with it.

**The help's order is an idle's.** It says without condition that at the same size the chambered is the quietest, then the three-pass, the straight-through, and none. dB(A) over the chambered, none / straight-through / three-pass:

| full pedal | size | 3000 rpm | 4000 rpm | 5000 rpm | 6000 rpm |
|---|---|---|---|---|---|
| `first` | 0.4 | +13.5 / +9.5 / +4.6 | +7.4 / +5.6 / +0.6 | +4.4 / +1.6 / **-1.6** | +4.8 / +2.2 / **-1.2** |
| `first` | 0.85 | +14.5 / +9.3 / +0.4 | +6.7 / +4.2 / **-3.8** | +4.4 / +0.8 / **-2.9** | +4.9 / +1.8 / **-2.4** |
| four-cam V8 | 0.4 | +9.8 / +9.1 / +7.1 | +5.3 / +5.1 / +4.0 | +4.9 / +5.3 / +3.8 | +2.4 / +2.6 / +2.4 |
| four-cam V8 | 0.85 | +17.2 / +15.9 / +8.3 | +11.8 / +11.4 / +7.0 | +10.6 / +10.9 / +5.4 | +8.0 / +8.2 / +5.8 |

- **On `first`, the engine a person meets first, the three-pass is the quieter one at full pedal** from some 4000 rpm. On the V8, the economy four and the V6 the straight-through passes no muffler at all by up to 2.3 dB at high revs.
- **At idle** the order holds on four builds at every size from 0.2 up. At 0 and 0.1 the three-pass and the straight-through trade places by up to 1 dB.
- **The words asked for:** "at idle" before the order; that is what was measured. The model's page (`exhaust.md`) says "at idle" over its table and not in the sentence before it.
- **LOW, words:** the comment in `slots.fm` still calls it "a road car's quiet three-pass" and gives the owner's earlier word, "make it quiet"; the choice since is the other.

**Refiled as `a78c81e4`: GO, once its whole default tier is stated on its page.** READ, the whole difference: words alone. "At idle and the same size" stands before the order in the help's four places and in `exhaust.md`, with the full-pedal figures; the comment in `slots.fm` gives the owner's choice. Nothing that computes has changed under `sim/`.

- **The open LOW is closed, nothing to add.** MEASURED: the packing's choking taken out of the first chamber, or of both, is red in the shipped builds' case: `stock-quiet`, on the full-pedal pull. As filed, 0 of 306 break the rule.

**Refiled as `6676e6ae`: GO.** Words alone again ("from 0.2 up" in the help, true by my sweep). Its author's whole tier read 1051 of 1053, the second red `ui.build`: a bake over its 600 s limit on a loaded machine. MEASURED here, the whole default tier once, on `9c15a372` with the four patches of the stack (sim `3f0b2fcb`), nothing else running: **1052 of 1053**, `ui.build` passed in 177 s; the one red is `host.sim.bakes`, the stale keys.

## 36. The pipes' ramps bounded in rate

**`n1-pipes-ramp-law` `19da62b5`, on the window's thirteen and `g-solve-open-older-held-v2` (sim `f3a509ba`): GO for what I was given,** its hunk over v2 and three checks. MEASURED, Linux.

| the older ramp | the stress case, bound 6 | the older half out |
|---|---|---|
| the law's, 1 s | 1.94 | 12.91, red |
| 0.25 s | 1.94 | 12.91, red |
| 0.5 s | 1.94 | 12.94, red |
| 2 s | 1.94 | 12.91, red |

- **The order of the cases does not matter:** 47 of 47 as declared and in three shuffles (seeds 1224, 7, 31), 1.94 each time.
- **Nine breaks, all caught:** a new target read on the new length, a finished ramp's length kept, the tail given the pipes' length, no cap, the newer exhaust's least or rate on the older, the engine's own throttle or plenum not renewed in place, and the older half out.
- **Not mine:** the rows' sound, and X's judge on the two rows held above their rule, still open on N1's page.

## 37. The click case against a control

**`n1-click-against-control` `9f8b3bfe`, tests only, on the tip (sim `45adf5c7`): GO,** with two things to put right, which may follow. MEASURED, Linux; my own drive and measure beside the author's (`probes/verg-click.cpp.txt`). Green here as filed, the author's figures to the last digit: 1.47 at most in the default case, 1.60 in the nightly one.

**The control is a fair null.** A second control, its key held 0.3 s longer, so that no firing is shared, against the first, window by window:

| | median | least and most of 20 |
|---|---|---|
| the roadster | 1.00 | 0.90 and 1.15 |
| `first`, the turbo four | 1.00 | 0.94 and 1.05 |

- Three seconds of firings have the same sharpest corner whichever firings they are, so a fresh pair for each write would buy nothing.
- The same window matters: the roadster's own corner falls to 0.61 of itself over the minute, as it warms. The control falls with it.
- The larger engine left alone reads 1.05 to 1.20 times the control (most 1.53): most of what the green case reads.

**What passes under 3.** The sharpest corner over the control's, median and most of 20 writes, and how many are over each bound:

| | `first`, bore | turbo four, bore | over 3 | over 2.4 |
|---|---|---|---|---|
| the tip, 2 s | 1.15, 1.31 | 1.10, 1.34 | none | none |
| a ramp of 0.25 s | 1.35, 1.69 | 1.35, 1.53 | none | none |
| **a ramp of 80 ms** | 2.80, 3.16 | 2.69, 3.08 | **4 and 2** | **19 and 17** |
| a tenth of the way at once | 31, 87 | 35, 85 | 18 and 19 | 18 and 19 |
| the tail alone stepped | 380, 1012 | 314, 975 | all | all |

- **The 80 ms ramp is a tick:** its loudest 2 ms between 4 and 16 kHz stand 6 dB over the control's, 8 to 9 at most, where the tip's stand 0.7 over. At 3 the case catches it by luck, on the few writes that pass; at 2.4 on nearly all.
- **2.4 is the week's rule,** 1.5 times the highest green reading (1.60, the big block), not a number drawn from the break. The ramp law's 1.55 stays well under it.
- On the roadster neither an 80 ms ramp nor, for its stroke, a tenth of the way at once is told from the tip; nor is it in that band. No click there to miss.

**What holds the ramp's length:**

- **On the tip, nothing I tried.** With the ramp at 80 ms the exhaust's 47 default cases, `ui.build.listen` and the nightly `ui.build.enginenightly` all pass. So the comment's "the exhaust's radiate cases do" is not true there.
- **With `n1-pipes-ramp-law`, one case by name:** "after a typed bore the pipes arrive at the law's length, the least's, the rate's or the cap's" (default tier): red with both models' ramps at some 80 ms, the other 46 green.

**Its time.** The roadster's control is run twice, once for the bore and once for the stroke, and is the same run: shared, one run in eight is saved. Ten writes catch the 80 ms ramp as well at 2.4 (10 and 8 of 10): ten by default and twenty nightly would halve it.

**Refiled as `cf07fbec`: GO.** Tests only. The bound is 2.4 with its history told, the roadster's control is shared, ten writes by default and twenty nightly. MEASURED, each change held in the source for the whole run:

| | writes over 2.4, of 40 | the older high-band case |
|---|---|---|
| as filed | none, 1.47 at most | green |
| a ramp of 0.25 s | none, 1.77 at most | green, +1.9 dB at most |
| a ramp of 80 ms | 16, on `first` and the turbo four | **green**, +2.7 dB at most of its 5 |
| the tail alone stepped | 40 | red |

- **"On the tip nothing else in the default tier holds the ramp's length" is as far as I have looked.** I had said it without trying "a larger bore at idle makes nothing over its null in the high band", which stands in the same file. It lets the 80 ms ramp through. I did not run the whole tier with it.

## 38. Rows 5 and 6 of the ramp law, by the high band

**The line, set at 11:27 UTC on 30 Dec, before any of the two rows was read:** the loudest 2 ms between 4 and 16 kHz in the 3 s from the write, over the louder of the engine left alone and the engine it becomes: a block over 3 dB is a tick (over the engine left alone only: 4 dB).

From the click case's writes of section 37, in dB over the louder of the two, least, median and most of 20:

| | the tip | a ramp of 0.25 s | a ramp of 80 ms |
|---|---|---|---|
| roadster, bore | -1.7, -0.4, +1.0 | -1.6, -0.5, +0.9 | -1.8, -0.5, +0.9 |
| roadster, stroke | -2.5, -0.6, +0.6 | -2.2, -0.7, +0.5 | -2.5, -0.7, +0.7 |
| `first`, bore | -1.9, -0.2, +2.3 | -1.5, -0.1, +1.8 | **+3.6, +5.7, +7.4** |
| turbo four, bore | -3.3, 0.0, +2.5 | -3.0, +0.3, +1.7 | **+2.5, +5.6, +7.2** |

Two untouched runs differ by up to 1.2 dB. Whether a person hears 3 dB there is not shown.

**The reading: row 6 (the wheel) has no tick; row 5 (dragged) has one, just, at one block of twenty.** MEASURED, Linux: N1's drive as its page gives it (`first`, warm, the bore +30 %), all twenty distinct blocks, on the window's tree (sim `a892f255`) and the law's (`f3a509ba`); my own program, which gives N1's 2.01 and 2.00 to the digit. The high band by a sliding 2 ms, dB over the louder:

| | corner, median and most | high band: least, median, most | blocks over 3 dB |
|---|---|---|---|
| dragged, the tip's 2 s | 0.98, 1.17 | -1.5, -0.2, +1.0 | none |
| dragged, **the law, 0.43 a second** | 1.52, 2.01 | +0.4, +1.8, **+3.1** | **one: 583** |
| dragged, 0.36 | 1.36, 1.67 | -0.5, +0.6, +2.4 | none |
| dragged, 0.30 | 1.22, 1.51 | -0.5, +0.2, +2.0 | none |
| wheel, the tip's 2 s | 0.97, 1.16 | -1.6, -0.2, +0.7 | none |
| wheel, **the law, 0.43 a second** | 1.46, 2.00 | +0.5, +1.4, +2.4 | none |
| wheel, 0.36 | 1.34, 1.64 | -0.1, +0.9, +1.6 | none |
| wheel, 0.30 | 1.28, 1.44 | -0.2, +0.6, +1.7 | none |

- By the rule set before the reading, block 583 is a tick: 3.1 where the tip has at most 1.0 anywhere. It is over by a tenth of a decibel. With fixed slots of 2 ms it read 3.2.
- The worst corner (2.01, block 615) is not the worst in the band (2.5): the two measures do not pick the same block.
- For scale, the same rows with the ramp at a constant 0.25 s: up to 3.7 dragged, 5.7 by the wheel; at 80 ms: 11.5 and 15.9 (fixed slots).
- **At 0.36 a second both rows are under my line, and under 1.5 times the tip's own (1.76 and 1.74) with no figure held for them.** The +30 % change then takes some 0.73 s for 0.61 (N1's figures: the pipes move 26.2 %; I had written 0.84 for 0.70, reckoned from a wrong length).
- *A fault of mine on the way:* my first reading had one block over the line on the tip too (7.6 and 12.3 dB at 375). It was my filter at the start of the file; read again with 0.4 s before it, gone.

**At 0.30 a second, the rate the lead's rule picks** (under 3 dB at every block with half a dB to spare): **it holds, with 1.0 dB to spare.** MEASURED, 30 Dec 12:35 UTC, on `f3a509ba` with `kPipesRate` alone changed; the twenty blocks 375 + 16 i, and twenty more between them, 383 + 16 i:

| | corner, the most (its bound) | high band: median, most | blocks over 2.5 dB |
|---|---|---|---|
| row 5, dragged, first twenty | 1.51 (1.755) | +0.2, **+2.0** (block 663) | none |
| row 5, second twenty | 1.41 | +0.2, +1.2 | none |
| row 6, the wheel, first twenty | 1.44 (1.740) | +0.6, +1.7 | none |
| row 6, second twenty | 1.45 | +0.3, +1.8 | none |

Listened to for 4.9 s in place of 3, the most is the same, 2.0. The tip over the same blocks: 1.0 at most in 3 s, 1.6 in 4.9.

**Do my blocks share the random stream in a way that matters?** (Asked by the lead, 30 Dec, after HEAT's find that nudged runs share one.) They share it, and the line still holds. MEASURED, `f3a509ba` at 0.30, the engine's own noise started from four other seeds (`noise.rs` in `setupAll`), twenty blocks each, a seed judged against its own untouched engines:

| seed | dragged: median, most | wheel: median, most |
|---|---|---|
| as shipped | +0.2, +2.0 | +0.6, +1.7 |
| second | +0.1, +1.6 | +0.1, +1.5 |
| third | +0.1, +1.4 | -0.1, +1.1 |
| fourth | +0.2, +1.9 | +0.5, +1.4 |
| fifth | +0.6, +1.8 | +0.7, +1.9 |

- **None of the 100 blocks a row is over 2.5 dB,** nor against one reference pooled over all five seeds (+2.0 at most on both rows).
- **What twenty blocks of one seed are not:** twenty independent readings of the untouched engine. Its 3 s windows, 0.17 s apart, overlap nearly whole: its loudest 2 ms move by 0.2 to 0.5 dB over the blocks and by 0.7 over the seeds. The block varies where in the firing the write falls; the seed varies the engine. One block at 3.1 on the law at 0.43 was read on one seed.
- **Not shown:** that the five are independent by a measure. Their samples differ; the correlation of their levels, 0.92 to 0.94, says only that an idle repeats itself. The other noise sources kept their seeds.

**The line itself, by seeds** (the lead's question of 13:10, by HEAT's recipe, `heat-seeds.md`: `noise.rs` written before the first block, 1 + 1000003 k, the same seed in both). MEASURED, the click case's drives on the tip (sim `45adf5c7`), the shipped seed and four others, twenty writes each, a sliding 2 ms, in dB over the louder of the two engines:

| | writes | least, median, most | over 3 dB |
|---|---|---|---|
| the tip, roadster, bore | 100 | -1.8, -0.3, +1.3 | none |
| the tip, roadster, stroke | 100 | -2.4, -0.7, +1.0 | none |
| the tip, `first`, bore | 100 | -3.4, -0.1, **+2.0** | none |
| the tip, turbo four, bore | 100 | -3.1, -0.2, +1.9 | none |
| a ramp of 80 ms, `first` | 100 | +2.7, +5.3, +7.6 | 98 |
| a ramp of 80 ms, turbo four | 100 | +2.3, +5.1, +7.7 | 98 |

- **3 dB stands:** no seed puts the tip over it, or over 2.5, in 400 writes; the known tick is over it in 196 of 200. The +2.5 given for the tip above was read in fixed slots of 2 ms; sliding, the same writes give +1.8.
- Two untouched engines of different seeds, window against window, differ by up to 3.0 dB on `first`: so the same seed in both, and the louder of two references, are part of the line. Without them 3 dB would not be one.
- The click case's bound of 2.4: over the same 400 writes its corner is 1.52 at most.
- The five seeds of the table before this one were set in the source, far apart, and stand as the recipe asks.

**At 0.33 a second** (N1, 13:29: the fastest by the third worst corner of twenty, the statistic ruled at 12:00): **row 5 is over the half decibel to spare; the rule falls to 0.30.** MEASURED, 30 Dec 13:36 UTC, `f3a509ba` with `kPipesRate` alone at 0.33. Said before the run: the twenty blocks 375 + 16 i on the shipped seed decide; the rest is told beside.

| | row 5, dragged: most, blocks over 2.5 | row 6, the wheel: most, blocks over 2.5 |
|---|---|---|
| **the twenty blocks, shipped seed** | **+2.6, one (663)** | +1.5, none |
| the same, four other seeds | +2.7, +1.0, +3.0, +2.1; four | +1.3, +1.5, +2.1, +2.1; none |
| 383 + 16 i, shipped seed | +1.6, none | +1.9, none |
| all 120 | +3.0; five over 2.5, one over 3 | +2.1; none |

At 0.30, 100 blocks a row over the same number of seeds have none over 2.5 (above). The third worst corners at 0.33 are N1's: 1.34 and 1.39, 1.44 and 1.47.

**Which engine was that?** (The lead, 30 Dec 16:22 and 16:29, after N4 and HEAT, `heat-seeds.md`.) Everything above in this section was read with `reset()`, `applyBuild`, `reset(rate, true)` and the heat held: for a four that is *another engine* than the application's, by its cylinders' biases (-0.42 -2.17 %, where the application's `first`, opened fresh, has -2.28 +0.67 -2.19 -0.25), and the "other seeds" are other engines again. (I wrote at 16:44 that its shipped seed was the engine a person hears. It is not; this replaces that.) Read again **on the application's**: `reset(rate)` then `applyBuild`, the warm start written once and the heat then free, and four other moments' draws of the same engine (the seed written after the first block). MEASURED, 30 Dec 17:03 UTC, `sim` `0a16b4c6`; the biases read back as HEAT's in every run.

The most, dB, row 5 / row 6; 240 blocks a rate:

| | 0.30 | 0.33 | 2 s |
|---|---|---|---|
| **the application's engine as it plays, 80 blocks** (2 s: 40) | **+1.1 / +1.2** | **+1.4 / +0.9** | +0.8 / +0.4 |
| the same, four other draws, 160 blocks (2 s: one draw, 40) | +1.4 / +2.3; none over 2.5 | +2.2 / +2.6; one over 2.5, none over 3 | -0.3 / +0.5 |
| the probe's other engine, heat held, as it plays, 80 | +2.0 / +1.8 | +2.6 / +1.9; one over 2.5 | |
| the same, four other draws, 160 | +2.1 / +2.9; one over 2.5 | +2.3 / +3.3; one over 3 | |

- **0.30 holds**, on the application's engine at every one of the 240 blocks, by the half decibel to spare; on the other it stays under the 3 dB line.
- **0.33 on the application's engine as it plays passes too.** What puts it out is one block of 240 there (+2.56, for a margin of 2.5) and one over 3 on the other engine. The two are not far apart: 0.30 is the careful choice, not the only one that a person could not hear. (My judgement: it stays; 0.33 would be 0.08 s sooner on +30 %.)
- LOW, with the other two comments of `engine.fm`: "the high band stays under 2.5 dB at every block" is true of the application's engine, and of the probe's at its shipped draw only.
- My other probes' order: the click case's drives and seeds, and the typed and built flags, used `reset(rate, true)` last: the application's engine for an eight, another one for `first` and the turbo four.

## 39. The ramp law refiled at 0.30, and its rows

**`n1-pipes-ramp-law` `40d9d7c8` and `n1-pipes-ramp-law-rows` `47a2e195` (tests only): GO, both.** 30 Dec 15:25 UTC, Linux, on the window's thirteen over `d3b9745` and v2 (`sim` `0a16b4c6`, the hash N1 files).

READ: against `19da62b5` the law's patch changes `kPipesRate`, its head comment and the arrival case's newer rate, nothing else. The high band at 0.30 is section 38's. The whole default tier is N1's statement (1058 of 1059, the keys' one red); I did not run it.

MEASURED, the tests as they stand:

| | |
|---|---|
| the arrival case, eight sizes | green, 32 s; newer +30 % on it in 0.873 s, -30 % in 0.907 s |
| row 5, +30 % dragged | green: third worst 1.289 for 1.611, worst 1.509 for 2.340 |
| row 6, +30 % by the wheel | green: third worst 1.363 for 1.615, worst 1.444 for 2.328 |

MEASURED, two breaks of mine, each put back:

| Break | Arrival case | Row 5 | Row 6 |
|---|---|---|---|
| the rate back at 0.43 | red, four checks | **green**: 1.597 for 1.611, worst 2.013 | red: 1.786 |
| the tail's change taken over where it goes, not where it stands | red, six checks, both ways | not run | not run |

**The rows' file is withdrawn** (N1, 15:20; the lead, 15:26): its twenty moments are one seed. It comes again as five seeds by four moments; my GO on `47a2e195` does not carry to it.

Row 5 alone does not tell 0.43 from 0.30, though my high band does (+3.1 dB at one block); row 6 and the arrival case do, and the arrival case is in the default tier. No finding.

LOW, comments of `engine.fm`, neither holds the patch: the head comment says that at 0.43 the rows "read 2.0 times the tip's own". On the rows as filed it is 2.0 times the *engine's own* (the worst, 2.013 and 1.996), 1.7 times the tip's. And `pipesGlide`'s comment still gives "7.1 dB under the law" for +30 % typed, read on 24 Dec at 0.43.

## 40. A rebuild's switches over four engines, and what is heard at one

**`g-rebuild-seeds` `2c8964b0` (tests only, `RebuildKindTest.cpp`): GO.** MEASURED, 30 Dec 17:24 UTC, Linux, on the window's 23 put together here over `2ad8e81` (`sim` `42261eba`, `content` `f5b5c6ac`, `tests` `4d2df582`: P's; `07a1898a` with it).

- **As filed:** 45 of 45 switches green, half a second on 0.875 to 1.009; 13.5 minutes.
- **The first engine is the application's** (`reset(rate)`, then the build) and meets the floors by itself.
- **The floors hold for that engine.** Single runs at 13 moments' draws in each of the two senses into an X:

| | floor | started cold, as the case: least, sd | started warm, as the application: least |
|---|---|---|---|
| the hot vee, held at 1500 rpm | 0.82 | 0.849, 0.03 | 0.881 |
| the four-cam V8 at idle | 0.891 | 0.902, 0.004 | 0.891 |

  None of the 104 is under its floor. The case holds a mean of four, so the four-cam's 0.015 is room enough.
- **LOW:** the case starts cold and does not say it. Warm, the four-cam's floor would have no room: a card of G's.

**Breaks,** in a tree of my own; the test compiles that tree's own `sim/`:

| Break | Read |
|---|---|
| the exhaust at 0.75 for a second after a change (written by me) | red on the 9 rows run, 0.674 to 0.842 |
| the link's unpack out | red: the walk (4 of 300), the switches |
| the post pipe's reset out | red: the switches' flags, 2 rows. The walk and the loads are green; that they ran on the break is shown by the switches, launched with them |

The main pipe's reset and the three-pass's chambers taken out: G's figures, not mine.

**Is the dip into an X heard?** No ear has listened. dB(A), typed over built, warm, the application's engine:

- **the hot vee: no.** 0.5 to 1 dB for half a second, inside its own wander of 0.8 dB.
- **the four-cam at idle: at the edge.** -2.1 dB from 0.25 to 0.5 s, -1.3 to 0.75 s, -0.5 to 1 s, then nothing. A careful ear may have the first half second as a short swell back.

**What is heard more, and no case holds: a thump.** On the four-cam at idle every change of the crossover, into the X or out of it, puts 10 ms at +15 to +22 dB(A) over the settled idle, 20 ms after the write and some 30 ms long, mostly between 250 and 1000 Hz, its peak 1.9 times the settled idle's. **It is on `main` today:** `2ad8e81` reads the same (+15 to +23). It is what form 3, `g-rebuild-ahead`, will be held to. Probe: `docs/handoffs/probes/verg-thump.cpp.txt`.

## 41. A tail's bore by day at one moment

**`g-tail-one-moment` `8249916b` (tests only): GO.** MEASURED, 30 Dec 19:27 UTC, Linux, on the 23 with `g-rebuild-seeds`. As filed 1.490 for 2.51, 12 s alone.

| Break (my own edits) | Read |
|---|---|
| both parts of the spreading out | 3.372, red |
| the end's part alone | 2.837, red |
| the junction's part alone | 2.973, red |
| the junction's step spread over 2 samples, not 16 | **2.480, green** |
| the exit losses alone stepped | **1.488, green**: not heard here |

READ: the case's engine is the application's; the night's 75 starts hold the five moments dropped, on the harness's older engine, where its bounds were drawn; `exhaust.engine-2` takes the case by its tag, and nothing names the old name.

## 42. How fast may the pipes follow the hand?

The ladder the lead asked for, once `g-junction-step` was in the window. MEASURED, 30 Dec 17:40 to 20:54 UTC, Linux, `first` on the 23 with N1's law (`sim` `abcf154b`), the application's engine, the heat free, no ear. The most over the louder of the engine left alone and the engine it becomes, 4 to 16 kHz, dB; in brackets the blocks over 2.5. A cell is 40 blocks; at +30 % it is 120, 80 of them at four other draws of the same engine. **2 s is what `main` plays.**

**The least time, the rate unbounded:**

| | 0.015 s | 0.03 | 0.06 | 0.125 | 0.18 |
|---|---|---|---|---|---|
| +30 % dragged over 1 s | 12.7 (107) | 5.6 (81) | 2.5 (0) | 1.5 | 1.8 |
| +30 % by the wheel, 10 a second | 13.8 (107) | 9.3 (87) | 3.6 (5) | 2.2 | 2.4 |
| +70 %, wheel, 5 a second | | | | 1.9 | 1.8 |
| +70 %, wheel, 10 | | | | 5.1 (14) | 1.8 |
| +70 %, wheel, 20 | | | | 9.2 (40) | 5.9 (18) |
| +120 %, wheel, 10 | | | | | 5.6 (25) |
| +120 %, wheel, 20 | | | | | 10.3 (40) |

At once, in one control step: +34 to +45, every block; 50 ms at up to +19 dB(A). **So the pipes cannot simply follow the hand, and no least under 0.25 s is safe:** it is the pace of the whole change that is heard.

**The rate, the least at 0.25 s:**

| | 2 s | 0.30 a second | 0.43 | 0.65 | 1.0 | 2.0 |
|---|---|---|---|---|---|---|
| +30 % dragged | 1.2 | | 1.8 | | 1.7 | 1.7 |
| +30 %, wheel, 10 a second | 1.4 | | 2.2 | | 2.3 | 2.3 |
| +70 % dragged | 1.2 | 1.9 | 1.8 | 1.7 | 2.2 | |
| +70 %, wheel, 5 | -0.1 | 2.0 | | 1.9 | 2.0 | 2.0 |
| +70 %, wheel, 10 | 0.9 | 1.2 | 2.3 | 1.8 | 1.3 | |
| +70 %, wheel, 20 | 0.9 | 0.9 | 1.1 | 1.6 | **2.7 (1)** | 2.2 |
| +120 %, wheel, 10 | -0.3 | -0.3 | 0.3 | 1.4 | 1.1 | 1.8 |
| +120 %, wheel, 20 | 5.5 (22) | 5.5 (22) | 5.5 (22) | 5.5 (23) | 5.5 (22) | **8.8 (38)** |

(+30 % at 0.65 was not run: 0.43 and 0.86 on either side read 1.8 and 1.7 dragged, 2.2 and 2.3 by the wheel. 0.25 s at +70 % by the wheel at 10 a second with 3.4 a second: 1.6.)

- **My judgement: 0.65 a second, least 0.25 s.** It is the fastest rung with nothing over 2.5 dB that 2 s is free of, but for one block (23 for 22) in the last row, where 2 s ticks as much. A +30 % bore then has its pipes in 0.40 s; 0.87 s at 0.30, 2 s on `main`.
- **It does not meet "within half a dB of 2 s's own most" in every cell, and neither does 0.30** (+2.0 for -0.1 at +70 %, 5 a second). Every law faster than 2 s adds some 0.5 to 2 dB to the most of a cell, under the line.
- **At +120 % at 20 notches a second** the idle itself sags: 50 ms at 17 dB down at 2 s. No pipe law mends that.
- The A-weighted level shows no thump at any rung but "at once": 50 ms at most +2.2 dB(A) over.
- Read on `first` alone, newer exhaust, at idle.

**Ruled** (the lead, 30 Dec 20:55): 0.65 a second, least 0.25 s; the condition kept is "nothing over 2.5 dB that 2 s is free of".

**What a person would hear at 0.65, nearest the line** (+70 % by the wheel at 5 a second, 1.9 dB; +70 % dragged, 1.7). *My judgement; I have no ear, only what this measure read elsewhere.* **Nothing as a tick.** The figure is the loudest 2 ms of three seconds, not a level held for 50 ms, and an idle left alone does as much by itself: two untouched runs of `first` differ by up to 3 dB on it (section 38). The ticks it was set by read far higher: an 80 ms ramp +5 in the median, up to +7.7.

**What to listen for, on the Mac:** `first` warm and idling, on headphones; the bore by the wheel, some eight notches in a second or two, then dragged as far in about a second.
- *Meant:* the note deepens and settles within about half a second of the last notch.
- *A fault:* a dry, short tick or a scratch in the treble **in step with the notches**, not with the firing. The idle has a crackle of its own: listen to it untouched for ten seconds first.
- *Known, and not this:* a tick right after a big bore **typed** in one go (below); an idle that sags or stumbles when the bore is more than doubled in under half a second.

**Off idle** (N1's cells of 21:31, asked of me). MEASURED here, 30 Dec 21:37 UTC, `first` on the engine dyno, by the wheel at 10 a second, ten blocks a cell, the most over the louder engine:

| | 0.65 | 2 s | `main` |
|---|---|---|---|
| 3000 rpm, full pedal, +70 % | +10.5 | +12.0 | +10.4 |
| the same, +30 % | +5.3 | +7.6 | +5.3 |
| 2500 rpm, 0.3 of pedal, +70 % | +3.2 | +3.5 | not run |
| the same, +30 % | +1.8 | +1.8 | not run |

**The +10 at full pedal is real, and it is not a tick:** a swell of treble. Within each tenth of a second the loudest 2 ms stands no higher over the mean than in an engine left alone (3.4 dB in the median, 5.7 at the most, for 3.4 and 5.5). It is over 2 dB up for about a second at 0.65 and for some two seconds at 2 s. *My reading:* the bigger engine blows through the old pipes until theirs arrive, so the faster law shortens it. Not shown: the cause, by holding the pipes. The 2.5 dB line was made for ticks at idle and does not judge a swell.

**The engine's bore typed in one write has a tick of its own, on `main` today** (`b8aa4a4`, 20 writes each): +30 % up to +6.3 dB, 7 over 2.5, between 17 and 57 ms after the write; +20 % up to +3.9, 3 over; dragged or by the wheel to +30 %: none, at most +0.5 and +1.5. On the 23, +12 % and +6 %: none. It is the same at every pipe rate and at 2 s. MEDIUM, a card. Probe: `docs/handoffs/probes/verg-ramp-ladder.cpp.txt`, `.py.txt`.

## 43. The ramp law filed at 0.65 a second

**`n1-pipes-ramp-law` `bccb5976`: GO.** 30 Dec 23:14 UTC, Linux, over the window's 23 with `g-rebuild-seeds` and `g-tail-one-moment`.

READ: in `sim/` it differs from `40d9d7c8` in `kPipesRate` (0.30 to 0.65) and its head comment alone; in the tests, in the arrival case's rate and its two larger sizes.

MEASURED:

- **The whole default tier,** which the filing does not state, run here with the rows' `4cd1909a` over it: 25 minutes, two red, `host.sim.bakes` and `ui.build`. Both are the shipped tables found stale, as after any change of `sim/` before its bake.
- **The arrival case** is green, and red with the rate at 0.86, with it at 0.43, and with the least at 0.18 s.
- **Two other builds** at idle, the bore +70 % by the wheel, the high band's most over the louder engine, 20 blocks a cell, none over 2.5:

| | 0.65 | 2 s |
|---|---|---|
| the 2.0 turbo four, 10 a second | +1.0 | +0.9 |
| the same, 20 a second | +1.5 | +0.9 |
| the 7.0 pushrod V8, 10 a second | +0.6 | +0.9 |
| the same, 20 a second | +0.9 | +0.6 |

LOW, one phrase of the comment, for the next change to the file: "a pipe's size changed at full pedal swells the treble": it is the engine's bore that was changed.

**Its rows, `n1-pipes-ramp-law-rows` `a879db33` (tests only, in place of `4cd1909a`): GO.** 30 Dec 23:27 UTC. READ: the twenty renders are the application's engine (`reset(rate)`, then the build, no seed) and four draws written after its first block, the warm values written once. MEASURED, the third worst of twenty; the 2 s column was read by setting both leasts to 2 s, and gives the table in the file to the digit:

| row | bound | as filed | 2 s | the least a quarter, the rate unbounded; the older four times as fast |
|---|---|---|---|---|
| 4, newer +30 % typed | 1.748 | 1.256 | 1.165 | **2.051, red** |
| 6, newer +30 % by the wheel | 1.638 | 1.135 | 1.092 | 1.469, green, as its comment says |
| 8, older +12 % typed | 1.644 | 1.337 | 1.096 | **2.336, red** |
| the train, newer +70 % by the wheel | 1.498 | 1.141 | 0.999 | **2.441, red** |

The way back in the arrival case: with the pipes shrinking at the least whatever the change it is red (0.250 s for 0.419, 1.000 for 1.243). The other ten rows are N1's figures.

- **LOW:** the arrival case, in the day's tier, now takes 30.6 s alone here, for the day's 30 s a case.
- **LOW:** a comment over the rows still says "every row at twenty moments, 3.4 s in all": it is five draws by four moments.

**`n1-pipes-ramp-law-v2` `89dc251f` and its rows `44dadf0c`: GO, both.** 30 Dec 23:52 UTC. READ: `sim/` is the same (`c31c91d7`); the arrival case alone is cut in two, a day's and a night's, its code otherwise as it was; the rows move onto the new base unchanged. MEASURED: by day 16 s here, by night 22, both green.

| Break | by day | by night |
|---|---|---|
| the newer's rate 0.86; 0.43; its least 0.18 s; the pipes shrinking at the least always | red, each | not run |
| the older's rate doubled | green | red |
| the cap 1 s, not 2 | green | red |

- **LOW:** so the older exhaust's rate and the cap are held by the night alone: the whole `exhaust.engine-2` entry, 16 cases, is green with either broken. The day case's name still says "or the cap's".

## 44. The older exhaust's rate

N1 asked (31 Dec 00:20) whether the older exhaust may go from 0.107 to 0.43 a second, its least kept at 1 s. **No; and 0.2 buys little.** MEASURED, 31 Dec 00:58 UTC, Linux, `first` on exhaust model 0 with boost model 0, N1's v2 on the 23 (`sim` `c31c91d7`), the application's order, the heat free, 40 blocks a cell; the most over the louder engine, dB, in brackets the blocks over 2.5:

| | 2 s, `main`'s | 0.107, as filed | 0.2 | 0.43 |
|---|---|---|---|---|
| +30 % typed | 3.3 (5) | 3.3 (5) | 3.3 (8) | 3.8 (14) |
| +30 % dragged; by the wheel | 2.0; 1.7 | 1.6; 1.4 | 2.2; 2.3 | 2.2; 2.3 |
| +70 % dragged | 3.3 (2) | 3.3 (2) | 2.6 (1) | **4.6 (39)** |
| +70 %, wheel, 10 a second | 3.0 (2) | 3.0 (2) | 2.5 (1) | **5.2 (40)** |
| +70 %, wheel, 20 | 4.3 (38) | 4.3 (38) | 4.3 (38) | **6.2 (40)** |
| +120 %, wheel, 10 | 4.6 (38) | 4.6 (38) | 4.6 (38) | **5.4 (40)** |
| +120 %, wheel, 20 | 12.9 (40) | 12.9 (40) | 12.9 (40) | 12.9 (40) |

- **0.107 as filed is as quiet as `main` in every cell.** Leave it.
- **0.2** fails only the typed cell by the kept condition (8 blocks for 5) and gives a +30 % bore in 1.3 s for 2; +12 % is 1 s either way.
- **The older exhaust is over the line at 2 s already** on a big fast change, on `main`'s ramp too: its junctions still step once in 16 samples, which `g-junction-step` left alone there on purpose. That step, not the rate, is what a faster older exhaust would need mended.

## 45. The starter's hand-over, by its sound

**H2's `h2-starter-back`, the first form `3edabab1` and v2 `7ecb75c8` (not filed): no strike is heard at the starter's return, in either form.** The sound alone; I give no verdict on the patch. MEASURED, 31 Dec 03:16 UTC, Linux, over `1d41b0ad`; `engines/ref-01-twin-360` on the bench, warm, idled, off 4 s, START held 1 s, from where the crank stopped and from twelve set rests; no ear.

- **The peak of 0.84 is the engine, not the solenoid.** `main` reads 0.83 to 0.89 on every start of these that lives, and has no return: it is the first charges burning after a stop. It comes 62 to 113 ms after the starter's return, and is the same with the starter silenced. (Setting the crank by hand makes a peak of its own some 5 ms after the key at four of the rests, on dead starts too: my probe's, not a person's.)
- **As its file opens, neither form can strike.** The build runs the reference's engine bay (Voices off), which has no solenoid: the two forms give the same bytes (4 of 4 rests compared). At the tailpipe the whole starter stands some 36 dB under the engine.
- **With the Voices on,** the strike alone, the first form less v2, loudest 10 ms, dB(A):

| heard from | the strike | the starter as it cranks | the engine's first firings |
|---|---|---|---|
| the engine bay, the reference's view | -84 to -89 | -54 to -56 | some 20 dB over the cranking, 2 to 4 kHz |
| the engine bay, Places | -89 to -93 | -60 to -62 | the same |
| the driver's seat | -113 to -115 | -72 to -73 | |

  Some 30 dB under the cranking's own whine: nobody hears it.
- **v2's rule is still the right one** (one engagement, one strike): it costs nothing and holds if the strike is ever made louder.
- **LOW, package M's, on `main` today:** by the same figures the solenoid and the pinion at the KEY are hardly there either: the first 30 ms after the key are no louder than the cranking that follows (-56 for -54, -61 for -60).

**Is the help heard as a fault?** *My judgement: no.* It does not whine for half a second into a running engine. It is on for 41 to 92 ms on the twin, 55 to 66 on the 45-degree V-twin, 29 to 183 on the single, and ends before the first loud firing. From the engine bay it is the cranking going on, at the cranking's level, after a break of 45 to 137 ms (a little hitch in the whine, which a start that lives at once on `main` has not); then the engine fires. From the tailpipe nothing of it is heard. On `main` the same presses leave the engine dead: 7 of the 13 on the twin; none with either form.

Probe: `docs/handoffs/probes/verg-starter.cpp.txt`.

## 46. The starter's hand-over as filed, by its sound

**`h2-starter-back-v2` `1fc8ac2c`: nothing heard that would hold it; no MEDIUM.** The sound alone. MEASURED, 31 Dec 05:56 UTC, Linux, over `1d41b0ad` (`sim` `76751c98`), START let go at the catch, the starter split from the engine by a twin with it silenced; no ear. Heard from the engine bay (Places), with the Voices and with the build's own starter, and from the tailpipe as the files open. The figures are the engine bay's with the Voices, the starter's level against its own cranking:

| a restart | the break | the help | its level | its peak |
|---|---|---|---|---|
| twin 360, bench | 65 ms | 53 ms | +1.6 dB | 0.97 |
| the single, bench | **139** | 66 | +3.0 | 0.90 |
| twin 270, V-twin 45, bench | 84, 46 | 69, 104 | +1.5, +2.4 | 1.10, 1.04 |
| twin 360, driving, coolant 323 and 325 K | 8, 24 | 162, 138 | +1.6, +2.4 | 1.14, 1.03 |
| the single, driving, 253 K outside, 317 and 323 K | 51; 66 and 13 | **370**; 7 and 283 | +2.9; up to +3.3 | 0.96; 0.98 |
| healthy: `bike-i4-600` bench and driving, `bike-i4-crossplane` driving | 22 to 35 | 4 to 24 | up to +1.2 | up to 0.96 |
| `x007-heavy-piston`, driving, first start; restart | 10 to 30 | 5 goes, 406; 410 | up to +0.1 | up to 1.07 |

- **No strike and no click.** With the Voices the starter's coming back is quieter above 4 kHz than its cranking, and its letting go is as at the first let-go. The reference's starter is cut on and off without an ease and makes a small edge: -80 to -104 dB at a return, as at the key and at the let-go on `main`, some 40 dB under the first firing.
- **From the tailpipe** nothing of it is heard: the whole starter is at -78 to -84 dB(A) there, over 40 dB under what the engine reaches in the same start.
- **The healthy starts:** heard as one. A help of 4 to 24 ms after a break of 22 to 35 is a flutter in the whine at most.
- **`x007-heavy-piston` driving:** one rough crank of some 0.6 s, as breaks of 8 to 30 ms are. The engine dies with the cure and without it.
- **LOW, the single on the bench, from the engine bay only:** the whine falls 22 dB for 139 ms, with the engine's compression as loud as the cranking in between, and comes back for 66 ms. *My judgement:* a listener hears the cranking hitch, "rr, r", and then the engine fire; not the key turned twice. It is the one place where I would listen first. `main` leaves that engine dead.
- **To correct section 45:** cold and driving the help is longer than I had read, up to 370 ms, and still over before the first loud firing in that run.
- `combo/findings/x039-single-blower-blowoff` cranks four times and never starts, on `1d41b0ad` without the cure to the same figures: not H2's.

Probe: `docs/handoffs/probes/verg-starter-back.cpp.txt`.

## 47. A stated pipe length heard the same however it was loaded

**`g-stated-lengths-v3` `20cc99f6`, over `1d41b0ad`: GO.** MEASURED on v2 `3788df1a`, 31 Dec 06:22 UTC, Linux; READ: v3 is v2 with one lint comment in a test.

| G's claim | Here |
|---|---|
| (a) the case, red without the mend | 162 of 162 as filed; red for `primLen`, `colLen` and `mainLen` with the mend held off |
| (b) model 1 at its defaults is model 0 | green; red with the lines always timed anew |
| (c) the census | 305 of 305 the same hash |
| (d) the whole tier | the filing's: 1102 of 1104, the two tables' keys. Not run here |

**Wider than the case:** six builder builds (`first`, the four-cam V8, the roadster, the hot vee, the flat-plane twin turbo, the 7.0 V8), each with `primLen` 0.4 and 1.3, `colLen`, `mainLen`, `mufLen` and `tailLen` stated in turn, after the default, `v8`, a diesel, a single and the hot vee: **180 of 180 the same bits as loaded alone.** Without the mend 76 are apart. A length typed on the running engine, there and back, three builds and five lengths: the same bits as before the patch, 15 of 15.

**Left out, as the page says, and wider than it counts.** The page's 42 are builds apart after the *default*. After another build more are, with no length stated: `first` and the roadster after the single, the hot vee and the flat-plane after the diesel or the single. And on a build of the wider slip a stated length is still apart: `exhausts/straight-pipes`, `engines/vr6`, with or without the patch. For the card of that slip, not for this patch.

- **LOW:** the clause that asks `mufLen` and `tailLen` is held by nothing: taken out, the case is green. `first` with either stated, loaded after `engines/ref-00-single`, would hold it (apart without the mend, the same with it).
- **LOW:** 40 samples in place of 4 is green too: the case holds "not the last engine's", not the figure.
- **LOW, words:** "no shipped build states one of those lengths": `combo/findings/x038-boost-tiny-tailpipe` states `tailLen`, on the reference's exhaust, which the mend does not reach. Its hash does not move.

**`g-stated-lengths-v4` `b4527add`: GO.** 31 Dec 06:30 UTC. READ: v3 with a second commit, tests only; `sim` `ad54db94` in both. It adds the two rows of the first LOW. MEASURED: 194 of 194, 21 s; with the clause taken out both rows are red, with the tails' part alone taken out the tail's row alone. That LOW is closed.

Probe: `docs/handoffs/probes/verg-stated-lengths.cpp.txt`.

## 48. TUNE's notice over a map not in use

**`fp-tune-notice` `27469fce`: GO.** MEASURED, 31 Dec 06:47 UTC, Linux, over `1d41b0ad`, the round's 24 (tree `a3506815`, IE-C's) and `ie1-notice-by-box`; drawn without a screen.

- **Nothing of it is lost at any size.** Two builds, both ECU models, all eight maps: the frame from 1100 to 2560 wide at four heights, and TUNE in a window of its own from 640 x 440 to 1400 x 800:

| | notices | not whole | a last line of one word |
|---|---|---|---|
| without it | 10400 | 20 | 364 |
| with it | 10400 | **0** | **0** |

  Never past its box, never off the window; at most three lines, 57 px high for the 42 it had.
- **The other callers of `chart::wrap` draw what they drew.** CAR, DYNO and TUNE on three builds at 48 sizes, 432 frames hashed: 27 move, all TUNE's, at the three widths where its notice breaks anew.
- **No golden moves:** the interface's 502 of 502 by day. The nightly look for a word over a word or past a card, TUNE's page over every archetype: 0 places.

| Break | The patch's case | The nightly text look |
|---|---|---|
| two lines at most; broken where a line is full; the bracket not a mark | red, each | not run |
| the box a line short | green | red |
| the lines 25 px too wide for the box | green | red |

- **LOW:** so that the box holds its words is kept by the night alone.
- The whole tier was not run here: the round's own run has it.

Probe: `docs/handoffs/probes/verg-tune-notice.cpp.txt`.

## 49. The reference's car judged on the road

**`fp-gears-road-v8` `58d1d0a8` (tests only): GO.** MEASURED, 31 Dec 07:04 UTC, Linux, over `fp-tune-notice` on the round. READ: `v8` was driven and not judged, and is judged now by the same 5 % as the other five; nothing is loosened.

As filed, green in 325 s, chart against road: the truck -2.8 %, the economy four +2.3, the flat-plane V8 +1.6, the big block +1.9, the naked twin +3.6, **`v8` 320.5 km/h for 319.0, +0.5**.

| Break, `v8` alone | Read |
|---|---|
| the car's speed in single precision again, as before D's mend | 275.4 driven, +16.4 %, red |
| every gear drawn one too low | -9.8 %, red |
| the drag a fifth less; no rolling | +6.5 %; +5.2 %, red |
| the drag a tenth less | +3.8 %, green: under the bound |
| the top gear alone drawn as the fifth | **+1.3 %, green** |

- **The last is not a hole in the suite:** the case drives in the gear the chart names, so it follows a chart with a wrong top gear. `build.gears.kinds`, by day, and `build.gearsnightly.shipped` are both red on it ("gear 6 drawn 2.81, played 2.30"). It was so for the other five before this patch.
- **LOW, words:** `playing()`, higher in the file, still says no road case holds the reference's drag and rolling "until this car's speed is mended (below)". One does now.

## 50. A point on AIR's map keeps its name

**`iex-air-named` `bda796a9`: GO.** MEASURED, 31 Dec 07:29 UTC, Linux, plain over the round's 24, `ie1-notice-by-box` and FP's two; drawn without a screen. READ: `placeName` serves AIR's map alone, no other page.

As filed: `.named` green (18,020 places), the nightly `.near.pictures` green, the interface's 502 of 502 by day, no golden moved.

**Two points close together** (IE-X's case has the second at the corner or 7 px off): the first every 5 px of the map, the second at 81 offsets up to 26 px and at the corner, each name chosen anew; 106,482 places in AIR's own window:

| | 640 x 700, before | after | 900 x 700, before | after |
|---|---|---|---|---|
| a name missing | 1190 | **8** | 0 | 0 |
| a name nearer the other point than its own | 549 | 860 | 32 | 37 |
| both names swapped so | 3 | 7 | 0 | 0 |
| a word over a word, the axis's numbers too | 0 | 0 | 0 | 0 |

So the names are over no word. In the narrowest window, with the points within some 26 px, a name is oftener by the wrong point than it was (0.8 % for 0.5): the places where before there was none. At 900 wide next to nothing changes.

- **LOW 1: a name stays far out.** A place on the rings is held like the eight: slid out of a tight place into the open, the name is still 17.6 to 18.8 px off in 7 of 11 runs, and in `.named` 1376 places have it past the eight where some 130 need it. Not holding a ring place (`held < 8` beside `held >= 0`) ends that, 0 of 11 and 126, and all five overprint cases, the bound on the moves among them, stay green.
- **LOW 2: "never" is nearly.** The 8: the first point some 100 to 150 px along and 5 to 20 up, by CHOKE and the axis, the second beside it.
- **LOW 3:** a name on the rings may choose the side of the other point; asking there that its own point be the nearer would end most of the 860.

| Break | Fails |
|---|---|
| a ring at 24 px | `.named`, `.near.pictures` |
| one ring only | `.named` |
| the second blind to the first's name | `.named`, `.air` |
| a ring place never held | none: LOW 1's cure |

IE-X's own three breaks, not run again. Probe: `docs/handoffs/probes/verg-air-named.cpp.txt`.

## 51. A refused gear and a refused start, said beside GEAR

**`ie1-gear-says` `617daba7`: GO WITH D's mend of reverse, before it or beside it.** MEASURED, 31 Dec, Linux, plain, over the round's 24, `ie1-notice-by-box` and FP's three. As filed: the interface's 503 by day, and the shell's and the documents' cases, none failed; no golden moved. The whole tier is IE-1's figure, not mine; no line of `sim/` or `host/`.

**Ordinary driving forward: nothing said.** Ten builds, five kinds of box and two motorcycles: four gears up under the throttle, braking, four down, to a stop. Nothing once.

**Ordinary reversing: something false (HIGH, its cause on `main`, not the patch's).** The 5 km/h bound is asked again while reverse is in, so the box drops it. With the throttle held:

| Build | Drops out after | Top, km/h | What the patch then says |
|---|---|---|---|
| rwd-v8-coupe, by paddle | 0.57 s | 6.0 | nothing |
| the same, by the shifter's lever | never | 57.8 in 6 s | nothing: right |
| inline-five-turbo-rally | 0.40 s | 5.1 | nothing |
| awd-turbo-six | 0.37 s | 5.4 | nothing |
| diesel-pickup-tuned (automatic) | 1.02 s | 11.2 | "Reverse did not go in. Stop first", up to 9.7 s |
| truck-15l-six | as the clutch comes up | 0.1 | "Clutch: hold Left Shift", which puts it in and never drives |

It had gone in. With reverse kept once in, both sentences go by themselves. D has the truck's part mended and proposes the rest in the same file (D's word). By the default keys only a manual's Q reaches reverse; the others need a shifter or a key bound to it.

**A start with a gear in.** Nine builds, the clutch automatic and the driver's: wherever the engine was held off, doing either thing the words say started it, 28 of 28; where the box had gone to neutral by itself, nothing was said and it started.
**A start let go early.** large-diesel at 0.1 and 1 s: said, and holding 5 s runs it. x007-heavy-piston at 0.1 s: it stays off and **nothing is said** (LOW).
**By a wheel**, the gate 0 to 333 ms before the clutch, three changes: nothing up to 100 ms; past that one flash of 0.02 to 0.20 s in the three.

**The layout,** 1100 to 2000 px by 10, truck and car, "Left Shift" and a longer key's name: never over another word, always by GEAR. The rpm bar falls to 201 to 239 px at 26 of the places, 1200 to 1400 px, where the case's three sizes ask 240: the case's number is not the page's floor (LOW: say so in its comment).

| My break | Fails |
|---|---|
| **the 0.2 s wait taken out** | **none: MEDIUM.** By a wheel the words then flash at every change, 3 in 3, with the clutch and the gate together, and the bar jumps each time. Asked for: a gate changed with its clutch says nothing |
| a dual clutch, or a CVT, told of a clutch | none, each: LOW |
| "Match the revs" and "Keep the clutch down" given for each other | none, both ways: LOW |
| a clutch on another key still called Left Shift | none: LOW |
| the start's words never timing out; "did not start" said at once, or of a crank that never turned | none, each: LOW |
| the start's clutch bound 0.75 made 0.95; an automatic's reverse said at a crawl too | none, each: LOW |
| nothing for a screen reader; the drawing's key blind to the second line | none in the shell's two sets; the interface's not run with them: LOW |
| another gear asked for does not end the start's words | the picture's |
| an automatic's reverse unsaid | `gearbox:` its own |
| a truck's lamps kept beside the words | the picture's |

The breaks were run over the gearbox's, the Controls' and the picture's cases, not the tier. A real wheel, Windows and macOS: not run. Probe: `docs/handoffs/probes/verg-gear-says.cpp.txt`.

## 52. A name on AIR's rings comes back, and stands by its own point

**`iex-air-named-2` `b4c6b462`: GO.** MEASURED, 31 Dec 13:12 UTC, Linux, plain, over `iex-air-named` and section 51's stack: the interface's 503 by day and `.near.pictures`, green; no golden moved. My probe of section 50 again, 640 x 700, 106,482 places:

| | before either | the first | with the second |
|---|---|---|---|
| a name missing | 1190 | 8 | 8 |
| nearer the other point than its own | 549 | 860 | **639** |
| on the rings and nearer the other | 0 | 246 | **39** |
| slides into the open that end past 17.6 px | none on the rings | 7 of 11 | **0 of 11** |
| a word over a word | 0 | 0 | 0 |
| **points trembling 1.5 px:** leaps of a name, 329,490 frames | 6451 | 7761 | **10,757** |
| the same: a name coming or going | 2618 | 1342 | 1350 |

- **LOW: a name leaps oftener where the points tremble** (the price of my own LOW 1): between a ring's place and one of the eight that comes free for a frame. My tremble is a made one, not an engine's. At 900 x 700 there is no difference (6137 for 6114). A cure if anyone minds: back to the eight only once one has been free for some frames.
- **Breaks:** a ring place kept though nearer the other point; the other point taken for itself: `ui.build.overprint` red, each. A ring place never kept; the first of its own side, not the roomiest: nothing red (LOW, nothing a person would meet in the places tried).

## 53. The starter's help on a two-stroke, by its sound

**H2's `h2-two-stroke-start` `b2b005b6`: not heard as the key turned twice, and no click.** The sound alone. MEASURED, 31 Dec 13:56 UTC, Linux, over `1d41b0ad` with `h2-starter-back-v2`; warm, 1.5 to 4.5 s of idle, off 3 s, START let go at the catch; the starter split from the engine by a twin with it silenced; no ear. From the engine bay (Places, Voices on), against the starter's own cranking:

| | cranks | the break | the help | its level | the engine meanwhile | its peak |
|---|---|---|---|---|---|---|
| kart, bench | 16, 23 ms | 36, 53 ms | **91, 71** | +4.7, +2.2 dB | +6.4, +5.9 | 1.19, 1.02 |
| mx125, drive, first start | 259 | 75 | 25 | +2.9 | -8.7 | 0.97 |
| road-twin, drive, a first start and three second | 70 to 180 | 9 to 28 | 14 to 33 | -3.8 to +1.2 | +1.2 to +5.7 | up to 1.01 |
| triple, drive, three | 181 to 185 | 17, 18 | 6 | -9 | -0.6 to +0.9 | 0.65 |

- **No click:** the edge as the help goes off is as the edge of the first let-go of the same start (2.05 for 2.56 on the kart, 2.12 for 1.97 on the mx125, times the cranking's own); as it comes on it is under the cranking's.
- **From the tailpipe** nothing of it: the engine is 27 to 57 dB over it.
- *My judgement:* on the kart, from the bay, the first go is so short that the help IS the cranking: a tick, a gap of a twentieth of a second, a short whirr, the engine; 150 ms in all. Where the help is 6 to 33 ms it is a flutter at most.
- **Not met:** the mx125's 150 to 160 ms on the bench, in none of its 75 second starts there by my sequence; nor the kart's in drive (75). No second start stood dead.
- **The mx125's first start in drive, with the file and without** (the lead's ask, 14:47 UTC): the same start, 1000 rpm at 507 ms both, the level and the peak the same to the last figure. The 25 ms of starter at 334 ms: from the tailpipe 24 dB under the sound of that moment; from the engine bay and the seat it fills a hole in the cranking (-62.5 and -77.6 dB(A), 14 and 28 dB under the start's average). *My judgement:* a last touch of the cranking at most. (I first gave H2 the camera behind the car as the seat; put right the same hour.)

## 54. ENGINE's layout as one choice

**`ie3-layout` `81fabfc0`, the rows open: GO WITH one line before it lands** (MEDIUM 1). MEASURED, 31 Dec, Linux, on `b523561e`: the interface's 498 by day green, no golden moved; looked at by me at 1280 x 800, three builds. The folded form was not read. The nightly is IE-3's figure.

**Do the changed cases hold what they held? Yes for the page's stand.** Thirteen breaks of the wheel, the rest, the stand and the settings, each put in the tree before the patch and in the patched one, over `build.page.*`, `build.engine.*`, `build.outline.*`, `build.rows`, `ui.inspect.*` and `ui.engine.*`: **the same cases fail, name for name, 13 of 13.** So the two-stroke's page holds what ENGINE's did for `.keys`, `.rows`, `.roll` and `.other`. `build.rows` holds a little less, as IE-3 says; `.launch` covers it. Opening BY HAND first takes nothing from the other five.

**The choice itself.** 300 builds that have the rows (`combo/` too), each to all 31, 9300 picks: every one is taken, keeps the cylinder's volume and is undone in one step; 9272 are read back as what was picked, lit, and write nothing when pressed again. The 28 are one build, MEDIUM 1.

- **MEDIUM 1: a rotary whose Cycle says two-stroke becomes a two-stroke.** `choose` writes `engine.cycle` for a listed engine alone. On `two-stroke-road-twin`, Rotors set to 2 by hand (a rotary, so the rows come), then V and 6: a two-stroke parallel twin, and the rows are gone. The same on `combo/findings/x025-two-stroke-rotary-silent` for all 28 piston choices. *Cure:* write the cycle 0 always; the rows are only for what runs as a four-stroke.
- **MEDIUM 2, a case, may follow: `exhaust.sides` left as it was fails nothing.** 66 of the 300 state it, and it is what leaves a second pipe with nothing in it. `collectorTo` the same; `primaryTo` alone is held.
- **LOW: the lit button of a crank set by hand writes.** `ref-14-v10-72`: V is lit, and pressing it replaces the 72 degrees by the list's 90. Undo brings it back; the button's help does not say it.
- **Picked on an idling engine,** 15 builds, 30 choices at three moments: none stops on 12. `cars/rwd-v8-coupe`, `cars/awd-turbo-six` and `default` (one engine by these figures) stop in 7 of 90 (a single, twins, V4 even, crossplane four), and each starts by the key; today's Layout list stops them in 9 of 48. Not worse than today. `large-diesel` did not start by my key and was not tried.
- **From six builds** (a truck, a V8, a superbike, a diesel, a rotary, `first`) the 31 keep the redline; the truck's moves within 2170 to 2226 of 2190.

| My break of the new code | Fails |
|---|---|
| the opened headings not kept over a remake | `engine.choice.hand`, `page.held.wheel`, four of `.stands`, `inspect.startsfolded` |
| a search does not open a fold | `inspect.startsfolded` |
| the displacement not written; no gesture; the redline figured again | `engine.choice`, each |
| the lit shape of a choice writes | `engine.choice.files` |
| `sides`, or `collectorTo`, not handed back | none: MEDIUM 2 |
| the cycle of a listed engine not written; the place along the crank not written; a shape's nearest count the smaller; the help silent of the headers; the refusal always "two fire together"; the page's key blind to the choice | none, each: LOW |

**The folded form, `ie3-layout-3` `026ea181`: GO WITH one line.** MEASURED, 31 Dec, Linux, on `b523561e`: the interface's 498 by day green; READ against v2: `EngineSidebar.cpp` alone, and the cases. Looked at by me at 1100 x 700, folded and open.

- **The line over the fold:** the 31 on the 3.5 V6 and on the 15 litre truck, read off the picture at 1100 x 700: 62 of 62 drawn whole, all 31 different, over no other word.
- **MEDIUM: "By hand, from V8 crossplane" over an inline three.** A crank by hand is said, folded too, on all five shipped builds; but *from what* is the list's dial, which four of them leave at something else: `triple-tplane` (Inline 3), `v4-65` (V4) and `v6-90-common` (V6) say V8 crossplane, `bike-v4-bigbang` (V4) says Crossplane I4. It stood in the open form too and I missed it; over the fold it is the first thing read. *Cure:* "from ..." only where the dial's layout has the shape and the count that run; else "By hand" alone.
- **The fold's state:** opened by the mouse, it stays open over a pick, undo and redo; folded by hand, it stays folded over undo and redo. A pick is undone to the byte.
- **At 1100 x 700, opened,** the counts are reached with a quarter notch of the wheel, LAYOUT's heading pinned over them; the fourth pressed by the mouse gave the V8. The line "V6, 60 deg" has then gone above; the lit buttons say the same.
- **Worse folded than open? One small thing (LOW):** a search does not reach the rows. "inline" and "V8" find nothing, "layout" only the dial under BY HAND. The rows were no better found before, but they were in sight.

**`ie3-layout-4` `1700fc4d`, 19:11 UTC: GO; the MEDIUM is cured.** READ against v3: a flag, the line and one case. MEASURED on `b523561e`: the interface's 498 by day green; the case holds all five by their words: `ref-14-v10-72` "By hand, from V10", the other four "By hand".

**`ie3-layout-5` `2d357fcb`, 19:49 UTC: the GO stands.** The added and removed lines are `-4`'s, 1469 of 1469 in the same order; only the lines around them are H2's. MEASURED over H2's six (`h2-air-conditioner-v2` `df753b30` among them) on `b523561e`: the interface's day tier 497 of 498. The red is `ui.build`, by `BakeTablesTests.cpp:90, 156, 157`: the baked tables are stale to H2's `sim`. The same three lines are red without `-5`; the window's bake is their cure. IE-3 had `ui.build` green on a later head: since `86160655` those cases write the tables' keys first (READ), and `host.sim.bakes` alone shows them stale.

My own breaks were run on neither; IE-3's are IE-3's. The nightly is IE-3's.

Probe: `docs/handoffs/probes/verg-layout-choice.cpp.txt`.

## 55. One intake voice on a turbo

**`l-one-intake-voice-v2` `405554e0`, by its sound: NO alone; GO WITH the mend that brings a turbo's exhaust up (the turbo window's), in the same push, and heard again on that stack.** The two rows the lead asked for are fine; the floored engine from the seat is not. MEASURED, 31 Dec 14:56 UTC, Linux, over `c9ff8962` (`sim` 4426ef63), warm, true levels, one run each; no ear. LU, K-weighted. The whole tier is L's figure; the cases and their breaks I have not run.

**1. The turbo four at pedal 0.3 and 2500 rpm: the engine's note, not a drone** (*my judgement*). From the seat, by the way in:

| reached | today | v2 | |
|---|---|---|---|
| from idle, after 10 s | -32.5 | -30.3 | +2.2 |
| from 2000 | -32.1 | -30.5 | +1.6 |
| from 3500 | -31.9 | -30.6 | +1.3 |
| after 40 s there | -31.3 | -30.9 | +0.4 |

- **The +5.9 does not come back in any of the four.** The gap closes because today's level climbs by 1.2 as the point is held; v2's stays within 0.6.
- It is the firing tone, 83 Hz, up 1.1 to 3 dB, and its double, 167 Hz, down some 4. The note is purer: the double is 15 dB under it, where today it is 7.5 and on two unblown fours 10 and 11.5.
- **It is still 4 to 5 LU under those unblown fours** at the same pedal and speed (-26.0 and -25.5).
- Drawn slowly from 1500 to 4500 at 0.3: -31.2 at 1600, -27.4 at 2200, -34.3 at 2800, -27.4 at 3600. A broad rise of 4 LU, no narrow peak; today's own line moves by 6.5. **The box's ring need not be mended in this window for this row.**

**2. The supercharged V8:** the same from the seat, within 0.7 LU over a floored pull.

**3. HIGH: floored, from the seat, the upper half of the revs goes quiet.** The turbo four:

| rpm | today | v2 | today's two intakes | v2's intake | all the rest |
|---|---|---|---|---|---|
| 2400 | -39.0 | -30.1 | -33.8 | -34.1 | -36.8 |
| 3000 | -30.7 | -28.0 | -29.3 | -33.3 | -33.3 |
| 3400 | -27.0 | **-35.5** | -28.7 | -35.9 | -35.5 |
| 4000 | -27.5 | **-37.5** | -30.2 | -40.7 | -34.7 |
| 5000 | -29.1 | **-41.9** | -29.7 | -44.6 | -39.5 |
| 5600 | -29.0 | **-40.6** | -28.2 | -47.2 | -39.9 |

A floored pull, today to v2 in its last five eighths (LU), and what is left:

| Build | the fall | v2 there |
|---|---|---|
| turbo four | 4 to 12 | -36 to -41 |
| boxer four | 7 to 12 | -37 to -39 |
| kei | 0 to 9 (louder below) | -33 to -40 |
| three | 3 to 5 (louder below) | -34 to -38 |
| rotary | 1 to 5 | -32 to -40 |
| the six other turbo cars | within 2 | as today |
| two unblown fours | | -22 to -33 |

- **Why:** today's air is what a person hears there, 5 to 11 LU over the exhaust: the owner's "overpowered by an air sound". v2 takes it away, rightly, and nothing stands behind it: the exhaust is some 10 LU under an unblown four's. That is the other half of the same report, "the engine sound is much quieter", **and alone the patch makes it worse.** N3 has measured that 5 to 6 dB of that exhaust are lost to a fault of the model.
- **L's table does not show it:** a pull's average is carried by its loud low half (-3.0 there, -2.6 here).
- **From the other places there is no such hole:** the tailpipe within 1 LU, behind and chasing within 3, the engine bay 2 at the top.
- The mouth is not the box's ring's matter here but its slope: above 3000 rpm the 90 Hz box takes the firing tone away, 12 dB an octave. If the seat is still thin on the stack, that is the next thing to look at, not the ring.

**To be heard on the assembled stack:** the four, the boxer, the kei, the three and the rotary, floored, by eighths of the pull, from the seat, beside the two unblown fours.

Probe: `docs/handoffs/probes/verg-dyno-script.cpp.txt`.

## 56. A turbo's exhaust with its mean pressure mended, and the engine over its air

**G's form (iv) by its sound: the engine is heard over its air, the rasp is there, and the V8 is right. With L's one intake voice over it, section 55's hole is closed: the two belong in one push.** MEASURED, 31 Dec 15:03 UTC, Linux, over `1d41b0ad`: today, the law, (iv) (`g-iv-off-scratch`), and (iv) with `l-one-intake-voice-v2`; warm, on the dyno; the exhaust split from the rest by a twin with it silenced; no ear; one run each. LU, K-weighted; bands in dB.

**(a) The builder's twin-turbo six, floored, held at 0.97 of its redline**

| from | | today | (iv) | (iv) with L's |
|---|---|---|---|---|
| the seat | whole | -30.2 | -25.5 | -25.9 |
| | the exhaust over all the rest | **+0.3** | **+10.4** | **+18.0** |
| the tailpipe | whole | -26.1 | -22.1 | -22.1 |
| | under 250 Hz | -30.1 | -23.3 | -23.3 |
| | 2 to 4 kHz; 4 to 8 kHz | -36.0; -40.3 | -37.2; -42.0 | the same |
| the engine bay | the exhaust over the rest | -13.9 | -7.4 | -7.0 |

- **Heard over its air: yes, from the seat.** Today the two are level there; that is the owner's report.
- **The rasp is not lost:** it is 1 to 2 dB down, with the same swing at each firing. But the note under it is 7 dB up, so it stands less in front. *My judgement:* a fuller, rounder engine with its edge still on; a person who liked the thin rasp will hear less of it.

**(b) The V8 of `boost/`, as it opens, the same way**

| | today | the law | (iv) |
|---|---|---|---|
| whole | -9.4 | -12.3 | -9.7 |
| under 250 Hz | -24.6 | -23.6 | -19.1 |
| 2 to 4; 4 to 8 kHz | -17.3; -21.7 | -22.6; -27.3 | -18.8; -23.3 |

- **Right, not harsh.** It is 4 dB brighter than the law and 4.5 dB fuller below as well: the same balance, louder. Against today it is 1.5 dB less bright. The law is the odd one out: it takes 3 LU off the engine at its redline.

**Section 55's five from the seat, floored: the exhaust over all the rest,** through the eighths of the pull to 0.97 of the redline:

| Build | today | (iv) alone | (iv) with L's | the whole with both, today's |
|---|---|---|---|---|
| turbo four | -11 to +6 | -4 to +7 | **0 to +15** | -27 to -32; today -28 to -35 |
| boxer four | -10 to +5 | -5 to +6 | **+5 to +12** | -27 to -33; today -23 to -32 |
| kei | -9 to +1 | -5 to +2 | **-2 to +9** | -30 to -37; today -31 to -37 |
| three | -14 to +1 | -5 to +2 | **-4 to +1** | -28 to -33; today -31 to -34 |
| rotary | -12 to -7 | -6 to -2 | **-1 to +7** | -29 to -35; today -29 to -35 |

- **The turbo four's -36 to -41 over 3200 rpm is now -30 to -32.** L's file alone still has the hole; (iv) alone still has the air in front on these five.
- What stays: the boxer is 1 to 7 LU quieter than today through the pull, as much of what a person hears there today is air; the kei, held at its redline, falls from -30.7 to -37.0; they are still under an unblown four's (-23 to -33).
- **To hear again on the window's own stack,** with N4's and N3's files in it. Not run: the 0.3 pedal, the lift, the idle with both.

## 57. The click at a lift (X-097)

**Is it heard?** *My judgement: at most as one crack among the crackle of a turbo coming off the pedal; not as a click of the program's.* MEASURED, 31 Dec 15:05 UTC, Linux: `turbo-six-mild`, `pull.json`, the three switches on, `sim` d872f13f and 4426ef63, with the upshifts as they are and 62, 87, 112 and 487 ms later; no ear. 4 ms windows, the click against the 80 ms each side:

| Upshifts later by | `sim` | the step, at | dB(A) over the median, over the next loudest | 0.5 to 2 kHz, the same |
|---|---|---|---|---|
| 0 | d872f13f | **0.56, 10.590 s** | +4.0, +0.8 | +7.4, +2.8 |
| 0 | 4426ef63 | no click | | |
| 62 ms | d872f13f | 0.64 | +5.0, +0.1 | +6.7, +1.7 |
| 62 | 4426ef63 | 0.56 | +4.5, +1.8 | +7.5, +2.9 |
| 87 | d872f13f | 0.56 | +5.6, +2.1 | **+8.3, +3.4** |
| 87 | 4426ef63 | 0.67 | +5.1, -0.2 | +7.1, -0.4 |
| 112 | both | 0.51, 0.56 | +2.9 and +4.7, under it | +4.7 and +4.6, +0.6 and -1.2 |
| 487 | both | no click | | |

- **It is there on both, at other timings:** the window did not make it. The step is larger than any in the pull before (0.48 to 0.57 there, 0.62 once).
- **What an ear has to go by is less than the step:** it is as loud as the next loudest 4 ms beside it, within 2 dB(A), and 2 to 4 dB under the loudest of the pull that ended 90 ms before. In the middle band alone it stands out by 3 dB in the worst.
- **The lift is not smooth anyway:** four or five more moments, 4 to 7 dB over their surroundings between 2 and 5 kHz, come in the next 0.3 s on either `sim`.
- **It reads as a turbo's own noise:** one dull crack, strongest from 500 Hz to 2 kHz, where a gate opens. It would read as a fault if it came again and again at one pedal. *So: the cure need not hold a window.* G's pressure in the pipes is said to take it down on the way (N3's trial).

## 58. The eighteen-speed's clutch worked for the driver

**`ie1-truck-hands` `d234373e`: GO on the flat and downhill. MEDIUM: on a climb it can lose every gear for good.** Better than today everywhere, where E alone gives none. MEASURED, 31 Dec 15:59 UTC, Linux, over `44004648` and `ie1-gear-says-v2`, through the application's panel and simulator. As filed: the shell's and the documents' 44 of 44 by day; the interface's green. The whole tier, the nightlies and the application's tree are IE-1's figures.

**Driven rough:** five trucks, 60 s each, by a random hand: *sane*, E over 1450 rpm and Q under 1000, the pedal on and off; *wild*, E, Q, N, the splitter, the range and key 3 every 0.15 to 2 s at any speed.

| | grinds, sane | grinds, wild | neutral, sane | stalls |
|---|---|---|---|---|
| flat | 0 on four; 1 on `truck-15l-six`, coming to a stand | 1 to 3 a run | 7 to 18 % | 0 |
| 5 % down | 0 on all five | 1 (three runs) | 5 to 13 % | 0 |
| **5 % up** | 0, 1, 1, **9, 11** | 3, 7 | 4 to 28 %; **68 and 76 %** | 0 |
| flat, a sound block of 33 ms (40 s) | 0 on four, 1 | 0 to 2 | 8 to 23 % | 0 |

So nothing grinds in ordinary driving on the flat or downhill. What grinds there is a gear asked for within some 0.9 km/h of a stand, or two presses at once; it is a word of 0.1 to 0.9 s and over.

**MEDIUM: rolling back.** `car.speed` is told without its sign (READ, `engine.fm:2776`, `fabsf`), so a truck that rolls BACKWARD is taken for one that rolls forward, and the lever is pushed at a speed that never comes.
- `truck-15l-six`, 5 % up, started in neutral with no brake, then E, W held and E again: no gear in 9 s, 22.6 km/h backward and still gaining. 2 % the same.
- Met by driving, too: a shift takes 0.6 to 2 s in neutral, which a loaded truck in its low gears does not have on 5 %. `truck-15l-six-bobtail` and `diesel-mechanical-classic` lost their way so and stood in neutral for most of the minute, at up to 52 km/h.
- What is said is no help: "Left Shift, or match revs". **The brake to a stand, then E, cures it** (tried, 4 of 4).
- *A cure in this file,* if I judge right: a push refused though the speeds met means the road runs the other way: brake to a stand, then as from one; or at least say "Brake first". The clean one is a signed speed from the simulator, D's.
- Only with the road's Grade set (0 by default), so MEDIUM and not HIGH.

| My break | Fails, by day |
|---|---|
| the dogs met at 12 rad/s; a gear that over-revs taken; the clutch held as the road drags the engine under its idle; the ratios 2 % off | the trucks' two cases, each |
| no look ahead of the lag; a refused push left grinding; the match never given up; the throttle back at once; the driver's own clutch key ignored; the lever not told again of a gear not to be had | none, each: LOW (the day's cases, not the nightlies) |

The first run of the shell's cases had `shell.app.cases.8` red: my last break was still in the program. Built again from the clean tree: 44 of 44. A real sound card, a wheel and a hand: not run. Probe: `docs/handoffs/probes/verg-truck-hands.cpp.txt`.

## 59. The tick in the idle, and the wall that carries the wave on

**Is the tick heard? *My judgement:* three of the four, no; the sharpest, at 29.70 s, at most as a faint dry tick on headphones turned well up. With `s1-wall-carry` `8ec59715` it is gone, and nothing new is heard.** MEASURED, 31 Dec, Linux, S1's recipe on `1d41b0ad` with the patch and without, 4 to 34 s, as the build opens (the tailpipe); no ear.

- **I have S1's four:** the second difference 16.6, 17.5, 18.7 and 28.2e-5 at 4.66, 7.76, 16.93 and 29.70 s; the next sharpest is 11.2. With the patch the sharpest of all is 11.5.
- **Against the idle,** 2 ms windows, the tick over what the idle's own loudest thousandth reaches:

| Band | at 4.66, 7.75, 16.93 s | at 29.70 s |
|---|---|---|
| whole, dB(A) | -0.1 to -2.4 | -2.3 |
| 2 to 5 kHz | -1.4 to -1.7 | -1.8 |
| 5 to 10 kHz | -1.4 to -2.5 | -0.7 |
| 10 to 20 kHz | -1.1 to +0.5 | **+2.4** |

- So it lies under the idle's own firings everywhere but above 10 kHz, where the last stands 2.4 dB over them, at some 25 dB under the idle's whole level.
- **From the engine bay** it is lost: the valves and injectors there are far sharper, 1684e-5.
- With the patch every band at those moments is within the idle's own; the level is the same, -70.5 dB(A).
- It is worth mending for what it is, a step; no person's ear hangs on it. Not tried: a warm engine, another build, a bigger wall (S1's page).

Probe: `docs/handoffs/probes/verg-wall-tick.cpp.txt`.

## 60. A truck's own sounds by the older listener

**`d-truck-sounds-v3` `60529e3e`, by its sound: NO in the Cabin as it stands; Exhaust, Side and Engine: yes; the hiss at the first START is gone.** MEASURED, 31 Dec 17:48 UTC, Linux, `sim` 4cf4e918 (D's sum); warm, 10 s of idle, the three sounds made as D says, each split off by a twin without them; no ear.

**CORRECTED 17:56 UTC: the rows I first asked for Exhaust, Side and Engine were wrong.** I had thought them read at level -50; that write never took (the section's `rev` was not moved), so they were read as shipped, with the output's limiter in them: at the Exhaust the engine alone peaks at 0.84. The Cabin's stand, read again. The table below is as shipped; the rows at the end are at a level that is down (the idle's peak 0.009) The tier and the cases are D's.

**Why D's table and mine part.** D's figures are plain energy. A truck's idle is mostly below 100 Hz, which an ear hardly hears; these sounds are hiss. In dB(A), the loudest tenth of a second over the idle's middle:

| | V8 truck: older, newer | mechanical | truck-15l-six |
|---|---|---|---|
| **Cabin**, grind | **+18.8**, +2.2 | **+18.2**, +9.7 | **+19.5**, +9.8 |
| Cabin, valves | +11.8, +2.9 | +10.5, +8.2 | +12.2, +8.4 |
| Cabin, purge | +19.9, +11.0 | +19.3, +16.9 | +20.3, +16.7 |
| Exhaust, grind | +2.7, +3.6 | +1.7, +2.3 | +2.8, +6.5 |
| Exhaust, purge | +15.9, +21.4 | +14.9, +20.7 | +14.9, +21.5 |
| Side, grind | +10.8, +14.0 | +9.9, +15.0 | +11.4, +17.1 |
| Engine, grind | +11.7, +9.8 | +13.8, +16.9 | +12.9, +11.8 |

**D's two questions, at the wheel:**
1. *The mechanical: is a refused gear heard?* Yes, and far too much: 8.5 dB(A) over the newer listener's.
2. *The V8 truck: too loud?* Yes, by 17.

**No gain between 0.87 and 1.24 answers it: the sound is wrong, not only its level.** By the newer listener the grind reaches the driver through the floor: against its own 200 to 630 Hz it is 14 dB down by 1 kHz, 27 by 2, 38 by 4. By the older it is flat to 4 kHz, with all its hiss, as if the box lay open beside the seat; at 10 to 15 kHz it stands 45 to 57 dB over the idle.

**A cure, tried** (scratch, `listen.fm`, nine lines): in the Cabin the three pass two one-poles at 400 Hz, beside the ones the exhaust and the intake have there, and the row becomes 1.80, 1.10, 1.10:

| Cabin, over the idle | V8 truck | mechanical | truck-15l-six |
|---|---|---|---|
| grind | +8.1 | +9.4 | +10.2 |
| valves | +6.7 | +5.5 | +6.9 |
| purge | +14.2 | +13.8 | +14.6 |

Each within 3.6 dB(A) of the newer listener's but the V8 truck's grind, 5.8 over, which I would keep: by the newer listener it is only just heard there (+2.3), and a refused gear should be. The bands follow the newer's within some 10 dB, where they were up to 50 off.

- **The other three views:** heard as what they are, a grind and not a buzz, in both channels, all plainly over the idle.
- **The rows in dB(A),** at the low level, the mean of the three trucks against the newer listener (grind, valves, purge):

| | v3's | asked by dB(A) |
|---|---|---|
| Exhaust | 0.80, 1.61, 1.61 | **0.76, 1.58, 1.67: as it is** (first said 0.98, 3.1, 3.2: wrong) |
| Rear | 0.65, 0.80, 0.80 | 0.86, 1.17, 1.13 |
| Side | 0.91, 0.99, 0.99 | 1.07, 1.18, 1.25 (first said 1.56, 1.37, 1.23) |
| Engine | 1.05, 0.79, 0.79 | 0.71, 0.62, 0.56 (first said 1.09, 0.66, 0.66) |
| Cabin, with the low-pass | 1.00, 0.145, 0.145 | 1.80, 1.10, 1.10, tried again: within 4 dB(A) of the newer's but the V8 truck's grind, 5.8 over |

- **Straightness** (18:02 UTC; the lead's rule for every reading handed on): twice the source reads +6.02 dB at all five views, by both listeners, on four trucks and for the three sounds, 120 of 120. It holds for the table above and for the floor's row below, not for the first table, which is as shipped.
- **The Cabin through the listener's own floor** (L's word, ruled: a Biquad at 260 Hz, Q 0.8, a copy of `cabEx`): **better than my 400 Hz; take it.** The grind on `truck-15l-six`, dB over the idle in the ear's bands from 200 to 920 Hz: 39, 23, 15, 21, 16, 11, 9 for the newer listener's 39, 25, 17, 19, 12, 12, 6; mine was 4 to 9 too bright from 630 Hz up. It is not too dull: it clears the idle in 10 to 13 bands on the three trucks, the newer's in 9 to 22. **The row with it: 1.80, 1.90, 1.90** (tried).
- **The Exhaust's purge at twice the gain, as shipped** (the lead's question): its peak rises by 0.5 dB(A) only, for the limiter holds it, and it stays over the idle 80 to 140 ms longer (0.9 to 1.1 s for 0.8 to 0.9). Under half of the engine's bands below 920 Hz are left for 60 to 380 ms, where v3 has 40 to 180 and the newer listener 150 to 400. At no moment is the engine gone. So it would do no harm, and it is not asked: **the row stays.**
- **Nothing masks the engine** outside a purge, one second in minutes.
- **The first START with the parking brake off:** on d872f13f, by the newer listener, a hiss of -20 to -39 dB(A) as the key turns; with v3 nothing, 16 of 16.
- The tractor by the older listener is louder still in the Cabin (+24.5 for +8.9); it ships on the newer.

**v4, a scratch form (`d-truck-sounds-v4-scratch` 745a3598, `sim` 7a10c594), 18:22 UTC: yes at all five views.** Twice the source +6.02 dB, 60 of 60. dB(A) over the idle, the older less the newer, V8 truck / mechanical / truck-15l-six:

| | grind | valves | purge |
|---|---|---|---|
| Exhaust | +2.7 / -0.6 / -0.9 | +2.7 / -1.1 / -1.1 | +2.1 / -1.5 / -1.6 |
| Rear | +3.6 / -2.0 / -2.2 | +3.3 / -2.7 / -2.8 | +3.8 / -2.3 / -2.2 |
| Side | +3.3 / -1.9 / -1.7 | +3.3 / -2.1 / -1.9 | +3.3 / -2.1 / -1.6 |
| Engine | +1.9 / -3.4 / +1.1 | +1.6 / -6.4 / +1.1 | +1.4 / -5.1 / +0.7 |
| **Cabin** | +5.0 / -1.6 / -0.1 | +4.1 / -2.6 / -1.1 | +3.8 / -2.7 / -1.4 |

- **The Cabin's grind at 2.00: not too loud on the V8 truck** (*my judgement*). As shipped the whole is 7.9 dB(A) over its idle while the lever is pushed, some 1.3 times as loud by a rough count of loudness; on the mechanical 9.6 and 2.0 times. By the newer listener that truck's was only just heard. Take 2.00.
- The mechanical's valves and purge over the bay are 5 to 6 under the newer's and still 30 and 36 over its idle: nothing is missed.
- **No click as they end at the wheel:** at the grind's end the sharpest step is under those of the grind itself; the floor rings out to nothing before the next sound.
- The engine without them is v3's to the bit at every view, 20 of 20.
- **As filed, `d-truck-sounds-v4` `2ddec866`, 18:55 UTC: GO by its sound.** `sim` c32df4bc, D's sum: one guard and two comments past the scratch form (READ). MEASURED: the same to the bit, both channels, 40 of 40 (four trucks, five views, as shipped and at the low level).

Probe: `docs/handoffs/probes/verg-truck-air.cpp.txt`.

## 61. A model switch flipped as the engine runs

**`heat-switch-keeps` `a320bb6f`, by its sound: (a), the engine's own answer. It may land as a Known. MEDIUM, to follow: from Reference to Lab valves a V12 all but stops, where today it does not.** The sound alone; the code read only for the cause. MEASURED, 31 Dec 20:56 UTC, Linux, over 9c851746 (`sim` 7a8cdeed), warm, idling, each flip at six moments, each way, beside engines that idle by themselves on either model; no ear.

**The first 100 ms: no click.** The sharpest corner, and the loudest 20 ms in dB(A), against the most either idle makes by itself; in the last column when it comes:

| Flip | corner, 0 to 0.1 s | dB(A), 0 to 0.1 s | then |
|---|---|---|---|
| economy four, `ecu`, 0 to 1 | 0.84 to 0.87 four times, 1.34, 1.94 | +5.6 at the most | at 85 and 99 ms, the first firings of the dip; not at the flip |
| economy four, `ecu`, 1 to 0 | 0.58 to 0.99 | +1.3 | up to 8.3 and +13.7 in the flare, 0.1 to 0.4 s |
| V12, `valve`, 0 to 1; 1 to 0 | 0.66 to 1.05; 0.44 to 0.50 | -0.8; +2.1 | 7.5 and +14.6 at 0.4 to 2 s; 2.3 and +6.7 at 0.1 to 0.4 |
| rotary, `valve`, 0 to 1; 1 to 0 | 0.08 to 0.25; 0.63 to 0.98 | -3.7; +0.1 | +3.8; +6.4 |
| for contrast: `fuel`, the four and the V12, each way | 0.63 to 0.91 | +0.2 | 1.07 and +0.2 at the most |
| **today**, the same `ecu`, `fuel` and `valve` flips | up to 6.4 | up to **+12.6** | |

So the thump of today is gone, and what is heard later goes with the revs:

| revs in the 2 s after | the file | today |
|---|---|---|
| economy four, `ecu`, 0 to 1; 1 to 0 | 614 to 866; 729 to **1411** | 628 to 889; 657 to 1416 |
| V12, `valve`, 0 to 1; 1 to 0 | **134** to 1210; 820 to 1094 | 731 to 1052; 796 to 1302 |
| rotary, `valve`, 0 to 1; 1 to 0 | 738 to 894; 564 to 895 | 664 to 1073; 676 to 1019 |
| big block, `valve`, 0 to 1; 1 to 0 | **285** to 878; 604 to 780 | not run |

- **MEDIUM: the V12's stumble.** From 900 to 134 to 166 rpm at every one of the six moments, and a bark 14.6 dB(A) over its idle as it catches. It never stopped for good. A person who flips the valves to compare hears an engine nearly die. *The cause, traced:* the V12 idles at 28 kPa of manifold on the Reference's cams and at 64 on Lab's. The file keeps the 28, the cylinders take almost nothing (volumetric efficiency 0.08) until the plenum has filled, some 0.8 s; `configure()` today comes back near 50.
- **A cure, half tried** (scratch, `remodel()`): at a flip of `valve`, the plenum brought up to 0.6 of the outside's pressure if it stands under it. The big block then dips to 535 for 285, and its bark is +1.4 for +9.4; the V12 dips to 443, but its bark stays (+13.0). So it is the right place and not yet the whole of it.
- **One corner IS tied to the flip:** `ecu` on the twin-turbo V8, 20.5 ms after it at every moment but one, as the fade ends: 1.1 to 1.45 of the idles' own most, 0.9 to 1.4 dB(A) under them. *Judgement:* not heard. LOW.

Not run: in gear, on the dyno (HEAT's figures), the other six switches, two flips at once. Probe: `docs/handoffs/probes/verg-model-flip.cpp.txt`.

## 62. An engine opened over a running one, and a change of quality

**`heat-open-duck` `07fb1036`, by its sound: GO, both.** The sound alone. MEASURED, 31 Dec 21:24 UTC, Linux, through the host, on HEAT's stack over 9c851746 in HEAT's order (form A without its line in `scripts/lint.sh`, which does not apply there; `sim` 5740e62e, `host` ef0d1da5), warm, idling, each at two moments, with the patch and without; as the builds open, from the tailpipe; no ear. The loudest 20 ms in dB(A).

**An opening: a gap, then the new engine at its idle.**

| | without: over the old idle as it stops | after, over the new idle's own most | with: over the old idle | after |
|---|---|---|---|---|
| `first` to the V16 | +23.3 | +6.5 | under it | +0.5 |
| the V6 to the V16 | +20.9 | +5.2 | under it | +0.3 |
| the V16 to the V12 | +15.7 | +7.2 | under it | +0.5 |
| the V16 to `first` | under it | +12.3 | under it | +2.4 |
| the V16 to the economy four | under it | +14.8 | under it | +2.2 |
| the V16 to itself | under it | none | under it | none |

- **Silent** from 20 to 420 ms, 12 of 12, down with no corner over the old idle's own; within 1 dB of the new idle by 0.7 to 1 s, but for `first`, some 3 over it for these five seconds either way.
- *My judgement:* **not a fault.** The engine is another one afterwards, and a breath between the two is what a person expects. What follows is neither a start nor a thump: the new engine is simply there.

**A change of quality: 0.7 s of silence, then the same engine catching.**

| over its idle's own most, after the silence | without | with | its own start by the key |
|---|---|---|---|
| `first`, both ways | +9.5, +11.0 | +2.2, +1.0 | +11.1 |
| the V6, both ways | +19.8, +21.2 | +7.7, +8.4 | +21.2 |
| **the V16, both ways** | +22.7, +27.7 | **+18.2, +24.1** | +26.9 |

- `first` and the V6 catch inside the silence and come up out of it settling, 5 to 6 dB over the idle at 1 s, gone by 1.5.
- **The V16 is heard to start.** It is taken as running at 0.61 s and then fires unevenly: one to four single bangs between 0.82 and 1.5 s, at 18 to 24 dB(A) over its idle, the largest at the full height of its start by the key (peak 0.86). It is that engine's own cough at every start, not a thump of the change: by the key it does the same. A longer silence would hide most of it (1.5 s; not asked: too long a hole for the others).
- *My judgement:* the hole itself is heard, as it is the same engine that goes and comes back; after a press of QUALITY it reads as the change being made, not as a fault.

**By the lead's bounds** (21:27 UTC): the first 100 ms within 1.25 of an idle; the 2 s after no louder than the build's own start by the key. **Held, 36 of 36:** fifteen pairs (quiet over loud and loud over quiet, two two-strokes, a diesel, a truck, a rotary, the V12) and three layouts picked on the V8 (inline four, flat-plane, V12), each at two moments.

- The first 100 ms after the step: a corner of at most 0.66 of the idle's own; the first 100 ms as it comes up again, 0.21. Going down, nothing over 5 kHz stands over the old idle: **the duck's edges are not heard.**
- The 2 s after: at most 1.5 dB(A) over the new idle's own most, but for `first` (+2.4) and the four (+2.2) after the V16; never over the start by the key (the 250 cc two-stroke twin, whose start is as quiet as its idle, meets it to 0.0).
- **A second opening asked at 10, 200, 500 and 650 ms:** one silence where the first is not over; asked in the rise, what is heard of the engine between goes down from the level it has with no click (corner 0.51 of its idle at the most): a short swell of the V12, 3 dB under its idle, and quiet again. The V6 after that comes 2 to 5 dB(A) over its idle and settles, 17 under its start.

LOW, for the V16 alone and its own: its uneven firing after a start. Not run: a drag of an angle, a live device. Probe: `docs/handoffs/probes/verg-open-duck.cpp.txt`.

## 63. `ie3-bank-drag.patch` `75d89375`: a bank or a pin dragged

*31 Dec, on the tip `a586c63c` with H2's six and `ie3-layout-5`; Linux, one machine. The sound: on HEAT's stack with `heat-open-duck`, the fields written as the patch writes them; there `first`-opened, heat warm at the start and free. The code of the kit is VER-F's to read.*

**The rule is right, everywhere a row is dragged. MEASURED:** the 18 layouts with banks, the first and last bank and the first and last pin, dragged with a pointer through the page to 11 places on both sides of the turn, the simulator's own `lay.fire` read back at each, beside a crank whose pins are fixed.

| | |
|---|---|
| Places read | 784: **none** off the real crank's by 0.01 deg |
| Refused | 8 more, each where two cylinders do meet |
| V8 crossplane, 5 deg either way | 85, 90 and 95 apart, as a real one |
| V-twin of 45, 5 deg | 320 and 400, or 310 and 410, by the bank and the way |
| A V8's pin, 5 deg | 85, 90 and 95 |
| One undo; one redo; back to where it began, nothing written | 72, 72 and 72 of 72 |
| Amber, there under 20 deg and nowhere else | 784 of 784 |

The interface's day tier here: 505 of 505. The application's own and the documents' tests: 66 of 66 (run twice; the first run's verdict line was cut off before it was read).

**MEDIUM, to be met before it lands: the old number typed back.** A drag takes the revolution over; a number typed brings none back. So: drag the bank of a V8 from 45 to 30, type 45. **Before this file that was the V8 again; now the crank is refused** and the listed engine runs. MEASURED: 20 of 80 such drags end refused (V6, crossplane V8, V10, the flats, W12, W16) and 4 more as another engine (each V-twin; the uneven V4, firing 90 apart and then 450 of nothing). Undo does bring it back. My judgement: a number typed over a row should carry as a drag does, and only a default, a file and the assistant state it. A number typed without a drag gains as well: 40 typed for 45 fires two 5 deg apart today. It is against the ruling of 19:40, so the lead's.

**MEDIUM, may follow: the pins' own table.** On the page CRANK PIN a cell is dragged up and down too, and nothing goes along. MEASURED, V8: pin 1 or pin 6 dragged up by 11 deg: CYLINDERS 1 AND 6 FIRE 11 DEG APART, where the same pin's row gives 79, 90 and 101. As today, not worse; but the page says a pin dragged carries. (READ: a controller's step in that table goes the same road.)

**LOW: the words come when the hand lets go.** While the button is held neither "Fires" nor the amber shows; the FIRING drawing on the stage does follow. Let go, both are there, the amber in full, the "Fires" line half under the list's top edge at 1280 by 900.

**The sound, for HEAT more than for this file. MEASURED:** the V8 of `ref-12` idling at 705 rpm, its bank taken from 45 to 30 and back, 1.5 deg each 0.1 s:

| | Silent | The loudest tenth over the idle's | Speed after |
|---|---|---|---|
| With the revolution carried | 2.32 s, once | +1.2 dB | 305 to 1370 |
| The angle alone | 2.33 s, once | +0.9 dB | 183 to 1477 |
| The other way, no turn crossed | 2.30 s, once | +1.4 dB | 286 to 1384 |
| One step alone | 0.44 s | +0.2 dB | 458 to 1234 |

So it is one silence, but **not at the turn: at every step, whichever way, for as long as the hand moves.** This file neither makes nor mends it; the glide would. (Raw level, no weighting; no ear.)

**Broken on purpose, seven, mine:** four red. Three fail no test, LOW each, cases only: the amber at 10 deg and not 20; the amber blind where the last to fire and the first are the pair; the card's `setOnMoved` not wired.

Probe: `docs/handoffs/probes/verg-bank-drag.cpp.txt`. Its first reading of the sound was void (the array's index is a separate argument: nothing had been written) and was run again.

**`ie3-bank-drag-2` `9ef4ccc1` and `ie3-pin-table-carry` `bbd9a367`: GO, both.** MEASURED, 1 Jan, on P's 1 to 20 with `ie3-layout-6` (`sim` 9ed65767, unmoved); the kit's part is VER-F's.

- **The old number typed back: 80 of 80 give the build's bytes as they were;** none refused (20 before), none another engine (4 before).
- The 72 drags again: 784 places, none off the real crank; undo, redo and back to the start 72 each; the amber right at each.
- **The pins' table,** every pin of the 18 layouts both ways: dragged a little, dragged far, typed, stepped by a controller, 252 each: none off a real crank's, one undo and one redo each time, 138 of them over the turn; the first number typed back 504 of 504 to the byte.
- The interface's day tier 508 of 508. Seven breaks of mine, the three that failed nothing before among them: 7 red.
- By eye, the table with a pin dragged: right; the FIRING drawing follows. LOW, older than these files: at 1280 by 900 the table's cells cut their figures ("99...", "13...", "31..."), so what a pin stands at cannot be read there; its row has it whole.

## 64. The 2.0 diesel at 110 kW, by its sound

**`n4-diesel-110-kw` `4e7e2013`: GO by its sound. It still sounds like itself, and no step and no tone comes in where the torque starts to fall.** MEASURED, 31 Dec, Linux, over `1d41b0ad` with the turbo window's 17, `n4-gate-stroke` and `n4-four-spring-45` (`sim` f58b3404); heat warm at the start and free; one run each unless said; no ear. LU, K-weighted, as shipped. The tables are not baked for this tree.

**Floored and held, today's then the new**

| | rpm | the whole | the whistle's pitch |
|---|---|---|---|
| the seat | 2500 | -33.7, -33.7 | 2471, 2468 Hz |
| | 3500 | -31.4, -31.2 | 2719, 2643 (half a semitone) |
| | 3900 | -31.4, -31.0 | 3038, 2767 (**1.6 semitones**) |
| the engine bay | 3500; 3900 | -20.2, -20.4; -19.5, -19.5 | |
| the tailpipe | 3500; 3900 | -26.6, -27.0; -24.8, **-26.0** | |

- **The whistle:** lower, as N4 says, and 3 dB softer in the bay at 3500. From the seat it stands 12 to 13 LU under all the rest both ways, in the bay 6 to 10.
- **What does change a little:** drawn up, today's whistle climbs with the last revs (2655 Hz at 3300, 3018 at 3900). The new one all but stands still there (2637, 2734). *My judgement:* a listener who knows the car might miss that last climb in the bay; from the seat hardly.
- **Where the torque falls, 3280 rpm:** drawn through at 150 rpm a second, the largest change in 50 ms between 3000 and 3600 is 0.14 LU from the seat, 0.24 at the tailpipe and 0.31 in the bay; today's are 0.17, 0.28 and 0.32. **No line in the spectrum that was not there, but the whistle at its new pitch.**
- **Through the gears to 4000:** the same within 0.7 LU second by second from the seat; each shift no sharper than today's but for 4 % in the bay and 15 % at the tailpipe (its sharpest corner, one run). It reaches the fourth shift 0.9 s later.

**LOW, a thing found on the way, under the change's own range.** Floored for 6 s at 1200 and drawn up, the seat at 1400 to 1600 comes out one of two ways: as today's, or 1 to 3 LU quieter and smoother (the uneven 2.5th order, as strong as the firing in today's, is gone). Moved by a hundred-thousandth of the bore: today's 9 of 9 the same loud way; **the new one 3 of 9 the quiet way**, the shipped figures among them. Held at 1300 to 1600 the two builds agree within 0.4 LU. Not traced; the quieter way is the nicer. N4 may know it as the loop's.

**Straightness, for the whistle split from the rest:** 6 dB on the level gives 6.00, whole and whistle, from the seat and in the bay, 8 of 8. **At the tailpipe it gives 4.0 to 5.3: that split is void and is not handed on;** its whole figures above are as a listener gets them, through the output's own limit. A first reading of it was void too (I had asked for a level under the field's least).

Probe: `docs/handoffs/probes/verg-diesel-110.cpp.txt`.

**v2, `n4-diesel-110-kw-v2` `3fec63d8` (the vanes' stop 0.23, the A/R 0.67): GO by its sound, and the LOW above is closed.** MEASURED, 1 Jan, on the stack with `n4-outlet-heat` (`sim` 6cbeda86), from the seat unless said.
- **The pull of nine bores** (1200, 150 rpm a second): all nine the quiet, smoother way, within 0.5 LU of each other at every hundred rpm from 1250 to 1750. At 400 rpm a second, three bores: within 0.1, and within 0.4 of today's all the way to 3800.
- The top as v1's: 3500 -31.2, 3900 -31.0, the whistle 2643 and 2766 Hz; the tailpipe at 3900 1.2 LU quieter. Through the gears within 1 LU second by second from the seat, but for the same 1.2 to 1.4 at the tailpipe near 4000.
- **One thing that is new, low down:** held floored at 1000 rpm it is 3 LU quieter from the seat (-34.1 to -37.3; 1.8 louder at the tailpipe), the shaft a quarter slower and 9 N m less. A place nobody stays at; said, not asked for.

## 65. Is a turbo's air too loud, or its engine too quiet?

**The engine is too quiet. The air is not too loud: floored, a turbo car's air is no louder than the same engine's without its turbo on any petrol build, and mostly 2 to 18 LU quieter.** The engine falls further, 13 to 21 LU from the seat on ten of them. On five cars (the turbo four, the boxer, the kei, the three, the rotary) the air is then 9 to 11 LU over the engine. **That is the owner's report, both halves.**

*MEASURED, 1 Jan, Linux, on `ce7e9cf2` (`sim` d872f13f); warm at the start, heat free, on the dyno, one run each; no ear. LU, K-weighted, true levels (automatic level off), as at LEVEL 0 but read 50 dB down, so before the output's limit (a loud truck reads over 0). Each source alone by a twin of the simulator with the others silenced at the mix; the engine's own course the same to the digit in every twin; the parts add to the whole within 58 dB. THE STRAIGHTNESS: 6 dB on the level gives 6.00 from the seat, every build and place read. At the tailpipe it gives less for `v8` and the V8 truck alone, of the ten I tried (the output's limit): their figures there are not handed on.*

**The words.** ENGINE: the exhaust (pipes and their walls) with everything mechanical, a diesel's clatter and the cabin's boom. AIR: the old intake voice (the throttle's pulsing, and its hiss), the compressor's pulsing at its inlet, its rush, its whistle (a supercharger's whine), and the valves. Idle; cruise: 0.3 pedal at 2500 rpm, or 0.6 of the redline on a slow diesel; floored at 0.85 and 0.97 of the redline. **The difference is air less engine: bold where the air is over.**

| from the seat | idle | cruise | floored, 0.85: engine, air, **difference** | 0.97 | its parts over the engine at 0.85: old intake, compressor's pulsing, whistle, rush |
|---|---|---|---|---|---|
| turbo four 2.0 (and `first`, the same engine) | -45 | -8 | -40, -29, **+11** | **+5** | +6, +6, -6, -20 |
| boxer four | -47 | -13 | -39, -28, **+11** | **+7** | +5, +6, -6, -24 |
| kei three | -44 | -4 | -41, -32, **+9** | **+11** | +2, +4, -16, none |
| three 1.0 | -42 | -6 | -41, -32, **+9** | **+9** | +5, +4, -7, -21 |
| turbo rotary | -44 | -3 | -40, -31, **+9** | **+10** | +2, +7, -7, -21 |
| twin-turbo six | -45 | -19 | -34, -40, -6 | **+1** | -12, -15, -12, -25 |
| hot vee V8 | -49 | -20 | -33, -41, -8 | -4 | -12, -26, -11, -25 |
| V6 pickup | -49 | -26 | -33, -43, -11 | -8 | -19, -22, -13, -25 |
| flat-plane V8 3.9 | -60 | -36 | -14, -24, -10 | -11 | -10, none, -25, none |
| rally five | -61 | -38 | -14, -37, -23 | -25 | none, -29, -30, none |
| `boost/turbo-four` | -51 | -19 | -33, -35, -2 | -1 | -3, -7, -11, -25 |
| `boost/twin-turbo-v8` | -50 | -28 | -21, -25, -4 | -12 | -2, -12, -19, none |
| supercharged V8 6.2 | -30 | -22 | -18, -32, -14 | -10 | -19, -26, -18, none |
| `boost/roots-v8` | -24 | -19 | -10, -19, -9 | -8 | -11, -23, -11, none |
| diesel 2.0 | **+4** | **+8** | -34, -34, 0 | 0 | -4, -9, -10, -25 |
| diesel pickup 6.7 | -18 | **+2** | -29, -38, -9 | -7 | -18, -21, -11, -30 |
| tractor 15 L | -17 | -19 | -20, -35, -16 | -10 | -21, none, -18, none |
| marine V12 | -16 | -2 | -6, -32, -26 | -24 | -28, none, none, none |
| mechanical diesel | -34 | -27 | 21, -24, -45 | -40 | none, none, none, none |
| tuned pickup | -32 | -38 | 12, -31, -42 | -43 | none, none, none, none |
| V8 truck | -28 | -29 | 14, -20, -34 | -32 | none, none, none, none |
| `large-diesel` | -26 | -26 | 12, -18, -30 | -27 | -30, none, none, none |
| 15 L truck | -35 | -42 | 18, -24, -43 | -43 | none, none, none, none |

**From the tailpipe the air is never over the engine.** Floored it is 14 LU under on the Roots V8 (its whine), 15 to 23 on the kei, the rotary, the three, the four and the 2.0 diesel, 25 to 57 on the rest. The 2.0 diesel's idle alone is level (0).

**The same engine with its turbo taken off** (`boost.kind` Natural, nothing else), which is the nearest sibling there is:

| floored, 0.85 | engine, seat: unblown to blown | air, seat: unblown to blown | engine, tailpipe |
|---|---|---|---|
| turbo four 2.0 (and `first`, the same engine) | -25 to -40: **-15** | -23 to -29: -6 | -15 to -20: -4 |
| boxer four | -25 to -39: **-14** | -21 to -28: -7 | -15 to -14: +0 |
| kei three | -28 to -41: **-13** | -26 to -32: -6 | -18 to -29: -11 |
| three 1.0 | -27 to -41: **-14** | -26 to -32: -6 | -19 to -22: -3 |
| turbo rotary | -27 to -40: **-13** | -25 to -31: -6 | -10 to -23: -12 |
| twin-turbo six | -14 to -34: **-19** | -25 to -40: -15 | -1 to -20: -20 |
| hot vee V8 | -15 to -33: **-18** | -32 to -41: -8 | -2 to -15: -13 |
| V6 pickup | -17 to -33: **-16** | -44 to -43: +0 | -6 to -11: -5 |
| flat-plane V8 3.9 | 7 to -14: **-21** | -24 to -24: +0 | 18 to 2: -16 |
| rally five | 2 to -14: **-16** | -26 to -37: -11 | 12 to -4: -16 |
| `boost/turbo-four` | -26 to -33: **-7** | -17 to -35: -18 | -6 to -5: +0 |
| `boost/twin-turbo-v8` | -12 to -21: **-10** | -22 to -25: -2 | 6 to 0: -6 |
| supercharged V8 6.2 | -20 to -18: **+2** | -28 to -32: -3 | -7 to -3: +4 |
| `boost/roots-v8` | -12 to -10: **+2** | -22 to -19: +4 | 6 to 9: +3 |
| diesel 2.0 | -23 to -34: **-11** | -28 to -34: -6 | -16 to -19: -3 |
| diesel pickup 6.7 | -9 to -29: **-20** | -27 to -38: -12 | -2 to -11: -9 |
| tractor 15 L | -4 to -20: **-16** | -26 to -35: -9 | 2 to -11: -13 |

Shipped unblown engines, from the seat:

| | cruise | 0.85: engine, air, difference |
|---|---|---|
| economy four | -12 | -25, -28, -3 |
| twin-cam four 1.8 | -11 | -32, -20, +12 |
| unblown rotary | -35 | -6, -29, -23 |
| straight six 3.2 | -33 | 3, -14, -17 |
| V6 3.5 | -37 | -18, -40, -22 |
| four-cam V8 | -25 | -15, -37, -22 |
| flat-plane V8 4.5 | -26 | 8, -27, -34 |
| 7.0 V8 | -46 | 8, -37, -45 |

- **A small four without a turbo has its air in front at the top as well** (the twin-cam four by 12). The difference from a turbo four is the level of the engine: -25 and -32 there, -40 here.

**How the air moves with boost** (from the seat, floored, drawn up; the air's level, and over the engine):
- The turbo four: 2206 rpm, ratio 2.22: -35, +5; 3178 rpm, ratio 2.25: -28, +7; 4166 rpm, ratio 2.29: -30, +5; 5087 rpm, ratio 2.16: -29, +12; 5536 rpm, ratio 2.09: -28, +13.
- The boxer: 2337 rpm, ratio 1.10: -29, -5; 3326 rpm, ratio 1.32: -24, +4; 4273 rpm, ratio 2.07: -28, +5; 5231 rpm, ratio 2.08: -27, +11; 5715 rpm, ratio 2.11: -27, +11.
- The three: 2251 rpm, ratio 1.18: -37, -3; 3067 rpm, ratio 1.46: -33, +4; 3957 rpm, ratio 2.09: -30, +14; 4898 rpm, ratio 2.07: -31, +11; 5352 rpm, ratio 2.07: -31, +10.
- The rotary: 2682 rpm, ratio 1.75: -33, +4; 3757 rpm, ratio 1.80: -38, +1; 4851 rpm, ratio 1.64: -32, +9; 5972 rpm, ratio 1.69: -31, +10; 6536 rpm, ratio 1.71: -31, +9.
- The six: 2374 rpm, ratio 2.04: -42, -12; 3304 rpm, ratio 2.05: -38, -10; 4255 rpm, ratio 2.07: -38, -6; 5230 rpm, ratio 2.09: -44, -12; 5719 rpm, ratio 2.11: -42, -8.
- The hot vee: 2282 rpm, ratio 1.29: -36, -9; 3236 rpm, ratio 2.29: -40, -8; 4143 rpm, ratio 2.30: -40, -6; 5086 rpm, ratio 2.33: -42, -8; 5544 rpm, ratio 2.33: -43, -10.
- **In words: the air hardly moves with boost,** within 5 LU on the boxer as its pressure ratio comes from 1.1 to 2.1. **The engine does: it falls 13 LU over the same pull.** The air comes to the front because the engine leaves it.

**What an owner hears as "an air sound over the engine" (*judgement*, from the figures):**
- **On the fours, the boxer, the kei, the three and the rotary: the intake's roar.** The old voice and the compressor's pulsing, the same note played twice and adding up (L's find). It is a low tone at the firing's own frequency: some three quarters or more of the air's dB(A) lies under 500 Hz. The whistle stands 6 to 16 LU under the engine on them, and the rush 20.
- **On the six, the hot vee and the V6: the whistle,** if anything: over half the air's dB(A) is above 1500 Hz. It is 11 to 13 LU under the engine.
- **Not the blow-off.** At its loudest tenth after the lift it is under the engine on every car: the four -10; the boxer -12; the three -19; the rotary -19; the six -13; the hot vee -13; the V6 -15; the kei -26.

**What it means for the choice (*judgement*):**
1. **Turning the air down mends the balance and not the complaint.** To stand 6 LU under the engine it would come down by 15 to 17 on those five, and what is left is an engine at -40, where the same engine unblown is at -25 to -28.
2. **L's one intake voice** takes away the doubled half of the roar. It is right, and alone it leaves those five cars quieter still (section 55).
3. **The level to raise is the exhaust's** (corrected in section 66: from the seat, not everywhere). READ: the listener already brings every layout to one loudness (`listen.fm`, `loudnessOf`), by its firing alone; **it does not know of a turbine.** A turbo engine's exhaust could be brought up there by a fixed figure, in the listener and not in the pipes' physics, so nothing of the engine's running moves. How much of these 13 to 21 LU a real turbine takes I have not measured, and N3 has part of it: the owner's choice is how far to go back.
4. At the tailpipe the same fall is 0 to 19 LU: a figure fitted from the seat will be too much there on the fours and the boxer. It wants trying at both places.

**Not shown:** the car moving (no tyres, no wind), other cameras, L's file or the turbo window under it, the tables' next bake.

Probe: `docs/handoffs/probes/verg-air-over-engine.cpp.txt`, with the twins' maker.

## 66. The same on the turbo window's stack, with L's one intake voice, and with a cleaner

**(a) The stack alone makes the engine 3 to 7 LU louder from the seat on four of these seven cars (the four, the rotary, the six, the hot vee) and does nothing for the boxer, the kei and the three.** On all five small ones the air still leads, floored over 3400 rpm, by 4 to 9.
**(b) `l-one-intake-voice-v2` on THIS stack: still NO alone.** The air no longer leads on the four and the boxer, and by less on the rest. But from the seat the four falls 3 to 11 LU under today's from the third eighth of a pull up, the boxer 6 to 17 in every eighth, the kei up to 11 at the top. The stack's exhaust does not carry it. It is right for the six, the hot vee and the rotary (never more than 3 under today's).
**(c) With the air 10 dB further down the engine leads everywhere, by 6 to 31, and the cars are quieter again.** The balance is mended and the other half of the owner's words is not.

*MEASURED, 1 Jan, Linux: `1d41b0ad` with N4's 17, `n4-gate-stroke`, `n4-four-spring-45` (`sim` f58b3404), and with L's v2 `405554e0` on it, plain; today beside them is `ce7e9cf2`. All else as in section 65; the parts add to the whole within 87 dB. (c) is arithmetic on the split: every air voice 10 dB down alike. The pull is 10 s from 0.3 to 0.97 of the redline. `n4-outlet-heat` is not under it.* Each cell: engine, air: the difference; the whole.

Floored, from 3400 rpm to 0.97 of the redline:

**From the seat**

| | today (`ce7e9cf2`) | (a) the stack | (b) with L's v2 | (c) and the air 10 dB down | (a), (b) at the cruise | (a), (b) idle |
|---|---|---|---|---|---|---|
| turbo four | -38, -30: **+8**; -29 | -34, -29: **+4**; -26 | -34, -41: -7; -36 | -34, -51: -17; -34 | -8; -27, -3; -35 | -49, -52 |
| boxer four | -35, -27: **+7**; -26 | -35, -27: **+8**; -26 | -35, -38: -3; -38 | -35, -48: -13; -36 | -12; -26, -14; -27 | -47, -50 |
| kei | -40, -32: **+8**; -33 | -41, -32: **+9**; -33 | -41, -40: **+2**; -35 | -41, -50: -8; -39 | -3; -34, -2; -32 | -44, -47 |
| three 1.0 | -42, -31: **+11**; -32 | -41, -31: **+9**; -32 | -41, -37: **+4**; -34 | -41, -47: -6; -38 | -6; -33, -5; -30 | -42, -45 |
| turbo rotary | -40, -32: **+8**; -32 | -36, -32: **+4**; -31 | -36, -34: **+2**; -32 | -36, -44: -8; -36 | -2; -31, -4; -38 | -45, -48 |
| twin-turbo six | -32, -38: -6; -32 | -25, -40: -15; -25 | -25, -46: -21; -25 | -25, -56: -31; -25 | -18; -21, -21; -20 | -50, -53 |
| hot vee | -33, -40: -7; -32 | -28, -39: -12; -27 | -28, -44: -16; -28 | -28, -54: -26; -28 | -14; -23, -15; -24 | -54, -57 |

**In the engine bay**

| | today (`ce7e9cf2`) | (a) the stack | (b) with L's v2 | (c) and the air 10 dB down | (a), (b) at the cruise | (a), (b) idle |
|---|---|---|---|---|---|---|
| turbo four | -31, -23: **+8**; -22 | -25, -22: **+2**; -20 | -25, -26: -2; -22 | -25, -36: -12; -24 | +6; -22, +9; -19 | -30, -32 |
| boxer four | -31, -24: **+8**; -23 | -31, -24: **+8**; -23 | -31, -27: **+4**; -25 | -31, -37: -6; -30 | +0; -33, +5; -30 | -27, -29 |
| kei | -31, -27: **+4**; -26 | -32, -27: **+5**; -26 | -32, -29: **+3**; -28 | -32, -39: -7; -32 | +3; -34, +7; -30 | -27, -30 |
| three 1.0 | -30, -23: **+7**; -22 | -30, -23: **+7**; -22 | -30, -25: **+5**; -25 | -30, -35: -5; -30 | -0; -31, +5; -28 | -27, -28 |
| turbo rotary | -21, -23: -2; -20 | -19, -22: -3; -19 | -19, -23: -4; -18 | -19, -33: -14; -19 | -1; -23, -3; -24 | -27, -27 |
| twin-turbo six | -32, -26: **+5**; -25 | -25, -26: -1; -23 | -25, -27: -2; -23 | -25, -37: -12; -24 | -3; -28, -3; -32 | -33, -34 |
| hot vee | -32, -26: **+6**; -25 | -25, -24: **+1**; -21 | -25, -25: +0; -22 | -25, -35: -10; -24 | +1; -25, +2; -24 | -32, -32 |

**At the tailpipe**

| | today (`ce7e9cf2`) | (a) the stack | (b) with L's v2 | (c) and the air 10 dB down | (a), (b) at the cruise | (a), (b) idle |
|---|---|---|---|---|---|---|
| turbo four | -21, -41: -20; -21 | -14, -40: -26; -14 | -14, -45: -31; -14 | -14, -55: -41; -14 | -24; -19, -26; -19 | -67, -73 |
| boxer four | -16, -39: -23; -16 | -16, -39: -23; -16 | -16, -47: -32; -16 | -16, -57: -42; -16 | -32; -19, -38; -20 | -66, -74 |
| kei | -30, -44: -14; -30 | -31, -44: -13; -30 | -31, -53: -22; -31 | -31, -63: -32; -31 | -18; -33, -25; -32 | -59, -67 |
| three 1.0 | -23, -42: -19; -23 | -23, -42: -19; -23 | -23, -46: -23; -23 | -23, -56: -33; -23 | -21; -29, -27; -29 | -54, -61 |
| turbo rotary | -24, -43: -18; -24 | -24, -42: -18; -24 | -24, -46: -22; -24 | -24, -56: -32; -24 | -18; -28, -26; -28 | -61, -64 |
| twin-turbo six | -22, -45: -24; -22 | -12, -45: -33; -12 | -12, -46: -34; -12 | -12, -56: -44; -12 | -33; -14, -38; -14 | -66, -72 |
| hot vee | -17, -45: -28; -17 | -8, -43: -36; -8 | -8, -44: -36; -8 | -8, -54: -46; -8 | -30; -15, -34; -15 | -70, -73 |

| seat, the whole by eighths, less today's | (a) the stack | (b) with L's v2 | (c) and 10 dB down |
|---|---|---|---|
| turbo four | +8 +5 +3 +3 +3 +3 +2 +3 | +9 +5 -8 -6 -6 -10 -11 -3: **-11** at worst | +6 +3 -5 -4 -4 -8 -10 -3 |
| boxer four | -1 -1 -0 +0 +0 +0 +0 +0 | -10 -17 -15 -12 -12 -12 -11 -6: **-17** at worst | -7 -11 -12 -9 -11 -12 -11 -7 |
| kei | -0 +1 +0 +0 +0 -0 -0 -1 | +3 +7 +2 +0 -2 -5 -8 -11: **-11** at worst | -0 +2 -4 -3 -5 -8 -10 -13 |
| three 1.0 | +0 +0 -0 -1 -1 -1 -0 -0 | +2 +5 +4 -0 -3 -3 -3 -4: **-4** at worst | -1 +1 -1 -6 -8 -7 -6 -6 |
| turbo rotary | +2 +1 +4 +1 +1 +1 +0 -0 | +1 +0 +3 -3 +0 +1 +0 -1: **-3** at worst | +0 -0 +2 -4 -5 -5 -6 -6 |
| twin-turbo six | +8 +6 +8 +8 +8 +6 +6 +5 | +9 +6 +8 +9 +9 +6 +5 +4: **+4** at worst | +9 +6 +8 +9 +9 +6 +5 +4 |
| hot vee | +9 +6 +5 +7 +5 +5 +5 +4 | +8 +7 +4 +6 +5 +5 +5 +4: **+4** at worst | +7 +7 +4 +6 +5 +5 +5 +3 |

**The airs one by one,** the stack, floored over 3400, LU: the old intake voice, the compressor's pulsing, the whistle, the rush.

| | seat, as it is | engine bay, as it is | seat with L's: pulsing, whistle, rush |
|---|---|---|---|
| turbo four | -35, -34, -46, -61 | -25, -28, -28, -36 | -42, -46, -61 |
| boxer four | -35, -32, -45, -63 | -24, -26, -31, -38 | -39, -45, -63 |
| kei | -39, -37, -54, -70 | -29, -30, -36, -48 | -40, -54, -70 |
| three 1.0 | -36, -37, -48, -62 | -26, -30, -29, -37 | -37, -48, -62 |
| turbo rotary | -37, -34, -48, -62 | -26, -26, -30, -36 | -35, -48, -62 |
| twin-turbo six | -46, -46, -46, -60 | -35, -38, -28, -34 | -62, -46, -60 |
| hot vee | -43, -52, -44, -56 | -32, -43, -26, -31 | -60, -44, -56 |

- **IE-X's (a): the rush and the pulsing apart.** The rush is 25 to 33 LU under the pulsing from the seat on the small cars; what N1 called the inlet is the pulsing. In the bay it is 7 to 18 under.
- **IE-X's (c) holds:** the pulsing in the seat; in the bay the pulsing and the old voice on the small cars, the whistle on the six and the hot vee.
- **The boxer's fall with L's file is partly two waves against each other:** the engine alone reads -35 and the whole -38. The box turns the pulsing's phase, and it takes from the exhaust's note what it used to add.
- **N3's section 10 holds on `ce7e9cf2` and on the stack:** dB(A), the airs over the exhaust at 3000 and 5000 rpm: +9 and +10 then, +7 and +12 here in LU by eighths; on the stack +4 and +7 then, +3 and +8 here. New here: the other six cars, the bay and the tailpipe, the parts apart, and the same engines with no turbo.

**What is missing is the engine** (*judgement*). From the seat, floored, on the stack against the same engine with no turbo (section 65, at 0.85): the four -34 for -25, the boxer -35 for -25, the kei -41 for -28, the three -41 for -27, the rotary -36 for -27, the six -25 for -14, the hot vee -28 for -15. **It is 9 to 14 LU short on all seven, much the same figure.** Not all of it is owed: by N3 (`n3-turbine-loss.md`, 12), a real turbo takes some 3 to 10 dB(A), so some 4 to 8 is the honest aim, by the turbine's loss itself and not by a gain in the listener (ruled, 1 Jan, 01:47). (The two readings differ a little: from 3400 rpm up here, 0.85 there.) **At the tailpipe the shortfall is not one figure:** none on the four and the boxer, 4 on the three, 6 on the hot vee, 11 to 14 on the six, the kei and the rotary. So one lift of the exhaust for every camera does not fit, as section 65's point 3 had it: what fits all seven is the seat's path.

**So for the ruling:** L's file is right and must not go alone. It can go when something brings the seat's engine up in the same push, or for the six, the vee and the rotary at once if a gate by build were wanted (I would not).

## 67. `n4-outlet-heat` `bccda863`: the overrun, by its sound

**GO. The flat-plane's overrun now sounds like an engine; before it was the odd one.** MEASURED, 1 Jan, Linux, warm, as shipped levels, with (`sim` 6cbeda86) and without it on the stack, and today's; idle, four blips, the pedal off from full load at 2500 and 4500 with the dyno holding; the tailpipe (three runs, the bore nudged by 2e-5: the same within 0.1), the seat and the bay; no ear.

How like one cycle is to the next on the overrun (1: the same each time), at the tailpipe:

| | 2500 | 4500 | idle |
|---|---|---|---|
| flat-plane twin turbo, today | 0.88 | 0.91 | 0.90 |
| on the stack without the file | 0.88 | 0.88 | 0.93 |
| **with it** | **0.99** | **0.99** | 0.99 |
| its unblown sister, `flat-plane-v8-45` | 0.99 | 0.98 | 0.96 |
| the four-cam V8, the hot vee, the six | 0.99 to 1.00 | 0.98 to 1.00 | 0.99 to 1.00 |

- **Too even? No: as even as every other engine here,** its unblown sister among them. What went was a flutter that belonged to no engine.
- **Louder at 4500, at the tailpipe alone:** -12.2 to -10.1 LU; against today's (-10.5) 0.4. From the seat the same (-11.6, -11.6).
- **Its loudest sample:** blips 0.70 (the output's limit) to 0.55; a lift at 2500, 0.70 to 0.53. N4's figures hold.
- **The rotary:** as it was within 0.7 LU; its overrun at 4500 steadier (0.85 to 1.00).
- Older, and not this file's: on the overrun at 4500 the flat-plane is louder at the tailpipe than at full load, by 4 LU (today by 5); its sister is level.

Probes: `verg-air-over-engine.cpp.txt` (its second form) and `verg-overrun-even.cpp.txt`.

## 68. `ie3-stage-sides` `4ac1830d`: one event of a hand writes one side

**GO.** One test file, no other line. MEASURED, 1 Jan, on the window to 20c (`102f1dec`): green in 19 s, and it meets what the page's table says: 39 kinds of step, on three of the four stages (ENGINE's own has no hand that writes). Three breaks of mine: a free intake valve's peak that moves the exhaust's opening too, red; the second stage's intake centreline that takes the exhaust's along, red; **a handle set to its default that moves the other side's centreline: green. LOW:** the walk drags; a handle's default (`HandleValue::toDefault`, its own code) is not asked. READ: a key's step and a typed number go through the drag's own `set`. A line for the default would close it; it need not hold the file.

**`ie3-stage-sides-2` `97dab062`: GO, the LOW closed.** MEASURED on section 69's tree: green in 21 s; the three breaks above and a fourth (a free valve's middle that moves the other side) 4 red.

## 69. `h2-opened-parts-v2` `2f828e73`: the hands, and the sound of an opening

**GO, by what a person does and hears. No hand freezes the engine, and none stops it that did not before.** MEASURED, 1 Jan, Linux, on P's window to 20c with `d-signed-speed` and `s1-wall-carry` (`sim` 9c8a8303), beside the same without this file (`sim` a4aa026b); warm at the start, heat free; no ear.

**1. Every handle of ENGINE's and VALVES' stages, the pilots' and VALVES' own, on an engine that idles,** the document followed into the simulator 60 times a second: a four-cam V8, a pushrod V8, the two-stroke `mx125`, the 2.0 diesel, `first`, and a four-cam with free valves. Each handle dragged at 2 px a frame, at 33 px a frame (2000 px a second), flung 260 px in one frame, flung after half a second's rest in mid-drag, typed a tenth and two fifths larger, stepped by a controller, by its coarse step, and set to its default: **575 hands.**

| | with the file | without |
|---|---|---|
| The crank held for a whole drag (v1's fault) | **none**; at most 0.35 s, and only at an opening | |
| Hands that stop the engine | 51 | 53, the same 51 among them |
| Seen as an opening | 99: 26 flung, 35 flung after a rest, 13 typed, 10 coarse steps, 10 fast, 5 slow | |

- **The 51 are not the law's:** the engine cannot breathe with what the hand left it (an exhaust valve drawn to its least, a free valve that never opens, a diesel's compression gone). None of them but one, a diesel's bore thrown about, was seen as an opening. Twice the file saves one: a V8's bore at speed, the diesel's after a rest.
- Cams dragged slow or fast, or stepped: never an opening, on any of the six. VER3's HIGH is gone.
- **LOW 1: the bore's own handle does open.** At 2 px a frame, an unhurried hand, its first write is an opening on all five four-strokes: a pixel is a millimetre there and a drag takes hold at 3, so the bore leaps from 82.5 to 87 in the first frame, 11 % of the size. The crank is held once, 0.3 s, at the start of each such drag. H2's page has "none is an opening". A slower hand passes; the stroke's does it only when fast.
- **Older, both trees:** an engine choked so stands at 0 rpm and its state still says running (2).

**2. The sound across an opening, no duck in it: what HEAT's is judged against.** 13 builds and five sets of cams opened over an idling engine, three moments each.

- **Another's cams: no tick** (0.6 to 1.0 of the idle's own sharpest), the loudest 20 ms 0 to 3 dB over the idle before and never over the new engine's own but by 1. `early-intake-closing` to `race`, which fell to 38 rpm, falls to 262 at the least.
- **Another engine: as without the file,** tick and loudness both. The tick is 0.1 to 4 times the old idle's most, but 6 to 14 where a four gives way to a rotary or a boxer, and **80 to 260 where the old one idles very smoothly (`first` to the V6 or the diesel, the four-cam to the flat-plane V8)**. The loudest 20 ms: up to 11 dB over the new engine's own idle. No silence longer than 0.04 s.
- The flat-plane V8 comes in at 994 rpm where it fell to 700; the boxer 784 for 750; the kei 817 for 750.

**3. A bore typed a tenth larger or smaller, at once** (15 builds):

- **LOW 2: it holds the crank for 0.18 to 0.36 s, not some 0.14:** four turns of the idle at the least, two and two (0.10 on the `mx125`). With the pedal put down in the same moment the engine reaches twice its idle **0.13 to 0.28 s later** than without the file, but the small single.
- **On the tach, the pedal up: not seen as a stop;** a needle that wanders by 10 rpm stands. What is seen is after it: `first` and the kei run up by 135 to 190 rpm and back, the four-cam and the hot vee by 85 to 135, where without the file they hardly move (5 to 40). Heard as a small flare: the kei 5 to 6 dB for 1 or less; the others within 3.
- A bore a twenty-fifth larger: the same as without the file, to the rpm.

**4. Steps against the law, in one write,** on `first`, two V8s, the diesel and the rotary: both centrelines by 2 degrees: nothing; by 4: an opening; both with the dial, both durations by 40, one side with the dial: openings; one duration by 59: none, by 61: one. All as the page says, and none stops an engine.

- **LOW 3: the rotary is held too,** 0.29 s, by cams it does not have: `stepIs` reads the valves' fields whatever the engine is.

*My advice:* let it land. LOW 1 and 2 go away together when the document says a gesture is open (H2's own open point).

Not run: the nights, the tier (H2's: 1151 of 1152), a pedal down in the 0.3 s of a dragged bore, the page on a live device, macOS, Windows; breaks of the code itself (VER3). Probes: `verg-hands.cpp.txt`, `verg-open-parts.cpp.txt`.

## 70. `heat-switch-keeps-v2` `94c04a54`: a model switch flipped, heard again

**GO by its sound: 26 of 26 flips inside the lead's bound, and quieter than today at every one.** The V12's stumble is gone. MEASURED, 1 Jan, Linux, over `h2-opened-parts-v2` on section 69's tree (`sim` eec59fbe for HEAT's 283084f0: the wall and `d-signed-speed` lie under mine), beside the same without the file; 13 pairs of a build and a switch, each way, six moments each, warm, idling; no ear. Each: the lowest speed in the 2 s after; the loudest tenth of a second, dB(A) over either idle's own; the sharpest corner of the first 100 ms against the idles' own.

| Flip | with the file | without |
|---|---|---|
| V12, `valve`, 0 to 1; 1 to 0 (idle 900) | **848**, -0.7, 1.1; 839, +3.2, 0.6 | 728, +0.7, 1.6; 798, +11.1, 5.2 |
| big block, `valve` (650) | **577**, +0.5, 0.9; 602, +5.6, 0.5 | 516, +7.9, 2.4; 540, +14.8, 10 |
| rotary, `valve` (800) | 736, +4.0, 0.4; 704, +5.6, 1.3 | 665, +10.2, 1.3; 680, +10.0, 0.5 |
| economy four, `ecu` (850; 750) | 722, +1.6, 1.0; 731, -0.2, 0.8 | 627, +9.1, 5.2; 657 and up to 1408, +15.1, 4.0 |
| hot vee, `ecu` (700; 650) | 642, +0.2, 0.7; 644, -0.7, 0.7 | 504, +1.6, 3.0; 567, +3.9, 2.8 |
| the six and the flat-plane, `valve` | 614 of 650 and 878 of 900, +3.2 and +0.4 at the most | 527, 829; +9.6, +4.4 |
| boxer and turbo four, `exhaust`; the four, `boost`; the economy four, `fuel`; the six, `car`; the rotary, `intake` | 642 of 780 at the least, +1.5 at the most, 0.9 | 5.5 to 12 dB(A) over at their most, corners up to 12 |

- **v1's faults, each looked for:** the V12 at 134 rpm: 839 now; the big block at 285: 577; the four's flare to 1411 as the ECU is given back: 862 at the most; the click at `exhaust.model` on turbo builds: a corner of 0.8 of the idle's own where without the file it is 7 to 12.
- **What is still heard over 3 dB(A), and is half of today's or less:** the rotary's cams each way (+4.0, +5.6), the big block's given back (+5.6), the V12's and the six's given back (+3.2).
- The silence at the flip is 4 to 27 ms, as today's (9 to 22); with the 10 ms more on the boxer's `exhaust` 27 for 22. *My judgement: a dropped beat, not a hole.*
- My old LOW (the hot vee's `ecu` at 20.5 ms) is now under the idle's own.
- `exhaust.model` on a build with the boost machine, and `car.model` on the bench, play the same engine either way, so those flips show the making again alone.

Not run: a flip under way with the pedal down or in gear, the page's own switch on a live device. Probe: `verg-model-flip.cpp.txt`.

## 71. L's page on the Driver's camera, and what my seat tables carry

**The measure is sound for what it says: how much a build's sum at the seat hangs on phases. And my "engine 13 to 21 LU under its unblown self" does not hang on them: it is a loss of power, within 0.7 LU on nine of the ten builds** (the 1.0 three falls by 1.0 to 1.6 more in power than is heard). WORKED OUT, 1 Jan, from section 65's own readings (each source had been played alone), on `ce7e9cf2`; nothing played anew.

| floored, seat, 0.85 (0.97) | the engine's fall as heard | by its sources' powers | the whole against engine and air's powers: blown | unblown |
|---|---|---|---|---|
| turbo four (Try first) | -15.3 (-14.0) | -14.7 (-14.7) | -1.6 (-5.1) | -11.2 (-6.7) |
| boxer four | -13.6 (-13.1) | -13.2 (-13.7) | -0.6 (-2.9) | -4.2 (-4.6) |
| kei | -13.1 (-14.2) | -13.0 (-13.6) | +0.0 (+1.2) | -0.1 (+2.3) |
| three 1.0 | -13.8 (-15.7) | -15.4 (-16.7) | -1.6 (-1.9) | -6.2 (-2.2) |
| turbo rotary | -12.7 (-12.3) | -12.5 (-12.4) | -0.4 (-0.1) | +1.6 (+1.3) |
| twin-turbo six | -19.0 (-20.2) | -19.2 (-20.1) | +1.4 (+1.2) | +1.2 (+1.1) |
| hot vee | -18.0 (-17.2) | -18.0 (-16.9) | -0.2 (-0.3) | +0.1 (-0.0) |
| V6 pickup | -16.0 (-16.8) | -16.0 (-16.8) | -0.8 (+0.9) | -0.0 (+1.0) |
| flat-plane V8 3.9 | -20.8 (-21.2) | -20.9 (-21.1) | +1.1 (-0.4) | +0.1 (-0.0) |
| rally five | -15.5 (-15.0) | -15.5 (-15.1) | -0.2 (-0.4) | -0.3 (-0.4) |

- **Why the fall is safe.** "Engine" is the exhaust's render and the mechanical one's. The exhaust alone is one source through one fixed path to each ear. Whatever that path cancels, it cancels alike with a turbo and without at the same speed: the fall in each band is the source's own. Only the weights between bands are the seat's, and there is the other half of L's find: the seat hears the low band alone.
- **What is not safe is the WHOLE at the seat, and most of all on the unblown fours:** the turbo four with its turbo off stands 11 LU under its powers at 0.85 (the exhaust and the intake against each other), the three 6, the boxer 4. So "the whole, blown against unblown" must not be used on them. I have used it nowhere, but the eighths of section 66 are the whole.
- **So section 66's (b), read again by powers** (engine and air added as powers, each eighth against today's), the worst eighth: four **-9**, boxer **-10** (heard -17), kei **-11**, three **-7** (heard -4), rotary **-5** (heard -3), six +4, hot vee +3. **The NO on L's v2 stands without a phase in it, on five builds and not four.** The boxer's share that is a cancellation is 7 LU of its 17.

**On L's measure itself:**
- **Powers are the right yardstick for "how coherent", and not for "how loud it ought to be":** L says so too, and I agree with the three refusals in section (3). A real seat does sum with phases under some 250 Hz.
- **It is a least figure.** The six groups hide what cancels inside each: two tailpipes, three ways through the body, two ears. Whether the floor and the firewall's ways of one exhaust cancel at the seat is not asked, and it bears on the same question.
- **Bands are counted without their weight.** At a held speed a third octave under 250 Hz holds one tone or none, so a deep band may be one nobody hears. The LU column is the one to judge by: 21 of 33 within 2.
- **Three held speeds catch a null where a pull passes through it.** On my seven builds' pulls (`ce7e9cf2`, by eighths) the whole stands -5 to +3 from its powers, and -2 to +1 as each pull's mean.
- **The sign** (READ, `boost/sound.fm` and `exhaust/ends.fm`: both as L says): inflow and outflow do radiate opposite signs, so one of the two is wrong as it stands. N1's card.

**What to judge G's and N4's mends by:** the exhaust ALONE, at the tailpipe by bands and at the seat in LU, with the turbo and without (the table's second column). Not the whole at the seat, until the sign and the cabin are settled.

## 72. `heat-open-duck-v2` `60d38334`: the same silence, heard on the new base

**GO by its sound: it is v1's.** READ: its lines against v1's: what is new counts and explains (`madeHeard`), and nothing of it touches the level. MEASURED, 1 Jan, Linux, through the host, over `heat-switch-keeps-v2` and `h2-opened-parts-v2` (`sim` eec59fbe), warm, idling; no ear.

| | |
|---|---|
| Section 62's 36 openings and picks again | silent 20 to 420 ms each; the first 100 ms after the step at most **0.81** of the old idle's corner, the first 100 ms as it comes up at most **0.31** of the new one's. The bound is 1.25 |
| The 2 s after | at most 2.3 dB(A) over the new idle's own, never over the engine's own start by the key |
| Section 69's 13 builds and five sets of cams, three moments each | silent 20 to 420 ms (to 435 on the kei); going down 0.7 of the old idle's tick at most; coming up 1.08 of the new one's, and the loudest 20 ms at most +2.2 dB over its idle. **Without the duck: ticks to 260 times, and up to +11** |
| A second opening at 10 to 650 ms | as v1: one silence, or a quiet swell between two |
| A change of quality | 0.7 s silent; the V16 still catches loud after it (+26 dB(A) over its idle at the most), as v1 |
| `madeHeard`, the new telltale | 0 in all 76 runs of the second row's list |

- **The engines beneath keep H2's gain:** the flat-plane V8 comes in at 994 rpm, the boxer at 783, the kei at 816.
- *For whoever weighs it:* another's cams make no tick without the duck (section 69), and get 0.4 s of silence with it. It is one law for all openings, and I would leave it. A bore typed a tenth larger is an opening to the engine and not to the duck: nothing is silent, and the kei's flare after it (+5.7 dB) is heard.

Not run: a live device, the page's own picks (IE-3's control), the nights. Probes: `verg-open-duck.cpp.txt`, `verg-open-parts.cpp.txt`.

## 73. `heat-angle-glide` `e0ea07d6`: a pin or a bank dragged while the engine runs

**GO WITH, two before it lands.** What it is for is there: under a slow hand the engine goes on, is heard, and keeps its speed. MEASURED unless marked, 1 Jan, Linux: ENGINE's page dragged with a real pointer, its build attached to a real host that plays, warm (heat FREE), idling at 700; 1.5 degrees a pixel, 60 frames a second, blocks of 400 and 800; every layout but the rotaries, 90 drags of 3 degrees a frame, then speeds from 1.5 to 50 degrees a frame, typed, wheel, keys and undo. Tailpipe; no ear.

**1. MEDIUM to HIGH, this file's: several moves in one frame that come to 10 degrees make another engine, UNDUCKED.** `Build::glides` judges each write alone (under 9.98: no silence asked); `Engine::anglesInPlace` judges what has gathered since it last looked (9.99 or more: a remake). 8 pixels in 8 moves, 12 in 12 and 33 in 33 in one frame, on the V6 and the V-twin, bank and pin: `madeHeard` 1 to 2, the tick 2.2 to 6.3 times the idle's, the loudest 20 ms to +11.3 dB, the crank at 535 to 903 rpm. The V8 was covered by a duck it had for another reason.
- The same distance in ONE move is ducked, as the page says. READ: the window hands the panel every motion event by itself (`HostWindow.cpp`, its motion case), so a mouse of 500 or 1000 reports a second meets this from some 400 pixels a second: an ordinary quick hand.
- *Advice:* one judge. The Build keeps where the cylinders fired at the last block the host took, and judges each write against that; or the simulator glides a move that came as several. A case with 8 writes of 1.5 degrees before one block.

**2. MEDIUM, older code that this file lets be heard: the exhaust's level steps in ONE SAMPLE as an angle turns.** `listen.fm`, `loudnessOf`: a trim by how many even pulses the firing makes, a whole number, so it goes by 3.3, 5.0 or 7.8 dB at once, and `sEx` takes it with no glide. A remake under a silence hid it.
- Ticks on the V6's, the V8's and the flat four's banks at 3 degrees a frame: **5.4 to 6.7 times the idle's on the V6, 2.3 to 6.8 on the V8, 2.1 to 2.2 on the flat four**; to 11 in a quicker hand. 14 drags of 90 over 1.5. So "no tick over 1.14" holds on the eleven drags of the page and not on these.
- **The cause, shown:** every quantity put in the exhaust's place stepped by the same ratio at the same sample; with the exhaust's trim glided over 50 ms on my copy the V6 is at 0.98 to 1.48, the V8 at 0.91 to 0.96, the flat four at 1.14 to 1.22.

**3. MEDIUM, older, the same lines: after a drag the exhaust can stay up to 7.8 dB from the same build opened.** What the trim is kept by (`loudSig`) reads `fire[1]` alone, the second cylinder's. **9 of 90 drags end wrong**, 8 of them by 7.8 dB: both banks of the flat-plane V8, the V10, the V12 (+4.58 for -3.25) and the flat six; a V4's pin by 3.3. The same nine without this file's simulator. Read from every cylinder's angle: 0 of 90.

*The mend I tried, for 2 and 3 together, in `listen.fm` (not pushed; HEAT's or the listener's to write):* `loudSig` from every `fire[c]`, and `exLoud` going to the new trim at 0.0067 of the way each 16 samples, at once the first time. A shipped build that is not touched keeps its trim; its bits are to be checked.

**4. What is left with both mended:** 4 drags of 90 over 1.5 times the idle's tick, the largest 1.98 (the inline twin, an uneven idle); the thump over 1.5 on 6. *Judgement:* the engine firing unevenly, which is what the hand asked for. Without the glide in the simulator, and no silence: 82 of 90 over 1.5, to 17.5.

**5. LOW: "heard throughout" is the small engines'.** 31 of 90 drags have a silence, and 21 of over 0.7 s: each time two cylinders come to fire together. The V10, the V12, the V16 and both W engines by a bank are silent 1.03 to 1.56 s, where the sweep lasts 1.5. Honest in the page's list; worth a word there.

| | |
|---|---|
| Typed 5 and 9 degrees | glided, the tick 0.90 to 1.14 |
| Typed 12, and undo of a long drag | one silence of 0.40 s (to 1.86 s, the V12's drag and its undo); made heard 0 |
| The wheel, the keys | glided; silences of 0.40 to 0.80 s where cylinders meet; ticks only finding 2's |
| At rest after the drag, against the first idle | the tick 0.4 to 1.5; a pin of the inline twin 1.98 (another firing, another idle) |

**Breaks, mine, over its `[drag]` cases:** a step back not bounded: RED; the glide ten times faster: RED. Green, each LOW: the masses not made again at landing; `fireGap` not taken again; headers grouped by the firing order glided too (in the simulator; the Build's half has its own case in `OpenDuckTest.cpp`, not run against it).

Not run: the whole tier (the page states it), the nights, a live device, the gas during a drag as a reading (my yardstick is an idle's, so its figures are void), a mouse of real reports. Probe: `verg-glide.cpp.txt`.

## 74. N1's sign: what the flip does to a person's ear, eight builds

**For the day the owner answers: one build gets a fault it does not have today, and one loses a fault it has.** No cure, no general harm, no new boom. Asked by the lead, 05:27 UTC, 1 Jan; nothing to land. MEASURED, Linux, no ear: N1's two lines (`n1-intake-sign.md`) on the glide's stack (`sim` efee2a49, without L's v2), warm start (heat FREE), the owner's four builds and four more; the seat and the engine bay; idle, a cruise at 2500, a floored pull from 0.2 to 0.95 of the redline in 15 s, held at 0.85 and 0.97, and a lift. The crank's speed the same to the last digit in all 16 pairs.

*How a hollow is read:* half the sum of the two renders is everything else, half their difference is the intake; the whole is set against the two by their powers. **Read at level -24, where the chain is straight (twice the source +6.00 dB in all six parts of six pairs).** At level 0 it is not: the listener's compressor lets 3.6 to 6.0 of 6 dB through, so what is heard is smaller, and is given as heard.

| more than 3 dB under its parts, share of the pull; the deepest | seat today | seat flipped | bay today | bay flipped |
|---|---|---|---|---|
| economy four | **33 %; -10.9 at 4969** | 10 %; -3.8 at 2426 | 8 %; -3.5 | none |
| small block | 17 %; -5.3 at 3123 | none | 4 %; -4.0 | 4 %; -5.8 at 1470 |
| **boxer, turbo** | none; -2.5 | **36 %; -9.9 at 2677** | none | 6 %; -6.7 at 1692 |
| kei, turbo | 17 %; -5.5 at 3413 | 7 %; -6.2 at 2017 | none | none |
| V6, unblown | none | none | 10 %; -4.3 at 4307 | **20 %; -9.8 at 3469** |
| three, turbo | none | 3 %; -3.1 | none | none |
| 2.0 diesel | 13 %; -6.5 at 962 | none | none | none |
| flat six, air-cooled | none | 25 %; -5.3 at 4240 | none | none |

- **WORSE, and I would call it a fault: the boxer at the seat, 2190 to 3670 rpm.** The engine goes hollow in the middle of its pull. Its firing note falls by up to 24 dB (at 2976), the band from 90 to 250 Hz stands 17 dB under its parts. As heard: 9.5 LU down at 2677, 2.3 over the pull. Today it has nothing of the kind.
- **Worse, by the engine-bay camera alone: the V6, 3270 to 3840 rpm.** Its firing note falls by up to 24 dB; as heard 9.1 LU down at 3435. Today it has a smaller one higher up.
- **A change, not a fault (judgement):** the flat six at the seat, 1.7 LU down over the pull and even; the kei, whose hollow moves from 3070-3925 to 1820-2220.
- **BETTER: the economy four at the seat.** Today it is hollow from 4140 to 5760 rpm, and that is the fault N1 and L met; flipped it is heard 10.6 LU louder at 4969. The small block's hollow about 3100 and the diesel's off idle go too (its note +19 dB at 962).
- **No new boom:** the whole's highest hump over its own run grows by 0.5 dB at the most. By bands, the boxer's bay from 30 to 90 Hz at 1525: +2.0 to +4.5. Idle: within 0.4 LU everywhere.
- The mean over the eight at the seat is **10 % of the pull hollow before and 10 % after**: N1's "it gives back what it takes", by another measure.

*Judgement, for the owner's question:* the sign cannot be chosen by which is cleaner. If it is turned, the clip to hear first is the boxer's pull from 2000 to 4000 at the seat. **And the boxer and the kei are to be read again after the turbine's loss is mended:** their exhausts stand 13 to 21 LU low today (section 65), and a hollow hangs on how near the two sources are in level.

*A note on N1's tables (READ, and measured on the economy four):* they are at true levels, where the compressor acts on each group alone and on the whole by different amounts. His louder and quieter stand as heard; his "against its groups' powers" is read through it, and his depths are likely too small.

Not run: L's v2 with the flip, the tailpipe camera (N1's moves there are small), the other 25 builds, the gearbox and the road. Renders: section 65's probe with the pull from 0.2 to 0.95 of the redline in 15 s and a place 2 for the bay (camera 3); not filed again.

## 75. `l-firing-trim` `ea37104c`: the exhaust's trim kept by every cylinder

**GO.** It mends items 2 and 3 of section 73, and what is left over is not its. MEASURED, 1 Jan, Linux, laid on the stack of the glide (`sim` b00d2948); warm start, heat FREE; no ear.

| | the glide alone | my trial lines | this file |
|---|---|---|---|
| my 90 drags: off the same build opened | 9 | 0 | **0** |
| the tick over 1.5 | 14, to 6.77 | 4, to 1.98 | **4, to 1.98** |
| the thump over 1.5 | 13, to 3.39 | 6, to 3.14 | 7, to 3.14 (the seventh 1.51) |
| 120 more at other speeds of the hand: off the build opened | | | **0** |

- **Shipped builds, my own draw** (the engine dyno, floored, 1400 to 4500 rpm, the seat; 36 files of the archetypes, the listeners and `first`): 36 of 36 the same to the bit.
- **Another layout picked while the engine plays, which L's page left unmeasured:** the level moves under the silence and is there first. Eight picks: there at 0.08 to 0.40 s, the sound back at 0.42. The widest there is, a V16 to the 360 twin or a single, 31 dB, is there 13 ms after: 0.8 dB off as the sound comes back. Nobody hears that.
- **Breaks, mine, over its quick case:** the first four cylinders alone compared: RED; the first two: RED. Ten times faster: green there, RED in its night case. Green, LOW: the first level not taken at once (each side of the case is the same simulator, so both move alike).

**The four drags over, and whose they are (judgement, from a measure).** I let each engine idle on a host of its own at eleven angles along the drag:

| the drag | the tick under the hand | the worst of the eleven idles | so |
|---|---|---|---|
| V4, second kind, pin 4 (L's 2.13) | 1.92 | **1.83** | the engine's own uneven idle there; without the file it read 1.48 because its level was 3.25 dB too low |
| V4, pin 1 | 1.56 | **1.52** | the same |
| flat four's bank | 1.22 | 1.47 | the same |
| VR6's bank; flat twin's bank | 1.00; 1.38 | 1.05; 1.05 | within 1.5 |
| inline three, pin 3 | 1.56 | 1.16 | the motion's, a little |
| **360 twin, pins 1 and 2** | **1.98; 1.46, the loudest 20 ms +7.9 and +7.4 dB** | 1.17; 1.13 | **the motion's** |

- **What is left is one engine, the 360 twin,** where both cylinders fire together and part under the hand. It is the engine's side: with two firings a cycle, one that moves is half the sound. The listener can carry nothing of it: L's probe with the trim held goes further over. I would not hold anything for it.

**`l-firing-trim-first-level` `bb858421` (tests alone): GO; the LOW above is closed.** MEASURED, 1 Jan, laid straight on the file: its new case green; red with the first level not taken (14.8 dB off), red with nine tenths of it taken (2.7 off). *One remark, no condition:* the day's quick case prints how fast the trim moves (1.65 dB in 21 ms) and does not judge it: with every move at once it prints 7.83 and stays green. The night case holds that line.

Probe: `verg-rest-and-pick.cpp.txt`. Not run: the whole tier, the glide's v2 (not filed), rotaries.

## 76. `n4-rotary-join` `27165a82`: the second turbo, heard coming in

**GO by its sound. The pull through the changeover is smoother, and the leap that came late in a quick pull is halved.** MEASURED, 1 Jan, Linux, on the turbo stack with `n4-outlet-heat` (`sim` 6cbeda86 before); floored 12 s at 2500 and drawn to 7600, one run each; warm start, heat FREE; level as shipped; no ear. Before, then after:

| drawn at, rpm a second | joined at | the quietest before it, the loudest at it (seat, LU) | the largest change in 0.1 s | the boost's least (150 ms mean), kPa | knock retard, degrees |
|---|---|---|---|---|---|
| 250 | 4925, **4676** | -31.9, -28.4; -31.7, -27.7 | 1.6, 1.3 | 45, 43 | 3.2, 1.5 |
| 500 | 5270, **4870** | -33.8, -29.2; -32.1, -28.1 | 2.8, **1.5** | 45, 42 | 5.2, 0.0 |
| 1000 | some 5880, **5227** | **-37.7**, -29.5; -32.7, -28.9 | **5.5, 2.6** | 42, 43 | 4.2, 1.6 |
| 2000 | not by 6600, **6026** | -37.1, none; -36.2, -30.5 | 1.5, **4.1** | 55, 40 | 5.0, 3.6 |

- **What a person hears at 1000:** today the car goes 6 LU quieter from 4500 to 5700 and then leaps 8 back. With the file it sinks 1.6 and rises 4, at some 5100.
- **The note does not step:** no click at the join (the tick 1.3 to 1.8 of its own run, as before the join), and the crank goes on. The seat is where it is heard; in the bay and at the tailpipe the same moments change by under 1.5 LU in 0.1 s.
- **At 2000 the leap moves into the pull,** where today the second turbo never came. That is a free rev's rate, not a gear's.
- **The dip's depth is as it was:** some 25 kPa of 67 for N3's 14. Not this file's.

**Through the gears,** first from rest, floored, eight shift speeds from 5200 to 7600, the seat:
- **Third gear goes through the join at 4850 for 5400,** the step there +0.8 to +1.3 LU for +1.1 to +2.4. Second reaches 7400 some 0.7 s sooner.
- **LOW to MEDIUM, older, N4's: the RELEASE is the jolt.** The 2-3 shift drops the engine under 4050 and the second turbo lets go under full throttle: **6.4 to 7.3 LU quieter in 0.1 s** at 3500 to 4130 rpm. Today on shifts at 6200, 6600 and 7000; with the file on 6200 to 7400 (7200 and 7400 are new, as second gear runs through sooner and third is entered lower). In the bay 5.3. A person would hear it as a lurch. The release is a switch at 0.9 of the join speed; the release let down over some 0.3 s, or not under a floored pedal until the boost is over, are two cures I have not tried.

Probe: `verg-rotary-join.cpp.txt`. Not shown: a second seed (one run each); the build states no bore, so my small changes of it did nothing.

## 77. `n4-diesel-110-kw-v3` `48ff01bb`: is its brief surge worse than today's?

**No. GO by its sound. And it is not new: today's diesel surges on the same quick pulls, only lower down, where N4's map (1400 to 1600 rpm) does not look.** MEASURED, 1 Jan, Linux, the tree of section 76; floored 12 s at the start and drawn to 2600; three bores a hundred-thousandth apart from the seat, one in the bay and at the tailpipe; no ear. Air coming back through the compressor, counted each 10 ms:

| start, rate | today: air back | v3: air back | the largest fall in 0.1 s, the unevenness (seat, LU) |
|---|---|---|---|
| 1025, 600 | 160 ms, 1120 to 1260 rpm | 120 ms, 1100 to 1440 | 5.1, 1.5; **3.9**, 1.7 |
| 1100, 600 | 110 ms, 1200 to 1290 | 170 ms, 1190 to 1430 | 3.2, 0.9; **4.6, 1.5** |
| 1100, 450 | 180 ms, 1190 to 1300 | 180 ms, 1165 to 1370 | 4.7, 1.4; 5.3, 1.5 |
| 1250, 600 | 150 to 170 ms | 10 to 120 ms (the coin) | 5.0, 1.9; 4.9, 1.2 to 2.4 |
| 1150, 150 | **830 to 900 ms**, to 1580 | **320 to 350 ms**, to 1340 | 4.7, 1.9; 5.1, 1.2 to 2.1 |

- At 1100 and 600 it is the longer by 60 ms and the fall 1.4 LU more; at 1025 the other way. In the bay v3 is the smoother on all five (the largest fall 2.0 to 3.3 LU for 3.0 to 5.0). On a slow pull it is clearly the better.
- **For N4's words:** "a brief surge that today has not" holds above 1400 rpm alone.
- The top, the whistle and the drive are v2's figures (section 64): READ, not run again.

## 78. `g-pipe-mean`, the v2 draft `fb28c71d`: an early reading for the owner's complaint

**No verdict: G asked at 06:53 to wait for v2's own sha. As the draft stands: the engine comes back 3 to 8 LU from the seat on all ten cars, the hiss leads nowhere, no boom comes with it, and on five small cars the intake's roar still leads, by 1 to 5 where it was 7 to 11.** MEASURED, 1 Jan, Linux; section 65's way (each source by a twin of the simulator, level -50, so straight; the parts add to the whole within 90 dB); warm start, heat FREE; no ear. Floored from 3400 rpm to 0.97 of the redline; engine, air: the difference.

| from the seat | the window (`sim` faccf7a1) | with the draft (a16c10cd) | the turbo stack (f58b3404) | the stack with the draft |
|---|---|---|---|---|
| turbo four | -38, -30: **+8** | -31, -30: **+1** | -34, -29: **+4** | -27, -29: **-2** |
| boxer four | -35, -27: **+7** | -29, -28: **+2** | -35, -27: **+8** | -29, -28: **+2** |
| kei | -40, -32: **+8** | -37, -32: **+5** | -41, -32: **+9** | -37, -33: **+5** |
| three 1.0 | -42, -31: **+11** | -36, -31: **+5** | -41, -31: **+9** | -35, -31: **+3** |
| turbo rotary | -40, -32: **+8** | -34, -32: **+2** | -36, -32: **+4** | -32, -32: **+1** |
| twin-turbo six | -32, -38: -6 | -25, -39: -14 | -25, -40: -15 | -19, -39: -20 |
| hot vee | -33, -39: -7 | -25, -39: -15 | -28, -39: -12 | -19, -39: -20 |
| V6 pickup | -32, -40: -8 | -24, -40: -16 | | |
| flat-plane V8 3.9 | -13, -28: -15 | -5, -29: -24 | | |
| rally five | -13, -34: -21 | -6, -34: -27 | | |

- **Against the same engine with no turbo** (section 65, held at 0.85): short by 13 to 21 before; with the draft by 6 to 12; on the stack by 4 to 10 (the four 5, the boxer 6, the kei 10, the three 6, the rotary 6, the six 5, the hot vee 4). N3's real turbines take 3 to 10 dB(A). **So this is the size the loss should have,** the kei at its edge.
- **The hiss** (whistle and rush) stands at least 11 LU under the engine in every eighth of every pull; at its worst it was 3 to 10 under on the small ones.
- **What a person hears as the whole, from the seat,** rises 5.3 to 6.8 LU on the six, the vee, the V6, the flat-plane and the rally car; on the small ones far less: the four 1.6, the boxer 1.7, the rotary 2.1, the kei 0.3, the three **0.9 quieter**. Engine and roar are now near in level and partly against each other (sections 66 and 74: the roar's sign). **So for those five this is half the answer;** L's one voice, or the sign, is the other, and both are to be read again over it.
- **At the tailpipe** the air is never over the engine. The engine rises 7 to 8 LU on the flat-plane and the rally car, 7 on the six, 5 on the hot vee, 4 on the rotary, 3 on the kei, 1.3 or less on the rest.
- **No boom (section 74's measure):** from 60 to 250 Hz no hump over its own run grows by more than 1.6 dB (the V6 pickup, 1.2 to 2.8 at 4916 rpm); the whole's by 1.6 at the most (the hot vee, 2.8 at 3124). 60 to 250 Hz itself: +5 to +7 on the five big ones, -0.5 to +2.3 on the small ones from the seat.
- The cruise: the engine 1 to 4 LU up from the seat; idle within 1.

Owed on v2: the same again, its bay, and N4's whole exhaust for the four over it.

## 79. `heat-angle-glide-v2` `35c418d3`: one judge

**GO, behind `l-firing-trim`. No hand and no pick I have makes an engine that is heard.** MEASURED, 1 Jan, Linux, no ear: laid over my stack with `h2-air-conditioner-v3` and `h2-rotary-idle` beneath and L's trim on top (not P's own tree; the page's tier is READ); warm start, heat FREE, idling.

| | v1 | v2 | v2 and L's trim |
|---|---|---|---|
| 90 drags, every layout: engines made while heard | 0 | 0 | 0 |
| 120 drags, 1 to 33 moves a frame: **made while heard** | 1 to 2 on the V6 and the V-twin | **0** | |
| the tick over 1.5 on the 90 | 14, to 6.77 | 14, to 6.77: the listener's | **4, to 1.98:** section 75's four, not the glide's to mend |
| off the same build opened | 9 | 9 | **0** |

**Steps that change two things at once, the lead's class first** (`verg-two-at-once.cpp.txt`): the silence there or not, engines made while heard, the switch against the larger of the idles before and after.

| | steps | made while heard |
|---|---|---|
| every layout on ENGINE's list picked over a V6, a V8, an inline four and a V-twin, its undo, and for even counts again and undone again | 464 | **0**; the switch never over 1.25, but for the four-rotor below |
| a blower, a fuel, the listed layout, a turn, another pin or a bank, beside an angle; in a gesture and bare; each gesture undone, done again and undone; the two halves one or three blocks apart | 256 | **0**, the switch under 1.25 |
| a pin by 12 degrees and its bank by 12, 0.05 to 4 s after | 48 | **0**: one silence up to 0.2 s apart, two from 0.6 on |
| eight builds loaded over a running V6, undone, and loaded with a pin just typed | 24 | **0** |

- **The quick hand's price:** the silence lasts as long as the hand does (0.66 to 0.78 s in these), and the engine catches after it as after any pick: 530 to 904 rpm, the tick to 2.7 and the loudest 20 ms to +7 dB on the V-twin. That is the duck's known rise (section 72) and not this file's.
- V10, V12, V16 and the Ws by a bank: silent as on v1, and named on the page.

**Breaks, mine, in the host, over its `[open]` cases by day:** the memory of a far step never ended: RED; an angle taking back every asker's silence: RED; each write judged alone, as on v1: RED (24 rows). Green, LOW: the memory ended by the second alone and not by the engine being made: a drag begun within that second is silenced for nothing.

**Beside it, MEDIUM, older, H2's: A FOUR-ROTOR PICKED OVER A RUNNING ENGINE STOPS, AND THE KEY DOES NOT BRING IT BACK.** From the V6, the V8, the inline four and the V-twin, 4 of 4 when it is the first thing picked, and again on redo; the same on the `sim` before `h2-rotary-idle` (eec59fbe, from the V8). The revs: 852, 691, 315, 6, 0 in 1.25 s. Then 1.5 s of the starter: 0. **The same page opened fresh and started by the key idles at 718,** so it is what the change leaves in the engine and not the engine. Three rotors dip to 299 and live. `h2-rotary-idle` mends the built files; its cases do not pick.

Not run: the nights, P's tree, a live device, the gas during a step, the glide under `ie3-bank-glide`.

## 80. What a light pedal's knock sounds like

**(1) The V12 held at 1000 rpm and pedal 0.15 is no louder and no quieter than at 0.35: it is LUMPY, and a person would take it for an engine that is not well. (2) S1's trial bound makes it even again. (3) Light knocks are not heard at all.** Asked by the lead, 09:14 UTC. MEASURED, 1 Jan, Linux, no ear: the product as it is (`ce7e9cf2`, `sim` d872f13f, its own baked tables), the next window's `sim` (faccf7a1), and that with S1's scratch line; the engine dyno, warm start, heat FREE, level -24. One run each. Held 8 s at 1000 after 8 s there, and drawn from 1000 to 2200 at 60 rpm a second. The ring of the knock is taken apart by a twin that runs the same engine with the ring at nothing.

| held at 1000 rpm | torque, N m | the whole, LU, seat; tailpipe | its loudness wanders, 4 to 20 Hz, seat; tailpipe | orders under the firing one, seat |
|---|---|---|---|---|
| **V12, 0.15, today** | 122, the revs 962 to 1044 | -3.6; -5.0 | **18 %; 39 %** | **-8 dB** |
| V12, 0.15, the next window | 174 | -2.5; -4.4 | 7; 13 | -20 |
| V12, 0.15, with S1's bound | 181 | -3.2; -4.8 | 6; 13 | -22 |
| V12, 0.25: today; the bound | 310; 342 | -2.9; -2.9 | 6; 7 | -19; -19 |
| V12, 0.35: all three | 453 | -3.3 | 8 | -17 |
| turbo six, 0.15: today; the bound | 79; **134** | -26.1; -25.7 | 9; 5 | -32; -35 |
| turbo four, 0.15: today; the bound | 79; **111** | -32.9; -34.3 | 5; 3 | -47; -50 |

- **A FAULT, on the V12 today (judgement):** the lump comes some 15 times a second at the tailpipe and the crank hunts by 80 rpm with it. Held at 0.25 or 0.35 there is nothing of it. In the slow pull at 0.15 the knocks end between 1100 and 1240 rpm.
- **The six and the four at 0.15: no fault a person would name.** A slow wander of 8 % and 4 % in a second on the two, gone with the bound.
- **The next window alone steadies the V12's sound, without S1's bound, and not its knock:** there every charge lights before the spark, evenly, 100 a second (55 today). What is even is not heard as lumpy. So the ear is no judge of that fault; the torque is.
- **The bound, for the ear:** at 0.15 the six and the four pull 40 to 70 % harder and are heard **within 1.5 LU** of before, the four the softer. *So nobody will hear the change; a driver will feel it,* and it is the right way: a light pedal that pulls. At 0.25 within 0.5 LU; at 0.35 the same.

**The knock's own sound, the ring at 6 and 10 kHz:**

| | the ring, LU; its loudest 5 ms | under the whole |
|---|---|---|
| the V12 at 0.15 today, full strength, before the spark: seat | -54; -47 | 51 |
| the same, tailpipe | -52; -44 | 47; in its own band 16 under the exhaust's hiss: masked |
| **light ones, 0.02 to 0.06 (the V12 at 0.25, 16 a second): today** | **none: exactly nothing** | |
| the same with the ring let through (my trial, below), seat | -89; -72 | **86** |
| the six at 0.15, to 0.22, let through | -86; -61 | 60 |

- **(3), for the lead's rule on C's tables: LIGHT KNOCKS ARE NOT HEARD,** today by a fault, and with the fault mended either: with the car as loud as a loud television (some 80 dB(A)) the V12's would stand near -6, under what an ear can hear at 6 kHz. VER-F's 21 to 28 in a slow pull pass.
- **Full-strength ones** at the seat: a faint tinkling in a band the cabin leaves empty on a bench (39 dB over all else there); on the road I would expect the tyres and the wind to cover it (not run).

**MEDIUM, older, found here: A KNOCK IS SILENT UNLESS THE CHARGE LIT BEFORE ITS SPARK.** `cylinder.fm:655` lets the ring out at the sample where the burn passes 0.6. With the fuel's model 1 the end gas lights later than that, and `cy->knock` is set when it does (`combustion.fm:591`), after the gate has gone by; the next charge clears it. All the knocks of the six and the four, and the V12's at 0.25: 0.000 of ring, to the bit. So an owner who hunts for knock by ear on a tuned build hears nothing. My trial, one line after 591: `cy->knockNow = cy->xPrev >= 0.6f;`: the engine the same to every figure logged, and the ring comes. How loud a hard one then is at full pedal I have not read. The combustion's owner's.

Probe: `verg-knock-heard.cpp.txt`. Not run: the road, a second seed, the knock tables baked again over the bound, the other builds.

## 81. `h2-size-alone` `09c7f21a`: the rotaries opened

**GO by its sound and by the page. The four-rotor of section 79 lives, and its price is an engine catching, not a fault.** MEASURED, 1 Jan, Linux, laid after `h2-rotary-idle`, under the glide's v2 and L's trim; warm, heat FREE.

- **My own pick:** four rotors on ENGINE's page over a running V6: 887, 884, 800 ... 743 rpm where it was 852, 691, 315, 6, 0; the key after it runs. Every layout picked from four engines, undone and again, 464 steps: **none stops (2 before), none made while heard, none over its bound.**
- **The price, by the lead's bound (no louder than the engine's own start by the key):** eight pairs at three moments, a rotary loaded over a running engine:

| | over its idle, before | after | its own start by the key | the loudest 50 ms, after; by the key |
|---|---|---|---|---|
| two rotors over three, over `first` | 151 to 513 rpm | 300 to 921 | 862 | -14.4 to -19.6 dB; -17.5 |
| three rotors over two, over `first` | 322 to 522 | 571 to 815 | 543 | -4.9 to -5.2; -5.1 |
| four rotors over `first` | 499 to 798 | 824 to 973 | 969 | -5.3; -5.5 |
| `rotary-twin-13` over the V6 | 60 to 75 | 217 to 221 | 51 | -40.1 to -40.5; -39.7 |
| the two shipped twins over each other | 96 to 148 | the same | 35 to 51 | the same |

- **It rises as far as it does on its own key (to 270 rpm further on three rotors) and is no louder by more than 0.2 dB.** The one pair louder than its key, two rotors over three by 3 dB, is as loud without the file. *Judgement:* a person hears an engine catch and settle, as at every start. Not a fault.

Not run: switched off within 5 s of the pick (H2: 24 of 64 do not start; its next file), the gas, the nights.

**`l-firing-trim-v2` `21214092`, the difference alone: GO.** READ: the test file's scratch name from `std::random_device`, once a process, and the whole path in place of a relative one; the simulator's lines are ea37104c's. MEASURED: its two day cases green here (927 checks). Windows not run.

## 82. G's v2 as it was cut (`515d674e`): the click, the thirteen, the levels

**No verdict: it is not filed. Four answers, asked by the lead (09:38 to 10:07 UTC).** MEASURED, 1 Jan, Linux, no ear: `sim` 6e46e0ad over (B) b4435b58, both hashes as on G's page; cold start as X's judge has it (293 K), its pull (`Kind::Pull`), the shifts later by 11 ms a copy; level -24 unless said.

*The measure:* the loudest 2 ms in any third-octave from 1 kHz up, over the loudest 2 ms in the 70 ms either side; the most of it from 0.1 s before the gear changes to 0.5 s after. Bands under a thousandth of the whole are left out. **Over some 6 dB a person picks it out: my judgement, no source's.** A pull with no shift reads 3 to 5.

**(a) X's fixture, the mild six with its models on** (bare pipe; the application's list leaves `combo/` out): the middle of the copies, (B) then v2.

| | shift 1-2 | shift 2-3 | the peak near 2-3 |
|---|---|---|---|
| seat, level 0 | 8.9, 10.2 | **3.0, 10.9** | 0.31, **0.70** (the newer listener's limit) |
| seat, -12 | 7.4, 10.1 | 2.6, 11.9 | 0.11, 0.47 |
| seat, -24 | 6.8, 9.0 | 2.6, 10.5 | **0.03, 0.15** |
| tailpipe, 0; -12; -24 | 7.7, 10.6; 8.6, 11.5; 8.6, 11.6 | 4.8, 10.1; 4.8, 11.6; 4.8, 11.7 | to 0.70; 0.70; **0.13, 0.38** |
| the older listener as X hears it, 0; -12; -24 | 4.0, 6.1; 7.5, 9.1; 10.0, 11.6 | 4.1, 6.2; 4.0, 9.5; 3.9, 11.4 | 0.88, 0.86; 0.85; 0.49, 0.85 |

- **IT IS NOT THE CEILING.** With the sound a fifth of the newer listener's limit the click stands the same. **The ceiling HIDES it:** on the older listener the louder the level the less it stands out (11.4 at -24, 6.2 at 0), for the sound round it is pressed up against the limit too. A one-sample step at 0.83 is what the ceiling does to a front that is there without it.
- **On `main`** (`sim` d872f13f, 5 copies) the fixture as its file has it, every newer model off: 1-2 3.2 at the seat and 4.7 at the tailpipe; 2-3 4.3 and 5.6, single copies to 8.9. With the boost model alone 2-3 6.3 and 6.9. With all its models 1-2 6.9 and 9.2. So the snap at 1-2 is on `main` too, on a build no list offers.

**(b) The shipped turbo builds.** All thirteen carry a standard catalyst and the silencer as the program sets it. Twelve pulled; the tractor's eighteen-speed takes no shift by a press. The middle of 3 to 8 copies (the automatics do not move with the nudge: one reading), (B) then v2:

| | seat 1-2 | seat 2-3 | tailpipe 1-2 | tailpipe 2-3 | the peak at level 0, v2: seat, tailpipe |
|---|---|---|---|---|---|
| **2.0 diesel** | 3.9, 3.7 | **3.5, 12.8** | **3.3, 7.3** | **3.6, 6.6** | 0.44, 0.15 |
| **flat-plane V8 3.9** | 3.3, 6.4 | **3.4, 8.1** | 3.9, 6.6 | **2.9, 8.3** | 0.70, 0.70: at the limit |
| rally five | 6.4, **4.0** | 6.0, 5.4 | 8.4, 7.0 | 6.1, 5.2 | 0.70, 0.70: at it before too |
| turbo rotary | 4.8, 5.1 | 3.3, 3.0 | 5.4, 4.1 | **8.9, 3.7** | 0.32, 0.69 |
| boxer four | 3.0, 2.7 | 3.3, 3.9 | 4.9, 3.7 | 3.7, 3.8 | 0.40, 0.70 |
| kei three | 1.9, 3.4 | 3.3, 3.6 | 3.2, 2.6 | 5.4, 4.2 | 0.14, 0.21 |
| three 1.0 | 2.7, 3.0 | 2.6, 3.7 | 4.4, 4.5 | 3.1, 4.9 | 0.18, 0.30 |
| turbo four | 3.9, 3.4 | 3.0, 3.0 | 3.2, 3.1 | 3.8, 3.2 | 0.11, 0.21 |
| twin-turbo six | 3.9, 3.3 | 3.5, 3.7 | 2.9, 2.9 | 3.6, 2.7 | 0.34, 0.38 |
| hot vee; V6 pickup | 3.8, 2.2; 2.2, 2.4 | 3.0, 4.2; 3.6, 2.3 | 4.8, 2.3; 3.4, 2.8 | 1.9, 3.4; 3.5, 3.9 | 0.21; 0.15. 0.29; 0.30 |
| pickup diesel | 2.9, 3.8 | no third under power | 4.5, 3.5 | | 0.11, 0.14 |

- **YES, ONE SHIPPED BUILD SNAPS UNDER v2 THAT DID NOT: THE 2.0 DIESEL, and it is not the exhaust's front.** Source by source: at the seat the compressor's pulsing at its inlet jumps 28 dB over what it was, and nothing else moves. **IT IS A SURGE AT THE SHIFT:** the boost falls from 161 to 100 kPa in 50 ms and comes back; on (B) it slides from 169 to 139. Seven of eight copies. That is the surge edge moved up (G's 12g), met by a driver on an ordinary 2-3 shift. N4's diesel file (110 kW, its own turbine) is not under it and would be to read. (Read since: section 85. It cures the shift, and a surge at the LIFT, which I missed here, stays.)
- **The flat-plane V8: a little, and that one is the exhaust's.** Its 2-3 goes from 3 to 8 at both places, by the tailpipe's own front (16 dB over what was before it); the whole pull with no shift in it is rougher too (4 to 5 at the seat, 4 to 6 at the tailpipe). It is loud enough to sit on the limiter in v2 at the seat, where it did not. *Judgement:* a dual-clutch flat-plane that cracks on an upshift is no fault in itself; it is a change a person hears.
- **Two get better:** the rotary's 2-3 at the tailpipe, the rally five's 1-2.

- **Is the flat-plane's crack a new KIND of sound? (the lead, 10:39.) No: a rougher engine all through, and the shift the most of it.** Six copies, the middle, (B) then v2: seat, level 0: the plain pull in second 5.0, 6.4; third 4.8, 5.9; **the 2-3 2.9, 7.5**; the lift 3.4, 3.3; the overrun 3.1, 3.2. Tailpipe, level -24: **the idle just after the start 2.5, 7.6**; second 5.0, 6.7 (one copy 12); third 4.1, 5.9; 2-3 2.9, 8.4; the lift 3.6, 3.9. At the tailpipe at level 0 the limiter takes most of it away (2-3: 3.1, 4.8). So nothing it did before, at a lift or a cut, stood out as its 2-3 does now; its own pull on v2 comes close. Four clips of it (5.5 to 11.9 s of the pull, seat and tailpipe, before and after, level 0) are with the owner in my session, 10:50 UTC; none committed.

**(c) The silencer taken off by the dial** (`exhaust.muffler` 0; the catalyst stays; four copies), (B) then v2:

| | seat 1-2; 2-3 | tailpipe 1-2; 2-3 |
|---|---|---|
| turbo four | 5.9, 8.4; 2.6, 1.5 | **7.9, 8.3**; 4.5, 3.8 |
| twin-turbo six | 4.8, 3.2; 2.8, 3.5 | 6.7, 4.1; 3.3, 4.3 |
| three 1.0 | 2.6, 3.8; 2.8, 4.8 | 4.9, 4.5; 4.9, 4.3 |
| 2.0 diesel | 4.2, 4.9; 3.7, 4.7 | 4.5, 7.2; 4.9, 9.6 |

The turbo four's 1-2 snaps without its silencer on (B) already and no more on v2. So v2 does not make a shipped petrol car crack for want of a silencer.

**(d) The ten cars' levels, the baseline for what comes** (section 78's way; each source apart, the parts add to the whole within 89 dB; level -50). Floored over 3400 rpm; engine, air, the difference; the whole. (B) reads as the window to the digit on the one I tried.

| | seat, the window | seat, v2 | engine bay, (B) | engine bay, v2 | tailpipe, the window's engine | v2's |
|---|---|---|---|---|---|---|
| turbo four | -38.1, -29.8: +8; -29.4 | -30.7, -30.3: **+0**; -27.7 | -30.9, -22.7: +8 | -24.3, -23.1: +1 | -21.0 | -19.6 |
| boxer four | -34.8, -27.4: +7; -25.9 | -29.0, -27.6: **+1**; -24.1 | -31.2, -23.7: +8 | -27.0, -23.7: +3 | -15.6 | -15.2 |
| kei | -40.3, -32.3: +8; -32.8 | -37.0, -32.4: **+5**; -32.5 | -31.4, -27.2: +4 | -28.4, -27.3: +1 | -30.2 | -27.0 |
| three 1.0 | -42.2, -31.1: +11; -32.1 | -35.5, -31.1: **+4**; -33.0 | -30.3, -23.0: +7 | -24.1, -23.0: +1 | -23.2 | -22.7 |
| turbo rotary | -40.3, -32.0: +8; -32.3 | -33.7, -31.6: **+2**; -30.2 | -20.7, -23.2: -2 | -15.5, -22.6: -7 | -24.5 | -20.0 |
| twin-turbo six | -32.4, -38.0: -6; -31.8 | -24.8, -38.8: -14; -25.0 | -31.5, -26.2: +5 | -25.4, -26.2: -1 | -21.6 | -14.8 |
| hot vee | -32.9, -39.4: -7; -32.3 | -24.7, -39.4: -15; -24.4 | -32.1, -25.9: +6 | -27.4, -25.9: +2 | -17.0 | -12.2 |
| V6 pickup | -31.9, -39.8: -8; -32.2 | -23.6, -39.6: -16; -23.9 | -28.3, -26.3: +2 | -24.5, -26.4: -2 | -12.6 | -11.7 |
| flat-plane V8 | -12.5, -27.8: -15; -12.4 | -4.8, -28.8: -24; -4.8 | -12.6, -24.7: -12 | -5.1, -25.2: -20 | 1.5 | 9.9 |
| rally five | -13.4, -34.0: -21; -13.1 | -6.0, -33.6: -28; -5.9 | -19.7, -25.8: -6 | -12.3, -25.8: -14 | -4.2 | 3.3 |

- **As the draft to within 0.6 LU everywhere.** Section 78's words stand: the engine 3 to 8 LU up from the seat, the roar still level or ahead on the five small ones, the hiss 11 LU under or more.
- **New, the engine bay:** the engine comes up 3 to 8 LU. The hiss there stood over the engine on six of the ten in some eighth of the pull, by up to 8; with v2 on three, by 2 at the most.
- **The flat-plane and the rally five come out 8 LU louder at the tailpipe,** and they were the loudest: for the owner's question of the loudest builds.

Probes: `verg-shift-snap.cpp.txt`; section 65's for (d).

## 83. `heat-duck-stopped` `e8a40b6a`: the start, heard

**GO. On a real engine the key is heard at once after a stop anywhere in the silence, and what was opened is what starts.** MEASURED, 1 Jan, Linux: a V6 idling in a real host (the whole program, warm), a V10 opened over it or a pin picked, and the crank made a NaN by a scratch line of the simulator 0 to 410 ms into the silence, one fault to stop; the key 0.9 s later; blocks of 1 ms.

| the key is heard after | without the file | with it |
|---|---|---|
| a V10 opened, the stop 0 or 5 ms in | 10 ms | 9 |
| the stop 10 to 50 ms in | **380 to 426 ms** | **9** |
| 150; 300; 380; 410 ms in | 276; 143; 58; 23 | 9 |
| a pin picked and the V10 opened after the stop, the stop 10 to 410 ms in | **420 ms** whenever | **9** |

- Ten cylinders run after it in all 40, with the file and without: here the opened build did get in, late. HEAT's edit that is never taken I did not reproduce: my key is part of why, I think.
- **VER3's nudge, by the page's own road:** a V12, a V-twin and an inline six opened over a running V6 and a pin moved by 3 degrees 0.02 to 0.8 s later: without the file an engine made while heard at 0.30 and 0.35 s on all three; with it none in 21, the switch at 0.21 of an idle at the most.
- My LOW of section 79 is cased (READ).

## 84. `s1-cam-light-pedal` `e59c91df`: the light pedal, felt and heard

**GO by its sound and its feel.** MEASURED, 1 Jan, Linux, no ear, over the next window's `sim` (faccf7a1) with its own tables, knock table not baked again; one run each; warm start, heat FREE; level -24. Without, then with:

| | without | with |
|---|---|---|
| **twin-turbo six, away in first on a tenth of the pedal:** to 5, 10, 20 km/h | 1.8, 6.2 s, never in 9 | **1.0, 1.7, 3.9 s** |
| its loudness wandering 4 to 20 Hz, seat; knocks | **31 %**; 261 | 14 %; **0** |
| held at 1000 rpm and a tenth | **20 N m, wandering 36 %** | 94 N m, 3 % |
| **V12 at 1000 and 0.15** | 174 N m, 100 knocks a second | 178, none; 0.5 LU softer |
| at 0.2; the slow pull at 0.15 | 189; 163 N m | **258**; 183; within 0.6 LU |
| **turbo four, 0.1 to 0.5 over 2 s at 1000:** the steepest 0.1 s | 8 N m of 162 | 11 |
| its steepest sound in 0.1 s, seat; torque given back | 3.1 LU; 4 N m | **2.3; 3** |
| over 0.15 s | 30 N m; 4.1 LU | 28; 3.5 |
| **high-rev six, 1000 and a tenth** | 135 N m | 126 (-7 %); 0.3 LU |
| away on a tenth: to 10; 20 km/h | 1.02; 2.32 s | 1.08; 2.45 |
| three 1.0, at 0.2; away at 0.15 to 20 km/h | 80 N m; 3.27 s | 74; 3.14 |

- **The six is the one a driver meets, and it was a fault:** a car that will not pull away on a light foot, burbling. With the line it goes.
- **Does a driver feel the high-rev six's 7 %? (S1's question.) My judgement: no.** 0.13 s later at 20 km/h, at a pedal nobody holds to the hundredth; the pedal a hair deeper gives it back. Said, it is the line's loss and the bake cures it.
- **The four's tip-in:** steeper by 3 N m in a tenth of a second where its quick tip-in has 28: not a jerk. By its sound it is the smoother.
- **The V12 away in first is the same either way** (it is past 1000 rpm at once): its gain is for a car that rolls at 1000.

Probe: `verg-light-pedal.cpp.txt`. Not run: the knock bake over it, other builds, a cold engine, a hill.

## 85. N4's turbo files over G's v2 (`sim` ef0d1654): the 2.0 diesel, the flat-plane, and the diesels' held swings

**No verdict: nothing is filed. Asked by N4 and the lead.** MEASURED, 1 Jan, Linux, no ear. `n4-over-v2.diff.txt` over 515d674e: the hash as N4 states it. "(B)" here is the same files with v2's `sim` part taken out (28c9a9d6). Section 82's pull and measure, heat as X's judge has it; level -24 and 0.

**(a) The 2.0 diesel's shifts: the surge is gone.** Four copies with the compressor's flow read every 2 ms, each column 1-2 then 2-3:

| | least flow, g/s | boost's steepest fall, kPa in 50 ms |
|---|---|---|
| shipped file, (B) | 96 to 100; 102 to 104 | 10 to 11; 22 to 25 |
| shipped file, v2 | 59 to 60; **-27** | 23 to 25; **65 to 72** |
| N4's, (B) | 86 to 92; 105 to 112 | 13 to 15; 17 to 21 |
| **N4's, v2** | 53 to 56; **50 to 57** | 23 to 28; **31 to 33** |

The snap, the middle of 8 copies at -24, N4's files, (B) then v2: seat 1-2 3.8, 3.7; **2-3 2.8, 3.6** (12.8 with the shipped file); tailpipe 1-2 4.2, **7.8**; 2-3 3.6, **8.7** (7.3 and 6.6 with the shipped file). At the tailpipe it is one 2 ms front near 1 kHz, some 30 ms into the shift, the whole sound no louder over it than without. It is not a surge; v2's exhaust by elimination, not proved source by source. *Judgement:* heard by a listener behind the car who waits for it; not a fault.

**(b) NEW, AND STILL THERE: IT SURGES ONCE WHEN THE PEDAL IS LIFTED.** From full pedal in third to none in 50 ms: on v2 the flow goes backward some 40 ms, to -20 to -24 g/s, about 150 ms after the lift, **in 4 of 4 copies with the shipped file and in 4 of 4 with N4's.** On `main` and on (B), either file, the flow never falls under 48. At the seat it is a bark: the whole 4 to 6 dB up, 7.9 on the snap's measure (8 copies, to 10.3; (B) 3.4); tailpipe 5.9 (2.5). **Section 82 read the shifts only and missed it.** The pickup diesel on the same pull: no surge (least flow 126). A driver meets it at every quick lift from full boost. *Judgement, MEDIUM: it is the thing to settle before v2 lands.* A real diesel of the class has no dump valve and opens its vanes at a lift; whether ours does in time I have not read.

**(c) The flat-plane with N4's files: the crack is mostly gone.** Six copies, the middle, (B) then v2:

| | idle after the start | second | 1-2 | 2-3 | third | the lift |
|---|---|---|---|---|---|---|
| seat, 0 | 2.6, 2.4 | 3.9, 4.9 | 3.6, 5.6 | **3.8, 4.3** | 3.8, 5.8 | 2.9, 5.1 |
| seat, -24 | 3.0, 3.2 | 4.0, 5.6 | 4.0, 5.6 | 3.9, 5.4 | 3.8, 5.3 | 2.9, 6.1 |
| tailpipe, 0 | 3.4, 3.6 | 3.9, 5.2 | 3.8, 4.5 | **3.2, 3.6** | 4.5, 4.6 | 2.8, 4.1 |
| tailpipe, -24 | 3.5, 3.9 | 3.9, 6.4 | 4.5, 5.9 | 3.5, 3.7 | 3.9, 5.8 | 3.2, 5.3 |

With the shipped file on v2 its 2-3 read 7.5 at the seat at 0 and 8.4 at the tailpipe at -24, and its idle there 7.6. It stays a rougher engine all through, and louder: the pull 7.5 LU up at the seat and 5.6 at the tailpipe (-24). Two more clips, these files on v2, went to the owner beside the four of section 82.

**(d) The three diesels' held swings on today's physics: YES, HEARD, and worst just where the surge ends.** Heat HELD warm, full pedal, the dyno, 11 s there, then 6 s read; `main` d872f13f, and (B) the same to the digit. "Moves": the loudness over a whole cycle, 5 to 95 %.

| | flow backward | boost's swing, kPa | the loudness moves: seat; engine bay; tailpipe, dB |
|---|---|---|---|
| 2.0 at 1610 | 39 % | 18 | 2.0; 2.1; 1.7, at 18 Hz |
| **2.0 at 1800** | 20 % | 30 | **9.0; 9.1; 4.4**, once in 1.7 s |
| 6.7 at 1290 | 38 % | 24 | 2.4; 1.4; 2.2 |
| **6.7 at 1415** | 14 % | 45 | **11.4; 15.3; 3.8**, once in 1.4 s |
| 6.7 at 1600 | none | 4 | 0.5; 0.7; 1.1 |
| tractor at 604 | 45 % | 22 | 2.3; 2.3; 4.0 |
| tractor at 700 | 37 % | 27 | 2.6; **14.8**; 3.3 |
| **tractor at 850** | 18 % | 46 | 2.8; **17.2**; 4.8, once in 1.7 s |
| tractor at 1000 | none | 27 | 0.7; 0.9; 2.1 |

- **Deep in it** (1610, 1290, 604) the flow turns back all the time: a steady growl, which a person would take for the engine's own note. **At its edge it comes and goes:** the engine quiet for most of a second, then barking for as long. With the bark there the engine bay has 13 to 31 dB more in each octave from 63 to 250 Hz than in its quiet half second. That a person hears with no comparison, from the seat on the 2.0 and the 6.7.
- **N4's files with v2 move it down and do not end it.** 2.0: 1800 is quiet (0.3 dB), 1610 is now the edge (8.5 at the seat). 6.7: 1350 and 1415 at the edge (8.2, 8.1; bay 14.6, 14.3). Tractor: 850 quiet, and the seat there; 604 and 700 at the edge in the bay (13.6, 15.1).
- **Who meets it:** a speed held at full pedal, so a hill in a high gear or a loaded tractor. *Judgement, MEDIUM for the tractor and the pickup,* whose work that is; and not v2's doing.

Not shown: other speeds than these, a hill driven, a cold engine; whether anyone takes the bark for a turbo's true surge, which it is.

Probes: `verg-shift-snap.cpp.txt` (with the flow in its log), `verg-knock-heard.cpp.txt` (`hold`).

## 86. The hot vee's two scrolls for the owner's ear, and four turbo builds held on `main`

**No verdict: `n4-vee-two-scrolls.patch` (303d5130) is held, and VER-F reads it. Asked by N4, 1 Jan.** MEASURED, 1 Jan, Linux, no ear. Heat: warm at the start, free after. Probe: `verg-sixth-and-held.cpp.txt`.

**(a) The vee, one scroll (`sim` ef0d1654) and two (its `content/` part over it; the manual's line does not apply on this tree: its text differs there).** In its car, floored in sixth from a steady 1500 rpm to 4000, a manual box set so that it holds the gear, three copies 11 ms apart, the middle, level -24. One scroll, then two:

| rpm | 1550 to 1750 | to 2000 | to 2250 | to 2500 | to 2750 | to 3250 | to 4000 |
|---|---|---|---|---|---|---|---|
| seat, LU | -42.0, -43.9 | -40.5, -42.5 | -40.1, -41.8 | -40.8, -40.0 | -39.7, -42.1 | -41.5, -43.3 | -40.0, -41.5 |
| **flutter at the seat, dB** | 1.9, 2.1 | 0.7, 0.9 | 0.8, **2.9** | 4.7, 5.4 | **6.3, 2.5** | 1.5, 1.1 | 1.2, 1.4 |
| tailpipe, LU | -39.1, -39.8 | -38.4, -39.1 | -37.6, -38.7 | -37.5, -37.8 | -36.8, -37.1 | -35.8, -36.5 | -34.7, -35.3 |
| flutter there | 1.6, 1.8 | 0.4, 0.4 | 0.4, 0.5 | 0.8, 1.3 | 1.7, 0.7 | 0.8, 0.4 | 0.5, 0.5 |
| air runs back, % of the time | 18, 18 | 30, 17 | 17, 19 | 22, 24 | 25, 8 | 3, 0 | 0, 0 |
| N m | 361, 445 | 431, 562 | 514, 675 | 621, 726 | 668, 738 | 704, 737 | 698, 708 |

"Flutter": the loudness over a whole cycle against its own middle over 2 s, 5 to 95 %. To 4000 rpm 13.5 s, then 11.8.

- **THE UNEVEN BEAT STAYS.** At the tailpipe the strongest tones (orders 1.5, 2.5 and 4) keep their shares within 1 dB at every speed; the first order, 12 to 17 dB under the whole, falls by 5 to 7 more. At the seat the strongest (the half, first, second and fourth) move by up to 5 dB. So N4's "within some 5 dB" holds for the strong ones.
- **1 to 2 dB quieter: yes.** Tailpipe 0.3 to 1.1 LU; seat 1.5 to 2.4, but 0.8 louder from 2250 to 2500, where it flutters.
- **IT FLUTTERS IN THE PULL, BOTH DO, at the seat and not behind the car:** some 5 to 6 dB at its most. One scroll does it from 2250 to 2750, for 2.3 s; two from 2000 to 2500, for 2.1 s. Lower in speed and a little shorter, not gone. *Judgement:* in the cabin a person hears it as a flutter of the turbos and may like it.
- **The ordinary pull through the gears** (section 82's; to fourth and 6800 rpm): no air runs back in either, none at the lift; seat 2.3 LU quieter with two, tailpipe 0.2; the snap's measure 7.9 and 6.9 at the seat, 4.2 and 5.5 at the tailpipe. Nobody would tell them apart by the shifts.
- **Eight clips are with the owner in my session** (sixth, and the gears; seat and tailpipe; one scroll and two; level 0), none committed.

**(b) Four builds floored and held, on `main` (d872f13f).** Floored at a lower speed for 8 s, drawn up at 100 rpm/s, 12 s there, 8 s read. "Beats": the same measure's 5 to 95 %.

| | flow backward | beats: seat; engine bay; tailpipe, dB | heard? |
|---|---|---|---|
| hot vee at 2000 (from 1000) | 36 % | 1.2; 3.9; 0.2 | a growl |
| **hot vee at 2400, 2600** (from 1800, 1950) | 34; 31 % | **9.4, 15.2**; 9.8, 17.0; 2.5, 3.7 | **YES: a hard flutter, 12 to 13 beats a second** |
| hot vee at 2800 | none | 0.8 | quiet |
| flat-plane at 2600 | 37 % | 0.7; 0.8; 0.3 | no beat; its own note covers it |
| **flat-plane at 3000** | 36 % | **7.1**; 7.7; 1.6 | **yes, the same flutter, 13 a second, under a loud engine** |
| flat-plane at 3300 | none | 0.2 | quiet |
| six at 1600; 2200; 2500, from 1000 | 33; 27; 23 % | 0.6; 2.0; 3.3, the bay 1.8; 1.6; 1.1 | a growl, a little uneven |
| the same six at 2200, from 1650 | none | 0.4 | quiet |
| V6 pickup at 1800; 2000, from 1000 | 31; 27 % | 0.3; 0.5, the bay 2.8; 2.6 | no |
| the same V6 at 1800, from 1350 | none | 0.1 | no |

- **On the vee the surge is most of what the driver hears:** the cabin is 11 to 12 LU louder at 2400 and 2600 than at 2800 (11 to 18 dB more from 63 Hz to 1 kHz). *Judgement:* a person would take it for a fault, floored in a high gear up a hill. MEDIUM. It is steady, unlike the diesels' coming and going, so nearer to a turbo's known flutter.
- **The flat-plane's: LOW.** The cabin 2 LU louder; few hold a flat-plane floored at 3000.
- **The six has two states at one speed,** as N4 has it: surging at 2200 it is 4 LU louder at the seat and 12 in the engine bay than when it is not, with the same torque within 1 %. Which one a driver gets hangs on where the pull began. A person hears the difference only if they meet both. LOW.
- **The V6: the same LU to 0.1 at the seat and the tailpipe either way.** Not heard.
- My 1650 start did not put the six into it, and 1000 did; so a figure of its "beats up to 2600" is for a climb from low down.

Not shown: other speeds, a hill driven, a nudge on (b) (one run each), the two scrolls with a leak, a bake.

## 87. `h2-rotary-key` `c45be21d`: the key after a pick

**GO.** MEASURED, 1 Jan, Linux, no ear. Over the window's files as I had them for section 83 (`sim` 022d17cf, then 3df675af with it); the real page's pick, a real host, warm. Five engines idling (V6, V8 5.0, V12, economy four, a two-rotor of `ref-16`), each made two, three and four rotors, switched off 0.1 to 7 s after, at rest some 3 s, the key for 1.5 s, 8.5 s watched: 105 a side.

- **It starts:** four rotors stopped 8 of 35 without it (the V8 5 of 7, off after 0.1 to 3 s; the V6 3 of 7), **0 of 35 with it.** Two and three rotors: 0 of 70 either way.
- **And it sounds like a start.** The V6 made four rotors, off after 1 s: 1153 rpm at the top; restarted after a long idle 1150; the same engine opened at rest and started 1277. The loudest hundredth of a second -26 dB, for -27 and -27. So with every engine: the flare is never over that of its own start by more than 160 rpm (two rotors on the economy four, 1038 for 879), nor louder by more than 1 dB. It catches in 0.4 s.
- **What it moves beside the cure:** a two-rotor picked and switched off within 3 s now flares to some 990 to 1040 rpm for 810 to 880 (on the V12 1150 for 1070); its own start goes to 880 to 920. Within 2 dB. *Judgement:* nobody notices.
- **The pick taken back** (at rest, and live before the switch; the V6 and the V8): the piston engine starts as if never picked, within 45 rpm. It does not crank on the rotors' air.
- **The case** is red without the line (H2's three, by me). MY BREAKS: half the air, half as much again, and the line for every engine, not the rotary alone: **all three green.** The first two say the value has room, not that the case is blind. The third: a piston engine made live would then crank on 0.15 and nothing says so. LOW, and nothing a person meets today.

Not run by me: the night case made anew (VER3's), a cold engine, the whole tier (H2 states it).

Probe: `verg-two-at-once.cpp.txt`, `VG_WHAT=offsoon`; `back`.

## 88. G's v3 candidate (the pipes' mean over one engine cycle), with N4's files: a read, two of three asked

**No verdict: not filed. STOPPED PART WAY AT THE OWNER's PAUSE (the lead, 12:02 UTC, 1 Jan).** MEASURED, 1 Jan, Linux, no ear: `g-pipe-mean-v3-cycle-mean.diff.txt` (74466b8e) over `sim` ef0d1654: be5a4276. Three trees, all with N4's files: (B), v2, v3. Section 82's pull and measure, level -24, the flow read every 2 ms.

**(1) THE 2.0 DIESEL STILL SURGES AT THE LIFT, IN 5 OF 8 COPIES** (v2 8 of 8, (B) none): the least flow -19 to -20 g/s in those, 41 in the other three (v2 -20 to -21; (B) never under 48); the boost's fall, the middle, 56 kPa in 50 ms (60; 26). The bark at the seat 7.8 dB, to 11.5 (v2 7.9, to 10.3; (B) 3.4). So v3 stands at the surge's edge where v2 was over it: the mean's lag is part of the cause, not the whole. Its 2-3 is safe, a little wider: least flow 58 g/s for v2's 48; seat 2.7 dB (3.6), tailpipe 6.6 (8.7; (B) 3.6).

**(2) THE THIRTEEN** (twelve pulled, as section 82; the tractor takes no shift by a press; the middle of 3 copies, 8 of the diesel, 6 of the flat-plane, one of the three automatics), (B), v2, v3:

| | seat 1-2 | seat 2-3 | tailpipe 1-2 | tailpipe 2-3 |
|---|---|---|---|---|
| 2.0 diesel | 3.8, 3.7, 3.9 | 2.8, 3.6, 2.7 | 4.2, 7.8, 5.5 | 3.6, 8.7, **6.6** |
| flat-plane V8 | 4.0, 5.6, 3.9 | 3.9, 5.4, 4.6 | 4.5, 5.9, 4.7 | 3.5, 3.3, 4.8 |
| the same, level 0 | 3.6, 5.6, 3.9 | 3.8, 4.0, **4.6** | 4.1, 4.5, 4.8 | 3.2, 3.6, 4.5 |
| rally five | 8.0, 3.1, 4.0 | 10.3, 6.2, 5.9 | 7.7, 6.7, 6.0 | 10.2, 5.0, 7.3 |
| boxer four | 3.1, 3.2, 3.2 | 2.9, 3.3, 4.0 | 3.5, 5.2, **6.2** | 3.9, 3.9, 2.9 |
| turbo rotary | 4.6, 4.0, 3.5 | 4.0, 6.3, 3.5 | 7.3, 4.7, 4.3 | 9.1, 5.3, 3.2 |
| kei three | 2.9, 2.8, 2.1 | 2.3, 6.6, 4.5 | 2.9, 4.4, 4.4 | 4.4, 4.3, 3.2 |
| three 1.0 | 2.4, 4.2, 2.8 | 2.3, 4.2, 3.2 | 3.7, 3.2, 2.5 | 3.7, 3.9, 3.5 |
| turbo four | 2.8, 5.2, 3.5 | 3.0, 2.5, 2.9 | 3.1, 7.3, 4.4 | 3.1, 3.3, 2.7 |
| twin-turbo six | 5.1, 4.1, 4.0 | 3.7, 3.6, 3.9 | 3.4, 4.2, 4.8 | 3.6, 2.9, 4.3 |
| hot vee | 3.3, 2.5, 3.2 | 4.1, 2.2, 2.6 | 2.4, 3.0, 3.2 | 4.3, 3.9, 3.8 |
| V6 pickup | 3.1, 2.7, 3.3 | 2.6, 3.1, 2.9 | 4.4, 5.5, 2.4 | 3.5, 2.1, 2.3 |
| pickup diesel | 3.3, 3.5, 2.8 | no third | 4.6, 3.6, 4.4 | |

- **Over 6 dB where (B) is not: two, both at the tailpipe and both by a little:** the 2.0 diesel's 2-3 (6.6) and the boxer's 1-2 (6.2; 3.5 on (B), its copies 3 to 8). None at the seat. v2 had four: the diesel's two, the turbo four's 1-2 (7.3) at the tailpipe and the kei's 2-3 (6.6) and the rotary's (6.3) at the seat, and v3 mends all but the diesel's 2-3.
- **The flat-plane's 2-3: as v2's within the copies' spread** (4.6 for 4.0 at level 0). Its lift is mended: 2.2 at the seat for 5.1, (B) 2.9.
- **v3 is the calmer engine with no shift in it too:** the plain pull's own roughness comes back near (B)'s on the flat-plane, the hot vee (seat 5.2 to 3.0), the V6 (6.0 to 4.0) and the turbo four (tailpipe 6.6 to 4.1). The levels are v2's within 0.6 LU at -24.
- **The rally five on v2 with N4's files turns its air back at the 1-2** (-60 g/s in at least one of three copies); on v3 it does not (143). On (B) neither.
- *Judgement:* v3 is the better form on every build but one matter, the diesel's lift, which it betters and does not end. That stays MEDIUM.

**(3) The hot vee's -4.1 dB at 500 Hz: NOT READ.** G's figure is held at 0.85 of the redline (712 rad/s: 5780 rpm). My runs (sixth from 1500; held at 3000, 4500, 6000; then 5600, 5780, 5900) were stopped part way and nothing of them is used.

### Where I stand at the pause
- **Done, pushed and sent:** sections 82 to 87. **This section has been sent to nobody:** the lead and G are owed it, N4 the rally five's line and the diesel's lift.
- **Running at the pause:** the vee's runs, stopped by me. Nothing of mine runs; no watcher or reminder is set.
- **NEXT STEP:** (3): `verg-sixth-and-held.cpp.txt`, jobs `held 5600`, `5780`, `5900`, cameras 4 and 0, on v2 and v3 with N4's files; the octaves, then whether a person hears it.
- **Then:** the diesel's lift on whatever G or N4 makes of it; G's v3 when filed; a hard knock at full pedal, in the bay and the seat, once S1 lets the ring out (N3's page `n3-knock-sound.md` has the real figures); the lead's listening check on the final order; `EngineTest.cpp:636`, `:637`, `:891` after the bake.
- **Come in as the pause was called, NOT BEGUN:** HEAT's `heat-build-whole.patch` (5b10d997, tree d5a89a41, window (C), behind one-road v4; `heat-build-whole.md` 5): a model switch flipped and another field of its section written 1 to 5 ms later: is it heard as one switch, no louder than the switch alone (`verg-model-flip.cpp.txt` is the start of a probe). And N3's real figures for a turbo's air against its engine (`n3-turbo-air-balance.md` section 8, 7b32edd6), to hold section 82 (d)'s rows against, roar and hiss apart: by N3's reading my bay rows' hiss is some 10 dB too loud and the five small cars' roar at the seat fails.
- **With the owner:** fourteen clips (six of the flat-plane's shift, eight of the hot vee's scrolls). No answer yet on either. They were made on v2, not v3.

## 89. Not shown

macOS and Windows; a hand's own pointer (`shell.window.edit` sends SDL's events to a real window); a person's eye or ear; the bore, the stroke or the rod dragged with the engine running; each patch without the others.

*How the breaks were run:* on the first stack, each alone, rebuilt, over the `ui.valves.*`, `ui.engine.*` and `ui.frame.*` cases without the pictures; the shared handle's own nineteen were not built in that tree, so they are not in these results, except for `amberOn`, run over all 142.
The same cases pass unbroken. Three breaks that the compiler refused were made again another way. Those of sections 5 and 6 were run on the second stack with the head's four patches and the second lobe, over the same cases and `build.lobe.free`.
