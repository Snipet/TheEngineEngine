# U2: revLimitOf takes item 19's governor cap

Filed 21 Dec 2026, 22:25 UTC (`date -u`). This is code, filed as a patch only and not pushed:
`docs/handoffs/patches/u2-item19-revlimit.patch`, one commit, sha256
`c25e914ee214d4e5c13aa5bf285962bb7fa909e42d2a2fa73a4b94053f772020`. It touches ui/ and tests/ui only.

## Base

I fetched the working branch at 9258f6f2. Its code is 26fc1e55.

I applied the lead's 14 patches in order with `git am --3way`: i-bore-cap, x-089-cap, item15-stage2-029,
i-lint-air-stage2, n1-overrun-mends, g-n1-mend-iii-029, k-item19-029, n2-item20-029, m-di-fuelcut, d2-droop-flag,
n1-x089-bound-noi17, x-089-bound, n1-itb-books-noi17, x-089-cure. That gave 24 commits, and `HEAD:sim` =
9be9960e82b8…. My commit (cfacff54 there) goes on top.

It also applies cleanly straight after item 19 (621fd254, the last of k-item19-029). I checked that with `git am` in a
worktree.

The rule in sim/ecu/ecu.fm redlineFor (lines 139-152) agrees with the lead's message. Nothing differs.

## The fix

`engine::RevLimit` keeps its source and gains three new fields:

- `capped`: a diesel's governor holds it, so `rpm` is the governor's high idle.
- `capFromRated`: the high idle comes from Rated speed × (1 + max(droop, 0.5 %)), because no High idle is stated.
- `uncapped`: the redline before the cap (the model's `redRef`).

The cap needs all of the following:

- `fuel.kind` is not 0, and `ecu.governor` is not 0.
- A High idle or a Rated speed is stated (with neither, there is no cap).
- The cap is below the figure.

When the cap applies, `floored` is false: the idle floor does not hold the cap up.

What the readers say:

- **ENGINE's sidebar** shows "Governed to 2014 rpm". The words are: "The diesel governor's high idle (TUNE, Heavy
  diesel): its Rated speed + 6.0 % droop. The redline, 2330 rpm, is never reached: " followed by where that redline
  comes from, as before. Its page key mixes the mark.
- **TUNE's ECU note** says: "THE DIESEL GOVERNOR HOLDS IT AT ITS HIGH IDLE, 2014 rpm: THE REDLINE, 2330 rpm, IS NEVER
  REACHED." Its inspector key mixes the mark. Its lamp's limit takes the figure.
- **CAR** (`limiter()`, the gearing chart's limit) and **DYNO** (the limited points kept with a run) take the figure
  as they did. Their code is unchanged.

## Measurements

R1 is `build.engine.redline`.

| State | R1 result |
| --- | --- |
| Before the fix (stack applied) | Red at EngineSidebarTests.cpp:573, on the lead's three builds and figures (below). |
| After the fix | Green: 306 shipped builds and 16 edited states agree with the model's `ecu.redRpm`; 16 diesels, 12 floored, 7 held by a governor (3 of them shipped), 5 sources. |
| One break: the cap taken out again | 14 failures in `build.engine.redline` and 2 in `build.engine.redline.views`, counted by test name. The 14 cover the three shipped diesels (same figures), each governed edited state, the sidebar's words, and the guard that a governed diesel is among the shipped builds. |

The three builds that were red before the fix:

| Build | revLimitOf (rpm) | The model (rpm) |
| --- | --- | --- |
| diesel-marine-v12 | 2361.48 | 1890.04 |
| diesel-mechanical-classic | 2364.92 | 2267.88 |
| diesel-v8-truck | 2343.33 | 2014.33 |

R1's new edited states are all on the shipped truck. Each one is also checked against the model's `ecu.redRpm`.

| Edited state | Expected |
| --- | --- |
| As shipped: Rated speed 199 rad/s, droop 0.06 | Capped from the rated speed |
| Droop 0.10 | 2090 rpm |
| High idle 220 rad/s | 2101 rpm |
| High idle 300 rad/s, above the redline | Not capped; never raised |
| No governor, trim −5000 | Floored |
| Governor 2, High idle 150 rad/s, under that floor | 1432 rpm, not floored |
| The truck made spark, governor and High idle kept | No cap |

R1's "Fails under" line now ends with "the governor's cap dropped". R4 (`build.engine.redline.views`) reads TUNE's note
on the truck.

Other checks:

- `ctest --preset dev -R '^ui\.'` on the final tree: 311 of 311 passed (228 s). The view tests are among them
  (ui.garage.view.\*, the goldens).
- No golden moved, and none was made.
- `scripts/lint.sh`: ok (636 sources).
- Not in this run: the rest of the default tier. That includes host.sim.bakes and shell.app.garage, the two reds the
  lead expects on this tree until the content is baked again.
