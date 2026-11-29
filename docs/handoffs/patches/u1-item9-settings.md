# U1: item 9 in two patches (count guard, SETTINGS and its five goldens; Tab out, settled), and the bless of SECTIONS

Written 2026-11-29 21:00 UTC (date -u). All three `git am` on 5d25bc69 (U1's X-082 fix in the base). The two item 9
patches also apply on ee49cd6c (B's fixes) with no conflict; checked by `git am --3way` there.

## u1-item9-settings.patch: three commits, the lead's word given 19:50 (bless included)

16344 bytes, sha256 `1c01d8de1c6f48f5473ece50f6d0705d2e9156a3672293d0077fbb61c3b6e6c2`.

1. `ui: never a bake count over its total`: BakeStatus.cpp's countOf; the real fix is card C's, host/src/Bake.cpp.
2. `ui: SETTINGS opens and closes the settings on every workspace`: no fallback to the settings page; a workspace
   with nothing of the Spec to set shows "Nothing to set here: SETTINGS opens the app's settings."
3. `ui: bless frame.garage, frame.garage.dpi1, frame.scope, frame.scope.dpi1, frame.ask`: only those five files move.

Tier: 607/607 (`ctest -LE nightly`), on 5d25bc69 + these three (df6701f8 locally), 20:25-20:38 UTC, Linux.

## u1-item9-tab-settled.patch: three commits (1b and 4), for the lead's look

27360 bytes, sha256 `55d62d17a00c48cda29410dc67d9825e3090e885612d1552cbfced6135bf63c3`. Applies after the settings patch.

1. `ui/kit: a key sends a focus's help away; help never over a place its owner names; Board::focusByKey`: J2's kit,
   additive (Tooltip::setAvoid, Board::setHelpAvoid, Board::focusByKey; Board::key hides a shown help first). For J2.
2. `ui: Tab out of the inspector goes to its own tab, not the top bar; help never over the inspector's header`.
3. `ui: SETTLED`: AppFrame::waitingOn() and settled(); "Settled" leads the status line; FrameServices::windowTicking
   (B wires it from the window's minimised/hidden flags; card A carries `settled` and `waitingOn` in get_status).
No golden moves.

Tier: 609/609 on 5d25bc69 + settings + these three (e6bebba1 locally), 20:38-20:51 UTC, Linux. Valgrind, each of the
35 `frame.*` cases of tee-view-tests on its own at e6bebba1: 35 x "ERROR SUMMARY: 0 errors from 0 contexts".

## u1-bless-sections.patch: one commit, for J2 to carry (the lead's word 20:45)

8206 bytes, sha256 `7967d3e4a6a26eafb4764ef48dc092bef3e7aee09a5a3d623877b77c0814f40d`. `git am` after J2's
j2-rows-item8.patch and j2-sections.patch on 5d25bc69. The fourteen goldens J2's page names, and nothing else:
frame.help.dial(.dpi1), frame.ribbon, frame.ribbon.unsettled, frame.engine/valves/exhaust/tune/car at both densities.
`frame.help`, `frame.ribbon`, `frame.sheet` pass after it there. U1 looked at frame.engine: the list mark between the
search and CHANGED 0. Not run here: the whole tier on J2's six (J2 runs it).

All pictures drawn on Linux under software rendering only, never seen on a Mac.
