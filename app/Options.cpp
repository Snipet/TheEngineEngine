// app/Options.cpp: Options.h.
#include "Options.h"

#include <cstdio>
#include <cstdlib>
#include <string_view>

namespace tee::app
{
    namespace
    {
        bool number(const std::string& text, double& out)
        {
            if (text.empty())
                return false;
            char* end = nullptr;
            out = std::strtod(text.c_str(), &end);
            return end != nullptr && *end == '\0' && out == out;
        }
    }

    std::filesystem::path workspacePicture(const std::filesystem::path& shot, const std::string& id)
    {
        std::filesystem::path name = shot.stem();
        name += "-" + id + ".png";
        return shot.parent_path() / name;
    }

    bool parseOptions(int argc, char** argv, Options& o, std::string& why)
    {
        for (int i = 1; i < argc; ++i)
        {
            const std::string_view arg = argv[i];
            // an option's value: the next argument
            const auto value = [&](std::string& out) {
                if (i + 1 >= argc)
                {
                    why = std::string(arg) + " wants a value";
                    return false;
                }
                out = argv[++i];
                return true;
            };
            const auto real = [&](double& out, double least, double most) {
                std::string text;
                if (!value(text))
                    return false;
                if (!number(text, out) || out < least || out > most)
                {
                    why = std::string(arg) + ": '" + text + "' is no value for it";
                    return false;
                }
                return true;
            };
            const auto whole = [&](int& out, int least, int most) {
                double v = 0.0;
                if (!real(v, least, most))
                    return false;
                out = static_cast<int>(v);
                return true;
            };

            if (arg == "--help" || arg == "-h")
                o.help = true;
            else if (arg == "--version")
                o.version = true;
            else if (arg == "--info")
                o.info = true;
            else if (arg == "--checks")
                o.checks = true;
            else if (arg == "--no-audio")
                o.noAudio = true;
            else if (arg == "--keep-going")
                o.keepGoing = true;
            else if (arg == "--engine")
            {
                if (!value(o.engine))
                    return false;
                if (o.engine != "ref" && o.engine != "sim" && o.engine != "tone" && o.engine != "auto")
                {
                    why = "--engine is sim, ref or tone";
                    return false;
                }
            }
            else if (arg == "--ref-panel")
                o.refPanel = true;
            else if (arg == "--workspace")
            {
                if (!value(o.workspace))
                    return false;
            }
            else if (arg == "--pilot")
            {
                std::string id;
                if (!value(id))
                    return false;
                o.pilots.push_back(id);
            }
            else if (arg == "--panel")
            {
                if (!value(o.panel))
                    return false;
                if (o.panel != "plain" && o.panel != "main")
                {
                    why = "--panel is plain or main";
                    return false;
                }
            }
            else if (arg == "--sim")
            {
                if (!value(o.sim))
                    return false;
            }
            else if (arg == "--preset")
            {
                if (!value(o.preset))
                    return false;
            }
            else if (arg == "--set")
            {
                std::string text;
                if (!value(text))
                    return false;
                const std::size_t eq = text.find('=');
                double v = 0.0;
                if (eq == std::string::npos || eq == 0 || !number(text.substr(eq + 1), v))
                {
                    why = "--set wants id=value, as --set size=6.2";
                    return false;
                }
                o.sets.emplace_back(text.substr(0, eq), v);
            }
            else if (arg == "--frames")
            {
                if (!whole(o.frames, 0, 10000000))
                    return false;
            }
            else if (arg == "--minimise-after")
            {
                if (!whole(o.minimiseAfter, 1, 100000))
                    return false;
            }
            else if (arg == "--shot")
            {
                if (!value(o.shot))
                    return false;
            }
            else if (arg == "--screenshot")
            {
                if (!value(o.screenshot))
                    return false;
            }
            else if (arg == "--detach")
            {
                if (!value(o.detach))
                    return false;
            }
            else if (arg == "--detached-shot")
            {
                if (!value(o.detachedShot))
                    return false;
            }
            else if (arg == "--detach-minimise")
            {
                std::string v;
                if (!value(v) || std::sscanf(v.c_str(), "%d,%d", &o.detachMinimise, &o.detachRestore) != 2
                    || o.detachMinimise < 1 || o.detachRestore <= o.detachMinimise + 20)
                {
                    std::fprintf(stderr, "--detach-minimise A,B: two frame counts, B at least 21 past A\n");
                    return false;
                }
            }
            else if (arg == "--detach-expect")
            {
                if (!value(o.detachExpect) || o.detachExpect != "beside")
                {
                    std::fprintf(stderr, "--detach-expect: only 'beside'\n");
                    return false;
                }
            }
            else if (arg == "--detach-close-after")
            {
                if (!whole(o.detachCloseAfter, 1, 10000000))
                    return false;
            }
            else if (arg == "--resize-sweep")
            {
                if (!value(o.resizeSweep))
                    return false;
            }
            else if (arg == "--resize-quick")
                o.resizeQuick = true;
            else if (arg == "--seconds")
            {
                if (!real(o.seconds, 0.0, 86400.0))
                    return false;
            }
            else if (arg == "--wav")
            {
                if (!value(o.wav))
                    return false;
            }
            else if (arg == "--record")
            {
                if (!value(o.record))
                    return false;
            }
            else if (arg == "--frame-times")
                o.frameTimes = true;
            else if (arg == "--frame-rows")
            {
                if (!value(o.frameRows))
                    return false;
                o.frameTimes = true;
            }
            else if (arg == "--script")
            {
                if (!value(o.script))
                    return false;
            }
            else if (arg == "--rate")
            {
                if (!whole(o.rate, 8000, 384000))
                    return false;
            }
            else if (arg == "--block")
            {
                if (!whole(o.block, 1, 8192))
                    return false;
            }
            else if (arg == "--buffer")
            {
                if (!whole(o.buffer, 16, 8192))
                    return false;
                o.bufferGiven = true;
            }
            else if (arg == "--theme")
            {
                if (!whole(o.theme, 0, 1))
                    return false;
                o.themeGiven = true;
            }
            else if (arg == "--dpi" || arg == "--scale")
            {
                if (!real(o.dpi, 0.5, 4.0))
                    return false;
            }
            else if (arg == "--quality")
            {
                if (!value(o.quality))
                    return false;
                if (o.quality != "full" && o.quality != "economy")
                {
                    why = "--quality is full or economy";
                    return false;
                }
            }
            else if (arg == "--hold-compile")
            {
                if (!real(o.holdCompile, 0.0, 600.0))
                    return false;
            }
            else if (arg == "--hold-value")
            {
                std::string text;
                if (!value(text))
                    return false;
                const std::size_t eq = text.find('=');
                double v = 0.0;
                if (eq == std::string::npos || eq == 0 || !number(text.substr(eq + 1), v))
                {
                    why = "--hold-value: '" + text + "' is not PATH=VALUE";
                    return false;
                }
                o.holds.emplace_back(text.substr(0, eq), v);
            }
            else if (arg == "--expect-fault")
                o.expectFault = true;
            else if (arg == "--probe-input")
            {
                if (o.probeInput < 0.0)
                    o.probeInput = 60.0;
            }
            else if (arg == "--probe-wheel")
                o.probeWheel = true;
            else if (arg == "--switch")
                o.probeSwitch = true;
            else if (arg == "--probe-seconds")
            {
                if (!real(o.probeInput, 0.0, 3600.0))
                    return false;
            }
            else if (arg == "--cold")
                o.cold = true;
            else if (arg == "--reference")
                o.reference = true;
            else if (arg == "--first-build")
            {
                if (!value(o.firstBuild))
                    return false;
            }
            else if (arg == "--size")
            {
                std::string text;
                if (!value(text))
                    return false;
                const std::size_t x = text.find_first_of("xX");
                double w = 0.0, h = 0.0;
                if (x == std::string::npos || !number(text.substr(0, x), w) || !number(text.substr(x + 1), h) || w < 320
                    || h < 200 || w > 8192 || h > 8192)
                {
                    why = "--size: '" + text + "' is no size (WxH in logical px, as 1280x800)";
                    return false;
                }
                o.width = static_cast<int>(w);
                o.height = static_cast<int>(h);
            }
            else if (arg == "--dyno-wait")
            {
                if (!real(o.dynoWait, 0.0, 3600.0))
                    return false;
            }
            else if (!arg.empty() && arg.front() != '-')
            {
                // a bare path: the build file to open (one: "Open With" gives one a process)
                if (!o.open.empty())
                {
                    why = "one build file at a time: '" + o.open + "' and '" + std::string(arg) + "' were given";
                    return false;
                }
                o.open = arg;
            }
            else
            {
                why = "no option '" + std::string(arg) + "' (--help lists them)";
                return false;
            }
        }
        // options that would do nothing beside the others: refused, not ignored
        if (!o.detachedShot.empty() && o.detach.empty())
        {
            why = "--detached-shot pictures the window --detach ID opens, and no --detach was given";
            return false;
        }
        if (o.info && !o.screenshot.empty())
        {
            why = "--info prints and exits before a frame is kept: --screenshot would write nothing (give one or the other)";
            return false;
        }
        if (o.frameTimes && (o.info || o.seconds >= 0.0))
        {
            why = std::string("--frame-times records the window's frames, and ") + (o.info ? "--info" : "--seconds")
                  + " runs none";
            return false;
        }
        if (o.resizeQuick && o.resizeSweep.empty())
        {
            why = "--resize-quick shortens --resize-sweep DIR, and no --resize-sweep was given";
            return false;
        }
        if (!o.open.empty() && (!o.preset.empty() || o.reference))
        {
            why = "the build file '" + o.open + "' and " + (o.reference ? "--reference" : "--preset")
                  + " both name the build to open: give one";
            return false;
        }
        if (!o.open.empty() && o.seconds >= 0.0)
        {
            why = "the build file '" + o.open + "': --seconds renders with no window, which opens no file (--preset FILE does)";
            return false;
        }
        if (o.probeSwitch && !o.probeWheel)
        {
            why = "--switch sends a G29 its switch to its own mode only as part of --probe-wheel, and no --probe-wheel "
                  "was given";
            return false;
        }
        if (o.probeWheel && o.probeInput < 0.0)
        {
            why = "--probe-wheel is a part of --probe-input, and no --probe-input was given";
            return false;
        }
        if (o.refPanel)
            o.engine = "ref";       // the reference's panel shows the reference
        return true;
    }

    std::string usage(const char* program)
    {
        std::string u = "usage: ";
        u += program;
        u += " [options] [BUILD.json]\n"
             "  BUILD.json             the window: that build file opened over the launch's, as File, Open opens one\n"
             "                         (as \"Open With\" gives it; one file; not with --preset, --reference, --seconds)\n"
             "  --info                 print the versions, the renderer and the audio device, and exit\n"
             "  --engine sim|ref|tone  the simulator (sim/engine.fm: the default) in the application's frame, the\n"
             "                         reference (sim/ref) in its own panel, or a plain tone that needs no compiler\n"
             "  --ref-panel            the reference engine in its own panel (as --engine ref)\n"
             "  --workspace ID[:PAGE]  the frame opens on that workspace, by its name on the rail (and its page, from 1)\n"
             "  --pilot ID             that workspace's pilot (garage, engine, valves) in its place on the rail; may be\n"
             "                         given many times; without it, the workspaces as they are\n"
             "  --sim DIR              the folder that holds engine.fm and ref/ (default: sim/ beside the executable)\n"
             "  --preset NAME|FILE     a preset of content/ref/presets (the simulator: a build of content/builds),\n"
             "                         by its file's name, or a file\n"
             "  --set ID=VALUE         a parameter, after the preset; may be given many times\n"
             "  --checks               compile with the loop budget and the bounds checks\n"
             "  --frames N             run N frames, then exit\n"
             "  --minimise-after N     the window minimised after N frames (hidden if not honoured), what SDL\n"
             "                         says of it and the ticks twice a second, closed 20 s on (scripts/run-wake.sh)\n"
             "  --shot FILE.png        write the last frame's picture\n"
             "  --screenshot FILE.png  the window: its last frame as FunkGui writes it (Window::writePng), at the\n"
             "                         end of a machine's run, or when the window is closed\n"
             "  --detach ID            that workspace (scope) in a window of its own beside the main one, at launch\n"
             "  --detached-shot FILE.png  that window's last frame (Window::writePng), at the end of a machine's run\n"
             "  --detach-close-after N that window closed after N frames of the engine's clock (a test's)\n"
             "  --detach-expect beside that window must be placed beside the main one, in the desktop's units (a test's)\n"
             "  --detach-minimise A,B  the main window minimised after A frames and restored after B, the detached\n"
             "                         one ticking on; what each window and the frame's own work did, said (a test's)\n"
             "  --resize-sweep DIR     the window: after the frames, resized through a sweep of sizes, each size's\n"
             "                         frame written to DIR (TEE_RESIZE_TRACE=1: FunkGui traces each resize event)\n"
             "  --resize-quick         the sweep's 16 sizes (the one px steps, then six large ones down and up)\n"
             "  --seconds S            render S seconds with no audio device, then exit\n"
             "  --wav FILE.wav         write what was rendered (with --seconds, or --frames in tee-headless)\n"
             "  --record FILE.wav      the window's output written to a file while it plays\n"
             "  --frame-times          the window: when each frame began and what each part of it cost, recorded in\n"
             "                         memory; at the exit a page that says where late frames were late, printed and kept\n"
             "                         as frame-times.txt beside the settings file (or the environment: TEE_FRAME_TIMES=1)\n"
             "  --frame-rows FILE      the same, and every frame a line of FILE (or TEE_FRAME_TIMES=FILE)\n"
             "  --script FILE          inputs at times: keys, the pointer, parameters, pictures, checks\n"
             "  --rate N, --block N    the rate and block size of a render with no device (48000, 256)\n"
             "  --buffer N             the buffer asked of the audio device, in frames (the settings file's; 256)\n"
             "  --no-audio             open no audio device\n"
             "  --panel plain          the plain Panel (numbers and dials), whatever interface the build has\n"
             "  --theme 0|1            the theme (graphite, paper)\n"
             "  --scale S (--dpi S)    a headless picture's pixels a logical px (1, 1.5, 2)\n"
             "  --size WxH             the window's or the picture's logical size (the frame's smallest: 1100x700)\n"
             "  --dyno-wait S          tee-headless: wait up to S seconds for the dyno's first curve before the first\n"
             "                         frame, so a picture shows it\n"
             "  --keep-going           with --seconds or --frames: go on when the program does not compile\n"
             "  --quality full|economy the simulator inside at 96 kHz (full, the default) or 48 kHz (economy: about half\n"
             "                         the CPU, the top octave lost); the settings file's when not given\n"
             "  --probe-input          (the window's program) list the game controllers SDL sees (a wheel's axes, buttons,\n"
             "                         force feedback), then print their changes for 60 s (--probe-seconds S); no window\n"
             "  --probe-wheel          with --probe-input: a G29's raw input reports too, read through the HID API; sends\n"
             "                         nothing\n"
             "  --switch               with --probe-wheel: offer to send a G29 at PS3 (compatibility mode) the two reports\n"
             "                         of its switch to its own mode, as macOS does at every plug-in: shows what and how it\n"
             "                         is undone, and sends them only when you type the word it asks for on the terminal\n"
             "  --cold                 the engine starts cold (the oil and water at the air's), not warm\n"
             "  --reference            the window opens no build: the simulator's defaults, every model at Reference\n"
             "                         (without it: the remembered build, else content/builds/first.json)\n"
             "  --first-build FILE     the build a first launch opens, in place of content/builds/first.json (a test's)\n"
             "  --expect-fault         an offline run in which the engine diverges and is restarted still exits 0\n"
             "  --hold-value PATH=V    (tests) a value of the simulator's held before every call: crank.omega=1e7\n"
             "  --hold-compile S       (tests; tee-headless) the engine's compile held back for S seconds of the run, its\n"
             "                         frames drawn meanwhile, then waited for\n"
             "  --version, --help\n";
        return u;
    }
}
