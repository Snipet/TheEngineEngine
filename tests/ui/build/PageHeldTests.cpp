// tests/ui/build/PageHeldTests.cpp: the inspector's page is not made again under a drag of one of its rows (IE-1; fault
// 2 of docs/handoffs/v-drag-defects.md). ENGINE's page is made again when the bore, the stroke or the displacement moves
// (Workspace::inspectorKey), and the row's own drag is no gesture of the frame's controller: a drag of Bore stopped
// after its first 3 px. With the page held the whole drag reaches a running engine, so it is listened to as well (the rule
// of 22 Dec: what writes sizes into a running engine is heard, sample by sample):
//
//   build.page.held          the drag follows the hand to its end; one step of undo
//   build.page.held.wheel    three quick notches, the page held in their burst: none is lost, and they are one step of undo
//   build.listen.held        Bore dragged 45 px by its row in the application's frame, 83 to 127 mm, the roadster idling, once, at the
//                            moment of the most tick: Listen.h's meters and bounds, held to the louder of two idles, the engine's own and the one it
//                            comes to (Bounds::there): at 127 mm it idles 1.7 times as loud by itself. Of 75 moments of the cycle, on
//                            the simulator of 24 Dec (a016acf6), the most, times that idle, and where for the worst (the starter held so
//                            many samples longer):
//                                                    10 px         25 px         45 px
//                                tick, for 3         1.07          1.04          1.15 (5520)
//                                thump, for 1.7      1.04          1.16 (4640)   1.04
//                                loudest, for 2      1.01          1.02          1.01 (4960)
//                            They ticked at 4.5, 11.3 and 15.2 times the first idle's. Two mends ended it, either enough at these sizes: the
//                            pipes' ramp (e76c023a, ff57c381) and the open end's sound (2a4626dd). THIS CASE HEARS THE TICK ONLY WITH BOTH
//                            LOST, and one drag of 45 px is enough for it: 4.49 of the tick's bound here, and over 4 at each of 15 moments of the
//                            cycle (30 Dec). Of the bound, 0.52 with the ramp cut from 2 s to 0.08, 0.49 without the open end's, 4.60 without
//                            either (VER-E, 24 Dec). Each alone, taken out in turn that day: the open end's is held by RadiateTest.cpp's "a
//                            tail bore typed while idling is not heard as a tick" (its half in network.fm; exhaust.fm's only with the ramp
//                            cut too); the ramp by GeometryInPlaceTest.cpp's "makes no click" and "high band" cases when the pipes step at
//                            once, and by no case of either file, nor of tests/ui's listening, when it is cut to 0.08 s.
//   build.enginenightly.held nightly: the same 45 px at three moments, the worst of each meter among them, and 25 and 10 px once
#include "build/Listen.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

namespace
{
    using namespace tee::test::build;
    namespace listen = tee::test::listen;

    // V's drag on V's build: the value moved 45 px to the right, 3 px at a time. It follows the hand to the end, one step
    // of undo, and the page is made again once it is let go. A change of units in the drag waits as well.
    // Fails under: AppFrame::tick's `held` without `doc_.gestureOpen()`.
    BUILD_TEST(pageHeldTest, "build.page.held")
    {
        std::vector<std::string> warnings;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json",
                                      tee::BuildPart::Whole, warnings, error), error);
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("engine"));
        rig.host->tick(10);
        for (const char* path : { "engine.bore", "engine.stroke" })
        {
            const int field = rig.doc->find(path);
            CHECK(field >= 0);
            // its row wheeled into view as a person would (which leaves it typing: Escape)
            CHECK_MSG(f.openInspectorValue(path) == tee::ui::AppFrame::Opened::typing, std::string(path) + " did not open");
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(30);
            const funkgui::Rect v = f.inspectorValueRect(path);
            CHECK_MSG(!v.isEmpty(), std::string(path) + " is not in view");
            if (v.isEmpty())
                continue;
            const double was = rig.doc->get(field);
            const std::uint64_t step = rig.build->undoStep();
            funkgui::PointerEvent e;
            e.x = v.centreX();
            e.y = v.centreY();
            f.pointerMove(e);
            f.pointerDown(e);
            double last = was;
            for (int px = 3; px <= 45; px += 3)
            {
                e.x = v.centreX() + static_cast<float>(px);
                f.pointerDrag(e);
                rig.host->tick(1);
                const double now = rig.doc->get(field);
                CHECK_MSG(now > last, std::string(path) + " stopped following at " + std::to_string(px) + " px");
                last = now;
                if (px == 21)
                    rig.units.choose(tee::ui::Quantity::length, "in");
            }
            const tee::ui::FieldInfo& info = rig.doc->info(field);
            const double want = info.logTaper ? last : was + (info.max - info.min) * 45.0 / 240.0;
            CHECK_MSG(std::fabs(last - want) < 1e-6, std::string(path) + " ends at " + std::to_string(last) + ", not "
                                                         + std::to_string(want));
            CHECK(rig.doc->gestureOpen());
            f.pointerUp(e);
            rig.host->tick(2);
            CHECK(!rig.doc->gestureOpen() && rig.build->undoStep() != step);
            CHECK(rig.build->undo());
            CHECK_MSG(rig.doc->get(field) == was && rig.build->undoStep() == step, std::string(path) + ": not one step of undo");
            rig.units.choose(tee::ui::Quantity::length, "mm");
            rig.host->tick(2);
        }
        return 0;
    }

    // Three notches a tenth of a second apart. Without the page held it is made again after each, and they are three steps of undo;
    // before the list stood as it did (PageStandsTests.cpp), Bore's and the displacement's second and third were lost as well
    // (VER-E's find). Fails under: `held` as above.
    BUILD_TEST(pageHeldWheel, "build.page.held.wheel")
    {
        for (const char* path : { "engine.cylinders", "engine.bore", "engine.displacement" })
        {
            rig.reset();
            const bool own = std::string(path) == "engine.displacement";   // (the roadster is sized by its bore: it has no such row)
            if (own)
            {
                const int custom = rig.doc->find("engine.custom");
                CHECK(custom >= 0);
                rig.doc->set(custom, 1.0);
            }
            else
            {
                std::vector<std::string> notes;
                std::string error;
                CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json", tee::BuildPart::Whole, notes, error), error);
            }
            tee::ui::AppFrame& f = *rig.frame;
            f.show(f.find("engine"));
            f.inspectorRows()->rows().fold("BY HAND", false);   // (the crank's own rows)
            rig.host->tick(20);
            CHECK_MSG(f.openInspectorValue(path) == tee::ui::AppFrame::Opened::typing, std::string(path) + " did not open");
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(40);
            const int field = rig.doc->find(path);
            const std::uint64_t step = rig.build->undoStep();
            const double was = rig.doc->get(field);
            double last = was;
            for (int n = 1; n <= 3; ++n)
            {
                const funkgui::Rect v = f.inspectorValueRect(path);
                CHECK_MSG(!v.isEmpty(), std::string(path) + " is not in view");
                rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
                rig.host->tick(6);
                CHECK_MSG(rig.doc->get(field) > last, std::string(path) + ": notch " + std::to_string(n) + " was lost");
                last = rig.doc->get(field);
            }
            rig.host->tick(60);
            CHECK(rig.build->undo());
            CHECK_MSG(rig.doc->get(field) == was && rig.build->undoStep() == step, std::string(path) + ": three quick notches are not one step of undo");
        }
        return 0;
    }

    // The application's whole frame, the pointer on Bore's value in ENGINE's page.
    struct RowPage final : listen::Page
    {
        tee::ui::Units units;
        NoTelemetry telemetry;
        tee::ui::AppFrame frame;
        tee::test::GestureWatch watch;
        funkgui::HeadlessHost host;
        funkgui::PointerEvent at;

        RowPage(tee::Build& spare, tee::ui::BuildDoc& doc)
            : frame(doc, units, telemetry, tee::ui::buildServices(spare, TEE_UI_BUILDS_DIR, tee::test::build::outDir() / "builds", {})),
              watch(frame, doc, [](const std::string& why) { failAt(__FILE__, __LINE__, why); }), host(watch, 0, 2.0f)
        {
            host.tick(10);
            frame.show(frame.find("engine"));
            host.tick(10);
            CHECK(frame.openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
            host.tick(2);
            frame.key({ funkgui::Key::escape });
            host.tick(30);
            const funkgui::Rect v = frame.inspectorValueRect("engine.bore");
            CHECK_MSG(!v.isEmpty(), "Bore is not in view");
            at.x = v.centreX();
            at.y = v.centreY();
        }
        // A pixel a frame, then held; let go 0.9 s after it went down.
        void step(const listen::Hand& hand, int step) override
        {
            if (step == 0)
            {
                watch.pointerMove(at);
                watch.pointerDown(at);
            }
            else if (step <= hand.frames && static_cast<float>(step) <= hand.way(frame.current()).x)
            {
                at.x += 1.0f;
                watch.pointerDrag(at);
            }
            else if (step > hand.frames)
                watch.pointerUp(at);
            host.tick(1);
        }
    };

    listen::Hand drag(float px, bool once)
    {
        listen::Hand h{ "Bore dragged " + std::to_string(static_cast<int>(px)) + " px by its row", "engine.bore", 0.0009 * static_cast<double>(px) };
        h.way = [px](const tee::ui::Workspace&) { return funkgui::Point{ px, 0.0f }; };
        h.frames = 53;
        h.once = once;
        return h;
    }

    // The hands on the roadster's moments, three at least (Listen.h); a hand played `once` is played at the first.
    void listenTo(tee::test::build::Rig& rig, const std::vector<listen::Hand>& hands, const std::vector<int>& moments)
    {
        tee::Build spare(rig.sim->fields());
        listen::Stage stage;
        stage.open = [&spare](tee::ui::BuildDoc& doc) { return std::make_unique<RowPage>(spare, doc); };
        std::vector<listen::Turn> turns;
        for (const int later : moments)
            turns.push_back({ "archetypes/twin-cam-roadster-18.json", later });
        listen::Bounds bounds{};
        bounds.tick = 3.0;
        bounds.tickOfPeak = 0.02;
        bounds.thump = 1.7;
        // (of 75 moments: in 10 ms 0.01 and 0.00 at the most; in 50 ms 0.51 and 0.66; and it is heard after 199 samples at the soonest)
        bounds.begun = { { 10, 0.3, 0.1 }, { 50, 1.0, 1.25 } };
        bounds.silent = 96;
        bounds.there = true;             // (127 mm is another engine, and idles louder: held to the louder of the two idles)
        listen::play(rig, stage, hands, turns, bounds);
    }

    // Fails under: the page not held (the drag ends at 3 px); a write not sent; a sample added at each write; both of the tick's
    // mends lost.
    BUILD_TEST(pageHeldListenTest, "build.listen.held")
    {
        listenTo(rig, { drag(45.0f, true) }, { 5520, 4640, 4960 });
        return 0;
    }

    BUILD_TEST(pageHeldListenNightlyTest, "build.enginenightly.held")
    {
        listenTo(rig, { drag(45.0f, false), drag(25.0f, true), drag(10.0f, true) }, { 4640, 4960, 5520 });
        return 0;
    }
}
