// ui/views/valves/ValvesModel.h: what the VALVES stage knows of the valvetrain, read from the build by path.
//
// The fields are package E's lab (sim/valvetrain/lab-spec.fm, appended to spec.valve), each with the demo's name as
// its fallback where the demo has one; the reference's single CAM dial (spec.valve.cam) when the build has nothing
// else. Telemetry names E will add (tel.valve, its handoff's step d) are guesses kept in one place: absent, they read
// as NaN and draw a dash.
//
// The lift curves drawn for editing are made by the same generator the simulator uses (sim/valvetrain/cam.fm: a sine
// to a power p from the fatness, its ends eased by a ramp k solved so the 1 mm duration comes out as asked), so the
// curve under a handle is the curve the engine runs. The flow bench is bench.fm's: the head's effective area
// (area.fm) through an orifice at 28 inches of water. Angles are the cycle's: 0 the firing top, 360 the overlap's top.
#pragma once

#include "views/engine/EngineModel.h"

#include <array>
#include <string>
#include <vector>

namespace tee::ui::valves
{
    using engine::FieldPath;
    using engine::kNaN;
    using engine::kPi;

    enum class VF : int
    {
        model, cam, valves, dIn, dEx, portIn, portEx,
        inKind, inDurSeat, inDur1mm, inLift, inCentre, inFat,
        exKind, exDurSeat, exDur1mm, exLift, exCentre, exFat,
        inPhaseRange, exPhaseRange, phaseRate,
        stages, inDurSeatB, inDur1mmB, inLiftB, inCentreB, exDurSeatB, exDur1mmB, exLiftB, exCentreB, stageSpeed, stageHyst,
        liftControl, liftMin, liftThrottle,
        deacMask, deacLow, deacHigh, deacLoad,
        train, springRate, springPreload, valveMass,
        freeInOpen, freeInClose, freeExOpen, freeExClose, freeFlank, auxOn, auxOpen, auxDur, auxLift,
        count
    };
    inline constexpr FieldPath kValveFields[] = {
        { "valve.model", "" },
        { "valve.cam", "" },                         // the reference's dial (spec/valve.fm)
        { "valve.valves", "" },
        { "valve.dIn", "" },
        { "valve.dEx", "" },
        { "valve.portIn", "" },
        { "valve.portEx", "" },
        { "valve.inKind", "" },
        { "valve.inDurSeat", "valve.intakeDuration" },
        { "valve.inDur1mm", "" },
        { "valve.inLift", "valve.intakeLift" },
        { "valve.inCentre", "valve.intakeCentre" },
        { "valve.inFat", "" },
        { "valve.exKind", "" },
        { "valve.exDurSeat", "valve.exhaustDuration" },
        { "valve.exDur1mm", "" },
        { "valve.exLift", "valve.exhaustLift" },
        { "valve.exCentre", "valve.exhaustCentre" },
        { "valve.exFat", "" },
        { "valve.inPhaseRange", "" },
        { "valve.exPhaseRange", "" },
        { "valve.phaseRate", "" },
        { "valve.stages", "" },
        { "valve.inDurSeatB", "" },
        { "valve.inDur1mmB", "" },
        { "valve.inLiftB", "" },
        { "valve.inCentreB", "" },
        { "valve.exDurSeatB", "" },
        { "valve.exDur1mmB", "" },
        { "valve.exLiftB", "" },
        { "valve.exCentreB", "" },
        { "valve.stageSpeed", "" },
        { "valve.stageHyst", "" },
        { "valve.liftControl", "" },
        { "valve.liftMin", "" },
        { "valve.liftThrottle", "" },
        { "valve.deacMask", "" },
        { "valve.deacLow", "" },
        { "valve.deacHigh", "" },
        { "valve.deacLoad", "" },
        { "valve.train", "" },
        { "valve.springRate", "" },
        { "valve.springPreload", "" },
        { "valve.valveMass", "" },
        { "valve.freeInOpen", "" },                  // a free valve's events: the cycle's degrees
        { "valve.freeInClose", "" },
        { "valve.freeExOpen", "" },
        { "valve.freeExClose", "" },
        { "valve.freeFlank", "" },
        { "valve.auxOn", "" },                       // the second exhaust event (a compression brake's lobe)
        { "valve.auxOpen", "" },
        { "valve.auxDur", "" },
        { "valve.auxLift", "" },
    };
    static_assert(std::size(kValveFields) == static_cast<std::size_t>(VF::count));
    inline const FieldPath& path(VF f) { return kValveFields[static_cast<int>(f)]; }
    double fieldValue(const FieldDoc& doc, VF f);

    // Telemetry (E's tel.valve, sim/spec/telemetry.fm) and the Scope's lifts.
    inline constexpr const char* kTelInPhase = "valve.inPhase";       // crank degrees from parked, the intake phaser's now
    inline constexpr const char* kTelExPhase = "valve.exPhase";
    inline constexpr const char* kTelInTarget = "valve.inPhaseTarget";   // and where it is asked to go
    inline constexpr const char* kTelExTarget = "valve.exPhaseTarget";
    inline constexpr const char* kTelStage = "valve.stage";           // 0 stage A, 1 stage B
    // Why the cams are not where asked (N1's tel.valve.waiting, a bit each), and the coolant the stage waits for
    // (tel.valve.waitTemp, K; 0 when not waiting): the simulator's own gates, read, not mirrored here.
    // The intake port's pressure over the exhaust port's across the overlap, all cylinders, smoothed (N1's, Pa): above 0
    // the overlap scavenges, below it the exhaust back-fills the intake; 0 when there is no reading (valve.model 0).
    inline constexpr const char* kTelDpOverlap = "valve.dpOverlap";
    inline constexpr const char* kTelWaiting = "valve.waiting";
    inline constexpr const char* kTelWaitTemp = "valve.waitTemp";
    inline constexpr const char* kTelCoolant = "engine.coolant";          // K
    inline constexpr const char* kTelOilTemp = "engine.oilTemperature";   // K
    enum WaitBits : int
    {
        kWaitInParked = 1,      // the intake phaser parked: no oil pressure
        kWaitExParked = 2,      // the exhaust phaser parked
        kWaitSlowed = 4,        // the phasers slowed by cold oil
        kWaitCoolant = 8,       // the cam stage waiting for the coolant
        kWaitOilPressure = 16,  // the cam stage waiting for oil pressure
    };
    // The words VALVES and ENGINE both say from them ("" : nothing waits), temperatures in the person's units: a
    // phaser's "PARKED: NO OIL PRESSURE" or "SLOWED: COLD OIL, 15 C"; the stage's "B WAITS: COOLANT 5 C, NEEDS 10 C" or
    // "B WAITS: OIL PRESSURE LOW". `brief`: the phaser's short form for the editor's band ("SLOWED: COLD OIL").
    std::string phaserWaitWords(const Live& live, const Units& units, bool intake, bool brief = false);
    std::string stageWaitWords(const Live& live, const Units& units);
    inline constexpr const char* kTelLift = "valve.lift";             // the continuous lift's share now, 0..1
    inline constexpr const char* kTelFloat = "valve.floatSpeed";      // rad/s: the speed the valves float at
    inline constexpr const char* kTelFloatEx = "valve.floatSpeedEx";  // rad/s: the exhaust's, where the simulator gives it
    inline constexpr const char* kTelFloating = "valve.floating";     // 1 while they float
    inline constexpr const char* kTelActive = "valve.active";         // a bit a cylinder: those firing now
    inline constexpr const char* kTelEvents[5] = { "valve.ivo", "valve.ivc", "valve.evo", "valve.evc", "valve.overlap" };
    // the flow bench as the simulator computes it, an element a name ("valve.benchLift[3]"): m, and m^3/s at 28 in
    // of water. (The shell does not yet offer array telemetry by element; until it does the bench is the port below.)
    inline constexpr const char* kTelBenchLift = "valve.benchLift[%d]";
    inline constexpr const char* kTelBenchIn = "valve.benchIntake[%d]";
    inline constexpr const char* kTelBenchEx = "valve.benchExhaust[%d]";

    // One cam lobe as the generator makes it (cam.fm).
    struct Lobe
    {
        double durSeat = kNaN, dur1mm = kNaN, lift = kNaN, centre = kNaN, fat = 0.5;   // centre: the cycle's angle
        bool free = false;           // a free valve (not drawn by the generator's lobe: a flat-topped event)
        double flank = 40.0;         // a free valve's flanks, degrees each
        // made
        double p = 1.25, k = 4.0, kNorm = 1.0, span = kNaN, open = kNaN;
        double made1mm = kNaN;       // the 1 mm duration it runs, which is dur1mm where the law can make that (RampBand)
        bool known() const noexcept { return std::isfinite(durSeat) && std::isfinite(centre) && durSeat > 1.0; }
        void build();
        // The ramps asked for are not the ones made (cam.fm's `reached` 0, by its tolerance: 0.002 of the seat's duration).
        bool remade() const noexcept { return !free && std::isfinite(dur1mm) && std::isfinite(made1mm) && std::fabs(made1mm - dur1mm) >= 0.002 * durSeat; }
        // A free valve asked to be shorter than its two flanks and a degree: the simulator runs `span`, about the same middle.
        bool longer() const noexcept { return free && span >= durSeat + 0.5; }
        // The lift as a share of `lift` at the cycle's angle a (0 off the event).
        double lift01(double a) const;
        // The lift (m) at a; a share when `lift` is not known.
        double liftAt(double a) const;
        // The seat events: where it leaves the seat and lands on it (the cycle's angles, 0..720).
        double seatOpen() const;
        double seatClose() const;
    };

    // The ramps a lobe can have: its 1 mm duration as a share of its seat duration, the least (the gentlest ramps) and the
    // most (the steepest), for a lift (m) and a fatness; the seat duration does not matter to it (docs/handoffs/
    // s1-seat-duration.md, section 4). Asked for less or more, the generator makes another cam. The most is the solver's,
    // not the law's own; the least is the share its softest ramp makes (the generator still takes 0.002 of the seat's less
    // for made as asked).
    // Fifteen solves: some milliseconds, so asked when the lift or the fatness changes, not each frame.
    struct RampBand
    {
        double least = 0.0, most = 1.0;
    };
    RampBand rampBand(double lift, double fat);

    // The valvetrain as the build has it.
    struct Train
    {
        Lobe in, ex;                 // stage A (or the only one)
        Lobe inB, exB;               // stage B, when `stages`
        Lobe aux;                    // the second exhaust event, when on (known() otherwise false)
        bool stages = false, reference = false, labOff = false;   // the reference's dial; the lab's model is off
        double inPhaseRange = kNaN, exPhaseRange = kNaN;           // degrees
        double stageSpeed = kNaN;                                   // rad/s
        bool editable = false;       // the handles have fields to write
    };
    // A free valve has no second lobe: with two stages it is the same valve on both (sim/valvetrain/lab.fm, apply()).
    Train trainOf(const FieldDoc& doc);

    // Whether the second exhaust event keeps the engine from starting (V's measure over seven engines and all the shipped builds:
    // docs/handoffs/v-cams-start.md, section 7): open at the firing top it gives the compression away and nothing starts; near the top,
    // or late in the intake stroke, where the cylinder draws exhaust in, many do not. Its lift does not matter, nor does a phaser, which
    // does not move it. Only under the Lab model, on a piston four-stroke (two-strokes and rotaries: not measured, nothing said).
    enum class AuxFault { none, cannotStart, mayNotStart, breathesExhaust };
    AuxFault auxFault(const FieldDoc& doc);
    // What it says, whole and in fewer words ("" and "" for none). For any page that has to say why an engine does not start:
    // auxFaultWords(auxFault(doc)), with nothing of VALVES drawn.
    struct AuxFaultWords
    {
        const char *whole, *brief;
    };
    AuxFaultWords auxFaultWords(AuxFault f);

    // The fields the simulator reads nothing from in this build because a valve is free: its lobe's four and its stage B
    // cam's four, and the two stages' own when both valves are.
    std::vector<VF> unreadByFree(const FieldDoc& doc);
    // Why, for one of them, in a sentence.
    const char* whyUnread(VF f);

    // The events as a cam card quotes them (degrees): IVO before top, IVC after bottom, EVO before bottom, EVC after top;
    // the overlap at the seat; the lobe separation.
    struct Events
    {
        double ivo = kNaN, ivc = kNaN, evo = kNaN, evc = kNaN, overlap = kNaN, lsa = kNaN;
    };
    Events eventsOf(const Lobe& in, const Lobe& ex);

    // The flow bench (bench.fm): flow (m^3/s of air) at lifts 0.050 in to 0.800 in, for each valve's head.
    struct Bench
    {
        std::array<double, 16> lift{}, flowIn{}, flowEx{};
        int nIn = 1, nEx = 1;
        double dIn = kNaN, dEx = kNaN;
        bool known = false;
        bool simulated = false;      // the simulator's own (telemetry), not this port
    };
    Bench benchOf(const FieldDoc& doc, double bore);
    // The simulator's bench when its telemetry has all of it, else benchOf().
    Bench benchOf(const FieldDoc& doc, double bore, const Live& live);
    // One head's flow at lift l (m): bench.fm's orifice through area.fm's effective area.
    double benchFlow(int n, double d, double q, double l);
}
