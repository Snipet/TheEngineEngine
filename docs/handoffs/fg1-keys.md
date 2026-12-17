# FG1: the test rigs press keys and type text through HeadlessHost

*Card FG1 of `docs/plan/fg-funkgui-029.md`, branch `claude/funkgui-029`, on the pin `cbda3525` (FunkGui `b9690f4`).*

## Handoff (rule 6: the message sent to the lead)

FG1, branch `claude/funkgui-029`, on the pin `cbda3525`; merged over FG0 (`4e866be`, `cb40539`), FG2 (a), FG3, FG4,
FG5 as of origin `cb40539`; not pushed until the lead says so.
**Done:**
- `tests/ui/HostKeys.h`: `pressKeys`/`typeText` and `PRESS_KEYS`/`TYPE_TEXT` (HeadlessHost `keys()` in FunkGui's
  grammar, `type(utf8)`; then `log.keysIgnored == 0`, the host's whole log, checked at the caller's line).
- Moved onto them: all 212 `keys()` lines of the base (the two `typeKeys` copies deleted), 14 hand-built sends
  (FrameTests' key dialog, ask, part card; EngineChatTest's typing and Escape), FG4's 7 (`KeyTests.inc`) and FG3's 5
  (`DetachedTests.cpp`) after their merges. None of the base's 212 was mis-named.
- Left by hand, each with its reason: three sends whose Panel's answer is the requirement (FrameTests 2554, 2620;
  InspectTests.inc 376); ChatViewTest (a ChatView with no host); KeysTypingTest (SDL route); FG4's releases, repeats,
  F-keys (M-4).
- New cases: `ui.keys.misnamed` (enter, Milk, an empty key, f1, F12, insert, shift+enter, `\r`, a control
  character, a malformed byte each reported; the report stands for the host's life); `ui.frame.keys.unicode`; the
  chat-line paragraph of the shell's engine card (k) case.
- Non-ASCII ("1é°→λ2", every code point sent): the chat's line keeps it whole; the inspector's value box and GARAGE's
  Save as, Notes and Search keep "12": lost in `funkgui::text::LineEdit` (ASCII 32..126), finding **M-9**, pinned
  and named in the case (it says "now whole, change `kept`" the day that changes). Still so after FG5's `d0f674c`
  (which draws the notes in the prose face; typing into Notes still loses it).
- Shown failing once by hand: `GarageTests.cpp:274` given "M,i,n,e,enter" (the line you can break); the chat check
  given one 4-code-point token; `frame.keys.unicode` first written to want the text whole (section 2).
**Counts:** tee-ui-tests 0 of 84 failed; tee-view-tests 0 of 183; tee-ui-build-tests 37 ok; whole default tier 663 of
663 (`ctest --preset dev`, 708 s wall, -j3); `scripts/lint.sh` ok (596). Linux x64, clang, headless only.
**Not done:** nothing of the card. Not run: macOS, Windows (CI's).
**Findings:** M-9 (LineEdit ASCII-only; UTF-8 entry is the UI layer's), and a small M: `keys()`/`type()` do not
return whether the Panel took a key (three cases stay hand-built for it).
**Outside my paths:** none wanted. Budget: shell's row reads 245 of 80 "over" from `shell.app.cases` (~140 s
before this card; it adds four ticks).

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

## 2. What was built (17 Dec; not pushed until FG0 and FG4 are on the branch and the lead says so)

- **`tests/ui/HostKeys.h`**: `tee::test::pressKeys(host, spec)` and `typeText(host, utf8)` return "" when every key
  was sent and `log.keysIgnored` is 0, else the spec and the count; `PRESS_KEYS` / `TYPE_TEXT` check that at the
  caller's line in the three UI programs. Included by `Tests.cpp`, `views/ViewKit.h`, `build/BuildKit.h`, and by
  `tests/shell/app/EngineChatTest.cpp` (Catch: `INFO` + `CHECK`).
- **Moved:** all 212 `keys()` lines (the two `typeKeys` copies deleted: `WidgetTests.inc`, `views/Main.cpp` and its
  declaration in `ViewKit.h`); runs of characters became `TYPE_TEXT` (identical events), the rest `PRESS_KEYS` in
  FunkGui's comma grammar. Twelve hand-built sends in `FrameTests.cpp` (key dialog, ask, part card) and two in
  `EngineChatTest.cpp`; the unused `keyOf` helper went.
- **Left by hand** (each says why in a comment or above): `FrameTests.cpp:2554` and `:2620` and
  `InspectTests.inc:376` require the Panel's answer, which `keys()` does not return; `assistant/view/ChatViewTest.cpp`
  drives a `ChatView` with no host; `shell/app/KeysTypingTest.cpp` is the SDL route. None sends a release, a repeat or
  an F-key (M-4: FG4's `KeyTests.inc`).
- **Mis-named keys found in the existing 212:** none (every one of the 640 base tests passes with the check).
- **New cases:** `ui.keys.misnamed` (`tests/ui/views/HostKeysTests.cpp`: good specs report nothing; `enter`, `Milk`,
  `a,,b`, `f1`, `F12`, `insert`, `shift+enter`, and `type()` of `\r`, `\x01`, a malformed byte are each reported;
  the report stands for the host's life); `ui.frame.keys.unicode` (`FrameTests.cpp:1630`); and a last paragraph in
  the shell's engine card (k) case (`EngineChatTest.cpp:197`; there, not a case of its own: one simulator compile a
  process).

### Non-ASCII typed ("1é°→λ2", every code point sent: keysIgnored 0)

| field | kept | where it is lost |
|---|---|---|
| inspector's value box (`openInspectorValue`) | "12" | `ui/kit/inspect/FieldInspector.h:246` `edit_` is `funkgui::text::LineEdit`: ASCII 32..126 only (`LineEdit.h` lines 8-20) |
| GARAGE Save as, Notes, Search (`openTextEntry`) | "12"; accessibility value the same | `ui/kit/widgets/Basic.h:171` `TextField::edit_`, the same `LineEdit` |
| the chat's line (`Message to Claude`) | whole | not lost: `ChatView` encodes UTF-8 itself (`assistant/view/ChatView.cpp:418`) |
| the key dialog | not tried | ASCII 33..126 by our own choice (`ui/app/KeyDialog.cpp:170`: an API key) |

The case pins "12" and says "now whole, change `kept`" the day a field keeps them. Reported to the lead: finding M-9.

### Shown failing once (by hand, the change reverted)

- `GarageTests.cpp:274` given `PRESS_KEYS(*rig.host, "M,i,n,e,enter")`: `ui.garage.files`
  `FAIL ../tests/ui/views/GarageTests.cpp:274: hostKeysWhy_.empty(): keys("M,i,n,e,enter"): log.keysIgnored is 1 (1 of
  these keys sent nothing; ...)`, then the two failures it causes (lines 276, 277: "Mine" not saved).
- `EngineChatTest.cpp`, the four code points sent as one `keys()` token: `keys("é°→λ"): log.keysIgnored is 1`, and
  the line's value check failed: 42 of 44 assertions passed.
- `frame.keys.unicode` first written to require the text whole: it failed at all four fields
  (`the inspector's value box holds '10'`, `Save as holds ''`, ...), which is how the loss was found.

## 3. Over FG4 and FG2 (a) (merged locally from the branch's tip `8430bcc`; FG0's `rejected` commit not there yet)

The merge was clean as text, but FG4's new `tests/ui/KeyTests.inc` called the `typeKeys` helper this card removed:
its seven `keys()` lines moved onto `PRESS_KEYS` / `TYPE_TEXT` (commit `2dbba45`); its releases, repeats and F-keys
stay by hand, as M-4 says. tee-ui-tests 0 of 83 failed (FG4's seven cases in), tee-view-tests 0 of 178,
tee-ui-build-tests 37 ok, lint clean.
