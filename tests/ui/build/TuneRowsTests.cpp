// tests/ui/build/TuneRowsTests.cpp: T1, TUNE's rows the engine does not read, proved on the model (docs/handoffs/
// u2-tune-dead-rows.md, ruled 10 Dec). A petrol and a diesel shipped build, under each ECU model (the petrol also under
// fuel model 1): every ecu.* field of the Spec moved alone (a switch flipped, a choice changed, a number moved within its
// range, a table's or a curve's every element), the model run over one script (started, full throttle to the limiter,
// lifted into the overrun), its samples compared bit for bit with the same run untouched. A field the field's gate
// would hide (its block's switch, a map's formula, the limiter's soft kind) is moved with that gate open in both runs.
// A row tune::ecuRowsNotRead calls dead moves nothing. A row it calls live moves the engine, or it is on kNotReached,
// named with the reason the script does not reach it; a listed row that now moves fails too (the list is kept true).
// Fails under: a dead row called live (pops under Maps), a live one called dead (timing anywhere), the diesel's
// limiter kind called live under Maps.
#include "build/BuildKit.h"

#include "views/tune/TuneRows.h"

#include "tee/EnginePlayer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;
    namespace tu = tee::ui::tune;

    using Sets = std::vector<std::pair<std::string, double>>;

    // The gate that hides a field, opened in both runs (its block's switch on, a map's formula off, the soft limiter)
    Sets gateOf(const std::string& path)
    {
        const auto in = [&](const char* p) { return path.rfind(p, 0) == 0; };
        if (in("ecu.launch."))
            return { { "ecu.launch.on", 1 } };
        if (in("ecu.traction."))
            return { { "ecu.traction.on", 1 } };
        if (in("ecu.antiLag."))
            return { { "ecu.antiLag.on", 1 } };
        if (in("ecu.nitrous."))
            return { { "ecu.nitrous.on", 1 } };
        if (in("ecu.knock."))
            return { { "ecu.knock.on", 1 }, { "ecu.timing", 15 } };
        if (in("ecu.limiter.soft") || in("ecu.limiter.retard"))
            return { { "ecu.limiter.kind", 2 } };
        for (const char* m : { "spark", "lambda", "boost", "camIn", "camEx", "pedal", "lift", "knockLimit" })
            if (in((std::string("ecu.maps.") + m + ".").c_str()))
                return { { std::string("ecu.maps.") + m + "Auto", 0 } };
        return {};
    }

    std::uint64_t run(Rig& rig, const tee::EngineBuild& b, const Sets& state, const Sets& gate, const std::vector<int>& fields)
    {
        std::string error;
        auto p = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(p != nullptr, error);
        if (!p)
            return 0;
        tee::applyBuild(*p, b);
        for (const Sets* s : { &state, &gate })
            for (const auto& [path, v] : *s)
                CHECK_MSG(p->setSpec(path, v, error), path + ": " + error);
        for (const int field : fields)
        {
            const auto& f = p->specFields()[static_cast<std::size_t>(field)];
            for (std::size_t e = 0; e < f.count; ++e)
            {
                const double v = p->spec(static_cast<std::size_t>(field), e);
                double n = v * 1.3 + 0.1;
                if (f.isBool())
                    n = v != 0.0 ? 0.0 : 1.0;
                else if (f.isInt() || !f.choices.empty())
                    n = v == f.minimum ? f.minimum + 1.0 : f.minimum;
                else if (f.hasRange)
                {
                    const double d = 0.31 * (f.maximum - f.minimum);
                    n = v + d <= f.maximum ? v + d : v - d;
                }
                p->setSpec(static_cast<std::size_t>(field), n, e);
            }
        }
        auto& c = p->controls();
        std::vector<float> l(256), r(256);
        std::uint64_t h = 1469598103934665603ull;
        const auto play = [&](double s) {
            for (int i = 0, n = static_cast<int>(s * 48000.0 / 256.0); i < n; ++i)
            {
                p->process(l.data(), r.data(), 256);
                for (std::size_t k = 0; k < 256; k += 4)
                {
                    std::uint32_t u;
                    std::memcpy(&u, &l[k], 4);
                    h = (h ^ u) * 1099511628211ull;
                }
            }
        };
        c.ignition = tee::EnginePlayer::kIgnitionStart;
        play(0.8);
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        play(0.4);
        c.throttle = 1.0f;
        play(1.6);
        c.throttle = 0.0f;
        play(1.2);
        return h;
    }

    struct State
    {
        const char* name;
        const char* file;
        Sets sets;
    };
    // The six states: every reason a row is left out has one that shows it (Pops: Maps, a diesel, the physical burn)
    const State kStates[] = {
        { "petrol, reference ECU", "boost/turbo-four.json", { { "ecu.model", 0 }, { "fuel.model", 0 } } },
        { "petrol, Maps", "boost/turbo-four.json", { { "ecu.model", 1 }, { "fuel.model", 0 } } },
        { "petrol, reference ECU, fuel model 1", "boost/turbo-four.json", { { "ecu.model", 0 }, { "fuel.model", 1 } } },
        { "petrol, Maps, fuel model 1", "boost/turbo-four.json", { { "ecu.model", 1 }, { "fuel.model", 1 } } },
        { "diesel, reference ECU", "diesel-pickup-tuned.json", { { "ecu.model", 0 } } },
        { "diesel, Maps", "diesel-pickup-tuned.json", { { "ecu.model", 1 } } },
    };

    // A state's build loaded, its facts set, the build as the player takes it; the Spec's ecu.* fields T1 moves
    struct Loaded
    {
        tee::EngineBuild build;
        tu::RowsState rows;
        std::vector<std::pair<int, std::string>> ecu;   // the player's Spec index and path
    };
    bool load(Rig& rig, const State& s, Loaded& out)
    {
        std::vector<std::string> warnings;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / s.file, tee::BuildPart::Whole, warnings, error), error);
        for (const auto& [path, v] : s.sets)
            rig.doc->set(rig.doc->find(path), v);
        out.rows = tu::rowsState(*rig.doc);
        CHECK(out.rows.known);
        auto probe = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        std::string warns;
        CHECK_MSG(probe && tee::parseBuild(*probe, rig.build->save(), "doc", out.build, error, warns, false), error);
        if (!probe)
            return false;
        for (std::size_t i = 0; i < probe->specFields().size(); ++i)
        {
            const std::string& path = probe->specFields()[i].path;
            if (path.rfind("ecu.", 0) == 0 && path != "ecu.model" && path != "ecu.rev" && path.find("Key") == std::string::npos)
                out.ecu.emplace_back(static_cast<int>(i), path);
        }
        return true;
    }
    Sets gatesOf(const std::vector<std::pair<int, std::string>>& fields)
    {
        Sets g;
        for (const auto& f : fields)
            for (const auto& x : gateOf(f.second))
                if (std::find(g.begin(), g.end(), x) == g.end())
                    g.push_back(x);
        return g;
    }

    // T1 (a), FAST (the lead's ruling, 10 Dec 21:32): per state, one run with EVERY left-out row moved at once (their
    // gates open), bit for bit against the same gates untouched. Identical: every left-out row is dead in that state.
    // Not: each is moved alone and the ones that move are NAMED, and the case fails.
    // What it cannot see: two left-out rows whose effects cancel to the bit (not credible); a row dead in these six
    // states and live in a seventh; a live row the script does not reach (T1 (b), nightly, is for those).
    // Fails under: a live row left out (timing under the reference ECU: named).
    BUILD_TEST(tuneRowsTest, "build.tune.rows")
    {
        int states = 0, outRows = 0;
        for (const State& s : kStates)
        {
            Loaded ld;
            if (!load(rig, s, ld))
                return 0;
            std::vector<std::pair<int, std::string>> out;
            for (const auto& f : ld.ecu)
                if (!tu::ecuRowRead(ld.rows, f.second))
                    out.push_back(f);
            const Sets gate = gatesOf(out);
            std::vector<int> all;
            for (const auto& f : out)
                all.push_back(f.first);
            const std::uint64_t base = run(rig, ld.build, s.sets, gate, {});
            if (run(rig, ld.build, s.sets, gate, all) != base)
            {
                std::string moved;
                for (const auto& f : out)
                    if (run(rig, ld.build, s.sets, gatesOf({ f }), { f.first }) != run(rig, ld.build, s.sets, gatesOf({ f }), {}))
                        moved += f.second + " ";
                CHECK_MSG(false, std::string(s.name) + ": rows left out move the engine: " + (moved.empty() ? "(only together)" : moved));
            }
            ++states;
            outRows += static_cast<int>(out.size());
        }
        std::printf("  %d states: the %d rows left out, moved together with their gates open, move nothing\n", states, outRows);
        return 0;
    }

    // T1 (b), NIGHTLY (its own ctest, label nightly: the lead's ruling, 10 Dec 21:32): each SHOWN row moved alone, its
    // gate open in both runs, must move the engine; a row the script does not reach is named and counted, and the count
    // may only fall (kNotReached).
    BUILD_TEST(tuneRowsNightlyTest, "build.tunenightly.rows")
    {
        // The shown rows the script does not reach, by state, with why (from the run of 10 Dec; the count may only fall)
        const std::set<std::string> kNotReached = {
            // Behind a button, a mode or a condition the script does not make (launch: its button; traction and the pit
            // limiter: drive mode; nitrous: its button; knock: knocking; over-boost: boost over its cut; a diesel's brakes:
            // their switch; the full-load curve's speeds and the ceilings: governor 2), the maps' tables (not read by the
            // script's run even with their formula off: open, for U2 with the lead), and Maps' blocks on a diesel (open:
            // some may be dead there, to be read in sim/ before a rule is made).
            "petrol, Maps: ecu.launch.on", "petrol, Maps: ecu.launch.speed", "petrol, Maps: ecu.launch.retard",
            "petrol, Maps: ecu.launch.flatShift", "petrol, Maps: ecu.overrun.retard", "petrol, Maps: ecu.knock.on",
            "petrol, Maps: ecu.knock.step", "petrol, Maps: ecu.knock.most", "petrol, Maps: ecu.knock.recover",
            "petrol, Maps: ecu.traction.on", "petrol, Maps: ecu.traction.slip",
            "petrol, Maps: ecu.traction.pitSpeed", "petrol, Maps: ecu.antiLag.low",
            "petrol, Maps: ecu.antiLag.lambda", "petrol, Maps: ecu.nitrous.on", "petrol, Maps: ecu.nitrous.low",
            "petrol, Maps: ecu.nitrous.gear", "petrol, Maps: ecu.nitrous.retard", "petrol, Maps: ecu.nitrous.lambda",
            "petrol, Maps: ecu.maps.spark.x", "petrol, Maps: ecu.maps.spark.y", "petrol, Maps: ecu.maps.spark.z",
            "petrol, Maps: ecu.maps.spark.nx", "petrol, Maps: ecu.maps.spark.ny", "petrol, Maps: ecu.maps.lambda.x",
            "petrol, Maps: ecu.maps.lambda.y", "petrol, Maps: ecu.maps.lambda.z", "petrol, Maps: ecu.maps.lambda.nx",
            "petrol, Maps: ecu.maps.lambda.ny", "petrol, Maps: ecu.maps.lambdaAuto",
            "petrol, Maps: ecu.maps.boost.x", "petrol, Maps: ecu.maps.boost.y", "petrol, Maps: ecu.maps.boost.z",
            "petrol, Maps: ecu.maps.boost.nx", "petrol, Maps: ecu.maps.boost.ny", "petrol, Maps: ecu.maps.boostAuto",
            "petrol, Maps: ecu.maps.camIn.x", "petrol, Maps: ecu.maps.camIn.y", "petrol, Maps: ecu.maps.camIn.z",
            "petrol, Maps: ecu.maps.camIn.nx", "petrol, Maps: ecu.maps.camIn.ny", "petrol, Maps: ecu.maps.camInAuto",
            "petrol, Maps: ecu.maps.camEx.x", "petrol, Maps: ecu.maps.camEx.y", "petrol, Maps: ecu.maps.camEx.z",
            "petrol, Maps: ecu.maps.camEx.nx", "petrol, Maps: ecu.maps.camEx.ny", "petrol, Maps: ecu.maps.camExAuto",
            "petrol, Maps: ecu.maps.pedal.x", "petrol, Maps: ecu.maps.pedal.y", "petrol, Maps: ecu.maps.pedal.z",
            "petrol, Maps: ecu.maps.pedal.nx", "petrol, Maps: ecu.maps.pedal.ny", "petrol, Maps: ecu.maps.pedalAuto",
            "petrol, Maps: ecu.maps.lift.x", "petrol, Maps: ecu.maps.lift.y", "petrol, Maps: ecu.maps.lift.z",
            "petrol, Maps: ecu.maps.lift.nx", "petrol, Maps: ecu.maps.lift.ny", "petrol, Maps: ecu.maps.liftAuto",
            "petrol, Maps: ecu.maps.knockLimit.x", "petrol, Maps: ecu.maps.knockLimit.y",
            "petrol, Maps: ecu.maps.knockLimit.z", "petrol, Maps: ecu.maps.knockLimit.nx",
            "petrol, Maps: ecu.maps.knockLimit.ny", "petrol, Maps: ecu.maps.knockLimitAuto",
            "petrol, Maps: ecu.overBoost", "petrol, Maps, fuel model 1: ecu.launch.on",
            "petrol, Maps, fuel model 1: ecu.launch.speed", "petrol, Maps, fuel model 1: ecu.launch.retard",
            "petrol, Maps, fuel model 1: ecu.launch.flatShift", "petrol, Maps, fuel model 1: ecu.knock.most",
            "petrol, Maps, fuel model 1: ecu.traction.on", "petrol, Maps, fuel model 1: ecu.traction.slip",
            "petrol, Maps, fuel model 1: ecu.traction.pitSpeed", "petrol, Maps, fuel model 1: ecu.nitrous.on",
            "petrol, Maps, fuel model 1: ecu.nitrous.low", "petrol, Maps, fuel model 1: ecu.nitrous.gear",
            "petrol, Maps, fuel model 1: ecu.nitrous.retard", "petrol, Maps, fuel model 1: ecu.nitrous.lambda",
            "petrol, Maps, fuel model 1: ecu.maps.spark.x", "petrol, Maps, fuel model 1: ecu.maps.spark.y",
            "petrol, Maps, fuel model 1: ecu.maps.spark.z", "petrol, Maps, fuel model 1: ecu.maps.spark.nx",
            "petrol, Maps, fuel model 1: ecu.maps.spark.ny", "petrol, Maps, fuel model 1: ecu.maps.lambda.x",
            "petrol, Maps, fuel model 1: ecu.maps.lambda.y", "petrol, Maps, fuel model 1: ecu.maps.lambda.z",
            "petrol, Maps, fuel model 1: ecu.maps.lambda.nx", "petrol, Maps, fuel model 1: ecu.maps.lambda.ny",
            "petrol, Maps, fuel model 1: ecu.maps.lambdaAuto", "petrol, Maps, fuel model 1: ecu.maps.boost.x",
            "petrol, Maps, fuel model 1: ecu.maps.boost.y", "petrol, Maps, fuel model 1: ecu.maps.boost.z",
            "petrol, Maps, fuel model 1: ecu.maps.boost.nx", "petrol, Maps, fuel model 1: ecu.maps.boost.ny",
            "petrol, Maps, fuel model 1: ecu.maps.boostAuto", "petrol, Maps, fuel model 1: ecu.maps.camIn.x",
            "petrol, Maps, fuel model 1: ecu.maps.camIn.y", "petrol, Maps, fuel model 1: ecu.maps.camIn.z",
            "petrol, Maps, fuel model 1: ecu.maps.camIn.nx", "petrol, Maps, fuel model 1: ecu.maps.camIn.ny",
            "petrol, Maps, fuel model 1: ecu.maps.camInAuto", "petrol, Maps, fuel model 1: ecu.maps.camEx.x",
            "petrol, Maps, fuel model 1: ecu.maps.camEx.y", "petrol, Maps, fuel model 1: ecu.maps.camEx.z",
            "petrol, Maps, fuel model 1: ecu.maps.camEx.nx", "petrol, Maps, fuel model 1: ecu.maps.camEx.ny",
            "petrol, Maps, fuel model 1: ecu.maps.camExAuto", "petrol, Maps, fuel model 1: ecu.maps.pedal.x",
            "petrol, Maps, fuel model 1: ecu.maps.pedal.y", "petrol, Maps, fuel model 1: ecu.maps.pedal.z",
            "petrol, Maps, fuel model 1: ecu.maps.pedal.nx", "petrol, Maps, fuel model 1: ecu.maps.pedal.ny",
            "petrol, Maps, fuel model 1: ecu.maps.pedalAuto", "petrol, Maps, fuel model 1: ecu.maps.lift.x",
            "petrol, Maps, fuel model 1: ecu.maps.lift.y", "petrol, Maps, fuel model 1: ecu.maps.lift.z",
            "petrol, Maps, fuel model 1: ecu.maps.lift.nx", "petrol, Maps, fuel model 1: ecu.maps.lift.ny",
            "petrol, Maps, fuel model 1: ecu.maps.liftAuto", "petrol, Maps, fuel model 1: ecu.maps.knockLimit.x",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.y", "petrol, Maps, fuel model 1: ecu.maps.knockLimit.z",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.nx",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.ny",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimitAuto", "petrol, Maps, fuel model 1: ecu.overBoost",
            "diesel, reference ECU: ecu.engineBrake", "diesel, reference ECU: ecu.brakeSwitch",
            "diesel, reference ECU: ecu.brakeValve", "diesel, reference ECU: ecu.brakeMin",
            "diesel, reference ECU: ecu.exhaustBrake", "diesel, reference ECU: ecu.exBrakeLimit",
            "diesel, reference ECU: ecu.exBrakeLeak", "diesel, reference ECU: ecu.fuelCurveRpm",
            "diesel, reference ECU: ecu.torqueMax", "diesel, reference ECU: ecu.powerMax",
            "diesel, Maps: ecu.launch.on", "diesel, Maps: ecu.launch.speed", "diesel, Maps: ecu.launch.retard",
            "diesel, Maps: ecu.launch.flatShift", "diesel, Maps: ecu.overrun.fuel",
            "diesel, Maps: ecu.overrun.retard", "diesel, Maps: ecu.knock.on", "diesel, Maps: ecu.knock.step",
            "diesel, Maps: ecu.knock.most", "diesel, Maps: ecu.knock.recover", "diesel, Maps: ecu.idle.coldRise",
            "diesel, Maps: ecu.idle.speed", "diesel, Maps: ecu.traction.on", "diesel, Maps: ecu.traction.slip",
            "diesel, Maps: ecu.traction.pitSpeed", "diesel, Maps: ecu.antiLag.on", "diesel, Maps: ecu.antiLag.low",
            "diesel, Maps: ecu.antiLag.high", "diesel, Maps: ecu.antiLag.retard", "diesel, Maps: ecu.antiLag.lambda",
            "diesel, Maps: ecu.nitrous.on", "diesel, Maps: ecu.nitrous.low", "diesel, Maps: ecu.nitrous.gear",
            "diesel, Maps: ecu.nitrous.retard", "diesel, Maps: ecu.nitrous.lambda", "diesel, Maps: ecu.maps.spark.x",
            "diesel, Maps: ecu.maps.spark.y", "diesel, Maps: ecu.maps.spark.z", "diesel, Maps: ecu.maps.spark.nx",
            "diesel, Maps: ecu.maps.spark.ny", "diesel, Maps: ecu.maps.sparkAuto", "diesel, Maps: ecu.maps.lambda.x",
            "diesel, Maps: ecu.maps.lambda.y", "diesel, Maps: ecu.maps.lambda.z", "diesel, Maps: ecu.maps.lambda.nx",
            "diesel, Maps: ecu.maps.lambda.ny", "diesel, Maps: ecu.maps.lambdaAuto",
            "diesel, Maps: ecu.maps.boost.x", "diesel, Maps: ecu.maps.boost.y", "diesel, Maps: ecu.maps.boost.z",
            "diesel, Maps: ecu.maps.boost.nx", "diesel, Maps: ecu.maps.boost.ny", "diesel, Maps: ecu.maps.boostAuto",
            "diesel, Maps: ecu.maps.camIn.x", "diesel, Maps: ecu.maps.camIn.y", "diesel, Maps: ecu.maps.camIn.z",
            "diesel, Maps: ecu.maps.camIn.nx", "diesel, Maps: ecu.maps.camIn.ny", "diesel, Maps: ecu.maps.camInAuto",
            "diesel, Maps: ecu.maps.camEx.x", "diesel, Maps: ecu.maps.camEx.y", "diesel, Maps: ecu.maps.camEx.z",
            "diesel, Maps: ecu.maps.camEx.nx", "diesel, Maps: ecu.maps.camEx.ny", "diesel, Maps: ecu.maps.camExAuto",
            "diesel, Maps: ecu.maps.pedal.x", "diesel, Maps: ecu.maps.pedal.y", "diesel, Maps: ecu.maps.pedal.z",
            "diesel, Maps: ecu.maps.pedal.nx", "diesel, Maps: ecu.maps.pedal.ny", "diesel, Maps: ecu.maps.pedalAuto",
            "diesel, Maps: ecu.maps.lift.x", "diesel, Maps: ecu.maps.lift.y", "diesel, Maps: ecu.maps.lift.z",
            "diesel, Maps: ecu.maps.lift.nx", "diesel, Maps: ecu.maps.lift.ny", "diesel, Maps: ecu.maps.liftAuto",
            "diesel, Maps: ecu.maps.knockLimit.x", "diesel, Maps: ecu.maps.knockLimit.y",
            "diesel, Maps: ecu.maps.knockLimit.z", "diesel, Maps: ecu.maps.knockLimit.nx",
            "diesel, Maps: ecu.maps.knockLimit.ny", "diesel, Maps: ecu.maps.knockLimitAuto",
            "diesel, Maps: ecu.engineBrake", "diesel, Maps: ecu.brakeSwitch", "diesel, Maps: ecu.brakeValve",
            "diesel, Maps: ecu.brakeMin", "diesel, Maps: ecu.exhaustBrake", "diesel, Maps: ecu.exBrakeLimit",
            "diesel, Maps: ecu.exBrakeLeak", "diesel, Maps: ecu.fuelCurveRpm", "diesel, Maps: ecu.torqueMax",
            "diesel, Maps: ecu.powerMax", "diesel, Maps: ecu.overBoost",
        };
        int live = 0, notReached = 0;
        std::set<std::string> seen;
        for (const State& s : kStates)
        {
            Loaded ld;
            if (!load(rig, s, ld))
                return 0;
            std::string named;
            for (const auto& f : ld.ecu)
            {
                if (!tu::ecuRowRead(ld.rows, f.second))
                    continue;
                ++live;
                const Sets gate = gatesOf({ f });
                if (run(rig, ld.build, s.sets, gate, { f.first }) != run(rig, ld.build, s.sets, gate, {}))
                    continue;
                const std::string key = std::string(s.name) + ": " + f.second;
                ++notReached;
                seen.insert(key);
                named += f.second.substr(4) + " ";
                CHECK_MSG(kNotReached.count(key) == 1, key + " does not move the engine and is not on kNotReached");
            }
            std::printf("  %s: not reached by the script: %s\n", s.name, named.empty() ? "(none)" : named.c_str());
        }
        for (const std::string& k : kNotReached)
            CHECK_MSG(seen.count(k) == 1, k + " is on kNotReached and now moves the engine: take it off");
        std::printf("  %d shown rows run; %d not reached by the script (kNotReached: %zu)\n", live, notReached, kNotReached.size());
        return 0;
    }

    // T2, the page: in the four states (reference or Maps, petrol or diesel) TUNE's left-out rows are on no page and are
    // in the frame's fields not read; the rows it keeps are on a page; its notes say each reason that applies; every
    // field a person sets is on a page or said not read (the frame's rule).
    // Fails under: sectionOmits not following ecuRowsNotRead (a dead row on the page, or a live one off it).
    BUILD_TEST(tuneRowsPageTest, "build.tune.rows.page")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        struct State
        {
            const char* name;
            const char* file;
            double model;
            const char* note;   // a note this state's page must have
        };
        const State states[] = {
            { "petrol, reference ECU", "boost/turbo-four.json", 0, "THE REFERENCE ECU: LAUNCH" },
            { "petrol, Maps", "boost/turbo-four.json", 1, "POPS: UNDER MAPS" },
            { "diesel, reference ECU", "diesel-pickup-tuned.json", 0, "POPS: A PETROL ENGINE'S" },
            { "diesel, Maps", "diesel-pickup-tuned.json", 1, "A DIESEL'S LIMITER CUTS FUEL" },
            { "diesel, Maps", "diesel-pickup-tuned.json", 1, "POPS: A PETROL ENGINE'S" },
        };
        for (const State& st : states)
        {
            std::vector<std::string> warnings;
            std::string error;
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / st.file, tee::BuildPart::Whole, warnings, error), error);
            doc.set(doc.find("ecu.model"), st.model);
            f.show(f.find("tune"));
            f.selection().clear();
            rig.host->tick(5);
            const std::vector<std::string> out = tu::ecuRowsNotRead(doc);
            CHECK_MSG(!out.empty(), st.name);
            const std::vector<int> shown = f.fieldsShown(), said = f.fieldsNotRead();
            const auto has = [](const std::vector<int>& v, int i) { return std::find(v.begin(), v.end(), i) != v.end(); };
            for (int i = 0; i < doc.count(); ++i)
            {
                const tee::ui::FieldInfo& info = doc.info(i);
                if (info.hidden)
                    continue;
                const bool off = std::find(out.begin(), out.end(), info.path) != out.end();
                if (info.path.rfind("ecu.", 0) == 0)
                    CHECK_MSG(off ? (!has(shown, i) && has(said, i)) : has(shown, i),
                              std::string(st.name) + ": " + info.path + (off ? " is on a page or not said" : " is on no page"));
                CHECK_MSG(has(shown, i) || has(said, i), std::string(st.name) + ": " + info.path + " is on no page");
            }
            std::string notes;
            for (const std::string& n : f.workspace(f.find("tune")).sectionNotes("ecu"))
                notes += n + " | ";
            CHECK_MSG(notes.find(st.note) != std::string::npos, std::string(st.name) + ": " + notes);
            std::printf("  %s: %zu ecu rows left out, said; notes: %s\n", st.name, out.size(), notes.c_str());
        }
        return 0;
    }

    // T3: no shipped build changes value when it is opened on TUNE (its page made, its notes and rows worked out).
    // Fails under: a TUNE page or note writing to the document.
    BUILD_TEST(tuneRowsUntouchedTest, "build.tune.rows.untouched")
    {
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        tee::ui::AppFrame& f = *rig.frame;
        int opened = 0;
        for (const std::filesystem::path& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
                continue;
            std::vector<double> before;
            for (int i = 0; i < rig.doc->count(); ++i)
                before.push_back(rig.doc->get(i));
            f.show(f.find("tune"));
            f.selection().clear();
            rig.host->tick(2);
            (void)tu::ecuRowsNotRead(*rig.doc);
            (void)tu::ecuRowsNotes(*rig.doc);
            for (int i = 0; i < rig.doc->count(); ++i)
            {
                const double a = before[static_cast<std::size_t>(i)], b = rig.doc->get(i);
                CHECK_MSG(a == b || (std::isnan(a) && std::isnan(b)), file.filename().string() + ": " + rig.doc->info(i).path + " moved");
            }
            ++opened;
        }
        std::printf("  %d shipped builds opened on TUNE: no field moved\n", opened);
        return 0;
    }
}
