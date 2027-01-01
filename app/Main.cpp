// app/Main.cpp: TheEngineEngine, the application in a window. It finds sim/ beside the executable, compiles it, opens
// the audio device, opens the window (FunkGui's desktop::App and one Window: SDL3's window, bgfx under it) and runs: the keyboard, a
// gamepad and the Panel's own controls into one ControlsFrame a frame, the simulator on the audio thread, the Panel
// drawing what it says. A program that does not compile is shown in the window, in the compiler's words, and the
// application stays up.
//
//   TheEngineEngine                         run
//   TheEngineEngine --info                  the versions, the renderer, the audio device; exit
//   TheEngineEngine --frames N --shot f.png N frames (and a --script to its end), the last picture read back from the GPU
//   TheEngineEngine --seconds S --wav f.wav S seconds rendered with no window and no device (app/Offline.h); exit 0
//   TheEngineEngine --help                  the rest
//
// It is a console program on Windows for now: what it prints (the compile's time, the audio device, an error) is
// what a person testing it is asked for (docs/checkpoints/M1.md).
#include "AssistantWake.h"
#include "DetachedWindow.h"
#include "Engine.h"
#include "InputProbe.h"
#include "Launch.h"
#include "Offline.h"
#include "Options.h"
#include "Script.h"
#include "WindowCommands.h"
#include "WindowEvents.h"
#include "TickHook.h"
#include "WindowState.h"

#include "audio/AudioDevice.h"
#include "audio/Recorder.h"
#include "files/BuildFiles.h"
#include "files/Png.h"
#include "input/Controls.h"
#include "input/Keys.h"
#include "input/SdlInput.h"
#include "input/g29/G29Input.h"
#include "input/g29/RacingWheel.h"
#include "player/RefAdapter.h"
#include "player/SimAdapter.h"
#include "settings/Settings.h"
#include "tee/Build.h"
#include "tee/FullRateProgram.h"
#include "tee/Telemetry.h"
#if defined(TEE_HAS_UI_FRAME)
 #include "app/Detached.h"   // DetachedWorkspace::keysLost: SCOPE's window losing the keyboard
 #include "tee/assistant/Session.h"   // card A: the assistant the frame holds (Shown::assistant)
#endif

#include <bgfx/bgfx.h>       // bgfx::getStats and bx's clock: the frame recorder's split of bgfx::frame (app/FrameTimes.h)
#include <bx/timer.h>
#include <funkgui/core/Version.h>
#include <funkgui/desktop/App.h>

#if defined(TEE_HAS_UI)
 #include "app/Look.h"                   // look::shiftLightBefore: the DRIVE view's shift lights, the wheel's too
 #include "kit/shaders/Registry.h"       // the interface package's panel shaders (ui/)
 // U5's atmosphere shaders (shaders/fx: glow, flame, smoke, shimmer), where the build made their table
 #if __has_include("tee/ui/shaders/fx.h") && __has_include("views/fx/Fx.h")
  #include "tee/ui/shaders/fx.h"
  #include "views/fx/Fx.h"
  #define TEE_HAS_FX 1
 #endif
#endif

#define SDL_MAIN_HANDLED         // main() below is the program's own: SDL_main.h is taken only for SDL_SetMainReady
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <set>
#include <array>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using namespace tee;

    // The status line a Panel shows: what plays and the audio device; or the error.
    std::string statusOf(const app::Engine& engine, const std::string& audio, const std::string& stopped)
    {
        if (!engine.error.empty())
            return "error: the program did not start\n" + engine.error;
        if (stopped.rfind("stopped:", 0) == 0)   // by its own faults, until START: the host's own sentence
            return stopped;
        if (!stopped.empty())
            return "error: the program was stopped\n" + stopped;
        return engine.name + "   " + audio;
    }

    // --resize-sweep DIR (after FunkGui's examples/common/ExampleApp.h): the window resized by the program through a
    // sweep of logical sizes, each followed by turns of the loop until the window has drawn the size asked (the system may
    // answer late: at most 8 s of waiting for it) and it no longer changes; each such frame written to DIR/resize-<nnn>-<w>x<h>.png (Window::writePng), and a line a step: the size
    // asked, the Panel's and the drawable's sizes, the scale, and the live-resize counts (Diagnostics::resizeFrames,
    // resizeSkipped, resizeCoalesced, pendingFrames). TEE_RESIZE_TRACE=1 has FunkGui trace every resize event
    // (src/desktop/HostWindow.cpp).
    //
    // The sweep must really resize wherever it runs (the lead, 17 Dec: on CI's macOS runner the window opens at the
    // frame's smallest, and a sweep down from there asked 52 sizes under it and changed nothing). So: four one px steps,
    // then `steps` steps to the far size and `steps` back, the far size being the frame's smallest (sweeping down) or,
    // when the window starts at or near its smallest, the start plus 888 x 456 bounded by the display's usable area
    // (sweeping up). Every step lands on a size of its own, between the limits, so each should change the drawable.
    // The last line counts the steps that did; the run fails when fewer than all but two did (a vacuous sweep never
    // prints success), or a step never reached its size, or a frame was not written.
    //
    // When the display holds nothing larger than the window (CI's macOS runner: usable 1024x613 points, the window at
    // the frame's smallest, 1100x700), a probe asks 64 px wider: if the drawable grew, the system lets the window pass
    // the display's edge, and the sweep is of the WIDTH only (the height fixed), up 888 px and back, under the same
    // rules; if it did not in those 8 s, one line "resize: NOT RUN: ..." says why, and the run does not fail for it (no "N steps"
    // line follows, so no test that wants a sweep passes; CI warns with that line). TEE_RESIZE_USABLE=WxH and
    // TEE_RESIZE_NO_GROW=1 are a test's: the display's usable area, and a system that will not let the window grow. `quick`: 6 steps each way (16
    // sizes in all), else 24 (52).
    int resizeSweep(const std::function<bool()>& pump, funkgui::desktop::Window& w, const std::string& folder, bool quick)
    {
        std::error_code ec;
        const std::filesystem::path dir(folder);
        std::filesystem::create_directories(dir, ec);
        const int w0 = w.diagnostics().logicalW, h0 = w.diagnostics().logicalH;
        const int minW = std::max(1, w.panel().minWidth()), minH = std::max(1, w.panel().minHeight());
        // the display's usable area in logical px (SDL gives points on macOS, pixels elsewhere); a title bar's room off.
        // TEE_RESIZE_USABLE=WxH stands in for it (a test's: the macOS runner's 1024x613 reproduced on Linux)
        int maxW = 1 << 14, maxH = 1 << 14, usableW = 0, usableH = 0;
        SDL_Rect usable{};
        if (const char* given = std::getenv("TEE_RESIZE_USABLE");
            given != nullptr && std::sscanf(given, "%dx%d", &usableW, &usableH) == 2 && usableW > 0 && usableH > 0)
        {
            maxW = usableW;
            maxH = usableH - 64;
        }
        else if (const SDL_DisplayID display = SDL_GetDisplayForWindow(w.sdlWindow());
                 display != 0 && SDL_GetDisplayUsableBounds(display, &usable) && usable.w > 0 && usable.h > 0)
        {
#if defined(__APPLE__)
            const double toLogical = 1.0;
#else
            const double toLogical = 1.0 / std::max(1.0, w.displayScale());
#endif
            usableW = static_cast<int>(usable.w * toLogical);
            usableH = static_cast<int>(usable.h * toLogical);
            maxW = usableW;
            maxH = usableH - 64;
        }
        // Turns of the loop until `arrived` says the size asked is there and three turns have drawn the same. A size is
        // a request: the window system answers when it does (X11's window manager; a busy machine's, late), so a size
        // that holds still says nothing before the answer (shell.window.resize.edge, 23 Dec: "NOT RUN", from a window
        // that had not been answered yet). Waited for at most 8 s (seen: 2.1 s, a held manager on a machine at three
        // times its cores); a size that never comes is then taken as it is, once still, and the ones after it are waited for
        // half a second, so that a window that answers nothing does not hold a sweep for minutes. Returns how long the
        // answer took, in ms, or -1: it never came.
        Uint64 patience = 8000;
        const auto settle = [&pump, &w, &patience](const auto& arrived) {
            const Uint64 asked = SDL_GetTicks();
            int lastW = -1, lastH = -1, still = 0, took = -1;
            while (pump())
            {
                w.nudgeFullRate();
                const auto d = w.diagnostics();
                const Uint64 waited = SDL_GetTicks() - asked;
                still = d.physW == lastW && d.physH == lastH ? still + 1 : 0;
                lastW = d.physW;
                lastH = d.physH;
                if (took < 0 && arrived(d))         // (whenever it is first seen: this thread may have been held up too)
                    took = static_cast<int>(waited);
                // (twice the bound: a size that never holds still does not hold the run)
                if ((still >= 3 && (took >= 0 || waited >= patience)) || waited >= 2 * patience)
                    break;
            }
            if (took < 0)
                patience = 500;
            return took;
        };
        bool up = (w0 - minW) + (h0 - minH) < 100;   // at or near the smallest: room above only
        // (up: never under the start, where a small display leaves no room: that side then stays)
        int farW = up ? std::max(w0, std::min(w0 + 888, maxW)) : std::max(minW, w0 - 888);
        int farH = up ? std::max(h0, std::min(h0 + 456, maxH)) : std::max(minH, h0 - 456);
        bool widthOnly = false;
        if (std::abs(farW - w0) < 16 && std::abs(farH - h0) < 16)
        {
            // The display leaves no room (CI's macOS runner: usable 1024x613 points, the window 1100x700, its smallest).
            // A window may still grow past the display's edge (AppKit keeps a titled window's top on the screen and its
            // width free): probe 64 px wider, the height as it is. TEE_RESIZE_NO_GROW=1 (a test's) asks nothing, as a
            // system that refuses would answer.
            const auto before = w.diagnostics();
            const int probeW = w0 + 64, probeH = h0;
            const char* noGrow = std::getenv("TEE_RESIZE_NO_GROW");
            const bool asks = noGrow == nullptr || std::string(noGrow) != "1";
            int took = -1;
            if (asks)
            {
                if (!w.isOpen() || !w.setSize(probeW, probeH))
                {
                    std::fprintf(stderr, "resize: the window cannot be resized (a fixed Panel)\n");
                    return 1;
                }
                took = settle([&before](const auto& d) { return d.physW > before.physW; });
            }
            const auto probed = w.diagnostics();
            if (probed.physW <= before.physW)
            {
                std::printf("resize: NOT RUN: the display's usable %dx%d cannot hold a window larger than %dx%d, and the "
                            "system would not let it grow (probe asked %dx%d, got %dx%d%s)\n",
                            usableW, usableH, w0, h0, probeW, probeH, probed.logicalW, probed.logicalH,
                            asks ? ": it never grew in the 8 s waited" : ": not asked, TEE_RESIZE_NO_GROW");
                return 0;
            }
            widthOnly = true;
            up = true;
            farW = w0 + 888;
            farH = h0;
            std::printf("resize: from %dx%d up to %dx%d, WIDTH ONLY, past the display's edge: the display's usable %dx%d "
                        "holds nothing larger than the frame's smallest %dx%d, and a probe 64 px wider grew the drawable "
                        "(%d to %d px, %d ms after it was asked)\n",
                        w0, h0, farW, farH, usableW, usableH, minW, minH, before.physW, probed.physW, took);
        }
        else
            std::printf("resize: from %dx%d %s to %dx%d (the frame's smallest %dx%d, the display's usable %dx%d)\n", w0,
                        h0, up ? "up" : "down", farW, farH, minW, minH, usableW, usableH);
        const int sign = up ? 1 : -1;
        const int aW = w0 + 4 * sign, aH = widthOnly ? h0 : h0 + 4 * sign;   // where the one px steps end
        std::vector<std::pair<int, int>> sizes;
        for (int i = 1; i <= 4; ++i)
            sizes.emplace_back(w0 + sign * i, widthOnly ? h0 : h0 + sign * i);
        const int steps = quick ? 6 : 24;
        for (int i = 1; i <= steps; ++i)
            sizes.emplace_back(aW + (farW - aW) * i / steps, aH + (farH - aH) * i / steps);
        for (int i = 1; i <= steps; ++i)
            sizes.emplace_back(farW + (aW - farW) * i / steps, farH + (aH - farH) * i / steps);
        int code = 0, n = 0, reachedCount = 0, changed = 0, longest = 0;
        int lastPhysW = w.diagnostics().physW, lastPhysH = w.diagnostics().physH;
        for (const auto& [sw, sh] : sizes)
        {
            ++n;
            if (!w.isOpen() || !w.setSize(std::max(1, sw), std::max(1, sh)))
            {
                std::fprintf(stderr, "resize: the window cannot be resized (a fixed Panel)\n");
                return 1;
            }
            longest = std::max(longest, settle([&, wantW = sw, wantH = sh](const auto& now) {
                return now.logicalW == std::max(wantW, minW) && now.logicalH == std::max(wantH, minH);
            }));
            const auto d = w.diagnostics();
            const bool moved = d.physW != lastPhysW || d.physH != lastPhysH;
            changed += moved ? 1 : 0;
            lastPhysW = d.physW;
            lastPhysH = d.physH;
            char file[64];
            std::snprintf(file, sizeof file, "resize-%03d-%dx%d.png", n, d.logicalW, d.logicalH);
            std::string why;
            // (the path as UTF-8 text, files::utf8, whatever the code page: .string() is the ANSI code page where that is
            // in effect, and throws there on a name outside it; under app/windows/utf8.manifest, Windows 10 1903 and
            // later, it is UTF-8 already)
            const bool written = w.writePng(files::utf8(dir / file), &why);
            const bool reached = (d.logicalW == sw || sw < d.logicalW) && (d.logicalH == sh || sh < d.logicalH);
            reachedCount += reached ? 1 : 0;
            std::printf("resize: step %03d asked %dx%d  panel %dx%d  drawable %dx%d  scale %.4f  resizeFrames %u  "
                        "resizeSkipped %u  resizeCoalesced %u  pendingFrames %u  %s%s%s\n",
                        n, sw, sh, d.logicalW, d.logicalH, d.physW, d.physH, d.scale, d.resizeFrames, d.resizeSkipped,
                        d.resizeCoalesced, d.pendingFrames, written ? file : why.c_str(), reached ? "" : "  (NOT REACHED)",
                        moved ? "" : "  (unchanged)");
            if (!written || !reached)
                code = 1;
        }
        const int need = n - 2;
        std::printf("resize: %d steps, %d reached, %d changed the drawable (at least %d wanted), written to %s (the "
                    "slowest answer %d ms)\n",
                    n, reachedCount, changed, need, folder.c_str(), longest);
        if (changed < need)
        {
            std::fprintf(stderr, "error: resize: only %d of %d steps changed the drawable: the sweep resized nothing much\n",
                         changed, n);
            code = 1;
        }
        return code;
    }

    int run(const app::Options& given)
    {
        app::Options o = given;
        // (a program started by a double click is given no options: the recorder is asked for by the environment too)
        if (const char* asked = std::getenv("TEE_FRAME_TIMES");
            asked != nullptr && *asked != '\0' && std::string(asked) != "0" && !o.info)
        {
            o.frameTimes = true;
            if (std::string(asked) != "1" && o.frameRows.empty())
                o.frameRows = asked;
        }
        SDL_SetMainReady();
        SDL_SetAppMetadata("TheEngineEngine", TEE_VERSION, "com.snipet.theengineengine");
        // --probe-input: the game controllers SDL sees and their changes (app/InputProbe.h); no window, no engine
        if (o.probeInput >= 0.0)
            return app::probeInput(o.probeInput, o.probeWheel, o.probeSwitch);

        // ---- what was remembered: the bindings, the pedals' times, the audio buffer (shell/settings/Settings.h) ------
        const settings::Loaded remembered = settings::load();
        if (!remembered.note.empty())
            std::fprintf(stderr, "settings: %s\n", remembered.note.c_str());
        // a cold start: --cold, or the settings' (a machine's run as a person's: the settings it was given)
        if (remembered.settings.coldStart)
            o.cold = true;

        // ---- the engine: its program read here (the front end, a tenth of a second: the document and the parameters),
        // its machine code made on a worker while the window opens (the simulator's; the reference's is made here) ----
        o.background = true;
        const auto launched = std::chrono::steady_clock::now();
        app::Engine engine = app::loadEngine(o, 48000.0);
        if (!engine.notes.empty())
            std::fprintf(stderr, "%s", engine.notes.c_str());
        if (!engine.error.empty())
            std::fprintf(stderr, "error: the program did not start\n%s\n", engine.error.c_str());
        else if (engine.ref != nullptr)
            std::printf("engine: %s, compiled in %.2f s\n", engine.name.c_str(), engine.compileSeconds);
        else if (engine.sim != nullptr)
            std::printf("engine: %s, being compiled while the window opens\n", engine.name.c_str());
        if (!engine.warnings.empty())
            std::fprintf(stderr, "%s\n", engine.warnings.c_str());
        Player& player = *engine.player;

        o.unitChoices = remembered.settings.unitChoices;
        // the engine's quality: --quality, else the settings' (made once the engine is ready: never changed by itself)
        const std::string quality = !o.quality.empty() ? o.quality : remembered.settings.audioQuality;
        if (engine.sim != nullptr)
            engine.sim->requestQuality(quality == "economy" ? 1 : 0);

        input::Controls controls(player, player);
        controls.bindings() = remembered.settings.bindings;
        controls.driver().setSettings(remembered.settings.driver);
        input::SdlInput sdlInput(controls);

        // ---- the audio device ---------------------------------------------------------------------------------------
        // (what the device plays is the player, heard on the way by the recorder: --record)
        audio::Recorder recorder;
        audio::RecordingSource heard(player, recorder);
        audio::Device device(heard);
        std::string audioLine = "no audio device (--no-audio)";
        audio::Request request;
        if (!o.noAudio)
        {
            request.bufferFrames = o.bufferGiven ? o.buffer : remembered.settings.audioBuffer;
            request.rate = remembered.settings.audioRate;
            request.deviceName = remembered.settings.audioDevice;
            std::string why;
            if (device.open(request, why))
            {
                audioLine = device.info().line();
                if (device.info().silent && !why.empty())
                    std::fprintf(stderr, "audio: nothing will be heard: %s\n", why.c_str());
            }
            else
            {
                audioLine = "no audio device: " + why;
                std::fprintf(stderr, "audio: %s\n", audioLine.c_str());
            }
            std::printf("audio: %s\n", audioLine.c_str());
            if (device.isOpen())
                std::printf("audio: SDL reports the device's buffer, not the system's whole output latency: %.1f ms is the "
                            "least it can be\n", device.info().bufferMs);
        }
        if (!o.record.empty())
        {
            std::string why;
            std::error_code ec;
            const std::filesystem::path parent = std::filesystem::path(o.record).parent_path();
            if (!parent.empty())
                std::filesystem::create_directories(parent, ec);
            if (!device.isOpen())
                std::fprintf(stderr, "record: there is no audio device, so nothing plays to record\n");
            else if (!recorder.start(o.record, device.info().rate, why))
                std::fprintf(stderr, "record: %s\n", why.c_str());
            else
                std::printf("record: writing %s at %d Hz\n", o.record.c_str(), device.info().rate);
        }
        std::string stopped;
        controls.setStatus(statusOf(engine, audioLine, stopped));

        // ---- the script, when one was given: its keys and its parameters, by the clock ------------------------------
        app::Script script;
        if (!o.script.empty())
        {
            std::string why;
            if (!app::loadScript(o.script, script, why))
            {
                std::fprintf(stderr, "error: %s\n", why.c_str());
                return 2;
            }
        }
        std::size_t nextEvent = 0;
        float scriptPointerX = 0.0f, scriptPointerY = 0.0f;     // where a script's pointer last was, in the window's units
        std::uint64_t scriptReadAt = 0;         // when a line of it was last read (SDL's ns), and at which frame's work
        std::uint32_t scriptReadTick = 0;
        std::vector<const app::ScriptEvent*> scriptChecks;
        int scriptFailures = 0, scriptCheckCount = 0;
        std::function<bool()> windowFullScreen;   // the window is full screen (set once there is one)
        // A check of the script's, in the window: a telemetry value by name, `rpm`, `ready`, `fullscreen`, `quality` (the
        // one made; -1 while one is made), `param ID` (the document), `sent PATH` (the host's Spec as it was sent); a
        // print: a line of the engine's state. An await reads the same (app/Script.h).
        app::ScriptClock scriptClock;
        const auto readScript = [&](const std::string& name, bool& known) {
            TelemetrySource& values = player;
            known = true;
            if (name == "rpm")
            {
                const int h = values.findValue("engine.speed");
                return h >= 0 ? values.value(h) * 60.0 / (2.0 * 3.14159265358979) : 0.0;
            }
            if (name == "ready")
                return engine.ready() ? 1.0 : 0.0;
            if (name == "fullscreen")
                return windowFullScreen && windowFullScreen() ? 1.0 : 0.0;
            if (name == "quality")
                return engine.sim == nullptr || engine.sim->qualitySwitching() || !engine.sim->qualityError().empty()
                           ? -1.0
                           : static_cast<double>(engine.sim->quality());
            double x = 0.0;
            if (name.rfind("sent ", 0) == 0)
                known = engine.sim != nullptr && app::readSent(*engine.sim, name.substr(5), x);
            else if (name.rfind("param ", 0) == 0)
            {
                ParamSource& params = player;
                const int i = params.findParam(name.substr(6));
                known = i >= 0;
                x = known ? params.get(i) : 0.0;
            }
            else
            {
                const int h = values.findValue(name);
                known = h >= 0;
                x = known ? values.value(h) : 0.0;
            }
            return x;
        };
        const auto checkScript = [&](const app::ScriptEvent& e, double at) {
            TelemetrySource& values = player;
            const auto telemetry = [&values](const char* name) {
                const int h = values.findValue(name);
                return h >= 0 ? values.value(h) : 0.0;
            };
            if (e.kind == app::ScriptEvent::Kind::print)
            {
                std::printf("t=%.2f state=%.0f rpm=%.0f stage=%.0f inPhase=%.2f oil=%.1fK\n", at, telemetry("engine.state"),
                            telemetry("engine.speed") * 60.0 / (2.0 * 3.14159265358979), telemetry("valve.stage"),
                            telemetry("valve.inPhase"), telemetry("engine.oilTemperature"));
                return;
            }
            bool known = true;
            const double x = readScript(e.name, known);
            ++scriptCheckCount;
            if (!known || !app::compareScript(x, e.op, e.a))
            {
                ++scriptFailures;
                std::fprintf(stderr, "FAILED: script line %d at %.2f s: %s %s %g, and it is %s%g\n", e.line, at,
                             e.name.c_str(), e.op.c_str(), e.a, known ? "" : "unknown: ", x);
            }
        };
        // The await the clock stands for, read after the frame: held or past its bound, the clock runs again.
        const auto awaitScript = [&](double run) {
            const app::ScriptEvent* e = scriptClock.awaiting;
            if (e == nullptr)
                return;
            bool known = true;
            const double x = readScript(e->name, known);
            const double at = scriptClock.time(run), waited = run - scriptClock.since;
            const app::ScriptClock::Read r = scriptClock.read(run, known, x);
            if (r == app::ScriptClock::Read::waiting)
                return;
            ++scriptCheckCount;
            if (r == app::ScriptClock::Read::held)
                std::printf("await: script line %d at %.2f s: %s %s %g held after %.2f s\n", e->line, at, e->name.c_str(),
                            e->op.c_str(), e->a, waited);
            else
            {
                ++scriptFailures;
                std::fprintf(stderr, "FAILED: script line %d at %.2f s: %s %s %g within %g s, and it is %s%g after %.2f s\n",
                             e->line, at, e->name.c_str(), e->op.c_str(), e->a, e->b, known ? "" : "unknown: ", x, waited);
            }
        };

        // ---- the window ---------------------------------------------------------------------------------------------
        const app::Shown shown = app::makePanel(o, engine, controls, /*window*/ true);
        if (!shown.problem.empty())
        {
            std::fprintf(stderr, "tee-app: %s\n", shown.problem.c_str());
            return 2;
        }

        const bool machine = o.frames >= 0 || !o.shot.empty() || !o.resizeSweep.empty();

        // ---- Claude Desktop's link (card A): only when the owner turned it on (the settings' allowClaudeDesktop; the
        // frame's switch is U1's to draw), never in a machine's run ----------------------------------------------------
#if defined(TEE_HAS_UI_FRAME)
        if (shown.assistant != nullptr && remembered.settings.allowClaudeDesktop && !machine)
        {
            std::string why;
            if (shown.assistant->allowDesktop(true, why))
                std::printf("Claude Desktop: allowed (the switch is on in the settings)\n");
            else
                std::fprintf(stderr, "Claude Desktop: %s\n", why.c_str());
        }
#endif

        // ---- the File and Audio menus and their keys (app/WindowCommands.h) ---------------------------------------
        settings::Settings now = remembered.settings;
        std::string note;               // the newest thing a command said, after the status line
        // the simulator's health as the host reports it (card C's HostStats): restarting after a fault; clamped (a block
        // with a sample past full scale, held to it) for a moment after it happens
        std::string health;
        std::string wheelLine;           // the racing wheel's status ("wheel: switching to its full mode"), when it says one
        bool wheelChanged = true;
        std::string claudeSaid;          // the status line's Claude Desktop part, as last said
        std::uint32_t clippedSeen = 0, faultsSeen = 0, tripsSeen = 0;
        bool diverged = false;           // the last fault was the simulator's own (else the host's guard's)
        double clampedLeft = 0.0, faultLeft = 0.0, loadHigh = 0.0, suggestLeft = 0.0;
        bool suggested = false;
        std::string compiling;          // "compiling the engine: 3 s" while the machine code is being made
        bool saidReady = false;
        const auto showStatus = [&] {
            std::string line = statusOf(engine, audioLine, stopped);
            if (stopped.empty() && !compiling.empty())
                line += "   " + compiling;
            if (stopped.empty() && !health.empty())
                line += "   " + health;
            if ((stopped.empty() || stopped.rfind("stopped:", 0) == 0) && !note.empty())   // (the files still open and save)
                line += "   " + note;
            if (!wheelLine.empty())
                line += "   " + wheelLine;
#if defined(TEE_HAS_UI_FRAME)
            if (shown.assistant != nullptr)
                if (const std::string claude = shown.assistant->statusNote(); !claude.empty())
                    line += "   " + claude;
#endif
            controls.setStatus(line);
        };
        app::WindowCommands::Context commandsContext;
        commandsContext.document = shown.document;
        commandsContext.library = shown.library;
        commandsContext.device = o.noAudio ? nullptr : &device;
        commandsContext.request = request;
        commandsContext.recorder = &recorder;
        commandsContext.settings = &now;
        commandsContext.recordFolder = Presets::userDirectory().parent_path() / "recordings";
        commandsContext.say = [&](const std::string& line) {
            note = line;
            showStatus();
        };
        if (engine.sim != nullptr)
        {
            commandsContext.quality = [&engine] { return engine.sim->quality(); };
            commandsContext.setQuality = [&engine, &now](int q) {
                engine.sim->requestQuality(q);
                now.audioQuality = q == 1 ? "economy" : "full";
            };
        }
        // the clutch: the Driver's setting, at once, and the settings file's when the window closes
        const auto setClutchMode = [&controls, &now](int m) {
            input::DriverSettings s = controls.driver().settings();
            input::setClutchMode(s, static_cast<input::ClutchMode>(std::clamp(m, 0, 2)));
            controls.driver().setSettings(s);
            now.driver.autoClutch = s.autoClutch;
            now.driver.shifterLever = s.shifterLever;
        };
        const auto clutchMode = [&controls] { return static_cast<int>(input::clutchModeOf(controls.driver().settings())); };
        commandsContext.clutchMode = clutchMode;
        commandsContext.setClutchMode = setClutchMode;
        commandsContext.autoClutchSays = [&controls] { return controls.clutchLine(); };
        commandsContext.coldStart = [&now] { return now.coldStart; };
        commandsContext.setColdStart = [&now](bool cold) { now.coldStart = cold; };
        commandsContext.audioChanged = [&] {
            audioLine = device.isOpen() ? device.info().line() : "no audio device";
            showStatus();
        };
        // ---- the racing wheel: a Logitech G29 (input/g29/RacingWheel.h; macOS only so far) ------------------------
        // Its five shift lights count as the DRIVE view's do (ui/views/drive/Dash.cpp: light k lit from the redline less
        // look::shiftLightBefore(redline, k)), all five flashing about eight times a second on the limiter; none while
        // there are no revs to count (-1: the wheel's are turned off).
        input::g29::RacingWheel::Hooks wheelHooks;
        wheelHooks.changed = [&wheelChanged] { wheelChanged = true; };
        wheelHooks.lights = [&player, handles = std::array<int, 3>{ -2, -2, -2 }]() mutable {
#if defined(TEE_HAS_UI)
            TelemetrySource& values = player;
            if (handles[0] == -2)
                handles = { values.findValue(telemetry::kSpeed), values.findValue(telemetry::kRedline),
                            values.findValue(telemetry::kFlags) };
            if (handles[0] < 0 || handles[1] < 0)
                return -1;
            constexpr double kToRpm = 30.0 / 3.14159265358979323846;
            const double rpm = values.value(handles[0]) * kToRpm, redline = values.value(handles[1]) * kToRpm;
            if (!std::isfinite(rpm) || !std::isfinite(redline) || redline <= 0.0)
                return 0;
            const double flags = handles[2] >= 0 ? values.value(handles[2]) : 0.0;
            if (std::isfinite(flags) && (std::lround(flags) & 1) != 0)
                return (SDL_GetTicks() / 62) % 2 == 0 ? input::g29::kAllLights : 0;   // the limiter: flashing
            int lit = 0;
            for (int k = 0; k < input::g29::kLights; ++k)
                if (rpm >= redline - ui::look::shiftLightBefore(redline, k))
                    lit = k + 1;
            return input::g29::litMask(lit);
#else
            (void)handles;
            return -1;
#endif
        };
        input::g29::RacingWheel wheel(std::move(wheelHooks), now.wheelOn);
        input::g29::Input wheelInput;
        input::g29::ButtonLearn wheelLearn;
        bool wheelEditSaid = false;          // "editing from the wheel waits for the frame", said once
        {
            std::string notes;
            wheelInput.setButtons(input::g29::loadButtons(now.wheelButtons, notes));
            if (!notes.empty())
                std::fprintf(stderr, "settings: %s (left out)\n", notes.c_str());
        }
        // a bindable target's line in the menu: "drive: shiftup: right paddle", "edit: undo: square"
        const auto wheelButtonLine = [&wheelInput](int i) {
            const input::g29::Target& t = input::g29::bindables()[static_cast<std::size_t>(i)];
            std::string held;
            for (const input::g29::Binding& b : wheelInput.buttons())
                if (b.edit == t.edit && (t.edit || b.action == t.action))
                    held += (held.empty() ? "" : ", ") + std::string(input::g29::kBits[b.bit].name);
            return input::g29::targetLabel(t) + ": " + (held.empty() ? "no button" : held);
        };
        // (the loop's `now` is its clock: the settings are kept through this)
        const auto learnedButtons = [&now](std::string text) { now.wheelButtons = std::move(text); };
        commandsContext.wheelButtonCount = [] { return static_cast<int>(input::g29::bindables().size()); };
        commandsContext.wheelButton = wheelButtonLine;
        commandsContext.learnWheelButton = [&](int i) {
            if (i < 0)
            {
                wheelLearn.cancel();
                wheelInput.setButtons(input::g29::defaultButtons());
                now.wheelButtons.clear();
                note = "wheel: the buttons' defaults (the paddles shift, PS starts, the rest edit)";
                showStatus();
                return;
            }
            const input::g29::Target& t = input::g29::bindables()[static_cast<std::size_t>(i)];
            wheelLearn.begin(t, wheel.state());
            note = "wheel: press the button for " + input::g29::targetLabel(t) + " (10 s)";
            showStatus();
        };
        commandsContext.wheel = [&wheel] {
            const std::string s = wheel.status();
            return input::g29::RacingWheel::supported()
                       ? std::string(wheel.on() ? "on" : "off") + (s.empty() ? std::string() : ": " + s)
                       : std::string();
        };
        commandsContext.setWheelOn = [&wheel, &now](bool on) {
            wheel.setOn(on);
            now.wheelOn = on;
        };
        commandsContext.wheelOn = [&wheel] { return wheel.on(); };
        commandsContext.cutWords = shown.cutWords;
        app::WindowCommands commands(std::move(commandsContext));
        std::filesystem::path tryFirstFile;     // the first build a launch opened (its card is wanted while it is open)
        if (shown.document != nullptr)
        {
            shown.document->recent().load(remembered.settings.recentBuilds);
            shown.document->recent().prune();
            // The build the window opens with (app/Launch.h): the one last open, else the first build
            // (content/builds/first.json), opened as a person opens a file: clean, its name in the top bar, its values
            // sent to the engine as a loaded build's are. None over a --preset, and none with --reference.
            const app::LaunchBuild launch = app::chooseLaunchBuild(o, machine, remembered.settings.lastBuild);
            if (!launch.file.empty())
            {
                std::vector<std::string> warnings;
                std::string error;
                if (shown.document->open(launch.file, BuildPart::Whole, warnings, error))
                {
                    std::printf("file: %s, %s (%s)\n", launch.what, files::utf8(launch.file).c_str(),
                                shown.document->dirty() ? "with unsaved changes" : "clean");
                    // a first launch's hand-hold: the first build's notes on the frame's TRY FIRST card (U1's), until
                    // it is closed once (the settings remember that); the console gets their first line
                    if (launch.first)
                    {
                        const std::string& notes = shown.document->build().notes;
                        std::printf("note: %s\n", notes.substr(0, notes.find('\n')).c_str());
                        tryFirstFile = launch.file;
                    }
                }
                else
                    std::fprintf(stderr, "file: %s (%s) did not open: %s\n", launch.what, files::utf8(launch.file).c_str(),
                                 error.c_str());
            }
            else if (launch.what[0] != '\0')
                std::printf("file: %s\n", launch.what);
            // a build file given as a bare path ("Open With" on Windows and Linux): over the launch's, as a drop opens one
            if (!o.open.empty())
                commands.openDropped({ app::givenAsText(o.open) });
        }
        funkgui::Panel* const panel = shown.panel.get();
        const std::uint32_t frames = static_cast<std::uint32_t>(o.frames >= 0 ? o.frames : 120);

        // The window: one funkgui::desktop::Window of an App. Its options are DesktopHost's as they were: the title, the
        // theme, and hidden for --info, which DesktopHost ran hidden (its `hidden` was also runHidden: it ticks).
        funkgui::desktop::AppOptions options;
        funkgui::desktop::WindowOptions windowOptions;
        windowOptions.title = "TheEngineEngine";
        windowOptions.themeIndex = o.themeGiven ? o.theme : -1;
        windowOptions.hidden = o.info;
        windowOptions.runHidden = o.info;
        // The window's title names the build and marks unsaved changes (app/WindowState.h), said when it changes. A
        // person's close keeps unsaved changes as "Unsaved changes" at the request, and asks (the frame's dialog) only
        // when that keep fails (CloseGuard: Window::onCloseRequested); the end of the run keeps them if nothing did.
        std::string titleShown;
        bool unsavedKept = false;
        const auto keepUnsaved = [&](std::string& why) {
            if (machine || unsavedKept || shown.document == nullptr || shown.library == nullptr || !shown.document->dirty())
                return true;
            std::filesystem::path keptIn;
            if (!app::keepUnsaved(*shown.document, *shown.library, why, keptIn))
            {
                std::fprintf(stderr, "file: the build's unsaved changes could not be kept: %s\n", why.c_str());
                return false;
            }
            unsavedKept = true;
            now.lastBuild = files::utf8OrEmpty(keptIn);
            std::printf("file: the build's unsaved changes are kept in %s\n", files::utf8(keptIn).c_str());
            return true;
        };
        app::CloseGuard closeGuard([&shown] { return shown.document != nullptr && shown.document->dirty(); },
                                   keepUnsaved, shown.ask, shown.askBusy);
        // the assistant's wake (app/AssistantWake.h): made once SDL runs (the host's), served first of every event
        std::unique_ptr<app::AssistantWake> assistantWake;
        // --minimise-after N (scripts/run-wake.sh): after N frames the window is minimised (hidden where that is not
        // honoured a second on), and twice a second, on the main thread, what SDL says of it and the frames ticked so
        // far are printed, ticking or not; 20 s on, the window is closed. A window that does not tick, for the wake.
        funkgui::desktop::Window* window = nullptr;     // once open (the App keeps it until the App goes)
        // Whether the window's frames run, by FunkGui's own rule (HostWindow::frame, step 2): a minimised window is not
        // ticked, nor a hidden one unless the run asked for it hidden (--info: runHidden, which ticks). An occluded one
        // (wholly covered, on another desktop) is ticked and not drawn: it ticks. Unopened: ticking.
        const auto ticksOf = [hiddenAsked = o.info](funkgui::desktop::Window* win) {
            SDL_Window* w = win != nullptr ? win->sdlWindow() : nullptr;
            if (w == nullptr)
                return true;
            const SDL_WindowFlags f = SDL_GetWindowFlags(w);
            return (f & SDL_WINDOW_MINIMIZED) == 0 && ((f & SDL_WINDOW_HIDDEN) == 0 || hiddenAsked);
        };
        const auto windowTicks = [&window, &ticksOf] { return ticksOf(window); };
        // A workspace in a window of its own (card FG3, app/DetachedWindow.h): the App's second window, its Panel the
        // App's (ui::AppFrame::makeDetached: a second instance over the frame's context). Open while the App lists it.
        funkgui::desktop::App* appSeen = nullptr;
        std::uint32_t frameWorkRuns = 0;   // shown.frame's runs (the bake, the assistant): the main window's alone
        funkgui::desktop::Window* detachedWin = nullptr;
        std::string detachedId;
        const auto detachedOpen = [&] {
            if (detachedWin == nullptr || appSeen == nullptr)
                return false;
            const std::vector<funkgui::desktop::Window*> open = appSeen->windows();
            return std::find(open.begin(), open.end(), detachedWin) != open.end() && detachedWin->isOpen();
        };
        // One of our windows brought into view: restored first when minimised (FunkGui's Window::raise is SDL_RaiseWindow
        // alone, which leaves a minimised window down on macOS, SDL_cocoawindow.m, and on Windows unless forced; X11
        // de-iconifies on activation, so Linux hides it: REV's finding 2), then raised. Not restored otherwise (restore
        // also takes a window out of maximised).
        const auto bringForward = [](funkgui::desktop::Window* w) {
            if (w == nullptr)
                return;
            if ((SDL_GetWindowFlags(w->sdlWindow()) & SDL_WINDOW_MINIMIZED) != 0)
                w->restore();
            w->raise();
        };
        // --screenshot FILE: the window's last frame as FunkGui writes it (Window::writePng: read back from the GPU, an
        // RGBA PNG at the window's device size), once, before the window closes. False: asked and not written.
        bool screenshotDone = false;       // tried (once only)
        bool screenshotWritten = false;    // and written: a --screenshot never written fails the run (REV's finding 8)
        const auto writeScreenshot = [&] {
            if (o.screenshot.empty() || screenshotDone || window == nullptr || !window->isOpen())
                return true;
            screenshotDone = true;
            std::error_code ec;
            const std::filesystem::path parent = std::filesystem::path(o.screenshot).parent_path();
            if (!parent.empty())
                std::filesystem::create_directories(parent, ec);
            std::string why;
            if (!window->writePng(o.screenshot, &why))
            {
                std::fprintf(stderr, "error: no screenshot: %s\n", why.c_str());
                return false;
            }
            const funkgui::desktop::Window::Diagnostics d = window->diagnostics();
            std::printf("screenshot: %s (%d x %d, %s, Window::writePng)\n", o.screenshot.c_str(), d.physW, d.physH,
                        d.renderer.c_str());
            screenshotWritten = true;
            return true;
        };
        std::uint32_t ticksSeen = 0;      // the frame's work, run (the tee-app line's before-tick)
        bool minimiseNow = false;         // --minimise-after reached: the window minimised by the next turn
        std::uint32_t keysLostCalls = 0;  // the main window lost the keyboard (the tee-app line's keys-lost, its first)
        std::uint32_t detachedKeysLost = 0;  // the detached window lost it (keys-lost, its second)
        std::function<void()> detachedLosesKeys;  // its Panel's keysLost while it is open (App owns the Panel)
        struct Minimise
        {
            Uint32 type = 0;
            SDL_TimerID timer = 0;
            std::uint64_t since = 0;    // SDL_GetTicks when asked
            bool hidden = false;
        } minimise;
        const auto minimiseReport = [&] {
            SDL_Window* w = window != nullptr ? window->sdlWindow() : nullptr;
            const SDL_WindowFlags f = w != nullptr ? SDL_GetWindowFlags(w) : 0;
            const double t = static_cast<double>(SDL_GetTicks() - minimise.since) / 1000.0;
            const char* sim = engine.sim == nullptr ? "none" : engine.sim->ready() ? "ready" : "compiling";
            std::printf("minimise: %.1f s minimised=%d hidden=%d occluded=%d simulator=%s ticks=%u\n", t,
                        (f & SDL_WINDOW_MINIMIZED) != 0, (f & SDL_WINDOW_HIDDEN) != 0, (f & SDL_WINDOW_OCCLUDED) != 0,
                        sim, ticksSeen);
            std::fflush(stdout);
            if (w != nullptr && t >= 1.0 && !minimise.hidden && (f & SDL_WINDOW_MINIMIZED) == 0)
            {
                minimise.hidden = true;
                std::printf("minimise: not honoured here: the window hidden instead\n");
                SDL_HideWindow(w);
            }
            if (t >= 20.0)
            {
                SDL_RemoveTimer(minimise.timer);
                minimise.timer = 0;
                SDL_Event quit{};
                quit.type = SDL_EVENT_QUIT;
                SDL_PushEvent(&quit);
            }
        };
        // the window's commands, the audio device, then the driver; no key drives the car while a field has the
        // keyboard (app/WindowEvents.h)
        // (a command's key pressed in the detached window opens its menu or dialog in the main one: raised to be seen)
        // (the frame's part of the wiring is app::frameParts, which KeysTypingTest goes through too)
        app::WindowEvents::Parts parts = app::frameParts(shown, sdlInput, controls);
        parts.commands = app::commandsRaisingMain(
            [&commands](const SDL_Event& ev) { return commands.event(ev); },
            [&window] { return window != nullptr ? SDL_GetWindowID(window->sdlWindow()) : 0u; },
            [&window, &bringForward] { bringForward(window); });
        parts.device = [&device](const SDL_Event& ev) { return device.handleEvent(ev); };
        // a field of the main frame holds the main window's keys only (REV's finding 3)
        parts.mainWindow = [&window] { return window != nullptr ? SDL_GetWindowID(window->sdlWindow()) : 0u; };
        parts.focusedWindow = [] {
            SDL_Window* f = SDL_GetKeyboardFocus();
            return f != nullptr ? SDL_GetWindowID(f) : 0u;
        };
        app::WindowEvents windowEvents(std::move(parts));
        // A drop is refused while the window's close question is open (the build it asks about must not change under it)
        const auto dropRefused = [&closeGuard] {
            return closeGuard.asking() ? std::string("the window's close question is open") : std::string();
        };
        std::function<void(SDL_WindowID)> displayChanged;   // --frame-times: a window moved to another display
        options.rawEvent = [&](const SDL_Event& e) {
            if (minimise.type != 0 && e.type == minimise.type)
            {
                minimiseReport();
                return true;
            }
            if (assistantWake && assistantWake->take(e))
            {
                // a tool posted: its job drained here, the window ticking or not; jobs left waiting: again a little later.
                // The drain runs the engine's frame around the jobs (Shown::drainAssistant, X-066). Of beforeTick, this
                // still does NOT run while the window does not tick, deliberately: the keys', the gamepad's and the wheel's
                // input (nobody drives a window they cannot see; the wheel's pump is the frame's), the bake's tick
                // (shown.frame; the assistant keeps no frame clock: every tool's limit is on real time, X-064), the
                // status line and the script's checks.
                if (shown.drainAssistant)
                    shown.drainAssistant();
                if (shown.assistant != nullptr && shown.assistant->waiting() > 0)
                    assistantWake->again();
                return true;
            }
            // Files dropped, on the window or on the application (macOS: "Open With", the Dock icon, window id 0): one
            // drop's files are collected until SDL_EVENT_DROP_COMPLETE, then opened as one drop
            // (WindowCommands::openDropped: the first build, the question over unsaved changes, the rest named), and
            // refused while the window's close question is open. Taken here, so FunkGui hands neither the Panel nor
            // AppOptions::openFiles the same files again. A drop with no completion opens at the next frame.
            // the main window lost the keyboard (focus lost, minimised, hidden): the holds its keys began end now (FG4's
            // keysLost); the event goes on to FunkGui and the order as before
            if (window != nullptr && shown.keysLost
                && app::WindowEvents::losesKeys(e, SDL_GetWindowID(window->sdlWindow())))
            {
                shown.keysLost();
                ++keysLostCalls;
            }
            // the same for SCOPE's window of its own: its workspace's holds end
            if (detachedLosesKeys && detachedOpen()
                && app::WindowEvents::losesKeys(e, SDL_GetWindowID(detachedWin->sdlWindow())))
            {
                detachedLosesKeys();
                ++detachedKeysLost;
            }
            if (e.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED && displayChanged)
                displayChanged(e.window.windowID);
            if (e.type == SDL_EVENT_DROP_BEGIN)
                return true;
            if (e.type == SDL_EVENT_DROP_FILE)
            {
                if (e.drop.data != nullptr)
                    commands.dropFile(std::string(e.drop.data));
                return true;
            }
            if (e.type == SDL_EVENT_DROP_COMPLETE)
            {
                commands.dropComplete(dropRefused());
                return true;
            }
            if (e.type == SDL_EVENT_DROP_TEXT || e.type == SDL_EVENT_DROP_POSITION)
                return e.type == SDL_EVENT_DROP_TEXT;   // (text is not a build; a position is FunkGui's to see)
            return windowEvents.handle(e);
        };
        // files the system asks the application to open, should FunkGui still hand any over: the same route
        options.openFiles = [&commands, &dropRefused](const std::vector<std::string>& files) {
            for (const std::string& f : files)
                commands.dropFile(f);
            commands.dropComplete(dropRefused());
        };
        // --frame-times (app/FrameTimes.h): null when off, and then nothing below is done
        const std::unique_ptr<app::FrameTimes> times = o.frameTimes ? std::make_unique<app::FrameTimes>() : nullptr;
        std::uint64_t last = SDL_GetTicksNS();
        // A machine's script (--script, --frames) runs on the engine's clock: it starts when the engine is ready to play,
        // so its keys find an engine whatever the compile took; the frames it asks for are counted from then too.
        std::uint64_t began = last;
        std::uint32_t readyTicks = 0;
        bool scriptStarted = !machine || engine.ready();
        // A frame's work, just before a Panel of ours ticks, ONE mechanism (app/TickHook.h has the why): it runs from
        // the top Panels' own tick (the main window's through TickHook, SCOPE's window's through
        // DetachedWorkspace::setBeforeTick), never from AppOptions::beforeTick, so it runs exactly when a Panel of ours
        // ticks, whichever of FunkGui's paths drew the frame (a turn's, or its event watch's during a resize: FunkGui
        // findings D-8 and D-3). Once a moment: once in a turn's frames however many windows tick in it, and once for
        // each frame drawn outside a turn (the watch's). What must not happen inside a frame (a window closed, a
        // picture read back, a window minimised) is set aside here and done by the next turn's beforeTick, outside any
        // frame (`deferred`, below).
        const auto frameWork = [&] {
            commands.dropComplete(dropRefused());   // a drop's files that came with no completion
            if (std::string title = app::windowTitle(shown.document != nullptr,
                                                     shown.document != nullptr ? shown.document->title() : std::string());
                title != titleShown && window != nullptr)
            {
                titleShown = std::move(title);
                window->setWindowTitle(titleShown);
            }
            const std::uint64_t now = SDL_GetTicksNS();
            const float dt = static_cast<float>(static_cast<double>(now - last) * 1e-9);
            last = now;
            ++ticksSeen;
            windowEvents.frame();   // a field given the keyboard by a click lets go of a held key now
            if (o.minimiseAfter > 0 && ticksSeen == static_cast<std::uint32_t>(o.minimiseAfter) && window != nullptr
                && minimise.type == 0)
            {
                minimise.type = SDL_RegisterEvents(1);
                minimise.since = SDL_GetTicks();
                std::printf("minimise: asked after %u frames\n", ticksSeen);
                minimiseNow = true;             // (done by the next turn's beforeTick, outside the frame: deferred)
                minimise.timer = SDL_AddTimer(500, [](void* type, SDL_TimerID, Uint32 interval) -> Uint32 {
                    SDL_Event e{};
                    e.type = static_cast<Uint32>(reinterpret_cast<std::uintptr_t>(type));
                    SDL_PushEvent(&e);
                    return interval;
                }, reinterpret_cast<void*>(static_cast<std::uintptr_t>(minimise.type)));
            }
            if (ticksSeen == 1)
                std::printf("window: the first frame %.2f s after launch\n",
                            std::chrono::duration<double>(std::chrono::steady_clock::now() - launched).count());
            if (!scriptStarted && engine.ready())
            {
                scriptStarted = true;
                began = now;
                readyTicks = ticksSeen;
            }
            // the run's seconds since the script began, and the script's own (standing while an await waits)
            const double run = scriptStarted ? static_cast<double>(now - began) * 1e-9 : -1.0;
            const double seconds = scriptStarted ? scriptClock.time(run) : -1.0;
            while (scriptClock.awaiting == nullptr && nextEvent < script.events.size()
                   && script.events[nextEvent].time <= seconds)
            {
                const app::ScriptEvent& e = script.events[nextEvent++];
                scriptReadAt = now;
                scriptReadTick = ticksSeen;
                if (e.kind == app::ScriptEvent::Kind::key)
                {
                    controls.key(input::keyFromName(e.name), e.a != 0.0);   // (a known one: parseScript)
                }
                else if (e.kind == app::ScriptEvent::Kind::set)
                {
                    ParamSource& params = player;
                    if (const int i = params.findParam(e.name); i >= 0)
                        params.set(i, e.a);
                    else
                        scriptFailures += app::failScriptLine(e, "no parameter '" + e.name + "'");
                }
                else if (e.kind == app::ScriptEvent::Kind::open)
                    scriptFailures += app::openInScript(shown.document, e);
                else if (e.kind == app::ScriptEvent::Kind::quality)
                {
                    if (engine.sim != nullptr)
                        engine.sim->requestQuality(static_cast<int>(e.a));
                    else
                        scriptFailures += app::failScriptLine(e, "no simulator to change the quality of");
                }
                else if (e.kind == app::ScriptEvent::Kind::drop && window != nullptr)
                {
                    // files dropped as SDL delivers them, so that a line is one drop and two lines of one frame are two:
                    // on the window, or with no window (`drop app`: the system's "Open With" and the Dock icon); rawEvent
                    // takes both. The paths are the script's own, alive for the run (SDL frees only what it allocated).
                    for (SDL_Event& d : app::dropEvents(e.files, e.a != 0.0 ? 0 : SDL_GetWindowID(window->sdlWindow())))
                        SDL_PushEvent(&d);
                }
                else if (e.kind == app::ScriptEvent::Kind::windowClose && window != nullptr)
                {
                    // the close button's request, as SDL delivers it (Window::onCloseRequested answers it)
                    SDL_Event c{};
                    c.type = SDL_EVENT_WINDOW_CLOSE_REQUESTED;
                    c.window.windowID = SDL_GetWindowID(window->sdlWindow());
                    SDL_PushEvent(&c);
                }
                else if (e.kind == app::ScriptEvent::Kind::windowKey && window != nullptr)
                {
                    // a key pressed and let go as SDL delivers it to the window: the whole order, then the frame
                    const int n = static_cast<int>(e.a);        // 1 to 12 (parseScript)
                    for (const bool down : { true, false })
                    {
                        SDL_Event k{};
                        k.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
                        k.key.windowID = SDL_GetWindowID(window->sdlWindow());
                        k.key.scancode = static_cast<SDL_Scancode>(SDL_SCANCODE_F1 + n - 1);
                        k.key.key = SDLK_F1 + static_cast<SDL_Keycode>(n - 1);
                        k.key.down = down;
                        SDL_PushEvent(&k);
                    }
                }
                else if (e.kind == app::ScriptEvent::Kind::pointer && window != nullptr)
                {
                    // the left button and the pointer as SDL delivers them to the window (a click: down and up). The point
                    // is in the Panel's logical px, an event's in the window's units: they differ at a display's scale.
                    // A knob's drag reads the moves alone (SDL's relative mode), so each says how far it went.
                    SDL_Window* const w = window->sdlWindow();
                    const funkgui::desktop::Window::Diagnostics d = window->diagnostics();
                    const float unit = d.scale > 0.0 ? static_cast<float>(d.scale / SDL_GetWindowPixelDensity(w)) : 1.0f;
                    const float x = static_cast<float>(e.a) * unit, y = static_cast<float>(e.b) * unit;
                    int ww = 0, wh = 0;
                    SDL_GetWindowSize(w, &ww, &wh);
                    const bool presses = e.name == "down" || e.name == "click";
                    if (presses && (x < 0.0f || y < 0.0f || x >= static_cast<float>(ww) || y >= static_cast<float>(wh)))
                    {
                        scriptFailures += app::failScriptLine(e, "pointer " + e.name + " is outside the window");
                        continue;
                    }
                    SDL_Event m{};
                    m.type = SDL_EVENT_MOUSE_MOTION;
                    m.motion.windowID = SDL_GetWindowID(w);
                    m.motion.x = x;
                    m.motion.y = y;
                    m.motion.xrel = x - scriptPointerX;
                    m.motion.yrel = y - scriptPointerY;
                    scriptPointerX = x;
                    scriptPointerY = y;
                    SDL_PushEvent(&m);
                    for (const bool down : { true, false })
                        if (e.name == "click" || e.name == (down ? "down" : "up"))
                        {
                            SDL_Event b{};
                            b.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
                            b.button.windowID = SDL_GetWindowID(w);
                            b.button.button = SDL_BUTTON_LEFT;
                            b.button.down = down;
                            b.button.clicks = 1;
                            b.button.x = x;
                            b.button.y = y;
                            SDL_PushEvent(&b);
                        }
                    if (presses)
                        break;      // SDL drops the moves waiting behind a press that takes the pointer (a knob's): next frame
                }
                else if (e.kind == app::ScriptEvent::Kind::await)
                    scriptClock.wait(e, run);           // nothing after it until it ends (read below, after the checks)
                else if (e.kind == app::ScriptEvent::Kind::expect || e.kind == app::ScriptEvent::Kind::print)
                {
                    scriptChecks.push_back(&e);         // read after this frame's engine.frame(), below
                    // a check reads the state at its time: a later line waits for the next frame
                    if (nextEvent < script.events.size() && script.events[nextEvent].time > e.time)
                        break;
                }
                else if (e.kind != app::ScriptEvent::Kind::end)
                    // wheel and shot (a window verb, or the pointer, comes here only with no window)
                    scriptFailures += app::failScriptLine(e, std::string(app::verbOf(e)) + " does nothing in the window");
            }
            // the racing wheel: its sources serviced, its state into the driver (before the frame reads the driver)
            wheel.pump();
            if (wheelLearn.active())
            {
                input::g29::Buttons buttons = wheelInput.buttons();
                const input::g29::Target learning = wheelLearn.target();
                if (wheelLearn.watch(wheel.state(), dt, buttons))
                {
                    wheelInput.setButtons(buttons);
                    learnedButtons(input::g29::saveButtons(buttons));
                    const auto& all = input::g29::bindables();
                    const auto at = std::find_if(all.begin(), all.end(), [&](const input::g29::Target& t) {
                        return t.edit == learning.edit && t.action == learning.action;
                    });
                    note = "wheel: " + wheelButtonLine(static_cast<int>(at - all.begin()));
                    showStatus();
                }
                else if (!wheelLearn.active())
                {
                    note = "wheel: no button pressed (nothing changed)";
                    showStatus();
                }
                else if (wheelLearn.takeShareRefused())
                {
                    note = "wheel: SHARE is the fine modifier (held, a value's edit is fine): press another button";
                    showStatus();
                }
            }
            const input::g29::Presses presses = wheel.takePresses();
            wheelInput.setClutchAxis(wheel.clutchAxis());
            wheelInput.apply(wheel.state(), wheel.reading(), controls.driver(), !wheelLearn.active(), dt, &presses);
            // its edit commands to the frame (the inspector's hands), on this thread, the frame's; none to take them
            // yet (the frame's edit() not served): said once, dropped
            if (!wheelInput.edits().empty())
            {
                if (shown.wheelEdit)
                    for (const input::g29::Edit& e : wheelInput.edits())
                        shown.wheelEdit(e.command, e.fine);
                else if (!wheelEditSaid)
                {
                    wheelEditSaid = true;
                    std::printf("wheel: editing from the wheel waits for the frame (its buttons are read; nothing "
                                "takes their edits yet)\n");
                }
            }
            if (wheelChanged)
            {
                wheelChanged = false;
                const std::string said = wheel.status();
                const std::string line = !wheel.present() ? std::string()
                                       : !said.empty()     ? "wheel: " + said
                                       : wheel.reading()   ? std::string("wheel: G29 read")
                                                           : std::string();
                if (line != wheelLine)
                {
                    wheelLine = line;
                    std::printf("%s\n", line.empty() ? "wheel: none read" : line.c_str());
                    showStatus();
                }
            }
            engine.frame();
            if (shown.frame && windowTicks())
            {
                shown.frame();
                ++frameWorkRuns;
            }
            // what a load since the last frame changed of its file, whichever way it was loaded
            if (const std::string said = shown.loadSaid ? shown.loadSaid() : std::string(); !said.empty())
            {
                std::printf("file: %s\n", said.c_str());
                note += (note.empty() ? "" : "   ") + said;
                showStatus();
            }
            // the script's checks and prints (as tee-headless's: app/Script.h), of this frame's telemetry and document
            for (const app::ScriptEvent* e : scriptChecks)
                checkScript(*e, seconds);
            scriptChecks.clear();
            awaitScript(run);
            // the engine's compile: START does nothing and the status line counts the seconds until it is ready
            bool compileChanged = false;
            if (engine.sim != nullptr)
            {
                controls.driver().setStartEnabled(engine.ready());
                const std::string line = engine.ready() || !engine.sim->compileError().empty()
                                             ? std::string()
                                             : app::compilingLine(engine.sim->compilingSeconds());
                if (line != compiling)
                {
                    compiling = line;
                    compileChanged = true;
                }
                if (engine.ready() && !saidReady)
                {
                    saidReady = true;
                    std::printf("engine: %s, compiled in %.2f s in the background, ready %.2f s after launch, %zu kB of "
                                "machine code\n", engine.name.c_str(), engine.compileSeconds,
                                std::chrono::duration<double>(std::chrono::steady_clock::now() - launched).count(),
                                engine.sim->codeBytes() / 1024);
                }
            }
            controls.tick(dt);
            bool changed = device.pump() || compileChanged;
#if defined(TEE_HAS_UI_FRAME)
            // Claude Desktop's line (card A: "connected, 3 changes"), said again whenever it changes
            if (shown.assistant != nullptr)
                if (std::string claude = shown.assistant->statusNote(); claude != claudeSaid)
                {
                    claudeSaid = std::move(claude);
                    changed = true;
                }
#endif
            if (changed)
                audioLine = device.isOpen() ? device.info().line() : "the audio device went away: waiting for one";
            // (as the engine says it now: a stop that is over is not said any more)
            if (std::string says = engine.stopped(); says != stopped)
            {
                stopped = std::move(says);
                std::printf("engine: %s\n", stopped.empty() ? "running again" : ((stopped.rfind("stopped:", 0) == 0 ? "" : "stopped: ") + stopped).c_str());
                changed = true;
            }
            if (engine.sim != nullptr)
            {
                const HostStats stats = engine.sim->hostStats();
                if (stats.clippedBlocks != clippedSeen)
                {
                    clippedSeen = stats.clippedBlocks;
                    clampedLeft = 2.0;
                }
                // put at rest and restarted, by the simulator itself or by the host's guard over what it plays
                if (stats.engineFaults != faultsSeen || stats.guardTrips != tripsSeen)
                {
                    diverged = stats.engineFaults != faultsSeen;
                    faultsSeen = stats.engineFaults;
                    tripsSeen = stats.guardTrips;
                    if (faultLeft <= 0.0)       // (said once an episode: again after five quiet seconds)
                        std::fprintf(stderr, "engine: it %s and was restarted (%u times since load)\n",
                                     diverged ? "diverged" : "faulted", diverged ? faultsSeen : tripsSeen);
                    faultLeft = 5.0;
                }
                clampedLeft = std::max(0.0, clampedLeft - static_cast<double>(dt));
                faultLeft = std::max(0.0, faultLeft - static_cast<double>(dt));
                // a load over 80 % for five seconds, at Full: ECONOMY suggested, once (never switched by itself)
                if (engine.sim->quality() == 0 && stats.loadMean > 0.8)
                    loadHigh += static_cast<double>(dt);
                else
                    loadHigh = 0.0;
                if (loadHigh >= 5.0 && !suggested)
                {
                    suggested = true;
                    suggestLeft = 10.0;
                }
                suggestLeft = std::max(0.0, suggestLeft - static_cast<double>(dt));
                const std::string qualityError = engine.sim->qualityError();
                const std::string said = faultLeft > 0.0      ? std::string(diverged ? "the engine diverged and was restarted"
                                                                              : "the engine faulted and was restarted")
                                        : engine.sim->qualitySwitching()
                                            ? std::string(engine.sim->quality() == 1 ? "switching to economy: compiling"
                                                                                     : "switching to full: compiling")
                                        : !qualityError.empty() ? "quality not changed: " + qualityError
                                        : suggestLeft > 0.0 ? std::string("the load is high: QUALITY economy (settings, or "
                                                                          "F9) would about halve it")
                                        : stats.restarting != 0 ? std::string("restarting (after a fault)")
                                        : clampedLeft > 0.0  ? std::string("clamped (the output went past full scale)")
                                                             : std::string();
                if (said != health)
                {
                    health = said;
                    changed = true;
                }
            }
            if (changed)
                showStatus();
        };

        // Once a moment (frameWork, above). beforeTick opens a turn's frames and the loop closes them when App::pump()
        // returns (pumpOnce, below): within them the work runs at the first Panel of ours that ticks and not again for a
        // second window; any tick outside them is a frame of FunkGui's event watch (a resize, an expose), a moment of its
        // own. The counts are the run's last line's and its check (every Panel tick came through a hook).
        bool inTurnFrames = false, turnWorkDone = false;
        std::uint32_t mainHooks = 0, detachedHooks = 0, sharedSkips = 0, watchWorks = 0;
        const auto tickHook = [&](std::uint32_t& calls) {
            ++calls;
            if (inTurnFrames)
            {
                if (turnWorkDone)
                {
                    ++sharedSkips;          // a second window in the same turn: the work is done for this moment
                    return;
                }
                turnWorkDone = true;
            }
            else
                ++watchWorks;               // a frame outside a turn: the event watch's (D-8)
            frameWork();
        };
        // What frameWork set aside, done here: a turn's start, outside any frame (the close-anyway answered: the
        // screenshot's read-back and the windows' close; --minimise-after's minimise).
        options.beforeTick = [&] {
            if (times != nullptr)
                times->frameBegins(app::steadyNs());
            inTurnFrames = true;
            turnWorkDone = false;
            if (closeGuard.closeAnswered())
            {
                writeScreenshot();
                if (detachedOpen())
                    detachedWin->close();
                window->close();
                return;
            }
            if (minimiseNow && window != nullptr)
            {
                minimiseNow = false;
                window->minimise();
            }
        };
        app::TickHook hooked(*panel, [&] { tickHook(mainHooks); }, times.get());

        // (declared after the Panel and everything the hooks above hold: the App, and with it the window, goes first)
        funkgui::desktop::App app(std::move(options));
        appSeen = &app;
        // A turn of the App's loop, and the end of that turn's frames seen (the once-a-moment rule: tickHook)
        // (with --frame-times, its times read around it: nothing FunkGui gives says when bgfx::frame() begins, so the
        // submission and the present are split by bgfx's own stamps, on bx's clock)
        std::uint32_t drawnSeen = 0;
        bool factsWanted = times != nullptr;    // read outside any frame: once drawn, and when the display changes
        int displaysSeen = 0;
        const auto readFacts = [&] {
            app::FrameTimes::Facts f;
            const funkgui::desktop::Window::Diagnostics d = window->diagnostics();
            char text[400];
            ++displaysSeen;
            const SDL_DisplayID on = SDL_GetDisplayForWindow(window->sdlWindow());
            int count = 0;
            if (SDL_DisplayID* ids = SDL_GetDisplays(&count))
            {
                for (int i = 0; i < count; ++i)
                    if (const SDL_DisplayMode* m = SDL_GetCurrentDisplayMode(ids[i]))
                    {
                        if (ids[i] == on)
                            f.displayHz = static_cast<double>(m->refresh_rate);
                        std::snprintf(text, sizeof text, "display %d: %d x %d at %.2f Hz%s", i + 1, m->w, m->h,
                                      static_cast<double>(m->refresh_rate), ids[i] == on ? " (the window is on it)" : "");
                        f.lines.emplace_back(text);
                    }
                SDL_free(ids);
            }
            if (displaysSeen > 1)
                f.lines.emplace_back("the window changed displays while it ran: the period below is the last one's");
            std::snprintf(text, sizeof text, "window: %d x %d logical px, %d x %d pixels, scale %.3f; %s, video %s", d.logicalW,
                          d.logicalH, d.physW, d.physH, d.scale, d.renderer.c_str(), d.videoDriver.c_str());
            f.lines.emplace_back(text);
            f.lines.push_back("audio: " + (device.isOpen() ? device.info().line() : std::string("none")));
            const char* timer = SDL_GetHint(SDL_HINT_TIMER_RESOLUTION);
            std::snprintf(text, sizeof text, "machine: %s, %d logical cores, %d MB; SDL's timer hint: %s; TheEngineEngine %s",
                          SDL_GetPlatform(), SDL_GetNumLogicalCPUCores(), SDL_GetSystemRAM(),
                          timer != nullptr ? timer : "not set (1 ms)", TEE_VERSION);
            f.lines.emplace_back(text);
            times->setFacts(std::move(f));
        };
        const std::function<bool()> pumpOnce = [&] {
            if (times != nullptr)
                times->turnBegins(app::steadyNs());
            const bool going = app.pump();
            inTurnFrames = false;
            if (times != nullptr)
            {
                const std::int64_t end = app::steadyNs();
                const bool open = window != nullptr && window->isOpen();
                const std::uint32_t drawn = open ? window->diagnostics().frames : drawnSeen;
                times->turnEnds(end, drawn != drawnSeen, device.callbacks(), device.frames());
                if (drawn != drawnSeen)
                    if (const bgfx::Stats* s = bgfx::getStats(); s != nullptr && s->cpuTimerFreq > 0)
                    {
                        // How long ago each stamp was, on bx's clock, taken from now on ours. The two are read together at
                        // each turn: bx's is the wall clock on macOS and Linux (gettimeofday), which the system may set.
                        const std::int64_t bxNow = bx::getHPCounter(), ours = app::steadyNs();
                        const auto ns = [&](std::int64_t t) {
                            return ours - static_cast<std::int64_t>(static_cast<double>(bxNow - t) * 1e9
                                                                    / static_cast<double>(s->cpuTimerFreq));
                        };
                        times->rendered(ns(s->cpuTimeBegin), ns(s->cpuTimeEnd));
                    }
                if (open && drawn != 0 && factsWanted)
                {
                    factsWanted = false;
                    readFacts();
                }
                drawnSeen = drawn;
            }
            return going;
        };
        if (times != nullptr)
            displayChanged = [&](SDL_WindowID id) {
                factsWanted = factsWanted || (window != nullptr && window->isOpen()
                                              && id == SDL_GetWindowID(window->sdlWindow()));
            };
        // A workspace in a window of its own (FG3): opened beside the main window (app/DetachedWindow.h's place), or
        // raised when it is open already. Its close button is BRING BACK: it closes with no question (it holds nothing).
        app::ScreenRect detachedMainAt{};   // the main window when the detached one was placed (desktop units)
        bool detachedPlacedBeside = false;
        const auto openDetached = [&](const std::string& id) {
            if (detachedOpen())
            {
                if (id != detachedId)
                    return false;
                bringForward(detachedWin);
                return true;
            }
            // its Panel's tick runs the frame's work first, as the main window's (tickHook: once a moment)
            std::unique_ptr<funkgui::Panel> p =
                shown.makeDetached ? shown.makeDetached(id, [&] { tickHook(detachedHooks); }) : nullptr;
            if (p == nullptr)
            {
                std::fprintf(stderr, "detach: no workspace '%s' can have a window of its own\n", id.c_str());
                return false;
            }
            funkgui::desktop::WindowOptions wo;
            wo.title = "TheEngineEngine";       // the Panel names it at its first tick ("SCOPE - <build> - TheEngineEngine")
            wo.themeIndex = o.themeGiven ? o.theme : -1;
            wo.width = p->width();
            wo.height = p->height();
            std::vector<app::ScreenRect> usable;
            int mainDisplay = -1;
            int count = 0;
            const SDL_DisplayID mainId = window != nullptr ? SDL_GetDisplayForWindow(window->sdlWindow()) : 0;
            if (SDL_DisplayID* ids = SDL_GetDisplays(&count))
            {
                for (int i = 0; i < count; ++i)
                {
                    SDL_Rect r{};
                    SDL_GetDisplayUsableBounds(ids[i], &r);
                    usable.push_back({ r.x, r.y, r.w, r.h });
                    if (ids[i] == mainId)
                        mainDisplay = i;
                }
                SDL_free(ids);
            }
            app::ScreenRect main{};
            if (window != nullptr)
            {
                window->position(main.x, main.y);
                SDL_GetWindowSize(window->sdlWindow(), &main.w, &main.h);
            }
            // The new window's size in the desktop's units, as FunkGui will make it (logical px x scale / pixel density:
            // HostWindow::windowUnits): by the main window's own ratio of its units to its logical px (2 at 200 % on
            // Windows and on X11 scaled, 1 on macOS's points). REV's finding 10: the logical size was compared with
            // pixels, and the window left the display.
            double unitsPerPx = 1.0;
            // (the main Panel's logical width: the window's diagnostics have none before its first frame, and --detach
            // opens before it)
            if (main.w > 0 && panel != nullptr && panel->width() > 0)
                unitsPerPx = static_cast<double>(main.w) / static_cast<double>(panel->width());
            const int unitsW = static_cast<int>(std::lround(wo.width * unitsPerPx));
            const int unitsH = static_cast<int>(std::lround(wo.height * unitsPerPx));
            const app::DetachedPlace at = app::placeDetached(usable, mainDisplay, main, unitsW, unitsH);
            detachedMainAt = main;
            detachedPlacedBeside = at.positioned;
            wo.display = at.display;
            wo.positioned = at.positioned;
            wo.x = at.x;
            wo.y = at.y;
            funkgui::Panel* const opening = p.get();
            detachedWin = app.open(std::move(p), std::move(wo));
            detachedLosesKeys = {};
#if defined(TEE_HAS_UI_FRAME)
            if (auto* dw = dynamic_cast<tee::ui::DetachedWorkspace*>(opening); dw != nullptr && detachedWin != nullptr)
                detachedLosesKeys = [dw] { dw->keysLost(); };
#else
            (void)opening;
#endif
            if (detachedWin == nullptr)
            {
                std::fprintf(stderr, "detach: the window did not open: %s\n", app.lastError().c_str());
                return false;
            }
            detachedId = id;
            detachedWin->onCloseRequested = [] { return true; };
            std::printf("detached: %s in a window of its own (%zu display%s; %s)\n", id.c_str(), usable.size(),
                        usable.size() == 1 ? "" : "s",
                        at.positioned ? "beside the main window" : usable.size() >= 2 ? "centred on another display" : "centred");
            return true;
        };
        if (shown.assistant != nullptr && shown.drainAssistant)
        {
            assistantWake = std::make_unique<app::AssistantWake>();
            if (assistantWake->usable())
                shown.assistant->setWake(assistantWake->wake());
        }
        if (shown.window)
        {
            shown.window->saveText = [&commands](const std::string& name, const std::string& text, std::string& error) {
                return commands.saveText(name, text, error);
            };
            shown.window->audioInfo = [&audioLine] { return audioLine; };
            shown.window->audioMenu = [&commands] { commands.audioMenu(); };
            shown.window->qualityChosen = [&now](int q) { now.audioQuality = q == 1 ? "economy" : "full"; };
            shown.window->tryFirst = [&now, &tryFirstFile, &shown] {
                if (now.tryFirstSeen || tryFirstFile.empty() || shown.document == nullptr
                    || shown.document->file() != tryFirstFile)
                    return std::string();
                return shown.document->build().notes;
            };
            shown.window->tryFirstDone = [&now] { now.tryFirstSeen = true; };
            // the window's frames run now (the frame's settled state and the bake read it): windowTicks, above
            shown.window->windowTicking = windowTicks;
            // F11 in the frame (FG4): the window full screen and back (the display's desktop mode, SDL's), and whether
            // it is now, by SDL's own flag
            shown.window->fullScreen = [&window] {
                SDL_Window* w = window != nullptr ? window->sdlWindow() : nullptr;
                return w != nullptr && (SDL_GetWindowFlags(w) & SDL_WINDOW_FULLSCREEN) != 0;
            };
            windowFullScreen = shown.window->fullScreen;
            shown.window->toggleFullScreen = [&window, fullScreen = shown.window->fullScreen] {
                if (window != nullptr && window->isOpen())
                    window->setFullscreen(!fullScreen());
            };
            shown.window->wheelOn = [&wheel] { return wheel.on(); };
            shown.window->setWheelOn = [&wheel, &now](bool on) {
                wheel.setOn(on);
                now.wheelOn = on;
            };
            shown.window->wheelStatus = [&wheel] {
                const std::string said = wheel.status();
                return !said.empty() ? said : wheel.reading() ? std::string("G29 read") : std::string();
            };
            shown.window->coldStart = [&now] { return now.coldStart; };
            shown.window->setColdStart = [&now](bool cold) { now.coldStart = cold; };
            shown.window->clutchMode = clutchMode;
            shown.window->setClutchMode = setClutchMode;
            shown.window->autoClutchSays = [&controls] { return controls.clutchLine(); };
            shown.window->desktopChosen = [&now](bool on) { now.allowClaudeDesktop = on; };
            shown.window->detach = openDetached;
            shown.window->detached = [&](const std::string& id) { return detachedOpen() && id == detachedId; };
            shown.window->bringBack = [&](const std::string& id) {
                if (detachedOpen() && id == detachedId)
                    detachedWin->close();
            };
            shown.window->showMain = [&window, &bringForward] { bringForward(window); };
        }
        // A click on the window while another application is in front both brings it forward and acts (a press, a drag):
        // SDL's default drops that first click silently, which is what a person or a screen-control agent clicking the
        // window from behind met (the owner's report 7.5). Read by SDL at each click, on every platform (U5's,
        // docs/plan/accessibility.md section 6).
        SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1");
        std::string why;
        window = app.open(hooked, std::move(windowOptions));
        if (window == nullptr)
            why = app.lastError();
        else
        {
            commands.attach(window);        // the menus and the file choosers are the window's
            // a person's close (the button, Cmd-Q, the system's quit) keeps unsaved changes now and asks only when that
            // fails; a machine's run and a window nobody can see close at once (app/WindowState.h)
            window->onCloseRequested = [&closeGuard, &windowTicks, &writeScreenshot, &detachedOpen, &detachedWin, machine] {
                const bool closing = closeGuard.requested(!machine && windowTicks());
                if (closing)
                {
                    if (!closeGuard.skipped().empty())
                        std::fprintf(stderr, "file: the build's unsaved changes could not be kept (%s), and %s\n",
                                     closeGuard.lastWhy().c_str(), closeGuard.skipped().c_str());
                    writeScreenshot();      // --screenshot in a person's run: the last frame before it goes
                    if (detachedOpen())     // a workspace in a window of its own goes with it (FG3)
                        detachedWin->close();
                }
                return closing;
            };
        }
        if (window == nullptr)
        {
            std::fprintf(stderr, "error: the window did not open: %s\n", why.c_str());
            if (o.info)
            {
                app::printVersions();
                std::printf("renderer: none (%s)\n", why.c_str());
            }
            return o.info ? 0 : 1;
        }
       #if defined(TEE_HAS_UI)
        // the panels' own shaders to the GPU, now that there is one, so that the first frame compiles nothing; with them
        // the atmosphere's (an effect the GPU refuses draws nothing at all: no placeholder, no error, the launch goes on)
       #if defined(TEE_HAS_FX)
        ui::shaders::add(ui::shaders::fxShaders());
       #endif
        if (std::string refused; !ui::shaders::registerAll(refused))
            std::fprintf(stderr, "shaders: the GPU refused some (a panel's draw as placeholders; an effect draws "
                                 "nothing):\n%s\n", refused.c_str());
       #endif
        // The effects present, a word each: "glow flame smoke shimmer", or what is missing and why.
        const auto effectsLine = [] {
           #if defined(TEE_HAS_FX)
            std::string on, off;
            for (const ui::fx::Effect e : { ui::fx::Effect::glow, ui::fx::Effect::flame, ui::fx::Effect::smoke,
                                            ui::fx::Effect::shimmer })
            {
                std::string name = ui::fx::fileOf(e);
                name = name.substr(0, name.find('.'));
                (ui::fx::available(e) ? on : off) += (name + " ");
            }
            std::string line = on.empty() ? std::string("none") : on.substr(0, on.size() - 1);
            if (!off.empty())
                line += " (not drawn: " + off.substr(0, off.size() - 1) + ")";
            return line;
           #else
            return std::string("none (this build has no atmosphere shaders)");
           #endif
        };
        std::string padWhy;
        if (!sdlInput.openGamepads(padWhy))
            std::fprintf(stderr, "gamepads: none will be read: %s\n", padWhy.c_str());
        // --detach ID: that workspace in a window of its own from the start (FG3); a machine's run that asked for one
        // and did not get it fails
        if (!o.detach.empty() && !o.info && !openDetached(o.detach) && machine)
            return 1;
        // --detached-shot: that window's last frame, once, before it closes (FunkGui's Window::writePng)
        bool detachedShotDone = false;
        const auto writeDetachedShot = [&] {
            if (o.detachedShot.empty() || detachedShotDone || !detachedOpen())
                return true;
            detachedShotDone = true;
            std::error_code ec;
            if (const std::filesystem::path parent = std::filesystem::path(o.detachedShot).parent_path(); !parent.empty())
                std::filesystem::create_directories(parent, ec);
            // read back from the GPU (Window::capture), its colours counted (a frame of one or two is not a picture), written
            std::string shotWhy;
            std::vector<std::uint8_t> rgba;
            int w = 0, h = 0;
            if (!detachedWin->capture(rgba, w, h, shotWhy) || !files::writePng(o.detachedShot, rgba.data(), w, h, shotWhy))
            {
                std::fprintf(stderr, "error: no picture of the detached window: %s\n", shotWhy.c_str());
                return false;
            }
            // (counted under the header, the lower four fifths: the workspace's own drawing, not the header's line)
            std::set<std::uint32_t> colours;
            for (std::size_t i = static_cast<std::size_t>(w) * static_cast<std::size_t>(h / 5) * 4;
                 i + 3 < rgba.size() && colours.size() < 64; i += 4 * 7)
                colours.insert(static_cast<std::uint32_t>(rgba[i]) << 16 | static_cast<std::uint32_t>(rgba[i + 1]) << 8 | rgba[i + 2]);
            std::printf("detached picture: %s (%d x %d, %zu%s colours)\n", o.detachedShot.c_str(), w, h, colours.size(),
                        colours.size() >= 64 ? " or more" : "");
            if (colours.size() < 16)
            {
                std::fprintf(stderr, "error: the detached window's picture is nearly one colour\n");
                return false;
            }
            return true;
        };
        // what the detached window did, said at the end (a closed Window is not asked: its counts are kept here)
        std::uint32_t detachedTicks = 0, detachedFrames = 0, mainTicksAtClose = 0;
        // --detach-minimise A,B: the phases (0 before, 1 minimised, 2 settled minimised, 3 restored, 4 settled restored)
        // and what each window, beforeTick and the frame's own work had done at each mark
        struct Mark
        {
            std::uint32_t main = 0, detached = 0, detachedDrawn = 0, before = 0, work = 0;
            bool minimised = false;
        };
        int minPhase = 0;
        std::uint64_t showFrom = 0, minStarted = 0;   // the SHOW phase's start, the minimise's (SDL_GetTicks, ms)
        std::uint32_t showTicksBefore = 0, showTicksAfter = 0;   // the detached window's ticks, and its flag, at SHOW
        bool showDownBefore = false, showDownAfter = true;
        std::uint32_t minFrom = 0;   // the detached window's ticks when the phase began
        Mark minMarks[3];
        const auto markNow = [&] {
            Mark m;
            m.main = window->diagnostics().ticks;
            m.detached = detachedTicks;
            m.detachedDrawn = detachedFrames;
            m.before = ticksSeen;
            m.work = frameWorkRuns;
            m.minimised = (SDL_GetWindowFlags(window->sdlWindow()) & SDL_WINDOW_MINIMIZED) != 0;
            return m;
        };
        bool detachedClosed = false, detachedShotOk = true;
        // --detach-expect beside: where it was placed, against where the main window was then (desktop units)
        // where it is: wholly inside its display's usable bounds (REV's finding 10), and its rect (desktop units)
        bool detachedInside = false;
        SDL_Rect detachedRect{}, detachedUsable{};
        const auto noteDetached = [&] {
            if (!detachedOpen())
                return;
            const funkgui::desktop::Window::Diagnostics dd = detachedWin->diagnostics();
            detachedTicks = dd.ticks;
            detachedFrames = dd.frames;
            SDL_Window* sw = detachedWin->sdlWindow();
            SDL_GetWindowPosition(sw, &detachedRect.x, &detachedRect.y);
            SDL_GetWindowSize(sw, &detachedRect.w, &detachedRect.h);
            if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(sw), &detachedUsable))
                detachedInside = detachedRect.x >= detachedUsable.x && detachedRect.y >= detachedUsable.y
                                 && detachedRect.x + detachedRect.w <= detachedUsable.x + detachedUsable.w
                                 && detachedRect.y + detachedRect.h <= detachedUsable.y + detachedUsable.h;
        };

        if (o.info)
        {
            for (int i = 0; i < 3 && pumpOnce(); ++i)       // a frame or two, so the sizes are the drawn ones
                window->nudgeFullRate();
            const funkgui::desktop::Window::Diagnostics d = window->diagnostics();
            app::printVersions();
            std::printf("SDL %d.%d.%d\n", SDL_VERSIONNUM_MAJOR(SDL_GetVersion()), SDL_VERSIONNUM_MINOR(SDL_GetVersion()),
                        SDL_VERSIONNUM_MICRO(SDL_GetVersion()));
            std::printf("renderer: %s (video driver %s)\n", d.renderer.c_str(), d.videoDriver.c_str());
            std::printf("window: %d x %d logical px, %d x %d pixels, scale %.3f (display scale %.3f)\n", d.logicalW,
                        d.logicalH, d.physW, d.physH, d.scale, d.displayScale);
            // the first click from behind both raises the window and acts (SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, above)
            std::printf("click-through: %s\n", SDL_GetHintBoolean(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, false) ? "on" : "off");
            std::printf("engine: %s%s\n", engine.name.c_str(), engine.error.empty() ? "" : " (it did not start)");
            if (engine.sim != nullptr)
            {
                // the compile waited for, so its time and size can be said
                const bool done = engine.sim->waitReady(120.0);
                engine.frame();
                if (done)
                    std::printf("compile: %.2f s (in the background; %.2f s from launch to ready), machine code %zu kB\n",
                                engine.compileSeconds,
                                std::chrono::duration<double>(std::chrono::steady_clock::now() - launched).count(),
                                engine.sim->codeBytes() / 1024);
                else
                    std::printf("compile: not finished (%s)\n", engine.sim->compileError().c_str());
            }
            else if (engine.ref != nullptr)
                std::printf("compile: %.2f s\n", engine.compileSeconds);
            std::printf("audio: %s\n", audioLine.c_str());
            std::printf("effects: %s\n", effectsLine().c_str());
            if (engine.sim != nullptr)
            {
                engine.sim->waitQuality(120.0);
                std::printf("quality: %s (the engine at %.0f Hz inside)%s\n", engine.sim->quality() == 1 ? "economy" : "full",
                            engine.sim->innerRate(),
                            engine.sim->qualityError().empty() ? "" : (" not made: " + engine.sim->qualityError()).c_str());
            }
            const std::string pad = sdlInput.gamepadName();
            std::printf("gamepad: %s\n", pad.empty() ? "none" : pad.c_str());
            std::printf("settings: %s (%s)\n", files::utf8(settings::file()).c_str(),
                        remembered.found ? "read" : "not there: the defaults");
            // FunkGui's own file (the theme, the zoom: funkgui::UiPreferences), where App keeps it; never moved
            const std::string prefs = funkgui::desktop::App::preferencesPath();
            std::printf("preferences: %s\n", prefs.empty() ? "none (the system names no folder)"
                                                            : (prefs + "preferences.txt").c_str());
            window->close();
            return 0;
        }

        int code = 0;
        if (machine)
        {
            // Full rate, so a machine does not wait for the idle cadence; real time, so the audio keeps up. At least
            // the frames asked for, and until the script's end when there is one: a machine that draws slowly (a
            // software GPU) and one that draws fast both get the script's whole story into the last picture. Its whole
            // story is every line read, and two frames for what the last one did: on slow frames the clock steps over
            // several lines and the end at once, and a check lets no later line act in its frame. A window that ticks
            // no more reads no line: 10 s with none read, past the end, and the run ends (its lines unread: failed).
            std::uint64_t pastEnd = 0;
            const auto scriptRuns = [&] {
                // An await past its bound ends here too: the frame's work reads it only while a window ticks, and
                // one begun before the window went down (minimised, nothing detached) would never be read again.
                if (scriptStarted && scriptClock.awaiting != nullptr)
                {
                    const double run = static_cast<double>(SDL_GetTicksNS() - began) * 1e-9;
                    if (run - scriptClock.since > scriptClock.awaiting->b)
                        awaitScript(run);
                }
                const std::uint64_t now = SDL_GetTicksNS();
                if (!scriptStarted || scriptClock.awaiting != nullptr
                    || (script.end >= 0.0 && scriptClock.time(static_cast<double>(now - began) * 1e-9) < script.end))
                    return true;
                if (pastEnd == 0)
                    pastEnd = now;
                const bool left = !app::countScript(script, nextEvent).unrun.empty()
                                  || (scriptReadTick != 0 && ticksSeen < scriptReadTick + 2);
                return left && now - std::max(pastEnd, scriptReadAt) < 10'000'000'000u;
            };
            // A resize sweep with no script and no --shot is about the window, not the engine: it waits for no compile
            const bool windowOnly = !o.resizeSweep.empty() && o.script.empty() && o.shot.empty();
            const auto waiting = [&] {
                // the engine's compile, for at most two minutes (one that fails or hangs ends the run all the same)
                if (windowOnly)
                    return false;
                const bool stuck = std::chrono::steady_clock::now() - launched > std::chrono::minutes(2);
                return engine.sim != nullptr && !engine.ready() && engine.sim->compileError().empty() && !stuck;
            };
            // (--detach-minimise: and until its last mark is taken)
            const auto marking = [&] {
                // (at most 30 s from the minimise: a phase that never ends fails the run, it does not hold it)
                return o.detachMinimise > 0 && minPhase < 6 && detachedOpen()
                       && (minStarted == 0 || SDL_GetTicks() - minStarted < 30000);
            };
            while ((waiting() || ticksSeen - readyTicks < frames || scriptRuns() || marking()) && pumpOnce())
            {
                // --detach-minimise past its 30 s unfinished (a window that never came back: neither may tick, and no
                // frame count would move again): the run ends here and its line says FAILED
                // ... and once its last mark is taken the run has what it needs: it ends (with a window still down,
                // nothing would tick again to finish the frames asked for)
                if (o.detachMinimise > 0 && minPhase >= 6)
                    break;
                if (o.detachMinimise > 0 && minStarted != 0 && minPhase < 6 && SDL_GetTicks() - minStarted >= 30000)
                {
                    std::printf("detach-minimise: phase %d not finished 30 s after the minimise: stopped\n", minPhase);
                    break;
                }
                if (!scriptStarted && !waiting() && !engine.ready())
                {
                    // a compile that failed (or took past two minutes): the script runs on what there is, from now
                    scriptStarted = true;
                    began = SDL_GetTicksNS();
                    readyTicks = ticksSeen;
                }
                window->nudgeFullRate();
                if (detachedOpen())
                {
                    detachedWin->nudgeFullRate();
                    noteDetached();
                    // --detach-minimise A,B: the main window down at A frames of the engine's clock; from then on the clock is
                    // the DETACHED window's ticks (beforeTick's count stands still if the gate is the main window's alone,
                    // and a run timed by it would never end): marked 20 of them on, up after B - A, marked 40 after that
                    if (o.detachMinimise > 0 && scriptStarted)
                    {
                        const std::uint32_t f = ticksSeen - readyTicks;
                        const auto since = [&] { return detachedTicks - minFrom; };
                        const auto at = [](int n) { return static_cast<std::uint32_t>(n); };
                        if (minPhase == 0 && f >= at(o.detachMinimise))
                        {
                            window->minimise();
                            minFrom = detachedTicks;
                            minStarted = SDL_GetTicks();
                            std::printf("detach-minimise: the main window minimised after %u frames\n", f);
                            minPhase = 1;
                        }
                        else if (minPhase == 1 && since() >= 20)
                        {
                            minMarks[0] = markNow();
                            minPhase = 2;
                        }
                        else if (minPhase == 2 && since() >= at(o.detachRestore - o.detachMinimise))
                        {
                            minMarks[1] = markNow();
                            // brought back as a person would: a command's key (F2, the File menu) pressed in the detached
                            // window, through the window's own order (rawEvent, WindowEvents, bringForward)
                            for (const bool down : { true, false })
                            {
                                SDL_Event k{};
                                k.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
                                k.key.key = SDLK_F2;
                                k.key.scancode = SDL_SCANCODE_F2;
                                k.key.down = down;
                                k.key.windowID = SDL_GetWindowID(detachedWin->sdlWindow());
                                SDL_PushEvent(&k);
                            }
                            minFrom = detachedTicks;
                            std::printf("detach-minimise: F2 pressed in the detached window, %u of its ticks on\n",
                                        static_cast<unsigned>(o.detachRestore - o.detachMinimise));
                            minPhase = 3;
                        }
                        else if (minPhase == 3 && since() >= 40)
                        {
                            minMarks[2] = markNow();
                            // then the detached window down, and SHOW (the frame's card: FrameServices::detach) brings it back
                            detachedWin->minimise();
                            showFrom = SDL_GetTicks();
                            minPhase = 4;
                        }
                        // (on the wall's clock: neither window need tick for the run to go on, so a window that never
                        // comes back fails the run rather than holding it)
                        else if (minPhase == 4 && SDL_GetTicks() >= showFrom + 500)
                        {
                            showDownBefore = (SDL_GetWindowFlags(detachedWin->sdlWindow()) & SDL_WINDOW_MINIMIZED) != 0;
                            showTicksBefore = detachedTicks;
                            if (shown.window && shown.window->detach)
                                shown.window->detach(detachedId);
                            std::printf("detach-minimise: SHOW pressed with the detached window %s\n",
                                        showDownBefore ? "minimised" : "NOT minimised");
                            showFrom = SDL_GetTicks();
                            minPhase = 5;
                        }
                        else if (minPhase == 5 && SDL_GetTicks() >= showFrom + 1000)
                        {
                            showDownAfter = (SDL_GetWindowFlags(detachedWin->sdlWindow()) & SDL_WINDOW_MINIMIZED) != 0;
                            showTicksAfter = detachedTicks;
                            minPhase = 6;
                        }
                    }
                    // --detach-close-after N: BRING BACK after N frames of the engine's clock, the main window running on
                    if (o.detachCloseAfter > 0 && scriptStarted
                        && ticksSeen - readyTicks >= static_cast<std::uint32_t>(o.detachCloseAfter))
                    {
                        detachedShotOk = writeDetachedShot() && detachedShotOk;
                        mainTicksAtClose = window->diagnostics().ticks;
                        detachedClosed = true;
                        std::printf("detached: closed after %d frames (it ticked %u, drew %u)\n", o.detachCloseAfter,
                                    detachedTicks, detachedFrames);
                        detachedWin->close();
                    }
                }
            }
            if (!writeDetachedShot() || !detachedShotOk)
                code = 1;
            noteDetached();
            if (!o.shot.empty() && window->isOpen())
            {
                std::vector<std::uint8_t> rgba;
                int w = 0, h = 0;
                std::error_code ec;
                const std::filesystem::path parent = std::filesystem::path(o.shot).parent_path();
                if (!parent.empty())
                    std::filesystem::create_directories(parent, ec);
                if (!window->capture(rgba, w, h, why) || !files::writePng(o.shot, rgba.data(), w, h, why))
                {
                    std::fprintf(stderr, "error: no picture: %s\n", why.c_str());
                    code = 1;
                }
                else
                    std::printf("picture: %s (%d x %d, read back from the GPU)\n", o.shot.c_str(), w, h);
            }
            if (!writeScreenshot())
                code = 1;
            if (!o.resizeSweep.empty() && window->isOpen() && resizeSweep(pumpOnce, *window, o.resizeSweep, o.resizeQuick) != 0)
                code = 1;
        }
        else
            // App::run()'s loop, by turns of our own so that each turn's end is seen (pumpOnce), and as it ends: every
            // window closed while every Panel is certainly alive
            while (pumpOnce())
            {
            }
            for (funkgui::desktop::Window* w : app.windows())
                w->close();
        // --frame-times: the page, printed and kept beside the settings (an application started by a double click has no
        // terminal to copy from), and the rows where asked
        if (times != nullptr)
        {
            const std::string page = times->summary();
            std::printf("%s", page.c_str());
            const std::filesystem::path kept = settings::file().parent_path() / "frame-times.txt";
            std::error_code ec;
            std::filesystem::create_directories(kept.parent_path(), ec);
            if (std::ofstream f(kept, std::ios::binary | std::ios::trunc); f << page << std::flush)
                std::printf("frame times: kept in %s\n", files::utf8(kept).c_str());
            else
                std::fprintf(stderr, "frame times: not kept: %s cannot be written\n", files::utf8(kept).c_str());
            std::string notWritten;
            if (!o.frameRows.empty() && !times->writeRows(std::filesystem::path(o.frameRows), notWritten))
            {
                std::fprintf(stderr, "error: --frame-rows %s: %s\n", o.frameRows.c_str(), notWritten.c_str());
                code = 1;
            }
            else if (!o.frameRows.empty())
                std::printf("frame times: %zu rows in %s\n", times->size(), o.frameRows.c_str());
        }
        if (minimise.timer != 0)
            SDL_RemoveTimer(minimise.timer);
        if (shown.assistant != nullptr)
            shown.assistant->setWake({});   // the window's loop is over: a post now has nothing to wake
        // an await the run ended before it did (the window closed first): neither held nor failed, so failed
        if (const app::ScriptEvent* e = scriptClock.awaiting)
        {
            ++scriptCheckCount;
            ++scriptFailures;
            std::fprintf(stderr, "FAILED: script line %d: %s %s %g within %g s, and the run ended first\n", e->line,
                         e->name.c_str(), e->op.c_str(), e->a, e->b);
        }
        if (!o.script.empty())
            scriptFailures += app::sayScriptDone(script, nextEvent, scriptCheckCount);
        if (scriptCheckCount > 0)
            std::printf("checks: %d, %d failed\n", scriptCheckCount, scriptFailures);
        if (scriptFailures > 0)
            code = 1;

        const funkgui::desktop::Window::Diagnostics d = window->diagnostics();   // (a closed Window is kept by the App)
        // --screenshot asked and never written (the write failed, or the window went before one was taken): the run
        // fails, whichever way it ended, so that no machine's step passes on a picture that is not there.
        if (!o.screenshot.empty() && !screenshotWritten)
        {
            std::fprintf(stderr, "error: no screenshot was written to %s%s\n", o.screenshot.c_str(),
                         screenshotDone ? " (the write failed: above)" : " (the window closed before one was taken)");
            code = 1;
        }
        // Every run checks the frame's work against the Panels' ticks (the lead's ruling, 17 Dec: so that a frame with no
        // work, D-8's kind, fails wherever it happens): every tick of the main window's Panel came through its hook, and
        // the work ran once for each moment (the hooks' calls, less a second window's in the same turn). SCOPE's window
        // is counted while it is open at the end (its Window's ticks are gone with it once closed).
        {
            const std::uint32_t detachedNow = detachedOpen() ? detachedWin->diagnostics().ticks : detachedHooks;
            const bool mainOk = mainHooks == d.ticks;
            const bool detachedOk = detachedHooks == detachedNow;
            const bool workOk = ticksSeen == mainHooks + detachedHooks - sharedSkips;
            if (!mainOk || !detachedOk || !workOk)
            {
                std::fprintf(stderr, "error: the frame's work: the main Panel ticked %u times and its hook ran %u; SCOPE's "
                                     "%u and %u; the work ran %u times for %u moments\n",
                             static_cast<unsigned>(d.ticks), mainHooks, detachedNow, detachedHooks, ticksSeen,
                             mainHooks + detachedHooks - sharedSkips);
                code = 1;
            }
        }
        if (o.detachMinimise > 0 && machine)
        {
            // while the main window was down: it did not tick, nor did the frame's own work; the detached window ticked
            // and drew, and so beforeTick ran (the engine's frame); once restored, the main window and its work resumed
            const Mark& a = minMarks[0];
            const Mark& b = minMarks[1];
            const Mark& c = minMarks[2];
            // and: F2 pressed in the detached window brought the main one back up (c), SHOW the detached one; on X11 a
            // raise alone de-iconifies too, so the restore itself (REV's finding 2) is shown on macOS and Windows only
            const bool ok = minPhase == 6 && a.minimised && b.minimised && !c.minimised && b.main - a.main <= 1
                            && b.work == a.work && b.detached > a.detached && b.detachedDrawn > a.detachedDrawn
                            && b.before > a.before && c.main > b.main && c.work > b.work && showDownBefore && !showDownAfter
                            && showTicksAfter > showTicksBefore;
            std::printf("detach-minimise: %s: minimised %d/%d, restored %d; while down (%u beforeTicks): main ticked +%u, "
                        "the frame's work +%u, %s ticked +%u, drew +%u; once up (%u beforeTicks): main ticked +%u, the frame's "
                        "work +%u; SHOW: the detached window minimised %d, after %d, ticked +%u\n",
                        ok ? "ok" : "FAILED", a.minimised ? 1 : 0, b.minimised ? 1 : 0, c.minimised ? 0 : 1, b.before - a.before,
                        b.main - a.main, b.work - a.work, detachedId.c_str(), b.detached - a.detached,
                        b.detachedDrawn - a.detachedDrawn, c.before - b.before, c.main - b.main, c.work - b.work,
                        showDownBefore ? 1 : 0, showDownAfter ? 1 : 0, showTicksAfter - showTicksBefore);
            if (!ok)
                code = 1;
        }
        if (!o.detach.empty() && !o.info && machine)
        {
            // one line a test can wait on: both windows ticked and drew, the picture (when asked) was made, and after a
            // --detach-close-after the main window ran on
            const std::uint32_t after = detachedClosed ? d.ticks - mainTicksAtClose : 0;
            // --detach-expect beside (REV, after finding 10): placed beside the main window, its left edge at the main
            // window's right edge plus the gap and its top at the main window's, in SDL's units (at a scale of 2 too)
            const bool besideOk = o.detachExpect != "beside"
                                  || (detachedPlacedBeside && detachedRect.x == detachedMainAt.x + detachedMainAt.w + app::kDetachedGap
                                      && detachedRect.y == detachedMainAt.y);
            if (o.detachExpect == "beside")
                std::printf("detached: expected beside the main window at %d,%d %dx%d: %s (at %d,%d)\n", detachedMainAt.x,
                            detachedMainAt.y, detachedMainAt.w, detachedMainAt.h, besideOk ? "it is" : "IT IS NOT",
                            detachedRect.x, detachedRect.y);
            const bool ok = detachedTicks > 0 && detachedFrames > 0 && d.frames > 0 && detachedShotOk && detachedInside && besideOk
                            && (o.detachedShot.empty() || detachedShotDone) && (o.detachCloseAfter < 0 || after > 0);
            std::printf("detached: %s: main ticked %u, drew %u; %s ticked %u, drew %u; at %d,%d %dx%d %s its display's %d,%d "
                        "%dx%d",
                        ok ? "ok" : "FAILED", d.ticks, d.frames, detachedId.empty() ? o.detach.c_str() : detachedId.c_str(),
                        detachedTicks, detachedFrames, detachedRect.x, detachedRect.y, detachedRect.w, detachedRect.h,
                        detachedInside ? "inside" : "NOT INSIDE", detachedUsable.x, detachedUsable.y, detachedUsable.w,
                        detachedUsable.h);
            if (detachedClosed)
                std::printf("; the main window ticked %u after the other closed", after);
            std::printf("\n");
            if (!ok)
                code = 1;
        }
        if (detachedOpen())
            detachedWin->close();
        const std::string titleSaid = window->title();
        // what the engine said last, for a machine's log (a person sees it in the window)
        const TelemetrySource& telemetry = player;
        const int hState = telemetry.findValue(telemetry::kState), hSpeed = telemetry.findValue(telemetry::kSpeed);
        const double state = hState >= 0 ? telemetry.value(hState) : -1.0;
        const double rpm = hSpeed >= 0 ? telemetry.value(hSpeed) * 9.549296585513721 : 0.0;
        const std::uint64_t audioFrames = device.frames();
        const std::uint64_t callbacks = device.callbacks();
        const int largest = device.largestRequest();
        window->close();
        if (shown.window)
            *shown.window = {};             // they hold the commands and this function's locals, which go first
        device.close();
        if (recorder.recording())
        {
            const bool whole = recorder.stop();
            std::printf("record: %s: %llu frames%s%s\n", o.record.c_str(), static_cast<unsigned long long>(recorder.written()),
                        recorder.dropped() != 0 ? " (some frames were dropped: the disk kept the writer waiting)" : "",
                        whole ? "" : " (the file is not whole: a write failed)");
        }
        // A build with unsaved changes when the window closed is kept: written to the user's folder as "Unsaved
        // changes", which opens at the next start (and is listed with the builds). Usually done at the close request
        // already (keepUnsaved above); here for a close that did not ask (the loop ended another way), and said if lost.
        if (!machine && !unsavedKept && shown.document != nullptr && shown.document->dirty() && shown.library != nullptr)
        {
            std::string notKept;
            if (!keepUnsaved(notKept))
                std::fprintf(stderr, "file: the build's unsaved changes were lost: %s\n", notKept.c_str());
        }
        else if (!unsavedKept && shown.document != nullptr && !shown.document->file().empty())
            now.lastBuild = files::utf8OrEmpty(shown.document->file());
        if (shown.document != nullptr)
            now.recentBuilds = shown.document->recent().save();

        // A first run leaves the settings file behind, with the defaults, for a person to find and edit. After that
        // the file is written only when something the window can change did: the units chosen in the frame, the audio
        // device, the build open and the recent files.
        if (shown.unitChoices)
            now.unitChoices = shown.unitChoices();
        if (!machine && (!remembered.found || settings::toJson(now) != settings::toJson(remembered.settings)))
        {
            std::string notSaved;
            if (!settings::save(now, notSaved))
                std::fprintf(stderr, "settings: %s\n", notSaved.c_str());
        }
        // what the window ended with: the build's name (the top bar's), its file, and each model switch as the document
        // holds it and as the engine was sent it (a test's read-back: tests/shell/CMakeLists.txt, shell.window.first)
        if (machine && shown.document != nullptr)
        {
            std::printf("%s\n", app::launchReadBack(*shown.document, engine.sim).c_str());
            // (the status line as the Panel has it: tests/shell/CMakeLists.txt, shell.window.faulted)
            std::string status = controls.status();
            std::replace(status.begin(), status.end(), '\n', ' ');
            std::printf("status: %s\n", status.c_str());
            const bool card = !now.tryFirstSeen && !tryFirstFile.empty() && shown.document->file() == tryFirstFile;
            std::printf("try-first: %s\n", card ? "the card is wanted" : "no card");
            std::printf("title: %s\n", titleSaid.c_str());
        }
        std::printf("tee-app: %s renderer=%s frames=%u ticks=%u fps=%.1f audio-callbacks=%llu audio-frames=%llu "
                    "largest-request=%d engine-state=%.0f rpm=%.0f faults=%u before-tick=%u hooks=%u+%u shared=%u watch=%u "
                    "keys-lost=%u+%u\n",
                    code == 0 ? "ok" : "FAILED", d.renderer.c_str(), static_cast<unsigned>(d.frames),
                    static_cast<unsigned>(d.ticks), static_cast<double>(d.fps), static_cast<unsigned long long>(callbacks),
                    static_cast<unsigned long long>(audioFrames), largest, state, rpm,
                    engine.sim != nullptr ? engine.sim->hostStats().engineFaults : 0u, ticksSeen, mainHooks, detachedHooks,
                    sharedSkips, watchWorks, keysLostCalls, detachedKeysLost);
        return code;
    }
}

int main(int argc, char** argv)
{
#if !defined(_WIN32)
    std::signal(SIGPIPE, SIG_IGN);   // a peer gone (Claude Desktop's bridge) is an error, never the app's end
#endif
    tee::app::Options options;
    std::string why;
    if (!tee::app::parseOptions(argc, argv, options, why))
    {
        std::fprintf(stderr, "TheEngineEngine: %s\n", why.c_str());
        return 2;
    }
    if (options.help)
    {
        std::printf("%s", tee::app::usage("TheEngineEngine").c_str());
        return 0;
    }
    if (options.version)
    {
        tee::app::printVersions();
        return 0;
    }
    if (options.seconds >= 0.0)
    {
        const int offline = tee::app::runOffline(options);   // no window, no device
        tee::FullRateProgram::finishAll();   // (as below)
        return offline;
    }
    const int code = run(options);
    // A full-rate compile still running (a bake asked at Economy) is waited for here, the window and the device
    // closed: no program is freed after main returns (the macOS rule, docs/plan/01-rules.md; FullRateProgram.h)
    tee::FullRateProgram::finishAll();
    // A workspace in a window of its own (FG3): said once run() has returned, so after both windows closed, the App
    // (and the detached Panel it owned) and the frame destroyed, the device closed and the settings written. Its tests
    // judge the exit code (tests/shell/CMakeLists.txt): a crash anywhere in that close is a failure, not a green.
    if (!options.detach.empty() && (options.frames >= 0 || !options.shot.empty()))
        std::printf("detached: closed: both windows, the App and the frame gone; exit %d\n", code);
    // Every run's own last line, once run() has returned: the App, the windows, the Panels, the device and the
    // settings all gone. A window test's pattern ends on it, so that a crash at the close or in a destructor after the
    // tee-app line is a failure, not a green (ctest judges a test with a pattern by its text alone).
    std::printf("tee-app: ended, exit %d\n", code);
    std::fflush(stdout);
    return code;
}
