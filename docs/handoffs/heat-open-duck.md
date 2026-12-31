# A build opened over a running engine: the duck (HEAT's card, the lead's of 31 Dec 11:52; behind `makeLive`'s file)

## 1. The call, and what it promises (fixed 31 Dec, 11:53 UTC, so that its callers can be written; the code is not)

```cpp
// tee/SimHost.h
void openingBuild() noexcept;   // before a whole build's fields are written; any one thread
```

- **When:** just BEFORE the fields of a build that becomes the engine are written: a file opened whole, a pick on ENGINE's page that makes another engine. Not for a dial, a part, an undo, a slider.
- **What is heard:** the old engine goes down over 20 ms, silence for 0.4 s, up over 0.3 s in a raised cosine. IE-3's figures; they move here if measure says so, and no caller's line then changes.
- **Only while the engine runs.** On a stopped or cranking engine it does nothing: a launch, and an opening over a stopped engine, stay the same to the bit.
- **A second call while ducked** starts the 0.4 s again from where the level stands; it never jumps up. A person picking fast through a list hears silence, then the last pick.
- **Never armed by itself:** the host cannot tell an opened build from a dial by the commands. Without the call, a build's fields are heard as today.
- **It is a gain on the output alone:** the engine, its clock, its telemetry and the scope go on beneath it, to the bit. The meters see what is heard.
- It moves nothing in `sim/`, no table's key, no golden (no test makes the call).

## 2. Whose lines, by reading

| who opens | where | whose |
|---|---|---|
| the library's LOAD, Ctrl+O, a file dropped, the script's `open` | `BuildFile::open`, `shell/files/BuildFiles.cpp:366`, for `BuildPart::Whole` before `build_.loadFile` | the application's (IE-C to name the session) |
| NEW | `BuildFile::makeNew`, `:358` | the same |
| ENGINE's layout picks, FROM THE LAYOUT LIST and MY OWN ENGINE | the layout page's own | IE-3 |

*Not traced: how those reach the `SimHost` (through `SimAdapter`); A to B and back between two open documents (`Build`'s documents), which makes an engine live too: the application's to say.*

## 3. The bound (the lead's)

The opening's largest step in level is to be no more than the same engine's own largest step from one second to the next, left alone for 30 s. Measured in the case, build by build; each one over it named with what it is.

## 4. The roads traced (31 Dec, 11:54 UTC): ONE PLACE FOR ALL BUT ENGINE's PICKS: `Build`

**There are not two open documents.** There is one, and Undo or Redo across a load brings the other back (`Build::undo`, `redo`: a step that carries a "paper", the document's name and number). That is the road back and forth, and it is ducked (the lead, 11:54).

**Every whole build comes in through `host/src/Build.cpp`,** whoever opens it: `load(..., Whole)`, which `BuildFile::open`, a drop, the script and `--preset` all call; `reset(Whole)`, NEW; and `undo()`/`redo()`. Both of the first take a new document number (`nextDocument()`). `Build` holds the host its fields go to. So instead of a line in each caller:

- in `load` and `reset`, where the whole document becomes another and before the first field is sent: `if (host_ != nullptr) host_->openingBuild();`
- in `undo` and `redo`, before the step is played, when it carries a paper.

Then no caller can forget it, a scratch build (no host) never makes it, a part or a dial never does, and FP's and the application's files need no line for this. **ENGINE's picks are the one road left** (they write fields within the same document): IE-3's line.

`Build` is C's: asked of the lead. The table of section 2 is then only who CALLS `Build`.
