# FG1: the test rigs press keys and type text through HeadlessHost

*Card FG1 of `docs/plan/fg-funkgui-029.md`, branch `claude/funkgui-029`, on the pin `cbda3525` (FunkGui `b9690f4`).*

## 1. The page before any rig changes (17 Dec)

### The card's premise, corrected

"No test here calls `HeadlessHost::keys()` today" is not so: **212 lines already call it**, 80 directly and 132
through two copies of one helper, `typeKeys(host, "a b enter")` (space-separated words, `enter` turned into
`return`, then `host.keys(...)`): `tests/ui/WidgetTests.inc:6` (tee-ui-tests) and `tests/ui/views/Main.cpp:141`
(tee-view-tests, declared in `views/ViewKit.h:51`). What is true is that **no test reads `log.keysIgnored`**, so a
mis-named key in any of the 212 sends nothing and fails nothing. A static scan of every literal against the grammar
of `src/panel/HeadlessHost.cpp` (`keyFromToken`) finds none mis-named today; the run with the check in place says
the same or names them.

### Every place a rig sends keys (at `753c742`)

Through `host.keys()` already, 212 lines (file: lines):

| program | file | how | lines |
|---|---|---|---|
| tee-ui-tests | `tests/ui/Tests.cpp` | direct | 8: 422-433, 478, 527 |
| tee-ui-tests | `tests/ui/WidgetTests.inc` | typeKeys | 34: 109-644 |
| tee-ui-tests | `tests/ui/InspectTests.inc` | typeKeys | 68: 49-1220 |
| tee-ui-tests | `tests/ui/BindTests.inc` | typeKeys | 12: 203-417 |
| tee-view-tests | `tests/ui/views/FrameTests.cpp` | direct 45, typeKeys 8 | 53: 276-2278 |
| tee-view-tests | `tests/ui/views/TuneTests.cpp` | direct 5, typeKeys 5 | 10: 66-477 |
| tee-view-tests | `tests/ui/views/GarageTests.cpp` | typeKeys | 4: 118, 122, 274, 348 |
| tee-view-tests | `tests/ui/views/DynoTests.cpp` | typeKeys | 1: 170 |
| tee-ui-build-tests | `tests/ui/build/RowsTests.cpp` | direct | 11: 123-444 |
| tee-ui-build-tests | `tests/ui/build/BoreFloorTests.cpp` | direct | 7: 27-29, 64, 99, 104, 109 |
| tee-ui-build-tests | `tests/ui/build/EngineSidebarTests.cpp` | direct | 2: 507, 511 |
| tee-ui-build-tests | `tests/ui/build/InspectTests.cpp` | direct | 1: 324 |
| tee-ui-build-tests | `tests/ui/build/TuneFuelTests.cpp` | direct | 1: 70 |

By hand-built `KeyEvent`, 18 sends at 16 lines:

| file:line | what | onto keys()/type()? |
|---|---|---|
| `tests/ui/views/FrameTests.cpp:2484` | "sk-ant-" a character at a time, `f.key(ch(c))` (frame.chat key dialog) | **moves**: `type("sk-ant-")` (the host's Panel is `f`) |
| `FrameTests.cpp:2486, 2504` | Ctrl-V (`mods.ctrl`) | **moves**: `keys("ctrl+v")` |
| `FrameTests.cpp:2489` | `CHECK(f.key(ctrl+z) && ...)`: the Panel's answer is the requirement | **stays**: keys() returns nothing |
| `FrameTests.cpp:2497, 2505, 2510` | Enter, Enter, Escape | **moves**: `keys("return")`, `keys("escape")` |
| `FrameTests.cpp:2555` | `CHECK(f.key(ctrl+z) && f.askOpen() ...)` (frame.ask): the answer again | **stays** |
| `FrameTests.cpp:2559, 2570, 2576, 2578` | Enter, Escape, Tab, Enter | **moves** |
| `FrameTests.cpp:2677` | Escape closes the part card | **moves** |
| `tests/ui/InspectTests.inc:376` | `CHECK(!rows->key(tab))`: Tab past the rows is refused | **stays**: the answer is the point |
| `tests/shell/app/EngineChatTest.cpp:102-108` | "start the engine" into the chat line, `shown.panel->key` (the host's Panel) | **moves**: `type("start the engine")` |
| `EngineChatTest.cpp:158-160` | Escape lets the line go | **moves**: `keys("escape")` |
| `tests/assistant/view/ChatViewTest.cpp:100-121, 316-321` | `typeText`/`key` helpers and `é` into `ChatView::type` (8 call sites: 300-355) | **stays**: a `ChatView` (a `ui::Widget`) driven alone, no Panel, no host; hosting it would change what those cases test |
| `tests/shell/app/KeysTypingTest.cpp:112-242` | SDL key-down, key-up and text events into `app::WindowEvents` | **stays**: it tests the desktop route (SDL to WindowEvents to Panel), key releases included; HeadlessHost is not on it |

Needs what keys() cannot say (M-4): **no case here sends a release, a repeat or an F-key today**; FG4's
`tests/ui/KeyTests.inc` will be the first, by hand. The three "stays" by the Panel's answer are a fourth gap of the
same kind: `keys()` and `type()` do not return whether the Panel took a key (reported as a small M with this page).

### The helper's shape

One header, `tests/ui/HostKeys.h`, included by the three UI programs and by the shell's frame tests:

```cpp
namespace tee::test {
// HeadlessHost::keys(spec) (FunkGui's grammar: comma-separated, "return", "shift+tab", "cmd+a"), then what went
// wrong: "" when every key was sent and log.keysIgnored is 0, else the spec and how many keys it lost.
std::string pressKeys(funkgui::HeadlessHost&, const char* spec);
// HeadlessHost::type(utf8) (one key a code point; '\n' Enter, ' ' Space), then the same check.
std::string typeText(funkgui::HeadlessHost&, std::string_view utf8);
}
#define PRESS_KEYS(host, spec) ...   // CHECK_MSG(why.empty(), why) at the caller's line (all three UI programs
#define TYPE_TEXT(host, utf8)  ...   // define CHECK_MSG alike); the shell's Catch cases use INFO + CHECK
```

- The two `typeKeys` copies go; their 132 calls are rewritten mechanically: a run of single characters and `space`
  becomes `TYPE_TEXT(host, "Hot V8")` (the same events: `type` sends `' '` as `Key::space` with `ch ' '`, a letter
  as `Key::character` without Shift, `'\n'` as `Key::enter`), anything with a modifier or a named key becomes
  `PRESS_KEYS(host, "cmd+a,H")`. The 80 direct calls become `PRESS_KEYS` with the same spec.
- The requirement is absolute (`log.keysIgnored == 0` after the call, not only "this call lost none"), so a direct
  `host.keys()` written later in the same case is caught at the next helper call.
- Shown failing once: a case of its own (`keys.misnamed` in tee-ui-tests) requires that `pressKeys` reports
  `enter`, `f1` and `Milk` and that `typeText` reports `"\r"`; and once by hand, a rig call given `"enter"`, the
  output quoted here.
- The non-ASCII case: `"é°→λ"` typed through `type()` into the inspector's value box and GARAGE's name field
  (tee-view-tests, the frame), and the chat's composer (the shell's frame tests: the real frame with the assistant
  mounted, as `EngineChatTest` builds it), each read back (`typed()`, the field's text, the line's accessibility
  value), or the place it is lost named.

Collisions: FG0 adds a `rejected == 0` check where rigs record a frame (the `golden`/`picture` helpers);
FG4 adds `tests/ui/KeyTests.inc`. I touch neither those helpers nor that file; my edits are the key lines above,
the two `typeKeys` definitions and one new header. The merge over theirs is expected to be clean or line-local.
