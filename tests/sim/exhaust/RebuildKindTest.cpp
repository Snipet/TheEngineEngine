// tests/sim/exhaust/RebuildKindTest.cpp: a muffler typed to another kind on a running engine is the one built from the
// start (sim/exhaust/slots.fm, the three-pass's pipes unpacked on every build). Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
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
        double rms[2] = {0.0, 0.0};     // 0.5 to 1 s after the write, and 2.5 to 3 s after it
        double corner[2] = {0.0, 0.0};
    };

    // first (or the hot vee) with `key` at `from` (both sides) from the start, typed to `to` at 4 s if typed (else built
    // with `to`); nudge: the walls that many kelvin warmer at 4 s (the floor). Read at 5 s: the used pipes' flags; and
    // the sound in two windows
    // (a switch's fixed figures, set alike in both runs: the crossover's for the post pipe's rows)
    std::vector<std::pair<std::string, double>> baseValues;

    Built builtSo(EnginePlayer& p, const char* file, const char* key, double from, double to, bool typed, double nudge = 0.0)
    {
        EngineBuild b = test::engineBuild(p, file);
        for (const auto& [k, v] : baseValues)
            b.values[k] = std::vector<double>(2, v);
        b.values[key] = std::vector<double>(2, typed ? from : to);
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;
        std::vector<float> l(480), r(480);
        Built out;
        double e[2] = {0.0, 0.0};
        float x1 = 0.0f, x2 = 0.0f;
        for (int k = 0; k < 700; ++k)
        {
            c.ignition = k < 100 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            if (typed && k == 400)
            {
                // (both sides: setSpec(path, v) writes the first alone)
                const int ix = p.specIndex(key);
                REQUIRE(ix >= 0);
                p.setSpec(static_cast<std::size_t>(ix), to, 0);
                p.setSpec(static_cast<std::size_t>(ix), to, 1);
            }
            if (nudge != 0.0 && k == 400)
                for (int s = 0; s < 7; ++s)
                {
                    const std::string path = "exh.b.heat.tWall[" + std::to_string(s) + "]";
                    double v = 0.0;
                    std::string error;
                    REQUIRE(p.instance().read(p.schema(), path, v, error));
                    REQUIRE(p.instance().write(p.schema(), path, v + nudge, error));
                }
            p.process(l.data(), r.data(), 480);
            const int win = k >= 450 && k < 500 ? 0 : (k >= 650 ? 1 : -1);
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
        for (int w = 0; w < 2; ++w)
            out.rms[w] = std::sqrt(e[w] / (50.0 * 480.0));
        return out;
    }
}

// The lead, 24 Dec 19:15Z and 19:40Z (and VER-G's rows, 25 Dec): the fault's shape is "a flag put right only at configure", and the property is that a
// build's sound is the build's, not its history's. Every switch a rebuild makes, set from the start to one and typed to
// another at 4 s, against the other from the start: every used pipe's flags the same, exactly; and the settled sound the
// build's: 2.5 to 3 s after the write, the rms within the larger of 10 % and 1.5 times the floor's, the sharpest step
// within the larger of 30 % and 1.5 times the floor's. The floor is the given itself with its walls 0.3 K warmer at 4 s
// (the hot vee's idle moves 6 to 9 % for that; first's 0.3 %). Half a second after the write (0.5 to 1 s) the same
// bounds hold but for two transients, printed and named (first: mufKind 0 to 2, bypass 0 to 1, both settled by 2.5 s;
// ruled out as their carrier: every field of the exhaust to 1 %, its heat, the books' gain, the rotor, the charge side, the
// ECU's loops; open). All bounds stated before the run (g-predictions-24dec.md, 19:16Z and 19:43Z)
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
        bool transient;     // named: its first window printed, not held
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
    for (double r : {1.0, 3.0})
        all.push_back({"archetypes/four-cam-v8-50", "exhaust.resonator", 0.0, r, false, {{"exhaust.crossKind", 2.0}, {"exhaust.crossAt", 1.0}}});
    int flagsBad = 0, settledBad = 0, earlyBad = 0;
    for (const Switch& s : all)
    {
        baseValues = s.base;
        const Built given = builtSo(*p, s.file, s.key, s.from, s.to, false);
        const Built typed = builtSo(*p, s.file, s.key, s.from, s.to, true);
        const Built floor = builtSo(*p, s.file, s.key, s.from, s.to, false, 0.3);
        std::string differ;
        int n = 0;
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
        bool in[2];
        std::string row;
        for (int w = 0; w < 2; ++w)
        {
            const double rr = typed.rms[w] / given.rms[w], cr = typed.corner[w] / given.corner[w];
            const double fr = std::fabs(floor.rms[w] / given.rms[w] - 1.0), fc = std::fabs(floor.corner[w] / given.corner[w] - 1.0);
            in[w] = std::fabs(rr - 1.0) < std::max(0.10, 1.5 * fr) && std::fabs(cr - 1.0) < std::max(0.30, 1.5 * fc);
            char b[160];
            std::snprintf(b, sizeof b, "; %s rms %.3f sharpest %.3f (floor %.3f, %.3f)", w == 0 ? "0.5 s on" : "2.5 s on", rr,
                          cr, floor.rms[w] / given.rms[w], floor.corner[w] / given.corner[w]);
            row += b;
        }
        std::printf("%s %s %.1f -> %.1f: flags differ %d%s%s%s%s\n", s.file, s.key, s.from, s.to, n, differ.c_str(),
                    row.c_str(), in[1] ? "" : "  <-- SETTLED NOT the build's",
                    in[0] ? "" : (s.transient ? "  (0.5 s on: a named transient)" : "  <-- 0.5 s on NOT the build's"));
        flagsBad += n != 0 ? 1 : 0;
        settledBad += in[1] ? 0 : 1;
        earlyBad += in[0] || s.transient ? 0 : 1;
    }
    baseValues.clear();
    std::printf("of %zu switches: flags not the build's %d; settled not %d; half a second on, not %d (two named transients "
                "aside)\n", all.size(), flagsBad, settledBad, earlyBad);
    CHECK(flagsBad == 0);
    CHECK(settledBad == 0);
    CHECK(earlyBad == 0);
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
