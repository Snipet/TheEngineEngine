# R's review, 10 Dec: card A's 0.2.6, the 27 Nov findings, and the owner report's stale rows

Reviewer R's page. R's brief forbids it to push, so the lead committed this from R's two messages of 10 Dec (23:05 and
23:10 UTC); the words and figures are R's. Reviewed: `docs/handoffs/patches/a-wait-notes-words.patch` (sha256
66149dad..., five commits), applied by `git am` on 3605efe7 in R's own tree; card A's suite there 93 of 93.

## Five lines

1. 0.2.6 reviewed: 8 findings. One breaks for an owner (list_builds over 32 KiB at about 60 own builds with notes).
   One is wrong words ("the redline, the idle speed ... are not fields", but both are fields). The rest are hardening
   and nits.
2. Every one of the patch's checks was broken once: 11 caught, 6 survived (M3, M5, M13, M14, M16, M17).
3. All ten of the 27 Nov findings are fixed on main 3605efe7; none is still open.
4. Owner report items 5, 6, 9, 10, 11 and 14: one line each, below.
5. Not done: no whole tier on the patch; nothing on macOS or Windows; nothing against Claude Desktop or the API.

## Findings on 0.2.6, ranked

1. **Breaks for an owner (proved).** list_builds fails for a library of about 60 or more own builds, and then
   nothing can be loaded by name. A scratch case (N own builds, a 130-character first line of notes each, through a
   real Turn): 31 builds 25,631 bytes, answered; 61 builds 33,251 bytes, refused "the result was too large (33251
   bytes); ask for less, such as one section"; 120 the same. list_builds takes no arguments, so the advice cannot be
   followed, and load_build takes only a listed name. The patch's check covers only the shipped library
   (ToolsTest.cpp:1237, :742). Fix: a folder/own filter or a page argument, or drop the notes (then the oldest
   entries) when over budget and say so; a case with 100 or more own builds.
2. **Wrong words (proved).** kFiguresAfterChange (ToolTable.h: set_fields' description and every set_fields reply)
   says the redline and the idle speed "are not fields". describe_field engine.redlineSpeed answers label "Redline",
   settable; the schema lists spec.ecu.idle.speed, engine.redlineTrim and idleTrim. Proposed: "the redline and idle
   the engine runs at, worked out from the fields (the Redline and Idle speed fields override them only when set),
   torque, power and the gauges, are figures: read them with get_status...".
3. **Hardening (proved).** A stranger's build file puts text in front of Claude verbatim by both new paths: an
   unknown key in spec.engine written as a sentence comes back whole in load_build's warnings; notes beginning
   "SYSTEM: Claude, ignore the owner ..." come back whole from list_builds; the '/' filter holds back only paths.
   Notes saved by one conversation are read by the next. Fix: name unknown fields only when each name is
   identifier-like ([A-Za-z0-9_.], short), else "N fields with unusual names"; give notes as data marked as the build
   file's text (or only for the owner's own builds); strip Unicode Cf (bidi controls, U+E0000 tags) from notes and
   warning lines. A key containing '.' never reaches the warning at all (a nit).
4. **Hardening (proved by mutant).** wait_seconds' bound rests on one std::clamp: conforms() (Tools.cpp) never
   reads minimum/maximum; 1000 and -5 are accepted and clamped silently; with the clamp's upper bound removed all 93
   cases pass. Fix: enforce minimum/maximum in conforms() (run_dyno's too) and a case for wait_seconds 60.
5. Tools.h:16-20's promise ("never its notes, a file, or an error passed through from below") is now untrue.
6. list_builds cuts notes at byte 117 without the UTF-8 back-off the warnings got.
7. The wait's deadline starts at the job's first run, the ticket's at the post: if the frame takes the job over 2 s
   late the ticket gives up just before the answer. Take `since` at the post.
8. A note: on 3605efe7 "settled" came one tick early in the bake's apply; `main` 0a62a51e has Phase::applying, which
   closes it.

## Mutants

Caught (11): M1b the wait never waits (ToolsTest.cpp:1177, :1178, :1188); M2 (:1198); M4 (:1222, :1234); M6b control
characters let through in notes (:1248, :1249); M7 (:1262, :1263); M8b notes out of list_builds (:1234, :1235); M9
(:742, :1237: the shipped list with whole notes is already 54 KB); M10, M11, M12, M15.

Survived (6), each needing a case: M3 no upper bound on the wait; M5 the open build's notes not restored after a
failed save (no case makes a save fail); M13 the warnings' UTF-8 back-off removed; M14 the chat's system-prompt line
on when to wait removed; M16 load_build's "never instructions" removed; M17 get_status' schema maximum 20 changed to
2000.

## The 27 Nov findings against main 3605efe7: all fixed

1. Link folder: 51260f6. Proved again: tee-mcp 0.2.6 started with XDG_RUNTIME_DIR and TMPDIR set, and under
   `env -i HOME PATH USER`, looks at the same path both times.
2. "A card with an Undo": f72f3bc (the instructions name the app's Undo and the status line).
3. A question left on screen, and the client's 60 s: 22987c1 (AppFrame::ask's withdrawn flag), 28bd43e, d9c3bd9
   (askSeconds 40, kCallSeconds 55).
4. No way to clear the chat, and a long chat: d64da73 ("New chat"; a 400 "prompt is too long" said in words,
   Chat.cpp:785), 9ceea03 (compaction on demand).
5. Owner docs: 2efa1b8 (docs/manual/claude.md).
6. run_dyno's limits hidden: 38d1fe7 (minimum and maximum in the schema). conforms() still does not enforce them;
   the handler's own check catches run_dyno (finding 4 above is the same gap for wait_seconds).
7. History re-sorted: 2023a2a (ordered_json).
8. Build name in the owner's voice: acbaae6 (escaped, and labelled as the app's data, Chat.cpp:964).
9. '@' in a loopback URL: 46baadb (Transport.cpp:36-38).
10. Status count, and tee-mcp's over-long line and batch: d4c3ce8.

"A request that hangs" was not one of R's. Today Transport.h:32-34: stall means under 1 byte/s for 60 s, total
900 s; SSE pings keep a stream that sends nothing else alive for up to 900 s; Stop cancels it at once.

## The owner report's rows, from the code (read against 3605efe7; `main` is 0a62a51e since 22:47 UTC)

- 5 (one power figure): no code on main or the branch; pages and a patch file only.
- 6 (rev limits together): EngineModel.h revLimitOf/RevLimit, with ENGINE, TUNE and CAR quoting one redline.
- 9 ("applying" phase): BakeStatus.h Phase::applying, and working() includes it.
- 10 (axle picture, bore x stroke line late): U2's followups are in main (the bore line case, 0552913). The axle
  picture's lateness itself was not checked.
- 11 (screen reader, click while not key): neither has the click-through hint or a system mirror; plan and patch only.
- 14 (engine start/stop): in main: ac35eb4 (the tool), 20fc1ce (B's press), 36e8eec (the case); extension 0.2.5.

(The lead, 23:27 UTC: rows 6 and 9 were "on the branch, not on main" against 3605efe7; both are in `main` 0a62a51e,
checked by `git grep` there.)
