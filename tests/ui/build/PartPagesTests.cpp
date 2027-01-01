// tests/ui/build/PartPagesTests.cpp: build.outline.parts: every page that EXHAUST, CAR, AIR and TUNE have of their own, for
// each part their stages can select, said by path (PagesSaid.h). A page's outline and its text are made from one list of
// fields, so a field dropped from the list is lost to both, and holding one to the other does not see it.
#include "build/BuildKit.h"
#include "build/PagesSaid.h"

#include "kit/inspect/Outline.h"

#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using Lines = std::vector<std::string>;

    // Fails under: a field dropped from a part's list, added or moved; a part's page another's; a page without its title.
    BUILD_TEST(outlinePartsTest, "build.outline.parts")
    {
        tee::ui::AppFrame& f = *rig.frame;
        int pages = 0;
        const auto holds = [&](const char* workspace, const std::string& prefix, const std::string& selected, const Lines& want) {
            f.selection().select(selected);
            const Lines have = tee::test::build::pageSaid(*rig.doc, f.workspace(f.find(workspace)).inspectorOutline(), prefix);
            f.selection().select({});
            const std::string why = tee::test::build::partsAt(have, want);
            CHECK_MSG(why.empty(), std::string(workspace) + " / " + selected + ": " + why);
            ++pages;
        };
        // (A heading is the fields' group in the Spec; the page's title where they have none.)

        // ---- AIR
        const auto air = [&](const char* selected, const Lines& want) { holds("air", "boost.", selected, want); };
        const std::string wheel = "COMPRESSOR: compInducer compExducer compAR compEta";
        air("", {});
        air("env.outside", { "OUTSIDE AIR: env.pressure env.temperature" });
        air("intake.airbox", { "AIR BOX: intake.boxVolume intake.snorkelLength intake.snorkelBore" });
        air("boost.turbo", { "TURBO: kind", "MODEL: layout", "TURBO: size", wheel, "TURBINE: turbWheel turbAR scrolls vanes vaneMin", "EXTRAS: seqFlow" });
        air("boost.compressor", { "COMPRESSOR: kind", "MODEL: layout", "COMPRESSOR: size", wheel });
        air("boost.supercharger", { "SUPERCHARGER: kind", "SUPERCHARGER: charger scDisplacement scRatio scVolumeRatio scStepUp scBypass" });
        air("boost.intercooler", { "CHARGE: icEffect icDrop icFlow icMass chargeVolume" });
        air("intake.throttle", { "THROTTLE: intake.throttleKind intake.throttleArea intake.trumpets" });
        air("intake.plenum", { "MANIFOLD: intake.plenumVolume" });
        air("intake.runners", { "THROTTLE: intake.throttleKind intake.trumpets",
                                "MANIFOLD: intake.runnerLength intake.runnerBore intake.runnerLength2 intake.runnerSwitch" });
        air("boost.shaft", { "SHAFT: inertia bearing assist maxSpeed" });
        air("boost.gate", { "CONTROL: gate gateDiameter gateSpring target overBoost", "WASTEGATE: level" });
        air("boost.blowOff", { "CHARGE: blowOffKind blowOffSpring blowOffDiameter", "BLOW-OFF VALVE: blowOff" });
        air("boost.antiLag", { "EXTRAS: antiLag" });
        air("boost.nitrous", { "EXTRAS: nitrousShot nitrousBottle" });

        // ---- EXHAUST: a part's own elements of the arrays, by its number
        const auto exhaust = [&](const std::string& selected, const Lines& want) { holds("exhaust", "exhaust.", selected, want); };
        exhaust("", {});
        for (const int i : { 0, 1, 5 })
        {
            const std::string n = "[" + std::to_string(i) + "]";
            exhaust("exhaust.primary" + n, { "HEADERS: primSpread primStepAt primStepD [primaryTo] [primLen] [primD]", "PRIMARY " + std::to_string(i + 1) + ": headers" });
        }
        for (const int i : { 0, 1, 3 })
        {
            const std::string n = "[" + std::to_string(i) + "]";
            exhaust("exhaust.collector" + n, { "COLLECTORS: collectorTo" + n + " colLen" + n + " colD" + n + " colVol" + n });
        }
        for (const int i : { 0, 1 })
        {
            const std::string n = "[" + std::to_string(i) + "]", side = i == 0 ? " (LEFT): " : " (RIGHT): ";
            exhaust("exhaust.converter" + n, { "CHAIN: converter" + n });
            exhaust("exhaust.main" + n, { "CHAIN: sides mainLen" + n + " mainD" + n, "MAIN PIPE" + side + "pipe" });
            exhaust("exhaust.resonator" + n, { "CHAIN: resonator" + n + " resHz" + n + " resD" + n + " resVol" + n + " resLen" + n + " linkLen" });
            exhaust("exhaust.muffler" + n, { "CHAIN: mufKind" + n + " mufSize" + n + " mufLen" + n + " bypass" + n, "MUFFLER" + side + "muffler" });
            exhaust("exhaust.bypass" + n, { "CHAIN: bypass" + n + " bypassD bypassRpm bypassLoad bypassTime" });
            exhaust("exhaust.tail" + n, { "CHAIN: tailLen" + n + " tailD" + n + " tips" + n + " exitAt" + n });
        }
        exhaust("exhaust.crossover", { "CHAIN: crossKind crossAt crossD crossLen postLen", "CROSSOVER: crossover" });
        exhaust("boost", { "TURBINES: boost.kind", "MODEL: boost.layout",
                           "TURBINE: boost.turbWheel boost.turbAR boost.turbEta boost.scrolls boost.housingVolume boost.vanes boost.vaneMin",
                           "CONTROL: boost.gate boost.gateDiameter", "CHAIN: gateLen gateD" });
        // a two-stroke's pipe and port, and the block
        const auto pipe = [&](const char* part, const std::string& fields) { holds("exhaust", "engine.ts", std::string("engine.ts") + part, { "EXPANSION CHAMBER: " + fields }); };
        pipe("Header", "Chamber HeaderLen HeaderDiam Silencer");
        pipe("Diffuser", "DiffuserLen HeaderDiam BellyDiam ConeSteps");
        pipe("Belly", "BellyLen BellyDiam");
        pipe("Baffle", "BaffleLen BellyDiam StingerDiam ConeSteps");
        pipe("Stinger", "StingerLen StingerDiam Silencer");
        pipe("Silencer", "Silencer SilencerLen SilencerDiam SilencerPack");
        holds("exhaust", "engine.ts", "engine.tsPort", { "PORTS: ExhaustDur ExhaustWidth ExhaustRadius", "POWER VALVE: ValveDur ValveFrom ValveTo" });
        exhaust("engine", { "LAYOUT: engine.layout model" });

        // ---- CAR: a car's, then a motorcycle's
        const auto car = [&](const char* selected, const Lines& want) { holds("car", "car.", selected, want); };
        const int kind = rig.doc->find("car.kind");
        CHECK(kind >= 0 && rig.doc->info(kind).choices.size() == 3 && rig.doc->info(kind).choices.back() == "Motorcycle");
        if (kind < 0)
            return 0;
        const auto carSet = [&](const char* path, double v) { rig.doc->set(rig.doc->find(path), v); };
        rig.doc->set(kind, 0.0);
        // (the vehicle model's, its ratios its own: what other cars' pages leave out is build.car.rows')
        carSet("car.model", 1.0);
        carSet("car.autoGearing", 0.0);
        const std::string ratios = "ratio[0] ratio[1] ratio[2] ratio[3] ratio[4] ratio[5]";
        car("", {});
        car("car.body", { "VEHICLE: model", "MASS AND GEOMETRY: kind mass", "BODY: wheelbase cgHeight frontWeight track" });
        car("car.tyres", { "TYRES: tyre tyreRadius wheelInertia", "TYRES: env.surface env.surfaceLeft" });
        // (the differentials of the wheels driven: rear, front, all)
        const std::string rear = "rearPreload rearKSpeed rearKTorque rearLocked", front = "frontPreload frontKSpeed frontKTorque frontLocked",
                          centre = "centreSplit centrePreload centreKSpeed centreKTorque centreLocked";
        car("car.diffs", { "VEHICLE: drive", "DIFFERENTIALS: " + rear + " liveAxle", "absent: " + centre + " " + front });
        carSet("car.drive", 0.0);
        car("car.diffs", { "VEHICLE: drive", "DIFFERENTIALS: " + front, "absent: " + centre + " " + rear + " liveAxle" });
        carSet("car.drive", 2.0);
        car("car.diffs", { "VEHICLE: drive", "DIFFERENTIALS: " + centre + " " + front + " " + rear + " liveAxle" });
        carSet("car.drive", 1.0);
        const std::string gearbox = "GEARBOX: gearbox gears autoGearing " + ratios + " reverseRatio finalDrive clutchTorque gearEfficiency";
        const std::string belt = " cvtLow cvtHigh cvtEfficiency";
        car("car.gearbox", { gearbox, "absent: ratio[6] ratio[7] shiftTime converterK converterRatio couplingPoint lockUp" + belt });
        carSet("car.gears", 7.0);
        car("car.gearbox", { "GEARBOX: gearbox gears autoGearing " + ratios + " ratio[6] reverseRatio finalDrive clutchTorque gearEfficiency", "absent: ratio[7] shiftTime converterK converterRatio couplingPoint lockUp" + belt });
        carSet("car.gears", 6.0);
        carSet("car.gearbox", 3.0);   // Automatic, then the CVT
        car("car.gearbox", { gearbox + " shiftTime", "CONVERTER: converterK converterRatio couplingPoint lockUp", "absent: ratio[6] ratio[7]" + belt });
        carSet("car.gearbox", 4.0);
        car("car.gearbox", { "GEARBOX: gearbox autoGearing reverseRatio finalDrive clutchTorque shiftTime", "CONVERTER: converterK converterRatio couplingPoint lockUp",
                             "CVT: cvtLow cvtHigh cvtEfficiency", "absent: gears " + ratios + " ratio[6] ratio[7] gearEfficiency" });
        carSet("car.gearbox", 0.0);
        car("car.aero", { "BODY: cdA clA aeroBalance" });
        car("car.brakes", { "BRAKES: brakeDecel brakeBias abs" });
        rig.doc->set(kind, 2.0);
        const std::string sprockets = "primaryRatio frontSprocket rearSprocket";
        car("car.body", { "VEHICLE: model", "BIKE AND RIDER: kind mass", "BODY: wheelbase cgHeight frontWeight",
                          "MOTORCYCLE: riderMass riderHeight riderForward tuck pitchInertia" });
        car("car.tyres", { "MOTORCYCLE: bikeTyre", "TYRES: tyreRadius wheelInertia", "TYRES: env.surface" });
        car("car.diffs", { "CHAIN AND CLUTCH: " + sprockets + " chainEfficiency chainLash slipper slipperTorque", "WHEELIE: clutchDry wheelieControl wheelieAngle" });
        car("car.gearbox", { "GEARBOX: gears autoGearing " + ratios + " clutchTorque gearEfficiency", "SHIFTING: quickshifter quickshiftCut autoBlip",
                             "CHAIN AND CLUTCH: " + sprockets });
        car("car.aero", { "BODY: cdA", "MOTORCYCLE: cdATuck tuck" });
        car("car.brakes", { "BRAKES: brakeDecel brakeBias abs" });

        // ---- TUNE: each map's row pressed on its stage (a narrow stage has no list): its formula switch, then the map
        const int tune = f.find("tune");
        rig.host->resize(1600, 1000);
        f.show(tune);
        rig.host->tick(5);
        const funkgui::Rect stage = f.workspace(tune).stage();
        const std::pair<const char*, const char*> maps[] = {
            { "spark", "SPARK ADVANCE" }, { "lambda", "LAMBDA" }, { "boost", "BOOST TARGET" }, { "camIn", "INTAKE CAM" }, { "camEx", "EXHAUST CAM" },
            { "pedal", "PEDAL TO PLATE" }, { "lift", "LIFT COMMAND" }, { "knockLimit", "KNOCK LIMIT" },
        };
        for (const auto& [map, title] : maps)
        {
            const std::string path = std::string("ecu.maps.") + map;
            for (float y = stage.y + 40.0f; y < stage.bottom() && f.selection().path() != path; y += 10.0f)
            {
                f.select({});                // (the card a press opens would lie over the rows)
                rig.host->tick(1);
                rig.host->click(stage.x + 60.0f, y);
            }
            CHECK_MSG(f.selection().path() == path, path + ": no row of the list selects it");
            const std::string why = tee::test::build::partsAt(
                tee::test::build::pageSaid(*rig.doc, f.workspace(tune).inspectorOutline(), "ecu.maps."),
                { std::string(title) + ": " + map + "Auto [" + map + "]" });
            CHECK_MSG(why.empty(), "tune / " + path + ": " + why);
            f.select({});
            ++pages;
        }
        std::printf("  %d pages of EXHAUST, CAR, AIR and TUNE said by path\n", pages);
        return 0;
    }
}
