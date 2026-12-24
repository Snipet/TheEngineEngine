// tests/sim/diesel/InjectionTest.cpp: card D2: injection as a tuner's thing (card H's fields under fuel.model 1:
// timing, pilot, rail; over-fuelling) on the truck six at full load on the engine dyno, 300 K, 101325 Pa: the rate of
// pressure rise and the combustion noise, the torque and the smoke.
#include "Diesel.h"

#include <cstdio>

using d2::Engine;

namespace
{
    struct Point
    {
        double rise, hf, torque, smoke;
    };

    Point fullLoad(double rpm, double pilot, double soiAdd, double overFuel = 0.0, double afc = 0.8)
    {
        Engine e("truck-15l-six");
        e.spec("ecu.governor", 2);
        e.spec("fuel.model", 1);
        e.spec("fuel.grade", 6);
        e.spec("fuel.pilot", pilot);
        e.spec("fuel.soiAdd", soiAdd);
        e.spec("fuel.overFuel", overFuel);
        e.spec("ecu.afc", afc);
        // (the truck's torque ceiling off: these test the injection, and a tune that over-fuels lifts the ECU's torque
        // limit with it, as diesel-pickup-tuned states none)
        e.spec("ecu.torqueMax", 0.0);
        e.spec("ecu.powerMax", 0.0);
        e.start();
        e.dyno(rpm, 1.0f);
        REQUIRE(e.run(3.5));
        Point p{};
        p.rise = e.mean("ecu.riseRate", 1.0);
        p.hf = e.tel("ecu.pressureHf");
        p.torque = e.mean("engine.torque", 1.0);
        p.smoke = e.tel("ecu.smoke");
        std::printf("%.0f rpm, pilot %.2f, timing %+.0f, over-fuel %.2f, limiter %.2f: rise %.2f bar/deg, noise %.0f Pa, %.0f N m, "
                    "smoke %.2f FSN, boost %.0f kPa\n",
                    rpm, pilot, soiAdd, overFuel, afc, p.rise / 1e5, p.hf, p.torque, p.smoke, e.tel("boost.pressure") / 1000.0);
        return p;
    }
    // The combustion noise held warm (Warm.h) and settled: its mean over 2 s after `settle`
    double warmNoise(double rpm, float pedal, double soiAdd, double settle)
    {
        Engine e("truck-15l-six");
        e.spec("ecu.governor", 2);
        e.spec("fuel.model", 1);
        e.spec("fuel.grade", 6);
        e.spec("fuel.pilot", 0.0);
        e.spec("fuel.soiAdd", soiAdd);
        e.spec("fuel.overFuel", 0.0);
        e.spec("ecu.afc", 0.8);
        e.spec("ecu.torqueMax", 0.0);
        e.spec("ecu.powerMax", 0.0);
        e.start();
        e.dyno(rpm, pedal);
        const int first = static_cast<int>(settle * 10.0 + 0.5);
        double sum = 0.0;
        for (int i = 0; i < first + 20; ++i)
        {
            e.holdWarm();
            if (i < first)
                REQUIRE(e.run(0.1));
            else
                sum += e.mean("ecu.pressureHf", 0.1);
        }
        return sum / 20.0;
    }
} // namespace

TEST_CASE("diesel injection: a pilot and later timing lower the rate of pressure rise and the combustion noise",
          "[diesel][injection]")
{
    // Published: a direct-injection diesel's most rate of pressure rise is some 3 to 10 bar a degree without a pilot;
    // a pilot of a few per cent roughly halves it (Heywood ch. 10; common-rail makers' heat-release curves); retarded
    // injection lowers it too (shorter delay into hotter air, the burn after the top)
    const Point base = fullLoad(1200.0, 0.0, 0.0);
    const Point pilot = fullLoad(1200.0, 0.04, 0.0);
    const Point late = fullLoad(1200.0, 0.0, -6.0);
    CHECK(pilot.rise < 0.8 * base.rise);
    CHECK(late.rise < 0.9 * base.rise);
    CHECK(pilot.hf < base.hf);
    CHECK(base.rise > 1.0e5);
    // Later timing and the noise. It falls where some of the fuel still burns premixed: a shorter delay leaves less of it
    // (docs/handoffs/diesel-noise.md; the shape is Payri et al.'s, Oil & Gas Science and Technology 61 (2006), 247-258: a
    // truck-size single at part load). So it is asked at 1500 rpm and 0.4 of the pedal, where the premixed share goes from
    // 0.31 to 0.19 with the injection 6 degrees later. (313 to 205 Pa, 24 Dec; copies with the air nudged scatter by 3)
    const double part = warmNoise(1500.0, 0.4f, 0.0, 6.0), partLater = warmNoise(1500.0, 0.4f, -6.0, 6.0);
    std::printf("warm and settled, 1500 rpm, 0.4 pedal: noise %.1f Pa at the timing, %.1f with it 6 degrees later\n", part, partLater);
    CHECK(partLater < 0.8 * part);
    // At full load, 1200 rpm, in this case's 300 K air it is a CENSUS, printed and not judged: the premixed share stands on
    // its floor (0.05, combustion.fm) at the timing already, so there is none left to lose and the noise stays (in 288 K
    // air, off the floor, it falls: 173 to 132 Pa). A part of what is left there is the exhaust valve's flow, not the burn
    const double on = warmNoise(1200.0, 1.0f, 0.0, 10.0), later = warmNoise(1200.0, 1.0f, -6.0, 10.0);
    std::printf("CENSUS, warm and settled, 1200 rpm, full load: noise %.1f Pa at the timing, %.1f with it 6 degrees later\n", on, later);
    CHECK(on > 0.0);
    CHECK(later > 0.0);
}

TEST_CASE("diesel injection: more fuel, more torque and more smoke; the smoke limiter caps it", "[diesel][injection]")
{
    const Point stock = fullLoad(1400.0, 0.0, 0.0, 0.0, 0.8);
    const Point tuned = fullLoad(1400.0, 0.0, 0.0, 0.3, 0.0);
    CHECK(tuned.torque > 1.05 * stock.torque);
    CHECK(tuned.smoke > stock.smoke + 0.5);
}
