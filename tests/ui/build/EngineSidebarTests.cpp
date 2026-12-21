// tests/ui/build/EngineSidebarTests.cpp: U2's ENGINE sidebar on the real Spec and the real simulator
// (docs/handoffs/u2-engine-sidebar.md section 7; the functions in ui/views/engine/EngineSidebar.h, EngineModel.h).
//
//   ui.build.engine.displacement   the size the interface shows (sizeOf) against the model's own, read from the running
//                                  Engine (EnginePlayer::read: vTotal, a rotary's chamber, work.vBmep, a two-stroke's
//                                  two.vd), on shipped builds of every kind                  (C2)
//                                  (Not a stand-in: the lead allowed 4 pi torque / BMEP until D2 adds
//                                  tel.engine.displacement; the instance's own vTotal is the model's figure itself, so
//                                  the case needs neither. The telemetry is still wanted for the application.)
//   ui.build.engine.tocustom       every one of the 17 layouts made MY OWN ENGINE: the same cylinders, firing order and
//                                  intervals, displacement and redline (the model's), one undo step   (C3)
//   ui.build.engine.topreset       back to the list: the displacement kept, the custom fields kept, one undo step  (C4)
//   ui.build.engine.untouched      every shipped build opened on ENGINE, the block, a cylinder and the section selected
//                                  (its own pages and the sidebar's functions; one build in thirty through the frame's
//                                  inspector too): no field moves                             (C5)
//   ui.build.engine.rows           which fields are live in each state, and a reason for every one that is not  (C1)
#include "build/BuildKit.h"

#include "views/engine/EngineModel.h"
#include "views/engine/EngineSidebar.h"

#include "tee/EnginePlayer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;
    namespace en = tee::ui::engine;

    bool load(Rig& rig, const std::string& file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, file + ": " + error);
        return ok;
    }

    // The document's every value, to see that nothing moved.
    std::vector<double> values(const tee::ui::FieldDoc& doc)
    {
        std::vector<double> v;
        for (int i = 0; i < doc.count(); ++i)
            v.push_back(doc.get(i));
        return v;
    }
    std::string firstDiff(const tee::ui::FieldDoc& doc, const std::vector<double>& a, const std::vector<double>& b)
    {
        for (std::size_t i = 0; i < a.size() && i < b.size(); ++i)
            if (!(a[i] == b[i] || (std::isnan(a[i]) && std::isnan(b[i]))))
                return doc.info(static_cast<int>(i)).path + ": " + std::to_string(a[i]) + " to " + std::to_string(b[i]);
        return {};
    }

    // The model as it runs the build the document holds: the simulator's own Engine, the build applied, a few blocks
    // played so that it is configured.
    struct Model
    {
        std::unique_ptr<tee::EnginePlayer> player;
        explicit Model(Rig& rig)
        {
            std::string error;
            player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
            CHECK_MSG(player != nullptr, error);
            if (!player)
                return;
            tee::EngineBuild b;
            std::string warnings;
            CHECK_MSG(tee::parseBuild(*player, rig.build->save(), "doc", b, error, warnings, false), error);
            tee::applyBuild(*player, b);
            std::vector<float> l(256), r(256);
            for (int i = 0; i < 8; ++i)
                player->process(l.data(), r.data(), 256);
        }
        double read(const char* path) const
        {
            double v = std::nan("");
            std::string error;
            CHECK_MSG(player && player->read(path, v, error), std::string(path) + ": " + error);
            return v;
        }
    };

    bool near(double a, double b, double rel) { return std::isfinite(a) && std::isfinite(b) && std::fabs(a - b) <= rel * std::fabs(b); }

    // ---- C2 ------------------------------------------------------------------------------------------------------------
    BUILD_TEST(engineDisplacementTest, "build.engine.displacement")
    {
        // a preset, a custom engine by bore and stroke, one by the dials, the dial's rotary, custom rotaries of two and
        // three rotors (X-079: the chamber is the dial over two whatever the rotors), a two-stroke, a heavy-piston oddity
        const char* files[] = { "boost/turbo-four.json", "first.json", "engines/ref-12-v8-cross.json",
                                "archetypes/rotary-twin-13.json", "engines/rotary-3.json", "engines/two-stroke-road-twin.json",
                                "combo/findings/x007-heavy-piston.json", "archetypes/diesel-20-common-rail.json",
                                "engines/two-stroke-mx125.json", "archetypes/tractor-15-inline-six.json" };
        // and two states no shipped build is in, each one rule of the model's that the shipped builds do not test: a
        // two-stroke whose custom Cylinders is not its tsCylinders (the size is tsCylinders'), a 30 L single (each
        // cylinder held to 5 L)
        struct Edit
        {
            const char* file;
            const char* path;
            double value;
        };
        const Edit edits[] = { { "engines/two-stroke-road-twin.json", "engine.cylinders", 1.0 },
                               { "boost/turbo-four.json", "engine.layout", 0.0 } };
        std::vector<std::pair<const char*, const Edit*>> runs;
        for (const char* file : files)
            runs.push_back({ file, nullptr });
        for (const Edit& e : edits)
            runs.push_back({ e.file, &e });
        for (const auto& [file, edit] : runs)
        {
            if (!load(rig, file))   // (a whole build loaded over the last: every field the file's or its default)
                continue;
            if (edit != nullptr)
            {
                rig.doc->set(rig.doc->find(edit->path), edit->value);
                if (std::string(edit->path) == "engine.layout")
                    rig.doc->set(rig.doc->find("engine.displacement"), 0.03);
            }
            const en::EngineSize z = en::sizeOf(*rig.doc);
            CHECK_MSG(z.known(), file);
            const Model m(rig);
            const double vTotal = m.read("vTotal");
            char line[256];
            if (z.kind == en::SizeKind::rotary)
            {
                // the model's vTotal is two chambers (engine.fm 414); its four-stroke volume work.vBmep's
                CHECK_MSG(near(z.swept, 0.5 * vTotal, 1e-5), std::string(file) + ": chamber " + std::to_string(z.swept)
                                                                 + " against " + std::to_string(0.5 * vTotal));
                CHECK_MSG(near(z.fourStroke, m.read("work.vBmep"), 1e-4), std::string(file) + ": four-stroke volume");
                std::snprintf(line, sizeof line, "  %-40s rotary, %d rotors: %.4f L (chamber %.1f cc), model's two chambers %.4f L",
                              file, z.count, z.total * 1000.0, z.swept * 1e6, vTotal * 1000.0);
            }
            else if (z.kind == en::SizeKind::twoStroke)
            {
                const double model = m.read("lay.n") * m.read("two.vd");
                CHECK_MSG(near(z.total, model, 1e-4), std::string(file) + ": " + std::to_string(z.total) + " against " + std::to_string(model));
                std::snprintf(line, sizeof line, "  %-40s two-stroke: %.4f L, model %.4f L", file, z.total * 1000.0, model * 1000.0);
            }
            else
            {
                CHECK_MSG(near(z.total, vTotal, 1e-5), std::string(file) + ": " + std::to_string(z.total) + " against " + std::to_string(vTotal));
                // and the bore the section draws, the model's
                CHECK_MSG(near(z.bore, m.read("bore"), 1e-4), std::string(file) + ": bore");
                std::snprintf(line, sizeof line, "  %-40s %s: %.4f L, model %.4f L", file,
                              z.kind == en::SizeKind::preset ? "preset" : z.byBoreStroke ? "custom, bore and stroke" : "custom, dials",
                              z.total * 1000.0, vTotal * 1000.0);
            }
            std::printf("%s\n", line);
        }
        return 0;
    }

    // ---- C3 ------------------------------------------------------------------------------------------------------------
    BUILD_TEST(engineToCustomTest, "build.engine.tocustom")
    {
        for (int k = 0; k < en::kPresetCount; ++k)
        {
            if (!load(rig, "boost/turbo-four.json"))   // a listed layout's build, then each layout in turn
                return 0;
            tee::ui::FieldDoc& doc = *rig.doc;
            const auto set = [&](const char* path, double v) {
                const int i = doc.find(path);
                CHECK_MSG(i >= 0, path);
                if (i >= 0)
                    doc.set(i, v);
            };
            set("engine.custom", 0.0);
            set("engine.layout", k);
            set("engine.displacement", 0.0024);
            set("engine.boreStroke", 0.9);
            const en::Layout before = en::layoutOf(doc);
            const en::EngineSize zb = en::sizeOf(doc);
            const Model mb(rig);
            const double vb = mb.read("vTotal"), rb = mb.read("ecu.redRpm"), nb = mb.read("lay.n");
            const std::vector<double> all = values(doc);
            CHECK_MSG(!en::toCustomWords(doc).empty(), before.name);
            std::string why;
            CHECK_MSG(en::toCustom(doc, &why), before.name + ": " + why);
            const en::Layout after = en::layoutOf(doc);
            const en::EngineSize za = en::sizeOf(doc);
            CHECK_MSG(za.custom && after.custom, before.name);
            CHECK_MSG(after.ok, before.name + ": the custom geometry is refused");
            CHECK_MSG(after.n == before.n && after.orderText() == before.orderText() && after.intervalText() == before.intervalText(),
                      before.name + ": " + before.orderText() + " " + before.intervalText() + " became " + after.orderText()
                          + " " + after.intervalText());
            CHECK_MSG(near(za.total, zb.total, 1e-9), before.name + ": the displacement moved");
            // the model's own: the same displacement, cylinders and redline, the custom layout not refused
            const Model ma(rig);
            CHECK_MSG(near(ma.read("vTotal"), vb, 1e-5), before.name + ": the model's displacement moved");
            CHECK_MSG(ma.read("lay.n") == nb, before.name + ": the model's cylinders moved");
            CHECK_MSG(near(ma.read("ecu.redRpm"), rb, 1e-4), before.name + ": the redline moved, " + std::to_string(rb) + " to "
                                                                   + std::to_string(ma.read("ecu.redRpm")));
            CHECK_MSG(ma.read("layoutRefused") == 0.0, before.name + ": the model refused it");
            // one undo step puts every field back
            CHECK(rig.build->undo());
            CHECK_MSG(firstDiff(doc, all, values(doc)).empty(), before.name + ": undo left " + firstDiff(doc, all, values(doc)));
        }
        std::printf("  the 17 layouts made MY OWN ENGINE: the same cylinders, firing, displacement and redline in the model\n");
        return 0;
    }

    // ---- C4 ------------------------------------------------------------------------------------------------------------
    BUILD_TEST(engineToPresetTest, "build.engine.topreset")
    {
        for (const char* file : { "first.json", "engines/two-stroke-road-twin.json", "engines/rotary-3.json", "archetypes/v12-65.json" })
        {
            if (!load(rig, file))   // (a whole build loaded over the last: every field the file's or its default)
                continue;
            tee::ui::FieldDoc& doc = *rig.doc;
            const en::EngineSize zb = en::sizeOf(doc);
            const std::vector<double> all = values(doc);
            const std::string words = en::toPresetWords(doc);
            CHECK_MSG(words.find("kept in the build") != std::string::npos, words);
            std::string why;
            CHECK_MSG(en::toPreset(doc, &why), why);
            const en::EngineSize za = en::sizeOf(doc);
            CHECK(!za.custom);
            // the size kept (a rotary of other than two rotors: the list's two chambers of the same chamber)
            if (zb.kind == en::SizeKind::rotary && za.kind == en::SizeKind::rotary)
                CHECK_MSG(near(za.swept, zb.swept, 1e-9), std::string(file) + ": the chamber moved");
            else
                CHECK_MSG(near(za.total, zb.total, 1e-6), std::string(file) + ": " + std::to_string(zb.total) + " to " + std::to_string(za.total));
            // every custom field kept as it was (only custom, displacement and boreStroke written)
            for (int i = 0; i < doc.count(); ++i)
            {
                const std::string& p = doc.info(i).path;
                if (p == "engine.custom" || p == "engine.displacement" || p == "engine.boreStroke")
                    continue;
                CHECK_MSG(doc.get(i) == all[static_cast<std::size_t>(i)] || (std::isnan(doc.get(i)) && std::isnan(all[static_cast<std::size_t>(i)])),
                          std::string(file) + ": " + p + " written");
            }
            CHECK(rig.build->undo());
            CHECK_MSG(firstDiff(doc, all, values(doc)).empty(), std::string(file) + ": undo left " + firstDiff(doc, all, values(doc)));
        }
        return 0;
    }

    // ---- C5 ------------------------------------------------------------------------------------------------------------
    BUILD_TEST(engineUntouchedTest, "build.engine.untouched")
    {
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        tee::ui::AppFrame& f = *rig.frame;
        const int w = f.find("engine");
        CHECK(w >= 0);
        if (w < 0)
            return 0;
        f.show(w);
        int opened = 0;
        for (const auto& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
                continue;   // (a part, or no build: the garage's own checks)
            ++opened;
            const std::vector<double> all = values(*rig.doc);
            const std::string saved = rig.build->save();
            // every build: ENGINE's own pages for each selection, and what the sidebar reads (where a write would come
            // from); one in thirty also through the frame's inspector, its every page shown (the frame's 4 s of it a
            // build would take the case past ui.build's budget over 306 builds)
            const bool whole = opened % 30 == 1;
            tee::ui::Workspace& ws = f.workspace(w);
            for (const char* sel : { "", "engine.layout", "engine.cylinder[0]", "engine.bore" })
            {
                if (*sel == 0)
                    f.selection().clear();
                else
                    f.select(sel);
                (void)ws.inspectorPage();
                (void)ws.drawKey();
                (void)en::liveFields(*rig.doc);
                (void)en::toCustomWords(*rig.doc);
                (void)en::toPresetWords(*rig.doc);
                if (whole)
                {
                    rig.host->tick(2);
                    for (int p = 0; p < f.inspectorPageCount(); ++p)
                        f.showInspectorPage(p);
                    rig.host->tick(1);
                }
            }
            f.selection().clear();
            if (whole)
                rig.host->tick(1);
            CHECK_MSG(firstDiff(*rig.doc, all, values(*rig.doc)).empty(),
                      file.filename().string() + ": " + firstDiff(*rig.doc, all, values(*rig.doc)));
            CHECK_MSG(rig.build->save() == saved, file.filename().string() + ": the build's file would change");
        }
        std::printf("  %d shipped builds opened on ENGINE: no field moved\n", opened);
        CHECK(opened > 100);
        return 0;
    }

    // ---- C1 ------------------------------------------------------------------------------------------------------------
    BUILD_TEST(engineRowsTest, "build.engine.rows")
    {
        struct Case
        {
            const char* file;
            std::vector<std::string> in, out;   // must be live; must not be (each with a reason)
        };
        const Case cases[] = {
            { "boost/turbo-four.json", { "engine.layout", "engine.displacement", "engine.boreStroke", "engine.compression" },
              { "engine.bore", "engine.stroke", "engine.cylinders", "engine.pin[0]", "engine.rodLength", "engine.pistonMass",
                "engine.redlineSpeed", "engine.tsCylinders", "engine.cycle" } },
            // (first.json runs under ECU model Maps with a limiter speed: TUNE's limiter is its redline, so its own Redline
            // and the trim are not read: docs/handoffs/u2-rev-limits.md)
            { "first.json", { "engine.layout", "engine.cylinders", "engine.bore", "engine.stroke", "engine.pin[3]", "engine.cycle",
                              "engine.fricConst" },
              { "engine.displacement", "engine.boreStroke", "engine.pin[4]", "engine.tsCylinders", "engine.portExOpen",
                "engine.redlineSpeed", "engine.redlineTrim" } },
            { "engines/ref-12-v8-cross.json", { "engine.displacement", "engine.boreStroke", "engine.cylinders", "engine.pin[7]" },
              { "engine.bore", "engine.stroke" } },
            { "archetypes/rotary-twin-13.json", { "engine.rotors", "engine.pin[1]", "engine.displacement", "engine.portExOpen" },
              { "engine.bore", "engine.stroke", "engine.boreStroke", "engine.cylinders", "engine.rodLength", "engine.cycle",
                "engine.pin[2]" } },
            { "engines/two-stroke-road-twin.json", { "engine.tsCylinders", "engine.tsFiring", "engine.bore", "engine.stroke",
                                                     "engine.tsExhaustDur", "engine.cycle" },
              { "engine.cylinders", "engine.pin[0]", "engine.bankAngle[0]", "engine.portExOpen" } },
        };
        for (const Case& c : cases)
        {
            if (!load(rig, c.file))
                continue;
            const std::vector<std::string> live = en::liveFields(*rig.doc);
            for (const std::string& p : c.in)
                CHECK_MSG(std::find(live.begin(), live.end(), p) != live.end(), std::string(c.file) + ": " + p + " should be shown");
            for (const std::string& p : c.out)
            {
                CHECK_MSG(std::find(live.begin(), live.end(), p) == live.end(), std::string(c.file) + ": " + p + " should not be shown");
                CHECK_MSG(!en::hiddenReason(*rig.doc, p).empty(), std::string(c.file) + ": " + p + " hidden with no reason");
            }
            // every engine field is either shown or has a reason
            for (int i = 0; i < rig.doc->count(); ++i)
            {
                const std::string& p = rig.doc->info(i).path;
                if (p.rfind("engine.", 0) != 0 || rig.doc->info(i).hidden)
                    continue;
                const bool shown = std::find(live.begin(), live.end(), p) != live.end();
                CHECK_MSG(shown || !en::hiddenReason(*rig.doc, p).empty(), std::string(c.file) + ": " + p);
            }
        }
        return 0;
    }
}

namespace
{
    // MY OWN ENGINE over an own engine the build already holds (the lead's ruling, 29 Nov): the line under the button
    // says, in figures, that it will be replaced; the press replaces it; one undo brings every field back. A build that
    // held a two-stroke says so; a build whose custom fields are the Spec's defaults says nothing of an earlier engine.
    BUILD_TEST(engineReplacedTest, "build.engine.replaced")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        const auto set = [&](const char* path, double v) { doc.set(doc.find(path), v); };
        // an own straight six, its dial then set to the list's Inline 4 and the build back on the list
        if (!load(rig, "archetypes/straight-six-32-high-rev.json"))
            return 0;
        set("engine.custom", 0.0);
        set("engine.layout", 5.0);   // Inline 4
        const double bore = doc.get(doc.find("engine.bore")), stroke = doc.get(doc.find("engine.stroke"));
        char six[96];
        std::snprintf(six, sizeof six, "Your earlier own engine, 6 cylinders, %.1f x %.1f mm, will be replaced by this Inline 4's",
                      bore * 1000.0, stroke * 1000.0);
        const std::string words = en::toCustomWords(doc);
        CHECK_MSG(words.find(six) != std::string::npos, words);
        const std::vector<double> all = values(doc);
        CHECK(en::toCustom(doc));
        CHECK(doc.get(doc.find("engine.cylinders")) == 4.0);
        CHECK(rig.build->undo());
        CHECK_MSG(firstDiff(doc, all, values(doc)).empty(), "undo left " + firstDiff(doc, all, values(doc)));
        // a build that held a two-stroke
        if (!load(rig, "engines/two-stroke-road-twin.json"))
            return 0;
        set("engine.custom", 0.0);
        CHECK_MSG(en::toCustomWords(doc).find("set as a two-stroke") != std::string::npos, en::toCustomWords(doc));
        // a listed layout's build whose custom fields are the defaults: nothing of an earlier engine
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        CHECK_MSG(en::toCustomWords(doc).find("earlier") == std::string::npos, en::toCustomWords(doc));
        // the same engine already (pressed, back to the list, the dial unchanged): nothing to replace
        CHECK(en::toCustom(doc));
        CHECK(en::toPreset(doc));
        CHECK_MSG(en::toCustomWords(doc).find("earlier") == std::string::npos, en::toCustomWords(doc));
        return 0;
    }

    // C7, the press through the frame (U1's AppFrame::inspectorAction): MY OWN ENGINE on a listed layout is one step of
    // undo, the page lit on it after the frame's tick, every field back after one undo; the lit button again is refused:
    // nothing written, no step, the reason on the page. Every engine field is on the page or declared not read.
    // Fails under: inspectorAction not overridden (the press does nothing: the first CHECK); sidebarAction writing on the
    // lit button (a step); the page's absent lines left out (engine.bore on no page in a listed layout).
    BUILD_TEST(enginePressTest, "build.engine.press")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        f.show(f.find("engine"));
        f.selection().clear();
        rig.host->tick(5);
        // Displacement is the dial in a listed layout: no result row of that name, only what the dial does not say
        // (the lead, 29 Nov). Fails under: sizeResults giving its "Displacement" row whatever the input.
        {
            const std::string whole = f.workspace(f.shown()).inspectorPage();
            CHECK_MSG(whole.find("result \"Displacement\"") == std::string::npos, "a second Displacement row on the list's page");
            CHECK_MSG(whole.find("result \"In cc\" \"2000 cc\"") != std::string::npos, "no cc row");
        }
        const std::vector<double> before = values(doc);
        const std::uint64_t step0 = rig.build->undoStep();
        CHECK_MSG(f.inspectorAction("toCustom"), "MY OWN ENGINE did nothing");
        const std::uint64_t step1 = rig.build->undoStep();
        CHECK(doc.get(doc.find("engine.custom")) == 1.0 && step1 != step0);
        rig.host->tick(5);
        const std::string page = f.workspace(f.shown()).inspectorPage();
        CHECK_MSG(page.find("action \"toCustom\" \"MY OWN ENGINE\" lit=1") != std::string::npos, page.substr(0, 400));
        // the lit one again: refused, nothing written, said on the page
        CHECK(!f.inspectorAction("toCustom") && rig.build->undoStep() == step1);
        rig.host->tick(5);
        CHECK_MSG(f.workspace(f.shown()).inspectorPage().find("It is your own engine already") != std::string::npos,
                  "the refusal is not on the page");
        // one undo: every field back, and the step before the press on top again
        CHECK(rig.build->undo() && rig.build->undoStep() == step0);
        CHECK_MSG(firstDiff(doc, before, values(doc)).empty(), "undo left " + firstDiff(doc, before, values(doc)));
        // every engine field a person sets: on a page, or declared not read
        rig.host->tick(5);
        const std::vector<int> shown = f.fieldsShown();
        const std::vector<int> notRead = f.fieldsNotRead();
        for (int i = 0; i < doc.count(); ++i)
        {
            const tee::ui::FieldInfo& info = doc.info(i);
            if (info.hidden || info.path.rfind("engine.", 0) != 0)
                continue;
            const bool there = std::find(shown.begin(), shown.end(), i) != shown.end();
            const bool declared = std::find(notRead.begin(), notRead.end(), i) != notRead.end();
            CHECK_MSG(there != declared, info.path + (there ? " is on a page and declared not read" : " is on no page and read"));
        }
        std::printf("  turbo-four: MY OWN ENGINE pressed in the frame, one step, undone; %zu engine fields not read\n", notRead.size());
        return 0;
    }

    // The text drawn inside the stage's rectangle (the sidebar's left out: its focus and typing state are not the
    // stage's), hashed: what the stage says, not how the inspector looks.
    std::uint64_t stageText(Rig& rig)
    {
        const funkgui::PrimList& frame = TEE_DRAW(*rig.host);
        const funkgui::Rect st = rig.frame->stageRect();
        std::uint64_t h = 1469598103934665603ull;
        for (const funkgui::Prim& p : frame.prims)
        {
            if (static_cast<int>(p.d2[2]) != static_cast<int>(funkgui::PrimKind::text) || p.x0 < st.x || p.y0 < st.y
                || p.x1 > st.right() || p.y1 > st.bottom())
                continue;
            for (const float v : { p.x0, p.y0, p.d0[0], p.d0[1], p.e0[0], p.e0[1] })
                h = (h ^ static_cast<std::uint64_t>(std::lround(v * 64.0f))) * 1099511628211ull;
        }
        return h;
    }

    // Item 10 of the owner's report (5.5, "the Bore x Stroke readout updated late"): a bore typed in ENGINE's row is on
    // the stage (its section's BORE X STROKE line, the block's size) on the first frame after the value is committed,
    // the same text as a build that had it from the start; before the commit the stage is unchanged (the row holds the
    // typed text, the document does not have it yet). No bake is waited on: the rig has no bake at all.
    // Fails under: the stage's model() keyed on anything but the document's revision (it then draws the old cylinder).
    BUILD_TEST(engineBoreLineTest, "build.engine.boreline")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        const int bore = doc.find("engine.bore");
        // the reference: first.json with a 90 mm bore from the start
        if (!load(rig, "first.json"))
            return 0;
        doc.set(bore, 0.090);
        f.show(f.find("engine"));
        f.select("engine.bore");
        rig.host->tick(10);
        const std::uint64_t want = stageText(rig);
        // the same build as shipped, the bore typed in its row
        rig.reset();
        if (!load(rig, "first.json"))
            return 0;
        tee::ui::AppFrame& g = *rig.frame;
        g.show(g.find("engine"));
        g.select("engine.bore");
        rig.host->tick(10);
        const std::uint64_t before = stageText(rig);
        CHECK_MSG(before != want, "the stage's text does not depend on the bore: the case reads nothing");
        tee::ui::RowsPage* rows = g.inspectorRows();
        funkgui::Rect row, value;
        CHECK(rows != nullptr && rows->rows().fieldRect(bore, row, value));
        if (rows == nullptr || value.w <= 0.0f)
            return 0;
        rig.host->click(value.centreX(), value.centreY());
        CHECK(rows->rows().typing());
        PRESS_KEYS(*rig.host, "9,0");
        rig.host->tick(1);
        CHECK_MSG(stageText(rig) == before, "the stage moved before the value was committed");
        CHECK(rig.doc->get(bore) != 0.090);
        PRESS_KEYS(*rig.host, "return");
        CHECK_MSG(std::fabs(rig.doc->get(bore) - 0.090) < 1e-9, "the typed 90 mm was not kept: " + std::to_string(rig.doc->get(bore)));
        // the first frame after the commit (rows is not read again: the frame may have made the page anew)
        int frames = 0;
        for (; frames < 120 && stageText(rig) != want; ++frames)
            rig.host->tick(1);
        CHECK_MSG(frames == 0, "the stage showed the new bore " + std::to_string(frames) + " frames after the commit");
        std::printf("  first.json, bore typed 90 mm in its row: on the stage %d frames after the commit, nothing before it\n", frames);
        return 0;
    }

    // The list's size in the words is the Layout field's own (the lead, 29 Nov: "17" was a figure nothing held): the
    // real Spec's fields with its list cut to five say five; a layout field with no list says no figure.
    // Fails under: the figure written in the words ("One of the 17 listed layouts.").
    BUILD_TEST(engineListedTest, "build.engine.listed")
    {
        std::vector<tee::ui::FieldInfo> fields;
        for (int i = 0; i < rig.doc->count(); ++i)
            fields.push_back(rig.doc->info(i));
        const int lf = rig.doc->find("engine.layout");
        CHECK(lf >= 0 && !fields[static_cast<std::size_t>(lf)].choices.empty());
        if (lf < 0)
            return 0;
        const std::size_t real = fields[static_cast<std::size_t>(lf)].choices.size();
        const auto words = [&](std::size_t keep) {
            std::vector<tee::ui::FieldInfo> f = fields;
            f[static_cast<std::size_t>(lf)].choices.resize(keep);
            tee::ui::MemoryDoc doc(f);
            doc.set(doc.find("engine.custom"), 0.0);
            return en::sidebarPage(doc, rig.units, en::SidebarPart::all);
        };
        const std::string all = words(real), five = words(5), none = words(0);
        CHECK_MSG(all.find("One of the " + std::to_string(real) + " listed layouts.") != std::string::npos, all.substr(0, 600));
        CHECK_MSG(five.find("One of the 5 listed layouts.") != std::string::npos, five.substr(0, 600));
        CHECK_MSG(none.find("One of the listed layouts.") != std::string::npos, none.substr(0, 600));
        std::printf("  the Spec's Layout list: %zu; the words follow it (5 of them: five; none: no figure)\n", real);
        return 0;
    }

    // R1, the redline as the model works it (docs/handoffs/u2-rev-limits.md): revLimitOf(doc).rpm against the model's
    // own ecu.redRpm on every shipped build, and on edited states: ECU model 0 and 1 with a limiter speed, your own
    // engine with and without its Redline, a trim that sinks it under the idle floor, a limiter under its floor; and a
    // diesel's governor (item 19): a High idle stated, a Rated speed and droop only, a cap above the redline (never
    // raises it), a cap under the idle floor (the floor does not hold it up), a governor on a spark build (no cap).
    // Fails under: the limiter read under ECU model 0; the trim added to the limiter; a diesel's hold dropped (the
    // diesels among the shipped builds); the idle floor dropped (the edited trim); the governor's cap dropped (the
    // governed diesels among the shipped builds, and the edited governor).
    BUILD_TEST(engineRedlineTest, "build.engine.redline")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        const auto set = [&](const char* path, double v) {
            const int i = doc.find(path);
            CHECK_MSG(i >= 0, path);
            if (i >= 0)
                doc.set(i, v);
        };
        int checked = 0, diesels = 0, floored = 0, capped = 0;
        std::set<int> sources;
        const auto check = [&](const std::string& what) {
            const Model m(rig);
            const double model = m.read("ecu.redRpm"), coolant = m.read("heat.tCool");
            const en::RevLimit r = en::revLimitOf(doc, coolant);   // the model's own coolant: its fast idle
            CHECK_MSG(!r.floored || std::fabs(en::revLimitOf(doc).rpm - r.rpm) > 1.0 || coolant >= 328.0,
                      what + ": floored, yet the same warm and cold");
            CHECK_MSG(r.known() && std::fabs(r.rpm - model) <= 1.0 + 1e-4 * model,
                      what + ": revLimitOf " + std::to_string(r.rpm) + " rpm, the model " + std::to_string(model));
            ++checked;
            diesels += r.source == en::RevSource::diesel;
            floored += r.floored;
            capped += r.capped;
            sources.insert(static_cast<int>(r.source));
            return r;
        };
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        int notBuilds = 0;
        for (const std::filesystem::path& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
            {
                ++notBuilds;   // a part's file, not a whole build
                continue;
            }
            check(std::filesystem::relative(file, TEE_UI_BUILDS_DIR).string());
        }
        const int shipped = checked, cappedShipped = capped;
        // the edited states, on a listed Inline 4 (7000 rpm)
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        const double rpm = 1.0 / 9.5492966;
        set("engine.custom", 0.0);
        set("ecu.model", 0.0);
        set("ecu.limiter.speed", 6600.0 * rpm);
        CHECK(check("model 0, limiter 6600").source == en::RevSource::layout);
        set("ecu.model", 1.0);
        const en::RevLimit lim = check("model 1, limiter 6600");
        CHECK(lim.source == en::RevSource::limiter && std::fabs(lim.rpm - 6600.0) < 1.0);
        set("engine.redlineTrim", 500.0);
        CHECK(check("model 1, limiter 6600, trim 500").rpm < 6601.0);
        set("ecu.limiter.speed", 100.0 * rpm);
        CHECK(check("model 1, limiter 100: the idle + 200").floored);
        set("ecu.limiter.speed", 0.0);
        CHECK(check("model 1, no limiter speed, trim 500").source == en::RevSource::layout);
        set("engine.redlineTrim", 0.0);
        set("engine.custom", 1.0);
        set("engine.redlineSpeed", 1000.0 * rpm);
        CHECK(check("own engine, Redline 1000: the idle + 1500").floored);
        set("engine.redlineSpeed", 0.0);
        CHECK(check("own engine, no Redline").source == en::RevSource::ownPistonSpeed);
        set("engine.redlineSpeed", 6800.0 * rpm);
        CHECK(check("own engine, Redline 6800").source == en::RevSource::ownRedline);
        set("ecu.limiter.speed", 6600.0 * rpm);
        CHECK(check("own engine, Redline 6800, limiter 6600 under Maps").source == en::RevSource::limiter);
        // a diesel's governor (item 19), on the shipped truck: Electronic, Rated speed 199 rad/s, droop 0.06, no High
        // idle; its redline 2343 rpm, its high idle 199 x 1.06 = 2014 rpm
        if (!load(rig, "diesel-v8-truck.json"))
            return 0;
        const en::RevLimit truck = check("truck: Rated speed and droop");
        CHECK(truck.capped && truck.capFromRated && truck.rpm < truck.uncapped - 100.0);
        {
            // ENGINE says the governor's high idle, not a redline the engine never reaches
            const std::string page = en::sidebarPage(doc, rig.units, en::SidebarPart::all);
            const std::size_t at = page.find("Governed to");
            CHECK_MSG(at != std::string::npos && page.find("its Rated speed + 6.0 % droop") != std::string::npos
                          && page.find("is never reached") != std::string::npos && page.find("result \"Redline\"") == std::string::npos,
                      page.substr(0, 900));
            if (at != std::string::npos)
                std::printf("  the truck's sidebar: %s\n", page.substr(at, 260).c_str());
        }
        set("ecu.droop", 0.10);
        const en::RevLimit droop = check("truck: Rated speed, droop 0.10");
        CHECK(droop.capped && droop.capFromRated && std::fabs(droop.rpm - 199.0 * 1.10 / rpm) < 1.0);
        set("ecu.highIdle", 220.0);
        const en::RevLimit high = check("truck: High idle 220 rad/s");
        CHECK(high.capped && !high.capFromRated && std::fabs(high.rpm - 220.0 / rpm) < 1.0);
        set("ecu.highIdle", 300.0);
        const en::RevLimit above = check("truck: High idle 300 rad/s, above the redline");
        CHECK(!above.capped && above.rpm == above.uncapped && above.rpm < 300.0 / rpm);
        set("ecu.highIdle", 150.0);
        set("engine.redlineTrim", -5000.0);
        set("ecu.governor", 0.0);
        const en::RevLimit floor = check("truck: no governor, trim -5000: the idle + 1500");
        CHECK(floor.floored && !floor.capped);
        set("ecu.governor", 2.0);
        const en::RevLimit under = check("truck: High idle 150 rad/s, under the idle floor");
        CHECK(under.capped && !under.floored && std::fabs(under.rpm - 150.0 / rpm) < 1.0 && under.rpm < floor.rpm - 100.0);
        set("fuel.kind", 0.0);
        const en::RevLimit spark = check("truck made spark, governor and High idle 150 kept");
        CHECK(!spark.capped && spark.rpm > 150.0 / rpm + 100.0);
        CHECK_MSG(diesels > 0, "no diesel among the shipped builds: the diesel's hold is not read");
        CHECK_MSG(cappedShipped > 0, "no governed diesel among the shipped builds: the governor's cap is not read");
        std::printf("  %d shipped builds (%d files not whole builds) and %d edited states: revLimitOf is the model's "
                    "ecu.redRpm; %d diesels, %d floored, %d held by a governor (%d shipped), %zu sources\n",
                    shipped, notBuilds, checked - shipped, diesels, floored, capped, cappedShipped, sources.size());
        return 0;
    }

    // R4, TUNE and CAR quote the one redline (docs/handoffs/u2-rev-limits.md; U4's views, opened to U2 for this change by
    // the lead, 10 Dec). The owner's report (5.2): "Limiter speed 6,600, which the Car gearing chart kept showing". On a
    // listed Inline 4 (7000 rpm) under the reference ECU, a limiter speed of 6600 is not read by the engine: CAR's stage
    // (its gearing chart's limit and each gear's speed there) is the same as with none, and TUNE has no row for it and
    // says where the engine cuts; under Maps the same 6600 is the redline: CAR's stage changes, TUNE says so.
    // A governed diesel: TUNE says its governor's high idle (item 19).
    // Fails under: CarWorkspace::limiter() taking ecu.limiter.speed whenever it is set (today's); TUNE's sectionOmits
    // not leaving the row out under the reference ECU; the governor's cap dropped.
    BUILD_TEST(engineRedlineViewsTest, "build.engine.redline.views")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        const double rpm = 1.0 / 9.5492966;
        if (!load(rig, "boost/turbo-four.json"))
            return 0;
        const auto set = [&](const char* path, double v) { doc.set(doc.find(path), v); };
        set("engine.custom", 0.0);
        set("engine.redlineTrim", 0.0);
        const auto carStage = [&] {
            f.show(f.find("car"));
            f.selection().clear();
            rig.host->tick(5);
            return stageText(rig);
        };
        const auto tuneSays = [&](std::vector<std::string>* omits) {
            const tee::ui::Workspace& t = f.workspace(f.find("tune"));
            if (omits != nullptr)
                *omits = t.sectionOmits("ecu");
            const std::vector<std::string> n = t.sectionNotes("ecu");
            return n.empty() ? std::string() : n.front();
        };
        set("ecu.model", 0.0);
        set("ecu.limiter.speed", 0.0);
        const std::uint64_t none = carStage();
        set("ecu.limiter.speed", 6600.0 * rpm);
        const std::uint64_t unread = carStage();
        CHECK_MSG(unread == none, "CAR's stage moved with a limiter speed the reference ECU does not read");
        std::vector<std::string> omits;
        const std::string ref = tuneSays(&omits);
        CHECK_MSG(std::find(omits.begin(), omits.end(), "ecu.limiter.speed") != omits.end(), "TUNE shows the limiter speed under the reference ECU");
        CHECK_MSG(ref.find("7000") != std::string::npos && ref.find("REFERENCE ECU") != std::string::npos, ref);
        set("ecu.model", 1.0);
        const std::uint64_t maps = carStage();
        CHECK_MSG(maps != none, "CAR's stage does not show the limiter that is the redline under Maps: the case reads nothing");
        const std::string m = tuneSays(&omits);
        CHECK_MSG(std::find(omits.begin(), omits.end(), "ecu.limiter.speed") == omits.end() && m.find("6600") != std::string::npos
                      && m.find("UNUSED") != std::string::npos,
                  m);
        std::printf("  turbo-four, limiter speed 6600: under the reference ECU CAR's stage as with none, TUNE: \"%s\"\n", ref.c_str());
        // a governed diesel (item 19): TUNE says its governor's high idle, 2014 rpm warm, and not the redline it never
        // reaches
        if (!load(rig, "diesel-v8-truck.json"))
            return 0;
        const std::string gov = tuneSays(nullptr);
        CHECK_MSG(gov.find("GOVERNOR HOLDS IT AT ITS HIGH IDLE, 2014") != std::string::npos && gov.find("NEVER REACHED") != std::string::npos,
                  gov);
        std::printf("  diesel-v8-truck, TUNE: \"%s\"\n", gov.c_str());
        return 0;
    }
}
