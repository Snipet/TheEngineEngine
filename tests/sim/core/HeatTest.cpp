// tests/sim/core/HeatTest.cpp: the coolant (sim/core/heat.fm): on the module alone, each of its published figures; on the
// whole engine, that it is given its own walls' and ports' heat and that a car at full pedal is held near its thermostat.
#include "Core.h"
#include "Engine.h"

#include <catch2/catch_approx.hpp>

#include <cmath>
#include <cstdio>

using namespace tee::test::core;
using Catch::Approx;

namespace
{
    constexpr double kAmbF = 58.997;   // 288.15 K: 300 + (F - 80.33) / 1.8
    constexpr double kAmbK = 288.15;

    struct HeatRig
    {
        Rig rig;
        HeatRig()
        {
            rig.method<void(void*)>("heatSetup")(rig.data());
            rig.set("ht.fanGate", 1);
            rig.set("ht.ambSm", kAmbF);
            rig.set("ht.tAmb", kAmbK);
        }
        void run(double seconds, double litres, double burnW = 0.0, double fricW = 0.0)
        {
            rig.method<void(void*, float, float, float, float, float)>("heatRun")(rig.data(), float(seconds), float(litres * 1e-3),
                                                                                 float(kAmbF), float(burnW), float(fricW));
        }
        double cool() const { return rig.get("ht.tCool"); }
    };
} // namespace

TEST_CASE("the coolant: the block and its coolant hold 22 kJ/K a litre, and take the walls', the ports' and the rubbing's heat", "[core][heat]")
{
    // (the thermostat shut: the slope is the heat over the capacity. The burn's own heat, the reference's, is not counted.
    // 22: heat.fm's masses, [B] and [M])
    for (double litres : {1.0, 2.0, 3.5})
    {
        HeatRig h;
        h.rig.set("ht.tCool", kAmbK);
        h.rig.set("ht.wallW", 20000.0);
        h.rig.set("ht.portW", 8000.0);
        h.run(20.0, litres, 90000.0, 5000.0);
        const double c = 22000.0 * std::pow(litres, 0.9), rise = h.cool() - kAmbK;
        std::printf("%.1f L: 31 kW for 20 s, %.2f K, the capacity's %.2f\n", litres, rise, 31000.0 * 20.0 / c);
        CHECK(rise == Approx(31000.0 * 20.0 / c).epsilon(0.02));
    }
}

TEST_CASE("the coolant: the radiator holds the rated power's heat at 20 m/s near the thermostat; a standing fan passes half", "[core][heat]")
{
    // (what it passes with the thermostat wide open, read as the heat that holds the coolant there: 0.6 of the rated power
    // over 58 K at 20 m/s and in a test cell, 0.53 of it from the fan at its full speed, hardly any in still air: [F])
    const double rated = 200000.0, litres = 2.0, ua = 0.6 * rated / 58.0;
    const auto passes = [&](double speed, double fanHz, int cell) {
        HeatRig h;
        h.rig.set("ht.ratedW", rated);
        h.rig.set("ht.roadSpeed", speed);
        h.rig.set("ht.fanHz", fanHz);
        h.rig.set("ht.cell", cell);
        h.rig.set("ht.tCool", 390.0);
        h.run(0.5, litres);
        const double c = 22000.0 * std::pow(litres, 0.9);
        return c * (390.0 - h.cool()) / 0.5 / (0.5 * (390.0 + h.cool()) - kAmbK) - 10.0 * std::pow(litres, 0.7);   // W/K
    };
    const double road = passes(20.0, 0.0, 0), fast = passes(60.0, 0.0, 0), half = passes(10.0, 0.0, 0), fan = passes(0.0, 40.0, 0),
                 cell = passes(0.0, 0.0, 1), still = passes(0.0, 0.0, 0);
    std::printf("W/K: 20 m/s %.0f (asked %.0f), 60 m/s %.0f, 10 m/s %.0f, the fan %.0f, a cell %.0f, still air %.0f\n", road, ua, fast,
                half, fan, cell, still);
    CHECK(road == Approx(ua).epsilon(0.05));
    CHECK(fast == Approx(road).epsilon(0.01));
    CHECK(cell == Approx(road).epsilon(0.01));
    CHECK(half / road == Approx(0.51).epsilon(0.05));
    CHECK(fan / road == Approx(0.54).epsilon(0.05));
    CHECK(still / road == Approx(0.02).margin(0.01));
    // and the heat it is sized for, at 20 m/s: held within the thermostat's range
    HeatRig h;
    h.rig.set("ht.ratedW", rated);
    h.rig.set("ht.roadSpeed", 20.0);
    h.rig.set("ht.wallW", 0.6 * rated);
    h.rig.set("ht.tCool", 368.0);
    h.run(60.0, litres);
    std::printf("0.6 of %.0f kW at 20 m/s: %.2f K\n", rated / 1000.0, h.cool());
    CHECK(h.cool() > 363.0);
    CHECK(h.cool() < 375.0);
}

TEST_CASE("the coolant: under the reference's walls nothing new is read, to the bit", "[core][heat]")
{
    double end[2] = {0, 0}, oil[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
    {
        HeatRig h;
        h.rig.set("ht.fanGate", 0);
        h.rig.set("ht.tCool", 350.0);
        if (k == 1)
        {
            h.rig.set("ht.wallW", 5.0e5);
            h.rig.set("ht.portW", 1.0e5);
            h.rig.set("ht.ratedW", 9.0e5);
            h.rig.set("ht.cell", 1);
            h.rig.set("ht.roadSpeed", 40.0);
        }
        h.run(20.0, 2.0, 100000.0, 5000.0);
        end[k] = h.cool();
        oil[k] = h.rig.get("ht.tOil");
    }
    CHECK(end[0] > 363.0);   // (its thermostat has opened)
    CHECK(end[1] == end[0]);
    CHECK(oil[1] == oil[0]);
}

TEST_CASE("the coolant is given what the engine's own walls and ports give: 0.45 to 0.75 of the brake power at full load", "[core][engine][heat]")
{
    // (the default engine on the dyno at 5000 rpm, full pedal, the coolant cold enough that its thermostat stays shut: its
    // slope times its capacity against the walls', the ports' and 0.6 of the friction, summed here block by block. The
    // published range: heat.fm's [F], 0.55 to 0.9 without a turbo, and [D], 0.33 to 0.45 with one)
    Bench b("archetypes/turbo-four-20-gdi");
    b.start();
    b.ctl().mode = 2;
    b.ctl().dynoSpeed = 523.6f;
    b.ctl().throttle = 1.0f;
    b.play(4.0);
    b.write("heat.tCool", 320.0); b.write("heat.tOil", 378.0); b.write("heat.tSurf", 455.0);
    b.play(0.1);
    const double c = 22000.0 * std::pow(1.9843, 0.9), t0 = b.field("heat.tCool");
    double walls = 0, port = 0, fric = 0, brake = 0, t = 0;
    b.play(4.0, [&] {
        double q = 0;
        for (int i = 0; i < 4; ++i)
        {
            const std::string k = "cyl[" + std::to_string(i) + "].";
            q += b.field(k + "hA") * (b.field(k + "t") - b.field(k + "tw"));
        }
        const double d = 512.0 / 48000.0;
        walls += q * d;
        port += b.tel("exhaust.portCoolantHeat") * d;
        fric += b.tel("engine.fmep") * 1.9843e-3 * b.tel("engine.speed") / 12.566371 * d;
        brake += b.tel("engine.power") * d;
        t += d;
    });
    const double in = c * (b.field("heat.tCool") - t0), own = walls + port + 0.6 * fric;
    std::printf("the coolant took %.1f kW; walls %.1f, ports %.1f, friction %.1f; brake %.1f: %.2f of it\n", in / t / 1e3, walls / t / 1e3,
                port / t / 1e3, fric / t / 1e3, brake / t / 1e3, in / brake);
    CHECK(in == Approx(own).epsilon(0.06));
    CHECK(port > 0.1 * walls);
    CHECK(in / brake > 0.45);
    CHECK(in / brake < 0.75);
}

TEST_CASE("a car at full pedal holds its coolant near the thermostat; on the dyno the cell does", "[core][engine][heat]")
{
    // (the V6 pickup from the application's warm start, 288.15 K air. Before 24 Dec it was at 383 K after 7 s and at the
    // 420 K stop after 13, in its car and on the dyno alike. The thermostat's range is 363 to 375 K)
    for (int mode : {1, 2})
    {
        Bench b("archetypes/v6-35-twin-turbo-pickup");
        b.write("heat.tCool", 368.0); b.write("heat.tOil", 378.0); b.write("heat.tSurf", 455.0); b.write("heat.warm", 1.0); b.write("heat.warmS", 1.0);
        b.ctl().mode = mode;
        b.ctl().dynoSpeed = 523.6f;
        b.start(1.0);
        b.ctl().lever = mode == 1 ? 1 : 0;
        b.ctl().throttle = 1.0f;
        double top = 0;
        b.play(16.0, [&] { top = std::max(top, b.field("heat.tCool")); });
        std::printf("%s: the coolant at most %.1f K, %.1f at the end, at %.0f m/s, the fan %.0f turns/s\n", mode == 1 ? "in its car" : "on the dyno", top,
                    b.field("heat.tCool"), b.tel("car.speed"), b.field("heat.fanHz"));
        CHECK(top < 376.0);
        CHECK(b.field("heat.tCool") > 363.0);
        if (mode == 2)
            CHECK(b.field("heat.cell") == 1.0);
    }
}

TEST_CASE("the reference car's radiator has the road's air", "[core][engine][heat]")
{
    // (card D, 24 Dec: Engine gave the road's speed to the vehicle model's cars alone)
    // (coasting in neutral from 20 m/s, written)
    Bench b("archetypes/v6-35-na", {{"car.model", 0.0}});
    b.ctl().mode = 1;
    b.start(1.0);
    b.write("car.v", 20.0);
    b.play(0.2);
    std::printf("the reference car at %.1f m/s, its radiator's air at %.1f\n", b.tel("car.speed"), b.field("heat.roadSpeed"));
    CHECK(b.tel("car.speed") > 15.0);
    CHECK(b.field("heat.roadSpeed") == Approx(b.tel("car.speed")).epsilon(0.02));
}

TEST_CASE("a two-stroke's cylinders warm its coolant", "[core][engine][heat]")
{
    // (its cylinders are its own (core/twostroke), and under the physical walls their heat is what the coolant takes: against
    // each one's books, kept every sample, of the heat its walls took. So this is also how near the sum read every 16
    // samples comes)
    Bench b("engines/two-stroke-road-twin", {{"engine.wallHeat", 1}});
    b.start();
    b.ctl().throttle = 0.5f;
    b.play(1.0);
    b.write("heat.tCool", 320.0);
    const auto books = [&] { return b.field("two.cy[0].eWall") + b.field("two.cy[1].eWall"); };
    b.play(0.1);
    const double litres = b.field("vTotal") * 1e3, c = 22000.0 * std::pow(litres, 0.9), t0 = b.field("heat.tCool"), e0 = books();
    double fric = 0, air = 0;
    b.play(4.0, [&] {
        const double d = 512.0 / 48000.0;
        fric += b.tel("engine.fmep") * litres * 1e-3 * b.tel("engine.speed") / 12.566371 * d;   // (tel: 4 pi times the torque, over the displacement)
        air += 10.0 * std::pow(litres, 0.7) * (b.field("heat.tCool") - 288.15) * d;
    });
    const double walls = books() - e0, in = c * (b.field("heat.tCool") - t0) + air;
    std::printf("two-stroke, %.3f L: the walls' books %.0f J, 0.6 of the friction %.0f; the coolant took %.0f, %.2f K to %.2f\n", litres, walls,
                0.6 * fric, in, t0, b.field("heat.tCool"));
    CHECK(walls > 0.0);
    CHECK(in == Approx(walls + 0.6 * fric).epsilon(0.03));
}
