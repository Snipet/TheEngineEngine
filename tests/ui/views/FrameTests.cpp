// tests/ui/views/FrameTests.cpp: the application's frame (package U1, grown from J2's; its tests' intent kept): the ten
// workspaces on the rail, every field that is not hidden reachable from an inspector, selection, a value set through
// the inspector and undone, the cockpit (start, pedals, rpm bar), the garage's stand-in and the units, the dyno ribbon,
// sizes from 1100 x 700 up, frames drawn only when something changed, goldens of every workspace and the contact sheet
// out/ui/sheet.frame.png.
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "views/tune/Tune.h"
#include "kit/inspect/FieldInspector.h"
#include "kit/widgets/Tables.h"

#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    // The frame over the demo, with services that do what the shell's would.
    struct FrameRig
    {
        tee::ui::DemoRig demo;
        std::string name = "Demo V8";
        std::vector<std::string> saved = { "Hot cam", "Demo V8", "Twin turbo" };
        std::string loaded;
        float clutch = -1.0f;
        float peak = 0.31f;     // the simulator's peak share of a core (FrameServices::simLoadPeak)
        long dropouts = 0;
        std::string notes;      // the first launch's TRY FIRST card's text (FrameServices::tryFirst; empty: none)
        int tryFirstDone = 0;
        bool cold = false;      // FrameServices::coldStart (the settings' ENGINE START)
        std::string spark;      // FrameServices::sparkMap: the calibration bake's state ("" none)
        std::uint64_t loads = 0;    // FrameServices::loads and loadSaid
        std::vector<std::string> loadSaid, engineSaid;   // (and engineSaid)
        tee::ui::BakeStatus bake;   // FrameServices::bakeStatus, served when `bakeServed` (else sparkMap's string)
        bool bakeServed = false;
        bool windowTicking = true;   // FrameServices::windowTicking (B's: false while minimised)
        int mode = 0;
        // Card A's Session as the frame sees it (FrameServices::desktopAllowed ... removeKey), served when `assistant`:
        // the switch (a refusal's words in `refuseWith`), the status line, the key store (what was saved, never shown).
        bool desktop = false;
        std::string refuseWith, status, savedKey, refuseKey;
        bool wheel = false;     // card B's G29 (FrameServices::wheelOn ...), served with the assistant's: every row
        std::string wheelSays;
        // Card B's three-way clutch (FrameServices::clutchMode ...), served when `clutchRow`: the mode, and the line for it.
        int clutchMode = 0;
        std::array<std::string, 3> clutchSays = { "Manual: the shifter is the lever, its clutch yours; keys and paddles shift.",
                                                  "Manual: everything shifts for you, the shifter too; no clutch to work.",
                                                  "Manual: the shifter and the keys move the lever; the clutch is yours." };
        int saves = 0;
        int fullScreens = 0;    // FrameServices::toggleFullScreen's calls (FG4: F11)
        bool full = false;
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;

        // `own`: the frame over U1's own slots: every workspace but DRIVE a placeholder under an id no package registers
        // ("own-air"), so these tests and goldens do not move when another package's stage lands or changes. Not own:
        // the real rail, whatever is registered (the contact sheet's pictures).
        bool own;
        std::string idOf(const std::string& id) const { return own && id != "drive" ? "own-" + id : id; }

        explicit FrameRig(int w = 1280, int h = 800, float dpi = 2.0f, double t = 4.6, bool ownSlots = true, bool assistant = false,
                          bool clutchRow = false)
            : demo(t, !ownSlots), own(ownSlots)
        {
            demo.engine.hold(true);   // every picture at the same moment of the script
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.buildName = [this] { return name; };
            s.rename = [this](const std::string& n) { name = n; return true; };
            s.toggleFullScreen = [this] {
                ++fullScreens;
                full = !full;
            };
            s.fullScreen = [this] { return full; };
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            s.builds = [this] { return saved; };
            s.load = [this](const std::string& n, std::string&) { loaded = n; name = n; return true; };
            s.save = [this](const std::string& n, std::string& error) {
                if (n.empty())
                    return error = "no name", false;
                if (std::find(saved.begin(), saved.end(), n) == saved.end())
                    saved.push_back(n);
                return true;
            };
            s.unsaved = [this] { return demo.doc.canUndo(); };
            s.simLoad = [] { return 0.23f; };
            s.simLoadPeak = [this] { return peak; };
            s.dropouts = [this] { return dropouts; };
            s.tryFirst = [this] { return notes; };
            s.coldStart = [this] { return cold; };
            s.sparkMap = [this] { return spark; };
            s.loads = [this] { return loads; };
            s.loadSaid = [this] { return loadSaid; };
            s.engineSaid = [this] { return engineSaid; };
            s.bakeStatus = [this] { return bakeServed ? bake : tee::ui::bakeStatusOf(spark); };
            s.windowTicking = [this] { return windowTicking; };
            s.setColdStart = [this](bool c) { cold = c; };
            s.tryFirstDone = [this] { ++tryFirstDone; notes.clear(); };
            s.mode = [this] { return mode; };
            s.setMode = [this](int m) { mode = m; };
            s.clutch = [this](float v) { clutch = v; };
            if (assistant)
            {
                s.desktopAllowed = [this] { return desktop; };
                s.allowDesktop = [this](bool on, std::string& why) {
                    if (on && !refuseWith.empty())
                        return why = refuseWith, false;
                    desktop = on;
                    return true;
                };
                s.desktopStatus = [this] { return desktop ? status : std::string(); };
                s.saveKey = [this](std::string typed, std::string& why) {
                    ++saves;
                    if (!refuseKey.empty())
                        return why = refuseKey, false;
                    savedKey = std::move(typed);
                    return true;
                };
                s.keyMask = [this] {
                    return savedKey.empty() ? std::string("none saved") : "saved, ending ..." + savedKey.substr(savedKey.size() - 4);
                };
                s.removeKey = [this](std::string&) {
                    savedKey.clear();
                    return true;
                };
                s.wheelOn = [this] { return wheel; };
                s.setWheelOn = [this](bool on) { wheel = on; };
                s.wheelStatus = [this] { return wheelSays; };
                s.audioMenu = [] {};   // the real window's: its button beside the device's line
            }
            if (clutchRow)
            {
                s.clutchMode = [this] { return clutchMode; };
                s.setClutchMode = [this](int m) { clutchMode = m; };
                s.autoClutchSays = [this] { return clutchSays[static_cast<std::size_t>(std::clamp(clutchMode, 0, 2))]; };
            }
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& sl : slots)
                sl.id = idOf(sl.id);
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               std::move(slots), w, h);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, dpi);
            end.of(*watch);
            host->tick(60);
        }
        void showWorkspace(const std::string& id)
        {
            const int i = frame->find(idOf(id));
            if (i < 0)
                return failAt(__FILE__, __LINE__, "no workspace " + id);
            const funkgui::Rect r = frame->railRect(i);
            host->click(r.centreX(), r.centreY());
            host->tick(60);
        }
        double value(const char* path) const { return demo.doc.get(demo.doc.find(path)); }
        // A field's control in the inspector moved up by `amount` px of its own gesture: Rows' value box dragged right
        // (it scrubs), a FieldPage's knob dragged up. False: the field is not on the page in view.
        bool dragField(const char* path, float amount, int steps = 12)
        {
            const funkgui::Rect r = frame->inspectorValueRect(path);
            if (r.w <= 0.0f)
                return false;
            if (frame->inspectorRows() != nullptr)
                host->drag(r.centreX(), r.centreY(), r.centreX() + amount, r.centreY(), steps);
            else
                host->drag(r.centreX(), r.centreY(), r.centreX(), r.centreY() - amount, steps);
            return true;
        }
        std::string a11yValue(const std::string& title) const
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == title)
                    return it.value;
            return "(none)";
        }
    };

    const char* const kIds[11] = { "garage", "engine", "valves", "air", "exhaust", "tune", "car", "dyno", "drive", "listen", "scope" };

    // The ten workspaces in the rail's order; the rail shows each; each inspector page reads without a note; every
    // field that is not hidden is on some page.
    VIEW_TEST(testFrameWorkspaces, "frame.workspaces")
    {
        // The real rail: the ten in order, whatever is registered; the pages of U1's (the placeholders', DRIVE's) read
        // without a note. A registered workspace's own page is its package's to check (ViewKit's inspectorNotes).
        {
            FrameRig real(1280, 800, 2.0f, 4.6, false);
            AppFrame& f = *real.frame;
            CHECK(f.workspaceCount() >= 11);
            for (int i = 0; i < 11 && i < f.workspaceCount(); ++i)
            {
                CHECK(f.slot(i).id == kIds[i] && std::string(f.workspace(i).id()) == kIds[i]);
                real.showWorkspace(kIds[i]);
                CHECK(f.shown() == i);
                CHECK_MSG(f.inspectorPageCount() > 0 || !f.nothingLine().empty(), kIds[i]);
                if (!f.placeholder(i) && std::string(kIds[i]) != "drive")
                    continue;
                for (int p = 0; p < f.inspectorPageCount(); ++p)
                {
                    f.showInspectorPage(p);
                    CHECK_MSG(f.inspector() != nullptr && f.inspector()->notes().empty(),
                              std::string(kIds[i]) + ": " + (f.inspector() != nullptr ? f.inspector()->notes() : "no page"));
                }
            }
            // Every field a person sets is on some page, over the real rail too, or a page says it is absent in this state
            // (an `absent` line, with its reason: AppFrame::fieldsNotRead, the one statement of it). A hidden field is on
            // no page.
            const std::vector<int> shown = f.fieldsShown(), notRead = f.fieldsNotRead();
            for (int i = 0; i < real.demo.doc.count(); ++i)
            {
                const bool there = std::find(shown.begin(), shown.end(), i) != shown.end();
                const bool absent = std::find(notRead.begin(), notRead.end(), i) != notRead.end();
                const tee::ui::FieldInfo& info = real.demo.doc.info(i);
                CHECK_MSG(info.hidden ? !there : there || absent,
                          info.path + (info.hidden ? " is hidden and shown" : " is on no page and said absent on none"));
            }
        }
        FrameRig rig;
        AppFrame& f = *rig.frame;
        // AIR's inspector: its two sections as tabs.
        rig.showWorkspace("air");
        CHECK(f.inspectorPageCount() == 3 && f.inspectorTitle(0) == "INTAKE" && f.inspectorTitle(1) == "BOOST" && f.inspectorTitle(2) == "DUTY");
        const funkgui::Rect tab = f.inspectorTabRect(1);
        rig.host->click(tab.centreX(), tab.centreY());
        CHECK(f.inspectorPageIndex() == 1 && f.inspector()->controlRect("boost.level").w > 0.0f);
        const funkgui::Rect r = f.inspector()->controlRect("boost.level");
        const funkgui::Rect room = f.inspectorRect();
        CHECK(r.x >= room.x && r.right() <= room.right() + 0.5f && r.y >= room.y);
        return 0;
    }

    // A path selected (as a stage's click does) shows its fields alone; ALL goes back to the workspace's pages; showing
    // another workspace clears it.
    VIEW_TEST(testFrameSelect, "frame.select")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("air");
        f.select("boost");
        rig.host->tick(2);
        // its fields on one page (Rows), each of its tables on a page of its own after it
        CHECK(f.inspectorPageCount() >= 1 && f.inspector() != nullptr && f.inspectorRows() != nullptr);
        CHECK(f.inspector()->params().findParam("boost.level") >= 0);
        CHECK(f.inspector()->params().findParam("intake.plenum") < 0);
        f.select("exhaust.crossover");               // a single field
        rig.host->tick(2);
        CHECK(f.inspector()->params().count() == 1);
        f.select("nothing.here");                    // no fields: the workspace's pages
        rig.host->tick(2);
        CHECK(f.inspectorPageCount() == 3);
        f.select("boost");
        rig.host->tick(2);
        // ALL, in the inspector's header.
        bool clicked = false;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (it.title == "All" && !clicked)
            {
                rig.host->click(it.bounds.centreX(), it.bounds.centreY());
                clicked = true;
            }
        rig.host->tick(2);
        CHECK(clicked && f.selection().empty() && f.inspectorPageCount() == 3);
        f.select("boost");
        rig.showWorkspace("exhaust");
        CHECK(f.selection().empty());
        return 0;
    }

    // A knob in the inspector turns its field; Cmd-Z takes the drag back as one step; a menu writes its choice.
    VIEW_TEST(testFrameSet, "frame.set")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("air");
        f.showInspectorPage(1);
        rig.host->tick(2);
        CHECK(rig.dragField("boost.level", 80.0f));
        CHECK(rig.value("boost.level") > 80e3);
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_NEAR(rig.value("boost.level"), 80e3, 1e-6);
        PRESS_KEYS(*rig.host, "cmd+shift+z");
        CHECK(rig.value("boost.level") > 80e3);
        const funkgui::Rect m = f.inspectorValueRect("boost.kind");
        rig.host->click(m.centreX(), m.centreY());
        CHECK(rig.host->chooseMenuItem("TWIN TURBO") || rig.host->chooseMenuItem("Twin turbo"));
        rig.host->tick(2);
        CHECK(rig.value("boost.kind") == 2.0);
        // The build reads unsaved in the top bar (its name with a star).
        rig.host->tick(2);
        bool star = false;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            star = star || it.value == "Demo V8 *" || it.title == "Demo V8 *";
        CHECK(star);
        return 0;
    }

    // START held is a PanelControls with startHeld; the pedals drag and spring back; the clutch goes through its own
    // service; the mode cycles; the readouts say the telemetry, a dash where a name is absent.
    VIEW_TEST(testFrameCockpit, "frame.cockpit")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        const funkgui::Rect s = f.startRect();
        rig.host->press(s.centreX(), s.centreY());
        CHECK(rig.demo.asked.startHeld);
        rig.host->release();
        CHECK(!rig.demo.asked.startHeld);
        const funkgui::Rect t = f.pedal(0).track();
        rig.host->press(t.centreX(), t.y + t.h * 0.25f);
        CHECK_NEAR(rig.demo.asked.throttle, 0.75, 0.02);
        rig.host->moveTo(t.centreX(), t.bottom() - 1.0f, 4);
        CHECK(rig.demo.asked.throttle < 0.05f && rig.demo.asked.throttle >= 0.0f);
        rig.host->release();
        CHECK(rig.demo.asked.throttle < 0.0f);
        const funkgui::Rect b = f.pedal(1).track();
        rig.host->drag(b.centreX(), b.bottom() - 2.0f, b.centreX(), b.y + 2.0f);
        CHECK(rig.demo.asked.brake < 0.0f);          // let go: back to the keys'
        const funkgui::Rect c = f.pedal(2).track();
        rig.host->press(c.centreX(), c.centreY());
        CHECK_NEAR(rig.clutch, 0.5, 0.03);
        rig.host->release();
        CHECK(rig.clutch < 0.0f);
        // START disabled while the engine is not ready (its program compiling): no press reaches the shell.
        {
            bool ready = false;
            FrameRig late;
            // A fresh rig with engineReady false: its START takes no press.
            tee::ui::FrameServices sv;
            sv.app = late.demo.app;
            sv.engineReady = [&ready] { return ready; };
            AppFrame gated(late.demo.doc, late.demo.units, late.demo.engine, sv, &late.demo.engine, &late.demo.engine);
            funkgui::HeadlessHost h(gated, 0, 2.0f);
            h.tick(5);
            const int before = late.demo.askedCount;
            bool compiling = false, modeOff = false;
            for (const funkgui::A11yItem& it : h.accessibility())
            {
                compiling = compiling || (it.title == "Compiling" && !it.enabled);
                modeOff = modeOff || (it.title == "BENCH" && !it.enabled);
            }
            CHECK(compiling && modeOff);
            const funkgui::Rect st = gated.startRect();
            h.press(st.centreX(), st.centreY());
            h.release();
            CHECK(late.demo.askedCount == before);
            ready = true;
            h.tick(2);
            bool back = false;
            for (const funkgui::A11yItem& it : h.accessibility())
                back = back || (it.title == "Start" && it.enabled);
            CHECK(back);
            h.press(st.centreX(), st.centreY());
            CHECK(late.demo.asked.startHeld);
            h.release();
        }
        // The mode.
        bool cycled = false;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (it.title == "BENCH" && !cycled)
            {
                rig.host->click(it.bounds.centreX(), it.bounds.centreY());
                cycled = true;
            }
        CHECK(cycled && rig.mode == 1);
        // The readouts.
        rig.host->tick(5);
        CHECK(rig.a11yValue("Gear") == "3");
        CHECK(rig.a11yValue("Lambda") == "-");       // not in the program yet
        rig.demo.engine.set("ecu.lambda", 0.86);
        rig.host->tick(2);
        CHECK(rig.a11yValue("Lambda") == "0.86");
        // The rpm bar: the shift lights come on in turn; the limiter's word.
        rig.demo.engine.set("engine.speed", 6700.0 * 3.14159265358979 / 30.0);
        rig.host->tick(30);
        CHECK(f.rpmBar().lightsLit() == 5);
        rig.demo.engine.set("engine.speed", 5800.0 * 3.14159265358979 / 30.0);
        rig.host->tick(30);
        CHECK(f.rpmBar().lightsLit() == 2);
        CHECK(rig.demo.askedCount > 0);
        return 0;
    }

    // The garage's stand-in: the builds listed, one loaded, the name changed and saved; the units page: pressure in psi,
    // and the inspector's knob says so.
    // A truck (spec.car.kind "Truck", card D2's brakes): the cockpit shows the engine brake's lamps, lit only while
    // the brake acts, its stage as segments (tel.ecu.brakeCylinders over the cylinders); a car shows none.
    VIEW_TEST(testFrameTruck, "frame.truck")
    {
        FrameRig rig(1100, 700);
        const auto brakeItem = [&]() -> const funkgui::A11yItem* {
            static funkgui::A11yItem found;
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Engine brake" && it.visible)
                    return &(found = it);
            return nullptr;
        };
        CHECK(brakeItem() == nullptr);
        CHECK(!tee::ui::engineBrakeState(rig.demo.ctx).shown);
        rig.demo.doc.set(rig.demo.doc.find("car.kind"), 1.0);   // Truck
        rig.host->tick(4);
        const funkgui::A11yItem* lamp = brakeItem();
        CHECK(lamp != nullptr && lamp->value.rfind("off", 0) == 0);
        rig.demo.engine.set("ecu.brakeCylinders", 6.0);           // six of the demo's eight: two thirds, MEDIUM
        rig.demo.engine.set("ecu.backPressure", 180e3);
        rig.host->tick(4);
        const tee::ui::EngineBrakeState s = tee::ui::engineBrakeState(rig.demo.ctx);
        CHECK(s.shown && s.stage == 2 && s.exhaustOn);
        lamp = brakeItem();
        CHECK_MSG(lamp != nullptr && lamp->value == "on, MEDIUM; exhaust brake on", lamp ? lamp->value : std::string("none"));
        CHECK(rig.frame->rpmBar().bounds().w >= 240.0f);   // lambda gives its room at this width: the rpm bar stays readable
        picture("frame.truck", *rig.host);
        rig.demo.engine.set("ecu.brakeCylinders", 0.0);
        rig.demo.engine.forget("ecu.backPressure");
        rig.host->tick(4);
        CHECK(tee::ui::engineBrakeState(rig.demo.ctx).stage == 0 && !tee::ui::engineBrakeState(rig.demo.ctx).exhaustOn);
        rig.demo.doc.set(rig.demo.doc.find("car.kind"), 0.0);
        rig.host->tick(4);
        CHECK(brakeItem() == nullptr);
        return 0;
    }

    // The top bar's load: the peak share of a core with its word (ok, tight, over), the bar's ink by it; the sentence
    // and QUALITY while the build does not fit, gone by itself three seconds after the load falls; never a switch of
    // the quality. Goldens at 40, 75 and 95 % of a core, densities 2 and 1.
    VIEW_TEST(testFrameLoad, "frame.load")
    {
        const auto textOf = [](FrameRig& rig, const std::string& title) -> std::string {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == title && it.visible)
                    return it.value;
            return "(none)";
        };
        for (const float dpi : { 2.0f, 1.0f })
        {
            const char* sfx = dpi < 1.5f ? ".dpi1" : "";
            int qualitySet = -1;
            FrameRig rig(1280, 800, dpi);
            rig.showWorkspace("drive");
            struct Case { float peak; const char* name; const char* value; bool advice; };
            const Case cases[] = { { 0.40f, "40", "40 % of a core, ok", false },
                                   { 0.75f, "75", "75 % of a core, tight", true },
                                   { 0.95f, "95", "95 % of a core, over", true } };
            for (const Case& k : cases)
            {
                rig.peak = k.peak;
                rig.host->tick(30);
                CHECK_MSG(textOf(rig, "Load") == k.value, textOf(rig, "Load"));
                const std::string advice = textOf(rig, "Load warning");
                CHECK_MSG(k.advice == (advice == "This build is heavy for this machine at Full: Economy halves it"), advice);
                golden(std::string("frame.load.") + k.name + sfx, *rig.host);
            }
            // What a load changed of its file has that place over the advice, for twenty seconds (VER-E, 24 Dec), then the
            // advice again.
            {
                const std::string changed = "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE";
                const auto said = [&] {
                    for (const funkgui::A11yItem& it : rig.host->accessibility())
                        if (it.visible && it.bounds.y < 48.0f && !it.value.empty() && changed.rfind(it.value, 0) == 0)
                            return true;
                    return false;
                };
                rig.loads = 1;
                rig.loadSaid = { changed };
                rig.host->tick(5);
                CHECK(said() && textOf(rig, "Load warning") == "(none)");
                rig.host->tick(19 * 60);
                CHECK_MSG(said() && textOf(rig, "Load warning") == "(none)", "nineteen seconds on");
                // an engine that stopped goes before it (VER-E, 24 Dec), and gives the place back
                rig.engineSaid = { "the engine stopped: press start" };
                rig.host->tick(5);
                const auto stop = [&] {
                    for (const funkgui::A11yItem& it : rig.host->accessibility())
                        if (it.visible && it.value == "the engine stopped: press start")
                            return true;
                    return false;
                };
                CHECK_MSG(stop() && !said(), "the stop, not the load");
                rig.engineSaid.clear();
                rig.host->tick(5);
                CHECK_MSG(said() && !stop(), "the load again");
                rig.host->tick(2 * 60);
                CHECK_MSG(!said() && textOf(rig, "Load warning") != "(none)", "twenty-one seconds on");
            }
            // Dropouts, when the host counts any.
            rig.dropouts = 3;
            rig.host->tick(2);
            CHECK_MSG(textOf(rig, "Load") == "95 % of a core, over, dropouts: 3", textOf(rig, "Load"));
            if (dpi > 1.5f)
                picture("frame.load.dropouts", *rig.host);
            // QUALITY shows the settings; nothing switched the quality.
            CHECK(!rig.frame->settingsShown());
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Quality" && it.visible)
                    rig.host->click(it.bounds.centreX(), it.bounds.centreY());
            CHECK(rig.frame->settingsShown());
            CHECK(qualitySet == -1);
            // The load falls: the sentence stays while the peak is held (3 s), then goes by itself.
            rig.peak = 0.30f;
            rig.dropouts = 0;
            rig.host->tick(60);
            CHECK(textOf(rig, "Load warning") != "(none)");
            rig.host->tick(150);
            CHECK_MSG(textOf(rig, "Load warning") == "(none)", textOf(rig, "Load warning"));
            CHECK(textOf(rig, "Load") == "30 % of a core, ok");
        }
        // The verdict from the peak held three seconds: 89 % is tight, 90 over; a spike holds it, then it lets go.
        {
            tee::ui::LoadWatch w;
            w.step(0.1f, 0.89f);
            CHECK(w.verdict() == 0);
            w.step(0.1f, 0.90f);
            CHECK(w.verdict() == -1);
            for (int i = 0; i < 25; ++i)
                w.step(0.1f, 0.2f);
            CHECK(w.verdict() == -1);   // 2.5 s on: still held
            for (int i = 0; i < 10; ++i)
                w.step(0.1f, 0.2f);
            CHECK(w.verdict() == 1 && std::fabs(w.held() - 0.2f) < 1e-6f);
        }
        return 0;
    }

    // A low redline (D's e0bcf8f: a governed diesel's stated limiter is its redline, about 2000 rpm): the rev bar's
    // scale follows it (to 2500, numerals in hundreds), the red zone a fifth of it, the shift lights' spacing shrunk
    // with it (none lit at idle); a petrol with a 4500 rpm limiter to 5000 in thousands. The 6800 rpm demo keeps 8000.
    VIEW_TEST(testFrameRedline, "frame.redline")
    {
        constexpr double kRpm = 3.14159265358979323846 / 30.0;
        CHECK(tee::ui::look::rpmScale(6800.0).top == 8000.0 && tee::ui::look::rpmScale(7000.0).top == 8000.0);
        CHECK(tee::ui::look::rpmScale(8500.0).top == 10000.0);
        FrameRig rig(1280, 800, 2.0f);
        CHECK(rig.frame->rpmBar().scaleTop() == 8000.0);
        struct Case { double red, idle, near; double top; const char* name; };
        const Case cases[] = { { 2014.0, 700.0, 1990.0, 2500.0, "diesel" }, { 4500.0, 850.0, 4450.0, 5000.0, "petrol4500" } };
        for (const Case& k : cases)
        {
            rig.demo.engine.set("engine.redline", k.red * kRpm);
            rig.demo.engine.set("engine.speed", k.idle * kRpm);
            rig.showWorkspace("drive");
            rig.host->tick(30);
            CHECK_MSG(rig.frame->rpmBar().scaleTop() == k.top, std::to_string(rig.frame->rpmBar().scaleTop()));
            CHECK_MSG(rig.frame->rpmBar().lightsLit() == 0, k.name);
            rig.demo.engine.set("engine.speed", k.near * kRpm);
            rig.host->tick(30);
            CHECK_MSG(rig.frame->rpmBar().lightsLit() >= 4, k.name);
            picture(std::string("frame.redline.") + k.name, *rig.host);
        }
        return 0;
    }

    // The first launch's TRY FIRST card: the build's name and its notes' opening paragraph wrapped to the card, over
    // the stage's top right, never over START or the load meter, read by the accessibility list; closed for good by
    // its Close button or once the engine has been started and stopped. At 1100 x 700 and 1600 x 1000, densities 2
    // and 1.
    VIEW_TEST(testFrameTryFirst, "frame.tryfirst")
    {
        const std::string notes =
            "Try first: turn the key, then floor it on the dyno and watch the turbo spool in AIR; then open EXHAUST and "
            "hear the headers change as you shorten them. The builds in GARAGE are yours to change and keep.\n\n"
            "About this build: a 2.0 L turbocharged four with every model on.";
        const auto overlap = [](const funkgui::Rect& a, const funkgui::Rect& b) {
            return a.x < b.right() && b.x < a.right() && a.y < b.bottom() && b.y < a.bottom();
        };
        const auto itemOf = [](FrameRig& rig, const std::string& title) -> funkgui::A11yItem {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == title && it.visible)
                    return it;
            return {};
        };
        struct Size { int w, h; const char* name; };
        for (const Size& z : { Size{ 1100, 700, "small" }, Size{ 1600, 1000, "large" } })
            for (const float dpi : { 2.0f, 1.0f })
            {
                FrameRig rig(z.w, z.h, dpi);
                rig.showWorkspace("drive");
                CHECK(itemOf(rig, "Try first").title.empty());   // no notes: no card
                rig.notes = notes;
                rig.host->tick(4);
                const funkgui::A11yItem card = itemOf(rig, "Try first");
                CHECK_MSG(card.value.rfind("Demo V8. Try first: turn the key", 0) == 0, card.value);
                CHECK(card.value.find("About this build") == std::string::npos);   // the opening paragraph only
                CHECK(!overlap(card.bounds, rig.frame->startRect()));
                CHECK(!overlap(card.bounds, itemOf(rig, "Load").bounds));
                CHECK(rig.frame->stageRect().contains({ card.bounds.x, card.bounds.y }));
                CHECK(card.bounds.bottom() <= rig.frame->stageRect().bottom());
                // It covers nothing live: the workspace is laid out under it, every control and gauge of the stage clear.
                const tee::ui::Workspace& ws = rig.frame->workspace(rig.frame->shown());
                CHECK(!overlap(card.bounds, ws.stage()) && ws.stage().y >= card.bounds.bottom());
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.visible && it.title != "Try first" && it.title != "Close" && rig.frame->stageRect().contains({ it.bounds.centreX(), it.bounds.centreY() }))
                        CHECK_MSG(!overlap(card.bounds, it.bounds), it.title);
                golden(std::string("frame.tryfirst.") + z.name + (dpi < 1.5f ? ".dpi1" : ""), *rig.host);
                // Close: gone for good, the shell told once.
                const funkgui::A11yItem close = itemOf(rig, "Close");
                rig.host->click(close.bounds.centreX(), close.bounds.centreY());
                rig.host->tick(2);
                CHECK(itemOf(rig, "Try first").title.empty() && rig.tryFirstDone == 1);
            }
        // Started and stopped: closed by itself.
        {
            FrameRig rig(1280, 800, 1.0f);
            rig.demo.engine.set("engine.state", 0.0);
            rig.notes = notes;
            rig.host->tick(4);
            CHECK(!itemOf(rig, "Try first").title.empty());
            rig.demo.engine.set("engine.state", 2.0);
            rig.host->tick(4);
            CHECK(!itemOf(rig, "Try first").title.empty());   // running: still there
            rig.demo.engine.set("engine.state", 0.0);
            rig.host->tick(4);
            CHECK(itemOf(rig, "Try first").title.empty() && rig.tryFirstDone == 1);
        }
        // A long opening is cut at six lines with an ellipsis.
        {
            std::string longer;
            for (int i = 0; i < 40; ++i)
                longer += "turn the key and listen ";
            const std::vector<std::string> lines = tee::ui::TryFirstCard::wrap(longer, 300.0f);
            CHECK(static_cast<int>(lines.size()) == tee::ui::TryFirstCard::kMaxLines);
            CHECK(lines.back().size() >= 3 && lines.back().compare(lines.back().size() - 3, 3, "...") == 0);
        }
        return 0;
    }

    // The calibration bake in the status line on every workspace (the lead's ruling, 01:33): its stage in words while it
    // works, at the smallest window too; nothing once baked.
    VIEW_TEST(testFrameBake, "frame.bake")
    {
        const auto said = [](FrameRig& rig, const std::string& words) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.visible && (it.value.find(words) != std::string::npos || it.title.find(words) != std::string::npos))
                    return true;
            return false;
        };
        for (const float dpi : { 2.0f, 1.0f })
        {
            FrameRig rig(1100, 700, dpi);
            rig.showWorkspace("drive");
            rig.host->tick(2);
            CHECK(!said(rig, "Baking"));
            rig.spark = "baking cam";
            rig.host->tick(3);
            CHECK(said(rig, "Baking the cam"));
            rig.showWorkspace("dyno");
            CHECK(said(rig, "Baking the cam"));   // on every workspace
            rig.spark = "baking spark map again";
            rig.host->tick(3);
            CHECK(said(rig, "Baking the spark map again"));
            rig.spark = "baking cam 23 of 42";   // with card C's count
            rig.host->tick(3);
            CHECK(said(rig, "Baking the cam 23 of 42"));
            rig.spark = "checking spark map 3 of 9";   // card C's verified reuse: its own words, not "Baking"
            rig.host->tick(3);
            CHECK(said(rig, "Checking the calibration 3 of 9") && !said(rig, "Baking"));
            rig.spark = "checking calibration";       // no stage chosen yet
            rig.host->tick(3);
            CHECK(said(rig, "Checking the calibration"));
            rig.spark = "baking";
            rig.host->tick(3);
            CHECK(said(rig, "Baking the calibration"));
            rig.showWorkspace("drive");
            rig.spark = "baking spark map";
            rig.host->tick(3);
            golden(std::string("frame.bake") + (dpi < 1.5f ? ".dpi1" : ""), *rig.host);
            rig.spark = "baked";
            rig.host->tick(3);
            CHECK(!said(rig, "Baking"));
            rig.spark = "calibration checked";
            rig.host->tick(3);
            CHECK(!said(rig, "Baking") && !said(rig, "Checking"));
        }
        return 0;
    }

    // The bake across edits (card C's options 1 and 2, the owner's yes, 27 Nov; the words U1's): while the new tables bake
    // the engine plays on the ones from before the edit, said as information on a line of its own under the status line
    // (the label's ink, not a warning), and a bake waits for the edits to rest, its seconds said. Made-up states:
    // BakeStatus's words exact; both lines on any workspace at both window sizes, a reason dropped whole when short of
    // room; TUNE's line over its maps.
    VIEW_TEST(testFrameBakeStale, "frame.bake.stale")
    {
        using B = tee::ui::BakeStatus;
        const auto made = [](B::Phase ph, const char* stage, int done, int total, bool spark, bool cam) {
            B b;
            b.phase = ph;
            b.stage = stage;
            b.done = done;
            b.total = total;
            b.staleSpark = spark;
            b.staleCam = cam;
            return b;
        };
        const B rest = made(B::Phase::resting, "", 0, 0, true, true);
        CHECK_MSG(tee::ui::bakeLine(rest) == "Bakes in a moment", tee::ui::bakeLine(rest));
        CHECK_MSG(tee::ui::bakeStaleLine(rest) == "Old tables in use until baked", tee::ui::bakeStaleLine(rest));
        const B baking = made(B::Phase::baking, "spark map", 12, 80, true, true);
        CHECK_MSG(tee::ui::bakeLine(baking) == "Baking the spark map 12 of 80", tee::ui::bakeLine(baking));
        B restarted = made(B::Phase::baking, "spark map", 0, 80, true, true);
        restarted.restartedBy = "compression";
        CHECK_MSG(tee::ui::bakeLine(restarted) == "Baking the spark map 0 of 80   restarted: compression changed", tee::ui::bakeLine(restarted));
        B kept = made(B::Phase::baking, "cam", 3, 56, false, true);
        kept.kept = "spark map";
        CHECK_MSG(tee::ui::bakeLine(kept) == "Baking the cam 3 of 56   spark map kept, still current", tee::ui::bakeLine(kept));
        CHECK_MSG(tee::ui::bakeStaleLine(kept) == "Old cam in use until baked", tee::ui::bakeStaleLine(kept));
        CHECK(tee::ui::bakeStaleLine(made(B::Phase::baking, "spark map", 1, 80, true, false)) == "Old spark map in use until baked");
        B aside = baking;   // a stale table not fit (another build loaded): set aside, today's words alone
        aside.setAside = true;
        CHECK_MSG(tee::ui::bakeLine(aside) == "Baking the spark map 12 of 80" && tee::ui::bakeStaleLine(aside).empty(), tee::ui::bakeStaleLine(aside));
        CHECK(tee::ui::bakeLine(made(B::Phase::baked, "", 0, 0, false, false)).empty());
        // Never a count over its total (the owner's report, "Baking the cam 58 of 40"): the stage's name alone; a count
        // at its total is still said. (A guard: the count is card C's, host/src/Bake.cpp.) Fails under countOf without
        // its `b.done > b.total` test ("Baking the cam 58 of 40").
        CHECK_MSG(tee::ui::bakeLine(made(B::Phase::baking, "cam", 58, 40, false, true)) == "Baking the cam",
                  tee::ui::bakeLine(made(B::Phase::baking, "cam", 58, 40, false, true)));
        CHECK(tee::ui::bakeLine(made(B::Phase::baking, "cam", 40, 40, false, true)) == "Baking the cam 40 of 40");
        CHECK(tee::ui::bakeState(tee::ui::bakeStatusOf("baking cam 58 of 40")).find("58") == std::string::npos);
        CHECK(tee::ui::bakeStaleLine(made(B::Phase::baked, "", 0, 0, true, true)).empty());   // landed: nothing stale said
        CHECK(tee::ui::bakeLine(made(B::Phase::checked, "", 0, 0, false, false)).empty());
        CHECK(tee::ui::bakeLine(made(B::Phase::failed, "", 0, 0, false, false)) == "Calibration bake failed");
        // The old states, as a string, keep their words (frame.bake's).
        CHECK(tee::ui::bakeLine(tee::ui::bakeStatusOf("waiting to bake")) == "Bakes in a moment");
        CHECK(tee::ui::bakeLine(tee::ui::bakeStatusOf("baking cam 23 of 42")) == "Baking the cam 23 of 42");
        // Done, its tables not yet written (the host's Ready; C, 10 Dec): still working, in its own words.
        CHECK(tee::ui::bakeStatusOf("baked, to apply").phase == B::Phase::applying && tee::ui::bakeStatusOf("baked, to apply").working());
        CHECK_MSG(tee::ui::bakeLine(tee::ui::bakeStatusOf("baked, to apply")) == "Taking in the baked tables",
                  tee::ui::bakeLine(tee::ui::bakeStatusOf("baked, to apply")));

        // The status line and the line under it, on any workspace, at the largest and the smallest window; pictures at
        // both densities (out/ui/frame.bake.*.png). Short of room, a field goes whole, never part of one.
        const auto shown = [](FrameRig& rig, const std::string& words) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.visible && it.value.find(words) != std::string::npos)
                    return true;
            return false;
        };
        // A reason that joins a bake already on the line gets the room it would have had from the first (its tables set
        // aside, so that nothing else moves the line), and gives it back.
        {
            FrameRig rig(1400, 800, 1.0f);
            rig.bakeServed = true;
            rig.showWorkspace("drive");
            B why = restarted;
            why.setAside = true;
            rig.bake = why;
            rig.host->tick(3);
            CHECK(shown(rig, "restarted: compression changed"));
            const auto width = [&rig] {
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.value.rfind("Baking the spark map", 0) == 0)
                        return it.bounds.w;
                return 0.0f;
            };
            const float whole = width();
            rig.bake = aside;
            rig.host->tick(3);
            CHECK_MSG(width() < whole, "the room not given back: " + std::to_string(width()));
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(shown(rig, "restarted: compression changed") && width() == whole,
                      "a reason after the bake began: " + std::to_string(width()) + " of " + std::to_string(whole));
        }
        // The reason is read at the smallest window (the lead, 24 Dec), where the line has room for the count alone: on the
        // line under it, whole, the field of the longest name too; while old tables are in use, for its first seconds.
        {
            FrameRig rig(1100, 700, 1.0f);
            rig.bakeServed = true;
            rig.showWorkspace("drive");
            const auto lines = [&rig] {   // the two lines, each within its room, the second right under the first
                std::string all;
                funkgui::Rect first{};
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.visible && it.bounds.y < 48.0f && it.bounds.h == 14.0f && !it.value.empty()
                        && funkgui::text::width(funkgui::FontService::get().atlas(), it.value.c_str(), tee::ui::kWidgetSmall) <= it.bounds.w
                        && (first.isEmpty() || (it.bounds.x == first.x && it.bounds.y >= first.bottom())))
                    {
                        std::string line = it.value;   // (less the application's own words, last on the line)
                        if (const auto own = line.find("   demo engine"); own != std::string::npos)
                            line.erase(own);
                        all += (all.empty() ? "" : " / ") + line;
                        first = it.bounds;
                    }
                return all;
            };
            B why = aside;
            why.done = 72, why.total = 72;
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72", lines());
            why.restartedBy = "compression";
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Restarted: compression changed", lines());
            rig.host->tick(600);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Restarted: compression changed", "ten seconds on: " + lines());
            // begun by a change of QUALITY (B's reason), resting: nobody edited anything, and no word says so
            B quality = made(B::Phase::resting, "", 0, 0, false, false);
            quality.restartedBy = "QUALITY";
            rig.bake = quality;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Bakes in a moment / Restarted: QUALITY changed"
                          || lines() == "Bakes in a moment   restarted: QUALITY changed", lines());
            CHECK_MSG(lines().find("edit") == std::string::npos && rig.frame->waitingOn().find("edit") == std::string::npos,
                      lines() + "; " + rig.frame->waitingOn());
            // at QUALITY Economy, while the full-rate engine is compiled: a bake begun, no count yet, and its reason (C, 24 Dec)
            B preparing = made(B::Phase::preparing, "", 0, 0, false, false);
            rig.bake = preparing;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Preparing to bake", lines());
            CHECK_MSG(rig.frame->waitingOn() == "the bake (preparing to bake)", rig.frame->waitingOn());
            preparing.restartedBy = "compression";
            rig.bake = preparing;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Preparing to bake / Restarted: compression changed"
                          || lines() == "Preparing to bake   restarted: compression changed", lines());
            CHECK_MSG(rig.frame->waitingOn() == "the bake (preparing to bake, restarted: compression changed)", rig.frame->waitingOn());
            why.restartedBy = "Friction: rings and skirts by piston speed";
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Friction: rings and skirts by piston speed changed", lines());
            picture("frame.bake.reason.small", *rig.host);
            why.restartedBy.clear();
            why.kept = "spark map and cam";
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Spark map and cam kept, still current", lines());
            // old tables in use: the reason first, then which tables, and a new reason again
            why.kept.clear();
            why.setAside = false;
            why.restartedBy = "compression";
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Restarted: compression changed", lines());
            rig.host->tick(5 * 60);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Restarted: compression changed", "five seconds on: " + lines());
            rig.host->tick(static_cast<int>(1.5 * 60.0));
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Old tables in use until baked", lines());
            why.restartedBy = "bore";
            rig.bake = why;
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72 / Restarted: bore changed", lines());
            // the longest stage with no reason and no old tables: in what room there is, never the count without its total
            // (VER-E, 24 Dec: "Baking the spark map again 22 of")
            for (const int total : { 64, 128 })
            {
                rig.bake = made(B::Phase::baking, "spark map again", total == 64 ? 22 : 100, total, false, false);
                rig.host->tick(3);
                const std::string count = total == 64 ? " 22 of 64" : " 100 of 128";
                CHECK_MSG(lines() == "Baking spark map again" + count || lines() == "Baking the spark map again" + count
                              || lines() == "Baking" + count, lines());
                std::printf("  1100: %s\n", lines().c_str());
            }
            rig.bake = why;
            rig.host->tick(3);
            // and wide enough, all on the one line, with the tables under it, as it was
            rig.host->resize(1600, 900);
            rig.host->tick(3);
            CHECK_MSG(lines() == "Baking the spark map 72 of 72   restarted: bore changed / Old tables in use until baked", lines());
        }
        for (const float dpi : { 2.0f, 1.0f })
            for (const int w : { 1600, 1100 })
            {
                const std::string sfx = std::string(w == 1100 ? ".small" : "") + (dpi < 1.5f ? ".dpi1" : "");
                FrameRig rig(w, w == 1600 ? 1000 : 700, dpi);
                rig.bakeServed = true;
                rig.showWorkspace("drive");
                rig.bake = baking;
                rig.host->tick(3);
                CHECK_MSG(shown(rig, "Baking the spark map 12 of 80") && shown(rig, "Old tables in use until baked"), sfx);
                picture("frame.bake.stale" + sfx, *rig.host);
                rig.bake = rest;
                rig.host->tick(3);
                CHECK_MSG(shown(rig, "Bakes in a moment") && shown(rig, "Old tables in use until baked"), sfx);
                rig.bake = restarted;
                rig.showWorkspace("dyno");
                rig.host->tick(3);
                CHECK_MSG(shown(rig, "Baking the spark map 0 of 80"), sfx);
                CHECK_MSG(shown(rig, "estarted: compression changed") || !shown(rig, "estarted"), sfx);
                picture("frame.bake.restarted" + sfx, *rig.host);
                rig.bake = kept;
                rig.host->tick(3);
                if (w == 1100)   // (its reason has the second line first: below)
                    rig.host->tick(static_cast<int>(6.5 * 60.0));
                CHECK_MSG(shown(rig, "Baking the cam 3 of 56") && shown(rig, "Old cam in use until baked"), sfx);
                CHECK_MSG(shown(rig, "park map kept, still current") || !shown(rig, "kept"), sfx);
                std::printf("  %d at %.0f: the kept reason %s\n", w, dpi, shown(rig, "kept") ? "said" : "dropped (no room)");
                picture("frame.bake.kept" + sfx, *rig.host);
                // The ribbon (not on DRIVE or DYNO): its caption says the curve is on the old tables while they play.
                rig.showWorkspace("engine");
                rig.host->tick(3);
                CHECK_MSG(rig.frame->ribbonStaleCaption() == "ON THE OLD TABLES UNTIL BAKED", rig.frame->ribbonStaleCaption());
                picture("frame.bake.ribbon" + sfx, *rig.host);
                rig.bake = made(B::Phase::baked, "", 0, 0, false, false);   // landed: both lines and the caption go
                rig.host->tick(3);
                CHECK(!shown(rig, "Baking") && !shown(rig, "in use until baked") && rig.frame->ribbonStaleCaption().empty());
            }

        // TUNE over the knock limit and the intake cam: a table in use from before the edit says so after "in use".
        StageRig tune(tee::ui::makeTuneWorkspace, 1100, 700, 2.0f, 4.6);
        tee::ui::FrameServices svc;
        B now = baking;
        svc.bakeStatus = [&now] { return now; };
        tune.demo.ctx.services = &svc;
        tune.demo.engine.set("ecu.knockTable", 1.0);
        // a baked table (its Auto switch off), as a stale one in play always is: the map's own header agrees with the line
        if (const int kla = tune.demo.doc.find("ecu.maps.knockLimitAuto"); kla >= 0)
            tune.demo.doc.set(kla, 0.0);
        tee::ui::tuneChoose(*tune.ws, 7);
        tune.settle();
        std::string w = tee::ui::tuneBakeWords(*tune.ws);
        CHECK_MSG(w == "Knock limit: baking the spark map 12 of 80; old table in use", w);
        picture("tune.bake.stale", *tune.host);
        now.staleSpark = false;
        tune.settle();
        w = tee::ui::tuneBakeWords(*tune.ws);
        CHECK_MSG(w == "Knock limit: baking the spark map 12 of 80; in use", w);
        // No telemetry (no engine running, as in the application's bake before a start): the service's word says it.
        now.staleSpark = true;
        tune.demo.engine.forget("ecu.knockTable");
        tune.demo.ctx.live.reset();
        tune.settle();
        w = tee::ui::tuneBakeWords(*tune.ws);
        CHECK_MSG(w == "Knock limit: baking the spark map 12 of 80; old table in use", w);
        now = kept;   // the cam baking, its old table in use meanwhile
        const int camAuto = tune.demo.doc.find("ecu.maps.camInAuto");
        if (camAuto >= 0)
            tune.demo.doc.set(camAuto, 0.0);
        tee::ui::tuneChoose(*tune.ws, 3);
        tune.settle();
        w = tee::ui::tuneBakeWords(*tune.ws);
        CHECK_MSG(camAuto < 0 || w == "Intake cam: baking the cam 3 of 56; old table in use", w);
        return 0;
    }

    // Hover help (the owner's ask, 25 Nov): a dial on an inspector page, after a short rest of the pointer, shows its
    // label, its field's help and its range and default, beside it (never over it) and inside the window; it goes when
    // the pointer leaves. The cockpit's START says what it does; a control the keyboard reaches by Tab shows its help
    // too. At the smallest window, densities 2 and 1.
    VIEW_TEST(testFrameHelp, "frame.help")
    {
        const auto overlap = [](const funkgui::Rect& a, const funkgui::Rect& b) {
            return a.x < b.right() && b.x < a.right() && a.y < b.bottom() && b.y < a.bottom();
        };
        const auto inside = [](const funkgui::Rect& r, float w, float h) {
            return r.x >= 0.0f && r.y >= 0.0f && r.right() <= w && r.bottom() <= h && r.w > 40.0f && r.h > 20.0f;
        };
        for (const float dpi : { 2.0f, 1.0f })
        {
            const char* sfx = dpi < 1.5f ? ".dpi1" : "";
            FrameRig rig(1100, 700, dpi);
            AppFrame& f = *rig.frame;
            rig.showWorkspace("engine");
            // The field in sight: on the page that holds it (by its fields: a row only partly in view gives no
            // rectangle), Rows' filter brings it to the top.
            funkgui::Rect dial{};
            const int comp = rig.demo.doc.find("engine.compression");
            for (int p = 0; p < f.inspectorPageCount(); ++p)
            {
                f.showInspectorPage(p);
                rig.host->tick(2);
                dial = f.inspectorValueRect("engine.compression");
                if (const tee::ui::RowsPage* r = f.inspectorRows();
                    !dial.isEmpty() || (r != nullptr && std::find(r->fields().begin(), r->fields().end(), comp) != r->fields().end()))
                    break;
            }
            if (f.inspectorRows() != nullptr)
            {
                f.inspectorRows()->rows().setFilter("compression");
                rig.host->tick(5);
                dial = f.inspectorValueRect("engine.compression");
            }
            CHECK(!dial.isEmpty() && dial.bottom() <= f.inspectorRect().bottom());
            rig.host->moveTo(dial.centreX(), dial.centreY(), 2);
            rig.host->tick(10);
            const auto paneTip = [&f]() -> const tee::ui::Tooltip& {
                return f.inspectorRows() != nullptr ? f.inspectorRows()->tooltip() : f.inspector()->tooltip();
            };
            CHECK(!paneTip().shown());   // not before the rest
            rig.host->tick(30);
            const tee::ui::Tooltip& tip = paneTip();
            CHECK(tip.shown());
            const std::string text = tip.text();
            CHECK_MSG(text.find("Compression") != std::string::npos && text.find("volume at the bottom") != std::string::npos
                          && text.find("default 10") != std::string::npos && text.find("7") != std::string::npos,
                      text);
            CHECK(!overlap(tip.box(), dial) && inside(tip.box(), 1100.0f, 700.0f));
            golden(std::string("frame.help.dial") + sfx, *rig.host);
            rig.host->moveTo(f.stageRect().centreX(), f.stageRect().centreY(), 2);
            rig.host->tick(3);
            CHECK(!paneTip().shown());   // gone with the pointer
            // The cockpit's START.
            const funkgui::Rect st = f.startRect();
            rig.host->moveTo(st.centreX(), st.centreY(), 2);
            rig.host->tick(40);
            CHECK_MSG(f.tooltip().shown() && f.tooltip().text().find("starter") != std::string::npos, f.tooltip().text());
            CHECK(!overlap(f.tooltip().box(), st) && inside(f.tooltip().box(), 1100.0f, 700.0f));
            if (dpi > 1.5f)
                picture("frame.help.start", *rig.host);
        }
        // The keyboard: Tab onto the inspector's controls (Rows: Tab onto the rows, Down onto a row); the one focused
        // says its help after a shorter rest.
        {
            FrameRig rig(1280, 800, 1.0f);
            AppFrame& f = *rig.frame;
            rig.showWorkspace("engine");
            rig.host->moveTo(2.0f, 2.0f, 1);
            bool shown = false;
            for (int k = 0; k < 60 && !shown; ++k)
            {
                PRESS_KEYS(*rig.host, "tab");
                // Rows take the focus as one widget: Down picks its first row (J2's FieldInspector)
                if (f.inspectorRows() != nullptr && f.inspectorRows()->focus() >= 0 && f.inspectorRows()->rows().focusedField() < 0)
                    PRESS_KEYS(*rig.host, "down");
                rig.host->tick(30);
                shown = f.inspectorRows() != nullptr ? f.inspectorRows()->tooltip().shown()
                                                     : f.inspector() != nullptr && f.inspector()->tooltip().shown();
            }
            CHECK_MSG(shown, "no control reached by Tab showed its help");
        }
        return 0;
    }

    VIEW_TEST(testFrameGarage, "frame.garage")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("garage");
        // The garage has no Spec section: its column says so (not the settings in their place, which SETTINGS could not close).
        CHECK(!f.unitsShown() && f.inspectorPageCount() == 0 && !f.nothingLine().empty());
        const auto find = [&](const char* title) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == title)
                    return it.bounds;
            failAt(__FILE__, __LINE__, std::string("nothing called ") + title);
            return funkgui::Rect{};
        };
        const funkgui::Rect list = find("Builds");
        rig.host->click(list.centreX(), list.y + 11.0f + tee::ui::List::kRowH * 2.0f);   // the third row
        const funkgui::Rect load = find("Load");
        rig.host->click(load.centreX(), load.centreY());
        CHECK(rig.loaded == "Twin turbo");
        const funkgui::Rect name = find("Name");
        rig.host->click(name.right() - 20.0f, name.centreY());
        TYPE_TEXT(*rig.host, "My build\n");
        CHECK(rig.name == "My build");
        const funkgui::Rect save = find("Save as");
        rig.host->click(save.centreX(), save.centreY());
        CHECK(rig.saved.size() == 4);
        rig.demo.units.choose(tee::ui::Quantity::pressure, "psi");
        rig.host->tick(2);
        rig.showWorkspace("air");
        f.showInspectorPage(1);
        const int k = f.inspector()->params().findParam("boost.level");
        CHECK(k >= 0 && f.inspector()->params().info(k).unit == "psi");
        // The settings page from the top bar, anywhere (pictured at the smallest window).
        {
            FrameRig small(1100, 700, 1.0f);
            small.showWorkspace("valves");
            small.frame->showSettings(true);
            small.host->tick(5);
            CHECK(small.frame->settingsShown() && small.frame->ribbonRect().isEmpty());
            // Every unit's name whole at the smallest window: its label fits before its stepper's buttons.
            for (const tee::ui::Stepper* st : small.frame->unitSteppers())
            {
                const float room = st->minusRect().x - st->bounds().x - 4.0f;
                const float need = funkgui::text::width(funkgui::FontService::get().atlas(), tee::ui::upper(st->title()).c_str(),
                                                        tee::ui::kWidgetLabel);
                CHECK_MSG(st->shown() && need <= room && st->bounds().bottom() <= small.frame->inspectorRect().bottom(),
                          st->title() + ": needs " + std::to_string(need) + " px, has " + std::to_string(room));
            }
            // ENGINE START: warm lit; Cold chosen, lit, and told to the shell (taken from the next launch).
            {
                const auto itemOf = [&](const std::string& title) {
                    for (const funkgui::A11yItem& it : small.host->accessibility())
                        if (it.title == title && it.visible)
                            return it;
                    return funkgui::A11yItem{};
                };
                const funkgui::A11yItem warm = itemOf("Warm"), cold = itemOf("Cold");
                CHECK(!warm.title.empty() && !cold.title.empty() && !small.cold);
                small.host->click(cold.bounds.centreX(), cold.bounds.centreY());
                small.host->tick(2);
                CHECK(small.cold);
                small.host->click(warm.bounds.centreX(), warm.bounds.centreY());
                small.host->tick(2);
                CHECK(!small.cold);
                small.host->moveTo(5.0f, 5.0f, 1);
                small.host->tick(40);   // the hovers' eases land
            }
            golden("frame.settings.dpi1", *small.host);
        }
        const funkgui::Rect u = find("Settings");
        rig.host->click(u.centreX(), u.centreY());
        CHECK(f.unitsShown() && f.inspector() == nullptr);
        rig.host->click(u.centreX(), u.centreY());
        CHECK(!f.unitsShown() && f.inspector() != nullptr);
        return 0;
    }

    // The ribbon: under the inspector but on DYNO and DRIVE; an edit brings a new curve with the old one ghosted; it
    // folds to its title row and the inspector takes the room.
    VIEW_TEST(testFrameRibbon, "frame.ribbon")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("valves");
        CHECK(!f.ribbonRect().isEmpty());
        rig.showWorkspace("dyno");
        CHECK(f.ribbonRect().isEmpty());
        rig.showWorkspace("drive");
        CHECK(f.ribbonRect().isEmpty());
        rig.showWorkspace("air");
        const double before = rig.demo.engine.predicted().peakTorque().value;
        CHECK(rig.demo.engine.before().empty());
        f.showInspectorPage(1);
        rig.host->tick(2);
        const std::uint64_t asked = rig.demo.engine.requests();
        CHECK(rig.dragField("boost.level", 60.0f, 10));
        rig.host->tick(60);
        CHECK(rig.demo.engine.requests() == asked + 1);   // one drag of many steps: one curve asked for, after its quiet
        CHECK(!rig.demo.engine.before().empty() && rig.demo.engine.predicted().peakTorque().value > before);
        golden("frame.ribbon", *rig.host);
        const auto plotText = [&] {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Predicted torque and power")
                    return it.value;
            return std::string("(none)");
        };
        CHECK(plotText().find("KNOCK") == std::string::npos && rig.demo.engine.predicted().knockCount() == 0);
        // Knock-limited points (card C's): the demo knocks past 160 kPa of boost from 4500 rpm; ringed on the plot, the
        // span and retard in the title row's words and in the plot's accessible text.
        {
            const int bf = rig.demo.doc.find("boost.level");
            rig.demo.doc.beginGesture();
            rig.demo.doc.set(bf, 190e3);
            rig.demo.doc.endGesture();
            rig.host->tick(60);
            const tee::ui::DynoTrace& d = rig.demo.engine.predicted();
            CHECK(d.knockCount() > 0 && !d.knockLimited(0));
            std::size_t last = d.speed.size() - 1;
            CHECK_MSG(d.knockText(last) == "knock-limited, retard 6 to 10 deg", d.knockText(last));
            CHECK_MSG(plotText().find("; KNOCK-LIMITED 4500-7000 RPM, RETARD 1 TO 10 DEG") != std::string::npos, plotText());
            picture("frame.ribbon.knock", *rig.host);
            // Unsettled points (card C's torqueSe, settledCycles; the demo's from 185 kPa: 6250 rpm unsure, 6500 not
            // settled): an open square each on the torque curve, the speeds in the plot's accessible text.
            CHECK(d.unsettledAt(d.speed.size() - 4) && d.unsettledAt(d.speed.size() - 3) && !d.unsettledAt(d.speed.size() - 5));
            CHECK_MSG(plotText().find("; unsettled at 6250 rpm; unsettled at 6500 rpm") != std::string::npos, plotText());
            golden("frame.ribbon.unsettled", *rig.host);
        }
        const float open = f.inspectorRect().h;
        f.foldRibbon(true);
        rig.host->tick(2);
        CHECK(f.ribbonRect().h == AppFrame::kRibbonFoldedH && f.inspectorRect().h > open);
        return 0;
    }

    // From 1100 x 700 up: nothing leaves the window, the rail narrows under 1280, the stage keeps its room.
    VIEW_TEST(testFrameSizes, "frame.sizes")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        for (const auto& [w, h] : { std::pair{ 1100, 700 }, std::pair{ 1279, 760 }, std::pair{ 1600, 1000 }, std::pair{ 2560, 1440 } })
        {
            CHECK(rig.host->resize(w, h));
            rig.host->tick(5);
            CHECK(f.width() == w && f.height() == h);
            CHECK((f.railWidth() < AppFrame::kRailW) == (w < 1280));
            CHECK(f.railRect(10).bottom() <= f.cockpitRect().y);
            CHECK(f.pedalRect(2).right() <= static_cast<float>(w));
            CHECK(f.stageRect().w >= 560.0f && f.stageRect().h >= 500.0f);
            CHECK(f.rpmBar().bounds().w >= 240.0f);
            CHECK(f.inspectorRect().right() <= static_cast<float>(w) + 0.5f);
        }
        CHECK(rig.host->resize(800, 500));          // held at the smallest
        rig.host->tick(2);
        CHECK(f.width() == AppFrame::kMinW && f.height() == AppFrame::kMinH);
        return 0;
    }

    // At rest (the engine off, nothing pressed), no frame is wanted; a field's change, a live value's or a press wants
    // one.
    VIEW_TEST(testFrameIdle, "frame.idle")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.demo.engine.set("engine.state", 0.0);
        rig.host->move(5000.0f, 5000.0f);
        rig.host->settle();
        TEE_DRAW(*rig.host);
        rig.host->tick(3);
        CHECK(!f.wantsFullRate());
        CHECK(!f.needsDraw());
        rig.demo.engine.set("engine.speed", 100.0);
        rig.host->tick(1);
        CHECK(f.needsDraw());
        rig.host->settle();
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK(!f.needsDraw());
        const int fld = rig.demo.doc.find("exhaust.muffler");
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(fld, 0.9);
        rig.demo.doc.endGesture();
        rig.host->tick(1);
        CHECK(f.needsDraw());
        rig.host->settle();
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK(!f.needsDraw());
        rig.host->click(f.railRect(2).centreX(), f.railRect(2).centreY());
        CHECK(f.needsDraw());
        return 0;
    }

    // Keyboard and screen reader: every control of the frame is named, in every workspace (U1's own pages fail the
    // test; another package's stage is said, its own test's to fail); Tab reaches the rail and the inspector's controls
    // with the focus drawn, and Enter on a rail button shows its workspace.
    // A game controller's commands (kit/gui/EditCommand.h; the owner's card, 26 Nov), on the headless frame: from a cold
    // frame the first row command lands on a row (RowsPage::focusFirst), a nudge moves its value and undo and redo are
    // the buttons'; the workspaces walk in the rail's order and wrap; the pages stop at their ends; back closes the
    // settings; every command false while a question is open. (A table's page and back from it: build.edit.table, on
    // the real Spec, whose rows hold tables; the demo's do not.)
    VIEW_TEST(testFrameEdit, "frame.edit")
    {
        using tee::ui::EditCommand;
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        tee::ui::RowsPage* rows = f.inspectorRows();
        const int made = f.inspectorMade();
        CHECK(rows != nullptr);
        if (rows == nullptr)
            return 0;
        // Cold: nothing focused; the first press lands on a row (focusFirst, then a row down).
        CHECK(rows->focus() < 0);
        CHECK(f.edit(EditCommand::rowDown));
        rig.host->tick(2);
        // The kept pointer is good only while the pages are not made again (told by the count, never an address: X-082).
        CHECK_MSG(f.inspectorMade() == made, "the inspector was made again under a row command");
        if (f.inspectorMade() != made)
            return 0;
        CHECK(rows->focus() >= 0);
        int field = rows->rows().focusedField();
        for (int k = 0; k < 40 && (field < 0 || rig.demo.doc.info(field).kind != tee::ui::FieldKind::number); ++k)
        {
            CHECK(f.edit(EditCommand::rowDown));
            field = rows->rows().focusedField();
        }
        CHECK_MSG(field >= 0, "no number reached by rowDown on ENGINE's first page");
        if (field >= 0)
        {
            // A nudge moves the focused value; the frame's undo and redo are the buttons'.
            const double was = rig.demo.doc.get(field);
            CHECK(f.edit(EditCommand::valueUp));
            rig.host->tick(2);
            const double up = rig.demo.doc.get(field);
            CHECK_MSG(up != was, rig.demo.doc.info(field).path + " did not move");
            CHECK(f.edit(EditCommand::undo) && rig.demo.doc.get(field) == was);
            CHECK(f.edit(EditCommand::redo) && rig.demo.doc.get(field) == up);
        }
        // The workspaces: the rail's order, wrapping at both ends.
        const int n = f.workspaceCount(), engine = f.shown();
        CHECK(f.edit(EditCommand::workspaceNext) && f.shown() == (engine + 1) % n);
        CHECK(f.edit(EditCommand::workspacePrev) && f.shown() == engine);
        f.show(n - 1);
        rig.host->tick(2);
        CHECK(f.edit(EditCommand::workspaceNext) && f.shown() == 0);
        CHECK(f.edit(EditCommand::workspacePrev) && f.shown() == n - 1);
        // The pages: back to the first, then false; forward to the last, then false.
        rig.showWorkspace("engine");
        const int pages = f.inspectorPageCount();
        while (f.inspectorPageIndex() > 0)
            CHECK(f.edit(EditCommand::pagePrev));
        CHECK(!f.edit(EditCommand::pagePrev));
        for (int p = 1; p < pages; ++p)
            CHECK(f.edit(EditCommand::pageNext) && f.inspectorPageIndex() == p);
        CHECK(!f.edit(EditCommand::pageNext) && f.inspectorPageIndex() == pages - 1);
        rig.showWorkspace("engine");
        // The settings: no rows to take a row's command; back closes them.
        f.showSettings(true);
        rig.host->tick(2);
        CHECK(!f.edit(EditCommand::rowDown) && !f.edit(EditCommand::pageNext));
        CHECK(f.edit(EditCommand::back) && !f.settingsShown());
        // A question open: every command is false, the walk too.
        std::future<bool> answer = f.ask("A question", "YES", "NO");
        rig.host->tick(2);
        CHECK(f.askOpen());
        const int at = f.shown();
        for (int c = 0; c < tee::ui::kEditCommands; ++c)
            CHECK_MSG(!f.edit(static_cast<EditCommand>(c)), tee::ui::editCommandName(static_cast<EditCommand>(c)));
        CHECK(f.shown() == at);
        return 0;
    }

    VIEW_TEST(testFrameKeys, "frame.keys")
    {
        {
            FrameRig rig;
            for (const char* id : kIds)
            {
                rig.showWorkspace(id);
                const std::string unnamed = unnamedControls(*rig.host);
                CHECK_MSG(unnamed.empty(), std::string(id) + ":\n" + unnamed);
            }
        }
        {
            FrameRig real(1280, 800, 2.0f, 4.6, false);
            for (const char* id : kIds)
            {
                real.showWorkspace(id);
                const std::string unnamed = unnamedControls(*real.host);
                if (!unnamed.empty())
                    std::printf("  note (%s's stage): %s", id, unnamed.c_str());
            }
        }
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("air");
        // Tab from nothing: the frame's items in turn (the rail first), then the inspector's controls.
        bool rail = false, inspector = false;
        for (int k = 0; k < 120 && !(rail && inspector); ++k)
        {
            PRESS_KEYS(*rig.host, "tab");
            rail = rail || f.railFocus() >= 0;
            inspector = inspector || (f.inspectorRows() != nullptr ? f.inspectorRows()->focus() >= 0
                                                                   : f.inspector() != nullptr && f.inspector()->focus() >= 0);
        }
        CHECK(rail && inspector);
        // Enter on a rail button shows its workspace.
        FrameRig again;
        for (int k = 0; k < 120 && again.frame->railFocus() != 3; ++k)
            PRESS_KEYS(*again.host, "tab");
        CHECK(again.frame->railFocus() == 3);
        PRESS_KEYS(*again.host, "return");
        again.host->tick(5);
        CHECK(again.frame->shown() == 3);
        return 0;
    }

    std::string lower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    // Every workspace's golden at 1280 x 800 (density 2 and 1), and the contact sheets out/ui/sheet.frame.png (density 2)
    // and sheet.frame.dpi1.png: each workspace at 1100 x 700 and 1600 x 1000, two workspaces a row.
    void sheet(float dpi, const std::string& file)
    {
        const std::vector<std::pair<int, int>> sizes = { { 1100, 700 }, { 1600, 1000 } };
        constexpr int kTileW = 640, kTileH = 400, kGap = 14, kPerRow = 2, kCount = 11;
        const int sheetW = kPerRow * (2 * kTileW + kGap) + (kPerRow + 1) * kGap * 2;
        const int rows = (kCount + kPerRow - 1) / kPerRow;
        const int sheetH = rows * (kTileH + kGap * 2) + kGap * 2;
        funkgui::Image out;
        out.w = sheetW;
        out.h = sheetH;
        out.rgba.assign(static_cast<std::size_t>(sheetW) * static_cast<std::size_t>(sheetH) * 4, 0);
        for (std::size_t i = 0; i < out.rgba.size(); i += 4)
            out.rgba[i] = out.rgba[i + 1] = out.rgba[i + 2] = 8, out.rgba[i + 3] = 255;
        for (std::size_t z = 0; z < sizes.size(); ++z)
        {
            FrameRig rig(sizes[z].first, sizes[z].second, dpi, 4.6, false);   // the real rail
            for (int s = 0; s < kCount; ++s)
            {
                rig.showWorkspace(kIds[s]);
                const funkgui::Image img = funkgui::rasterise(TEE_DRAW(*rig.host), funkgui::FontService::get().atlas(), 1);
                const int col = s % kPerRow, row = s / kPerRow;
                const int ox = kGap * 2 + col * (2 * kTileW + kGap + kGap * 2) + static_cast<int>(z) * (kTileW + kGap);
                const int oy = kGap * 2 + row * (kTileH + kGap * 2);
                const double sx = static_cast<double>(img.w) / kTileW, sy = static_cast<double>(img.h) / kTileH;
                const double sc = std::max(sx, sy);       // keep the aspect: letterboxed in its tile
                for (int y = 0; y < kTileH; ++y)
                    for (int x = 0; x < kTileW; ++x)
                    {
                        const int x0 = static_cast<int>(x * sc), x1 = std::max(x0 + 1, static_cast<int>((x + 1) * sc));
                        const int y0 = static_cast<int>(y * sc), y1 = std::max(y0 + 1, static_cast<int>((y + 1) * sc));
                        if (x0 >= img.w || y0 >= img.h)
                            continue;
                        unsigned sum[3] = { 0, 0, 0 }, n = 0;
                        for (int yy = y0; yy < y1 && yy < img.h; ++yy)
                            for (int xx = x0; xx < x1 && xx < img.w; ++xx)
                            {
                                const std::size_t k = (static_cast<std::size_t>(yy) * static_cast<std::size_t>(img.w) + static_cast<std::size_t>(xx)) * 4;
                                for (int ch = 0; ch < 3; ++ch)
                                    sum[ch] += img.rgba[k + static_cast<std::size_t>(ch)];
                                ++n;
                            }
                        const std::size_t d = (static_cast<std::size_t>(oy + y) * static_cast<std::size_t>(sheetW) + static_cast<std::size_t>(ox + x)) * 4;
                        for (int ch = 0; ch < 3; ++ch)
                            out.rgba[d + static_cast<std::size_t>(ch)] = static_cast<uint8_t>(n > 0 ? sum[ch] / n : 0);
                        out.rgba[d + 3] = 255;
                    }
            }
        }
        const std::string path = (outDir() / file).string();
        CHECK_MSG(tee::test::writePng(out, path), path);
        std::printf("  contact sheet: %s (software rasteriser, density %g; each row: two workspaces, each at 1100 x 700 then "
                    "1600 x 1000)\n", path.c_str(), static_cast<double>(dpi));
    }

    // The goldens of U1's own slots (placeholders and DRIVE) at densities 2 and 1: they move only with U1's work.
    VIEW_TEST(testFrameSheet, "frame.sheet")
    {
        for (const float dpi : { 2.0f, 1.0f })
        {
            FrameRig rig(1280, 800, dpi);
            for (const char* id : kIds)
            {
                rig.showWorkspace(id);
                golden("frame." + lower(id) + (dpi < 1.5f ? ".dpi1" : ""), *rig.host);
            }
        }
        return 0;
    }

    // Pictures, no checks (labelled nightly by its name's ".pictures": the soak tier makes them at every push, the
    // default run leaves them out, 01-rules.md section 3): the real rail, whatever is registered, at 1280 x 800; the
    // paper theme once; the contact sheets (every workspace at 1100 x 700 and 1600 x 1000, densities 2 and 1).
    VIEW_TEST(testFramePictures, "frame.pictures")
    {
        FrameRig real(1280, 800, 2.0f, 4.6, false);
        for (const char* id : kIds)
        {
            real.showWorkspace(id);
            picture("frame.real." + lower(id), *real.host);
        }
        {
            FrameRig rig(1280, 800, 2.0f);
            funkgui::HeadlessHost paper(*rig.frame, 1, 2.0f);
            paper.tick(5);
            picture("frame.engine.paper", paper);
        }
        sheet(2.0f, "sheet.frame.png");
        sheet(1.0f, "sheet.frame.dpi1.png");
        return 0;
    }
}

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    // The item of `role` titled `title`: its bounds (empty: none shown).
    funkgui::Rect boundsOf(funkgui::HeadlessHost& host, const std::string& title, funkgui::A11yRole role)
    {
        for (const funkgui::A11yItem& it : host.accessibility())
            if (it.title == title && it.role == role)
                return it.bounds;
        return {};
    }
    bool clickOn(funkgui::HeadlessHost& host, const std::string& title, funkgui::A11yRole role = funkgui::A11yRole::button)
    {
        const funkgui::Rect r = boundsOf(host, title, role);
        if (r.isEmpty())
            return false;
        host.click(r.centreX(), r.centreY());
        host.tick(20);
        return true;
    }
    std::string allText(funkgui::HeadlessHost& host)
    {
        std::string out;
        for (const funkgui::A11yItem& it : host.accessibility())
            out += it.title + "|" + it.value + "|" + it.description + "\n";
        return out;
    }

    // The settings' CLAUDE DESKTOP row (card A's switch; the lead's ask, 25 Nov): off by default ("the app listens on
    // nothing"), Allow turns it on and the line follows the status (Session::statusNote), a refusal leaves it off and
    // says why in words; with no assistant served, no row.
    VIEW_TEST(testFrameDesktop, "frame.desktop")
    {
        {
            FrameRig bare(1100, 700, 2.0f);
            bare.frame->showSettings(true);
            bare.host->tick(20);
            CHECK(bare.frame->desktopLine().empty() && boundsOf(*bare.host, "Allow", funkgui::A11yRole::button).isEmpty());
        }
        FrameRig rig(1100, 700, 2.0f, 4.6, true, true);
        rig.frame->showSettings(true);
        rig.host->tick(20);
        CHECK_MSG(rig.frame->desktopLine() == "Off: the app listens on nothing.", rig.frame->desktopLine());
        CHECK_MSG(rig.frame->wheelLine() == "Off: the wheel is not read.", rig.frame->wheelLine());
        // Nothing over the cockpit at the smallest window, the row added: every unit's stepper shown lies in the room (the
        // page scrolls to the others: frame.clutch).
        for (const tee::ui::Stepper* st : rig.frame->unitSteppers())
            CHECK_MSG(!st->shown() || st->bounds().bottom() <= rig.frame->inspectorRect().bottom() + 0.5f,
                      std::to_string(st->bounds().bottom()));
        golden("frame.desktop.off", *rig.host);
        CHECK(clickOn(*rig.host, "Allow") && rig.desktop);
        CHECK_MSG(rig.frame->desktopLine() == "Allowed", rig.frame->desktopLine());
        rig.status = "Claude Desktop connected, 3 changes";
        rig.host->tick(5);
        CHECK_MSG(rig.frame->desktopLine() == "Connected, 3 changes", rig.frame->desktopLine());
        // WHEEL on: card B's words under it.
        rig.wheelSays = "set the switch on the wheel to PS3";
        CHECK(clickOn(*rig.host, "On") && rig.wheel);
        CHECK_MSG(rig.frame->wheelLine() == rig.wheelSays, rig.frame->wheelLine());
        golden("frame.desktop.connected", *rig.host);
        CHECK(clickOn(*rig.host, "Deny") && !rig.desktop);
        rig.refuseWith = "another app has Claude Desktop's link";
        CHECK(clickOn(*rig.host, "Allow") && !rig.desktop);
        CHECK_MSG(rig.frame->desktopLine() == "Not allowed: another app has Claude Desktop's link", rig.frame->desktopLine());
        golden("frame.desktop.refused", *rig.host);
        return 0;
    }

    // The settings' CLUTCH row (card B's three-way input::ClutchMode; the lead's ruling, 27 Nov): three buttons across the
    // column under its heading, the mode lit; a click sets the hook; the line under them is the hook's, whole, for the mode
    // set; a change made elsewhere (B's F9 item) lights its button. With no hooks served, no row.
    // And the settings page SCROLLS where its rows do not fit (the lead's ruling (C), 27 Nov): at 1100 x 700 with every row
    // served it does, at 1600 x 1000 it does not (offset 0, every layout as before); nothing shown outside the room; the
    // wheel by the inspector's own rule (over a stepper's value box one notch changes its unit and the page does not move;
    // elsewhere it scrolls, a trackpad's small deltas by funkgui::scroll::wheelPx with the Rows' row height, the speed
    // mended on 26 Nov); Tab brings the next stop scrolled out into view and focuses it; reopened or resized, at the top.
    VIEW_TEST(testFrameClutch, "frame.clutch")
    {
        {
            FrameRig bare(1100, 700, 2.0f, 4.6, true, true);
            bare.frame->showSettings(true);
            bare.host->tick(20);
            CHECK(bare.frame->clutchLine().empty() && boundsOf(*bare.host, "Automatic", funkgui::A11yRole::button).isEmpty());
        }
        // Every settings widget shown lies wholly in the room.
        const auto allInRoom = [](FrameRig& rig) {
            const funkgui::Rect room = rig.frame->inspectorRect();
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.visible && it.bounds.x >= room.x && it.bounds.right() <= room.right() + 0.5f && it.bounds.y < room.bottom()
                    && it.bounds.bottom() > room.y && (it.bounds.y < room.y - 0.5f || it.bounds.bottom() > room.bottom() + 0.5f))
                    return false;
            return true;
        };
        for (const int w : { 1600, 1100 })
            for (const float dpi : { 2.0f, 1.0f })
            {
                const std::string sfx = std::string(w == 1100 ? ".small" : "") + (dpi < 1.5f ? ".dpi1" : "");
                FrameRig rig(w, w == 1100 ? 700 : 1000, dpi, 4.6, true, true, true);
                AppFrame& f = *rig.frame;
                f.showSettings(true);
                rig.host->tick(20);
                CHECK_MSG(f.clutchLine() == rig.clutchSays[0], f.clutchLine());
                CHECK(f.clutchLit() == 0);
                CHECK_MSG(allInRoom(rig), sfx);
                picture("frame.clutch" + sfx, *rig.host);
                CHECK(clickOn(*rig.host, "Automatic") && rig.clutchMode == 1);
                CHECK_MSG(f.clutchLine() == rig.clutchSays[1] && f.clutchLit() == 1, f.clutchLine());
                CHECK(clickOn(*rig.host, "Yours") && rig.clutchMode == 2 && f.clutchLit() == 2);
                CHECK(clickOn(*rig.host, "Shifter's") && rig.clutchMode == 0);
                rig.clutchMode = 1;   // set elsewhere (B's F9 item): the row follows
                rig.host->tick(3);
                CHECK(f.clutchLit() == 1 && f.clutchLine() == rig.clutchSays[1]);
                const funkgui::Rect room = f.inspectorRect();
                if (w == 1600)
                {
                    CHECK_MSG(f.settingsScrollMax() == 0.0f, std::to_string(f.settingsScrollMax()));   // it fits: no scroll
                    continue;
                }
                // 1100 x 700, every row: it scrolls.
                CHECK_MSG(f.settingsScrollMax() > 0.0f, sfx);
                const tee::ui::Stepper* last = f.unitSteppers().back();
                CHECK(!last->shown());   // out of the room at the top of the page
                // A trackpad's small delta: the page moves by exactly the inspector's amount for it.
                const float sx = room.x + 16.0f, sy = room.y + room.h * 0.5f;   // a heading's or a label's place, no value box
                const float px = funkgui::scroll::wheelPx(-0.05f, true, tee::ui::FieldInspector::kWheelRowH);
                rig.host->wheel(sx, sy, -0.05f, true);
                rig.host->tick(2);
                CHECK_MSG(std::fabs(f.settingsScroll() - std::min(-px, f.settingsScrollMax())) < 0.01f,
                          std::to_string(f.settingsScroll()) + " against " + std::to_string(-px));
                // A mouse wheel to the bottom: the last unit in the room, nothing shown past it.
                for (int k = 0; k < 40 && f.settingsScroll() < f.settingsScrollMax(); ++k)
                {
                    rig.host->wheel(sx, sy, -1.0f);
                    rig.host->tick(1);
                }
                CHECK_MSG(f.settingsScroll() == f.settingsScrollMax(), std::to_string(f.settingsScroll()));
                CHECK(last->shown() && last->bounds().bottom() <= room.bottom() + 0.5f);
                CHECK_MSG(allInRoom(rig), sfx + " at the bottom");
                picture("frame.clutch.bottom" + sfx, *rig.host);
                // One notch over the last stepper's value box, once the scroll has rested: its unit changes, the page does not move.
                rig.host->tick(32);
                const std::string unitsBefore = rig.demo.units.save();
                const float atBottom = f.settingsScroll();
                const funkgui::Rect vb{ last->minusRect().right(), last->minusRect().y, last->plusRect().x - last->minusRect().right(),
                                        last->minusRect().h };
                rig.host->wheel(vb.centreX(), vb.centreY(), 1.0f);
                rig.host->tick(2);
                CHECK_MSG(rig.demo.units.save() != unitsBefore, "the unit did not change");
                CHECK_MSG(f.settingsScroll() == atBottom, std::to_string(f.settingsScroll()));
                // Opened again (SETTINGS pressed): at the top.
                f.showSettings(true);
                rig.host->tick(5);
                CHECK_MSG(f.settingsScroll() == 0.0f, std::to_string(f.settingsScroll()));
                // Tab from the top through every stop: each focused stop is shown whole in the room, and the last unit
                // is reached (the page scrolled to it).
                bool reached = false;
                for (int k = 0; k < 60 && !reached; ++k)
                {
                    PRESS_KEYS(*rig.host, "tab");
                    rig.host->tick(1);
                    if (f.focus() >= 0)
                    {
                        const tee::ui::Item& it = f.item(f.focus());
                        CHECK_MSG(it.shown(), "Tab focused a stop not shown");
                        reached = static_cast<const tee::ui::Item*>(last) == &it;
                    }
                }
                CHECK_MSG(reached && f.settingsScroll() > 0.0f, "Tab never reached the last unit");
                CHECK(allInRoom(rig));
                // Resized: at the top.
                const bool resized = rig.host->resize(1120, 720);
                rig.host->tick(3);
                CHECK(resized);
                CHECK_MSG(f.settingsScroll() == 0.0f, std::to_string(f.settingsScroll()));
            }
        return 0;
    }

    // The settings page's scroll against a press and a focus (the lead's question, 27 Nov), at 1100 x 700 with every row:
    // - a press held while the wheel turns: the page does not move under it (the wheel is not taken), and the press ends
    //   as a click where it began (the button fires once, on its release, as anywhere; the wheel turned under the pointer);
    // - a focused stop scrolled out of the room keeps the focus, unseen; the first key it takes brings it in whole, then
    //   does its work (no unit is changed out of sight);
    // - a press on a stepper (its step taken on the press), the window resized under it (the page back at its top, the
    //   stepper out of the room): its release does nothing more.
    VIEW_TEST(testFrameSettingsHeld, "frame.settings.held")
    {
        FrameRig rig(1100, 700, 2.0f, 4.6, true, true, true);
        AppFrame& f = *rig.frame;
        f.showSettings(true);
        rig.host->tick(20);
        const funkgui::Rect room = f.inspectorRect();
        CHECK(f.settingsScrollMax() > 0.0f);
        const float sx = room.x + 16.0f, sy = room.y + room.h * 0.5f;
        // A press held on "Yours", the wheel turned under it: the page stays, the release clicks.
        const funkgui::Rect yours = boundsOf(*rig.host, "Yours", funkgui::A11yRole::button);
        CHECK(!yours.isEmpty());
        rig.host->press(yours.centreX(), yours.centreY());
        rig.host->tick(1);
        for (int k = 0; k < 4; ++k)
        {
            rig.host->wheel(yours.centreX(), yours.centreY(), -1.0f);
            rig.host->tick(1);
        }
        CHECK_MSG(f.settingsScroll() == 0.0f, "the page moved under a press: " + std::to_string(f.settingsScroll()));
        rig.host->release();
        rig.host->tick(2);
        CHECK_MSG(rig.clutchMode == 2, "the press did not end as a click: " + std::to_string(rig.clutchMode));
        // Released, the wheel scrolls again.
        rig.host->wheel(sx, sy, -1.0f);
        rig.host->tick(1);
        CHECK(f.settingsScroll() > 0.0f);
        // The last unit focused (a press on its value), then the page wheeled back to its top: focused, out of sight.
        for (int k = 0; k < 40 && f.settingsScroll() < f.settingsScrollMax(); ++k)
        {
            rig.host->wheel(sx, sy, -1.0f);
            rig.host->tick(1);
        }
        tee::ui::Stepper* last = f.unitSteppers().back();
        CHECK(last->shown());
        const funkgui::Rect m = last->minusRect(), pl = last->plusRect();
        rig.host->click((m.right() + pl.x) * 0.5f, m.centreY());
        rig.host->tick(2);
        CHECK(f.focus() >= 0 && &f.item(f.focus()) == static_cast<tee::ui::Item*>(last));
        for (int k = 0; k < 40 && f.settingsScroll() > 0.0f; ++k)
        {
            rig.host->wheel(sx, sy, 1.0f);
            rig.host->tick(1);
        }
        CHECK(f.settingsScroll() == 0.0f && !last->shown());
        CHECK_MSG(f.focus() >= 0 && &f.item(f.focus()) == static_cast<tee::ui::Item*>(last), "the focus left the stop");
        const std::string before = rig.demo.units.save();
        PRESS_KEYS(*rig.host, "up");
        rig.host->tick(2);
        CHECK_MSG(last->shown() && last->bounds().y >= room.y - 0.5f && last->bounds().bottom() <= room.bottom() + 0.5f,
                  "the key changed a unit out of sight");
        CHECK_MSG(rig.demo.units.save() != before, "the key did nothing");
        // A press on its minus (a step, on the press), the window resized under it, then the release: nothing more.
        const std::string beforePress = rig.demo.units.save();
        rig.host->press(last->minusRect().centreX(), last->minusRect().centreY());
        rig.host->tick(2);
        const std::string afterPress = rig.demo.units.save();
        CHECK(afterPress != beforePress);
        CHECK(rig.host->resize(1120, 720));
        rig.host->tick(2);
        CHECK(f.settingsScroll() == 0.0f && !last->shown());
        rig.host->release();
        rig.host->tick(2);
        CHECK(rig.demo.units.save() == afterPress);
        CHECK(rig.clutchMode == 2);
        return 0;
    }

    // The keyboard with a text field: ONE rule (AppFrame::keysToText, the owner's report of 29 Nov, item 3): true while a
    // value is typed in the inspector's rows, while its search is typed, while GARAGE's Save As is typed, while the
    // assistant's question or the key dialog is open; false when none is (the keys are the driver's: B's loop asks the
    // frame). And inside a text field Cmd or Ctrl + A selects the whole text, which the next character replaces; Home,
    // End and the space are the field's (funkgui's LineEdit), once a key reaches it.
    // Fails under: keysToText() returning only askOpen() || keyDialogOpen() (the rows' typing, the search and Save As
    // then false), or the TextField's select-all case removed ("abcx" instead of "x").
    VIEW_TEST(testFrameKeysToText, "frame.keys.text")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail (GARAGE's Save As), the assistant's rows
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        CHECK(!f.keysToText());
        // A value typed in the rows: a press on its value box begins typing (openInspectorValue: the test's one call). Its
        // row first wheeled out of view on purpose (the page to its end), so the call must bring it back: where a row
        // falls on a page is that page's, not this case's (the lead, 29 Nov: U2's ENGINE page has it under the fold).
        {
            const funkgui::Rect room = f.inspectorRect();
            for (int k = 0; k < 60; ++k)
                rig.host->wheel(room.centreX(), room.centreY(), -1.0f);
            rig.host->tick(30);
            const AppFrame::Opened o = f.openInspectorValue("engine.compression");
            CHECK_MSG(o == AppFrame::Opened::typing, std::string("engine.compression: ") + AppFrame::openedWords(o));
            CHECK(f.openInspectorValue("no.such.path") == AppFrame::Opened::none);
        }
        rig.host->tick(2);
        CHECK(f.inspectorRows() != nullptr && f.inspectorRows()->rows().typing());
        CHECK_MSG(f.keysToText(), "a value typed and keysToText() false");
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(2);
        CHECK(!f.inspectorRows()->rows().typing() && !f.keysToText());
        // The rows' search.
        CHECK(f.openInspectorSearch() == AppFrame::Opened::typing);
        rig.host->tick(2);
        CHECK_MSG(f.keysToText(), "the search typed and keysToText() false");
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(2);
        CHECK(!f.keysToText());
        // The assistant's question, and the key dialog.
        std::future<bool> q = f.ask("Claude asks to save this build. Save it?");
        rig.host->tick(2);
        CHECK(f.askOpen() && f.keysToText());
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(2);
        CHECK(!f.askOpen() && !f.keysToText());
        f.openKeyDialog();
        rig.host->tick(2);
        CHECK(f.keyDialogOpen() == f.keysToText());
        if (f.keyDialogOpen())
        {
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(2);
        }
        CHECK(!f.keysToText());
        // GARAGE's Save As: typed, then Cmd/Ctrl + A and a character replace the whole text; Home and a character go
        // before it; a space is typed (Key::space, as the desktop host delivers it).
        rig.showWorkspace("garage");
        CHECK_MSG(f.openTextEntry("Save as") == AppFrame::Opened::typing, "Save as typed and keysToText() false");
        rig.host->tick(2);
        const auto typed = [&] { return f.textEntryText("Save as"); };
        PRESS_KEYS(*rig.host, "a,b,c");
        CHECK_MSG(typed() == "abc", typed());
        PRESS_KEYS(*rig.host, "ctrl+a");
        PRESS_KEYS(*rig.host, "x");
        CHECK_MSG(typed() == "x", "after Ctrl+A and x: '" + typed() + "'");
        PRESS_KEYS(*rig.host, "cmd+a");
        PRESS_KEYS(*rig.host, "y");
        CHECK_MSG(typed() == "y", "after Cmd+A and y: '" + typed() + "'");
        PRESS_KEYS(*rig.host, "home,z,space,end,w");
        CHECK_MSG(typed() == "z yw", "after Home z space End w: '" + typed() + "'");
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(2);
        CHECK(!f.keysToText());
        // GARAGE's Notes and Search: the same rule.
        for (const char* title : { "Notes", "Search" })
        {
            const AppFrame::Opened o = f.openTextEntry(title);
            CHECK_MSG(o == AppFrame::Opened::typing, std::string(title) + ": " + AppFrame::openedWords(o));
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(2);
            CHECK_MSG(!f.keysToText(), std::string(title) + ": keysToText() still true after Escape");
        }
        CHECK(f.openTextEntry("No such field") == AppFrame::Opened::none);
        return 0;
    }

    // Non-ASCII typed into the frame's text fields (card FG1; FG5 asked where such text is lost): e acute, the degree
    // sign, a right arrow and a Greek lambda between "1" and "2", through HeadlessHost::type() (one Key::character a
    // code point, as a desktop window delivers typed text; every one sent: TYPE_TEXT requires log.keysIgnored 0), into
    // the inspector's value box and GARAGE's Save As, Notes and Search, each read from the field and from its
    // accessibility value. (The chat's line keeps them whole: tests/shell/app/EngineChatTest.cpp.)
    //
    // WHERE THEY ARE LOST (17 Dec, FunkGui b9690f4): all four fields edit through funkgui::text::LineEdit
    // (ui/kit/widgets/Basic.h TextField::edit_, ui/kit/inspect/FieldInspector.h edit_), which keeps printable ASCII
    // 32..126 only (include/funkgui/text/LineEdit.h, lines 8 to 20): LineEdit::key() refuses each other code point
    // and returns false, so the field holds "12". UTF-8 entry in 0.29.0 is the UI layer's (ui::textInput, textArea).
    // The day a field keeps them, its check below fails saying so: change `kept` to `sent` for it.
    VIEW_TEST(testFrameTypedUnicode, "frame.keys.unicode")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail (GARAGE), the assistant's rows
        AppFrame& f = *rig.frame;
        const std::string sent = "1\xC3\xA9\xC2\xB0\xE2\x86\x92\xCE\xBB" "2";   // 1 e-acute degree arrow lambda 2
        const std::string kept = "12";                                                  // LineEdit: ASCII only
        const auto hex = [](const std::string& t) {
            std::string out;
            char b[4];
            for (const unsigned char c : t)
                out += (std::snprintf(b, sizeof b, "%02X ", c), b);
            return "'" + t + "' (" + out + ")";
        };
        const auto spoken = [&](const std::string& title) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == title && it.role == funkgui::a11yrole::editableText)
                    return it.value;
            return std::string("(no editable text titled ") + title + ")";
        };
        // The inspector's value box, engine.compression's (scrolled into the column as frame.keys.text does).
        const funkgui::Rect room = f.inspectorRect();
        for (int k = 0; k < 60; ++k)
            rig.host->wheel(room.centreX(), room.centreY(), -1.0f);
        rig.host->tick(30);
        const AppFrame::Opened o = f.openInspectorValue("engine.compression");
        CHECK_MSG(o == AppFrame::Opened::typing, std::string("engine.compression: ") + AppFrame::openedWords(o));
        rig.host->tick(2);
        if (f.inspectorRows() != nullptr && f.inspectorRows()->rows().typing())
        {
            PRESS_KEYS(*rig.host, "ctrl+a,backspace");
            TYPE_TEXT(*rig.host, sent);
            rig.host->tick(2);
            const std::string got = f.inspectorRows()->rows().typed();
            CHECK_MSG(got == kept, "the inspector's value box holds " + hex(got) + " of " + hex(sent)
                                   + (got == sent ? ": now whole, change `kept`" : ""));
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(2);
        }
        // GARAGE's three text fields.
        rig.showWorkspace("garage");
        for (const char* title : { "Save as", "Notes", "Search" })
        {
            const AppFrame::Opened g = f.openTextEntry(title);
            CHECK_MSG(g == AppFrame::Opened::typing, std::string(title) + ": " + AppFrame::openedWords(g));
            rig.host->tick(2);
            PRESS_KEYS(*rig.host, "ctrl+a,backspace");
            TYPE_TEXT(*rig.host, sent);
            rig.host->tick(2);
            const std::string got = f.textEntryText(title);
            CHECK_MSG(got == kept, std::string(title) + " holds " + hex(got) + " of " + hex(sent)
                                   + (got == sent ? ": now whole, change `kept`" : ""));
            const std::string said = spoken(title);
            CHECK_MSG(said == got, std::string(title) + "'s accessibility value is " + hex(said) + ", the field's " + hex(got));
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(2);
        }
        return 0;
    }

    // A chat that takes every key while it has the keyboard (card A's ChatView: takesAllKeys() always true, a letter
    // typed there goes into its line), mounted in the frame: keysToText() is true while the chat holds the keys, typed
    // or not, so no key drives the car then; a press on the stage gives the keys back to the frame (false).
    class TypingChat final : public tee::ui::Widget
    {
    public:
        explicit TypingChat(uint32_t id) : Widget(id) { title_ = "Chat"; }
        std::string line;
        void draw(funkgui::Canvas&, const funkgui::Theme&, bool) const override {}
        void pointerDown(const funkgui::PointerEvent&, funkgui::GestureController&, funkgui::HostServices&) override {}
        void accessibility(std::vector<funkgui::A11yItem>&) const override {}
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }
        bool focusable() const override { return true; }
        bool takesAllKeys() const override { return true; }
        bool key(const funkgui::KeyEvent& e, funkgui::GestureController&) override
        {
            if (e.key == funkgui::Key::character)
                line += static_cast<char>(e.ch);
            else if (e.key == funkgui::Key::space)
                line += ' ';
            return true;
        }

    protected:
        const char* kind() const override { return "chat"; }
    };

    // Fails under: keysToText() not walking the frame's own items (the chat's slot), i.e. its first Board step dropped;
    // keysToText() without its shown() (the closed chat's line still counted: :1665); AppFrame::key without letting go
    // of a focus not shown (the next key typed into the hidden line: :1667).
    VIEW_TEST(testFrameKeysChat, "frame.keys.chat")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, true, true);
        AppFrame& f = *rig.frame;
        auto chat = std::make_unique<TypingChat>(f.nextId());
        TypingChat& c = *chat;
        f.mountChat(std::move(chat));
        f.openChat(true);
        rig.host->tick(5);
        CHECK(!c.bounds().isEmpty());
        rig.host->click(c.bounds().centreX(), c.bounds().centreY());
        rig.host->tick(2);
        CHECK_MSG(f.keysToText(), "the chat holds the keys and keysToText() is false");
        PRESS_KEYS(*rig.host, "h,i,space,e");
        CHECK_MSG(c.line == "hi e", "the chat's line: '" + c.line + "'");
        const funkgui::Rect stage = f.stageRect();
        rig.host->click(stage.centreX(), stage.centreY());
        rig.host->tick(2);
        CHECK_MSG(!f.keysToText(), "a press on the stage and keysToText() still true");
        // Closed while its line types (B, 30 Nov): the keyboard comes back with it; a key after it is not the line's.
        rig.host->click(c.bounds().centreX(), c.bounds().centreY());
        rig.host->tick(2);
        CHECK(f.keysToText());
        f.openChat(false);
        rig.host->tick(3);
        CHECK_MSG(!f.keysToText(), "the chat closed and its hidden line still has the keyboard");
        PRESS_KEYS(*rig.host, "x");
        CHECK_MSG(c.line == "hi e", "a key after the chat closed went to its line: '" + c.line + "'");
        return 0;
    }

    // A burst on a row still resting when the chat opens over its page with no press of the pointer (the keyboard, an
    // accessibility press), and when the window loses the keyboard (minimised, it ticks no more): closed at once, and undo
    // takes the step back. A drag held as the keyboard goes stays the pointer's.
    // Fails under: AppFrame::openChat without its closeInspectorBursts(); AppFrame::keysLost without its closeBursts().
    VIEW_TEST(testBurstChatWindow, "frame.burst.gone")
    {
        for (const bool chat : { true, false })
        {
            FrameRig rig(1280, 800, 2.0f, 4.6, true, true);
            AppFrame& f = *rig.frame;
            f.mountChat(std::make_unique<TypingChat>(f.nextId()));
            rig.showWorkspace("air");
            f.showInspectorPage(1);
            rig.host->tick(5);
            const double was = rig.value("boost.level");
            const funkgui::Rect v = f.inspectorValueRect("boost.level");
            CHECK(!v.isEmpty());
            rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
            CHECK(rig.demo.doc.gestureOpen() && rig.value("boost.level") != was);
            if (chat)
                f.openChat(true);
            else
                f.keysLost();
            CHECK_MSG(!rig.demo.doc.gestureOpen(), std::string(chat ? "the chat opened" : "the keyboard lost") + ": the burst is still open");
            PRESS_KEYS(*rig.host, "cmd+z");
            CHECK_MSG(rig.value("boost.level") == was, std::string(chat ? "the chat opened" : "the keyboard lost") + ", then undo: nothing");
        }
        FrameRig rig(1280, 800, 2.0f, 4.6, true, true);
        AppFrame& f = *rig.frame;
        rig.showWorkspace("air");
        f.showInspectorPage(1);
        rig.host->tick(5);
        const funkgui::Rect v = f.inspectorValueRect("boost.level");
        rig.host->press(v.centreX(), v.centreY());
        rig.host->moveTo(v.centreX() + 30.0f, v.centreY(), 3);
        CHECK(rig.demo.doc.gestureOpen());
        f.keysLost();
        CHECK_MSG(rig.demo.doc.gestureOpen(), "a drag ended with the keyboard's loss");
        rig.host->release();
        CHECK(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == 1);
        return 0;
    }

    // A value box under the rows' pinned band (the search, the count, a pinned heading) is not in view, though it lies in
    // the inspector's rectangle: openInspectorValue brings it out before it presses, and inspectorValueRect gives no
    // rectangle for it (U2, 10 Dec: a press at its centre landed on the search band, nothing focused). The page is
    // wheeled a little at a time until some value box, inside inspectorRect(), has its centre above the rows' own area,
    // on the search and count band (a press there is the header's; one under a pinned heading still reaches its row).
    // Fails under: openInspectorValue asking "in view" of inspectorRect() (as before 10 Dec: notTyping, the press on the
    // band); inspectorValueRect without its viewRect() test (a rectangle under the band).
    VIEW_TEST(testFrameValueUnderBand, "frame.inspector.underband")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        tee::ui::RowsPage* rows = f.inspectorRows();
        CHECK(rows != nullptr);
        if (rows == nullptr)
            return 0;
        const funkgui::Rect room = f.inspectorRect();
        std::string under;
        for (int notch = 0; notch < 600 && under.empty(); ++notch)
        {
            for (const int fi : f.inspectorRows()->fields())
            {
                funkgui::Rect row, value;
                if (rig.demo.doc.info(fi).kind == tee::ui::FieldKind::number && f.inspectorRows()->rows().fieldRect(fi, row, value)
                    && value.y >= room.y && value.centreY() < f.inspectorRows()->rows().contentRect().y)
                {
                    under = rig.demo.doc.info(fi).path;
                    break;
                }
            }
            if (!under.empty())
                break;
            rig.host->wheel(room.centreX(), room.centreY(), -0.04f, true);
            rig.host->tick(8);
        }
        CHECK_MSG(!under.empty(), "no value box ever lay under the pinned band: the case tests nothing");
        if (under.empty())
            return 0;
        CHECK_MSG(f.inspectorValueRect(under).isEmpty(), under + ": a rectangle given for a value box under the band");
        const AppFrame::Opened o = f.openInspectorValue(under);
        CHECK_MSG(o == AppFrame::Opened::typing, under + ": " + AppFrame::openedWords(o));
        PRESS_KEYS(*rig.host, "escape");
        return 0;
    }

    // A text entry hidden or destroyed while it has the keyboard (the lead's sweep, 30 Nov, after B's closed chat): the
    // keyboard comes back to the driver at once (keysToText() false) and nothing is typed into what is no longer shown.
    // The chat closed is frame.keys.chat's. Here: a workspace changed by show(i), not a click, while GARAGE's Save As
    // types; the settings left by show(i) while a unit's stop has the focus (a key would change a unit unseen); the
    // inspector made again (a units change) while a value types, and while the search types.
    // Fails under: AppFrame::key without letting go of a focus not shown (the hidden stop takes Up: a unit changed,
    // :1718). The workspace and the remakes are held elsewhere: Panes::set drops the keys of a pane no longer there, and
    // a page made again is made without a focus.
    VIEW_TEST(testFrameKeysHidden, "frame.keys.hidden")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail
        AppFrame& f = *rig.frame;
        const int engine = f.find(rig.idOf("engine")), garage = f.find(rig.idOf("garage"));
        // GARAGE's Save As typing; ENGINE shown by show(i).
        rig.showWorkspace("garage");
        CHECK(f.openTextEntry("Save as") == AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "ctrl+a");
        PRESS_KEYS(*rig.host, "a,b");
        f.show(engine);
        rig.host->tick(3);
        CHECK_MSG(!f.keysToText(), "ENGINE shown by show(i) and GARAGE's hidden Save As still has the keyboard");
        PRESS_KEYS(*rig.host, "c");
        f.show(garage);
        rig.host->tick(3);
        CHECK_MSG(f.textEntryText("Save as") != "abc", "a key after GARAGE was hidden typed into its Save As");
        // The settings: a unit's stop focused by Tab, then ENGINE shown by show(i): a key changes no unit unseen.
        f.show(engine);
        rig.host->tick(3);
        const funkgui::Rect settings = boundsOf(*rig.host, "Settings", funkgui::A11yRole::button);
        rig.host->click(settings.centreX(), settings.centreY());
        rig.host->tick(2);
        CHECK(f.settingsShown());
        bool onStop = false;
        for (int k = 0; k < 80 && !onStop; ++k)
        {
            PRESS_KEYS(*rig.host, "tab");
            for (const tee::ui::Stepper* st : f.unitSteppers())
                onStop = onStop || (f.focus() >= 0 && &f.item(f.focus()) == static_cast<const tee::ui::Item*>(st));
        }
        CHECK_MSG(onStop, "Tab never reached a unit's stop");
        f.show(garage);
        rig.host->tick(3);
        f.show(engine);
        rig.host->tick(3);
        const std::string units = rig.demo.units.save();
        PRESS_KEYS(*rig.host, "up");
        rig.host->tick(2);
        CHECK_MSG(rig.demo.units.save() == units, "a key after the settings were left changed a unit unseen");
        // A value typing in the rows, then the inspector made again (a units change).
        PRESS_KEYS(*rig.host, "escape");
        const tee::ui::FieldInfo* typed = nullptr;
        for (int i = 0; i < rig.demo.doc.count() && typed == nullptr; ++i)
            if (rig.demo.doc.info(i).kind == tee::ui::FieldKind::number
                && f.openInspectorValue(rig.demo.doc.info(i).path) == AppFrame::Opened::typing)
                typed = &rig.demo.doc.info(i);
        CHECK_MSG(typed != nullptr, "no value typed on ENGINE's page");
        const int made = f.inspectorMade();
        rig.demo.units.choose(tee::ui::Quantity::pressure, "psi");
        rig.host->tick(3);
        CHECK(f.inspectorMade() > made);
        CHECK_MSG(!f.keysToText(), "the inspector made again and keysToText() still true");
        // The search typing, then the inspector made again.
        CHECK(f.openInspectorSearch() == AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "b,o");
        const int made2 = f.inspectorMade();
        rig.demo.units.choose(tee::ui::Quantity::pressure, "kPa");
        rig.host->tick(3);
        CHECK(f.inspectorMade() > made2);
        CHECK_MSG(!f.keysToText(), "the inspector made again under the search and keysToText() still true");
        return 0;
    }

    // SETTINGS opens the settings and closes them on every one of the ten (the owner's report, 29 Nov, 4.7: it stayed
    // open across GARAGE and DYNO), lit only while they are open; a workspace with nothing of the Spec to set (GARAGE,
    // DYNO, SCOPE) shows its one line in the column, not the settings in their place.
    // Fails under: makeInspector falling back to the settings when it made no page (`if (pages_.empty()) unitsPage_ =
    // true;`): on GARAGE, DYNO and SCOPE the second press then leaves them open.
    VIEW_TEST(testFrameSettingsToggle, "frame.settings.toggle")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail
        AppFrame& f = *rig.frame;
        const auto settingsLit = [&] {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Settings" && it.role == funkgui::A11yRole::button)
                    return it.checked;
            return false;
        };
        int nothing = 0;
        for (const char* id : kIds)
        {
            rig.showWorkspace(id);
            const std::string w = id;
            CHECK_MSG(!f.unitsShown() && !settingsLit(), w + ": the settings open on arrival");
            if (f.inspectorPageCount() == 0)
            {
                CHECK_MSG(!f.nothingLine().empty(), w + ": no pages and no line");
                ++nothing;
            }
            CHECK(clickOn(*rig.host, "Settings"));
            rig.host->tick(3);
            CHECK_MSG(f.unitsShown() && settingsLit() && f.nothingLine().empty(), w + ": SETTINGS did not open them");
            CHECK(clickOn(*rig.host, "Settings"));
            rig.host->tick(3);
            CHECK_MSG(!f.unitsShown() && !settingsLit(), w + ": SETTINGS did not close them");
            CHECK_MSG(f.inspectorPageCount() > 0 || !f.nothingLine().empty(), w + ": closed, and neither pages nor the line");
        }
        CHECK_MSG(nothing >= 2, "workspaces with nothing to set: " + std::to_string(nothing));   // GARAGE, DYNO, SCOPE today
        return 0;
    }

    // Tab out of the inspector (the owner's report, 29 Nov, 4.4: Tab after a value went to the top bar's SETTINGS, and its
    // help covered the panel's header for several steps): Tab from a typed value commits it and the next stop is the
    // inspector's own tab (the shown page's), never the top bar; a help shown by the focus goes at the next key and stays
    // away while the focus stays; and a top-bar button's help, focused by Tab, never lies over the inspector's header.
    // Fails under: AppFrame::key without its Tab-out branch (the focus on the top bar's first button); Board::key without
    // its tip_.pressed (the help still up after the key); Tooltip without setAvoid's test (SETTINGS' help over the header).
    VIEW_TEST(testFrameKeysTabOut, "frame.keys.tabout")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail
        AppFrame& f = *rig.frame;
        rig.showWorkspace("tune");                           // many pages: tabs
        CHECK(f.inspectorPageCount() > 1);
        const funkgui::Rect s = f.stageRect();
        const funkgui::Rect header{ s.right(), s.y, static_cast<float>(f.width()) - s.right(), AppFrame::kHeadH };
        const auto over = [](const funkgui::Rect& a, const funkgui::Rect& b) {
            return a.x < b.right() && b.x < a.right() && a.y < b.bottom() && b.y < a.bottom();
        };
        // A value typed, then Tab: committed, and the focus on the shown page's tab.
        const tee::ui::FieldInfo* typedInfo = nullptr;
        for (int i = 0; i < rig.demo.doc.count() && typedInfo == nullptr; ++i)
            if (rig.demo.doc.info(i).kind == tee::ui::FieldKind::number
                && f.openInspectorValue(rig.demo.doc.info(i).path) == AppFrame::Opened::typing)
                typedInfo = &rig.demo.doc.info(i);
        CHECK_MSG(typedInfo != nullptr, "no number to type on TUNE's page");
        PRESS_KEYS(*rig.host, "tab");
        rig.host->tick(2);
        // (Once J2's step is in, Tab in a typed value goes on to the next value, typing; out of the rows only past the last.)
        if (!f.inspectorRows()->rows().typing())
        {
            const funkgui::Rect tab = f.inspectorTabRect(f.inspectorPageIndex());
            CHECK_MSG(f.focus() >= 0 && f.item(f.focus()).contains({ tab.centreX(), tab.centreY() }),
                      "Tab out of the inspector did not land on its own tab (focus " + std::to_string(f.focus()) + ")");
            const funkgui::Rect settings = boundsOf(*rig.host, "Settings", funkgui::A11yRole::button);
            CHECK_MSG(!(f.focus() >= 0 && f.item(f.focus()).contains({ settings.centreX(), settings.centreY() })),
                      "Tab out of the inspector landed on SETTINGS");
        }
        // SETTINGS focused by Tab: its help clear of the inspector's header.
        PRESS_KEYS(*rig.host, "escape");
        rig.host->click(s.centreX(), s.centreY());   // the keys back to the frame
        rig.host->tick(2);
        const funkgui::Rect settings = boundsOf(*rig.host, "Settings", funkgui::A11yRole::button);
        bool onSettings = false;
        for (int k = 0; k < 80 && !onSettings; ++k)
        {
            PRESS_KEYS(*rig.host, "tab");
            onSettings = f.focus() >= 0 && f.item(f.focus()).contains({ settings.centreX(), settings.centreY() });
        }
        CHECK_MSG(onSettings, "Tab never reached SETTINGS");
        rig.host->move(2.0f, 2.0f);   // the pointer off every item (the wordmark's corner): the keyboard's focus has the help
        rig.host->tick(40);
        CHECK(f.tooltip().shown());
        CHECK_MSG(!over(f.tooltip().box(), header), "SETTINGS' help lies over the inspector's header");
        // A key sends the focus's help away, and it stays away while the focus stays on SETTINGS.
        PRESS_KEYS(*rig.host, "right");
        rig.host->tick(40);
        CHECK_MSG(!f.tooltip().shown(), "the focus's help still up after a key");
        CHECK(f.focus() >= 0 && f.item(f.focus()).contains({ settings.centreX(), settings.centreY() }));
        return 0;
    }

    // Cmd/Ctrl+F from anywhere in the frame (the lead, 29 Nov, after J2's item 8): the keyboard goes to the shown
    // inspector's search wherever the focus sits: on a rail button, on a top-bar button. Typed keys then go to the search;
    // a second chord there selects its text, which the next key replaces (J2's FieldInspector::key). On the settings page
    // the chord changes nothing; nor while a text field of another place types (TUNE's octane).
    // Fails under: AppFrame::key without its Cmd/Ctrl+F branch (from SETTINGS the keys stay on the top bar), or that
    // branch without its setFocus(-1) (the rail's or the top bar's focus kept, and the typed keys theirs), or
    // RowsPage::focusSearch without its setFocus(0) (the page passes keys to its focus only: none).
    VIEW_TEST(testFrameKeysFind, "frame.keys.find")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false, true);   // the real rail
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        rig.host->move(2.0f, 2.0f);
        CHECK(f.inspectorRows() != nullptr);
        if (f.inspectorRows() == nullptr)
            return 0;
        const auto search = [&]() { return f.inspectorRows()->rows().filter(); };
        // From where the workspace's press left the focus (a rail button: focused).
        const int at = f.focus();
        CHECK(at >= 0);
        PRESS_KEYS(*rig.host, "ctrl+f");
        PRESS_KEYS(*rig.host, "b,o");
        rig.host->tick(2);
        CHECK_MSG(f.inspectorHasKeys() && f.keysToText() && search() == "bo", "focus was " + std::to_string(at) + ", search '" + search() + "'");
        CHECK_MSG(f.focus() < 0, "the rail's focus kept: " + std::to_string(f.focus()));
        PRESS_KEYS(*rig.host, "escape,escape");
        rig.host->tick(2);
        CHECK_MSG(search().empty() && !f.keysToText(), "search '" + search() + "'");
        // From the top bar's SETTINGS, focused by Tab.
        const funkgui::Rect settings = boundsOf(*rig.host, "Settings", funkgui::A11yRole::button);
        const funkgui::Rect s = f.stageRect();
        rig.host->click(s.centreX(), s.centreY());   // the keys back to the frame
        rig.host->move(2.0f, 2.0f);
        rig.host->tick(2);
        bool onSettings = false;
        for (int k = 0; k < 80 && !onSettings; ++k)
        {
            PRESS_KEYS(*rig.host, "tab");
            onSettings = f.focus() >= 0 && f.item(f.focus()).contains({ settings.centreX(), settings.centreY() });
        }
        CHECK_MSG(onSettings, "Tab never reached SETTINGS");
        PRESS_KEYS(*rig.host, "cmd+f");
        PRESS_KEYS(*rig.host, "t,e");
        rig.host->tick(2);
        CHECK_MSG(f.focus() < 0 && f.inspectorHasKeys() && search() == "te", "focus " + std::to_string(f.focus()) + ", search '" + search() + "'");
        CHECK(!f.settingsShown());
        // A second chord in the search: its text selected, the next key replaces it.
        PRESS_KEYS(*rig.host, "ctrl+f,m");
        rig.host->tick(2);
        CHECK_MSG(search() == "m", "search '" + search() + "'");
        PRESS_KEYS(*rig.host, "escape,escape");
        rig.host->tick(2);
        // On the settings page: nothing.
        rig.host->click(settings.centreX(), settings.centreY());
        rig.host->tick(2);
        CHECK(f.settingsShown());
        PRESS_KEYS(*rig.host, "ctrl+f");
        rig.host->tick(2);
        CHECK(f.settingsShown() && !f.inspectorHasKeys() && !f.keysToText());
        // A text field of another place has the keyboard (TUNE's octane, on its stage; TUNE's inspector is Rows): the chord
        // leaves it there, its text kept and still typed; the search is not focused.
        rig.host->click(settings.centreX(), settings.centreY());   // the settings closed
        rig.showWorkspace("tune");
        rig.host->tick(2);
        CHECK_MSG(f.inspectorRows() != nullptr, "TUNE's inspector is not Rows: the case tests nothing");
        CHECK_MSG(f.openTextEntry("") == AppFrame::Opened::typing, "TUNE's octane not typed");
        PRESS_KEYS(*rig.host, "ctrl+a");
        PRESS_KEYS(*rig.host, "9,1");
        PRESS_KEYS(*rig.host, "ctrl+f");
        PRESS_KEYS(*rig.host, "2");
        rig.host->tick(2);
        CHECK_MSG(f.keysToText() && !f.inspectorHasKeys() && f.textEntryText("") == "912"
                      && (f.inspectorRows() == nullptr || f.inspectorRows()->rows().filter().empty()),
                  "the octane lost the keyboard to Cmd/Ctrl+F: '" + f.textEntryText("") + "'");
        PRESS_KEYS(*rig.host, "escape");
        return 0;
    }

    // SETTLED (the owner's report, 29 Nov, item 9: no settled signal an agent could wait on): AppFrame::waitingOn() says
    // what the build waits on, "" when nothing; settled() is its emptiness. An edit resting before its bake, the bake at
    // work, the dyno's prediction being made, or made of an earlier build: not settled, each in words. While the window
    // does not tick the answer says so. The status line says "Settled" while it holds over a current bake.
    // Fails under: waitingOn() without its dyno test (an edit's prediction not waited on), or without the window's; the
    // status line's "Settled" without its `&& settled()` (said while the prediction is waited on); a bake done and not
    // yet written ("baked, to apply") read as anything but working (bakeStatusOf without its line for it).
    VIEW_TEST(testFrameSettled, "frame.settled")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, true, false);
        AppFrame& f = *rig.frame;
        using P = tee::ui::BakeStatus::Phase;
        rig.bakeServed = true;
        rig.bake = tee::ui::BakeStatus{};
        rig.bake.phase = P::baked;
        rig.host->tick(5);
        const auto statusHas = [&](const std::string& word) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.role == funkgui::A11yRole::staticText && it.value.find(word) != std::string::npos)
                    return true;
            return false;
        };
        CHECK_MSG(f.settled(), "baked and the prediction current, and waiting on: " + f.waitingOn());
        CHECK_MSG(statusHas("Settled"), "the status line does not say Settled");
        // Done, its tables not yet written (the host's Ready, "baked, to apply", for the tick before tick() takes it in;
        // C, 10 Dec: read as baked, Settled came a tick early): not settled, in words, and the line says the taking in.
        rig.bakeServed = false;
        rig.spark = "baked, to apply";
        rig.host->tick(2);
        CHECK_MSG(!f.settled() && f.waitingOn() == "the bake's tables being taken in", "a bake not yet applied: '" + f.waitingOn() + "'");
        CHECK_MSG(!statusHas("Settled") && statusHas("Taking in the baked tables"), "the status line during the taking in");
        rig.spark = "baked";
        rig.host->tick(2);
        CHECK_MSG(f.settled() && statusHas("Settled"), "baked again: " + f.waitingOn());
        rig.bakeServed = true;
        // An edit resting before its bake; then the bake at work.
        rig.bake.phase = P::resting;
        rig.host->tick(2);
        CHECK_MSG(!f.settled() && f.waitingOn() == "the rest before the bake begins", f.waitingOn());
        CHECK(!statusHas("Settled"));
        // ... while the window does not tick, that is said.
        rig.windowTicking = false;
        CHECK_MSG(f.waitingOn().rfind("the window is minimised: the bake is asked for", 0) == 0, f.waitingOn());
        rig.windowTicking = true;
        rig.bake.phase = P::baking;
        rig.bake.stage = "cam";
        rig.bake.done = 3;
        rig.bake.total = 56;
        rig.host->tick(2);
        CHECK_MSG(f.waitingOn().rfind("the bake (", 0) == 0, f.waitingOn());
        {   // and why it was begun again, for one who reads this alone (the assistant's get_status)
            tee::ui::BakeStatus again = tee::ui::bakeStatusOf("baking spark map 12 of 80");
            again.restartedBy = "compression";
            rig.bakeServed = true;
            rig.bake = again;
            CHECK_MSG(f.waitingOn() == "the bake (baking the spark map 12 of 80, restarted: compression changed)", f.waitingOn());
            again.phase = P::resting;
            again.restartedBy = "QUALITY";
            rig.bake = again;
            CHECK_MSG(f.waitingOn() == "the rest before the bake begins (restarted: QUALITY changed)", f.waitingOn());
            again.phase = P::applying;
            rig.bake = again;
            CHECK_MSG(f.waitingOn() == "the bake's tables being taken in (restarted: QUALITY changed)", f.waitingOn());
            again.phase = P::baking;
            again.restartedBy.clear();
            rig.bake = again;
            CHECK_MSG(f.waitingOn() == "the bake (baking the spark map 12 of 80)", f.waitingOn());
            rig.bakeServed = false;
        }
        // Baked again; an edit: the dyno's prediction of it waited on until it is made.
        rig.bake.phase = P::baked;
        const int comp = rig.demo.doc.find("engine.compression");
        rig.demo.doc.set(comp, rig.demo.doc.get(comp) + 0.5);
        rig.host->tick(1);
        CHECK_MSG(!f.settled() && f.waitingOn().find("dyno") != std::string::npos, "after an edit: '" + f.waitingOn() + "'");
        // The bake current, the prediction not: the status line does NOT say Settled (the lead's break: its `&& settled()`).
        CHECK_MSG(!statusHas("Settled"), "Settled said while waiting on: " + f.waitingOn());
        // ... and minimised, the words name the prediction, not the bake.
        rig.windowTicking = false;
        CHECK_MSG(f.waitingOn().rfind("the window is minimised: the dyno's prediction is asked for", 0) == 0, f.waitingOn());
        rig.windowTicking = true;
        for (int k = 0; k < 600 && !f.settled(); ++k)
            rig.host->tick(1);
        CHECK_MSG(f.settled(), "the prediction never came: " + f.waitingOn());
        CHECK(statusHas("Settled"));
        return 0;
    }

    // SETTLED over a prediction asked for again while the first is still made (VER-S, 23 Dec: a build opened soon after
    // the start never read Settled). The dyno's service shows one busy stretch over both requests, and at a request it
    // can show an idle frame before its thread has begun; the frame asks what the curve is of, not when busy moved.
    // Fails under: the document's revision taken as busy rises and given to the curve as it falls (never settled after
    // the two edits; settled in the idle frame); waitingOn() without its predictedCurrent().
    VIEW_TEST(testFrameSettledAskedTwice, "frame.settled.askedTwice")
    {
        struct Scripted final : tee::ui::DynoSource
        {
            void tick(float) override {}
            const tee::ui::DynoTrace& predicted() const override { return curve; }
            const tee::ui::DynoTrace& before() const override { return none; }
            bool busy() const override { return making; }
            bool predictedCurrent() const override { return of == doc->revision(); }
            double progress() const override { return 0.0; }
            std::string error() const override { return why; }
            std::uint64_t revision() const override { return 1; }
            tee::ui::DynoTrace curve, none;
            const tee::ui::FieldDoc* doc = nullptr;
            std::uint64_t of = 0;
            bool making = false;
            std::string why;
        };
        tee::ui::DemoRig demo;
        Scripted dyno;
        dyno.doc = &demo.doc;
        dyno.of = demo.doc.revision();
        dyno.curve = demo.engine.predicted();
        AppFrame f(demo.doc, demo.units, demo.engine, {}, &dyno, &demo.engine, tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(f, 0, 1.0f);
        const auto edit = [&] {
            const int comp = demo.doc.find("engine.compression");
            demo.doc.set(comp, demo.doc.get(comp) + 0.1);
        };
        host.tick(2);
        CHECK_MSG(f.settled(), "at the start: " + f.waitingOn());

        // an edit, and another while its curve is made: one busy stretch, and then the second's curve
        edit();
        dyno.making = true;
        host.tick(2);
        CHECK_MSG(f.waitingOn() == "the dyno's prediction", "the first edit's: '" + f.waitingOn() + "'");
        edit();
        host.tick(2);
        CHECK_MSG(f.waitingOn() == "the dyno's prediction", "the second edit's: '" + f.waitingOn() + "'");
        dyno.making = false;
        dyno.of = demo.doc.revision();
        host.tick(2);
        CHECK_MSG(f.settled(), "the second edit's curve is in, and still waiting on: " + f.waitingOn());

        // an edit's quiet over and its curve asked for, not begun: an idle frame, with the old curve
        edit();
        dyno.making = true;
        host.tick(2);
        dyno.making = false;
        host.tick(1);
        CHECK_MSG(f.waitingOn() == "the dyno's prediction of the last change", "asked for, not begun: '" + f.waitingOn() + "'");
        // it cannot be made: nothing more comes, so nothing is waited on
        dyno.why = "no curve";
        host.tick(1);
        CHECK_MSG(f.settled(), "a prediction that failed: " + f.waitingOn());
        return 0;
    }

    // ---- the inspector's action rows and fields not read (U2's ENGINE sidebar, section 6; U1, 29 Nov) ---------------
    // A workspace of a test's own (WorkspaceSlot::make): ENGINE with a page of its own when nothing is selected. Its
    // state lives in the build: engine.layout 0 ("I4") stands for an engine from the layout list, whose bore and stroke
    // are not read (its page's `absent` lines say so: the one statement, J2's element; with the frame's generated pages
    // instead, sectionOmits); any other layout for one's own, which reads them. Its actions:
    //   "toList"    writes engine.layout 0 and engine.compression + 1 (two writes: ONE step of undo, the frame's gesture)
    //   "toOwn"     writes engine.layout 3 inside a gesture of its own (nested in the frame's: still one step)
    //   "refuse"    writes nothing (a refusal: no step)
    // `seamDropRod` drops engine.rod from its page without declaring it (the check must then find it on no page).
    bool seamOwnPage = true, seamDropRod = false;
    class SeamWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit SeamWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c) {}
        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }
        bool fromList() const { return ctx_.doc.get(ctx_.doc.find("engine.layout")) < 0.5; }
        std::string inspectorPage() const override
        {
            if (!seamOwnPage || !ctx_.selection.path().empty())
                return {};
            std::vector<int> f;
            for (const char* p : { "engine.layout", "engine.cylinders", "engine.compression", "engine.flywheel", "engine.friction" })
                f.push_back(ctx_.doc.find(p));
            if (!fromList())
                for (const char* p : { "engine.bore", "engine.stroke" })
                    f.push_back(ctx_.doc.find(p));
            if (!seamDropRod)
                f.push_back(ctx_.doc.find("engine.rod"));
            // The two actions first (J2's element), the one in force lit; then the generated rows.
            std::string g = tee::ui::pageGui(ctx_.doc, f, {});
            const std::string actions = std::string(" section \"THE ENGINE\" layout=column gap=10 {")
                                        + " action \"toList\" \"FROM THE LIST\"" + (fromList() ? " lit=1" : "")
                                        + " help=\"An engine from the layout list\" ;"
                                        + " action \"toOwn\" \"MY OWN\"" + (fromList() ? "" : " lit=1")
                                        + " help=\"An engine of one's own\" ; } ;";
            const std::string absent = fromList() ? std::string(" absent \"engine.bore\" \"Your own engine's: press MY OWN\" ;")
                                                        + " absent \"engine.stroke\" \"Your own engine's: press MY OWN\" ;"
                                                  : std::string();
            const std::size_t open = g.find('{');
            if (open != std::string::npos)
                g.insert(open + 1, actions + absent);
            return g;
        }
        std::vector<std::string> sectionOmits(const std::string& sec) const override
        {
            return sec == "engine" && fromList() ? std::vector<std::string>{ "engine.bore", "engine.stroke" } : std::vector<std::string>{};
        }
        // The bore's own reason (with a double quote, which the frame reads as a single one); the stroke's none.
        std::string omitReason(const std::string& sec, const std::string& path) const override
        {
            return sec == "engine" && path == "engine.bore" ? std::string("The layout's list sets it: press \"MY OWN\" to set it.") : std::string();
        }
        std::uint64_t inspectorKey() const override { return fromList() ? 1 : 2; }
        bool inspectorAction(const std::string& id) override
        {
            tee::ui::FieldDoc& d = ctx_.doc;
            if (id == "toList")
            {
                d.set(d.find("engine.layout"), 0.0);
                d.set(d.find("engine.compression"), d.get(d.find("engine.compression")) + 1.0);
                return true;
            }
            if (id == "toOwn")
            {
                d.beginGesture();
                d.set(d.find("engine.layout"), 3.0);
                d.endGesture();
                return true;
            }
            return false;   // "refuse", and any id it does not know: nothing written
        }

    protected:
        void layout(const funkgui::Rect&) override {}
    };
    std::unique_ptr<tee::ui::Workspace> makeSeam(tee::ui::WorkspaceContext& c) { return std::make_unique<SeamWorkspace>(c); }

    // A frame of two: the seam's ENGINE and CAR (a placeholder); every other section of the demo is then rest_'s.
    struct SeamRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;
        SeamRig()
        {
            demo.engine.hold(true);
            tee::ui::WorkspaceSlot engine, car;
            engine.id = "engine";
            engine.title = "ENGINE";
            engine.shortTitle = "ENG";
            engine.sections = { "engine" };
            engine.make = &makeSeam;
            car.id = "car";
            car.title = car.shortTitle = "CAR";
            car.sections = { "car" };
            std::vector<tee::ui::WorkspaceSlot> slots{ engine, car };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, tee::ui::FrameServices{}, &demo.engine,
                                               &demo.engine, std::move(slots), 1280, 800);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
            end.of(*watch);
            frame->show(frame->find("engine"));
            host->tick(10);
        }
        int at(const char* path) const { return demo.doc.find(path); }
        double value(const char* path) const { return demo.doc.get(at(path)); }
        // The non-hidden fields on no page and not declared not read (the frame's "every field on some page").
        std::vector<std::string> unreached()
        {
            const std::vector<int> shown = frame->fieldsShown(), notRead = frame->fieldsNotRead();
            std::vector<std::string> out;
            for (int i = 0; i < demo.doc.count(); ++i)
                if (!demo.doc.info(i).hidden && std::find(shown.begin(), shown.end(), i) == shown.end()
                    && std::find(notRead.begin(), notRead.end(), i) == notRead.end())
                    out.push_back(demo.doc.info(i).path);
            return out;
        }
        bool onPage(const char* path)
        {
            const std::vector<int> shown = frame->fieldsShown();
            return std::find(shown.begin(), shown.end(), at(path)) != shown.end();
        }
    };

    std::string joined(const std::vector<std::string>& v)
    {
        std::string out;
        for (const std::string& s : v)
            out += (out.empty() ? "" : ", ") + s;
        return out.empty() ? std::string("none") : out;
    }

    // An action row's press is ONE step of undo, whatever the workspace writes (the frame's gesture, nested or not); a
    // refusal or an unknown id writes nothing and makes no step; undo puts every field back; the inspector is made again
    // on the page the person was on, after the action and after its undo.
    // Fails under: the frame calling current().inspectorAction(id) without its beginGesture/endGesture ("toList" is then
    // two steps); the remake done inside the call (not deferred to the tick); or makeInspector() in place of
    // remakeInspectorKeepingPage() (back to page 0).
    VIEW_TEST(testFrameInspectorAction, "frame.inspector.action")
    {
        seamOwnPage = true;
        seamDropRod = false;
        SeamRig rig;
        AppFrame& f = *rig.frame;
        tee::ui::MemoryDoc& doc = rig.demo.doc;
        rig.demo.doc.set(rig.at("engine.layout"), 3.0);   // one's own engine to start
        rig.host->tick(3);
        const int s0 = doc.steps();
        const double comp = rig.value("engine.compression");
        CHECK(f.inspectorAction("toList"));
        CHECK_MSG(doc.steps() == s0 + 1, "two writes made " + std::to_string(doc.steps() - s0) + " steps of undo");
        CHECK(rig.value("engine.layout") == 0.0 && rig.value("engine.compression") == comp + 1.0);
        doc.undo();
        CHECK(rig.value("engine.layout") == 3.0 && rig.value("engine.compression") == comp);
        // A gesture of the workspace's own inside the frame's: still one step.
        const int s1 = doc.steps();
        CHECK(f.inspectorAction("toOwn") == true);   // layout already 3: nothing changes, no step
        CHECK(doc.steps() == s1);
        doc.set(rig.at("engine.layout"), 1.0);
        const int s2 = doc.steps();
        CHECK(f.inspectorAction("toOwn") && doc.steps() == s2 + 1 && rig.value("engine.layout") == 3.0);
        // A refusal and an unknown id: false, nothing written, no step.
        const int s3 = doc.steps();
        CHECK(!f.inspectorAction("refuse") && !f.inspectorAction("no such action") && doc.steps() == s3);
        // The page kept: on rest_'s FUEL page (after ENGINE's own), the action remakes the inspector (its key moves) and
        // FUEL is still the page shown; so after undo (the key moves back, on the frame's tick).
        int fuel = -1;
        for (int p = 0; p < f.inspectorPageCount(); ++p)
            if (f.inspectorTitle(p) == "FUEL")
                fuel = p;
        CHECK_MSG(fuel > 0, "no FUEL page after ENGINE's own");
        f.showInspectorPage(fuel);
        const int made = f.inspectorMade();
        CHECK(f.inspectorAction("toList"));
        // Not remade inside the call (the press comes from inside the page's own handlers: J2's seam): at the tick. A
        // remake is told by the frame's count of them, never by a page's address (X-082).
        CHECK(f.inspectorActionPending() && f.inspectorMade() == made);
        rig.host->tick(1);
        CHECK(!f.inspectorActionPending() && f.inspectorMade() > made && f.inspectorTitle(f.inspectorPageIndex()) == "FUEL");
        doc.undo();
        rig.host->tick(2);
        CHECK_MSG(f.inspectorTitle(f.inspectorPageIndex()) == "FUEL", f.inspectorTitle(f.inspectorPageIndex()));
        return 0;
    }

    // The action row pressed for real, through J2's Rows (RowsPage::setOnAction): a click on MY OWN is the action, one
    // step, the page made again after the press returns (no use of a page gone: the frame defers it), the row now lit;
    // Enter on FROM THE LIST from the keys is the action too, and the keys are back on that action's row after the
    // remake (RowsPage::focusAction, Panes::giveKeys), so a second Enter needs no Tab.
    // Fails under: the tick not calling focusAction/giveKeys (focusedAction() empty after the remake, Right goes
    // nowhere); and the frame remaking inside inspectorAction (the page destroyed under the press, J2's warning) fails
    // here the same way and in frame.inspector.action ("not remade inside the call").
    VIEW_TEST(testFrameInspectorPress, "frame.inspector.press")
    {
        seamOwnPage = true;
        seamDropRod = false;
        SeamRig rig;
        AppFrame& f = *rig.frame;
        tee::ui::MemoryDoc& doc = rig.demo.doc;
        doc.set(rig.at("engine.layout"), 0.0);   // from the list
        rig.host->tick(3);
        f.showInspectorPage(0);
        rig.host->tick(2);
        const auto actionAt = [&](const std::string& id) {
            const tee::ui::RowsPage* rows = f.inspectorRows();
            if (rows == nullptr)
                return funkgui::Rect{};
            const tee::ui::FieldInspector& col = rows->rows();
            for (std::size_t i = 0; i < col.rows().size(); ++i)
                for (int k = 0; k < col.rows()[i].count; ++k)
                    if (col.outline()[static_cast<std::size_t>(col.rows()[i].entry + k)].kind == tee::ui::OutlineEntry::Kind::action
                        && col.outline()[static_cast<std::size_t>(col.rows()[i].entry + k)].value == id)
                        return col.actionRect(static_cast<int>(i), k);
            return funkgui::Rect{};
        };
        const funkgui::Rect own = actionAt("toOwn");
        CHECK_MSG(!own.isEmpty(), "no MY OWN on ENGINE's page");
        const int s0 = doc.steps();
        rig.host->click(own.centreX(), own.centreY());
        rig.host->tick(2);
        CHECK_MSG(rig.value("engine.layout") == 3.0 && doc.steps() == s0 + 1, std::to_string(rig.value("engine.layout")));
        CHECK(f.inspectorTitle(f.inspectorPageIndex()) == "ENGINE" && !actionAt("toList").isEmpty());
        // From the keys: the focus on FROM THE LIST, Enter; after the remake the keys are on that row still.
        tee::ui::RowsPage* rows = f.inspectorRows();
        CHECK(rows != nullptr && rows->focusAction("toList"));
        CHECK(f.giveInspectorKeys());
        const int made = f.inspectorMade();   // a remake is told by this count, never by the old page's address (X-082)
        PRESS_KEYS(*rig.host, "return");
        rig.host->tick(2);
        CHECK_MSG(rig.value("engine.layout") == 0.0 && doc.steps() == s0 + 2, std::to_string(rig.value("engine.layout")));
        CHECK(f.inspectorRows() != nullptr && f.inspectorMade() > made);   // made again
        CHECK_MSG(f.inspectorRows()->rows().focusedAction() == "toList", "focus on '" + f.inspectorRows()->rows().focusedAction() + "'");
        // A second Enter reaches the same row with no Tab: the keys are the page's.
        PRESS_KEYS(*rig.host, "right");
        CHECK_MSG(f.inspectorHasKeys() && f.inspectorRows()->rows().focusedAction() == "toOwn",
                  "Right went to '" + f.inspectorRows()->rows().focusedAction() + "'");
        PRESS_KEYS(*rig.host, "return");   // MY OWN, pressed
        rig.host->tick(2);
        CHECK_MSG(rig.value("engine.layout") == 3.0 && doc.steps() == s0 + 3, std::to_string(rig.value("engine.layout")));
        return 0;
    }

    // A field the generated page leaves out carries its own reason when the workspace gives one (Workspace::omitReason;
    // U2, 10 Dec: TUNE's limiter speed), else the frame's "Not read by this build.": the page's absent line, and the
    // search's answer when a person looks for it. The reason draws in the label's ink (J2's absent row), not amber.
    // Fails under: the frame writing "Not read by this build." for every omit, as before 10 Dec (the bore's line and its
    // answer then the frame's words).
    VIEW_TEST(testFrameOmitReason, "frame.inspector.omitreason")
    {
        seamOwnPage = false;
        seamDropRod = false;
        SeamRig rig;
        AppFrame& f = *rig.frame;
        rig.demo.doc.set(rig.at("engine.layout"), 0.0);   // from the list: bore and stroke left out
        rig.host->tick(3);
        std::string gui;
        for (int p = 0; p < f.inspectorPageCount(); ++p)
            gui += f.inspectorGui(p);
        CHECK_MSG(gui.find("absent \"engine.bore\" \"The layout's list sets it: press 'MY OWN' to set it.\"") != std::string::npos,
                  "the bore's own reason not on the page");
        CHECK_MSG(gui.find("absent \"engine.stroke\" \"Not read by this build.\"") != std::string::npos, "the stroke's line");
        // The search's answer, each with its reason.
        const auto answer = [&](const char* words) {
            f.inspectorRows()->rows().setFilter(words);
            rig.host->tick(3);
            const tee::ui::FieldInspector& col = f.inspectorRows()->rows();
            for (const auto& r : col.rows())
                if (r.kind == tee::ui::FieldInspector::Row::Kind::absent && r.entry >= 0)
                    return col.shownOutline()[static_cast<std::size_t>(r.entry)].text;
            return std::string("(no answer)");
        };
        CHECK(f.inspectorRows() != nullptr);
        if (f.inspectorRows() == nullptr)
            return 0;
        const std::string bore = answer("bore"), stroke = answer("stroke");
        CHECK_MSG(bore == "The layout's list sets it: press 'MY OWN' to set it.", "the bore's answer: " + bore);
        CHECK_MSG(stroke == "Not read by this build.", "the stroke's answer: " + stroke);
        f.inspectorRows()->rows().setFilter("");
        seamOwnPage = true;
        return 0;
    }

    // Fields a page says are absent in this build's state (J2's `absent "path" "reason"` lines, the one statement of it:
    // the lead and J2, 29 Nov) need no row: they are counted (AppFrame::fieldsNotRead) and every other non-hidden field
    // is still on some page; a field neither shown nor said absent is still caught, by name; the frame's generated pages
    // write an absent line for each sectionOmits() path; when the build reads them again they are on the page.
    // Fails under: fieldsNotRead() returning {} (bore and stroke then unreached), or the generated pages leaving out
    // sectionOmits() without their absent lines (bore then unreached).
    VIEW_TEST(testFrameInspectorNotRead, "frame.inspector.notread")
    {
        seamOwnPage = true;
        seamDropRod = false;
        {
            SeamRig rig;
            rig.demo.doc.set(rig.at("engine.layout"), 0.0);   // from the layout list: bore and stroke not read
            rig.host->tick(3);
            CHECK(!rig.onPage("engine.bore") && !rig.onPage("engine.stroke"));
            const std::vector<int> nr = rig.frame->fieldsNotRead();
            CHECK(std::find(nr.begin(), nr.end(), rig.at("engine.bore")) != nr.end());
            CHECK_MSG(rig.unreached().empty(), "unreached: " + joined(rig.unreached()));
            // Read again (one's own engine): on the page, and no longer declared.
            rig.demo.doc.set(rig.at("engine.layout"), 3.0);
            rig.host->tick(3);
            CHECK(rig.onPage("engine.bore") && rig.onPage("engine.stroke") && rig.frame->fieldsNotRead().empty());
            CHECK_MSG(rig.unreached().empty(), "unreached: " + joined(rig.unreached()));
            // A row dropped and not declared: caught, by name.
            seamDropRod = true;
            rig.frame->show(1);
            rig.frame->show(0);
            CHECK_MSG(rig.unreached() == std::vector<std::string>{ "engine.rod" }, "unreached: " + joined(rig.unreached()));
            seamDropRod = false;
        }
        // The frame's generated pages (no page of its own) leave out what sectionOmits() names, and say it absent.
        seamOwnPage = false;
        {
            SeamRig rig;
            rig.demo.doc.set(rig.at("engine.layout"), 0.0);
            rig.host->tick(3);
            CHECK(!rig.onPage("engine.bore") && rig.onPage("engine.rod"));
            const std::vector<int> nr = rig.frame->fieldsNotRead();
            CHECK(std::find(nr.begin(), nr.end(), rig.at("engine.stroke")) != nr.end());
            CHECK_MSG(rig.unreached().empty(), "unreached: " + joined(rig.unreached()));
        }
        seamOwnPage = true;
        return 0;
    }

    // ENGINE with a page of its own still carries the sections no workspace names (rest_), as generated pages after
    // its own: every field of them is on some page. With a selection, the selection's page alone.
    // Fails under: the own-page branch of makeInspector() without its generated(rest_) (FUEL's, ECU's ... fields then on
    // no page).
    VIEW_TEST(testFrameInspectorRest, "frame.inspector.rest")
    {
        seamOwnPage = true;
        seamDropRod = false;
        SeamRig rig;
        AppFrame& f = *rig.frame;
        rig.demo.doc.set(rig.at("engine.layout"), 3.0);
        rig.host->tick(3);
        CHECK(f.inspectorPageCount() > 1 && f.inspectorTitle(0) == "ENGINE");
        std::vector<std::string> titles;
        for (int p = 0; p < f.inspectorPageCount(); ++p)
            titles.push_back(f.inspectorTitle(p));
        for (const char* t : { "INTAKE", "FUEL", "VALVE", "BOOST", "EXHAUST", "ECU", "SOUND" })
            CHECK_MSG(std::find(titles.begin(), titles.end(), t) != titles.end(), std::string(t) + " not after ENGINE's page: "
                                                                                     + joined(titles));
        CHECK_MSG(rig.unreached().empty(), "unreached: " + joined(rig.unreached()));
        CHECK(rig.onPage("fuel.kind") && rig.onPage("sound.distance"));   // two of rest_'s fields
        return 0;
    }

    // A stand-in for card A's ChatView (ui/ links nothing of the assistant; its own panel is drawn in the root build's
    // build.chat): a framed box with a line of words and an "Add a key" button that calls the frame's key dialog.
    class StandInChat final : public tee::ui::Widget
    {
    public:
        StandInChat(uint32_t id, std::function<void()> addKey) : Widget(id), addKey_(std::move(addKey)) { title_ = "Chat"; }
        funkgui::Rect addKeyRect() const { return { bounds_.x + 12.0f, bounds_.y + 40.0f, 110.0f, 28.0f }; }
        void draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const override
        {
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(th);
            c.rrect(bounds_.x, bounds_.y, bounds_.w, bounds_.h, 6.0f, p.panel, 1.0f, p.edge);
            c.text("THE CHAT'S PANEL (CARD A'S)", bounds_.x + 12.0f, bounds_.y + 14.0f, tee::ui::look::kCaps, p.label);
            const funkgui::Rect b = addKeyRect();
            c.rrect(b.x, b.y, b.w, b.h, 5.0f, p.raised, 1.0f, p.edge);
            c.text("ADD A KEY", b.centreX(), b.y + 9.0f, tee::ui::look::kCaps, p.value, funkgui::Align::centre);
        }
        void pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController&, funkgui::HostServices&) override
        {
            if (addKeyRect().contains({ e.x, e.y }) && addKey_)
                addKey_();
        }
        void accessibility(std::vector<funkgui::A11yItem>& out) const override
        {
            funkgui::A11yItem it;
            it.id = id_;
            it.role = funkgui::A11yRole::staticText;
            it.bounds = bounds_;
            it.title = "Chat";
            out.push_back(it);
        }
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }

    protected:
        const char* kind() const override { return "chat"; }

    private:
        std::function<void()> addKey_;
    };

    funkgui::KeyEvent ch(char c, bool command = false)
    {
        funkgui::KeyEvent e;
        e.key = funkgui::Key::character;
        e.ch = static_cast<char32_t>(c);
        e.mods.ctrl = command;
        return e;
    }

    // The chat's place (the lead's ask, 25 Nov): no CHAT until a chat is mounted; CHAT opens it in the inspector's
    // column (the tabs and the ribbon give it room) and closes it; SETTINGS takes the column back. Its key dialog
    // (from the chat's "Add a key" and from KEY): the key typed and pasted shows as stars and a count, never itself
    // (not drawn, not in accessibility), Enter saves it through the shell and forgets it here, a refusal is said in
    // words, Escape closes; while it is open the frame behind takes no key.
    VIEW_TEST(testFrameChat, "frame.chat")
    {
        FrameRig rig(1100, 700, 2.0f, 4.6, true, true);
        AppFrame& f = *rig.frame;
        rig.showWorkspace("tune");
        CHECK(boundsOf(*rig.host, "Chat", funkgui::A11yRole::button).isEmpty() && !f.chatMounted());
        auto chat = std::make_unique<StandInChat>(f.nextId(), [&f] { f.openKeyDialog(); });
        StandInChat* const panel = chat.get();
        f.mountChat(std::move(chat));
        rig.host->tick(10);
        CHECK(!f.chatOpen() && !panel->shown());   // closed at first
        CHECK(clickOn(*rig.host, "Chat") && f.chatOpen() && panel->shown());
        CHECK(panel->bounds().x >= f.stageRect().right() && f.ribbonRect().isEmpty() && f.inspectorTabRect(0).bottom() > 0.0f);
        for (int p = 0; p < f.inspectorPageCount(); ++p)   // the tabs give their room
            CHECK(boundsOf(*rig.host, f.inspectorTitle(p), funkgui::A11yRole::button).isEmpty() || f.inspectorPageCount() < 2);
        golden("frame.chat.open", *rig.host);
        // SETTINGS takes the column; CHAT again gives it back to the chat; CHAT closes it, the inspector as it was.
        CHECK(clickOn(*rig.host, "Settings") && !f.chatOpen() && f.settingsShown());
        CHECK(clickOn(*rig.host, "Chat") && f.chatOpen());
        CHECK(clickOn(*rig.host, "Settings") && !f.chatOpen() && f.settingsShown());
        CHECK(clickOn(*rig.host, "Settings") && !f.settingsShown());
        CHECK(clickOn(*rig.host, "Chat") && clickOn(*rig.host, "Chat") && !f.chatOpen() && !f.ribbonRect().isEmpty());
        // The key dialog from the chat's "Add a key".
        CHECK(clickOn(*rig.host, "Chat"));
        const funkgui::Rect add = panel->addKeyRect();
        rig.host->click(add.centreX(), add.centreY());
        rig.host->tick(10);
        CHECK(f.keyDialogOpen());
        tee::ui::KeyDialog& d = *f.keyDialog();
        CHECK(d.mask() == "none saved");
        const std::string secret = "sk-ant-api03-TESTKEYabcdefghijklmnopqrstuvwxyz0123456789-wxyz";
        TYPE_TEXT(*rig.host, "sk-ant-");
        rig.host->setClipboard(secret.substr(7) + "\n");
        PRESS_KEYS(*rig.host, "ctrl+v");               // pasted: its line break dropped
        rig.host->tick(10);
        CHECK_MSG(d.typed() == secret.size(), std::to_string(d.typed()));
        // Ctrl-Z is the dialog's (typed nothing), not the build's undo. By hand: the Panel's answer is the requirement,
        // and HeadlessHost::keys() does not return it.
        CHECK(f.key(ch('z', true)) && rig.demo.doc.canUndo() == false);
        CHECK(d.typed() == secret.size());
        // Never the key: not in accessibility, not in the words drawn (the field says how many characters).
        const std::string said = allText(*rig.host);
        CHECK_MSG(said.find("TESTKEY") == std::string::npos && said.find(std::to_string(secret.size()) + " characters") != std::string::npos, said);
        golden("frame.chat.key", *rig.host);
        // A refusal in words; the typed key forgotten all the same.
        rig.refuseKey = "the key was refused: 401, not a valid key";
        PRESS_KEYS(*rig.host, "return");
        rig.host->tick(5);
        CHECK(rig.saves == 1 && d.typed() == 0 && d.messageIsError() && d.message() == rig.refuseKey && f.keyDialogOpen());
        picture("frame.chat.key.refused", *rig.host);
        // Saved: the mask's last four, the key forgotten here.
        rig.refuseKey.clear();
        rig.host->setClipboard(secret);
        PRESS_KEYS(*rig.host, "ctrl+v,return");
        rig.host->tick(5);
        CHECK(rig.savedKey == secret && d.typed() == 0 && !d.messageIsError());
        CHECK_MSG(d.mask() == "saved, ending ...wxyz", d.mask());
        // Escape closes it; KEY in the chat's header opens it again, REMOVE removes the key.
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(5);
        CHECK(!f.keyDialogOpen() && f.chatOpen());
        CHECK(clickOn(*rig.host, "Key") && f.keyDialogOpen());
        CHECK(clickOn(*rig.host, "Remove") && rig.savedKey.empty() && d.mask() == "none saved");
        CHECK(clickOn(*rig.host, "Close") && !f.keyDialogOpen());
        return 0;
    }
}

#include <thread>

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    bool ready(std::future<bool>& f) { return f.wait_for(std::chrono::seconds(0)) == std::future_status::ready; }

    // The assistant's question to the owner (card A's SessionParts::ask; the lead's ask, 25 Nov): asked from another
    // thread, shown on the frame's tick with the asker's words (LOAD, KEEP), the safe answer (KEEP) with the focus;
    // Escape and Enter on it answer no, a press on LOAD (or Tab then Enter) yes; one question at a time, the next once
    // the first is answered; every key the dialog's while it is open; a frame that goes answers what is left no.
    VIEW_TEST(testFrameAsk, "frame.ask")
    {
        const std::string load = "Claude asks to load \"Hot cam\". The open build, \"Demo V8\", has unsaved changes, which "
                                 "would be lost. Load it?";
        std::future<bool> first, second, third;
        {
            FrameRig rig(1100, 700, 2.0f, 4.6, true, true);
            AppFrame& f = *rig.frame;
            std::thread worker([&] {
                first = f.ask(load, "Load", "Keep");
                second = f.ask("Claude asks to save this build as \"Demo V8 (2)\". Save it?");
            });
            worker.join();
            CHECK(!f.askOpen());   // shown on the frame's tick, not from the asker's thread
            rig.host->tick(5);
            CHECK(f.askOpen() && f.askDialog()->question() == load && !f.askDialog()->focusOnYes());
            golden("frame.ask", *rig.host);
            // Every key is the dialog's: Ctrl-Z does not undo the build behind it. By hand: the Panel's answer is the
            // requirement, and HeadlessHost::keys() does not return it.
            funkgui::KeyEvent z;
            z.key = funkgui::Key::character;
            z.ch = U'z';
            z.mods.ctrl = true;
            CHECK(f.key(z) && f.askOpen() && !ready(first));
            // Enter presses KEEP (the focus): no. Nothing answers yes by itself.
            PRESS_KEYS(*rig.host, "return");
            CHECK(ready(first) && first.get() == false);
            rig.host->tick(5);
            CHECK(f.askOpen() && f.askDialog()->question().find("save this build") != std::string::npos);
            CHECK(boundsOf(*rig.host, "Yes", funkgui::A11yRole::button).w > 0.0f);   // no words given: YES and NO
            CHECK(clickOn(*rig.host, "Yes") && ready(second) && second.get() == true && !f.askOpen());
            // Escape is no; Tab then Enter is yes.
            third = f.ask(load, "Load", "Keep");
            rig.host->tick(5);
            PRESS_KEYS(*rig.host, "escape");
            CHECK(ready(third) && third.get() == false);
            std::future<bool> fourth = f.ask(load, "Load", "Keep");
            rig.host->tick(5);
            PRESS_KEYS(*rig.host, "tab");
            CHECK(f.askDialog()->focusOnYes());
            PRESS_KEYS(*rig.host, "return");
            CHECK(ready(fourth) && fourth.get() == true);
            // Two left when the frame goes: both answered no.
            first = f.ask(load, "Load", "Keep");
            second = f.ask(load, "Load", "Keep");
            rig.host->tick(5);
            CHECK(f.askOpen() && !ready(first) && !ready(second));
        }
        CHECK(ready(first) && first.get() == false && ready(second) && second.get() == false);
        return 0;
    }

    // A question its asker has given up on leaves the screen (card A's, the lead's review of 27 Nov, item 3: load_build
    // waits askSeconds, then answers Claude "the owner did not answer"): its flag raised from the asker's thread, an open
    // question closes on the frame's next tick, its future ready and false, and the next one opens; a queued one so
    // raised before its turn never opens (its future false) and the one behind it opens instead; with no flag, as today.
    VIEW_TEST(testFrameAskWithdrawn, "frame.ask.withdrawn")
    {
        FrameRig rig(1100, 700, 2.0f, 4.6, true, true);
        AppFrame& f = *rig.frame;
        auto flagA = std::make_shared<std::atomic<bool>>(false), flagB = std::make_shared<std::atomic<bool>>(false);
        std::future<bool> a, b, c;
        std::thread asker([&] {
            a = f.ask("Claude asks to load \"Hot cam\". Load it?", "Load", "Keep", flagA);
            b = f.ask("Claude asks to load \"Cold cam\". Load it?", "Load", "Keep", flagB);
            c = f.ask("Claude asks to save this build. Save it?");   // no flag: as today
        });
        asker.join();
        rig.host->tick(3);
        CHECK(f.askOpen() && f.askDialog()->question().find("Hot cam") != std::string::npos);
        // (2) the queued one given up before its turn; (1) then the open one, both from the asker's thread.
        std::thread giveUp([&] {
            flagB->store(true, std::memory_order_release);
            flagA->store(true, std::memory_order_release);
        });
        giveUp.join();
        CHECK(!ready(a));   // closed on the frame's tick, not from the asker's thread
        rig.host->tick(1);
        CHECK_MSG(ready(a) && a.get() == false, "the open question withdrawn did not close on the next tick");
        CHECK(ready(b) && b.get() == false);   // never shown
        CHECK_MSG(f.askOpen() && f.askDialog()->question().find("save this build") != std::string::npos,
                  f.askOpen() ? f.askDialog()->question() : std::string("no question open"));
        CHECK(f.focus() >= 0 && f.item(f.focus()).takesAllKeys());   // the dialog has the keys
        // (3) the unflagged one: answered as today.
        CHECK(clickOn(*rig.host, "Yes") && ready(c) && c.get() == true && !f.askOpen());
        // One withdrawn while open with nothing behind it: the dialog goes, the focus with it, the frame laid out.
        auto flagD = std::make_shared<std::atomic<bool>>(false);
        std::future<bool> d = f.ask("Claude asks to load \"Hot cam\". Load it?", "Load", "Keep", flagD);
        rig.host->tick(2);
        CHECK(f.askOpen() && !boundsOf(*rig.host, "Keep", funkgui::A11yRole::button).isEmpty());
        flagD->store(true, std::memory_order_release);
        rig.host->tick(1);
        CHECK(ready(d) && d.get() == false && !f.askOpen() && f.focus() < 0);
        CHECK(boundsOf(*rig.host, "Keep", funkgui::A11yRole::button).isEmpty());   // the dialog's own answer gone
        // A flag raised after its answer changes nothing.
        auto flagE = std::make_shared<std::atomic<bool>>(false);
        std::future<bool> e = f.ask("Claude asks to save this build. Save it?", {}, {}, flagE);
        rig.host->tick(2);
        CHECK(clickOn(*rig.host, "Yes") && ready(e) && e.get() == true);
        flagE->store(true, std::memory_order_release);
        rig.host->tick(2);
        CHECK(!f.askOpen());
        return 0;
    }
}

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    // The card on the picture (J2's PartCard, wired by the frame): a press that selects a part on ENGINE's stage opens
    // a card over the stage with the part's first fields; Escape closes it; a press on another part moves it; another
    // workspace closes it. The real rail (ENGINE as its package draws it).
    VIEW_TEST(testFramePartCard, "frame.card")
    {
        FrameRig rig(1280, 800, 2.0f, 4.6, false);
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        CHECK(!f.partCard().isOpen());
        // A press that selects a part: a walk over the stage until one does.
        const funkgui::Rect st = f.stageRect();
        bool chose = false;
        for (float y = st.y + 40.0f; y < st.bottom() - 20.0f && !chose; y += 24.0f)
            for (float x = st.x + 40.0f; x < st.right() - 20.0f && !chose; x += 24.0f)
            {
                rig.host->moveTo(x, y, 1);
                rig.host->click(x, y);
                rig.host->tick(10);
                chose = !f.selection().empty() && f.partCard().isOpen();
            }
        CHECK_MSG(chose, "no press on ENGINE's stage opened a card");
        if (!chose)
            return 0;
        CHECK(f.partCardItem().shown() && st.contains({ f.partCardItem().bounds().x, f.partCardItem().bounds().y }));
        CHECK_MSG(f.partCard().path() == f.selection().path(), f.partCard().path());
        picture("frame.card", *rig.host);   // ENGINE is U2's stage: a picture, not a golden of mine
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(5);
        CHECK(!f.partCard().isOpen() && !f.partCardItem().shown());
        return 0;
    }

    // F11 (FG4; the lead's word, 17 Dec, after FG2's step (a)): the frame's full screen through FrameServices'
    // toggleFullScreen, once a press: a held F11's repeats do not call it again, a modifier makes it not F11, and nothing
    // else of the frame changes (the workspace, the focus, the document, the accessibility tree). Not served: not
    // taken. Fails under: F11 not bound in AppFrame::key, or KeyEvent::repeat not read there.
    VIEW_TEST(testFrameF11, "frame.f11")
    {
        FrameRig rig;
        AppFrame& f = *rig.frame;
        rig.showWorkspace("engine");
        rig.host->tick(5);
        const int shown = f.shown(), focus = f.focus(), steps = rig.demo.doc.steps();
        const uint32_t a11y = f.a11yRevision();
        funkgui::KeyEvent k;
        k.key = funkgui::Key::f11;
        CHECK(f.key(k));
        CHECK(rig.fullScreens == 1 && rig.full);
        k.repeat = true;
        for (int i = 0; i < 5; ++i)
            CHECK(f.key(k));                             // held: taken, nothing more
        CHECK(rig.fullScreens == 1);
        k.repeat = false;
        k.mods.ctrl = true;
        f.key(k);
        CHECK(rig.fullScreens == 1);                     // Ctrl+F11 is not F11
        k.mods.ctrl = false;
        CHECK(f.key(k));
        CHECK(rig.fullScreens == 2 && !rig.full);
        rig.host->tick(5);
        CHECK(f.shown() == shown && f.focus() == focus && rig.demo.doc.steps() == steps && f.a11yRevision() == a11y);
        // not served: F11 is not the frame's
        tee::ui::DemoRig demo;
        AppFrame bare(demo.doc, demo.units, demo.engine, tee::ui::FrameServices{}, &demo.engine, &demo.engine,
                      tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(bare, 0, 2.0f);
        host.tick(5);
        CHECK(!bare.key(k));
        return 0;
    }
}
