// tests/ui/build/EnginePagesTests.cpp: build.outline.engine: every page ENGINE has of its own, said by path (PagesSaid.h),
// for each kind of engine it tells apart; and on the whole page every field of `engine` once, shown or absent.
#include "build/BuildKit.h"
#include "build/PagesSaid.h"

#include "kit/inspect/Outline.h"

#include <initializer_list>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using Lines = std::vector<std::string>;

    // Fails under: two sections exchanged, one lost, or its fields, results or actions; the button in force not the lit one;
    // a field neither shown nor said absent, or both.
    BUILD_TEST(outlineEngineTest, "build.outline.engine")
    {
        tee::ui::AppFrame& f = *rig.frame;
        const tee::ui::Workspace& engine = f.workspace(f.find("engine"));
        const auto set = [&](std::initializer_list<std::pair<const char*, double>> values) {
            for (const auto& [path, v] : values)
            {
                const int i = rig.doc->find(path);
                CHECK_MSG(i >= 0, path);
                if (i >= 0)
                    rig.doc->set(i, v);
            }
        };
        const auto outlineOfPage = [&](const char* selected) {
            f.selection().select(selected);
            tee::ui::Outline page = engine.inspectorOutline();
            f.selection().select({});
            return page;
        };
        // The page's lines but the absent fields, which the whole page is held to below.
        const auto holds = [&](const char* state, const char* selected, const Lines& want) {
            Lines have = tee::test::build::pageSaid(*rig.doc, outlineOfPage(selected), "engine.");
            if (!have.empty() && have.back().starts_with("absent:"))
                have.pop_back();
            const std::string why = tee::test::build::partsAt(have, want);
            CHECK_MSG(why.empty(), std::string(state) + " / " + selected + ": " + why);
        };
        const auto everyField = [&](const char* state) {
            const tee::ui::Outline page = outlineOfPage("");
            const std::vector<int> held = fieldsOf(page);
            std::set<int> shown(held.begin(), held.end()), absent;
            for (const tee::ui::OutlineEntry& e : page)
                if (e.kind == tee::ui::OutlineEntry::Kind::absent)
                    absent.insert(e.field);
            for (const int i : tee::ui::sectionFields(*rig.doc, "engine"))
            {
                const std::string& path = rig.doc->info(i).path;
                const int times = static_cast<int>(shown.count(i) + absent.count(i));
                CHECK_MSG(times == 1, std::string(state) + ": " + path + " is shown or absent " + std::to_string(times) + " times");
            }
        };
        const std::string kinds = "THE ENGINE: >toPreset* >toCustom =words", own = "THE ENGINE: >toPreset >toCustom* =words";
        const std::string parts = "MOVING PARTS: pistonMass rodMass rodRecip balance1 balance2";
        const std::string friction = " fricConst fricPeak fricSpeed fricSpeed2 fricBearing frictionValvetrain alternator airCon";
        const std::string running = "RUNNING: flywheel idleTrim redlineTrim rough benchLoad wallHeat", redline = " =Redline =words";

        // an engine of the layout list; its friction by part once the burn is the physical one
        const std::string size = "SIZE: displacement boreStroke =In cc =A cylinder =Bore x stroke";
        holds("listed", "", { kinds, "LAYOUT: layout", size, "CYLINDER: compression", running + redline });
        holds("listed", "engine.layout", { kinds, "LAYOUT: layout" });
        holds("listed", "engine.bore", { size, "CYLINDER: compression" });
        holds("listed", "engine.cylinder[2]", { "CYLINDER 3: =words" });
        everyField("listed");
        set({ { "fuel.model", 1.0 } });
        holds("listed, the physical burn", "", { kinds, "LAYOUT: layout", size, "CYLINDER: compression", running + redline, "FRICTION BY PART: =words" + friction });
        everyField("listed, the physical burn");
        set({ { "fuel.model", 0.0 } });

        // one's own, sized by its displacement, then by its bore and stroke
        const std::string cylinders = "CYLINDERS: cycle rotors cylinders bankAngle[0] [bank] [pin] [fireRev] [place]";
        const std::string byDials = "SIZE: =words displacement boreStroke =In cc =A cylinder =Bore x stroke >sizeByBoreStroke";
        const std::string byBore = "SIZE: =words bore stroke =Displacement =A cylinder >sizeByDisplacement";
        const std::string rod = "CYLINDER: compression rodLength", ownRunning = running + " redlineSpeed flywheelInertia" + redline;
        set({ { "engine.custom", 1.0 } });
        holds("own", "", { own, "BASED ON: layout", cylinders, byDials, rod, ownRunning, parts, "FRICTION BY PART:" + friction });
        holds("own", "engine.layout", { own, "BASED ON: layout", cylinders });
        holds("own", "engine.bore", { byDials, rod });
        holds("own", "engine.cylinder[2]", { "CYLINDER 3: bank[2] pin[2] fireRev[2] place[2]" });
        everyField("own");
        set({ { "engine.bore", 0.086 }, { "engine.stroke", 0.086 } });
        holds("own, by its bore", "", { own, "BASED ON: layout", cylinders, byBore, rod, ownRunning, parts, "FRICTION BY PART:" + friction });
        holds("own, by its bore", "engine.bore", { byBore, rod });
        everyField("own, by its bore");

        // one's own two-stroke
        set({ { "engine.cycle", 1.0 } });
        const std::string tsCylinders = "CYLINDERS: =words cycle rotors tsCylinders tsFiring", tsSize = "SIZE: =words bore stroke =Displacement =The cylinder";
        const auto twoStroke = [&](const std::string& sized) {
            return Lines{ own, "BASED ON: layout", tsCylinders, sized, rod,
                          ownRunning, parts, "FRICTION BY PART:" + friction,
                          "PORTS: tsExhaustDur tsExhaustWidth tsExhaustRadius tsTransferDur tsTransferWidth tsTransferRadius tsPortCd",
                          "POWER VALVE: tsValveDur tsValveFrom tsValveTo",
                          "CRANKCASE: tsCrankcaseRatio tsInletKind tsInletArea tsReedFull tsReedHz tsReedDamping tsDiscOpen tsDiscDur tsPistonDur tsCarbArea",
                          "SCAVENGING: tsMixing tsShortCircuit", "BURN: tsSpark tsBurnDur tsAfr",
                          "EXPANSION CHAMBER: tsHeaderLen tsDiffuserLen tsBellyLen tsBaffleLen tsStingerLen tsHeaderDiam tsBellyDiam tsStingerDiam"
                          " tsConeSteps tsChamber tsSilencer tsSilencerLen tsSilencerDiam tsSilencerPack" };
        };
        holds("a two-stroke", "", twoStroke(tsSize));
        holds("a two-stroke", "engine.layout", { own, "BASED ON: layout", tsCylinders });
        holds("a two-stroke", "engine.bore", { tsSize, rod });
        holds("a two-stroke", "engine.cylinder[0]", { "CYLINDER 1: =words" });
        everyField("a two-stroke");
        // one with no bore and stroke set has 71 fields: seven more than a page of text had room for
        set({ { "engine.bore", 0.0 }, { "engine.stroke", 0.0 } });
        Lines unset = twoStroke("SIZE: =words displacement boreStroke bore stroke =Runs as =The cylinder =Bore x stroke");
        unset.insert(unset.begin() + 4, "'A TWO-STROKE NEEDS ITS BORE AND STROKE SET'");
        holds("a two-stroke with no bore and stroke", "", unset);
        everyField("a two-stroke with no bore and stroke");
        CHECK_MSG(fieldsOf(outlineOfPage("")).size() == 71, std::to_string(fieldsOf(outlineOfPage("")).size()) + " fields");
        set({ { "engine.cycle", 0.0 } });

        // a rotary: one's own, then the list's
        const std::string rotarySize = "SIZE: displacement =Displacement =Counted as a four-stroke";
        set({ { "engine.rotors", 2.0 }, { "engine.cylinders", 2.0 }, { "engine.pin[1]", 180.0 } });
        holds("one's own rotary", "", { own, "BASED ON: layout", "ROTORS: rotors bankAngle[0] [pin] [place]", rotarySize, "CYLINDER: compression", ownRunning,
                                        "FRICTION BY PART:" + friction, "ROTARY PORTS: portExOpen portExDur portInOpen portInDur" });
        holds("one's own rotary", "engine.layout", { own, "BASED ON: layout", "ROTORS: rotors bankAngle[0] [pin] [place]" });
        holds("one's own rotary", "engine.cylinder[1]", { "CYLINDER 2: =words" });
        everyField("one's own rotary");
        set({ { "engine.custom", 0.0 }, { "engine.layout", 16.0 } });
        holds("the list's rotary", "", { kinds, "LAYOUT: layout", rotarySize, "CYLINDER: compression", running + redline });
        everyField("the list's rotary");
        return 0;
    }
}
