// tests/ui/build/LobeFreeTests.cpp: the valves the simulator moves without a cam, as VALVES draws them and as it runs them
// (package IE-C): trainOf (ui/views/valves/ValvesModel.cpp) against sim/valvetrain/lab.fm's own requests, compiled and called.
//
//   ui.build.lobe.free   the second exhaust event (a compression brake's lobe) and the two free valves: where each leaves the
//                        seat and lands, and its lift through the event, the same in both, over the fields' ranges;
//                        and with two stages a free valve the same on both
#include "build/BuildKit.h"

#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesModel.h"

#include "tee/Instance.h"
#include "tee/Program.h"
#include "tee/Schema.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace
{
    namespace vv = tee::ui::valves;

    BUILD_TEST(lobeFreeTest, "build.lobe.free")
    {
        tee::Program& prog = rig.sim->program();
        std::string error;
        const auto labSchema = tee::Schema::of(prog.fminus(), "ValveLab", error);
        const auto specSchema = tee::Schema::of(prog.fminus(), "ValveSpec", error);
        const auto camSchema = tee::Schema::of(prog.fminus(), "CamShape", error);
        const auto* labModule = prog.fminus().module("ValveLab");
        const auto* specModule = prog.fminus().module("ValveSpec");
        auto* apply = prog.function<void(void*, void*, int)>("ValveLab::apply", error);
        auto* build = prog.function<void(void*)>("CamShape::build", error);
        auto* lift01 = prog.function<float(void*, float)>("CamShape::lift01", error);
        CHECK_MSG(labSchema && specSchema && camSchema && labModule && specModule && apply && build && lift01, error);
        if (!labSchema || !specSchema || !camSchema || !labModule || !specModule || !apply || !build || !lift01)
            return 0;

        struct Case
        {
            double open, dur, lift, flank;   // degrees of the cycle, degrees, m, degrees
        };
        // the defaults; the second event's shortest and longest; a flank shorter than 0.4 of the event; an event no longer than
        // its flanks, which is run at the flanks' length and a degree; one with a dwell
        for (const Case& m : { Case{ 680, 60, 0.002, 40 }, Case{ 680, 20, 0.002, 40 }, Case{ 640, 200, 0.004, 25 }, Case{ 680, 60, 0.002, 10 },
                               Case{ 300, 120, 0.010, 60 }, Case{ 350, 180, 0.0099, 40 } })
        {
            // the simulator's requests, from its own Spec
            tee::Instance lab(*labModule), spec(*specModule);
            tee::ui::MemoryDoc doc(tee::ui::valvesDemoFields());
            const double close = std::fmod(m.open + m.dur, 720.0);
            for (const auto& [name, value] : std::vector<std::pair<std::string, double>>{
                     { "auxOn", 1 }, { "auxOpen", m.open }, { "auxDur", m.dur }, { "auxLift", m.lift }, { "freeFlank", m.flank }, { "stages", 1 },
                     { "inKind", 1 }, { "freeInOpen", m.open }, { "freeInClose", close }, { "inLift", m.lift },
                     { "exKind", 1 }, { "freeExOpen", m.open }, { "freeExClose", close }, { "exLift", m.lift } })
            {
                CHECK_MSG(spec.write(*specSchema, name, value, error), error);
                doc.set(doc.find("valve." + name), value);
                CHECK_MSG(doc.get(doc.find("valve." + name)) == value, name);   // (in the field's range)
            }
            apply(lab.data(), spec.data(), 0);
            const vv::Train t = vv::trainOf(doc);
            for (const auto& [which, drawn] : { std::pair<int, const vv::Lobe*>{ 0, &t.in }, { 1, &t.inB }, { 2, &t.ex }, { 3, &t.exB }, { 4, &t.aux } })
            {
                const std::string at = "cam[" + std::to_string(which) + "]", what = (which == 0 ? "free intake" : which == 1 ? "free intake, stage B" : which == 2 ? "free exhaust" : which == 3 ? "free exhaust, stage B" : "second event")
                                     + std::string(", ") + std::to_string(m.dur) + " deg, " + std::to_string(m.lift * 1e3) + " mm, flanks " + std::to_string(m.flank);
                tee::Schema::Handle first;
                CHECK_MSG(labSchema->find(at + ".kind", first, error), error);
                tee::Schema::Handle kind;
                CHECK_MSG(camSchema->find("kind", kind, error), error);
                void* cam = static_cast<unsigned char*>(lab.data()) + (first.offset - kind.offset);
                build(cam);
                double span = 0.0, centre = 0.0, isFree = 0.0;
                CHECK_MSG(lab.read(*labSchema, at + ".span", span, error) && lab.read(*labSchema, at + ".centre", centre, error)
                              && lab.read(*labSchema, at + ".kind", isFree, error), error);
                CHECK_MSG(isFree == 1.0, what);
                CHECK_MSG(drawn->known(), what);
                CHECK_MSG(std::fabs(drawn->span - span) < 0.01, what + ": an event of " + std::to_string(drawn->span) + " drawn, " + std::to_string(span) + " run");
                double worst = 0.0, off = 0.0;
                for (double s = 0.25; s < span; s += 0.25)
                {
                    const double d = std::fabs(drawn->liftAt(centre - 0.5 * span + s) - m.lift * static_cast<double>(lift01(cam, static_cast<float>(s))));
                    if (d > worst)
                    {
                        worst = d;
                        off = s;
                    }
                }
                CHECK_MSG(worst < 5e-6, what + ": the drawn lift is " + std::to_string(worst * 1e3) + " mm off the one run, " + std::to_string(off) + " deg in");
            }
        }
        return 0;
    }
}
