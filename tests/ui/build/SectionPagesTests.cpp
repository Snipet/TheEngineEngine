// tests/ui/build/SectionPagesTests.cpp: build.outline.valves and build.outline.listen: every page VALVES and LISTEN have of
// their own, said by path: its sections in their order, their fields, its notes and what it leaves out. From insp1-sections
// on a page's outline and its text are made from one description, so holding one to the other says nothing of what the
// description itself loses or changes about (the lead's break: VALVES' two cams exchanged on its first page).
#include "build/BuildKit.h"
#include "build/PagesSaid.h"

#include "app/Placeholders.h"
#include "views/listen/ListenWorkspace.h"
#include "views/valves/ValvesWorkspace.h"

#include <initializer_list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using tee::test::build::Rig;

    // Which stage of the cams runs, and nothing else.
    struct StageTelemetry final : tee::TelemetrySource
    {
        double stage = 0.0;
        int findValue(std::string_view name) const override { return name == "valve.stage" ? 0 : -1; }
        double value(int) const override { return stage; }
        float outputPeak() const override { return 0.0f; }
    };

    // A workspace over the rig's document, with its own telemetry.
    struct Alone
    {
        StageTelemetry telemetry;
        tee::ui::NoScope scope;
        tee::ui::NoDyno dyno;
        tee::ui::Selection selection;
        tee::AppServices app;
        tee::ui::WorkspaceContext context;
        std::unique_ptr<tee::ui::Workspace> workspace;

        Alone(Rig& rig, tee::ui::WorkspaceFactory make)
            : context{ *rig.doc, telemetry, scope, dyno, rig.units, selection, app }, workspace(make(context))
        {
        }
    };

    using Lines = std::vector<std::string>;

    // Fails under: two sections of a page exchanged; a field, a note or an absent line lost; the running stage not first.
    BUILD_TEST(outlineValvesTest, "build.outline.valves")
    {
        Alone valves(rig, tee::ui::makeValvesWorkspace);
        const auto set = [&](std::initializer_list<std::pair<const char*, double>> values) {
            for (const auto& [path, v] : values)
            {
                const int i = rig.doc->find(path);
                CHECK_MSG(i >= 0, path);
                if (i >= 0)
                    rig.doc->set(i, v);
            }
        };
        int pages = 0;
        const auto holds = [&](const char* state, const char* selected, const Lines& want) {
            valves.selection.select(selected);
            valves.context.live.reset();
            const std::string why = tee::test::build::partsAt(
                tee::test::build::pageSaid(*rig.doc, valves.workspace->inspectorOutline(), "valve."), want);
            CHECK_MSG(why.empty(), std::string(state) + " / " + selected + ": " + why);
            ++pages;
        };
        const std::string in = "INTAKE CAM: inKind inDurSeat inDur1mm inLift inCentre inFat", ex = "EXHAUST CAM: exKind exDurSeat exDur1mm exLift exCentre exFat";
        const std::string inB = "INTAKE, STAGE B: inDurSeatB inDur1mmB inLiftB inCentreB", exB = "EXHAUST, STAGE B: exDurSeatB exDur1mmB exLiftB exCentreB";
        const std::string timing = "VARIABLE TIMING: inPhaseRange exPhaseRange phaseRate", lift = "LIFT CONTROL: liftControl liftMin liftThrottle";
        const std::string stages = "TWO STAGES: stages stageSpeed stageHyst", head = "HEAD: valves dIn dEx portIn portEx";
        const std::string springs = "SPRINGS: train springRate springPreload valveMass", deac = "DEACTIVATION: deacMask deacLow deacHigh deacLoad";
        const std::string bench = "'THE BENCH IS FROM THESE AND THE BORE'";

        set({ { "engine.custom", 0.0 }, { "engine.layout", 0.0 }, { "valve.model", 1.0 }, { "valve.stages", 0.0 }, { "valve.inKind", 0.0 }, { "valve.exKind", 0.0 } });
        holds("the lab", "", {});                // (the frame's generated pages)
        holds("the lab", "valve.intake", { in, inB, timing });
        holds("the lab", "valve.exhaust", { ex, exB, timing });
        holds("the lab", "valve.timing", { "MODEL: model", in, ex });
        holds("the lab", "valve.head", { bench, head });
        holds("the lab", "valve.phasers", { timing, stages, lift });
        holds("the lab", "valve.springs", { springs, deac });

        // two stages: the one that runs first
        set({ { "valve.stages", 1.0 } });
        holds("two stages, A running", "valve.intake", { in, inB, timing });
        valves.telemetry.stage = 1.0;
        holds("two stages, B running", "valve.intake", { inB, in, timing });
        holds("two stages, B running", "valve.exhaust", { exB, ex, timing });
        valves.telemetry.stage = 0.0;
        set({ { "valve.stages", 0.0 } });

        // free valves: their events in the lobe's place, what became of the lobe in words, and its rows absent
        const std::string freeIn = "FREE INTAKE: inKind freeInOpen freeInClose freeFlank inLift =words";
        const std::string inGone = "absent: inDurSeat inDur1mm inCentre inFat inDurSeatB inDur1mmB inLiftB inCentreB";
        set({ { "valve.inKind", 1.0 } });
        holds("the intake free", "valve.intake", { freeIn, timing, inGone });
        holds("the intake free", "valve.exhaust", { ex, exB, timing, inGone });
        holds("the intake free", "valve.timing", { "MODEL: model", freeIn, ex, inGone });
        set({ { "valve.exKind", 1.0 } });
        const std::string bothGone = "absent: inDurSeat inDur1mm inCentre inFat exDurSeat exDur1mm exCentre exFat inDurSeatB inDur1mmB inLiftB inCentreB"
                                     " exDurSeatB exDur1mmB exLiftB exCentreB stages stageSpeed stageHyst";
        holds("both free", "valve.timing", { "MODEL: model", freeIn, "FREE EXHAUST: exKind freeExOpen freeExClose exLift =words", bothGone });
        holds("both free", "valve.phasers", { timing, "TWO STAGES: =words", lift, bothGone });
        set({ { "valve.inKind", 0.0 }, { "valve.exKind", 0.0 } });

        // the Reference model: the dial, and the note that the lab is off; a rotary under the lab: the dial times its ports
        const std::string off = "'THE LAB IS OFF: THESE TAKE EFFECT WITH THE LAB MODEL'";
        set({ { "valve.model", 0.0 } });
        holds("the reference", "valve.intake", { off, in, inB, timing });
        holds("the reference", "valve.exhaust", { off, ex, exB, timing });
        holds("the reference", "valve.timing", { off, "MODEL: model cam", in, ex });
        holds("the reference", "valve.head", { bench, head, "'THE LAB IS OFF: THE REFERENCE MODEL SIZES ITS VALVES FROM THE BORE; THESE TAKE EFFECT WITH THE LAB MODEL'" });
        holds("the reference", "valve.phasers", { off, timing, stages, lift });
        holds("the reference", "valve.springs", { off, springs, deac });
        set({ { "valve.model", 1.0 }, { "engine.layout", 16.0 } });
        holds("a rotary", "valve.timing", { "MODEL: model cam", "'ON A ROTARY THE CAM DIAL TIMES THE PORTS'", in, ex });

        // a two-stroke: its ports, whatever is selected
        set({ { "engine.layout", 0.0 }, { "engine.custom", 1.0 }, { "engine.cycle", 1.0 } });
        const auto ts = [](std::string title, std::initializer_list<const char*> fields) {
            for (const char* f : fields)
                title += std::string(" engine.ts") + f;
            return title;
        };
        const std::string ports = ts("PORTS:", { "ExhaustDur", "ExhaustWidth", "ExhaustRadius", "TransferDur", "TransferWidth", "TransferRadius", "PortCd" });
        const std::string valve = ts("POWER VALVE:", { "ValveDur", "ValveFrom", "ValveTo" });
        const std::string crankcase = ts("CRANKCASE:", { "CrankcaseRatio", "InletKind", "InletArea", "ReedFull", "ReedHz", "ReedDamping", "DiscOpen", "DiscDur",
                                                         "PistonDur", "CarbArea" });
        const std::string scavenging = ts("SCAVENGING:", { "Mixing", "ShortCircuit" });
        for (const char* selected : { "", "valve.intake", "valve.timing" })
            holds("a two-stroke", selected, { "'A TWO-STROKE: PORTS IN PLACE OF VALVES'", ports, valve, crankcase, scavenging });
        holds("a two-stroke", "valve.ports", { ports, valve });
        holds("a two-stroke", "valve.powervalve", { valve, ports });
        holds("a two-stroke", "valve.crankcase", { crankcase });
        holds("a two-stroke", "valve.scavenging", { scavenging });
        std::printf("  %d pages of VALVES said by path\n", pages);
        return 0;
    }

    // Fails under: a section of LISTEN's page lost or moved, under either model.
    BUILD_TEST(outlineListenTest, "build.outline.listen")
    {
        Alone listen(rig, tee::ui::makeListenWorkspace);
        const int model = rig.doc->find("sound.model");
        CHECK(model >= 0);
        if (model < 0)
            return 0;
        const std::string room = "ROOM: room windows", levels = "LEVELS: level intake mechanical", more = "MORE: autoLevel";
        const std::pair<double, Lines> pages[] = {
            { 0.0, { "HEARD FROM: model view distance", room, levels,
                     "PLACES MODE ONLY: camera place ground enginePlace listenerX listenerY listenerZ facing", more } },
            { 1.0, { "HEARD FROM: model camera distance", "PLACE: place ground enginePlace",
                     "THE FREE LISTENER: listenerX listenerY listenerZ facing", room, levels, "REFERENCE MODE ONLY: view", more } },
        };
        for (const auto& [value, want] : pages)
        {
            rig.doc->set(model, value);
            const std::string why = tee::test::build::partsAt(
                tee::test::build::pageSaid(*rig.doc, listen.workspace->inspectorOutline(), "sound."), want);
            CHECK_MSG(why.empty(), "sound.model " + std::to_string(value) + ": " + why);
        }
        return 0;
    }
}
