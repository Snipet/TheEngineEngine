# U1: item 9's count guard and SETTINGS, for the lead's look (goldens NOT blessed)

Written 2026-11-29 19:44 UTC (date -u). Patch: `u1-item9-settings.patch`, two commits, `git am` on 0f31f649
(the owner's report of 29 Nov, item 9; the lead's ruling 19:30). 12850 bytes, sha256 `452ac51fd2465144b73270cccf00e33834813bf85cc454c2abc01d1784152470`.

1. `ui: never a bake count over its total`: BakeStatus.cpp's countOf; the real fix is card C's, host/src/Bake.cpp.
2. `ui: SETTINGS opens and closes the settings on every workspace`: no fallback to the settings page; a workspace
   with nothing of the Spec to set shows "Nothing to set here: SETTINGS opens the app's settings."

## The five goldens that move, NOT blessed (so these two tests FAIL in this patch, by design)

`ui.frame.sheet` fails on four of its goldens and `ui.frame.ask` on one. Nothing else fails.

| golden | drawn by | what changed, and why |
| --- | --- | --- |
| frame.garage | `tee-view-tests frame.sheet` -> out/ui/frame.garage.png | the column: "GARAGE" and the line, SETTINGS unlit (was: the settings page under "SETTINGS", lit) |
| frame.garage.dpi1 | the same -> out/ui/frame.garage.dpi1.png | the same at density 1 |
| frame.scope | the same -> out/ui/frame.scope.png | the same, headed "SCOPE" |
| frame.scope.dpi1 | the same -> out/ui/frame.scope.dpi1.png | the same at density 1 |
| frame.ask | `tee-view-tests frame.ask` -> out/ui/frame.ask.png | the question over GARAGE as before; behind it GARAGE's line, not the settings |

Before: the same two commands on 0f31f649 draw the same five names. The one reason for all five: the fallback is gone, so
SETTINGS can close on a workspace with no pages. Drawn by U1 on Linux under software rendering only, never on a Mac.

## DYNO (the lead's question)

On the real rail GARAGE, DYNO and SCOPE have no pages (probed on the real Spec). But the golden frame.dyno is drawn in
frame.sheet's rig of PLACEHOLDER workspaces, where DYNO's placeholder carries the ENV section: it has pages there, so
its golden does not move. No golden shows the real DYNO with nothing open; `ui.frame.settings.toggle` (new, the real
rail, all ten, DYNO among them) is what holds it: arrives closed and unlit, opens and closes, the line where no page.

## After the lead's word

U1 blesses the five in a third commit, the reason in its words, and the tier is run again on the three.
