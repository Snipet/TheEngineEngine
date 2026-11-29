# B: keys while typing (item 3) and GARAGE's load asking (item 4), 29 Nov

From the owner's Claude Desktop report (docs/handoffs/owner-desktop-link-report.md, 4.2 and 4.6). The patch,
`docs/handoffs/patches/b-keys-garage.patch`, holds B's two commits; it goes on the landed sidebar stack (cf1a87eb)
after U1's `u1-keys-to-text.patch` (two commits: the kit's select-all, then `AppFrame::keysToText`).

    git am docs/handoffs/patches/u1-keys-to-text.patch docs/handoffs/patches/b-keys-garage.patch   (on cf1a87eb)

`b-keys-garage.patch`: 36588 bytes, sha256 `b88d8f8cfc218a23dc7bed892f3cc346c1758056a6089f6d058b8c4a1101e401`,
two commits: d9ee276c (item 4), 64dc9f40 (item 3), on cf1a87eb + U1's a80bac28 (patch sha256 93b1ac2e...bddc: 74739da0 kit, a80bac28 frame).

**Tier, on exactly cf1a87eb + 74739da0 + a80bac28 + d9ee276c + 64dc9f40 (29 Nov, Linux x64, this container):**
- plain tree (`cmake --preset dev`, TEE_BUILD_APP=OFF, no libsecret, no libcurl): everything built; the whole default
  tier 605 of 605, first run.
- app-on tree (TEE_BUILD_APP=ON, no libsecret, no libcurl): everything built; the shell suites 62 of 62 (shell.app.cases
  with the key and GARAGE cases, shell.window.wake among them).

## What it does

**Item 3, no key drives the car while a text field has the keyboard.** The window's order (the window's commands,
the audio device, then the driver) leaves Main's lambda for `app/WindowEvents.h`, the only copy. Before each key and
once a frame it tells the controls whether a field has the keyboard (`Shown::keysToText`, U1's
`AppFrame::keysToText`); while one has, the controls let go of what the keyboard held and every key goes on to the
field. FunkGui's host takes Return and Space from the key event alone, so a key the driver took never reached a field
in any form: that was the lost space and the Return that started the engine.

**Item 4, GARAGE asks before a whole load over unsaved changes.** LOAD THIS BUILD over unsaved changes asks the
frame's question (LOAD or KEEP, the one Claude's load asks); KEEP leaves the build exactly as it was. Its engine, its
car, its tune (and a part file) stay one undo step, never asked.

## The cases

- `tests/shell/app/KeysTypingTest.cpp`: real SDL key and text events through `WindowEvents`, on to the frame as
  FunkGui's desktop host delivers them, GARAGE's Save As opened by the frame's own click. "V8 e" typed, Return saves;
  Return held as a field opens; W held as a field closes. On today's order it fails as the owner saw: "V8e", the
  handbrake at 0.33, E shifting, Return starting, W driving.
- `tests/shell/app/GarageLoadTest.cpp`: over the application's own frame: asked, KEEP keeps, LOAD loads; nothing
  unsaved loads at once. With the question off the first fails.

## For the owner to try (Mac and Windows)

1. Start the engine (Return, or START) and let it idle; open GARAGE and choose your current build.
2. Click "Save as" and type a name with a space and an E in it, e.g. "Test E 2".
3. Press Return.
4. It should save under exactly that name, with the space; the engine keeps idling: nothing starts, stops or shifts.
5. Tell us if any of that differs, and on which machine.

Not run on a real keyboard: tested through SDL events in a test, on Linux only.
