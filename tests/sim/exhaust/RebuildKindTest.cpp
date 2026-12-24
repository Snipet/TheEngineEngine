// tests/sim/exhaust/RebuildKindTest.cpp: a muffler typed to another kind on a running engine is the one built from the
// start (sim/exhaust/slots.fm, the three-pass's pipes unpacked on every build). Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <map>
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
