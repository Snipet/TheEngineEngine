// tests/ui/build/PageHeldTests.cpp: the inspector's page is not made again under a drag of one of its rows (IE-1; fault
// 2 of docs/handoffs/v-drag-defects.md). ENGINE's page is made again when the bore, the stroke or the displacement moves
// (Workspace::inspectorKey), and the row's own drag is no gesture of the frame's controller: a drag of Bore stopped
// after its first 3 px. With the page held the whole drag reaches a running engine, so it is listened to as well (the rule
// of 22 Dec: what writes sizes into a running engine is heard, sample by sample):
//
//   build.page.held          the drag follows the hand to its end; one step of undo
//   build.page.held.wheel    three quick notches, the page held in their burst: none is lost, and they are one step of undo
//   build.listen.held        Bore dragged 7 px by its row in the application's frame, the roadster idling: Listen.h's meters and
//                            bounds, at three moments of the cycle. Of 75, on the simulator of 23 Dec (b458b753): the tick 1.26 to
//                            2.68 times the idle's own, the bound being 3, the worst with the starter held 3920 samples longer;
//                            the thump 1.08 at the most, for 1.7. The idle's beat moves with the simulator: see Listen.h.
//                            With TEE_HELD_FAR=1 it drags 10, 25 and 45 px, which no entry of ours does: they TICK today. Half a
//                            second after the drag begins the simulator still sets something in one step: one sample's corner,
//                            growing with the size the bore has got. Times the idle's own, at the worst of three moments:
//                                         10 px   25 px   45 px
//                                tick     4.53    11.3    15.2    for 3
//                                thump    1.06    1.63    2.12    for 1.7
//                            They wait for N1's pipes, n1-pipes-smooth, in the fourth window. When it is in, drag these always.
//                            By hand: TEE_HELD_FAR=1 tee-ui-build-tests build.listen.held
#include "build/Listen.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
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
            : frame(doc, units, telemetry, tee::ui::buildServices(spare, TEE_UI_BUILDS_DIR, std::filesystem::path(TEE_UI_OUT_DIR) / "builds", {})),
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

    listen::Hand drag(float px)
    {
        listen::Hand h{ "Bore dragged " + std::to_string(static_cast<int>(px)) + " px by its row", "engine.bore", 0.0009 * static_cast<double>(px) };
        h.way = [px](const tee::ui::Workspace&) { return funkgui::Point{ px, 0.0f }; };
        h.frames = 53;
        return h;
    }

    // Fails under: the page not held (the drag ends at 3 px); a write not sent; a sample added at each write.
    BUILD_TEST(pageHeldListenTest, "build.listen.held")
    {
        tee::Build spare(rig.sim->fields());
        listen::Stage stage;
        stage.open = [&spare](tee::ui::BuildDoc& doc) { return std::make_unique<RowPage>(spare, doc); };
        std::vector<listen::Hand> hands{ drag(7.0f) };
        if (std::getenv("TEE_HELD_FAR") != nullptr)
            hands = { drag(10.0f), drag(25.0f), drag(45.0f) };
        const char* roadster = "archetypes/twin-cam-roadster-18.json";
        listen::Bounds bounds{};
        bounds.tick = 3.0;
        bounds.tickOfPeak = 0.02;
        bounds.thump = 1.7;
        // (of 75 moments: in 10 ms 0.01 and 0.00 at the most; in 50 ms 0.51 and 0.66; and it is heard after 199 samples at the soonest)
        bounds.begun = { { 10, 0.3, 0.1 }, { 50, 1.0, 1.25 } };
        bounds.silent = 96;
        listen::play(rig, stage, hands, { { roadster, 0 }, { roadster, 3920 }, { roadster, 5200 } }, bounds);
        return 0;
    }
}
