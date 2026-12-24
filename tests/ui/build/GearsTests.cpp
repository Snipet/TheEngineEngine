// tests/ui/build/GearsTests.cpp: CAR's gearing chart draws the gears the simulator plays (FP; the lead's ruling, 24 Dec;
// docs/handoffs/fp-gears-chart.md). It drew the build's fields, and the simulator reads those only where it is told to: 179 of
// the 216 shipped builds were drawn with gears nobody drove, six on one line.
#include "build/EngineRig.h"

#include "TextInk.h"

#include "app/host/HostSources.h"
#include "app/host/PlayedCar.h"
#include "views/car/Car.h"
#include "views/dyno/Chart.h"
#include "views/engine/EngineModel.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <set>
#include <thread>

namespace
{
    using namespace tee::test::build;
    using tee::ui::PlayedCar;

    // What the engine that plays has in its state after it was started and driven for a while: the witness, read by the paths
    // of the vehicle in use, the reference's ratios from its code (sim/vehicle/car.fm, ratioOf).
    PlayedCar playing(PlayedEngine& engine, const tee::Build& build, const std::string& name)
    {
        PlayedCar car;
        engine.player->reset();
        CHECK_MSG(engine.follow(build, name), name + ": " + engine.error);
        engine.player->controls().mode = tee::EnginePlayer::kModeDrive;
        engine.player->controls().ignition = tee::EnginePlayer::kIgnitionStart;
        engine.run(60);
        engine.player->controls().ignition = tee::EnginePlayer::kIgnitionOn;
        engine.player->controls().throttle = 0.3f;
        engine.run(60);
        const auto get = [&](const std::string& path) {
            double v = 0.0;
            std::string error;
            CHECK_MSG(engine.player->read(path, v, error), error);
            return v;
        };
        car.drive = PlayedCar::Drive::gears;
        if (get("car.model") < 0.5)
        {
            const std::vector<double> six{ 3.15, 2.18, 1.62, 1.28, 1.05, 0.86 };
            const std::vector<double> truck{ 14.40, 12.29, 8.56, 7.30, 6.05, 5.16, 4.38, 3.74, 3.20, 2.73, 2.29, 1.95, 1.62, 1.38, 1.17, 1.00, 0.86, 0.73 };
            for (const double r : get("car.truck") > 0.5 ? truck : six)
                car.overall.push_back(r * get("car.finalDrive"));
            car.radius = get("car.radius");
            // What the road takes, by the numbers of its code (car.fm, configure): no road case holds them until this car's speed
            // is mended (below), and 159 of the 216 shipped builds play it.
            const double weight = 9.81 * get("spec.car.mass");
            const bool heavy = get("car.truck") > 0.5, moto = !heavy && get("lay.bike") > 0.5;
            car.drag = 0.6 * (heavy ? 6.0 : moto ? 0.45 : 0.70);
            car.roll = (heavy ? 0.0065 : 0.013) * weight;
            CHECK_MSG(std::fabs(get("car.cdA") * 0.6 / car.drag - 1.0) < 1e-4 && std::fabs(get("car.roll") / car.roll - 1.0) < 1e-4, name + ": the reference's drag or rolling is another");
            return car;
        }
        const bool bike = get("car.bikeOn") > 0.5;
        const std::string v = bike ? "car.b1." : "car.m1.";
        const double ends = bike ? get(v + "box.primary") * get(v + "box.chain") : get(v + "box.fd");
        car.radius = get(v + "radius");
        car.drag = get(v + "dragK");
        car.efficiency = get(v + "eff");
        car.roll = -1.0;   // (it grows with the speed this one has: the road's case holds it)
        if (!bike && std::lround(get(v + "box.kind")) == 4)
        {
            car.drive = PlayedCar::Drive::belt;
            car.overall = { ends * get(v + "box.cvtLo"), ends * get(v + "box.cvtHi") };
            return car;
        }
        for (int g = 0; g < static_cast<int>(get(v + "box.n")); ++g)
            car.overall.push_back(ends * get(v + "box.r[" + std::to_string(g) + "]"));
        return car;
    }

    // The witness ran for longer than the probe, and the redline the gearing is for is glided (ecu.fm): gears apart by some
    // 0.07 % on a truck of the reference's, 0.02 % on the tractor (MEASURED). A thousandth: under half a km/h of any speed drawn.
    constexpr double kSame = 1e-3;

    // "" when the two are the same car; else the first difference.
    std::string unlike(const PlayedCar& drawn, const PlayedCar& played)
    {
        if (drawn.drive != played.drive || drawn.overall.size() != played.overall.size())
            return "drawn with " + std::to_string(drawn.overall.size()) + " gears, played with " + std::to_string(played.overall.size());
        for (std::size_t g = 0; g < drawn.overall.size(); ++g)
            if (std::fabs(drawn.overall[g] / played.overall[g] - 1.0) > kSame)
                return "gear " + std::to_string(g + 1) + " drawn " + std::to_string(drawn.overall[g]) + ", played " + std::to_string(played.overall[g]);
        if (std::fabs(drawn.radius / played.radius - 1.0) > kSame)
            return "the tyre drawn " + std::to_string(drawn.radius) + " m, played " + std::to_string(played.radius);
        if (std::fabs(drawn.drag / played.drag - 1.0) > kSame || std::fabs(drawn.efficiency / played.efficiency - 1.0) > kSame)
            return "the drag " + std::to_string(drawn.drag) + " and efficiency " + std::to_string(drawn.efficiency) + ", played " + std::to_string(played.drag) + " and " + std::to_string(played.efficiency);
        if (played.roll > 0.0 && std::fabs(drawn.roll / played.roll - 1.0) > kSame)
            return "the rolling " + std::to_string(drawn.roll) + " N, played " + std::to_string(played.roll);
        return {};
    }

    struct Shown
    {
        tee::Build build;
        tee::ui::ServiceCar car{ tee::ui::ServiceCar::Answers::waited };
        std::unique_ptr<tee::ui::BuildDoc> doc;
        std::unique_ptr<tee::ui::ServiceDyno> dyno;   // (asked for: the predicted curve the top speed is of)
        tee::ui::Units units;
        std::unique_ptr<tee::ui::AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;

        Shown(Rig& rig, const std::filesystem::path& file, bool curve = false) : build(rig.sim->fields())
        {
            std::vector<std::string> notes;
            std::string error;
            if (!build.loadFile(file, tee::BuildPart::Whole, notes, error))
                return;
            doc = std::make_unique<tee::ui::BuildDoc>(build);
            tee::ui::FrameServices services = tee::ui::buildServices(build, TEE_UI_BUILDS_DIR, rig.user, {});
            services.playedCar = [this, &rig]() -> const PlayedCar& { return car.of(rig.sim, build); };
            if (curve)
                dyno = std::make_unique<tee::ui::ServiceDyno>(rig.sim, build);
            frame = std::make_unique<tee::ui::AppFrame>(*doc, units, rig.telemetry, services, dyno.get());
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, 1.0f);
            host->resize(1440, 900);
            frame->show(frame->find("car"));
            host->tick(10);
        }
        PlayedCar drawn() { return tee::ui::carDrawn(frame->current()); }
        std::set<std::string> words()
        {
            std::set<std::string> out;
            for (const tee::test::InkWord& w : tee::test::inkWords(TEE_DRAW(*host)))
                out.insert(w.text);
            return out;
        }
    };

    std::filesystem::path shipped(const std::string& name) { return std::filesystem::path(TEE_UI_BUILDS_DIR) / (name + ".json"); }

    // A build of each kind of box, and the reference's car and truck. Each field that decides the box is then moved, and the
    // chart follows in the same frame.
    // Fails under: the chart reading car.ratio, car.gears, car.finalDrive or car.tyreRadius; the reference's radius left as the
    // file's; the belt drawn as gears; the answer kept over an edit.
    BUILD_TEST(gearsKinds, "build.gears.kinds")
    {
        PlayedEngine engine(rig);
        CHECK_MSG(engine.player != nullptr, engine.error);
        if (engine.player == nullptr)
            return 0;
        struct Of
        {
            const char* build;
            std::size_t gears;
        };
        for (const Of& of : { Of{ "v8", 6 }, Of{ "diesel-marine-v12", 18 }, Of{ "diesel-v8-truck", 18 }, Of{ "truck-15l-six", 18 },
                              Of{ "archetypes/economy-four-15", 2 }, Of{ "archetypes/flat-plane-v8-45", 7 },
                              Of{ "archetypes/inline-five-turbo-rally", 6 }, Of{ "archetypes/big-block-74-pushrod-v8", 3 },
                              Of{ "archetypes/air-cooled-flat-six-36", 5 }, Of{ "bike-naked-twin", 6 } })
        {
            Shown s(rig, shipped(of.build));
            CHECK_MSG(s.frame != nullptr, of.build);
            if (s.frame == nullptr)
                continue;
            const auto same = [&](const std::string& what) {
                const PlayedCar drawn = s.drawn();
                const std::string why = unlike(drawn, playing(engine, s.build, of.build));
                CHECK_MSG(why.empty(), std::string(of.build) + what + ": " + why);
                return drawn;
            };
            const PlayedCar drawn = same("");
            CHECK_MSG(drawn.overall.size() == of.gears, std::string(of.build) + ": " + std::to_string(drawn.overall.size()) + " gears");
            // The words beside the lines are of those gears: each speed at the limiter, the witness's.
            const PlayedCar witness = playing(engine, s.build, of.build);
            const std::set<std::string> words = s.words();
            const double limiter = tee::ui::engine::revLimitOf(*s.doc).rpm * tee::ui::chart::kRpm;
            const bool belt = drawn.drive == PlayedCar::Drive::belt;
            for (std::size_t g = 0; g < of.gears; ++g)
            {
                const std::string word = (belt ? std::string(g == 0 ? "LOW" : "HIGH") : std::to_string(g + 1)) + " "
                                         + std::to_string(std::lround(witness.speedAt(limiter, static_cast<int>(g)) * 3.6)) + " km/h";
                CHECK_MSG(words.count(word) == 1, std::string(of.build) + ": not written: " + word);
            }
            // An edit: geared for the engine or by hand, a gear fewer, another final drive.
            const auto edit = [&](const char* path, double v) {
                const int f = s.doc->find(path);
                CHECK_MSG(f >= 0, path);
                s.doc->beginGesture();
                s.doc->set(f, v);
                s.doc->endGesture();
                s.host->tick(1);
                same(std::string(", ") + path + " at " + std::to_string(v));
            };
            edit("car.autoGearing", s.doc->get(s.doc->find("car.autoGearing")) > 0.5 ? 0.0 : 1.0);
            edit("car.gears", 4.0);
            edit("car.finalDrive", 2.9);
            edit("car.model", s.doc->get(s.doc->find("car.model")) > 0.5 ? 0.0 : 1.0);
        }
        return 0;
    }

    // Every whole build shipped.
    BUILD_TEST(gearsShipped, "build.gearsnightly.shipped")
    {
        PlayedEngine engine(rig);
        CHECK_MSG(engine.player != nullptr, engine.error);
        if (engine.player == nullptr)
            return 0;
        int builds = 0;
        tee::ui::ServiceCar service{ tee::ui::ServiceCar::Answers::waited };
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            if (e.path().extension() != ".json")
                continue;
            tee::Build build(rig.sim->fields());
            std::vector<std::string> notes;
            std::string error;
            if (!build.loadFile(e.path(), tee::BuildPart::Whole, notes, error))
                continue;
            ++builds;
            const std::string name = e.path().stem().string();
            const std::string why = unlike(service.of(rig.sim, build), playing(engine, build, name));
            CHECK_MSG(why.empty(), name + ": " + why);
            const int asked = service.asked();
            service.of(rig.sim, build);
            CHECK_MSG(service.asked() == asked, name + ": asked again with nothing moved");
        }
        std::printf("  %d builds\n", builds);
        CHECK_MSG(builds >= 200, std::to_string(builds));
        return 0;
    }

    // The chart's top speed against the road: the build driven flat out from rest in the simulator, a gear up as the engine
    // nears its limiter, until the speed holds. A reckoning that agrees with a reckoning is no speed.
    // IT GATES ON LINUX, where it was measured (six runs the same to 0.1 km/h, under load and not), AND REPORTS ELSEWHERE: on
    // another platform it prints its figures and passes, until a run there has shown them (the lead's ruling, 24 Dec).
    // The bound, set before the first run: 5 %. The chart knows no slip of the tyres (some 2 to 3 % at such a push) nor of a
    // converter, and a speed goes as the cube root of the power, so 5 % of it is some 15 % of power.
    // v8 is driven and not judged: the reference's car's speed is a float, and from some 240 km/h what a sample adds is under half
    // its step, so it stays at whatever speed it is put to (docs/handoffs/fp-gears-chart.md). Its mend takes the word away here.
    // Fails under: the drag, the rolling or the efficiency left out; the belt held at one end; a gear's ratio wrong by a gear.
    BUILD_TEST(gearsRoad, "build.gearsnightly.road")
    {
        struct Of
        {
            const char* build;
            const char* waits;   // what it waits for: driven and said, not judged
        };
        for (const Of& of : { Of{ "truck-15l-six", nullptr }, Of{ "archetypes/economy-four-15", nullptr }, Of{ "archetypes/flat-plane-v8-45", nullptr },
                              Of{ "archetypes/big-block-74-pushrod-v8", nullptr }, Of{ "bike-naked-twin", nullptr },
                              Of{ "v8", "the reference's car's speed held in a double (D's mend of sim/vehicle/car.fm)" } })
        {
            const char* const name = of.build;
            Shown s(rig, shipped(name), true);
            CHECK_MSG(s.frame != nullptr, name);
            if (s.frame == nullptr)
                continue;
            for (int i = 0; i < 12000 && !s.dyno->predictedCurrent(); ++i)
            {
                s.host->tick(1);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            CHECK_MSG(s.dyno->predictedCurrent(), name);
            int topGear = 0;
            bool bound = false;
            const double said = tee::ui::carTopSpeed(s.frame->current(), &topGear, &bound);
            const double shiftAt = 0.96 * tee::ui::engine::revLimitOf(*s.doc).rpm;

            PlayedEngine engine(rig);
            CHECK_MSG(engine.player != nullptr && engine.follow(s.build, name), engine.error);
            auto& c = engine.player->controls();
            const auto tel = [&](const char* path) {
                double v = 0.0;
                std::string error;
                CHECK_MSG(engine.player->read(std::string("tel.") + path, v, error), error);
                return v;
            };
            const int second = 188;   // blocks of 256 at 48 kHz
            c.mode = tee::EnginePlayer::kModeDrive;
            c.ignition = tee::EnginePlayer::kIgnitionOn;
            engine.run(second / 4);
            c.ignition = tee::EnginePlayer::kIgnitionStart;
            engine.run(second * 2);
            c.ignition = tee::EnginePlayer::kIgnitionOn;
            engine.run(second);
            // Into gear g (from 1): an automatic's or a belt's lever at D, and it does the rest; the eighteen-speed, which
            // has no synchromesh, with the pedal lifted and the clutch down until the dogs go in (roadranger.fm); the others by
            // the paddle.
            const auto box = std::lround(s.doc->get(s.doc->find("car.gearbox")));
            const bool bike = std::lround(s.doc->get(s.doc->find("car.kind"))) == 2;
            const bool itself = !bike && (box == 3 || box == 4), truck = !bike && box == 5;
            const auto into = [&](int g) {
                if (itself)
                    c.lever = 1;
                else if (!truck)
                    ++c.shiftUp;
                else
                {
                    c.throttle = 0.0f;
                    c.clutch = 1.0f;
                    engine.run(20);
                    const bool high = g > 10, split = g % 2 == 0;
                    c.lever = g < 3 ? 5 : ((g - 1) / 2 - (high ? 4 : 0));
                    c.buttons = (split ? 16 : 0) + (high ? 32 : 0);
                    for (int i = 0; i < 4 * second && std::lround(tel("car.gear")) != g; ++i)
                        engine.run(1);
                    CHECK_MSG(std::lround(tel("car.gear")) == g, std::string(name) + ": gear " + std::to_string(g) + " did not go in");
                    c.clutch = 0.0f;
                    c.throttle = 1.0f;
                }
            };
            int asked = 1;
            into(asked);
            engine.run(second / 2);
            c.throttle = 1.0f;
            double before = 0.0, now = 0.0;
            int t = 0, since = 0;
            bool settled = false;   // the engine's heat, once the speed first holds: its pipes warm for minutes, and the curve is of a warm engine
            for (; t < 4 * 600; ++t, ++since)
            {
                engine.run(second / 4);
                const double gear = tel("car.gear"), rpm = tel("engine.speed") / tee::ui::chart::kRpm;
                if (!itself && since >= 4 && asked < topGear + 1 && std::lround(gear) == asked && rpm > shiftAt)
                {
                    into(++asked);
                    since = 0;
                }
                if (t % 40 == 39)
                {
                    now = tel("car.speed");
                    if (std::getenv("TEE_ROAD") != nullptr)
                        std::printf("    %3d s: %.1f km/h in %.0f at %.0f rpm\n", (t + 1) / 4, now * 3.6, gear, rpm);
                    if (now > 5.0 && std::fabs(now - before) < 0.0005 * now)
                    {
                        if (settled)
                            break;
                        settled = true;
                        for (const char* const heat : { "exhaust.heatSettle", "intake.heatSettle", "boost.heatSettle" })
                        {
                            double was = 0.0;
                            std::string error;
                            CHECK_MSG(engine.player->read(std::string("spec.") + heat, was, error) && engine.player->setSpec(heat, was + 1.0, error), error);
                        }
                    }
                    before = now;
                }
            }
            std::printf("  %s: the chart %.1f km/h in %d%s, driven %.1f in %.0f after %d s: %+.1f %%\n", name, said * 3.6, topGear + 1, bound ? " at the limiter" : "",
                        now * 3.6, tel("car.gear"), t / 4, 100.0 * (said / now - 1.0));
            if (of.waits != nullptr)
            {
                std::printf("  %s: NOT JUDGED, it waits for %s\n", name, of.waits);
                continue;
            }
#if !defined(__linux__)
            if (now > 5.0)
            {
                std::printf("  %s: REPORTED, not judged on this platform\n", name);
                continue;
            }
#endif
            CHECK_MSG(std::fabs(said / now - 1.0) < 0.05, std::string(name) + ": the chart " + std::to_string(said * 3.6) + " km/h, driven " + std::to_string(now * 3.6));
        }
        return 0;
    }

    // Eighteen gears in the smallest window: more than the card has lines for. The list then says which it left out, keeps the
    // top gear, every so manyth down from it and the one that is in, each once, in order; with the gears' count in the
    // driveline's box before an engine has said a gear, and the gear when one is in (VER-E's lows on fp-text-past, 24 Dec).
    // Fails under: the live gear left out of a shortened list, or written twice; "2ND" for a third; the count lost.
    BUILD_TEST(gearsList, "build.gears.list")
    {
        struct InGear final : tee::TelemetrySource
        {
            double gear = 0.0;
            int findValue(std::string_view name) const override { return name == "car.gear" && gear >= 0.0 ? 0 : -1; }
            double value(int) const override { return gear; }
            float outputPeak() const override { return 0.0f; }
        } telemetry;
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(shipped("truck-15l-six"), tee::BuildPart::Whole, notes, error), error);
        std::set<int> steps;
        for (const int h : { 700, 560, 480, 420, 380 })
            for (const int in : { -1, 0, 1, 5, 6, 17, 18 })   // (-1: no engine has said)
            {
                telemetry.gear = in;
                tee::ui::AppFrame frame(*rig.doc, rig.units, telemetry, rig.servicesOf(*rig.build));
                tee::ui::Workspace& car = frame.workspace(frame.find("car"));
                funkgui::HeadlessHost host(car, 0, 1.0f);
                host.resize(972, h);
                car.place({ 0.0f, 0.0f, 972.0f, static_cast<float>(h) });
                host.tick(5);
                std::vector<std::pair<float, int>> listed;   // the height, the gear
                std::string every;
                bool count = false, live = false;
                for (const tee::test::InkWord& w : tee::test::inkWords(TEE_DRAW(host)))
                {
                    if (w.text.ends_with(" km/h") && std::isdigit(static_cast<unsigned char>(w.text[0])) != 0 && w.x0 > 700.0f)
                        listed.emplace_back(w.y0, std::atoi(w.text.c_str()));
                    if (w.text.rfind("EVERY ", 0) == 0)
                        every = w.text;
                    count = count || w.text.find("18 GEARS") != std::string::npos;
                    live = live || w.text.find("IN " + std::to_string(in)) != std::string::npos;
                }
                std::sort(listed.begin(), listed.end());
                const std::string at = std::to_string(h) + " high, in " + std::to_string(in) + ": ";
                int step = 1;
                if (!every.empty())
                {
                    step = std::atoi(every.c_str() + 6);
                    CHECK_MSG(every == "EVERY " + std::to_string(step) + (step == 2 ? "ND" : step == 3 ? "RD" : "TH") + " OF 18", at + every);
                }
                steps.insert(step);
                std::vector<int> want, got;
                for (int g = 18; g >= 1; --g)
                    if ((18 - g) % step == 0 || g == in)
                        want.push_back(g);
                for (const auto& [y, g] : listed)
                    got.push_back(g);
                std::string all;
                for (const int g : got)
                    all += " " + std::to_string(g);
                CHECK_MSG(got == want, at + every + ", listed" + all);
                CHECK_MSG(in < 0 ? count : in == 0 || live, at + "the driveline's box does not say " + (in < 0 ? "18 GEARS" : "the gear"));
            }
        CHECK_MSG(steps.count(1) == 1 && steps.count(2) == 1 && steps.count(3) == 1, "not every length was met: whole, every second, every third");
        return 0;
    }

    // A drag of the final drive with CAR open: the frame's thread asks nothing and waits for nothing. Of the drag's many builds
    // the newest is asked, on another thread; the chart keeps its last car until then, and ends at the drag's end.
    // Fails under: of() asking itself, or waiting for the answer; the last build of a drag never asked; an answer of the program
    // before drawn for this one.
    BUILD_TEST(gearsLate, "build.gears.late")
    {
        tee::ui::ServiceCar service;
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(shipped("archetypes/flat-plane-v8-45"), tee::BuildPart::Whole, notes, error), error);
        CHECK(!service.of(rig.sim, *rig.build).known() || service.current());   // (the first: none yet, or already in)
        const auto settle = [&] {
            for (int i = 0; i < 4000 && !service.current(); ++i)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                service.of(rig.sim, *rig.build);
            }
            CHECK(service.current());
        };
        settle();
        const PlayedCar first = service.of(rig.sim, *rig.build);
        CHECK(first.known());
        CHECK(service.askedOn() != std::this_thread::get_id());
        const int before = service.asked(), fd = rig.doc->find("car.finalDrive");
        int behind = 0;
        rig.doc->beginGesture();
        for (int i = 0; i < 200; ++i)
        {
            rig.doc->set(fd, 2.5 + 0.01 * i);
            const PlayedCar& car = service.of(rig.sim, *rig.build);
            CHECK(car.known());
            behind += service.current() ? 0 : 1;
        }
        rig.doc->endGesture();
        CHECK_MSG(behind > 150, "the drag's builds were answered in the call: " + std::to_string(200 - behind) + " of 200");
        settle();
        CHECK_MSG(service.asked() - before < 100, std::to_string(service.asked() - before) + " probes for one drag");
        const PlayedCar last = service.of(rig.sim, *rig.build);
        CHECK(last.answer > first.answer);
        CHECK_MSG(std::fabs(last.overall[0] / first.overall[0] / (rig.doc->get(fd) / 4.44) - 1.0) < 1e-4, std::to_string(last.overall[0]));
        CHECK(!service.of(nullptr, *rig.build).known());
        settle();
        CHECK(service.of(rig.sim, *rig.build).known() || !service.current());
        return 0;
    }

    // The page follows the late answer: the edit's frame keeps the car before it, and the page is drawn again when the answer is
    // in, by nothing but that answer. MEASURED (VER-E): one frame at 60 Hz, two on the marine V12.
    // Fails under: the answer left out of CarWorkspace::drawKey (the old gears would stand until something else moved).
    BUILD_TEST(gearsRedrawn, "build.gears.redrawn")
    {
        tee::ui::ServiceCar service;
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(shipped("archetypes/flat-plane-v8-45"), tee::BuildPart::Whole, notes, error), error);
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        services.playedCar = [&]() -> const PlayedCar& { return service.of(rig.sim, *rig.build); };
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        host.resize(1440, 900);
        frame.show(frame.find("car"));
        const auto rest = [&] {
            for (int i = 0; i < 4000 && !service.current(); ++i)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                service.of(rig.sim, *rig.build);
            }
            CHECK(service.current());
        };
        rest();
        host.tick(30);
        TEE_DRAW(host);
        const int fd = rig.doc->find("car.finalDrive");
        int followed = 0;
        for (const double v : { 5.5, 3.0, 5.0, 2.8 })
        {
            rig.doc->set(fd, v);
            const std::uint64_t asked = service.questions();
            const std::uint64_t before = frame.current().drawKey();   // (asks: the document's revision is in it already)
            if (service.current() || service.questions() == asked)
                continue;                                             // (the answer was in before the call came back: nothing to see)
            rest();
            CHECK_MSG(frame.current().drawKey() != before, "the late answer does not draw the page again");
            ++followed;
            host.tick(2);
            const std::string top = "7 " + std::to_string(std::lround(service.of(rig.sim, *rig.build).speedAt(tee::ui::engine::revLimitOf(*rig.doc).rpm * tee::ui::chart::kRpm, 6) * 3.6)) + " km/h";
            bool said = false;
            for (const tee::test::InkWord& w : tee::test::inkWords(TEE_DRAW(host)))
                said = said || w.text == top;
            CHECK_MSG(said, "not written: " + top);
        }
        CHECK_MSG(followed >= 2, std::to_string(followed));
        // (an answer that moves no gear moves the page too: the drag area is in the top speed)
        rig.doc->set(rig.doc->find("car.cdA"), 1.4);
        const std::uint64_t before = frame.current().drawKey();
        const bool late = !service.current();
        rest();
        CHECK_MSG(!late || frame.current().drawKey() != before, "an answer with the same gears does not draw the page again");
        return 0;
    }

    // Two programs, as QUALITY changes them: an answer of the one before is never given for the one now, however late it comes, and
    // the service holds no program the player has let go, CAR shown or not.
    // Fails under: any answer newer than the last taken; the program kept until CAR is opened again.
    BUILD_TEST(gearsProgram, "build.gears.program")
    {
        tee::Sim::Options economy;
        economy.defines[std::string(tee::kEngineRateDefine) + "48000"] = "1";
        std::string errors;
        std::shared_ptr<tee::Sim> other = tee::Sim::compile(TEE_UI_SIM_DIR, economy, errors);
        CHECK_MSG(other != nullptr, errors);
        if (other == nullptr)
            return 0;
        tee::ui::ServiceCar service;
        const int mass = rig.doc->find("car.mass");
        int crossed = 0;
        for (int i = 0; i < 40; ++i)
        {
            const std::shared_ptr<tee::Sim>& now = i % 2 == 0 ? rig.sim : other;
            const std::shared_ptr<tee::Sim>& next = i % 2 == 0 ? other : rig.sim;
            rig.doc->set(mass, 1200.0 + i);
            service.of(now, *rig.build);                       // asked, and
            std::this_thread::sleep_for(std::chrono::milliseconds(1));   // begun
            crossed += service.current() ? 0 : 1;
            CHECK(!service.of(next, *rig.build).known() || service.current());
            const std::uint64_t first = service.questions();
            for (int k = 0; k < 4000 && !service.current(); ++k)
            {
                const PlayedCar& car = service.of(next, *rig.build);
                CHECK_MSG(!car.known() || car.answer >= first, "an answer of the program before is drawn");
                std::this_thread::sleep_for(std::chrono::microseconds(200));
            }
            CHECK(service.current());
        }
        CHECK_MSG(crossed > 20, std::to_string(crossed) + " of 40 were on their way at the change");
        service.of(other, *rig.build);
        const std::weak_ptr<tee::Sim> held = other;
        other.reset();
        service.follow(rig.sim);
        for (int k = 0; k < 2000 && !held.expired(); ++k)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        CHECK_MSG(held.expired(), "the program let go by the player is held");
        CHECK(!service.of(nullptr, *rig.build).known());
        return 0;
    }

    // CAR with a predicted curve, which the text checks had none of: the top speed's words and the limiter's keep off each other
    // where the limiter holds the car, at every width; and a curve that runs past the limiter is read at it.
    // Fails under: the top speed's label over the limiter's words; the last point under the limiter taken for the limiter.
    BUILD_TEST(gearsLabels, "build.gears.labels")
    {
        struct Curve final : tee::ui::DynoSource
        {
            tee::ui::DynoTrace curve, none;
            void tick(float) override {}
            const tee::ui::DynoTrace& predicted() const override { return curve; }
            const tee::ui::DynoTrace& before() const override { return none; }
            bool busy() const override { return false; }
            double progress() const override { return 0.0; }
            std::uint64_t revision() const override { return 1; }
        };
        int frames = 0, held = 0;
        for (const char* const name : { "v8", "v10", "truck-15l-six", "diesel-marine-v12", "archetypes/economy-four-15", "archetypes/flat-plane-v8-45",
                                        "archetypes/big-block-74-pushrod-v8", "archetypes/boxer-four-turbo-unequal", "bike-naked-twin", "engines/ref-15-v12-60" })
        {
            Shown s(rig, shipped(name));
            CHECK_MSG(s.frame != nullptr, name);
            if (s.frame == nullptr)
                continue;
            const double limiter = tee::ui::engine::revLimitOf(*s.doc).rpm * tee::ui::chart::kRpm;
            Curve dyno;
            for (const double part : { 0.2, 0.6, 0.9, 1.1 })   // power enough to be held by the limiter, and a point past it
            {
                dyno.curve.speed.push_back(part * limiter);
                dyno.curve.power.push_back(4.0e6);
                dyno.curve.torque.push_back(4.0e6 / (part * limiter));
            }
            tee::ui::FrameServices services = tee::ui::buildServices(s.build, TEE_UI_BUILDS_DIR, rig.user, {});
            services.playedCar = [&]() -> const PlayedCar& { return s.car.of(rig.sim, s.build); };
            tee::ui::AppFrame frame(*s.doc, s.units, rig.telemetry, services, &dyno);
            funkgui::HeadlessHost host(frame, 0, 1.0f);
            frame.show(frame.find("car"));
            const PlayedCar car = tee::ui::carDrawn(frame.current());
            int gear = 0;
            bool bound = false;
            const double top = tee::ui::carTopSpeed(frame.current(), &gear, &bound), most = car.speedAt(limiter, static_cast<int>(car.overall.size()) - 1);
            CHECK_MSG(bound && std::fabs(top / most - 1.0) < 1e-6, std::string(name) + ": the top speed " + std::to_string(top * 3.6) + ", at the limiter " + std::to_string(most * 3.6));
            held += bound ? 1 : 0;
            for (int w = 1100; w <= 1400; w += 20)
            {
                host.resize(w, w * 7 / 11);
                host.tick(5);
                const funkgui::PrimList& list = TEE_DRAW(host);
                ++frames;
                bool speed = false, limit = false;
                for (const tee::test::InkWord& word : tee::test::inkWords(list))
                {
                    speed = speed || word.text.rfind("TOP SPEED ", 0) == 0;
                    limit = limit || (word.text.rfind("LIMITER ", 0) == 0 && word.text.ends_with(" rpm"));
                }
                CHECK_MSG(speed && limit, std::string(name) + ", " + std::to_string(w) + " wide: the top speed or the limiter is not written whole");
                for (const tee::test::InkOver& over : tee::test::textOver(list, true))
                    if ((over.a + over.b).find("TOP SPEED") != std::string::npos || (over.a + over.b).find("LIMITER") != std::string::npos)
                        CHECK_MSG(false, std::string(name) + ", " + std::to_string(w) + " wide: " + over.words());
                for (const tee::test::InkPast& past : tee::test::textPast(list, 180.0f, 60.0f))
                    CHECK_MSG(false, std::string(name) + ", " + std::to_string(w) + " wide: " + past.words());
            }
        }
        std::printf("  %d frames, %d builds held by their limiter\n", frames, held);
        return 0;
    }

    // Before there is a program: the chart draws no gear, and says why.
    BUILD_TEST(gearsUnknown, "build.gears.unknown")
    {
        tee::ui::ServiceCar none;
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        services.playedCar = [&]() -> const PlayedCar& { return none.of(nullptr, *rig.build); };
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        host.resize(1440, 900);
        frame.show(frame.find("car"));
        host.tick(10);
        bool said = false;
        for (const tee::test::InkWord& w : tee::test::inkWords(TEE_DRAW(host)))
        {
            said = said || w.text.find("NOT READY YET") != std::string::npos || w.text == "NO GEARS YET";
            CHECK_MSG(w.text.find("LIMITER") == std::string::npos && w.text.find("TOP SPEED") == std::string::npos, w.text);
        }
        CHECK(said);
        CHECK(std::isnan(tee::ui::carTopSpeed(frame.current())));
        return 0;
    }
}
