// app/Offline.cpp: Offline.h.
#include "Offline.h"

#include "Engine.h"
#include "Launch.h"
#include "Script.h"

#include "audio/Ftz.h"
#include "audio/Wav.h"
#include "files/Png.h"
#include "input/Controls.h"
#include "input/Keys.h"
#include "player/RefAdapter.h"
#include "player/SimAdapter.h"
#include "panel/PlaceholderPanel.h"
#include "settings/Settings.h"
#include "tee/app/MainPanel.h"

#include "files/BuildFiles.h"
#if defined(TEE_HAS_UI)
 #include "kit/gui/GuiPanel.h"         // the reference's panel is one: its key releases (FG4's option)
#endif
#if defined(TEE_HAS_UI_FRAME)
 #include "FrameSources.h"
 #include "GarageLibrary.h"
 #include "WheelEdit.h"
 #include "app/AppFrame.h"
 #include "app/ViewWorkspace.h"      // UI-P1: --pilot (slotsWithPilots)
 #include "app/host/HostSources.h"     // U1's: the Scope and the dyno over card C's host
 #include "app/host/PlayedCar.h"      // FP: the car the simulator plays, for CAR
                  // the interface package's (ui/): the frame, its document over a tee::Build
 #include "kit/bind/Units.h"
 #include "kit/bind/host/BuildDoc.h"
 #include "kit/bind/host/LoadWords.h"
 #include "views/drive/Dash.h"          // DRIVE's dash style, a line of the interface's settings text
 #include "tee/Build.h"
#include "tee/FullRateProgram.h"
 #include "tee/assistant/Session.h"
 #if defined(TEE_HAS_CHAT_VIEW)
  #include "ChatView.h"                 // card A's key chat panel, mounted by the frame (U1's place)
 #endif
#endif

#include <fminus/FMinus.h>
#include <funkgui/canvas/SoftRaster.h>
#include <funkgui/core/Version.h>
#include <funkgui/panel/HeadlessHost.h>
#include <funkgui/text/FontService.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <future>
#include <mutex>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

#ifndef TEE_VERSION
 #define TEE_VERSION "0.0.0"
#endif

namespace tee::app
{
    namespace
    {
        constexpr double kFrameRate = 60.0;
        constexpr double kRadToRpm = 9.549296585513721;

        bool compare(double x, const std::string& op, double y) { return compareScript(x, op, y); }

        // The folder a file goes into, made if it is not there.
        void makeFolderOf(const std::filesystem::path& file)
        {
            std::error_code ec;
            const std::filesystem::path parent = file.parent_path();
            if (!parent.empty())
                std::filesystem::create_directories(parent, ec);
        }

        struct Level                    // the output since it was last asked
        {
            double peak = 0.0, squares = 0.0;
            long long samples = 0;
            bool finite = true;

            void add(const float* l, const float* r, int n)
            {
                for (int i = 0; i < n; ++i)
                {
                    const double a = l[i], b = r[i];
                    if (!(a == a) || !(b == b) || std::fabs(a) > 1e30 || std::fabs(b) > 1e30)
                    {
                        finite = false;
                        continue;
                    }
                    peak = std::max({ peak, std::fabs(a), std::fabs(b) });
                    squares += a * a + b * b;
                }
                samples += n;
            }

            double rms() const { return samples > 0 ? std::sqrt(squares / (2.0 * static_cast<double>(samples))) : 0.0; }
        };
    }

    namespace
    {
       #if defined(TEE_HAS_UI_FRAME)
        std::string lower(std::string s)
        {
            for (char& c : s)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return s;
        }
       #endif
    }

    std::vector<std::string> stopForms(const std::string& reason)
    {
        // "stopped: the engine faulted 3 times in a row (<the last one's reason>): press start" (SimHost::stopReason)
        if (reason.empty())
            return {};
        if (reason.rfind("stopped: the engine faulted", 0) != 0)
        {
            // "Engine::process failed a bounds check: <where>; a fresh instance failed too: <its own>\n"
            const std::string todo = ": restart the application";
            const std::string whole = reason.substr(0, reason.find_last_not_of(" \n") + 1);
            std::vector<std::string> forms = { whole + todo };
            if (const std::size_t first = whole.find(": "); first != std::string::npos)
                forms.push_back(whole.substr(0, first) + todo);
            forms.push_back("the engine stopped" + todo);
            return forms;
        }
        std::vector<std::string> forms = { reason };
        const std::size_t from = reason.find(" ("), to = reason.rfind("): ");
        if (from != std::string::npos && to != std::string::npos && from < to)
            forms.push_back(reason.substr(0, from) + reason.substr(to + 1));
        forms.push_back("the engine stopped: press start");
        return forms;
    }

    std::string compilingLine(double seconds)
    {
        char text[96];
        std::snprintf(text, sizeof text, "compiling the engine: %.0f s", seconds);
        return text;
    }

    namespace
    {
        // The start key for the assistant's `engine` tool (the engine card: the owner's ruling, 29 Nov): Claude's own
        // press through the controls (input/Controls.h's assistantPress), never a second writer of the ignition. The
        // Controls are the window's (or a test's), made before the panel and gone after it: they outlive the session.
        assistant::EngineHands engineHands(input::Controls& c)
        {
            assistant::EngineHands h;
            h.press = [&c](bool start, std::string& why) { return c.assistantPress(start, why); };
            h.release = [&c](std::uint64_t token) { c.assistantRelease(token); };
            h.outcome = [&c](std::uint64_t token) { return c.pressOutcome(token); };
            h.state = [&c] { return c.engineState(); };
            h.rpm = [&c] { return c.engineRpm(); };
            return h;
        }
    }

    Shown makePanel(const Options& o, Engine& engine, input::Controls& controls, bool window)
    {
        const AppServices services = controls.services();
        Shown shown;
        Player& player = *engine.player;
        // a program that did not start has nothing an interface could bind to: the plain Panel says why
        if (o.panel == "plain" || player.count() == 0)
        {
            shown.panel = ui::makePlaceholderPanel(player, services);
            return shown;
        }
       #if defined(TEE_HAS_UI_FRAME)
        if (engine.sim != nullptr)
        {
            // the application's frame over the simulator's document (docs/handoffs/j2-ui-kit.md)
            const std::filesystem::path content = findContent();
            struct Kept
            {
                Kept(player::SimAdapter& sim, std::filesystem::path shipped, std::filesystem::path bakes,
                     std::filesystem::path scenarios, input::Controls& controls, bool pictures, bool lowered)
                    : doc(sim.build()), scope(sim.host()), dyno(sim),
                      bake(sim, dyno, std::move(bakes), std::move(scenarios), lowered),
                      car(pictures ? ui::ServiceCar::Answers::waited : ui::ServiceCar::Answers::late), file(sim.build()),
                      library(shipped, Presets::userDirectory()),
                      garage(file, [this, &sim] { return garageProgram(sim); }, std::move(shipped), Presets::userDirectory()),
                      assistant({file, library, [&sim]() -> SimHost* { return sim.ready() ? &sim.host() : nullptr; },
                                 [&sim] { return sim.ready() ? sim.host().sim() : std::shared_ptr<Sim>(); },
                                 {}, [this](const std::string& q, std::shared_ptr<const std::atomic<bool>> withdrawn) {
                                     return askOwner(q, std::move(withdrawn));
                                 },
                                 nullptr, {}, engineHands(controls), [this] {
                                     // what the build waits on (AppFrame::waitingOn, U1's): "" with no frame
                                     const std::lock_guard<std::mutex> lock(askMutex);
                                     return asker != nullptr ? asker->waitingOn() : std::string();
                                 }})
                {
                    // GARAGE's card of the current build is DYNO's predicted curve itself (the owner's 5.1: one source
                    // for a build's power), while that curve is of the document as it stands
                    garage.setCurrent({ [this](std::uint64_t hash) -> const ui::DynoTrace* {
                                           const ui::ServiceDyno* s = dyno.service();
                                           return s != nullptr && s->predictedFor() == hash && !s->predicted().empty()
                                                      ? &s->predicted() : nullptr;
                                       },
                                        [this] { return dyno.revision(); },
                                        [this] { const ui::ServiceDyno* s = dyno.service();
                                                 return s != nullptr && s->predictor().busy(); } });
                    // a build dirty only from the bake's own write is clean (the lead's ruling, 30 Nov)
                    bake.wrote = [this](std::uint64_t before, std::uint64_t after) { file.absorbBake(before, after); };
                }
                ui::BuildDoc doc;
                ui::Units units;
                ui::SimScope scope;
                LateDyno dyno;                    // U1's ServiceDyno, made when the engine's compile is in
                // GARAGE's cards are a measure of each build too, so they are made on the playing program's full-rate
                // program, the one the dyno and the bake ask for (C's tee::FullRateProgram: one compile at ECONOMY, none
                // at FULL). Asked anew when another program plays, before the last is let go, so a QUALITY change finds
                // the same program and GARAGE keeps its curves. GarageLibrary asks only once GARAGE has been shown.
                std::shared_ptr<Sim> garagePlaying;
                std::shared_ptr<tee::FullRateProgram> garageFull;
                std::shared_ptr<Sim> garageProgram(player::SimAdapter& sim)
                {
                    if (!sim.ready())
                        return nullptr;
                    if (std::shared_ptr<Sim> now = sim.host().sim(); now != nullptr && (now != garagePlaying || !garageFull))
                    {
                        garageFull = tee::FullRateProgram::of(now);
                        garagePlaying = std::move(now);
                    }
                    return garageFull && garageFull->ready() ? garageFull->program() : nullptr;
                }
                LateBake bake;                    // U1's ServiceBake (TUNE's spark map), likewise
                ui::ServiceCar car;               // the car the simulator plays, for CAR's gearing chart
                files::BuildFile file;
                files::BuildLibrary library;
                GarageLibrary garage;             // GARAGE's (U5's Library), over `file`: after it, so destroyed first
                int driveStyle = 0;               // DRIVE's dash (views/drive/Dash.h), kept with the units' choices
                // The assistant (card A): its tools' jobs run on this frame (assistant.frame, below) or a drain of the
                // wake (shown.drainAssistant); no clock is given it (its limits run on real time, X-064). Last, so destroyed
                // first: its destructor stops Claude Desktop's link (the call running cancelled and waited for) and
                // closes its inbox before the document and the library it acts on go. A load over unsaved changes asks
                // the owner first, through the frame's dialog (askOwner below: AppFrame::ask, "Load" or "Keep"); with no
                // frame to ask (tee-headless before its frame, or after it) the answer is no: never silent.
                // The owner's yes or no (SessionParts::ask): the frame's dialog (AppFrame::ask, U1's) while the frame
                // lives; set once it is made, cleared before it goes (Shown::panelGoing). Without it: no.
                std::mutex askMutex;
                ui::AppFrame* asker = nullptr;
                // `withdrawn`: raised by the assistant when it stops waiting (card A, 27 Nov review item 3): the frame then
                // takes the question down, or never shows it
                std::future<bool> askOwner(const std::string& question, std::shared_ptr<const std::atomic<bool>> withdrawn)
                {
                    const std::lock_guard<std::mutex> lock(askMutex);
                    if (asker == nullptr)
                    {
                        std::promise<bool> no;
                        no.set_value(false);
                        return no.get_future();
                    }
                    // card A's load over unsaved changes answers LOAD or KEEP; any other question YES or NO
                    const bool load = question.rfind("Claude asks to load", 0) == 0;
                    return asker->ask(question, load ? "Load" : "", load ? "Keep" : "", std::move(withdrawn));
                }
                assistant::Session assistant;
            };
            // the bakes' cache (card C's, keyed by the program's source and the build): a person's window, or a run that
            // names one (TEE_CACHE_DIR); not a machine's run otherwise, whose timings would hang on what an earlier left
            const char* cacheGiven = std::getenv("TEE_CACHE_DIR");
            const bool machineRun = o.frames >= 0 || !o.shot.empty() || o.seconds >= 0.0;
            const std::filesystem::path bakes = (cacheGiven != nullptr && cacheGiven[0] != '\0') || (window && !machineRun)
                                                    ? settings::cacheDirectory() / "bakes"
                                                    : std::filesystem::path();
            // (the warm idle a reused cam map is checked with: content/validation/scenarios)
            const std::filesystem::path scenarios =
                content.empty() ? content : content / "validation" / "scenarios";
            // (a picture is of the build as it is: a run with no window, and a window asked for one, wait for the car it plays)
            const bool pictures = !window || !o.shot.empty() || !o.screenshot.empty() || !o.detachedShot.empty() || !o.resizeSweep.empty();
            const auto kept = std::make_shared<Kept>(*engine.sim, content.empty() ? content : content / "builds", bakes,
                                                     scenarios, controls, pictures,
                                                     /* the bake below the audio where one plays */ !o.noAudio);
            // (the build as the engine was made, a --preset applied, is the clean one: untitled, so a save asks where)
            shown.document = &kept->file;
            shown.library = &kept->library;
            if (!o.unitChoices.empty())
            {
                std::string notes, choices = o.unitChoices;
                kept->driveStyle = std::max(0, ui::dash::takeStyle(choices));
                kept->units.load(choices, notes);
                if (!notes.empty())
                    std::fprintf(stderr, "settings: units: %s\n", notes.c_str());
            }
            shown.unitChoices = [kept] { return kept->units.save() + ui::dash::styleLine(kept->driveStyle); };
            ui::FrameServices frameServices = ui::buildServices(
                engine.sim->build(), content.empty() ? content : content / "builds", Presets::userDirectory(), services);
            addShellServices(frameServices, *engine.sim, controls);
            addFileServices(frameServices, kept->file, kept->library);
            // What a load changed of its file, said the same whichever way it was loaded: by the build's own list
            frameServices.loads = [kept] { return kept->file.build().loads(); };
            frameServices.loadSaid = [kept] { return ui::loadSentences(kept->file.build(), kept->doc, kept->units); };
            frameServices.engineSaid = [sim = engine.sim]() -> std::vector<std::string> {
                return sim->ready() ? stopForms(sim->why()) : std::vector<std::string>();
            };
            shown.loadSaid = [kept, seen = std::uint64_t{ 0 }]() mutable {
                const std::uint64_t loads = kept->file.build().loads();
                return std::exchange(seen, loads) == loads ? std::string()
                                                           : ui::loadSentence(kept->file.build(), kept->doc, kept->units);
            };
            shown.cutWords = [kept](const std::vector<LoadNote>& cut) { return ui::cutWords(cut, kept->doc, kept->units); };
            kept->garage.setWords({ [k = kept.get()] { return ui::loadNoteLines(k->file.build(), k->doc, k->units); },
                                    [k = kept.get()](const std::vector<LoadNote>& cut) { return ui::cutWords(cut, k->doc, k->units); } });
            frameServices.sparkMap = [kept] { return kept->bake.state(); };
            frameServices.bakeStatus = [kept] { return kept->bake.status(); };   // U1, 27 Nov: the bake across edits' words
            frameServices.playedCar = [kept, sim = engine.sim]() -> const ui::PlayedCar& {
                return kept->car.of(sim->ready() ? sim->host().sim() : std::shared_ptr<Sim>(), kept->file.build());
            };
            frameServices.driveStyle = [kept] { return kept->driveStyle; };
            frameServices.setDriveStyle = [kept](int s) { kept->driveStyle = s; };
            frameServices.stillKnocking = [kept] { return kept->bake.stillKnocking(); };
            frameServices.simSource = [dir = engine.simDir](const std::string& file) {
                std::ifstream in(dir / file, std::ios::binary);
                return dir.empty() || !in ? std::string() : std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
            };
            shown.assistant = &kept->assistant;
            // The settings' CLAUDE DESKTOP row and the chat's key dialog (U1's, over card A's Session).
            frameServices.desktopAllowed = [kept] { return kept->assistant.desktopAllowed(); };
            frameServices.desktopStatus = [kept] { return kept->assistant.statusNote(); };
            frameServices.saveKey = [kept](std::string typed, std::string& why) { return kept->assistant.saveKey(std::move(typed), why); };
            frameServices.keyMask = [kept] { return kept->assistant.keyMask(); };
            frameServices.removeKey = [kept](std::string& why) { return kept->assistant.removeKey(why); };
            // the app's own heavy work (the ribbon's curve, the bake baking or checking), sampled on the frame's thread
            // for the assistant's curves to yield to
            const auto appBusy = [kept] {
                const std::string bake = kept->bake.state();
                return kept->dyno.busy() || bake.rfind("baking", 0) == 0 || bake.rfind("checking", 0) == 0;
            };
            shown.bakeWords = [kept] { return ui::bakeLine(kept->bake.status()); };
            shown.bakeLowered = [kept] { return kept->bake.lowered(); };
            shown.frame = [kept, appBusy, sim = engine.sim] {
                kept->car.follow(sim->ready() ? sim->host().sim() : std::shared_ptr<Sim>());
                kept->bake.tick();
                kept->assistant.frame(appBusy());
            };
            // A window that does not tick (X-066): the engine's frame before the jobs, so that a simulator compiled
            // meanwhile is adopted (predict_curve and run_dyno need it; adopting sends the whole document to it). Once
            // adopted, a job's change goes straight to the host's queue (Build::set), and a whole build fits it with room
            // (451 fields, 11,682 bytes against 16,384 slots and a 2 MiB pool: AssistantWakeTest's whole-build case). The
            // frame after the jobs is only the frame's own order kept (it re-sends a write the queue refused): no case.
            shown.drainAssistant = [kept, appBusy, e = &engine] {
                e->frame();
                kept->assistant.frame(appBusy());
                e->frame();
            };
            if (window)
            {
                const auto hooks = std::make_shared<Shown::WindowHooks>();
                shown.window = hooks;
                frameServices.windowTicking = [hooks] { return !hooks->windowTicking || hooks->windowTicking(); };
                // F11 (FG4's, in the frame): the window full screen and back, through the Window's own call
                frameServices.toggleFullScreen = [hooks] {
                    if (hooks->toggleFullScreen)
                        hooks->toggleFullScreen();
                };
                frameServices.fullScreen = [hooks] { return hooks->fullScreen && hooks->fullScreen(); };
                frameServices.saveText = [hooks](const std::string& name, const std::string& text, std::string& error) {
                    if (!hooks->saveText)
                    {
                        error = "this window cannot save files yet";
                        return false;
                    }
                    return hooks->saveText(name, text, error);
                };
                frameServices.audioInfo = [hooks] { return hooks->audioInfo ? hooks->audioInfo() : std::string(); };
                const auto setQuality = frameServices.setQuality;
                frameServices.setQuality = [hooks, setQuality](int q) {
                    if (setQuality)
                        setQuality(q);
                    if (hooks->qualityChosen)
                        hooks->qualityChosen(q);
                };
                frameServices.tryFirst = [hooks] { return hooks->tryFirst ? hooks->tryFirst() : std::string(); };
                frameServices.tryFirstDone = [hooks] {
                    if (hooks->tryFirstDone)
                        hooks->tryFirstDone();
                };
#if defined(__APPLE__) || defined(__linux__) || defined(_WIN32)
                // the settings' WHEEL row: only where a wheel is read (macOS's IOKit, Linux's evdev, Windows's SDL
                // joystick, read only: input/g29/)
                frameServices.wheelOn = [hooks] { return hooks->wheelOn && hooks->wheelOn(); };
                frameServices.setWheelOn = [hooks](bool on) {
                    if (hooks->setWheelOn)
                        hooks->setWheelOn(on);
                };
                frameServices.wheelStatus = [hooks] { return hooks->wheelStatus ? hooks->wheelStatus() : std::string(); };
#endif
                // the settings' CLUTCH row (U1's, over card B's three-way input::ClutchMode)
                frameServices.clutchMode = [hooks] { return hooks->clutchMode ? hooks->clutchMode() : 0; };
                frameServices.setClutchMode = [hooks](int m) {
                    if (hooks->setClutchMode)
                        hooks->setClutchMode(m);
                };
                frameServices.autoClutchSays = [hooks] { return hooks->autoClutchSays ? hooks->autoClutchSays() : std::string(); };
                frameServices.coldStart = [hooks] { return hooks->coldStart && hooks->coldStart(); };
                frameServices.setColdStart = [hooks](bool cold) {
                    if (hooks->setColdStart)
                        hooks->setColdStart(cold);
                };
                frameServices.audioMenu = [hooks] {
                    if (hooks->audioMenu)
                        hooks->audioMenu();
                };
                // The switch: a change that took is the settings' allowClaudeDesktop (a refusal leaves it as it was).
                // A workspace in a window of its own (FG3): the window's, once it exists.
                frameServices.detach = [hooks](const std::string& id) { return hooks->detach && hooks->detach(id); };
                frameServices.detached = [hooks](const std::string& id) { return hooks->detached && hooks->detached(id); };
                frameServices.bringBack = [hooks](const std::string& id) {
                    if (hooks->bringBack)
                        hooks->bringBack(id);
                };
                frameServices.showMain = [hooks] {
                    if (hooks->showMain)
                        hooks->showMain();
                };
                frameServices.allowDesktop = [kept, hooks](bool on, std::string& why) {
                    if (!kept->assistant.allowDesktop(on, why))
                        return false;
                    if (hooks->desktopChosen)
                        hooks->desktopChosen(on);
                    return true;
                };
            }
            // --pilot ID (card UI-P1): that workspace's pilot in its slot; none: ui::defaultSlots() as it was
            std::string pilotsWhy;
            std::vector<ui::WorkspaceSlot> slots = ui::slotsWithPilots(o.pilots, pilotsWhy);
            std::unique_ptr<ui::AppFrame> frame = ui::makeAppFrame(kept->doc, kept->units, player, std::move(frameServices),
                                                                   &kept->dyno, &kept->scope, std::move(slots));
            if (!pilotsWhy.empty())
                shown.problem = "--pilot: " + pilotsWhy;
            frame->setLibrary(&kept->garage);
            // A window sends key releases (FunkGui 0.29.0's App: Panel::keyUp), so a held key's press lasts until its
            // release, not FG4's timer; headless and the tests keep the timer (FunkGui gives a Panel no way to ask its
            // host: finding M-5)
            frame->setKeyReleases(window);
            {
                ui::AppFrame* const held = frame.get();
                shown.keysLost = [held] { held->keysLost(); };
            }
            {
                const std::lock_guard<std::mutex> lock(kept->askMutex);
                kept->asker = frame.get();
            }
            // the dyno's curve is wanted while the frame's ribbon shows it, or a workspace that reads it is shown: DYNO,
            // GARAGE (its card of the current build is DYNO's curve), CAR (its top speed) and AIR (its predicted peak)
            // (the lead's ruling (a), 24 Dec: the open ribbon is a need; folded, nothing is paid until one of those is
            // opened; VER-S, 31 Dec: CAR and AIR read it too). Asked by the dyno as it ticks, on the UI thread.
            // (a reader in a window of its own counts as shown: VER-S, 31 Dec: CAR's page detached, DRIVE in the main
            // window, the ribbon folded, would keep the old program's curve after sim/ is compiled anew)
            kept->dyno.wantWhen([k = kept.get(), window = shown.window] {
                if (k->asker == nullptr)
                    return true;
                static constexpr std::string_view kReaders[] = { "dyno", "garage", "car", "air" };
                const std::string_view shownId = k->asker->current().id();
                if (!k->asker->ribbonFolded())
                    return true;
                for (const std::string_view r : kReaders)
                    if (shownId == r || (window && window->detached && window->detached(std::string(r))))
                        return true;
                return false;
            });
            shown.panelGoing = [kept] {
                const std::lock_guard<std::mutex> lock(kept->askMutex);
                kept->asker = nullptr;
            };
            shown.askBusy = [kept] {
                const std::lock_guard<std::mutex> lock(kept->askMutex);
                return kept->asker != nullptr && (kept->asker->askOpen() || kept->asker->keyDialogOpen());
            };
            shown.ask = [kept](std::string question, std::string yes, std::string no) {
                const std::lock_guard<std::mutex> lock(kept->askMutex);
                if (kept->asker == nullptr)
                {
                    std::promise<bool> none;
                    none.set_value(false);
                    return none.get_future();
                }
                return kept->asker->ask(std::move(question), std::move(yes), std::move(no));
            };
            // the wheel's edit buttons (input/g29/G29Input.h) into the frame's edit(), on this thread, the frame's; by
            // name into the interface's commands (WheelEdit.h); nothing once the frame has gone (its asker cleared)
            shown.wheelEdit = [kept](input::g29::EditCommand c, bool fine) {
                const std::optional<ui::EditCommand> u = uiEdit(c);
                const std::lock_guard<std::mutex> lock(kept->askMutex);
                return u.has_value() && kept->asker != nullptr && kept->asker->edit(*u, fine);
            };
           #if defined(TEE_HAS_CHAT_VIEW)
            // The key chat: card A's panel on the Session's port, in the frame's column (closed at first); its "Add a
            // key" opens the frame's key dialog.
            {
                ui::AppFrame* const fr = frame.get();
                auto chat = std::make_unique<assistant::view::ChatView>(
                    assistant::view::ChatView::Hooks{ [fr] { fr->openKeyDialog(); } }, 0x7A000000u);
                chat->attach(&kept->assistant.chat());
                frame->mountChat(std::move(chat));
            }
           #endif
            shown.dynoPredicted = [kept]() -> const ui::DynoTrace& { return kept->dyno.predicted(); };
            shown.dynoBusy = [kept] { return kept->dyno.busy(); };
            shown.dynoCurrent = [kept] { return kept->dyno.predictedCurrent(); };
            shown.dynoProgram = [kept] { return kept->dyno.program(); };
            shown.dynoRevision = [kept] { return kept->dyno.revision(); };
            shown.waitForDyno = [kept](double seconds, std::string& error) {
                kept->dyno.askNow();   // a wait for the curve is a need, whatever is shown (tee-headless's --dyno-wait)
                const bool got = waitForCurve(kept->dyno, seconds);
                error = kept->dyno.error();
                return got;
            };
            // --size WxH: the frame's logical size (raised to its smallest, 1100 x 700)
            if (o.width > 0 && o.height > 0)
                frame->resize(std::max(o.width, frame->minWidth()), std::max(o.height, frame->minHeight()));
            ui::AppFrame* const f = frame.get();
            shown.workspaces = [f] {
                std::vector<std::string> ids;
                for (int s = 0; s < f->workspaceCount(); ++s)
                    ids.emplace_back(f->workspace(s).id());
                return ids;
            };
            shown.showWorkspace = [f](int i) { f->show(i); };
            shown.makeDetached = [f](const std::string& id, std::function<void()> beforeTick) {
                return f->makeDetached(id, std::move(beforeTick));
            };
            // a text field of the frame has the keyboard (U1's one rule): no key drives the car (app/WindowEvents.h)
            shown.keysToText = [f] { return f->keysToText(); };
            shown.dragOpen = [f] { return f->dragOpen(); };
            // --workspace ID[:PAGE]: the frame opens there (a name that is none is said, and the first one shown);
            // --workspace all: the first, and each pictured in turn at the end
            if (!o.workspace.empty() && o.workspace != "all")
            {
                const std::size_t colon = o.workspace.find(':');
                const std::string id = lower(o.workspace.substr(0, colon));
                const int page = colon == std::string::npos ? 1 : std::atoi(o.workspace.c_str() + colon + 1);
                const int found = frame->find(id);
                if (found < 0)
                {
                    std::string names;
                    for (int s = 0; s < frame->workspaceCount(); ++s)
                        names += (s == 0 ? "" : ", ") + std::string(frame->workspace(s).id());
                    shown.problem = "--workspace: no workspace '" + o.workspace + "' (there are: " + names + ")";
                }
                else
                {
                    // the workspace, then the page of its inspector (the frame makes the pages when it shows one)
                    frame->show(found);
                    if (frame->inspectorPageCount() > 0)
                        frame->showInspectorPage(std::clamp(page, 1, frame->inspectorPageCount()) - 1);
                }
            }
            shown.panel = std::move(frame);
            shown.keep = kept;
            return shown;
        }
       #endif
        if (!o.pilots.empty())
            shown.problem = "--pilot: a pilot is a workspace of the frame's, which shows the simulator (--engine sim) in "
                            "a build with the interface package";
        if (!o.workspace.empty())
            shown.problem = "--workspace: the workspaces are the frame's, which shows the simulator (--engine sim) in a "
                            "build with the interface package";
        // the reference's own panel reads the reference's dials and its raw fields: for the reference alone
        if (engine.ref != nullptr)
        {
            shown.panel = ui::makeMainPanel(player, services);
           #if defined(TEE_HAS_UI)
            if (auto* gui = dynamic_cast<ui::GuiPanel*>(shown.panel.get()); gui != nullptr)
            {
                gui->setKeyReleases(window);    // as the frame's, above
                shown.keysLost = [gui] { gui->keysLost(); };
            }
           #endif
        }
        else
            shown.panel = ui::makePlaceholderPanel(player, services);
        return shown;
    }

    void printVersions()
    {
        std::printf("TheEngineEngine %s\n", TEE_VERSION);
        std::printf("FMinus %s\n", FMINUS_VERSION_STRING);
        std::printf("FunkGui %s\n", funkgui::version());
    }

    Options offlinePanelOptions(const Options& o)
    {
        // no audio device here: the bake has nothing of ours to yield to, so it is not lowered (C, 30 Dec)
        Options offline = o;
        offline.noAudio = true;
        return offline;
    }

    int runOffline(const Options& o)
    {
        // ---- the script and the length ------------------------------------------------------------------------------
        Script script;
        std::string why;
        if (!o.script.empty() && !loadScript(o.script, script, why))
        {
            std::fprintf(stderr, "error: %s\n", why.c_str());
            return 2;
        }
        double seconds = o.seconds;
        if (seconds < 0.0 && o.frames >= 0)
            seconds = static_cast<double>(o.frames) / kFrameRate;
        if (seconds < 0.0)
            seconds = script.end >= 0.0 ? script.end : 10.0;
        if (o.script.empty())
            script = defaultScript(seconds);
        const int frames = o.frames >= 0 && o.seconds < 0.0 ? o.frames : static_cast<int>(std::ceil(seconds * kFrameRate));

        // ---- the engine ---------------------------------------------------------------------------------------------
        Engine engine = loadEngine(o, static_cast<double>(o.rate));
        // --hold-compile S: the machine code is not taken until S seconds into the run (a test of the window's wait)
        const bool holding = engine.sim != nullptr && o.holdCompile > 0.0;
        // --quality: the engine's inner rate, made before the first frame (it compiles the program again)
        if (engine.sim != nullptr && !o.quality.empty())
        {
            engine.sim->requestQuality(o.quality == "economy" ? 1 : 0);
            if (!holding && !engine.sim->waitQuality(600.0))
                std::fprintf(stderr, "error: --quality %s was not made\n", o.quality.c_str());
            if (!engine.sim->qualityError().empty())
                std::fprintf(stderr, "error: --quality %s: %s\n", o.quality.c_str(), engine.sim->qualityError().c_str());
        }
        if (holding)
            engine.sim->holdCompile(true);
        if (!engine.notes.empty())
            std::fprintf(stderr, "%s", engine.notes.c_str());
        if (!engine.error.empty())
        {
            std::fprintf(stderr, "error: the program did not start\n%s\n", engine.error.c_str());
            if (!o.keepGoing)
                return 2;
        }
        if (!engine.warnings.empty())
            std::fprintf(stderr, "%s\n", engine.warnings.c_str());
        Player& player = *engine.player;
        ParamSource& params = player;
        TelemetrySource& telemetry = player;
        player.prepare(static_cast<double>(o.rate), o.block);

        input::Controls controls(player, player);
        controls.setStatus(engine.error.empty() ? engine.name + "   no audio device (rendering offline)"
                                                : "error: the program did not start\n" + engine.error);
        const Shown shown = makePanel(offlinePanelOptions(o), engine, controls);
        if (!shown.problem.empty())
        {
            std::fprintf(stderr, "error: %s\n", shown.problem.c_str());
            return 2;
        }
        funkgui::HeadlessHost host(*shown.panel, o.theme, static_cast<float>(o.dpi));
        // --size for a Panel that is not the frame: the host resizes it as a window would (a fixed Panel keeps its own)
        if (o.width > 0 && o.height > 0)
            host.resize(o.width, o.height);
        // --dyno-wait S: the first predicted curve is waited for (up to S seconds of this machine's time) before the
        // first frame, so a picture of a workspace with the ribbon shows it
        if (o.dynoWait > 0.0 && shown.waitForDyno && !holding)
        {
            // (its error, if it has one, is in the picture: the ribbon says it)
            const auto t0 = std::chrono::steady_clock::now();
            std::string dynoError;
            const bool got = shown.waitForDyno(o.dynoWait, dynoError);
            std::fprintf(stderr, "dyno: %s after %.1f s%s%s\n", got ? "the predicted curve is in" : "no curve",
                         std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(),
                         dynoError.empty() ? "" : ": ", dynoError.c_str());
        }

        audio::WavWriter wav;
        if (!o.wav.empty())
        {
            makeFolderOf(o.wav);
            if (!wav.open(o.wav, o.rate, why))
            {
                std::fprintf(stderr, "error: %s\n", why.c_str());
                return 1;
            }
        }

        const int hSpeed = telemetry.findValue(telemetry::kSpeed);
        const int hState = telemetry.findValue(telemetry::kState);
        const int hGear = telemetry.findValue(telemetry::kGear);
        const int hThrottle = telemetry.findValue(telemetry::kThrottle);
        const auto rpm = [&] { return hSpeed >= 0 ? telemetry.value(hSpeed) * kRadToRpm : 0.0; };

        std::vector<float> left(static_cast<std::size_t>(o.block)), right(static_cast<std::size_t>(o.block));
        Level whole, sincePeak, sinceRms;
        int failures = 0, shots = 0, checks = 0;
        bool wroteAll = true;
        const float dt = static_cast<float>(1.0 / kFrameRate);

        const auto shoot = [&](const std::filesystem::path& file) {
            const funkgui::PrimList& list = host.draw();
            // FunkGui 0.29.0 refuses a Canvas call with a non-finite number or text at 0 px and counts it: a fault of
            // the widget that made it (tests/ui/Frames.h), so the shot fails; its picture is still written to look at.
            if (list.rejected != 0)
            {
                std::fprintf(stderr, "error: %s: %u draw calls rejected\n", files::utf8(file).c_str(), list.rejected);
                wroteAll = false;
            }
            const funkgui::Image image = funkgui::rasterise(list, funkgui::FontService::get().atlas(), 2);
            makeFolderOf(file);
            std::string reason;
            if (!files::writePng(file, image.rgba.data(), image.w, image.h, reason))
            {
                std::fprintf(stderr, "error: %s\n", reason.c_str());
                wroteAll = false;
                return;
            }
            ++shots;
            if (list.missingGlyphs != 0)
                std::fprintf(stderr, "note: %s: %u characters the font does not have\n", files::utf8(file).c_str(),
                             list.missingGlyphs);
        };

        bool wasCompiling = false;

        // ---- the frames ---------------------------------------------------------------------------------------------
        const audio::ScopedFtz ftz;
        std::size_t next = 0;
        long long rendered = 0;
        bool ended = false;
        int frame = 0;
        // (the lines of the end's own time are read in the frame that begins then, one past the script's length: it runs
        // when there are any. --frames N and --seconds S are what they say, whatever the script holds.)
        const auto lineLeft = [&] {
            return o.frames < 0 && o.seconds < 0.0 && !o.script.empty() && frame == frames && !countScript(script, next).unrun.empty();
        };
        for (; (frame < frames || lineLeft()) && !ended; ++frame)
        {
            const double now = static_cast<double>(frame) / kFrameRate;
            std::vector<const ScriptEvent*> after;      // what waits for this frame's audio and tick
            while (next < script.events.size() && script.events[next].time <= now + 1e-9)
            {
                const ScriptEvent& e = script.events[next++];
                switch (e.kind)
                {
                    case ScriptEvent::Kind::key:
                        controls.key(input::keyFromName(e.name), e.a != 0.0);   // (a known one: parseScript)
                        break;
                    case ScriptEvent::Kind::set:
                    {
                        const int i = params.findParam(e.name);
                        if (i < 0)
                            failures += failScriptLine(e, "no parameter '" + e.name + "'");
                        else
                            params.set(i, e.a);
                        break;
                    }
                    case ScriptEvent::Kind::pointer:
                    {
                        const auto x = static_cast<float>(e.a), y = static_cast<float>(e.b);
                        if (e.name == "move")
                            host.moveTo(x, y);
                        else if (e.name == "down")
                            host.press(x, y);
                        else if (e.name == "up")
                        {
                            host.moveTo(x, y);
                            host.release();
                        }
                        else
                            host.click(x, y);
                        break;
                    }
                    case ScriptEvent::Kind::wheel:
                        host.wheel(static_cast<float>(e.a), static_cast<float>(e.b), static_cast<float>(e.c));
                        break;
                    case ScriptEvent::Kind::open:
                        failures += openInScript(shown.document, e);
                        break;
                    case ScriptEvent::Kind::quality:
                        if (engine.sim != nullptr)
                            engine.sim->requestQuality(static_cast<int>(e.a));
                        else
                            failures += failScriptLine(e, "no simulator to change the quality of");
                        break;
                    case ScriptEvent::Kind::end:
                        ended = true;
                        break;
                    case ScriptEvent::Kind::windowKey:
                    case ScriptEvent::Kind::drop:
                    case ScriptEvent::Kind::windowClose:
                        failures += failScriptLine(e, std::string(verbOf(e)) + " is the window's (no window here)");
                        break;
                    default:
                        after.push_back(&e);
                        break;
                }
            }
            if (ended && after.empty())     // (the checks of the end's own frame are made, then the run ends)
                break;

            // the compile held back (--hold-compile): taken, and waited for, when its time comes
            if (holding && !engine.ready() && now + 1e-9 >= o.holdCompile)
            {
                engine.sim->holdCompile(false);
                if (!engine.sim->waitReady(600.0))
                    std::fprintf(stderr, "error: the engine's compile did not finish: %s\n", engine.sim->compileError().c_str());
            }
            engine.frame();
            if (shown.frame)
                shown.frame();
            // while the engine compiles: START does nothing, and the status line says so with the seconds (the run's)
            controls.driver().setStartEnabled(engine.ready());
            if (!engine.ready())
                controls.setStatus(compilingLine(now));
            else if (holding && frame > 0 && wasCompiling)
                controls.setStatus(engine.name + "   no audio device (rendering offline)");
            wasCompiling = !engine.ready();
            controls.tick(dt);

            // this frame's share of the audio, in blocks
            const long long until = std::llround(static_cast<double>(frame + 1) * static_cast<double>(o.rate) / kFrameRate);
            while (rendered < until)
            {
                const int n = static_cast<int>(std::min<long long>(until - rendered, o.block));
                player.process(left.data(), right.data(), n);
                whole.add(left.data(), right.data(), n);
                sincePeak.add(left.data(), right.data(), n);
                sinceRms.add(left.data(), right.data(), n);
                if (!o.wav.empty())
                    wroteAll = wav.write(left.data(), right.data(), n) && wroteAll;
                rendered += n;
            }

            engine.frame();             // the telemetry the Panel and the checks read is this frame's
            host.tick(1, dt);

            for (const ScriptEvent* e : after)
            {
                if (e->kind == ScriptEvent::Kind::shot)
                    shoot(files::pathOf(e->name));     // (a script's text is UTF-8)
                else if (e->kind == ScriptEvent::Kind::await)
                {
                    // (the window's: its clock is real time; here every frame is the same length, so a check's time is
                    // the engine's own: `expect`)
                    ++checks;
                    ++failures;
                    std::fprintf(stderr, "FAILED: script line %d: await is the window's; tee-headless takes expect\n", e->line);
                }
                else if (e->kind == ScriptEvent::Kind::print)
                    std::printf("t=%.2f state=%.0f rpm=%.0f gear=%.0f throttle=%.2f peak=%.4f\n", now,
                                hState >= 0 ? telemetry.value(hState) : 0.0, rpm(), hGear >= 0 ? telemetry.value(hGear) : 0.0,
                                hThrottle >= 0 ? telemetry.value(hThrottle) : 0.0, static_cast<double>(telemetry.outputPeak()));
                else if (e->kind == ScriptEvent::Kind::expect)
                {
                    double x = 0.0;
                    bool known = true;
                    if (e->name == "peak")
                    {
                        x = sincePeak.peak;
                        sincePeak = {};
                    }
                    else if (e->name == "rms")
                    {
                        x = sinceRms.rms();
                        sinceRms = {};
                    }
                    else if (e->name == "rpm")
                        x = rpm();
                    else if (e->name == "ready")
                        x = engine.ready() ? 1.0 : 0.0;
                    else if (e->name.rfind("sent ", 0) == 0)
                        known = engine.sim != nullptr && readSent(*engine.sim, e->name.substr(5), x);
                    else if (e->name.rfind("param ", 0) == 0)
                    {
                        const int i = params.findParam(e->name.substr(6));
                        known = i >= 0;
                        x = known ? params.get(i) : 0.0;
                    }
                    else
                    {
                        const int h = telemetry.findValue(e->name);
                        known = h >= 0;
                        x = known ? telemetry.value(h) : 0.0;
                    }
                    ++checks;
                    if (!known || !compare(x, e->op, e->a))
                    {
                        ++failures;
                        std::fprintf(stderr, "FAILED: script line %d at %.2f s: %s %s %g, and it is %s%g\n", e->line, now,
                                     e->name.c_str(), e->op.c_str(), e->a, known ? "" : "unknown: ", x);
                    }
                }
            }
        }

        if (!o.shot.empty() && o.workspace == "all" && shown.workspaces)
        {
            // each workspace in turn, a few frames each, pictured as <shot>-<id>.png
            const std::filesystem::path base(o.shot);
            const std::vector<std::string> ids = shown.workspaces();
            for (std::size_t i = 0; i < ids.size(); ++i)
            {
                shown.showWorkspace(static_cast<int>(i));
                for (int k = 0; k < 3; ++k)
                {
                    engine.frame();
                    host.tick(1, dt);
                }
                shoot(workspacePicture(base, ids[i]));
            }
            std::printf("workspaces: %zu pictured\n", ids.size());
        }
        else if (!o.shot.empty())
            shoot(o.shot);
        if (!o.wav.empty())
            wroteAll = wav.close() && wroteAll;
        if (const std::string stopped = engine.stopped();
            !stopped.empty() && !(o.expectFault && stopped.rfind("stopped: the engine faulted", 0) == 0))
        {
            std::fprintf(stderr, "error: the program was stopped: %s\n", stopped.c_str());
            ++failures;
        }
        if (!o.script.empty())
            failures += sayScriptDone(script, next, checks);
        // an engine the simulator found diverged (put at rest and restarted: HostStats::engineFaults) fails the run
        // unless it was expected (--expect-fault)
        const unsigned faults = engine.sim != nullptr ? engine.sim->hostStats().engineFaults : 0u;
        if (faults != 0 && !o.expectFault)
        {
            std::fprintf(stderr, "FAILED: the engine diverged and was restarted %u times (FLAG_FAULT)\n", faults);
            ++failures;
        }
        // one the host's guard caught and restarted is no stop (SimAdapter::why), and fails the run too
        if (const unsigned trips = engine.sim != nullptr ? engine.sim->hostStats().guardTrips : 0u; trips != 0)
        {
            std::fprintf(stderr, "FAILED: the engine faulted and was restarted %u times: %s\n", trips,
                         engine.sim->host().stopReason().c_str());
            ++failures;
        }
        if (!whole.finite)
        {
            std::fprintf(stderr, "FAILED: the output held a sample that is not finite\n");
            ++failures;
        }

        std::printf("tee-offline: %s frames=%d seconds=%.3f rate=%d block=%d peak=%.5f rms=%.5f checks=%d failed=%d shots=%d"
                    " compile=%.2fs faults=%u inner=%.0f%s%s\n",
                    failures == 0 && wroteAll ? "ok" : "FAILED", frame, static_cast<double>(rendered) / o.rate, o.rate, o.block,
                    whole.peak, whole.rms(), checks, failures, shots, engine.compileSeconds, faults,
                    engine.sim != nullptr ? engine.sim->innerRate() : 0.0, o.wav.empty() ? "" : " wav=",
                    o.wav.c_str());
        return failures == 0 && wroteAll ? 0 : 1;
    }
}
