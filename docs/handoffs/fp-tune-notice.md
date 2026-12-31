# TUNE's notice over a map not in use (FP, 31 Dec): FILED, `patches/fp-tune-notice.patch`; NOT LANDED

sha256 `27469fced4019f0298a84879b9f8d80b459385ea1b89f7bc801b91af85e67b62`. Over the application's round as it stands (IE-C's 24 over `1d41b0ad`), plain. The lead's card of 31 Dec, 05:59, by IE-C.

- **Asked:** at 1280 wide the notice's second line was the one word "map).". The last phrase of a notice now goes down whole: "(its state is over the map).", "Bake copies the formula in.".
- **Found by its case, asked by nobody:** at 1360 wide the NOT BAKED notice needs three lines and had two: **its last word was not drawn.** It now has as many lines as its words need.
- **The soak's text check** (IE-1's) knows the notice's last line as "its state is over the map", so it knows it again with no change of its own: `v6-35-twin-turbo-pickup`, TUNE, at all five sizes, idling, floored and in imperial units: 0 places. MEASURED, Linux, that build and page alone: the soak's red was one frame of 8022.
- *Case:* `build.tune.notice`: every map at 42 widths from 1100 to 1920, 336 notices, read from the frame's ink: whole, and never one word alone on the last line. Two breaks red (a break where the line is full; two lines at most).
- `ui/views/dyno/Chart.h`: `wrap` is now drawn from `linesOf`, the same lines as before; `phraseLinesOf` is new and TUNE's notice alone uses it.

**VER-G: GO, no condition** (31 Dec, 06:47 UTC; [ver-g.md](ver-g.md), section 48): 10,400 notices, 640 to 2560 wide, all whole, none ending on one word. One LOW for the next change to the case: it stays green with the box one line short, or the lines 25 px too wide for it; the nightly text look is red on both.

**The whole tier and `asan`** over `1d41b0ad`, the round's 24, this, `fp-gears-road-v8` and `fp-car-rows-v5`: the tier passed 1142, failed 0, skipped 0 of 1142; `asan` passed 503, failed 0 of 503. MEASURED, Linux, 31 Dec, ended 06:55 UTC.
