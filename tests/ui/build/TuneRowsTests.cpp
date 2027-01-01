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
#include "TextInk.h"
#include "build/BuildKit.h"

#include "views/tune/Tune.h"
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

    // `fields`: their maps get axes (in both runs); moved only when `move`
    std::uint64_t run(Rig& rig, const tee::EngineBuild& b, const Sets& state, const Sets& gate, const std::vector<int>& fields,
                      bool move = true, bool axes = true)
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
        // a map's table is read only once it has its axes (sim/ecu/maps.fm:131-136, what the bake writes): each map a
        // field of which is moved gets four speeds and four loads in both runs, so its table is what the engine reads
        for (const int field : axes ? fields : std::vector<int>{})
        {
            const std::string& fp = p->specFields()[static_cast<std::size_t>(field)].path;
            if (fp.rfind("ecu.maps.", 0) != 0)
                continue;
            const std::string m = fp.substr(0, fp.find('.', 9));
            if (m.find("Auto") != std::string::npos || m.find("Key") != std::string::npos)
                continue;
            const int ix = p->specIndex(m + ".x"), iy = p->specIndex(m + ".y");
            CHECK_MSG(p->setSpec(m + ".nx", 4, error) && p->setSpec(m + ".ny", 4, error) && ix >= 0 && iy >= 0, m + ": " + error);
            if (ix < 0 || iy < 0)
                continue;
            const double xs[4] = { 105.0, 300.0, 500.0, 700.0 }, ys[4] = { 0.0, 0.33, 0.66, 1.0 };
            for (std::size_t k = 0; k < 4; ++k)
            {
                p->setSpec(static_cast<std::size_t>(ix), xs[k], k);
                p->setSpec(static_cast<std::size_t>(iy), ys[k], k);
            }
        }
        for (const int field : move ? fields : std::vector<int>{})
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
        const auto mix = [&](const void* v) {
            std::uint32_t u;
            std::memcpy(&u, v, 4);
            h = (h ^ u) * 1099511628211ull;
        };
        // what a row could move without moving the sound in the script's 4 s (X's examination, mend 3): the engine's
        // torque and speed, the boost, the lambda and the spark asked, each block, bit for bit
        std::vector<int> tel;
        for (const char* name : { "engine.torque", "engine.speed", "boost.pressure", "ecu.lambda", "ecu.advance" })
            if (const int t = p->telemetryIndex(name); t >= 0)
                tel.push_back(t);
        const auto play = [&](double s) {
            for (int i = 0, n = static_cast<int>(s * 48000.0 / 256.0); i < n; ++i)
            {
                p->process(l.data(), r.data(), 256);
                for (std::size_t k = 0; k < 256; ++k)   // both channels, every sample (mend 2)
                {
                    mix(&l[k]);
                    mix(&r[k]);
                }
                for (const int t : tel)
                {
                    const float v = static_cast<float>(p->telemetry(static_cast<std::size_t>(t)));
                    mix(&v);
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

    // The shown rows the script does not reach, by state, with why (T1 (b)'s list: its count may only fall)
    const std::set<std::string> kNotReached = {
            // Behind a button, a mode or a condition the script does not make (launch: its button; traction and the pit
            // limiter: drive mode; nitrous: its button; knock: knocking; over-boost: boost over its cut; a diesel's brakes:
            // their switch; the full-load curve's speeds and the ceilings: governor 2), the maps' tables the script's run
            // does not read with their axes given (the spark table now moves; the rest are open), and Maps' blocks on a
            // diesel (open: some may be dead there, to be read in sim/ before a rule is made).
            "petrol, Maps: ecu.launch.on", "petrol, Maps: ecu.launch.speed", "petrol, Maps: ecu.launch.retard",
            "petrol, Maps: ecu.launch.flatShift", "petrol, Maps: ecu.knock.on",
            "petrol, Maps: ecu.knock.step", "petrol, Maps: ecu.knock.most", "petrol, Maps: ecu.knock.recover",
            "petrol, Maps: ecu.traction.on", "petrol, Maps: ecu.traction.slip",
            "petrol, Maps: ecu.traction.pitSpeed", "petrol, Maps: ecu.antiLag.lambda", "petrol, Maps: ecu.nitrous.on", "petrol, Maps: ecu.nitrous.low",
            "petrol, Maps: ecu.nitrous.gear", "petrol, Maps: ecu.nitrous.retard", "petrol, Maps: ecu.nitrous.lambda",
            "petrol, Maps: ecu.maps.spark.x", "petrol, Maps: ecu.maps.spark.y", "petrol, Maps: ecu.maps.lambda.x",
            "petrol, Maps: ecu.maps.lambda.y", "petrol, Maps: ecu.maps.lambda.z", "petrol, Maps: ecu.maps.lambda.nx",
            "petrol, Maps: ecu.maps.lambda.ny", "petrol, Maps: ecu.maps.lambdaAuto",
            "petrol, Maps: ecu.maps.boost.x", "petrol, Maps: ecu.maps.boost.y", "petrol, Maps: ecu.maps.boost.z",
            "petrol, Maps: ecu.maps.boost.nx", "petrol, Maps: ecu.maps.boost.ny", "petrol, Maps: ecu.maps.boostAuto",
            "petrol, Maps: ecu.maps.camIn.x", "petrol, Maps: ecu.maps.camIn.y", "petrol, Maps: ecu.maps.camIn.z",
            "petrol, Maps: ecu.maps.camIn.nx", "petrol, Maps: ecu.maps.camIn.ny", "petrol, Maps: ecu.maps.camInAuto",
            "petrol, Maps: ecu.maps.camEx.x", "petrol, Maps: ecu.maps.camEx.y", "petrol, Maps: ecu.maps.camEx.z",
            "petrol, Maps: ecu.maps.camEx.nx", "petrol, Maps: ecu.maps.camEx.ny", "petrol, Maps: ecu.maps.camExAuto",
            "petrol, Maps: ecu.maps.pedal.x", "petrol, Maps: ecu.maps.pedal.y", "petrol, Maps: ecu.maps.pedalAuto",
            "petrol, Maps: ecu.maps.lift.x", "petrol, Maps: ecu.maps.lift.y", "petrol, Maps: ecu.maps.lift.z",
            "petrol, Maps: ecu.maps.lift.nx", "petrol, Maps: ecu.maps.lift.ny", "petrol, Maps: ecu.maps.liftAuto",
            "petrol, Maps: ecu.maps.knockLimit.x", "petrol, Maps: ecu.maps.knockLimit.y",
            "petrol, Maps: ecu.maps.knockLimit.nx", "petrol, Maps: ecu.maps.knockLimit.ny",
            "petrol, Maps: ecu.maps.knockLimitAuto", "petrol, Maps: ecu.overBoost",
            "petrol, Maps, fuel model 1: ecu.launch.on", "petrol, Maps, fuel model 1: ecu.launch.speed",
            "petrol, Maps, fuel model 1: ecu.launch.retard", "petrol, Maps, fuel model 1: ecu.launch.flatShift",
            "petrol, Maps, fuel model 1: ecu.knock.most", "petrol, Maps, fuel model 1: ecu.traction.on",
            "petrol, Maps, fuel model 1: ecu.traction.slip", "petrol, Maps, fuel model 1: ecu.traction.pitSpeed",
            "petrol, Maps, fuel model 1: ecu.nitrous.on", "petrol, Maps, fuel model 1: ecu.nitrous.low",
            "petrol, Maps, fuel model 1: ecu.nitrous.gear", "petrol, Maps, fuel model 1: ecu.nitrous.retard",
            "petrol, Maps, fuel model 1: ecu.nitrous.lambda", "petrol, Maps, fuel model 1: ecu.maps.spark.x",
            "petrol, Maps, fuel model 1: ecu.maps.spark.y", "petrol, Maps, fuel model 1: ecu.maps.lambda.x",
            "petrol, Maps, fuel model 1: ecu.maps.lambda.y", "petrol, Maps, fuel model 1: ecu.maps.lambda.z",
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
            "petrol, Maps, fuel model 1: ecu.maps.pedal.y", "petrol, Maps, fuel model 1: ecu.maps.pedalAuto",
            "petrol, Maps, fuel model 1: ecu.maps.lift.x", "petrol, Maps, fuel model 1: ecu.maps.lift.y",
            "petrol, Maps, fuel model 1: ecu.maps.lift.z", "petrol, Maps, fuel model 1: ecu.maps.lift.nx",
            "petrol, Maps, fuel model 1: ecu.maps.lift.ny", "petrol, Maps, fuel model 1: ecu.maps.liftAuto",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.x", "petrol, Maps, fuel model 1: ecu.maps.knockLimit.y",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.nx",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimit.ny",
            "petrol, Maps, fuel model 1: ecu.maps.knockLimitAuto", "petrol, Maps, fuel model 1: ecu.overBoost",
            "diesel, reference ECU: ecu.engineBrake", "diesel, reference ECU: ecu.brakeSwitch",
            "diesel, reference ECU: ecu.brakeValve", "diesel, reference ECU: ecu.brakeMin",
            "diesel, reference ECU: ecu.exhaustBrake", "diesel, reference ECU: ecu.exBrakeLimit",
            "diesel, reference ECU: ecu.exBrakeLeak", "diesel, reference ECU: ecu.fuelCurveRpm",
            "diesel, reference ECU: ecu.torqueMax", "diesel, reference ECU: ecu.powerMax",
            "diesel, Maps: ecu.launch.on", "diesel, Maps: ecu.launch.speed", "diesel, Maps: ecu.launch.retard",
            "diesel, Maps: ecu.launch.flatShift", "diesel, Maps: ecu.idle.coldRise",
            "diesel, Maps: ecu.idle.speed", "diesel, Maps: ecu.traction.on", "diesel, Maps: ecu.traction.slip",
            "diesel, Maps: ecu.traction.pitSpeed", "diesel, Maps: ecu.antiLag.on", "diesel, Maps: ecu.antiLag.low",
            "diesel, Maps: ecu.antiLag.high", "diesel, Maps: ecu.antiLag.retard", "diesel, Maps: ecu.antiLag.lambda",
            "diesel, Maps: ecu.nitrous.on", "diesel, Maps: ecu.nitrous.low", "diesel, Maps: ecu.nitrous.gear",
            "diesel, Maps: ecu.nitrous.retard", "diesel, Maps: ecu.nitrous.lambda", "diesel, Maps: ecu.maps.boost.x", "diesel, Maps: ecu.maps.boost.y", "diesel, Maps: ecu.maps.boost.z",
            "diesel, Maps: ecu.maps.boost.nx", "diesel, Maps: ecu.maps.boost.ny", "diesel, Maps: ecu.maps.boostAuto",
            "diesel, Maps: ecu.maps.camIn.x", "diesel, Maps: ecu.maps.camIn.y", "diesel, Maps: ecu.maps.camIn.z",
            "diesel, Maps: ecu.maps.camIn.nx", "diesel, Maps: ecu.maps.camIn.ny", "diesel, Maps: ecu.maps.camInAuto",
            "diesel, Maps: ecu.maps.camEx.x", "diesel, Maps: ecu.maps.camEx.y", "diesel, Maps: ecu.maps.camEx.z",
            "diesel, Maps: ecu.maps.camEx.nx", "diesel, Maps: ecu.maps.camEx.ny", "diesel, Maps: ecu.maps.camExAuto",
            "diesel, Maps: ecu.maps.pedal.x", "diesel, Maps: ecu.maps.pedal.y", "diesel, Maps: ecu.maps.pedalAuto",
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

    // Each block a left-out row may be proved for by the read of sim/ alone (the script does not reach it where it is
    // live), with its reader: X's mend 4, printed by T1 (a)
    const std::pair<const char*, const char*> kReaders[] = {
        { "ecu.launch.", "ecu1.fm:182-183 (Ecu1::control, under model1(): its button)" },
        { "ecu.traction.", "ecu1.fm:185; engine.fm:953 (drive mode)" },
        { "ecu.nitrous.", "ecu1.fm:189-190; ecu.fm:472 (its button)" },
        { "ecu.antiLag.", "ecu1.fm:187-188; machine.fm:1023 (the housing over 750 K)" },
        { "ecu.knock.", "ecu1.fm:191; combustion.fm:447-451 (knocking)" },
        { "ecu.overrun.", "ecu1.fm:177, 231-232" },
        { "ecu.idle.", "ecu1.fm:165" },
        { "ecu.overBoost", "ecu.fm:351 (boost over its cut)" },
        { "ecu.maps.", "maps.fm:131-136 (the table read with its axes, its formula off)" },
        { "ecu.engineBrake", "heavy.fm:189 (its switch)" },
        { "ecu.brake", "heavy.fm:189 (the engine brake's switch)" },
        { "ecu.exhaustBrake", "heavy.fm:189, 257-260 (its switch)" },
        { "ecu.exBrake", "heavy.fm:257-260 (the exhaust brake's switch)" },
        { "ecu.fuelCurve", "heavy.fm:326 (the full-load curve)" },
        { "ecu.torqueMax", "heavy.fm:221 (governor 2 running)" },
        { "ecu.powerMax", "heavy.fm:221 (governor 2 running)" },
    };
    const char* readerOf(const std::string& path)
    {
        for (const auto& [prefix, reader] : kReaders)
            if (path.rfind(prefix, 0) == 0)
                return reader;
        return nullptr;
    }
    // A left-out row the run cannot prove: the script does not reach it in a state where it is live (its path on
    // kNotReached under any state), and its reader is named
    bool provedByRead(const char* /*state*/, const std::string& path)
    {
        for (const std::string& k : kNotReached)
            if (k.size() > path.size() && k.compare(k.size() - path.size(), path.size(), path) == 0 && k[k.size() - path.size() - 2] == ':')
                return readerOf(path) != nullptr;
        return false;
    }
    constexpr int kByReadMost = 247;   // the run of 10 Dec 23:10 UTC; may only fall

    // T1 (a), FAST (the lead's ruling, 10 Dec 21:32): per state, one run with EVERY left-out row moved at once (their
    // gates open), bit for bit against the same gates untouched. Identical: every left-out row is dead in that state.
    // Not: each is moved alone and the ones that move are NAMED, and the case fails.
    // What it cannot see: two left-out rows whose effects cancel to the bit (not credible); a row dead in these six
    // states and live in a seventh; a live row the script does not reach (T1 (b), nightly, is for those).
    // Fails under: a live row left out (timing under the reference ECU: named).
    BUILD_TEST(tuneRowsTest, "build.tune.rows")
    {
        int states = 0, outRows = 0, byRun = 0, byRead = 0;
        for (const State& s : kStates)
        {
            Loaded ld;
            if (!load(rig, s, ld))
                return 0;
            std::vector<std::pair<int, std::string>> out;
            for (const auto& f : ld.ecu)
                if (!tu::ecuRowRead(ld.rows, f.second))
                    out.push_back(f);
            // (X's mend 1) a gate is never among the rows moved in the run it gates: the rows behind the gates are moved
            // with every gate open; the gates themselves (left out too) are moved in a run of their own
            const Sets gate = gatesOf(out);
            std::set<std::string> gatePaths;
            for (const auto& g : gate)
                gatePaths.insert(g.first);
            std::vector<std::pair<int, std::string>> behind, gates;
            for (const auto& f : out)
                (gatePaths.count(f.second) ? gates : behind).push_back(f);
            const auto check = [&](const std::vector<std::pair<int, std::string>>& rows, const Sets& open, const char* what) {
                std::vector<int> idx;
                for (const auto& f : rows)
                    idx.push_back(f.first);
                if (run(rig, ld.build, s.sets, open, idx) == run(rig, ld.build, s.sets, open, idx, false))
                    return;
                std::string moved;
                for (const auto& f : rows)
                    if (run(rig, ld.build, s.sets, open, { f.first }) != run(rig, ld.build, s.sets, open, { f.first }, false))
                        moved += f.second + " ";
                CHECK_MSG(false, std::string(s.name) + ": " + what + " left out move the engine: " + (moved.empty() ? "(only together)" : moved));
            };
            check(behind, gate, "rows");
            check(gates, {}, "gates");
            for (const auto& f : out)
                (provedByRead(s.name, f.second) ? byRead : byRun) += 1;
            ++states;
            outRows += static_cast<int>(out.size());
        }
        // (X's mend 4) the two counts said apart: a row the script does not reach is proved by the read of sim/ alone
        std::printf("  %d states, %d rows left out: %d proved by a run (moved, gates open, nothing moved: sound both channels "
                    "and the telemetry, bit for bit); %d proved by the read of sim/ alone (the script does not reach them: "
                    "kNotReached's rows, each block's reader in kReaders)\n",
                    states, outRows, byRun, byRead);
        CHECK_MSG(byRead <= kByReadMost, "more left-out rows rest on the read alone than before: " + std::to_string(byRead));
        return 0;
    }

    // T1 (b), NIGHTLY (its own ctest, label nightly: the lead's ruling, 10 Dec 21:32): each SHOWN row moved alone, its
    // gate open in both runs, must move the engine; a row the script does not reach is named and counted, and the count
    // may only fall (kNotReached).
    BUILD_TEST(tuneRowsNightlyTest, "build.tunenightly.rows")
    {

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
                if (run(rig, ld.build, s.sets, gate, { f.first }) != run(rig, ld.build, s.sets, gate, { f.first }, false))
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
            { "diesel, Maps", "diesel-pickup-tuned.json", 1, "A DIESEL: NO SPARK, KNOCK, LAMBDA OR OVERRUN CUT" },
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

    // the text drawn inside the stage, hashed (the sidebar's state left out)
    std::uint64_t stageText(Rig& rig)
    {
        const funkgui::PrimList& frame = TEE_DRAW(*rig.host);
        const funkgui::Rect st = rig.frame->stageRect();
        std::uint64_t h = 1469598103934665603ull;
        for (const funkgui::Prim& p : frame.prims)
        {
            if (static_cast<int>(p.d2[2]) != static_cast<int>(funkgui::PrimKind::text) || p.x0 < st.x || p.y0 < st.y
                || p.x1 > st.right() || p.y1 > st.bottom())
                continue;
            for (const float v : { p.x0, p.y0, p.d0[0], p.d0[1], p.e0[0], p.e0[1] })
                h = (h ^ static_cast<std::uint64_t>(std::lround(v * 64.0f))) * 1099511628211ull;
        }
        return h;
    }

    // T4, a map's switch off with no table yet (the lead's question, 10 Dec 22:36): TUNE's switch writes the switch alone
    // (no bake), and a build whose map was never baked holds no axes, so the engine still reads the formula
    // (sim/ecu/maps.fm:131-136). tune::mapTableRead says so, the model agrees (every element of the table moved: the
    // engine does not move), and once the table has axes it is read. TUNE's list then says "formula: no table yet" and
    // its note "NO TABLE YET" instead of "table" (looked at: out/ui/u2-tune/, not committed).
    // Fails under: mapTableRead not looking at the axes ("table" said of a table the engine does not read).
    bool load(Rig& rig, const char* file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, error);
        return ok;
    }
    // TUNE's notice over a map not in use, at every width of the window: whole, and its last line more than one word (the soak of 31
    // Dec: "map)." alone at 1280). Read from the frame's ink.
    // Fails under: a break wherever the line is full; two lines where the words need three (at 1360 the last word was not drawn).
    BUILD_TEST(tuneNoticeTest, "build.tune.notice")
    {
        CHECK(load(rig, "boost/turbo-four.json"));
        rig.doc->set(rig.doc->find("ecu.model"), 1.0);
        rig.frame->show(rig.frame->find("tune"));
        int notices = 0, two = 0, bakes = 0;
        for (int map = 0; map < 8; ++map)
        {
            tee::ui::tuneChoose(rig.frame->workspace(rig.frame->find("tune")), map);
            for (int w = 1100; w <= 1920; w += 20)
            {
                rig.host->resize(w, 800);
                rig.host->tick(8);
                // (a line is one word of the ink, its spaces not in it; the next is drawn right after it, under it)
                const auto ink = tee::test::inkWords(TEE_DRAW(*rig.host));
                for (std::size_t i = 0; i < ink.size(); ++i)
                {
                    const std::string& first = ink[i].text;
                    if (first.rfind("NOTBAKED:", 0) != 0 && first.rfind("FORMULAINUSE:", 0) != 0 && first.rfind("NOTABLEYET:", 0) != 0)
                        continue;
                    ++notices;
                    std::size_t at = i;   // its last line
                    while (at + 1 < ink.size() && std::fabs(ink[at + 1].baseline - ink[at].baseline - 15.0f) < 1.0f && std::fabs(ink[at + 1].x0 - ink[i].x0) < 4.0f)
                        ++at;
                    const bool under = at > i;
                    const std::string last = ink[at].text, where = std::to_string(w) + ", map " + std::to_string(map) + ": " + first + " / " + (under ? last : "");
                    two += under ? 1 : 0;
                    bakes += under && first.rfind("NOTBAKED:", 0) == 0 ? 1 : 0;
                    CHECK_MSG(last.ends_with(".") || last.ends_with(")."), where + ": not whole");
                    for (const char* const alone : { "map).", "in.", "table.", "used." })
                        CHECK_MSG(!under || last != alone, where + ": its last line is one word");
                }
            }
        }
        std::printf("  %d notices, %d in two lines, %d of them \"NOT BAKED\"\n", notices, two, bakes);
        CHECK(notices > 40 && two > 10 && bakes > 5);
        return 0;
    }

    BUILD_TEST(tuneNoTableTest, "build.tune.notable")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        doc.set(doc.find("ecu.model"), 1.0);
        const int map = doc.find("ecu.maps.spark"), sw = doc.find("ecu.maps.sparkAuto");
        CHECK(map >= 0 && sw >= 0 && doc.map(map).nx < 1);
        doc.set(sw, 0.0);
        CHECK_MSG(!tu::mapTableRead(doc, map, sw), "the spark table said read with no axes");
        // the model: the switch off, no axes; the table's every element moved: the engine does not move
        std::string error;
        auto probe = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        tee::EngineBuild b;
        std::string warns;
        CHECK_MSG(probe && tee::parseBuild(*probe, rig.build->save(), "doc", b, error, warns, false), error);
        if (!probe)
            return 0;
        const int z = probe->specIndex("ecu.maps.spark.z");
        CHECK(z >= 0);
        const Sets state = { { "ecu.model", 1 }, { "ecu.maps.sparkAuto", 0 } };
        CHECK_MSG(run(rig, b, state, {}, { z }, true, false) == run(rig, b, state, {}, { z }, false, false),
                  "with no axes the spark table moved the engine: maps.fm reads tables it should not");
        // with axes (what the bake writes) it is read: the rule says so
        tee::ui::Map16 m = doc.map(map);
        m.nx = 4;
        m.ny = 4;
        for (int k = 0; k < 4; ++k)
        {
            m.x[static_cast<std::size_t>(k)] = 105.0 + 200.0 * k;
            m.y[static_cast<std::size_t>(k)] = k / 3.0;
        }
        doc.setMap(map, m);
        CHECK_MSG(tu::mapTableRead(doc, map, sw), "a table with its axes and the switch off said not read");
        std::printf("  turbo-four under Maps, spark's switch off, no table: the formula read (the model agrees); with axes: the table\n");
        return 0;
    }

    // Text that collides (tests/ui/views/ExhaustTests.cpp's check, the view tests' binary: copied here): each text()
    // call's glyphs taken as runs, and any two runs inside `inside` whose boxes overlap by more than a pixel.
    std::string textCollisions(const funkgui::PrimList& frame, const funkgui::Rect& inside)
    {
        struct Run
        {
            float x0, y0, x1, y1, lastX;
        };
        std::vector<Run> runs;
        bool open = false;
        for (const funkgui::Prim& q : frame.prims)
        {
            if (static_cast<int>(q.d2[2]) != static_cast<int>(funkgui::PrimKind::text) || q.x0 < inside.x || q.y0 < inside.y
                || q.x1 > inside.right() || q.y1 > inside.bottom())
            {
                open = false;
                continue;
            }
            if (open)
            {
                Run& r = runs.back();
                const bool sameLine = std::fabs(q.y0 - r.y0) < 3.0f && std::fabs(q.y1 - r.y1) < 3.0f;
                if (sameLine && q.x0 > r.lastX && q.x0 <= r.x1 + 14.0f)
                {
                    r.x1 = std::max(r.x1, q.x1);
                    r.lastX = q.x0;
                    r.y0 = std::min(r.y0, q.y0);
                    r.y1 = std::max(r.y1, q.y1);
                    continue;
                }
            }
            runs.push_back({ q.x0, q.y0, q.x1, q.y1, q.x0 });
            open = true;
        }
        std::string out;
        const float in = 1.0f;
        for (std::size_t a = 0; a < runs.size(); ++a)
            for (std::size_t b = a + 1; b < runs.size(); ++b)
            {
                const Run& u = runs[a];
                const Run& v = runs[b];
                if (u.x0 + in < v.x1 - in && v.x0 + in < u.x1 - in && u.y0 + in < v.y1 - in && v.y0 + in < u.y1 - in)
                {
                    char t[160];
                    std::snprintf(t, sizeof t, "(%.0f,%.0f)-(%.0f,%.0f) meets (%.0f,%.0f)-(%.0f,%.0f); ", u.x0, u.y0, u.x1, u.y1,
                                  v.x0, v.y0, v.x1, v.y1);
                    out += t;
                }
            }
        return out;
    }

    // T5, TUNE's stage on a real Spec (U4's findings, 10 Dec 22:46; TuneDemo has no ecu.model, so no golden sees these):
    // (b) the map list's feet (the reference ECU's line, the maps not in this build) never meet its rows, at the wide
    // layout's short heights; (a) in the narrow layout the map frame's title is marked "not read" only for a map the
    // engine does not read: Wastegate duty (boost.duty) is read under either ECU, so its stage is the same under both.
    // Fails under: the list's rows drawn down to its foot with a foot drawn (b); the title marked on every map (a).
    BUILD_TEST(tuneStageTest, "build.tune.stage")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        int heights = 0;
        for (const int h : { 700, 760, 820, 900, 1000 })
        {
            if (!load(rig, "boost/turbo-four.json"))
                return 0;
            doc.set(doc.find("ecu.model"), 0.0);
            rig.host->resize(1600, h);
            f.show(f.find("tune"));
            f.selection().clear();
            rig.host->tick(5);
            const std::string hit = textCollisions(TEE_DRAW(*rig.host), f.stageRect());
            CHECK_MSG(hit.empty(), "TUNE's stage at 1600 x " + std::to_string(h) + ": text meets text: " + hit);
            ++heights;
        }
        // (a) the narrow layout, the wastegate's map shown: the same stage under either ECU
        const auto stage = [&](double model) {
            doc.set(doc.find("ecu.model"), model);
            rig.host->tick(5);
            return stageText(rig);
        };
        rig.host->resize(1100, 700);
        f.show(f.find("tune"));
        f.selection().clear();
        rig.host->tick(5);
        // the narrow layout shows the first map (Spark advance) with PREV and NEXT: PREV once is the last, Wastegate duty
        CHECK_MSG(stage(0.0) != stage(1.0), "the spark map's stage is the same under both ECUs: the case reads nothing");
        bool pressed = false;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (!pressed && (it.title == "Prev" || it.title == "PREV") && it.bounds.w > 0.0f)
            {
                rig.host->click(it.bounds.centreX(), it.bounds.centreY());
                pressed = true;
            }
        CHECK_MSG(pressed, "no PREV on TUNE's narrow stage");
        rig.host->tick(5);
        CHECK_MSG(stage(0.0) == stage(1.0), "Wastegate duty's stage differs between the ECUs: its title marked not read");
        std::printf("  TUNE's stage at %d heights: no text meets text; Wastegate duty unmarked, the spark map marked\n", heights);
        return 0;
    }

    // T6, the formula switch asks the bake (the third commit; maps.fm's design: turning a formula off gives the tuner the
    // table): pressed off on a map with no table, TUNE asks the bake for that map and writes nothing itself; with no bake
    // to be had (this rig's services have none) the switch stays on and the map as it was, so the page never says
    // "table" of the formula. On a map that has its table, the switch turns off as before.
    // Not covered here: the bake's own path (the host's ctl.bakeMaps, then copyBake: the app's), which only the running
    // application has.
    // Fails under: the switch written off whatever the table (the second commit's behaviour).
    BUILD_TEST(tuneBakeSwitchTest, "build.tune.bakeswitch")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        doc.set(doc.find("ecu.model"), 1.0);
        const int map = doc.find("ecu.maps.spark"), sw = doc.find("ecu.maps.sparkAuto");
        rig.host->resize(1600, 1000);
        f.show(f.find("tune"));
        f.selection().clear();
        rig.host->tick(5);
        const auto press = [&] {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Formula (auto)" && it.bounds.w > 0.0f)
                {
                    rig.host->click(it.bounds.centreX(), it.bounds.centreY());
                    rig.host->tick(5);
                    return true;
                }
            return false;
        };
        CHECK(doc.get(sw) >= 0.5 && doc.map(map).nx < 1);
        CHECK_MSG(press(), "no formula switch on TUNE's stage");
        CHECK_MSG(doc.get(sw) >= 0.5 && doc.map(map).nx < 1, "the switch went off with no table and no bake");
        // with its table (what the bake writes), the switch turns off
        tee::ui::Map16 m = doc.map(map);
        m.nx = 4;
        m.ny = 4;
        for (int k = 0; k < 4; ++k)
        {
            m.x[static_cast<std::size_t>(k)] = 105.0 + 200.0 * k;
            m.y[static_cast<std::size_t>(k)] = k / 3.0;
        }
        doc.setMap(map, m);
        rig.host->tick(5);
        CHECK(press());
        CHECK_MSG(doc.get(sw) < 0.5, "the switch did not go off on a map with its table");
        std::printf("  the formula switch: no table, no bake: stays on (nothing written); with its table: off\n");
        return 0;
    }
}
