// tests/sim/exhaust/TailJunctionTest.cpp: a tail's bore typed while the engine idles, heard after it: the junction before
// the tail and the open end's design moving through each control step while the area moves (sim/exhaust/duct.fm Duct::zJ,
// network.fm's junctions and XNet::read, slots.fm areaLoss, ends.fm XEnd::design and moveOn). Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    // The engine idling (the bench), its tails' bore stated at `bore` from the start (a move off 0 would rebuild), the
    // starter held `pre` samples longer; at 4 s, if typed, the bore written 4/3 of itself in one write. The sharpest
    // corner |x - 2 x1 + x2| of either ear from 4 s to 9 s
    // (app: the application's engine, reset(rate) then the build, as a fresh open draws its cylinders' biases; else the
    // engine this harness has always drawn, reset(), the build, reset(rate, true): HEAT's docs/handoffs/heat-seeds.md)
    double cornerAfter(EnginePlayer& p, const std::string& file, double bore, int pre, bool typed, bool app = false)
    {
        EngineBuild b = test::engineBuild(p, file);
        const std::size_t n = b.values.count("exhaust.tailD") != 0 ? b.values["exhaust.tailD"].size() : 2;
        b.values["exhaust.tailD"] = std::vector<double>(std::max<std::size_t>(n, 1), bore);
        if (app)
        {
            p.reset(48000.0);
            applyBuild(p, b);
        }
        else
        {
            p.reset();
            applyBuild(p, b);
            p.reset(48000.0, true);
        }
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(512), r(512);
        c.ignition = EnginePlayer::kIgnitionStart;
        for (int i = 0; i < pre; i += 80)
            p.process(l.data(), r.data(), 80);
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long k0 = 0;
        const int k4 = static_cast<int>(4.0 * 48000.0 / 512.0);
        for (int k = 0; k < static_cast<int>(9.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            if (typed && k == k4)
            {
                std::string error;
                REQUIRE(p.setSpec("exhaust.tailD", bore * 4.0 / 3.0, error));
            }
            p.process(l.data(), r.data(), 512);
            for (int i = 0; i < 512; ++i, ++k0)
                for (int s = 0; s < 2; ++s)
                {
                    const double x = s == 0 ? l[static_cast<std::size_t>(i)] : r[static_cast<std::size_t>(i)];
                    if (k0 >= 2 && t >= 4.0)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    last[s][1] = last[s][0];
                    last[s][0] = x;
                }
        }
        return most;
    }

    // A three-pass muffler (exhaust.mufKind 3) on first, the main pipe's bore stated 0.055 and typed 4/3 at 4 s, at idle
    // on the bench or held at 3000 rpm at half throttle on the engine dyno: the sharpest corner from 4 s to 9 s (VER-G's
    // drive, 24 Dec), the starter held `pre` samples longer
    double cornerThreePass(EnginePlayer& p, bool held, int pre, bool typed)
    {
        EngineBuild b = test::engineBuild(p, "first");
        b.values["exhaust.mufKind"] = std::vector<double>(2, 3.0);
        b.values["exhaust.mainD"] = std::vector<double>(2, 0.055);
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        EnginePlayer::Controls& c = p.controls();
        c.mode = held ? 2 : EnginePlayer::kModeBench;
        c.dynoSpeed = held ? static_cast<float>(3000.0 * 0.10471976) : 0.0f;
        c.throttle = held ? 0.5f : 0.0f;
        std::vector<float> l(512), r(512);
        c.ignition = EnginePlayer::kIgnitionStart;
        for (int i = 0; i < pre; i += 80)
            p.process(l.data(), r.data(), 80);
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long k0 = 0;
        const int k4 = static_cast<int>(4.0 * 48000.0 / 512.0);
        for (int k = 0; k < static_cast<int>(9.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            if (typed && k == k4)
            {
                std::string error;
                REQUIRE(p.setSpec("exhaust.mainD", 0.055 * 4.0 / 3.0, error));
            }
            p.process(l.data(), r.data(), 512);
            for (int i = 0; i < 512; ++i, ++k0)
                for (int s = 0; s < 2; ++s)
                {
                    const double x = s == 0 ? l[static_cast<std::size_t>(i)] : r[static_cast<std::size_t>(i)];
                    if (k0 >= 2 && t >= 4.0)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    last[s][1] = last[s][0];
                    last[s][0] = x;
                }
        }
        return most;
    }

    void threePassOver(bool held, const std::vector<int>& starts, double bound)
    {
        EnginePlayer* p = test::enginePlayer(48000.0).release();
#if !defined(__linux__)
        bound = 3.0;   // (not drawn on this platform: see the case's head)
#endif
        double worst = 0.0;
        for (const int pre : starts)
        {
            const double x = cornerThreePass(*p, held, pre, true) / std::max(cornerThreePass(*p, held, pre, false), 1.0e-12);
            std::printf("a three-pass muffler, the main bore typed 4/3 %s, %d samples into the beat: %.4f times left alone\n",
                        held ? "held at 3000 rpm" : "at idle", pre, x);
            worst = std::max(worst, x);
            INFO((held ? "held at 3000 rpm, " : "at idle, ") << pre << " samples into the beat");
            CHECK(x < bound);
        }
        std::printf("a three-pass muffler %s: the worst %.4f against %.2f\n", held ? "held at 3000 rpm" : "at idle", worst, bound);
    }

    struct Engine
    {
        const char* file;
        double bore;    // its tails' bore, m (first.json's case's 45 mm; the others their own as they run)
        double bound;   // on Linux, drawn from the mend's own 75 starts (below)
    };

    void typedOver(const std::vector<Engine>& engines, const std::vector<int>& starts, bool app = false)
    {
        EnginePlayer* p = test::enginePlayer(48000.0).release();
        for (const Engine& e : engines)
        {
#if defined(__linux__)
            const double bound = e.bound;
#else
            const double bound = 3.0;   // (not drawn on this platform: the old 3; see the case's head)
#endif
            double worst = 0.0;
            int over = 0;
            for (const int pre : starts)
            {
                const double alone = cornerAfter(*p, e.file, e.bore, pre, false, app);
                const double typed = cornerAfter(*p, e.file, e.bore, pre, true, app);
                const double x = typed / std::max(alone, 1.0e-12);
                std::printf("the tail bore typed 4/3 at 4 s, %s, %d samples into the beat: %.4f times the engine left alone\n",
                            e.file, pre, x);
                worst = std::max(worst, x);
                over += x >= bound ? 1 : 0;
                INFO(e.file << ", " << pre << " samples into the beat");
                CHECK(x < bound);
            }
            std::printf("%s: the worst %.4f over %zu starts, %d at or over %.2f\n", e.file, worst, starts.size(), over, bound);
        }
    }
}

// A tail's bore typed while idling: on the tree as it was (the open end's mend in, g-solve-open), what was left was two
// sources each stepping once a control step while the bore glides, the junction before the tail seeing the tail's area
// (its impedance, its area loss) and the open end's reflection and exit losses redesigned from the bore (G, 23 Dec, by
// holding each at its old value: first 2.94 -> 2.74 held the junction, 2.55 the end, 1.44 both). Now both move through
// each control step a sample at a time while the area moves; at rest, as before, to the bit.
// Measured 24 Dec over 75 starts 80 samples apart (the median; the highest): the tip of 24 Dec (5d99c215's sim) first 3.18
// (70 of 75 at 3 or over), the roadster 1.34, the hot vee 2.32; with the mend 1.45 (1.68), 1.33 (1.42), 1.12 (1.37).
// The bounds are drawn from the mend's own 75 by the week's rule, the larger of mean + 6 sd and 1.5 times the highest:
// first 2.51, the roadster 2.12, the hot vee 2.06 (Linux alone; on macOS and Windows the old 3, NOT drawn, until a
// [soak-all] that goes for its own reason prints their starts; the case prints every one). 3 was not enough: with the
// open end's part taken out first reads 2.62 (its highest 2.94) and fails none at 3, 60 of 75 at 2.51; with the
// junction's part taken out first 2.69 and the hot vee 2.33, 75 of 75 and 70 of 75 over their bounds (6 of 75 at 3).
// (The hot vee's figures were read with its turbines on one scroll each: twin-scroll-feed.md.)
TEST_CASE("a tail bore typed while idling is not heard over a whole cycle", "[exhaust][engine][junction][nightly]")
{
    std::vector<int> every;
    for (int pre = 0; pre < 75 * 80; pre += 80)
        every.push_back(pre);
    typedOver({{"first", 0.045, 2.51}, {"archetypes/twin-cam-roadster-18", 0.050, 2.12},
               {"archetypes/twin-turbo-hot-vee-v8-40", 0.064, 2.06}}, every);
}

// The same on first at one moment of the cycle, on the application's engine (the default tier's share of the case
// above), at its drawn bound. By day one moment is what the claim needs (VER3's day rule, 30 s a case: five took 34 s):
// measured 30 Dec on the application's engine at the five moments the day case had (0, 1200, 2400, 3600, 4800 samples
// in), first's tail typed 4/3 reads 1.42 to 1.55 times left alone; with the spreading of bc07e8f6 taken out (the
// junction's and the end's step once a control step again) 3.13 to 3.39 at all five; with the end's part alone out 2.61
// to 2.87, the junction's alone 2.72 to 2.97: each red at all five. Of the five, 3600 is where the weaker part reads
// highest (the end's 2.84, the junction's 2.97; unbroken 1.49). On the engine this harness has always drawn, the parts
// alone are red at only 2 and 3 of the five (2.31 to 2.58, 2.40 to 2.59): so the application's engine, by day. The
// other moments are the night's: the case above's 75 starts, 80 samples apart, hold all five of them
TEST_CASE("a tail bore typed while idling is not heard as a tick at one moment", "[exhaust][engine][junction][part-2]")
{
    typedOver({{"first", 0.045, 2.51}}, {3600}, true);
}

// A size typed on a three-pass muffler (VER-G, 24 Dec 13:38Z: the case the first filings lacked). In the three-pass branch
// shape() adds each turn's loss to the junction's after XBuild::areaLoss; with the area losses ramped while a size moved
// (the first filings, taken out since) nothing reset it, and the loss piled up and was dropped at the landing: a click.
// Measured 24 Dec over ten starts 80 samples apart, the main pipe's bore 0.055 m typed 4/3 at 4 s, against the same
// start left alone: at idle the tip 1.13 (highest 1.19), this patch 1.16 (1.20), with the ramp back 3.81 (3.93); held
// at 3000 rpm at half throttle the tip 0.97 (1.75), this patch 0.98 (1.75), with the ramp back 7.12 (7.64). The bounds
// are drawn from this patch's own ten by the week's rule, the larger of mean + 6 sd and 1.5 times the highest: 1.81 at
// idle, 2.63 held (Linux alone; elsewhere 3, not drawn). (On the rally five's straight-through muffler, one of the
// builds whose losses act, the ramp made no difference: 1.53 with it, 1.57 without, the tip 1.54: no row there.)
TEST_CASE("a size typed on a three-pass muffler is not heard as a tick: idle and held at 3000 rpm",
          "[exhaust][engine][junction][nightly]")
{
    std::vector<int> ten;
    for (int pre = 0; pre < 10 * 80; pre += 80)
        ten.push_back(pre);
    threePassOver(false, ten, 1.81);
    threePassOver(true, ten, 2.63);
}

// The same at idle from one start (the default tier's share of the case above), at its drawn bound
TEST_CASE("a size typed on a three-pass muffler at idle is not heard as a tick", "[exhaust][engine][junction][part-2]")
{
    threePassOver(false, {0}, 1.81);
}
