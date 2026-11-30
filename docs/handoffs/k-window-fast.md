# K: the window's default tests in the Linux fast job (30 Nov)

`docs/handoffs/patches/k-window-fast.patch`: one commit, 1d7e90eb, on 07d9b6c9, `.github/workflows/build.yml` only.
3576 bytes, sha256 `a3f7f950cfb58a05524d4693fca4f7ebc435fac41e9944be596080de4b367cb6`.

No run executed `shell.window.*` or `shell.probe.*` (tests/shell/CMakeLists.txt:162 needs the application target, and
CI's test tree has no application, its application tree no tests). The lead's ruling of 30 Nov 02:06:
- build-app is configured with TEE_BUILD_TESTS=ON on Linux alone. Nothing more is built; the artefacts are packed by
  name and do not change.
- A step after "Run the application" runs the default-labelled six:
  `ctest --test-dir build-app -R '^shell\.(window|probe)\.' -LE '^nightly$' --output-on-failure`.

Measured in a container (4 cores; release, app on, tools off, tests on), the step's own command: 6 of 6 passed in 35 s
(gpu 11.9, info 0.8, wake 8.4, first 12.6, probe.none 0.5, probe.virtual 0.6). Configure with tests on: 27 s.

The soak's part (the nightly six after the bench, with the application built for the Linux soak) is a second patch.
It follows B's X-084 (`b-x084.patch`), because `shell.window.twostage` fails without it: 5 of 15 checks.

## Pushed: 043a8af2 (30 Nov, with the lead's addition)

The step's call carries `--no-tests=error` and a count that fails the step unless six ran.

In run 46338748220, "The window's tests (Linux, the application's tree)" ended success: 02:16:47Z to 02:17:28Z, 41 s.
Its six names and their times were NOT read: the job was still running at 02:20 UTC, and its log is served only once
the job ends. Work stopped there at the owner's word (the lead, 02:22).

The soak's part, k-window-soak.patch, was written and pushed as a patch file (44fe69b3) before that word arrived. It
is not applied.
