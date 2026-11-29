# U1: item 9 in two patches (count guard, SETTINGS and its five goldens; Tab out, settled), and the bless of SECTIONS

Written 2026-11-29 21:32 UTC (date -u). All three `git am` on 5d25bc69 (U1's X-082 fix in the base). The two item 9
patches also apply on ee49cd6c (B's fixes) with no conflict; checked by `git am --3way` there.

## u1-item9-settings.patch: three commits, the lead's word given 19:50 (bless included)

16344 bytes, sha256 `1c01d8de1c6f48f5473ece50f6d0705d2e9156a3672293d0077fbb61c3b6e6c2`.

1. `ui: never a bake count over its total`: BakeStatus.cpp's countOf; the real fix is card C's, host/src/Bake.cpp.
2. `ui: SETTINGS opens and closes the settings on every workspace`: no fallback to the settings page; a workspace
   with nothing of the Spec to set shows "Nothing to set here: SETTINGS opens the app's settings."
3. `ui: bless frame.garage, frame.garage.dpi1, frame.scope, frame.scope.dpi1, frame.ask`: only those five files move.

Tier: 607/607 (`ctest -LE nightly`), on 5d25bc69 + these three (df6701f8 locally), 20:25-20:38 UTC, Linux.

## u1-item9-tab-settled.patch: four commits (1b and 4), again after the lead's read of 21:06

31365 bytes, sha256 `9f6bb5c417191cc928d076b9ac5520fad900a1e0c49428f09c5bac4b40862982`. Applies after the settings patch.

1. `ui/kit: a key sends a focus's help away; help never over a place its owner names; Board::focusByKey`: J2's kit,
   additive (Tooltip::setAvoid, Board::setHelpAvoid, Board::focusByKey; Board::key hides a shown help first). J2
   accepted it as the kit's owner.
2. `ui: Tab out of the inspector goes to its own tab, not the top bar; help never over the inspector's header`.
3. `ui: SETTLED`: AppFrame::waitingOn() and settled(); "Settled" leads the status line; FrameServices::windowTicking.
   New since the last file: `frame.settled` holds that the status line does NOT say Settled while the prediction of
   the last change is waited on (the lead's break, `&& settled()` taken out: FAIL at FrameTests.cpp:1803). Minimised,
   the words name which waits: the bake and the dyno's prediction are each made in the background but asked for and
   taken in on the frame's tick (ServiceBake::tick, ServiceDyno::tick), so neither finishes until the window is shown:
   "the window is minimised: the bake is asked for and taken in only while the window is shown, so it does not finish
   until then (...)" or "... the dyno's prediction is asked for and taken in only while the window is shown, so it does
   not come until then (...)". Both begin "the window is minimised: " (card A's get_status reads that; A told).
4. `ui/kit: Tooltip's try past the avoided place only when a place is avoided`: J2's nit on 1.
No golden moves.

Tier: 609/609 on 5d25bc69 + settings + these four (9656eaee locally), 21:09-21:20 UTC, Linux.

## u1-find-anywhere.patch: two commits, Cmd/Ctrl+F from anywhere in the frame (again, after the lead's read of 22:28)

10571 bytes, sha256 `941f7a2239037285aec87587e4beabb8cea9789f8a617485c412b7b25c5b17c6`. `git am` on ac6a5620 (the settings and Tab-and-Settled patches, landed 23:15, on
J2's six).

1. `ui/kit: RowsPage::focusSearch`: the board's focus on the rows, then the rows' own Cmd/Ctrl+F. Additive; J2
   accepted it as the kit's owner.
2. `ui: Cmd/Ctrl+F from anywhere in the frame goes to the shown inspector's search`: from a rail button, a top-bar
   button, the stage; not while a text field elsewhere has the keyboard, on the settings, the chat, or a page not Rows.
`frame.keys.find` fails under each, tried: the frame's branch removed; its setFocus(-1) removed; focusSearch's
setFocus(0) removed; and (new, the lead's break) the branch taken whatever has the keyboard, `&& (inspectorKeys ||
!keysToText())` out: TUNE's octane typed, Ctrl+F, a key: FAIL at FrameTests.cpp:1831, "the octane lost the keyboard
to Cmd/Ctrl+F: '91'". (GARAGE's Save As cannot hold it: on the real rail GARAGE has no Rows.)

Tier: 619/619 on ac6a5620 + these two (16743f31 locally), 23:15-23:25 UTC, Linux; lint ok (578 sources).

## u1-bless-sections.patch: one commit, for J2 to carry (the lead's word 20:45)

8206 bytes, sha256 `7967d3e4a6a26eafb4764ef48dc092bef3e7aee09a5a3d623877b77c0814f40d`. `git am` after J2's
j2-rows-item8.patch and j2-sections.patch on 5d25bc69. The fourteen goldens J2's page names, and nothing else:
frame.help.dial(.dpi1), frame.ribbon, frame.ribbon.unsettled, frame.engine/valves/exhaust/tune/car at both densities.
`frame.help`, `frame.ribbon`, `frame.sheet` pass after it there. U1 looked at frame.engine: the list mark between the
search and CHANGED 0. Not run here: the whole tier on J2's six (J2 runs it).

All pictures drawn on Linux under software rendering only, never seen on a Mac.
