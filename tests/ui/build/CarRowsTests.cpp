// tests/ui/build/CarRowsTests.cpp: CAR's pages have no row a person could touch to no effect (docs/handoffs/fp-car-rows.md; the
// lead's rulings of 26 Nov and 24 Dec). On the reference's car, 159 of the 216 shipped builds, only the kind, the mass and the
// model did anything, and the page offered every setting of a car it does not have.
//
//   build.car.rows    what each kind of car's page leaves out and why, the way to the vehicle model, and that no value is lost
//   build.car.press   the press: the same car, with its controls; nightly on every shipped build, and eight driven
//   build.car.tyre    the reference's grip curve as drawn is its tyres' push in a running engine
//   build.car.unread  every row left out on v8, a truck and a front-driven car, moved on the simulator: the drive the same, bit for
//                     bit; nightly (build.carnightly.unread) on ten more, each kind of box and all three drives
#include "build/EngineRig.h"

#include "kit/inspect/Outline.h"
#include "views/car/CarRows.h"

#include "app/host/HostSources.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <thread>

namespace
{
    using namespace tee::test::build;
    using tee::ui::OutlineEntry;
    namespace car = tee::ui::car;

    std::filesystem::path shipped(const std::string& name) { return std::filesystem::path(TEE_UI_BUILDS_DIR) / (name + ".json"); }

    bool load(Rig& rig, const char* name)
    {
        std::vector<std::string> notes;
        std::string error;
        const bool ok = rig.build->loadFile(shipped(name), tee::BuildPart::Whole, notes, error);
        CHECK_MSG(ok, std::string(name) + ": " + error);
        return ok;
    }
    void set(Rig& rig, const char* path, double v)
    {
        const int f = rig.doc->find(path);
        CHECK_MSG(f >= 0, path);
        rig.doc->beginGesture();
        rig.doc->set(f, v);
        rig.doc->endGesture();
    }

    // The outline of CAR's page of `group`, as the frame's rows show it
    tee::ui::Outline pageOf(Rig& rig, const char* group)
    {
        rig.frame->selection().select(group);
        tee::ui::Outline out = rig.frame->workspace(rig.frame->find("car")).inspectorOutline();
        rig.frame->selection().select({});
        return out;
    }
    std::string rowsOf(Rig& rig, const char* group)
    {
        std::string out;
        for (const OutlineEntry& e : pageOf(rig, group))
            if (e.kind == OutlineEntry::Kind::field)
                out += (out.empty() ? "" : " ") + rig.doc->info(e.field).path;
        return out;
    }

    // Fails under: a row of the reference's car left in, or its mass left out; the head missing, or on the vehicle model's page;
    // the button setting nothing, or in more than one step of undo; the page kept when the model moves; a reason not given to the search; a value lost.
    BUILD_TEST(carRows, "build.car.rows")
    {
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("car"));
        CHECK(load(rig, "truck-15l-six"));
        const std::string whole = rig.build->save();
        rig.host->tick(3);
        CHECK_MSG(f.inspectorGui(0).find("USE THE VEHICLE MODEL") == std::string::npos, "the head stands on the vehicle model's page");
        // The vehicle model's truck: its pages have their rows and no head.
        CHECK_MSG(rowsOf(rig, "car.body").find("car.wheelbase") != std::string::npos, rowsOf(rig, "car.body"));
        for (const OutlineEntry& e : pageOf(rig, "car.body"))
            CHECK_MSG(e.kind != OutlineEntry::Kind::action, e.text);
        // The same truck on the reference's: its mass, kind and model, and a head with the way back.
        const std::uint64_t before = rig.build->undoStep();
        set(rig, "car.model", 0.0);
        rig.host->tick(3);
        CHECK_MSG(f.inspectorGui(0).find("USE THE VEHICLE MODEL") != std::string::npos, "the page shown did not follow the model");
        CHECK_MSG(rowsOf(rig, "car.body") == "car.model car.kind car.mass", rowsOf(rig, "car.body"));
        for (const char* const group : { "car.tyres", "car.diffs", "car.gearbox", "car.aero", "car.brakes" })
        {
            CHECK_MSG(rowsOf(rig, group).empty(), std::string(group) + ": " + rowsOf(rig, group));
            const tee::ui::Outline page = pageOf(rig, group);
            CHECK_MSG(std::count_if(page.begin(), page.end(), [](const OutlineEntry& e) { return e.kind == OutlineEntry::Kind::action; }) == 1, group);
        }
        const std::string gui = f.inspectorGui(0);
        CHECK_MSG(gui.find("The reference's car") != std::string::npos && gui.find("USE THE VEHICLE MODEL") != std::string::npos, gui.substr(0, 600));
        CHECK_MSG(gui.find("absent \"car.finalDrive\" \"Not read by the reference's car. USE THE VEHICLE MODEL, at the head of CAR's page, gives the same car with it.\"") != std::string::npos, "the final drive's line");
        const std::vector<int> shown = f.fieldsShown(), notRead = f.fieldsNotRead();
        const auto has = [&](const std::vector<int>& in, const char* path) { return std::find(in.begin(), in.end(), rig.doc->find(path)) != in.end(); };
        for (const char* const path : { "car.drive", "car.cdA", "car.tyre", "car.gearbox", "car.ratio[0]", "car.finalDrive", "env.grade" })
            CHECK_MSG(!has(shown, path) && has(notRead, path), path);
        for (const char* const path : { "car.mass", "car.kind", "car.model", "car.truckAir", "env.temperature" })
            CHECK_MSG(has(shown, path) && !has(notRead, path), path);
        // The button: the vehicle model, in one step, which undo takes back whole.
        const std::string shorter = rig.build->save();
        // Its hover names what it would set and what is there now, whole: a truck with tyres and gears of its own keeps them.
        for (const OutlineEntry& e : pageOf(rig, "car.body"))
            if (e.kind == OutlineEntry::Kind::action)
            {
                std::printf("  the hover: %s\n", e.help.c_str());
                CHECK_MSG(e.help.find("Driven wheels All (Rear)") != std::string::npos && e.help.size() <= 480 && e.help.ends_with("."), e.help);
                CHECK_MSG(e.help.find("Rolling radius") == std::string::npos && e.help.find("Drag area") == std::string::npos, e.help);
            }
        f.show(f.find("car"));
        const std::uint64_t step = rig.build->undoStep();
        CHECK(step != before);
        CHECK(f.inspectorAction("vehicleModel"));
        rig.host->tick(3);
        CHECK(rig.build->get("car.model") == 1.0);
        CHECK_MSG(rowsOf(rig, "car.gearbox").find("car.finalDrive") != std::string::npos, rowsOf(rig, "car.gearbox"));
        CHECK(rig.build->undo());
        CHECK(rig.build->save() == shorter && rig.build->undoStep() == step);
        // Nothing the file holds is lost by not being shown: saved from the shorter page, only the model is another.
        tee::Build again(rig.sim->fields());
        std::vector<std::string> notes;
        std::string error;
        const std::filesystem::path file = outDir() / "car-rows.json";
        std::filesystem::create_directories(file.parent_path());
        CHECK_MSG(rig.build->saveFile(file, tee::BuildPart::Whole, error), error);
        CHECK_MSG(again.loadFile(file, tee::BuildPart::Whole, notes, error), error);
        again.set("car.model", 1.0);
        CHECK_MSG(again.save() == whole, "the file saved from the shorter page has lost a value");
        // The vehicle model's, by box and by "Gear it for the engine".
        const auto why = [&](const char* path) { return car::whyUnread(*rig.doc, path); };
        CHECK(load(rig, "truck-15l-six"));
        CHECK(!why("car.gears").empty() && !why("car.ratio[3]").empty() && !why("car.converterK").empty() && !why("car.cvtLow").empty() && why("car.finalDrive").empty());
        set(rig, "car.autoGearing", 1.0);
        CHECK(!why("car.finalDrive").empty());
        for (const double box : { 0.0, 1.0, 2.0, 3.0, 4.0, 5.0 })   // the shift time: the dual clutch's, the automatic's and the CVT's
        {
            set(rig, "car.gearbox", box);
            CHECK_MSG(why("car.shiftTime").empty() == (box >= 2.0 && box <= 4.0), std::to_string(box));
        }
        CHECK(load(rig, "archetypes/economy-four-15"));
        CHECK(why("car.cvtLow").empty() && why("car.converterK").empty() && !why("car.gears").empty() && why("car.finalDrive").empty());
        CHECK(why("car.frontLocked").empty() && !why("car.rearLocked").empty() && !why("car.centreSplit").empty());   // front-driven
        CHECK(load(rig, "archetypes/flat-plane-v8-45"));   // seven gears, rear-driven
        CHECK(why("car.ratio[6]").empty() && !why("car.ratio[7]").empty() && !why("car.ratio[17]").empty());
        CHECK(why("car.rearPreload").empty() && !why("car.frontKSpeed").empty() && !why("car.centreLocked").empty() && why("car.frontWeight").empty());
        set(rig, "car.drive", 2.0);
        CHECK(why("car.frontKSpeed").empty() && why("car.centreLocked").empty() && why("car.rearPreload").empty());
        // The page shown follows the driven wheels and the number of gears.
        const auto away = [&](const char* path) {
            rig.host->tick(3);
            return f.inspectorGui(0).find("absent \"" + std::string(path) + "\"") != std::string::npos;
        };
        CHECK(!away("car.frontKSpeed") && away("car.ratio[7]"));
        set(rig, "car.drive", 0.0);
        CHECK(away("car.centreLocked") && away("car.rearLocked") && !away("car.frontKSpeed"));
        set(rig, "car.gears", 8.0);
        CHECK(!away("car.ratio[7]"));
        CHECK(load(rig, "archetypes/big-block-74-pushrod-v8"));
        CHECK(why("car.converterK").empty() && !why("car.cvtLow").empty() && why("car.ratio[0]").empty() && !why("car.tuck").empty());
        CHECK(load(rig, "bike-naked-twin"));
        CHECK(why("car.tuck").empty() && !why("car.drive").empty() && !why("car.converterK").empty() && why("car.ratio[0]").empty());
        return 0;
    }

    // The press on a build of the reference's car: the vehicle model's car is then the same one, asked of the simulator; what the
    // build had of its own is as it was. (That it drives the same: build.carnightly.press.)
    std::string pressed(Rig& rig, tee::Build& build)
    {
        const tee::ui::PlayedCar was = rig.car.of(rig.sim, build);
        if (!was.known())
            return "the reference's car is not known";
        tee::ui::BuildDoc doc(build);
        std::vector<double> before;
        for (int i = 0; i < doc.count(); ++i)
            before.push_back(doc.info(i).table() ? 0.0 : doc.get(i));
        const auto writes = car::vehicleFrom(doc, was);
        if (writes.empty() || doc.info(writes.front().field).path != "car.model")
            return "nothing to write";
        std::string own;
        for (const auto& [f, v, held] : writes)
        {
            const tee::ui::FieldInfo& info = doc.info(f);
            if (info.path != "car.model" && std::fabs(before[static_cast<std::size_t>(f)] - info.def) > 1e-6 * std::max(1.0, std::fabs(info.def)))
                own += " " + info.path;
            doc.set(f, v);
            CHECK_MSG(!held, info.path + " is held at its limit");
        }
        if (!own.empty())
            return "the build's own written over:" + own;
        const tee::ui::PlayedCar is = rig.car.of(rig.sim, build);
        if (is.overall.size() != was.overall.size())
            return std::to_string(is.overall.size()) + " gears, the reference's " + std::to_string(was.overall.size());
        const auto differs = [&](const char* path) { const int f = doc.find(path); return std::fabs(before[static_cast<std::size_t>(f)] - doc.info(f).def) > 1e-6; };
        const auto now = [&](const char* path) { return doc.get(doc.find(path)); };
        if (!differs("car.brakeDecel") && std::fabs(now("car.brakeDecel") / was.braking - 1.0) > 1e-3)
            return "the brakes " + std::to_string(now("car.brakeDecel")) + " g, the reference's " + std::to_string(was.braking);
        if (!differs("car.wheelInertia") && std::fabs(now("car.wheelInertia") / was.wheelInertia - 1.0) > 1e-3)
            return "a wheel's inertia " + std::to_string(now("car.wheelInertia")) + ", the reference's " + std::to_string(was.wheelInertia);
        if (!differs("car.gearEfficiency") && std::fabs(is.efficiency - was.efficiency) > 1e-6)
            return "the efficiency " + std::to_string(is.efficiency) + ", the reference's " + std::to_string(was.efficiency);
        // A gearbox with one value of the build's own is the build's whole: nothing of it written.
        std::vector<std::string> gearbox{ "car.gearbox", "car.gears", "car.autoGearing", "car.finalDrive", "car.reverseRatio" };
        for (int g = 0; g < 18; ++g)
            gearbox.push_back("car.ratio[" + std::to_string(g) + "]");
        if (std::any_of(gearbox.begin(), gearbox.end(), [&](const std::string& path) { return differs(path.c_str()); }))
            for (const auto& w : writes)
                if (std::find(gearbox.begin(), gearbox.end(), doc.info(w.field).path) != gearbox.end())
                    return "the build's own gearbox, and " + doc.info(w.field).path + " written";
        // (a gearbox of the build's own is kept whole, and then geared by the vehicle model's rule, some 1 % from the reference's)
        const bool gears = std::any_of(writes.begin(), writes.end(), [&](const auto& w) { return doc.info(w.field).path == "car.finalDrive"; });
        for (std::size_t g = 0; gears && g < is.overall.size(); ++g)
            if (std::fabs(is.overall[g] / was.overall[g] - 1.0) > 1e-3)
                return "gear " + std::to_string(g + 1) + " " + std::to_string(is.overall[g]) + ", the reference's " + std::to_string(was.overall[g]);
        if (!differs("car.tyreRadius") && std::fabs(is.radius / was.radius - 1.0) > 1e-3)
            return "the tyre " + std::to_string(is.radius) + " m, the reference's " + std::to_string(was.radius);
        if (!differs("car.cdA") && std::fabs(is.drag / was.drag - 1.0) > 1e-3)
            return "the drag " + std::to_string(is.drag) + ", the reference's " + std::to_string(was.drag);
        if (!differs("car.tyre") && std::fabs(is.roll / was.roll - 1.0) > 0.16)
            return "the rolling " + std::to_string(is.roll) + " N, the reference's " + std::to_string(was.roll);
        return {};
    }
    // Fails under: a field of the car not written, or written over the build's own; the gears of one box with another's final
    // drive; the drag of another air.
    BUILD_TEST(carPress, "build.car.press")
    {
        for (const char* const name : { "v8", "default", "diesel-marine-v12", "large-diesel", "combo/turbo-six", "combo/small-four", "engines/bike-i4-600" })
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            CHECK_MSG(build.loadFile(shipped(name), tee::BuildPart::Whole, notes, error), error);
            {
                tee::ui::BuildDoc doc(build);
                const tee::ui::PlayedCar was = rig.car.of(rig.sim, build);
                const std::string says = car::changesSaid(doc, car::vehicleFrom(doc, was), rig.units, 372);
                std::printf("  %s: %s\n", name, says.c_str());
                CHECK_MSG(!says.empty() && says.find(" more") == std::string::npos, std::string(name) + ": the hover does not hold every field: " + says);
            }
            const std::string why = pressed(rig, build);
            CHECK_MSG(why.empty(), std::string(name) + ": " + why);
        }
        // The hover's other words. Pressed, and the model set back by its row: the car's settings stay, and only the model is left to
        // set. A motorcycle, or a truck with a gearbox of its own that is not the truck's: not offered, why, and nothing written. A
        // truck geared for a fast engine: what is held at a field's limit is said.
        const auto hover = [&] {
            for (const OutlineEntry& e : pageOf(rig, "car.body"))
                if (e.kind == OutlineEntry::Kind::action)
                    return e.help;
            return std::string("no button");
        };
        const auto refused = [&](const char* name, double kind, const char* why) {
            CHECK(load(rig, name));
            set(rig, "car.kind", kind);
            rig.host->tick(2);
            CHECK_MSG(hover() == "no button", std::string(name) + ": " + hover());
            std::string said;
            for (const OutlineEntry& e : pageOf(rig, "car.body"))
                if (e.kind == OutlineEntry::Kind::result)
                    said += (said.empty() ? "" : " ") + e.value;
            CHECK_MSG(said.find(why) != std::string::npos, std::string(name) + ": the page does not say why: " + said);
            const std::string before = rig.build->save();
            rig.frame->show(rig.frame->find("car"));
            CHECK(!rig.frame->inspectorAction("vehicleModel"));
            rig.host->tick(2);
            CHECK_MSG(rig.build->save() == before, std::string(name) + ": the press refused has written");
            // (and the search sends nobody to a button the page has not: a part's page, CAR's whole, DRIVE's road)
            for (const OutlineEntry& e : pageOf(rig, "car.tyres"))
                CHECK_MSG(e.text.find("USE THE") == std::string::npos && e.help.find("USE THE") == std::string::npos, std::string(name) + ": the part's page names a button it has not");
            rig.frame->show(rig.frame->find("drive"));
            rig.host->tick(3);
            const std::string road = rig.frame->inspectorGui(0);
            CHECK_MSG(road.find("absent \"env.grade\"") != std::string::npos && road.find("USE THE") == std::string::npos, std::string(name) + ": DRIVE's page names a button CAR's has not");
            rig.frame->show(rig.frame->find("car"));
            rig.host->tick(3);
            const std::string gui = rig.frame->inspectorGui(0);
            CHECK_MSG(gui.find("USE THE VEHICLE MODEL") == std::string::npos && gui.find("Set Vehicle model to Vehicle.") != std::string::npos, std::string(name) + ": the page names a button it has not");
        };
        refused("v8", 2.0, "The vehicle model's motorcycle is another machine");
        CHECK_MSG(car::whyUnread(*rig.doc, "car.drive").find("USE THE") == std::string::npos, "the search sends a motorcycle to a button it has not");
        refused("combo/turbo-six", 1.0, "this build's own gearbox, of 6, where this car plays 18 gears: another vehicle");
        CHECK(load(rig, "archetypes/economy-four-15"));
        set(rig, "car.model", 0.0);
        rig.host->tick(2);
        CHECK_MSG(hover() == "no button" && car::whyNoPress(*rig.doc, rig.car.of(rig.sim, *rig.build)).find("a CVT, where this car plays 6 gears") != std::string::npos, hover());
        CHECK(load(rig, "v8"));
        rig.host->tick(2);
        CHECK(rig.frame->inspectorAction("vehicleModel"));
        set(rig, "car.model", 0.0);
        rig.host->tick(2);
        CHECK_MSG(hover() == "Sets the model alone: the build's own settings are kept.", hover());
        // The hover shown follows a field the page has no row for (an undo, the assistant): the drag made the build's own is not written.
        CHECK(load(rig, "default"));
        rig.host->tick(3);
        CHECK(rig.frame->inspectorGui(0).find("Drag area 7139") != std::string::npos);
        set(rig, "car.cdA", 0.9);
        rig.host->tick(3);
        CHECK_MSG(rig.frame->inspectorGui(0).find("Drag area") == std::string::npos, "the hover shown is of the build before");
        CHECK(load(rig, "engines/bike-i4-600"));
        set(rig, "car.kind", 1.0);
        rig.host->tick(2);
        for (const char* const said : { "(3.3), its limit;", " at their limit. A truck shifts quicker with it: some 6 % sooner to 100 km/h, at most 15 %." })   // (a value; the ratios)
            CHECK_MSG(hover().find(said) != std::string::npos && hover().size() <= 480, hover());
        CHECK_MSG(rig.frame->inspectorGui(0).find("\"A truck shifts quicker with it") != std::string::npos, "the page does not say how the truck differs");
        // A clutch of the reference's that the engine's torque overcomes is said, in the hover and under the button, a truck's shifts then
        // not; one that holds is not said. By the curve given, over and under what the clutch of that build passes.
        CHECK(load(rig, "default"));
        const double clutch = rig.car.of(rig.sim, *rig.build).clutch;
        CHECK_MSG(clutch > 100.0, std::to_string(clutch));
        struct Given final : tee::ui::DynoSource
        {
            tee::ui::DynoTrace curve, none;
            bool now = true;
            bool predictedCurrent() const override { return now; }
            void tick(float) override {}
            const tee::ui::DynoTrace& predicted() const override { return curve; }
            const tee::ui::DynoTrace& before() const override { return none; }
            bool busy() const override { return false; }
            double progress() const override { return 0.0; }
            std::uint64_t revision() const override { return 1; }
        } given;
        for (const double kind : { 0.0, 1.0 })
            for (const double share : { 0.0, 1.05, 1.2 })   // (0: no curve yet)
            {
                set(rig, "car.kind", kind);
                given.curve = {};
                for (int i = 1; share > 0.0 && i <= 10; ++i)   // (its lower half far over: a pull is made in the upper)
                    given.curve.speed.push_back(60.0 * i), given.curve.torque.push_back((i <= 5 ? 3.0 : share) * clutch);
                if (share > 0.0)   // (and a point the limiter cut, no measure of the engine: it pulls the average to the other side)
                {
                    given.curve.speed.push_back(650.0);
                    given.curve.torque.push_back(share > 1.1 ? 0.0 : 9.0 * clutch);
                    given.curve.limited.assign(11, 0);
                    given.curve.limited.back() = 1;
                }
                tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, rig.servicesOf(*rig.build), &given);
                funkgui::HeadlessHost host(frame, 0, 1.0f);
                frame.show(frame.find("car"));
                host.tick(5);
                const std::string gui = frame.inspectorGui(0), where = std::to_string(kind) + ", " + std::to_string(share);
                const std::size_t inHover = gui.find("The reference's clutch slips on this engine");
                CHECK_MSG((share > 1.1) == (inHover != std::string::npos), where + ": the clutch");
                CHECK_MSG((share > 1.1) == (gui.find("\"The reference's clutch slips on this engine") != std::string::npos), where + ": the clutch, on the page");
                CHECK_MSG((kind > 0.0 && share < 1.1) == (gui.find("A truck shifts quicker") != std::string::npos), where + ": the truck's shifts");
            }
        set(rig, "car.kind", 0.0);
        {
            // (the curve of 1.2 is given still) A clutch the build states itself is the pressed car's too: nothing is promised of it
            // (VER-E: 150 N m on rotary-4, 5.87 s, pressed 48.39). While a next curve is awaited the word stands for the same engine,
            // and for no other.
            tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, rig.servicesOf(*rig.build), &given);
            funkgui::HeadlessHost host(frame, 0, 1.0f);
            frame.show(frame.find("car"));
            const auto said = [&] {
                host.tick(5);
                return frame.inspectorGui(0).find("The reference's clutch slips") != std::string::npos;
            };
            CHECK(said());
            set(rig, "car.clutchTorque", 150.0);
            CHECK_MSG(!said(), "said over the build's own clutch");
            const auto gui = [&] { return frame.inspectorGui(0); };
            CHECK_MSG(gui().find("\"This build's own clutch slips on this engine,") != std::string::npos && gui().find("quicker") == std::string::npos, "the build's own clutch slips, and it is not said");
            set(rig, "car.clutchTorque", 3.0 * clutch);   // (one that holds: nothing to say)
            CHECK_MSG(!said() && gui().find("own clutch slips") == std::string::npos, "said of a clutch that holds");
            set(rig, "car.clutchTorque", 0.0);
            CHECK(said());
            given.now = false;
            set(rig, "car.mass", rig.doc->get(rig.doc->find("car.mass")) + 50.0);
            CHECK_MSG(said(), "the line goes as another field moves");
            set(rig, "engine.displacement", rig.doc->get(rig.doc->find("engine.displacement")) * 0.9);
            CHECK_MSG(!said(), "said of the engine before");
            given.now = true;
            CHECK(said());
        }
        // Before the simulator has answered for the build as it is, the press writes nothing, and the page says so.
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(shipped("v8"), tee::BuildPart::Whole, notes, error), error);
        tee::ui::PlayedCar late = rig.car.of(rig.sim, *rig.build);
        late.current = false;
        tee::ui::FrameServices services = rig.servicesOf(*rig.build);
        services.playedCar = [&]() -> const tee::ui::PlayedCar& { return late; };
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        frame.show(frame.find("car"));
        host.tick(5);
        const std::uint64_t step = rig.build->undoStep();
        CHECK(!frame.inspectorAction("vehicleModel"));
        host.tick(3);
        CHECK(rig.build->get("car.model") == 0.0 && rig.build->undoStep() == step);
        CHECK_MSG(frame.inspectorGui(0).find("\"Nothing yet") != frame.inspectorGui(0).rfind("\"Nothing yet"), "the page does not say why nothing was set");   // (the hover, and a line)
        // (what was refused is that build, not the next: the words go with it, though the answer is still awaited)
        const double mass = rig.build->get("car.mass");
        rig.doc->beginGesture();
        rig.doc->set(rig.doc->find("car.mass"), mass + 100.0);
        rig.doc->endGesture();
        host.tick(3);
        CHECK_MSG(frame.inspectorGui(0).find("\"Nothing yet") == frame.inspectorGui(0).rfind("\"Nothing yet"), "the words of a press on another build stand");
        rig.build->undo();
        late.current = true;
        CHECK(frame.inspectorAction("vehicleModel") && rig.build->get("car.model") == 1.0);
        return 0;
    }

    // The grip curve drawn of the reference's car is the simulator's: its tyres' push, from how fast the car gathers speed and what the
    // air takes, against PlayedCar::push at the slip its wheels have then.
    // Fails under: another law, or another's grip.
    BUILD_TEST(carTyre, "build.car.tyre")
    {
        for (const char* const name : { "default", "engines/w16" })
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            CHECK_MSG(build.loadFile(shipped(name), tee::BuildPart::Whole, notes, error), error);
            const tee::ui::PlayedCar car = rig.car.of(rig.sim, build);
            PlayedEngine e(rig);
            CHECK_MSG(e.player != nullptr && e.start(build, name), e.error);
            const auto get = [&](const char* path) {
                double v = 0.0;
                CHECK_MSG(e.player->read(path, v, error), error);
                return v;
            };
            auto& c = e.player->controls();
            c.mode = tee::EnginePlayer::kModeDrive;
            e.run(60);
            ++c.shiftUp;
            e.run(60);
            c.throttle = 1.0f;
            int asked = 0;
            double low = 9.0, high = 0.0;
            for (int i = 0; i < 6 * 188; ++i)
            {
                const double v0 = get("car.v"), w0 = get("car.wW");
                e.run(1);
                const double v1 = get("car.v"), w1 = get("car.wW"), v = 0.5 * (v0 + v1), kappa = (0.5 * (w0 + w1) * car.radius - v) / v;
                if (v < 5.0 || i % 47 != 0)
                    continue;
                const double mass = get("car.mass"), pushed = ((v1 - v0) * 48000.0 / 256.0 + car.drag * v * v / mass) / 9.81, drawn = car.push(kappa, v);
                CHECK_MSG(std::fabs(pushed - drawn) < 0.03 * car.grip, std::string(name) + " at " + std::to_string(v) + " m/s, slip " + std::to_string(kappa) + ": pushes " + std::to_string(pushed) + ", drawn " + std::to_string(drawn));
                ++asked;
                low = std::min(low, drawn / car.grip), high = std::max(high, drawn / car.grip);
            }
            std::printf("  %s: %d moments, %.2f to %.2f of its grip\n", name, asked, low, high);
            CHECK(asked > 10 && high > 0.3);
        }
        return 0;
    }

    // Seconds from rest to 100 km/h, the pedal down, a gear up by the paddle near the redline; -1: not in 60 s
    double toHundred(Rig& rig, const tee::Build& build, const char* name, std::size_t gears)
    {
        PlayedEngine e(rig);
        CHECK_MSG(e.player != nullptr && e.follow(build, name), e.error);
        auto& c = e.player->controls();
        const auto tel = [&](const char* path) {
            double v = 0.0;
            std::string error;
            CHECK_MSG(e.player->read(std::string("tel.") + path, v, error), error);
            return v;
        };
        c.mode = tee::EnginePlayer::kModeDrive;
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        e.run(47);
        c.ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 20 * 188 && std::lround(tel("engine.state")) != 2; ++i)   // (a diesel's plugs first: large-diesel as a truck, 8.24 s)
            e.run(1);
        e.run(20);
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        e.run(188);
        ++c.shiftUp;
        e.run(94);
        c.throttle = 1.0f;
        const double red = tel("engine.redline");
        int asked = 1, since = 0;
        for (int i = 0; i < 60 * 188; ++i)
        {
            e.run(1);
            ++since;
            if (tel("car.speed") >= 100.0 / 3.6)
                return i * 256.0 / 48000.0;
            if (since > 188 && std::lround(tel("car.gear")) == asked && asked < static_cast<int>(gears) && tel("engine.speed") > 0.95 * red)
                ++c.shiftUp, ++asked, since = 0;
        }
        return -1.0;
    }
    // Every shipped build of the reference's car, pressed and asked; and eight of them driven, before and after. The bound, set
    // before the run: a tenth (the lead's). Three of the 159 take longer, and none of the eight is one (docs/handoffs/fp-car-rows.md):
    // turbo-v8-dual and ref-16-rotary-2 turn all four tyres past their peak, which the reference's have not; v8-custom's crank is
    // heavier than the reference's car takes it for.
    BUILD_TEST(carPressAll, "build.carnightly.press")
    {
        int builds = 0, notOffered = 0, limits = 0;
        std::size_t longest = 0, fullest = 0;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            if (e.path().extension() != ".json" || !build.loadFile(e.path(), tee::BuildPart::Whole, notes, error) || build.get("car.model") != 0.0)
                continue;
            ++builds;
            tee::Build truck(build);
            truck.set("car.kind", 1.0);
            for (tee::Build* const as : { &build, &truck })   // the hover holds every field, for a car and for a truck
            {
                const tee::ui::BuildDoc doc(*as);
                const std::vector<car::Write> writes = car::vehicleFrom(doc, rig.car.of(rig.sim, *as));
                const std::string says = car::changesSaid(doc, writes, rig.units, 372);
                notOffered += writes.empty() ? 1 : 0;
                limits += std::any_of(writes.begin(), writes.end(), [](const car::Write& w) { return w.held; }) ? 1 : 0;
                longest = std::max(longest, says.size());
                CHECK_MSG(says.find(" more") == std::string::npos, e.path().stem().string() + ": " + says);
                // with how it differs after it, the whole hover inside an action's help (GuiSpec.h, 480)
                const bool rotary = e.path().stem().string().find("rotary") != std::string::npos;
                const std::size_t whole = std::strlen("Sets, over (what is there): ") + says.size() + 1 + std::strlen(rotary ? car::kClutchDiffers : car::kTruckDiffers);
                CHECK_MSG(whole <= 480, e.path().stem().string() + ": a hover of " + std::to_string(whole));
                fullest = std::max(fullest, whole);
            }
            const std::string why = pressed(rig, build);
            CHECK_MSG(why.empty(), e.path().stem().string() + ": " + why);
        }
        std::printf("  the hover's longest: %zu characters; %d are not offered as a truck; %d hold a value at its limit; the fullest hover %zu\n", longest, notOffered, limits, fullest);
        CHECK_MSG(builds >= 159, std::to_string(builds));
        for (const char* const name : { "v8", "default", "diesel-marine-v12", "large-diesel", "combo/turbo-six", "combo/small-four", "engines/ref-04-inline-3", "engines/w16" })
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            CHECK_MSG(build.loadFile(shipped(name), tee::BuildPart::Whole, notes, error), error);
            const std::size_t gears = rig.car.of(rig.sim, build).overall.size();
            const double before = toHundred(rig, build, name, gears);
            CHECK(pressed(rig, build).empty());
            const double after = toHundred(rig, build, name, gears);
            std::printf("  %s: 0 to 100 in %.2f s, pressed %.2f\n", name, before, after);
            CHECK_MSG(before > 0.0 && after > 0.0 && std::fabs(after / before - 1.0) < 0.1, std::string(name) + ": " + std::to_string(before) + " s, pressed " + std::to_string(after));
        }
        // Where the page says the reference's clutch slips, by the build's own predicted curve, it does, and the pressed car's takes hold a second or two after a shift.
        for (const auto& [name, slips] : { std::pair{ "engines/rotary-4", true }, std::pair{ "engines/ref-16-rotary-2", true }, std::pair{ "v8", false }, std::pair{ "combo/turbo-v8-dual", false } })
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            CHECK_MSG(build.loadFile(shipped(name), tee::BuildPart::Whole, notes, error), error);
            tee::ui::ServiceDyno dyno(rig.sim, build);
            for (int i = 0; i < 12000 && !dyno.predictedCurrent(); ++i)
            {
                dyno.tick(0.05f);
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            const tee::ui::PlayedCar was = rig.car.of(rig.sim, build);
            CHECK_MSG(dyno.predictedCurrent() && car::clutchSlips(was, dyno.predicted()) == slips, name);
            if (!slips)
                continue;
            // (a gear up near the redline, and held: how long the clutch slips from the shift; 4 s: it has not taken hold)
            const auto takesHold = [&] {
                PlayedEngine e(rig);
                CHECK_MSG(e.player != nullptr && e.follow(build, name), e.error);
                auto& c = e.player->controls();
                const auto get = [&](const char* path) {
                    double v = 0.0;
                    CHECK_MSG(e.player->read(path, v, error), error);
                    return v;
                };
                c.mode = tee::EnginePlayer::kModeDrive;
                c.ignition = tee::EnginePlayer::kIgnitionStart;
                for (int i = 0; i < 20 * 188 && std::lround(get("tel.engine.state")) != 2; ++i)
                    e.run(1);
                c.ignition = tee::EnginePlayer::kIgnitionOn;
                e.run(188);
                ++c.shiftUp;
                e.run(94);
                c.throttle = 1.0f;
                e.run(3 * 188);
                ++c.shiftUp;
                e.run(20);
                const char* const slip = build.get("car.model") > 0.5 ? "tel.car.clutchSlip" : "car.slip";
                int blocks = 20;
                for (; blocks < 4 * 188 && std::fabs(get(slip)) > 10.0; ++blocks)
                    e.run(1);
                return blocks * 256.0 / 48000.0;
            };
            const double before = takesHold();
            CHECK(pressed(rig, build).empty());
            const double after = takesHold();
            std::printf("  %s: a second gear held, the reference's clutch slips %.2f s, pressed %.2f\n", name, before, after);
            CHECK_MSG(after > 0.5 && after < 2.0 && before > after, std::string(name) + ": " + std::to_string(before) + " s, pressed " + std::to_string(after));
        }
        // As trucks: a kind the short page lets a person choose.
        for (const char* const name : { "v8", "default", "engines/vtwin-90", "engines/w16" })
        {
            std::vector<std::string> notes;
            std::string error;
            tee::Build build(rig.sim->fields());
            CHECK_MSG(build.loadFile(shipped(name), tee::BuildPart::Whole, notes, error), error);
            build.set("car.kind", 1.0);
            const tee::ui::PlayedCar was = rig.car.of(rig.sim, build);
            const double before = toHundred(rig, build, name, was.overall.size());
            {
                tee::ui::BuildDoc doc(build);
                for (const auto& [f, v, held] : car::vehicleFrom(doc, was))
                    doc.set(f, v);
            }
            const double after = toHundred(rig, build, name, was.overall.size());
            std::printf("  %s, a truck: 0 to 100 in %.2f s, pressed %.2f\n", name, before, after);
            CHECK_MSG(before > 0.0 && after > 0.0 && std::fabs(after / before - 1.0) < 0.1, std::string(name) + ", a truck: " + std::to_string(before) + " s, pressed " + std::to_string(after));
        }
        std::printf("  %d builds pressed\n", builds);
        return 0;
    }

    // The sound, the car's speed and the engine's torque of a drive: reverse, first, a shift, the brakes, on a road of its own
    std::uint64_t driven(Rig& rig, const tee::Build& b, const char* name)
    {
        PlayedEngine e(rig);
        CHECK_MSG(e.player != nullptr && e.follow(b, name), e.error);
        if (e.player == nullptr)
            return 0;
        auto& c = e.player->controls();
        const bool vehicle = b.get("car.model") > 0.5, bike = b.get("car.kind") == 2.0;
        const long box = std::lround(b.get("car.gearbox"));
        const bool lever = vehicle && !bike && box >= 3;
        std::uint64_t h = 1469598103934665603ull;
        const auto mix = [&](float v) {
            std::uint32_t u = 0;
            std::memcpy(&u, &v, 4);
            h = (h ^ u) * 1099511628211ull;
        };
        std::vector<int> tel;
        for (const char* const t : { "car.speed", "car.gear", "engine.torque", "engine.speed", "car.distance" })
            tel.push_back(e.player->telemetryIndex(t));
        float l[256], r[256];
        const auto play = [&](int blocks) {
            for (int i = 0; i < blocks; ++i)
            {
                e.player->process(l, r, 256);
                for (int k = 0; k < 256; ++k)
                    mix(l[k]), mix(r[k]);
                for (const int t : tel)
                    if (t >= 0)
                        mix(static_cast<float>(e.player->telemetry(static_cast<std::size_t>(t))));
            }
        };
        c.mode = tee::EnginePlayer::kModeDrive;
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        play(40);
        c.ignition = tee::EnginePlayer::kIgnitionStart;
        play(260);
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        play(60);
        const auto gear = [&](int lv, bool up) {
            c.throttle = 0.0f;
            c.clutch = 1.0f;
            play(20);
            if (lever)
                c.lever = lv;
            else
                ++(up ? c.shiftUp : c.shiftDown);
            play(60);
            c.throttle = 0.7f;
            c.clutch = 0.0f;
        };
        gear(-1, false);                        // reverse, and a stop
        play(150);
        c.throttle = 0.0f;
        c.brake = 1.0f;
        play(250);
        c.brake = 0.0f;
        gear(0, true);
        gear(box == 5 ? 5 : 1, true);           // first (the eighteen-speed's in L)
        play(400);
        if (!lever)
            gear(1, true);
        play(300);
        c.throttle = 0.0f;
        c.brake = 0.7f;
        play(100);
        return h;
    }

    // Fails under: a row left out that the simulator reads.
    struct Of
    {
        const char* build;
        double box, geared, sound, drive = -1, gears = -1;   // -1: as the file has it
    };
    void moveUnread(Rig& rig, std::initializer_list<Of> builds)
    {
        int rows = 0;
        for (const Of& of : builds)
        {
            CHECK(load(rig, of.build));
            for (const auto& [path, v] : { std::pair{ "car.gearbox", of.box }, std::pair{ "car.autoGearing", of.geared }, std::pair{ "sound.model", of.sound }, std::pair{ "car.drive", of.drive }, std::pair{ "car.gears", of.gears } })
                if (v >= 0.0)
                    set(rig, path, v);
            const auto move = [&](const std::string& path) {
                const int f = rig.doc->find(path);
                const tee::ui::FieldInfo& info = rig.doc->info(f);
                const double was = rig.doc->get(f), by = 0.35 * (info.max - info.min);
                rig.doc->set(f, info.kind == tee::ui::FieldKind::toggle ? 1.0 - was : info.kind == tee::ui::FieldKind::choice ? (was < info.max ? was + 1.0 : was - 1.0)
                                                                                   : was + by <= info.max ? was + by : was - by);
                CHECK_MSG(rig.doc->get(f) != was, path + " did not move");
                return was;
            };
            std::vector<std::string> away = car::unread(*rig.doc, "car");
            for (const std::string& path : car::unread(*rig.doc, "env"))
                away.push_back(path);
            CHECK_MSG(!away.empty(), of.build);
            // (one side on snow: an axle's two wheels part, so its differential shows if it is read)
            if (rig.build->get("car.model") > 0.5)
                set(rig, "env.surfaceLeft", 3.0);
            const std::string said = std::string(of.build) + ", box " + std::to_string(std::lround(rig.build->get("car.gearbox"))) + ", geared " + std::to_string(std::lround(rig.build->get("car.autoGearing"))) + ", drive " + std::to_string(std::lround(rig.build->get("car.drive")));
            const std::uint64_t as = driven(rig, *rig.build, of.build);
            CHECK_MSG(as == driven(rig, *rig.build, of.build), said + ": two drives of one build differ");
            // All of them at once; only when that is another drive, one by one, to name it.
            std::vector<double> was;
            for (const std::string& path : away)
                was.push_back(move(path));
            const bool same = driven(rig, *rig.build, of.build) == as;
            for (std::size_t i = 0; i < away.size(); ++i)
                rig.doc->set(rig.doc->find(away[i]), was[i]);
            rows += static_cast<int>(away.size());
            if (same)
                continue;
            CHECK_MSG(false, said + ": the rows left out are read:");
            for (const std::string& path : away)
            {
                const double v = move(path);
                CHECK_MSG(driven(rig, *rig.build, of.build) == as, said + ": " + path + " is read");
                rig.doc->set(rig.doc->find(path), v);
            }
        }
        std::printf("  %d rows left out, moved\n", rows);
    }
    BUILD_TEST(carUnread, "build.car.unread")
    {
        moveUnread(rig, { Of{ "v8", -1, -1, 1 }, Of{ "truck-15l-six", -1, 1, 0 }, Of{ "archetypes/flat-plane-v8-45", 0, 0, 0, 0, 2 } });   // (two gears: the drive is in its last)
        return 0;
    }
    BUILD_TEST(carUnreadAll, "build.carnightly.unread")
    {
        moveUnread(rig, { Of{ "diesel-marine-v12", -1, -1, 0 }, Of{ "archetypes/flat-plane-v8-45", -1, -1, 1 }, Of{ "archetypes/flat-plane-v8-45", 0, 1, 0 },
                          Of{ "archetypes/big-block-74-pushrod-v8", -1, 1, 0 }, Of{ "archetypes/economy-four-15", -1, -1, 1 },
                          Of{ "archetypes/economy-four-15", -1, 1, 0 }, Of{ "truck-15l-six", -1, -1, 1 }, Of{ "bike-naked-twin", -1, 1, 1 },
                          Of{ "archetypes/flat-plane-v8-45", 1, 0, 0, 1, 2 }, Of{ "archetypes/flat-plane-v8-45", 0, 0, 0, 2, 2 } });
        return 0;
    }
}
