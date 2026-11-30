# The engine card: Claude starts and stops the engine (card A and B, 30 Nov)

The owner's ruling, 29 Nov: "Yes, allow Claude to start and stop the engine." The proposal as approved (the lead,
19:27): `Source::assistant` presses `Action::start` through the Driver as a person's Return does, nothing else writes
the ignition; a token released on every way out, the Driver's own limit behind it; never against another source
holding start ("the owner took the key"); words and no press for already running, stopped or starting; refused in
words while the window does not tick; NOT refused because a text field has the keyboard (the chat's own line).

`docs/handoffs/patches/b-engine-card.patch`: nine commits on d408fc02, each author's own (the first six as the lead
read them, then the mend for the lead's 00:18). 109967 bytes, sha256
`ab96eaddee26995d6ba40f1a556cb6f174c9a80ce21c6535b3395e040b8119d7`.

1. 8e6090da (card A) assistant: EngineHands and waitingOn reach the tools (the seam).
2. 829dfdfa (card A) assistant: the `engine` tool, and get_status's settled.
3. fa609607 (B) shell/input: Claude's own press of the start key (Controls::assistantPress, its release, outcome,
   engineState, engineRpm).
4. 02fe6a6c (B) app: SessionParts::engine filled from the window's Controls.
5. 11f053de (B) app: SessionParts::waitingOn is AppFrame::waitingOn (item 9's other half).
6. 0d44fcbd (B) tests: case (k), the chat's line holding the keyboard.
7. 67529cff (B) shell/input: the mend. engineState says "stopping" while Claude's stop is held, and "running" for a
   key held on a running engine until the engine says it stopped (the owner's hold of Return no longer reads as
   "starting"). A second press during either of Claude's presses is told "Claude's press of the start key is still
   down". A stop asked while the key has not come up from the last press (the Driver's startLeast, or a crank that
   just caught) is refused in words, because the Driver would see no new press. The status line says "Claude pressed
   start" or "Claude is stopping the engine" at the press. Once the engine says so, it says "Claude started the
   engine", "Claude stopped the engine", "the engine did not start (Claude pressed start)", "the engine did not stop
   (Claude's press)", or "the owner took the key from Claude's press".
8. 3ad84ef1 (B) tests: case (k) goes on: get_status during the owner's stop hold, and Claude's stop's line.
9. 3e9fe70a (card A) assistant: "stopping" in the tool's and get_status's words; the tool's own "already starting"
   short-circuit gone (the press answers); a refusal beginning "already" is an answer, the rest are errors; the card
   only for what happened. (Card A's a-engine-mend.patch, sha256 684a2614..., applied with git am, re-signed.)

## The cases and their edits (B's side)

ControlsTest, "Claude's start key", over the stand-in engine; each fails under its edit (run):
(a) press removed; (b) the stop held only a tap; (c) the hold check removed; (e) the status note removed;
(f) the "already" check removed; (g) the take removed; (h) the release removed; (i) the stillness check removed;
(k) a refusal for typing put back. EngineChatTest (k) over the app's own frame and Controls, with the window's own
order: the chat's line clicked and typed in, the engine tool called as the chat's turns call it: the engine runs, the
line keeps the keyboard and its text; with the typing refusal put back it fails (:127, :128 in commit 6; :129, :130 after commit 8). Card A's cases (d) and
(j) and its own (a)-(k) against a fake EngineHands are in commit 2.

The mend's cases (ControlsTest, "a stop's hold is stopping, a second press is still down, the line says what came of
it", and the first case's lines updated; EngineChatTest (k) continued). Each edit was run, and these are the lines it
fails at:
- the lead's edit (the still-down refusal removed): ControlsTest :746, :748 (a second start, then a stop, during the
  start's tap) and :763, :765 (a second stop, then a start, during the stop's hold).
- the old engineState: ControlsTest :759 ("stopping" during the stop's hold, 30 frames of it) and :673-:678;
  EngineChatTest :171 (get_status during the owner's hold says "starting") and :186.
- the old note (set to "started" / "stopped" at the press): ControlsTest :625, :628, :652, :688, :689, :766, :767,
  :788, :793, :794; EngineChatTest :187.
- no did-not-start line: ControlsTest :793 (a crank that never catches: the stand-in's state held off).
- no taken line: ControlsTest :688.
- no refusal while the key is not up: ControlsTest :674, :675, :678.
Through the tools a second call cannot run during Claude's own press: the session's inbox runs jobs one at a time
("nothing after it first"), so it waits for the first job. The press's words are therefore cased on the Controls,
and on card A's fake key in A's commit 9. The get_status fault is reachable in the app through the owner's own hold,
and EngineChatTest :171 is that case.

Read for Windows and macOS: no platform code in the new tests (std::async and std::thread only); no page kept across a
tick (the chat's line read from the accessibility each time; only the frame is kept).

## Tier

On exactly d408fc02 + these nine (30 Nov, Linux x64, this container); lint clean (579 sources):
- plain tree (`cmake --preset dev`, TEE_BUILD_APP=OFF, no libsecret, no libcurl): the whole default tier
  (`ctest -LE nightly -j4`) 621 of 621.
- app-on tree (TEE_BUILD_APP=ON, no libsecret, no libcurl): `ctest -R '^shell\.'` 36 of 37. The one that failed is
  shell.window.twostage, a NIGHTLY test (outside the tier of record), and it also fails run alone. Its script wants
  valve.stageSpeed > 628 (6000 rpm), and two-stage-cam-20.json switches at 612.6 (5850 rpm, as the build's own note
  says). None of the nine commits touches content/, sim/ or tests/shell/scripts: it is the base's.

Not run: Windows and macOS (no link on Windows in this version: the tool answers there as tee-mcp does); a real owner
asking in Claude Desktop with their speakers on.
