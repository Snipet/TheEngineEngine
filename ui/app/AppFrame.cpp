// ui/app/AppFrame.cpp: see AppFrame.h.
#include "app/AppFrame.h"

#include "app/Detached.h"

#include "app/Look.h"
#include "app/Placeholders.h"
#include "kit/inspect/FieldInspector.h"
#include "kit/inspect/Outline.h"
#include "kit/widgets/Tables.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Theme.h>
#include <funkgui/prefs/UiPreferences.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/ui/View.h>
#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <set>

#if __has_include("views/garage/Library.h")
#include "views/garage/Library.h"
#define TEE_UI_HAS_LIBRARY 1
#endif

namespace tee::ui
{
    namespace
    {
        constexpr double kPi = 3.14159265358979323846;
        constexpr double kToRpm = 30.0 / kPi;
        constexpr int kMaxTabs = 16;   // TUNE has eleven pages (J2's report, 25 Nov: past eight they had no tab)
        const std::string kNone;

        std::string firstLine(const std::string& s) { return s.substr(0, s.find('\n')); }

        // A quantity's unit as a stepped parameter: its units' index (the units page's steppers).
        class UnitPort final : public funkgui::ParamPort
        {
        public:
            UnitPort(Units& units, Quantity q) : units_(units), q_(q), id_(std::string("units.") + nameOf(q)) {}
            float value01() const override { return static_cast<float>(units_.chosen(q_)) / static_cast<float>(steps()); }
            float default01() const override { return 0.0f; }
            int numSteps() const override { return steps(); }
            void beginGesture() override {}
            void setValue01(float v) override
            {
                units_.choose(q_, static_cast<int>(std::lround(std::clamp(v, 0.0f, 1.0f) * static_cast<float>(steps()))));
            }
            void endGesture() override {}
            const char* id() const override { return id_.c_str(); }
            void* native() const override { return nullptr; }
            std::string text(float v) const
            {
                const auto i = static_cast<std::size_t>(std::lround(v * static_cast<float>(steps())));
                return unitsOf(q_)[std::min(i, unitsOf(q_).size() - 1)].name;
            }

        private:
            int steps() const { return std::max(1, static_cast<int>(unitsOf(q_).size()) - 1); }
            Units& units_;
            Quantity q_;
            std::string id_;
        };

        // Every field whose path is `prefix` or inside it, not hidden, in the document's order.
        std::vector<int> fieldsUnder(const FieldDoc& doc, const std::string& prefix)
        {
            std::vector<int> out;
            for (int i = 0; i < doc.count(); ++i)
            {
                const FieldInfo& f = doc.info(i);
                if (f.hidden || f.path.size() < prefix.size() || f.path.compare(0, prefix.size(), prefix) != 0)
                    continue;
                if (f.path.size() == prefix.size() || f.path[prefix.size()] == '.' || f.path[prefix.size()] == '[')
                    out.push_back(i);
            }
            return out;
        }

        const char* const kModes[3] = { "BENCH", "DYNO", "DRIVE" };

        // The rail's pictograms, drawn over its buttons (an item of no input and no accessibility of its own: each
        // button says its workspace's name).
        class RailMarks final : public Widget
        {
        public:
            RailMarks(uint32_t id, std::function<void(funkgui::Canvas&, const look::Palette&)> paint, std::function<uint64_t()> key)
                : Widget(id), paint_(std::move(paint)), key_(std::move(key))
            {
            }
            void draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const override { paint_(c, look::Palette::of(th)); }
            bool focusable() const override { return false; }
            bool contains(funkgui::Point) const override { return false; }
            void accessibility(std::vector<funkgui::A11yItem>&) const override {}
            bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }
            uint64_t drawKey() const override { return key_(); }

        protected:
            const char* kind() const override { return "rail marks"; }

        private:
            std::function<void(funkgui::Canvas&, const look::Palette&)> paint_;
            std::function<uint64_t()> key_;
        };

        funkgui::Col pedalThrottle(const look::Palette& p) { return p.value; }
        funkgui::Col pedalBrake(const look::Palette& p) { return p.hotter; }
        funkgui::Col pedalClutch(const look::Palette& p) { return p.text; }
    }

    std::vector<WorkspaceSlot> defaultSlots()
    {
        return {
            { "garage", "GARAGE", "GAR", {},
              "Builds as cards: each with its name, a sentence, peak torque and power, a small power curve. Two builds side by "
              "side: their curves overlaid and the fields that differ. The build's notes; load, save, duplicate; the engine, "
              "the car and the tune loadable apart.",
              "package U5", false },
            { "engine", "ENGINE", "ENG", { "engine", "fuel" },
              "The block from above, drawn from the layout: banks, cylinders numbered, the crank's pins; each cylinder lights "
              "as it fires, in its order, and the firing intervals as a ring. Beside it one cylinder in section: the piston "
              "on its rod and crank, both valves lifting by the real cam, the gas tinted by pressure. A pressure-volume loop.",
              "package U2", true },
            { "valves", "VALVES", "VLV", { "valve" },
              "The cam editor: both lifts against crank angle, the overlap shaded, handles to drag for centreline, duration "
              "and lift; the timing ring with each valve's open period round the cycle; the phasers' ranges as bands; the "
              "flow bench's curve.",
              "package U2", true },
            { "air", "AIR", "AIR", { "intake", "boost" },
              "The charge path as a row of parts, left to right, each with its live pressure and temperature: filter, "
              "compressor, intercooler, throttle, plenum, runners. The compressor's map with the operating point's trail, the "
              "surge line and the islands; the shaft's speed; the gate and the blow-off valve as they open.",
              "package U3", true },
            { "exhaust", "EXHAUST", "EXH", { "exhaust" },
              "The system as built: primaries into collectors into pipes, each element a shape; walls tinted by temperature; "
              "pulses travelling, live from the Scope; each radiating end marked. Click an element to select it.",
              "package U3", true },
            { "tune", "TUNE", "TUNE", { "ecu" },
              "The selected map as a heat map and a table, the live cell lit, the knock and lambda traces under it; slices "
              "through the map as plots.",
              "package U4", true },
            { "car", "CAR", "CAR", { "car" },
              "The car from the side: wheelbase, centre of mass, the load on each axle, live; the driveline for the layout "
              "chosen; the tyre's grip curve with each wheel's live point; the gearing chart.",
              "package U4", true },
            { "dyno", "DYNO", "DYNO", { "env" },
              "The big plot: torque and power (and anything else from telemetry) against speed; runs listed, overlaid, "
              "named, exported; an engine or chassis run started and watched as it draws.",
              "package U4", false },
            { "drive", "DRIVE", "DRV", { "env" },
              "Round tachometer and speedometer, boost, lambda, temperatures; the car on its road; the strip's tree and the "
              "time slip; the wheels' slip as bars.",
              "package U1", false },
            { "listen", "LISTEN", "LSN", { "sound" },
              "Where the car is heard from: the car from above with every source as a dot sized by its level, and a "
              "listener to drag; the cameras, the places, the cabin; the loudness and the limiter.",
              "package U5", true },
            { "scope", "SCOPE", "SCP", {},
              "Cylinder pressure against crank angle and against volume; the ports' pressures; the output's wave; a "
              "spectrum, and a spectrum against engine speed where the firing orders stand as lines.",
              "package U5", true },
        };
    }

    // ---- making it --------------------------------------------------------------------------------------------------
    AppFrame::AppFrame(FieldDoc& doc, Units& units, TelemetrySource& telemetry, FrameServices services, DynoSource* dyno,
                       ScopeSource* scope, std::vector<WorkspaceSlot> slots, int width, int height)
        : Board(width, height, kMinW, kMinH), doc_(doc), units_(units), telemetry_(telemetry), services_(std::move(services)),
          slots_(std::move(slots))
    {
        if (dyno == nullptr)
            ownDyno_ = std::make_unique<NoDyno>();
        if (scope == nullptr)
            ownScope_ = std::make_unique<NoScope>();
        dyno_ = dyno != nullptr ? dyno : ownDyno_.get();
        scope_ = scope != nullptr ? scope : ownScope_.get();
        ctx_ = std::make_unique<WorkspaceContext>(WorkspaceContext{ doc_, telemetry_, *scope_, *dyno_, units_, selection_,
                                                                    services_.app, &services_ });
        ctx_->ask = [this](std::string q, std::string yes, std::string no) {
            return ask(std::move(q), std::move(yes), std::move(no));   // a workspace's question (GARAGE's load)
        };
        panes_ = std::make_unique<Panes>(this->width(), this->height());

        // The top bar.
        name_ = &make<Label>([this] {
            std::string n = services_.buildName ? services_.buildName() : std::string("Untitled");
            return services_.unsaved && services_.unsaved() ? n + " *" : n;
        }, funkgui::TextStyle{ 15.0f, 0.6f, 0.06f, false }, Label::Ink::value);
        sentence_ = &make<Label>([this] { return engineSentence(); }, kWidgetText, Label::Ink::text);
        // The status line, cut at whole fields ("   " apart) then whole words to its room: never part of a word.
        status_ = &make<Label>([this] {
            if (!loadSaid_.empty())
                return loadSaidLines(status_ != nullptr ? status_->bounds().w : 0.0f).first;
            // The calibration's bake first while it works (the lead's ruling: a person on any workspace knows something
            // is happening), then the application's line.
            std::string line = services_.app.status ? firstLine(services_.app.status()) : std::string();
            if (const std::string bake = bakeReasonBelow_ ? bakeWords().substr(0, bakeWords().find("   ")) : bakeWords(); !bake.empty())
                line = line.empty() ? bake : bake + "   " + line;
            else if (const BakeStatus b = bakeStatus();
                     (b.phase == BakeStatus::Phase::baked || b.phase == BakeStatus::Phase::checked) && settled())
                line = line.empty() ? std::string("Settled") : "Settled   " + line;   // a mark to wait on (waitingOn)
            const float room = status_ != nullptr ? status_->bounds().w : 0.0f;
            const auto fits = [&](const std::string& t) {
                return funkgui::text::width(funkgui::FontService::get().atlas(), t.c_str(), kWidgetSmall) <= room;
            };
            while (!line.empty() && !fits(line))
            {
                std::size_t cut = line.rfind("   ");
                if (cut == std::string::npos)   // (the bake's doing: a shorter form of it, its count never without the total)
                    if (const std::vector<std::string> forms = bakeDoingForms(bakeStatus()); !forms.empty() && line == forms.front())
                        if (const auto form = std::find_if(forms.begin(), forms.end(), fits); form != forms.end())
                            return *form;
                if (cut == std::string::npos)
                    cut = line.rfind(' ');
                line = cut == std::string::npos ? std::string() : line.substr(0, line.find_last_not_of(' ', cut) + 1);
            }
            return line;
        }, kWidgetSmall, Label::Ink::label, funkgui::Align::right);
        // Under it, while the bake runs with the engine on the tables from before an edit (card C's option 1): which,
        // in the label's ink (information, not a warning), cut at whole words to its room.
        staleLine_ = &make<Label>([this] {
            if (!loadSaid_.empty())
                return loadSaidLines(staleLine_ != nullptr ? staleLine_->bounds().w : 0.0f).second;
            std::string line = bakeStaleLine(bakeStatus());
            if (bakeReasonBelow_)
                for (const std::string& form : bakeReasonForms(bakeStatus()))
                {
                    line = form;
                    if (funkgui::text::width(funkgui::FontService::get().atlas(), form.c_str(), kWidgetSmall)
                        <= (staleLine_ != nullptr ? staleLine_->bounds().w : 0.0f))
                        break;
                }
            const float room = staleLine_ != nullptr ? staleLine_->bounds().w : 0.0f;
            while (!line.empty() && funkgui::text::width(funkgui::FontService::get().atlas(), line.c_str(), kWidgetSmall) > room)
            {
                const std::size_t cut = line.rfind(' ');
                line = cut == std::string::npos ? std::string() : line.substr(0, cut);
            }
            return line;
        }, kWidgetSmall, Label::Ink::label, funkgui::Align::right);
        // The load: the peak share of a core, its verdict and the dropouts; while the build does not fit, the sentence
        // and QUALITY one click away (it never switches by itself: Economy changes the sound, the owner's choice).
        load_ = &make<LoadMeter>(LoadSources{ services_.simLoadPeak, services_.simLoad, services_.loadFits, services_.dropouts });
        advice_ = &make<LoadAdvice>([this] { return services_.quality && services_.quality() == 1; });
        adviceButton_ = &make<Button>("Quality", [this] { showSettings(true); });
        // The output's peak: the bar on a scale of decibels (-60 to 0 dBFS), its number in dB.
        const auto peak = [this] {
            return std::clamp(services_.outputLevel ? services_.outputLevel() : telemetry_.outputPeak(), 0.0f, 1.0f);
        };
        level_ = &make<Bar>("Output", [peak] {
            const float p = peak();
            return p <= 0.001f ? 0.0f : std::clamp(1.0f + 20.0f * std::log10(p) / 60.0f, 0.0f, 1.0f);
        }, [peak] {
            const float p = peak();
            return p <= 0.001f ? std::string("-60 dB") : look::num(20.0 * std::log10(static_cast<double>(p)), "%.0f") + " dB";
        });
        // The listener's limiter: its gain reduction (tel.sound.limiter, dB), a small bar under the output's while it is
        // not zero, with the number.
        limiter_ = &make<Bar>("Limiter", [this] {
            const double db = ctx_->live.get("sound.limiter");
            return std::isfinite(db) ? static_cast<float>(std::clamp(std::fabs(db) / 12.0, 0.0, 1.0)) : 0.0f;
        }, [this] { return look::num(-std::fabs(ctx_->live.get("sound.limiter")), "%.1f") + " dB"; });
        unitsButton_ = &make<Button>("Settings", [this] {
            if (chatOpen_)
            {
                chatOpen_ = false;
                if (unitsPage_)
                {
                    makeInspector();
                    arrange();
                    return;
                }
            }
            showUnits(!unitsPage_);
        });
        unitsButton_->setLit([this] { return unitsPage_ && !chatOpen_; });
        chatButton_ = &make<Button>("Chat", [this] { openChat(!chatOpen_); });   // shown once a chat is mounted
        chatButton_->setLit([this] { return chatOpen_; });
        chatButton_->setPlace({}, false);
        undo_ = &make<Button>("Undo", [this] { undoRedo(false); });
        redo_ = &make<Button>("Redo", [this] { undoRedo(true); });

        makeWorkspaces();
        // The rail.
        for (int i = 0; i < workspaceCount(); ++i)
        {
            Button& b = make<Button>(slots_[static_cast<std::size_t>(i)].title, [this, i] { show(i); });
            b.setLit([this, i] { return shown_ == i; });
            b.setLeftRoom(24.0f);
            rail_.push_back(&b);
        }
        railMarks_ = &make<RailMarks>([this](funkgui::Canvas& c, const look::Palette& p) {
            if (railWidth() < kRailW)
                return;
            for (std::size_t i = 0; i < rail_.size(); ++i)
            {
                const funkgui::Rect r = rail_[i]->bounds();
                const std::string& id = slots_[i].id;
                const std::string_view plain = std::string_view(id).substr(id.rfind('-') == std::string::npos ? 0 : id.rfind('-') + 1);
                look::pictogram(c, plain, r.x + 15.0f, r.centreY(), 12.0f, shown_ == static_cast<int>(i) ? p.value : p.label);
            }
        }, [this] { return DrawKey{}.mix(shown_).mix(railWidth()).h; });
        railMarks_->setShown(true);
        // The inspector's header, tabs and units page; the ribbon.
        clear_ = &make<Button>("All", [this] { selection_.clear(); });
        for (int p = 0; p < kMaxTabs; ++p)
        {
            Button& b = make<Button>("", [this, p] { showInspectorPage(p); });
            b.setLit([this, p] { return page_ == p && !unitsPage_; });
            tabs_.push_back(&b);
        }
        for (int q = 1; q < kQuantities; ++q)
        {
            const auto qq = static_cast<Quantity>(q);
            if (unitsOf(qq).size() < 2)
                continue;
            auto port = std::make_unique<UnitPort>(units_, qq);
            UnitPort& u = *port;
            unitPorts_.push_back(std::move(port));
            unitSteppers_.push_back(&make<Stepper>(u, std::string(nameOf(qq)), [&u](float v) { return u.text(v); }));
        }
        audioLine_ = &make<Label>([this] {
            if (services_.audioInfo)
                return services_.audioInfo();
            return services_.app.status ? firstLine(services_.app.status()) : std::string("No audio device.");
        }, kWidgetText, Label::Ink::text);
        audioMenu_ = &make<Button>("Audio device...", [this] { if (services_.audioMenu) services_.audioMenu(); });
        // The theme: FunkGui's preference, which the window follows (as FunkGui's own theme cells write it).
        graphite_ = &make<Button>("Graphite", [] { funkgui::UiPreferences::get().setTheme(0); });
        paper_ = &make<Button>("Paper", [] { funkgui::UiPreferences::get().setTheme(1); });
        graphite_->setLit([this] { return host() != nullptr && host()->themeIndex() == 0; });
        paper_->setLit([this] { return host() != nullptr && host()->themeIndex() == 1; });
        // The simulator's quality: FULL or ECONOMY, through the services (none: FULL, and the buttons do nothing).
        const auto quality = [this] { return services_.quality ? services_.quality() : 0; };
        full_ = &make<Button>("Full", [this] { if (services_.setQuality) services_.setQuality(0); });
        economy_ = &make<Button>("Economy", [this] { if (services_.setQuality) services_.setQuality(1); });
        full_->setLit([quality] { return quality() == 0; });
        full_->setEnabled([this] { return static_cast<bool>(services_.setQuality); });
        economy_->setEnabled([this] { return static_cast<bool>(services_.setQuality); });
        economy_->setLit([quality] { return quality() == 1; });
        warmStart_ = &make<Button>("Warm", [this] { if (services_.setColdStart) services_.setColdStart(false); });
        coldStart_ = &make<Button>("Cold", [this] { if (services_.setColdStart) services_.setColdStart(true); });
        warmStart_->setLit([this] { return services_.coldStart && !services_.coldStart(); });
        coldStart_->setLit([this] { return services_.coldStart && services_.coldStart(); });
        wheelOff_ = &make<Button>("Off", [this] { if (services_.setWheelOn) services_.setWheelOn(false); });
        wheelOn_ = &make<Button>("On", [this] { if (services_.setWheelOn) services_.setWheelOn(true); });
        wheelOff_->setLit([this] { return services_.wheelOn && !services_.wheelOn(); });
        wheelOn_->setLit([this] { return services_.wheelOn && services_.wheelOn(); });
        // CLUTCH, three ways (card B's input::ClutchMode): with an H-shifter its clutch is yours (the default), or the
        // gearbox works it, or the clutch is yours whatever moves the lever.
        static const char* const kClutch[3] = { "Shifter's", "Automatic", "Yours" };
        for (int m = 0; m < 3; ++m)
        {
            clutch_[static_cast<std::size_t>(m)] = &make<Button>(kClutch[m], [this, m] { if (services_.setClutchMode) services_.setClutchMode(m); });
            clutch_[static_cast<std::size_t>(m)]->setLit([this, m] { return clutchLit() == m; });
        }
        desktopOff_ = &make<Button>("Deny", [this] { setDesktop(false); });
        desktopOn_ = &make<Button>("Allow", [this] { setDesktop(true); });
        desktopOff_->setLit([this] { return services_.desktopAllowed && !services_.desktopAllowed(); });
        desktopOn_->setLit([this] { return services_.desktopAllowed && services_.desktopAllowed(); });
        ribbon_ = &make<DynoRibbon>(*dyno_, units_);
        fold_ = &make<Button>("Fold", [this] { foldRibbon(!folded_); });
        makeCockpit();
        // The first launch's card, made last: over the stage, and the first to take a press there.
        tryFirst_ = &make<TryFirstCard>();
        tryFirstClose_ = &make<Button>("Close", [this] { closeTryFirst(); });
        // A workspace in its own window (FG3): its stage here is a line and two buttons.
        detachedLine_ = &make<Label>([this] { return std::string(current().title()) + " is open in its own window."; },
                                     funkgui::TextStyle{ 15.0f, 0.6f, 0.06f, false }, Label::Ink::text, funkgui::Align::centre);
        detachedShow_ = &make<Button>("Show", [this] { if (services_.detach) services_.detach(current().id()); });
        detachedBack_ = &make<Button>("Bring back", [this] { if (services_.bringBack) services_.bringBack(current().id()); });
        keyButton_ = &make<Button>("Key", [this] { openKeyDialog(); });   // the chat's header: its key dialog
        keyButton_->setPlace({}, false);
        // The card on the picture (over the stage), then the chat's place (mountChat fills it), then the key dialog
        // and the assistant's question over everything.
        cardItem_ = &make<FieldInspector>(doc_, units_, FieldInspector::Style::list);
        cardItem_->setOnMoved([this](int field, double was) { current().inspectorMoved(field, was); });
        card_ = std::make_unique<PartCard>(*cardItem_);
        {
            auto slot = std::make_unique<ChatSlot>();
            chatSlot_ = slot.get();
            add(std::move(slot));
            KeyDialog::Hooks h;
            h.save = [this](std::string typed, std::string& why) {
                if (!services_.saveKey)
                {
                    why = "this window cannot keep a key";
                    return false;
                }
                return services_.saveKey(std::move(typed), why);
            };
            h.mask = [this] { return services_.keyMask ? services_.keyMask() : std::string(); };
            h.remove = [this](std::string& why) {
                if (!services_.removeKey)
                {
                    why = "this window cannot remove a key";
                    return false;
                }
                return services_.removeKey(why);
            };
            h.clipboard = [this] { return host() != nullptr ? host()->clipboardText() : std::string(); };
            h.closed = [this] {
                arrange();
                setFocus(-1);
            };
            auto dialog = std::make_unique<KeyDialog>(nextId(), std::move(h));
            keyDialog_ = dialog.get();
            keyDialogIndex_ = add(std::move(dialog));
            auto asking = std::make_unique<AskDialog>(nextId());
            askDialog_ = asking.get();
            askIndex_ = add(std::move(asking));
        }
        writeHelp();

        unitsSeen_ = units_.revision();
        selectionSeen_ = selection_.revision();
        show(std::max(0, find("engine")));
    }

    // Hover help for the frame's own items (the owner's ask: help on hover everywhere); each line says what the thing
    // does or shows, nothing it does not.
    void AppFrame::writeHelp()
    {
        load_->setHelp("What the simulator takes of one CPU core, from its busiest moment in the last second. Past 70 % it "
                       "is tight and past 90 % the sound may drop out; Economy quality about halves it.");
        level_->setHelp("The output's loudest sample in the last moment, in decibels below full scale (0 dB).");
        limiter_->setHelp("How far the output limiter is turning the sound down, in decibels.");
        unitsButton_->setHelp("The settings: the audio device, the theme, the quality, how the engine starts, and the "
                              "units every number is shown in.");
        undo_->setHelp("Undoes the last change to the build (Cmd or Ctrl Z).");
        redo_->setHelp("Does again the change last undone (Cmd or Ctrl Y, or Shift Z).");
        adviceButton_->setHelp("Opens the settings, where QUALITY can be set to Economy.");
        clear_->setHelp("Clears the selection: the inspector shows the whole workspace's settings again.");
        audioMenu_->setHelp("Chooses the audio output device.");
        graphite_->setHelp("The dark theme.");
        paper_->setHelp("The light theme.");
        full_->setHelp("The engine computed at its full inner rate.");
        economy_->setHelp("The engine computed at half its inner rate: about half the CPU load, the highest octave lost.");
        warmStart_->setHelp("From the next launch the engine starts at its running temperature.");
        coldStart_->setHelp("From the next launch the engine starts cold, as after a night parked.");
        desktopOff_->setHelp("Claude Desktop cannot reach this app: it listens on nothing.");
        desktopOn_->setHelp("Lets Claude Desktop on this computer reach the build open here through a private link, and "
                            "change it. The status line says when it is connected and what it does.");
        clutch_[0]->setHelp("With an H-shifter, the clutch is yours: its pedal, or Left Shift. With the keys or paddles alone, "
                            "the gearbox works it.");
        clutch_[1]->setHelp("The gearbox works the clutch, whatever shifts: no clutch to work.");
        clutch_[2]->setHelp("The clutch is always yours, whatever moves the lever.");
        wheelOff_->setHelp("The steering wheel is not read.");
        wheelOn_->setHelp("Reads a connected Logitech G29: its wheel, its pedals and its paddles. The line under it says "
                          "what it is doing.");
        chatButton_->setHelp("Opens the chat with Claude in the inspector's column; again to close it.");
        keyButton_->setHelp("The Anthropic API key the chat uses: save, replace or remove it.");
        ribbon_->setHelp("The build's predicted torque and power, worked out again after each edit. The faint curves are "
                         "the build before the last edit.");
        fold_->setHelp("Folds the dyno strip to its title row and gives the inspector its room.");
        tryFirstClose_->setHelp("Closes this card for good.");
        detachedShow_->setHelp("Brings that window to the front.");
        detachedBack_->setHelp("Closes that window and shows the workspace here again.");
        for (std::size_t i = 0; i < rail_.size() && i < slots_.size(); ++i)
            rail_[i]->setHelp("Opens " + slots_[i].title + ".");
        static const char* const kPedalHelp[] = {
            "The throttle pedal as the keys or a controller press it. Drag it to hold it there with the mouse.",
            "The brake pedal as the keys or a controller press it. Drag it to hold it there with the mouse.",
            "The clutch pedal as the keys or a controller press it. Drag it to hold it there with the mouse.",
        };
        for (std::size_t i = 0; i < pedals_.size() && i < std::size(kPedalHelp); ++i)
            pedals_[i]->setHelp(kPedalHelp[i]);
    }

    BakeStatus AppFrame::bakeStatus() const
    {
        if (services_.bakeStatus)
            return services_.bakeStatus();
        return bakeStatusOf(services_.sparkMap ? services_.sparkMap() : std::string());
    }

    std::string AppFrame::ribbonStaleCaption() const
    {
        const BakeStatus b = bakeStatus();
        return b.stale() && !b.setAside && b.working() ? std::string("ON THE OLD TABLES UNTIL BAKED") : std::string();
    }

    std::string AppFrame::waitingOn() const
    {
        // The bake and the dyno's prediction are each made in the background, but asked for and taken in on the frame's
        // tick (ServiceBake::tick, ServiceDyno::tick): while the window does not tick neither finishes, and the words
        // say which waits, so one who reads them does not wait out a limit for nothing.
        const bool ticking = !services_.windowTicking || services_.windowTicking();
        const BakeStatus b = bakeStatus();
        std::string out;
        bool bake = true;
        if (b.working())
        {
            // why it was begun again, in each of its phases
            const std::string why = b.restartedBy.empty() ? std::string() : "restarted: " + b.restartedBy + " changed";
            const std::string apart = why.empty() ? std::string() : " (" + why + ")";
            out = b.phase == BakeStatus::Phase::resting    ? "the rest before the bake begins" + apart
                  : b.phase == BakeStatus::Phase::applying ? "the bake's tables being taken in" + apart
                                                           : "the bake (" + bakeState(b) + (why.empty() ? "" : ", " + why) + ")";
        }
        else if (dyno_->busy())
            out = "the dyno's prediction", bake = false;
        else if (!dyno_->predictedCurrent() && dyno_->error().empty())
            out = "the dyno's prediction of the last change", bake = false;
        if (!out.empty() && !ticking)
            out = bake ? "the window is minimised: the bake is asked for and taken in only while the window is shown, so it "
                         "does not finish until then (" + out + ")"
                       : "the window is minimised: the dyno's prediction is asked for and taken in only while the window is "
                         "shown, so it does not come until then (" + out + ")";
        return out;
    }

    std::string AppFrame::bakeWords() const
    {
        // The bake's state as the status line says it while the bake works or failed (BakeStatus.h's words); empty
        // otherwise.
        return bakeLine(bakeStatus());
    }

    void AppFrame::closeTryFirst()
    {
        if (tryFirstClosed_)
            return;
        tryFirstClosed_ = true;
        tryFirstNotes_.clear();
        if (services_.tryFirstDone)
            services_.tryFirstDone();
        arrange();
    }

    AppFrame::~AppFrame()
    {
        // A workspace in a window of its own lives on this frame's context (makeDetached), so its Panel must go first:
        // the application destroys its App (which owns that Panel) before the frame (app/Main.cpp declares `shown`
        // before `app`). Swapped, or a Panel kept past its frame, it would read a dead context: stopped here, loudly
        // (REV's finding 19c).
        if (*detachedAlive_ > 0)
        {
            std::fprintf(stderr, "AppFrame: destroyed while %d workspace(s) in a window of their own still use its context; "
                                 "their Panels must go first (docs/handoffs/fg3-detached.md)\n", *detachedAlive_);
            std::abort();
        }
        // A question not answered: no (nothing lost), so its asker does not wait out its limit.
        closing_ = true;
        if (askOpen())
            askDialog_->answer(false);
        {
            const std::lock_guard<std::mutex> lock(askMutex_);
            for (Question& q : asks_)
                q.answer->set_value(false);
            asks_.clear();
        }
        // The pages and workspaces go before the context and the sources they read.
        pages_.clear();
        workspaces_.clear();
    }

    void AppFrame::makeWorkspaces()
    {
        const std::vector<WorkspaceEntry>& registered = registeredWorkspaces();
        for (const WorkspaceSlot& s : slots_)
        {
            const auto it = std::find_if(registered.begin(), registered.end(), [&](const WorkspaceEntry& e) { return s.id == e.id; });
            std::unique_ptr<Workspace> ws;
            if (s.make != nullptr)
                ws = s.make(*ctx_);
            else if (it != registered.end())
                ws = it->make(*ctx_);
            placeholders_.push_back(ws == nullptr);
            if (ws == nullptr)
                ws = s.id.ends_with("garage") ? makePlaceholderGarage(*ctx_, s) : makePlaceholder(*ctx_, s);
            ws->resize(width(), height());
            workspaces_.push_back(std::move(ws));
        }
        // A workspace registered with an id that none of ui-design.md's ten has goes at the end of the rail (one of the
        // ten left out of `slots` on purpose, as a test's frame does, stays out).
        const std::vector<WorkspaceSlot> ten = defaultSlots();
        for (const WorkspaceEntry& e : registered)
            if (std::none_of(slots_.begin(), slots_.end(), [&](const WorkspaceSlot& s) { return s.id == e.id; })
                && std::none_of(ten.begin(), ten.end(), [&](const WorkspaceSlot& s) { return s.id == e.id; }))
            {
                std::unique_ptr<Workspace> ws = e.make(*ctx_);
                if (ws == nullptr)
                    continue;
                slots_.push_back({ e.id, ws->title(), ws->title(), ws->sections(), {}, {}, ws->ribbon() });
                placeholders_.push_back(false);
                ws->resize(width(), height());
                workspaces_.push_back(std::move(ws));
            }
        // The sections no workspace names go to ENGINE's inspector.
        std::set<std::string> claimed;
        for (const auto& ws : workspaces_)
        {
            const std::vector<std::string> names = ws->sections();
            claimed.insert(names.begin(), names.end());
        }
        for (const std::string& sec : tee::ui::sectionsOf(doc_))
            if (!claimed.count(sec) && !sectionFields(doc_, sec).empty())
                rest_.push_back(sec);
    }

    void AppFrame::makeCockpit()
    {
        start_ = &make<Button>("Start");
        start_->setOnHold([this](bool held) {
            controls_.startHeld = held;
            report();
        });
        start_->setEnabled([this] { return !services_.engineReady || services_.engineReady(); });
        start_->setLit([this] {
            const double s = ctx_->live.get(telemetry::kState);
            return s >= 0.5 && s < 2.5;
        });
        Button& mode = make<Button>("Bench", [this] {
            const int m = ((services_.mode ? services_.mode() : localMode_) + 1) % 3;
            localMode_ = m;
            if (services_.setMode)
                services_.setMode(m);
        });
        mode.setEnabled([this] { return !services_.engineReady || services_.engineReady(); });
        modes_.push_back(&mode);
        rpm_ = &make<RpmBar>([this] { return ctx_->live.get(telemetry::kSpeed) * kToRpm; },
                             [this] { return ctx_->live.get(telemetry::kRedline) * kToRpm; },
                             [this] { return (static_cast<long>(ctx_->live.get(telemetry::kFlags)) & 1) != 0; });
        rpm_->setSlip([this] {
            // The simulator's word for it (tel.car.clutchState): 3 is a clutch applied in full that has slipped for 0.3 s
            // and is not coming to hold. A pull-away and a shift's closing are 1, a converter is always 0: its clutchSlip is
            // the converter's.
            return ctx_->live.get("car.clutchState") == 3.0 ? ctx_->live.get("car.clutchSlip") * kToRpm : std::nan("");
        });
        const auto add = [this](const char* label, std::function<std::string()> n, std::function<std::string()> u,
                                funkgui::TextStyle st = look::kNumberM) -> Readout& {
            Readout& r = make<Readout>(label, std::move(n), std::move(u), st);
            readouts_.push_back(&r);
            return r;
        };
        add("Gear", [this] {
            const double g = ctx_->live.get(telemetry::kGear);
            if (!std::isfinite(g))
                return std::string("-");
            const long k = std::lround(g);
            return k < 0 ? std::string("R") : k == 0 ? std::string("N") : std::to_string(k);
        }, {}, look::kNumberL);
        add("Speed", [this] {
            const double v = ctx_->live.get(telemetry::kCarSpeed);
            return std::isfinite(v) ? units_.number(Quantity::speed, v, 0) : std::string("-");
        }, [this] { return std::string(units_.unit(Quantity::speed).name); });
        Readout& boost = add("Boost", [this] {
            const double v = ctx_->live.get(telemetry::kBoost);
            return std::isfinite(v) ? units_.number(Quantity::pressure, v) : std::string("-");
        }, [this] { return std::string(units_.unit(Quantity::pressure).name); });
        (void) boost;
        add("Lambda", [this] { return look::num(ctx_->live.lambda(), "%.2f"); }, {});
        Readout& coolant = add("Coolant", [this] {
            const double v = ctx_->live.get(telemetry::kCoolant);
            return std::isfinite(v) ? units_.number(Quantity::temperature, v, 0) : std::string("-");
        }, [this] { return std::string(units_.unit(Quantity::temperature).name); });
        coolant.setInk([this](const look::Palette& p) {
            const double v = ctx_->live.get(telemetry::kCoolant);
            return std::isfinite(v) && v > 383.15 ? p.warning : look::kClear;   // over 110 C, and the label says so
        });
        add("Oil", [this] {
            const double v = ctx_->live.get("engine.oilTemperature");
            return std::isfinite(v) ? units_.number(Quantity::temperature, v, 0) : std::string("-");
        }, [this] { return std::string(units_.unit(Quantity::temperature).name); });
        brake_ = &make<BrakeLamp>(*ctx_);
        start_->setHelp("Hold to turn the starter; let go once the engine runs.");
        modes_[0]->setHelp("Where the engine runs: BENCH, free with no load; DYNO, held against a dynamometer; DRIVE, in "
                           "the car. Click to change.");
        rpm_->setHelp("Engine speed in rpm. The hatched zone is past the redline; the shift lights count down to it. "
                      "An amber hatched stretch is what a slipping clutch loses.");
        brake_->setHelp("A heavy diesel's brakes: lit while each acts; the segments are the engine brake's stage.");
        static const char* const kReadoutHelp[] = {
            "The gear engaged (N neutral, R reverse).",
            "Road speed.",
            "The manifold's pressure over the air outside: boost above zero, vacuum below.",
            "Lambda: the exhaust's air-fuel ratio over the ideal. Above 1.00 lean, below rich.",
            "Coolant temperature. Past 110 C it says HOT.",
            "Oil temperature.",
        };
        for (std::size_t i = 0; i < readouts_.size() && i < std::size(kReadoutHelp); ++i)
            readouts_[i]->setHelp(kReadoutHelp[i]);
        // The pedals: they show the frame the application sent and, held, ask for their own.
        const auto sent = [this](float ControlsFrame::*m) {
            return [this, m] { return services_.app.controls ? services_.app.controls().*m : 0.0f; };
        };
        pedals_.push_back(&make<PedalBar>("Thr", sent(&ControlsFrame::throttle), [this](bool held, float v) {
            controls_.throttle = held ? v : -1.0f;
            report();
        }, &pedalThrottle));
        pedals_.push_back(&make<PedalBar>("Brk", sent(&ControlsFrame::brake), [this](bool held, float v) {
            controls_.brake = held ? v : -1.0f;
            report();
        }, &pedalBrake));
        pedals_.push_back(&make<PedalBar>("Clu", sent(&ControlsFrame::clutch), [this](bool held, float v) {
            controls_.clutch = held ? v : -1.0f;   // PanelControls::clutch (card B, 920397d)
            report();
            if (services_.clutch)                  // the earlier route, while a shell still serves it
                services_.clutch(held ? v : -1.0f);
        }, &pedalClutch));
    }

    void AppFrame::report()
    {
        if (services_.app.panelControls)
            services_.app.panelControls(controls_);
        dirty_ = true;
    }

    void AppFrame::attached()
    {
        panes_->attach(*host());
        for (auto& ws : workspaces_)
            ws->attach(*host());
        for (Page& p : pages_)
        {
            if (p.panel)
                p.panel->attach(*host());
            if (p.rows)   // Rows made before the host (the launch workspace's) need it too (J2's finding)
                p.rows->attach(*host());
        }
    }

    int AppFrame::find(std::string_view id) const
    {
        for (int i = 0; i < workspaceCount(); ++i)
            if (slots_[static_cast<std::size_t>(i)].id == id)
                return i;
        return -1;
    }

    bool AppFrame::placeholder(int i) const { return placeholders_[static_cast<std::size_t>(i)]; }

    // ---- a workspace in its own window (FG3) -------------------------------------------------------------------------
    std::unique_ptr<funkgui::Panel> AppFrame::makeDetached(const std::string& id, std::function<void()> beforeTick)
    {
        const int i = find(id);
        if (i < 0 || placeholder(i))
            return nullptr;
        const WorkspaceSlot& s = slot(i);
        std::unique_ptr<Workspace> ws;
        if (s.make != nullptr)
            ws = s.make(*ctx_);
        else
            for (const WorkspaceEntry& e : registeredWorkspaces())
                if (s.id == e.id)
                    ws = e.make(*ctx_);
        if (ws == nullptr)
            return nullptr;
        // the frame's own command keys (undo, redo, the search) pressed in that window: the frame does them; the
        // search is in this window, so it is raised first
        auto toFrame = [this](const funkgui::KeyEvent& e) {
            if ((e.ch == 'f' || e.ch == 'F') && services_.showMain)
                services_.showMain();
            return key(e);
        };
        auto panel = std::make_unique<DetachedWorkspace>(std::move(ws), std::move(toFrame), detachedAlive_);
        panel->setBeforeTick(std::move(beforeTick));
        return panel;
    }

    bool AppFrame::detachedShown() const
    {
        return services_.detached && shown_ >= 0 && shown_ < workspaceCount() && services_.detached(current().id());
    }

    funkgui::Rect AppFrame::detachedShowRect() const { return detachedShow_->shown() ? detachedShow_->bounds() : funkgui::Rect{}; }
    funkgui::Rect AppFrame::detachedBackRect() const { return detachedBack_->shown() ? detachedBack_->bounds() : funkgui::Rect{}; }

    void AppFrame::show(int i)
    {
        if (i < 0 || i >= workspaceCount())
            return;
        const bool changed = i != shown_ || pages_.empty();
        if (i != shown_)
        {
            tableFrom_ = tableField_ = -1;   // another workspace's pages
            card_->close();
            workspace(shown_).shownChanged(false);
            selection_.clear();
        }
        shown_ = i;
        detachedSeen_ = detachedShown();
        if (changed)
        {
            if (!detachedSeen_)
                workspace(i).shownChanged(true);
            unitsPage_ = false;
            makeInspector();
        }
        arrange();
    }

    std::vector<std::string> AppFrame::sectionsOf(int ws) const
    {
        std::vector<std::string> out = workspace(ws).sections();
        if (ws == homeWorkspace())
            out.insert(out.end(), rest_.begin(), rest_.end());
        return out;
    }

    int AppFrame::homeWorkspace() const { return find("engine") >= 0 ? find("engine") : 0; }

    // ---- the inspector ----------------------------------------------------------------------------------------------
    std::string AppFrame::textOf(const Page& page) const
    {
        if (!page.gui.empty())
            return page.gui;
        return page.own ? current().inspectorPage() : outline::text(doc_, page.outline);
    }

    void AppFrame::makePanel(const Page& page) const
    {
        const funkgui::Rect room = inspectorRect();
        GuiPanel::Options o;
        o.width = width();
        o.height = height();
        o.minWidth = kMinW;
        o.minHeight = kMinH;
        o.name = "app";
        o.dimAtDefault = false;   // a value is what a person reads, at its default or not
        o.tabWraps = false;       // Tab goes on from the page's last control to the frame's
        o.keyReleases = keyReleases();   // FG4: the window's host sends key releases
        o.insetLeft = static_cast<int>(room.x) + 4;
        o.insetTop = static_cast<int>(room.y) + 2;
        o.insetRight = std::max(0, width() - static_cast<int>(room.right()) + 4);
        o.insetBottom = std::max(0, height() - static_cast<int>(room.bottom()));
        o.widget = [this](const GuiNode& n, std::uint32_t id) { return fieldWidget(n, id, doc_, units_, telemetry_, [this](int f, double was) { current().inspectorMoved(f, was); }); };
        page.panel = std::make_unique<FieldPage>(doc_, units_, telemetry_, Sources{ { std::string(current().id()) + ".gui", textOf(page) } },
                                                 std::move(o));
        if (host() != nullptr)
            page.panel->attach(*host());
    }

    void AppFrame::makeInspector()
    {
        closeInspectorBursts();
        ++inspectorMade_;
        for (Page& p : pages_)
        {
            if (p.rows)
            {
                p.rows->pointerExit();
                p.rows->closeGestures();
            }
            if (p.panel)
            {
                p.panel->pointerExit();
                p.panel->closeGestures();
            }
        }
        // The panes stop pointing at the pages before they go.
        panes_->set({ { &current(), stageRect() } });
        pages_.clear();
        page_ = 0;
        const Workspace& ws = current();
        inspectorKeySeen_ = ws.inspectorKey();
        const std::string& sel = selection_.path();
        inspectorHead_ = sel.empty() ? std::string(ws.title()) : upper(sel);
        for (char& ch : inspectorHead_)
            if (ch == '.')
                ch = ' ';
        // A section's numbers, switches and menus on a page (or several), and each of its tables (a map, a curve) on a page
        // of its own: the inspector is narrow, and a table wants all of it. What the workspace says the build does not
        // read now (sectionOmits) has no row; the section's first page says so, an `absent` line each (J2's element).
        const auto add = [this](std::string title, Outline outline) {
            Page page;
            page.title = std::move(title);
            page.outline = std::move(outline);
            pages_.push_back(std::move(page));
        };
        const auto generated = [&](const std::vector<std::string>& secs) {
            for (const std::string& sec : secs)
            {
                std::vector<int> scalars, tables;
                const std::vector<std::string> omits = ws.sectionOmits(sec);
                Outline away;
                for (const int f : sectionFields(doc_, sec))
                    if (std::find(omits.begin(), omits.end(), doc_.info(f).path) == omits.end())
                        (doc_.info(f).table() ? tables : scalars).push_back(f);
                    else
                    {
                        // Its own reason (Workspace::omitReason), else the frame's words.
                        std::string why = ws.omitReason(sec, doc_.info(f).path);
                        if (why.empty())
                            why = "Not read by this build.";
                        away.push_back(outline::absent(doc_, doc_.info(f).path, why));
                    }
                const auto split = scalars.empty() ? std::vector<std::vector<int>>{} : splitPages(doc_, scalars, 60);
                const std::vector<std::string> notes = ws.sectionNotes(sec);
                for (std::size_t k = 0; k < split.size(); ++k)
                {
                    Outline entries;
                    if (k == 0)
                    {
                        const Outline head = ws.sectionHead(sec);
                        entries.insert(entries.end(), head.begin(), head.end());
                        for (const std::string& note : notes)
                            for (const std::string& line : outline::lines(note))
                                entries.push_back(outline::note(line));
                        entries.insert(entries.end(), away.begin(), away.end());
                    }
                    const Outline fields = outline::ofFields(doc_, split[k]);
                    entries.insert(entries.end(), fields.begin(), fields.end());
                    add(upper(sec) + (split.size() > 1 ? " " + std::to_string(k + 1) : std::string()),
                        outline::page(std::move(entries)));
                }
                for (const int f : tables)
                {
                    const FieldInfo& info = doc_.info(f);
                    add(upper(info.label.empty() ? info.path : info.label), outline::page(outline::ofFields(doc_, { f })));
                }
            }
        };
        if (!unitsPage_)
        {
            // A workspace's own page: its outline; one that gives text alone, the text, read back below.
            Outline own = ws.inspectorOutline();
            std::string text = own.empty() ? ws.inspectorPage() : std::string();
            if (!own.empty() || !text.empty())
            {
                add(inspectorHead_, std::move(own));
                pages_.back().own = true;
                pages_.back().gui = std::move(text);
                // The sections no workspace names (rest_) are ENGINE's: after its own page, as generated pages, so a page
                // of its own never takes them out of reach (U1, 29 Nov, for U2's ENGINE sidebar).
                if (sel.empty() && shown_ == homeWorkspace())
                    generated(rest_);
            }
            else
            {
                std::vector<int> fields = sel.empty() ? std::vector<int>{} : fieldsUnder(doc_, sel);
                if (!fields.empty())
                {
                    const auto split = splitPages(doc_, fields, 60);
                    for (std::size_t k = 0; k < split.size(); ++k)
                        add(split.size() > 1 ? std::to_string(k + 1) : inspectorHead_,
                            outline::page(outline::ofFields(doc_, split[k])));
                }
                else
                {
                    if (!sel.empty())
                        inspectorHead_ = ws.title();
                    generated(sectionsOf(shown_));
                }
            }
            // Nothing of the Spec here (GARAGE, DYNO, SCOPE): no pages, and the column says so (nothingLine). Not the
            // settings in their place: that fallback made SETTINGS unable to close them there (the owner's report, 29 Nov,
            // 4.7: "it stayed open across Garage and Dyno"; the lead's ruling 19:30).
        }
        if (unitsPage_)
        {
            pages_.clear();
            inspectorHead_ = "SETTINGS";
        }
        const funkgui::Rect room = inspectorRect();
        // Rows (J2's RowsPage) over every page that is not a table alone; a table inside a workspace's own page gets a
        // page of its own (the generated pages already give each table one), and the filter reaches every page. A page with
        // no rows (a table, or a note that there is nothing to set) is a FieldPage, made from .gui text.
        for (Page& page : pages_)
        {
            if (page.outline.empty())        // (a text alone: read back)
            {
                makePanel(page);
                page.outline = outlineOf(*page.panel, doc_);
            }
            page.rows = RowsPage::over(page.outline, doc_, units_, width(), height());
            if (!page.rows && !page.panel)
                makePanel(page);
        }
        const auto heldAlone = [this](int field) {
            for (const Page& p : pages_)
                if (!p.rows)
                {
                    const std::vector<int> fs = fieldsOf(p.outline);
                    if (std::find(fs.begin(), fs.end(), field) != fs.end())
                        return true;
                }
            return false;
        };
        std::vector<RowsPage::Table> missing;
        for (const Page& page : pages_)
            if (page.rows)
                for (const RowsPage::Table& t : page.rows->tables())
                    if (!t.fields.empty() && !heldAlone(t.fields.front())
                        && std::none_of(missing.begin(), missing.end(), [&t](const RowsPage::Table& m) { return m.fields == t.fields; }))
                        missing.push_back(t);
        for (const RowsPage::Table& t : missing)
        {
            add(upper(t.title), outline::page(outline::ofFields(doc_, t.fields)));
            makePanel(pages_.back());
        }
        std::vector<int> searchable;
        for (const Page& page : pages_)
            if (page.rows)
                searchable.insert(searchable.end(), page.rows->fields().begin(), page.rows->fields().end());
        // The fields a page leaves out in this state (J2's `absent`): every other page's search answers them too.
        for (Page& page : pages_)
            if (page.rows)
            {
                Outline others;
                for (const Page& o : pages_)
                    if (o.rows && &o != &page)
                        others.insert(others.end(), o.rows->absent().begin(), o.rows->absent().end());
                if (!others.empty())
                    page.rows->setAbsent(std::move(others));
            }
        for (Page& page : pages_)
            if (page.rows)
            {
                page.rows->setSearchable(searchable);
                page.rows->place(width(), height(), room);
                page.rows->setOnTable([this](const RowsPage::Table& t) { openTable(t); });
                page.rows->setOnAction([this](const std::string& id) { inspectorAction(id); });
                page.rows->setOnMoved([this](int field, double was) { current().inspectorMoved(field, was); });
                if (host() != nullptr)
                    page.rows->attach(*host());
            }
        selectionSeen_ = selection_.revision();
        pagesFor_ = selection_.path();
        setPanes();
        bump();
        dirty_ = true;
    }

    namespace
    {
        // The keyboard's focus followed down from a Panel: the item holding it takes every key (a text field typing, a
        // dialog open), or the Panel the keys go on to does. The frame's one rule (keysToText). `viewsOnly`: true only
        // where the chain ends in a funkgui::ui::View's text field (AppFrame::key: its own undo).
        bool keysToTextIn(const funkgui::Panel* p, int depth = 0, bool viewsOnly = false)
        {
            if (p == nullptr || depth > 16)
                return false;
            if (const auto* board = dynamic_cast<const Board*>(p))
            {
                // A text entry that is not shown does not hold the keys (the lead's sweep, 30 Nov): the closed chat's
                // line was the first case; AppFrame::key lets go of it before any key.
                if (board->focus() >= 0 && board->item(board->focus()).takesAllKeys() && board->item(board->focus()).shown())
                    return !viewsOnly;
                return keysToTextIn(board->innerPanel(), depth + 1, viewsOnly);
            }
            if (const auto* page = dynamic_cast<const GuiPanel*>(p))
                return !viewsOnly && page->focus() >= 0 && page->focus() < static_cast<int>(page->items().size())
                       && page->items()[static_cast<std::size_t>(page->focus())]->takesAllKeys();
            if (const auto* panes = dynamic_cast<const Panes*>(p))
                return keysToTextIn(panes->keysPane(), depth + 1, viewsOnly);
            // UI-P1: a View hosted as a workspace (ui/app/ViewWorkspace.h) while its focused element is a text field
            // (funkgui::ui::textInput, textArea): the driver's keys leave the letters alone (proposal 3.3, gap 1).
            if (const auto* view = dynamic_cast<const funkgui::ui::View*>(p))
                return view->wantsTextInput();
            return false;
        }
    }

    namespace
    {
        void pressAt(AppFrame& f, float x, float y)
        {
            funkgui::PointerEvent e;
            e.x = x;
            e.y = y;
            f.pointerMove(e);
            f.pointerDown(e);
            f.pointerUp(e);
        }
    }

    const char* AppFrame::openedWords(Opened o)
    {
        switch (o)
        {
            case Opened::typing: return "typing";
            case Opened::none: return "no such entry on the page shown";
            case Opened::outOfView: return "its row is not in view and the wheel did not bring it";
            case Opened::notTyping: return "pressed, but the keyboard is not with a text field";
        }
        return "?";
    }

    AppFrame::Opened AppFrame::openTextEntry(const std::string& title)
    {
        std::vector<funkgui::A11yItem> items;
        accessibility(items);
        for (const funkgui::A11yItem& it : items)
            if (it.title == title && it.role == funkgui::a11yrole::editableText && !it.bounds.isEmpty())
            {
                pressAt(*this, it.bounds.centreX(), it.bounds.centreY());
                return keysToText() ? Opened::typing : Opened::notTyping;
            }
        return Opened::none;
    }

    AppFrame::Opened AppFrame::openInspectorValue(const std::string& path)
    {
        RowsPage* rows = inspectorRows();
        const int f = doc_.find(path);
        funkgui::Rect row, value;
        if (rows == nullptr || f < 0
            || std::find(rows->fields().begin(), rows->fields().end(), f) == rows->fields().end())
            return Opened::none;
        // Its row into view as a person brings it: the wheel over the inspector, a notch at a time, the rows' own ease
        // let settle between notches (they draw where the eased scroll is).
        // In view: wholly in the rows' own area, under the pinned search, count and heading (FieldInspector::viewRect),
        // never merely in the inspector's rectangle (U2, 10 Dec: a box there under the search band took the press).
        const funkgui::Rect room = inspectorRect();
        const auto whole = [&] {
            const funkgui::Rect view = rows->rows().viewRect();
            return rows->rows().fieldRect(f, row, value) && value.y >= view.y && value.bottom() <= view.bottom();
        };
        // A trackpad's small steps (smooth): a mouse notch moves a short page by most of itself, and would step over a
        // view the pinned band has made shorter.
        for (int notch = 0; notch < 800 && !whole(); ++notch)
        {
            rows->rows().fieldRect(f, row, value);
            funkgui::WheelEvent w;
            w.x = room.centreX();
            w.y = room.centreY();
            w.dy = row.y < rows->rows().viewRect().y ? 0.05f : -0.05f;   // positive: wheel up, the page down to what is above
            w.smooth = true;
            const float before = rows->rows().scroll();
            wheel(w);
            rows->tick(1.0f);
            if (rows->rows().scroll() == before)
                break;   // at an end: it moves no further
        }
        if (!whole())
            return Opened::outOfView;
        pressAt(*this, value.centreX(), value.centreY());
        return keysToText() ? Opened::typing : Opened::notTyping;
    }

    AppFrame::Opened AppFrame::openInspectorSearch()
    {
        const RowsPage* rows = inspectorRows();
        if (rows == nullptr || rows->rows().filterRect().isEmpty())
            return Opened::none;
        const funkgui::Rect r = rows->rows().filterRect();
        pressAt(*this, r.centreX(), r.centreY());
        return keysToText() ? Opened::typing : Opened::notTyping;
    }

    std::string AppFrame::textEntryText(const std::string& title) const
    {
        std::vector<funkgui::A11yItem> items;
        accessibility(items);
        for (const funkgui::A11yItem& it : items)
            if (it.title == title && it.role == funkgui::a11yrole::editableText)
                return it.value;
        return {};
    }

    bool AppFrame::keysToText() const
    {
        if (askOpen() || keyDialogOpen())
            return true;
        return keysToTextIn(this);
    }

    AppFrame::Kept AppFrame::keepPage() const
    {
        // The list as it stands under the hand (its search, its folds, its place, its focus): the new one stands so again.
        Kept k;
        k.title = inspectorTitle(page_);
        k.page = page_;
        if (const RowsPage* rows = inspectorRows())
        {
            k.list = rows->rows().stand();
            // At its very top with no hand on it (the frame's pointer: the list is not told when it leaves; what is typed in has the
            // focus), it stands at its top again: what comes in above its rows is seen.
            k.list->atTop = rows->rows().scroll() <= 0.0f && !rows->rows().contentRect().contains(pointer_) && k.list->focus < 0 && !k.list->searching;
            k.focused = rows->focus() >= 0;
            k.keys = panes_->hasKeys(rows);
        }
        return k;
    }

    void AppFrame::givePage(const Kept& was)
    {
        int to = -1;
        for (int p = 0; p < inspectorPageCount() && to < 0; ++p)
            if (pages_[static_cast<std::size_t>(p)].title == was.title)
                to = p;
        if (to < 0)
            to = std::clamp(was.page, 0, std::max(0, inspectorPageCount() - 1));
        page_ = to;
        arrange();
        if (RowsPage* rows = inspectorRows(); rows != nullptr && was.list && inspectorTitle(page_) == was.title)
        {
            rows->standAs(*was.list, was.focused);
            if (was.keys)
                panes_->giveKeys(rows);
        }
    }

    void AppFrame::remakeInspectorKeepingPage()
    {
        const Kept was = keepPage();
        makeInspector();
        givePage(was);
    }

    void AppFrame::listWaits()
    {
        // The settings come, or go: no stepper is the wheel's until the pointer moves.
        if (const bool settings = unitsPage_ && !chatOpen_; std::exchange(settingsSeen_, settings) != settings)
            settingsUnder_ = nullptr;
        // (the settings and the chat cover the list: it comes again when they close)
        const std::pair<int, int> now{ inspectorMade_, unitsPage_ || chatOpen_ ? -1 : page_ };
        if (std::exchange(listSeen_, now) == now)
            return;
        if (RowsPage* rows = inspectorRows(); rows != nullptr && now.second >= 0)
        {
            FieldInspector::Stand s = rows->rows().stand();   // as it stands, but for the wheel
            comesAgain(s);
            rows->standAs(s, false);
        }
    }

    void AppFrame::comesAgain(FieldInspector::Stand& list) const
    {
        list.pointer = pointer_;
        list.under = -1;
        list.swipeRest = 1.0f;               // (what is not shown is not ticked: its half second stood still meanwhile)
    }

    bool AppFrame::inspectorAction(const std::string& id)
    {
        if (unitsPage_ || chatOpen_ || askOpen() || keyDialogOpen())
            return false;
        // One gesture around the workspace's writes: one step of undo for all it writes (none for none). Gestures nest,
        // so a workspace that opens its own is the same step.
        doc_.beginGesture();
        const bool done = current().inspectorAction(id);
        doc_.endGesture();
        // Not now: the press comes from inside the page's own handlers, which must not see it go (J2's seam, 29 Nov).
        actionRemake_ = true;
        actionFocus_ = keysLast_ ? id : std::string();
        dirty_ = true;
        return done;
    }

    std::string AppFrame::nothingLine() const
    {
        if (unitsPage_ || chatOpen_ || !pages_.empty())
            return {};
        return "Nothing to set here: SETTINGS opens the app's settings.";
    }

    bool AppFrame::giveInspectorKeys()
    {
        funkgui::Panel* pane = inspectorPane();
        return pane != nullptr && panes_->giveKeys(pane);
    }

    const std::string& AppFrame::inspectorTitle(int p) const
    {
        return p >= 0 && p < inspectorPageCount() ? pages_[static_cast<std::size_t>(p)].title : kNone;
    }

    FieldPage* AppFrame::inspector() const
    {
        if (page_ < 0 || page_ >= inspectorPageCount())
            return nullptr;
        const Page& page = pages_[static_cast<std::size_t>(page_)];
        if (!page.panel)                     // under rows: a test asks (nothing of the frame's does)
            makePanel(page);
        return page.panel.get();
    }

    RowsPage* AppFrame::inspectorRows() const
    {
        return page_ >= 0 && page_ < inspectorPageCount() ? pages_[static_cast<std::size_t>(page_)].rows.get() : nullptr;
    }

    funkgui::Rect AppFrame::inspectorValueRect(const std::string& path) const
    {
        if (const RowsPage* rows = inspectorRows())
        {
            // Wholly in the rows' own area (under the pinned search, count and heading), or none: a box under the band
            // takes no press.
            funkgui::Rect row, value;
            const int f = doc_.find(path);
            const funkgui::Rect view = rows->rows().viewRect();
            return f >= 0 && rows->rows().fieldRect(f, row, value) && value.y >= view.y && value.bottom() <= view.bottom()
                       ? value
                       : funkgui::Rect{};
        }
        if (FieldPage* page = inspector())
            return page->controlRect(path);
        return {};
    }

    funkgui::Panel* AppFrame::inspectorPane() const
    {
        if (RowsPage* rows = inspectorRows())
            return rows;
        return inspector();
    }

    void AppFrame::openTable(const RowsPage::Table& t)
    {
        if (t.fields.empty())
            return;
        for (int p = 0; p < inspectorPageCount(); ++p)
        {
            const Page& page = pages_[static_cast<std::size_t>(p)];
            if (page.rows)
                continue;
            const std::vector<int> fs = fieldsOf(page.outline);
            if (std::find(fs.begin(), fs.end(), t.fields.front()) != fs.end())
            {
                const int from = page_;
                showInspectorPage(p);
                tableFrom_ = from;
                tableField_ = t.fields.front();
                if (auto* table = dynamic_cast<MapEdit*>(tableItem()))
                    table->focusFirstCell();   // a controller's first press lands on a cell
                return;
            }
        }
    }

    void AppFrame::showInspectorPage(int p)
    {
        if (p < 0 || p >= inspectorPageCount())
            return;
        if (p != page_)
            closeInspectorBursts();
        page_ = p;
        arrange();                // (the page left lets go: Panes::set())
    }

    std::string AppFrame::desktopLine() const
    {
        if (!services_.desktopAllowed || !services_.allowDesktop)
            return {};
        if (!desktopWhy_.empty())
            return "Not allowed: " + desktopWhy_;
        if (!services_.desktopAllowed())
            return "Off: the app listens on nothing.";
        // The status (Session::statusNote) without the heading's words: "connected, 3 changes", "working: set_fields".
        std::string status = services_.desktopStatus ? services_.desktopStatus() : std::string();
        if (status.rfind("Claude Desktop ", 0) == 0)
            status = status.substr(15);
        if (status.empty())
            return "Allowed";
        status[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(status[0])));
        return status;
    }

    std::string AppFrame::clutchLine() const
    {
        if (!services_.clutchMode || !services_.setClutchMode || !services_.autoClutchSays)
            return {};
        return services_.autoClutchSays();
    }

    int AppFrame::clutchLit() const
    {
        return services_.clutchMode ? services_.clutchMode() : -1;
    }

    std::string AppFrame::wheelLine() const
    {
        if (!services_.wheelOn || !services_.setWheelOn || !services_.wheelStatus)
            return {};
        const std::string status = services_.wheelStatus();
        if (!status.empty())
            return status;
        return services_.wheelOn() ? std::string("On: no wheel connected.") : std::string("Off: the wheel is not read.");
    }

    void AppFrame::setDesktop(bool on)
    {
        if (!services_.allowDesktop)
            return;
        std::string why;
        if (services_.allowDesktop(on, why))
            desktopWhy_.clear();
        else
            desktopWhy_ = why.empty() ? std::string(on ? "it could not be allowed" : "it could not be turned off") : why;
        dirty_ = true;
    }

    Widget& AppFrame::mountChat(std::unique_ptr<Widget> chat)
    {
        Widget& w = *chat;
        chat_ = &w;
        chat_->setPlace({}, false);
        chatSlot_->set(std::move(chat));
        arrange();
        return w;
    }

    std::future<bool> AppFrame::ask(std::string question, std::string yes, std::string no,
                                    std::shared_ptr<const std::atomic<bool>> withdrawn)
    {
        auto answer = std::make_shared<std::promise<bool>>();
        std::future<bool> f = answer->get_future();
        {
            const std::lock_guard<std::mutex> lock(askMutex_);
            asks_.push_back({ std::move(question), std::move(yes), std::move(no), std::move(answer), std::move(withdrawn) });
        }
        return f;
    }

    void AppFrame::nextQuestion()
    {
        // The open question withdrawn by its asker: closed as a no would close it, laid out once below (by the next
        // question opening, or by this close when none follows).
        bool withdrew = false;
        if (askOpen() && openWithdrawn_ && openWithdrawn_->load(std::memory_order_acquire))
        {
            withdrawing_ = true;
            askDialog_->answer(false);
            withdrawing_ = false;
            withdrew = true;
        }
        const auto settle = [&] {
            if (!withdrew)
                return;
            arrange();
            setFocus(-1);
            dirty_ = true;
        };
        if (askOpen() || keyDialogOpen())
        {
            settle();
            return;
        }
        // The next question not withdrawn; one withdrawn before its turn is never shown, its future answered no.
        Question q;
        bool have = false;
        {
            const std::lock_guard<std::mutex> lock(askMutex_);
            while (!asks_.empty() && !have)
            {
                Question front = std::move(asks_.front());
                asks_.pop_front();
                if (front.isWithdrawn())
                    front.answer->set_value(false);
                else
                {
                    q = std::move(front);
                    have = true;
                }
            }
        }
        if (!have)
        {
            settle();
            return;
        }
        openWithdrawn_ = q.withdrawn;
        askDialog_->open(std::move(q.text), std::move(q.yes), std::move(q.no), [this, answer = q.answer](bool yes) {
            answer->set_value(yes);
            openWithdrawn_.reset();
            if (closing_ || withdrawing_)
                return;
            arrange();
            setFocus(-1);
            dirty_ = true;
        });
        arrange();
        setFocus(askIndex_);
        dirty_ = true;
    }

    void AppFrame::openChat(bool on)
    {
        if (chat_ == nullptr || on == chatOpen_)
            return;
        closeInspectorBursts();   // (the page under the chat is not ticked: a burst on it would not rest until it closes)
        chatOpen_ = on;
        if (on)
            card_->close();
        // Closed while its line had the keyboard (B, 30 Nov): the hidden line holds no key (keysToText(), AppFrame::key:
        // what is not shown does not hold the keys). The page lets go as it stops being a pane (Panes::set()).
        setPanes();
        arrange();
        bump();
        dirty_ = true;
    }

    funkgui::Rect AppFrame::chatRect() const
    {
        if (!chatOpen_)
            return {};
        const funkgui::Rect s = stageRect();
        const float top = s.y + kHeadH + 2.0f;
        return { s.right() + 4.0f, top, static_cast<float>(width()) - s.right() - 8.0f, s.bottom() - top - 4.0f };
    }

    void AppFrame::openKeyDialog()
    {
        if (keyDialog_ == nullptr || chat_ == nullptr || askOpen())
            return;
        keyDialog_->open();
        arrange();
        setFocus(keyDialogIndex_);
        dirty_ = true;
    }

    void AppFrame::showUnits(bool on)
    {
        if (on)
        {
            settingsScroll_ = 0.0f;   // the settings open at their top
            chatOpen_ = false;
            card_->close();
        }
        if (on == unitsPage_)
        {
            arrange();
            return;
        }
        if (on)
            beforeSettings_ = keepPage();
        unitsPage_ = on;
        makeInspector();
        if (const std::optional<Kept> was = on ? std::nullopt : std::exchange(beforeSettings_, std::nullopt); was)
        {
            Kept k = *was;
            if (k.list)
            {
                // The list comes anew under the pointer: its wheel waits. What was being typed was left when the settings opened.
                comesAgain(*k.list);
                k.list->typed = -1;
                k.list->searching = false;
            }
            givePage(k);
        }
        else
            arrange();
    }

    void AppFrame::foldRibbon(bool folded)
    {
        folded_ = folded;
        arrange();
    }

    void AppFrame::setPanes()
    {
        // (a workspace in its own window is not a pane here: its card is the frame's own items)
        std::vector<Panes::Pane> panes;
        if (!detachedShown())
            panes.push_back({ &current(), current().stage().isEmpty() ? stageRect() : current().stage() });
        if (funkgui::Panel* pane = inspectorPane(); pane != nullptr && !chatOpen_)
            panes.push_back({ pane, inspectorRect() });
        panes_->set(std::move(panes));
    }

    // ---- where things are -------------------------------------------------------------------------------------------
    float AppFrame::railWidth() const noexcept { return width() >= 1280 ? kRailW : kRailNarrowW; }

    funkgui::Rect AppFrame::railRect(int i) const
    {
        const float w = railWidth();
        return { 8.0f, kTopH + 12.0f + 38.0f * static_cast<float>(i), w - 16.0f, 30.0f };
    }

    funkgui::Rect AppFrame::cockpitRect() const
    {
        return { 0.0f, static_cast<float>(height()) - kCockpitH, static_cast<float>(width()), kCockpitH };
    }

    funkgui::Rect AppFrame::stageFor(int w, int h)
    {
        w = std::max(w, kMinW);
        h = std::max(h, kMinH);
        const float x = w >= 1280 ? kRailW : kRailNarrowW, inspector = w >= 1400 ? kInspectorW + 20.0f : kInspectorW;
        return { x, kTopH, std::max(100.0f, static_cast<float>(w) - x - inspector), static_cast<float>(h) - kTopH - kCockpitH };
    }

    funkgui::Rect AppFrame::stageRect() const { return stageFor(width(), height()); }

    void AppFrame::setLibrary(garage::Library* library) { ctx_->library = library; }

    funkgui::Rect AppFrame::ribbonRect() const
    {
        if (!current().ribbon() || unitsPage_ || chatOpen_)   // the settings or the chat take the whole column
            return {};
        const funkgui::Rect s = stageRect();
        const float h = folded_ ? kRibbonFoldedH : kRibbonH;
        return { s.right(), s.bottom() - h, static_cast<float>(width()) - s.right(), h };
    }

    int AppFrame::railFocus() const
    {
        for (std::size_t i = 0; i < rail_.size(); ++i)
            if (focus() >= 0 && &const_cast<AppFrame*>(this)->item(focus()) == rail_[i])
                return static_cast<int>(i);
        return -1;
    }

    int AppFrame::tabRows() const noexcept
    {
        const int n = unitsPage_ || chatOpen_ ? 0 : std::min(inspectorPageCount(), kMaxTabs);
        // More than three: rows of four at most, two at least, so each title has room (eleven: three rows).
        return n <= 1 ? 0 : n <= 3 ? 1 : std::max(2, (n + 3) / 4);
    }

    funkgui::Rect AppFrame::inspectorRect() const
    {
        const funkgui::Rect s = stageRect();
        const float top = s.y + kHeadH + 28.0f * static_cast<float>(tabRows()) + (tabRows() > 0 ? 2.0f : 0.0f);
        const funkgui::Rect rib = ribbonRect();
        const float bottom = rib.isEmpty() ? s.bottom() : rib.y;
        return { s.right(), top, static_cast<float>(width()) - s.right(), std::max(40.0f, bottom - top) };
    }

    funkgui::Rect AppFrame::inspectorTabRect(int p) const
    {
        const funkgui::Rect s = stageRect();
        const int n = std::min(inspectorPageCount(), kMaxTabs), rows = std::max(1, tabRows());
        const int perRow = (n + rows - 1) / rows, row = p / std::max(1, perRow), col = p % std::max(1, perRow);
        const float x0 = s.right() + 10.0f, w = (static_cast<float>(width()) - x0 - 10.0f) / static_cast<float>(std::max(1, perRow));
        return { x0 + w * static_cast<float>(col), s.y + kHeadH + 2.0f + 28.0f * static_cast<float>(row), w - 4.0f, 24.0f };
    }

    funkgui::Rect AppFrame::startRect() const
    {
        const funkgui::Rect c = cockpitRect();
        return { 12.0f, c.y + 20.0f, 76.0f, 40.0f };
    }

    funkgui::Rect AppFrame::pedalRect(int pedal) const
    {
        const funkgui::Rect c = cockpitRect();
        return { static_cast<float>(width()) - 12.0f - 34.0f * static_cast<float>(3 - pedal), c.y + 6.0f, 32.0f, kCockpitH - 10.0f };
    }

    void AppFrame::arrange()
    {
        const float w = static_cast<float>(width());
        const bool narrow = railWidth() < kRailW;
        panes_->resize(width(), height());
        // The hover help never lies over the inspector's header (the owner's report, 29 Nov, 4.4: a top-bar button's help
        // covered it for several steps): a help from above lands below it.
        {
            const funkgui::Rect s = stageRect();
            setHelpAvoid({ s.right(), s.y, w - s.right(), kHeadH });
        }
        // The rail.
        for (std::size_t i = 0; i < rail_.size(); ++i)
        {
            const WorkspaceSlot& s = slots_[i];
            rail_[i]->setTitle(narrow ? s.shortTitle : s.title);
            rail_[i]->setPlace(railRect(static_cast<int>(i)), true);
            rail_[i]->setLeftRoom(narrow ? 0.0f : 24.0f);   // narrow: the short words alone; wide: a pictogram and the word
        }
        railMarks_->setPlace({ 0.0f, kTopH, railWidth(), static_cast<float>(height()) - kTopH - kCockpitH }, true);
        // The top bar, from the right: redo, undo, units, the output's level, the load, the status line.
        float x = w - 12.0f;
        const auto right = [&](Item* it, float iw, float y, float h) {
            x -= iw;
            it->setPlace({ x, y, iw, h }, true);
            x -= 8.0f;
        };
        right(redo_, 62.0f, 9.0f, 30.0f);
        right(undo_, 62.0f, 9.0f, 30.0f);
        right(unitsButton_, 68.0f, 9.0f, 30.0f);
        if (chat_ != nullptr)
            right(chatButton_, 52.0f, 9.0f, 30.0f);
        else
            chatButton_->setPlace({}, false);
        x -= 8.0f;
        {
            const double db = ctx_->live.get("sound.limiter");
            const bool limiting = std::isfinite(db) && std::fabs(db) > 0.05;
            right(level_, 120.0f, 6.0f, limiting ? 26.0f : 36.0f);
            limiter_->setPlace({ x + 8.0f, 33.0f, 120.0f, 13.0f }, limiting);
        }
        x -= 18.0f;                                       // a clear gap: each label with its own number and bar
        right(load_, 150.0f, 5.0f, 40.0f);
        const float left = railWidth() + 16.0f;
        float statusW = 0.0f;
        bakeShown_ = !bakeWords().empty();
        staleShown_ = !bakeStaleLine(bakeStatus()).empty();
        bakeReason_ = bakeWords().find("   ") != std::string::npos;
        statusSpan_ = x - left;
        bakeReasonBelow_ = bakeReasonBelowNow(statusSpan_);
        saidShown_ = !loadSaid_.empty();
        if (load_->verdict() < 1 && !saidShown_)
        {
            // The build does not fit (tight or over): the sentence and QUALITY in the status line's place, the name and
            // the engine's sentence keep at least 170 px.
            x -= 6.0f;
            right(adviceButton_, 72.0f, 10.0f, 28.0f);
            statusW = std::clamp(x - left - 170.0f, 120.0f, 330.0f);
            advice_->setPlace({ x - statusW, 6.0f, statusW, 34.0f }, true);
            status_->setPlace({}, false);
            staleLine_->setPlace({}, false);
        }
        else
        {
            adviceButton_->setPlace({}, false);
            advice_->setPlace({}, false);
            statusW = std::clamp(x - left - 420.0f, 0.0f, 300.0f);
            if (bakeShown_)   // the bake's words have room at the smallest window (the name keeps 170 px)
                statusW = std::max(statusW, std::min(200.0f, x - left - 182.0f));
            // across an edit (old tables in play, or a reason after the count: card C's options 1 and 2), up to 420 px, the
            // name keeping 200
            if (staleShown_ || bakeReason_)
                statusW = std::max(statusW, std::min(420.0f, x - left - 200.0f));
            if (bakeReasonBelow_)   // on its own line: the longest field's name whole at the smallest window (the name keeps 150)
                statusW = std::max(statusW, std::min(420.0f, x - left - 162.0f));
            // two lines while old tables play (the bake, then which tables) or the reason is under the bake, else the one
            // line where it always was
            bool two = staleShown_ || bakeReasonBelow_;
            if (saidShown_)   // what a load changed: whole, in one line or two, the name keeping 170
            {
                statusW = std::max(statusW, std::min(420.0f, x - left - 182.0f));
                two = !loadSaidLines(statusW).second.empty();
            }
            status_->setPlace({ x - statusW, two ? 9.0f : 18.0f, statusW, 14.0f }, statusW > 60.0f);
            staleLine_->setPlace({ x - statusW, 27.0f, statusW, 14.0f }, two && statusW > 60.0f);
        }
        const float room = std::max(80.0f, x - statusW - 12.0f - left);
        name_->setPlace({ left, 6.0f, room, 22.0f }, true);
        sentence_->setPlace({ left, 28.0f, room, 16.0f }, true);

        // The workspace and its stage.
        const funkgui::Rect stage = stageRect();
        for (auto& ws : workspaces_)
            ws->resize(width(), height());
        // The first launch's card: a strip across the stage's top, the workspace laid out in the rest, so it covers
        // nothing live (the top bar, the cockpit and the inspector are untouched).
        funkgui::Rect wsStage = stage;
        if (!tryFirstNotes_.empty())
        {
            const float cw = stage.w - 24.0f;
            const float ch = std::min(tryFirst_->heightFor(cw), stage.h * 0.3f);
            const funkgui::Rect card{ stage.x + 12.0f, stage.y + 10.0f, cw, ch };
            tryFirst_->setPlace(card, true);
            tryFirstClose_->setPlace({ card.right() - 12.0f - 64.0f, card.y + 8.0f, 64.0f, 26.0f }, true);
            const float taken = card.bottom() - stage.y + 2.0f;
            wsStage = { stage.x, stage.y + taken, stage.w, stage.h - taken };
        }
        else
        {
            tryFirst_->setPlace({}, false);
            tryFirstClose_->setPlace({}, false);
        }
        current().place(wsStage);
        {
            const bool d = detachedShown();
            const float cy = wsStage.y + wsStage.h * 0.45f;
            detachedLine_->setPlace({ wsStage.x + 24.0f, cy - 40.0f, std::max(0.0f, wsStage.w - 48.0f), 24.0f }, d);
            detachedShow_->setPlace({ wsStage.x + wsStage.w * 0.5f - 128.0f, cy, 120.0f, 30.0f }, d);
            detachedBack_->setPlace({ wsStage.x + wsStage.w * 0.5f + 8.0f, cy, 120.0f, 30.0f }, d);
        }
        // The inspector: its header's ALL, the tabs, the page or the units, the ribbon.
        const funkgui::Rect insp{ stage.right(), stage.y, w - stage.right(), stage.h };
        clear_->setPlace({ insp.right() - 58.0f, insp.y + 6.0f, 48.0f, 22.0f }, !selection_.empty() && !unitsPage_ && !chatOpen_);
        const int n = unitsPage_ || chatOpen_ ? 0 : inspectorPageCount();
        for (int p = 0; p < kMaxTabs; ++p)
        {
            const bool on = n > 1 && p < n;
            if (on)
                tabs_[static_cast<std::size_t>(p)]->setTitle(pages_[static_cast<std::size_t>(p)].title);
            tabs_[static_cast<std::size_t>(p)]->setPlace(inspectorTabRect(p), on);
        }
        placeInspector();
        const funkgui::Rect rib = ribbonRect();
        fold_->setTitle(folded_ ? "Open" : "Fold");
        fold_->setPlace({ rib.right() - 58.0f, rib.y + 4.0f, 48.0f, 22.0f }, !rib.isEmpty());
        ribbon_->setPlace({ rib.x + 12.0f, rib.y + 34.0f, rib.w - 24.0f, rib.h - 40.0f }, !rib.isEmpty() && !folded_);
        card_->place(stage);
        // The chat in the column, KEY in its header; the key dialog over the whole window while it is open.
        if (chat_ != nullptr)
            chat_->setPlace(chatRect(), chatOpen_);
        keyButton_->setPlace({ insp.right() - 58.0f, insp.y + 6.0f, 48.0f, 22.0f }, chatOpen_);
        keyDialog_->setPlace({ 0.0f, 0.0f, w, static_cast<float>(height()) }, keyDialog_->isOpen());
        askDialog_->setPlace({ 0.0f, 0.0f, w, static_cast<float>(height()) }, askDialog_->isOpen());

        // The cockpit, left to right: START, the mode, the rpm bar; from the right: the pedals, the readouts.
        const funkgui::Rect c = cockpitRect();
        start_->setPlace(startRect(), true);
        modes_[0]->setPlace({ 96.0f, c.y + 20.0f, 76.0f, 40.0f }, true);
        for (int p = 0; p < 3; ++p)
            pedals_[static_cast<std::size_t>(p)]->setPlace(pedalRect(p), true);
        static constexpr float kWidths[6] = { 40.0f, 84.0f, 92.0f, 62.0f, 84.0f, 84.0f };   // gear speed boost lambda coolant oil
        float rx = pedalRect(0).x - 16.0f;
        const bool roomy = w >= 1240.0f;
        const bool truck = engineBrakeState(*ctx_).shown;
        for (int k = 5; k >= 0; --k)
        {
            // Narrow: no oil; a truck's brake lamps narrow take lambda's room too (a diesel runs lean at every load).
            const bool on = (k != 5 || roomy) && (k != 3 || !truck || roomy);
            Readout* r = readouts_[static_cast<std::size_t>(k)];
            if (on)
            {
                rx -= kWidths[k];
                r->setPlace({ rx, c.y + 14.0f, kWidths[k], 50.0f }, true);
                rx -= 14.0f;
            }
            else
                r->setPlace({}, false);
        }
        // A truck's engine brake, left of the readouts (it takes its room from the rpm bar).
        if (truck)
        {
            rx -= 140.0f;
            brake_->setPlace({ rx, c.y + 16.0f, 140.0f, 46.0f }, true);
            rx -= 8.0f;
        }
        else
            brake_->setPlace({}, false);
        rpm_->setPlace({ 188.0f, c.y + 12.0f, std::max(160.0f, rx - 188.0f - 8.0f), 54.0f }, true);
        setPanes();
        listWaits();
        bump();
        dirty_ = true;
    }

    void AppFrame::placeInspector()
    {
        const funkgui::Rect room = inspectorRect();
        for (Page& p : pages_)
        {
            if (p.rows)
                p.rows->place(width(), height(), room);
            if (!p.panel)
                continue;
            p.panel->resize(width(), height());
            p.panel->setInsets(static_cast<int>(room.x) + 4, static_cast<int>(room.y) + 2,
                               std::max(0, width() - static_cast<int>(room.right()) + 4),
                               std::max(0, height() - static_cast<int>(room.bottom())));
        }
        // The settings page: laid out at its scroll, again once if the scroll had to come back within its most.
        if (!(unitsPage_ && !chatOpen_) || width() != settingsSize_.first || height() != settingsSize_.second)
            settingsScroll_ = 0.0f;   // reopened, or the window changed: at the top
        settingsSize_ = { width(), height() };
        placeSettings(room);
        if (settingsScroll_ > settingsMax_)
        {
            settingsScroll_ = settingsMax_;
            placeSettings(room);
        }
    }

    void AppFrame::placeSettings(const funkgui::Rect& room)
    {
        // The settings page, top down: AUDIO (the device in a line, its menu), THEME, UNITS (two columns of steppers),
        // KEYS (drawn: drawOver). Where its rows do not fit the room (the smallest window with every row served), it
        // scrolls (settingsScroll_, U1, 27 Nov, the lead's ruling): every row in its own place and size, the page moved
        // up; a row not wholly in the room is not shown, so nothing is drawn over the cockpit or the ribbon.
        const bool on = unitsPage_ && !chatOpen_;
        const float x = room.x + 12.0f, w = room.w - 24.0f;
        float y = room.y + 8.0f - settingsScroll_;
        settingsHeads_.clear();
        settingsHeads_.push_back({ "AUDIO", y });
        // The device's line, its menu's button at the line's right (one row).
        const float menuW = services_.audioMenu ? 112.0f : 0.0f;
        audioLine_->setPlace({ x, y + 16.0f, w - menuW - (menuW > 0.0f ? 8.0f : 0.0f), 18.0f }, on);
        audioMenu_->setPlace({ x + w - menuW, y + 12.0f, menuW, 26.0f }, on && static_cast<bool>(services_.audioMenu));
        y += 44.0f;
        // THEME and QUALITY side by side, the quality's sentence under them.
        const float half = (w - 12.0f) / 2.0f, bw = (half - 6.0f) / 2.0f;
        settingsHeads_.push_back({ "THEME", y });
        graphite_->setPlace({ x, y + 16.0f, bw, 26.0f }, on);
        paper_->setPlace({ x + bw + 6.0f, y + 16.0f, bw, 26.0f }, on);
        settingsHeads_.push_back({ "QUALITY", y });
        settingsHeadX_ = x + half + 12.0f;
        full_->setPlace({ settingsHeadX_, y + 16.0f, bw, 26.0f }, on);
        economy_->setPlace({ settingsHeadX_ + bw + 6.0f, y + 16.0f, bw, 26.0f }, on);
        qualityNoteY_ = y + 48.0f;
        y += 54.0f;   // (what ECONOMY does is its hover help; without the shell's quality the buttons are disabled)
        // ENGINE START: warm (the default) or cold, from the next launch; only where the shell serves it.
        const bool start = on && services_.coldStart && services_.setColdStart;
        // One row: its heading and "from the next launch" at the left, the buttons under QUALITY's at the right.
        warmStart_->setPlace({ settingsHeadX_, y + 2.0f, bw, 26.0f }, start);
        coldStart_->setPlace({ settingsHeadX_ + bw + 6.0f, y + 2.0f, bw, 26.0f }, start);
        startNoteY_ = -1.0f;
        if (start)
        {
            settingsHeads_.push_back({ "ENGINE START", y + 2.0f });
            startNoteY_ = y + 16.0f;
            y += 38.0f;
        }
        // CLAUDE DESKTOP: Off or Allow (card A's link; default off: the app listens on nothing), its line under them;
        // only where the shell serves it.
        const bool desk = on && services_.desktopAllowed && services_.allowDesktop;
        desktopOff_->setPlace({ settingsHeadX_, y + 2.0f, bw, 26.0f }, desk);
        desktopOn_->setPlace({ settingsHeadX_ + bw + 6.0f, y + 2.0f, bw, 26.0f }, desk);
        desktopNoteY_ = -1.0f;
        if (desk)
        {
            settingsHeads_.push_back({ "CLAUDE DESKTOP", y + 2.0f });
            desktopNoteY_ = y + 16.0f;   // its line, wrapped to two at most under the heading (left of the buttons)
            y += 46.0f;                  // and 4 px of air under its second line before the next heading
        }
        // WHEEL: Off or On (card B's G29; only where the shell reads a wheel), its status under the heading.
        const bool wheel = on && services_.wheelOn && services_.setWheelOn && services_.wheelStatus;
        wheelOff_->setPlace({ settingsHeadX_, y + 2.0f, bw, 26.0f }, wheel);
        wheelOn_->setPlace({ settingsHeadX_ + bw + 6.0f, y + 2.0f, bw, 26.0f }, wheel);
        wheelNoteY_ = -1.0f;
        if (wheel)
        {
            settingsHeads_.push_back({ "WHEEL", y + 2.0f });
            wheelNoteY_ = y + 16.0f;
            y += 46.0f;   // its line, two at most, then 4 px of air before the next heading
        }
        // CLUTCH: three ways (card B's), across the whole column under its heading (three do not fit beside it), what
        // it means on the gearbox loaded under them, two lines at most.
        const bool clutch = on && services_.clutchMode && services_.setClutchMode && services_.autoClutchSays;
        const float cw = (w - 12.0f) / 3.0f;
        clutchNoteY_ = -1.0f;
        for (std::size_t m = 0; m < clutch_.size(); ++m)
            clutch_[m]->setPlace({ x + static_cast<float>(m) * (cw + 6.0f), y + 16.0f, cw, 26.0f }, clutch);
        if (clutch)
        {
            settingsHeads_.push_back({ "CLUTCH", y });
            clutchNoteY_ = y + 47.0f;
            y += 78.0f;
        }
        settingsHeads_.push_back({ "UNITS", y });
        // One column: each quantity's name in full at the left, its stepper at the right.
        // 25 px apart, closer (to 23, the stepper's own height) where the room is short.
        const float n = static_cast<float>(std::max<std::size_t>(1, unitSteppers_.size()));
        // Down to 21 (the steppers as tall) where even 23 would run into the cockpit; where even 21 would, the page scrolls
        // and the steppers keep their own pitch, 25 (the room reckoned at no scroll, so the pitch does not move with it).
        const float y0 = y + settingsScroll_;   // UNITS' heading at no scroll
        const bool overflows = y0 + 16.0f + 21.0f * n > room.bottom() + 0.5f;   // even at 21 the last runs past
        const float pitch = overflows ? 25.0f : std::clamp((room.bottom() - y0 - 16.0f - 4.0f) / n, 21.0f, 25.0f);
        for (std::size_t i = 0; i < unitSteppers_.size(); ++i)
            unitSteppers_[i]->setPlace({ x, y + 16.0f + static_cast<float>(i) * pitch, w, std::min(23.0f, pitch) }, on);
        y += 16.0f + pitch * static_cast<float>(unitSteppers_.size()) + 8.0f;
        keysY_ = y + 16.0f;
        if (keysY_ + 14.0f <= room.bottom())   // a heading only with a key under it
            settingsHeads_.push_back({ "KEYS", y });
        // How far it scrolls: the last stepper's foot past the room's, with a margin (0: it fits, and nothing here changes
        // the page).
        settingsMax_ = on && overflows ? std::max(0.0f, y0 + 16.0f + pitch * (n - 1.0f) + std::min(23.0f, pitch) + 6.0f - room.bottom())
                                       : 0.0f;
        // A widget not wholly in the room is not shown (kept with its place, for Tab: AppFrame::key).
        settingsClipped_.clear();
        if (on)
            for (Widget* wd : settingsWidgets())
                if (wd->shown() && (wd->bounds().y < room.y - 0.5f || wd->bounds().bottom() > room.bottom() + 0.5f))
                {
                    settingsClipped_.push_back({ wd, wd->bounds() });
                    wd->setPlace(wd->bounds(), false);
                }
    }

    std::vector<Widget*> AppFrame::settingsWidgets() const
    {
        std::vector<Widget*> out = { audioLine_, audioMenu_, graphite_, paper_, full_, economy_, warmStart_, coldStart_,
                                     desktopOff_, desktopOn_, wheelOff_, wheelOn_ };
        out.insert(out.end(), clutch_.begin(), clutch_.end());
        for (Stepper* st : unitSteppers_)
            out.push_back(st);
        return out;
    }

    bool AppFrame::bringSettingsIn(const Item& it)
    {
        const auto c = std::find_if(settingsClipped_.begin(), settingsClipped_.end(),
                                    [&](const auto& w) { return static_cast<const Item*>(w.first) == &it; });
        if (c == settingsClipped_.end())
            return false;
        const funkgui::Rect room = inspectorRect(), r = c->second;
        scrollSettings(r.y < room.y ? settingsScroll_ - (room.y - r.y) - 4.0f : settingsScroll_ + (r.bottom() - room.bottom()) + 4.0f);
        return true;
    }

    bool AppFrame::scrollSettings(float to)
    {
        const float before = settingsScroll_;
        settingsScroll_ = std::clamp(to, 0.0f, settingsMax_);
        if (settingsScroll_ == before)
            return false;
        arrange();
        dirty_ = true;
        return true;
    }

    // ---- drawing ----------------------------------------------------------------------------------------------------
    void AppFrame::drawGround(funkgui::Canvas& c, const funkgui::Theme& th) const
    {
        c.rrect(0.0f, 0.0f, static_cast<float>(width()), static_cast<float>(height()), 0.0f, th.ground);
    }

    void AppFrame::drawOver(funkgui::Canvas& c, const funkgui::Theme& th) const
    {
        const look::Palette p = look::Palette::of(th);
        const float w = static_cast<float>(width()), h = static_cast<float>(height());
        const funkgui::Rect stage = stageRect(), cock = cockpitRect();
        const float rw = railWidth();
        const funkgui::Col bar = p.panel;
        // The bars: top, rail, cockpit; the inspector's column a little lighter than the stage.
        c.rrect(0.0f, 0.0f, w, kTopH, 0.0f, bar);
        c.rrect(0.0f, kTopH, rw, h - kTopH - kCockpitH, 0.0f, bar);
        c.rrect(0.0f, cock.y, w, kCockpitH, 0.0f, bar);
        c.rrect(stage.right(), stage.y, w - stage.right(), kHeadH, 0.0f, bar);
        c.hairlineH(0.0f, c.snapY(kTopH), w, p.edge);
        c.hairlineH(0.0f, c.snapY(cock.y), w, p.edge);
        c.hairlineV(c.snapX(rw), kTopH, h - kTopH - kCockpitH, p.edge);
        c.hairlineV(c.snapX(stage.right()), kTopH, stage.h, p.edge);
        c.hairlineH(stage.right(), c.snapY(stage.y + kHeadH), w - stage.right(), p.edge);
        // The wordmark over the rail.
        if (rw >= kRailW)
        {
            c.text("THE ENGINE", rw * 0.5f, 9.0f, kWidgetLabel, p.label, funkgui::Align::centre);
            c.text("ENGINE", rw * 0.5f, 22.0f, funkgui::type::kWordmark, p.value, funkgui::Align::centre);
        }
        else
            c.text("TEE", rw * 0.5f, 16.0f, funkgui::type::kWordmark, p.value, funkgui::Align::centre);
        c.rrect(rw * 0.5f - 12.0f, kTopH - 6.0f, 24.0f, 2.0f, 1.0f, p.selected);
        // The inspector's header: what is selected (or the workspace), in the accent while something is.
        const std::string head = fitText(c, inspectorHead_, look::kTitle, w - stage.right() - 90.0f);
        c.text(chatOpen_ ? "CHAT" : head.c_str(), stage.right() + 14.0f, stage.y + 11.0f, look::kTitle,
               selection_.empty() || unitsPage_ || chatOpen_ ? p.text : p.selected);
        // A workspace with nothing of the Spec to set: its line in the column, two lines at most.
        if (const std::string line = nothingLine(); !line.empty())
        {
            const funkgui::Rect room = inspectorRect();
            const std::size_t cut = line.find(": ");
            c.text(line.substr(0, cut + 1).c_str(), room.x + 12.0f, room.y + 14.0f, look::kUnit, p.text);
            if (cut != std::string::npos)
                c.text(line.substr(cut + 2).c_str(), room.x + 12.0f, room.y + 30.0f, look::kUnit, p.label);
        }
        if (unitsPage_ && !chatOpen_)
        {
            const funkgui::Rect room = inspectorRect();
            // what is drawn here is drawn only wholly in the room (the page may be scrolled: placeSettings)
            const auto inRoom = [&](float ty, float th2) { return ty >= room.y - 0.5f && ty + th2 <= room.bottom() + 0.5f; };
            for (const auto& [heading, hy] : settingsHeads_)
                if (inRoom(hy, 12.0f))
                    c.text(heading.c_str(), heading == "QUALITY" ? settingsHeadX_ : room.x + 12.0f, hy, look::kCaps, p.label);
            if (startNoteY_ >= 0.0f && inRoom(startNoteY_, 12.0f))
                c.text("from the next launch", room.x + 12.0f, startNoteY_, look::kUnit, p.label);
            // A row's line, two lines at most in the left column (the buttons at the right), the second cut to fit.
            const auto rowNote = [&](const std::string& line, float ny, funkgui::Col ink, float lw = -1.0f) {
                if (!inRoom(ny, 26.0f))
                    return;
                if (lw < 0.0f)
                    lw = settingsHeadX_ - room.x - 12.0f - 8.0f;
                std::string first;
                std::size_t at = 0;
                while (at < line.size())
                {
                    const std::size_t sp = std::min(line.find(' ', at), line.size());
                    const std::string tried = line.substr(0, sp);
                    if (!first.empty() && c.textWidth(tried.c_str(), look::kUnit) > lw)
                        break;
                    first = tried;
                    at = sp + 1;
                }
                const std::string rest = at < line.size() ? line.substr(at) : std::string();
                c.text(first.c_str(), room.x + 12.0f, ny, look::kUnit, ink);
                if (!rest.empty())
                    c.text(fitText(c, rest, look::kUnit, lw).c_str(), room.x + 12.0f, ny + 13.0f, look::kUnit, ink);
            };
            if (desktopNoteY_ >= 0.0f)
                rowNote(desktopLine(), desktopNoteY_, desktopWhy_.empty() ? p.text : Look::of(th).error);
            if (wheelNoteY_ >= 0.0f)
                rowNote(wheelLine(), wheelNoteY_, p.text);
            if (clutchNoteY_ >= 0.0f)   // the whole column's width: nothing beside it
                rowNote(clutchLine(), clutchNoteY_, p.text, room.w - 24.0f);
            // The keys of docs/controls.md (the shell reads them; they work in every workspace but a text field).
            static const char* const kKeys[][2] = {
                { "Up / W", "throttle" }, { "Down / S", "brake" }, { "Left Shift", "clutch" }, { "Return", "start (hold: stop)" },
                { "E / Page Up", "shift up" }, { "Q / Page Down", "shift down" }, { "N, 1 to 6", "neutral, a gear" },
                { "F9", "the audio device" }, { "Cmd/Ctrl Z", "undo (Shift: redo)" },
            };
            float ky = keysY_;
            for (const auto& k : kKeys)
            {
                if (ky + 14.0f > room.bottom())
                    break;
                if (ky < room.y)
                {
                    ky += 15.0f;
                    continue;
                }
                c.text(k[0], room.x + 12.0f, ky, look::kUnit, p.value);
                c.text(k[1], room.x + 130.0f, ky, look::kUnit, p.label);
                ky += 15.0f;
            }
            // While it scrolls: a thin bar at the column's right edge, its thumb where the page is.
            if (settingsMax_ > 0.0f)
            {
                const float tx = room.right() - 5.0f, ty0 = room.y + 4.0f, th0 = room.h - 8.0f;
                const float thumb = std::max(24.0f, th0 * room.h / (room.h + settingsMax_));
                c.rrect(tx, ty0, 3.0f, th0, 1.5f, p.edge);
                c.rrect(tx, ty0 + (th0 - thumb) * (settingsScroll_ / settingsMax_), 3.0f, thumb, 1.5f, p.label);
            }
        }
        // The ribbon's title row.
        if (const funkgui::Rect rib = ribbonRect(); !rib.isEmpty())
        {
            c.rrect(rib.x, rib.y, rib.w, rib.h, 0.0f, bar);
            c.hairlineH(rib.x, c.snapY(rib.y), rib.w, p.edge);
            c.text("DYNO", rib.x + 14.0f, rib.y + 10.0f, look::kCaps, p.text);
            // The caption, or the predicted curve's knock-limited span while it has one (its points ringed on the plot).
            const std::string knock = ribbon_->knockText(true);
            // While the engine plays on tables from before an edit the curve is the new build on the old calibration
            // (C: the predictor runs on the build as it stands) and moves when the bake lands: said in the caption's
            // place, quietly; the knock rings stay on the plot and in the cursor's words.
            if (const std::string old = ribbonStaleCaption(); !old.empty())
                c.text(fitText(c, old, look::kCaps, rib.w - 56.0f - 70.0f).c_str(), rib.x + 56.0f, rib.y + 10.0f, look::kCaps, p.label);
            else if (knock.empty())
                c.text("PREDICTED, THE LAST CURVE GHOSTED", rib.x + 56.0f, rib.y + 10.0f, look::kCaps, p.label);
            else
                c.text(fitText(c, knock, look::kCaps, folded_ ? 200.0f : rib.w - 56.0f - 70.0f).c_str(), rib.x + 56.0f, rib.y + 10.0f, look::kCaps, p.warning);
            if (folded_)
                c.text(fitText(c, ribbon_->peaksText(), look::kBody, rib.w - 330.0f).c_str(), rib.right() - 70.0f, rib.y + 9.0f,
                       look::kBody, p.text, funkgui::Align::right);
        }
        // The cockpit's own words.
        c.text("MODE", 96.0f, cock.y + 6.0f, look::kCaps, p.label);
        c.text("IGNITION", 12.0f, cock.y + 6.0f, look::kCaps, p.label);
    }

    std::string AppFrame::engineSentence() const
    {
        // From the Spec: "V8, 5.7 L, turbo, petrol" (each part only when its field is there).
        std::vector<std::string> parts;
        const auto lower = [](std::string w) {
            for (char& ch : w)
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            return w;
        };
        const auto choice = [&](const char* path) -> std::string {
            const int f = doc_.find(path);
            if (f < 0 || doc_.info(f).kind != FieldKind::choice)
                return {};
            const auto k = static_cast<std::size_t>(std::lround(doc_.get(f)));
            return k < doc_.info(f).choices.size() ? doc_.info(f).choices[k] : std::string();
        };
        const auto value = [&](const char* path) {
            const int f = doc_.find(path);
            return f < 0 ? std::nan("") : doc_.get(f);
        };
        if (std::string l = choice("engine.layout"); !l.empty())
            parts.push_back(l);
        else if (const double n = value("engine.cylinders"); std::isfinite(n))
            parts.push_back(std::to_string(static_cast<int>(n)) + " cylinders");
        double litres = value("engine.displacement");
        if (!std::isfinite(litres))
        {
            const double b = value("engine.bore"), s = value("engine.stroke"), n = value("engine.cylinders");
            litres = std::isfinite(b * s * n) ? kPi / 4.0 * b * b * s * n : std::nan("");
        }
        if (std::isfinite(litres))
            parts.push_back(look::num(litres * 1000.0, "%.1f") + " L");
        if (std::string a = choice("boost.kind"); !a.empty())
            parts.push_back(a == "Natural" || a == "NA" ? std::string("naturally aspirated") : lower(a));
        if (std::string fuel = choice("fuel.kind"); !fuel.empty())
            parts.push_back(fuel == "E85" ? fuel : lower(fuel));
        std::string out;
        for (std::size_t i = 0; i < parts.size(); ++i)
            out += (i == 0 ? "" : ", ") + parts[i];
        return out;
    }

    // ---- time, input, unchanged frames ------------------------------------------------------------------------------
    void AppFrame::tick(float dt)
    {
        settingsRest_ = std::min(settingsRest_ + std::max(dt, 0.0f), 1.0f);
        if ((settingsStepped_ = std::min(settingsStepped_ + std::max(dt, 0.0f), 1.0f)) >= 0.5f)
            settingsSteps_.rest();               // what is left over of a turn counts on only within it
        nextQuestion();   // the assistant's next question, once nothing else is asking
        // An action row was pressed (inspectorAction): the inspector again, on the same page, before anything is drawn;
        // pressed from the keys, the keys back on that action's row.
        if (actionRemake_)
        {
            actionRemake_ = false;
            remakeInspectorKeepingPage();
            if (!actionFocus_.empty())
                if (RowsPage* rows = inspectorRows(); rows != nullptr && rows->focusAction(actionFocus_))
                    panes_->giveKeys(rows);
            actionFocus_.clear();
        }
        dyno_->tick(dt);
        // The shown workspace went to its own window, or came back (FG3): the card or the workspace, and the
        // workspace told whether it is shown here.
        if (const bool d = detachedShown(); d != detachedSeen_)
        {
            detachedSeen_ = d;
            current().shownChanged(!d);
            arrange();
            dirty_ = true;
        }
#ifdef TEE_UI_HAS_LIBRARY
        if (ctx_->library != nullptr)
            ctx_->library->tick(dt);
#endif
        // While a control is held the page it is on is not made again under the hand: the frame's own items' drag, and
        // any gesture open on the document (a row's drag is its own: it never tells the frame's controller).
        const bool held = doc_.gestureOpen() || (gestures() != nullptr && gestures()->dragging());
        // The units changed: the pages again, with the new units' texts.
        if (units_.revision() != unitsSeen_ && !held)
        {
            unitsSeen_ = units_.revision();
            makeInspector();
            arrange();
        }
        // What decides the shown workspace's pages moved (Workspace::inspectorKey: VALVES' model, an action undone): the
        // pages again, on the page the person was on.
        if (current().inspectorKey() != inspectorKeySeen_ && !held)
            remakeInspectorKeepingPage();
        // The selection moved (a part clicked on the stage, ALL): the inspector shows the new one.
        if (selection_.revision() != selectionSeen_)
        {
            selectionSeen_ = selection_.revision();
            if (selection_.path() != pagesFor_)
            {
                pagesFor_ = selection_.path();
                unitsPage_ = false;
                makeInspector();
                arrange();
            }
        }
        card_->update(selection_.path(), inspectorRows() != nullptr ? &inspectorRows()->rows().outline() : nullptr, stageRect());
        modes_[0]->setTitle(kModes[std::clamp(services_.mode ? services_.mode() : localMode_, 0, 2)]);
        // While the engine's program compiles START says so (drawn disabled: Button::setEnabled).
        start_->setTitle(!services_.engineReady || services_.engineReady() ? "Start" : "Compiling");
        if (const double db = ctx_->live.get("sound.limiter"); (std::isfinite(db) && std::fabs(db) > 0.05) != limiter_->shown())
            arrange();   // the limiter's bar comes or goes
        // The first launch's card: its text while the shell has one; closed for good once the engine has been started
        // and stopped (the owner has done what it says).
        if (!tryFirstClosed_)
        {
            const std::string notes = services_.tryFirst ? services_.tryFirst() : std::string();
            if (notes != tryFirstNotes_)
            {
                tryFirstNotes_ = notes;
                tryFirst_->setText(services_.buildName ? services_.buildName() : std::string(), notes);
                arrange();
            }
            const double st = ctx_->live.get(telemetry::kState);
            const bool running = std::isfinite(st) && st >= 0.5 && st < 2.5;
            if (running && !tryFirstNotes_.empty())
                sawRunning_ = true;   // a start counts while the card is up
            else if (sawRunning_ && std::isfinite(st) && !tryFirstNotes_.empty())
                closeTryFirst();
        }
        const std::vector<std::string> reason = bakeReasonForms(bakeStatus());
        bakeReasonLeft_ = std::max(0.0f, bakeReasonLeft_ - std::max(0.0f, dt));
        if (std::string is = reason.empty() ? std::string() : reason.front(); is != bakeReasonSeen_)
        {
            bakeReasonSeen_ = std::move(is);
            bakeReasonLeft_ = kReasonSeconds;
        }
        if (const std::string bake = bakeWords(); bake.empty() == bakeShown_ || bakeStaleLine(bakeStatus()).empty() == staleShown_
                                                  || (bake.find("   ") != std::string::npos) != bakeReason_
                                                  || bakeReasonBelowNow(statusSpan_) != bakeReasonBelow_)
            arrange();   // a bake began or ended, its reason came or went, or old tables came into play or left: the line's room
        if (services_.loads && services_.loads() != loadsSeen_)
        {
            loadsSeen_ = services_.loads();
            loadSaidLeft_ = kSaidSeconds;
        }
        const std::vector<std::string> said =
            std::exchange(loadSaid_, services_.engineSaid ? services_.engineSaid() : std::vector<std::string>());
        if (loadSaid_.empty() && loadSaidLeft_ > 0.0f && services_.loadSaid)
            loadSaid_ = services_.loadSaid();
        loadSaidLeft_ = std::max(0.0f, loadSaidLeft_ - std::max(0.0f, dt));
        if (loadSaid_ != said || loadSaid_.empty() == saidShown_)
            arrange();   // (another sentence may want two lines where the last had one)
        if ((load_->verdict() < 1 && !saidShown_) != advice_->shown())
            arrange();   // the build stopped fitting, or fits again: the sentence comes or goes by itself
        if (engineBrakeState(*ctx_).shown != brake_->shown())
            arrange();   // a truck loaded, or one put away: its brake's lamps
        Board::tick(dt);
        if (Board::wantsFullRate())
            dirty_ = true;
    }

    bool AppFrame::bakeReasonBelowNow(float span) const
    {
        const std::string whole = bakeWords();
        if (whole.find("   ") == std::string::npos)
            return false;
        const float line = std::max(std::clamp(span - 420.0f, 200.0f, 300.0f), std::min(420.0f, span - 200.0f));
        if (funkgui::text::width(funkgui::FontService::get().atlas(), whole.c_str(), kWidgetSmall) <= line)
            return false;
        return bakeStaleLine(bakeStatus()).empty() || bakeReasonLeft_ > 0.0f;
    }

    std::pair<std::string, std::string> AppFrame::loadSaidLines(float room) const
    {
        const auto fits = [&](const std::string& t) {
            return funkgui::text::width(funkgui::FontService::get().atlas(), t.c_str(), kWidgetSmall) <= room;
        };
        for (const std::string& form : loadSaid_)
        {
            if (fits(form))
                return { form, {} };
            // as many whole words as fit on the first line, if the rest then fits on the second
            for (std::size_t at = form.rfind(' '); at != std::string::npos && at > 0; at = form.rfind(' ', at - 1))
                if (fits(form.substr(0, at)))
                {
                    if (std::string rest = form.substr(at + 1); fits(rest))
                        return { form.substr(0, at), std::move(rest) };
                    break;
                }
        }
        return loadSaid_.empty() ? std::pair<std::string, std::string>() : std::pair{ loadSaid_.back(), std::string() };
    }

    bool AppFrame::wantsFullRate() const
    {
        if (Board::wantsFullRate() || (!detachedShown() && current().moving()) || dyno_->busy())
            return true;
        const double s = ctx_->live.get(telemetry::kState);
        return std::isfinite(s) && s >= 0.5 && s < 2.5;   // cranking or running: the live values move
    }

    std::uint64_t AppFrame::frameKey() const
    {
        DrawKey k;
        k.mix(width()).mix(height()).mix(shown_).mix(page_).mix(unitsPage_ ? 1 : 0).mix(folded_ ? 1 : 0).mix(chatOpen_ ? 1 : 0);
        if (desktopNoteY_ >= 0.0f)
            k.mix(std::hash<std::string>{}(desktopLine()));
        if (wheelNoteY_ >= 0.0f)
            k.mix(std::hash<std::string>{}(wheelLine()));
        if (clutchNoteY_ >= 0.0f)
            k.mix(std::hash<std::string>{}(clutchLine())).mix(static_cast<std::uint64_t>(clutchLit() + 1));
        k.mix(doc_.revision()).mix(selection_.revision()).mix(units_.revision()).mix(dyno_->revision());
        for (int i = 0; i < count(); ++i)
        {
            const Item& it = const_cast<AppFrame*>(this)->item(i);
            if (it.shown())
                k.mix(it.drawKey()).mix(it.settled() ? 1 : 0);
        }
        Workspace& ws = current();
        k.mix(detachedShown() ? 1 : 0);
        if (!detachedShown())
        {
            k.mix(ws.drawKey());
            for (int i = 0; i < ws.count(); ++i)
                if (ws.item(i).shown())
                    k.mix(ws.item(i).drawKey());
        }
        const FieldPage* page = nullptr;        // a page shown as a panel: a table's
        if (const RowsPage* rows = inspectorRows())
            k.mix(rows->drawKey());             // Rows: values, typing, scroll, hover help
        else if (page = inspector(); page != nullptr)
            k.mix(page->tooltip().drawKey());   // hover help shown or gone
        k.mix(tooltip().drawKey()).mix(current().tooltip().drawKey());
        if (page != nullptr)
            for (const auto& it : page->items())
                if (it->shown())
                    k.mix(it->drawKey());
        return k.h;
    }

    bool AppFrame::needsDraw() const { return dirty_ || frameKey() != drawnKey_; }

    void AppFrame::a11yAction(uint32_t id, funkgui::A11yAction a, double value)
    {
        if ((id >> Panes::kShift) != 0u)
            return panes_->a11yAction(id, a, value);
        Board::a11yAction(id, a, value);
    }

    void AppFrame::draw(funkgui::Canvas& c, const funkgui::Theme& th)
    {
        Board::draw(c, th);
        drawnKey_ = frameKey();
        dirty_ = false;
        ++draws_;
    }

    void AppFrame::pointerDown(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        closeBursts();   // a burst before the press is a step of its own, not the start of what the press drags
        // A press on the stage (not on the card itself) may open or close the card on the picture.
        const funkgui::Point p{ e.x, e.y };
        pointerAt(p, true);
        const std::string before = selection_.path();
        const bool onStage = !askOpen() && !keyDialogOpen() && stageRect().contains(p)
                             && !(card_->isOpen() && cardItem_->bounds().contains(p));
        // Asked before the press goes on; a left press only: a handle takes no other.
        const bool onHandle = onStage && !e.popup && e.button == funkgui::Button::left && !detachedShown()
                              && current().onHandle(p);
        pointerHeld_ = true;
        keysLast_ = false;
        Board::pointerDown(e);
        // A press that a handle takes opens no card, and closes one: told as a press that chose no part.
        if (onHandle)
            card_->afterPress(before, {}, {}, p);
        else if (onStage)
            card_->afterPress(before, selection_.path(), selection_.hovered(), p);
    }

    void AppFrame::pointerDrag(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        pointerAt({ e.x, e.y });
        Board::pointerDrag(e);
    }

    void AppFrame::pointerUp(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        pointerHeld_ = false;
        pointerAt({ e.x, e.y });
        Board::pointerUp(e);
    }

    void AppFrame::pointerMove(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        pointerAt({ e.x, e.y });
        Board::pointerMove(e);
    }

    bool AppFrame::wheel(const funkgui::WheelEvent& e)
    {
        dirty_ = true;
        pointerAt({ e.x, e.y });
        if (unitsPage_ && !chatOpen_ && !askOpen() && !keyDialogOpen() && e.dy != 0.0f && inspectorRect().contains({ e.x, e.y }))
            return settingsWheel(e);
        return Board::wheel(e);
    }

    void AppFrame::pointerAt(funkgui::Point p, bool pressed)
    {
        if (pressed || p.x != pointer_.x || p.y != pointer_.y)
            if (Stepper* at = stepperAt(p); std::exchange(settingsUnder_, at) != at)
                settingsSteps_.rest();
        pointer_ = p;
    }

    Stepper* AppFrame::stepperAt(funkgui::Point p) const
    {
        if (unitsPage_ && !chatOpen_)
            for (Stepper* st : unitSteppers_)
                if (st->shown() && st->bounds().contains(p) && p.x >= st->minusRect().x && p.x <= st->plusRect().right())
                    return st;
        return nullptr;
    }

    // By the inspector list's rule: the stepper the pointer went to takes the wheel (its unit) and the page does not move;
    // anywhere else the page scrolls, as every list does (funkgui::scroll::wheelPx with the Rows' row height: the trackpad's small
    // deltas as mended on 26 Nov), and goes on until it has rested. Where the page fits it does not move, and nothing has to rest.
    bool AppFrame::settingsWheel(const funkgui::WheelEvent& e)
    {
        const bool scrolls = settingsMax_ > 0.0f;
        // While a press holds, the page does not move under it (the press ends as a click where it began).
        if (scrolls && pointerHeld_)
            return true;
        Stepper* at = stepperAt({ e.x, e.y });
        if (at != settingsUnder_)
            settingsUnder_ = nullptr;            // (another came under a still pointer: none is the wheel's until it moves)
        if (at != nullptr && at == settingsUnder_ && settingsRest_ >= 0.5f)
        {
            settingsStepped_ = 0.0f;
            const int k = settingsSteps_.take(e);
            funkgui::WheelEvent step = e;
            step.smooth = false;
            step.dy = k > 0 ? 1.0f : -1.0f;
            for (int n = 0; n < std::abs(k); ++n)
                Board::wheel(step);
            return true;
        }
        if (!scrolls)
            return at != nullptr || Board::wheel(e);
        settingsRest_ = 0.0f;
        scrollSettings(settingsScroll_ - funkgui::scroll::wheelPx(e.dy, e.smooth, FieldInspector::kWheelRowH));
        return true;
    }

    void AppFrame::setKeyReleases(bool on)
    {
        Board::setKeyReleases(on);
        for (Page& page : pages_)
            if (page.panel)
                page.panel->setKeyReleases(on);
    }

    void AppFrame::keysLost()
    {
        closeBursts();   // (a window minimised does not tick: a burst would not rest until it is back)
        Board::keysLost();
        panes_->keysLost();   // the inspector's page too; one not shown let go when it was left
    }

    void AppFrame::closeInspectorBursts()
    {
        // The rows', the card's and a table's: each closes its own when told an undo comes, and leaves the undo.
        if (RowsPage* rows = inspectorRows())
            rows->rows().edit(EditCommand::undo, false);
        if (cardItem_ != nullptr)
            cardItem_->edit(EditCommand::undo, false);
        if (Item* table = tableItem())
            table->edit(EditCommand::undo, false);
    }

    void AppFrame::closeBursts()
    {
        // The pointer holds a control: that is a drag, and stays.
        if (pointerHeld_ || !doc_.gestureOpen())
            return;
        closeInspectorBursts();
        // The stage's and the page's: every item a key or the wheel holds lets go (Board::closeGestures: Item::keysLost,
        // the gesture controller), focused or not; a handle keeps its focus.
        panes_->closeGestures();
    }

    void AppFrame::keysToNextPane(bool back)
    {
        // The stage first, then the inspector, round and round (Panes' order); Shift the other way. A pane that is not
        // there (the stage in a window of its own, the inspector under the chat or the settings) is passed over.
        const std::vector<Panes::Pane>& panes = panes_->panes();
        const int n = static_cast<int>(panes.size());
        if (n == 0)
            return;
        int at = -1;
        for (int i = 0; i < n; ++i)
            if (panes_->hasKeys(panes[static_cast<std::size_t>(i)].panel))
                at = i;
        const int to = at < 0 ? (back ? n - 1 : 0) : (at + (back ? n - 1 : 1)) % n;
        setFocus(-1);
        panes_->giveKeys(panes[static_cast<std::size_t>(to)].panel);
    }

    void AppFrame::undoRedo(bool redo)
    {
        const std::function<void()>& step = redo ? services_.redo : services_.undo;
        if (!step)
            return;
        // A burst of steps (the wheel, the arrows, a controller) is a gesture until it has rested: closed first, so that
        // it is the step undone.
        closeBursts();
        // A control still held: the host would undo the step UNDER the drag while the drag goes on. Escape is what takes a
        // drag back.
        if (!doc_.gestureOpen())
            step();
    }

    bool AppFrame::key(const funkgui::KeyEvent& e)
    {
        dirty_ = true;
        keysLast_ = true;
        // A focus on what is no longer shown (the chat closed, the settings left by a workspace shown from a tool or a
        // script) holds no key: the frame lets go of it first, or the key types into a hidden line or changes a unit
        // unseen (the lead's sweep, 30 Nov).
        // (A stop of the open settings page scrolled out of the room is not that: it keeps the focus, unseen, and the key
        // brings it in whole before it acts; frame.settings.held.)
        if (focus() >= 0 && !item(focus()).shown())
        {
            const Item* it = &item(focus());
            const bool clipped = unitsPage_ && !chatOpen_
                                 && std::any_of(settingsClipped_.begin(), settingsClipped_.end(),
                                                [it](const auto& c) { return static_cast<const Item*>(c.first) == it; });
            if (!clipped)
                setFocus(-1);
        }
        // The key dialog takes every key while it is open; an item that takes all keys (the chat's message box) has
        // them first, the frame's undo only what it leaves.
        if (askOpen())
            return askDialog_->type(e);
        if (keyDialogOpen())
            return keyDialog_->type(e);
        // FG4: F11 (no modifier) is the window's full screen, before any item or workspace sees it; a held F11's
        // repeats do nothing. Not served (no window): not taken.
        if (e.key == funkgui::Key::f11 && !e.mods.shift && !e.mods.cmd && !e.mods.alt && !e.mods.ctrl
            && services_.toggleFullScreen)
        {
            if (!e.repeat)
                services_.toggleFullScreen();
            return true;
        }
        // F6 (IE-1): the keys to the other of the inspector and the stage, as a press there gives them, before a field
        // or a handle that takes every key sees it. The first Tab after it is that pane's own.
        if (e.key == funkgui::Key::f6 && !e.mods.cmd && !e.mods.alt && !e.mods.ctrl)
        {
            if (!e.repeat)
                closeBursts();
            if (!e.repeat && !doc_.gestureOpen())   // (in a drag the keys stay where Escape takes it back)
                keysToNextPane(e.mods.shift);
            return true;
        }
        // Tab in a drag goes nowhere: the control being dragged must keep the focus, or Escape no longer reaches it to take
        // the drag back (it cannot ask for Tab itself: only an item that takes every key is offered it, and a drag leaves
        // the driver's keys alone).
        if (e.key == funkgui::Key::tab && dragOpen())
            return true;
        if (focus() >= 0 && item(focus()).takesAllKeys() && Board::key(e))
            return true;
        if (e.key == funkgui::Key::escape && card_->isOpen())
        {
            const bool taken = Board::key(e);
            if (!taken)
            {
                card_->close();
                return true;
            }
            return taken;
        }
        const bool command = e.mods.cmd || e.mods.ctrl;
        // UI-P1: a hosted View's text field with the keys does its own undo and redo (funkgui::ui::textInput: Cmd or Ctrl
        // Z, Shift Z, Y): the field's, not the build's (proposal 3.3, gap 3). A key it leaves goes on to the frame's.
        if (command && e.key == funkgui::Key::character && (e.ch == 'z' || e.ch == 'Z' || e.ch == 'y' || e.ch == 'Y')
            && focus() < 0 && keysToTextIn(this, 0, true) && Board::key(e))
            return true;
        if (command && e.key == funkgui::Key::character && (e.ch == 'z' || e.ch == 'Z'))
        {
            undoRedo(e.mods.shift);
            return true;
        }
        if (command && e.key == funkgui::Key::character && (e.ch == 'y' || e.ch == 'Y'))
        {
            undoRedo(true);
            return true;
        }
        // Cmd/Ctrl+F from anywhere in the frame (the lead, 29 Nov, after J2's item 8): the shown inspector's search, its
        // text selected, wherever the focus sits (a top-bar button, the stage, nothing); the page's own chord does the
        // rest (FieldInspector::key: from typing a value it keeps the value first). Not while a text field of another
        // place has the keyboard, nor on the settings or the chat, nor where the page is not Rows.
        if (command && e.key == funkgui::Key::character && (e.ch == 'f' || e.ch == 'F') && !unitsPage_ && !chatOpen_)
        {
            funkgui::Panel* pane = inspectorPane();
            const bool inspectorKeys = pane != nullptr && panes_->hasKeys(pane);
            if (inspectorRows() != nullptr && pane != nullptr && (inspectorKeys || !keysToText()))
            {
                if (!inspectorKeys)
                {
                    setFocus(-1);
                    panes_->giveKeys(pane);
                }
                if (inspectorRows()->focusSearch())
                    return true;
            }
        }
        // On the settings page while it scrolls, a stop out of the room is brought in whole before a key reaches it: Tab's
        // next stop (so the board's own Tab finds it shown: a list shows its focused row), or the stop focused when the
        // page was wheeled away from it (it keeps the focus, unseen, and no unit is changed out of sight).
        if (unitsPage_ && !chatOpen_ && !settingsClipped_.empty())
        {
            if (e.key == funkgui::Key::tab)
            {
                const int step = e.mods.shift ? -1 : 1, n = count();
                for (int k = 1; k <= n; ++k)
                {
                    const int at = focus() < 0 ? (step > 0 ? k - 1 : n - k) : focus() + step * k;
                    if (at < 0 || at >= n)
                        break;
                    const Item& it = item(at);
                    if (it.shown() && it.focusable())
                        break;   // a stop in sight: the board's Tab takes it
                    if (bringSettingsIn(it))
                        break;
                }
            }
            else if (focus() >= 0)
                bringSettingsIn(item(focus()));
        }
        // Shift+Tab while the stage has the keys (IE-1): back through the stage's own stops first, as Tab goes forward
        // through them (Board::key gives the inner Panel no Tab with Shift: from a handle it went to the frame's last
        // button). Past the stage's first stop it goes on as it did, and the stage is still where the keys come back to.
        if (e.key == funkgui::Key::tab && e.mods.shift && focus() < 0 && !detachedShown() && panes_->hasKeys(&current()))
        {
            if (panes_->key(e))
                return true;
            panes_->giveKeys(&current());
        }
        // Tab past the inspector page's last stop (the owner's report, 29 Nov, 4.4: it went to the top bar's SETTINGS):
        // the next stop is the inspector's own, the shown page's tab, else its header's ALL, else the rows' first again;
        // never the top bar's first button.
        if (e.key == funkgui::Key::tab && !e.mods.shift && focus() < 0 && !unitsPage_ && !chatOpen_
            && panes_->hasKeys(inspectorPane()))
        {
            if (panes_->key(e))
                return true;   // a stop of the page's own took it
            const auto indexOf = [this](const Item* it) {
                for (int i = 0; i < count(); ++i)
                    if (&item(i) == it)
                        return i;
                return -1;
            };
            if (page_ >= 0 && page_ < static_cast<int>(tabs_.size()) && focusByKey(indexOf(tabs_[static_cast<std::size_t>(page_)])))
                return true;
            if (focusByKey(indexOf(clear_)))
                return true;
            if (RowsPage* rows = inspectorRows(); rows != nullptr && rows->focusFirst())
            {
                panes_->giveKeys(rows);
                return true;
            }
        }
        return Board::key(e);
    }

    Item* AppFrame::tableItem() const
    {
        if (inspectorRows() != nullptr || page_ < 0 || page_ >= inspectorPageCount())
            return nullptr;
        const FieldPage* page = pages_[static_cast<std::size_t>(page_)].panel.get();
        if (page == nullptr)
            return nullptr;
        for (const std::unique_ptr<Item>& it : page->items())
            if (it->shown() && dynamic_cast<MapEdit*>(it.get()) != nullptr)
                return it.get();
        return nullptr;
    }

    bool AppFrame::edit(EditCommand c, bool fine)
    {
        if (askOpen() || keyDialogOpen())
            return false;
        dirty_ = true;
        keysLast_ = true;   // a controller's command: the keys' way, the focus kept on the inspector
        // The item in focus first: the frame's own (a button: none takes one today), then the inspector's.
        if (focus() >= 0 && item(focus()).edit(c, fine))
            return true;
        if (!unitsPage_ && !chatOpen_)
        {
            if (RowsPage* rows = inspectorRows())
            {
                if (rows->focus() < 0)
                    rows->focusFirst();   // the first press lands on a row
                if (rows->edit(c, fine))
                    return true;
            }
            else if (Item* table = tableItem(); table != nullptr && table->edit(c, fine))
                return true;
        }
        switch (c)
        {
            case EditCommand::workspacePrev:
            case EditCommand::workspaceNext:
            {
                const int n = workspaceCount();
                if (n <= 1)
                    return false;
                show((shown_ + (c == EditCommand::workspaceNext ? 1 : n - 1)) % n);   // the rail's order, wrapping
                if (RowsPage* rows = inspectorRows())
                    rows->focusFirst();
                return true;
            }
            case EditCommand::pagePrev:
            case EditCommand::pageNext:
            {
                if (unitsPage_ || chatOpen_)
                    return false;
                const int to = page_ + (c == EditCommand::pageNext ? 1 : -1);
                if (to < 0 || to >= inspectorPageCount())
                    return false;   // the ends: stopping, as the tabs do
                showInspectorPage(to);
                if (RowsPage* rows = inspectorRows())
                    rows->focusFirst();
                else if (auto* table = dynamic_cast<MapEdit*>(tableItem()))
                    table->focusFirstCell();
                return true;
            }
            case EditCommand::undo:
                if (!services_.undo)
                    return false;
                undoRedo(false);
                return true;
            case EditCommand::redo:
                if (!services_.redo)
                    return false;
                undoRedo(true);
                return true;
            case EditCommand::back:
                if (card_->isOpen())
                {
                    card_->close();
                    return true;
                }
                if (chatOpen_)
                {
                    openChat(false);
                    return true;
                }
                if (unitsPage_)
                {
                    showUnits(false);
                    return true;
                }
                if (inspectorRows() == nullptr && tableFrom_ >= 0 && tableFrom_ < inspectorPageCount()
                    && pages_[static_cast<std::size_t>(tableFrom_)].rows)
                {
                    // a table's page: back to the rows it was opened from, its row in focus
                    const int field = tableField_;
                    showInspectorPage(tableFrom_);
                    tableFrom_ = tableField_ = -1;
                    if (RowsPage* rows = inspectorRows(); rows != nullptr && !rows->focusTable(field))
                        rows->focusFirst();
                    return true;
                }
                return false;
            default: return false;
        }
    }

    std::vector<int> AppFrame::fieldsShown()
    {
        const int wasShown = shown_;
        const std::string wasSelected = selection_.path();
        std::set<int> out;
        for (int w = 0; w < workspaceCount(); ++w)
        {
            show(w);
            selection_.clear();
            pagesFor_.clear();
            makeInspector();
            arrange();
            for (int p = 0; p < inspectorPageCount(); ++p)
            {
                const std::vector<int> held = fieldsOf(pages_[static_cast<std::size_t>(p)].outline);   // a table's too
                out.insert(held.begin(), held.end());
            }
        }
        show(wasShown);
        selection_.select(wasSelected);
        return { out.begin(), out.end() };
    }

    std::vector<int> AppFrame::fieldsNotRead()
    {
        // The pages' own `absent` lines: the one statement of it (the lead and J2, 29 Nov). The walk is fieldsShown's.
        const int wasShown = shown_;
        const std::string wasSelected = selection_.path();
        std::set<int> out;
        for (int w = 0; w < workspaceCount(); ++w)
        {
            show(w);
            selection_.clear();
            pagesFor_.clear();
            makeInspector();
            arrange();
            for (const Page& page : pages_)
            {
                for (const OutlineEntry& e : page.outline)
                    if (e.kind == OutlineEntry::Kind::absent && e.field >= 0)
                        out.insert(e.field);
            }
        }
        show(wasShown);
        selection_.select(wasSelected);
        return { out.begin(), out.end() };
    }

    std::unique_ptr<AppFrame> makeAppFrame(FieldDoc& doc, Units& units, TelemetrySource& telemetry, FrameServices services,
                                           DynoSource* dyno, ScopeSource* scope, std::vector<WorkspaceSlot> slots)
    {
        return std::make_unique<AppFrame>(doc, units, telemetry, std::move(services), dyno, scope, std::move(slots));
    }
}
