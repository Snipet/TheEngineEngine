// tests/ui/build/PageHeldTests.cpp: the inspector's page is not made again under a drag of one of its rows (IE-1; fault
// 2 of docs/handoffs/v-drag-defects.md). ENGINE's page is made again when the bore, the stroke or the displacement moves
// (Workspace::inspectorKey), and the row's own drag is no gesture of the frame's controller: a drag of Bore stopped
// after its first 3 px. With the page held the whole drag reaches a running engine, so it is listened to as well (the rule
// of 22 Dec: what writes sizes into a running engine is heard, sample by sample):
//
//   build.page.held          the drag follows the hand to its end; one step of undo
//   build.page.held.wheel    three quick notches, the page held in their burst: none is lost, and they are one step of undo
//   build.listen.held        Bore dragged 7 px by its row, the roadster idling: it runs on, and nothing is heard that the same
//                            engine left alone has not, by VALVES' meters and bounds (ValvesListenTests.cpp)
//                            Where in the idle's beat the hand falls moves the 7 px drag's tick: at twelve moments of it (the
//                            engine 0 to 117 ms older at the press, in steps of 512 samples) 1.13 to 2.17 times the idle's own,
//                            the bound being 3, and the thump 0.97 to 1.02. The case plays 2.15.
//                            With TEE_HELD_FAR=1 it drags 10, 25 and 45 px, which no entry of ours does: they TICK today. Half a
//                            second after the drag begins the simulator still sets something in one step: one sample's corner,
//                            growing with the size the bore has got. Times the idle's own, the bound being 3 (f7ad62d5, 23 Dec):
//                                7 px   10 px   25 px   45 px
//                                2.2    3.9     11.7    15.7    here
//                                -      2.6     16      23      in the application (0.0030, 0.0190, 0.0270)
//                            and a thump, over a millisecond: 1.74 and 2.32 at 25 and 45 px, the bound being 1.7 (0.98 at 7 px).
//                            The loudest sample stays under twice the idle's. N1's n1-pipes-smooth cures it (N1's own run of the
//                            45 px drag: 1.2). When it is in, drag these always.
//                            By hand: TEE_HELD_FAR=1 tee-ui-build-tests build.listen.held
// (its name puts it in the entry of the listening cases: ui.build.page has its share of an entry without it)
#include "build/EngineRig.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>
#include <vector>

namespace
{
    using namespace tee::test::build;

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

    constexpr int kFrame = 800;                       // samples a frame, 1/60 s at 48 kHz
    constexpr int kPress = 240, kUp = 294, kEnd = 540;   // the hand goes down at 4 s and lets go at 4.9; the listening ends at 9 s

    struct Heard
    {
        std::vector<float> sound[2];                  // each side, from the hand's going down on
        double least = 1e9, most = 0.0;               // rpm

        double peak() const
        {
            double loudest = 0.0;
            for (const auto& side : sound)
                for (const float x : side)
                    loudest = std::max(loudest, std::fabs(static_cast<double>(x)));
            return loudest;
        }
        // The sharpest corner, its two sides `over` samples long, and when it is (s): one sample, a tick; 48, a thump.
        std::pair<double, double> corner(std::size_t over) const
        {
            double sharpest = 0.0, at = 0.0;
            for (const auto& side : sound)
                for (std::size_t i = 2 * over; i < side.size(); ++i)
                    if (const double c = std::fabs(static_cast<double>(side[i]) - 2.0 * static_cast<double>(side[i - over]) + static_cast<double>(side[i - 2 * over]));
                        c > sharpest)
                    {
                        sharpest = c;
                        at = kPress / 60.0 + static_cast<double>(i) / 48000.0;
                    }
            return { sharpest, at };
        }
    };

    // Bore dragged `px` to the right by its row, a pixel a frame, the engine idling; 0: no hand.
    Heard heard(Rig& rig, PlayedEngine& engine, int px)
    {
        Heard h;
        rig.reset();
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json", tee::BuildPart::Whole, notes, error), error);
        tee::EnginePlayer& player = *engine.player;
        player.reset();
        CHECK_MSG(engine.follow(*rig.build, "the roadster"), engine.error);
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("engine"));
        rig.host->tick(10);
        CHECK(f.openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        rig.host->tick(2);
        f.key({ funkgui::Key::escape });
        rig.host->tick(30);
        const funkgui::Rect v = f.inspectorValueRect("engine.bore");
        CHECK(!v.isEmpty());
        const int speed = player.telemetryIndex("engine.speed"), state = player.telemetryIndex("engine.state"), bore = rig.doc->find("engine.bore");
        std::vector<double> sent;
        for (int i = 0; i < rig.doc->count(); ++i)
            sent.push_back(rig.doc->get(i));
        const double was = rig.doc->get(bore);
        funkgui::PointerEvent e;
        e.x = v.centreX();
        e.y = v.centreY();
        float buffer[2][kFrame];
        for (int frame = 0; frame < kEnd; ++frame)
        {
            player.controls().ignition = frame < 30 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
            if (px > 0 && frame >= kPress && frame <= kUp)
            {
                const int step = frame - kPress;
                if (step == 0)
                {
                    rig.watch->pointerMove(e);
                    rig.watch->pointerDown(e);
                }
                else if (step <= px)
                {
                    e.x = v.centreX() + static_cast<float>(step);
                    rig.watch->pointerDrag(e);
                }
                if (frame == kUp)
                    rig.watch->pointerUp(e);
                rig.host->tick(1);
                // What the hand wrote is sent before the frame's sound, as the application does.
                for (int i = 0; i < rig.doc->count(); ++i)
                    if (const double now = rig.doc->get(i); now != sent[static_cast<std::size_t>(i)])
                    {
                        sent[static_cast<std::size_t>(i)] = now;
                        const int spec = player.specIndex(rig.doc->info(i).path);
                        CHECK_MSG(spec >= 0, rig.doc->info(i).path + " is no field of the simulator's");
                        if (spec >= 0)
                            player.setSpec(static_cast<std::size_t>(spec), now);
                    }
            }
            player.process(buffer[0], buffer[1], kFrame);
            if (frame < kPress)
                continue;
            for (int side = 0; side < 2; ++side)
                h.sound[side].insert(h.sound[side].end(), buffer[side], buffer[side] + kFrame);
            const double rpm = player.telemetry(static_cast<std::size_t>(speed)) * 9.5492966;
            h.least = std::min(h.least, rpm);
            h.most = std::max(h.most, rpm);
            CHECK_MSG(player.telemetry(static_cast<std::size_t>(state)) == 2.0, std::to_string(px) + " px: the engine stopped at " + std::to_string(frame / 60.0) + " s");
        }
        const tee::ui::FieldInfo& info = rig.doc->info(bore);
        const double by = rig.doc->get(bore) - was, want = (info.max - info.min) * px / 240.0;
        CHECK_MSG(std::fabs(by - want) < 1e-6, std::to_string(px) + " px: the bore moved by " + std::to_string(by) + ", not " + std::to_string(want));
        return h;
    }

    void listen(Rig& rig, std::initializer_list<int> drags)
    {
        PlayedEngine engine(rig);
        CHECK_MSG(engine.player != nullptr, engine.error);
        if (engine.player == nullptr)
            return;
        const Heard alone = heard(rig, engine, 0);
        const double idle = alone.peak(), tickAlone = alone.corner(1).first, thumpAlone = alone.corner(48).first;
        for (const int px : drags)
        {
            const Heard h = heard(rig, engine, px);
            const std::string what = "Bore dragged " + std::to_string(px) + " px";
            const auto [tick, tickAt] = h.corner(1);
            const auto [thump, thumpAt] = h.corner(48);
            std::printf("  %s: peak %.4f (%.2f), tick %.5f (%.2f) at %.3f s, thump %.5f (%.2f) at %.3f s, %.0f to %.0f rpm\n", what.c_str(), h.peak(), h.peak() / idle, tick,
                        tick / tickAlone, tickAt, thump, thump / thumpAlone, thumpAt, h.least, h.most);
            CHECK_MSG(h.sound[0] != alone.sound[0], what + ": the engine did not hear the hand");
            CHECK_MSG(idle > 0.005 && h.peak() < 2.0 * idle, what + ": a sample of " + std::to_string(h.peak()) + "; left alone " + std::to_string(idle));
            CHECK_MSG(tick < std::max(3.0 * tickAlone, 0.02 * idle), what + ": a tick of " + std::to_string(tick) + " at " + std::to_string(tickAt) + " s; left alone " + std::to_string(tickAlone));
            CHECK_MSG(thump < 1.7 * thumpAlone, what + ": a thump of " + std::to_string(thump) + " at " + std::to_string(thumpAt) + " s; left alone " + std::to_string(thumpAlone));
            CHECK_MSG(h.least > 0.85 * alone.least && h.most < 1.15 * alone.most, what + ": " + std::to_string(h.least) + " to " + std::to_string(h.most) + " rpm");
        }
    }

    // Fails under: the page not held (the drag ends at 3 px); a write not sent; a sample added at each write.
    BUILD_TEST(pageHeldListenTest, "build.listen.held")
    {
        if (std::getenv("TEE_HELD_FAR") != nullptr)
            listen(rig, { 10, 25, 45 });
        else
            listen(rig, { 7 });
        return 0;
    }
}
