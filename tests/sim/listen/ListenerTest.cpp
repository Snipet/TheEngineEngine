// ListenerTest.cpp: package L's listener on its rig (rig.fm): Doppler at a pass, the ground's comb, the level with
// distance, the reference's five views as presets of the new model, the other cameras' balance, no click at a change.
#include "Rig.h"

#include <catch2/catch_approx.hpp>

#include <complex>
#include <cstdio>

using namespace tee::test::listen;

namespace
{
    constexpr double kC = 343.2;    // Scene's speed of sound

    // DISTANCE's dial for r metres (0.5 m e^(4.094 d))
    double dialFor(double r) { return std::log(r / 0.5) / 4.0943446; }

    // The frequency of x[from, to) by its upward zero crossings, interpolated
    double frequency(const std::vector<float>& x, std::size_t from, std::size_t to)
    {
        double first = -1.0;
        double last = -1.0;
        int cycles = -1;
        for (std::size_t i = from + 1; i < to; ++i)
        {
            if (x[i - 1] < 0.0f && x[i] >= 0.0f)
            {
                const double t = double(i - 1) + double(-x[i - 1]) / double(x[i] - x[i - 1]);
                if (first < 0.0)
                    first = t;
                last = t;
                ++cycles;
            }
        }
        return cycles > 0 ? double(cycles) * kRate / (last - first) : 0.0;
    }

    // |H(f)| of an impulse response, by its DFT at f
    double magnitude(const std::vector<float>& h, double f)
    {
        std::complex<double> s(0.0, 0.0);
        for (std::size_t n = 0; n < h.size(); ++n)
            s += double(h[n]) * std::polar(1.0, -2.0 * kPi * f * double(n) / kRate);
        return std::abs(s);
    }
}

TEST_CASE("Doppler: a pass by trackside bends the pitch as the formula says", "[listen]")
{
    Rig rig;
    const double v = 30.0;
    const double f0 = 1000.0;
    const double r = 4.0;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 5);
    rig.set("ss.ground", 2);
    rig.set("distance", dialFor(r));
    rig.set("ln.sc.windOff", 1);
    rig.set("driven", 1);
    rig.set("carSpeed", v);
    rig.set("src", kTailL);
    rig.set("sig", 1);
    rig.set("freq", f0);
    rig.reset();
    // the trackside listener: 0.9 + 2 r beside the car's middle line, 1.5 m up, facing the road; its left ear 8.5 cm
    // back along the road. The left tailpipe at x = -0.55, 0.35 m up, at the rear bumper (the car's y = 0)
    const double lx = 0.9 + 2.0 * r;
    const double ex = lx + 0.55;
    const double ez = 1.5 - 0.35;
    const double chunk = 0.05;
    const int chunks = 54;
    double posPrev = 0.0;
    int checked = 0;
    double worst = 0.0;
    double lowest = 10.0;
    double highest = 0.0;
    rig.play(0.3, false);   // the first sound arrives 0.12 s after the start: past its edge
    posPrev = rig.get("st.roadPosition");
    for (int k = 0; k < chunks; ++k)
    {
        const std::size_t from = rig.left().size();
        rig.play(chunk);
        const double pos = rig.get("st.roadPosition");
        // where the left ear is from the pipe, along the road, at the chunk's middle (the car's middle is 2.2 m ahead of
        // its rear bumper; roadPosition is how far that middle is past the listener)
        const double ey = -(0.5 * (pos + posPrev) - 2.2) - 0.085;
        posPrev = pos;
        // the sound heard now left the pipe tau ago, from vt behind where it is: |D + V tau| = c tau
        const double dd = ex * ex + ey * ey + ez * ez;
        const double dv = ey * v;
        const double den = kC * kC - v * v;
        const double tau = (dv + std::sqrt(dv * dv + den * dd)) / den;
        const double ry = ey + v * tau;
        const double cosE = ry / (kC * tau);      // the car's heading against the way to the ear, at emission
        const double want = kC / (kC - v * cosE);
        const double got = frequency(rig.left(), from, rig.left().size()) / f0;
        INFO("chunk " << k << " car past the listener " << pos << " m: heard " << got << ", formula " << want);
        CHECK(got == Catch::Approx(want).epsilon(0.002));
        worst = std::max(worst, std::fabs(got / want - 1.0));
        lowest = std::min(lowest, got);
        highest = std::max(highest, got);
        ++checked;
    }
    std::printf("Doppler at 30 m/s, %.1f m beside: heard from %.4f to %.4f of the pitch (formula %.4f to %.4f), worst %.3f %%\n",
                lx, highest, lowest, kC / (kC - v), kC / (kC + v), 100.0 * worst);
    // the pass reaches the shift's extremes: the formula's limits at 30 m/s are +9.58 % and -8.04 % (c / (c -+ v)), a
    // pass 8.9 m beside over these chunks reaches +9.2 % and -7.9 % (the geometry, not noise: a sine, the same each run);
    // the bounds, +7 % and -6 %, are about three quarters of the limits, a Doppler with the speed's sign or size wrong (a half,
    // a tenth) misses them by half or more. The ratio's agreement with the formula, chunk by chunk, is the CHECK above
    CHECK(highest > 1.07);
    CHECK(lowest < 0.94);
    CHECK(checked == chunks);
}

TEST_CASE("the ground: the comb's notches sit where the geometry puts them, and move with the distance", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 2);      // SIDE: the listener 0.9 + r beside the car, 1.3 m forward of the bumper, 1.2 m up
    rig.set("ss.ground", 0);
    rig.set("ln.sc.windOff", 1);
    rig.set("src", kTailL);
    for (double r : {1.5, 4.0})
    {
        rig.set("distance", dialFor(r));
        rig.set("sig", 3);
        rig.reset();
        rig.clear();
        rig.play(0.1, false);
        rig.set("sig", 2);
        rig.play(8192.0 / kRate);
        const std::vector<float> h = rig.left();
        // the left ear (8.5 cm back along the car) by its direct path; the ground's image (the pipe 0.35 m below the
        // ground) at the ears' middle
        const double lx = 0.9 + r + 0.55;
        const double dDirect = std::sqrt(lx * lx + (1.3 - 0.085) * (1.3 - 0.085) + 0.85 * 0.85);
        const double dImage = std::sqrt(lx * lx + 1.3 * 1.3 + 1.55 * 1.55);
        const double f1 = kC / (2.0 * (dImage - dDirect));
        // the notch: the least |H| within 15 % of f1, against the peaks either side (at 0 and 2 f1)
        double fMin = 0.0;
        double hMin = 1e30;
        for (double f = 0.85 * f1; f <= 1.15 * f1; f += f1 * 0.002)
        {
            const double m = magnitude(h, f);
            if (m < hMin)
            {
                hMin = m;
                fMin = f;
            }
        }
        const double around = std::sqrt(magnitude(h, 0.5 * f1) * magnitude(h, 2.0 * f1));
        const double depth = 20.0 * std::log10(around / hMin);
        std::printf("ground at %.1f m: first notch %.0f Hz, the geometry's %.0f Hz, %.1f dB deep; next at %.0f Hz\n", r, fMin,
                    f1, depth, 3.0 * f1);
        CHECK(fMin == Catch::Approx(f1).epsilon(0.02));
        CHECK(depth > 12.0);
        // and the third harmonic's notch
        double f3 = 0.0;
        double h3 = 1e30;
        for (double f = 2.8 * f1; f <= 3.2 * f1; f += f1 * 0.002)
        {
            const double m = magnitude(h, f);
            if (m < h3)
            {
                h3 = m;
                f3 = f;
            }
        }
        CHECK(f3 == Catch::Approx(3.0 * f1).epsilon(0.02));
    }
}

TEST_CASE("the level falls 6 dB a doubling of the distance", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 0);
    rig.set("ss.ground", 2);
    rig.set("ln.sc.windOff", 1);
    // The property: the level falls as 1 / the path, from the tailpipe to each capsule. Since 27 Nov the Tailpipe camera
    // is a boundary microphone on the ground (1 cm up) in line with the right-hand pipe, 0.293 of the dial's distance
    // behind it (scene.fm), the pipe 0.35 m up, the cardioids 17 cm apart and turned 55 degrees out. The in-line pipe
    // alone is heard: its angle off its axis stays within some 20 degrees, so its beam (the piston law on the rig's
    // white noise) holds while the distance changes; the other pipe, 1.1 m across, comes onto the camera's line as it
    // walks back and its highs grow with it (physical, and not this property). The margin, 1 dB about the prediction,
    // takes the rest of the distance dial; a level that did not fall as 1 / r (a 1 / r^2 or a constant) would miss it
    // by 6 dB a doubling
    auto predicted = [](double r) {
        double p = 0.0;
        const double back = std::max(0.25, 0.293 * r);
        for (double side : {-1.0, 1.0})
        {
            const double ax = side * 55.0 * 3.14159265358979 / 180.0;
            for (double px : {0.55})
            {
                const double dx = px - (0.55 + side * 0.085), dy = back, dz = 0.35 - 0.01;
                const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
                const double g = 0.5 + 0.5 * (std::sin(ax) * dx + std::cos(ax) * dy) / d;
                p += (g / d) * (g / d);
            }
        }
        return 10.0 * std::log10(p);
    };
    double prev = 0.0;
    double prevR = 0.0;
    for (double r : {2.0, 4.0, 8.0, 16.0, 30.0})
    {
        rig.set("distance", dialFor(r));
        const double p = dB(heard(rig, kTailR));
        if (r > 2.0)
        {
            const double oct = std::log2(r / prevR);
            const double step = (p - prev) / oct;
            const double want = (predicted(r) - predicted(prevR)) / oct;
            std::printf("tailpipe camera, %4.1f m: %.1f dB, %.2f dB a doubling (the geometry's %.2f)\n", r, p, step, want);
            CHECK(std::fabs(step - want) < 1.0);
        }
        prev = p;
        prevR = r;
    }
}

TEST_CASE("the reference's five views are presets of the new model, within the stated tolerance", "[listen]")
{
    Rig rig;
    const int srcs[] = {kTails, kIntake, kMech, kBlock, kShell, kTurbo, kStarter, kComb, kRoad};
    const char* names[] = {"exhaust", "intake", "valvetrain", "block", "headers", "turbo", "starter", "combustion", "tyres"};
    double sum = 0.0;
    int count = 0;
    // (true levels carry one fixed staging, +3.70 dB after the last stage's compressor (listen.fm, the owner's ruling
    // of 27 Nov): a uniform gain, not the views' geometry, so it is taken out here. And since 27 Nov the Tailpipe camera
    // is a boundary microphone, no longer the reference's EXHAUST view: the four others are its presets; Tailpipe's own
    // property is the next case's)
    const double kStagingDb = 20.0 * std::log10(1.531);
    for (int k = 0; k < 9; ++k)
    {
        rig.set("driven", srcs[k] == kRoad ? 1 : 0);
        for (int v = 1; v < 5; ++v)
        {
            rig.set("view", v);
            rig.set("ss.camera", v);
            rig.set("ss.model", 0);
            const double a = dB(heard(rig, srcs[k]));
            rig.set("ss.model", 1);
            const double b = dB(heard(rig, srcs[k])) - kStagingDb;
            INFO(names[k] << " in view " << v << ": " << b - a << " dB from the reference's");
            // the exhaust within 1.5 dB; the rest within 7 dB (the reference's table is not geometric: its REAR hears
            // the bay better than its EXHAUST, 2 m nearer)
            CHECK(std::fabs(b - a) < (k == 0 ? 1.5 : 7.0));
            sum += (b - a) * (b - a);
            ++count;
        }
    }
    const double rms = std::sqrt(sum / count);
    std::printf("the five views as presets: %d source-view pairs, %.2f dB rms from the reference's levels\n", count, rms);
    CHECK(rms < 3.5);
    // the cabin's boom at 100 Hz, where it was matched
    rig.set("view", 4);
    rig.set("ss.camera", 4);
    rig.set("src", kTorque);
    rig.set("sig", 1);
    rig.set("freq", 100.0);
    double p[2];
    for (int m = 0; m < 2; ++m)
    {
        rig.set("ss.model", m);
        rig.reset();
        rig.clear();
        rig.play(0.5, false);
        rig.play(1.0);
        p[m] = rig.power();
    }
    CHECK(std::fabs(dB(p[1] / p[0]) - kStagingDb) < 1.0);
}

TEST_CASE("the Tailpipe camera, a boundary microphone: the ground adds no comb", "[listen]")
{
    // On the ground the direct path and the ground's image are one, so the image adds to the direct at every frequency
    // and cancels it at none (docs/plan/places-sound.md). The property: from 300 Hz to 6 kHz the response with asphalt
    // never falls under the response with no ground by more than 1 dB. At the spot it replaced (1.71 m back, 0.70 m up)
    // the first notch fell some 15 dB at 657 Hz, so the case bites
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 0);
    rig.set("ln.sc.windOff", 1);
    rig.set("src", kTailL);
    std::vector<float> h[2];
    for (int g = 0; g < 2; ++g)
    {
        rig.set("ss.ground", g == 0 ? 0 : 2);
        rig.set("sig", 3);
        rig.reset();
        rig.clear();
        rig.play(0.1, false);
        rig.set("sig", 2);
        rig.play(8192.0 / kRate);
        h[g] = rig.left();
    }
    double least = 1e9;
    double at = 0.0;
    for (double f = 300.0; f <= 6000.0; f += 10.0)
    {
        const double d = 20.0 * std::log10(magnitude(h[0], f) / magnitude(h[1], f));
        if (d < least)
        {
            least = d;
            at = f;
        }
    }
    std::printf("Tailpipe, asphalt against no ground: least %.1f dB at %.0f Hz\n", least, at);
    CHECK(least > -1.0);
}

TEST_CASE("the trackside and chase cameras: each source against the exhaust as the nearest reference view has it", "[listen]")
{
    // the chase camera is the reference's REAR moved back with the car; trackside (the car standing beside it,
    // the listener 4.3 m out from its middle line) is SIDE from further. Each source's level against the exhaust's, against
    // the same in that view, within 8 dB: the geometry moves the balance, the strengths are the views' fit
    Rig rig;
    rig.set("ln.sc.windOff", 1);
    const int srcs[] = {kIntake, kMech, kTurbo, kComb};
    const char* names[] = {"intake", "valvetrain", "turbo", "combustion"};
    const int cams[] = {6, 5};
    const int views[] = {1, 2};
    for (int c = 0; c < 2; ++c)
    {
        rig.set("view", views[c]);
        rig.set("ss.camera", cams[c]);
        rig.set("ss.model", 0);
        const double ex0 = dB(heard(rig, kTails));
        rig.set("ss.model", 1);
        const double ex1 = dB(heard(rig, kTails));
        for (int k = 0; k < 4; ++k)
        {
            rig.set("ss.model", 0);
            const double a = dB(heard(rig, srcs[k])) - ex0;
            rig.set("ss.model", 1);
            const double b = dB(heard(rig, srcs[k])) - ex1;
            std::printf("camera %d: %-10s %6.1f dB against the exhaust (the reference's view %d: %6.1f)\n", cams[c], names[k], b,
                        views[c], a);
            CHECK(std::fabs(b - a) < 8.0);
        }
    }
}

TEST_CASE("no click: changing the camera, the place and the distance while it sounds", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ln.sc.windOff", 1);
    rig.set("src", kTails);
    rig.set("sig", 1);
    rig.set("freq", 180.0);
    rig.set("amp", 0.002);
    rig.reset();
    rig.play(0.3, false);
    // the steady sound's largest step a sample, against its level
    rig.clear();
    rig.play(0.5);
    auto stepRatio = [&](std::size_t from) {
        double worst = 0.0;
        const auto& l = rig.left();
        const auto& r = rig.right();
        const std::size_t win = 960;
        for (std::size_t i = from + win; i + win < l.size(); i += 16)
        {
            double s = 0.0;
            for (std::size_t j = i - win; j < i + win; ++j)
                s += double(l[j]) * l[j] + double(r[j]) * r[j];
            const double rms = std::sqrt(s / double(2 * win));
            double step = 0.0;
            for (std::size_t j = i; j < i + 16; ++j)
                step = std::max({step, std::fabs(double(l[j]) - l[j - 1]), std::fabs(double(r[j]) - r[j - 1])});
            worst = std::max(worst, step / std::max(rms, 1e-12));
        }
        return worst;
    };
    const double steady = stepRatio(0);
    // every camera to every other, a place, the distance, held 0.4 s each
    rig.clear();
    for (int a = 0; a < 7; ++a)
    {
        rig.set("ss.camera", a);
        rig.set("ss.place", a % 5);
        rig.set("distance", 0.15 * double(a % 4));
        rig.play(0.4);
    }
    const double moving = stepRatio(0);
    std::printf("largest step a sample over the local rms: steady %.4f, through every camera %.4f\n", steady, moving);
    // a 180 Hz sine's largest step is 2 pi 180 / 96000 sqrt(2) of its rms: 0.017; a crossfade's change of balance adds
    // little; a click would be many times it
    CHECK(moving < 1.5 * steady + 0.01);
}

TEST_CASE("package M's driveline is heard from under the car, not from the bay", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ln.sc.windOff", 1);
    double rel[2];
    const int cams[2] = {0, 3};
    for (int k = 0; k < 2; ++k)
    {
        rig.set("ss.camera", cams[k]);
        const double drive = dB(heard(rig, 12));
        const double valves = dB(heard(rig, kMech));
        rel[k] = drive - valves;
    }
    std::printf("the driveline against the valvetrain (the same signal): %.1f dB behind the car, %.1f dB over the bay\n",
                rel[0], rel[1]);
    // behind the car the gearbox and axle are nearer than the bay and not shaded by the cabin; over the open bonnet the
    // bay is right below
    CHECK(rel[0] > 6.0);
    CHECK(rel[1] < -4.0);
}

TEST_CASE("the last stage: whatever comes in, what leaves is inside 0.95", "[listen]")
{
    // model 1's headroom as it ships, every source driven far past anything an engine makes (a sine 60 dB over the
    // rig's level with impulses on it), at the closest camera
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ln.kHead", 0.116);
    rig.set("ln.sc.windOff", 1);
    rig.set("distance", 0.0);
    rig.set("levelDb", 12.0);
    double peak = 0.0;
    for (int cam = 0; cam < 7; ++cam)
    {
        rig.set("ss.camera", cam);
        for (int src : {kTails, kIntake, kMech, kTurbo})
        {
            rig.set("src", src);
            rig.set("sig", 1);
            rig.set("freq", 120.0 + 40.0 * cam);
            rig.set("amp", 2.0);
            rig.clear();
            rig.play(0.3);
            rig.set("sig", 2);
            rig.set("amp", 200.0);
            rig.play(0.05);
            for (std::size_t i = 0; i < rig.left().size(); ++i)
                peak = std::max({peak, double(std::fabs(rig.left()[i])), double(std::fabs(rig.right()[i]))});
        }
    }
    std::printf("the last stage at 96 kHz, every camera, sources 60 dB too loud: peak %.4f, the ceiling bent %.0f parts\n", peak,
                rig.get("st.ceilingParts"));
    // (the limiter's attack is instant: it holds every sample at 0.7, and the ceiling past it is a guard)
    CHECK(peak <= 0.95);
}

TEST_CASE("the free camera, the meters a LISTEN view draws, and the chase dropping back", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.ground", 2);
    rig.set("ln.sc.windOff", 1);
    rig.set("src", kTails);
    // SIDE at the default distance stands at (0.9 + 1.707, 1.3, 1.2) facing the car from its right: the free camera
    // put there hears the same
    rig.set("ss.camera", 2);
    const double side = dB(heard(rig, kTails));
    rig.set("ss.camera", 7);
    rig.set("ss.listenerX", 0.9 + 0.5 * std::exp(4.0943446 * 0.3));
    rig.set("ss.listenerY", 1.3);
    rig.set("ss.listenerZ", 1.2);
    rig.set("ss.facing", -90.0);
    const double free = dB(heard(rig, kTails));
    std::printf("free camera where SIDE stands: %.2f dB against SIDE's %.2f; listener at (%.2f, %.2f) facing %.1f deg\n",
                free, side, rig.get("st.listenerX"), rig.get("st.listenerY"), rig.get("st.facing"));
    CHECK(std::fabs(free - side) < 0.3);     // (another second of the same noise: its own spread)
    CHECK(rig.get("st.facing") == Catch::Approx(-90.0).margin(0.5));
    // the meters: the tailpipes heard, the intake's line silent (nothing fed it)
    CHECK(rig.get("st.srcLevel[0]") > -150.0);
    CHECK(rig.get("st.srcLevel[2]") < -150.0);
    CHECK(rig.get("st.srcY[3]") == Catch::Approx(3.4));
    // the chase: 7.5 m further back at 30 m/s
    rig.set("ss.camera", 6);
    rig.set("driven", 1);
    rig.set("carSpeed", 0.0);
    heard(rig, kTails, 0.1, 0.1);
    const double near = rig.get("st.range");
    rig.set("carSpeed", 30.0);
    heard(rig, kTails, 0.1, 0.1);
    const double far = rig.get("st.range");
    std::printf("chase: %.1f m from the car's middle standing, %.1f m at 30 m/s\n", near, far);
    CHECK(far - near == Catch::Approx(7.5).margin(0.2));
}

TEST_CASE("the rider's seat: on a motorcycle the intake leads, the exhaust behind and below", "[listen]")
{
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ln.sc.windOff", 1);
    rig.set("moto", 1);
    rig.set("nPipes", 1);
    rig.set("tuck", 1.0);
    rig.set("ss.camera", 4);
    const double in = dB(heard(rig, kIntake));
    const double ex = dB(heard(rig, kTailL));
    rig.set("ss.camera", 0);
    const double inT = dB(heard(rig, kIntake));
    const double exT = dB(heard(rig, kTailL));
    std::printf("rider's head: intake %.1f dB against the exhaust (at the tailpipe camera %.1f)\n", in - ex, inT - exT);
    CHECK(in - ex > inT - exT + 4.0);
    // a wheelie lifts the nose: the ram-air mouth climbs past the head, the can drops toward the road
    rig.set("ss.camera", 4);
    rig.set("lift", 30.0);
    heard(rig, kIntake, 0.1, 0.1);
    std::printf("wheelie 30 deg: the mouth at (%.2f, %.2f) m\n", rig.get("st.srcY[2]"), rig.get("ln.sc.sz[2]"));
    CHECK(rig.get("ln.sc.sz[2]") > 1.2);
}

TEST_CASE("another package's source heard from its place: Listen::extra", "[listen]")
{
    // a truck's air brakes at the rear axle are heard better behind the car than over the bay; model 0's is the next case's
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ln.sc.windOff", 1);
    rig.set("extraPlace", 2);
    rig.set("ss.camera", 0);
    // (net of the Tailpipe camera's own staging, 11 dB under the rest since the owner's choice B, 29 Nov: a uniform
    // gain at that camera, not the paths this case is about)
    const double behind = dB(heard(rig, 13)) - 20.0 * std::log10(0.28183815);
    rig.set("ss.camera", 3);
    const double over = dB(heard(rig, 13));
    std::printf("Listen::extra at the rear axle: %.1f dB behind the car, %.1f over the bay\n", behind, over);
    CHECK(behind > over + 3.0);     // (2.6 m from it behind, 3.5 m and the floor pan above)
}

TEST_CASE("another package's source in model 0: the views' order by place, as model 1 has it", "[listen]")
{
    // model 0 has no places, but a gain for each view and place (it dropped these until 31 Dec: a truck's refused gear made no
    // sound). The two under the car's tail are louder behind it than over the bay and than in the cabin (the cabin and the bay are
    // not compared: the cabin's row stands for the trucks' own spectrum through the floor, in dB(A), not for this rig's band, on
    // which it reads some 4 dB over the bay)
    Rig rig;
    rig.set("ln.sc.windOff", 1);
    rig.set("ss.model", 0);
    for (int p : {1, 2})
    {
        double at[5];
        rig.set("extraPlace", p);
        for (int v = 0; v < 5; ++v)
        {
            rig.set("view", v);
            at[v] = dB(heard(rig, 13));
        }
        std::printf("Listen::extra in model 0, place %d: %.1f, %.1f, %.1f, %.1f, %.1f dB by view\n", p, at[0], at[1], at[2], at[3], at[4]);
        INFO("place " << p);
        CHECK(at[0] > at[3] + 3.0);
        CHECK(at[4] < at[0] - 3.0);
    }
}

TEST_CASE("another package's source in model 0: its gains by view and place, pinned", "[listen]")
{
    // a pin of listen.fm's LS_EXTRA0 (card D's), not a match to model 1 on this path: the numbers come from the trucks' output
    // (tests/sim/vehicle/TruckSoundsTest.cpp, by night). A source of its own level, view by view, dB, within 1
    const double pinned[3][5] = {{-70.1, -69.9, -67.9, -71.4, -70.2}, {-64.4, -67.5, -66.6, -74.3, -70.2}, {-64.1, -67.6, -66.9, -73.6, -70.3}};
    Rig rig;
    rig.set("ln.sc.windOff", 1);
    rig.set("ss.model", 0);
    for (int p = 0; p < 3; ++p)
        for (int v = 0; v < 5; ++v)
        {
            rig.set("extraPlace", p);
            rig.set("view", v);
            const double level = dB(heard(rig, 13));
            std::printf("Listen::extra in model 0, place %d, view %d: %.2f dB\n", p, v, level);
            INFO("place " << p << ", view " << v);
            CHECK(std::fabs(level - pinned[p][v]) < 1.0);
        }
}

TEST_CASE("another package's source at the wheel in model 0: through the floor, and the engine's own sound as it was", "[listen]")
{
    // the engine alone, the engine with a source under it that sounds twice for 60 ms, and that
    // source alone. The low-pass is on the source's road, not on the cabin's output
    std::vector<float> got[3];
    double tail = 0.0, step = 0.0;
    for (int run = 0; run < 3; ++run)
    {
        Rig rig;
        rig.set("ln.sc.windOff", 1);
        rig.set("ss.model", 0);
        rig.set("view", 4);
        rig.set("extraPlace", 0);
        rig.set("src", kTails);
        rig.set("amp", run == 2 ? 0.0 : 0.02);
        rig.reset();
        rig.play(0.2, false);
        for (int burst = 0; burst < 2; ++burst)
        {
            rig.set("under", run == 0 ? 0.0 : 1.0e-3);
            rig.play(0.0625);       // (a sine at 300 Hz stopped three quarters through its turn, where a cut would be heard)
            rig.set("under", 0.0);
            rig.play(0.1);
        }
        CHECK(rig.get("ln.xtRings") == 0.0);
        got[run] = rig.left();
    }
    double engine = 0.0, left = 0.0, most = 0.0;
    std::size_t same = 0;
    const std::size_t on = 6000, whole = got[0].size() / 2;
    for (std::size_t i = 0; i < got[0].size(); ++i)
    {
        engine = std::max(engine, double(std::fabs(got[0][i])));
        left = std::max(left, std::fabs(double(got[1][i]) - got[0][i] - got[2][i]));
        most = std::max(most, double(std::fabs(got[2][i])));
        if (i > 0)
            step = std::max(step, std::fabs(double(got[2][i]) - got[2][i - 1]));
        if (i % whole >= on)
            tail = std::max(tail, double(std::fabs(got[2][i])));
        // (rung out: 50 ms after it stops)
        if (i % whole >= on + 4800)
        {
            same += got[1][i] == got[0][i] && std::fabs(got[2][i]) < 1.0e-30f ? 0u : 1u;
        }
    }
    std::printf("Listen::extra at the wheel in model 0: the engine's peak %.3g, the source's %.3g, what is left %.2g; its largest step %.3g, its tail's peak %.3g\n",
                engine, most, left, step, tail);
    CHECK(engine > 1.0e-5);
    CHECK(most > 0.2 * engine);
    CHECK(left < 1.0e-6 * (engine + most));     // (rounding)
    CHECK(same == 0);
    CHECK(tail > 0.2 * most);                   // (it rings on, and is not cut: a cut is a step of the tail's own height)
    CHECK(step < 0.05 * most);                  // (300 Hz's own is 0.020)

    // a source that is not a number for 20 ms: dropped before the floor, which stays finite and is empty 100 ms after
    Rig rig;
    rig.set("ln.sc.windOff", 1);
    rig.set("ss.model", 0);
    rig.set("view", 4);
    rig.set("src", kTails);
    rig.set("amp", 0.02);
    rig.reset();
    rig.play(0.1, false);
    rig.set("under", std::nan(""));
    rig.play(0.02);
    rig.set("under", 0.0);
    rig.play(0.1);
    bool finite = true;
    for (float x : rig.left())
        finite = finite && std::isfinite(x);
    CHECK(finite);
    CHECK(rig.power() > 0.0);
    CHECK(rig.get("ln.xtRings") == 0.0);
}

TEST_CASE("a source that is not finite is dropped: no NaN, no offset, the rest as it was", "[listen]")
{
    // X-024: a NaN in one subsystem's signal (here the turbo's, then the road's, the mouth's, the gearbox's) must leave
    // the others heard exactly as without it
    // (NaN and infinity on alternate samples, into each input the mix takes: the right tail (the left carries the sine), intake, torque, valvetrain, block,
    // turbo, starter, combustion, headers' walls, road, gearbox)
    for (int bad : {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11})
    {
        Rig clean;
        Rig dirty;
        for (Rig* r : {&clean, &dirty})
        {
            r->set("ss.model", 1);
            r->set("ln.sc.windOff", 1);
            r->set("driven", 1);
            r->set("carSpeed", 20.0);
            r->set("src", kTailL);
            r->set("sig", 1);
            r->set("freq", 150.0);
            r->set("amp", 0.002);
            r->reset();
        }
        dirty.set("nanSrc", bad);
        clean.play(1.0);
        dirty.play(1.0);
        double worst = 0.0;
        double mean = 0.0;
        for (std::size_t i = 0; i < clean.left().size(); ++i)
        {
            REQUIRE(std::isfinite(dirty.left()[i]));
            worst = std::max(worst, double(std::fabs(dirty.left()[i] - clean.left()[i])));
            mean += dirty.left()[i];
        }
        mean /= double(clean.left().size());
        INFO("NaN in slot " << bad << ": largest difference " << worst << ", mean " << mean);
        CHECK(worst == 0.0);
    }
}

TEST_CASE("the last stage looks ahead: the limiter's gain has fallen before a loud front arrives, and no sample passes 0.7", "[listen]")
{
    // X-065 (docs/plan/x065-limiter.md): model 1's limiter delays its signal 2 ms and lets its gain fall along a 2 ms
    // ramp ahead of a peak, instead of cutting the peak's own sample. A quiet sine, then the same sine 30 dB louder:
    // the quiet one is already turned down in the 2 ms before the loud one leaves, and nothing leaves over 0.7. An
    // instant limiter (the one before, cutting at the peak's sample) leaves the quiet sine whole up to the front: this
    // case then fails on the first check
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 1);   // Rear: away from the Tailpipe camera's own staging (choice B)
    rig.set("view", 1);
    rig.set("src", kTails);
    rig.set("sig", 1);
    rig.set("freq", 300.0);
    rig.reset();
    rig.clear();
    rig.play(0.3);
    float quiet = 0.0f;
    for (float x : rig.left())
        quiet = std::max(quiet, std::fabs(x));
    REQUIRE(quiet > 0.0f);
    REQUIRE(quiet < 0.2f);
    const std::size_t step = rig.left().size();
    rig.set("amp", rig.get("amp") * 4.0 * 0.7 / quiet);   // the loud sine some 12 dB into the limiter
    // part by part (16 samples): the limiter's gain (ln.lim) as each part leaves, and the part's loudest sample
    std::vector<double> gain;
    std::vector<float> loud;
    for (int k = 0; k < 600; ++k)
    {
        rig.play(16.0 / kRate);
        gain.push_back(rig.get("ln.lim"));
        float m = 0.0f;
        for (std::size_t i = rig.left().size() - 16; i < rig.left().size(); ++i)
            m = std::max(m, std::max(std::fabs(rig.left()[i]), std::fabs(rig.right()[i])));
        loud.push_back(m);
    }
    int falls = -1;    // the first part with the gain under 0.9
    int leaves = -1;   // the first part whose loudest sample is over half the limit
    for (int k = 0; k < int(gain.size()); ++k)
    {
        if (falls < 0 && gain[std::size_t(k)] < 0.9)
            falls = k;
        if (leaves < 0 && loud[std::size_t(k)] > 0.35f)
            leaves = k;
    }
    float most = 0.0f;
    for (std::size_t i = step; i < rig.left().size(); ++i)
        most = std::max(most, std::max(std::fabs(rig.left()[i]), std::fabs(rig.right()[i])));
    std::printf("the look-ahead: the gain under 0.9 at part %d, the loud sine out at part %d (%.2f ms later); the loudest "
                "sample after %.4f\n", falls, leaves, (leaves - falls) * 16.0 / kRate * 1000.0, most);
    REQUIRE(falls >= 0);
    REQUIRE(leaves >= 0);
    // the gain falls a millisecond or more (6 parts) before the loud sine leaves: the 2 ms ramp ahead of the front
    CHECK(leaves - falls >= 6);
    CHECK(most <= 0.7001f);
}

TEST_CASE("switching the listener: the new one fades in over 10 ms, no step at its onset", "[listen]")
{
    // X-065's flip row (29 Nov): the listener switched from Places to the Reference (and back) starts from silence in its
    // lines and from its own limiter at rest; at full gain at once that onset is a step. It fades in over 10 ms (a half
    // cosine): its first half millisecond stays under a tenth of where it stands 20 to 40 ms on. Without the fade (the
    // one line that starts it, swF = 0 at the switch, taken out) the onset leaves at full gain and this case fails
    {
        // a run that starts in Places is not a switch: nothing fades (its first part is what it was before the fade)
        Rig fresh;
        fresh.set("ss.model", 1);
        fresh.play(16.0 / kRate);
        CHECK(fresh.get("ln.swF") == 1.0);
    }
    Rig rig;
    rig.set("ss.model", 1);
    rig.set("ss.camera", 1);
    rig.set("view", 1);
    rig.set("src", kTails);
    rig.set("sig", 4);   // white noise
    rig.set("amp", 0.05);
    rig.reset();
    rig.clear();
    rig.play(0.3);
    // (the switch to the Reference, the direction the flip row found: into Places the new listener's first sound is
    // its paths' arrival, 13 ms on at the Rear camera, after the fade; that flip reads 1.71 on both trees)
    for (int to : {0})
    {
        rig.set("ss.model", to);
        const std::size_t at = rig.left().size();
        rig.play(0.08);
        const auto& y = rig.left();
        auto peak = [&](double a, double b) {
            float m = 0.0f;
            for (std::size_t i = at + std::size_t(a * kRate); i < at + std::size_t(b * kRate); ++i)
                m = std::max(m, std::max(std::fabs(y[i]), std::fabs(rig.right()[i])));
            return m;
        };
        // where the new listener first sounds (Places: after its 2 ms look-ahead and its paths)
        std::size_t first = at;
        while (first < y.size() && std::fabs(y[first]) < 1e-6f)
            ++first;
        REQUIRE(first < at + std::size_t(0.03 * kRate));
        const double t0 = double(first - at) / kRate;
        const float onset = peak(t0, t0 + 0.0005);
        const float later = peak(t0 + 0.02, t0 + 0.04);
        std::printf("the switch to model %d: first sound %.2f ms after it, %.4f in its first 0.5 ms, %.4f 20 to 40 ms on\n",
                    to, t0 * 1000.0, onset, later);
        REQUIRE(later > 0.0f);
        CHECK(onset < 0.1f * later);
        rig.play(0.3);
    }
    // and back into Places at the Tailpipe camera, the default: its nearest path is half a metre (1.5 ms) and the
    // look-ahead 2 ms, so its first sound leaves inside the 10 ms fade, a third of the way up; without the fade on
    // Places' path it leaves at full gain (the lead's break, 29 Nov: then this check fails)
    rig.set("ss.camera", 0);
    rig.set("ss.model", 1);
    {
        const std::size_t at = rig.left().size();
        rig.play(0.08);
        const auto& y = rig.left();
        std::size_t first = at;
        while (first < y.size() && std::fabs(y[first]) < 1e-6f)
            ++first;
        REQUIRE(first < at + std::size_t(0.01 * kRate));
        auto peak = [&](std::size_t a, std::size_t b) {
            float m = 0.0f;
            for (std::size_t i = a; i < b; ++i)
                m = std::max(m, std::max(std::fabs(y[i]), std::fabs(rig.right()[i])));
            return m;
        };
        const float onset = peak(first, first + std::size_t(0.0005 * kRate));
        const float later = peak(first + std::size_t(0.02 * kRate), first + std::size_t(0.04 * kRate));
        std::printf("the switch into Places at the Tailpipe: first sound %.2f ms after it, %.4f in its first 0.5 ms, %.4f "
                    "20 to 40 ms on\n", double(first - at) / kRate * 1000.0, onset, later);
        REQUIRE(later > 0.0f);
        CHECK(onset < 0.5f * later);
    }
}
