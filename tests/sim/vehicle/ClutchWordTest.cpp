// ClutchWordTest.cpp: what a frame can say of the clutch and of a refused shift (tel.car.clutchState, .shiftWhy, and
// .clutchSlip with every car: vspec.fm's ClutchWord and ShiftWhy). A light on "slipping" must say nothing at an ordinary
// shift, and must speak when a clutch applied in full goes on slipping; a converter's box and a motorcycle's slipper
// giving way never read as slipping; a refused shift says the box's own reason, long enough to be read once a block.
// Card D, the vehicle's owner; the light is card FP's, the words at a refused gear card IE-1's.
#include "sim/core/Engine.h"

#include "tee/Warm.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <initializer_list>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using tee::test::core::Bench;
    constexpr int kOpen = 0, kClosing = 1, kShut = 2, kSlipping = 3;
    constexpr int kDogs = 1, kOverRev = 2, kReverse = 3;
    constexpr double kBlockS = 512.0 / 48000.0;

    int whole(const Bench& b, const char* name) { return int(std::lround(b.tel(name))); }

    // Floored on the paddles from first, up at 95 % of the redline to `top`: the seconds in each state, from 0.1 s after
    // the first upshift on; and the most slip while it says shut
    struct Said
    {
        double in[4] = {0, 0, 0, 0};
        double slipShut = 0.0, slipMost = 0.0, ahead = 0.0;     // (ahead: the most the crank is over the gearbox's input)
        int gear = 0;
    };

    Said climb(Bench& b, int top, double seconds)
    {
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        CHECK(whole(b, "car.clutchState") == kOpen);        // (in neutral)
        const double red = b.tel("engine.redline");
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 1.0f;
        Said s;
        double t = 0.0, lastUp = -1.0;
        b.play(seconds, [&] {
            t += kBlockS;
            const int g = whole(b, "car.gear");
            if (g >= 1 && g < top && b.tel("engine.speed") > 0.95 * red && t - lastUp > 0.8)
            {
                b.ctl().shiftUp += 1;
                lastUp = t;
            }
            const int state = whole(b, "car.clutchState");
            const double slip = std::fabs(b.tel("car.clutchSlip"));
            s.slipMost = std::fmax(s.slipMost, slip);
            s.ahead = std::fmax(s.ahead, b.tel("car.clutchSlip"));
            if (lastUp > 0.0)
                s.in[state] += kBlockS;
            if (state == kShut)
                s.slipShut = std::fmax(s.slipShut, slip);
            s.gear = g;
        });
        std::printf("clutch word: open %.2f s, closing %.2f, shut %.2f, slipping %.2f; the most slip %.0f rad/s, %.1f while shut; in gear %d\n",
                    s.in[kOpen], s.in[kClosing], s.in[kShut], s.in[kSlipping], s.slipMost, s.slipShut, s.gear);
        return s;
    }
}

namespace
{
    struct Row { const char* build; double model; };

    // (the six's shifts are short; the hot hatch's and the high-rev six's take a second or more floored, their slip
    // running down all the while, 13 % and 11 % of it in the first 0.3 s: closings. VER-E's finding: by the time alone
    // 23 of 38 builds were called slipping at every floored upshift)
    void ordinary(std::initializer_list<Row> rows)
    {
        for (const Row& r : rows)
        {
            Bench b(r.build, {{"car.model", r.model}});
            INFO(r.build << ", car.model " << r.model);
            const Said s = climb(b, 4, 9.0);
            CHECK(s.gear >= 3);
            CHECK(s.slipMost > 50.0);       // (the reference's car said 0 throughout)
            CHECK(s.ahead > 50.0);          // (up a gear the crank runs on over the input: the slip is over nought)
            CHECK(s.in[kSlipping] == 0.0);
            CHECK(s.in[kClosing] > 0.2);
            CHECK(s.in[kShut] > 1.0);
            CHECK(s.slipShut < 6.0);
        }
    }
}

TEST_CASE("clutch word: an ordinary shift is never slipping, on the vehicle model and on the reference's car", "[vehicle][clutch][word]")
{
    ordinary({{"archetypes/straight-six-twin-turbo-30", 0.0}, {"archetypes/hot-hatch-16-16v", 1.0}});
}

TEST_CASE("clutch word: an ordinary shift is never slipping: the six on the vehicle model and the high-rev six", "[vehicle][clutch][word][nightly]")
{
    ordinary({{"archetypes/straight-six-twin-turbo-30", 1.0}, {"archetypes/straight-six-32-high-rev", 1.0}});
}

namespace
{
    void rotarySlips(double model)
    {
        Bench b("archetypes/rotary-twin-13", {{"car.model", model}});
        INFO("car.model " << model);
        const Said s = climb(b, 4, 9.0);
        CHECK(s.in[kSlipping] > 0.5);
    }
}

TEST_CASE("clutch word: a clutch applied and still slipping says so: the rotary on the vehicle model", "[vehicle][clutch][word]")
{
    rotarySlips(1.0);
}

TEST_CASE("clutch word: a clutch applied and still slipping says so: the rotary on the reference's car", "[vehicle][clutch][word][refcar][nightly]")
{
    rotarySlips(0.0);
}

TEST_CASE("clutch word: a converter's box and a motorcycle's slipper are never slipping", "[vehicle][clutch][word]")
{
    {
        Bench b("archetypes/pickup-diesel-67-inline-six");
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.start(1.0);
        b.ctl().lever = 1;
        b.ctl().throttle = 1.0f;
        double slip = 0.0;
        bool open = true;
        b.play(3.0, [&] {        // (a clutch would say slipping at 2.25 s)
            slip = std::fmax(slip, std::fabs(b.tel("car.clutchSlip")));
            open = open && whole(b, "car.clutchState") == kOpen;
        });
        CHECK(whole(b, "car.gear") >= 1);
        CHECK(slip > 20.0);         // (its converter's)
        CHECK(open);
    }
    {
        // up to speed, then the throttle shut and down two gears at once: the slipper gives way backwards
        Bench b("bike-superbike");
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.start(1.0);
        const double red = b.tel("engine.redline");
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 0.7f;
        double t = 0.0, lastUp = 0.0, back = 0.0, slipping = 0.0;
        b.play(6.0, [&] {
            t += kBlockS;
            if (whole(b, "car.gear") < 4 && b.tel("engine.speed") > 0.7 * red && t - lastUp > 0.5)
            {
                b.ctl().shiftUp += 1;
                lastUp = t;
            }
        });
        b.ctl().throttle = 0.0f;
        b.ctl().shiftDown += 2;
        b.play(2.0, [&] {
            if ((whole(b, "car.bikeFlags") & 8) != 0)
                back += kBlockS;
            if (whole(b, "car.clutchState") == kSlipping)
                slipping += kBlockS;
        });
        std::printf("clutch word: the superbike's slipper gave way for %.2f s; slipping said for %.2f\n", back, slipping);
        CHECK(back > 0.0);
        CHECK(slipping == 0.0);
    }
}

namespace
{
    // the over-rev: up to some 80 % of the redline in second, down asked: refused, by each kind of box that takes paddles
    void refused(std::initializer_list<Row> rows)
    {
        for (const Row& r : rows)
        {
            INFO(r.build << ", car.model " << r.model);
            Bench b(r.build, {{"car.model", r.model}});
            b.ctl().mode = tee::EnginePlayer::kModeDrive;
            b.start(1.0);
            const double red = b.tel("engine.redline");
            b.ctl().shiftUp += 1;
            b.ctl().throttle = 1.0f;
            double t = 0.0, up = -1.0;
            bool ready = false;
            b.play(12.0, [&] {
                t += kBlockS;
                if (up < 0.0 && b.tel("engine.speed") > 0.9 * red)
                {
                    b.ctl().shiftUp += 1;
                    up = t;
                }
                if (!ready && up > 0.0 && t > up + 1.0 && whole(b, "car.gear") == 2 && b.tel("engine.speed") > 0.85 * red)
                {
                    ready = true;
                    b.ctl().shiftDown += 1;
                    up = t;     // (asked now)
                }
                if (ready && t > up + 0.05 && t < up + 0.9)
                {
                    CHECK(whole(b, "car.shiftWhy") == kOverRev);
                    CHECK(whole(b, "car.gear") == 2);
                }
                if (ready && t > up + 1.1)
                    CHECK(whole(b, "car.shiftWhy") == 0);
            });
            REQUIRE(ready);
        }
    }
}

TEST_CASE("clutch word: a refused shift says the box's own reason, for a second", "[vehicle][clutch][word]")
{
    refused({{"archetypes/two-stage-cam-20", 1.0}});
}

TEST_CASE("clutch word: a refused shift says the box's own reason: the six on both cars and a motorcycle", "[vehicle][clutch][word][nightly]")
{
    refused({{"archetypes/straight-six-twin-turbo-30", 1.0}, {"archetypes/straight-six-twin-turbo-30", 0.0}, {"bike-superbike", 1.0}});
}

TEST_CASE("clutch word: a truck's gear asked with the clutch up says the speeds, and nothing once it is in", "[vehicle][clutch][word]")
{
    Bench b("truck-15l-six");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    b.ctl().lever = 1;
    b.play(1.5);
    CHECK(whole(b, "car.gear") == 0);
    CHECK(whole(b, "car.shiftWhy") == kDogs);
    b.ctl().clutch = 1.0f;
    b.play(1.0);
    CHECK(whole(b, "car.gear") == 3);
    CHECK(whole(b, "car.shiftWhy") == 0);
    CHECK(whole(b, "car.clutchState") == kOpen);        // (the pedal down)
    // reverse, while it rolls: up to some speed first
    b.ctl().throttle = 0.6f;
    b.play(6.0, [&] { b.ctl().clutch = float(std::fmax(double(b.ctl().clutch) - kBlockS / 1.5, 0.0)); });
    REQUIRE(b.tel("car.speed") * 3.6 > 6.0);
    b.ctl().lever = -1;
    b.play(0.2);
    CHECK(whole(b, "car.gear") == 0);
    CHECK(whole(b, "car.shiftWhy") == kReverse);
}

TEST_CASE("clutch word: a slip that runs down too slowly to shut is said after 2.25 s: the V12 on the reference's car", "[vehicle][clutch][word][refcar][nightly]")
{
    Bench b("archetypes/v12-65", {{"car.model", 0.0}});
    const Said s = climb(b, 5, 15.0);
    CHECK(s.in[kSlipping] > 0.2);
}

TEST_CASE("clutch word: a clutch slipped on purpose is a closing: the launch helper's, and a motorcycle's rider's", "[vehicle][clutch][word]")
{
    // (the two-stage four's helper holds its launch to the tyres for some three seconds, the slip level; the superbike's
    // rider, uphill in first, feathers the clutch to what the rear tyre grips)
    for (bool bike : {false, true})
    {
        Bench b(bike ? "bike-superbike" : "archetypes/two-stage-cam-20",
                bike ? std::map<std::string, double>{{"car.wheelieControl", 2.0}, {"env.grade", 0.2}}
                     : std::map<std::string, double>{{"car.model", 1.0}, {"ecu.traction.on", 1.0}});
        INFO((bike ? "the superbike" : "the two-stage four"));
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.start(1.0);
        b.ctl().shiftUp += 1;
        if (bike)
        {
            b.play(0.3);
            b.ctl().clutch = 1.0f;
            b.play(0.2);
        }
        b.ctl().throttle = 1.0f;
        if (bike)
            b.play(0.3);
        double slipping = 0.0, slip = 0.0, t = 0.0;
        b.play(5.0, [&] {
            t += kBlockS;
            if (bike)
                b.ctl().clutch = float(std::fmax(1.0 - t / 0.5, 0.0));
            slipping += whole(b, "car.clutchState") == kSlipping ? kBlockS : 0.0;
            slip += std::fabs(b.tel("car.clutchSlip")) > 5.0 ? kBlockS : 0.0;
        });
        std::printf("clutch word: %s away: over 5 rad/s for %.2f s, slipping said for %.2f\n", bike ? "the superbike" : "the two-stage four", slip, slipping);
        CHECK(slip > 1.5);
        CHECK(slipping == 0.0);
    }
}

TEST_CASE("clutch word: a manual's lever moved with the clutch up says the speeds", "[vehicle][clutch][word]")
{
    Bench b("cars/rwd-v8-coupe");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    b.ctl().lever = 1;
    b.play(0.5);
    CHECK(whole(b, "car.gear") == 0);
    CHECK(whole(b, "car.shiftWhy") == kDogs);
    b.ctl().clutch = 1.0f;
    b.play(0.5);
    CHECK(whole(b, "car.gear") == 1);
    CHECK(whole(b, "car.shiftWhy") == 0);
}

TEST_CASE("clutch word: played from the keys there is no clutch to speak of", "[vehicle][clutch][word]")
{
    for (double model : {1.0, 0.0})
    {
        INFO("car.model " << model);
        Bench b("archetypes/straight-six-twin-turbo-30", {{"car.model", model}});
        climb(b, 2, 3.0);
        CHECK(whole(b, "car.clutchState") != kOpen);
        b.ctl().mode = tee::EnginePlayer::kModeBench;
        b.play(0.2);
        CHECK(whole(b, "car.clutchState") == kOpen);
        CHECK(b.tel("car.clutchSlip") == 0.0);
        CHECK(whole(b, "car.shiftWhy") == 0);
    }
}

// Every shipped archetype and car, the default car, the plain V8 and the four-rotor, on both cars: warm, floored from
// rest, up at 95 % of the redline to fifth, 12 s. Which of them say slipping in an upshift, by name: the clutches that do slip
// must (their slip stands level, or runs down for seconds: the rotaries past their estimate, the V12), three that stand
// on the line may (a bake may turn them: the four-cam V8 while it spins its tyres, the high-rev six, the flat six), and
// nobody else: a light that flashes at every redline shift says nothing. A change of either is heard.
// Two halves by night, so that each entry's case stays short
namespace
{
    struct Sweep
    {
        int climbed = 0;
        std::vector<std::string> say;           // slipping in an upshift
        std::map<std::string, double> away;     // slipping as it pulls away, before the first upshift: the seconds
    };

    Sweep sweep(double model)
    {
        std::vector<std::string> names = {"first", "v8", "engines/rotary-4"};
        const std::filesystem::path root = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds";
        for (const char* dir : {"archetypes", "cars"})
            for (const auto& e : std::filesystem::directory_iterator(root / dir))
                if (e.path().extension() == ".json")
                    names.push_back(std::string(dir) + "/" + e.path().stem().string());
        std::sort(names.begin(), names.end());
        Sweep out;
        for (const std::string& name : names)
        {
            Bench b(name, {{"car.model", model}});
            const int box = model > 0.0 ? int(std::lround(b.field("spec.car.gearbox"))) : 0;
            if (box == 5)
                continue;       // (an eighteen-speed does not shift by the paddles)
            const bool converter = box == 3 || box == 4;
            // warm, as the application starts an engine and a person drives it (written once): a cold one gives less, and
            // slips its clutch the less for it (VER-E, 31 Dec: the V12 says it for 4.9 s in twenty warm, 0.4 cold)
            std::string error;
            for (const tee::HeldValue& h : tee::warmEngine())
                b.player().instance().write(b.player().schema(), h.path, h.value, error);
            b.ctl().mode = tee::EnginePlayer::kModeDrive;
            b.start(1.0);
            const double red = b.tel("engine.redline");
            if (converter)
                b.ctl().lever = 1;
            else
                b.ctl().shiftUp += 1;
            b.ctl().throttle = 1.0f;
            double t = 0.0, last = -1.0, slipping = 0.0, away = 0.0;
            bool any = false;
            b.play(12.0, [&] {
                t += kBlockS;
                if (!converter && b.tel("engine.speed") > 0.95 * red && t - last > 0.8 && b.tel("car.gear") < 5.0)
                {
                    b.ctl().shiftUp += 1;
                    last = t;
                }
                const bool says = whole(b, "car.clutchState") == kSlipping;
                any = any || says;
                if (says)
                    (last > 0.0 ? slipping : away) += kBlockS;
            });
            if (converter)
            {
                INFO(name << ": a converter's");
                CHECK_FALSE(any);
                continue;
            }
            ++out.climbed;
            if (away > 0.0)
            {
                out.away[name] = away;
                std::printf("clutch word: car.model %.0f, %s: slipping as it pulls away for %.2f s\n", model, name.c_str(), away);
            }
            if (slipping > 0.0)
            {
                out.say.push_back(name);
                std::printf("clutch word: car.model %.0f, %s: slipping in its upshifts for %.2f s\n", model, name.c_str(), slipping);
            }
        }
        std::printf("clutch word: car.model %.0f: %zu of %d say slipping in an upshift\n", model, out.say.size(), out.climbed);
        return out;
    }
}

namespace
{
    using Names = std::vector<std::string>;

    void judge(const Sweep& s, const Names& must, const Names& may)
    {
        auto in = [](const Names& list, const std::string& name) { return std::find(list.begin(), list.end(), name) != list.end(); };
        for (const std::string& name : must)
        {
            INFO(name << " is past its clutch, and must say so");
            CHECK(in(s.say, name));
        }
        for (const std::string& name : s.say)
        {
            INFO(name << " says slipping at an ordinary upshift");
            CHECK((in(must, name) || in(may, name)));
        }
    }

    const Names kOnTheLine = {"archetypes/air-cooled-flat-six-36", "archetypes/four-cam-v8-50", "archetypes/straight-six-32-high-rev"};
}

TEST_CASE("clutch word: over every build on the vehicle model, only the clutches that slip say so", "[vehicle][clutch][word][nightly]")
{
    const Sweep s = sweep(1.0);
    CHECK(s.climbed >= 29);
    judge(s, {"archetypes/rotary-twin-13", "engines/rotary-4"}, kOnTheLine);
    CHECK(s.away.empty());
}

TEST_CASE("clutch word: over every build on the reference's car, only the clutches that slip say so", "[vehicle][clutch][word][refcar][nightly]")
{
    const Sweep s = sweep(0.0);
    CHECK(s.climbed >= 37);
    judge(s, {"archetypes/rotary-twin-13", "archetypes/rotary-twin-na-side-port", "archetypes/v12-65", "engines/rotary-4"}, kOnTheLine);
    // (floored from rest, warm, three engines are past their clutch on this car: applied in full, its slip standing level.
    // That is a slipping clutch, and it is said (the lead's ruling, 31 Dec); every other pull-away is a closing. The
    // plain V8 slips on for 4.8 s warm; from cold its slip falls just as fast as the
    // word tells the two apart by, so it said it on one sweep and not on another)
    const std::map<std::string, std::pair<double, double>> past = {
        {"archetypes/rotary-twin-13", {0.35, 0.85}}, {"archetypes/rotary-twin-na-side-port", {0.5, 1.05}}, {"v8", {3.0, 6.5}}};
    for (const auto& [name, seconds] : s.away)
    {
        INFO(name << ", " << seconds << " s");
        CHECK(past.count(name) == 1);
    }
    for (const auto& [name, band] : past)
    {
        INFO(name);
        REQUIRE(s.away.count(name) == 1);
        CHECK(s.away.at(name) > band.first);
        CHECK(s.away.at(name) < band.second);
    }
}
