// tests/sim/core/GeometryInPlaceTest.cpp: a custom engine's geometry changed in the running engine (card N1, 22 Dec;
// docs/handoffs/n1-geometry-in-place.md; session V's drags, docs/handoffs/v-drag-defects.md). Before it, each write of a
// custom engine's bore, stroke, rod, masses or flywheel remade the engine under the fade at once (engine.fm's geoSig):
// every cylinder set up again mid-cycle and the pipes cleared, so 60 writes a second stalled it and one write dropped the
// roadster's idle from 860 to 405 rpm. Now the shape glides at the dials' rate in the running engine, and the sizes that
// follow it are made once it rests.
//
// The remake's guarantee is kept and checked here: a change, once landed, leaves exactly the engine a fresh start of that
// build gives, field for field, to the bit.
#include "Engine.h"
#include "FieldDiff.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>

using tee::test::core::Bench;

namespace
{
const char* kRoadster = "archetypes/twin-cam-roadster-18";

// The whole instance, against a fresh start of the changed build (the custom-against-table null's method,
// EngineTest.cpp): every field of the Engine, the fields that move in either run over half a second left out (the
// running state), must be equal to the bit; what may differ by design is named. VER's full diff of the first filing
// found two the list of 42 had missed (the builder network's sizes on exhaust model 0, the runners' wall-loss cache):
// hence the whole, not a list
const char* differsByDesign(const std::string& p)
{
    const auto has = [&](const char* x) { return p.find(x) != std::string::npos; };
    const auto starts = [&](const char* x) { return p.rfind(x, 0) == 0; };
    // (history, as the custom-against-table null names it: the Spec's revisions, counts since the start or the
    // configure, the start's records)
    if (starts("spec.") && has(".rev"))
        return "the Spec's revision counts (one write more in place)";
    if (starts("revSeen") || starts("modelRev"))
        return "the Spec's revision counts as last seen";
    if (has(".nFloor") || has("nHeldE") || has("nCycHeldE") || has("dpHeldE") || starts("tel.exhaust.valveHeld")
        || starts("tel.exhaust.valveFloored"))
        return "counts since the configure: the engine in place has run since its own";
    if (starts("ex.st") || starts("ex.vo.start.") || starts("listen.peakOut") || starts("listen.prePeak")
        || starts("listen.autoCrank"))
        return "the start's records: the starter's voices, the listener's peak and its crank";
    if (starts("listen.sc."))
        return "the Scope's view filters, idle while the Scope is off: their last state";
    if (starts("ecu.target"))
        return "the ECU's target, a slow integrator: running state";
    if (starts("ecu.one.idle.startAir") || starts("ecu.one.account."))
        return "the ECU's records: its start's air, its fuel account";
    if (starts("boost.mach.mapRev"))
        return "the boost machine's revision count (one sizing more in place)";
    // (made from the gas's temperature at the moment they were made: a fresh start makes them at its key, the engine in
    // place at its landing; each holds still between, and moves with the gas over seconds)
    if ((starts("exh.") && (has(".di") || has(".bdi"))) || has(".sb0[") || has(".sb1[") || has(".sa1[") || has(".cWall")
        || has(".rF") || has(".ageF") || has(".dPrevF") || has(".pgIn[") || starts("exh.b.tickPass"))
        return "the pipes' delays and wall losses from the gas's temperature when they were made";
    // (the builder's copy of the engine's running state, taken at its last build: its sizes, bore, pipeD, tailD, hdr,
    // topo and the rest, are compared; VER's nit (iii))
    if (starts("exh.b.eng.tPort") || starts("exh.b.eng.mdotSlow") || starts("exh.b.eng.rpm") || starts("exh.b.eng.load")
        || starts("exh.b.eng.vAir") || starts("exh.b.eng.tAmb") || starts("exh.b.eng.ecuValve"))
        return "the builder's copy of the engine's running state at its last build";
    // (the compressor's choke flow now, from the inlet's air at its last sizing: VER's (c))
    if (starts("boost.mach.comp[") && has(".mc"))
        return "the compressor's choke flow at its last sizing";
    return nullptr;
}

struct Snapshots
{
    std::vector<unsigned char> s0, s1;
};

Snapshots snapshots(Bench& b)
{
    Snapshots s;
    const auto* d = static_cast<const unsigned char*>(b.player().instance().data());
    const std::size_t n = b.player().instance().size();
    s.s0.assign(d, d + n);
    b.play(0.5);
    s.s1.assign(d, d + n);
    return s;
}

// The engine changed while running (one write, idling), against a fresh start of the changed build, both played the same
void landsOnFreshStart(const std::string& field, double value, const char* build = kRoadster)
{
    Snapshots changed, fresh;
    const tee::Schema* schema = nullptr;
    {
        Bench a(build);
        a.start(1.5);
        std::string error;
        REQUIRE(a.player().setSpec(field, value, error));
        a.play(2.5);     // (the glide lands in some 0.9 s; what follows it, at rest)
        INFO(field << " = " << value << ": still running");
        REQUIRE(a.tel("engine.speed") > 30.0);
        changed = snapshots(a);
        schema = &a.player().schema();
    }
    {
        Bench b(build, {{field, value}});
        b.start(1.5);
        b.play(2.5);
        fresh = snapshots(b);
    }
    std::vector<tee::test::core::Diff> across, moved0, moved1;
    tee::test::core::walk(schema->fields(), 0, "", changed.s0.data(), fresh.s0.data(), across);
    tee::test::core::walk(schema->fields(), 0, "", changed.s0.data(), changed.s1.data(), moved0);
    tee::test::core::walk(schema->fields(), 0, "", fresh.s0.data(), fresh.s1.data(), moved1);
    std::set<std::string> moving;
    for (const auto& d : moved0)
        moving.insert(d.path);
    for (const auto& d : moved1)
        moving.insert(d.path);
    int compared = 0, named = 0, differ = 0;
    for (const auto& d : across)
    {
        if (moving.count(d.path) != 0)
            continue;
        if (differsByDesign(d.path) != nullptr)
        {
            ++named;
            continue;
        }
        INFO(field << " = " << value << ": " << d.path << " in place " << d.a << ", fresh " << d.b);
        CHECK(false);
        ++differ;
    }
    compared = int(across.size());
    std::printf("%s, %s = %g in place against a fresh start: %d fields apart, %d of them moving, %d named, %d not\n",
                build, field.c_str(), value, compared, compared - named - differ, named, differ);
    CHECK(differ == 0);
}
}

TEST_CASE("geometry in place: a changed bore lands on the fresh start's engine to the bit", "[core][geometry]")
{
    landsOnFreshStart("engine.bore", 0.086);
}

// A listed engine is sized by its displacement dial: dragging its size (the stage's bore on such an engine) takes the
// same path, its swept volume gliding and the sizes made at rest (the lead's point of 10:19; before, a remake 0.15 s
// after each rest of the dial)
TEST_CASE("geometry in place: a listed engine's displacement lands on the fresh start's engine to the bit", "[core][geometry]")
{
    landsOnFreshStart("engine.displacement", 0.0018, "combo/small-four");
}

// (the rest of the shape and the masses: some 40 s of engine time, so nightly)
TEST_CASE("geometry in place: a changed stroke or rod lands on the fresh start's engine to the bit", "[core][geometry][nightly]")
{
    landsOnFreshStart("engine.stroke", 0.090);
    landsOnFreshStart("engine.rodLength", 0.145);
}

TEST_CASE("geometry in place: changed masses and flywheel land on the fresh start's engine to the bit", "[core][geometry][nightly]")
{
    landsOnFreshStart("engine.pistonMass", 0.45);
    landsOnFreshStart("engine.flywheelInertia", 0.20);
}

// V's drag at idle, the one that stalled the roadster in the application: ROD LENGTH 133 to 170 mm in 0.5 s, 60 writes a
// second (before: 891 rpm to 191 at release, state 0 two seconds later). The lowest speed is held within 5 % of the idle
// before, as stated before the run (the page's table, (4)); the same drive with nothing changed reads 2.4 %
TEST_CASE("geometry in place: V's rod drag at idle never stalls the roadster", "[core][geometry]")
{
    Bench b(kRoadster);
    b.start(1.5);
    b.play(2.0);
    double before = 0.0;
    int n = 0;
    b.play(1.0, [&] {
        before += b.tel("engine.speed") * 30.0 / 3.14159265358979;
        n += 1;
    });
    before /= n;
    double lowest = 1.0e9;
    double stateMin = 9.0;
    std::string error;
    for (int i = 1; i <= 30; ++i)
    {
        REQUIRE(b.player().setSpec("engine.rodLength", 0.133 + (0.170 - 0.133) * i / 30.0, error));
        b.play(1.0 / 60.0, [&] {
            lowest = std::fmin(lowest, b.tel("engine.speed") * 30.0 / 3.14159265358979);
            stateMin = std::fmin(stateMin, b.tel("engine.state"));
        });
    }
    b.play(3.0, [&] {
        lowest = std::fmin(lowest, b.tel("engine.speed") * 30.0 / 3.14159265358979);
        stateMin = std::fmin(stateMin, b.tel("engine.state"));
    });
    INFO("idle before " << before << " rpm, lowest " << lowest << ", state " << stateMin);
    CHECK(stateMin == 2.0);
    CHECK(lowest > 0.95 * before);
}

// The walls' state at each cylinder's intake closing (Woschni's motored pressure is drawn from it until the next closing)
// is running state, not a size: a mass or rod written in the running engine leaves it as it was. Before, massesInPlace
// set the walls up again at every step of a drag, mid-cycle, to the outside's pressure and the swept volume: at idle the
// motored pressure then stood far above the cylinder's, the combustion's term fell to nothing, and the roadster's gas
// torque rose by a fifth while the rod was dragged (26.2 N m against the null's 22.1; the speed 3 % up, the idle valve
// shut, an undershoot to 6.0 % below against the null's 2.4 %). Each cylinder that has not closed its intake since is
// checked to the bit, 10 ms after the write (the intakes close 34 ms apart at idle: one at most closes)
TEST_CASE("geometry in place: a mass or rod written keeps the walls' state at each intake's closing", "[core][geometry]")
{
    Bench b(kRoadster);
    b.start(1.5);
    b.play(1.0);
    const int n = int(b.field("lay.n"));
    REQUIRE(n == 4);
    const char* fields[] = {"wall.pr", "wall.vr", "wall.tr"};
    std::string error;
    for (const auto& write : std::vector<std::pair<std::string, double>>{{"engine.pistonMass", 0.45},
                                                                         {"engine.rodLength", 0.134}})
    {
        double was[4][3];
        double ivc[4];
        for (int c = 0; c < n; ++c)
        {
            ivc[c] = b.field("nIvc[" + std::to_string(c) + "]");
            for (int k = 0; k < 3; ++k)
                was[c][k] = b.field(std::string(fields[k]) + "[" + std::to_string(c) + "]");
        }
        REQUIRE(b.player().setSpec(write.first, write.second, error));
        b.play(0.010);
        int kept = 0;
        for (int c = 0; c < n; ++c)
        {
            if (b.field("nIvc[" + std::to_string(c) + "]") != ivc[c])
                continue;
            kept += 1;
            for (int k = 0; k < 3; ++k)
            {
                INFO(write.first << ": cylinder " << c << " " << fields[k]);
                CHECK(b.field(std::string(fields[k]) + "[" + std::to_string(c) + "]") == was[c][k]);
            }
        }
        INFO(write.first << ": cylinders not closed since " << kept);
        CHECK(kept >= 3);
        b.play(0.5);
    }
}

// A listed engine's dial dragged at idle (VER's finding of 22 Dec): at the landing the builder's network is built again,
// as a fresh start builds it, and that build set exhaust model 0's running headers' gas, tUse[0], to the builder's cold
// reference, timing every pipe colder for a second. The headers' gas now carries across the landing.
// The drive is VER's to the write: a fresh small four, its dial's own value written, the dial 1.6 to 1.8 L in 90 writes
// at 60 a second from 4 s after the start, the lowest over the drag and 2 s after, against the mean of the second before;
// its null the same with the dial written at 1.6 L three times at 2 a second. Without the mend this case reads -30.6 %
// against the null's -13.6 % (tUse[0] down to 295 K; VER's own run of it -25.6 %, its 3 s played as 2 and 1), with it
// VER's run reads -12.7 %. (A first drive of mine, 30 writes from 3 s, read -13.0 %
// unmended: the small four's idle hunts widely by itself, and the colder pipes deepen it only at some phases of the hunt;
// the 0.5 s drag from 4 s read -32.0 %.) Stated before the run, as VER's two: the drive's lowest within 5 % of its null's,
// and tUse[0] never below 450 K (its warm idle's 499; 295 unmended)
namespace
{
struct DialDrive
{
    double dip;
    double tUseMin;
};
DialDrive dialDrive(double to, double rate)
{
    Bench b("combo/small-four", true);
    b.start(1.5);
    std::string error;
    REQUIRE(b.player().setSpec("engine.displacement", 0.0016, error));
    b.play(3.0);
    double before = 0.0;
    int n = 0;
    b.play(1.0, [&] {
        before += b.tel("engine.speed");
        n += 1;
    });
    before /= n;
    double lowest = 1.0e9;
    double tUseMin = 1.0e9;
    const auto watch = [&] { lowest = std::fmin(lowest, b.tel("engine.speed")); };
    const int writes = int(std::lround(rate * 1.5));
    for (int i = 1; i <= writes; ++i)
    {
        REQUIRE(b.player().setSpec("engine.displacement", 0.0016 + (to - 0.0016) * i / writes, error));
        b.play(1.0 / rate, watch);
        tUseMin = std::fmin(tUseMin, b.field("exh.tUse[0]"));
    }
    for (int i = 0; i < 120; ++i)
    {
        b.play(1.0 / 60.0, watch);
        tUseMin = std::fmin(tUseMin, b.field("exh.tUse[0]"));
    }
    return {lowest / before - 1.0, tUseMin};
}
}

TEST_CASE("geometry in place: a listed engine's dial dragged at idle keeps the headers' gas and its idle", "[core][geometry]")
{
    const DialDrive null = dialDrive(0.0016, 2.0);
    const DialDrive drag = dialDrive(0.0018, 60.0);
    INFO("idle's lowest: the drag " << 100.0 * drag.dip << " %, the null " << 100.0 * null.dip
                                     << " %; the headers' gas's lowest " << drag.tUseMin << " K (the null's "
                                     << null.tUseMin << ")");
    CHECK(drag.tUseMin > 450.0);
    CHECK(drag.dip > null.dip - 0.05);
}

// A layout's fields (counts, banks, pins, firing) are still remade, but not at every write: 0.15 s after the last change,
// or 0.5 s after the first unremade one while a stream goes on (the lead's point of 10:19: an assistant writes quickly).
// Predicted before the run: a stream of 20 writes a second for 2 s remakes at most once a 0.5 s (four) and once at its
// end, and never stalls. (Before, each write asked a remake at once: at 20 a second the engine stalled)
TEST_CASE("geometry in place: a stream of layout writes remakes at most twice a second and never stalls", "[core][geometry]")
{
    Bench b(kRoadster);
    b.start(1.5);
    b.play(1.0);
    const int pin = b.player().specIndex("engine.pin");
    REQUIRE(pin >= 0);
    const double made0 = b.field("nMade");
    double lowest = 1.0e9;
    double stateMin = 9.0;
    const auto watch = [&] {
        lowest = std::fmin(lowest, b.tel("engine.speed") * 30.0 / 3.14159265358979);
        stateMin = std::fmin(stateMin, b.tel("engine.state"));
    };
    for (int i = 0; i < 40; ++i)
    {
        // (each write a layout not yet made: a stream that returned to the configured one between writes would owe no
        // remake, and the first drive, 190 and 180 alternately, read 0 during it for that reason)
        b.player().setSpec(std::size_t(pin), 181.0 + double(i), 1);
        b.play(0.05, watch);
    }
    const double streamed = b.field("nMade") - made0;
    b.play(1.0, watch);
    const double total = b.field("nMade") - made0;
    INFO("remakes during the 2 s stream " << streamed << ", with its end " << total << "; lowest " << lowest << " rpm, state "
                                          << stateMin);
    CHECK(streamed >= 3.0);
    CHECK(streamed <= 4.0);
    CHECK(total <= 5.0);
    CHECK(stateMin == 2.0);
    CHECK(lowest > 100.0);
}

// A custom rotary's port edges are taken rotor by rotor while its ports are shut, with no remake: written while it idles,
// each rotor has them within a second, and the engine runs on
TEST_CASE("geometry in place: a rotary's port edges land on every rotor without a remake", "[core][geometry]")
{
    Bench b("archetypes/rotary-twin-13");
    b.start(1.5);
    b.play(1.0);
    const double made0 = b.field("nMade");
    const double evo = b.field("cyl[0].evo") + 6.0;
    const double edur = b.field("cyl[0].edur");
    std::string error;
    REQUIRE(b.player().setSpec("engine.portExOpen", evo, error));
    REQUIRE(b.player().setSpec("engine.portExDur", edur, error));
    b.play(1.0);
    const int rotors = int(b.field("lay.n"));
    for (int k = 0; k < rotors; ++k)
    {
        INFO("rotor " << k);
        CHECK(std::fabs(b.field("cyl[" + std::to_string(k) + "].evo") - evo) < 1.0e-4);
        CHECK(std::fabs(b.field("cyl[" + std::to_string(k) + "].edur") - edur) < 1.0e-4);
    }
    CHECK(b.field("nMade") == made0);
    CHECK(b.tel("engine.state") == 2.0);
    CHECK(b.tel("engine.speed") > 30.0);
}

// The guard that case relies on (VER's mutation M3: the edges taken without it failed no test). A rotor takes new edges
// only where its ports are shut by both the edges it has and the new ones; taken anywhere else, a closing moved past the
// rotor's own angle is passed twice in one turn, or not at all. So each rotor's intake closings stay in step with its
// cycles (CycleWork's count, by its angle alone) while the intake's duration is moved 40 degrees and back at 20 writes a
// second, landing at every phase of the rotors
TEST_CASE("geometry in place: a rotary's port edges moved at every phase neither skip nor double an intake's closing",
          "[core][geometry]")
{
    Bench b("archetypes/rotary-twin-13");
    b.start(1.5);
    b.play(0.5);
    const int rotors = int(b.field("lay.n"));
    const double ivo = b.field("cyl[0].ivo");
    const double idur = b.field("cyl[0].idur");
    std::string error;
    REQUIRE(b.player().setSpec("engine.portInOpen", ivo, error));
    std::vector<double> step0(rotors);
    for (int k = 0; k < rotors; ++k)
        step0[k] = b.field("nIvc[" + std::to_string(k) + "]") - b.field("work.w[" + std::to_string(k) + "].cycles");
    for (int i = 0; i < 60; ++i)
    {
        REQUIRE(b.player().setSpec("engine.portInDur", i % 2 == 0 ? idur + 40.0 : idur, error));
        b.play(0.05);
    }
    b.play(0.5);
    for (int k = 0; k < rotors; ++k)
    {
        const double step = b.field("nIvc[" + std::to_string(k) + "]") - b.field("work.w[" + std::to_string(k) + "].cycles");
        INFO("rotor " << k << ": closings less cycles " << step0[k] << " before, " << step << " after");
        CHECK(std::fabs(step - step0[k]) <= 1.0);
    }
    CHECK(b.tel("engine.state") == 2.0);
}

// A two-stroke's ports and its pipe are made in place: V's drags of its exhaust port and its belly (60 writes a second
// for 1.5 s) remake nothing, and the engine they leave is a fresh start's (its port tables, its chamber's sections)
namespace
{
void twoStrokeLands(const std::string& field, double a, double z)
{
    const char* build = "engines/two-stroke-mx125";
    const std::vector<std::string> made = {"two.vd", "two.cy[0].dE", "two.ch[0].n", "two.ch[0].tuned", "two.ch[0].seg[1].len",
                                           "two.ch[0].seg[1].area", "two.ch[0].seg[2].area"};
    std::map<std::string, double> changed;
    {
        Bench d(build, {{field, a}});
        d.start(1.5);
        const double made0 = d.field("nMade");
        std::string error;
        for (int i = 1; i <= 90; ++i)
        {
            REQUIRE(d.player().setSpec(field, a + (z - a) * i / 90.0, error));
            d.play(1.0 / 60.0);
        }
        d.play(1.0);
        INFO(field << ": remakes " << d.field("nMade") - made0);
        CHECK(d.field("nMade") == made0);
        CHECK(d.tel("engine.state") == 2.0);
        for (const std::string& f : made)
            changed[f] = d.field(f);
    }
    Bench f(build, {{field, z}});
    f.start(1.5);
    f.play(2.5);
    for (const std::string& m : made)
    {
        INFO(field << ": " << m << " in place " << changed[m] << ", fresh " << f.field(m));
        CHECK(changed[m] == f.field(m));
    }
}
}

TEST_CASE("geometry in place: a two-stroke's port and pipe drags remake nothing and land on a fresh start", "[core][geometry]")
{
    twoStrokeLands("engine.tsExhaustDur", 185.0, 200.0);
    twoStrokeLands("engine.tsBellyLen", 0.10, 0.16);
}
