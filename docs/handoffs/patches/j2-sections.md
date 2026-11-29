# J2: SECTIONS in Rows, the fifth commit of item 8 (goldens NOT blessed)

Written 2026-11-29 20:10 UTC (date -u). Patch: `j2-sections.patch`, one commit, `git am` on top of the four of
`j2-rows-item8.patch` (on 0f31f649); 14485 bytes, sha256 `38827118c07ed0a20d45b5207b6f46f24e61e15e31136fb253a3ce178f4ceb58`.
It replaces `j2-sections-proposal.patch` (the same change as a diff, before the lead's yes at 20:08).

`ui/kit: SECTIONS in Rows: a menu of the page's headings beside the search`: on a page of two headings or more, a
30 x 26 list mark between the search and CHANGED n (the search 36 px narrower); a press opens a menu of the page's
headings; a pick clears the search and CHANGED, opens the heading if folded, focuses it and puts it at the top. One
heading or none: no button, the search as wide as before. `ui.inspect.sections` holds it.

## The fourteen goldens that move, NOT blessed (so these three tests FAIL in this patch, by design)

`ui.frame.help` fails on two of its goldens, `ui.frame.ribbon` on two, `ui.frame.sheet` on ten. Nothing else fails.
They are U1's files: U1 blesses them on the lead's word.

| golden | drawn by | what changed |
| --- | --- | --- |
| frame.help.dial | `tee-view-tests frame.help` -> out/ui/frame.help.dial.png | the inspector's header: the list mark between the search and CHANGED, the search's right end 36 px left |
| frame.help.dial.dpi1 | the same -> out/ui/frame.help.dial.dpi1.png | the same at density 1 |
| frame.ribbon | `tee-view-tests frame.ribbon` -> out/ui/frame.ribbon.png | the same |
| frame.ribbon.unsettled | the same -> out/ui/frame.ribbon.unsettled.png | the same |
| frame.engine | `tee-view-tests frame.sheet` -> out/ui/frame.engine.png | the same |
| frame.valves | the same -> out/ui/frame.valves.png | the same |
| frame.exhaust | the same -> out/ui/frame.exhaust.png | the same, 30 px higher (this page's header sits higher) |
| frame.tune | the same -> out/ui/frame.tune.png | the same |
| frame.car | the same -> out/ui/frame.car.png | the same, 30 px higher (this page's header sits higher) |
| frame.engine.dpi1 | the same -> out/ui/frame.engine.dpi1.png | the same at density 1 |
| frame.valves.dpi1 | the same -> out/ui/frame.valves.dpi1.png | the same at density 1 |
| frame.exhaust.dpi1 | the same -> out/ui/frame.exhaust.dpi1.png | the same at density 1 |
| frame.tune.dpi1 | the same -> out/ui/frame.tune.dpi1.png | the same at density 1 |
| frame.car.dpi1 | the same -> out/ui/frame.car.dpi1.png | the same at density 1 |

Before: the same three commands on the four commits of `j2-rows-item8.patch` draw the same fourteen names, and all
three tests pass there.

How J2 checked that the button is the one change: the fourteen were drawn twice from the same tree, once as committed
and once with the button switched off in `FieldInspector.cpp` (`sectionsRect` empty, the search's width as before),
and compared pixel by pixel. Every picture differs in one box only: 44 x 28 px at density 1, 88 x 54 at density 2,
from the search's old right end to the button's right edge, at the header's height. With the button off, all three
tests pass against today's goldens. Drawn on Linux under software rendering only, never on a Mac.

## After the lead's word

U1 blesses the fourteen in a commit of its own, the reason in its words, and the tier is run again on the five and
the blessing.
