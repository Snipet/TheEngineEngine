// tests/sim/core/OwnIdleTest.cpp: the idle's loop (card H2, 24 Dec; docs/handoffs/h2.md item 13). On an engine of its own
// geometry it holds, comes back from a blip without a deep dip, and does not hang above its idle; and any engine started
// again, or after a stall, idles where its first start did.
#include "Engine.h"
#include "tee/Warm.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <vector>

using tee::test::core::Bench;

namespace
{
struct Idle
{
    double asked = 0.0, mean = 0.0, sd = 0.0;                       // a free idle, by 0.2 s means
    double least = 1.0e9, settled = 0.0;                            // after a blip: the lowest, and the last time over 100 rpm off
};

// Warm, as the application starts it: `settle` s to its idle, `seconds` listened to, then a blip (0.6 of the pedal for
// `blip` s) and 8 s after it; in air of 15 C: at the default 27 the big-bang V4 did not hang
Idle look(const std::string& build, double settle, double seconds, double blip)
{
    Bench b(build);
    std::string error;
    REQUIRE(b.player().setSpec("env.temperature", 288.15, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.start(settle);
    Idle r;
    r.asked = b.field("ecu.idleRpm");
    std::vector<double> means;
    double sum = 0.0;
    int n = 0;
    b.play(seconds, [&] {
        sum += b.field("crank.omega") * 9.5492966;
        if (++n == 19)                                              // (19 blocks of 512 at 48 kHz: 0.2 s)
        {
            means.push_back(sum / n);
            sum = 0.0;
            n = 0;
        }
    });
    for (const double m : means)
        r.mean += m / double(means.size());
    for (const double m : means)
        r.sd += (m - r.mean) * (m - r.mean) / double(means.size());
    r.sd = std::sqrt(r.sd);
    b.ctl().throttle = 0.6f;
    b.play(blip);
    b.ctl().throttle = 0.0f;
    double t = 0.0;
    b.play(8.0, [&] {
        t += double(Bench::kBlock) / Bench::kRate;
        const double rpm = b.field("ecu.rpmAvg");
        r.least = std::min(r.least, rpm);
        if (std::fabs(rpm - r.asked) > 100.0)
            r.settled = t;
    });
    std::printf("%-26s asked %4.0f: %4.0f, sd %4.1f | after a blip of %.1f s: least %4.0f, back in %.1f s\n", build.c_str(), r.asked, r.mean,
                r.sd, blip, r.least, r.settled);
    CHECK(b.tel("engine.state") == 2.0);
    return r;
}

// (the bounds: every shipped one but the rotaries, a minute in: sd at most 8, the least 0.80 to 0.99 of what is asked, back in at
// most 4 s. With the reference's loop: sd to 84, and the bike twins never within 100 rpm for 8 s)
void holds(const std::string& build, double settle, double seconds, double blip, double least)
{
    INFO(build << ", a blip of " << blip << " s");
    const Idle r = look(build, settle, seconds, blip);
    CHECK(r.sd < 20.0);                                     // (within 10 s of the start: 11)
    CHECK(std::fabs(r.mean - r.asked) < 30.0);
    CHECK(r.least > least * r.asked);
    CHECK(r.settled < 7.0);                                     // (the twin 180 5.0; hunting, never within the 8)
}
}

// The bike's: few firings, far apart. The big one: the deepest dip, 700 rpm
TEST_CASE("an engine on its own geometry holds its idle and comes back from a blip: two twins", "[core][engine][custom]")
{
    holds("engines/bike-twin-180", 10.0, 6.0, 0.5, 0.75);
    holds("engines/twin-180", 10.0, 4.0, 0.5, 0.80);
}

TEST_CASE("every kind of engine on its own geometry holds its idle and comes back from a blip", "[core][engine][custom][nightly][moves]")
{
    for (const char* build : {"engines/bike-twin-270", "engines/bike-twin-360", "engines/bike-boxer-twin", "engines/bike-vtwin-90",
                              "engines/bike-single", "engines/vtwin-60", "engines/triple-tplane", "engines/ref-02-twin-270",
                              "engines/ref-07-xplane-i4", "engines/v10-90", "engines/v16-45", "engines/w16",
                              "combo/findings/x029-rotary-tiny-primary"})
        holds(build, 10.0, 20.0, 0.5, 0.75);
}

// The big-bang V4 hung 450 to 650 rpm high after half its blips, by where in its turn they came
TEST_CASE("the big-bang V4 comes back from a blip wherever it comes", "[core][engine][custom][nightly][jolts]")
{
    for (const double settle : {11.0, 12.0, 13.0, 14.0})
        for (const double blip : {0.5, 0.6, 0.7})
            holds("engines/bike-v4-bigbang", settle, 2.0, blip, 0.90);
}

namespace
{
// Started, idled, stopped by the key for `stop` s and started again, driven (mode 1), warm: the seconds after which the
// speed stays by the first start's idle
double backAfter(const std::string& build, double stop, bool stall = false)
{
    Bench b(build);
    std::string error;
    REQUIRE(b.player().setSpec("env.temperature", 288.15, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 1;
    b.start(8.0);
    double first = 0.0, off = 0.0;
    int n = 0;
    b.play(3.0, [&] { first += b.field("ecu.rpmAvg"); ++n; });
    first /= n;
    if (stall)
    {
        // (a stall with the key on: the crank held still until the ECU has it so)
        for (int i = 0; i < 400 && b.tel("engine.state") != 0.0; ++i)
        {
            b.write("crank.omega", 0.0);
            b.play(double(Bench::kBlock) / Bench::kRate);
        }
        REQUIRE(b.tel("engine.state") == 0.0);
        b.play(stop);
    }
    else
    {
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        b.play(stop);
    }
    b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
    for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
        b.play(double(Bench::kBlock) / Bench::kRate);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
    double t = 0.0, last = 0.0;
    b.play(8.0, [&] {
        t += double(Bench::kBlock) / Bench::kRate;
        last = b.field("ecu.rpmAvg");
        if (std::fabs(last - first) > 100.0)
            off = t;
    });
    std::printf("%-44s idles at %4.0f; %s, %.0f s: back in %.1f s, %4.0f after 8\n", build.c_str(), first, stall ? "a stall" : "stopped", stop, off, last);
    CHECK(b.tel("engine.state") == 2.0);
    return off;
}
}

// The valve's integral wound to 1 at a stand and stayed wound over the idle + 500: first.json stood at 1350 rpm for 750
// after every restart but the quickest (N3's trace, 24 Dec), and 20 of the 31 archetypes some 500 to 700 rpm high
TEST_CASE("a warm engine started again idles where its first start did", "[core][engine][idle]")
{
    CHECK(backAfter("first", 5.0) < 3.0);                           // (1.0; before: never)
    CHECK(backAfter("first", 5.0, true) < 5.0);                     // (3.6)
    CHECK(backAfter("engines/bike-twin-270", 5.0) < 3.5);           // (2.6; the reference's ECU, its own geometry)
}

// However it was wound, the valve comes back: opened to 0.7 by hand at the idle, driven, the pedal up. Held over the idle + 500,
// it stood there
TEST_CASE("an idle valve wound open comes back to its idle", "[core][engine][idle]")
{
    // (and with the car in gear, its clutch held down: it turns as freely)
    struct Wound { const char* build; const char* field; bool gear; };
    for (const Wound& w : {Wound{"first", "ecu.one.idle.integral", false}, Wound{"engines/bike-twin-270", "ecu.idleInt", false},
                           Wound{"first", "ecu.one.idle.integral", true}})
    {
        INFO(w.build);
        Bench b(w.build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = 1;
        b.start(10.0);
        const double asked = b.field("ecu.idleRpm");
        if (w.gear)
        {
            b.ctl().clutch = 1.0f;
            b.ctl().brake = 1.0f;
            b.play(0.3);
            b.ctl().shiftUp += 1;
            b.play(1.0);
            REQUIRE(b.tel("car.gear") == 1.0);
            CHECK(b.field("ecu.in1.held") == 0.0);                   // (IDLE_FREE: nothing holds its speed)
        }
        b.write(w.field, 0.7);
        double t = 0.0, off = 0.0, most = 0.0;
        b.play(12.0, [&] {
            t += double(Bench::kBlock) / Bench::kRate;
            const double rpm = b.field("ecu.rpmAvg");
            most = std::max(most, rpm);
            if (std::fabs(rpm - asked) > 100.0)
                off = t;
        });
        std::printf("%-24s asked %4.0f: its valve wound to 0.7%s: to %4.0f, back in %.1f s\n", w.build, asked,
                    w.gear ? ", in first on the clutch" : "", most, off);
        CHECK(most > asked + 400.0);
        CHECK(off < 8.0);
    }
}

// Ten seconds at 3000 rpm with the pedal up, as a car coasts in gear, then let go: the valve has kept the idle's air
TEST_CASE("a long coast with the pedal up leaves the idle its air", "[core][engine][idle]")
{
    for (const char* build : {"archetypes/supercharged-v8-62", "engines/twin-180"})      // (the valve's idle at 0.19 and 0.10)
    {
        Bench b(build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.start(10.0);
        const double asked = b.field("ecu.idleRpm");
        b.ctl().mode = 2;
        b.ctl().dynoSpeed = float(3000.0 * 3.14159265358979 / 30.0);
        b.play(10.0);
        b.ctl().mode = 0;
        double least = 1.0e9;
        b.play(6.0, [&] { least = std::min(least, b.field("ecu.rpmAvg")); });
        std::printf("%-32s asked %4.0f: ten seconds at 3000 rpm, the pedal up, then let go: least %4.0f\n", build, asked, least);
        CHECK(least > 0.80 * asked);                                 // (0.94 and 0.87)
        CHECK(b.tel("engine.state") == 2.0);
    }
}

// A car driven off and let coast in gear, the pedal up: the valve keeps its idle's air all the way down
TEST_CASE("a car's coast in gear leaves the idle its air", "[core][engine][idle]")
{
    Bench b("first");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 1;
    b.start(8.0);
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 0.5f;
    b.play(6.0);
    b.ctl().throttle = 0.0f;
    b.play(1.0);
    const double lifted = b.field("ecu.one.idle.integral");
    double coasted = 0.0, least = 1.0;
    b.play(8.0, [&] {
        if (b.field("ecu.rpmAvg") > b.field("ecu.idleRpm") + 500.0 && b.tel("engine.state") == 2.0)
        {
            coasted += double(Bench::kBlock) / Bench::kRate;
            least = std::min(least, b.field("ecu.one.idle.integral"));
        }
    });
    std::printf("first, coasting in gear %.1f s over its idle + 500: the valve's integral %.3f as it begins, %.3f at the least\n", coasted, lifted, least);
    CHECK(coasted > 3.0);
    CHECK(lifted > 0.02);
    CHECK(least > 0.9 * lifted);
}

namespace
{
// How long a row listens after its event: until 1.5 s past the time it must be back by, and no less than half again the latest
// death on record for its kind (30 Dec, 222 rows on trees where they die, docs/handoffs/h2.md 13f; s from the event): a hold let
// go 0.8, a cam dragged 0.8, a foot lifted 0.8, a car braked 5.3, an air conditioner 7.2 (the V16). One row of each kind listens
// kFull whatever its bound (a sentinel: a fault that comes later than the others look)
constexpr double kFull = 15.0, kAirConLate = 11.0;

// `build` warm at its idle, `todo` done to it, then left alone for back + 1.5 s, or `listen`: running, back within 100 rpm in
// `back` s, never under `share` of its idle
template <typename F>
void comesBack(const std::string& build, const std::string& what, double share, double back, F todo, double listen = 0.0)
{
    INFO(build << ", " << what);
    Bench b(build);
    std::string error;
    REQUIRE(b.player().setSpec("env.temperature", 288.15, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.start(8.0);
    const double asked = b.field("ecu.idleRpm");
    todo(b, asked);
    double t = 0.0, off = 0.0, least = 1.0e9;
    b.play(std::max(back + 1.5, listen), [&] {
        t += double(Bench::kBlock) / Bench::kRate;
        const double rpm = b.field("ecu.rpmAvg");
        least = std::min(least, rpm);
        if (std::fabs(rpm - asked) > 100.0)
            off = t;
    });
    std::printf("%-28s asked %4.0f: %-26s least %4.0f, back in %.1f s\n", build.c_str(), asked, what.c_str(), least, off);
    CHECK(b.tel("engine.state") == 2.0);
    CHECK(off < back);
    CHECK(least >= share * asked);
}

// Held `over` rpm from its idle by the dyno, then let go. Under it the valve wound, as at a stand, and the engine stood 500 rpm
// high; over it the valve emptied, and some died (VER-F's and N3's holds, 24 Dec: at one distance alone a law can pass by luck)
void letGo(const std::string& build, double over, double seconds, double share = 0.5, double listen = 0.0)
{
    comesBack(build, "held " + std::to_string(int(over)) + " off, " + std::to_string(int(seconds)) + " s", share, 3.0, [&](Bench& b, double asked) {
        b.ctl().mode = 2;
        b.ctl().dynoSpeed = float((asked + over) * 3.14159265358979 / 30.0);
        b.play(seconds);
        b.ctl().mode = 0;
    }, listen);
}

void flicked(const std::string& build, double off, double back, double listen = 0.0)
{
    comesBack(build, "the key off " + std::to_string(off).substr(0, 4) + " s", 0.0, back, [&](Bench& b, double) {
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        b.play(off);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(1.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
    }, listen);
}

void camStep(const std::string& build, double listen = 0.0)
{
    comesBack(build, "its cam 0.9 to 0.1", 0.25, 5.0, [&](Bench& b, double) {
        std::string error;
        REQUIRE(b.player().setSpec("valve.cam", 0.9, error));
        b.play(8.0);
        REQUIRE(b.player().setSpec("valve.cam", 0.1, error));
    }, listen);
}
}

namespace
{
// A foot resting on the pedal for 6 s, driving, then lifted: that much pedal carries the idle, and the valve gave its own air away
void restingFoot(const std::string& build, double pedal, double share, double listen = 0.0)
{
    comesBack(build, "a foot on it at " + std::to_string(pedal).substr(0, 4), share, 8.0, [&](Bench& b, double) {
        b.ctl().mode = 1;
        b.play(2.0);
        b.ctl().throttle = float(pedal);
        b.play(6.0);
        b.ctl().throttle = 0.0f;
    }, listen);
}

// The cam dial dragged 0.9 to 0.1 in a second, 60 writes: the idle asked falls 300 rpm and the engine's own air with it
void camDragged(const std::string& build, double listen = 0.0)
{
    comesBack(build, "its cam dragged 0.9 to 0.1", 0.25, 6.0, [&](Bench& b, double) {
        std::string error;
        REQUIRE(b.player().setSpec("valve.cam", 0.9, error));
        b.play(8.0);
        for (int i = 1; i <= 60; ++i)
        {
            REQUIRE(b.player().setSpec("valve.cam", 0.9 - 0.8 * i / 60.0, error));
            b.play(1.0 / 60.0);
        }
    }, listen);
}

void airConditioner(const std::string& build, double listen = kAirConLate)
{
    comesBack(build, "the air conditioner on", 0.25, 6.0, [&](Bench& b, double) {
        std::string error;
        REQUIRE(b.player().setSpec("engine.airCon", 1.0, error));
    }, listen);
}
}

// (VER-F's and N3's rows, 24 Dec: a gentle gain alone let 16 of 44 die of the drag, 4 before it. Not here, for they are a
// coin by the turn the row begins at: the V10 90 and the T-plane triple under the drag, W16 and V16 under the air conditioner,
// and one time in ten the bike V-twin 45 and the cruiser, which the tip never lost)
TEST_CASE("a load the idle feels at once stalls no engine that its firings let answer it", "[core][engine][idle]")
{
    camDragged("engines/inline-8");
    airConditioner("engines/bike-v4-screamer");
    restingFoot("archetypes/big-block-74-pushrod-v8", 0.05, 0.8);           // (it stopped; now 600 of 650)
}

TEST_CASE("a cam dragged, an air conditioner: the engines that must live do", "[core][engine][idle][nightly][jolts]")
{
    for (const char* build : {"engines/inline-8", "engines/ref-12-v8-cross", "engines/ref-10-inline-6", "engines/ref-15-v12-60", "engines/vr6",
                              "engines/v4-90", "engines/v6-90-split", "engines/twin-180", "engines/vtwin-90"})
        camDragged(build, std::string(build) == "engines/twin-180" ? kFull : 0.0);       // (the sentinels: this, and the W12 below)
    for (const char* build : {"engines/bike-v4-screamer", "engines/ref-10-inline-6", "engines/v10-90", "engines/w12"})
        airConditioner(build, std::string(build) == "engines/w12" ? kFull : kAirConLate);
}

TEST_CASE("a foot rested on the pedal and lifted stops no archetype", "[core][engine][idle][nightly][feet]")
{
    for (const auto& e : std::filesystem::directory_iterator(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes"))
        if (e.path().extension() == ".json")
            for (const double pedal : {0.05, 0.08})
                restingFoot("archetypes/" + e.path().stem().string(), pedal, 0.8,
                            e.path().stem() == "v12-65" && pedal == 0.05 ? kFull : 0.0);       // (the sentinel)
}

// A car driven to 50 km/h in first and braked to a stand, the pedal up (HEAT's row, 24 Dec): on the overrun the valve had given
// all its air away, and the V12's manifold took longer to fill than its speed to fall: it died from 45 km/h and over
void brakedToAStand(const std::string& build, double kmh, double brake)
{
    comesBack(build, "braked from " + std::to_string(int(kmh)) + " km/h", 0.5, 14.0, [&](Bench& b, double) {
        b.ctl().mode = 1;
        b.play(2.0);
        b.ctl().shiftUp += 1;
        b.play(0.5);
        b.ctl().throttle = 0.5f;
        for (int i = 0; i < 2000 && b.tel("car.speed") < kmh / 3.6; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        CHECK(b.tel("car.speed") >= kmh / 3.6);
        b.ctl().throttle = 0.0f;
        b.ctl().brake = float(brake);
    });
}

TEST_CASE("the V12 braked to a stand from 50 km/h goes on idling", "[core][engine][idle]")
{
    brakedToAStand("archetypes/v12-65", 50.0, 0.5);
}

TEST_CASE("cars braked to a stand from 45 to 60 km/h go on idling", "[core][engine][idle][nightly][moves]")
{
    for (const char* build : {"archetypes/v12-65", "archetypes/v10-52", "archetypes/big-bore-70-pushrod-v8", "first"})
        for (const double kmh : {45.0, 50.0, 55.0, 60.0})
            brakedToAStand(build, kmh, 0.5);
}

// The robot's clutch closes on the engine's speed over the idle it is set for: latched 700 rpm high after a restart it was
// two thirds shut, and the car set off by itself, to 1.2 m/s (D's reading, the lead's row)
TEST_CASE("a robot car started again stands still in first with nobody on the pedal", "[core][engine][idle]")
{
    Bench b("first");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 1;
    b.start(6.0);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
    b.play(5.0);
    b.start(4.0);
    b.ctl().shiftUp += 1;
    double fastest = 0.0;
    b.play(5.0, [&] { fastest = std::max(fastest, std::fabs(b.tel("car.speed"))); });
    std::printf("first, started again, first gear in, no pedal: %.2f m/s at the most in 5 s\n", fastest);
    CHECK(b.tel("car.gear") == 1.0);
    CHECK(b.tel("engine.state") == 2.0);
    CHECK(fastest < 0.1);
}

TEST_CASE("an engine held off its idle by the dyno comes back when it is let go", "[core][engine][idle]")
{
    for (const char* build : {"first", "engines/twin-180"})
        for (const double over : {-30.0, 30.0})
            letGo(build, over, 10.0);
}

TEST_CASE("a key flicked off and on, and a cam stepped down at the idle, stall no engine", "[core][engine][idle]")
{
    // (its valve emptied as the key went off: it died. No single and no small twin here: the starter lets go of a light crank at
    // 550 rpm before a charge has burnt, and one flick in ten kills them, with this law or without)
    flicked("archetypes/v12-65", 0.3, 6.0);
    camStep("engines/twin-180");                                    // (a quarter of the gain alone let it die)
}

TEST_CASE("held a minute at six distances from its idle an engine comes back when it is let go", "[core][engine][idle][nightly][held]")
{
    for (const char* build : {"archetypes/economy-four-15", "first", "archetypes/v10-52"})
        for (const double over : {-100.0, -30.0, 0.0, 30.0, 100.0, 300.0})
            letGo(build, over, 60.0);
}

TEST_CASE("a big twin held a minute or two at eight distances from its idle comes back when it is let go", "[core][engine][idle][nightly][heldtwin]")
{
    for (const double over : {-100.0, -45.0, -30.0, 0.0, 30.0, 100.0, 300.0})
        letGo("engines/twin-180", over, 60.0);
    letGo("engines/twin-180", -20.0, 120.0);
}

// A point held by the dyno under the idle does not feel the idle's hand, on either ECU; let go, the engine has it at once
TEST_CASE("the idle's valve stands still while the dyno holds, and opens as it lets go", "[core][engine][idle]")
{
    struct Held { const char* build; const char* field; };
    for (const Held& h : {Held{"first", "ecu.one.idle.integral"}, Held{"engines/ref-12-v8-cross", "ecu.idleInt"}})
    {
        INFO(h.build);
        Bench b(h.build);
        std::string error;
        for (const tee::HeldValue& v : tee::warmEngine())
            b.player().instance().write(b.player().schema(), v.path, v.value, error);
        b.start(8.0);
        const double asked = b.field("ecu.idleRpm");
        b.ctl().mode = 2;
        b.ctl().dynoSpeed = float((asked - 100.0) * 3.14159265358979 / 30.0);
        b.play(0.1);
        const double air = b.field(h.field);
        b.play(6.0);
        CHECK(b.field(h.field) == air);
        b.ctl().mode = 0;
        b.play(2.0 * double(Bench::kBlock) / Bench::kRate);
        CHECK(b.field(h.field) > air + 0.05);
        CHECK(b.field(h.field) < 0.21);
        b.play(6.0);
        CHECK(std::fabs(b.field("ecu.rpmAvg") - asked) < 60.0);
    }
}

TEST_CASE("the V12 let go by the dyno from under its idle goes on idling", "[core][engine][idle][nightly][heldtwin]")
{
    // (without the hand it dies: at 60 to 90 under on the law alone, VER-F; at 98 to 102, a hole 5 rpm wide, on the tables'
    // window's tree, N3 and VER-F)
    for (const double over : {-102.0, -100.0, -98.0, -90.0, -80.0, -70.0, -60.0})
        letGo("archetypes/v12-65", over, 20.0, 0.25, over == -100.0 ? kFull : 0.0);     // (100 under: the sentinel)
}

TEST_CASE("keys flicked for a tenth to a second, and cams stepped down, stall none", "[core][engine][idle][nightly][jolts]")
{
    for (const char* build : {"engines/bike-v4-bigbang", "engines/v10-90", "archetypes/v12-65", "archetypes/v10-52", "archetypes/kei-660-triple-turbo"})
        for (const double off : {0.1, 0.2, 0.3, 0.5, 1.0})
            flicked(build, off, 7.0, std::string(build) == "engines/v10-90" && off == 0.5 ? kFull : 0.0);      // (the sentinels: this,
    for (const char* build : {"engines/vtwin-60", "engines/vtwin-90", "engines/triple-tplane", "engines/bike-twin-180"})
        camStep(build, std::string(build) == "engines/vtwin-90" ? kFull : 0.0);                                 // and this)
}

// N3's fault, by the coolant: in air of 253 K a V6 with a race cam, idling and then stalled with the key on, 3 s at a stand, started.
// Its first cranks caught at some 450 rpm and died, some one in four between 296 and 328 K of coolant and none over it; this row
// lost two of its nine. (The coolant written by hand does not show it: the walls and the oil must be as cold as they come)
TEST_CASE("half warm in hard cold, a race cam's first crank catches and holds after a stall", "[core][engine][idle][nightly][cold]")
{
    Bench b("archetypes/v6-35-na");
    std::string error;
    for (const auto& [field, value] : {std::pair<const char*, double>{"env.temperature", 253.15}, {"valve.inDurSeat", 310.0}, {"valve.inDur1mm", 270.0},
                                       {"valve.inLift", 0.0152}, {"valve.inCentre", 104.0}, {"valve.exDurSeat", 316.0}, {"valve.exDur1mm", 276.0},
                                       {"valve.exLift", 0.015}, {"valve.exCentre", 108.0}})
        REQUIRE(b.player().setSpec(field, value, error));
    b.ctl().mode = 1;
    b.start(301.4);
    // (the state stays 2 on the bench as it dies: its speed says it)
    const auto crank = [&](double listen) {
        for (int i = 0; i < 400 && b.tel("engine.state") != 0.0; ++i)
        {
            b.write("crank.omega", 0.0);
            b.play(double(Bench::kBlock) / Bench::kRate);
        }
        b.play(3.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(2.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        double least = 1.0e9;
        b.play(listen, [&] { least = std::min(least, b.field("ecu.rpmAvg")); });
        return least;
    };
    constexpr int kCranks = 9;
    double coolant = 0.0;
    for (int n = 0; n < kCranks; ++n)
    {
        coolant = b.field("heat.tCool");
        const double asked = b.field("ecu.idleRpm"), least = crank(n == 5 ? kFull : 8.0);       // (the sentinel)
        std::printf("v6-35-na, a race cam, 253 K, coolant %.0f, stalled and started: least %4.0f of %4.0f\n", coolant, least, asked);
        INFO("crank " << n << ", coolant " << coolant);
        CHECK(least > 150.0);
        if (least < 150.0)
            crank(6.0);         // (for the rows after it)
        b.play(40.0);
    }
    CHECK(coolant > 328.0);     // (it has gone through the cold stretch, and out of it)
}

TEST_CASE("every archetype started again idles where its first start did, after a second's stop and after five", "[core][engine][idle][nightly][restarts]")
{
    int n = 0;
    for (const auto& e : std::filesystem::directory_iterator(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes"))
        if (e.path().extension() == ".json")
        {
            ++n;
            for (const double stop : {1.0, 5.0})
                CHECK(backAfter("archetypes/" + e.path().stem().string(), stop) < 6.0);     // (at most 4.1, the kei triple)
        }
    CHECK(n >= 31);
}

// Its least lift was 1.45 mm with the plate left open, air for 3750 rpm that no pedal could shut
TEST_CASE("the continuous lift idles on its least lift and comes back from a blip", "[core][engine][idle]")
{
    const Idle r = look("cams/continuous-lift", 8.0, 6.0, 0.5);
    CHECK(r.sd < 15.0);                                         // (2)
    CHECK(std::fabs(r.mean - r.asked) < 30.0);
    CHECK(r.least > 0.85 * r.asked);
    CHECK(r.settled < 4.0);
}

// A diesel's idle valve is its fuel, and keeps the reference's gain on its own geometry too: a petrol engine's quarter is for
// the wait of its air
TEST_CASE("a diesel on its own geometry keeps the reference's idle loop", "[core][engine][idle]")
{
    Bench b("archetypes/diesel-20-common-rail");
    std::string error;
    REQUIRE(b.player().setSpec("ecu.model", 0.0, error));
    REQUIRE(b.player().setSpec("engine.custom", 1.0, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.start(6.0);
    REQUIRE(b.field("ecu.ownGeometry") == 1.0);
    double worst = 0.0, asked = 0.0;
    REQUIRE(b.player().setSpec("engine.idleTrim", 150.0, error));       // (off its idle, so that the gain shows)
    b.play(0.6, [&] {
        const double ie = (b.field("ecu.idleRpm") - b.field("ecu.rpmAvg")) * 0.001;
        const double want = std::clamp(b.field("ecu.idleInt") + 0.5 * (ie - 0.0002 * b.field("ecu.rpmRate")), 0.0, 1.0);
        worst = std::max(worst, std::fabs(b.field("ecu.bypass") - want));
        asked = std::max(asked, ie);
    });
    CHECK(asked > 0.08);
    CHECK(worst < 1.0e-3);
}

// The second hand of the idle's loop goes by the longest wait between firings: whole on an eight, a tenth on a big twin, which
// more would set hunting (docs/handoffs/h2.md, 13b)
TEST_CASE("the idle valve's second hand is whole on an eight and a tenth on a big twin", "[core][engine][idle]")
{
    struct Hand { const char* build; double share; };
    for (const Hand& h : {Hand{"engines/ref-12-v8-cross", 1.0}, Hand{"engines/twin-180", 0.1}})
    {
        INFO(h.build);
        Bench b(h.build);
        std::string error;
        for (const tee::HeldValue& v : tee::warmEngine())
            b.player().instance().write(b.player().schema(), v.path, v.value, error);
        b.start(8.0);
        REQUIRE(b.player().setSpec("engine.idleTrim", 200.0, error));       // (its idle asked 200 higher: under it by so much)
        double most = 0.0, worst = 0.0;
        b.play(0.3, [&] {
            const double ie = (b.field("ecu.idleRpm") - b.field("ecu.rpmAvg")) * 0.001;
            const double iep = ie - 0.0002 * b.field("ecu.rpmRate");
            const double catching = 0.6 * std::max(iep - 0.3e-3 * b.field("ecu.idleRpm"), 0.0);
            const double second = b.field("ecu.bypass") - b.field("ecu.idleInt") - 0.125 * iep - catching;
            if (iep > 0.12)
            {
                most = std::max(most, iep);
                worst = std::max(worst, std::fabs(second - 0.375 * h.share * (iep - 0.08)));
            }
        });
        CHECK(most > 0.15);
        CHECK(worst < 1.0e-3);
    }
}

// The starter let go for good at 550 rpm, which a light twin's first compression, unfuelled, gives it by springing back; the next one
// stopped it: from half the rests over a cycle here it died 0.1 s after "running", and a key flicked for 0.2 s left a bike's V-twin dead
TEST_CASE("a small twin starts from wherever its crank rests", "[core][engine][idle]")
{
    Bench b("engines/ref-01-twin-360");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 0;           // (the bench: driving, in neutral, it starts)
    b.start(8.0);
    int dead = 0;
    for (double rest = 0.0; rest < 720.0; rest += 60.0)
    {
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        b.play(4.0);
        b.write("crank.theta", rest);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(1.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(2.0);
        const double rpm = b.field("ecu.rpmAvg");
        std::printf("ref-01-twin-360 started from rest at %3.0f degrees: %4.0f rpm\n", rest, rpm);
        dead += rpm < 600.0;
    }
    CHECK(dead == 0);
}

// A two-stroke too: a kart warm on the bench, stopped and started again, sprang to 640 rpm on a charge that never burnt, was taken as
// running, and stood dead, 14 times of 16 (HEAT)
TEST_CASE("a warm kart two-stroke starts a second time", "[core][engine][idle]")
{
    Bench b("engines/two-stroke-kart");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 0;
    b.start(2.4);
    int dead = 0;
    for (const double ran : {0.0, 0.3, 0.7, 1.1})
    {
        if (dead != 0)
            break;
        b.play(ran);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        b.play(3.0);
        b.start(1.5);
        const double rpm = b.field("ecu.rpmAvg");
        std::printf("two-stroke-kart started again: %4.0f rpm\n", rpm);
        dead += rpm < 600.0;
    }
    CHECK(dead == 0);
}

// It helps only there: under 550 rpm, for the half second, on the reference's ECU, with nothing holding the engine
TEST_CASE("the starter helps again only a light start on its own", "[core][engine][idle]")
{
    enum { Bay, First, Neutral };                       // the bench; driving, first gear; driving, neutral
    // the share of a time `from` to `to` s after it is taken as running that the starter is on, the crank held at `rpm` (0: left alone)
    const auto helps = [](const char* build, double rpm, double from, double to, int way, bool starter = true, bool diesel = false) {
        Bench b(build);
        std::string error;
        REQUIRE(b.player().setSpec("ecu.starter", starter ? 1.0 : 0.0, error));
        REQUIRE(b.player().setSpec("fuel.kind", diesel ? 1.0 : 0.0, error));
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = way != Bay ? 1 : 0;
        b.ctl().clutch = way == First ? 1.0f : 0.0f;
        b.ctl().lever = way == First ? 1 : 0;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        REQUIRE(b.tel("engine.state") == 2.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.ctl().clutch = 0.0f;
        int on = 0, n = 0;
        for (double t = 0.0; t < to; t += double(Bench::kBlock) / Bench::kRate)
        {
            if (rpm > 0.0)
                b.write("crank.omega", rpm * 3.14159265358979 / 30.0);
            b.play(double(Bench::kBlock) / Bench::kRate);
            if (t < from)
                continue;
            on += b.field("ecu.starterOn") != 0.0;
            ++n;
        }
        CHECK(b.tel("car.gear") == (way == First ? 1.0 : 0.0));
        return double(on) / n;
    };
    CHECK(helps("engines/ref-01-twin-360", 350.0, 0.1, 0.4, Bay) > 0.6);          // (0.82: the crank springs over 550 between two writes)
    CHECK(helps("engines/ref-01-twin-360", 200.0, 0.1, 0.4, Neutral) > 0.6);        // (under its stall speed: its clock waits, or half warm it was taken
                                                                                    // for stalled 0.08 s into the help, N3)
    CHECK(helps("engines/ref-01-twin-360", 900.0, 0.1, 0.4, Bay) == 0.0);
    CHECK(helps("engines/ref-01-twin-360", 350.0, 0.6, 0.9, Bay) == 0.0);
    for (const char* build : {"engines/ref-12-v8-cross", "engines/inline-8"})
        CHECK(helps(build, 0.0, 0.0, 0.5, First) == 0.0);            // (first gear, the clutch dropped at the catch: it drove the car, VER-F)
    CHECK(helps("archetypes/kei-660-triple-turbo", 350.0, 0.1, 0.4, Bay) == 0.0); // (the Maps ECU)
    CHECK(helps("engines/two-stroke-road-twin", 350.0, 0.1, 0.4, Bay) > 0.6);
    CHECK(helps("v8", 350.0, 0.1, 0.4, Bay) == 0.0);                              // (a reference layout)
    CHECK(helps("engines/ref-01-twin-360", 350.0, 0.1, 0.4, Bay, false) == 0.0); // (the starter's dial off)
    CHECK(helps("engines/ref-01-twin-360", 350.0, 0.1, 0.4, Bay, true, true) == 0.0); // (a diesel)
}

// The stall's clock waits for the help and no longer: driving, an engine dragged under its stall speed is taken as stopped once the
// half second is over; one that gets no help, at once
TEST_CASE("an engine dragged under its stall speed on the road is taken as stopped", "[core][engine][idle]")
{
    for (const auto& [build, by] : {std::pair<const char*, double>{"engines/ref-01-twin-360", 0.75}, {"archetypes/kei-660-triple-turbo", 0.25}})
    {
        INFO(build);
        Bench b(build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = 1;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        REQUIRE(b.tel("engine.state") == 2.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        double t = 0.0;
        while (t < 2.0 && b.tel("engine.state") == 2.0)
        {
            b.write("crank.omega", 150.0 * 3.14159265358979 / 30.0);
            b.play(double(Bench::kBlock) / Bench::kRate);
            t += double(Bench::kBlock) / Bench::kRate;
        }
        std::printf("%s held at 150 rpm, driving: taken as stopped %.2f s after its catch\n", build, t);
        CHECK(t < by);
    }
}

// The engine tells the starter's voice what is the key's: only then does its solenoid go home
TEST_CASE("the starter's solenoid goes home by the key, not by the ECU's help", "[core][engine][idle]")
{
    Bench b("engines/ref-01-twin-360");
    std::string error;
    REQUIRE(b.player().setSpec("voices.model", 1.0, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.ctl().mode = 0;
    b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
    b.play(0.03);
    CHECK(b.tel("engine.state") == 1.0);
    CHECK(b.field("ex.vo.start.struck") == 1.0);
    for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
        b.play(double(Bench::kBlock) / Bench::kRate);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
    int helped = 0, home = 0;
    for (int i = 0; i < 30; ++i)
    {
        b.write("crank.omega", (i < 5 ? 900.0 : 300.0) * 3.14159265358979 / 30.0);     // (it lets go, then helps)
        b.play(double(Bench::kBlock) / Bench::kRate);
        if (i < 5)
            continue;
        helped += b.field("ecu.starterOn") != 0.0;
        home += b.field("ex.vo.start.struck") != 0.0;
    }
    CHECK(helped > 10);
    CHECK(home == 0);
}

// And from a key flicked while it runs down: it is taken as running at once, so the half second is counted from there
TEST_CASE("a key flicked for a fifth of a second does not stop a small twin", "[core][engine][idle]")
{
    for (const char* build : {"engines/bike-twin-270", "engines/bike-vtwin-45"})
    {
        Bench b(build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = 0;
        b.start(5.0);
        int dead = 0;
        for (int n = 0; n < 12; ++n)
        {
            b.play(2.0 + 0.0317 * n);
            b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
            b.play(0.2);
            b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
            b.play(1.0);
            b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
            b.play(1.5);
            if (b.field("ecu.rpmAvg") > 500.0)
                continue;
            ++dead;
            b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;     // (a second press, for the rows after it)
            b.play(1.0);
            b.start(3.0);
        }
        std::printf("%s: a key flicked for 0.2 s twelve times: %d dead\n", build, dead);
        CHECK(dead == 0);
    }
}

// A clutch let up in first bogs an engine just started: the clutch's sag, not a failed start. Helped as one, the kei went to 1565 rpm
// over an idle of 850 and stood 200 over it for 6.8 s, put down as it bogged or after (VER-F)
TEST_CASE("a clutch let up in first just after a start and put down again does not send the engine up", "[core][engine][idle]")
{
    for (const double down : {1.4, 2.3})
    {
        Bench b("archetypes/kei-660-triple-turbo");
        std::string error;
        REQUIRE(b.player().setSpec("env.temperature", 288.15, error));
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = 1;
        b.ctl().clutch = 1.0f;
        b.ctl().lever = 1;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        double t = 0.0, over = 0.0, most = 0.0;
        for (int i = 0; i < int(9.0 * Bench::kRate / Bench::kBlock); ++i)
        {
            b.ctl().clutch = t >= down ? 1.0f : float(std::clamp(1.0 - (t - 0.7), 0.0, 1.0));
            b.play(double(Bench::kBlock) / Bench::kRate);
            t += double(Bench::kBlock) / Bench::kRate;
            const double rpm = b.field("ecu.rpmAvg");
            if (t > down)
                most = std::max(most, rpm);
            over += rpm > b.field("ecu.idleRpm") + 200.0 ? double(Bench::kBlock) / Bench::kRate : 0.0;
        }
        std::printf("kei-660-triple-turbo in first, the clutch up at 0.7 s and down at %.1f: %4.0f at the most of %4.0f, %.1f s over 200\n", down, most, b.field("ecu.idleRpm"), over);
        CHECK(over < 3.5);
    }
}

// A build opened over another that stood cranked on the other's air (VER3); a small edit's engine is the same one
TEST_CASE("another engine opened at a stand has not learned the first one's idle air, a small edit's has", "[core][engine][idle]")
{
    Bench b("archetypes/big-block-74-pushrod-v8");
    std::string error, warnings;
    b.start(8.0);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
    for (int i = 0; i < 1500 && b.tel("engine.state") != 0.0; ++i)
        b.play(double(Bench::kBlock) / Bench::kRate);
    b.play(3.0);
    const double learned = b.field("ecu.one.idle.learned");
    CHECK(learned > 0.05);
    REQUIRE(b.player().setSpec("env.temperature", b.field("spec.env.temperature") + 2.0, error));
    REQUIRE(b.player().setSpec("engine.bore", b.field("spec.engine.bore") + 1.0e-4, error));
    b.play(0.5);
    CHECK(b.field("ecu.one.idle.learned") == learned);
    tee::EngineBuild other;
    REQUIRE(tee::loadBuild(b.player(), std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json", other, error, warnings));
    tee::applyBuild(b.player(), other);
    b.play(0.5);
    CHECK(b.field("ecu.one.idle.learned") == 0.0);
}

// A fault makes the ECU afresh, and what the engine last idled on with it: a bake's rig, cranked again after one, starts as at first
TEST_CASE("a fault takes the idle air the engine learned", "[core][engine][idle]")
{
    Bench b("first");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
    b.start(8.0);
    CHECK(b.field("ecu.one.idle.learned") > 0.05);
    const double faults = b.field("faults");
    b.write("crank.omega", std::nan(""));
    b.play(double(Bench::kBlock) / Bench::kRate);
    CHECK(b.field("faults") > faults);
    CHECK(b.field("ecu.one.idle.learned") == 0.0);
}

// The race cam on the V6 warm: from the valve's empty integral it caught, sagged and died, 6 of 6, and the pickup's V6
TEST_CASE("a race cam put in while a warm engine stands does not stop it from starting", "[core][engine][idle]")
{
    for (const char* build : {"archetypes/v6-35-na", "archetypes/v6-35-twin-turbo-pickup"})
    {
        Bench b(build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.start(8.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        b.play(4.0);
        for (const auto& [field, value] : {std::pair<const char*, double>{"valve.inDurSeat", 310.0}, {"valve.inDur1mm", 270.0}, {"valve.inLift", 0.0152},
                                           {"valve.inCentre", 104.0}, {"valve.exDurSeat", 316.0}, {"valve.exDur1mm", 276.0}, {"valve.exLift", 0.015}, {"valve.exCentre", 108.0}})
            REQUIRE(b.player().setSpec(field, value, error));
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 300 && b.tel("engine.state") != 2.0; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        // (it sags after its catch: with the winding alone to 344 and 140 rpm)
        double least = 1.0e9;
        b.play(8.0, [&] { least = std::min(least, b.field("ecu.rpmAvg")); });
        const double asked = b.field("ecu.idleRpm"), last = b.field("ecu.rpmAvg");
        std::printf("%s, a race cam put in at a stand: least %4.0f, after 8 s %4.0f of %4.0f\n", build, least, last, asked);
        CHECK(least > 250.0);
        CHECK(last > 0.7 * asked);
    }
}

// Kept over a stand, a wound integral started the engine high
TEST_CASE("at a stand the idle valve's integral goes back to its start's value", "[core][engine][idle]")
{
    struct Stood { const char* build; const char* field; double value; };
    for (const Stood& s : {Stood{"first", "ecu.one.idle.integral", 0.0}, Stood{"engines/twin-180", "ecu.idleInt", 0.15}})
    {
        INFO(s.build);
        Bench b(s.build);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.start(4.0);
        b.write(s.field, 0.6);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
        for (int i = 0; i < 1500 && b.tel("engine.state") != 0.0; ++i)
            b.play(double(Bench::kBlock) / Bench::kRate);
        b.play(0.1);
        CHECK(std::fabs(b.field(s.field) - s.value) < 1.0e-6);
    }
}
