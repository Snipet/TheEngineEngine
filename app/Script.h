// app/Script.h: a script of inputs for a run with no person at it: what the keyboard, the pointer and the dials do,
// when, with pictures to take and things that must be true on the way. tee-headless runs one (and the window does,
// with --script, in its own real time). A line an event: seconds from the start, a verb, its arguments; `#` starts
// a comment. A name with a space in it is written in quotes ("my build.json"), else it is two words.
//
//   0.20  key return down          a key by Keys.h's name (w, s, up, down, e, q, n, space, return, lshift, 1 to 6)
//   0.50  key return up
//   2.00  tap e                    a key down, and up 0.1 s later (tap e 0.3: after 0.3 s)
//   2.50  set size 6.2             a parameter by its id
//   3.00  pointer move 40 300      the pointer, in the Panel's logical px: move, down, up, click
//   3.10  wheel 40 300 1           the wheel over a point: dy
//   4.00  shot out/idle.png        the frame as it stands, written as a PNG
//   4.00  expect engine.state == 2 what must hold then (>, <, >=, <=, ==, !=), of a telemetry value by its name
//                                  (Sources.h), of `rpm` (engine.speed in turns a minute), of a parameter (`param
//                                  size`), or of the output since the last such check: `peak` (0 to 1) and `rms`
//                                  (the window: `fullscreen`, 1 while the window is full screen)
//   4.00  expect sent valve.stages == 1   a Spec field as the host was sent it (SimHost::readSpec), by its path
//                                  (the window: `quality`, the QUALITY made, 0 full or 1 economy; -1 while one is made)
//   4.00  await valve.stage == 1 within 3   the window only: waits for what an `expect` names to hold, at most 3 s
//                                  of real time; the script's clock stands still meanwhile, so no later line acts
//                                  before it ends. Past its bound it fails, with the value last read and when.
//   5.00  open content/builds/v8.json   a whole build opened over the document, as GARAGE's LOAD and Ctrl+O do
//   5.00  quality economy          the simulator's QUALITY (full, economy), as the Audio menu changes it
//   6.00  windowkey f11            the window only: a key pressed and let go as SDL delivers it to the window
//                                  (f1 to f12), through the whole order (app/WindowEvents.h, then the frame)
//   7.00  windowclose              the window only: its close asked as its close button asks it (the close request)
//   7.00  drop out/a.json b.txt    the window only: files dropped on the window as SDL delivers them, a line one drop
//                                  whatever else the script does at that time: its beginning, each file, its completion
//                                  (its route: app/Main.cpp's rawEvent, WindowCommands::openDropped); `drop app FILE`:
//                                  dropped with no window, as the system's "Open With" sends one
//   9.00  print                    a line of telemetry on the standard output
//  10.00  end                      the run ends here: the file's last line (one after it is refused)
//
// A check that fails is counted and said, and the run goes on; the program's exit code says whether any did. A check
// reads the state at its time: no later line acts in the same frame before it is read.
// A line that cannot do what it says fails too: a key no board has, a windowkey past f12 and a word the script does not
// know are refused before the run, with the line's number (parseScript); what only the run can tell (no such parameter, a
// file that does not open, no simulator to ask, a line that is the other program's: the window takes no wheel or
// shot, tee-headless no window; a press outside the window) is said and counted as it is read (failScriptLine), and the run goes on.
// Every line is run, however slow the frames: past its `end` a run goes on until the last has been, and one that ends
// first (its window closed, or ticking no more) fails, naming the lines (sayScriptDone).
#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace tee::app
{
    struct ScriptEvent
    {
        enum class Kind
        {
            key, set, pointer, wheel, shot, expect, print, quality, open, end, windowKey, drop, windowClose, await
        };
        double time = 0.0;
        Kind kind = Kind::print;
        int line = 0;               // in the file, for a message
        std::string name;           // key: its name; set: the id; pointer: move, down, up, click; shot: the file;
                                    // expect: what is checked
        std::string op;             // expect: the comparison
        std::vector<std::string> files;     // drop: the files of the one drop, at least one
        double a = 0.0, b = 0.0, c = 0.0;   // key: a = 1 down, 0 up; set: a the value; pointer: a, b the point; wheel: a, b
                                            // the point, c dy; expect: a the number; windowkey: a its number (11: f11); drop: a = 1 with no
                                            // window; await: a the number, b its bound
    };

    struct Script
    {
        std::vector<ScriptEvent> events;    // by time; those of one time in the file's order
        double end = -1.0;                  // the time of its `end`, or of its last event; negative: empty
    };

    // How much of a script a run has done, `read` of its events being read. A line counts as run when all of it was (a
    // `tap` is two events); its `end` is no line: it says when, not what.
    struct ScriptCount
    {
        int lines = 0, linesRun = 0;
        int checks = 0;                 // the `expect`s and `await`s it has
        std::vector<int> unrun;         // the lines not run, by number
    };
    ScriptCount countScript(const Script&, std::size_t read);

    // Said when a run ends: each line never run (FAILED, with its number), and "script: 31 of 31 lines run, 24 of 24
    // checks". Returns the failures: the lines never run, and one when checks were read but not made. A run that did
    // not do its whole script has proved nothing about the rest of it, so it fails.
    int sayScriptDone(const Script&, std::size_t read, int checksMade);

    // The verb a line is written with, for a message ("drop"; a tap is two of "key").
    const char* verbOf(const ScriptEvent& e);

    // A line that could not do what it says: "FAILED: script line 7: no parameter 'sise'" on the standard error. Returns
    // the failures it adds: one.
    int failScriptLine(const ScriptEvent& e, const std::string& why);

    // An `expect`'s comparison: x op y (>, <, >=, <=, ==, !=).
    bool compareScript(double x, const std::string& op, double y);

    // The window's script clock: the run's seconds since the script began, standing still while an `await` waits.
    struct ScriptClock
    {
        const ScriptEvent* awaiting = nullptr;  // the await the clock stands for, or none
        double since = 0.0;                     // the run's seconds when it began
        double stood = 0.0;                     // the seconds the clock stood for the awaits that ended

        double time(double run) const { return (awaiting != nullptr ? since : run) - stood; }
        void wait(const ScriptEvent& e, double run)
        {
            awaiting = &e;
            since = run;
        }
        // This frame's value of what is awaited: held or missed (its bound passed) end the wait; else still waiting.
        enum class Read { waiting, held, missed };
        Read read(double run, bool known, double x);
    };

    // Reads a script's text. False, and why (with the line), for a line it cannot read.
    bool parseScript(const std::string& text, Script& out, std::string& why);
    bool loadScript(const std::string& path, Script& out, std::string& why);

    // The script a render runs when none is given: the start key, a rev, and the start key held to switch off, laid
    // over `seconds`.
    Script defaultScript(double seconds);
}
