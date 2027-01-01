// tests/sim/exhaust/RebuildKindTest.cpp: a muffler typed to another kind on a running engine is the one built from the
// start (sim/exhaust/slots.fm, the three-pass's pipes unpacked on every build). Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <map>
#include <random>
#include <string>
#include <vector>

using namespace tee;

// 24 Dec: a rebuild reuses the muffler's slots, and packOn was put to 0 only at configure, so the chambered muffler (which
// packs its slots +0 and +2) typed to a three-pass (unpacked) kept its packing: on first, packOn 1 on pipes 53 and 55
// where the three-pass built from the start has 0, its sound some 2.5 to 3.2 times the chambered's sharpest step where
// the one built from the start makes 17 to 25. Here every pipe's packing, scattering and wall flags, built by the write
// against built from the start, half a second on
TEST_CASE("a muffler typed to a three-pass is the one built from the start: its packing",
          "[exhaust][engine][rebuild][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    std::map<std::string, double> got[2];
    for (int w = 0; w < 2; ++w)
    {
        EngineBuild b = test::engineBuild(*p, "first");
        if (w == 0)
            b.values["exhaust.mufKind"] = std::vector<double>(2, 3.0);
        p->reset();
        applyBuild(*p, b);
        p->reset(48000.0, true);
        EnginePlayer::Controls& c = p->controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        for (int k = 0; k < 450; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            if (w == 1 && k == 400)
            {
                // (both sides' kind: setSpec(path, v) writes the first alone)
                const int ix = p->specIndex("exhaust.mufKind");
                REQUIRE(ix >= 0);
                p->setSpec(static_cast<std::size_t>(ix), 3.0, 0);
                p->setSpec(static_cast<std::size_t>(ix), 3.0, 1);
            }
            p->process(l.data(), r.data(), 480);
        }
        for (int i = 0; i < 400; ++i)
            for (const char* f : {"packOn", "backOn", "wallOn"})
            {
                const std::string path = "exh.b.net.d[" + std::to_string(i) + "]." + f;
                double v = 0.0;
                std::string error;
                if (p->instance().read(p->schema(), path, v, error))
                    got[w][path] = v;
            }
    }
    int differ = 0;
    for (const auto& [path, v] : got[0])
    {
        const auto u = got[1].find(path);
        if (u == got[1].end() || u->second != v)
        {
            std::printf("  %s: built from the start %.0f, by the write %.0f\n", path.c_str(), v,
                        u == got[1].end() ? -1.0 : u->second);
            ++differ;
        }
    }
    std::printf("first.json, mufKind 3 typed at 4 s against built so: %d of %zu flags differ\n", differ, got[0].size());
    CHECK(got[0].size() > 100);
    CHECK(differ == 0);
}

namespace
{
    struct Built
    {
        std::map<std::string, double> flags;
        double rms[3] = {0.0, 0.0, 0.0};     // 0.5 to 1 s after the write, 2.5 to 3 s after it, and 5 to 5.5 s (a
        double corner[3] = {0.0, 0.0, 0.0};  // run of 950 blocks alone)
    };

    // first (or the hot vee) with `key` at `from` (both sides) from the start, typed to `to` at 4 s if typed (else built
    // with `to`); nudge: the walls that many kelvin warmer at 4 s (the floor). Read at 5 s: the used pipes' flags; and
    // the sound in two windows
    // (a switch's fixed figures, set alike in both runs: the crossover's for the post pipe's rows)
    std::vector<std::pair<std::string, double>> baseValues;

    // (seed: noise.rs written after the reset and before the first block, by HEAT's recipe (docs/handoffs/heat-seeds.md),
    // so a typed run and a built one share their draws and each cylinder's bias, and two seeds are two independent pairs;
    // a nudge of the walls is not: one stream, the sharpest step on the same block. 0 leaves the init's. hold: the dyno
    // held at that speed from the key's end, 0 for the idle)
    Built builtSo(EnginePlayer& p, const char* file, const char* key, double from, double to, bool typed, double seed = 0.0,
                  float hold = 0.0f, int blocks = 700)
    {
        EngineBuild b = test::engineBuild(p, file);
        for (const auto& [k, v] : baseValues)
            b.values[k] = std::vector<double>(2, v);
        b.values[key] = std::vector<double>(2, typed ? from : to);
        if (seed > 0.0)
        {
            // (another engine off the line: the cylinders' biases redrawn by the seed before the first block)
            p.reset();
            applyBuild(p, b);
            p.reset(48000.0, true);
            std::string error;
            REQUIRE(p.instance().write(p.schema(), "noise.rs", seed, error));
        }
        else
        {
            // (the application's engine: reset(rate), then the build, as a fresh open and the census do; another order
            // draws other biases, HEAT's table in docs/handoffs/heat-seeds.md)
            p.reset(48000.0);
            applyBuild(p, b);
        }
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        Built out;
        double e[3] = {0.0, 0.0, 0.0};
        float x1 = 0.0f, x2 = 0.0f;
        for (int k = 0; k < blocks; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            if (hold > 0.0f && k >= 100)
                c.holdSpeed = hold;
            if (typed && k == 400)
            {
                // (both sides: setSpec(path, v) writes the first alone)
                const int ix = p.specIndex(key);
                REQUIRE(ix >= 0);
                p.setSpec(static_cast<std::size_t>(ix), to, 0);
                p.setSpec(static_cast<std::size_t>(ix), to, 1);
            }
            p.process(l.data(), r.data(), 480);
            const int win = k >= 450 && k < 500 ? 0 : (k >= 650 && k < 700 ? 1 : (k >= 900 && k < 950 ? 2 : -1));
            for (int i = 0; i < 480; ++i)
            {
                if (win >= 0)
                {
                    e[win] += static_cast<double>(l[i]) * l[i];
                    out.corner[win] = std::max(out.corner[win], std::fabs(static_cast<double>(l[i]) - 2.0 * x1 + x2));
                }
                x2 = x1;
                x1 = l[i];
            }
            if (k != 499)
                continue;
            for (int i = 0; i < 400; ++i)
            {
                std::string error;
                double used = 0.0;
                if (!p.instance().read(p.schema(), "exh.b.net.dUse[" + std::to_string(i) + "]", used, error))
                    continue;
                out.flags["dUse[" + std::to_string(i) + "]"] = used;
                if (used == 0.0)
                    continue;
                for (const char* f : {"packOn", "backOn", "wallOn"})
                {
                    double v = 0.0;
                    if (p.instance().read(p.schema(), "exh.b.net.d[" + std::to_string(i) + "]." + f, v, error))
                        out.flags["d[" + std::to_string(i) + "]." + f] = v;
                }
            }
        }
        for (int w = 0; w < 3; ++w)
            out.rms[w] = std::sqrt(e[w] / (50.0 * 480.0));
        c.holdSpeed = 0.0f;
        return out;
    }
}

// The lead, 24 Dec 19:15Z and 19:40Z (and VER-G's rows, 25 Dec): the fault's shape is "a flag put right only at
// configure", and the property is that a build's sound is the build's, not its history's. Every switch a rebuild makes,
// set from the start to one and typed to another at 4 s, against the other from the start, on each of N engines (a typed
// run and a built one on the same; the first the application's engine, as a fresh open draws it, and N - 1 other engines
// off the line, their seeds before the first block: HEAT's docs/handoffs/heat-seeds.md): every used pipe's flags the
// same, exactly, on every seed; and the sound the build's, as the mean over the seeds of typed over built, in two windows
// (0.5 to 1 s after the write, and settled, 2.5 to 3 s). The hot vee runs with the dyno held at 1500 rpm: at its idle it
// fails the 10 % bound against itself (HEAT).
// THE LAW (g-rebuild-row-hold, 1 Jan; the lead's 01:37Z): what the row must catch is a part that a rebuild did NOT
// switch: the typed engine is then the one built with the old value. What it must not catch is two draws of one engine.
// The flags catch a flag not switched with no noise at all: on 42 of these 45 rows a part not switched differs in a used
// flag on every seed. The sound is for the rest, and for what no flag shows. The seeds are fixed, so a night's reading is
// fixed for a sim, and a change to the sim redraws every sample: "red by chance" is over sims, reckoned from the seeds'
// own spread.
// THE MEASURE (1 Jan, 48 seeds a row, all 45 rows, on ce7e9cf2's sim d872f13f and on the turbo window's faccf7a1:
// probes/g-row-45x24.txt and g-row-45x48.txt; VER-S drew seeds 0 to 23 again on its own machine, the same to 5e-6):
// flags 0 on every row and seed. One row sits within two of its spreads of a bound: first's
// bypass 0 to 1, its sharpest step in both windows (0.85 to 0.94 a mean, 0.19 to 0.25 a seed). That is not the
// rebuild: it is the muffler's and the bypass's walls designed again as their gas drifts (Duct::wall, pipes 57, 58 and
// 62 with 53 to 55), a tick in the built run at 6.6 to 8.6 s, across its settled window, and never in the typed run's
// (S1, 1 Jan 01:48Z; G's 48 seeds a sim: every built run sharper than 1.25e-4 within 25 ms after a wall remade, none
// typed; with s1-wall-carry laid, 1.017 (0.082) and 0.989 (0.088), none outside; at 5 s on, where no remake falls, 0.99
// and 1.02 with no cure; N4's outlet cure moves nothing: g-predictions-24dec.md, 1 Jan).
// THE HOLD: SIX seeds. Centred on 1: rms within 1 +- max(10 %, 4 sd / sqrt N), the sharpest within 1 +- max(30 %,
// 4 sd / sqrt N); and a third line, tight: the settled rms within 1 +- max(2 %, 5 sd / sqrt N): 4.1 % on first, 7.2 %
// on its three rows into mufKind 0 (their own spread, VER-S's split), 7.8 % on the hot vee, 2 % on the four-cam V8. sd
// is the largest of a family's rows on both sims at 48 seeds (the table). False red a night over the 180 figures:
// normal 5e-5 (ce7e9cf2) and 1.2e-4 (the window); the seeds resampled (bootstrap) 2.0e-4 and 2.5e-4; over both, under
// 1 night in 2000. At four seeds the bootstrap gave 4.4e-3 (single seeds at 1.4 to 1.5 on rows otherwise at
// 1.00 +- 0.10). Half a second on, three named transients are held one-sided at their
// own figure (the table): first's mufKind 0 to 2, and the switches into crossKind 2 (an X) on the hot vee and the
// four-cam V8. Their cause is open (g-rebuild-corner.md).
// THE WALLS' KNOWN: this one row, first's bypass 0 to 1, is held by three lines. (i) The same two runs read again at 5 s
// on (5 to 5.5 s after the write), with no allowance: the sharpest at the others' 30 %, the rms at the tight line. This
// is a fixed hour, not one picked from the walls. It lies in a quiet stretch that is the tick's own, not a law. Its
// near edge is soft: as a mean of six, 4.0 and 4.5 s on go red by chance on under 0.1 % of nights. Its FAR edge is the
// hard one, a second behind this reading: at 6.5 s on the switched engine ticks, red on 4 % (ce7e9cf2) and 32 % (the
// window) of nights, and at 7 s on on 76 to 90 % (VER-S's 24 seeds a sim, 1 Jan). At 5 s on, G's 48 a sim read
// 0.987 (0.069) and 1.023 (0.100), and VER-S's 1.000 (0.069) and 1.015 (0.096). So a file that brings the switched engine's tick FORWARD by a second or more turns line (i)
// red. That red is a true signal about the walls' clock, not a fault of the rebuild: look there first. (ii) The settled rms at the tight line by the row's own spread (0.0093 a seed: 2 %). (iii) The sharpest step,
// early and settled, held one-sided at its own figure with the 1.30 above kept, NAMED TO s1-wall-carry, so the first
// seconds are still watched for a gross fault. WHEN s1-wall-carry LANDS, (i) and (iii) go back to one plain reading at
// 2.5 s on, held as the others.
// WHAT A GREEN MEANS, in a person's words: half a second after a rebuild the heard level is within a tenth (some 0.9 dB,
// about the smallest step in level a person hears) of the engine built so; settled within 4 % on first (7 % into its
// mufKind 0), 8 % on the hot vee and 2 % on the four-cam V8. On the three switches into an X, half a second on, it is
// within 16 % (the hot vee) and 10 % (the four-cam V8), a known dip, cause open; on first's mufKind 0 to 2 within 13 %. The sharpest step is within 30 %. First's bypass
// 0 to 1 is held within a tenth in level, its sharpest step only over half of the built engine's until 5 s on. There it
// is held within 30 % and its level within 2 %.
// WHAT IT CATCHES (G's breaks, 1 Jan, both sims): every part not switched, 45 of 45 rows: 42 by their flags, first's
// converter 1 to 2 and 2 to 1 by the sharpest step (0.58 to 0.62, and 1.63 to 1.75) and the settled rms (0.92, 1.09),
// and the four-cam V8's crossKind 0 to 2 only by the tight line (1.058 and 1.059: at 10 % and 30 % it passed). Seeing the breaks needs no seeds; seeing a
// wrong rebuild of a few percent in level needs the tight line. A loss of 15 % in the exhaust's output alone is 8 to 10 %
// at the listener, and passes the 10 % line on most rows (b9, 30 Dec).
// WHAT IT CANNOT SEE: a rebuild whose walls are designed for the WRONG GAS. G's break bW, 1 Jan, on the window's sim:
// every wall of the switched engine designed, from the rebuild on, for a sound speed 3, 10 or 30 % under its gas's (at
// 30 % about half the temperature). On first's bypass 0 to 1, first's mufKind 1 to 0 and the four-cam V8's resonator 0
// to 3 on its X it reads GREEN on every line at all three sizes. The rms moves under 1 %; the sharpest step rises 17 to
// 23 % at 30 %, under the 30 % line. No case in the tree sees it either: S1's wall cases (WallRemakeTest.cpp) hold that a
// remake does not step the wave, not that a wall is made for its own gas. What would see it is a field check, read as
// the flags are read: every used pipe's shelves against those its own gas gives (G's card g-wall-design-check).
TEST_CASE("every part a rebuild switches is the one built from the start: flags and settled sound",
          "[exhaust][engine][rebuild][nightly]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    struct Switch
    {
        const char* file;
        const char* key;
        double from;
        double to;
        bool transient;     // named: its first window held one-sided at its own figure (below)
        std::vector<std::pair<std::string, double>> base = {};
    };
    std::vector<Switch> all;
    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            if (a != b)
                all.push_back({"first", "exhaust.mufKind", static_cast<double>(a), static_cast<double>(b), a == 0 && b == 2});
    for (double r : {1.0, 2.0, 3.0})
    {
        all.push_back({"first", "exhaust.resonator", 0.0, r, false});
        all.push_back({"first", "exhaust.resonator", r, 0.0, false});
    }
    for (auto [a, b] : {std::pair{0.0, 1.0}, std::pair{1.0, 2.0}, std::pair{2.0, 0.0}})
    {
        all.push_back({"first", "exhaust.converter", a, b, false});
        all.push_back({"first", "exhaust.converter", b, a, false});
        all.push_back({"archetypes/twin-turbo-hot-vee-v8-40", "exhaust.crossKind", a, b, false});
        all.push_back({"archetypes/twin-turbo-hot-vee-v8-40", "exhaust.crossKind", b, a, false});
    }
    all.push_back({"first", "exhaust.bypass", 0.0, 1.0, true});
    all.push_back({"first", "exhaust.bypass", 1.0, 0.0, false});
    all.push_back({"first", "exhaust.primStepAt", 0.0, 0.5, false});
    all.push_back({"first", "exhaust.primStepAt", 0.5, 0.0, false});
    // (VER-G, 25 Dec: from one resonator to another, the packed bottle's link left packed; and a resonator added after
    // a crossover's post pipe that is the muffler's inlet, left scattering)
    for (auto [a, b] : {std::pair{3.0, 1.0}, std::pair{1.0, 3.0}, std::pair{3.0, 2.0}, std::pair{2.0, 3.0}, std::pair{1.0, 2.0},
                        std::pair{2.0, 1.0}})
        all.push_back({"first", "exhaust.resonator", a, b, false});
    all.push_back({"archetypes/four-cam-v8-50", "exhaust.resonator", 3.0, 2.0, false});
    // (the lead, 30 Dec 15:08Z: a second build typed into an X, of another kind)
    for (double a : {0.0, 1.0})
        all.push_back({"archetypes/four-cam-v8-50", "exhaust.crossKind", a, 2.0, false});
    for (double r : {1.0, 3.0})
        all.push_back({"archetypes/four-cam-v8-50", "exhaust.resonator", 0.0, r, false, {{"exhaust.crossKind", 2.0}, {"exhaust.crossAt", 1.0}}});
    // (the switches into crossKind 2, the hot vee's held and the four-cam's at idle: their half second on named, above)
    for (Switch& s : all)
        if (std::string(s.key) == "exhaust.crossKind" && s.to == 2.0 && s.base.empty())
            s.transient = true;
    // The named transients' own figures half a second on (the rms), typed over built, 48 seeds on both sims (1 Jan): the
    // lowest mean of a transient's rows and the largest sd, so the floor, mean - 4 sd / sqrt N, lies under every one of its
    // seeds. Each is a known shortfall held ONE-SIDED at its own figure, so it cannot deepen unseen (the lead, 30 Dec
    // 13:12Z). It cannot rise past the others' bound either.
    // - first's mufKind 0 to 2: 0.906 (0.014) and 0.905 (0.019) (ce7e9cf2's sim and the window's).
    // - the switches into crossKind 2 (from 1 and from 0), one transient for the kind of switch: the hot vee held, 0.906
    //   (0.035), 0.914 (0.030); 0.904 (0.031), 0.897 (0.029). The four-cam V8 at idle: 0.909 (0.005), 0.909 (0.006);
    //   0.909 (0.005), 0.910 (0.005). Their sharpest steps (0.90 to 0.93) are held at the others' bound. It is not the
    //   hot vee's turbines, and not a cold start of the added pipes (HEAT). ITS CAUSE IS OPEN (G's card,
    //   g-rebuild-corner.md); no cure is named here until one is shown. Of the 214 shipped builds with two sides, which
    //   can all be typed into an X, 66 are on exhaust.model 1: this case holds two of them, and the other 64 are not
    //   tried for it.
    // - first's bypass 0 to 1, the walls' Known (above), its sharpest step: early 0.881 (0.192) and 0.873 (0.244);
    //   settled 0.878 (0.219) and 0.862 (0.220).
    //   NAMED TO s1-wall-carry (docs/handoffs/patches/s1-wall-carry-v3.patch, whose sim/ is the one measured): when it
    //   lands this figure goes.
    struct Named
    {
        const char* file;
        const char* key;
        double to;
        double fig[2][2][2];   // {early, settled} x {rms, sharpest} x {mean, sd}; sd < 0: not named
    };
    const Named named[] = {{"first", "exhaust.mufKind", 2.0, {{{0.905, 0.019}, {0.0, -1.0}}, {{0.0, -1.0}, {0.0, -1.0}}}},
                           {"first", "exhaust.bypass", 1.0, {{{0.0, -1.0}, {0.873, 0.244}}, {{0.0, -1.0}, {0.862, 0.220}}}},
                           {"archetypes/twin-turbo-hot-vee-v8-40", "exhaust.crossKind", 2.0,
                            {{{0.897, 0.035}, {0.0, -1.0}}, {{0.0, -1.0}, {0.0, -1.0}}}},
                           {"archetypes/four-cam-v8-50", "exhaust.crossKind", 2.0,
                            {{{0.909, 0.006}, {0.0, -1.0}}, {{0.0, -1.0}, {0.0, -1.0}}}}};
    // the walls' Known's row read again at 5 s on, with no allowance: its spread there, 48 seeds a sim (1 Jan):
    // rms 0.0079 and 0.0081, sharpest 0.069 and 0.100; and its own settled rms, held at the tight line by its own spread
    // (0.0093 a seed at 48), not the family's
    const double wallLate[2] = {0.0081, 0.100};
    const double wallSettledRms = 0.0093;
    // the seeds' own spread of typed over built (sd), 48 seeds a row on both sims (1 Jan): {rms, sharpest} half a second on,
    // then settled; the largest of a family's rows (first's bypass 0 to 1 aside: the walls' Known, held by its own). And
    // first's three rows into mufKind 0 (from 1, 2 and 3) their own settled rms (0.035; the other 31 of first at most
    // 0.020: VER-S's split, 1 Jan)
    const double intoMuf0SettledRms = 0.0353;
    struct Spread
    {
        const char* file;
        double sd[2][2];
    };
    const Spread spreads[] = {{"first", {{0.0301, 0.1154}, {0.0202, 0.1390}}},
                              {"archetypes/four-cam-v8-50", {{0.0057, 0.1158}, {0.0053, 0.1213}}},
                              {"archetypes/twin-turbo-hot-vee-v8-40", {{0.0353, 0.1283}, {0.0380, 0.1157}}}};
    const int seeds = 6;
    const double root = std::sqrt(static_cast<double>(seeds));
    // (a built run is the same whichever rows ask for it and in whatever order: read on 1 Jan, to every digit; so each is
    // run once a seed and shared: 22 builds a seed where the rows ask 45)
    std::map<std::string, Built> builtRuns;
    int flagsBad = 0, settledBad = 0, earlyBad = 0, lateBad = 0;
    for (const Switch& s : all)
    {
        baseValues = s.base;
        const bool hotVee = std::string(s.file) == "archetypes/twin-turbo-hot-vee-v8-40";
        const float hold = hotVee ? static_cast<float>(1500.0 * 0.10471976) : 0.0f;
        const Spread* sp = nullptr;
        for (const Spread& x : spreads)
            if (std::string(x.file) == s.file)
                sp = &x;
        REQUIRE(sp != nullptr);
        const Named* nm = nullptr;
        for (const Named& x : named)
            if (std::string(x.file) == s.file && std::string(x.key) == s.key && x.to == s.to && (s.transient || x.fig[1][1][1] >= 0.0))
                nm = &x;
        REQUIRE((nm != nullptr) == (s.transient || (std::string(s.key) == "exhaust.bypass" && s.to == 1.0)));
        const bool walls = nm != nullptr && nm->fig[1][1][1] >= 0.0;
        const int blocks = walls ? 950 : 700;
        double q[3][2] = {{0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}};
        std::string differ;
        int n = 0;
        for (int seed = 0; seed < seeds; ++seed)
        {
            // (the first is the default engine, the one the application plays: no seed written; the others other engines
            // off the line, their seeds written before the first block, far apart: HEAT's recipe; the lead, 30 Dec 16:22Z)
            const double rs = seed == 0 ? 0.0 : 1.0 + 1000003.0 * seed;
            std::string bk = std::string(s.file) + "|" + s.key + "|" + std::to_string(s.to) + "|" + std::to_string(seed) + "|" +
                             std::to_string(blocks);
            for (const auto& [k, v] : s.base)
                bk += "|" + k + "=" + std::to_string(v);
            auto it = builtRuns.find(bk);
            if (it == builtRuns.end())
                it = builtRuns.emplace(bk, builtSo(*p, s.file, s.key, s.from, s.to, false, rs, hold, blocks)).first;
            const Built& given = it->second;
            const Built typed = builtSo(*p, s.file, s.key, s.from, s.to, true, rs, hold, blocks);
            for (const auto& [k, v] : given.flags)
            {
                const auto u = typed.flags.find(k);
                if (u == typed.flags.end() || u->second != v)
                {
                    if (n < 6)
                        differ += " " + k + " " + std::to_string(static_cast<int>(v)) + "/" +
                                  (u == typed.flags.end() ? std::string("-") : std::to_string(static_cast<int>(u->second)));
                    ++n;
                }
            }
            for (const auto& [k, v] : typed.flags)
                if (given.flags.find(k) == given.flags.end())
                    ++n;
            for (int w = 0; w < (walls ? 3 : 2); ++w)
            {
                q[w][0] += typed.rms[w] / given.rms[w] / seeds;
                q[w][1] += typed.corner[w] / given.corner[w] / seeds;
            }
        }
        bool in[3] = {true, true, true};
        std::string row;
        for (int w = 0; w < (walls ? 3 : 2); ++w)
        {
            double lo[2], hi[2];
            for (int m = 0; m < 2; ++m)
            {
                // (5 s on, the walls' Known's row alone: its own spread there, and no allowance)
                const bool intoMuf0 = std::string(s.file) == "first" && std::string(s.key) == "exhaust.mufKind" && s.to == 0.0;
                const double sd = w == 2 ? wallLate[m]
                                         : (w == 1 && m == 0 && walls ? wallSettledRms
                                                                      : (w == 1 && m == 0 && intoMuf0 ? intoMuf0SettledRms : sp->sd[w][m]));
                double b = std::max(m == 0 ? 0.10 : 0.30, 4.0 * sd / root);
                // (the third line: the settled rms, and the rms 5 s on, tight)
                if (m == 0 && w >= 1)
                    b = std::max(0.02, 5.0 * sd / root);
                lo[m] = 1.0 - b;
                hi[m] = 1.0 + b;
                // (a named figure: held one-sided where that falls short)
                if (w < 2 && nm != nullptr && nm->fig[w][m][1] >= 0.0)
                    lo[m] = std::min(lo[m], nm->fig[w][m][0] - 4.0 * nm->fig[w][m][1] / root);
            }
            in[w] = q[w][0] > lo[0] && q[w][0] < hi[0] && q[w][1] > lo[1] && q[w][1] < hi[1];
            char b[200];
            std::snprintf(b, sizeof b, "; %s rms %.3f sharpest %.3f (rms %.3f to %.3f, sharpest %.2f to %.2f)",
                          w == 0 ? "0.5 s on" : (w == 1 ? "2.5 s on" : "5 s on"), q[w][0], q[w][1], lo[0], hi[0], lo[1], hi[1]);
            row += b;
        }
        std::printf("%s %s %.1f -> %.1f: flags differ %d%s%s%s%s%s%s\n", s.file, s.key, s.from, s.to, n, differ.c_str(),
                    row.c_str(), in[1] ? "" : "  <-- SETTLED NOT the build's",
                    in[0] ? (s.transient ? "  (0.5 s on: a named transient, within its own figure)" : "")
                          : "  <-- 0.5 s on NOT the build's",
                    walls ? "  (the walls' Known: its sharpest held at its own figure, named to s1-wall-carry)" : "",
                    in[2] ? "" : "  <-- 5 s on NOT the build's");
        std::fflush(stdout);
        flagsBad += n != 0 ? 1 : 0;
        settledBad += in[1] ? 0 : 1;
        earlyBad += in[0] ? 0 : 1;
        lateBad += in[2] ? 0 : 1;
    }
    baseValues.clear();
    std::printf("of %zu switches, %d seeds each: flags not the build's %d; settled not %d; half a second on, not %d (three "
                "named transients held at their own figures); first's bypass 0 to 1 at 5 s on, not %d\n", all.size(), seeds,
                flagsBad, settledBad, earlyBad, lateBad);
    CHECK(flagsBad == 0);
    CHECK(settledBad == 0);
    CHECK(earlyBad == 0);
    CHECK(lateBad == 0);
}

namespace
{
    // Every shipped build as the census finds them (content/builds, a tee-build file), sorted
    std::vector<std::string> shippedBuilds()
    {
        std::vector<std::string> names;
        const std::filesystem::path root = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds";
        for (const auto& e : std::filesystem::recursive_directory_iterator(root))
        {
            if (!e.is_regular_file() || e.path().extension() != ".json")
                continue;
            std::ifstream in(e.path());
            std::stringstream ss;
            ss << in.rdbuf();
            if (ss.str().find("\"format\": \"tee-build\"") == std::string::npos)
                continue;
            std::string rel = std::filesystem::relative(e.path(), root).generic_string();
            names.push_back(rel.substr(0, rel.size() - 5));
        }
        std::sort(names.begin(), names.end());
        return names;
    }

    double at(EnginePlayer& p, const std::string& path)
    {
        double v = 0.0;
        std::string error;
        p.instance().read(p.schema(), path, v, error);
        return v;
    }

    // The rule a build at any moment holds: a side's main pipe (XD_SIDE + 15 s) scatters only as some side's muffler
    // inlet; a three-pass's tubes (XO_MUF + 1, + 3) are unpacked and its chambers (+0, +2) packed by its own law (to
    // 0.01 in each shelf's coefficients: the flow it grazes moves between the law's last pass and this read), by
    // nothing left over. Returns what breaks it, empty if nothing
    std::string ruleBroken(EnginePlayer& p)
    {
        std::string out;
        const int sides = static_cast<int>(at(p, "exh.b.nSides"));
        for (int s = 0; s < sides && s < 2; ++s)
        {
            const int m = 48 + 15 * s;
            int inlet = 0;
            for (int ss = 0; ss < sides && ss < 2; ++ss)
            {
                const std::string k = "[" + std::to_string(ss) + "]";
                if (at(p, "exh.b.sideOn" + k) != 0.0 && at(p, "exh.b.byp" + k) == 0.0 &&
                    static_cast<int>(at(p, "exh.b.prevMuf" + k)) == m)
                    inlet = 1;
            }
            const std::string d = "exh.b.net.d[" + std::to_string(m) + "]";
            if (inlet == 0 && at(p, "exh.b.net.dUse[" + std::to_string(m) + "]") != 0.0 && at(p, d + ".backOn") != 0.0)
                out += " main pipe " + std::to_string(m) + " scatters, no inlet";
            if (static_cast<int>(at(p, "exh.b.muf[" + std::to_string(s) + "]")) == 3)
            {
                // a three-pass: its tubes (+1, +3) unpacked; its chambers (+0, +2) packed by its own law and by nothing
                // left over: the chambered's law at the muffler's size, a chamber's length and the flow grazing it
                const double size = at(p, "exh.b.gs.mufSize[" + std::to_string(s) + "]");
                const float mu = static_cast<float>(size >= 0.0 ? size : at(p, "exh.b.eng.smMuf"));
                const float rate = static_cast<float>(at(p, "exh.b.rate"));
                for (int q = 0; q < 4; ++q)
                {
                    const std::string dq = "exh.b.net.d[" + std::to_string(m + 5 + q) + "]";
                    if (q == 1 || q == 3)
                    {
                        if (at(p, dq + ".packOn") != 0.0)
                            out += " three-pass tube " + std::to_string(m + 5 + q) + " packed";
                        continue;
                    }
                    const float lk = (static_cast<float>(at(p, dq + ".len")) / 0.45f) /
                                     (1.0f + 1.5f * static_cast<float>(at(p, dq + ".mach")));
                    float shelf[2][3];
                    const float fc[2] = {1100.0f, 5000.0f};
                    const float depth[2] = {(1.5f + 5.0f * mu) * lk, (3.0f + 14.0f * mu) * lk};
                    for (int i = 0; i < 2; ++i)
                    {
                        // (Duct::packShelf)
                        const float g = std::exp(-0.11512925f * std::max(depth[i], 0.0f));
                        const float wk = 3.14159265f * std::min(fc[i], 0.45f * rate) / rate;
                        const float k = std::sin(wk) / std::cos(wk);
                        const float sg = std::sqrt(g);
                        const float iz = sg / k, ip = 1.0f / (k * sg), nrm = 1.0f / (1.0f + ip);
                        shelf[i][0] = (1.0f + iz) * nrm;
                        shelf[i][1] = (1.0f - iz) * nrm;
                        shelf[i][2] = (1.0f - ip) * nrm;
                    }
                    const bool packed = depth[0] + depth[1] > 0.05f;
                    if ((at(p, dq + ".packOn") != 0.0) != packed)
                        out += " three-pass chamber " + std::to_string(m + 5 + q) + (packed ? " unpacked" : " packed");
                    else if (packed)
                    {
                        const char* names[3] = {"pb0", "pb1", "pa1"};
                        for (int i = 0; i < 2; ++i)
                            for (int c = 0; c < 3; ++c)
                                if (std::fabs(at(p, dq + "." + names[c] + "[" + std::to_string(i) + "]") - shelf[i][c]) > 0.01)
                                    out += " three-pass chamber " + std::to_string(m + 5 + q) + " " + names[c] + "[" +
                                           std::to_string(i) + "] not its own law's";
                    }
                }
            }
        }
        return out;
    }

    // Every used pipe's flags
    std::map<std::string, double> flagsOf(EnginePlayer& p)
    {
        std::map<std::string, double> out;
        for (int i = 0; i < 84; ++i)
        {
            const std::string k = std::to_string(i);
            const double used = at(p, "exh.b.net.dUse[" + k + "]");
            out["dUse[" + k + "]"] = used;
            if (used == 0.0)
                continue;
            for (const char* f : {"packOn", "backOn", "wallOn"})
                out["d[" + k + "]." + f] = at(p, "exh.b.net.d[" + k + "]." + f);
        }
        return out;
    }

    // The census's drive: 1 s the key, 1.5 s idle, 1 s idle, 1 s full, 1 s off, in blocks of 512; each 10 blocks, `look`
    template <typename F>
    void censusDrive(EnginePlayer& p, F look)
    {
        EnginePlayer::Controls& c = p.controls();
        std::vector<float> l(512), r(512);
        const int n1 = static_cast<int>(48000.0 / 512.0 + 0.5), n15 = static_cast<int>(1.5 * 48000.0 / 512.0 + 0.5);
        const std::pair<float, int> plan[] = {{0.0f, n1}, {0.0f, n15}, {0.0f, n1}, {1.0f, n1}, {0.0f, n1}};
        int k = 0;
        for (int ph = 0; ph < 5; ++ph)
            for (int q = 0; q < plan[ph].second; ++q, ++k)
            {
                c.ignition = ph == 0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
                c.throttle = plan[ph].first;
                p.process(l.data(), r.data(), 512);
                if (k % 10 == 0)
                    look(k);
            }
    }

    // A build loaded: fresh (one configure: reset with its own Spec kept), or after `before` (the player started on
    // that build, then this one applied: two configures), or after the default (reset at the rate, the build applied:
    // the census's and the application's order)
    void loadOn(EnginePlayer& p, const EngineBuild& b, const EngineBuild* before, bool afterDefault)
    {
        if (afterDefault)
        {
            p.reset(48000.0);
            applyBuild(p, b);
            return;
        }
        p.reset();
        applyBuild(p, before != nullptr ? *before : b);
        p.reset(48000.0, true);
        if (before != nullptr)
            applyBuild(p, b);
    }

    EngineBuild withValues(EnginePlayer& p, const char* file, std::initializer_list<std::pair<const char*, double>> set)
    {
        EngineBuild b = test::engineBuild(p, file);
        for (const auto& [k, v] : set)
            b.values[k] = std::vector<double>(2, v);
        return b;
    }
}

// The rule itself, over every shipped build loaded as the census and the application load it: no main pipe scatters but
// as a muffler's inlet; a three-pass's tubes unpacked and its chambers packed by its own law, nothing left over (the
// owner's "make it quiet", 25 Dec; until then: no three-pass pipe packed), at any moment of the census's drive (each 10
// blocks). On glide v4
// the 28 builds the census moved break it (24 within one configure, 4 carried from the default's before theirs)
TEST_CASE("every shipped build holds the exhaust's rule: no main pipe scatters but an inlet and a three-pass's chambers are packed by its own law and by nothing left over",
          "[exhaust][engine][rebuild][nightly]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    int broken = 0;
    const auto names = shippedBuilds();
    for (const std::string& name : names)
    {
        const EngineBuild b = test::engineBuild(*p, name);
        loadOn(*p, b, nullptr, true);
        std::string first;
        int when = -1;
        censusDrive(*p, [&](int k) {
            if (when < 0)
            {
                const std::string why = ruleBroken(*p);
                if (!why.empty())
                {
                    first = why;
                    when = k;
                }
            }
        });
        if (when >= 0)
        {
            std::printf("%s: block %d:%s\n", name.c_str(), when, first.c_str());
            ++broken;
        }
    }
    std::printf("%d of %zu shipped builds break the rule\n", broken, names.size());
    CHECK(names.size() > 300);
    CHECK(broken == 0);
}

// The load's history: a build loaded after another holds every used pipe's flags as it does loaded alone (1 s after the
// key). All shipped builds after the default; and a dozen after a build chosen to differ most. The sound's bits differ
// by the random numbers that run on across a load (by design, S1, 24 Dec): flags only, exactly
TEST_CASE("a build loaded after another has the flags it has loaded alone", "[exhaust][engine][rebuild][nightly]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    int ruleBad = 0;
    const auto flagsAfterKey = [&](const EngineBuild& b, const EngineBuild* before, bool afterDefault) {
        loadOn(*p, b, before, afterDefault);
        EnginePlayer::Controls& c = p->controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        for (int k = 0; k < 200; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            p->process(l.data(), r.data(), 480);
        }
        // (read settled, the heat settled on request and 0.2 s on, away from a warming instant. A pipe's wall loss
        // (Duct::wall(), wallOn = kap * 100 > 0.5) is decided on a cached sound speed, refreshed only when the gas's moves
        // past its tolerance; d[4] of v6-35-na warms through the threshold at the 2 s this case first read at, and there
        // 0.03 % between the two routes' gas, with HEAT's walls in double, moved the cache's refresh across the crossing:
        // kap * 100 0.4997 alone, 0.5008 after the default. Settled it is 0.534 on both, 6.8 % clear. The edge's census,
        // 30 Dec 13:04Z: 26 to 28 ducts of the 306 builds stand within 1 % of the threshold at either moment, most of them
        // cold pipes that do not move; that a flag comes in at a line as a pipe warms is G's card, after the window)
        {
            const std::size_t hs = static_cast<std::size_t>(p->specIndex("exhaust.heatSettle"));
            p->setSpec(hs, p->spec(hs) + 1.0);
            for (int k = 0; k < 20; ++k)
                p->process(l.data(), r.data(), 480);
        }
        // (and the rule, which holds a three-pass's chambers to their own law's coefficients)
        const std::string why = ruleBroken(*p);
        if (!why.empty())
        {
            std::printf("  loaded so, the rule broken:%s\n", why.c_str());
            ++ruleBad;
        }
        return flagsOf(*p);
    };
    const auto differ = [](const std::map<std::string, double>& a, const std::map<std::string, double>& b) {
        std::string out;
        int n = 0;
        for (const auto& [k, v] : a)
        {
            const auto u = b.find(k);
            if (u == b.end() || u->second != v)
            {
                if (n < 4)
                    out += " " + k + " " + std::to_string(static_cast<int>(v)) + "/" +
                           (u == b.end() ? std::string("-") : std::to_string(static_cast<int>(u->second)));
                ++n;
            }
        }
        for (const auto& [k, v] : b)
            if (a.find(k) == a.end())
                ++n;
        return std::pair<int, std::string>{n, out};
    };
    int bad = 0;
    const auto names = shippedBuilds();
    for (const std::string& name : names)
    {
        const EngineBuild b = test::engineBuild(*p, name);
        const auto alone = flagsAfterKey(b, nullptr, false);
        const auto after = flagsAfterKey(b, nullptr, true);
        const auto [n, why] = differ(alone, after);
        if (n != 0)
        {
            std::printf("%s after the default: %d flags not as loaded alone:%s\n", name.c_str(), n, why.c_str());
            ++bad;
        }
    }
    struct Pair
    {
        const char* what;
        EngineBuild before;
        EngineBuild target;
    };
    std::vector<Pair> pairs = {
        {"a three-pass after a chambered", withValues(*p, "first", {{"exhaust.mufKind", 2.0}}),
         withValues(*p, "first", {{"exhaust.mufKind", 3.0}})},
        {"a chambered after a three-pass", withValues(*p, "first", {{"exhaust.mufKind", 3.0}}),
         withValues(*p, "first", {{"exhaust.mufKind", 2.0}})},
        {"a straight-through after a chambered", withValues(*p, "first", {{"exhaust.mufKind", 2.0}}),
         withValues(*p, "first", {{"exhaust.mufKind", 1.0}})},
        {"a plain after a quarter-wave", withValues(*p, "first", {{"exhaust.resonator", 1.0}}),
         withValues(*p, "first", {{"exhaust.resonator", 0.0}})},
        {"a plain after a Helmholtz", withValues(*p, "first", {{"exhaust.resonator", 2.0}}),
         withValues(*p, "first", {{"exhaust.resonator", 0.0}})},
        {"a plain after a third resonator", withValues(*p, "first", {{"exhaust.resonator", 3.0}}),
         withValues(*p, "first", {{"exhaust.resonator", 0.0}})},
        {"a single side after a dual with an X", test::engineBuild(*p, "exhausts/dual-x-resonated-valved"),
         test::engineBuild(*p, "archetypes/economy-four-15")},
        {"a dual with an X after a single side", test::engineBuild(*p, "archetypes/economy-four-15"),
         test::engineBuild(*p, "exhausts/dual-x-resonated-valved")},
        {"a stepped primary after a plain", withValues(*p, "first", {{"exhaust.primStepAt", 0.0}}),
         withValues(*p, "first", {{"exhaust.primStepAt", 0.5}})},
        {"a bypass after none", withValues(*p, "first", {{"exhaust.bypass", 0.0}}),
         withValues(*p, "first", {{"exhaust.bypass", 1.0}})},
        {"model 0 after model 1", withValues(*p, "first", {{"exhaust.model", 1.0}}),
         withValues(*p, "first", {{"exhaust.model", 0.0}})},
        {"model 1 after model 0", withValues(*p, "first", {{"exhaust.model", 0.0}}),
         withValues(*p, "first", {{"exhaust.model", 1.0}})},
    };
    for (const Pair& q : pairs)
    {
        const auto alone = flagsAfterKey(q.target, nullptr, false);
        const auto after = flagsAfterKey(q.target, &q.before, false);
        const auto [n, why] = differ(alone, after);
        std::printf("%s: %d flags not as loaded alone%s\n", q.what, n, why.c_str());
        if (n != 0)
            ++bad;
    }
    std::printf("%d loads not as loaded alone; %d loads breaking the rule\n", bad, ruleBad);
    CHECK(names.size() > 300);
    CHECK(bad == 0);
    CHECK(ruleBad == 0);
}

// The lead, 25 Dec 00:00Z: three times a chosen list left a place the next reader found, so also a random walk. On each
// of three builds a running engine walked 100 steps (seeded), each setting one switchable field, both sides, to a value
// drawn from its list, 0.25 s each; after each step the same values built from the start on a second player (the key,
// 1 s). Every used pipe's dUse, packOn and backOn the same, exactly. wallOn is printed, not held: it is worked out anew
// each pass from a threshold on the gas's temperature, so two histories may sit either side of it with nothing left
// over (VER-G's reading, 25 Dec). Bounds stated before the first run (g-predictions-24dec.md, 00:02Z)
TEST_CASE("a random walk of rebuilds stays the build its values say", "[exhaust][engine][rebuild][nightly]")
{
    EnginePlayer* walker = test::enginePlayer(48000.0).release();
    EnginePlayer* fresh = test::enginePlayer(48000.0).release();
    struct Field
    {
        const char* key;
        std::vector<double> values;
    };
    const std::vector<Field> fields = {
        {"exhaust.mufKind", {0, 1, 2, 3}},       {"exhaust.resonator", {0, 1, 2, 3}},   {"exhaust.converter", {0, 1, 2}},
        {"exhaust.crossKind", {0, 1, 2}},        {"exhaust.crossAt", {0, 1}},           {"exhaust.bypass", {0, 1, 2, 3}},
        {"exhaust.primStepAt", {0, 0.3, 0.5}},   {"exhaust.flapKind", {0, 1}},          {"exhaust.mufSize", {-1, 0.3, 0.8}},
        {"exhaust.crossD", {0, 0.05}},           {"exhaust.mainD", {0, 0.06}},          {"exhaust.tailD", {0, 0.055}},
    };
    std::mt19937 rng(2412);
    int bad = 0, wallOnly = 0, steps = 0;
    for (const char* file : {"first", "archetypes/four-cam-v8-50", "archetypes/economy-four-15"})
    {
        const EngineBuild base = test::engineBuild(*walker, file);
        std::map<std::string, double> now;
        walker->reset();
        applyBuild(*walker, base);
        walker->reset(48000.0, true);
        EnginePlayer::Controls& c = walker->controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        for (int k = 0; k < 200; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            walker->process(l.data(), r.data(), 480);
        }
        for (int step = 0; step < 100; ++step, ++steps)
        {
            const Field& f = fields[rng() % fields.size()];
            const double v = f.values[rng() % f.values.size()];
            now[f.key] = v;
            const int ix = walker->specIndex(f.key);
            REQUIRE(ix >= 0);
            walker->setSpec(static_cast<std::size_t>(ix), v, 0);
            walker->setSpec(static_cast<std::size_t>(ix), v, 1);
            for (int k = 0; k < 25; ++k)
                walker->process(l.data(), r.data(), 480);
            EngineBuild b = base;
            for (const auto& [key, value] : now)
                b.values[key] = std::vector<double>(2, value);
            fresh->reset();
            applyBuild(*fresh, b);
            fresh->reset(48000.0, true);
            EnginePlayer::Controls& fc = fresh->controls();
            fc.mode = EnginePlayer::kModeBench;
            fc.throttle = 0.0f;
            for (int k = 0; k < 200; ++k)
            {
                fc.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
                fresh->process(l.data(), r.data(), 480);
            }
            const auto a = flagsOf(*walker), g = flagsOf(*fresh);
            std::string held, walls;
            for (const auto& [k, x] : g)
            {
                const auto u = a.find(k);
                const double y = u == a.end() ? -1.0 : u->second;
                if (y == x)
                    continue;
                const std::string item = " " + k + " " + std::to_string(static_cast<int>(x)) + "/" + std::to_string(static_cast<int>(y));
                if (k.find("wallOn") != std::string::npos)
                    walls += item;
                else
                    held += item;
            }
            for (const auto& [k, y] : a)
                if (g.find(k) == g.end() && k.find("wallOn") == std::string::npos)
                    held += " " + k + " -/" + std::to_string(static_cast<int>(y));
            const std::string why = ruleBroken(*walker);
            if (!why.empty())
                held += " (the rule:" + why + ")";
            if (!held.empty())
            {
                std::printf("%s step %d (%s = %g): built from the start / walked:%s\n", file, step, f.key, v, held.c_str());
                ++bad;
            }
            else if (!walls.empty())
                ++wallOnly;
        }
    }
    std::printf("of %d steps: %d with a held flag not the build's; %d with wallOn alone apart (printed, not held)\n", steps,
                bad, wallOnly);
    CHECK(bad == 0);
}

// HEAT's slip (heat-headers.md section 13, 31 Dec): a build stating a pipe's length ran a hair apart by how it was loaded.
// The builder clears its pipes before it sizes them (as the reference does), and Duct::clear timed each steepening line for
// the delay the pipe had: the last engine's. A line timed longer than its new pipe lets the first pulse out as a ramp, so a
// build's start followed what had been loaded before it (first.json with a primLen of 0.5: 233.38 against 233.22 N m in
// the core case). For a build that states such a length the builder's clear now times them for a new pipe's 4 samples
// (network.fm, XNet::clear); one that states none is laid out as the reference and keeps the reference's timing, history
// and all (model 1 at its defaults is model 0 to the bit, EngineTest.cpp). Each stated length here, short, on a build that uses it, is heard the same to the bit loaded three ways:
// initialised over it; written after the default, as the application opens it; and written over the same build with that
// pipe long, initialised (for the muffler's and the tail's, over the single as well). Paired as the core case pairs its routes: both noise streams written before the key and again in
// its first block, with the cylinders' biases. And the length is heard: the sound differs from the build at its own length
namespace
{
    std::uint64_t soundAfterKey(EnginePlayer& p, int route, const EngineBuild& b, const EngineBuild& longer, int floored = 20)
    {
        if (route == 1)
        {
            // (the application's: the default, then the build written over it)
            p.reset(48000.0);
            applyBuild(p, b);
        }
        else
        {
            // (initialised over it; or initialised over the long one, its pipes sized for it, and the build written over
            // that: the flags case's "after another")
            p.reset();
            applyBuild(p, route == 0 ? b : longer);
            p.reset(48000.0, true);
            if (route == 2)
                applyBuild(p, b);
        }
        std::string error;
        const auto seeds = [&] {
            REQUIRE(p.instance().write(p.schema(), "noise.rs", 12345.0, error));   // lint: moment (each route at one moment, paired)
            REQUIRE(p.instance().write(p.schema(), "ex.noise.rs", 67890.0, error));
        };
        seeds();
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        std::uint64_t h = 1469598103934665603ull;
        for (int k = 0; k < 110 + floored; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = k < 110 ? 0.0f : 1.0f;
            p.process(l.data(), r.data(), 480);
            if (k == 0)
            {
                for (int i = 0; i < 16; ++i)
                    p.instance().write(p.schema(), "cyl[" + std::to_string(i) + "].bias", 0.003 * (i % 5) - 0.006, error);
                seeds();
            }
            for (std::size_t i = 0; i < l.size(); ++i)
            {
                std::uint32_t u[2];
                std::memcpy(&u[0], &l[i], 4);
                std::memcpy(&u[1], &r[i], 4);
                for (const std::uint32_t x : u)
                    h = (h ^ x) * 1099511628211ull;
            }
        }
        return h;
    }
}

TEST_CASE("every stated exhaust length is heard the same loaded alone and loaded after another build", "[exhaust][engine][rebuild][part-1]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    struct Length
    {
        const char* key;
        double shortV, longV;
        const char* file;
        std::vector<std::pair<const char*, double>> with;
        int floored = 20;
        const char* after = nullptr;                      // the build before it, if not the same one with the pipe long
    };
    // (the five a build leaves implied at 0, and the five with a length of their own; on the turbo four, with an external
    // gate for its pipe and a resonator for its two (the packed bottle's is resLen), and on the hot vee for the crossover's.
    // Floored 0.2 s after the key, 1.5 s for the gate's: shut, its pipe is not heard; at 1.5 s it stands 0.14 open)
    const std::vector<Length> lengths = {
        {"exhaust.primLen", 0.3, 1.2, "first", {}},
        {"exhaust.colLen", 0.1, 1.0, "first", {}},
        {"exhaust.mainLen", 0.5, 3.0, "first", {}},
        {"exhaust.mufLen", 0.2, 0.8, "first", {}},
        {"exhaust.tailLen", 0.2, 1.5, "first", {}},
        {"exhaust.gateLen", 0.08, 0.9, "first", {{"boost.gate", 1.0}}, 150},
        {"exhaust.resLen", 0.15, 0.9, "first", {{"exhaust.resonator", 3.0}}},
        {"exhaust.linkLen", 0.15, 1.5, "first", {{"exhaust.resonator", 1.0}}},
        {"exhaust.crossLen", 0.1, 0.9, "archetypes/twin-turbo-hot-vee-v8-40", {}},
        {"exhaust.postLen", 0.15, 1.5, "archetypes/twin-turbo-hot-vee-v8-40", {}},
        // (the muffler's and the tail's pipes do not steepen; what a stated one changes is the build's other pipes' start,
        // read after an engine whose primaries are longer than the four's: the single's, VER-G's rows of 31 Dec)
        {"exhaust.mufLen", 0.2, 0.0, "first", {}, 20, "engines/ref-00-single"},
        {"exhaust.tailLen", 0.2, 0.0, "first", {}, 20, "engines/ref-00-single"},
    };
    int apart = 0, unheard = 0;
    for (const Length& L : lengths)
    {
        EngineBuild own = test::engineBuild(*p, L.file);
        for (const auto& [k, v] : L.with)
            own.values[k] = std::vector<double>(2, v);
        EngineBuild b = own, longer = L.after != nullptr ? test::engineBuild(*p, L.after) : own;
        b.values[L.key] = std::vector<double>(2, L.shortV);
        if (L.after == nullptr)
            longer.values[L.key] = std::vector<double>(2, L.longV);
        std::uint64_t h[3];
        for (int route = 0; route < 3; ++route)
            h[route] = soundAfterKey(*p, route, b, longer, L.floored);
        const std::uint64_t base = soundAfterKey(*p, 0, own, longer, L.floored);
        const bool same = h[0] == h[1] && h[0] == h[2];
        char longText[32];
        std::snprintf(longText, sizeof longText, "%g", L.longV);
        const std::string before = L.after != nullptr ? std::string(L.after) : std::string(longText);
        std::printf("%s %g on %s: alone %016llx, after the default %016llx, after %s %016llx%s%s\n", L.key, L.shortV, L.file,
                    (unsigned long long)h[0], (unsigned long long)h[1], before.c_str(), (unsigned long long)h[2],
                    same ? "" : "  APART", base == h[0] ? "  (NOT HEARD: the same as the build's own)" : "");
        apart += same ? 0 : 1;
        unheard += base == h[0] ? 1 : 0;
    }
    CHECK(apart == 0);
    CHECK(unheard == 0);
    delete p;
}
