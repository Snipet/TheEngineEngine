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
#include "tee/Warm.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <cstdio>
#include <iomanip>
#include <map>
#include <set>
#include <string>
#include <vector>

using tee::test::core::Bench;

namespace
{
const char* kRoadster = "archetypes/twin-cam-roadster-18";

// The click's listener, which every case here that writes carries (the lead's of 22 Dec, after IE-3's click: the pipes'
// diameters stepped in one sample at the sizes' 0.5 s cap, the roadster's idle's output 0.035 to 0.616; none of the cases
// listened). The largest output sample of each block before the write and after it: after within 1.5 times before
struct Ear
{
    Bench& b;
    double before = 0.0;
    double after = 0.0;
    double stepBefore = 0.0;    // the largest sample-to-sample step, before and after (VER's: a zipper's)
    double stepAfter = 0.0;
    float lastL = 0.0f;
    float lastR = 0.0f;
    bool primed = false;        // (the first sample heard has no step before it)
    double peak() const
    {
        float m = 0.0f;
        for (std::size_t i = 0; i < b.left().size(); ++i)
            m = std::fmax(m, std::fmax(std::fabs(b.left()[i]), std::fabs(b.right()[i])));
        return double(m);
    }
    double step()
    {
        float m = 0.0f;
        for (std::size_t i = 0; i < b.left().size(); ++i)
        {
            if (primed)
                m = std::fmax(m, std::fmax(std::fabs(b.left()[i] - lastL), std::fabs(b.right()[i] - lastR)));
            primed = true;
            lastL = b.left()[i];
            lastR = b.right()[i];
        }
        return double(m);
    }
    void heardBefore()
    {
        before = std::fmax(before, peak());
        stepBefore = std::fmax(stepBefore, step());
    }
    void heard()
    {
        after = std::fmax(after, peak());
        stepAfter = std::fmax(stepAfter, step());
    }
    // (one second before the write, listened to)
    void listenBefore(double seconds = 1.0)
    {
        b.play(seconds, [&] { heardBefore(); });
    }
    void check(const std::string& what) const
    {
        std::printf("%s: the largest sample %.4f before, %.4f after; the largest step %.5f before, %.5f after\n",
                    what.c_str(), before, after, stepBefore, stepAfter);
        INFO(what << ": the largest sample before the write " << before << ", after it " << after);
        CHECK(before > 0.0);
        CHECK(after < 1.5 * before);
    }
};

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
    // (pgLast is the pass gain made from pgIn in the same step and kept with it while every input stays within 1e-4 of
    // pgIn (XBuild::filterFirst): a cache of the same kind, apart wherever pgIn is. The two runs refresh it at their own
    // moments; on CI's AMD EPYC 7763 the masses' landing read exh.b.net.d[55].pgLast a last digit apart, 0.990068 both
    // to six, where this machine reads it equal)
    // (made from the gas's temperature at the moment they were made: a fresh start makes them at its key, the engine in
    // place at its landing; each holds still between, and moves with the gas over seconds. dWall with cWall: the bore
    // the wall's loss was last made at, which the gas's moves remake (Duct::set, a sound speed 1.5 m/s off), not the
    // bore's on a plain duct; on the pipes' way back to their own size the last making can fall a few um short of it,
    // 0.0520081 for 0.052, until the gas next moves. pgLast is the pass gain cached with pgIn, made at the same
    // moment from the same gas: since the pipes' ramp, the builder's landing rebuild comes the ramp's length (at most
    // 2 s, engine.fm's pipesGlide) after the sizes)
    if ((starts("exh.") && (has(".di") || has(".bdi"))) || has(".sb0[") || has(".sb1[") || has(".sa1[") || has(".cWall")
        || has(".dWall") || has(".rF") || has(".ageF") || has(".dPrevF") || has(".pgIn[") || has(".pgLast")
        || starts("exh.b.tickPass"))
        return "the pipes' delays and wall losses from the gas's temperature when they were made";
    // (the builder's copy of the engine's running state, taken at its last build: its sizes, bore, pipeD, tailD, hdr,
    // topo and the rest, are compared; VER's nit (iii))
    if (starts("exh.b.eng.tPort") || starts("exh.b.eng.mdotSlow") || starts("exh.b.eng.rpm") || starts("exh.b.eng.load")
        || starts("exh.b.eng.vAir") || starts("exh.b.eng.tAmb") || starts("exh.b.eng.ecuValve"))
        return "the builder's copy of the engine's running state at its last build";
    // (the last charge's quantities, recomputed every charge from that charge's air, which differs between the runs by
    // the snapshot's phase, some 0.4 %: VER's print of version 3 on its machine, the rod's landing, coolCyl 8.5714283
    // against 8.57142925 and coolPort 9.99999905 against 10, one ulp each, with the same lambda asked (1.0), the same
    // oxygen share and ECU state; outAir a difference of two equal numbers at a stoichiometric idle, 7e-12 against 0; an
    // end gas's ticks over its last cycle, one tick of phase apart. Named by kind, not compared within a few ulp: a
    // tolerance would loosen every field of the instance, while these are named because what they are, a per-charge
    // record, is not a state the landing carries; any other field still compares to the bit)
    if (starts("comb.one.mix.coolCyl") || starts("comb.one.mix.coolPort") || starts("comb.one.outAir")
        || (starts("comb.gas[") && has("].ticks")))
        return "the last charge's quantities, made each charge: round-off and phase at the snapshot";
    // (one bit from the crank's place alone while the cams hold still: 1 from half a cycle short of the event to the event,
    // 0 for the half after it (core/event.fm). The two runs' cranks stand elsewhere at the snapshot, and half a second on
    // the bit can read the same in both, so it is not always seen to move)
    if (starts("cyl[") && has("At.armed"))
        return "a valve event to come or come: the crank's place at the snapshot";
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
// With back: dragged there over a second (60 writes, 3 blocks apart), then given its own value back to the bit at once,
// against a fresh start of the build as it was, both played the same blocks (VER-G, 23 Dec 01:45: the sizes made at the
// 0.5 s cap were kept, nothing owed at the signature it began from: first's pipes 54.7 mm for 52.0 13 s later)
void landsOnFreshStart(const std::string& field, double value, const char* build = kRoadster, bool back = false)
{
    Snapshots changed, fresh;
    const tee::Schema* schema = nullptr;
    {
        Bench a(build);
        // (listened to over the start's own last second, the drive's time unchanged: 0.5 s and 0.997 s are 94 and 187
        // blocks, as 1.5 s is 281: listened a second more, the landing's phase moved and running residues read apart)
        a.start(0.5);
        Ear ear{a};
        ear.listenBefore(0.997);
        std::string error;
        if (back)
        {
            const double was = a.field("spec." + field);
            for (int k = 1; k <= 60; ++k)
            {
                REQUIRE(a.player().setSpec(field, was + (value - was) * k / 60.0, error));
                a.play(3.0 * 256.0 / 48000.0, [&] { ear.heard(); });
            }
            REQUIRE(a.player().setSpec(field, was, error));
        }
        else
            REQUIRE(a.player().setSpec(field, value, error));
        // (the shape's glide lands in some 0.9 s; the pipes' ramp at most 2 s after the sizes, which come at rest or at the 0.5 s
        // cap: so 5.5 s, both runs; out and back, the ramp carried on from where it stands at the way back)
        a.play(5.5, [&] { ear.heard(); });
        ear.check(field + " = " + std::to_string(value));
        INFO(field << " = " << value << ": still running");
        REQUIRE(a.tel("engine.speed") > 30.0);
        changed = snapshots(a);
        schema = &a.player().schema();
    }
    {
        Bench b = back ? Bench(build) : Bench(build, {{field, value}});
        b.start(1.5);
        b.play(back ? 180.0 * 256.0 / 48000.0 : 0.0);
        b.play(5.5);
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
        // (full digits: a fresh value printed "8." was read as 8.00, one ulp from 8.5714283)
        INFO(field << " = " << value << ": " << d.path << " in place " << std::setprecision(9) << d.a << ", fresh " << d.b);
        CHECK(false);
        ++differ;
    }
    compared = int(across.size());
    std::printf("%s, %s = %g in place against a fresh start: %d fields apart, %d of them moving, %d named, %d not\n",
                build, field.c_str(), value, compared, compared - named - differ, named, differ);
    CHECK(differ == 0);
}
}

namespace
{
// A size dragged out over a second and given back to the bit at once (the drive of landsOnFreshStart's back), then 5.5 s
// at idle and 3 s on the engine's dyno at 3000 rpm, full throttle (VER-G's drive, 23 Dec 02:28): the sizes made in place and
// the most boost (means of 0.1 s over the last 2 s), against the engine left alone through the same blocks
struct Returned
{
    double pipeD = 0.0, tailD = 0.0, machVd = 0.0, vPlenum = 0.0, boost = 0.0;
};
Returned returnedAt(const char* build, double factor, bool drag)
{
    Bench b(build, true);
    b.start(1.5);
    std::string error;
    const double was = b.field("spec.engine.bore");
    for (int k = 1; k <= 60; ++k)
    {
        if (drag)
            REQUIRE(b.player().setSpec("engine.bore", was * (1.0 + (factor - 1.0) * k / 60.0), error));
        b.play(3.0 * 256.0 / 48000.0);
    }
    if (drag)
        REQUIRE(b.player().setSpec("engine.bore", was, error));
    b.play(5.5);    // (at rest by 1 s, the pipes' and the machine's ramps at most 2 s after)
    Returned r;
    r.pipeD = b.field("lay.pipeD");
    r.tailD = b.field("lay.tailD");
    r.machVd = b.field("boost.mach.vd");
    r.vPlenum = b.field("intk.vPlenum");
    b.ctl().mode = 2;
    b.ctl().dynoSpeed = float(3000.0 * 3.14159265358979 / 30.0);
    b.ctl().dynoRate = 0.0f;
    b.ctl().throttle = 1.0f;
    b.play(1.0);
    for (int w = 0; w < 20; ++w)
    {
        double sum = 0.0;
        int n = 0;
        b.play(0.1, [&] {
            sum += b.tel("boost.pressure");
            ++n;
        });
        r.boost = std::fmax(r.boost, sum / n);
    }
    return r;
}
void returnsToItsOwn(const char* build, double factor)
{
    const Returned alone = returnedAt(build, factor, false);
    const Returned back = returnedAt(build, factor, true);
    std::printf("%s, the bore x%.2f over 1 s and back: the pipes %.6f (alone %.6f), the tail %.6f (%.6f), the machine "
                "%.6g (%.6g), the plenum %.6g (%.6g) m^3; the most boost %.0f Pa (%.0f)\n",
                build, factor, back.pipeD, alone.pipeD, back.tailD, alone.tailD, back.machVd, alone.machVd, back.vPlenum,
                alone.vPlenum, back.boost, alone.boost);
    INFO(build);
    CHECK(back.pipeD == alone.pipeD);
    CHECK(back.tailD == alone.tailD);
    CHECK(back.machVd == alone.machVd);
    CHECK(back.vPlenum == alone.vPlenum);
    if (alone.boost > 0.0)
        CHECK(std::fabs(back.boost / alone.boost - 1.0) < 0.03);
    else
        CHECK(back.boost == alone.boost);  // (a build without a machine: none either way)
}
}

// A size brought back to the bit before any rest owes the sizes it began from (VER-G, 23 Dec 01:45; the lead's ruling,
// 01:53: n1-shape-returned): the engine lands on a fresh start's as it was, and its sizes and boost are its own
TEST_CASE("geometry in place: a bore dragged out and brought back to the bit lands on the fresh start's engine",
          "[core][geometry]")
{
    landsOnFreshStart("engine.bore", 0.0905, kRoadster, true);
}

TEST_CASE("geometry in place: a bore dragged out and brought back keeps the engine's own sizes and boost", "[core][geometry]")
{
    returnsToItsOwn("first", 1.12);
    returnsToItsOwn(kRoadster, 1.12);
    returnsToItsOwn("archetypes/twin-turbo-hot-vee-v8-40", 1.12);
    returnsToItsOwn("archetypes/three-cylinder-10-turbo", 1.25);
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

// The stroke the same way (VER-G's LOW of 23 Dec 03:36: brought back by hand, it landed)
TEST_CASE("geometry in place: a stroke dragged out and brought back to the bit lands on the fresh start's engine",
          "[core][geometry]")
{
    landsOnFreshStart("engine.stroke", 0.090, kRoadster, true);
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
    Ear ear{b};
    b.play(1.0, [&] {
        before += b.tel("engine.speed") * 30.0 / 3.14159265358979;
        n += 1;
        ear.heardBefore();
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
            ear.heard();
        });
    }
    b.play(3.0, [&] {
        lowest = std::fmin(lowest, b.tel("engine.speed") * 30.0 / 3.14159265358979);
        stateMin = std::fmin(stateMin, b.tel("engine.state"));
        ear.heard();
    });
    ear.check("the rod dragged");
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
    Ear ear{b};
    ear.listenBefore();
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
        b.play(0.010, [&] { ear.heard(); });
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
        b.play(0.5, [&] { ear.heard(); });
    }
    ear.check("a mass and a rod written");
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
    double before;      // the click's listener's: the largest sample before the writes, after them
    double after;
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
    Ear ear{b};
    b.play(1.0, [&] {
        before += b.tel("engine.speed");
        n += 1;
        ear.heardBefore();
    });
    before /= n;
    double lowest = 1.0e9;
    double tUseMin = 1.0e9;
    const auto watch = [&] {
        lowest = std::fmin(lowest, b.tel("engine.speed"));
        ear.heard();
    };
    const int writes = int(std::lround(rate * 1.5));
    for (int i = 1; i <= writes; ++i)
    {
        REQUIRE(b.player().setSpec("engine.displacement", 0.0016 + (to - 0.0016) * i / writes, error));
        b.play(1.0 / rate, watch);
        tUseMin = std::fmin(tUseMin, b.field("exh.tUse[0]"));
    }
    // (5 s after the drag, not VER's 2: the builder's landing rebuild waits for the pipes' ramp, at most 2 s)
    for (int i = 0; i < 300; ++i)
    {
        b.play(1.0 / 60.0, watch);
        tUseMin = std::fmin(tUseMin, b.field("exh.tUse[0]"));
    }
    return {lowest / before - 1.0, tUseMin, ear.before, ear.after};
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
    INFO("the click's listener: before " << drag.before << ", after " << drag.after);
    CHECK(drag.after < 1.5 * drag.before);
}

// The sizes made in place change the pipes' diameters; stepped at once they clicked (IE-3, 22 Dec: the roadster's idle, one
// write of its bore 83 to 92.5 mm, the output 0.616 for three samples half a second after, the idle's own peak 0.035;
// the pipes +10 % in diameter in one sample at the sizes' 0.5 s cap; first.json 0.491, the V10 0.621, the big-bore V8
// 0.624 at a bore 11.45 % up; the stroke 0.085 to 0.095 0.115). They glide there now.
// Restated 30 Dec (S1's reading, s1-cam-rest.md; the lead's ruling of 09:47). It read the loudest sample of the 3 s after
// one write over the loudest of the second before, at one moment, bound 1.5: a coin. With no write at all that ratio
// read a median of 1.13 and a most of 1.41 over 40 moments, and 4 of 40 writes over 1.5, so any change to sim/ tossed it
// again. Now each write is judged against a no-write control at the same moments, by the sharpest corner (the largest
// |x - 2 x1 + x2|, either channel: the step a click is), not the loudest sample. A control run of the build, written
// nothing, and one run a drive (a build's drives share its control), each written the field times the factor and back
// again, in turn, every 286 blocks (3.05 s: past the sizes' 0.5 s cap and the pipes' 2 s ramp; each write on its own
// block and its own run of firings, which S1 found 0.032 s apart are not and 2.03 s apart are). Two writes by day;
// by night twenty, and ten on engines off the line. (The engine cannot be forked at each moment: its ducts' waves, the
// hall and the resampler live in memory it allocates, outside the instance.) In every window of 3 s from a write, the
// drive's corner within 2.4 times the control's in the same window, the control's own spread (each window over its
// second before) printed beside.
// THE BOUND'S HISTORY: stated first at 3, before the run; set to 2.4 after the breaks below were seen, by the reviewers'
// hand (VER-G's and the lead's of 30 Dec 11:08) and by a rule that does not read a break: 1.5 times the highest green
// reading (1.60, the big engines' case), the rule the law's rows have. At 3 the ramp at the dials' 80 ms passed on most
// writes (over on 4 and 2 of 20 on first and the turbo four: red by luck), a tick 6 dB over the control in 4 to 16 kHz.
// Red for what it was made for, the pipes stepped (kPipesSettle 1e-4: the click IE-3 heard): 30 Dec on the tip, the
// medians 53, 8.6, 380 and 416 times. WHAT IT HOLDS OF THE RAMP'S LENGTH, since g-junction-step (a size gliding no longer
// steps the junction; VER3's read of 30 Dec 19:03): "not stepped" and "not shorter than some 10 ms", no more. The day's
// two writes, first.json, the window's sim with kPipesSettle swapped (30 Dec): 2 s at most 1.19, 80 ms 1.17, 40 ms 1.19,
// 20 ms 1.51: green; 10 ms 2.76 (back), 5 ms 5.45, 1 ms 19.7, stepped 19.4 up and 75.2 back: red (the longest red 10 ms,
// the shortest green 20 ms). The back write is the one that speaks at 10 and 5 ms (up 1.44 and 1.04): one write would
// hold "stepped" alone. THE 2 s ITSELF IS HELD BY NO TEST on this tree (80 ms passes here, in "twenty writes" at
// 1.38 and on the big engines at 2.06, VER3): a length chosen before the junction's mend, to be replaced by the pipes'
// ramp's law, whose rows hold its least (the lead's ruling of 30 Dec 19:03). The tip itself at most 1.47, the control's
// own spread at most 1.23
namespace
{
// The sharpest corner of what is heard, either channel, a block at a time; its last two samples carried between blocks
struct Corner
{
    float l1 = 0.0f, l2 = 0.0f, r1 = 0.0f, r2 = 0.0f;
    int seen = 0;
    double block(const Bench& b)
    {
        double m = 0.0;
        for (std::size_t i = 0; i < b.left().size(); ++i)
        {
            const float l = b.left()[i], r = b.right()[i];
            if (seen >= 2)
                m = std::fmax(m, std::fmax(std::fabs(double(l) - 2.0 * double(l1) + double(l2)),
                                           std::fabs(double(r) - 2.0 * double(r1) + double(r2))));
            l2 = l1;
            l1 = l;
            r2 = r1;
            r1 = r;
            ++seen;
        }
        return m;
    }
};

constexpr int kClickApart = 286;     // blocks of 512: 3.05 s
constexpr int kClickListen = 281;    // 3.0 s
constexpr int kClickBefore = 94;     // 1.0 s
constexpr double kClickBound = 2.4;

struct ClickDrive
{
    std::string field;
    double factor;
};

// One run of the build, a block's corner each block: with nothing written (d null), or a drive's writes
// (seed 0: the application's engine, a fresh player and its build (Bench's order, the census's); else another engine
// off the line, its stream written before the first block: HEAT's recipe, heat-seeds.md)
std::vector<double> clickRun(const char* build, const ClickDrive* d, int writes, int seed = 0)
{
    const int blocks = kClickBefore + writes * kClickApart;
    Bench b(build);     // (the kept player, reset: a fresh one to the bit, EngineTest)
    if (seed != 0)
        b.write("noise.rs", double(seed));
    b.start(1.5);
    std::string error;
    const double was = d != nullptr ? b.field("spec." + d->field) : 0.0;
    if (d != nullptr)
        REQUIRE(was > 0.0);
    Corner c;
    std::vector<double> out;
    for (int k = 0; k < blocks; ++k)
    {
        const int w = k - kClickBefore;
        if (d != nullptr && w >= 0 && w % kClickApart == 0)
            REQUIRE(b.player().setSpec(d->field, (w / kClickApart) % 2 == 0 ? was * d->factor : was, error));
        b.play(double(Bench::kBlock) / Bench::kRate, [&] { out.push_back(c.block(b)); });
    }
    INFO(build << (d == nullptr ? ": the control" : ": the drive") << " still running");
    CHECK(b.tel("engine.state") == 2.0);
    REQUIRE(int(out.size()) == blocks);
    return out;
}

// A build's drives, each `writes` writes, against the one control they share
void noClick(const char* build, const std::vector<ClickDrive>& drives, int writes, int seed = 0)
{
    const std::vector<double> control = clickRun(build, nullptr, writes, seed);
    const auto worstOf = [](const std::vector<double>& v, int from, int n) {
        double m = 0.0;
        for (int i = from; i < from + n; ++i)
            m = std::fmax(m, v[std::size_t(i)]);
        return m;
    };
    const auto median = [](std::vector<double> v) {
        std::sort(v.begin(), v.end());
        return 0.5 * (v[v.size() / 2 - 1] + v[v.size() / 2]);
    };
    std::vector<double> spread;
    for (int m = 0; m < writes; ++m)
    {
        const int at = kClickBefore + m * kClickApart;
        spread.push_back(worstOf(control, at, kClickListen) / worstOf(control, at - kClickBefore, kClickBefore));
    }
    for (const ClickDrive& d : drives)
    {
        const std::vector<double> drive = clickRun(build, &d, writes, seed);
        std::vector<double> ratio;
        for (int m = 0; m < writes; ++m)
        {
            const int at = kClickBefore + m * kClickApart;
            const double ctl = worstOf(control, at, kClickListen);
            REQUIRE(ctl > 0.0);
            ratio.push_back(worstOf(drive, at, kClickListen) / ctl);
        }
        double up = 0.0, down = 0.0;
        for (int m = 0; m < writes; ++m)
            (m % 2 == 0 ? up : down) = std::fmax(m % 2 == 0 ? up : down, ratio[std::size_t(m)]);
        std::printf("%s, %s x%.4f and back, %d writes: the drive's corner over the control's at most %.2f up, %.2f back, "
                    "median %.2f (the bound %.1f); the control's own window over its second before at most %.2f, median %.2f\n",
                    build, d.field.c_str(), d.factor, writes, up, down, median(ratio), kClickBound,
                    *std::max_element(spread.begin(), spread.end()), median(spread));
        for (int m = 0; m < writes; ++m)
        {
            INFO(build << ", " << d.field << (m % 2 == 0 ? " up" : " back") << ", write " << m << ": "
                       << ratio[std::size_t(m)] << " times the control's corner");
            CHECK(ratio[std::size_t(m)] < kClickBound);
        }
    }
}

void noClickFour(int writes)
{
    noClick(kRoadster, {{"engine.bore", 1.1145}, {"engine.stroke", 1.11}}, writes);
    noClick("first", {{"engine.bore", 1.1145}}, writes);
    noClick("archetypes/turbo-four-20-gdi", {{"engine.bore", 1.11}}, writes);
}
}

// By day the least that holds the claim (the lead's rulings of 30 Dec 18:10 and 19:00: the day's entry 160 s on the window,
// loaded; at four writes some 40 s on the slowest runner class, K): one size on the application's engine, first.json's
// bore, its drive against its control, two writes (up, back); red with the pipes stepped (19.4 and 75.2) and at 10 ms
// (2.76, back). By night the rest: every size at twenty writes, and first.json on engines off the line
TEST_CASE("geometry in place: one write of a larger bore at idle makes no click", "[core][geometry]")
{
    noClick("first", {{"engine.bore", 1.1145}}, 2);
}

TEST_CASE("geometry in place: one write of a larger bore at idle makes no click, twenty writes", "[core][geometry][nightly]")
{
    noClickFour(20);
}

TEST_CASE("geometry in place: one write of a larger bore at idle makes no click, on engines off the line",
          "[core][geometry][nightly]")
{
    for (int k = 1; k <= 3; ++k)
        noClick("first", {{"engine.bore", 1.1145}}, 10, 1 + 1000003 * k);
}

// The pipes glide only to what a write asks: an engine bigger than its layout's, at rest with nothing written, keeps the
// pipes its configure scaled. (VER's read of the first filing: their targets were set before the scaling, and every such
// engine glided its pipes down to the layout's own after the start, the 6.7 L diesel's 86.08 mm to 60.00, its output at
// rest 0.0016 to 0.0053; the roadster, at scale 1, could not show it.) Checked against figures that do not come from the
// patched configure (VER's caution: a fresh start shares configure's defect): the pipes' diameters as the tip before the
// patch has them, read by VER, written here as numbers (to 0.005 mm, VER's two decimals), and unmoved to the bit over 2 s
TEST_CASE("geometry in place: a big engine at rest keeps the pipes its configure scaled", "[core][geometry]")
{
    const std::vector<std::pair<const char*, double>> tip = {{"archetypes/pickup-diesel-67-inline-six", 86.08},
                                                              {"archetypes/big-bore-70-pushrod-v8", 69.92},
                                                              {"archetypes/v10-52", 61.09}};
    for (const auto& [build, mm] : tip)
    {
        Bench b(build, true);
        b.start(0.5);
        const double pipe = b.field("lay.pipeD");
        const double tail = b.field("lay.tailD");
        b.play(2.0);
        INFO(build << ": the pipe " << 1000.0 * b.field("lay.pipeD") << " mm, the tail " << 1000.0 * b.field("lay.tailD")
                   << " mm, the tip's " << mm);
        CHECK(std::fabs(1000.0 * b.field("lay.pipeD") - mm) < 0.005);
        CHECK(std::fabs(1000.0 * b.field("lay.tailD") - mm) < 0.005);
        CHECK(b.field("lay.pipeD") == pipe);
        CHECK(b.field("lay.tailD") == tail);
    }
}

// (the bigger engines: nightly)
TEST_CASE("geometry in place: one write of a larger bore at idle makes no click on the big engines",
          "[core][geometry][nightly]")
{
    noClick("archetypes/v10-52", {{"engine.bore", 1.1145}}, 20);
    noClick("archetypes/big-bore-70-pushrod-v8", {{"engine.bore", 1.1145}}, 20);
    // (a smaller bore clicks too on an engine bigger than its layout's, its scale above the floor: VER-G, the big block
    // 0.108 to 0.093, its second difference 374 times the idle's)
    noClick("archetypes/big-block-74-pushrod-v8", {{"engine.bore", 0.093 / 0.10795}}, 20);
}

// The sizes' ramp heard, against a NULL drive (VER's and VER-G's test, the lead's of 22:30): the high band as the first
// difference's energy in 10 ms frames, and the sharpest sample-to-sample step, over the seconds after the drive starts, the
// drive against the same build run with nothing written. The 80 ms glide's staircase read 24 to 30 dB over its null on
// first.json in 4 to 16 kHz (one write of the bore +18 %), its step 10 times the null's. Stated before the run: the
// loudest frame within 5 dB of the null's loudest, and the step within 1.5 times
namespace
{
struct Band
{
    double frame = 0.0;     // the loudest 10 ms frame of the first difference's energy
    double step = 0.0;      // the largest sample-to-sample step
};
// (seed, after: another moment of the same engine's idle: its noise's stream, and how long it idles first. seconds: how long
// it is heard. Until 31 Dec the blocks were counted at 256 samples and played at 512, so 5 s written were 10 s heard: the
// night's stay so, their bounds were read on it; the day's hears 5. The kept player, reset, is a fresh one to the bit
// (EngineTest): a player of its own for each run cost a compile of sim/ each, 40 of the day's 62 s)
Band bandOf(const char* build, const std::string& field, double factor, int writes, double over, int seed = 0, double after = 2.0,
            double seconds = 10.0)
{
    Bench b(build);
    b.start(1.5);
    std::string error;
    if (seed != 0)
        REQUIRE(b.player().instance().write(b.player().schema(), "noise.rs", 1.0 + 1000003.0 * seed, error));   // lint: moment
    b.play(after);
    const double was = b.field("spec." + field);
    REQUIRE(was > 0.0);
    Band out;
    double acc = 0.0;
    int n = 0;
    float last = 0.0f;
    bool primed = false;
    const auto hear = [&] {
        for (std::size_t i = 0; i < b.left().size(); ++i)
        {
            const float x = 0.5f * (b.left()[i] + b.right()[i]);
            if (primed)
            {
                const double d = double(x - last);
                acc += d * d;
                out.step = std::fmax(out.step, std::fabs(d));
            }
            primed = true;
            last = x;
            if (++n == 480)
            {
                out.frame = std::fmax(out.frame, acc);
                acc = 0.0;
                n = 0;
            }
        }
    };
    const int blocks = int(seconds * Bench::kRate / Bench::kBlock);
    // (blocks a write: the drive takes twice `over`)
    const int every = writes > 0 ? std::max(1, int(over * 48000.0 / 256.0) / writes) : 0;
    int written = 0;
    for (int k = 0; k < blocks; ++k)
    {
        if (writes > 0 && written < writes && k % every == 0)
        {
            written += 1;
            REQUIRE(b.player().setSpec(field, was * (1.0 + (factor - 1.0) * written / writes), error));
        }
        b.play(double(Bench::kBlock) / Bench::kRate, hear);
    }
    CHECK(b.tel("engine.state") == 2.0);
    return out;
}
// (stepHeldBy: a drive whose step is held by the band alone, named with its reason and its measured figure; the bound
// itself moves for no one)
void quietRampOver(const Band& null, const char* build, const std::string& field, double factor, int writes, double over,
                   const char* stepHeldBy, double seconds)
{
    const Band drive = bandOf(build, field, factor, writes, over, 0, 2.0, seconds);
    const double db = 10.0 * std::log10(drive.frame / null.frame);
    std::printf("%s, %s x%.2f in %d writes over %.1f s: the high band %+.1f dB over the null, the step %.2f times\n", build,
                field.c_str(), factor, writes, over, db, drive.step / null.step);
    INFO(build << ", " << field << " x" << factor << " in " << writes << " writes: the high band " << db
               << " dB over the null, the step " << drive.step / null.step << " times");
    CHECK(db < 5.0);
    if (stepHeldBy != nullptr)
    {
        std::printf("  (its step held by the band alone: %s)\n", stepHeldBy);
        return;
    }
    CHECK(drive.step < 1.5 * null.step);
}
void quietRamp(const char* build, const std::string& field, double factor, int writes, double over,
               const char* stepHeldBy = nullptr)
{
    quietRampOver(bandOf(build, field, factor, 0, 0.0), build, field, factor, writes, over, stepHeldBy, 10.0);
}
}

// The step of one write, heard at twenty moments of the idle (five streams by four places). It is the largest of ten
// seconds, made by one firing, and at the day's one moment it read 1.06 to 1.50 over patches that did not move it. The
// bound is the day's, 1.5. The rule: at most three of the twenty over it (the fourth worst under). It rests on 80 draws of
// four healthy simulators, 3 of them over: at that rate four or more come once in some 169 runs, three or more once in 27
// (the lead's ruling, 31 Dec). Its blind side: a click that reaches three moments of twenty or fewer passes
TEST_CASE("geometry in place: a larger bore at idle steps no more than its null, at twenty moments", "[core][geometry][nightly]")
{
    std::vector<double> steps;
    for (int seed = 0; seed < 5; ++seed)
        for (int m = 0; m < 4; ++m)
        {
            const double after = 2.0 + 16.0 * m * double(Bench::kBlock) / Bench::kRate;
            const Band null = bandOf("first", "engine.bore", 1.18, 0, 0.0, seed, after);
            const Band drive = bandOf("first", "engine.bore", 1.18, 1, 0.0, seed, after);
            steps.push_back(drive.step / null.step);
            CHECK(10.0 * std::log10(drive.frame / null.frame) < 5.0);
        }
    std::sort(steps.begin(), steps.end());
    const auto over = std::count_if(steps.begin(), steps.end(), [](double x) { return x >= 1.5; });
    std::printf("first's bore x1.18 in one write, the step over the null's at twenty moments: %d over 1.5 (median %.2f, worst %.2f)\n",
                int(over), steps[10], steps[19]);
    CHECK(over <= 3);
}

TEST_CASE("geometry in place: a larger bore at idle makes nothing over its null in the high band", "[core][geometry]")
{
    // (its step at one moment wanders over the bound on a healthy engine, 3 of 80 draws: held nightly, on twenty moments)
    const double day = 5.0;     // s heard: the sizes and the pipes have landed by the first second
    const Band first = bandOf("first", "engine.bore", 1.18, 0, 0.0, 0, 2.0, day);
    quietRampOver(first, "first", "engine.bore", 1.18, 1, 0.0,
                  "1.26 at the median of twenty moments, 1.50 at the worst; held nightly", day);
    quietRampOver(first, "first", "engine.bore", 1.18, 18, 0.3, nullptr, day);
    quietRampOver(bandOf(kRoadster, "engine.bore", 1.18, 0, 0.0, 0, 2.0, day), kRoadster, "engine.bore", 1.18, 1, 0.0,
                  nullptr, day);
}

TEST_CASE("geometry in place: a larger bore at idle makes nothing over its null in the high band, more builds and a slow drag",
          "[core][geometry][nightly]")
{
    quietRamp("first", "engine.bore", 1.11, 1, 0.0);
    quietRamp("first", "engine.bore", 1.18, 240, 4.0);
    quietRamp(kRoadster, "engine.bore", 1.18, 18, 0.3);
    quietRamp("archetypes/v10-52", "engine.bore", 1.18, 1, 0.0);
    quietRamp("archetypes/v10-52", "engine.bore", 1.18, 18, 0.3);
    quietRamp("archetypes/twin-turbo-hot-vee-v8-40", "engine.bore", 1.18, 1, 0.0,
              "the shape's own 80 ms glide, not the pipes' ramp: its large steps all fall 0.05 to 0.09 s after the write, "
              "before the ramp starts at the sizes; on the branch's smoothest idle (its own steps 0.0005) it read 1.66 "
              "times the null's, 22 Dec; the shape's glide is the next item, with a page first (the lead's ruling)");
    quietRamp("archetypes/twin-turbo-hot-vee-v8-40", "engine.bore", 1.18, 18, 0.3);
}

// A layout's fields (counts, banks, pins, firing) are still remade, but not at every write: 0.15 s after the last change,
// or 0.5 s after the first unremade one while a stream goes on (the lead's point of 10:19: an assistant writes quickly).
// Predicted before the run: a stream of 20 writes a second for 2 s remakes at most once a 0.5 s (four) and once at its
// end, and never stalls. (Before, each write asked a remake at once: at 20 a second the engine stalled)
TEST_CASE("geometry in place: a stream of layout writes remakes at most twice a second and never stalls", "[core][geometry]")
{
    Bench b(kRoadster);
    b.start(1.5);
    Ear ear{b};
    ear.listenBefore();
    const int pin = b.player().specIndex("engine.pin");
    REQUIRE(pin >= 0);
    const double made0 = b.field("nMade");
    double lowest = 1.0e9;
    double stateMin = 9.0;
    const auto watch = [&] {
        lowest = std::fmin(lowest, b.tel("engine.speed") * 30.0 / 3.14159265358979);
        stateMin = std::fmin(stateMin, b.tel("engine.state"));
        ear.heard();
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
    // (listened to, not bounded: the layout is still remade under the fade, not in place, and its remakes read 0.109
    // against the second before's 0.032 on the head and with the pipes' glide alike: a finding of its own, the lead's)
    std::printf("a stream of layout writes: the largest sample before %.4f, after %.4f\n", ear.before, ear.after);
}

// A custom rotary's port edges are taken rotor by rotor while its ports are shut, with no remake: written while it idles,
// each rotor has them within a second, and the engine runs on
TEST_CASE("geometry in place: a rotary's port edges land on every rotor without a remake", "[core][geometry]")
{
    Bench b("archetypes/rotary-twin-13");
    b.start(1.5);
    Ear ear{b};
    ear.listenBefore();
    const double made0 = b.field("nMade");
    const double evo = b.field("cyl[0].evo") + 6.0;
    const double edur = b.field("cyl[0].edur");
    std::string error;
    REQUIRE(b.player().setSpec("engine.portExOpen", evo, error));
    REQUIRE(b.player().setSpec("engine.portExDur", edur, error));
    b.play(1.0, [&] { ear.heard(); });
    ear.check("a rotary's exhaust port edges");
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
    Ear ear{b};
    ear.listenBefore(0.5);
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
        b.play(0.05, [&] { ear.heard(); });
    }
    b.play(0.5, [&] { ear.heard(); });
    ear.check("a rotary's intake port edges moved at every phase");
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
        Ear ear{d};
        ear.listenBefore();
        const double made0 = d.field("nMade");
        std::string error;
        for (int i = 1; i <= 90; ++i)
        {
            REQUIRE(d.player().setSpec(field, a + (z - a) * i / 90.0, error));
            d.play(1.0 / 60.0, [&] { ear.heard(); });
        }
        d.play(1.0, [&] { ear.heard(); });
        ear.check("a two-stroke's " + field + " dragged");
        INFO(field << ": remakes " << d.field("nMade") - made0);
        CHECK(d.field("nMade") == made0);
        CHECK(d.tel("engine.state") == 2.0);
        for (const std::string& f : made)
            changed[f] = d.field(f);
    }
    Bench f(build, {{field, z}});
    f.start(1.5);
    f.play(1.0);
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

// VER-G's dyno drive (23 Dec 02:28): 3000 rpm, full throttle, the bore +12 % in a second (60 writes); each 0.1 s's mean
// boost from the drag's start to 6 s after it, against the engine left alone through the same blocks
namespace
{
std::vector<double> dynoMeans(const char* build, bool drag)
{
    Bench b(build, true);
    b.start(1.5);
    b.ctl().mode = 2;
    b.ctl().dynoSpeed = float(3000.0 * 3.14159265358979 / 30.0);
    b.ctl().dynoRate = 0.0f;
    b.play(1.0);
    b.ctl().throttle = 1.0f;
    b.play(5.5);
    std::string error;
    const double was = b.field("spec.engine.bore");
    std::vector<double> m;
    for (int w = 0; w < 70; ++w)
    {
        double sum = 0.0;
        int n = 0;
        for (int k = 0; k < 6; ++k)
        {
            if (drag && w < 10)
                REQUIRE(b.player().setSpec("engine.bore", was * (1.0 + 0.12 * (w * 6 + k + 1) / 60.0), error));
            b.play(0.1 / 6.0, [&] {
                sum += b.tel("boost.pressure");
                ++n;
            });
        }
        m.push_back(sum / n);
    }
    return m;
}
}

// The boost through a drag stays the engine's own (VER-G's bound, stated before the runs: every 0.1 s mean within 0.95
// of the lowest and 1.05 of the highest of the engine left alone; the glide alone kicked to 1.058 and dipped to 0.908 on
// the hot-vee; the sizes' ramp 0.993 to 1.018)
TEST_CASE("geometry in place: a bore dragged at full throttle keeps the boost within its own", "[core][geometry]")
{
    const char* build = "archetypes/twin-turbo-hot-vee-v8-40";
    const auto alone = dynoMeans(build, false);
    const auto drag = dynoMeans(build, true);
    const double lo = *std::min_element(alone.begin(), alone.end()), hi = *std::max_element(alone.begin(), alone.end());
    const double dlo = *std::min_element(drag.begin(), drag.end()), dhi = *std::max_element(drag.begin(), drag.end());
    std::printf("%s, the bore x1.12 in a second at 3000 rpm, full throttle: the boost %.0f to %.0f Pa against %.0f to %.0f "
                "left alone (%.3f, %.3f)\n",
                build, dlo, dhi, lo, hi, dlo / lo, dhi / hi);
    CHECK(dlo >= 0.95 * lo);
    CHECK(dhi <= 1.05 * hi);
}

// The sound follows the hand (VER-G's drive, 23 Dec 04:59; the bound, stated before the run, the lead's of 05:00): first's
// bore +12 % over 5 s, one write every 800 samples; at the last write the pipes stand at least 70 % of the way to the size
// that write asks for. Begun again from rest at each size (v1, or the ramp's rate not carried) they stood 17 to 31 %; the
// ramp of 4 s, 55 %
TEST_CASE("geometry in place: a long drag's pipes follow the hand", "[core][geometry]")
{
    Bench b("first", true);
    b.start(1.5);
    std::string error;
    const double was = b.field("spec.engine.bore");
    const double d0 = b.field("lay.pipeD");
    for (int k = 1; k <= 300; ++k)
    {
        REQUIRE(b.player().setSpec("engine.bore", was * (1.0 + 0.12 * k / 300), error));
        b.play(800.0 / 48000.0);
    }
    const double atEnd = b.field("lay.pipeD");
    b.play(1.0);
    const double later = b.field("lay.pipeD");
    b.play(6.0);
    const double landed = b.field("lay.pipeD");
    const double share = (atEnd - d0) / (landed - d0);
    std::printf("first, the bore +12 %% over 5 s: the pipes %.0f %% of the way at the last write, %.0f %% a second later "
                "(%.6f to %.6f m)\n",
                100.0 * share, 100.0 * (later - d0) / (landed - d0), d0, landed);
    REQUIRE(landed > d0);
    CHECK(share >= 0.70);
}

// A size given back turns the pipes home: from the moment the sizes ask for the size given back, the pipes move only
// toward it, never further out, never short of it, and they land on it exactly. (The sizes come at rest or at the 0.5 s
// cap, so until then the pipes go on toward the last size asked out.) VER-G's break of 23 Dec 05:55: with the ramp's rate
// not clipped toward its target, a new cubic begins with the rate still outward and the pipes go on out after the turn,
// first's to 57.4 mm after +25 % where these turn at 56.3
TEST_CASE("geometry in place: a size given back turns the pipes home and never past it", "[core][geometry]")
{
    Bench b("first", true);
    b.start(1.5);
    std::string error;
    const double was = b.field("spec.engine.bore");
    const double d0 = b.field("lay.pipeD");
    for (int k = 1; k <= 60; ++k)
    {
        REQUIRE(b.player().setSpec("engine.bore", was * (1.0 + 0.25 * k / 60.0), error));
        b.play(800.0 / 48000.0);
    }
    REQUIRE(b.player().setSpec("engine.bore", was, error));
    double atTurn = -1.0, outAfter = 0.0, least = 1.0, last = b.field("lay.pipeD");
    for (int k = 0; k < int(6.0 * 48000.0 / 256.0); ++k)
    {
        b.play(256.0 / 48000.0);
        const double x = b.field("lay.pipeD");
        if (atTurn < 0.0 && b.field("pipeDWant") == d0)
            atTurn = x;
        else if (atTurn >= 0.0)
            outAfter = std::fmax(outAfter, x - last);
        least = std::fmin(least, x);
        last = x;
    }
    std::printf("first, the bore +25 %% over 1 s and given back: the pipes %.6f m when the sizes turn, the most a step goes "
                "out after %.3g m; %.6f at the least, %.6f landed (from %.6f)\n",
                atTurn, outAfter, least, b.field("lay.pipeD"), d0);
    REQUIRE(atTurn > d0);
    CHECK(outAfter <= 0.0);
    CHECK(least >= d0);
    CHECK(b.field("lay.pipeD") == d0);
}

// A remake keeps the crank's speed (S1, 23 Dec, s1-seat-duration.md section 10.1: mechanicsSetup made the moving masses
// again and left their inertia at its mean, the bench's load off it, so the crank, stepped by its energy, kept 0.633 to
// 0.638 of its speed in one sample, and the idle fell to 0.537 to 0.575 of itself in the second after). A layout
// written at idle, against the speed the block before (blocks of 512, the bench's only call): the block after, at
// least 0.95 of it; at its lowest in the second after, at least 0.75. Restated from the distribution (the lead, 23 Dec:
// the first bounds, 0.98 and 0.85, had no room: VER-S read 0.9836 on the big block). Ten starts (1.5 to 2.4 s) on each
// build, mended: the block after 0.9846 to 1.0058, its means by build 0.9943 to 0.9982, sd at most 0.0077 (VER-S, 60
// points: lowest 0.9836); the lowest in the second after 0.876 to 0.977, the lowest build's (the big block) mean 0.9285,
// sd 0.0259 (VER-S: lowest 0.873). 0.95 is 5.8 sd under the lowest build's mean, 0.75 is 6.9; the fault reads 0.633 to
// 0.638 and 0.537 to 0.575
TEST_CASE("geometry in place: a remake keeps the crank's speed", "[core][geometry]")
{
    for (const char* build : {"first", kRoadster, "archetypes/big-block-74-pushrod-v8", "archetypes/v10-52"})
    {
        Bench b(build);
        b.start(1.5);
        b.play(1.0);
        const int pin = b.player().specIndex("engine.pin");
        REQUIRE(pin >= 0);
        const double made0 = b.field("nMade");
        b.player().setSpec(std::size_t(pin), 181.0, 1);
        double before = 0.0, after = -1.0, lowest = 1.0e9;
        const double block = double(Bench::kBlock) / Bench::kRate;   // (the bench plays whole blocks of 512)
        for (int k = 0; k < int(1.0 / block + 0.5); ++k)
        {
            const double w = b.tel("engine.speed");
            b.play(block);
            if (after < 0.0 && b.field("nMade") > made0)
            {
                before = w;
                after = b.tel("engine.speed");
            }
            else if (after >= 0.0)
                lowest = std::fmin(lowest, b.tel("engine.speed"));
        }
        std::printf("%s, a layout written at idle: the crank %.1f rpm before the remake, %.1f after (%.3f), at the lowest in "
                    "the second after %.1f (%.3f)\n",
                    build, before * 9.5492966, after * 9.5492966, after / before, lowest * 9.5492966, lowest / before);
        INFO(build);
        REQUIRE(after >= 0.0);
        CHECK(after >= 0.95 * before);
        CHECK(lowest >= 0.75 * before);
    }
}

// On the engine dyno the same (the integrator's and VER-S's finding, 23 Dec): a remake set the dyno's state 0 for the
// rest of its block, so the 16 samples' step put the bench's load on the turning inertia and the next block's took it
// off; the crank, stepped by its energy, moved by their ratio's root in the block after the remake's (the roadster at
// 5000 rpm floored and its bench load of 0.3: 1.216 to 1.223 over ten starts). Read in blocks of 512, the bench's only
// call (VER-S: these were labelled 256 before, which the bench rounds to 512). Checks: the turning inertia (mm.j0) the
// same to the bit in every block of the 0.1 s after the remake (stated before the run; the filed version apart in one);
// at 5000 rpm the speed too, in the remake's block within 0.97 to 1.03 of the block before (stated before the run:
// mended 0.9845 to 1.0059 over ten starts, VER-S 0.983 to 1.008 at 60 points), and in the next within 0.90 to 1.10
// (stated from the ten starts, between the mend's 1.013 to 1.0225, where the absorber's rise begins, and the fault's
// 1.216 to 1.223). (Some 40 ms after a remake on the dyno the crank rises 5 to 12 %, as it did before this mend: the
// dyno's absorber is made again at a remake and catches the crank again; the absorber's own, not the inertia's)
namespace
{
void remakeOnDyno(const char* build, double rpm, float pedal, bool model, bool speed)
{
    Bench b(build);
    b.start(1.5);
    b.ctl().mode = 2;
    b.ctl().dynoSpeed = float(rpm * 3.14159265358979 / 30.0);
    b.ctl().dynoRate = 0.0f;
    b.ctl().throttle = pedal;
    b.play(4.0);
    const double j0 = b.field("mm.j0");
    const double w0 = b.tel("engine.speed");
    const double made0 = b.field("nMade");
    std::string error;
    if (model)
        REQUIRE(b.player().setSpec("valve.model", b.field("spec.valve.model") != 0.0 ? 0.0 : 1.0, error));
    else
        b.player().setSpec(std::size_t(b.player().specIndex("engine.pin")), 181.0, 1);
    const double block = double(Bench::kBlock) / Bench::kRate;   // (the bench plays whole blocks of 512)
    const int window = int(0.1 / block + 0.5);
    double before = w0, first = -1.0, next = -1.0;
    int since = -1, apart = 0;
    for (int k = 0; k < int(1.0 / block + 0.5) && since < window; ++k)
    {
        const double w = b.tel("engine.speed");
        b.play(block);
        if (since < 0 && b.field("nMade") > made0)
        {
            since = 0;
            before = w;
            first = b.tel("engine.speed") / before;
        }
        else if (since == 1)
            next = b.tel("engine.speed") / before;
        if (since >= 0)
        {
            apart += b.field("mm.j0") != j0 ? 1 : 0;
            ++since;
        }
    }
    std::printf("%s on the dyno at %.0f rpm, pedal %.1f, %s: the crank %.4f of the block before in the remake's block, "
                "%.4f in the next; mm.j0 apart in %d of the %d blocks after\n",
                build, w0 * 9.5492966, pedal, model ? "valve.model switched" : "a layout written", first, next, apart, since);
    INFO(build << (model ? ", valve.model" : ", a layout"));
    REQUIRE(first >= 0.0);
    CHECK(since == window);
    CHECK(apart == 0);
    if (!speed)
        return;
    CHECK(first >= 0.97);
    CHECK(first <= 1.03);
    CHECK(next >= 0.90);
    CHECK(next <= 1.10);
}
}

TEST_CASE("geometry in place: a remake on the engine dyno keeps the crank's speed", "[core][geometry]")
{
    // (at 3000 rpm the inertia alone: a speed bound there catches nothing (the filed version's remake block read 0.992 to
    // 0.997 on the roadster, 1.019 to 1.020 on first), while the remade block's own spread came within 0.001 of 0.97 on
    // VER-S's machine (the roadster 0.971 to 1.016) and first's past it (0.949 to 1.034, with no remake 2 of 60 points
    // outside): VER-S, 23 Dec, blocks of 512)
    remakeOnDyno(kRoadster, 3000.0, 0.5f, false, false);
    remakeOnDyno(kRoadster, 3000.0, 0.5f, true, false);
    remakeOnDyno("first", 3000.0, 0.5f, false, false);
    remakeOnDyno("first", 3000.0, 0.5f, true, false);
    // (at 5000 rpm floored the speed too, where it decides: 1.22 against the mend's 1.02 in the next block)
    remakeOnDyno(kRoadster, 5000.0, 1.0f, false, true);
}

// The engine switched off on the engine dyno, and remade as it coasts: the dyno holds a running engine only (`dynoNow`'s
// `ecu.state == 2`, in the remake and in readControls), so the dyno lets go at the key and the crank runs down with the
// bench's load on its inertia, the remake keeping that. The roadster and first at 3000 rpm, valve.model switched 0.05 s
// after the key (a remake) or a layout written (in place); blocks of 512. Bounds stated before the run, over the 0.5 s
// after the write: every block at most 1.01 of the write's speed, at 0.5 s below 0.95 of it, mm.j0 the same to the bit.
// Measured: as filed at most 0.987 to 0.9995, at 0.5 s 0.65 to 0.69, mm.j0 apart in none; the check out of both calls,
// the dyno holding the dead crank, 1.052 to 1.081 and still 1.04 to 1.08 at 0.5 s; out of readControls alone 1.24 to 1.28
// and mm.j0 apart in one block; out of the remake's alone 1.09 to 1.19 and apart in one (VER-S's sixth break)
TEST_CASE("geometry in place: the engine dyno lets go of an engine switched off and remade as it coasts", "[core][geometry]")
{
    for (const char* build : {kRoadster, "first"})
        for (bool model : {true, false})
        {
            Bench b(build);
            b.start(1.5);
            b.ctl().mode = 2;
            b.ctl().dynoSpeed = float(3000.0 * 3.14159265358979 / 30.0);
            b.ctl().dynoRate = 0.0f;
            b.ctl().throttle = 0.5f;
            b.play(4.0);
            b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
            b.play(0.05);
            const double j0 = b.field("mm.j0");
            const double w0 = b.tel("engine.speed");
            const double made0 = b.field("nMade");
            std::string error;
            if (model)
                REQUIRE(b.player().setSpec("valve.model", b.field("spec.valve.model") != 0.0 ? 0.0 : 1.0, error));
            else
                b.player().setSpec(std::size_t(b.player().specIndex("engine.pin")), 181.0, 1);
            double highest = 0.0;
            int apart = 0;
            const double block = double(Bench::kBlock) / Bench::kRate;   // (the bench plays whole blocks of 512)
            for (int k = 0; k < int(0.5 / block + 0.5); ++k)
            {
                b.play(block);
                highest = std::max(highest, b.tel("engine.speed") / w0);
                apart += b.field("mm.j0") != j0 ? 1 : 0;
            }
            const double last = b.tel("engine.speed") / w0;
            std::printf("%s switched off on the dyno, %s: the crank at most %.4f of the write's speed, %.4f at 0.5 s; mm.j0 "
                        "apart in %d blocks\n",
                        build, model ? "valve.model switched" : "a layout written", highest, last, apart);
            INFO(build << (model ? ", valve.model" : ", a layout"));
            REQUIRE(b.field("nMade") > made0);
            CHECK(b.tel("engine.state") != 2.0);
            CHECK(highest <= 1.01);
            CHECK(last < 0.95);
            CHECK(apart == 0);
        }
}

namespace
{
// A size typed on a warm idling engine: whether it goes on running, its sharpest corner over the louder of the engine left
// alone and the engine it becomes (N1's meter), and how long its volume took
struct Typed
{
    double corner = 0.0, least = 1.0e9, end = 0.0, took = 0.0, offLaw = 0.0;
};

void playedWarm(Bench& b, double seconds, std::vector<float>* out, const std::function<void()>& each = [] {})
{
    std::string error;
    const int blocks = int(seconds * Bench::kRate / Bench::kBlock + 0.5);
    for (int i = 0; i < blocks; ++i)
    {
        for (const tee::HeldValue& h : tee::warmEngine())
            REQUIRE(b.player().instance().write(b.player().schema(), h.path, h.value, error));
        b.play(double(Bench::kBlock) / Bench::kRate);
        if (out != nullptr)
        {
            out[0].insert(out[0].end(), b.left().begin(), b.left().end());
            out[1].insert(out[1].end(), b.right().begin(), b.right().end());
        }
        each();
    }
}

double sharpest(const std::vector<float> (&x)[2])
{
    double m = 0.0;
    for (const auto& c : x)
        for (std::size_t i = 2; i < c.size(); ++i)
            m = std::max(m, std::fabs(double(c[i]) - 2.0 * c[i - 1] + c[i - 2]));
    return m;
}

// (seed: the engine's random stream, noise.rs, written after the first block, so that its cylinders stay its own; 0: as it
// comes. Two moments of one stream share its firings' luck: HEAT, 30 Dec, docs/handoffs/heat-seeds.md)
Typed typedWarm(const std::string& build, bool older, const std::string& field, double value, double moment, double seconds = 5.0, int seed = 0)
{
    std::map<std::string, double> set;
    if (older)
        set = {{"exhaust.model", 0.0}, {"boost.model", 0.0}};
    const auto started = [&](Bench& b) {
        std::string error;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        playedWarm(b, double(Bench::kBlock) / Bench::kRate, nullptr);
        if (seed != 0)
            REQUIRE(b.player().instance().write(b.player().schema(), "noise.rs", 1.0 + 1000003.0 * seed, error));   // lint: moment
        playedWarm(b, 1.0 - double(Bench::kBlock) / Bench::kRate, nullptr);
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        playedWarm(b, 3.0 + moment, nullptr);
    };
    double louder = 0.0;
    for (const bool becomes : {false, true})
    {
        auto with = set;
        if (becomes)
            with[field] = value;
        Bench b(build, with);
        started(b);
        std::vector<float> x[2];
        playedWarm(b, seconds, x);
        louder = std::max(louder, sharpest(x));
    }
    Bench b(build, set);
    started(b);
    std::string error;
    REQUIRE(b.player().setSpec(field, value, error));
    Typed r;
    std::vector<float> x[2];
    double t = 0.0;
    const double bike = b.field("lay.bike") > 0.5 ? 1.25 : 1.0;
    playedWarm(b, seconds, x, [&] {
        t += double(Bench::kBlock) / Bench::kRate;
        r.end = b.field("crank.omega") * 9.5492966;
        r.least = std::min(r.least, b.field("ecu.rpmAvg"));
        // the throttle and the plenum are the volume's, at every step of its way
        const double v = b.field("vTotal");
        r.offLaw = std::max({r.offLaw, std::fabs(b.field("intk.aThrottle") / (0.0028 * std::sqrt(v / 0.002) * bike) - 1.0),
                             std::fabs(b.field("intk.vPlenum") / std::max(0.8 * v, 0.0004) - 1.0)});
        if (r.took == 0.0 && b.field("fVol.s") > 1.0e29)
            r.took = t;
    });
    r.corner = sharpest(x) / louder;
    std::printf("%s%s, %s typed to %g: %.2f times the louder's own corner; %.0f rpm at the least, %.0f at the end; its volume there in "
                "%.2f s\n", build.c_str(), older ? " on the older exhaust" : "", field.c_str(), value, r.corner, r.least, r.end, r.took);
    return r;
}
}

// The bore to the field's largest in one write (82.5 to 250 mm on first): the cylinders were nine times the size in 80 ms,
// the throttle and the plenum half a second later: the engine starved and stood in 0.3 s (S1, 24 Dec,
// docs/handoffs/s1-large-size.md). A bore of 170 mm did not stop it, and ticked
namespace
{
struct LargestRow
{
    const char* build;
    bool older;
    double bore;
    double bound;   // (some 1.5 times the worst of twenty with the mend; before it 4.0, 3.4, 110 and 2.7, all but
                    // the third stalled, and it at some moments)
};
void typedToLargest(const LargestRow& row)
{
    const Typed r = typedWarm(row.build, row.older, "engine.bore", row.bore, 0.0);
    INFO(row.build << (row.older ? ", older" : "") << ", " << row.bore);
    CHECK(r.end > 600.0);
    CHECK(r.least > 350.0);
    CHECK(r.corner < row.bound);
    CHECK(r.offLaw < 1.0e-3);
}
}

TEST_CASE("geometry in place: a bore typed to the field's largest keeps the engine running, and does not tick", "[core][geometry]")
{
    typedToLargest({"first", false, 0.25, 1.7});
}

TEST_CASE("geometry in place: a bore typed to the field's largest: the older exhaust, 170 mm and the roadster", "[core][geometry][nightly]")
{
    typedToLargest({"first", true, 0.25, 2.9});
    typedToLargest({"first", true, 0.17, 3.2});
    typedToLargest({kRoadster, false, 0.25, 1.65});
}

// A plenum the engine derives grows with its size, and its gas is taken again at each step of the way at the pressure it
// stands at (sim/engine.fm, intk.mPlenum): the mass left as it was, the new volume spreads it and the manifold falls ahead
// of the engine's own draw. It does no harm that is heard (at most 0.011 of an atmosphere over the whole way), so no other
// case misses the line (VER3, 31 Dec). Here the first tenth of a second, before the two engines part: the plenum 3.9 %
// larger, the manifold against the same engine's left alone. Read at twenty moments: 0.990 to 0.995; the line out,
// 0.968 to 0.981
TEST_CASE("geometry in place: a plenum growing with its engine keeps the pressure it stands at", "[core][geometry]")
{
    for (const char* build : {"first", kRoadster})
    {
        double p[2] = {}, grown = 1.0;
        for (int write = 0; write < 2; ++write)
        {
            Bench b(build);
            b.start(2.0);
            const double was = b.field("intk.vPlenum");
            std::string error;
            if (write == 1)
                REQUIRE(b.player().setSpec("engine.bore", 1.5 * b.field("spec.engine.bore"), error));
            b.play(10.0 * Bench::kBlock / Bench::kRate);
            p[write] = b.field("intk.pPlenum");
            grown = b.field("intk.vPlenum") / was;
        }
        std::printf("%s: a tenth of a second into its size's way the plenum %.3f times its own, the manifold %.4f of the engine's "
                    "left alone\n", build, grown, p[1] / p[0]);
        INFO(build);
        CHECK(grown > 1.02);
        CHECK(p[1] > 0.985 * p[0]);
    }
}

// An engine that states its plenum (two shipped ones do) keeps it, and the gas in it, while its size moves: counted twice a
// step, on air without the charge's heating, the warm big block's idle manifold rose to some 90 times the air's. Its own
// at a smaller bore stands at 0.83 (it draws less)
TEST_CASE("geometry in place: a stated plenum keeps its air while the size moves", "[core][geometry]")
{
    Bench b("archetypes/big-block-74-pushrod-v8");
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        REQUIRE(b.player().instance().write(b.player().schema(), h.path, h.value, error));
    b.start(1.5);
    b.play(2.0);
    const double was = b.field("spec.engine.bore"), stated = b.field("spec.intake.plenumVolume");
    REQUIRE(stated > 0.0);
    double most = 0.0;
    for (const double factor : {0.8615, 1.0, 0.8615})
    {
        REQUIRE(b.player().setSpec("engine.bore", factor * was, error));
        b.play(1.5, [&] {
            most = std::max(most, b.field("intk.pPlenum") / b.field("spec.env.pressure"));
            CHECK(b.field("intk.vPlenum") == stated);
        });
    }
    std::printf("the big block's bore to 93 mm, back, and again: its idle's manifold at most %.2f of the air's\n", most);
    CHECK(most < 1.0);
    CHECK(b.tel("engine.state") == 2.0);
}

// Every size a build may state, one at a time on first.json, its bore then typed +30 % and back, twice: the size stays as
// stated wherever it is in use, the manifold as it was, and nothing ticks. (The stated plenum counted twice a step read
// 24.7 times its own idle's corner here, its manifold at 2.87 of the air's: the lead's question, 31 Dec)
TEST_CASE("geometry in place: each size a build states stays as stated while its bore moves", "[core][geometry][nightly]")
{
    struct Stated
    {
        const char* field;
        double value;
        const char* used;       // where the engine keeps it in use
    };
    for (const Stated& f : {Stated{"intake.plenumVolume", 0.00297, "intk.vPlenum"}, Stated{"intake.throttleArea", 0.00197, "intk.aThrottle"},
                            Stated{"intake.runnerLength", 0.3717, "intk.run[0].len"}, Stated{"intake.runnerBore", 0.0333, "intk.run[0].diam"},
                            Stated{"intake.boxVolume", 0.0091, "intk.box.vol"}, Stated{"intake.snorkelLength", 0.4171, "intk.box.neckLen"},
                            Stated{"engine.rodLength", 0.14371, "mm.sc.l"}, Stated{"engine.flywheelInertia", 0.17131, "jFly"},
                            Stated{"exhaust.primD", 0.03713, "exh.b.net.d[0].diam"}, Stated{"exhaust.primLen", 0.6137, "exh.b.gs.primLen[0]"},
                            Stated{"exhaust.colD", 0.05237, "exh.b.net.d[32].diam"}, Stated{"exhaust.mainD", 0.05713, "exh.b.net.d[48].diam"},
                            Stated{"valve.dIn", 0.03371, "vt.lab.head.dIn"}, Stated{"valve.dEx", 0.02871, "vt.lab.head.dEx"}})
    {
        INFO(f.field << " " << f.value);
        Bench b("first");
        std::string error;
        REQUIRE(b.player().setSpec(f.field, f.value, error));
        b.start(1.5);
        b.play(3.0);
        CHECK(std::fabs(b.field(f.used) - f.value) < 1.0e-5 * f.value);
        const double was = b.field("spec.engine.bore");
        const auto manifold = [&] { return b.field("intk.pPlenum") / b.field("spec.env.pressure"); };
        std::vector<float> alone[2], moved[2];
        double before = 0.0, most = 0.0;
        int off = 0;
        const auto kept = [&](std::vector<float>* x) {
            x[0].insert(x[0].end(), b.left().begin(), b.left().end());
            x[1].insert(x[1].end(), b.right().begin(), b.right().end());
        };
        b.play(3.0, [&] { kept(alone); before = std::max(before, manifold()); });
        for (const double factor : {1.3, 1.0, 1.3, 1.0})
        {
            REQUIRE(b.player().setSpec("engine.bore", factor * was, error));
            b.play(2.5, [&] {
                kept(moved);
                most = std::max(most, manifold());
                off += std::fabs(b.field(f.used) - f.value) > 1.0e-5 * f.value ? 1 : 0;
            });
        }
        const double corner = sharpest(moved) / sharpest(alone);
        std::printf("%-24s stated: %.2f times its own idle's corner; the manifold at most %.2f for %.2f\n", f.field, corner, most, before);
        CHECK(off == 0);
        CHECK(most < 1.4 * before);
        CHECK(corner < 3.3);        // (the most, a stated primary's bore, 2.16)
    }
}

// Its pace: 1 a second in the volume's logarithm, never under 0.1 s
TEST_CASE("geometry in place: a typed size's volume arrives by its rate", "[core][geometry]")
{
    for (const double by : {1.02, 1.12, 1.30})
    {
        const Typed r = typedWarm("first", false, "engine.bore", 0.0825 * by, 0.0, 1.5);
        const double law = std::max(2.0 * std::log(by), 0.1);
        INFO("the bore x" << by << ": the law " << law << " s, took " << r.took);
        CHECK(std::fabs(r.took - law) < 2.0 * double(Bench::kBlock) / Bench::kRate);
        CHECK(r.offLaw < 1.0e-3);
    }
}

// The volume and the bore over the stroke have one length, the larger change's. A listed engine's bore over stroke moves alone
TEST_CASE("geometry in place: a bore over stroke typed alone arrives by its own change", "[core][geometry]")
{
    Bench b("combo/small-four");
    b.start(1.5);
    b.play(1.0);
    std::string error;
    const double was = b.field("smBs");
    REQUIRE(b.player().setSpec("engine.boreStroke", 0.6 * was, error));
    double t = 0.0, took = 0.0;
    b.play(1.5, [&] {
        t += double(Bench::kBlock) / Bench::kRate;
        if (took == 0.0 && b.field("fBs.s") > 1.0e29)
            took = t;
    });
    const double law = std::fabs(std::log(0.6));
    INFO("took " << took << " s, the law " << law);
    CHECK(std::fabs(took - law) < 2.0 * double(Bench::kBlock) / Bench::kRate);
    CHECK(b.tel("engine.state") == 2.0);
}

namespace
{
// Five streams (0 the engine as it comes) by four moments of the idle (16 blocks apart): it goes on running at every one, its corner under 1.5 times the
// worst of the twenty measured with the mend (S1, 30 Dec)
void atEveryMoment(const char* build, bool older, const char* field, double value, double worst)
{
    std::vector<double> corners;
    for (int seed = 0; seed < 5; ++seed)
        for (int m = 0; m < 4; ++m)
        {
            const Typed r = typedWarm(build, older, field, value, 16.0 * m * double(Bench::kBlock) / Bench::kRate, 4.0, seed);
            INFO(build << (older ? ", older" : "") << ", " << field << " " << value << ", seed " << seed << ", moment " << m);
            CHECK(r.end > 450.0);
            CHECK(r.corner < 1.5 * worst);
            corners.push_back(r.corner);
        }
    std::printf("as it comes: %.2f %.2f %.2f %.2f; ", corners[0], corners[1], corners[2], corners[3]);
    std::sort(corners.begin(), corners.end());
    std::printf("%s%s, %s typed to %g, five streams by four moments: the third worst %.2f, the worst %.2f\n", build, older ? ", older" : "",
                field, value, corners[17], corners[19]);
}
}

// (a case a row, some four to eight minutes each. Before the mend: stalled, stalled, ticking to 5.3 and 110, stalled (the
// default V8 at 20 l); the hot vee not measured; the stroke and the small four well then, too)
TEST_CASE("geometry in place: any moment: first's bore typed to 250 mm", "[core][geometry][nightly]")
{
    atEveryMoment("first", false, "engine.bore", 0.25, 1.14);
}
TEST_CASE("geometry in place: any moment: first's bore typed to 250 mm on the older exhaust", "[core][geometry][nightly]")
{
    atEveryMoment("first", true, "engine.bore", 0.25, 1.94);
}
TEST_CASE("geometry in place: any moment: first's bore typed to 170 mm", "[core][geometry][nightly]")
{
    atEveryMoment("first", false, "engine.bore", 0.17, 1.31);
}
TEST_CASE("geometry in place: any moment: first's bore typed to 170 mm on the older exhaust", "[core][geometry][nightly]")
{
    atEveryMoment("first", true, "engine.bore", 0.17, 2.19);
}
TEST_CASE("geometry in place: any moment: the hot vee's bore typed to 250 mm", "[core][geometry][nightly]")
{
    atEveryMoment("archetypes/twin-turbo-hot-vee-v8-40", false, "engine.bore", 0.25, 2.03);
}
TEST_CASE("geometry in place: any moment: the default V8 typed to 20 litres", "[core][geometry][nightly]")
{
    atEveryMoment("default", false, "engine.displacement", 0.02, 2.06);
}
TEST_CASE("geometry in place: any moment: the small four typed to 20 litres", "[core][geometry][nightly]")
{
    atEveryMoment("combo/small-four", false, "engine.displacement", 0.02, 2.63);
}
TEST_CASE("geometry in place: any moment: first's stroke typed to 250 mm", "[core][geometry][nightly]")
{
    atEveryMoment("first", false, "engine.stroke", 0.25, 1.09);
}

// What a moving size costs, without a clock: every cam solved and every table built again is the landing's alone. Made at
// each control step, 3000 a second, a block took five times as long as it lasts for as long as the size moved, two
// seconds to the largest (VER3, 31 Dec): the live engine fell behind and no test here, rendering offline, saw it. A mark is left in a
// lift step's cam, which first.json does not use and a whole build writes over: the blocks that lose it are counted
TEST_CASE("geometry in place: a size on its way builds no cam table again until it lands", "[core][geometry]")
{
    Bench b("first");
    b.start(1.5);
    b.play(1.0);
    const char* const mark = "vt.lab.cam[7].rise1";
    REQUIRE(b.field("vt.lab.liftOn") == 0.0);
    std::string error;
    const double was = b.field("spec.engine.bore");
    const auto wholes = [&](double seconds) {
        int n = 0;
        b.write(mark, 12345.0);
        b.play(seconds, [&] {
            if (b.field(mark) != 12345.0)
            {
                ++n;
                b.write(mark, 12345.0);
            }
        });
        return n;
    };
    CHECK(wholes(0.5) == 0);
    for (const double factor : {1.3, 1.0, 3.03})
    {
        REQUIRE(b.player().setSpec("engine.bore", std::min(factor * was, 0.25), error));
        const int n = wholes(3.0);
        std::printf("first's bore typed to %.2f times its own: every cam table built in %d of 281 blocks\n", factor, n);
        CHECK(n >= 1);          // (at the landing: a fresh start's to the bit)
        CHECK(n <= 2);
    }
    // out, and back to the bore it had before it landed: made whole all the same
    REQUIRE(b.player().setSpec("engine.bore", 1.3 * was, error));
    b.play(0.05);
    REQUIRE(b.player().setSpec("engine.bore", 1.2 * was, error));
    CHECK(wholes(3.0) >= 1);
}

namespace
{
// One write of a size, first.json's bore +30 %, and with it, in the same moment, `path` to `to` (a build taken in place
// writes all of them at once): in how many of `seconds`' blocks every cam table was built. Without the bore: what the
// other write costs by itself
int wholesBeside(const std::string& path, double to, bool bore, double seconds)
{
    Bench b("first");
    b.start(1.0);
    b.play(0.2);
    const char* const mark = "vt.lab.cam[7].rise1";
    std::string error;
    int n = 0;
    b.write(mark, 12345.0);
    if (bore)
        REQUIRE(b.player().setSpec("engine.bore", 1.3 * b.field("spec.engine.bore"), error));
    INFO(path);
    REQUIRE(b.player().setSpec(path, to, error));
    b.play(seconds, [&] {
        if (b.field(mark) != 12345.0)
        {
            ++n;
            b.write(mark, 12345.0);
        }
    });
    return n;
}

// Every number and switch of a build but the tables, a share of them: 15 % of its range on, or the next choice
void besideEvery(std::size_t from, std::size_t of)
{
    std::vector<tee::EnginePlayer::SpecField> fields;
    std::vector<double> to;
    {
        Bench b("first");
        fields = b.player().specFields();
        for (std::size_t k = 0; k < fields.size(); ++k)
        {
            const auto& f = fields[k];
            const double was = b.player().spec(k);
            const double step = f.node->type.rfind("int", 0) == 0 ? 1.0 : 0.15 * (f.maximum - f.minimum);
            const bool sw = f.node->type.rfind("bool", 0) == 0;
            to.push_back(sw ? 1.0 - was : (!f.hasRange ? was : (was + step <= f.maximum ? was + step : was - step)));
        }
    }
    int written = 0, most = 0;
    for (std::size_t k = from; k < fields.size(); k += of)
    {
        const auto& f = fields[k];
        const bool sw = f.node->type.rfind("bool", 0) == 0;
        if ((!sw && !f.hasRange) || f.path == "engine.bore")
            continue;
        ++written;
        const int n = wholesBeside(f.path, to[k], true, 0.7);
        most = std::max(most, n);
        // (a cam's own write builds its tables, too, some of them again and again on its way: counted by itself)
        if (n > 2)
        {
            const int own = wholesBeside(f.path, to[k], false, 0.7);
            INFO(f.path << " to " << to[k] << ": beside the bore " << n << ", by itself " << own);
            CHECK(n <= own + 2);
        }
    }
    std::printf("%d fields each written beside a bore: every cam table built in at most %d blocks\n", written, most);
    CHECK(written > 200);
}
}

// What a build taken in place writes beside a size: the cam dial (its glide calls for the events 3000 times a second,
// too, and each built all of it again: 36 to 47 blocks; VER3, 31 Dec), another size, a pipe, a lift
TEST_CASE("geometry in place: a size written with another field builds the cam tables where it lands alone", "[core][geometry]")
{
    struct Row
    {
        const char* path;
        double to;
    };
    for (const Row& row :
         {Row{"valve.cam", 0.95}, Row{"engine.stroke", 0.1}, Row{"engine.rodLength", 0.16}, Row{"engine.compression", 11.0},
          Row{"valve.inLift", 0.0115}, Row{"exhaust.primLen", 0.9}, Row{"intake.runnerLength", 0.45}})
    {
        const int n = wholesBeside(row.path, row.to, true, 1.0);
        const int own = n > 2 ? wholesBeside(row.path, row.to, false, 1.0) : 0;
        std::printf("a bore and %s: every cam table built in %d blocks\n", row.path, n);
        INFO(row.path << ", by itself (read where it is over 2 with the bore) " << own);
        CHECK(n >= 1);
        CHECK(n <= own + 2);
    }
}

TEST_CASE("geometry in place: a size written with any field of a build, the even ones", "[core][geometry][nightly]")
{
    besideEvery(0, 2);
}

TEST_CASE("geometry in place: a size written with any field of a build, the odd ones", "[core][geometry][nightly]")
{
    besideEvery(1, 2);
}
