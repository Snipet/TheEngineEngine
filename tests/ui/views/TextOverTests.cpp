// tests/ui/views/TextOverTests.cpp: words that lay over one another (VER-G's list, docs/handoffs/ver-g.md, section 10: T3,
// T9, T10, T11), read from the ink of their glyphs (tests/ui/TextInk.h) in the frame over the demo, at every size from the
// smallest window up. Each case asks as well that its words are there, by name: a word taken out lies over nothing.
#include "ViewKit.h"

#include "../TextInk.h"

#include <set>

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
        // The words that begin in `where`; the one that is `text`, else nullptr; how many are.
        std::vector<tee::test::InkWord> words(const funkgui::Rect& where)
        {
            std::vector<tee::test::InkWord> all = tee::test::inkWords(TEE_DRAW(*host));
            std::erase_if(all, [&](const tee::test::InkWord& w) { return !where.contains({ w.x0, w.y0 }); });
            return all;
        }
        static const tee::test::InkWord* named(const std::vector<tee::test::InkWord>& all, const std::string& text)
        {
            const auto it = std::find_if(all.begin(), all.end(), [&](const tee::test::InkWord& w) { return w.text == text; });
            return it == all.end() ? nullptr : &*it;
        }
        static long count(const std::vector<tee::test::InkWord>& all, const std::string& text)
        {
            return std::count_if(all.begin(), all.end(), [&](const tee::test::InkWord& w) { return w.text == text; });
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
    // Fails under: RpmBar::draw writing the word beside the lights always; leaving it out where it has no room there; LIMITER
    // in SHIFT's ink.
    VIEW_TEST(testLimiterOver, "over.limiter")
    {
        constexpr double kRpm = 3.14159265358979323846 / 30.0;
        FrameOver f("drive");
        f.demo.doc.set(f.demo.doc.find("car.kind"), 1.0);
        f.demo.engine.set("ecu.brakeCylinders", 0.0);
        std::set<std::uint32_t> inks[2];   // LIMITER's, SHIFT's: one each, wherever the word stands, and not the same
        for (const double red : { 1800.0, 2300.0, 3900.0, 6800.0 })
            for (const bool limiter : { true, false })
            {
                f.demo.engine.set("engine.redline", red * kRpm);
                f.demo.engine.set("engine.speed", red * kRpm);
                f.demo.engine.set("engine.flags", limiter ? 1.0 : 0.0);
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->rpmBar().bounds());
                    const std::string at = size + ", redline " + std::to_string(static_cast<int>(red)) + (limiter ? ", LIMITER: " : ", SHIFT: ");
                    CHECK_MSG(why.empty(), at + why);
                    const auto words = f.words(f.frame->cockpitRect());
                    const tee::test::InkWord* word = FrameOver::named(words, limiter ? "LIMITER" : "SHIFT");
                    CHECK_MSG(word != nullptr && FrameOver::named(words, limiter ? "SHIFT" : "LIMITER") == nullptr, at + "not said, or both");
                    CHECK_MSG(FrameOver::named(words, red < 4000.0 ? "X100 RPM" : "X1000 RPM") != nullptr, at + "the scale has no unit");
                    if (word != nullptr)
                        inks[limiter ? 0 : 1].insert(word->colour);
                });
            }
        CHECK_MSG(inks[0].size() == 1 && inks[1].size() == 1 && inks[0] != inks[1], "LIMITER and SHIFT: one ink each, and two");
        return 0;
    }

    // The clutch's slip on the tachometer (the owner's, 31 Dec): the revs it loses hatched and in words, beside the unit, the
    // lights and LIMITER or SHIFT, on every bar and in every window; not there unless the simulator says "slipping".
    // Fails under: RpmBar::draw always writing the number, or never; the words left out where there is little room; LIMITER's
    // place judged by the unit alone; no hatching; the bar not drawn again when the slip alone moves; the state not asked, or asked for more than 0; the overrun's slip left out, or drawn from 0.
    VIEW_TEST(testClutchOver, "over.clutch")
    {
        constexpr double kRpm = 3.14159265358979323846 / 30.0;
        FrameOver f("drive");
        std::set<std::string> forms;
        std::set<std::uint32_t> amber;
        for (const bool truck : { true, false })
        {
            f.demo.doc.set(f.demo.doc.find("car.kind"), truck ? 1.0 : 0.0);
            f.demo.engine.set("ecu.brakeCylinders", 0.0);
            for (const double red : { 1800.0, 6800.0, 14000.0 })
                for (const int over : { 0, 1, 2 })   // nothing beside it; LIMITER; SHIFT
                {
                    const double speed = over == 2 ? red : 0.5 * red;
                    f.demo.engine.set("engine.redline", red * kRpm);
                    f.demo.engine.set("engine.speed", speed * kRpm);
                    f.demo.engine.set("engine.flags", over == 1 ? 1.0 : 0.0);
                    f.demo.engine.set("car.clutchState", 3.0);
                    f.demo.engine.set("car.clutchSlip", 0.3 * red * kRpm);
                    f.sizes([&](const std::string& size) {
                        const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->rpmBar().bounds());
                        const std::string at = size + (truck ? ", truck" : ", car") + ", redline " + std::to_string(static_cast<int>(red)) + ", " + std::to_string(over) + ": ";
                        CHECK_MSG(why.empty(), at + why);
                        const auto words = f.words(f.frame->cockpitRect());
                        std::string said;
                        for (const std::string& w : { "CLUTCH SLIPS " + std::to_string(std::lround(0.3 * red)) + " RPM", std::string("CLUTCH SLIPS"), std::string("CLUTCH") })
                            if (const tee::test::InkWord* const word = FrameOver::named(words, w); word != nullptr)
                            {
                                said = w, forms.insert(w.starts_with("CLUTCH SLIPS ") ? "whole" : w), amber.insert(word->colour);
                                CHECK_MSG(word->x1 < f.frame->rpmBar().bounds().right() - 102.0f - 77.0f, at + "the words run into the lights");
                            }
                        CHECK_MSG(!said.empty(), at + "the slip has no word");
                        // (a truck's in the smallest windows: the words are in the unit's place, never both gone)
                        if (FrameOver::named(words, red < 4000.0 ? "X100 RPM" : "X1000 RPM") == nullptr)
                        {
                            CHECK_MSG(truck && f.frame->rpmBar().bounds().w < 300.0f,
                                      at + "the scale has no unit, on a bar " + std::to_string(f.frame->rpmBar().bounds().w) + " wide");
                            forms.insert(said + ", in the unit's place");
                        }
                        if (over != 0)
                            CHECK_MSG(FrameOver::named(words, over == 1 ? "LIMITER" : "SHIFT") != nullptr, at + "LIMITER or SHIFT gone");
                    });
                }
        }
        CHECK_MSG(forms.contains("whole"), "the number is said nowhere");
        for (const std::string& w : forms)
            std::printf("  said: %s\n", w.c_str());
        // Where the hatching is: from the gearbox's speed to the engine's, and on the overrun from the engine's to the road's.
        const tee::ui::RpmBar& bar = f.frame->rpmBar();
        const auto slips = [&](double state, double slip) {
            const std::uint64_t key = bar.drawKey();
            const bool was = std::isfinite(bar.heldRpm());
            f.demo.engine.set("car.clutchState", state);
            f.demo.engine.set("car.clutchSlip", slip * kRpm);
            f.host->tick(3);
            CHECK_MSG((bar.drawKey() != key) == (was || std::isfinite(bar.heldRpm())), "the slip moved and the bar is not drawn again, or for nothing");
            // the hatching's strokes, in the words' amber, and where they begin and end on the scale
            const funkgui::PrimList& drawn = TEE_DRAW(*f.host);
            const funkgui::Rect b = bar.bounds();
            float from = 1e9f, to = -1e9f;
            for (const funkgui::Prim& p : drawn.prims)
                if (tee::test::primKind(p) == static_cast<int>(funkgui::PrimKind::segment) && p.d0[2] > 1.5f && amber.contains(p.c0) && b.contains({ p.x0, p.y0 }))
                    from = std::min(from, p.x0), to = std::max(to, p.x1);
            if (const double held = bar.heldRpm(); std::isfinite(held))
            {
                const auto xOf = [&](double rpm) { return b.x + (b.w - 102.0f) * static_cast<float>(rpm / bar.scaleTop()); };
                const float x0 = xOf(std::min(held, 6000.0)), x1 = xOf(std::max(held, 6000.0));
                CHECK_MSG(std::fabs(from - x0) < 8.0f && std::fabs(to - x1) < 8.0f, "hatched from " + std::to_string(from) + " to " + std::to_string(to)
                                                                                         + ", not " + std::to_string(x0) + " to " + std::to_string(x1));
            }
            else
                CHECK_MSG(to < from, "hatched, and the clutch holds");
            const bool said = std::ranges::any_of(f.words(f.frame->cockpitRect()), [](const tee::test::InkWord& w) { return w.text.find("CLUTCH") != std::string::npos; });
            CHECK_MSG(said == std::isfinite(bar.heldRpm()), "the words and the hatching are not of one mind");
            return bar.heldRpm();
        };
        f.demo.engine.set("engine.redline", 6800.0 * kRpm);
        f.demo.engine.set("engine.speed", 6000.0 * kRpm);
        f.host->tick(60);   // (the needle eases to it)
        CHECK(std::fabs(slips(3.0, 4000.0) - 2000.0) < 0.5);
        CHECK(std::fabs(slips(3.0, -900.0) - 6900.0) < 0.5);
        // Open (a converter's slip among it), closing, shut: nothing, however much it slips.
        for (const double state : { 0.0, 1.0, 2.0 })
            CHECK_MSG(std::isnan(slips(state, 4000.0)), std::to_string(state));
        return 0;
    }

    // T3: the two axles' torques of an all-wheel drive; every other layout too. And no box over another's words: the centre
    // differential's lay over the rear one's in every window from about 1340 wide.
    // Fails under: CarWorkspace.cpp's one wording for the titles, the longest or the shortest; no titles; its centre box
    // whether or not it fits before the rear's, or never, or against it; the split not said in the gearbox, or without its "*".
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
                const std::string at = size + ", drive " + std::to_string(static_cast<int>(d)) + ": ";
                CHECK_MSG(why.empty(), at + why);
                const auto words = f.words(f.frame->stageRect());
                if (d != 2.0)
                {
                    CHECK_MSG(FrameOver::named(words, d == 1.0 ? "FRONT AXLE TORQUE" : "REAR AXLE TORQUE") != nullptr, at + "its axle's title");
                    return;
                }
                const tee::test::InkWord *front = nullptr, *rear = nullptr;
                for (const char* const w : { "FRONT AXLE TORQUE", "FRONT TORQUE", "TORQUE" })
                    front = front == nullptr ? FrameOver::named(words, w) : front;
                for (const tee::test::InkWord& w : words)
                    if (front != nullptr && &w != front && std::fabs(w.baseline - front->baseline) < 1.0f
                        && (w.text == "REAR AXLE TORQUE" || w.text == "REAR TORQUE" || w.text == "TORQUE"))
                        rear = &w;
                CHECK_MSG(front != nullptr && rear != nullptr, at + "the two axles' titles");
                if (front == nullptr || rear == nullptr)
                    return;
                // Each by its own axle: the front's on the left, and by its name.
                CHECK_MSG(front->x0 < rear->x0 && (front->text == "TORQUE" ? rear->text == "TORQUE" : front->text.substr(6) == rear->text.substr(5)),
                          at + front->text + " and " + rear->text + ": exchanged, or no pair");
                // The longest pair is 108 and 102 px wide, 12 between: there wherever it has that room, a shorter one only where not.
                const float room = rear->x1 - front->x0;
                const bool longest = front->text == "FRONT AXLE TORQUE" && rear->text == "REAR AXLE TORQUE";
                CHECK_MSG(longest || room < 226.0f, at + "a short title with room for the long one: " + std::to_string(room));
                CHECK_MSG(FrameOver::named(words, "40* % FRONT") != nullptr || FrameOver::named(words, "40*% FRONT") != nullptr, at + "the centre's split");
                CHECK_MSG(FrameOver::named(words, "REAR") != nullptr, at + "the rear differential's name");
            });
        }
        // The centre differential's own box, on a stage wide enough: whole, and a gap clear of the rear's (104 px wide each).
        f.demo.doc.set(drive, 2.0);
        int own = 0;
        for (int w = 2000; w <= 2800; w += 10)
        {
            f.host->resize(w, 1000);
            f.host->tick(20);
            const auto words = f.words(f.frame->stageRect());
            const tee::test::InkWord* centre = FrameOver::named(words, "CENTRE");
            if (centre == nullptr)
                continue;
            ++own;
            float apart = 0.0f;
            for (const tee::test::InkWord& r : words)
                if (r.text == "REAR" && std::fabs(r.baseline - centre->baseline) < 1.0f)
                    apart = 0.5f * (r.x0 + r.x1 - centre->x0 - centre->x1);
            CHECK_MSG(apart >= 104.0f + 15.0f, std::to_string(w) + " wide: the centre's box and the rear's are " + std::to_string(apart) + " px apart, middle to middle");
        }
        CHECK_MSG(own >= 20, "the centre differential has a box of its own at " + std::to_string(own) + " widths of 81");
        return 0;
    }

    // The centre's split as the build states it has no "*" (the demo's, above, states none), in the gearbox and in a box of its
    // own. Fails under: CarWorkspace.cpp starring it always, in either.
    VIEW_TEST(testSplitStated, "over.axles.stated")
    {
        FrameOver demo("car");
        std::vector<tee::ui::FieldInfo> fields = tee::ui::demoFields();
        for (tee::ui::FieldInfo& f : fields)
            if (f.path == "car.drive")
                f.def = 2.0;
        tee::ui::FieldInfo split;
        split.path = split.label = "car.centreSplit";
        split.kind = tee::ui::FieldKind::number;
        split.max = 1.0;
        split.def = 0.3;
        fields.push_back(split);
        tee::ui::MemoryDoc doc(fields);
        AppFrame frame(doc, demo.demo.units, demo.demo.engine, tee::ui::FrameServices{}, &demo.demo.engine, &demo.demo.engine, tee::ui::defaultSlots(),
                       1100, 700);
        funkgui::HeadlessHost host(frame, 0, 2.0f);
        frame.show(frame.find("car"));
        for (const int w : { 1100, 1600, 2600 })
        {
            host.resize(w, 1000);
            host.tick(30);
            bool stated = false, starred = false;
            for (const tee::test::InkWord& word : tee::test::inkWords(TEE_DRAW(host)))
            {
                stated = stated || word.text == "30 % FRONT";
                starred = starred || word.text.find("30*") == 0;
            }
            CHECK_MSG(stated && !starred, std::to_string(w) + " wide: a split the build states is " + (starred ? "starred" : "not said"));
        }
        return 0;
    }

    // T10: the tunnel's two walls, and the street's two facades, from every camera (the farther it stands, the nearer the
    // walls are on the plan), and the garage's name.
    // Fails under: ListenWorkspace::drawPlace writing the walls' words inside always, or leaving them out outside; the garage's
    // in its upper corner always, or in the lower one always.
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
                    const std::string at = size + ", " + place + ", " + camera + ": ";
                    CHECK_MSG(why.empty(), at + why);
                    const auto words = f.words(f.frame->stageRect());
                    const std::string name = place, eye = camera;
                    if (name == "TUNNEL")
                        CHECK_MSG(FrameOver::count(words, "TUNNEL WALL") == 2, at + "a wall without its word");
                    else if (name == "STREET")
                        CHECK_MSG(FrameOver::count(words, "FACADE") >= 1, at + "no facade has its word");
                    else
                    {
                        const tee::test::InkWord *garage = FrameOver::named(words, "GARAGE 6 X 7 M"), *front = FrameOver::named(words, "FRONT");
                        CHECK_MSG(garage != nullptr && front != nullptr, at + "the garage's name, or the car's FRONT");
                        // (the car stands low in the garage as these see it: FRONT is not in the upper corner)
                        if (garage != nullptr && front != nullptr && (eye == "SIDE" || eye == "ENGINE BAY" || eye == "DRIVER" || eye == "FREE"))
                            CHECK_MSG(garage->y0 < front->y0, at + "the garage's name is not in its upper corner");
                    }
                });
            }
        }
        return 0;
    }

    // T11: the pressure plot's PEAK and the valves' events, in the small half of a stage of three plots (PRESSURE chosen last)
    // and as SCOPE opens, at several moments of the demo's script (the peak moves with the load).
    // Fails under: PEAK written beside its point whatever stands there, or left out when the first place is taken.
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
                    const std::string at = size + ", " + first + " at " + std::to_string(t).substr(0, 3) + ": ";
                    CHECK_MSG(why.empty(), at + why);
                    CHECK_MSG(FrameOver::named(f.words(f.frame->stageRect()), "PEAK") != nullptr, at + "the peak has no word");
                });
            }
        }
        return 0;
    }

    // TUNE's lamps, each alight, the limiter's three ways of holding: a lamp's name and what it is doing beside it
    // ("LIMITER", "spark cut 7000"): the longest where the window is large, whole from 1600 wide.
    // Fails under: TuneWorkspace.cpp's words chosen by the lamps' width alone; a wording too long for the widest lamp.
    VIEW_TEST(testLampsOver, "over.lamps")
    {
        constexpr int kLimiter = 1, kFuelCut = 2, kSparkCut = 4;
        bool shorter = false;   // where the limiter's speed has no room, what it does is said all the same
        FrameOver f("tune");
        for (const int cut : { kSparkCut, kFuelCut, 0 })
            for (const double limiter : { 7000.0, 9500.0 })
            {
                const int field = f.demo.doc.find("ecu.limiter.speed") >= 0 ? f.demo.doc.find("ecu.limiter.speed") : f.demo.doc.find("ecu.limiter");
                f.demo.doc.set(field, limiter / 9.5492966);
                f.demo.engine.set("ecu.flags", static_cast<double>(kLimiter | cut | 8 | 16 | 256 | 1024));
                f.sizes([&](const std::string& size) {
                    const std::string why = tee::test::inkOverInk(TEE_DRAW(*f.host), f.frame->stageRect());
                    const std::string at = size + ", cut " + std::to_string(cut) + ": ";
                    CHECK_MSG(why.empty(), at + why);
                    const auto words = f.words(f.frame->stageRect());
                    // (a lamp's name and its words are of one style: close by one another they read as one)
                    const auto said = [&](const std::string& t) {
                        return std::any_of(words.begin(), words.end(), [&](const tee::test::InkWord& w) { return w.text.find(t) != std::string::npos; });
                    };
                    for (const char* const lamp : { "LIMITER", "LAUNCH", "OVERRUN CUT", "TRACTION", "KNOCK" })
                        CHECK_MSG(said(lamp), at + lamp + " is not there");
                    shorter = shorter || std::any_of(words.begin(), words.end(), [](const tee::test::InkWord& w) { return w.text.ends_with("spark cut"); });
                    if (f.frame->width() < 1600)
                        return;
                    const std::string holds = (cut == kSparkCut ? "spark cut " : cut == kFuelCut ? "fuel cut " : "holding ")
                                            + std::to_string(static_cast<int>(limiter));
                    for (const std::string& doing : { holds, std::string("holding the speed"), std::string("fuel off"),
                                                      std::string("pulling power"), std::string("retarding") })
                        CHECK_MSG(said(doing), at + "no lamp says \"" + doing + "\"");
                });
            }
        CHECK_MSG(shorter, "no window says \"spark cut\" without the speed");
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
