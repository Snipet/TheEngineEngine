// app/Options.h: the application's command line, the same for the window (TheEngineEngine) and for tee-headless.
#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace tee::app
{
    struct Options
    {
        bool help = false;
        bool version = false;
        bool info = false;              // --info: print the versions, the renderer and the audio device, and exit
        std::string engine = "auto";    // --engine sim|ref|tone: the simulator (sim/engine.fm), the reference (sim/ref)
                                        // or the stand-in tone; auto: the simulator where its source is, else the
                                        // reference
        std::string sim;                // --sim DIR: the folder that holds ref/program.fm (default: beside the executable)
        std::string preset;             // --preset NAME|FILE
        std::vector<std::pair<std::string, double>> sets;   // --set id=value, in order, after the preset
        bool checks = false;            // --checks: the loop budget and the bounds checks
        int frames = -1;                // --frames N: run N frames and exit
        int minimiseAfter = -1;         // --minimise-after N: the window minimised after N frames (hidden where that
                                        // is not honoured), its state and ticks said twice a second, closed 20 s on
        std::string shot;               // --shot FILE.png: the last frame's picture
        std::string screenshot;         // --screenshot FILE.png: the window's last frame, as FunkGui writes it
                                        // (Window::writePng): at a machine's end, or when a person closes the window
        std::string resizeSweep;        // --resize-sweep DIR: after the frames, the window resized through a sweep of
                                        // sizes, each size's frame written to DIR (as FunkGui's examples do)
        bool resizeQuick = false;       // --resize-quick: the sweep's 16 sizes, not its 52
        std::string detach;             // --detach ID: that workspace in a window of its own at launch (card FG3: "scope")
        std::string detachedShot;       // --detached-shot FILE.png: that window's last frame (Window::writePng), at a
                                        // machine's end
        int detachMinimise = -1;        // --detach-minimise A,B (a test's): the main window minimised after A frames of the
        int detachRestore = -1;         // engine's clock and restored after B, the detached one ticking on; each phase said
        int detachCloseAfter = -1;
        std::string detachExpect;       // --detach-expect beside (a test's): the detached window must have been placed
                                        // beside the main one, its left edge at the main window's right plus the gap      // --detach-close-after N: that window closed (BRING BACK) after N frames of the
                                        // engine's clock, the main window running on
        double seconds = -1.0;          // --seconds S: render S seconds with no device and exit
        std::string wav;                // --wav FILE.wav: what was rendered
        std::string record;             // --record FILE.wav: the window's output, written while it plays
        bool frameTimes = false;        // --frame-times: when each frame began and what each part of it cost, said at
                                        // the exit (app/FrameTimes.h); or the environment's TEE_FRAME_TIMES=1
        std::string frameRows;          // --frame-rows FILE: the same, and every frame a line of FILE; or TEE_FRAME_TIMES=FILE
        std::string script;             // --script FILE: inputs at times (app/Script.h)
        int rate = 48000;               // --rate N: the rate of a render with no device
        int block = 256;                // --block N: the block size of a render with no device
        int buffer = 256;               // --buffer N: the buffer asked of the audio device, in frames
        bool bufferGiven = false;       // without it, the settings file's
        int theme = 0;                  // --theme 0|1
        bool themeGiven = false;        // the window follows the saved preference without it
        double dpi = 1.0;               // --scale S (or --dpi S): a headless picture's pixels a logical px
        int width = 0, height = 0;      // --size WxH: the logical size (0: the Panel's own)
        double dynoWait = 0.0;          // --dyno-wait S: tee-headless waits for the dyno's first curve
        std::string panel;              // --panel plain: the shell's own plain Panel, not the interface package's
        bool refPanel = false;          // --ref-panel: the reference engine in its own panel (as --engine ref)
        std::string workspace;          // --workspace ID[:PAGE]: the frame opens on that workspace (its name on the rail)
        std::vector<std::string> pilots;   // --pilot ID (repeatable; card UI-P1): that workspace's pilot in its slot
                                           // (ui/app/ViewWorkspace.h); none (the default): the frame as it was
        bool noAudio = false;           // --no-audio: the window with no device (nothing plays)
        bool keepGoing = false;         // --keep-going: a program that does not compile is no reason to stop a render
        std::string quality;            // --quality full|economy: the simulator's inner rate (empty: the settings')
        bool expectFault = false;       // --expect-fault: a run where the engine diverges and is restarted is not a failure
        std::vector<std::pair<std::string, double>> holds;   // --hold-value PATH=VALUE (a test's): held before every call
        double holdCompile = 0.0;       // --hold-compile S (tee-headless, a test's): the engine's compile is held back for
                                        // S seconds of the run (its frames drawn meanwhile), then waited for
        double probeInput = -1.0;       // --probe-input [--probe-seconds S]: the game controllers SDL sees, and S
                                        // seconds (60) of their changes (app/InputProbe.h); the window: -1 none
        bool probeWheel = false;        // --probe-wheel (with --probe-input): a G29's raw reports read through the HID API
        bool probeSwitch = false;       // --switch (with --probe-wheel): first its switch to its own mode (WheelProbe.h)
        bool cold = false;              // --cold (or the settings' coldStart): the engine starts cold, not at its working
                                        // temperatures (each new instance: at load, a device's prepare, a fault's restart)
        bool reference = false;         // --reference: the window opens no build: the simulator's defaults, every model
                                        // switch at Reference (for comparisons); without it, the first build
        std::string firstBuild;         // --first-build FILE (a test's): the first build in place of content/builds/first.json
        std::string open;               // a bare path (one): the build file the window opens over its launch build, as
                                        // File, Open opens one ("Open With" on Windows and Linux gives the file so)
        bool background = false;        // not an option: the window compiles the engine in the background
        // not from the command line: the units the settings file remembers, for the frame ("quantity=unit" lines)
        std::string unitChoices;
    };

    // Where --workspace all puts a workspace's picture: --shot's name with "-<id>" before a .png.
    std::filesystem::path workspacePicture(const std::filesystem::path& shot, const std::string& id);

    // Reads argv. False, and why, for an option it does not know, a value that is none, a second bare path, or an
    // option that would do nothing beside the others (--detached-shot without --detach, --info with --screenshot,
    // --resize-quick without --resize-sweep; a bare path with --preset, --reference or --seconds).
    bool parseOptions(int argc, char** argv, Options& out, std::string& why);

    // The options, a line each, for --help.
    std::string usage(const char* program);
}
