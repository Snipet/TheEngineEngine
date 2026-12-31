// ReverseTest.cpp: every box backs up. Reverse goes in at a crawl (an eighteen-speed's with the clutch down) and stays
// in past the crawl it goes in at. Both were asked on every tick: a truck's clutch let up dropped it to neutral (IE-1's
// finding, 31 Dec), and every other box fell out of it at 5 km/h (VER-G's, the same day). Card D, the vehicle's owner.
#include "sim/core/Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <map>
#include <string>

TEST_CASE("reverse: an eighteen-speed backs up with the clutch let up, and past 5 km/h", "[vehicle][clutch][reverse][nightly]")
{
    using tee::test::core::Bench;
    Bench b("truck-15l-six-bobtail");
    auto gear = [&] { return int(std::lround(b.tel("car.gear"))); };
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.5);
    // the clutch up: refused, as any gear from a stand
    b.ctl().lever = -1;
    b.play(0.5);
    CHECK(gear() == 0);
    b.ctl().clutch = 1.0f;
    b.play(0.3);
    REQUIRE(gear() == -1);
    // the pedal up over a second and a half, then the throttle: it stays in, and backs up past the crawl
    double t = 0.0, fastest = 0.0;
    int out = 0;
    b.play(12.0, [&] {
        t += 512.0 / 48000.0;
        b.ctl().clutch = float(std::fmax(1.0 - t / 1.5, 0.0));
        b.ctl().throttle = t > 1.0 ? 0.6f : 0.2f;
        fastest = std::fmax(fastest, b.tel("car.speed") * 3.6);
        out += gear() != -1 ? 1 : 0;
    });
    std::printf("reverse: the bobtail backs up at %.1f km/h; out of reverse on %d looks\n", fastest, out);
    CHECK(out == 0);
    CHECK(fastest > 5.5);
    // the lever out: neutral; and rolling backwards, the clutch down, it goes in again at that speed
    b.ctl().throttle = 0.0f;
    b.ctl().clutch = 1.0f;
    b.ctl().lever = 0;
    b.play(0.1);
    CHECK(gear() == 0);
    REQUIRE(b.tel("car.speed") * 3.6 > 5.0);
    b.ctl().lever = -1;
    b.play(0.1);
    CHECK(gear() == -1);
    CHECK(std::lround(b.tel("car.shiftWhy")) == 0);
}

namespace
{
    using tee::test::core::Bench;

    struct Kind
    {
        const char* name;
        const char* build;
        double model;       // spec.car.model
        int box;            // spec.car.gearbox, on the vehicle model
        bool lever;         // by the lever, or the paddles
        double fast;        // km/h it backs up faster than, floored for ten seconds
    };

    const Kind kKinds[] = {{"manual, paddles", "cars/rwd-v8-coupe", 1.0, 0, false, 25.0},
                           {"manual, lever", "cars/rwd-v8-coupe", 1.0, 0, true, 25.0},
                           {"sequential", "cars/rwd-v8-coupe", 1.0, 1, false, 25.0},
                           {"dual clutch", "cars/rwd-v8-coupe", 1.0, 2, false, 25.0},
                           {"automatic", "cars/rwd-v8-coupe", 1.0, 3, true, 25.0},
                           {"CVT", "cars/rwd-v8-coupe", 1.0, 4, true, 25.0},
                           {"diesel automatic", "diesel-pickup-tuned", -1.0, -1, true, 20.0},
                           {"the reference's", "v8", 0.0, -1, false, 25.0},
                           {"eighteen-speed", "truck-15l-six-bobtail", -1.0, -1, true, 7.0}};

    // (a model or a box under nought: the build's own)
    std::map<std::string, double> with(const Kind& k)
    {
        std::map<std::string, double> m;
        if (k.model >= 0.0)
            m["car.model"] = k.model;
        if (k.box >= 0)
            m["car.gearbox"] = double(k.box);
        return m;
    }

    struct Driver
    {
        Bench& b;
        const Kind& k;
        bool pedal;         // it has a clutch pedal to work

        Driver(Bench& bench, const Kind& kind)
            : b(bench), k(kind), pedal(kind.lever && (kind.box == 0 || std::string(kind.name) == "eighteen-speed"))
        {
            b.ctl().mode = tee::EnginePlayer::kModeDrive;
            b.start(1.5);
        }
        int gear() { return int(std::lround(b.tel("car.gear"))); }
        double kmh() { return b.tel("car.speed") * 3.6; }
        void clutch(bool down)
        {
            b.ctl().clutch = pedal && down ? 1.0f : 0.0f;
            b.play(0.3);
        }
        void press(bool up)
        {
            if (up)
                b.ctl().shiftUp += 1;
            else
                b.ctl().shiftDown += 1;
            b.play(0.3);
        }
        void reverse()
        {
            if (k.lever)
                b.ctl().lever = -1;
            else
                press(false);
            b.play(0.4);
        }
        void neutral(bool fromReverse)
        {
            if (k.lever)
                b.ctl().lever = 0;
            else
                press(fromReverse);
            b.play(0.6);        // (an automatic's shift is 0.38 s)
        }
        void first()
        {
            if (k.lever)
                b.ctl().lever = 1;
            else
                press(true);
            b.play(0.4);
        }
        // the pedal, where there is one, up over a second and a half, and the throttle from nought to floored over two
        template <class Look>
        void away(double seconds, Look look)
        {
            double t = 0.0;
            b.play(seconds, [&] {
                t += 512.0 / 48000.0;
                b.ctl().clutch = pedal ? float(std::fmax(1.0 - t / 1.5, 0.0)) : 0.0f;
                b.ctl().throttle = float(std::fmin(0.2 + 0.4 * t, 1.0));
                look();
            });
            b.ctl().throttle = 0.0f;
        }
    };
}

// By day, each kind over 2.7 s: past the 5 km/h it goes in at, the gear still in
TEST_CASE("reverse: every kind of box stays in it past the 5 km/h it goes in at", "[vehicle][clutch][reverse]")
{
    for (const Kind& k : kKinds)
    {
        INFO(k.name);
        Bench b(k.build, with(k));
        Driver d(b, k);
        d.clutch(true);
        d.reverse();
        CHECK(d.gear() == -1);
        double fastest = 0.0;
        int out = 0;
        d.away(2.7, [&] {
            fastest = std::fmax(fastest, d.kmh());
            out += d.gear() != -1 ? 1 : 0;
        });
        std::printf("reverse: %-17s by day: %.1f km/h in 2.7 s; out of reverse on %d looks\n", k.name, fastest, out);
        CHECK(out == 0);
        CHECK(fastest > 6.0);
    }
}

TEST_CASE("reverse: every kind of box backs up to its gear's speed, the gear still in", "[vehicle][clutch][reverse][nightly]")
{
    for (const Kind& k : kKinds)
    {
        INFO(k.name);
        Bench b(k.build, with(k));
        Driver d(b, k);
        d.clutch(true);
        d.reverse();
        CHECK(d.gear() == -1);
        double fastest = 0.0, rpm = 0.0;
        int out = 0;
        d.away(10.0, [&] {
            fastest = std::fmax(fastest, d.kmh());
            rpm = std::fmax(rpm, b.tel("engine.speed") * 9.5493);
            out += d.gear() != -1 ? 1 : 0;
        });
        std::printf("reverse: %-17s backs up at %.1f km/h, %.0f rpm at most; out of reverse on %d looks\n", k.name, fastest, rpm, out);
        CHECK(out == 0);
        CHECK(fastest > k.fast);
        if (out > 0)
            continue;           // (it fell out: nothing below can be asked of it)
        // another gear asked for takes it out
        d.clutch(true);
        d.neutral(true);
        CHECK(d.gear() == 0);
        // and rolling backwards at a speed the engine can take, it goes in again
        REQUIRE(d.kmh() > 5.0);
        b.ctl().brake = 0.3f;
        for (int i = 0; i < 200 && d.kmh() > 12.0; ++i)
            b.play(0.05);
        b.ctl().brake = 0.0f;
        b.play(0.05);
        REQUIRE(d.kmh() > 5.5);
        d.reverse();
        CHECK(d.gear() == -1);
    }
}

namespace
{
    void refusedForwards(const Kind& k)
    {
        INFO(k.name);
        Bench b(k.build, with(k));
        Driver d(b, k);
        d.clutch(true);
        d.first();
        d.away(std::string(k.name) == "eighteen-speed" ? 8.0 : 3.0, [] {});
        d.clutch(true);
        if (k.lever)
            d.neutral(false);
        else
            for (int i = 0; i < 8 && d.gear() > 0; ++i)
                d.press(false);
        const int neutral = d.gear();
        const double kmh = d.kmh();
        REQUIRE(kmh > 6.5);
        d.reverse();
        std::printf("reverse: %-17s forwards at %.1f km/h: gear %d, then %d; why %.0f\n", k.name, kmh, neutral, d.gear(), b.tel("car.shiftWhy"));
        CHECK(neutral == 0);
        CHECK(d.gear() == 0);
        CHECK(std::lround(b.tel("car.shiftWhy")) == 3);
    }
}

TEST_CASE("reverse: refused while the car moves forwards over 5 km/h: a dual clutch", "[vehicle][clutch][reverse]")
{
    for (const Kind& k : kKinds)
        if (const std::string name = k.name; name == "dual clutch")
            refusedForwards(k);
}

TEST_CASE("reverse: refused while the car moves forwards over 5 km/h, for every kind of box", "[vehicle][clutch][reverse][nightly]")
{
    for (const Kind& k : kKinds)
        refusedForwards(k);
}

TEST_CASE("reverse: refused rolling backwards faster than the engine can take in it", "[vehicle][clutch][reverse][nightly]")
{
    for (const Kind& k : kKinds)
    {
        const std::string name = k.name;
        if (name != "manual, paddles" && name != "dual clutch" && name != "automatic")
            continue;       // (the reference's car knows no grade: the case below)
        INFO(k.name);
        std::map<std::string, double> set = with(k);
        set["env.grade"] = 0.3;     // (down it backwards, in neutral)
        Bench b(k.build, set);
        Driver d(b, k);
        for (int i = 0; i < 400 && d.kmh() < 100.0; ++i)
            b.play(0.05);
        const double kmh = d.kmh();
        REQUIRE(kmh >= 100.0);
        d.reverse();
        std::printf("reverse: %-17s backwards at %.1f km/h in neutral: gear %d; why %.0f\n", k.name, kmh, d.gear(), b.tel("car.shiftWhy"));
        CHECK(d.gear() == 0);
        CHECK(std::lround(b.tel("car.shiftWhy")) == 2);
    }
}

TEST_CASE("reverse: the reference's car, backed up to its redline and out of gear, refuses reverse until it has slowed", "[vehicle][clutch][reverse][nightly]")
{
    Bench b("v8", {{"car.model", 0.0}});
    const Kind k{"the reference's", "v8", 0.0, -1, false, 25.0};
    Driver d(b, k);
    d.reverse();
    REQUIRE(d.gear() == -1);
    d.away(12.0, [] {});
    // (the wheels' speed as the engine sat on its limiter in reverse: over 97 % of the redline)
    REQUIRE(b.tel("engine.speed") > 0.97 * b.tel("engine.redline"));
    b.ctl().shiftUp += 1;
    b.play(0.3);
    REQUIRE(d.gear() == 0);
    b.ctl().shiftDown += 1;
    b.play(0.1);
    std::printf("reverse: the reference's car, backwards at %.1f km/h in neutral: gear %d; why %.0f\n", d.kmh(), d.gear(), b.tel("car.shiftWhy"));
    CHECK(d.gear() == 0);
    CHECK(std::lround(b.tel("car.shiftWhy")) == 2);
    b.ctl().brake = 0.5f;
    for (int i = 0; i < 200 && d.kmh() > 60.0; ++i)
        b.play(0.05);
    b.ctl().brake = 0.0f;
    d.reverse();
    CHECK(d.gear() == -1);
}

// tel.car.velocity: car.speed with its way, forwards over nought. A frame that asks for a gear wants to know that a truck is
// rolling back on a climb (VER-G's finding, 31 Dec)
TEST_CASE("the speed's way: rolling back is under nought, forwards over it, on every car", "[vehicle][clutch]")
{
    double least = 0.0, most = 0.0, apart = 0.0;
    auto roll = [&](Bench& b, double seconds) {
        least = most = apart = 0.0;
        b.play(seconds, [&] {
            const double v = b.tel("car.velocity");
            least = std::fmin(least, v);
            most = std::fmax(most, v);
            apart = std::fmax(apart, std::fabs(std::fabs(v) - b.tel("car.speed")));
        });
        CHECK(apart < 1.0e-6);
    };
    // out of gear on a grade of one in ten, the brakes off: a truck and a motorcycle, back; then the grade the other way
    for (const char* build : {"truck-15l-six-bobtail", "bike-supersport-600"})
    {
        INFO(build);
        Bench b(build, {{"env.grade", 0.1}});
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().clutch = 1.0f;
        b.start(0.2);
        CHECK(b.tel("car.velocity") < -0.5);
        roll(b, 0.2);
        std::printf("the speed's way: %-22s out of gear, up a grade: down to %.2f m/s;", build, least);
        CHECK(least < -0.5);
        CHECK(most <= 0.0);
        std::string error;
        REQUIRE(b.player().setSpec("env.grade", -0.3, error));
        roll(b, 1.5);
        std::printf(" down one: up to %.2f\n", most);
        CHECK(most > 0.5);
    }
    // the reference's car, which knows no grade: driven back
    {
        const Kind& k = kKinds[7];
        Bench b(k.build, with(k));
        Driver d(b, k);
        d.reverse();
        b.ctl().throttle = 0.5f;
        roll(b, 0.7);
        std::printf("the speed's way: %-22s driven back: down to %.2f m/s\n", k.name, least);
        CHECK(least < -0.5);
    }
    // nothing driven: nought
    Bench b("first");
    b.start(0.1);
    CHECK(b.tel("car.velocity") == 0.0);
}
