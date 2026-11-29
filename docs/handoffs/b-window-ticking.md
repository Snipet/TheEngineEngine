# B: item 9's windowTicking alone (the lead's split, 29 Nov 23:32)

`docs/handoffs/patches/b-window-ticking.patch`: one commit, aa3d8c1c, on 5c92e363. 6009 bytes, sha256
`804d7e686c228b96d0fa0e844b593552d832238b399273e18d6da5351ac5cc38`.

FrameServices::windowTicking (U1's) reads Shown::WindowHooks::windowTicking, which the window app sets by FunkGui's own
rule (DesktopHost.cpp:75-76 and its pump, :621-624): a minimised window is not ticked, nor a hidden one unless the run
asked for it hidden (--info: options.hidden, which ticks); an occluded one (wholly covered, or on another desktop) is
ticked and not drawn, so it counts as ticking. Unset (tee-headless, every test's rig): ticking. The waitingOn half of
item 9 goes with the engine card (it needs card A's seam).

The case: AssistantWakeTest, "the frame says it waits on a window that does not tick": makePanel with a window, the
hook set false: AppFrame::waitingOn() begins "the window is minimised"; set true or unset: it does not. Without the
line in app/Offline.cpp it fails (:387). It keeps the frame only (never a page across a tick); no platform code.

**Tier, on exactly 5c92e363 + aa3d8c1c (29 Nov, Linux x64, this container):**
- plain tree (`cmake --preset dev`, TEE_BUILD_APP=OFF, no libsecret, no libcurl): everything built; the whole default
  tier 619 of 619, first run.
- app-on tree (TEE_BUILD_APP=ON, no libsecret, no libcurl): everything built; the shell suites 62 of 62.
