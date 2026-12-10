# Accessibility: a tree for screen readers and screen control (a proposal with a spike, not a build)

*U5, 10 Dec 2026 (times by `date -u`). The owner's desktop report (docs/handoffs/owner-desktop-link-report.md, table
item 11; report 4.1, 7.4 and 7.5): accessibility labels on the nav buttons, fields, dropdowns and dyno readouts, and
clicks that reach the window when it is not the key window. Since that report Claude Desktop drives the app by its
tools (tee-mcp), so screen control is the fallback; a person with a screen reader has nothing at all today. Where it
is built is the lead's decision after this page. Nothing here is built; nothing of FunkGui, app/ or ui/ was changed.*

## 1. What exists

**The window.** `app/Main.cpp:734` makes FunkGui's `funkgui::desktop::DesktopHost` over the frame and calls
`host.open()` (line 786). The host (FunkGui 0.28.0, pinned at `19d06ab7`, `cmake/TeePins.cmake`; read from
`~/.tee-deps/src/funkgui-0.28.0`) is one SDL3 window (SDL 3.4.20) drawn by bgfx: Metal on macOS, Direct3D 11 on
Windows, Vulkan on X11 on Linux. Its header says it plainly: `announce()` and `a11yFocus()` do nothing, "this release
has no accessibility mirror" (`include/funkgui/desktop/DesktopHost.h:54`, and the list of what is not there, line 71).
To the system the window is one drawn canvas: VoiceOver, Narrator and Orca find a window with a title and nothing in
it. FunkGui's rules bind any change there: `src/desktop/` has no Objective-C (macOS's Metal layer comes from SDL's C
calls), `include/funkgui/desktop/` is plain C++ with no SDL and no bgfx header, SDL is pinned by tag and commit and
fetched by git ("a pin never becomes an archive URL"), a public header is API (the FunkGui lead approves it).

**The model is already there.** FunkGui's `Panel` has had an accessibility model since its JUCE days
(`include/funkgui/a11y/A11yItem.h`): `Panel::accessibility(std::vector<A11yItem>&)` lists one item per operable or
readable thing (id, parent, role, bounds in logical px, title, description, help, value as spoken, `v`/`lo`/`hi`/`step`
for a value, enabled, read-only, checkable/checked, table geometry), `a11yRevision()` bumps when items come, go or
move, and `a11yAction(id, press | toggle | setValue | increment | decrement | showMenu | focus, value)` acts on one.
The JUCE host turns that list into invisible components for VoiceOver (`gpu/A11yBridge.h`); the desktop host does not.
`a11yDumpLine` prints an item as one line, and the kit's tests already read the tree through `HeadlessHost`.

**What the app's frame publishes today.** Dumped from the real frame (a throwaway view test over `AppFrame` at
1280 x 800, not committed; tip 3605efe7): 48 items on ENGINE and 48 on DYNO, every one named but two.

| Part | Items (role) | Owner |
|---|---|---|
| the top bar | the build's name and its line (text, read-only), the audio state, Load ("31 % of a core, ok"), Output and Limiter (meters with dB), Settings, Undo, Redo (buttons) | U1 |
| the rail | the eleven workspace buttons, GARAGE to SCOPE, the shown one checked | U1 |
| the inspector | the page as a list ("Fields", "11 fields") and its rows: choice buttons with their help, the combo boxes (Layout "V8", Cycle "Four-stroke"), sliders (Cylinders 8) | J2's GuiPanel, U2's pages |
| the cockpit | Start, BENCH; Engine speed (meter, "5010 rpm"); Gear, Speed, Boost, Lambda, Coolant, Oil (text with units); Thr, Brk, Clu (meters, %) | U1 |
| the dyno ribbon | "Predicted torque and power" (read-only, "674 Nm @ 4000   318 kW @ 5000") and Fold | U1 |
| the stage | each workspace's kit widgets: DYNO's Engine/Chassis, From/To/Rate/Pedal (sliders with "1500 rpm"...), Sweep/Steps, Start run, Stop, the run's Name (editable text), Copy CSV, None/Boost/Lambda/Advance; ENGINE's Live/Slow/pace and its tabs | each package |
| dialogs | AskDialog, KeyDialog, TryFirst publish theirs | U1, card A |

`a11yAction` reaches every one of them (`ui/kit/widgets/Board.cpp:321`: press, a slider's value, focus), so a bridge
needs no new verbs.

**What is drawn with no structure behind it:** the stages' pictures and readouts that are not kit widgets (SCOPE's
readout bar and plots, GARAGE's cards, the dyno chart's peaks and cursor, ENGINE's block and firing ring, LISTEN's
plan, TUNE's map as cells); the menus (FunkGui's `MenuOverlay`, the host's own, outside the Panel's tree, though its
open levels are readable: `MenuOverlay::levels()`); the hover help box; the chat's history as more than its text.
Two holes in what is published: a kit widget's `setHelp` sentence (hover help, 25 Nov) is not copied into its
`A11yItem::help` (`Button::accessibility`, `ui/kit/widgets/Basic.cpp:122`), and an inspector control's help
(`GuiPanel`'s `Options::help`, which its tooltip shows) is not either: "Cylinders" has a tooltip and no help in the
tree. Both are a line each in the kit.

## 2. The routes

**(a) AccessKit behind one seam in FunkGui's DesktopHost.** AccessKit (Rust, with C bindings: `accesskit-c`) speaks
UI Automation on Windows, NSAccessibility on macOS and AT-SPI over D-Bus on Linux, and ships an SDL example of its
own. The host would map `Panel::accessibility()` to AccessKit nodes on a change of `a11yRevision()` (and values at
10 Hz or less, as the JUCE bridge does), and turn AccessKit's action requests into `Panel::a11yAction` on the main
thread. Attaching: macOS `accesskit_macos_subclassing_adapter_for_window(SDL's NSWindow pointer)`, a C call with a
`void*` (no Objective-C in FunkGui: its rule holds); Windows `accesskit_windows_subclassing_adapter_new(HWND)`;
Linux `accesskit_unix_adapter_new` (no window handle: the root window's bounds are given, X11 only). All three come
from SDL's window properties, which the host already reads for bgfx.

What it costs as a dependency, read from `accesskit-c` at tag 0.24.0 (`ce2ce6f4`), cloned by git:

- **A Rust toolchain in every build that has the window** (Rust 1.87 or later, Cargo, through AccessKit's CMake):
  none of our three CI systems has one today (`.github/workflows/build.yml` names no Rust). Its own releases are
  prebuilt static archives per platform, but our rule (TeePins: fetched by git at a commit) and FunkGui's ("a pin
  never becomes an archive URL") rule those out.
- **Crates from crates.io**, 155 packages in its `Cargo.lock` across all platforms (Linux's adapter alone brings
  zbus, the atspi crates and an async executor). Cargo checks each against the lock's SHA-256, which is as strong as
  a git commit, but it is a second registry fetched at build time; `cargo vendor` into a repository of our own would
  make it one git fetch. The lead rules which.
- **Licence**: MIT OR Apache-2.0 (its own `deny.toml` allows only permissive licences for its crates): compatible
  with FunkGui's and our GPL-3.0.
- **Size**: not measured here (its build was not run: section 5). A static library linked into the app.
- **Threads**: the Unix adapter calls its handlers from its own thread; actions must be posted to SDL's loop (the
  host's wake event exists for this).

Serves a screen reader on all three systems, and screen control (an agent finds "ENGINE" by name and presses it
through the system's accessibility API, focused or not). Cannot: make a drawn picture readable (a plot is one item
with a value, unless its owner lists more); Wayland (AccessKit's root bounds are X11's, and the host is X11-only too).

**(b) Our own macOS code (NSAccessibility).** An `NSAccessibilityElement` per item, attached to SDL's NSView. It
needs Objective-C, which FunkGui's `src/desktop/` forbids, so it lives in app/ (B's) or a new FunkGui folder by the
lead's leave; no new dependency. Serves VoiceOver and macOS screen control only; Windows and Linux get nothing, and it
is the code AccessKit's macOS adapter already is, written again and kept by us.

**(c) Nothing at the system's level; a tool that answers what is on screen.** tee-mcp gets one more tool, say
`list_controls`, returning the frame's `A11yItem`s (name, role, value, rectangle in window px) and `press_control` /
`set_control` by name through `a11yAction`. Cheap: the list and the actions exist; the link exists. Serves Claude
(by name, not by pixel) and nothing else: no screen reader, no person. It also removes most of the reason for screen
control at all.

| | Screen reader | Screen control by the system | Claude by tool | New dependency |
|---|---|---|---|---|
| (a) | macOS, Windows, Linux (X11) | yes, all three | through the system | AccessKit + Rust toolchain + crates |
| (b) | macOS only | macOS only | through the system | none (Objective-C of ours) |
| (c) | no | no | yes | none |

U5's recommendation: (c) now (a card-A tool over what exists), and (a) as the real answer, once the lead rules on
Rust in CI; (b) only if (a)'s toolchain is refused and macOS alone is wanted.

## 3. The node model the frame publishes

It is FunkGui's `A11yItem`, unchanged: role, name (`title`), value (spoken), `v`/`lo`/`hi`/`step`, bounds, enabled,
read-only, checked, help, and the actions press, set a value, increment, decrement, focus. No new type.

- **Who fills it.** The frame (U1): the rail, the top bar, the cockpit, the ribbon, the dialogs (done). The kit (J2):
  each widget (done but the help) and GuiPanel's rows (done but the help). Each workspace: its kit widgets (done),
  and an item per drawn readout that a person reads (new, per package: SCOPE's readout bar, GARAGE's cards, the
  dyno's peaks).
- **When it is rebuilt.** As today: `a11yRevision()` bumps when items come, go or move; the bridge rebuilds the
  structure then and updates values at 10 Hz or less. A workspace that lists a new item bumps it (Board does: `bump()`).
- **The first slice worth shipping**: the bridge in DesktopHost (FunkGui, the lead's pull request) carrying what the
  frame already lists: the workspace buttons, the top bar's name, Settings, Undo and Redo, the inspector's rows and
  buttons, the cockpit's Start and readouts (the status line), and each stage's kit buttons; plus the two help holes
  closed in the kit (J2). The dyno's peaks as an item (U4) next; the drawn stages after.

## 4. How each platform is proved, not claimed

- **Every system, in-process, no permission:** the mapping from `A11yItem` to AccessKit nodes is a pure function, and
  `accesskit-c` has getters (`accesskit_node_role`, `accesskit_node_label`, `accesskit_node_numeric_value`,
  `accesskit_node_supports_action`): a FunkGui `fg.*` test builds the tree from a Panel's list and reads it back. That
  proves the tree we hand over, not what a reader hears.
- **Linux CI:** a session D-Bus (`dbus-daemon --session`) and the AT-SPI registry (`at-spi2-core`) under Xvfb, then
  a reader in another process (pyatspi, or `accerciser`'s library) lists the window's children by name and role and
  invokes "ENGINE"'s action. Needs the packages on the runner (apt, allowed); this container has dbus-daemon and
  Xvfb but no registry and no working pyatspi (section 5).
- **Windows CI:** UI Automation is readable from another process without a permission
  (`System.Windows.Automation` in PowerShell): a step that opens the app and lists the window's elements by name.
  Whether GitHub's Windows runner gives a desktop session that UIA sees is to be tried, not assumed.
- **macOS CI:** reading another process's accessibility tree needs the reader to be trusted in System Settings
  (Privacy, Accessibility); a runner cannot grant that without a person, so only the in-process test runs there.
- **Only a person can say:** what VoiceOver and Narrator speak, in what order, whether the rotor finds the rail,
  whether a slider moves by a sensible step. The owner on the Mac, once, with a short script; Narrator likewise if a
  Windows machine is at hand. The app's macOS and Windows behaviour is never claimed from Linux.

## 5. The spike (what ran, what did not)

`docs/plan/accessibility/spike_sdl_accesskit.cpp`: an SDL3 window, three of the frame's real items (the ENGINE button,
the Cylinders slider, the Engine speed readout, copied from the dump) mapped to AccessKit nodes under a window node,
the Unix adapter fed the tree, and an assistive technology's action carried to SDL's loop as a user event where the
host would call `Panel::a11yAction`.

- **Ran, 20:47 to 20:49 UTC:** `git ls-remote` and `git clone --branch 0.24.0` of
  `https://github.com/AccessKit/accesskit-c.git` (commit `ce2ce6f463609c61b96f4b35bb7d85b609c15f1c`): the network
  allowed it. The spike compiled with `-std=c++20 -Wall -Wextra -fsyntax-only` against its checked-in header,
  SDL 3.4.20's headers and FunkGui 0.28.0's `A11yItem.h`, with no diagnostic (GCC 13.3).
- **Did not run:** building `accesskit-c` (its CMake drives Cargo, which fetches its crates from crates.io and runs
  their build scripts). The session's own permission policy refused running that downloaded build; I did not work
  around it. So the spike was not linked, no window opened, and nothing was read back over AT-SPI. Reading back would
  also need `at-spi2-core` and a working pyatspi in the container, which it does not have.
- **What it does show:** the C API carries every field the frame publishes (role, label, description, value, numeric
  value with range and step, toggled, read-only, disabled, bounds, actions) and attaches to an SDL window with plain C
  calls on all three systems, so FunkGui's no-Objective-C rule holds.
- **To finish it** (a session allowed to run Cargo): build `accesskit-c` 0.24.0 with its CMake, link the spike,
  run it under `scripts/xvfb-run.sh` with a session bus and the AT-SPI registry, and list its children from pyatspi.

## 6. The click while the window is not the key window

SDL drops the click that activates a window unless `SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH` is "1" (SDL 3.4.20: macOS's
`acceptsFirstMouse:` reads it, Windows' `WIN_ShouldIgnoreFocusClick`, X11's within 10 ms of the focus event); it can
be set at any time and is read at each click. Neither the app nor FunkGui sets it, so today a click on the window from
behind only raises it, silently: the report's 7.5.

- **Where:** the application, before `host.open()` (`app/Main.cpp:786`), which is card B's file:
  `docs/plan/accessibility/b-clickthrough.patch` (one hint, a comment; applies to tip 3605efe7 with `git apply`; not
  compiled here: this build has `TEE_BUILD_APP` off). An option of FunkGui's host (`Options::clickThrough`) would serve
  every FunkGui application but is API (the FunkGui lead's); the app's one line needs nobody else.
- **What a person feels with it on:** the first click on the window from behind both raises it and acts: a button
  presses, a slider starts its drag, START starts the engine. Every edit is one step of undo; START is not an edit.
- **Recommendation:** on (card B applies the patch). It is what the report asks, it makes an agent's synthesized click
  land, and nothing it does is unrecoverable. If the owner finds START pressed by accident, the narrower form is to
  pass the activating click to everything but START (the frame would read SDL's focus event): not proposed now.
