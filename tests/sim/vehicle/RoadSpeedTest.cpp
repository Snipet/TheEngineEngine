// RoadSpeedTest.cpp: the reference's car (car.model 0) moves by the force on it at any speed. Its speed and its wheels'
// were floats stepped every sample (car.fm), and at a motorway's speed a float's step is larger than a sample's
// change: at 73 m/s the step is 7.6e-6 m/s and 1,000 N on 4,048 kg adds 2.6e-6 in 1/96,000 s, under half a step, so
// it added nothing (FP's road case, 24 Dec: the v8 flat out in sixth at 250 to 325 km/h moved 0.000 m/s in 4 s;
// coasting, it moved in fixed amounts). Both are doubles now, as the vehicle model's and the bike's already were.
// Card D, the vehicle's owner.
#include "sim/core/Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace
{
    using tee::test::core::Bench;

    // The v8 (the reference's car, 4,048 kg) started in DRIVE, in neutral, the pedals off
    void startedInNeutral(Bench& b)
    {
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.ctl().throttle = 0.0f;
        b.ctl().clutch = 0.0f;
        b.ctl().brake = 0.0f;
        b.start(1.0);
    }

    // The speed after `seconds` of coasting from v0 by m_eff dv/dt = -(0.6 cdA v |v| + roll), m_eff the car and its
    // wheels' inertia at the road (jW / r^2), in doubles by RK4 at 1 ms
    double coasted(double v0, double seconds, double mass, double jW, double r, double cdA, double roll)
    {
        const double m = mass + jW / (r * r);
        auto a = [&](double v) { return -(0.6 * cdA * v * std::fabs(v) + (v > 0.0 ? roll : 0.0)) / m; };
        double v = v0;
        const double h = 1.0e-3;
        for (double t = 0.0; t < seconds - 0.5 * h; t += h)
        {
            const double k1 = a(v), k2 = a(v + 0.5 * h * k1), k3 = a(v + 0.5 * h * k2), k4 = a(v + h * k3);
            v += h / 6.0 * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
        }
        return v;
    }
}

TEST_CASE("road: the reference's car coasting at 250 and 300 km/h slows as its drag and rolling say, within 2 %", "[vehicle][road]")
{
    for (const double kmh : {250.0, 300.0})
    {
        DYNAMIC_SECTION(kmh << " km/h")
        {
            Bench b("v8", true);
            startedInNeutral(b);
            const double r = b.field("car.radius");
            const double v0 = kmh / 3.6;
            b.write("car.v", v0);
            b.write("car.wW", v0 / r);
            b.play(4.0);
            const double got = b.field("car.v") - v0;
            const double want = coasted(v0, 4.0, b.field("car.mass"), b.field("car.jW"), r, b.field("car.cdA"), b.field("car.roll")) - v0;
            std::printf("road: coasting from %.0f km/h for 4 s: %+.4f m/s, the drag and rolling say %+.4f\n", kmh, got, want);
            INFO(kmh << " km/h: moved " << got << " m/s in 4 s; the drag and rolling say " << want);
            CHECK(std::fabs(got - want) < 0.02 * std::fabs(want));
        }
    }
}

// The v8 flat out from rest, the paddles up at 95 % of the redline, until its speed settles: where its power meets its
// drag, and a person's figures on the way (100 to 200 km/h, the standing kilometre). Nightly: eight simulated minutes
// (a 4-tonne car closes on its top slowly: 313 km/h at 240 s and still climbing). FP reckons 321 km/h where power meets drag in sixth (the chart's figure); before the mend the car crept to
// 275 km/h in 319 s and stuck there in the rounding.
TEST_CASE("road: the reference's car flat out from rest settles where its power meets its drag", "[vehicle][road][nightly]")
{
    Bench b("v8", true);
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    const double dt = 512.0 / 48000.0;
    double t = 0.0, x = 0.0, lastShift = -1.0, t100 = -1.0, t200 = -1.0, tKm = -1.0;
    std::vector<double> kmh;     // a block each
    b.ctl().shiftUp += 1;        // first
    b.ctl().throttle = 1.0f;
    lastShift = 0.0;
    const double most = 480.0;
    std::vector<double> at10(40, -1.0);     // the time at each 10 km/h
    bool settled = false;
    b.play(most, [&] {
        t += dt;
        const double v = b.tel("car.speed");
        x += v * dt;
        kmh.push_back(v * 3.6);
        for (int k = 1; k < 40; ++k)
            if (at10[std::size_t(k)] < 0.0 && v * 3.6 >= 10.0 * k)
                at10[std::size_t(k)] = t;
        if (t100 < 0.0 && v * 3.6 >= 100.0)
            t100 = t;
        if (t200 < 0.0 && v * 3.6 >= 200.0)
            t200 = t;
        if (tKm < 0.0 && x >= 1000.0)
            tKm = t;
        if (b.tel("engine.speed") > 0.95 * red && b.tel("car.gear") < 6.0 && t - lastShift > 0.6)
        {
            b.ctl().shiftUp += 1;
            lastShift = t;
        }
    });
    // settled: under 0.5 km/h of change over the last 10 s; the top, the mean of the last second
    const std::size_t per = std::size_t(1.0 / dt + 0.5), n = kmh.size();
    double top = 0.0;
    for (std::size_t i = n - per; i < n; ++i)
        top += kmh[i] / double(per);
    const double tenAgo = kmh[n - 10 * per];
    settled = std::fabs(top - tenAgo) < 0.5;
    std::printf("road: v8 flat out: 100 km/h at %.2f s, 200 at %.2f s (100 to 200 in %.2f s), the kilometre at %.2f s; "
                "%.1f km/h at %.0f s, %.1f ten seconds before\n", t100, t200, t200 - t100, tKm, top, t, tenAgo);
    for (int s = 10; s <= int(most); s += 10)
        std::printf("road: v8 flat out at %d s: %.1f km/h\n", s, kmh[std::min(n - 1, std::size_t(s) * per)]);
    for (int k = 1; k < 40; ++k)
        if (at10[std::size_t(k)] >= 0.0)
            std::printf("road: v8 flat out reaches %d km/h at %.2f s\n", 10 * k, at10[std::size_t(k)]);
    INFO("settled at " << top << " km/h (" << tenAgo << " ten seconds before)");
    CHECK(settled);
    CHECK(top > 310.0);
    CHECK(top < 330.0);
}
