// EngineTest.cpp: package L's listener in the whole simulator (sim/engine.fm through tee::EnginePlayer): the level
// computed across the reference's layouts, a drive with the listener moving, the cabin.
#include "sim/core/Engine.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>

using tee::test::core::Bench;

namespace
{
    void model1(Bench& b)
    {
        b.write("spec.sound.model", 1);
        b.write("spec.sound.rev", b.field("spec.sound.rev") + 1);
    }

    void sound(Bench& b, const char* field, double v)
    {
        b.write(std::string("spec.sound.") + field, v);
        b.write("spec.sound.rev", b.field("spec.sound.rev") + 1);
    }
}

namespace
{
    // Each build held at 0.75 of its redline at full throttle on the dyno: the exhaust's radiation through model 1's
    // computed level (tel.sound.exhaustLevel + loudness) and through the reference's tables (exTrim x gainNorm); the
    // spread of each across the builds
    void loudnessSpread(const std::vector<std::string>& builds, double spread[2])
    {
        double lo[2] = {1e9, 1e9};
        double hi[2] = {-1e9, -1e9};
        for (const auto& name : builds)
        {
            Bench b(name);
            model1(b);
            b.start(1.0);
            b.ctl().mode = 2;
            b.ctl().dynoSpeed = float(0.75 * b.tel("engine.redline"));
            b.ctl().throttle = 1.0f;
            b.play(1.5);
            const double raw = b.tel("sound.exhaustLevel");
            const double computed = raw + b.tel("sound.loudness");
            const double table = raw + 20.0 * std::log10(b.field("exTrim") * b.field("gainNorm") / (8.169 * 0.6645));
            std::printf("%-24s exhaust at full load: %5.1f dB computed, %5.1f dB by the reference's tables\n", name.c_str(),
                        computed, table);
            lo[0] = std::min(lo[0], computed);
            hi[0] = std::max(hi[0], computed);
            lo[1] = std::min(lo[1], table);
            hi[1] = std::max(hi[1], table);
        }
        spread[0] = hi[0] - lo[0];
        spread[1] = hi[1] - lo[1];
        std::printf("spread: computed %.1f dB, the reference's tables %.1f dB\n", spread[0], spread[1]);
    }
}

TEST_CASE("loudness: the exhaust at full load is one level across the reference's layouts, computed", "[listen][engine][nightly]")
{
    // the sixteen piston layouts of the reference at their own default sizes
    double spread[2];
    loudnessSpread({"engines/ref-00-single", "engines/ref-01-twin-360", "engines/ref-02-twin-270", "engines/ref-03-vtwin-45",
                    "engines/ref-04-inline-3", "engines/ref-05-inline-4", "engines/ref-06-flat-4", "engines/ref-07-xplane-i4",
                    "engines/ref-08-inline-5", "engines/ref-09-v6-60", "engines/ref-10-inline-6", "engines/ref-11-flat-6",
                    "engines/ref-12-v8-cross", "engines/ref-13-v8-flat", "engines/ref-14-v10-72", "engines/ref-15-v12-60"},
                   spread);
    CHECK(spread[0] < 12.5);
    CHECK(spread[0] < spread[1]);
}

TEST_CASE("loudness, quick: the inline three and the flat-plane V8, which the tables leave farthest apart", "[listen][engine][sim]")
{
    // the nightly test's corner: through the reference's tables these two are the extremes of the sixteen (17 dB)
    double spread[2];
    loudnessSpread({"engines/ref-04-inline-3", "engines/ref-13-v8-flat"}, spread);
    CHECK(spread[0] < 6.0);
    CHECK(spread[0] < spread[1]);
}

namespace
{
    // `seconds` of a drive through the gears, something of the listener moved every second; the car must pass vWant
    void soak(int seconds, double vWant)
    {
    Bench b("v8");
    model1(b);
    b.start(1.0);
    b.ctl().mode = 1;
    b.ctl().lever = 1;
    b.ctl().throttle = 1.0f;
    double peak = 0.0;
    bool finite = true;
    double dMin = 10.0;
    double dMax = 0.0;
    double far = 0.0;
    double vMax = 0.0;
    int changes = 0;
    for (int s = 0; s < seconds; ++s)
    {
        // every second something moves: the camera, the place, the distance, the windows, the ground
        sound(b, "camera", (s * 3) % 7);
        sound(b, "place", (s / 2) % 5);
        sound(b, "distance", 0.1 * double(s % 9));
        sound(b, "windows", (s % 3) * 0.5);
        sound(b, "ground", (s / 5) % 3);
        if (s % 6 == 5)
            b.ctl().shiftUp += 1;
        if (s == 30)
            b.ctl().throttle = 0.0f;
        ++changes;
        b.play(1.0, [&] {
            for (std::size_t i = 0; i < b.left().size(); ++i)
            {
                const double l = b.left()[i];
                const double r = b.right()[i];
                finite = finite && std::isfinite(l) && std::isfinite(r);
                peak = std::max({peak, std::fabs(l), std::fabs(r)});
            }
            const double d = b.tel("sound.doppler");
            dMin = std::min(dMin, d);
            dMax = std::max(dMax, d);
            far = std::max(far, std::fabs(b.tel("sound.roadPosition")));
            vMax = std::max(vMax, b.tel("car.speed"));
        });
    }
    std::printf("soak: %d s, %d changes, the car up to %.1f m/s, peak %.3f, Doppler %.3f to %.3f, trackside up to %.0f m\n",
                seconds, changes, vMax, peak, dMin, dMax, far);
    CHECK(finite);
    CHECK(peak <= 1.0);
    CHECK(peak > 0.05);
    CHECK(dMin > 0.7);
    CHECK(dMax < 1.4);
    CHECK(vMax > vWant);
    }
}

TEST_CASE("soak: a drive through the gears with the listener moving round the car", "[listen][engine][nightly]")
{
    soak(40, 20.0);
}

TEST_CASE("soak, quick: ten seconds of the drive, every camera and place visited", "[listen][engine][sim]")
{
    soak(10, 8.0);
}

TEST_CASE("the cabin: shut windows take the highs, open ones let them in", "[listen][engine][sim]")
{
    Bench b("v8");
    model1(b);
    sound(b, "camera", 4);
    b.start(1.0);
    b.ctl().holdSpeed = 300.0f;
    b.play(1.0);
    // the highs' share: the output's first difference (a 6 dB-an-octave tilt) over the output
    auto highs = [&](double seconds) {
        double d = 0.0;
        double p = 0.0;
        b.play(seconds, [&] {
            for (std::size_t i = 1; i < b.left().size(); ++i)
            {
                const double x = b.left()[i];
                const double dx = x - b.left()[i - 1];
                d += dx * dx;
                p += x * x;
            }
        });
        return 10.0 * std::log10(d / std::max(p, 1e-30));
    };
    const double shut = highs(1.0);
    sound(b, "windows", 1.0);
    b.play(0.3);
    const double open = highs(1.0);
    std::printf("cabin at 2860 rpm: the highs' share %.1f dB with the windows shut, %.1f dB open\n", shut, open);
    CHECK(open > shut + 3.0);
    std::printf("cabin's ways in: floor %.1f, firewall %.1f, glass %.1f, mounts %.1f dB\n", b.tel("sound.pathFloor"),
                b.tel("sound.pathFirewall"), b.tel("sound.pathGlass"), b.tel("sound.pathStructure"));
    CHECK(b.tel("sound.pathFloor") > -150.0);
    CHECK(b.tel("sound.pathFirewall") > -150.0);
    CHECK(b.tel("sound.pathStructure") > -150.0);
}

namespace
{
    void ceiling(int cases)
    {
    // the reference's V8 (its loudest build) and the twin-turbo V8, LEVEL at its most (+12 dB), INTAKE and MECHANICAL
    // at theirs, DISTANCE at its least (0.5 m), at the tailpipes and in the engine bay: free revs against the limiter
    // and lifts (the turbo's blow-off valves), through the resampler (48 kHz)
    const char* builds[] = {"v8", "v8", "boost/twin-turbo-v8"};
    const int cams[] = {0, 3, 0};
    for (int k0 = 0; k0 < cases; ++k0)
    {
        const int cam = cams[k0];
        Bench b(builds[k0]);
        model1(b);
        sound(b, "camera", cam);
        sound(b, "level", 12.0);
        sound(b, "intake", 1.0);
        sound(b, "mechanical", 1.0);
        sound(b, "distance", 0.0);
        sound(b, "autoLevel", 0);       // true levels: the auto level would take the +12 dB back
        b.start(1.0);
        double peak = 0.0;
        double worstLim = 0.0;
        auto watch = [&] {
            for (std::size_t i = 0; i < b.left().size(); ++i)
                peak = std::max({peak, double(std::fabs(b.left()[i])), double(std::fabs(b.right()[i]))});
            worstLim = std::min(worstLim, b.tel("sound.limiter"));
        };
        for (int k = 0; k < 4; ++k)
        {
            b.ctl().throttle = 1.0f;
            b.play(2.0, watch);
            b.ctl().throttle = 0.0f;
            b.play(0.7, watch);
        }
        const double parts = b.tel("sound.ceilingParts");
        std::printf("ceiling, %s, camera %d at 0.5 m, +12 dB: peak %.3f, the limiter down to %.1f dB, the ceiling bent %.0f parts\n",
                    builds[k0], cam, peak, worstLim, parts);
        CHECK(peak < 0.99);
        if (k0 == 0)
            CHECK(worstLim < -3.0);     // it was asked to work
    }
    }
}

TEST_CASE("the ceiling: every source at its loudest and the camera at its closest stays inside full scale", "[listen][engine][nightly]")
{
    ceiling(3);
}

TEST_CASE("the ceiling, quick: the V8 at the tailpipes at 0.5 m, LEVEL +12 dB, on the limiter", "[listen][engine][sim]")
{
    ceiling(1);
}

TEST_CASE("a motorcycle heard from the rider's seat, revved and launched", "[listen][engine][sim]")
{
    Bench b("bike-superbike");
    model1(b);
    sound(b, "camera", 4);
    b.start(1.0);
    double peak = 0.0;
    bool finite = true;
    auto watch = [&] {
        for (std::size_t i = 0; i < b.left().size(); ++i)
        {
            finite = finite && std::isfinite(b.left()[i]) && std::isfinite(b.right()[i]);
            peak = std::max({peak, double(std::fabs(b.left()[i])), double(std::fabs(b.right()[i]))});
        }
    };
    b.ctl().throttle = 1.0f;
    b.play(2.0, watch);
    const double in = b.field("tel.sound.srcLevel[2]");
    const double ex = b.field("tel.sound.srcLevel[0]");
    b.ctl().throttle = 0.0f;
    b.play(1.0, watch);
    std::printf("superbike, rider's seat: peak %.3f; at full throttle the intake %.1f dB, the exhaust %.1f dB at the head\n",
                peak, in, ex);
    CHECK(finite);
    CHECK(peak < 0.99);
    CHECK(peak > 0.01);
}

namespace
{
    struct Rev
    {
        double idle = 0.0;      // the peak at idle; the rev's, as its 0.1 s windows' peaks' 90th percentile (a crack
        double rev = 0.0;       // on the rev limiter, faster than a 16-sample part, passes the auto level to meet the
        double revMax = 0.0;    // limiter: revMax has it); the whole run's
        double all = 0.0;
        bool finite = true;
    };

    // A free rev as content/validation/scenarios/p-free-rev.json has it: the key, idle, the throttle floored 4 s, let go
    Rev freeRev(Bench& b)
    {
        Rev r;
        double* into = &r.all;
        std::vector<double> windows;
        double win = 0.0;
        int blocks = 0;
        bool rev = false;
        auto watch = [&] {
            for (std::size_t i = 0; i < b.left().size(); ++i)
            {
                const double l = b.left()[i];
                const double rr = b.right()[i];
                r.finite = r.finite && std::isfinite(l) && std::isfinite(rr);
                const double a = std::max(std::fabs(l), std::fabs(rr));
                r.all = std::max(r.all, a);
                *into = std::max(*into, a);
                win = std::max(win, a);
            }
            if (rev && ++blocks % 9 == 0)       // 9 blocks of 512 at 48 kHz: 0.096 s
            {
                windows.push_back(win);
                win = 0.0;
            }
        };
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(1.75, watch);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(1.25, watch);
        into = &r.idle;
        b.play(2.0, watch);
        into = &r.revMax;
        win = 0.0;
        rev = true;
        b.ctl().throttle = 1.0f;
        b.play(4.0, watch);
        rev = false;
        into = &r.all;
        b.ctl().throttle = 0.0f;
        b.play(3.0, watch);
        std::sort(windows.begin(), windows.end());
        r.rev = windows.empty() ? 0.0 : windows[windows.size() * 9 / 10];
        return r;
    }
}

namespace
{
    // The idle's rms (dB re full scale), 3 to 5 s from the key
    double idleRms(Bench& b)
    {
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(1.75);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(1.25);
        double p = 0.0;
        std::size_t n = 0;
        b.play(2.0, [&] {
            for (std::size_t i = 0; i < b.left().size(); ++i)
                p += 0.5 * (double(b.left()[i]) * b.left()[i] + double(b.right()[i]) * b.right()[i]);
            n += b.left().size();
        });
        return 10.0 * std::log10(p / double(n) + 1e-30);
    }

    void atDefaults(const std::vector<const char*>& builds)
    {
    for (const char* name : builds)
    {
        Bench b(name);
        sound(b, "autoLevel", 1);       // the auto level's exposure: on Auto (true levels are the default since 27 Nov)
        const Rev r = freeRev(b);
        std::printf("%-34s idle peak %.2f, free rev peak %.2f (its largest %.2f), whole run %.2f, auto level %+.1f dB\n", name,
                    r.idle, r.rev, r.revMax, r.all, b.tel("sound.autoGain"));
        CHECK(r.finite);
        // what the auto level exposes for: the louder of the rev's largest peak and 12 dB over the idle's (its floor,
        // four times the steady level), at its target 0.4 (-8 dBFS): within -11 dB (a camera whose rev hardly rises
        // over its idle is held by the floor: the tractor's governed rev, some 3 dB over its idle; its largest peak
        // rests on how the start went, 0.28 to 0.35, the floor does not) and the limiter's ceiling with the
        // resampler's ripple, 0.76 (a crack faster than a 16-sample part goes to the limiter: its job). The rev's
        // typical peaks under 0.6
        const double exposed = std::max(r.revMax, 4.0 * r.idle);
        std::printf("%-34s exposed for %.1f dBFS (target -8.0)\n", name, 20.0 * std::log10(exposed));
        CHECK(exposed > 0.28);
        CHECK(r.revMax < 0.76);
        CHECK(r.rev < 0.6);
        CHECK(r.idle > 0.05);           // within some 20 dB of the rev
        CHECK(r.all < 1.0);
    }
    }
}

TEST_CASE("the auto level at the defaults: a free rev peaks at 0.3 to 0.6, the idle plainly heard, on builds far apart", "[listen][engine][nightly]")
{
    // first.json and three archetypes whose true levels span some 25 dB (the kei triple, the V12, the tractor), each
    // at its own defaults (model 1, place Field, asphalt) on Auto
    atDefaults({"first", "archetypes/kei-660-triple-turbo", "archetypes/v12-65", "archetypes/tractor-15-inline-six"});
}

TEST_CASE("the auto level at the defaults, quick: first.json and the tractor (a quiet idle, a loud let-off)", "[listen][engine][sim]")
{
    atDefaults({"first", "archetypes/tractor-15-inline-six"});
}

TEST_CASE("true levels at the defaults: first.json at the default camera 11 dB under its reference (choice B), its range kept", "[listen][engine][sim]")
{
    // The owner's choice B (29 Nov): the Tailpipe camera, the default, staged 11 dB under the match below (x0.28183815,
    // listen.fm finish1), so that the limiter there is a guard and not the sound (docs/plan/x065-limiter.md). The
    // match itself stands as it was ruled; this case reads it net of that one step. Undo the step (camT 1 at camera 0)
    // and the idle and the rev stand 11 dB over where this case puts them: it fails
    const double kTailpipeDb = 20.0 * std::log10(0.28183815);
    // The owner's ruling (27 Nov): true levels with one fixed staging, a level match at one named point (first.json at
    // the default camera, the boundary microphone, its steady mid load: listen.fm). Here the free rev, not the point it
    // was set on: the idle's peak and the rev's typical peak each within 2 dB of the reference's at its own defaults, and
    // the rev's rise over the idle within 2 dB of the reference's. On Auto (the default before) the rev is exposed down
    // and the idle up: each build to one loudness, so a loud build's idle comes out far nearer first.json's than its reference's (TEE_LISTEN_PROOF=1 runs it on Auto: see the commit)
    double idle[2];
    double rev[2];
    for (int m = 0; m < 2; ++m)
    {
        Bench b("first");
        sound(b, "model", m == 0 ? 0 : 1);
        if (m == 1 && std::getenv("TEE_LISTEN_PROOF") != nullptr)
            sound(b, "autoLevel", 1);
        const Rev r = freeRev(b);
        CHECK(r.finite);
        CHECK(r.all < 1.0);
        idle[m] = 20.0 * std::log10(r.idle);
        rev[m] = 20.0 * std::log10(r.rev);
    }
    std::printf("first.json at its defaults: idle peak %.1f / %.1f dBFS, the rev's typical peak %.1f / %.1f dBFS (reference / "
                "Places): the rise %.1f / %.1f dB\n", idle[0], idle[1], rev[0], rev[1], rev[0] - idle[0], rev[1] - idle[1]);
    CHECK(std::fabs(idle[1] - idle[0] - kTailpipeDb) < 2.0);
    CHECK(std::fabs(rev[1] - rev[0] - kTailpipeDb) < 2.0);
    CHECK(std::fabs((rev[1] - idle[1]) - (rev[0] - idle[0])) < 2.0);
    // and a loud build keeps its loudness against first.json: the big-block V8's idle over first.json's, within 2 dB of
    // the reference's difference (the whole idle's rms, 3 to 5 s from the key)
    double v8[2];
    for (int m = 0; m < 2; ++m)
    {
        Bench b("archetypes/big-block-74-pushrod-v8");
        sound(b, "model", m == 0 ? 0 : 1);
        if (m == 1 && std::getenv("TEE_LISTEN_PROOF") != nullptr)
            sound(b, "autoLevel", 1);
        v8[m] = idleRms(b);
    }
    double fi[2];
    for (int m = 0; m < 2; ++m)
    {
        Bench b("first");
        sound(b, "model", m == 0 ? 0 : 1);
        if (m == 1 && std::getenv("TEE_LISTEN_PROOF") != nullptr)
            sound(b, "autoLevel", 1);
        fi[m] = idleRms(b);
    }
    std::printf("the V8's idle over first.json's: %+.1f dB in the reference, %+.1f in Places\n", v8[0] - fi[0], v8[1] - fi[1]);
    CHECK(std::fabs((v8[1] - fi[1]) - (v8[0] - fi[0])) < 2.0);
}

TEST_CASE("the auto level: cameras near and far brought together; off, each its true level", "[listen][engine][sim]")
{
    // With true levels the cabin is under the Rear. With the auto level, each camera is exposed for its own loudest
    // moment (the louder of the rev's largest peak and 12 dB over the idle's): that lands at the target, 0.4 (-8 dBFS),
    // within -11 dB and the limiter's ceiling, at both. What it does not keep is the typical level's order: Rear's rev
    // carries the exhaust's cracks 5 dB over its typical peaks, the cabin's 2 (its floor takes them), so exposed for
    // its cracks the Rear's typical level ends under the cabin's (1.5 dB on first.json, 2.6 after the re-bake): the
    // crests' difference, checked below with what remains
    double rev[2][2];
    double largest[2][2];
    double exposed[2][2];
    const int cams[] = {1, 4};          // Rear, Driver (the cabin, some 2 to 3 dB down in truth)
    for (int on = 0; on < 2; ++on)
        for (int c = 0; c < 2; ++c)
        {
            Bench b("first");
            sound(b, "camera", cams[c]);
            sound(b, "autoLevel", on);
            const Rev r = freeRev(b);
            rev[on][c] = 20.0 * std::log10(r.rev);
            largest[on][c] = 20.0 * std::log10(r.revMax);
            exposed[on][c] = 20.0 * std::log10(std::max(r.revMax, 4.0 * r.idle));
            CHECK(r.finite);
            CHECK(r.all < 1.0);
            if (on == 0)
                CHECK(std::fabs(b.tel("sound.autoGain")) < 0.01);
        }
    std::printf("free rev, camera Rear and Driver: typical peaks, true levels %.1f and %.1f dB, auto %.1f and %.1f dB; "
                "exposed for, auto, %.1f and %.1f dBFS\n", rev[0][0], rev[0][1], rev[1][0], rev[1][1], exposed[1][0], exposed[1][1]);
    // true levels: the cabin under the Rear (by 3.1 dB on first.json; the margin, 1.5, half of it)
    CHECK(exposed[0][1] < exposed[0][0] - 1.5);
    for (int c = 0; c < 2; ++c)
    {
        CHECK(exposed[1][c] > -11.0);
        CHECK(exposed[1][c] < -2.4);        // the limiter's ceiling, 0.76
    }
    // With the auto level, the gap in typical levels (cabin less Rear) is the difference of the two crests (the rev's
    // largest peak over its typical, Rear's less the cabin's) plus what is left of the gap in largest peaks, which the
    // exposure brings together: that remainder is the property. 1.8 dB on first.json (the cabin's exposure is its
    // idle's floor, 1.1 dB over its largest); a camera that drifts from the other for any reason but its crest moves it.
    // The tolerance, 3.5 dB, about 2 over the reading
    const double gapTypical = rev[1][1] - rev[1][0];
    const double crestDiff = (largest[1][0] - rev[1][0]) - (largest[1][1] - rev[1][1]);
    std::printf("auto level, cabin less Rear: typical %+.1f dB = crests' difference %+.1f dB %+.1f (the largest peaks' gap)\n",
                gapTypical, crestDiff, gapTypical - crestDiff);
    CHECK(std::fabs(gapTypical - crestDiff) < 3.5);
}

namespace
{
    // A spectrum's magnitudes (radix 2, a Hann window), of x's first 2^k samples
    std::vector<double> spectrum(const std::vector<float>& x, int k)
    {
        const std::size_t n = std::size_t(1) << k;
        std::vector<double> re(n), im(n, 0.0);
        for (std::size_t i = 0; i < n; ++i)
            re[i] = double(x[i]) * (0.5 - 0.5 * std::cos(2.0 * 3.14159265358979 * double(i) / double(n)));
        for (std::size_t i = 1, j = 0; i < n; ++i)
        {
            std::size_t bit = n >> 1;
            for (; j & bit; bit >>= 1)
                j ^= bit;
            j ^= bit;
            if (i < j)
            {
                std::swap(re[i], re[j]);
                std::swap(im[i], im[j]);
            }
        }
        for (std::size_t len = 2; len <= n; len <<= 1)
        {
            const double a = -2.0 * 3.14159265358979 / double(len);
            for (std::size_t i = 0; i < n; i += len)
                for (std::size_t j = 0; j < len / 2; ++j)
                {
                    const double c = std::cos(a * double(j));
                    const double s = std::sin(a * double(j));
                    const double ur = re[i + j], ui = im[i + j];
                    const double vr = re[i + j + len / 2] * c - im[i + j + len / 2] * s;
                    const double vi = re[i + j + len / 2] * s + im[i + j + len / 2] * c;
                    re[i + j] = ur + vr;
                    im[i + j] = ui + vi;
                    re[i + j + len / 2] = ur - vr;
                    im[i + j + len / 2] = ui - vi;
                }
        }
        std::vector<double> m(n / 2);
        for (std::size_t i = 0; i < n / 2; ++i)
            m[i] = (re[i] * re[i] + im[i] * im[i]) / double(n);
        return m;
    }

    // first.json warm at idle, the spectrum of 2^16 samples (1.37 s) of its mono mix after 4 s: through the Places
    // camera `cam`, or (cam < 0) the reference's view -1 - cam; voices on or off; free: on a free rev instead (from 1 s
    // after the floor)
    std::vector<double> heardAt(int cam, bool voices, bool free, int ground = -1)
    {
        Bench b("first");
        b.write("spec.voices.model", voices ? 1 : 0);
        if (ground >= 0)
            sound(b, "ground", ground);
        if (cam >= 0)
            sound(b, "camera", cam);
        else
        {
            sound(b, "model", 0);
            sound(b, "view", -1 - cam);
        }
        // held warm as tee-render's "warm" scenarios hold it (host/include/tee/Warm.h): the coolant at the thermostat,
        // so the fan runs as it does in p-idle-warm
        auto hold = [&] {
            b.write("heat.tCool", 368.0);
            b.write("heat.tOil", 378.0);
            b.write("heat.tSurf", 455.0);
            b.write("heat.warm", 1.0);
            b.write("heat.warmS", 1.0);
        };
        hold();
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(1.0, hold);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(4.0, hold);
        if (free)
        {
            b.ctl().throttle = 1.0f;
            b.play(1.0, hold);
        }
        std::vector<float> x;
        b.play(1.5, [&] {
            hold();
            for (std::size_t i = 0; i < b.left().size(); ++i)
                x.push_back(0.5f * (b.left()[i] + b.right()[i]));
        });
        return spectrum(x, 16);
    }

    const double kHz = Bench::kRate / 65536.0;

    // The power above 250 Hz, dB
    double highs(const std::vector<double>& m)
    {
        double p = 0.0;
        for (std::size_t i = std::size_t(250.0 / kHz); i < m.size(); ++i)
            p += m[i];
        return 10.0 * std::log10(p + 1e-30);
    }

    // The strongest tone above 300 Hz that the voices make: a peak standing 15 dB over its neighbours (the median of
    // 0.8 to 1.25 of its frequency) and 6 dB over the same bins without the voices; dB of its bins, and where
    double voiceTone(const std::vector<double>& on, const std::vector<double>& off, double& hz)
    {
        double best = -300.0;
        hz = 0.0;
        std::vector<double> nb;
        for (std::size_t i = std::size_t(300.0 / kHz); i < std::size_t(16000.0 / kHz); ++i)
        {
            if (on[i] < on[i - 1] || on[i] < on[i + 1])
                continue;
            nb.clear();
            for (std::size_t j = std::size_t(double(i) * 0.8); j < std::size_t(double(i) * 1.25); ++j)
                if (j + 3 < i || j > i + 3)
                    nb.push_back(on[j]);
            std::nth_element(nb.begin(), nb.begin() + std::ptrdiff_t(nb.size() / 2), nb.end());
            const double p = on[i - 1] + on[i] + on[i + 1];
            const double q = off[i - 1] + off[i] + off[i + 1];
            const double db = 10.0 * std::log10(p + 1e-30);
            if (10.0 * std::log10(on[i] / (nb[nb.size() / 2] + 1e-30)) > 15.0 && p > 4.0 * q && db > best)
            {
                best = db;
                hz = double(i) * kHz;
            }
        }
        return best;
    }
}

namespace
{
    // Package M's voices through Places against the same build through the reference's matching view (Side with
    // Side, Rear with Rear, Driver with Cabin; the reference's mix is what M staged the voices in), held warm as
    // p-idle-warm is (368 K: since f074ab47 the fan comes on at 373 K, so it is off here; the numbers below had it on). Their share of what is heard above 250 Hz (voices on over off) within a
    // camera's tolerance of the reference's; their strongest tone above 300 Hz (15 dB over its neighbours, 6 dB over
    // the same bins without them) against the engine's own highs (the mix above 250 Hz without the voices) no worse
    // than the reference's by more than it; and on a free rev none of theirs within 8 dB of the engine's highs.
    // Measured after the tank's wall (Places / the reference): Side +18.6 / +17.7 dB, the fan's 560 Hz 8.3 / 7.0 dB
    // over the engine's highs; Rear +8.6 / +4.4, 5.6 / 8.1 under; Driver +19.6 / +11.8, 9.4 / 1.4 over; on a rev, none.
    // Without the wall (a still idle, the fan off) Side had a share of +12.2 dB against +3.8 and the pump's 760 Hz
    // 9.5 dB over the engine's highs. The fan's own level is package M's
    void voicesHeld(int cams)
    {
        const int places[] = {2, 1, 4};
        const int refs[] = {2, 1, 4};
        const char* names[] = {"Side", "Rear", "Driver / Cabin"};
        // the tolerance by camera: Side 3 dB; Rear 6 (the fit's worst residual, the bay in REAR: 6.6 dB); the cabin 9,
        // open: its firewall passes the fan's 560 Hz some 8 dB more than the reference's cabin does (L's next)
        const double tol[] = {3.0, 6.0, 9.0};
        for (int k = 0; k < cams; ++k)
        {
            const auto pOn = heardAt(places[k], true, false), pOff = heardAt(places[k], false, false);
            const auto rOn = heardAt(-1 - refs[k], true, false), rOff = heardAt(-1 - refs[k], false, false);
            const double sP = highs(pOn) - highs(pOff);
            const double sR = highs(rOn) - highs(rOff);
            double hzP = 0.0, hzR = 0.0;
            const double under = highs(pOff) - voiceTone(pOn, pOff, hzP);
            const double underR = highs(rOff) - voiceTone(rOn, rOff, hzR);
            std::printf("%-15s idle: the voices' share above 250 Hz %+.1f dB through Places, %+.1f through the reference; "
                        "their strongest tone %.0f Hz, %.1f dB under the engine's highs (the reference's %.0f Hz, %.1f)\n",
                        names[k], sP, sR, hzP, under, hzR, underR);
            CHECK(std::fabs(sP - sR) < tol[k]);
            // the path adds no tone (a tone 12 dB under the engine's highs is under them either way); the voices' own
            // levels are M's (8 dB: M's test)
            CHECK(under > std::min(underR - tol[k], 12.0));
            const auto fOn = heardAt(places[k], true, true), fOff = heardAt(places[k], false, true);
            double hzF = 0.0;
            const double fUnder = highs(fOff) - voiceTone(fOn, fOff, hzF);
            if (hzF > 0.0)
                std::printf("%-15s free rev: the voices' share %+.1f dB, their strongest tone %.0f Hz, %.1f dB under the engine's highs\n",
                            names[k], highs(fOn) - highs(fOff), hzF, fUnder);
            else
                std::printf("%-15s free rev: the voices' share %+.1f dB, no tone of theirs stands out\n", names[k],
                            highs(fOn) - highs(fOff));
            CHECK(fUnder > 8.0);            // on a rev the engine's highs are 20 to 30 dB up: none of theirs stands out
        }
    }
}

TEST_CASE("the voices through Places: their share is the reference view's, no tone of theirs over the engine", "[listen][engine][nightly]")
{
    voicesHeld(3);
}

TEST_CASE("the voices through Places, quick: at Side (first.json's camera)", "[listen][engine][sim]")
{
    voicesHeld(1);
}

namespace
{
    // The octave bands 250 Hz to 8 kHz, each against the 125 Hz band (dB): a camera's tilt, whatever its level
    std::vector<double> tilt(const std::vector<double>& m)
    {
        auto band = [&](double c) {
            double p = 0.0;
            for (std::size_t i = std::size_t(c / 1.41421356 / kHz); i < std::size_t(c * 1.41421356 / kHz) && i < m.size(); ++i)
                p += m[i];
            return 10.0 * std::log10(p + 1e-30);
        };
        const double ref = band(125.0);
        std::vector<double> t;
        for (double c : {250.0, 500.0, 1000.0, 2000.0, 4000.0, 8000.0})
            t.push_back(band(c) - ref);
        return t;
    }

    // The engine alone (no voices) at idle through a Places camera against the reference's view it was fitted on:
    // each octave's tilt within `tol` dB of the reference's (`tol500` at 500 Hz, where the ground's first notch falls)
    void tiltHeld(const char* name, int cam, int view, int ground, double tol, double tol500, std::size_t bands = 6)
    {
        const auto p = tilt(heardAt(cam, false, false, ground));
        const auto r = tilt(heardAt(-1 - view, false, false));
        std::printf("%-30s the engine alone, Places minus the reference's view, dB (250 Hz to 8 kHz, each against 125 Hz):", name);
        for (std::size_t i = 0; i < p.size(); ++i)
            std::printf(" %+.1f", p[i] - r[i]);
        std::printf("\n");
        for (std::size_t i = 0; i < p.size() && i < bands; ++i)
            CHECK(std::fabs(p[i] - r[i]) < (i == 1 ? tol500 : tol));
    }
}

// The engine's tilt by camera, held warm at idle (measured: Tailpipe -1.4 -5.6 -3.6 -2.0 -2.1 -1.2; Side with no
// ground -0.2 -0.2 +1.1 +3.1 +5.2 +3.6, on asphalt -2.1 -8.1 +0.4 +2.3 +2.2 -1.4; Engine bay +0.9 -2.8 +0.9 +1.2 +1.3
// +1.7; Rear -1.0 -3.7 -7.4 -0.8 0.0 -2.9; Driver, since the firewall's mass law, +0.1 +0.6 +3.9 +1.0 -6.5 -12.4,
// before it +0.4 +0.5 +1.4 -6.5 -19.1 -32.3). Tolerances: 7 dB (some 2 dB over the worst reading, the voices and the
// engines still moving); 9 to 10 at 500 Hz where there is ground (its first notch falls near 600 Hz: the reference
// has no ground); Rear 9: not a finding but the camera (the bay shaded by the body and the ground's notch near 1 kHz,
// against a REAR whose bay no geometry gives). The Driver 9 to 4 kHz; at 8 kHz it is 12 dB under the reference's
// CABIN, which hears the bay unfiltered (0.06 of it) where Places brings it through the firewall's mass law
TEST_CASE("the engine's tilt through Places, quick: Tailpipe, and Side without the ground, against the reference's views", "[listen][engine][sim]")
{
    tiltHeld("Tailpipe / Exhaust", 0, 0, -1, 7.0, 9.0);
    tiltHeld("Side (ground None) / Side", 2, 2, 2, 7.0, 7.0);
}

TEST_CASE("the engine's tilt through Places: every fitted camera against the reference's view", "[listen][engine][nightly]")
{
    tiltHeld("Tailpipe / Exhaust", 0, 0, -1, 7.0, 9.0);
    tiltHeld("Side (ground None) / Side", 2, 2, 2, 7.0, 7.0);
    tiltHeld("Side (asphalt) / Side", 2, 2, 0, 7.0, 10.0);
    tiltHeld("Engine bay / Engine", 3, 3, -1, 7.0, 9.0);
    tiltHeld("Rear / Rear (the camera: see listen.md)", 1, 1, -1, 9.0, 9.0);
    tiltHeld("Driver / Cabin (to 4 kHz)", 4, 4, -1, 9.0, 9.0, 5);
}

TEST_CASE("explore: the auto level by camera on four builds", "[listen][engine][.explore]")
{
    for (const char* name : {"first", "archetypes/kei-660-triple-turbo", "archetypes/v12-65", "archetypes/tractor-15-inline-six"})
        for (int c : {1, 4})
            for (int on = 0; on < 2; ++on)
            {
                Bench b(name);
                sound(b, "camera", c);
                sound(b, "autoLevel", on);
                const Rev r = freeRev(b);
                std::printf("%-34s %-6s %-4s idle %6.1f  rev typical %6.1f  largest %6.1f dB  auto gain %+.1f\n", name,
                            c == 1 ? "Rear" : "Driver", on ? "auto" : "true", 20.0 * std::log10(r.idle),
                            20.0 * std::log10(r.rev), 20.0 * std::log10(r.revMax), b.tel("sound.autoGain"));
            }
}

TEST_CASE("the auto level after a start: the same idle whether the starter is heard or not", "[listen][engine][sim]")
{
    // The start must not set the exposure: the starter's crank (loud) or no starter at all (the first sound faint)
    // leave the idle at one gain. The engine catches some 0.5 s after the key; from 2 s on the two gains agree within
    // 1 dB, and from 3 s neither is held more than 3 dB off where the other settles (its gain at 8 s). Before the cure,
    // a start whose starter was not heard left the floor at the first faint sound (Q, rising 0.3 dB a second) and the
    // exposure on the catch's peak: +15.6 dB against +10.1 with the starter, 5.5 dB. Each gain's own drift toward its
    // 8 s value (the floor's settling: Q falls over about a second and rises 0.3 dB a second, some 1 dB from 4 s to
    // 8 s) is not the property and is not held
    std::vector<double> g[2];
    for (int k = 0; k < 2; ++k)
    {
        Bench b("first");
        sound(b, "autoLevel", 1);       // the auto level's own case: on Auto (true levels are the default since 27 Nov)
        b.write("spec.voices.starterLevel", k == 0 ? 0.0 : -60.0);
        b.write("spec.voices.rev", b.field("spec.voices.rev") + 1);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 32; ++i)
        {
            if (i == 7)
                b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
            b.play(0.25);
            g[k].push_back(b.tel("sound.autoGain"));
        }
    }
    std::printf("the gain after a start, starter heard / muted:");
    for (std::size_t i = 3; i < g[0].size(); i += 4)
        std::printf("  %.2f s %+.1f / %+.1f", 0.25 * double(i + 1), g[0][i], g[1][i]);
    std::printf("\n");
    for (std::size_t i = 7; i < g[0].size(); ++i)        // from 2 s
        CHECK(std::fabs(g[0][i] - g[1][i]) < 1.0);
    for (int k = 0; k < 2; ++k)
        for (std::size_t i = 11; i < g[k].size(); ++i)   // from 3 s
            CHECK(std::fabs(g[k][i] - g[1 - k].back()) < 3.0);
}

namespace
{
    // The rally five (its own spark cut and anti-lag) floored 4 s from idle and let go, as card G's clips run it, its
    // bangs Burned in the pipe (exhaust.bang 1, the default) or Carved (0): the body (the median of the 0.1 s windows'
    // rms, dBFS) over the lift, 7 to 9.5 s from the key. Another build, and its rev limiter's kind (-1 its own), as
    // card G's clips run the flat-plane V8 (a spark cut, 1)
    double liftBody(int bang, const char* name = "archetypes/inline-five-turbo-rally", int limiter = -1)
    {
        Bench b(name);
        sound(b, "autoLevel", 1);       // the auto level's own case: on Auto
        const int i = b.player().specIndex("exhaust.bang");
        REQUIRE(i >= 0);
        b.player().setSpec(static_cast<std::size_t>(i), double(bang), 0);
        if (limiter >= 0)
        {
            const int l = b.player().specIndex("ecu.limiter.kind");
            REQUIRE(l >= 0);
            b.player().setSpec(static_cast<std::size_t>(l), double(limiter), 0);
        }
        b.ctl().mode = 1;
        b.ctl().lever = 0;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        b.play(2.0);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(1.0);
        b.ctl().throttle = 1.0f;
        b.play(4.0);
        b.ctl().throttle = 0.0f;
        std::vector<double> rms;
        b.play(2.5, [&] {
            double p = 0.0;
            for (std::size_t k = 0; k < b.left().size(); ++k)
                p += 0.5 * (double(b.left()[k]) * b.left()[k] + double(b.right()[k]) * b.right()[k]);
            rms.push_back(p / double(b.left().size()));
        });
        // 0.1 s windows of 9 blocks
        std::vector<double> win;
        for (std::size_t k = 0; k + 9 <= rms.size(); k += 9)
        {
            double s = 0.0;
            for (std::size_t j = 0; j < 9; ++j)
                s += rms[k + j];
            win.push_back(10.0 * std::log10(s / 9.0 + 1e-30));
        }
        std::sort(win.begin(), win.end());
        return win[win.size() / 2];
    }
}

TEST_CASE("the auto level and the bangs: a burn in the pipe does not hold the body down", "[listen][engine][sim]")
{
    // A bang burned in the pipe is a burst of 1 to 4 ms: the exposure leaves it to the limiter (a part over twice the
    // parts' running 80th percentile does not raise P), as a real limiter takes a crack, so the body over a lift with
    // its anti-lag bangs stays where it is without them: Burned within 2 dB of Carved. Measured: before the rule,
    // Burned 6.4 dB under (each bang held the exposure 1.5 s, then released at 4 dB a second); with it, 1.2 dB over
    // (tee-render, card G's clip). The limiter takes the bangs: when it acts, 3.1 dB (median)
    const double carved = liftBody(0);
    const double burned = liftBody(1);
    std::printf("the rally five's lift, the body (median 0.1 s rms): Carved %.1f dBFS, Burned %.1f dBFS (%+.1f dB)\n", carved,
                burned, burned - carved);
    CHECK(burned > carved - 2.0);
}

TEST_CASE("the auto level and the bangs: the flat-plane V8's dense burns do not hold its body down", "[listen][engine][nightly]")
{
    // The V8 on a spark cut, as card G's clips run it: its burns come close together and stand less than four times
    // over the parts round them, so the level's percentile alone took them for the body. While a burn is alight (the
    // exhaust's bangHeat, held while its sound is on its way), a part over twice the parts' median is a burst.
    // Burned within 2 dB of Carved
    const double carved = liftBody(0, "archetypes/flat-plane-v8-45", 1);
    const double burned = liftBody(1, "archetypes/flat-plane-v8-45", 1);
    std::printf("the flat-plane V8's lift, the body (median 0.1 s rms): Carved %.1f dBFS, Burned %.1f dBFS (%+.1f dB)\n",
                carved, burned, burned - carved);
    CHECK(burned > carved - 2.0);
}

namespace
{
    // The output's samples, the left channel's, over a stretch
    std::vector<float> samplesOf(Bench& b, double seconds)
    {
        std::vector<float> out;
        std::vector<float> l(48);
        std::vector<float> r(48);
        for (int i = 0; i < int(seconds * 1000.0 + 0.5); ++i)
        {
            b.player().process(l.data(), r.data(), 48);
            out.insert(out.end(), l.begin(), l.end());
        }
        return out;
    }

    // Its sharpest corner between two times (ms): the largest second difference
    double corner(const std::vector<float>& x, double fromMs, double toMs)
    {
        double m = 0.0;
        for (std::size_t i = std::max<std::size_t>(2, std::size_t(fromMs * 48.0)); i < std::min(x.size(), std::size_t(toMs * 48.0)); ++i)
            m = std::max(m, std::fabs(double(x[i]) - 2.0 * x[i - 1] + x[i - 2]));
        return m;
    }
}

TEST_CASE("a model switched or a layout written while the engine idles does not tick at the fade's end", "[listen][engine][sim]")
{
    // The remake is made at the quiet of the engine's fade, whose gain comes before the place's reflections and the limiter's
    // look-ahead; emptied there, still sounding, the output fell to nothing in a sample: first.json's sharpest corner 20 to 36
    // times its idle's own, the big block's 3 to 8 (docs/handoffs/s1-seat-duration.md, section 9). The limits: twice the
    // worst of 24 presses as mended (what is left is the new engine's first sound arriving), and the engine's own
    for (const auto& [build, limit] : {std::pair<const char*, double>{"first", 7.0}, {"archetypes/big-block-74-pushrod-v8", 1.5}})
    {
        Bench b(build);
        b.start(1.0);
        b.play(1.5);
        const std::size_t pin = std::size_t(b.player().specIndex("engine.pin"));
        const double pin0 = b.player().spec(pin, 1);
        std::string error;
        double null = 0.0;
        double worst = 0.0;
        for (int press = 0; press < 5; ++press)
        {
            const double was = corner(samplesOf(b, 0.3), 0.0, 300.0);
            // (the null first; then switches of two packages and a layout's field, at moments that fall where they fall)
            const char* what = press == 0 ? "nothing" : press % 3 == 1 ? "valve.model" : press % 3 == 2 ? "exhaust.model" : "engine.pin";
            const double made = b.field("nMade");
            if (press > 0 && press % 3 != 0)
                REQUIRE(b.player().setSpec(what, b.field(std::string("spec.") + what) > 0.0 ? 0.0 : 1.0, error));
            else if (press > 0)
                b.player().setSpec(pin, b.player().spec(pin, 1) == pin0 ? pin0 + 15.0 : pin0, 1);
            const auto x = samplesOf(b, 0.2);
            CHECK(b.field("nMade") - made == (press > 0 ? 1.0 : 0.0));
            // (a switch is made 6 ms after its press; a layout once it has rested 150 ms)
            const double sharp = press % 3 == 0 && press > 0 ? corner(x, 154.0, 172.0) : corner(x, 5.0, 20.0);
            INFO(build << ", press " << press << ", " << what << ": " << sharp / was << " times the idle's own");
            if (press == 0)
                null = sharp / was;
            else
                worst = std::max(worst, sharp / was);
            CHECK(sharp < (press == 0 ? 1.5 : limit) * was);
            b.play(0.8);
        }
        std::printf("the fade's end, %s: the sharpest corner %.1f times the idle's own over 4 remakes, %.1f with none\n", build, worst, null);
    }
}

TEST_CASE("a fault still empties the listener's stores, though a remake is waiting for the fade", "[listen][engine][sim]")
{
    // A crank speed that is not a number while a model switch waits for its quiet: the engine is put at rest and made
    // afresh in that call, and there the place's reflections and the limiter's look-ahead are emptied as before. (Its ring's
    // place tells: from the start again, it stands after a call where that call's samples put it: 96, and the 48 the
    // resampler, emptied too, is filled ahead with)
    Bench b("first");
    b.start(1.0);
    std::vector<float> l(48);
    std::vector<float> r(48);
    const auto ring = [&] { return b.field("listen.laW"); };
    // (to where the ring is not at its start before the call, so that emptied and not emptied differ)
    b.play(1.0);
    b.player().process(l.data(), r.data(), 7);
    const double before = ring();
    REQUIRE(before != 0.0);
    std::string error;
    const double faults = b.field("faults");
    REQUIRE(b.player().setSpec("valve.model", 0.0, error));
    b.write("crank.omega", std::nan(""));
    b.player().process(l.data(), r.data(), 48);
    CHECK(b.field("faults") - faults == 1.0);
    const double after = ring();
    INFO("the ring stood at " << before << " of " << b.field("listen.laD") << ", and stands at " << after);
    CHECK(after == 144.0);
    bool finite = true;
    for (float s : samplesOf(b, 0.3))
        finite = finite && std::isfinite(s);
    CHECK(finite);
    // and it starts and sounds again
    b.start(1.0);
    double peak = 0.0;
    for (float s : samplesOf(b, 0.3))
    {
        finite = finite && std::isfinite(s);
        peak = std::max(peak, double(std::fabs(s)));
    }
    CHECK(finite);
    CHECK(peak > 0.005);
    CHECK(peak < 0.9);
    CHECK(b.field("faults") - faults == 1.0);
}

TEST_CASE("an engine made at rest starts from an empty listener", "[listen][engine][sim]")
{
    // (stopped and silent, a new layout is made at once: nothing of the last sound may wait in the place's reflections or
    // the limiter's look-ahead for the next start. The two are marked, where nothing is rendered to write over it)
    Bench b("first");
    b.start(0.3);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
    for (int i = 0; i < 40 && b.field("sounding") != 0.0; ++i)
        b.play(0.5);
    REQUIRE(b.field("sounding") == 0.0);
    b.write("listen.laW", 5.0);
    b.write("listen.plc.lp[0].s", 0.5);
    std::string error;
    REQUIRE(b.player().setSpec("engine.layout", b.field("spec.engine.layout") == 0.0 ? 1.0 : 0.0, error));
    b.play(0.05);
    CHECK(b.field("listen.laW") == 0.0);
    CHECK(b.field("listen.plc.lp[0].s") == 0.0);
}
