# The engine card: Claude starts and stops the engine (card A and B, 30 Nov)

The owner's ruling, 29 Nov: "Yes, allow Claude to start and stop the engine." The proposal as approved (the lead,
19:27): `Source::assistant` presses `Action::start` through the Driver as a person's Return does, nothing else writes
the ignition; a token released on every way out, the Driver's own limit behind it; never against another source
holding start ("the owner took the key"); words and no press for already running, stopped or starting; refused in
words while the window does not tick; NOT refused because a text field has the keyboard (the chat's own line).

`docs/handoffs/patches/b-engine-card.patch`: six commits on d408fc02, each author's own. 74637 bytes, sha256
`a26fe7bfc14c92f55e95d8cb48f256151cd1bfdeeab954e0e362f41d9bb75709`.

1. 8e6090da (card A) assistant: EngineHands and waitingOn reach the tools (the seam).
2. 829dfdfa (card A) assistant: the `engine` tool, and get_status's settled.
3. fa609607 (B) shell/input: Claude's own press of the start key (Controls::assistantPress, its release, outcome,
   engineState, engineRpm; the status line names Claude for 10 s).
4. 02fe6a6c (B) app: SessionParts::engine filled from the window's Controls.
5. 11f053de (B) app: SessionParts::waitingOn is AppFrame::waitingOn (item 9's other half).
6. 0d44fcbd (B) tests: case (k), the chat's line holding the keyboard.

## The cases and their edits (B's side)

ControlsTest, "Claude's start key", over the stand-in engine; each fails under its edit (run):
(a) press removed; (b) the stop held only a tap; (c) the hold check removed; (e) the status note removed;
(f) the "already" check removed; (g) the take removed; (h) the release removed; (i) the stillness check removed;
(k) a refusal for typing put back. EngineChatTest (k) over the app's own frame and Controls, with the window's own
order: the chat's line clicked and typed in, the engine tool called as the chat's turns call it: the engine runs, the
line keeps the keyboard and its text; with the typing refusal put back it fails (:127, :128). Card A's cases (d) and
(j) and its own (a)-(k) against a fake EngineHands are in commit 2.

Read for Windows and macOS: no platform code in the new tests (std::async and std::thread only); no page kept across a
tick (the chat's line read from the accessibility each time; only the frame is kept).

## Tier

On 1a864c4f + a9809596 (the windowTicking commit without the lead's one-line REQUIRE) + these six (29 Nov, Linux x64):
- plain tree (`cmake --preset dev`, TEE_BUILD_APP=OFF, no libsecret, no libcurl): the whole default tier 620 of 620.
- app-on tree (TEE_BUILD_APP=ON, no libsecret, no libcurl): the shell suites 63 of 63.
On exactly d408fc02 + these six (the only difference: that REQUIRE, three lines of a test): tee-shell-app-tests whole
18 cases, 317 assertions, and the controls' engine case 34, all passing; lint clean.

Not run: Windows and macOS (no link on Windows in this version: the tool answers there as tee-mcp does); a real owner
asking in Claude Desktop with their speakers on.
