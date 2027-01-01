// app/Offline.h: the application with no window and no audio device: the same Player, Controls and Panel, run on a
// simulated clock of 60 frames a second. Each frame it does what the script says is due, advances the controls,
// renders that frame's share of the audio (to a WAV file when asked), ticks the Panel, and takes the pictures that are
// due with FunkGui's software rasteriser. Nothing in it depends on how fast the machine is, so the same script gives
// the same audio and the same pictures every time. tee-headless is this; the window's --seconds is too.
#pragma once

#include "Options.h"

#include "input/g29/G29Input.h"
#include "tee/app/Sources.h"

#include <funkgui/panel/Panel.h>

#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace tee { struct LoadNote; class Sim; }

namespace tee::input
{
    class Controls;
}

namespace tee::files
{
    class BuildFile;
    class BuildLibrary;
}

namespace tee::ui
{
    struct DynoTrace;
}

namespace tee::assistant
{
    class Session;
}

namespace tee::app
{
    // Runs it. 0: done, and every check of the script held. 1: a check failed, or a file could not be written. 2: the
    // options or the script could not be read, or the program did not compile (without --keep-going).
    int runOffline(const Options&);
    // The options tee-headless (runOffline) makes its panel with: `o` with no audio device (noAudio), so its bakes are
    // not lowered (CalibrationBakeOptions::lowered). A function so that a case can hold it.
    Options offlinePanelOptions(const Options& o);

    // The status line while the engine's machine code is being made: "compiling the engine: 3 s".
    std::string compilingLine(double seconds);
    // The words of an engine its faults stopped, for a line of any room: the host's own, the same without the last fault's
    // reason, and the shortest; each ends with "press start". Of one with no instance to run (a build with checks:
    // SimAdapter::why's other words) START, an edit and another build start nothing: each ends "restart the application".
    std::vector<std::string> stopForms(const std::string& reason);

    // The versions, a line each: the application, FMinus and FunkGui.
    void printVersions();

    // The Panel for this run, and what it needs kept alive beside it.
    //   the simulator (--engine sim), in a build with the interface's frame: tee::ui::AppFrame over the engine's
    //     tee::Build (a BuildDoc, the user's Units, the garage's builds), its Scope and its dyno (U1's
    //     SimScope and ServiceDyno, ui/app/host/HostSources.h), opened on --workspace and at --size;
    //   the reference: the interface's tee::ui::makeMainPanel (the reference's own panel);
    //   --panel plain, a program that did not start, or a build with no interface package: the shell's plain Panel.
    struct Shown
    {
        std::shared_ptr<void> keep;                 // the frame's document and units; destroyed after the Panel
        std::unique_ptr<funkgui::Panel> panel;
        // The units as the frame has them now, as the settings file keeps them; empty function: no frame.
        std::function<std::string()> unitChoices;
        // Once a frame, before the Panel ticks (the Scope's copy made stale); empty: nothing to do.
        std::function<void()> frame;
        // The bake's words as the status line says them while it works (ui::bakeLine of the frame's own bakeStatus: the
        // same LateBake); "" while it rests or has baked. Empty function: no frame. (A test reads it: QualityBakeTest.)
        std::function<std::string()> bakeWords;
        // The assistant's inbox drained on its own (the jobs its tools posted), for a window that does not tick
        // (minimised: app/AssistantWake.h), with the engine's frame before and after (the simulator adopted, a job's
        // change sent to it: X-066). Empty: no assistant.
        std::function<void()> drainAssistant;
        // A text field of the frame has the keyboard (AppFrame::keysToText, U1's: one rule down the focus chain, every
        // item that takes all keys while editing): no key drives the car meanwhile (app/WindowEvents.h). Empty: never.
        std::function<bool()> keysToText;
        // A control of the frame is being dragged with the pointer (AppFrame::dragOpen): a Shift pressed then is the
        // drag's, not the driver's (app/WindowEvents.h).
        std::function<bool()> dragOpen;
        // What the last load changed of its file's values, once a load, for the status bar and the console ("": nothing new
        // to say; docs/handoffs/fp-load-warnings.md), and what a save would lose, in words. Empty functions: no frame.
        std::function<std::string()> loadSaid;
        std::function<std::string(const std::vector<LoadNote>&)> cutWords;
        // A question of the application's own to the owner, through the frame's dialog (AppFrame::ask: the words for
        // yes and no, the future true for yes); a frame gone or none: answered no at once. Empty function: no frame.
        std::function<std::future<bool>(std::string question, std::string yes, std::string no)> ask;
        // The frame's dialog is busy now (its own question or the key dialog open): a question asked now would wait
        // behind it, unseen (AppFrame::ask queues). Empty function: no frame.
        std::function<bool()> askBusy;
        // The window lost the keyboard (focus lost, minimised, hidden): the Panel ends the holds its keys began (FG4's
        // keysLost: the frame, its pages and panes; the reference's panel). Empty: a Panel with no holds.
        std::function<void()> keysLost;
        // Waits up to `seconds` for the dyno's first predicted curve (a picture that should show it); false: none
        // came (`error`: the dyno's own words), or there is no dyno. Empty function: no frame.
        std::function<bool(double, std::string& error)> waitForDyno;
        // DYNO's predicted curve as it stands (a test's reading: GARAGE's card of the current build is this curve)
        std::function<const ui::DynoTrace&()> dynoPredicted;
        // The bakes are made below our audio and frame (CalibrationBakeOptions::lowered): true where an audio device
        // plays, false where there is none (tee-headless, --no-audio). A test's read. Empty function: no frame.
        std::function<bool()> bakeLowered;
        // The dyno is working on a curve (or preparing the program it makes them with: ECONOMY's full-rate one): a test's
        // read beside dynoPredicted. Empty function: no frame.
        std::function<bool()> dynoBusy;
        // dynoPredicted is the whole (refined) curve of the build as it is now, not its coarse first. Empty: no frame.
        std::function<bool()> dynoCurrent;
        // The program the dyno's curves are made on (its full-rate one); null until made. A test's read. Empty: no frame.
        std::function<std::shared_ptr<Sim>()> dynoProgram;
        // The dyno's revision (DynoSource::revision): it moves when its curve is made again. A test's read. Empty: no frame.
        std::function<std::uint64_t()> dynoRevision;
        // The frame's workspaces by id, and one shown (--workspace all: each pictured in turn). Empty: no frame.
        std::function<std::vector<std::string>()> workspaces;
        std::function<void(int)> showWorkspace;
        // The Panel of a workspace in a window of its own (ui::AppFrame::makeDetached: a second instance over the frame's
        // context; it must go before the frame). nullptr: no such workspace. Empty function: no frame.
        // `beforeTick`: run at the top of that Panel's every tick (DetachedWorkspace::setBeforeTick: the shell's frame's
        // work, app/Main.cpp's tickHook).
        std::function<std::unique_ptr<funkgui::Panel>(const std::string& id, std::function<void()> beforeTick)> makeDetached;
        // Not empty: what the options asked for could not be shown (a --workspace that is none, or with no frame);
        // the run stops with it.
        std::string problem;
        // The simulator's document on disk and the library of builds (null: not the simulator's frame). Owned by keep.
        // What only the window serves (a save dialog, the audio device), filled once the window exists. The frame's
        // FrameServices call these; tee-headless gives the frame none of them (a workspace then copies its text, the
        // settings page shows the status line).
        struct WindowHooks
        {
            std::function<bool(const std::string&, const std::string&, std::string&)> saveText;
            // The window's frames run now (app/Main.cpp, by FunkGui's rule: not minimised, not hidden unless asked;
            // an occluded window ticks); unset: they do. The frame's FrameServices::windowTicking reads it (the bake
            // does not advance while the window does not tick).
            std::function<bool()> windowTicking;
            // The window full screen or back, and whether it is (FrameServices::toggleFullScreen and fullScreen: F11
            // in the frame); app/Main.cpp wires them to funkgui::desktop::Window::setFullscreen.
            std::function<void()> toggleFullScreen;
            std::function<bool()> fullScreen;
            std::function<std::string()> audioInfo;
            std::function<void()> audioMenu;
            std::function<void(int)> qualityChosen;     // the QUALITY row's choice, for the settings file
            std::function<std::string()> tryFirst;      // the first build's notes while its TRY FIRST card is wanted
            std::function<void()> tryFirstDone;         // the card was closed: not again
            std::function<bool()> wheelOn;              // the racing wheel (input/g29/RacingWheel.h): read or not,
            std::function<void(bool)> setWheelOn;       // and what it says ("G29 read", "set the switch ... PS3")
            std::function<std::string()> wheelStatus;
            std::function<bool()> coldStart;            // the settings' coldStart (ENGINE START: from the next launch)
            std::function<void(bool)> setColdStart;
            std::function<int()> clutchMode;            // input::ClutchMode (0 shifter, 1 automatic, 2 yours), at once,
            std::function<void(int)> setClutchMode;     // for the frame's SETTINGS row (U1's, to come)
            std::function<std::string()> autoClutchSays;    // what it means for the gearbox loaded (Controls::clutchLine)
            std::function<void(bool)> desktopChosen;     // the CLAUDE DESKTOP switch took: the settings' allowClaudeDesktop
            // A workspace in a window of its own (card FG3; ui::FrameServices::detach and the three after it): opened
            // beside the main window, or raised when open; open now; closed; the main window raised.
            std::function<bool(const std::string&)> detach;
            std::function<bool(const std::string&)> detached;
            std::function<void(const std::string&)> bringBack;
            std::function<void()> showMain;
        };
        std::shared_ptr<WindowHooks> window;
        files::BuildFile* document = nullptr;
        files::BuildLibrary* library = nullptr;
        // The assistant over that document (assistant/include/tee/assistant/Session.h): its frame drained by `frame`
        // above; Claude Desktop's link off until the window turns it on (the settings' allowClaudeDesktop). Owned by
        // keep; null: not the simulator's frame.
        assistant::Session* assistant = nullptr;

        // Called just before the Panel goes (the assistant's questions stop reaching the frame). A Shown moved from
        // has none: the hook moves with the Panel. (std::function's own move leaves its source unspecified, and
        // macOS's libc++ keeps a small one: a moved-from Shown's destructor then cleared the live frame's asker, and
        // every load over unsaved work was answered no at once: the chain test's macOS red, tests/shell/app.) A
        // move-assignment over a Shown that has a Panel calls that Panel's hook first.
        class PanelGoing
        {
        public:
            PanelGoing() = default;
            template <class F, class = std::enable_if_t<!std::is_same_v<std::decay_t<F>, PanelGoing>>>
            PanelGoing(F&& f) : f_(std::forward<F>(f))
            {
            }
            PanelGoing(PanelGoing&& o) noexcept : f_(std::exchange(o.f_, nullptr)) {}
            PanelGoing& operator=(PanelGoing&& o) noexcept
            {
                if (this != &o)
                {
                    if (f_)
                        f_();
                    f_ = std::exchange(o.f_, nullptr);
                }
                return *this;
            }
            PanelGoing(const PanelGoing&) = delete;
            PanelGoing& operator=(const PanelGoing&) = delete;
            ~PanelGoing() = default;
            explicit operator bool() const noexcept { return static_cast<bool>(f_); }
            void operator()() const { f_(); }

        private:
            std::function<void()> f_;
        };

        Shown() = default;
        Shown(Shown&&) = default;
        Shown& operator=(Shown&&) = default;
        PanelGoing panelGoing;
        // The frame's editing hands for the wheel's edit buttons (input/g29/G29Input.h's EditCommand; `fine`: SHARE
        // held): AppFrame::edit, true when something took it. Empty where there is no frame (tee-headless's plain Panel).
        std::function<bool(input::g29::EditCommand, bool fine)> wheelEdit;
        ~Shown()                                    // the Panel first: it holds references into `keep`
        {
            if (panelGoing)
                panelGoing();
            panel.reset();
        }
    };
    struct Engine;
    // `controls` gives the Panel's services and takes the frame's mode and clutch; it outlives the Panel.
    // `window`: the window's run (it can serve a save dialog), not tee-headless's.
    Shown makePanel(const Options&, Engine&, input::Controls& controls, bool window = false);
}
