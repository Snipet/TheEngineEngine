// tests/ui/views/TextOverTests.cpp: words that lay over one another (VER-G's list, docs/handoffs/ver-g.md, section 10: T3,
// T9, T10, T11), read from the ink of their glyphs (tests/ui/TextInk.h) in the frame over the demo, at every size from the
// smallest window up.
#include "ViewKit.h"

#include "../TextInk.h"

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;
    using tee::ui::DemoHooks;

    struct FrameOver
    {
        tee::ui::DemoRig demo;
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;

        explicit FrameOver(const char* workspace) : demo(4.6, DemoHooks::of({ workspace }))
        {
            demo.engine.hold(true);
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, tee::ui::FrameServices{}, &demo.engine, &demo.engine,
                                               tee::ui::defaultSlots(), 1100, 700);
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, 2.0f);
            frame->show(frame->find(workspace));
            host->tick(60);
        }
        bool press(const char* title)
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == title && it.visible && !it.bounds.isEmpty())
                {
                    host->click(it.bounds.centreX(), it.bounds.centreY());
                    host->moveTo(2.0f, 2.0f);   // (off the button: its help lies over what is under it, opaque)
                    host->tick(60);
                    return true;
                }
            return false;
        }
        // `seen(w, h)` at every width and height a window may have, in steps, and the five sizes people have.
        template <class F>
        void sizes(F&& seen)
        {
            std::vector<std::pair<int, int>> at = { { 1100, 700 }, { 1280, 800 }, { 1440, 900 }, { 1600, 1000 }, { 1920, 1080 } };
            for (int w = 1100; w <= 1920; w += 80)
                at.push_back({ w, 700 });
            for (const auto& [w, h] : at)
            {
                host->resize(w, h);
                host->tick(30);
                seen(std::to_string(w) + "x" + std::to_string(h));
            }
        }
    };

    // T9: the tachometer's unit and LIMITER, or SHIFT, on a truck's slow diesel: its scale in hundreds has the longer unit,
    // and the engine brake's lamps leave the bar the least room.
    // Fails under: RpmBar::draw writing the word beside the lights always.
    VIEW_TEST(testLimiterOver, "over.limiter")
    {
        constexpr double kRpm = 3.14159265358979323846 / 30.0;
        FrameOver f("drive");
        f.demo.doc.set(f.demo.doc.find("car.kind"), 1.0);
        f.demo.engine.set("ecu.brakeCylinders", 0.0);
        for (const double red : { 1800.0, 2300.0, 3900.0, 6800.0 })
            for (const bool limiter : { true, false })
            {
                f.demo.engine.set("engine.redline", red * kRpm);
                f.demo.engine.set("engine.speed", red * kRpm);
                f.demo.engine.set("engine.flags", limiter ? 1.0 : 0.0);
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->rpmBar().bounds());
                    CHECK_MSG(why.empty(), size + ", redline " + std::to_string(static_cast<int>(red)) + (limiter ? ", LIMITER: " : ", SHIFT: ") + why);
                });
            }
        return 0;
    }

    // T3: the two axles' torques of an all-wheel drive; every other layout too. And no box over another's words: the centre
    // differential's lay over the rear one's in every window from about 1340 wide.
    // Fails under: CarWorkspace.cpp's one wording for the titles; its centre box whether or not it fits before the rear's.
    VIEW_TEST(testAxlesOver, "over.axles")
    {
        FrameOver f("car");
        const int drive = f.demo.doc.find("car.drive");
        CHECK(drive >= 0);
        for (const double d : { 2.0, 1.0, 0.0 })
        {
            f.demo.doc.set(drive, d);
            f.sizes([&](const std::string& size) {
                const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->stageRect());
                CHECK_MSG(why.empty(), size + ", drive " + std::to_string(static_cast<int>(d)) + ": " + why);
            });
        }
        return 0;
    }

    // T10: the tunnel's two walls, and the street's two facades, from every camera (the farther it stands, the nearer the
    // walls are on the plan), and the garage's name.
    // Fails under: ListenWorkspace::drawPlace writing the walls' words inside always; the garage's in its upper corner always.
    VIEW_TEST(testWallsOver, "over.walls")
    {
        for (const char* place : { "TUNNEL", "STREET", "GARAGE" })
        {
            FrameOver f("listen");
            CHECK_MSG(f.press(place), place);
            for (const char* camera : { "TAILPIPE", "REAR", "SIDE", "ENGINE BAY", "DRIVER", "TRACKSIDE", "CHASE", "FREE" })
            {
                CHECK_MSG(f.press(camera), camera);
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->stageRect());
                    CHECK_MSG(why.empty(), size + ", " + place + ", " + camera + ": " + why);
                });
            }
        }
        return 0;
    }

    // T11: the pressure plot's PEAK and the valves' events, in the small half of a stage of three plots (PRESSURE chosen last)
    // and as SCOPE opens, at several moments of the demo's script (the peak moves with the load).
    // Fails under: PEAK written beside its point whatever stands there.
    VIEW_TEST(testPeakOver, "over.peak")
    {
        for (const char* first : { "", "P-V", "WAVE" })
        {
            FrameOver f("scope");
            CHECK(*first == 0 || (f.press(first) && f.press("PRESSURE")));
            for (const double t : { 0.5, 2.5, 4.6, 7.0 })
            {
                f.demo.at(t);
                f.demo.engine.advance(0.0);
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->stageRect());
                    CHECK_MSG(why.empty(), size + ", " + first + " at " + std::to_string(t).substr(0, 3) + ": " + why);
                });
            }
        }
        return 0;
    }

    // TUNE's lamps, each alight, the limiter's three ways of holding: a lamp's name and what it is doing beside it
    // ("LIMITER", "spark cut at 7000 rpm"). Fails under: TuneWorkspace.cpp's words chosen by the lamps' width alone.
    VIEW_TEST(testLampsOver, "over.lamps")
    {
        constexpr int kLimiter = 1, kFuelCut = 2, kSparkCut = 4;
        FrameOver f("tune");
        for (const int cut : { kSparkCut, kFuelCut, 0 })
            for (const double limiter : { 7000.0, 12500.0 })
            {
                const int field = f.demo.doc.find("ecu.limiter.speed") >= 0 ? f.demo.doc.find("ecu.limiter.speed") : f.demo.doc.find("ecu.limiter");
                f.demo.doc.set(field, limiter / 9.5492966);
                f.demo.engine.set("ecu.flags", static_cast<double>(kLimiter | cut | 8 | 16 | 256 | 1024));
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->stageRect());
                    CHECK_MSG(why.empty(), size + ", cut " + std::to_string(cut) + ": " + why);
                });
            }
        return 0;
    }

    // Nothing gives way for a place's words (T10): in the TUNNEL from the TRACKSIDE at 1280x800 the right wall's word stands at
    // the top of the 2 m ring, the only one whose number is on the plan there, and "2 m" goes to the ring's foot. Every other
    // word of the HALL's plan is in the tunnel's too, but the room's own.
    // Fails under: ListenWorkspace::drawPlan numbering the rings at their tops alone ("2 m" gone, and no ring says what it is).
    VIEW_TEST(testRingKept, "over.walls.ring")
    {
        const auto words = [](const char* place) {
            FrameOver f("listen");
            CHECK(f.press(place) && f.press("TRACKSIDE"));
            f.host->resize(1280, 800);
            f.host->tick(60);
            std::vector<std::string> all;
            for (const tee::test::InkWord& w : tee::test::inkWords(TEE_DRAW(*f.host)))
                if (f.frame->stageRect().contains({ w.x0, w.y0 }))
                    all.push_back(w.text);
            std::sort(all.begin(), all.end());
            return all;
        };
        const std::vector<std::string> open = words("HALL"), tunnel = words("TUNNEL");
        CHECK(std::find(open.begin(), open.end(), "2 m") != open.end());
        std::string gone;
        for (const std::string& w : open)
            if (w != "HALL: THE REFERENCE'S ROOM" && std::find(tunnel.begin(), tunnel.end(), w) == tunnel.end())
                gone += w + "; ";
        CHECK_MSG(gone.empty(), "in the HALL and not in the TUNNEL: " + gone);
        return 0;
    }
}
