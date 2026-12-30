// tests/sim/combo/FuzzTest.cpp: package X's fuzzing inside the declared ranges. Random Specs (every field within its
// fminus::range, seeded: the seed reproduces it, tee-fuzz --seed N), each run for seconds of random pedals; then the
// same at the ranges' corners. Judged by combo::judgeFuzz: finite, no guard, no blast, not silent while running, not
// far over budget. A finding is reduced by tee-fuzz --reduce to the fields that matter.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <cstdlib>

using namespace combo;

namespace
{
    // checks: FMinus's bounds checks and loop budget on (a stop is reported); off in the nightly tier, as the
    // application ships, so that a crash there is a crash (01-rules.md section 4)
    void fuzz(std::uint64_t first, int count, double seconds, bool corners, bool checks)
    {
        REQUIRE(fuzzFields().size() > 50);
        for (std::uint64_t seed = first; seed < first + static_cast<std::uint64_t>(count); ++seed)
        {
            Times tm;
            const auto spec = randomSpec(seed, corners);
            tee::test::Scenario sc = fuzzScenario(spec, seed, seconds, tm);
            if (checks)
                sc.checks();
            const tee::test::Run r = sc.run(tm.end);
            Verdict v = judgeFuzz(r, tm);
            // the contract's heavy case (02-contracts section 9: reported, not required in real time): a custom rotary of
            // two or more rotors (each face solved twice a sample on a shared port) or of twelve or more cylinders.
            // Its cost is X-016's, reported here, not failed (Q measured 2 to 10 R on such builds).
            double custom = 0.0, rotors = 0.0, cylinders = 0.0;
            for (const Value& x : spec)
            {
                if (x.path == "engine.custom")
                    custom = x.value;
                else if (x.path == "engine.rotors")
                    rotors = x.value;
                else if (x.path == "engine.cylinders")
                    cylinders = x.value;
            }
            if (custom != 0.0 && (rotors >= 2.0 || cylinders >= 12.0))
            {
                for (auto it = v.failures.begin(); it != v.failures.end();)
                {
                    if (it->check == "cost")
                    {
                        WARN("known X-016 (the heavy case): seed " << seed << ": " << it->detail << " (custom, "
                                                                 << rotors << " rotors, " << cylinders << " cylinders)");
                        it = v.failures.erase(it);
                    }
                    else
                        ++it;
                }
            }
            const std::string name = std::string(corners ? "corners " : "random ") + std::to_string(seed);
            report(v, name, "fuzz", corners ? "corners" : "random");
            costWarning(v, name);
        }
    }

    // X-089's builds, run as the fuzz runs a seed (its drive, its judge, its report). The values given; every other
    // field at the seed's corner (corner) or at its default (the reduction's "the rest at its default")
    std::vector<Value> x089(const std::vector<Value>& set, bool corner)
    {
        std::vector<Value> spec;
        if (corner)
            spec = randomSpec(200, true);
        else
            for (const Field& f : fuzzFields())
                spec.push_back({f.path, f.def});
        for (const Value& v : set)
        {
            bool found = false;
            for (Value& x : spec)
                if (x.path == v.path)
                {
                    x.value = v.value;
                    found = true;
                }
            REQUIRE(found);
        }
        return spec;
    }

    void x089Play(const std::vector<Value>& spec, std::uint64_t drive, double seconds, const std::string& name)
    {
        Times tm;
        tee::test::Scenario sc = fuzzScenario(spec, drive, seconds, tm);
        const tee::test::Run r = sc.run(tm.end);
        const Verdict v = judgeFuzz(r, tm);
        report(v, name + ", drive " + std::to_string(drive), "fuzz", "corners");
        costWarning(v, name + ", drive " + std::to_string(drive));
    }

    // The lead's eight-field reduction of corners 200 (docs/handoffs/patches/x-089-reduced-build.json): 50 cc on the
    // default layout's eight cylinders (each at the 30 cc floor, a 33.7 mm bore), individual throttle plates, an 80 mm
    // runner and an 80 mm intake valve at 20 mm lift (used at the bore since the owner's cap of 21 Dec)
    const std::vector<Value> kX089Reduced = {
        {"engine.displacement", 5e-05}, {"engine.wallHeat", 1},   {"valve.model", 1},          {"valve.dIn", 0.08},
        {"valve.inLift", 0.02},         {"intake.model", 1},      {"intake.throttleKind", 1}, {"intake.runnerBore", 0.08}};
} // namespace

TEST_CASE("fuzz: random Spec seed 2 (the one that once crashed) with six seconds of random driving", "[fast][fast-1][combo][fuzz]")
{
    fuzz(2, 1, 6.0, false, true);
}

TEST_CASE("fuzz: the ranges' corners seed 3 (the one that once overshot) with six seconds of random driving",
          "[fast][fast-2][combo][fuzz]")
{
    fuzz(3, 1, 6.0, true, true);
}

// Corner 247 in the long run of 24 Dec: a guard's bound too near put it at rest 188 times in ten seconds, 0.31 s in first
TEST_CASE("fuzz: the ranges' corners seed 247 (the one the guard once stopped for ever) with one second of random driving",
          "[fast][fast-1][combo][fuzz]")
{
    fuzz(247, 1, 1.0, true, true);
}

TEST_CASE("fuzz: random Specs inside the ranges with seeds 1 to 6 and six seconds of random driving each",
          "[nightly][fuzz]")
{
    fuzz(1, 6, 6.0, false, false);
}

TEST_CASE("fuzz: the ranges' corners with seeds 1 to 6 and six seconds of random driving each",
          "[nightly][fuzz]")
{
    fuzz(1, 6, 6.0, true, false);
}

// Seeds 100 to 299, random and at the corners, ten seconds each: 400 runs (1139 s as one ctest entry on CI's runner).
// Four ctest entries of fifty seeds each, both kinds, so the runner's cores share them; together exactly the 400.
TEST_CASE("nightly fuzz: seeds 100 to 149 random and at the corners for ten seconds each", "[nightly][fuzz-long]")
{
    fuzz(100, 50, 10.0, false, false);
    fuzz(100, 50, 10.0, true, false);
}

TEST_CASE("nightly fuzz: seeds 150 to 199 random and at the corners for ten seconds each", "[nightly][fuzz-long]")
{
    fuzz(150, 50, 10.0, false, false);
    fuzz(150, 50, 10.0, true, false);
}

TEST_CASE("nightly fuzz: seeds 200 to 249 random and at the corners for ten seconds each", "[nightly][fuzz-long]")
{
    fuzz(200, 50, 10.0, false, false);
    fuzz(200, 50, 10.0, true, false);
}

TEST_CASE("nightly fuzz: seeds 250 to 299 random and at the corners for ten seconds each", "[nightly][fuzz-long]")
{
    fuzz(250, 50, 10.0, false, false);
    fuzz(250, 50, 10.0, true, false);
}

// X-089 (corners 200; N1's measure of 21 Dec: the cylinder's explicit step at the intake valve. A small cylinder whose
// valve fills it in less than a sample, V/(Cd A c) under dt, moves more than its own mass in one sample and diverges;
// an 80 mm valve at 20 mm lift on the reduction's 30 cc cylinders). The owner's cap (21 Dec: valves and runners used at
// most at the bore) keeps these builds under it by area; a multi-valve head with every valve at the bore crossed it
// again (X's matrix, 21 Dec: 158 of 384); N1's bound on the valve's flow (n1-x089-bound-029) and the ITB runners' books
// (n1-itb-books-029) hold them all (0 of 384). Its line left Known.h with them; these stay as the regression. Without
// the cap the reduction diverged at 2.64 s under seed 200's drive (1085 restarts); corner 200 at 101325 Pa at 11.44 s
// under drives 203, 204 and 215.
TEST_CASE("fuzz: X-089's eight-field reduction under seed 200's drive for three seconds (it diverged at 2.64 s)",
          "[fast][fast-2][combo][fuzz]")
{
    x089Play(x089(kX089Reduced, false), 200, 3.0, "x089 reduction");
}

TEST_CASE("nightly fuzz: X-089's reduction and corner 200 under their drives and the corner with its valve and runner under its bore",
          "[nightly][fuzz-long]")
{
    for (const std::uint64_t drive : {200u, 203u, 204u, 215u})
        x089Play(x089(kX089Reduced, false), drive, 12.0, "x089 reduction");
    for (const std::uint64_t drive : {203u, 204u, 215u})
        x089Play(x089({{"env.pressure", 101325.0}}, true), drive, 12.0, "x089 corners 200 at 101325 Pa");
    // the integrator's watch on the exhaust (bore-cap.md section 5): the corner's own 120 mm primaries on its 31.7 mm
    // bore (a single), with the valve and the runner stated under the bore (30 mm), so that no cap is taken; at the corner's
    // 110 kPa
    for (std::uint64_t drive = 200; drive <= 215; ++drive)
        x089Play(x089({{"valve.dIn", 0.03}, {"intake.runnerBore", 0.03}}, true), drive, 10.0,
                 "x089 corners 200 under the bore");
}

// X-089's multi-valve heads (X's matrix on the cap, 21 Dec): the reduction with four or five valves a cylinder, each
// intake valve held at the bore. On the cap alone 158 of the matrix's 384 runs failed; these 28 (every failing row,
// under the two drives that failed in all of them) are its sample, and the whole matrix is the cure's acceptance
// (docs/handoffs/x-bore-cap-read.md).
TEST_CASE("nightly fuzz: X-089's multi-valve heads with every valve at the bore under drives 200 and 206",
          "[nightly][fuzz-long]")
{
    struct Row
    {
        double boreStroke, valves, portIn;
    };
    for (const Row& row : {Row{1, 4, 2}, Row{1, 5, 1.35}, Row{1, 5, 2}, Row{2, 4, 1.35}, Row{2, 4, 2}, Row{2, 5, 1.35},
                           Row{2, 5, 2}})
        for (const double pressure : {101325.0, 110000.0})
            for (const std::uint64_t drive : {200u, 206u})
            {
                std::vector<Value> set = kX089Reduced;
                set.push_back({"engine.boreStroke", row.boreStroke});
                set.push_back({"valve.valves", row.valves});
                set.push_back({"valve.portIn", row.portIn});
                set.push_back({"env.pressure", pressure});
                char name[96];
                std::snprintf(name, sizeof name, "x089 reduction, bore/stroke %g, %g valves, portIn %g, %.0f Pa",
                              row.boreStroke, row.valves, row.portIn, pressure);
                x089Play(x089(set, false), drive, 10.0, name);
            }
}
