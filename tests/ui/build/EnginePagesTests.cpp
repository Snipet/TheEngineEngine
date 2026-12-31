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
        // what runs, by name; under it the rows: a shape, its counts, its cranks where there are some; then the crank by hand
        const auto rows = [](int shape, const char* counts, const char* after) {
            std::string out = "LAYOUT:";
            for (int k = 0; k < 5; ++k)
                out += " >shape." + std::to_string(k) + (k == shape ? "*" : "");
            return out + counts + after;
        };
        const char* vees = " =Cylinders >count.2 >count.4 >count.6 >count.8* >count.10 >count.12 >count.16 =Crank";
        const char* rotors = " =Rotors >count.2* >count.3 >count.4";
        const std::string kinds = rows(1, vees, " >kind.0* >kind.1");
        // (its eight on one pin, all firing together: refused, and the list's V8 runs; then a row of two of its own)
        const std::string refused = rows(1, vees, " >kind.0* >kind.1");
        const std::string own = rows(0, " =Cylinders >count.1 >count.2* >count.3 >count.4 >count.5 >count.6 >count.8 =Crank",
                                     " >kind.0 >kind.1 >kind.2*");
        const std::string runs = "THE ENGINE: =Runs", ownRuns = runs + " cycle", refusedRuns = runs + " =Layout cycle";
        const std::string listedHand = "BY HAND: >toCustom layout", twoHand = "BY HAND: layout rotors", rotaryHand = "BY HAND: layout rotors bankAngle[0] [pin] [place]";
        const std::string parts = "MOVING PARTS: pistonMass rodMass rodRecip balance1 balance2";
        const std::string friction = " fricConst fricPeak fricSpeed fricSpeed2 fricBearing frictionValvetrain alternator airCon";
        const std::string running = "RUNNING: flywheel idleTrim redlineTrim rough benchLoad wallHeat", redline = " =Redline =words";

        // an engine of the layout list; its friction by part once the burn is the physical one
        const std::string size = "SIZE: displacement boreStroke =In cc =A cylinder =Bore x stroke";
        holds("listed", "", { runs, kinds, listedHand, size, "CYLINDER: compression", running + redline });
        holds("listed", "engine.layout", { runs, kinds, listedHand });
        holds("listed", "engine.bore", { size, "CYLINDER: compression" });
        holds("listed", "engine.cylinder[2]", { "CYLINDER 3: =words" });
        everyField("listed");
        set({ { "fuel.model", 1.0 } });
        holds("listed, the physical burn", "", { runs, kinds, listedHand, size, "CYLINDER: compression", running + redline, "FRICTION BY PART: =words" + friction });
        everyField("listed, the physical burn");
        set({ { "fuel.model", 0.0 } });

        // one's own, sized by its displacement, then by its bore and stroke
        const std::string hand = "BY HAND: layout rotors cylinders bankAngle[0] [bank] [pin] [fireRev] [place]";
        const std::string byDials = "SIZE: =words displacement boreStroke =In cc =A cylinder =Bore x stroke >sizeByBoreStroke";
        const std::string byBore = "SIZE: =words bore stroke =Displacement =A cylinder >sizeByDisplacement";
        const std::string rod = "CYLINDER: compression rodLength", ownRunning = running + " redlineSpeed flywheelInertia" + redline;
        set({ { "engine.custom", 1.0 } });
        holds("own, refused", "engine.layout", { refusedRuns, refused, "BY HAND: =words" + hand.substr(8) });
        everyField("own, refused");
        set({ { "engine.cylinders", 2.0 }, { "engine.pin[1]", 180.0 } });
        holds("own", "", { ownRuns, own, hand, byDials, rod, ownRunning, parts, "FRICTION BY PART:" + friction });
        holds("own", "engine.layout", { ownRuns, own, hand });
        holds("own", "engine.bore", { byDials, rod });
        holds("own", "engine.cylinder[1]", { "CYLINDER 2: bank[1] pin[1] fireRev[1] place[1]" });
        everyField("own");
        set({ { "engine.bore", 0.086 }, { "engine.stroke", 0.086 } });
        holds("own, by its bore", "", { ownRuns, own, hand, byBore, rod, ownRunning, parts, "FRICTION BY PART:" + friction });
        holds("own, by its bore", "engine.bore", { byBore, rod });
        everyField("own, by its bore");

        // one's own two-stroke
        set({ { "engine.cycle", 1.0 } });
        const std::string twos = "THE ENGINE: =Runs =words cycle tsCylinders tsFiring", tsSize = "SIZE: =words bore stroke =Displacement =The cylinder";
        const auto twoStroke = [&](const std::string& sized) {
            return Lines{ twos, twoHand, sized, rod,
                          ownRunning, parts, "FRICTION BY PART:" + friction,
                          "PORTS: tsExhaustDur tsExhaustWidth tsExhaustRadius tsTransferDur tsTransferWidth tsTransferRadius tsPortCd",
                          "POWER VALVE: tsValveDur tsValveFrom tsValveTo",
                          "CRANKCASE: tsCrankcaseRatio tsInletKind tsInletArea tsReedFull tsReedHz tsReedDamping tsDiscOpen tsDiscDur tsPistonDur tsCarbArea",
                          "SCAVENGING: tsMixing tsShortCircuit", "BURN: tsSpark tsBurnDur tsAfr",
                          "EXPANSION CHAMBER: tsHeaderLen tsDiffuserLen tsBellyLen tsBaffleLen tsStingerLen tsHeaderDiam tsBellyDiam tsStingerDiam"
                          " tsConeSteps tsChamber tsSilencer tsSilencerLen tsSilencerDiam tsSilencerPack" };
        };
        holds("a two-stroke", "", twoStroke(tsSize));
        holds("a two-stroke", "engine.layout", { twos, twoHand });
        holds("a two-stroke", "engine.bore", { tsSize, rod });
        holds("a two-stroke", "engine.cylinder[0]", { "CYLINDER 1: =words" });
        everyField("a two-stroke");
        // one with no bore and stroke set has 71 fields: seven more than a page of text had room for
        set({ { "engine.bore", 0.0 }, { "engine.stroke", 0.0 } });
        Lines unset = twoStroke("SIZE: =words displacement boreStroke bore stroke =Runs as =The cylinder =Bore x stroke");
        unset.insert(unset.begin() + 3, "'A TWO-STROKE NEEDS ITS BORE AND STROKE SET'");
        holds("a two-stroke with no bore and stroke", "", unset);
        everyField("a two-stroke with no bore and stroke");
        CHECK_MSG(fieldsOf(outlineOfPage("")).size() == 71, std::to_string(fieldsOf(outlineOfPage("")).size()) + " fields");
        set({ { "engine.cycle", 0.0 } });

        // a rotary: one's own, then the list's
        const std::string rotarySize = "SIZE: displacement =Displacement =Counted as a four-stroke";
        set({ { "engine.rotors", 2.0 }, { "engine.cylinders", 2.0 }, { "engine.pin[1]", 180.0 } });
        const std::string rotary = rows(4, rotors, "");
        holds("one's own rotary", "", { runs, rotary, rotaryHand, rotarySize, "CYLINDER: compression", ownRunning,
                                        "FRICTION BY PART:" + friction, "ROTARY PORTS: portExOpen portExDur portInOpen portInDur" });
        holds("one's own rotary", "engine.layout", { runs, rotary, rotaryHand });
        holds("one's own rotary", "engine.cylinder[1]", { "CYLINDER 2: =words" });
        everyField("one's own rotary");
        set({ { "engine.custom", 0.0 }, { "engine.layout", 16.0 } });
        holds("the list's rotary", "", { runs, rotary + " =words", listedHand, rotarySize, "CYLINDER: compression", running + redline });
        everyField("the list's rotary");
        return 0;
    }
}
