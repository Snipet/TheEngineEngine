// tests/ui/views/ValvesFreeTests.cpp: a free valve on an engine with two stages (package IE-C). The simulator runs the same
// free valve on both (sim/valvetrain/lab.fm, apply()), so its cams' fields do nothing, on either stage, nor do the two
// stages' own when both valves are free.
//
//   valves.free.page   the panel's pages offer none of those, on either valve, say why in a line and answer a search for
//                      them, and offer them again for a cam; a page made again when a valve's actuation changes
//   valves.free.float  the speed the other kind floats at; never, and why, with both free
//   valves.free.search in the frame, a search for one of them answers with the reason
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "app/ViewWorkspace.h"

#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <algorithm>

namespace tee::test::u2
{
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;

    VIEW_TEST(testValvesFreePage, "valves.free.page")
    {
        const std::vector<std::string> in = { "valve.inDurSeat", "valve.inDur1mm", "valve.inCentre", "valve.inFat", "valve.inDurSeatB", "valve.inDur1mmB", "valve.inLiftB", "valve.inCentreB" };
        const std::vector<std::string> ex = { "valve.exDurSeat", "valve.exDur1mm", "valve.exCentre", "valve.exFat", "valve.exDurSeatB", "valve.exDur1mmB", "valve.exLiftB", "valve.exCentreB" };
        const std::vector<std::string> both = { "valve.stages", "valve.stageSpeed", "valve.stageHyst" };
        for (const tee::ui::WorkspaceFactory make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
        {
            StageRig rig(make, FrameSize::large, 1.0f);
            tee::ui::MemoryDoc& doc = rig.demo.doc;
            std::vector<std::uint64_t> keys;
            for (int free = 0; free < 4; ++free)
            {
                const bool freeIn = (free & 1) != 0, freeEx = (free & 2) != 0;
                doc.set(doc.find("valve.inKind"), freeIn ? 1.0 : 0.0);
                doc.set(doc.find("valve.exKind"), freeEx ? 1.0 : 0.0);
                keys.push_back(rig.ws->inspectorKey());
                const std::vector<std::string> omitted = rig.ws->sectionOmits("valve");
                const auto page = [&](const char* part) {
                    rig.demo.selection.select(part);
                    return rig.ws->inspectorPage();
                };
                const auto fields = [&](const std::vector<std::string>& paths, bool unread, const char* part) {
                    const std::string text = page(part);
                    for (const std::string& p : paths)
                    {
                        const std::string at = p + " on " + part + ", free " + std::to_string(free);
                        CHECK_MSG(doc.find(p) >= 0, at);
                        CHECK_MSG((text.find(" " + p + " ") == std::string::npos) == unread, at);
                        // gone from the rows, and answered for by its name: the page's own line and the generated one's reason
                        CHECK_MSG((text.find("absent \"" + p + "\" \"") != std::string::npos) == unread, at);
                        CHECK_MSG(rig.ws->omitReason("valve", p).empty() != unread, at);
                        CHECK_MSG((std::find(omitted.begin(), omitted.end(), p) != omitted.end()) == unread, at);
                    }
                };
                fields(in, freeIn, "valve.intake");
                fields(ex, freeEx, "valve.exhaust");
                fields(both, freeIn && freeEx, "valve.phasers");
                // and why, in words under what is left, not amber
                CHECK_MSG((page("valve.intake").find("A free valve has its events, not a lobe") != std::string::npos) == freeIn, std::to_string(free));
                CHECK_MSG((page("valve.phasers").find("result \"\" \"Both valves are free") != std::string::npos) == (freeIn && freeEx), page("valve.phasers"));
                CHECK(page("valve.intake").find("color=yellow") == std::string::npos);
                CHECK((page("valve.intake").find("crank") != std::string::npos) == freeIn);   // the flanks' unit, in words
                // a free valve's own events are on its page
                for (const char* p : { "valve.freeInOpen", "valve.freeInClose", "valve.freeFlank" })
                    CHECK_MSG((page("valve.intake").find(" " + std::string(p) + " ") != std::string::npos) == freeIn, std::string(p) + ", free " + std::to_string(free));
                for (const char* p : { "valve.freeExOpen", "valve.freeExClose", "valve.freeFlank" })
                    CHECK_MSG((page("valve.exhaust").find(" " + std::string(p) + " ") != std::string::npos) == freeEx, std::string(p) + ", free " + std::to_string(free));
                // what still works stays: the actuation, to go back, and the lift
                for (const char* p : { "valve.inKind", "valve.inLift" })
                    CHECK_MSG(page("valve.intake").find(" " + std::string(p) + " ") != std::string::npos, p);
                CHECK(std::find(omitted.begin(), omitted.end(), "valve.inKind") == omitted.end());
            }
            std::sort(keys.begin(), keys.end());
            CHECK(std::unique(keys.begin(), keys.end()) == keys.end());
        }
        return 0;
    }

    // In the frame: a person who had set one of them looks for it by its name, on the part's page and with nothing selected.
    VIEW_TEST(testValvesFreeSearch, "valves.free.search")
    {
        tee::ui::DemoRig demo;
        std::string why;
        tee::ui::FrameServices services;
        services.app = demo.app;
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, tee::ui::slotsWithPilots({ "valves" }, why), 1600, 1000);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        frame.show(frame.find("valves"));
        host.tick(5);
        for (const char* p : { "valve.inKind", "valve.exKind" })
            demo.doc.set(demo.doc.find(p), 1.0);
        host.tick(5);
        const auto answer = [&](const char* words) -> std::string {
            if (frame.inspectorRows() == nullptr)
                return "(no rows)";
            tee::ui::FieldInspector& col = frame.inspectorRows()->rows();
            col.setFilter(words);
            host.tick(3);
            for (const auto& r : col.rows())
                if (r.kind == tee::ui::FieldInspector::Row::Kind::absent && r.entry >= 0)
                    return col.shownOutline()[static_cast<std::size_t>(r.entry)].text;
            return "(no answer)";
        };
        for (const char* part : { "valve.intake", "" })
        {
            frame.select(part);
            host.tick(5);
            if (*part)
                picture("valves.free.panel", host);   // (to look at; no golden)
            CHECK_MSG(answer("intake centreline").find("not a lobe") != std::string::npos, std::string(part) + ": " + answer("intake centreline"));
            CHECK_MSG(answer("intake b lift").find("same on both stages") != std::string::npos, std::string(part) + ": " + answer("intake b lift"));
        }
        CHECK_MSG(answer("stage speed").find("no second cam") != std::string::npos, answer("stage speed"));
        frame.inspectorRows()->rows().setFilter("");
        return 0;
    }

    // Float with free valves: one has no cam to leave, so the simulator says 0 of it and the other kind's speed is what the
    // springs' panel shows; both free, never, and why.
    VIEW_TEST(testValvesFreeFloat, "valves.free.float")
    {
        StageRig rig(tee::ui::makeValvesPilotWorkspace, FrameSize::large, 1.0f);
        rig.demo.doc.set(rig.demo.doc.find("valve.inCentre"), 125.0);
        const auto say = [&](double in, double ex) {
            rig.demo.engine.set("valve.floatSpeed", in * vv::kPi / 30.0);
            rig.demo.engine.set("valve.floatSpeedEx", ex * vv::kPi / 30.0);
            rig.demo.ctx.live.reset();
            rig.host->tick(5);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), rig.ws->stage(), tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), std::to_string(in) + ", " + std::to_string(ex) + ": " + why);
            return funkgui::fingerprint(TEE_DRAW(*rig.host)).text;
        };
        // the dim letters of the springs' panel: its reason, and "OUTLINED: MAY REST"
        const auto dim = [&] {
            const funkgui::Col c = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).dim;
            const uint32_t ink = static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
            const funkgui::Rect live = tee::ui::valvesPanels(*rig.ws)[4];
            std::size_t n = 0;
            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                n += static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == ink && live.contains({ g.x0, g.y0 });
            return n;
        };
        // the one that floats first is the one shown
        const auto exhaust = say(9000.0, 8000.0);
        CHECK(say(9500.0, 8000.0) == exhaust);          // the intake's is not
        CHECK(say(0.0, 8000.0) == exhaust);             // nor a free intake's
        CHECK(say(9000.0, 8100.0) != exhaust);
        const auto intake = say(8000.0, 9000.0);
        CHECK(intake != exhaust);                       // it says which
        CHECK(say(8000.0, 0.0) == intake && say(8000.0, 9500.0) == intake);
        // none of them: never, for the reason there is
        for (const char* p : { "valve.inKind", "valve.exKind" })
            rig.demo.doc.set(rig.demo.doc.find(p), 1.0);
        const auto free = say(0.0, 0.0);
        rig.demo.doc.set(rig.demo.doc.find("valve.springRate"), 0.0);
        CHECK(say(0.0, 0.0) == free);                   // (both free is the reason, a spring or none)
        for (const char* p : { "valve.inKind", "valve.exKind" })
            rig.demo.doc.set(rig.demo.doc.find(p), 0.0);
        CHECK(say(0.0, 0.0) != free);
        // one free and the other on a cam with no spring: the reason is the spring's, not that there is no cam
        const std::size_t spring = dim();
        for (const char* p : { "valve.inKind", "valve.exKind" })
        {
            rig.demo.doc.set(rig.demo.doc.find(p), 1.0);
            say(0.0, 0.0);
            CHECK_MSG(dim() == spring, std::string(p) + " free alone: " + std::to_string(dim()) + " letters of the reason, " + std::to_string(spring) + " with no spring");
            rig.demo.doc.set(rig.demo.doc.find(p), 0.0);
        }
        CHECK(tee::ui::valvesWarnings(*rig.ws).empty());
        return 0;
    }
}
